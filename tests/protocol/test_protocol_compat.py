import copy
import unittest

from protocol_compat import compare


class CompatibilityTest(unittest.TestCase):
    def setUp(self):
        self.base = dict(
            requests=[dict(requestType="GetInputMute", requestFields=[
                dict(valueName="inputUuid", valueType="String", valueOptional=True),
            ], responseFields=[dict(valueName="inputMuted", valueType="Boolean")]),
                dict(requestType="SetVolume", requestFields=[
                    dict(valueName="level", valueType="Number", valueOptional=False,
                         valueRestrictions=">= 0, <= 1")], responseFields=[])],
            events=[dict(eventType="VolumeChanged", eventSubscription="Inputs",
                         dataFields=[dict(valueName="level", valueType="Number",
                                          valueRestrictions=">= 0, <= 1")])],
            enums=[dict(enumType="RequestStatus", enumIdentifiers=[
                dict(enumIdentifier="Success", enumValue=100)])],
        )
        self.new = copy.deepcopy(self.base)
        self.req, self.volume = self.new["requests"]
        self.event = self.new["events"][0]

    def diagnostics(self):
        return "\n".join(compare(self.base, self.new))

    def test_removed_or_renamed(self):
        self.req["responseFields"][0]["valueName"] = "muted"
        self.assertIn("GetInputMute.response.inputMuted: removed. Possible rename to 'muted'. Preserve", self.diagnostics())
        self.req["responseFields"].clear()
        self.assertIn("GetInputMute.response.inputMuted: removed.", self.diagnostics())

    def test_required(self):
        self.req["requestFields"][0]["valueOptional"] = False
        self.assertIn("GetInputMute.request.inputUuid: optional -> required", self.diagnostics())
        self.req["requestFields"].append(dict(valueName="extra", valueType="String", valueOptional=False))
        self.assertIn("GetInputMute.request.extra: new required field", self.diagnostics())

    def test_type(self):
        self.req["responseFields"][0]["valueType"] = "String"
        self.assertIn("GetInputMute.response.inputMuted: type Boolean -> String", self.diagnostics())

    def test_input_narrowing(self):
        for restriction in ("> 0, <= 1", ">= 0, <= 0.75", ">= 0, < 1", "custom rule"):
            with self.subTest(restriction=restriction):
                self.volume["requestFields"][0]["valueRestrictions"] = restriction
                self.assertIn("SetVolume.request.level: constraints", self.diagnostics())

    def test_output_widening(self):
        self.event["dataFields"][0]["valueRestrictions"] = None
        self.assertIn("VolumeChanged.event.level: constraints", self.diagnostics())

    def test_compatible(self):
        self.req["requestFields"].append(dict(valueName="extra", valueType="String", valueOptional=True))
        self.req["responseFields"].append(dict(valueName="more", valueType="Boolean"))
        self.volume["requestFields"][0].update(valueOptional=True, valueRestrictions=">= -1, <= 1.0")
        self.event["dataFields"][0]["valueRestrictions"] = ">= 0, <= 0.5"
        self.new["requests"].append(dict(requestType="New", requestFields=[], responseFields=[]))
        self.req["description"] = "New description"
        self.assertEqual(self.diagnostics(), "")

    def test_removed_request_event_enum(self):
        self.new["requests"].pop()
        self.event["eventSubscription"] = "General"
        self.new["enums"][0]["enumIdentifiers"][0]["enumValue"] = 101
        for message in ("SetVolume: removed", "VolumeChanged.eventSubscription", "RequestStatus.Success"):
            self.assertIn(message, self.diagnostics())

    def test_invalid_fixtures(self):
        self.req["requestFields"] *= 2
        with self.assertRaisesRegex(ValueError, "duplicate"):
            self.diagnostics()
        self.req["requestFields"].pop()
        self.req["requestFields"][0]["valueOptional"] = "false"
        with self.assertRaisesRegex(ValueError, "valueOptional"):
            self.diagnostics()

    def test_numeric_endpoint_direction(self):
        field = self.volume["requestFields"][0]
        for rule in (">= 0, <= 1", ">= -0.5, <= 1.0", ">= 0, > -1, < 2"):
            field["valueRestrictions"] = rule
            self.assertEqual(self.diagnostics(), "")
        for rule in (">= 0, > 0, <= 1", ">= 0, <= 1, < 1"):
            field["valueRestrictions"] = rule
            self.assertIn("SetVolume.request.level", self.diagnostics())

    def test_presence_in_both_directions(self):
        self.req["responseFields"][0]["valueOptional"] = True
        self.event["dataFields"][0]["valueOptional"] = True
        errors = self.diagnostics()
        self.assertIn("GetInputMute.response.inputMuted: required -> optional", errors)
        self.assertIn("VolumeChanged.event.level: required -> optional", errors)

    def test_corrupt_contract_cannot_pass_as_compatible(self):
        for field, attr, invalid in (
            (self.req["responseFields"][0], "valueOptional", "false"),
            (self.volume["requestFields"][0], "valueRestrictions", 0),
            (self.volume["requestFields"][0], "valueRestrictions", "> 1, <= 1"),
            (self.event, "eventSubscription", None),
            (self.new["enums"][0]["enumIdentifiers"][0], "enumValue", True),
        ):
            saved = dict(field)
            field[attr] = invalid
            with self.subTest(attr=attr, invalid=invalid), self.assertRaisesRegex(ValueError, attr):
                self.diagnostics()
            field.clear()
            field.update(saved)


if __name__ == "__main__":
    unittest.main()
