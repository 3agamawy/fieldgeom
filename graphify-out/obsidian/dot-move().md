---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L167"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .move()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:167](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:167)

```python
    def move(self, shape, x, y, z, name="") -> Shape:
        return self.node("transform", (shape,), (x, y, z), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_47