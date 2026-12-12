---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L151"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .cylinder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:151](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:151)

```python
    def cylinder(self, diameter, height, name="") -> Shape:
        return self.node("cylinder", (), (diameter, height), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]
- [[build()_2]] - `calls` [INFERRED]
- [[build()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_47