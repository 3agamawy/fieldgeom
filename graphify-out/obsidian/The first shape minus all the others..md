---
source_file: "python/fieldgeom/shapes.py"
type: "rationale"
community: "Community 47"
location: "L221"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_47
---

# The first shape minus all the others.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[shapes.py|python/fieldgeom/shapes.py]] · [python/fieldgeom/shapes.py:221-222](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:221)

```python
        """The first shape minus all the others."""
        return self.node("difference", (first, *others), (), name)
```
<!-- context:end -->

## Connections
- [[dot-difference()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_47