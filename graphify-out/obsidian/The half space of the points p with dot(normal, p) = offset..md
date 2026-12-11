---
source_file: "python/fieldgeom/shapes.py"
type: "rationale"
community: "Community 47"
location: "L141"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_47
---

# The half space of the points p with dot(normal, p) <= offset.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[shapes.py|python/fieldgeom/shapes.py]] · [python/fieldgeom/shapes.py:141-142](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:141)

```python
        """The half space of the points p with dot(normal, p) <= offset."""
        return self.node("plane", (), (nx, ny, nz, offset), name)
```
<!-- context:end -->

## Connections
- [[dot-plane()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_47