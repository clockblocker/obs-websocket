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

#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

#include "protocol/CatalogExporter.h"

namespace {

void print_usage(const char *argv0)
{
	std::cerr << "Usage: " << argv0 << " [--rpc-version <ver>] [-o <output.json>]\n";
}

} // namespace

int main(int argc, char **argv)
{
	std::string rpcVersion = "1";
	std::string outputPath;

	for (int i = 1; i < argc; ++i) {
		const std::string_view arg = argv[i];
		if ((arg == "-o" || arg == "--output") && i + 1 < argc) {
			outputPath = argv[++i];
		} else if (arg == "--rpc-version" && i + 1 < argc) {
			rpcVersion = argv[++i];
		} else if (arg == "-h" || arg == "--help") {
			print_usage(argv[0]);
			return 0;
		} else {
			std::cerr << "Unknown or incomplete option: " << arg << "\n";
			print_usage(argv[0]);
			return 2;
		}
	}

	const std::string json = ObsWebSocket::Protocol::CatalogExport::export_catalog_json(rpcVersion);

	if (outputPath.empty()) {
		std::cout << json;
		return 0;
	}

	std::ofstream out(outputPath, std::ios::binary | std::ios::trunc);
	if (!out) {
		std::cerr << "Failed to open output file: " << outputPath << "\n";
		return 1;
	}
	out.write(json.data(), static_cast<std::streamsize>(json.size()));
	if (!out) {
		std::cerr << "Failed to write output file: " << outputPath << "\n";
		return 1;
	}

	return 0;
}
