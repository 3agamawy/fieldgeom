---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 171"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_171
---

# ball_nose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:132](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:132)

```python
def ball_nose(radius, length, holder_radius=0.0, holder_length=0.0, miss=0.1, holder_miss=1.0):
    """A ball-nosed tool, `length` from the tip to the holder.

    The nose is exact, the shank as good as `miss`. The holder is taken too large, by up to about
    1.5 times `holder_miss`. Smaller values take more balls, and so more time.
    """
    sizes = np.array(
        [radius, length, holder_radius, holder_length, miss, holder_miss], dtype=np.float64
    )
    about = np.zeros(3)
    count = _lib.fg_tool(sizes.ctypes.data, None, 0, about.ctypes.data)
    if count <= 0:
        raise ValueError("this is not a tool")
    balls = np.zeros((count, 4), dtype=np.float32)
    _lib.fg_tool(sizes.ctypes.data, balls.ctypes.data, count, about.ctypes.data)
    return Tool(balls, about[1], about[0], about[2])
```
<!-- context:end -->

## Connections
- [[A ball-nosed tool, `length` from the tip to the holder. The nose is exact, the…]] - `rationale_for` [EXTRACTED]
- [[Tool]] - `calls` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]
- [[numpy]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_171