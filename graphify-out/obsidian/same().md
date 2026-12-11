---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# same()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:77](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:77)

```python
def same(a, b):
    """Equal as JSON: true is not 1."""
    if isinstance(a, bool) or isinstance(b, bool):
        return isinstance(a, bool) and isinstance(b, bool) and a == b
    return a == b
```
<!-- context:end -->

## Connections
- [[Equal as JSON true is not 1.]] - `rationale_for` [EXTRACTED]
- [[check_shape_schema.py]] - `contains` [EXTRACTED]
- [[faults()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109