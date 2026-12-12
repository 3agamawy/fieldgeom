---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# Design

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:120](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:120)

```python
class Design:
    """The nodes and parameters of one shape file. Ids are given out in the order of the calls."""

    def __init__(self):
        self._params = []
        self._nodes = []

    # --- parameters -----------------------------------------------------------------------------

    def param(self, name, value) -> Param:
        if not isinstance(name, str):
            raise ShapeError("the name of a parameter must be text")
        if name and any(p.name == name for p in self._params):
            raise ShapeError(f"the name {name!r} is used twice for a parameter")
        p = Param(self, len(self._params) + 1, name, _plain(value, f"parameter {name!r}"))
        self._params.append(p)
        return p

    # --- the basic shapes -----------------------------------------------------------------------

    def plane(self, nx, ny, nz, offset, name="") -> Shape:
        """The half space of the points p with dot(normal, p) <= offset."""
        return self.node("plane", (), (nx, ny, nz, offset), name)

    def sphere(self, diameter, name="") -> Shape:
        return self.node("sphere", (), (diameter,), name)

    def box(self, x, y, z, name="") -> Shape:
        """Full sizes along x, y and z."""
        return self.node("box", (), (x, y, z), name)

    def cylinder(self, diameter, height, name="") -> Shape:
        return self.node("cylinder", (), (diameter, height), name)

    def capsule(self, diameter, length, name="") -> Shape:
        """`length` is between the centres of the two round ends."""
        return self.node("capsule", (), (diameter, length), name)

    def cone(self, low_diameter, high_diameter, height, name="") -> Shape:
        """Diameters at the z- end and at the z+ end. 0 gives a tip."""
        return self.node("cone", (), (low_diameter, high_diameter, height), name)

    def torus(self, ring_diameter, tube_diameter, name="") -> Shape:
        return self.node("torus", (), (ring_diameter, tube_diameter), name)

    # --- placing --------------------------------------------------------------------------------

    def move(self, shape, x, y, z, name="") -> Shape:
        return self.node("transform", (shape,), (x, y, z), name)

    def place(self, shape, origin, x_axis, y_axis, z_axis, name="") -> Shape:
        """Puts the shape in a frame: its origin, then its x, y and z axes, each of unit length and
        at right angles to the others. The engine checks that they are."""
        numbers = (*origin, *x_axis, *y_axis, *z_axis)
        if len(numbers) != 12:
            raise ShapeError("a frame is an origin and three axes, each of three numbers")
        return self.node("transform", (shape,), numbers, name)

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
```
*… 98 more lines: [python/fieldgeom/shapes.py:120-297](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:120)*
<!-- context:end -->

## Connections
- [[dot-__init__()_12]] - `method` [EXTRACTED]
- [[dot-box()_6]] - `method` [EXTRACTED]
- [[dot-capsule()]] - `method` [EXTRACTED]
- [[dot-complement()]] - `method` [EXTRACTED]
- [[dot-cone()]] - `method` [EXTRACTED]
- [[dot-cylinder()]] - `method` [EXTRACTED]
- [[dot-difference()]] - `method` [EXTRACTED]
- [[dot-intersection()]] - `method` [EXTRACTED]
- [[dot-move()_1]] - `method` [EXTRACTED]
- [[dot-node()_2]] - `method` [EXTRACTED]
- [[dot-offset()_2]] - `method` [EXTRACTED]
- [[dot-param()_1]] - `method` [EXTRACTED]
- [[dot-place()_3]] - `method` [EXTRACTED]
- [[dot-plane()]] - `method` [EXTRACTED]
- [[dot-save()]] - `method` [EXTRACTED]
- [[dot-scale()]] - `method` [EXTRACTED]
- [[dot-sphere()]] - `method` [EXTRACTED]
- [[dot-to_json()]] - `method` [EXTRACTED]
- [[dot-torus()]] - `method` [EXTRACTED]
- [[dot-turn()]] - `method` [EXTRACTED]
- [[dot-union()]] - `method` [EXTRACTED]
- [[The nodes and parameters of one shape file. Ids are given out in the order of…]] - `rationale_for` [EXTRACTED]
- [[build()_2]] - `calls` [EXTRACTED]
- [[build()_3]] - `calls` [EXTRACTED]
- [[rebuilt()]] - `calls` [EXTRACTED]
- [[shapes.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_47