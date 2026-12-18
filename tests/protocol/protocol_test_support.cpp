#if !defined(_WIN32) && !defined(_GNU_SOURCE) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif

#include "protocol_test_support.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

#ifndef _WIN32
#include <sys/wait.h>
#endif

#ifdef OBS_WS_HAVE_NLOHMANN_JSON
#include <nlohmann/json.hpp>
#endif

#include <rfl/Generic.hpp>
#include <rfl/json/read.hpp>
#include <rfl/json/write.hpp>

#include "protocol/MsgPack.h"

namespace ObsWebSocket::ProtocolTest {

using namespace ObsWebSocket::Protocol;

std::string ReadWholeFile(const std::string &path)
{
	std::ifstream ifs(path, std::ios::binary);
	OBS_CHECK(ifs.is_open());
	std::ostringstream oss;
	oss << ifs.rdbuf();
	return oss.str();
}

void CheckJsonMsgPackRoundtrip(const std::string &jsonWire)
{
	const auto mp = MsgPack::EncodeFromJson(jsonWire);
	OBS_CHECK(mp.has_value());
	const auto back = MsgPack::DecodeToJson(*mp);
	OBS_CHECK(back.has_value());

	const auto origG = rfl::json::read<rfl::Generic>(jsonWire);
	const auto backG = rfl::json::read<rfl::Generic>(*back);
	OBS_CHECK(origG.has_value());
	OBS_CHECK(backG.has_value());
	OBS_CHECK(rfl::json::write(*origG) == rfl::json::write(*backG));

#ifdef OBS_WS_HAVE_NLOHMANN_JSON
	const auto origNj = nlohmann::json::parse(jsonWire);
	const auto mpToNj = nlohmann::json::from_msgpack(*mp);
	OBS_CHECK(origNj == mpToNj);

	const auto njMp = nlohmann::json::to_msgpack(origNj);
	const std::string njMpStr(reinterpret_cast<const char *>(njMp.data()), njMp.size());
	const auto njMpDecoded = MsgPack::DecodeToJson(njMpStr);
	OBS_CHECK(njMpDecoded.has_value());
	OBS_CHECK(nlohmann::json::parse(*njMpDecoded) == origNj);
#endif
}

std::string RunProtocolExportBinary()
{
#ifndef OBS_WS_PROTOCOL_EXPORT_BIN
	OBS_CHECK(false && "OBS_WS_PROTOCOL_EXPORT_BIN must be defined");
	return {};
#else
	const std::string cmd = std::string("\"") + OBS_WS_PROTOCOL_EXPORT_BIN + "\" --rpc-version 1";
#ifdef _WIN32
	FILE *pipe = _popen(cmd.c_str(), "rb");
#else
	FILE *pipe = popen(cmd.c_str(), "r");
#endif
	OBS_CHECK(pipe != nullptr);
	std::string out;
	char buf[16384];
	while (const size_t n = std::fread(buf, 1, sizeof(buf), pipe)) {
		out.append(buf, n);
	}
	OBS_CHECK(std::ferror(pipe) == 0);
#ifdef _WIN32
	const int rc = _pclose(pipe);
	OBS_CHECK(rc == 0);
#else
	const int status = pclose(pipe);
	OBS_CHECK(status != -1 && WIFEXITED(status) && WEXITSTATUS(status) == 0);
#endif
	return out;
#endif
}

} // namespace ObsWebSocket::ProtocolTest
