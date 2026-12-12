---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .capsule()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:154](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:154)

```python
    def capsule(self, diameter, length, name="") -> Shape:
        """`length` is between the centres of the two round ends."""
        return self.node("capsule", (), (diameter, length), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]
- [[`length` is between the centres of the two round ends.]] - `rationale_for` [EXTRACTED]
- [[build()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_47