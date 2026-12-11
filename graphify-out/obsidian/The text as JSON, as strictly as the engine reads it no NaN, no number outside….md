---
source_file: "tools/check_shape_schema.py"
type: "rationale"
community: "Community 109"
location: "L30"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_109
---

# The text as JSON, as strictly as the engine reads it: no NaN, no number outside…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[check_shape_schema.py|tools/check_shape_schema.py]] · [tools/check_shape_schema.py:30-31](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:30)

```python
    """The text as JSON, as strictly as the engine reads it: no NaN, no number outside float64, no
    name twice in one object."""
```
<!-- context:end -->

## Connections
- [[strict_json()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_109