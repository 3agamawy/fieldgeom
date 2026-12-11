---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L153"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# check_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:153](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:153)

```python
def check_text(text, schema):
    """What is wrong with the text of a shape file. Empty: it is valid."""
    try:
        value = strict_json(text)
    except NotJson as e:
        return ["this is not JSON: " + str(e)]
    return faults(value, schema, schema)
```
<!-- context:end -->

## Connections
- [[dot-e()]] - `indirect_call` [INFERRED]
- [[What is wrong with the text of a shape file. Empty it is valid.]] - `rationale_for` [EXTRACTED]
- [[check_shape_schema.py]] - `contains` [EXTRACTED]
- [[faults()]] - `calls` [EXTRACTED]
- [[main()]] - `calls` [EXTRACTED]
- [[strict_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109