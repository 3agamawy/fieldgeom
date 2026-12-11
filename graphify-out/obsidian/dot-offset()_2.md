---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L208"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .offset()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:208](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:208)

```python
    def offset(self, shape, distance, name="") -> Shape:
        """Above 0 grows the shape, below 0 shrinks it."""
        return self.node("offset", (shape,), (distance,), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[Above 0 grows the shape, below 0 shrinks it.]] - `rationale_for` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_47