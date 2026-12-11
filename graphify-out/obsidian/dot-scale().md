---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L204"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .scale()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:204](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:204)

```python
    def scale(self, shape, factor, name="") -> Shape:
        """About the origin. The factor is above 0."""
        return self.node("scale", (shape,), (factor,), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[About the origin. The factor is above 0.]] - `rationale_for` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_47