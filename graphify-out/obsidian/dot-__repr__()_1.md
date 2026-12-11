---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .__repr__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:88](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:88)

```python
    def __repr__(self):
        node = self.design._nodes[self.id - 1]
        return f"Shape(#{self.id} {node['kind']})"
```
<!-- context:end -->

## Connections
- [[Shape_4]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_47