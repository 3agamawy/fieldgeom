---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# shapes.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [python/fieldgeom/shapes.py](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py) · 355 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```python
"""Shapes written in Python and saved as a shape file (`.shape.json`, version 1).

Sign convention: NEGATIVE inside (union = min). Units: millimetres.

    from fieldgeom import shapes

    d = shapes.Design()
    hole = d.param("hole_diameter", 8)
    block = d.box(60, 40, 20, name="block")
    drill = d.cylinder(hole, 30, name="drill")
    part = block - drill.move(-22, 0, 0)
    d.save("part.shape.json", part)

Every round size is a DIAMETER and every other size a full length, as on a drawing. Each shape is
centred on the origin with its axis along z, and is put in place with `move`, `turn` or `place`.

The file holds numbers and named parameters, nothing else: no formulas, no conditions, no loops.
Those belong here, in Python. A size is a number, or one parameter passed as it is. Arithmetic on a
parameter is refused, because the file could not hold the result as a parameter.

The text this module writes is, byte for byte, the text the engine writes for the same shape
(`graph::to_json`). Nothing here needs the engine or numpy. The format: docs/specs/SHAPE_FORMAT.md.

Not here yet: features, datums and imported solids (the rest of step #20).
"""
```

> [!abstract]- Full source (355 lines)
> ```python
> """Shapes written in Python and saved as a shape file (`.shape.json`, version 1).
>
> Sign convention: NEGATIVE inside (union = min). Units: millimetres.
>
>     from fieldgeom import shapes
>
>     d = shapes.Design()
>     hole = d.param("hole_diameter", 8)
>     block = d.box(60, 40, 20, name="block")
>     drill = d.cylinder(hole, 30, name="drill")
>     part = block - drill.move(-22, 0, 0)
>     d.save("part.shape.json", part)
>
> Every round size is a DIAMETER and every other size a full length, as on a drawing. Each shape is
> centred on the origin with its axis along z, and is put in place with `move`, `turn` or `place`.
>
> The file holds numbers and named parameters, nothing else: no formulas, no conditions, no loops.
> Those belong here, in Python. A size is a number, or one parameter passed as it is. Arithmetic on a
> parameter is refused, because the file could not hold the result as a parameter.
>
> The text this module writes is, byte for byte, the text the engine writes for the same shape
> (`graph::to_json`). Nothing here needs the engine or numpy. The format: docs/specs/SHAPE_FORMAT.md.
>
> Not here yet: features, datums and imported solids (the rest of step #20).
> """
>
> from __future__ import annotations
>
> import math
> from decimal import Decimal
>
> SCHEMA_VERSION = 1
>
> # kind: (inputs at least, inputs at most or None, numbers allowed)
> _KINDS = {
>     "plane": (0, 0, (4,)),
>     "sphere": (0, 0, (1,)),
>     "box": (0, 0, (3,)),
>     "cylinder": (0, 0, (2,)),
>     "capsule": (0, 0, (2,)),
>     "cone": (0, 0, (3,)),
>     "torus": (0, 0, (2,)),
>     "transform": (1, 1, (3, 12)),
>     "scale": (1, 1, (1,)),
>     "union": (1, None, (0,)),
>     "intersection": (1, None, (0,)),
>     "difference": (2, None, (0,)),
>     "complement": (1, 1, (0,)),
>     "offset": (1, 1, (1,)),
> }
> # Names of version 1 that no file may use yet.
> RESERVED = ("profile2d", "revolve", "sweep")
>
>
> class ShapeError(ValueError):
>     """The shape cannot be written as a version 1 file. Nothing was written."""
>
>
> class Param:
>     """A named number of a design. Pass it wherever a size is wanted."""
>
>     __slots__ = ("design", "id", "name", "value")
>
>     def __init__(self, design, id, name, value):
>         self.design, self.id, self.name, self.value = design, id, name, value
>
>     def __repr__(self):
>         return f"Param({self.name!r}, {self.value!r})"
>
>     def _no_formula(self, *_):
>         raise ShapeError(
>             f"parameter {self.name!r} is used in a formula. A shape file holds a number or a "
>             "parameter, never a formula: pass the parameter as it is, or work the number out "
>             "from param.value")
>
>     __add__ = __radd__ = __sub__ = __rsub__ = __mul__ = __rmul__ = _no_formula
>     __truediv__ = __rtruediv__ = __neg__ = __pow__ = __float__ = _no_formula
>
>
> class Shape:
>     """One node of a design. `a | b` joins, `a & b` keeps what both hold, `a - b` cuts b out."""
>
>     __slots__ = ("design", "id")
>
>     def __init__(self, design, id):
>         self.design, self.id = design, id
>
>     def __repr__(self):
>         node = self.design._nodes[self.id - 1]
>         return f"Shape(#{self.id} {node['kind']})"
>
>     def __or__(self, other):
>         return self.design.union(self, other)
>
>     def __and__(self, other):
>         return self.design.intersection(self, other)
>
>     def __sub__(self, other):
>         return self.design.difference(self, other)
>
>     def __invert__(self):
>         return self.design.complement(self)
>
>     def move(self, x, y, z, name=""):
>         return self.design.move(self, x, y, z, name=name)
>
>     def turn(self, axis, degrees, about=(0.0, 0.0, 0.0), name=""):
>         return self.design.turn(self, axis, degrees, about=about, name=name)
>
>     def place(self, origin, x_axis, y_axis, z_axis, name=""):
>         return self.design.place(self, origin, x_axis, y_axis, z_axis, name=name)
>
>     def scale(self, factor, name=""):
>         return self.design.scale(self, factor, name=name)
>
>     def offset(self, distance, name=""):
>         return self.design.offset(self, distance, name=name)
>
>
> class Design:
>     """The nodes and parameters of one shape file. Ids are given out in the order of the calls."""
>
>     def __init__(self):
>         self._params = []
>         self._nodes = []
>
>     # --- parameters -----------------------------------------------------------------------------
>
>     def param(self, name, value) -> Param:
>         if not isinstance(name, str):
>             raise ShapeError("the name of a parameter must be text")
>         if name and any(p.name == name for p in self._params):
>             raise ShapeError(f"the name {name!r} is used twice for a parameter")
>         p = Param(self, len(self._params) + 1, name, _plain(value, f"parameter {name!r}"))
>         self._params.append(p)
>         return p
>
>     # --- the basic shapes -----------------------------------------------------------------------
>
>     def plane(self, nx, ny, nz, offset, name="") -> Shape:
>         """The half space of the points p with dot(normal, p) <= offset."""
>         return self.node("plane", (), (nx, ny, nz, offset), name)
>
>     def sphere(self, diameter, name="") -> Shape:
>         return self.node("sphere", (), (diameter,), name)
>
>     def box(self, x, y, z, name="") -> Shape:
>         """Full sizes along x, y and z."""
>         return self.node("box", (), (x, y, z), name)
>
>     def cylinder(self, diameter, height, name="") -> Shape:
>         return self.node("cylinder", (), (diameter, height), name)
>
>     def capsule(self, diameter, length, name="") -> Shape:
>         """`length` is between the centres of the two round ends."""
>         return self.node("capsule", (), (diameter, length), name)
>
>     def cone(self, low_diameter, high_diameter, height, name="") -> Shape:
>         """Diameters at the z- end and at the z+ end. 0 gives a tip."""
>         return self.node("cone", (), (low_diameter, high_diameter, height), name)
>
>     def torus(self, ring_diameter, tube_diameter, name="") -> Shape:
>         return self.node("torus", (), (ring_diameter, tube_diameter), name)
>
>     # --- placing --------------------------------------------------------------------------------
>
>     def move(self, shape, x, y, z, name="") -> Shape:
>         return self.node("transform", (shape,), (x, y, z), name)
>
>     def place(self, shape, origin, x_axis, y_axis, z_axis, name="") -> Shape:
>         """Puts the shape in a frame: its origin, then its x, y and z axes, each of unit length and
>         at right angles to the others. The engine checks that they are."""
>         numbers = (*origin, *x_axis, *y_axis, *z_axis)
>         if len(numbers) != 12:
>             raise ShapeError("a frame is an origin and three axes, each of three numbers")
>         return self.node("transform", (shape,), numbers, name)
>
>     def turn(self, shape, axis, degrees, about=(0.0, 0.0, 0.0), name="") -> Shape:
>         """Turns the shape about a line through `about` along "x", "y" or "z", anticlockwise seen
>         from the positive end. The frame is worked out here and saved as numbers."""
>         if axis not in ("x", "y", "z"):
>             raise ShapeError('the axis of a turn is "x", "y" or "z"')
>         angle = _plain(degrees, "the angle of a turn")
>         quarter = angle / 90.0
>         if quarter == round(quarter):  # whole quarter turns are exact
>             c, s = ((1.0, 0.0), (0.0, 1.0), (-1.0, 0.0), (0.0, -1.0))[int(round(quarter)) % 4]
>         else:
>             c, s = math.cos(math.radians(angle)), math.sin(math.radians(angle))
>         i = "xyz".index(axis)
>         j, k = (i + 1) % 3, (i + 2) % 3
>         axes = [[0.0, 0.0, 0.0] for _ in range(3)]
>         axes[i][i] = 1.0
>         axes[j][j], axes[j][k] = c, s
>         axes[k][j], axes[k][k] = 0.0 - s, c  # never a zero with a minus sign
>         centre = [_plain(v, "the centre of a turn") for v in about]
>         if len(centre) != 3:
>             raise ShapeError("the centre of a turn is three numbers")
>         # A point p of the shape goes to about + R (p - about): the frame's origin is where the
>         # shape's own origin lands.
>         origin = [centre[r] - sum(axes[col][r] * centre[col] for col in range(3)) + 0.0
>                   for r in range(3)]
>         return self.place(shape, origin, axes[0], axes[1], axes[2], name=name)
>
>     def scale(self, shape, factor, name="") -> Shape:
>         """About the origin. The factor is above 0."""
>         return self.node("scale", (shape,), (factor,), name)
>
>     def offset(self, shape, distance, name="") -> Shape:
>         """Above 0 grows the shape, below 0 shrinks it."""
>         return self.node("offset", (shape,), (distance,), name)
>
>     # --- putting together -----------------------------------------------------------------------
>
>     def union(self, *shapes, name="") -> Shape:
>         return self.node("union", shapes, (), name)
>
>     def intersection(self, *shapes, name="") -> Shape:
>         return self.node("intersection", shapes, (), name)
>
>     def difference(self, first, *others, name="") -> Shape:
>         """The first shape minus all the others."""
>         return self.node("difference", (first, *others), (), name)
>
>     def complement(self, shape, name="") -> Shape:
>         """Inside and outside swapped."""
>         return self.node("complement", (shape,), (), name)
>
>     # --- the general form -----------------------------------------------------------------------
>
>     def node(self, kind, inputs=(), numbers=(), name="", suppressed=False) -> Shape:
>         """One node, checked against what its kind takes. The functions above all end here."""
>         if kind in RESERVED:
>             raise ShapeError(f'"{kind}" is reserved in version 1: no file may use it yet')
>         if kind not in _KINDS:
>             raise ShapeError(f'"{kind}" is no kind of shape (the kinds: {", ".join(_KINDS)})')
>         least, most, counts = _KINDS[kind]
>         inputs = tuple(inputs)
>         numbers = tuple(numbers)
>         if len(inputs) < least or (most is not None and len(inputs) > most):
>             wanted = str(least) if most == least else f"{least} or more"
>             raise ShapeError(f"a {kind} takes {wanted} shapes, and {len(inputs)} were given")
>         if len(numbers) not in counts:
>             wanted = " or ".join(str(c) for c in counts)
>             raise ShapeError(f"a {kind} takes {wanted} numbers, and {len(numbers)} were given")
>         if not isinstance(name, str):
>             raise ShapeError("the name of a shape must be text")
>         ids = []
>         for s in inputs:
>             if not isinstance(s, Shape):
>                 raise ShapeError(f"an input of a {kind} must be a shape, and {s!r} is not one")
>             if s.design is not self:
>                 raise ShapeError(f"an input of a {kind} belongs to another design")
>             ids.append(s.id)
>         args = []
>         for v in numbers:
>             if isinstance(v, Param):
>                 if v.design is not self:
>                     raise ShapeError(f"parameter {v.name!r} belongs to another design")
>                 args.append(v)
>             else:
>                 args.append(_plain(v, f"a size of a {kind}"))
>         self._nodes.append({"kind": kind, "name": name, "inputs": ids, "args": args,
>                             "suppressed": bool(suppressed)})
>         return Shape(self, len(self._nodes))
>
>     # --- writing --------------------------------------------------------------------------------
>
>     def to_json(self, root: Shape) -> str:
>         """The shape file with `root` as the whole shape: the same bytes on every run."""
>         if not isinstance(root, Shape) or root.design is not self:
>             raise ShapeError("the root must be a shape of this design")
>         out = ["{\n", f'  "schema_version": {SCHEMA_VERSION},\n', '  "units": "mm",\n',
>                f'  "root": {root.id},\n']
>         rows = [f'{{"id": {p.id}, "name": {_text(p.name)}, "value": {_number(p.value)}}}'
>                 for p in self._params]
>         out.append('  "params": ' + _rows(rows) + ",\n")
>         rows = []
>         for at, n in enumerate(self._nodes, start=1):
>             row = f'{{"id": {at}, "kind": {_text(n["kind"])}'
>             if n["name"]:
>                 row += f', "name": {_text(n["name"])}'
>             if n["inputs"]:
>                 row += ', "inputs": [' + ", ".join(str(i) for i in n["inputs"]) + "]"
>             if n["args"]:
>                 row += ', "args": [' + ", ".join(
>                     f'{{"param": {a.id}}}' if isinstance(a, Param) else _number(a)
>                     for a in n["args"]) + "]"
>             if n["suppressed"]:
>                 row += ', "suppressed": true'
>             rows.append(row + "}")
>         out.append('  "nodes": ' + _rows(rows) + "\n}\n")
>         return "".join(out)
>
>     def save(self, path, root: Shape) -> None:
>         text = self.to_json(root)  # every check before the file is touched
>         with open(path, "w", encoding="utf-8", newline="") as f:
>             f.write(text)
>
>
> def _rows(rows) -> str:
>     return "[\n" + ",\n".join("    " + r for r in rows) + "\n  ]" if rows else "[]"
>
>
> def _plain(value, what) -> float:
>     if isinstance(value, Param):
>         raise ShapeError(f"{what} must be a number here, not a parameter")
>     if isinstance(value, bool) or not isinstance(value, (int, float)):
>         raise ShapeError(f"{what} must be a number, and {value!r} is not one")
>     number = float(value)
>     if not math.isfinite(number):
>         raise ShapeError(f"{what} must be a finite number, and {value!r} is not")
>     return number
>
>
> def _number(value: float) -> str:
>     """A float64 as the engine writes it: the fewest digits that read back as the same number, in
>     plain or in exponent form, whichever is shorter (plain when they are the same length)."""
>     if value == 0.0:
>         return "-0" if math.copysign(1.0, value) < 0.0 else "0"
>     sign, digits, exponent = Decimal(repr(value)).as_tuple()
>     digits = "".join(str(d) for d in digits)
>     stripped = digits.rstrip("0")
>     exponent += len(digits) - len(stripped)
>     digits = stripped
>     point = len(digits) + exponent  # where the decimal point sits, counted from the first digit
>     if exponent >= 0:
>         plain = digits + "0" * exponent
>     elif point > 0:
>         plain = digits[:point] + "." + digits[point:]
>     else:
>         plain = "0." + "0" * -point + digits
>     power = point - 1
>     short = digits[0] + ("." + digits[1:] if len(digits) > 1 else "")
>     short += "e" + ("-" if power < 0 else "+") + f"{abs(power):02d}"
>     return ("-" if sign else "") + (plain if len(plain) <= len(short) else short)
>
>
> def _text(value: str) -> str:
>     out = ['"']
>     for ch in value:
>         code = ord(ch)
>         if ch in '"\\':
>             out.append("\\" + ch)
>         elif ch == "\n":
>             out.append("\\n")
>         elif ch == "\t":
>             out.append("\\t")
>         elif code < 0x20 or code == 0x7F or ch == "<":
>             out.append(f"\\u00{code:02x}")
>         elif 0xD800 <= code <= 0xDFFF:
>             out.append("\\ufffd")
>         else:
>             out.append(ch)
>     out.append('"')
>     return "".join(out)
> ```
<!-- context:end -->

## Connections
- [[Design_2]] - `contains` [EXTRACTED]
- [[Param_1]] - `contains` [EXTRACTED]
- [[Shape_4]] - `contains` [EXTRACTED]
- [[ShapeError]] - `contains` [EXTRACTED]
- [[Shapes written in Python and saved as a shape file (`.shape.json`, version 1).…]] - `rationale_for` [EXTRACTED]
- [[_number()]] - `contains` [EXTRACTED]
- [[_plain()]] - `contains` [EXTRACTED]
- [[_rows()]] - `contains` [EXTRACTED]
- [[_text()]] - `contains` [EXTRACTED]
- [[block_with_hole.py]] - `imports_from` [EXTRACTED]
- [[decimal]] - `imports_from` [EXTRACTED]
- [[math]] - `imports` [EXTRACTED]
- [[one_of_everything.py]] - `imports_from` [EXTRACTED]
- [[test_shapes.py]] - `imports_from` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377