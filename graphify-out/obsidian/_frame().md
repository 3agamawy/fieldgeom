---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 258"
location: "L245"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# _frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:245](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:245)

```python
def _frame(at) -> np.ndarray:
    """A place (3 numbers), or an origin with x, y and z axes (4 by 3)."""
    at = np.asarray(at, dtype=np.float64)
    if at.shape == (3,):
        return np.concatenate([at, np.eye(3).ravel()])
    if at.shape != (4, 3) or not np.allclose(at[1:] @ at[1:].T, np.eye(3), atol=1e-9):
        raise ValueError("a place is 3 numbers, or an origin and three unit axes (4 by 3)")
    if np.linalg.det(at[1:]) < 0:
        raise ValueError("the axes are mirrored")
    return at.ravel()
```
<!-- context:end -->

## Connections
- [[dot-simulate()_2]] - `calls` [EXTRACTED]
- [[A place (3 numbers), or an origin with x, y and z axes (4 by 3).]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]
- [[ndarray]] - `references` [EXTRACTED]
- [[numpy]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258