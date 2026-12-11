---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# is_type()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:58](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:58)

```python
def is_type(value, name):
    if name == "object":
        return isinstance(value, dict)
    if name == "array":
        return isinstance(value, list)
    if name == "string":
        return isinstance(value, str)
    if name == "boolean":
        return isinstance(value, bool)
    if name == "null":
        return value is None
    number = isinstance(value, (int, float)) and not isinstance(value, bool)
    if name == "number":
        return number
    if name == "integer":
        return number and float(value).is_integer()
    raise ValueError("the schema names a type this check does not know: " + name)
```
<!-- context:end -->

## Connections
- [[check_shape_schema.py]] - `contains` [EXTRACTED]
- [[faults()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109