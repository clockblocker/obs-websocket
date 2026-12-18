/*
obs-websocket
Copyright (C) 2016-2021 Stephane Lepin <stephane.lepin@gmail.com>
Copyright (C) 2020-2021 Kyle Manning <tt2468@gmail.com>

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program. If not, see <https://www.gnu.org/licenses/>
*/

#include "MsgPack.h"

#include <bit>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
#include <string_view>

namespace ObsWebSocket::Protocol::MsgPack {

namespace {

// ============================================================================
// Helpers: JSON string escaping & UTF-8 validation
// ============================================================================

inline void append_json_escaped_string(std::string &out, std::string_view s)
{
	out.push_back('"');
	static constexpr char kHex[] = "0123456789abcdef";
	for (unsigned char c : s) {
		switch (c) {
		case '"':
			out.append("\\\"");
			break;
		case '\\':
			out.append("\\\\");
			break;
		case '\b':
			out.append("\\b");
			break;
		case '\f':
			out.append("\\f");
			break;
		case '\n':
			out.append("\\n");
			break;
		case '\r':
			out.append("\\r");
			break;
		case '\t':
			out.append("\\t");
			break;
		default:
			if (c < 0x20) {
				out.append("\\u00");
				out.push_back(kHex[(c >> 4) & 0x0F]);
				out.push_back(kHex[c & 0x0F]);
			} else {
				out.push_back(static_cast<char>(c));
			}
			break;
		}
	}
	out.push_back('"');
}

inline bool is_valid_utf8(std::string_view s) noexcept
{
	const auto *p = reinterpret_cast<const uint8_t *>(s.data());
	const size_t n = s.size();
	size_t i = 0;
	while (i < n) {
		const uint8_t b0 = p[i];
		if (b0 < 0x80) {
			++i;
		} else if ((b0 & 0xE0) == 0xC0) {
			if (i + 1 >= n)
				return false;
			const uint8_t b1 = p[i + 1];
			if ((b1 & 0xC0) != 0x80)
				return false;
			const uint32_t cp = ((b0 & 0x1FU) << 6) | (b1 & 0x3FU);
			if (cp < 0x80)
				return false;
			i += 2;
		} else if ((b0 & 0xF0) == 0xE0) {
			if (i + 2 >= n)
				return false;
			const uint8_t b1 = p[i + 1];
			const uint8_t b2 = p[i + 2];
			if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80)
				return false;
			const uint32_t cp = ((b0 & 0x0FU) << 12) | ((b1 & 0x3FU) << 6) | (b2 & 0x3FU);
			if (cp < 0x800 || (cp >= 0xD800 && cp <= 0xDFFF))
				return false;
			i += 3;
		} else if ((b0 & 0xF8) == 0xF0) {
			if (i + 3 >= n)
				return false;
			const uint8_t b1 = p[i + 1];
			const uint8_t b2 = p[i + 2];
			const uint8_t b3 = p[i + 3];
			if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80 || (b3 & 0xC0) != 0x80)
				return false;
			const uint32_t cp = ((b0 & 0x07U) << 18) | ((b1 & 0x3FU) << 12) | ((b2 & 0x3FU) << 6) | (b3 & 0x3FU);
			if (cp < 0x10000 || cp > 0x10FFFF)
				return false;
			i += 4;
		} else {
			return false;
		}
	}
	return true;
}

inline void append_int64(std::string &out, int64_t v)
{
	char buf[32];
	auto [ptr, ec] = std::to_chars(buf, buf + sizeof(buf), v);
	if (ec == std::errc{})
		out.append(buf, static_cast<size_t>(ptr - buf));
}

inline void append_uint64(std::string &out, uint64_t v)
{
	char buf[32];
	auto [ptr, ec] = std::to_chars(buf, buf + sizeof(buf), v);
	if (ec == std::errc{})
		out.append(buf, static_cast<size_t>(ptr - buf));
}

inline bool append_double(std::string &out, double v)
{
	if (!std::isfinite(v))
		return false;
	char buf[64];
	auto [ptr, ec] = std::to_chars(buf, buf + sizeof(buf), v);
	if (ec != std::errc{})
		return false;
	const std::string_view sv(buf, static_cast<size_t>(ptr - buf));
	out.append(sv);
	// Preserve float distinction if it has neither decimal point nor exponent (e.g. 0.0 -> "0.0")
	if (sv.find('.') == std::string_view::npos && sv.find('e') == std::string_view::npos &&
	    sv.find('E') == std::string_view::npos) {
		out.append(".0");
	}
	return true;
}

// ============================================================================
// Streaming MsgPack -> JSON decoder
// ============================================================================

struct MsgPackDecoder {
	const uint8_t *cur;
	const uint8_t *end;
	int maxDepth;
	std::string out;

	size_t remaining() const noexcept { return static_cast<size_t>(end - cur); }

	bool read_u8(uint8_t &v) noexcept
	{
		if (remaining() < 1)
			return false;
		v = *cur++;
		return true;
	}

	bool read_be16(uint16_t &v) noexcept
	{
		if (remaining() < 2)
			return false;
		v = static_cast<uint16_t>((uint16_t(cur[0]) << 8) | uint16_t(cur[1]));
		cur += 2;
		return true;
	}

	bool read_be32(uint32_t &v) noexcept
	{
		if (remaining() < 4)
			return false;
		v = (uint32_t(cur[0]) << 24) | (uint32_t(cur[1]) << 16) | (uint32_t(cur[2]) << 8) | uint32_t(cur[3]);
		cur += 4;
		return true;
	}

	bool read_be64(uint64_t &v) noexcept
	{
		if (remaining() < 8)
			return false;
		v = (uint64_t(cur[0]) << 56) | (uint64_t(cur[1]) << 48) | (uint64_t(cur[2]) << 40) | (uint64_t(cur[3]) << 32) |
		    (uint64_t(cur[4]) << 24) | (uint64_t(cur[5]) << 16) | (uint64_t(cur[6]) << 8) | uint64_t(cur[7]);
		cur += 8;
		return true;
	}

	rfl::Result<rfl::Nothing> decode_string_payload(size_t len)
	{
		if (remaining() < len)
			return rfl::error("Unexpected end of MessagePack string payload.");
		const std::string_view sv(reinterpret_cast<const char *>(cur), len);
		cur += len;
		if (!is_valid_utf8(sv))
			return rfl::error("Invalid UTF-8 in MessagePack string.");
		append_json_escaped_string(out, sv);
		return rfl::Nothing{};
	}

	rfl::Result<rfl::Nothing> decode_key()
	{
		uint8_t tag = 0;
		if (!read_u8(tag))
			return rfl::error("Unexpected end of MessagePack map key.");
		if ((tag & 0xE0) == 0xA0) {
			return decode_string_payload(tag & 0x1F);
		} else if (tag == 0xD9) {
			uint8_t len = 0;
			if (!read_u8(len))
				return rfl::error("Truncated MessagePack str8 key length.");
			return decode_string_payload(len);
		} else if (tag == 0xDA) {
			uint16_t len = 0;
			if (!read_be16(len))
				return rfl::error("Truncated MessagePack str16 key length.");
			return decode_string_payload(len);
		} else if (tag == 0xDB) {
			uint32_t len = 0;
			if (!read_be32(len))
				return rfl::error("Truncated MessagePack str32 key length.");
			return decode_string_payload(len);
		}
		return rfl::error("MessagePack map key must be a string.");
	}

	rfl::Result<rfl::Nothing> decode_array(size_t count, int depth)
	{
		if (depth >= maxDepth)
			return rfl::error("MessagePack nesting depth exceeds maximum supported depth.");
		// Guard against malicious huge counts with tiny buffers (each element requires >= 1 byte).
		if (count > remaining())
			return rfl::error("MessagePack array length exceeds remaining buffer size.");
		out.push_back('[');
		for (size_t i = 0; i < count; ++i) {
			if (i > 0)
				out.push_back(',');
			auto r = decode_value(depth + 1);
			if (!r)
				return r;
		}
		out.push_back(']');
		return rfl::Nothing{};
	}

	rfl::Result<rfl::Nothing> decode_map(size_t count, int depth)
	{
		if (depth >= maxDepth)
			return rfl::error("MessagePack nesting depth exceeds maximum supported depth.");
		// Each map pair requires at least 2 bytes.
		if (count > remaining() / 2)
			return rfl::error("MessagePack map length exceeds remaining buffer size.");
		out.push_back('{');
		for (size_t i = 0; i < count; ++i) {
			if (i > 0)
				out.push_back(',');
			auto kr = decode_key();
			if (!kr)
				return kr;
			out.push_back(':');
			auto vr = decode_value(depth + 1);
			if (!vr)
				return vr;
		}
		out.push_back('}');
		return rfl::Nothing{};
	}

	rfl::Result<rfl::Nothing> decode_value(int depth)
	{
		uint8_t tag = 0;
		if (!read_u8(tag))
			return rfl::error("Unexpected end of MessagePack input.");

		// Positive fixint (0x00 .. 0x7f)
		if (tag <= 0x7F) {
			append_uint64(out, tag);
			return rfl::Nothing{};
		}
		// Fixmap (0x80 .. 0x8f)
		if ((tag & 0xF0) == 0x80)
			return decode_map(tag & 0x0F, depth);
		// Fixarray (0x90 .. 0x9f)
		if ((tag & 0xF0) == 0x90)
			return decode_array(tag & 0x0F, depth);
		// Fixstr (0xa0 .. 0xbf)
		if ((tag & 0xE0) == 0xA0)
			return decode_string_payload(tag & 0x1F);
		// Negative fixint (0xe0 .. 0xff)
		if (tag >= 0xE0) {
			append_int64(out, static_cast<int8_t>(tag));
			return rfl::Nothing{};
		}

		switch (tag) {
		case 0xC0: // nil
			out.append("null");
			return rfl::Nothing{};
		case 0xC2: // false
			out.append("false");
			return rfl::Nothing{};
		case 0xC3: // true
			out.append("true");
			return rfl::Nothing{};
		case 0xCA: { // float 32
			uint32_t bits = 0;
			if (!read_be32(bits))
				return rfl::error("Truncated MessagePack float32.");
			const float f = std::bit_cast<float>(bits);
			if (!append_double(out, static_cast<double>(f)))
				return rfl::error("Non-finite float32 in MessagePack.");
			return rfl::Nothing{};
		}
		case 0xCB: { // float 64
			uint64_t bits = 0;
			if (!read_be64(bits))
				return rfl::error("Truncated MessagePack float64.");
			const double d = std::bit_cast<double>(bits);
			if (!append_double(out, d))
				return rfl::error("Non-finite float64 in MessagePack.");
			return rfl::Nothing{};
		}
		case 0xCC: { // uint 8
			uint8_t v = 0;
			if (!read_u8(v))
				return rfl::error("Truncated MessagePack uint8.");
			append_uint64(out, v);
			return rfl::Nothing{};
		}
		case 0xCD: { // uint 16
			uint16_t v = 0;
			if (!read_be16(v))
				return rfl::error("Truncated MessagePack uint16.");
			append_uint64(out, v);
			return rfl::Nothing{};
		}
		case 0xCE: { // uint 32
			uint32_t v = 0;
			if (!read_be32(v))
				return rfl::error("Truncated MessagePack uint32.");
			append_uint64(out, v);
			return rfl::Nothing{};
		}
		case 0xCF: { // uint 64
			uint64_t v = 0;
			if (!read_be64(v))
				return rfl::error("Truncated MessagePack uint64.");
			append_uint64(out, v);
			return rfl::Nothing{};
		}
		case 0xD0: { // int 8
			uint8_t raw = 0;
			if (!read_u8(raw))
				return rfl::error("Truncated MessagePack int8.");
			append_int64(out, static_cast<int8_t>(raw));
			return rfl::Nothing{};
		}
		case 0xD1: { // int 16
			uint16_t raw = 0;
			if (!read_be16(raw))
				return rfl::error("Truncated MessagePack int16.");
			append_int64(out, static_cast<int16_t>(raw));
			return rfl::Nothing{};
		}
		case 0xD2: { // int 32
			uint32_t raw = 0;
			if (!read_be32(raw))
				return rfl::error("Truncated MessagePack int32.");
			append_int64(out, static_cast<int32_t>(raw));
			return rfl::Nothing{};
		}
		case 0xD3: { // int 64
			uint64_t raw = 0;
			if (!read_be64(raw))
				return rfl::error("Truncated MessagePack int64.");
			append_int64(out, static_cast<int64_t>(raw));
			return rfl::Nothing{};
		}
		case 0xD9: { // str 8
			uint8_t len = 0;
			if (!read_u8(len))
				return rfl::error("Truncated MessagePack str8 length.");
			return decode_string_payload(len);
		}
		case 0xDA: { // str 16
			uint16_t len = 0;
			if (!read_be16(len))
				return rfl::error("Truncated MessagePack str16 length.");
			return decode_string_payload(len);
		}
		case 0xDB: { // str 32
			uint32_t len = 0;
			if (!read_be32(len))
				return rfl::error("Truncated MessagePack str32 length.");
			return decode_string_payload(len);
		}
		case 0xDC: { // array 16
			uint16_t count = 0;
			if (!read_be16(count))
				return rfl::error("Truncated MessagePack array16 count.");
			return decode_array(count, depth);
		}
		case 0xDD: { // array 32
			uint32_t count = 0;
			if (!read_be32(count))
				return rfl::error("Truncated MessagePack array32 count.");
			return decode_array(count, depth);
		}
		case 0xDE: { // map 16
			uint16_t count = 0;
			if (!read_be16(count))
				return rfl::error("Truncated MessagePack map16 count.");
			return decode_map(count, depth);
		}
		case 0xDF: { // map 32
			uint32_t count = 0;
			if (!read_be32(count))
				return rfl::error("Truncated MessagePack map32 count.");
			return decode_map(count, depth);
		}
		default:
			return rfl::error("Unsupported or invalid MessagePack format byte.");
		}
	}
};

// ============================================================================
// Streaming JSON -> MsgPack encoder
// ============================================================================

inline void push_u8(std::string &out, uint8_t v)
{
	out.push_back(static_cast<char>(v));
}

inline void push_be16(std::string &out, uint16_t v)
{
	out.push_back(static_cast<char>((v >> 8) & 0xFF));
	out.push_back(static_cast<char>(v & 0xFF));
}

inline void push_be32(std::string &out, uint32_t v)
{
	out.push_back(static_cast<char>((v >> 24) & 0xFF));
	out.push_back(static_cast<char>((v >> 16) & 0xFF));
	out.push_back(static_cast<char>((v >> 8) & 0xFF));
	out.push_back(static_cast<char>(v & 0xFF));
}

inline void push_be64(std::string &out, uint64_t v)
{
	out.push_back(static_cast<char>((v >> 56) & 0xFF));
	out.push_back(static_cast<char>((v >> 48) & 0xFF));
	out.push_back(static_cast<char>((v >> 40) & 0xFF));
	out.push_back(static_cast<char>((v >> 32) & 0xFF));
	out.push_back(static_cast<char>((v >> 24) & 0xFF));
	out.push_back(static_cast<char>((v >> 16) & 0xFF));
	out.push_back(static_cast<char>((v >> 8) & 0xFF));
	out.push_back(static_cast<char>(v & 0xFF));
}

inline void write_msgpack_uint(std::string &out, uint64_t v)
{
	if (v <= 0x7F) {
		push_u8(out, static_cast<uint8_t>(v));
	} else if (v <= 0xFF) {
		push_u8(out, 0xCC);
		push_u8(out, static_cast<uint8_t>(v));
	} else if (v <= 0xFFFF) {
		push_u8(out, 0xCD);
		push_be16(out, static_cast<uint16_t>(v));
	} else if (v <= 0xFFFFFFFFULL) {
		push_u8(out, 0xCE);
		push_be32(out, static_cast<uint32_t>(v));
	} else {
		push_u8(out, 0xCF);
		push_be64(out, v);
	}
}

inline void write_msgpack_int(std::string &out, int64_t v)
{
	if (v >= 0) {
		write_msgpack_uint(out, static_cast<uint64_t>(v));
	} else if (v >= -32) {
		push_u8(out, static_cast<uint8_t>(static_cast<int8_t>(v)));
	} else if (v >= -128) {
		push_u8(out, 0xD0);
		push_u8(out, static_cast<uint8_t>(static_cast<int8_t>(v)));
	} else if (v >= -32768) {
		push_u8(out, 0xD1);
		push_be16(out, static_cast<uint16_t>(static_cast<int16_t>(v)));
	} else if (v >= std::numeric_limits<int32_t>::min()) {
		push_u8(out, 0xD2);
		push_be32(out, static_cast<uint32_t>(static_cast<int32_t>(v)));
	} else {
		push_u8(out, 0xD3);
		push_be64(out, static_cast<uint64_t>(v));
	}
}

inline void write_msgpack_double(std::string &out, double d)
{
	push_u8(out, 0xCB);
	push_be64(out, std::bit_cast<uint64_t>(d));
}

inline bool write_msgpack_str(std::string &out, std::string_view s)
{
	const size_t n = s.size();
	if (n <= 31) {
		push_u8(out, static_cast<uint8_t>(0xA0 | n));
	} else if (n <= 0xFF) {
		push_u8(out, 0xD9);
		push_u8(out, static_cast<uint8_t>(n));
	} else if (n <= 0xFFFF) {
		push_u8(out, 0xDA);
		push_be16(out, static_cast<uint16_t>(n));
	} else if (n <= 0xFFFFFFFFULL) {
		push_u8(out, 0xDB);
		push_be32(out, static_cast<uint32_t>(n));
	} else {
		return false;
	}
	out.append(s);
	return true;
}

inline void append_utf8_codepoint(std::string &s, uint32_t cp)
{
	if (cp <= 0x7F) {
		s.push_back(static_cast<char>(cp));
	} else if (cp <= 0x7FF) {
		s.push_back(static_cast<char>(0xC0 | (cp >> 6)));
		s.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
	} else if (cp <= 0xFFFF) {
		s.push_back(static_cast<char>(0xE0 | (cp >> 12)));
		s.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
		s.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
	} else {
		s.push_back(static_cast<char>(0xF0 | (cp >> 18)));
		s.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
		s.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
		s.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
	}
}

struct JsonToMsgPackEncoder {
	const char *cur;
	const char *end;
	int maxDepth;
	std::string out;

	void skip_ws() noexcept
	{
		while (cur < end && (*cur == ' ' || *cur == '\t' || *cur == '\n' || *cur == '\r'))
			++cur;
	}

	bool parse_hex4(uint16_t &val) noexcept
	{
		if (end - cur < 4)
			return false;
		uint16_t acc = 0;
		for (int i = 0; i < 4; ++i) {
			const char c = cur[i];
			uint16_t d = 0;
			if (c >= '0' && c <= '9')
				d = static_cast<uint16_t>(c - '0');
			else if (c >= 'a' && c <= 'f')
				d = static_cast<uint16_t>(c - 'a' + 10);
			else if (c >= 'A' && c <= 'F')
				d = static_cast<uint16_t>(c - 'A' + 10);
			else
				return false;
			acc = static_cast<uint16_t>((acc << 4) | d);
		}
		cur += 4;
		val = acc;
		return true;
	}

	rfl::Result<std::string> parse_json_string()
	{
		if (cur >= end || *cur != '"')
			return rfl::error("Expected '\"' at start of JSON string.");
		++cur;
		std::string s;
		while (cur < end) {
			const unsigned char c = static_cast<unsigned char>(*cur++);
			if (c == '"') {
				if (!is_valid_utf8(s))
					return rfl::error("Invalid UTF-8 sequence in JSON string.");
				return s;
			}
			if (c < 0x20)
				return rfl::error("Unescaped control character in JSON string.");
			if (c == '\\') {
				if (cur >= end)
					return rfl::error("Truncated escape sequence in JSON string.");
				const char esc = *cur++;
				switch (esc) {
				case '"':
					s.push_back('"');
					break;
				case '\\':
					s.push_back('\\');
					break;
				case '/':
					s.push_back('/');
					break;
				case 'b':
					s.push_back('\b');
					break;
				case 'f':
					s.push_back('\f');
					break;
				case 'n':
					s.push_back('\n');
					break;
				case 'r':
					s.push_back('\r');
					break;
				case 't':
					s.push_back('\t');
					break;
				case 'u': {
					uint16_t u1 = 0;
					if (!parse_hex4(u1))
						return rfl::error("Invalid \\uXXXX escape in JSON string.");
					uint32_t cp = u1;
					if (u1 >= 0xD800 && u1 <= 0xDBFF) {
						if (end - cur < 2 || cur[0] != '\\' || cur[1] != 'u')
							return rfl::error("Lone high surrogate in JSON string.");
						cur += 2;
						uint16_t u2 = 0;
						if (!parse_hex4(u2) || u2 < 0xDC00 || u2 > 0xDFFF)
							return rfl::error("Invalid low surrogate in JSON string.");
						cp = 0x10000U + ((uint32_t(u1 - 0xD800U) << 10) | uint32_t(u2 - 0xDC00U));
					} else if (u1 >= 0xDC00 && u1 <= 0xDFFF) {
						return rfl::error("Lone low surrogate in JSON string.");
					}
					append_utf8_codepoint(s, cp);
					break;
				}
				default:
					return rfl::error("Invalid escape character in JSON string.");
				}
			} else {
				s.push_back(static_cast<char>(c));
			}
		}
		return rfl::error("Unterminated JSON string.");
	}

	rfl::Result<rfl::Nothing> encode_number()
	{
		const char *start = cur;
		bool isFloat = false;
		bool isNeg = false;
		if (cur < end && *cur == '-') {
			isNeg = true;
			++cur;
		}
		if (cur >= end)
			return rfl::error("Invalid JSON number.");
		if (*cur == '0') {
			++cur;
			if (cur < end && *cur >= '0' && *cur <= '9')
				return rfl::error("Leading zero in JSON number.");
		} else if (*cur >= '1' && *cur <= '9') {
			while (cur < end && *cur >= '0' && *cur <= '9')
				++cur;
		} else {
			return rfl::error("Invalid JSON number.");
		}
		if (cur < end && *cur == '.') {
			isFloat = true;
			++cur;
			if (cur >= end || *cur < '0' || *cur > '9')
				return rfl::error("Invalid fractional part in JSON number.");
			while (cur < end && *cur >= '0' && *cur <= '9')
				++cur;
		}
		if (cur < end && (*cur == 'e' || *cur == 'E')) {
			isFloat = true;
			++cur;
			if (cur < end && (*cur == '+' || *cur == '-'))
				++cur;
			if (cur >= end || *cur < '0' || *cur > '9')
				return rfl::error("Invalid exponent in JSON number.");
			while (cur < end && *cur >= '0' && *cur <= '9')
				++cur;
		}

		if (!isFloat) {
			if (isNeg) {
				int64_t v = 0;
				auto [ptr, ec] = std::from_chars(start, cur, v);
				if (ec == std::errc{} && ptr == cur) {
					write_msgpack_int(out, v);
					return rfl::Nothing{};
				}
			} else {
				uint64_t v = 0;
				auto [ptr, ec] = std::from_chars(start, cur, v);
				if (ec == std::errc{} && ptr == cur) {
					write_msgpack_uint(out, v);
					return rfl::Nothing{};
				}
			}
		}

		double d = 0.0;
		auto [ptr, ec] = std::from_chars(start, cur, d);
		if (ec != std::errc{} || ptr != cur || !std::isfinite(d))
			return rfl::error("Out-of-range or non-finite JSON number.");
		write_msgpack_double(out, d);
		return rfl::Nothing{};
	}

	rfl::Result<rfl::Nothing> encode_array(int depth)
	{
		if (depth >= maxDepth)
			return rfl::error("JSON nesting depth exceeds maximum supported depth.");
		++cur; // consume '['
		skip_ws();
		if (cur < end && *cur == ']') {
			++cur;
			push_u8(out, 0x90); // empty fixarray
			return rfl::Nothing{};
		}

		// Reserve 5-byte max header (0xDD + 4-byte BE length) and patch or compact after encoding elements.
		const size_t headerPos = out.size();
		out.append(5, '\0');
		uint32_t count = 0;

		while (true) {
			auto r = encode_value(depth + 1);
			if (!r)
				return r;
			++count;
			skip_ws();
			if (cur >= end)
				return rfl::error("Unterminated JSON array.");
			if (*cur == ']') {
				++cur;
				break;
			}
			if (*cur != ',')
				return rfl::error("Expected ',' or ']' in JSON array.");
			++cur;
		}

		patch_container_header(headerPos, count, 0x90, 0xDC, 0xDD);
		return rfl::Nothing{};
	}

	rfl::Result<rfl::Nothing> encode_object(int depth)
	{
		if (depth >= maxDepth)
			return rfl::error("JSON nesting depth exceeds maximum supported depth.");
		++cur; // consume '{'
		skip_ws();
		if (cur < end && *cur == '}') {
			++cur;
			push_u8(out, 0x80); // empty fixmap
			return rfl::Nothing{};
		}

		const size_t headerPos = out.size();
		out.append(5, '\0');
		uint32_t count = 0;

		while (true) {
			skip_ws();
			auto key = parse_json_string();
			if (!key)
				return rfl::error(key.error());
			if (!write_msgpack_str(out, *key))
				return rfl::error("JSON object key exceeds MessagePack maximum string length.");
			skip_ws();
			if (cur >= end || *cur != ':')
				return rfl::error("Expected ':' after JSON object key.");
			++cur;
			auto vr = encode_value(depth + 1);
			if (!vr)
				return vr;
			++count;
			skip_ws();
			if (cur >= end)
				return rfl::error("Unterminated JSON object.");
			if (*cur == '}') {
				++cur;
				break;
			}
			if (*cur != ',')
				return rfl::error("Expected ',' or '}' in JSON object.");
			++cur;
		}

		patch_container_header(headerPos, count, 0x80, 0xDE, 0xDF);
		return rfl::Nothing{};
	}

	void patch_container_header(size_t headerPos, uint32_t count, uint8_t fixTag, uint8_t tag16, uint8_t tag32)
	{
		if (count <= 15) {
			out[headerPos] = static_cast<char>(fixTag | count);
			out.erase(headerPos + 1, 4);
		} else if (count <= 0xFFFF) {
			out[headerPos] = static_cast<char>(tag16);
			out[headerPos + 1] = static_cast<char>((count >> 8) & 0xFF);
			out[headerPos + 2] = static_cast<char>(count & 0xFF);
			out.erase(headerPos + 3, 2);
		} else {
			out[headerPos] = static_cast<char>(tag32);
			out[headerPos + 1] = static_cast<char>((count >> 24) & 0xFF);
			out[headerPos + 2] = static_cast<char>((count >> 16) & 0xFF);
			out[headerPos + 3] = static_cast<char>((count >> 8) & 0xFF);
			out[headerPos + 4] = static_cast<char>(count & 0xFF);
		}
	}

	rfl::Result<rfl::Nothing> encode_value(int depth)
	{
		skip_ws();
		if (cur >= end)
			return rfl::error("Unexpected end of JSON input.");

		switch (*cur) {
		case '{':
			return encode_object(depth);
		case '[':
			return encode_array(depth);
		case '"': {
			auto s = parse_json_string();
			if (!s)
				return rfl::error(s.error());
			if (!write_msgpack_str(out, *s))
				return rfl::error("JSON string exceeds MessagePack maximum string length.");
			return rfl::Nothing{};
		}
		case 't':
			if (end - cur >= 4 && std::memcmp(cur, "true", 4) == 0) {
				cur += 4;
				push_u8(out, 0xC3);
				return rfl::Nothing{};
			}
			return rfl::error("Invalid JSON literal.");
		case 'f':
			if (end - cur >= 5 && std::memcmp(cur, "false", 5) == 0) {
				cur += 5;
				push_u8(out, 0xC2);
				return rfl::Nothing{};
			}
			return rfl::error("Invalid JSON literal.");
		case 'n':
			if (end - cur >= 4 && std::memcmp(cur, "null", 4) == 0) {
				cur += 4;
				push_u8(out, 0xC0);
				return rfl::Nothing{};
			}
			return rfl::error("Invalid JSON literal.");
		default:
			if (*cur == '-' || (*cur >= '0' && *cur <= '9'))
				return encode_number();
			return rfl::error("Unexpected token in JSON input.");
		}
	}
};

} // namespace

rfl::Result<std::string> DecodeToJson(std::string_view msgpackBytes, int maxDepth)
{
	if (msgpackBytes.empty())
		return rfl::error("Empty MessagePack input.");

	MsgPackDecoder dec{
		.cur = reinterpret_cast<const uint8_t *>(msgpackBytes.data()),
		.end = reinterpret_cast<const uint8_t *>(msgpackBytes.data() + msgpackBytes.size()),
		.maxDepth = maxDepth,
		.out = {},
	};
	dec.out.reserve(msgpackBytes.size() * 2);

	auto r = dec.decode_value(0);
	if (!r)
		return rfl::error(r.error());
	if (dec.cur != dec.end)
		return rfl::error("Trailing bytes after MessagePack value.");
	return std::move(dec.out);
}

rfl::Result<std::string> EncodeFromJson(std::string_view jsonText, int maxDepth)
{
	JsonToMsgPackEncoder enc{
		.cur = jsonText.data(),
		.end = jsonText.data() + jsonText.size(),
		.maxDepth = maxDepth,
		.out = {},
	};
	enc.out.reserve(jsonText.size());

	auto r = enc.encode_value(0);
	if (!r)
		return rfl::error(r.error());
	enc.skip_ws();
	if (enc.cur != enc.end)
		return rfl::error("Trailing characters after JSON value.");
	return std::move(enc.out);
}

} // namespace ObsWebSocket::Protocol::MsgPack
