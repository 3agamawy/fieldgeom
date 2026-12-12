---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# .param()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:129](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:129)

```python
    def param(self, name, value) -> Param:
        if not isinstance(name, str):
            raise ShapeError("the name of a parameter must be text")
        if name and any(p.name == name for p in self._params):
            raise ShapeError(f"the name {name!r} is used twice for a parameter")
        p = Param(self, len(self._params) + 1, name, _plain(value, f"parameter {name!r}"))
        self._params.append(p)
        return p
```
<!-- context:end -->

## Connections
- [[Design_2]] - `method` [EXTRACTED]
- [[Param_1]] - `calls` [EXTRACTED]
- [[ShapeError]] - `calls` [EXTRACTED]
- [[_plain()]] - `calls` [EXTRACTED]
- [[build()_2]] - `calls` [INFERRED]
- [[build()_3]] - `calls` [INFERRED]
- [[rebuilt()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_377