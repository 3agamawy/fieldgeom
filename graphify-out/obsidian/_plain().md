---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L304"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# _plain()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:304](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:304)

```python
def _plain(value, what) -> float:
    if isinstance(value, Param):
        raise ShapeError(f"{what} must be a number here, not a parameter")
    if isinstance(value, bool) or not isinstance(value, (int, float)):
        raise ShapeError(f"{what} must be a number, and {value!r} is not one")
    number = float(value)
    if not math.isfinite(number):
        raise ShapeError(f"{what} must be a finite number, and {value!r} is not")
    return number
```
<!-- context:end -->

## Connections
- [[dot-node()_2]] - `calls` [EXTRACTED]
- [[dot-param()_1]] - `calls` [EXTRACTED]
- [[dot-turn()]] - `calls` [EXTRACTED]
- [[ShapeError]] - `calls` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[shapes.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377