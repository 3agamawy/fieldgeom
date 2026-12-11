---
source_file: "tools/check_shape_schema.py"
type: "rationale"
community: "Community 109"
location: "L154"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_109
---

# What is wrong with the text of a shape file. Empty: it is valid.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[check_shape_schema.py|tools/check_shape_schema.py]] · [tools/check_shape_schema.py:154-159](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:154)

```python
    """What is wrong with the text of a shape file. Empty: it is valid."""
    try:
        value = strict_json(text)
    except NotJson as e:
        return ["this is not JSON: " + str(e)]
    return faults(value, schema, schema)
```
<!-- context:end -->

## Connections
- [[check_text()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_109