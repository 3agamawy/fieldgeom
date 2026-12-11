---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# faults()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:84](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:84)

```python
def faults(value, schema, root, where="the file"):
    """What is wrong with `value`, as a list of sentences. Empty: it is valid."""
    if schema is True:
        return []
    if schema is False:
        return [where + " may not be there"]
    out = []
    for word, rule in schema.items():
        if word in NOTES or word in ("then", "else"):
            continue
        if word == "$ref":
            if not rule.startswith("#/"):
                raise ValueError("only references inside the schema are followed: " + rule)
            target = root
            for step in rule[2:].split("/"):
                target = target[step]
            out += faults(value, target, root, where)
        elif word == "type":
            if not is_type(value, rule):
                out.append(where + " must be of type " + rule)
        elif word == "const":
            if not same(value, rule):
                out.append(where + " must be " + json.dumps(rule))
        elif word == "enum":
            if not any(same(value, one) for one in rule):
                out.append(where + " must be one of " + json.dumps(rule))
        elif word == "pattern":
            if isinstance(value, str) and re.search(rule, value) is None:
                out.append(where + " must match " + rule)
        elif word in ("minimum", "maximum"):
            if is_type(value, "number") and (value < rule if word == "minimum" else value > rule):
                out.append(where + " must be at " + ("least " if word == "minimum" else "most ") + str(rule))
        elif word in ("minItems", "maxItems"):
            if isinstance(value, list) and (len(value) < rule if word == "minItems" else len(value) > rule):
                out.append(where + " must have at " + ("least " if word == "minItems" else "most ") + str(rule) + " item(s)")
        elif word == "items":
            if isinstance(value, list):
                for i, item in enumerate(value):
                    out += faults(item, rule, root, where + "[" + str(i) + "]")
        elif word == "required":
            if isinstance(value, dict):
                out += [where + ' has no "' + name + '" member' for name in rule if name not in value]
        elif word == "properties":
            if isinstance(value, dict):
                for name, sub in rule.items():
                    if name in value:
                        out += faults(value[name], sub, root, where + "." + name)
        elif word == "additionalProperties":
            if rule is not False:
                raise ValueError("additionalProperties is checked only when it is false")
            if isinstance(value, dict):
                known = schema.get("properties", {})
                out += [where + ' has a member "' + name + '" that version 1 does not know' for name in value if name not in known]
        elif word == "allOf":
            for sub in rule:
                out += faults(value, sub, root, where)
        elif word == "oneOf":
            fits = sum(1 for sub in rule if not faults(value, sub, root, where))
            if fits != 1:
                out.append(where + " must fit one of " + str(len(rule)) + " forms, and fits " + str(fits))
        elif word == "if":
            branch = "then" if not faults(value, rule, root, where) else "else"
            if branch in schema:
                out += faults(value, schema[branch], root, where)
        else:
            raise ValueError("the schema uses a keyword this check does not know: " + word)
    return out
```
<!-- context:end -->

## Connections
- [[Json]] - `calls` [EXTRACTED]
- [[What is wrong with `value`, as a list of sentences. Empty it is valid.]] - `rationale_for` [EXTRACTED]
- [[check_shape_schema.py]] - `contains` [EXTRACTED]
- [[check_text()]] - `calls` [EXTRACTED]
- [[faults()]] - `calls` [EXTRACTED]
- [[is_type()]] - `calls` [EXTRACTED]
- [[re]] - `calls` [EXTRACTED]
- [[same()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109