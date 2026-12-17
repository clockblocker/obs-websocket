#pragma once

#include <functional>
#include <memory>
#include <string>

#include <websocketpp/config/asio_no_tls.hpp>

namespace websocketpp {

using connection_hdl = std::weak_ptr<void>;

namespace lib {
struct error_code {
	int val = 0;
	explicit operator bool() const { return val != 0; }
	std::string message() const { return {}; }
};
} // namespace lib

namespace frame {
namespace opcode {
enum value { text = 1, binary = 2 };
} // namespace opcode
} // namespace frame

template <class Config>
class server {
public:
	struct message_type {
		std::string payload;
		frame::opcode::value opcode = frame::opcode::text;
		const std::string &get_payload() const { return payload; }
		frame::opcode::value get_opcode() const { return opcode; }
	};
	using message_ptr = std::shared_ptr<message_type>;

	bool listening = false;
	std::function<void(const std::string &, frame::opcode::value)> on_send;

	bool is_listening() const { return listening; }
	void send(connection_hdl, const std::string &msg, frame::opcode::value op, lib::error_code &ec)
	{
		ec.val = 0;
		if (on_send)
			on_send(msg, op);
	}
	void send(connection_hdl, const void *buf, size_t len, frame::opcode::value op, lib::error_code &ec)
	{
		ec.val = 0;
		if (on_send)
			on_send(std::string(static_cast<const char *>(buf), len), op);
	}
};

} // namespace websocketpp
