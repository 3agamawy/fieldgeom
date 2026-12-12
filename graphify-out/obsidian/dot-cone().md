---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L158"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .cone()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:158](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:158)

```python
    def cone(self, low_diameter, high_diameter, height, name="") -> Shape:
        """Diameters at the z- end and at the z+ end. 0 gives a tip."""
        return self.node("cone", (), (low_diameter, high_diameter, height), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Diameters at the z- end and at the z+ end. 0 gives a tip.]] - `rationale_for` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]
- [[build()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_47