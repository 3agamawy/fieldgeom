---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# check_shape_schema.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/check_shape_schema.py](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py) · 197 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```python
"""Checks shape files against docs/specs/shape_v1.schema.json (docs/specs/STEPS_1_TO_7.md, marks
78 and 80).

    python tools/check_shape_schema.py <repository>

Every shape file of the repository and every good case must be valid. Every case of
tests/data/shape_cases/refused must be refused, and every case of refused_by_reader must be valid:
those hold a fault that only the reader can see (a reference that leads nowhere).

The check is written here, with the standard library alone, for the part of JSON Schema 2020-12
that the schema uses. A keyword it does not know stops it: the schema cannot say something that is
then not checked.
"""
```

> [!abstract]- Full source (197 lines)
> ```python
> """Checks shape files against docs/specs/shape_v1.schema.json (docs/specs/STEPS_1_TO_7.md, marks
> 78 and 80).
>
>     python tools/check_shape_schema.py <repository>
>
> Every shape file of the repository and every good case must be valid. Every case of
> tests/data/shape_cases/refused must be refused, and every case of refused_by_reader must be valid:
> those hold a fault that only the reader can see (a reference that leads nowhere).
>
> The check is written here, with the standard library alone, for the part of JSON Schema 2020-12
> that the schema uses. A keyword it does not know stops it: the schema cannot say something that is
> then not checked.
> """
>
> import glob
> import json
> import math
> import os
> import re
> import sys
>
> NOTES = {"$schema", "$id", "$defs", "$comment", "title", "description"}
>
>
> class NotJson(ValueError):
>     pass
>
>
> def strict_json(text):
>     """The text as JSON, as strictly as the engine reads it: no NaN, no number outside float64, no
>     name twice in one object."""
>
>     def constant(name):
>         raise NotJson(name + " is not JSON")
>
>     def number(text_of):
>         value = float(text_of)
>         if not math.isfinite(value):
>             raise NotJson(text_of + " is outside what a float64 holds")
>         return value
>
>     def members(pairs):
>         out = {}
>         for name, value in pairs:
>             if name in out:
>                 raise NotJson('the name "' + name + '" is used twice in one object')
>             out[name] = value
>         return out
>
>     try:
>         return json.loads(text, parse_constant=constant, parse_float=number, object_pairs_hook=members)
>     except NotJson:
>         raise
>     except ValueError as e:
>         raise NotJson(str(e)) from None
>
>
> def is_type(value, name):
>     if name == "object":
>         return isinstance(value, dict)
>     if name == "array":
>         return isinstance(value, list)
>     if name == "string":
>         return isinstance(value, str)
>     if name == "boolean":
>         return isinstance(value, bool)
>     if name == "null":
>         return value is None
>     number = isinstance(value, (int, float)) and not isinstance(value, bool)
>     if name == "number":
>         return number
>     if name == "integer":
>         return number and float(value).is_integer()
>     raise ValueError("the schema names a type this check does not know: " + name)
>
>
> def same(a, b):
>     """Equal as JSON: true is not 1."""
>     if isinstance(a, bool) or isinstance(b, bool):
>         return isinstance(a, bool) and isinstance(b, bool) and a == b
>     return a == b
>
>
> def faults(value, schema, root, where="the file"):
>     """What is wrong with `value`, as a list of sentences. Empty: it is valid."""
>     if schema is True:
>         return []
>     if schema is False:
>         return [where + " may not be there"]
>     out = []
>     for word, rule in schema.items():
>         if word in NOTES or word in ("then", "else"):
>             continue
>         if word == "$ref":
>             if not rule.startswith("#/"):
>                 raise ValueError("only references inside the schema are followed: " + rule)
>             target = root
>             for step in rule[2:].split("/"):
>                 target = target[step]
>             out += faults(value, target, root, where)
>         elif word == "type":
>             if not is_type(value, rule):
>                 out.append(where + " must be of type " + rule)
>         elif word == "const":
>             if not same(value, rule):
>                 out.append(where + " must be " + json.dumps(rule))
>         elif word == "enum":
>             if not any(same(value, one) for one in rule):
>                 out.append(where + " must be one of " + json.dumps(rule))
>         elif word == "pattern":
>             if isinstance(value, str) and re.search(rule, value) is None:
>                 out.append(where + " must match " + rule)
>         elif word in ("minimum", "maximum"):
>             if is_type(value, "number") and (value < rule if word == "minimum" else value > rule):
>                 out.append(where + " must be at " + ("least " if word == "minimum" else "most ") + str(rule))
>         elif word in ("minItems", "maxItems"):
>             if isinstance(value, list) and (len(value) < rule if word == "minItems" else len(value) > rule):
>                 out.append(where + " must have at " + ("least " if word == "minItems" else "most ") + str(rule) + " item(s)")
>         elif word == "items":
>             if isinstance(value, list):
>                 for i, item in enumerate(value):
>                     out += faults(item, rule, root, where + "[" + str(i) + "]")
>         elif word == "required":
>             if isinstance(value, dict):
>                 out += [where + ' has no "' + name + '" member' for name in rule if name not in value]
>         elif word == "properties":
>             if isinstance(value, dict):
>                 for name, sub in rule.items():
>                     if name in value:
>                         out += faults(value[name], sub, root, where + "." + name)
>         elif word == "additionalProperties":
>             if rule is not False:
>                 raise ValueError("additionalProperties is checked only when it is false")
>             if isinstance(value, dict):
>                 known = schema.get("properties", {})
>                 out += [where + ' has a member "' + name + '" that version 1 does not know' for name in value if name not in known]
>         elif word == "allOf":
>             for sub in rule:
>                 out += faults(value, sub, root, where)
>         elif word == "oneOf":
>             fits = sum(1 for sub in rule if not faults(value, sub, root, where))
>             if fits != 1:
>                 out.append(where + " must fit one of " + str(len(rule)) + " forms, and fits " + str(fits))
>         elif word == "if":
>             branch = "then" if not faults(value, rule, root, where) else "else"
>             if branch in schema:
>                 out += faults(value, schema[branch], root, where)
>         else:
>             raise ValueError("the schema uses a keyword this check does not know: " + word)
>     return out
>
>
> def check_text(text, schema):
>     """What is wrong with the text of a shape file. Empty: it is valid."""
>     try:
>         value = strict_json(text)
>     except NotJson as e:
>         return ["this is not JSON: " + str(e)]
>     return faults(value, schema, schema)
>
>
> def read(path):
>     with open(path, "r", encoding="utf-8", newline="") as f:
>         return f.read()
>
>
> def main(repository):
>     schema = strict_json(read(os.path.join(repository, "docs", "specs", "shape_v1.schema.json")))
>     cases = os.path.join(repository, "tests", "data", "shape_cases")
>     groups = [
>         ("the shape files of tests/data/shape", os.path.join(repository, "tests", "data", "shape"), True),
>         ("the shape files of tests/data/oracle", os.path.join(repository, "tests", "data", "oracle"), True),
>         ("the shape files of speedtest/parts", os.path.join(repository, "speedtest", "parts"), True),
>         ("the good cases", os.path.join(cases, "good"), True),
>         ("the cases the schema refuses", os.path.join(cases, "refused"), False),
>         ("the cases only the reader refuses", os.path.join(cases, "refused_by_reader"), True),
>     ]
>     wrong = 0
>     for what, folder, valid in groups:
>         files = sorted(glob.glob(os.path.join(folder, "*.shape.json")))
>         if not files:
>             print("no files in " + folder)
>             wrong += 1
>         as_wanted = 0
>         for path in files:
>             found = check_text(read(path), schema)
>             if valid == (not found):
>                 as_wanted += 1
>                 continue
>             wrong += 1
>             print(os.path.basename(path) + ": " + ("; ".join(found[:3]) if found else "is valid, and must be refused"))
>         print("[ measured ] %s: %d of %d %s" % (what, as_wanted, len(files), "valid" if valid else "refused"))
>     return 1 if wrong else 0
>
>
> if __name__ == "__main__":
>     sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))
> ```
<!-- context:end -->

## Connections
- [[Checks shape files against docsspecsshape_v1.schema.json…]] - `rationale_for` [EXTRACTED]
- [[Json]] - `imports` [EXTRACTED]
- [[NotJson]] - `contains` [EXTRACTED]
- [[check_text()]] - `contains` [EXTRACTED]
- [[faults()]] - `contains` [EXTRACTED]
- [[glob]] - `imports` [EXTRACTED]
- [[is_type()]] - `contains` [EXTRACTED]
- [[main()]] - `contains` [EXTRACTED]
- [[math]] - `imports` [EXTRACTED]
- [[os]] - `imports` [EXTRACTED]
- [[re]] - `imports` [EXTRACTED]
- [[read()_1]] - `contains` [EXTRACTED]
- [[same()]] - `contains` [EXTRACTED]
- [[strict_json()]] - `contains` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109