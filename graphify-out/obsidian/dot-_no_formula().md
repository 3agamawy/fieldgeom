---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# ._no_formula()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:70](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:70)

```python
    def _no_formula(self, *_):
        raise ShapeError(
            f"parameter {self.name!r} is used in a formula. A shape file holds a number or a "
            "parameter, never a formula: pass the parameter as it is, or work the number out "
            "from param.value")
```
<!-- context:end -->

## Connections
- [[Param_1]] - `method` [EXTRACTED]
- [[ShapeError]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377