#include "protocol_test_support.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <string>

#include <rfl/Generic.hpp>
#include <rfl/json/read.hpp>

namespace ObsWebSocket::ProtocolTest {

namespace {

void CheckExactSetEquality(const char *kind, const std::set<std::string> &verified, const std::set<std::string> &exported)
{
	if (verified == exported)
		return;

	for (const auto &name : exported) {
		if (!verified.count(name))
			std::fprintf(stderr, "COVERAGE GAP (%s): present in exported protocol.json but missing from partitioned tests: %s\n",
				     kind, name.c_str());
	}
	for (const auto &name : verified) {
		if (!exported.count(name))
			std::fprintf(stderr, "COVERAGE EXTRA (%s): present in partitioned tests but missing from exported protocol.json: %s\n",
				     kind, name.c_str());
	}
	std::abort();
}

} // namespace

void RunCatalogParityTests(const EnumCoverage &enums, const CategoryCoverage &coverage)
{
	const std::string exported = RunProtocolExportBinary();
#ifdef OBS_WS_PROTOCOL_JSON_PATH
	const std::string committed = ReadWholeFile(OBS_WS_PROTOCOL_JSON_PATH);
	if (exported != committed) {
		std::fprintf(stderr, "protocol.json mismatch! exported=%zu bytes, committed=%zu bytes\n",
			     exported.size(), committed.size());
		size_t firstDiff = 0;
		const size_t n = std::min(exported.size(), committed.size());
		while (firstDiff < n && exported[firstDiff] == committed[firstDiff])
			++firstDiff;
		std::fprintf(stderr, "First differing byte at offset %zu\n", firstDiff);
		std::abort();
	}
#endif

	const auto parsed = rfl::json::read<rfl::Generic::Object>(exported);
	OBS_CHECK(parsed.has_value());
	const auto enumsRes = parsed->get("enums");
	const auto reqsRes = parsed->get("requests");
	const auto eventsRes = parsed->get("events");
	OBS_CHECK(enumsRes.has_value() && reqsRes.has_value() && eventsRes.has_value());

	// Enum coverage matches exported catalog
	const auto enumsArr = enumsRes->to_array();
	OBS_CHECK(enumsArr.has_value());
	OBS_CHECK(enums.enumCount > 0 && enumsArr->size() == enums.enumCount);
	size_t totalEnumIds = 0;
	for (const auto &e : *enumsArr) {
		const auto eObj = e.to_object();
		OBS_CHECK(eObj.has_value());
		const auto ids = eObj->get("enumIdentifiers");
		OBS_CHECK(ids.has_value());
		const auto idsArr = ids->to_array();
		OBS_CHECK(idsArr.has_value());
		totalEnumIds += idsArr->size();
	}
	OBS_CHECK(enums.identifierCount > 0 && totalEnumIds == enums.identifierCount);

	// Partitioned request test coverage matches every exported published request with zero duplicates
	const auto reqsArr = reqsRes->to_array();
	OBS_CHECK(reqsArr.has_value() && !reqsArr->empty());
	std::set<std::string> exportedReqs;
	for (const auto &r : *reqsArr) {
		const auto rObj = r.to_object();
		OBS_CHECK(rObj.has_value());
		const auto name = rObj->get("requestType");
		OBS_CHECK(name.has_value());
		const auto nameStr = name->to_string();
		OBS_CHECK(nameStr.has_value());
		OBS_CHECK(exportedReqs.insert(*nameStr).second);
	}
	const std::set<std::string> verifiedReqs(coverage.publishedRequests.begin(), coverage.publishedRequests.end());
	OBS_CHECK(verifiedReqs.size() == coverage.publishedRequests.size());
	CheckExactSetEquality("published requests", verifiedReqs, exportedReqs);

	// Private procedures are verified, non-empty, unique, and intentionally excluded from protocol.json
	const std::set<std::string> verifiedPriv(coverage.privateRequests.begin(), coverage.privateRequests.end());
	OBS_CHECK(!verifiedPriv.empty() && verifiedPriv.size() == coverage.privateRequests.size());
	for (const auto &privName : verifiedPriv) {
		OBS_CHECK(!exportedReqs.count(privName));
	}

	// Partitioned event test coverage matches every exported event with zero duplicates
	const auto eventsArr = eventsRes->to_array();
	OBS_CHECK(eventsArr.has_value() && !eventsArr->empty());
	std::set<std::string> exportedEvents;
	for (const auto &ev : *eventsArr) {
		const auto evObj = ev.to_object();
		OBS_CHECK(evObj.has_value());
		const auto name = evObj->get("eventType");
		OBS_CHECK(name.has_value());
		const auto nameStr = name->to_string();
		OBS_CHECK(nameStr.has_value());
		OBS_CHECK(exportedEvents.insert(*nameStr).second);
	}
	const std::set<std::string> verifiedEvents(coverage.events.begin(), coverage.events.end());
	OBS_CHECK(verifiedEvents.size() == coverage.events.size());
	CheckExactSetEquality("events", verifiedEvents, exportedEvents);
}

} // namespace ObsWebSocket::ProtocolTest
