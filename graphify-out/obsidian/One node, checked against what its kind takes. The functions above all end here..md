---
source_file: "python/fieldgeom/shapes.py"
type: "rationale"
community: "Community 47"
location: "L231"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_47
---

# One node, checked against what its kind takes. The functions above all end here.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[shapes.py|python/fieldgeom/shapes.py]] · [python/fieldgeom/shapes.py:231-255](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:231)

```python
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
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_47