---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L203"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# turns_to()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:203](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:203)

```python
def turns_to(axes) -> np.ndarray:
    """The quaternions that turn the tool's axis from +z to these directions."""
    a = np.asarray(axes, dtype=np.float64)
    a = a / np.linalg.norm(a, axis=-1, keepdims=True)
    q = np.stack([1.0 + a[..., 2], -a[..., 1], a[..., 0], np.zeros(a.shape[:-1])], axis=-1)
    q[a[..., 2] < -1.0 + 1e-9] = (0.0, 1.0, 0.0, 0.0)
    return q / np.linalg.norm(q, axis=-1, keepdims=True)
```
<!-- context:end -->

## Connections
- [[dot-__init__()_1]] - `calls` [EXTRACTED]
- [[The quaternions that turn the tool's axis from +z to these directions.]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]
- [[ndarray]] - `references` [EXTRACTED]
- [[numpy]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188