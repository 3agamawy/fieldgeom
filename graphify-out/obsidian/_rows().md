---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L300"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# _rows()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:300](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:300)

```python
def _rows(rows) -> str:
    return "[\n" + ",\n".join("    " + r for r in rows) + "\n  ]" if rows else "[]"
```
<!-- context:end -->

## Connections
- [[dot-to_json()]] - `calls` [EXTRACTED]
- [[shapes.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377