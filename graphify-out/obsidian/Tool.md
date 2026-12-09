---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 258"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# Tool

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:118](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:118)

```python
class Tool:
    """A tool as balls: x, y, z and radius, with the tip at 0 and the axis along z.

    The tool can stick out of its balls by `miss`. The balls from number `holder` on are those of
    the holder, and they can be larger than it by `larger`.
    """

    def __init__(self, balls, miss: float = 0.0, holder: int | None = None, larger: float = 0.0):
        self.balls = np.ascontiguousarray(balls, dtype=np.float32).reshape(-1, 4)
        self.miss = float(miss)
        self.holder = len(self.balls) if holder is None else int(holder)
        self.larger = float(larger)
```
<!-- context:end -->

## Connections
- [[dot-__init__()_8]] - `references` [EXTRACTED]
- [[dot-__init__()_9]] - `method` [EXTRACTED]
- [[A tool as balls x, y, z and radius, with the tip at 0 and the axis along z.…]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]
- [[ball_nose()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258