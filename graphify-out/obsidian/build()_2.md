---
source_file: "python/examples/block_with_hole.py"
type: "code"
community: "Community 47"
location: "L13"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_47
---

# build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[block_with_hole.py]] · [python/examples/block_with_hole.py:13](vscode://file/C:/Users/3agamawy/fieldgeom/python/examples/block_with_hole.py:13)

```python
def build():
    d = shapes.Design()
    hole = d.param("hole_diameter", 10)
    block = d.box(40, 30, 12, name="block")
    drill = d.cylinder(hole, 20, name="drill")
    return d, d.difference(block, drill, name="block with hole")
```
<!-- context:end -->

## Connections
- [[dot-box()_6]] - `calls` [INFERRED]
- [[dot-cylinder()]] - `calls` [INFERRED]
- [[dot-difference()]] - `calls` [INFERRED]
- [[dot-param()_1]] - `calls` [INFERRED]
- [[Design_2]] - `calls` [EXTRACTED]
- [[block_with_hole.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_47