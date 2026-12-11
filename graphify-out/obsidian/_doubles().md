---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 32"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# _doubles()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:117](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:117)

```python
def _doubles(values, *shape) -> np.ndarray:
    out = np.ascontiguousarray(values, dtype=np.float64)
    if len(shape) != out.ndim or any(n is not None and n != m for n, m in zip(shape, out.shape)):
        raise ValueError(f"expected an array of shape {shape}, not {out.shape}")
    return out
```
<!-- context:end -->

## Connections
- [[dot-__init__()_7]] - `calls` [EXTRACTED]
- [[dot-distances()]] - `calls` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]
- [[ndarray]] - `references` [EXTRACTED]
- [[numpy]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32