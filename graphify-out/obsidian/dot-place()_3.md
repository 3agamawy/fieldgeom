---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L170"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# .place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:170](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:170)

```python
    def place(self, shape, origin, x_axis, y_axis, z_axis, name="") -> Shape:
        """Puts the shape in a frame: its origin, then its x, y and z axes, each of unit length and
        at right angles to the others. The engine checks that they are."""
        numbers = (*origin, *x_axis, *y_axis, *z_axis)
        if len(numbers) != 12:
            raise ShapeError("a frame is an origin and three axes, each of three numbers")
        return self.node("transform", (shape,), numbers, name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[dot-turn()]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Puts the shape in a frame its origin, then its x, y and z axes, each of unit…]] - `rationale_for` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]
- [[ShapeError]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377