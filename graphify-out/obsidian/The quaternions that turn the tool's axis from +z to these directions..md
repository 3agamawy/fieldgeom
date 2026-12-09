---
source_file: "python/fieldgeom/__init__.py"
type: "rationale"
community: "Community 258"
location: "L151"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_258
---

# The quaternions that turn the tool's axis from +z to these directions.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[__init__.py|python/fieldgeom/__init__.py]] · [python/fieldgeom/__init__.py:151-156](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:151)

```python
    """The quaternions that turn the tool's axis from +z to these directions."""
    a = np.asarray(axes, dtype=np.float64)
    a = a / np.linalg.norm(a, axis=-1, keepdims=True)
    q = np.stack([1.0 + a[..., 2], -a[..., 1], a[..., 0], np.zeros(a.shape[:-1])], axis=-1)
    q[a[..., 2] < -1.0 + 1e-9] = (0.0, 1.0, 0.0, 0.0)
    return q / np.linalg.norm(q, axis=-1, keepdims=True)
```
<!-- context:end -->

## Connections
- [[turns_to()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_258