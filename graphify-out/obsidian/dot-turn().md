---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L178"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# .turn()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:178](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:178)

```python
    def turn(self, shape, axis, degrees, about=(0.0, 0.0, 0.0), name="") -> Shape:
        """Turns the shape about a line through `about` along "x", "y" or "z", anticlockwise seen
        from the positive end. The frame is worked out here and saved as numbers."""
        if axis not in ("x", "y", "z"):
            raise ShapeError('the axis of a turn is "x", "y" or "z"')
        angle = _plain(degrees, "the angle of a turn")
        quarter = angle / 90.0
        if quarter == round(quarter):  # whole quarter turns are exact
            c, s = ((1.0, 0.0), (0.0, 1.0), (-1.0, 0.0), (0.0, -1.0))[int(round(quarter)) % 4]
        else:
            c, s = math.cos(math.radians(angle)), math.sin(math.radians(angle))
        i = "xyz".index(axis)
        j, k = (i + 1) % 3, (i + 2) % 3
        axes = [[0.0, 0.0, 0.0] for _ in range(3)]
        axes[i][i] = 1.0
        axes[j][j], axes[j][k] = c, s
        axes[k][j], axes[k][k] = 0.0 - s, c  # never a zero with a minus sign
        centre = [_plain(v, "the centre of a turn") for v in about]
        if len(centre) != 3:
            raise ShapeError("the centre of a turn is three numbers")
        # A point p of the shape goes to about + R (p - about): the frame's origin is where the
        # shape's own origin lands.
        origin = [centre[r] - sum(axes[col][r] * centre[col] for col in range(3)) + 0.0
                  for r in range(3)]
        return self.place(shape, origin, axes[0], axes[1], axes[2], name=name)
```
<!-- context:end -->

## Connections
- [[dot-place()_3]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]
- [[ShapeError]] - `calls` [EXTRACTED]
- [[Turns the shape about a line through `about` along x, y or z,…]] - `rationale_for` [EXTRACTED]
- [[_plain()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377