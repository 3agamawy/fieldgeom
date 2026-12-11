---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .plane()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:140](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:140)

```python
    def plane(self, nx, ny, nz, offset, name="") -> Shape:
        """The half space of the points p with dot(normal, p) <= offset."""
        return self.node("plane", (), (nx, ny, nz, offset), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]
- [[The half space of the points p with dot(normal, p) = offset.]] - `rationale_for` [EXTRACTED]
- [[build()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_47