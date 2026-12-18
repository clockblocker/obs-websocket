#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include <QByteArray>

#include "Config.h"
#include "mock_obs_state.h"
#include "protocol/MsgPack.h"
#include "utils/Crypto.h"
#include "websocketserver/WebSocketServer.h"

namespace {

// Tiny FIPS 180-4 SHA-1 strictly for RFC 6455 Sec-WebSocket-Accept handshake
std::array<uint8_t, 20> ComputeSha1(const std::string &input)
{
	uint32_t h0 = 0x67452301, h1 = 0xEFCDAB89, h2 = 0x98BADCFE, h3 = 0x10325476, h4 = 0xC3D2E1F0;
	const uint64_t bitLen = static_cast<uint64_t>(input.size()) * 8ULL;
	const size_t padLen = ((input.size() + 9 + 63) / 64) * 64;
	std::string msg(padLen, '\0');
	std::memcpy(msg.data(), input.data(), input.size());
	msg[input.size()] = static_cast<char>(0x80);
	for (int i = 0; i < 8; ++i)
		msg[padLen - 1 - i] = static_cast<char>((bitLen >> (i * 8)) & 0xFF);

	auto rotl = [](uint32_t x, uint32_t n) { return (x << n) | (x >> (32 - n)); };
	const auto *b = reinterpret_cast<const uint8_t *>(msg.data());
	for (size_t off = 0; off < padLen; off += 64) {
		uint32_t w[80];
		for (int i = 0; i < 16; ++i) {
			w[i] = (static_cast<uint32_t>(b[off + i * 4]) << 24) |
			       (static_cast<uint32_t>(b[off + i * 4 + 1]) << 16) |
			       (static_cast<uint32_t>(b[off + i * 4 + 2]) << 8) |
			       static_cast<uint32_t>(b[off + i * 4 + 3]);
		}
		for (int i = 16; i < 80; ++i)
			w[i] = rotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
		uint32_t a = h0, bb = h1, c = h2, d = h3, e = h4;
		for (int i = 0; i < 80; ++i) {
			uint32_t f, k;
			if (i < 20) {
				f = (bb & c) | ((~bb) & d);
				k = 0x5A827999;
			} else if (i < 40) {
				f = bb ^ c ^ d;
				k = 0x6ED9EBA1;
			} else if (i < 60) {
				f = (bb & c) | (bb & d) | (c & d);
				k = 0x8F1BBCDC;
			} else {
				f = bb ^ c ^ d;
				k = 0xCA62C1D6;
			}
			uint32_t temp = rotl(a, 5) + f + e + k + w[i];
			e = d;
			d = c;
			c = rotl(bb, 30);
			bb = a;
			a = temp;
		}
		h0 += a;
		h1 += bb;
		h2 += c;
		h3 += d;
		h4 += e;
	}
	std::array<uint8_t, 20> out{};
	uint32_t hs[5] = {h0, h1, h2, h3, h4};
	for (int i = 0; i < 5; ++i) {
		out[i * 4] = static_cast<uint8_t>((hs[i] >> 24) & 0xFF);
		out[i * 4 + 1] = static_cast<uint8_t>((hs[i] >> 16) & 0xFF);
		out[i * 4 + 2] = static_cast<uint8_t>((hs[i] >> 8) & 0xFF);
		out[i * 4 + 3] = static_cast<uint8_t>(hs[i] & 0xFF);
	}
	return out;
}

bool SendAll(int fd, const void *buf, size_t len)
{
	const auto *p = static_cast<const uint8_t *>(buf);
	size_t sent = 0;
	while (sent < len) {
		ssize_t n = ::send(fd, p + sent, len - sent, MSG_NOSIGNAL);
		if (n <= 0)
			return false;
		sent += static_cast<size_t>(n);
	}
	return true;
}

bool RecvAll(int fd, void *buf, size_t len)
{
	auto *p = static_cast<uint8_t *>(buf);
	size_t got = 0;
	while (got < len) {
		ssize_t n = ::recv(fd, p + got, len - got, 0);
		if (n <= 0)
			return false;
		got += static_cast<size_t>(n);
	}
	return true;
}

bool SendWsFrame(int fd, std::mutex &sendMtx, uint8_t opcode, std::string_view payload)
{
	std::string header;
	header.push_back(static_cast<char>(0x80 | (opcode & 0x0F)));
	const size_t n = payload.size();
	if (n < 126) {
		header.push_back(static_cast<char>(n));
	} else if (n <= 0xFFFF) {
		header.push_back(static_cast<char>(126));
		header.push_back(static_cast<char>((n >> 8) & 0xFF));
		header.push_back(static_cast<char>(n & 0xFF));
	} else {
		header.push_back(static_cast<char>(127));
		for (int i = 7; i >= 0; --i)
			header.push_back(static_cast<char>((static_cast<uint64_t>(n) >> (i * 8)) & 0xFF));
	}
	std::lock_guard<std::mutex> lock(sendMtx);
	return SendAll(fd, header.data(), header.size()) && (n == 0 || SendAll(fd, payload.data(), n));
}

bool SendWsClose(int fd, std::mutex &sendMtx, uint16_t code, std::string_view reason)
{
	std::string payload;
	payload.push_back(static_cast<char>((code >> 8) & 0xFF));
	payload.push_back(static_cast<char>(code & 0xFF));
	payload.append(reason.data(), std::min<size_t>(reason.size(), 120));
	return SendWsFrame(fd, sendMtx, 0x08, payload);
}

bool SendEncodedMessage(int fd, std::mutex &sendMtx, bool useMsgPack, const std::string &jsonMsg)
{
	if (!useMsgPack)
		return SendWsFrame(fd, sendMtx, 0x01, jsonMsg);
	auto mp = ObsWebSocket::Protocol::MsgPack::EncodeFromJson(jsonMsg);
	if (!mp)
		return false;
	return SendWsFrame(fd, sendMtx, 0x02, *mp);
}

struct ClientConn {
	int fd = -1;
	std::mutex sendMtx;
	SessionPtr session;
	bool useMsgPack = false;
	std::atomic<bool> alive{true};
};

std::mutex gClientsMtx;
std::vector<std::shared_ptr<ClientConn>> gClients;
std::atomic<bool> gStop{false};

void OnSignal(int) { gStop = true; }

void HandleClient(int clientFd, std::string authSecret, std::string authSalt)
{
	// 1. Read HTTP Upgrade request headers
	std::string req;
	char ch = 0;
	while (req.size() < 16384) {
		ssize_t n = ::recv(clientFd, &ch, 1, 0);
		if (n <= 0) {
			::close(clientFd);
			return;
		}
		req.push_back(ch);
		if (req.size() >= 4 && req.compare(req.size() - 4, 4, "\r\n\r\n") == 0)
			break;
	}

	auto findHeader = [&](std::string_view key) -> std::string {
		std::string lowerReq = req;
		std::transform(lowerReq.begin(), lowerReq.end(), lowerReq.begin(),
			       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
		std::string needle = std::string("\r\n") + std::string(key) + ":";
		auto pos = lowerReq.find(needle);
		if (pos == std::string::npos)
			return {};
		pos += needle.size();
		auto end = req.find("\r\n", pos);
		if (end == std::string::npos)
			return {};
		std::string val = req.substr(pos, end - pos);
		while (!val.empty() && (val.front() == ' ' || val.front() == '\t'))
			val.erase(val.begin());
		while (!val.empty() && (val.back() == ' ' || val.back() == '\t'))
			val.pop_back();
		return val;
	};

	const std::string wsKey = findHeader("sec-websocket-key");
	if (wsKey.empty()) {
		::close(clientFd);
		return;
	}
	const std::string wsProto = findHeader("sec-websocket-protocol");
	const bool useMsgPack = (wsProto.find("obswebsocket.msgpack") != std::string::npos);
	const std::string chosenProto = useMsgPack ? "obswebsocket.msgpack" : "obswebsocket.json";

	const auto sha1 = ComputeSha1(wsKey + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11");
	const std::string accept =
		QByteArray(reinterpret_cast<const char *>(sha1.data()), sha1.size()).toBase64().toStdString();

	std::string resp = "HTTP/1.1 101 Switching Protocols\r\n"
			   "Upgrade: websocket\r\n"
			   "Connection: Upgrade\r\n"
			   "Sec-WebSocket-Accept: " +
			   accept + "\r\n";
	if (!wsProto.empty())
		resp += "Sec-WebSocket-Protocol: " + chosenProto + "\r\n";
	resp += "\r\n";
	if (!SendAll(clientFd, resp.data(), resp.size())) {
		::close(clientFd);
		return;
	}

	auto conn = std::make_shared<ClientConn>();
	conn->fd = clientFd;
	conn->session = std::make_shared<WebSocketSession>();
	conn->session->SetAuthenticationRequired(!authSecret.empty());
	conn->session->SetEncoding(useMsgPack ? WebSocketServer::MsgPack : WebSocketServer::Json);
	conn->useMsgPack = useMsgPack;

	{
		std::lock_guard<std::mutex> lock(gClientsMtx);
		gClients.push_back(conn);
	}

	// 2. Send OpCode 0 Hello
	const std::string helloJson = WebSocketServer::BuildHelloMessage(conn->session, authSecret, authSalt);
	if (!SendEncodedMessage(clientFd, conn->sendMtx, useMsgPack, helloJson)) {
		conn->alive = false;
	}

	// 3. Frame loop
	while (conn->alive && !gStop) {
		uint8_t hdr[2];
		if (!RecvAll(clientFd, hdr, 2))
			break;
		const uint8_t opcode = hdr[0] & 0x0F;
		const bool masked = (hdr[1] & 0x80) != 0;
		uint64_t len = hdr[1] & 0x7F;
		if (len == 126) {
			uint8_t ext[2];
			if (!RecvAll(clientFd, ext, 2))
				break;
			len = (static_cast<uint64_t>(ext[0]) << 8) | ext[1];
		} else if (len == 127) {
			uint8_t ext[8];
			if (!RecvAll(clientFd, ext, 8))
				break;
			len = 0;
			for (int i = 0; i < 8; ++i)
				len = (len << 8) | ext[i];
		}
		if (len > 16ULL * 1024ULL * 1024ULL)
			break;

		uint8_t mask[4] = {0, 0, 0, 0};
		if (masked && !RecvAll(clientFd, mask, 4))
			break;

		std::string payload(static_cast<size_t>(len), '\0');
		if (len > 0 && !RecvAll(clientFd, payload.data(), static_cast<size_t>(len)))
			break;
		if (masked) {
			for (size_t i = 0; i < payload.size(); ++i)
				payload[i] = static_cast<char>(static_cast<uint8_t>(payload[i]) ^ mask[i % 4]);
		}

		if (opcode == 0x08) { // Close
			SendWsClose(clientFd, conn->sendMtx, 1000, "");
			break;
		}
		if (opcode == 0x09) { // Ping -> Pong
			SendWsFrame(clientFd, conn->sendMtx, 0x0A, payload);
			continue;
		}
		if (opcode != 0x01 && opcode != 0x02)
			continue;

		std::string jsonPayload;
		if (useMsgPack) {
			auto decoded = ObsWebSocket::Protocol::MsgPack::DecodeToJson(payload);
			if (!decoded) {
				SendWsClose(clientFd, conn->sendMtx, WebSocketCloseCode::MessageDecodeError,
					    "Unable to decode MsgPack payload.");
				break;
			}
			jsonPayload = std::move(*decoded);
		} else {
			jsonPayload = std::move(payload);
		}

		WebSocketServer::ProcessResult procRes;
		GetWebSocketServer()->HandleWireMessage(conn->session, procRes, jsonPayload);
		if (procRes.closeCode != WebSocketCloseCode::DontClose) {
			SendWsClose(clientFd, conn->sendMtx, static_cast<uint16_t>(procRes.closeCode),
				    procRes.closeReason);
			break;
		}
		if (!procRes.resultJson.empty()) {
			if (!SendEncodedMessage(clientFd, conn->sendMtx, useMsgPack, procRes.resultJson))
				break;
		}
	}

	conn->alive = false;
	{
		std::lock_guard<std::mutex> lock(gClientsMtx);
		gClients.erase(std::remove(gClients.begin(), gClients.end(), conn), gClients.end());
	}
	::close(clientFd);
}

} // namespace

int main(int argc, char **argv)
{
	uint16_t port = 0;
	std::string password;
	for (int i = 1; i < argc; ++i) {
		std::string_view arg = argv[i];
		if (arg == "--port" && i + 1 < argc)
			port = static_cast<uint16_t>(std::atoi(argv[++i]));
		else if (arg == "--password" && i + 1 < argc)
			password = argv[++i];
	}

	std::signal(SIGINT, OnSignal);
	std::signal(SIGTERM, OnSignal);
	std::signal(SIGPIPE, SIG_IGN);

	MockObs::Reset();
	std::string authSalt;
	std::string authSecret;
	if (!password.empty()) {
		GetConfig()->AuthRequired = true;
		GetConfig()->ServerPassword = password;
		authSalt = Utils::Crypto::GenerateSalt();
		authSecret = Utils::Crypto::GenerateSecret(password, authSalt);
	}

	// Push every real EventHandler / BroadcastCustomEvent / VendorEvent broadcast to connected clients
	MockObs::SetBroadcastEventSink([](const MockObs::CapturedEvent &ev) {
		const std::string wireJson =
			WebSocketServer::BuildEventMessage(ev.requiredIntent, ev.eventType, ev.eventDataJson);
		std::vector<std::shared_ptr<ClientConn>> snapshot;
		{
			std::lock_guard<std::mutex> lock(gClientsMtx);
			snapshot = gClients;
		}
		for (auto &c : snapshot) {
			if (!c->alive || !c->session->IsIdentified())
				continue;
			if ((c->session->EventSubscriptions() & ev.requiredIntent) == 0)
				continue;
			SendEncodedMessage(c->fd, c->sendMtx, c->useMsgPack, wireJson);
		}
	});

	int listenFd = ::socket(AF_INET, SOCK_STREAM, 0);
	if (listenFd < 0) {
		std::perror("socket");
		return 1;
	}
	int yes = 1;
	::setsockopt(listenFd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

	sockaddr_in addr{};
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	addr.sin_port = htons(port);
	if (::bind(listenFd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
		std::perror("bind");
		::close(listenFd);
		return 1;
	}
	socklen_t addrLen = sizeof(addr);
	if (::getsockname(listenFd, reinterpret_cast<sockaddr *>(&addr), &addrLen) < 0) {
		std::perror("getsockname");
		::close(listenFd);
		return 1;
	}
	const uint16_t boundPort = ntohs(addr.sin_port);
	if (::listen(listenFd, 16) < 0) {
		std::perror("listen");
		::close(listenFd);
		return 1;
	}

	std::printf("READY %u\n", static_cast<unsigned>(boundPort));
	std::fflush(stdout);

	std::vector<std::thread> workers;
	while (!gStop) {
		fd_set rfds;
		FD_ZERO(&rfds);
		FD_SET(listenFd, &rfds);
		timeval tv{0, 200000};
		int r = ::select(listenFd + 1, &rfds, nullptr, nullptr, &tv);
		if (r <= 0)
			continue;
		int clientFd = ::accept(listenFd, nullptr, nullptr);
		if (clientFd < 0)
			continue;
		workers.emplace_back(HandleClient, clientFd, authSecret, authSalt);
	}

	::close(listenFd);
	{
		std::lock_guard<std::mutex> lock(gClientsMtx);
		for (auto &c : gClients) {
			c->alive = false;
			::shutdown(c->fd, SHUT_RDWR);
		}
	}
	for (auto &t : workers) {
		if (t.joinable())
			t.join();
	}
	MockObs::Shutdown();
	return 0;
}
