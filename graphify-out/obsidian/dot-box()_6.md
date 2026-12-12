---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:147](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:147)

```python
    def box(self, x, y, z, name="") -> Shape:
        """Full sizes along x, y and z."""
        return self.node("box", (), (x, y, z), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Full sizes along x, y and z.]] - `rationale_for` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]
- [[build()_1]] - `calls` [INFERRED]
- [[build()_2]] - `calls` [INFERRED]
- [[single_unbalanced()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_47