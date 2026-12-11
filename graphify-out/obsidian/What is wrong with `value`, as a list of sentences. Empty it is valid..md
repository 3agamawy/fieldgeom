---
source_file: "tools/check_shape_schema.py"
type: "rationale"
community: "Community 109"
location: "L85"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_109
---

# What is wrong with `value`, as a list of sentences. Empty: it is valid.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[check_shape_schema.py|tools/check_shape_schema.py]] · [tools/check_shape_schema.py:85-109](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:85)

```python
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
```
<!-- context:end -->

## Connections
- [[faults()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_109