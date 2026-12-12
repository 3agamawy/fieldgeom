---
source_file: "python/fieldgeom/shapes.py"
type: "rationale"
community: "Community 377"
location: "L171"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_377
---

# Puts the shape in a frame: its origin, then its x, y and z axes, each of unit…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[shapes.py|python/fieldgeom/shapes.py]] · [python/fieldgeom/shapes.py:171-176](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:171)

```python
        """Puts the shape in a frame: its origin, then its x, y and z axes, each of unit length and
        at right angles to the others. The engine checks that they are."""
        numbers = (*origin, *x_axis, *y_axis, *z_axis)
        if len(numbers) != 12:
            raise ShapeError("a frame is an origin and three axes, each of three numbers")
        return self.node("transform", (shape,), numbers, name)
```
<!-- context:end -->

## Connections
- [[dot-place()_3]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_377