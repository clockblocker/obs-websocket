#include <string>

#include <rfl.hpp>
#include <rfl/json.hpp>

struct SmokePayload {
	std::string name;
	int version;
};

int main()
{
	const SmokePayload original{"obs-websocket", 5};
	const std::string wire = rfl::json::write(original);
	const auto fromWire = rfl::json::read<SmokePayload>(wire);
	return fromWire && fromWire->name == original.name && fromWire->version == original.version ? 0 : 1;
}
