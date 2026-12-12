---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 47"
location: "L220"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_47
---

# .difference()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:220](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:220)

```python
    def difference(self, first, *others, name="") -> Shape:
        """The first shape minus all the others."""
        return self.node("difference", (first, *others), (), name)
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[Design_2]] - `method` [EXTRACTED]
- [[Shape_4]] - `references` [EXTRACTED]
- [[The first shape minus all the others.]] - `rationale_for` [EXTRACTED]
- [[build()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_47