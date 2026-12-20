#!/usr/bin/env python3
"""Compare the published OBS protocol with a freshly exported candidate."""
import argparse
from decimal import Decimal
import json
from pathlib import Path
import re
import sys


def index(values, key, path):
    if not isinstance(values, list):
        raise ValueError(f"{path}: expected an array")
    result = {}
    for value in values:
        name = value[key]
        if not isinstance(name, str) or not name or name in result:
            raise ValueError(f"{path}: empty or duplicate {key} {name!r}")
        result[name] = value
    return result


def bounds(value):
    """The catalog currently uses inclusive numeric ranges. Also accept open bounds."""
    lower = (Decimal("-Infinity"), False)
    upper = (Decimal("Infinity"), False)
    if value:
        for predicate in value.split(","):
            match = re.fullmatch(r"\s*([<>]=?)\s*(-?\d+(?:\.\d+)?)\s*", predicate)
            if not match:
                return None
            op, number = match.groups()
            n = Decimal(number)
            if op[0] == ">":
                lower = max(lower, (n, op == ">"))
            else:
                upper = min(upper, (n, op == "<="))
    if lower[0] > upper[0] or (lower[0] == upper[0] and (lower[1] or not upper[1])):
        raise ValueError(f"empty interval {value!r}")
    return lower, upper


def incompatible(previous, current, is_input):
    # Old clients send requests. The server sends responses and events.
    # Require the receiver to accept the entire previous sender domain.
    sent, accepted = (previous, current) if is_input else (current, previous)
    if sent == accepted:
        return False
    a, b = bounds(sent), bounds(accepted)
    if a is None or b is None:
        return True  # Unknown grammar needs a human decision.
    return a[0] < b[0] or a[1] > b[1]


def fields(before, after, key, path):
    old = index(before[key], "valueName", path)
    new = index(after[key], "valueName", path)
    is_input = key == "requestFields"
    extra = new.keys() - old.keys()
    for name, field in old.items():
        location = f"{path}.{name}"
        if name not in new:
            additions = sorted(k for k in extra if new[k]["valueType"] == field["valueType"])
            hint = f" Possible rename to {additions[0]!r}." if len(additions) == 1 else ""
            yield f"{location}: removed.{hint} Preserve the original wire name with field metadata."
            continue
        next_field = new[name]
        a, b = field["valueType"], next_field["valueType"]
        if a != b:
            yield f"{location}: type {a} -> {b}. Keep {a} or introduce a separate field."
        if is_input and field["valueOptional"] and not next_field["valueOptional"]:
            yield f"{location}: optional -> required. Accept omitted values or supply a default."
        if not is_input and not field.get("valueOptional") and next_field.get("valueOptional"):
            yield f"{location}: required -> optional. Keep emitting the field for existing clients."
        a, b = field.get("valueRestrictions"), next_field.get("valueRestrictions")
        if incompatible(a, b, is_input):
            rule = "accept previous inputs" if is_input else "preserve previous output bounds"
            yield f"{location}: constraints {a!r} -> {b!r}. Restore the old contract or verify changes that {rule}."
    if is_input:
        for name in sorted(extra):
            if not new[name]["valueOptional"]:
                yield f"{path}.{name}: new required field. Make it optional for existing callers."


def validate(model):
    for group, key, arrays in (
        ("requests", "requestType", ("requestFields", "responseFields")),
        ("events", "eventType", ("dataFields",)),
        ("enums", "enumType", ("enumIdentifiers",)),
    ):
        for name, entry in index(model[group], key, group).items():
            if group == "events":
                subscription = entry.get("eventSubscription")
                if not isinstance(subscription, str) or not subscription:
                    raise ValueError(f"{name}: invalid eventSubscription")
            for array in arrays:
                enum = array == "enumIdentifiers"
                members = index(entry[array], "enumIdentifier" if enum else "valueName", name)
                for member, field in members.items():
                    path = f"{name}.{array}.{member}"
                    if enum:
                        # OBS uses both literal integers and published expressions such as "(1 << 2)".
                        value = field.get("enumValue")
                        if type(value) is not int and not (isinstance(value, str) and value):
                            raise ValueError(f"{path}: invalid enumValue")
                        continue
                    if not isinstance(field.get("valueType"), str) or not field["valueType"]:
                        raise ValueError(f"{path}: invalid valueType")
                    if array == "requestFields" or "valueOptional" in field:
                        if type(field.get("valueOptional")) is not bool:
                            raise ValueError(f"{path}: invalid valueOptional")
                    restriction = field.get("valueRestrictions")
                    if restriction is not None and not isinstance(restriction, str):
                        raise ValueError(f"{path}: invalid valueRestrictions")
                    try:
                        bounds(restriction)
                    except ValueError as error:
                        raise ValueError(f"{path}: invalid valueRestrictions, {error}") from error


def compare(before, after):
    validate(before)
    validate(after)
    for group, key in (("requests", "requestType"), ("events", "eventType"), ("enums", "enumType")):
        old, new = index(before[group], key, group), index(after[group], key, group)
        for name, previous in old.items():
            if name not in new:
                yield f"{name}: removed from {group}. Retain the old name or introduce a versioned replacement."
                continue
            current = new[name]
            if group == "requests":
                yield from fields(previous, current, "requestFields", name + ".request")
                yield from fields(previous, current, "responseFields", name + ".response")
            elif group == "events":
                if previous.get("eventSubscription") != current.get("eventSubscription"):
                    yield f"{name}.eventSubscription: changed. Keep existing subscribers receiving this event."
                yield from fields(previous, current, "dataFields", name + ".event")
            else:
                ids = index(current["enumIdentifiers"], "enumIdentifier", name)
                for item in previous["enumIdentifiers"]:
                    ident = item["enumIdentifier"]
                    if ident not in ids or ids[ident].get("enumValue") != item.get("enumValue"):
                        yield f"{name}.{ident}: removed or renumbered. Preserve the published identifier and value."


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("candidate", type=Path)
    args = parser.parse_args()
    try:
        problems = list(compare(*(json.loads(p.read_text(encoding="utf-8"))
                                  for p in (args.baseline, args.candidate))))
    except (OSError, ValueError, KeyError, TypeError, AttributeError) as error:
        print(f"Invalid protocol catalog: {error}", file=sys.stderr)
        return 2
    for problem in problems:
        print(problem, file=sys.stderr)
    print(f"OBS protocol compatibility: {len(problems)} potential breaking change(s)")
    return int(bool(problems))


if __name__ == "__main__":
    sys.exit(main())
