---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 258"
location: "L125"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# .__init__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:125](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:125)

```python
    def __init__(self, balls, miss: float = 0.0, holder: int | None = None, larger: float = 0.0):
        self.balls = np.ascontiguousarray(balls, dtype=np.float32).reshape(-1, 4)
        self.miss = float(miss)
        self.holder = len(self.balls) if holder is None else int(holder)
        self.larger = float(larger)
```
<!-- context:end -->

## Connections
- [[Tool]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258