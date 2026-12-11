---
source_file: "tools/check_shape_schema.py"
type: "rationale"
community: "Community 109"
location: "L78"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_109
---

# Equal as JSON: true is not 1.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[check_shape_schema.py|tools/check_shape_schema.py]] · [tools/check_shape_schema.py:78-81](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:78)

```python
    """Equal as JSON: true is not 1."""
    if isinstance(a, bool) or isinstance(b, bool):
        return isinstance(a, bool) and isinstance(b, bool) and a == b
    return a == b
```
<!-- context:end -->

## Connections
- [[same()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_109