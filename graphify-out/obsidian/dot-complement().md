---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L224"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .complement()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:224](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:224)

```python
    def complement(self, shape, name="") -> Shape:
        """Inside and outside swapped."""
        return self.node("complement", (shape,), (), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Inside and outside swapped.]] - `rationale_for` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_47