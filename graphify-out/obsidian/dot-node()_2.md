---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L230"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .node()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:230](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:230)

```python
    def node(self, kind, inputs=(), numbers=(), name="", suppressed=False) -> Shape:
        """One node, checked against what its kind takes. The functions above all end here."""
        if kind in RESERVED:
            raise ShapeError(f'"{kind}" is reserved in version 1: no file may use it yet')
        if kind not in _KINDS:
            raise ShapeError(f'"{kind}" is no kind of shape (the kinds: {", ".join(_KINDS)})')
        least, most, counts = _KINDS[kind]
        inputs = tuple(inputs)
        numbers = tuple(numbers)
        if len(inputs) < least or (most is not None and len(inputs) > most):
            wanted = str(least) if most == least else f"{least} or more"
            raise ShapeError(f"a {kind} takes {wanted} shapes, and {len(inputs)} were given")
        if len(numbers) not in counts:
            wanted = " or ".join(str(c) for c in counts)
            raise ShapeError(f"a {kind} takes {wanted} numbers, and {len(numbers)} were given")
        if not isinstance(name, str):
            raise ShapeError("the name of a shape must be text")
        ids = []
        for s in inputs:
            if not isinstance(s, Shape):
                raise ShapeError(f"an input of a {kind} must be a shape, and {s!r} is not one")
            if s.design is not self:
                raise ShapeError(f"an input of a {kind} belongs to another design")
            ids.append(s.id)
        args = []
        for v in numbers:
            if isinstance(v, Param):
                if v.design is not self:
                    raise ShapeError(f"parameter {v.name!r} belongs to another design")
                args.append(v)
            else:
                args.append(_plain(v, f"a size of a {kind}"))
        self._nodes.append({"kind": kind, "name": name, "inputs": ids, "args": args,
                            "suppressed": bool(suppressed)})
        return Shape(self, len(self._nodes))
```
<!-- context:end -->

## Connections
- [[dot-box()_6]] - `calls` [EXTRACTED]
- [[dot-capsule()]] - `calls` [EXTRACTED]
- [[dot-complement()]] - `calls` [EXTRACTED]
- [[dot-cone()]] - `calls` [EXTRACTED]
- [[dot-cylinder()]] - `calls` [EXTRACTED]
- [[dot-difference()]] - `calls` [EXTRACTED]
- [[dot-intersection()]] - `calls` [EXTRACTED]
- [[dot-move()_1]] - `calls` [EXTRACTED]
- [[dot-offset()_2]] - `calls` [EXTRACTED]
- [[dot-place()_3]] - `calls` [EXTRACTED]
- [[dot-plane()]] - `calls` [EXTRACTED]
- [[dot-scale()]] - `calls` [EXTRACTED]
- [[dot-sphere()]] - `calls` [EXTRACTED]
- [[dot-torus()]] - `calls` [EXTRACTED]
- [[dot-union()]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[One node, checked against what its kind takes. The functions above all end here.]] - `rationale_for` [EXTRACTED]
- [[Shape_4]] - `calls` [EXTRACTED]
- [[ShapeError]] - `calls` [EXTRACTED]
- [[_plain()]] - `calls` [EXTRACTED]
- [[build()_3]] - `calls` [INFERRED]
- [[rebuilt()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_47