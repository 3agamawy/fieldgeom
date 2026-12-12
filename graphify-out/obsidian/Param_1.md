---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# Param

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:59](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:59)

```python
class Param:
    """A named number of a design. Pass it wherever a size is wanted."""

    __slots__ = ("design", "id", "name", "value")

    def __init__(self, design, id, name, value):
        self.design, self.id, self.name, self.value = design, id, name, value

    def __repr__(self):
        return f"Param({self.name!r}, {self.value!r})"

    def _no_formula(self, *_):
        raise ShapeError(
            f"parameter {self.name!r} is used in a formula. A shape file holds a number or a "
            "parameter, never a formula: pass the parameter as it is, or work the number out "
            "from param.value")

    __add__ = __radd__ = __sub__ = __rsub__ = __mul__ = __rmul__ = _no_formula
    __truediv__ = __rtruediv__ = __neg__ = __pow__ = __float__ = _no_formula
```
<!-- context:end -->

## Connections
- [[dot-__init__()_10]] - `method` [EXTRACTED]
- [[dot-__repr__()]] - `method` [EXTRACTED]
- [[dot-_no_formula()]] - `method` [EXTRACTED]
- [[dot-param()_1]] - `calls` [EXTRACTED]
- [[A named number of a design. Pass it wherever a size is wanted.]] - `rationale_for` [EXTRACTED]
- [[shapes.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377