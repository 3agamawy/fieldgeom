---
source_file: "python/fieldgeom/shapes.py"
type: "rationale"
community: "Community 47"
location: "L209"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_47
---

# Above 0 grows the shape, below 0 shrinks it.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[shapes.py|python/fieldgeom/shapes.py]] · [python/fieldgeom/shapes.py:209-210](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:209)

```python
        """Above 0 grows the shape, below 0 shrinks it."""
        return self.node("offset", (shape,), (distance,), name)
```
<!-- context:end -->

## Connections
- [[dot-offset()_2]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_47