---
source_file: "python/examples/block_with_hole.py"
type: "code"
community: "Community 32"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# block_with_hole.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [python/examples/block_with_hole.py](vscode://file/C:/Users/3agamawy/fieldgeom/python/examples/block_with_hole.py) · 26 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```python
"""A block with a drilled hole, written in Python and saved as a shape file.

    python block_with_hole.py block_with_hole.shape.json

The file it writes is tests/data/shape/block_with_hole.shape.json, byte for byte.
"""
```

> [!abstract]- Full source (26 lines)
> ```python
> """A block with a drilled hole, written in Python and saved as a shape file.
>
>     python block_with_hole.py block_with_hole.shape.json
>
> The file it writes is tests/data/shape/block_with_hole.shape.json, byte for byte.
> """
>
> import sys
>
> from fieldgeom import shapes
>
>
> def build():
>     d = shapes.Design()
>     hole = d.param("hole_diameter", 10)
>     block = d.box(40, 30, 12, name="block")
>     drill = d.cylinder(hole, 20, name="drill")
>     return d, d.difference(block, drill, name="block with hole")
>
>
> if __name__ == "__main__":
>     design, part = build()
>     if len(sys.argv) > 1:
>         design.save(sys.argv[1], part)
>     else:
>         sys.stdout.write(design.to_json(part))
> ```
<!-- context:end -->

## Connections
- [[A block with a drilled hole, written in Python and saved as a shape file.…]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `imports_from` [EXTRACTED]
- [[build()_1]] - `contains` [EXTRACTED]
- [[shapes.py]] - `imports_from` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32