---
source_file: "python/fieldgeom/shapes.py"
type: "rationale"
community: "Community 47"
location: "L225"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_47
---

# Inside and outside swapped.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[shapes.py|python/fieldgeom/shapes.py]] · [python/fieldgeom/shapes.py:225-226](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:225)

```python
        """Inside and outside swapped."""
        return self.node("complement", (shape,), (), name)
```
<!-- context:end -->

## Connections
- [[dot-complement()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_47