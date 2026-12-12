---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# Shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:80](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:80)

```python
class Shape:
    """One node of a design. `a | b` joins, `a & b` keeps what both hold, `a - b` cuts b out."""

    __slots__ = ("design", "id")

    def __init__(self, design, id):
        self.design, self.id = design, id

    def __repr__(self):
        node = self.design._nodes[self.id - 1]
        return f"Shape(#{self.id} {node['kind']})"

    def __or__(self, other):
        return self.design.union(self, other)

    def __and__(self, other):
        return self.design.intersection(self, other)

    def __sub__(self, other):
        return self.design.difference(self, other)

    def __invert__(self):
        return self.design.complement(self)

    def move(self, x, y, z, name=""):
        return self.design.move(self, x, y, z, name=name)

    def turn(self, axis, degrees, about=(0.0, 0.0, 0.0), name=""):
        return self.design.turn(self, axis, degrees, about=about, name=name)

    def place(self, origin, x_axis, y_axis, z_axis, name=""):
        return self.design.place(self, origin, x_axis, y_axis, z_axis, name=name)

    def scale(self, factor, name=""):
        return self.design.scale(self, factor, name=name)

    def offset(self, distance, name=""):
        return self.design.offset(self, distance, name=name)
```
<!-- context:end -->

## Connections
- [[dot-__and__()]] - `method` [EXTRACTED]
- [[dot-__init__()_13]] - `method` [EXTRACTED]
- [[dot-__invert__()]] - `method` [EXTRACTED]
- [[dot-__or__()]] - `method` [EXTRACTED]
- [[dot-__repr__()_1]] - `method` [EXTRACTED]
- [[dot-__sub__()]] - `method` [EXTRACTED]
- [[dot-box()_6]] - `references` [EXTRACTED]
- [[dot-capsule()]] - `references` [EXTRACTED]
- [[dot-complement()]] - `references` [EXTRACTED]
- [[dot-cone()]] - `references` [EXTRACTED]
- [[dot-cylinder()]] - `references` [EXTRACTED]
- [[dot-difference()]] - `references` [EXTRACTED]
- [[dot-intersection()]] - `references` [EXTRACTED]
- [[dot-move()_1]] - `references` [EXTRACTED]
- [[dot-move()_2]] - `method` [EXTRACTED]
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[dot-offset()_2]] - `references` [EXTRACTED]
- [[dot-offset()_3]] - `method` [EXTRACTED]
- [[dot-place()_3]] - `references` [EXTRACTED]
- [[dot-place()_4]] - `method` [EXTRACTED]
- [[dot-plane()]] - `references` [EXTRACTED]
- [[dot-save()]] - `references` [EXTRACTED]
- [[dot-scale()]] - `references` [EXTRACTED]
- [[dot-scale()_1]] - `method` [EXTRACTED]
- [[dot-sphere()]] - `references` [EXTRACTED]
- [[dot-to_json()]] - `references` [EXTRACTED]
- [[dot-torus()]] - `references` [EXTRACTED]
- [[dot-turn()]] - `references` [EXTRACTED]
- [[dot-turn()_1]] - `method` [EXTRACTED]
- [[dot-union()]] - `references` [EXTRACTED]
- [[One node of a design. `a  b` joins, `a & b` keeps what both hold, `a - b` cuts…]] - `rationale_for` [EXTRACTED]
- [[shapes.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_47