---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 32"
location: "L307"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# .__del__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:307](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:307)

```python
    def __del__(self):
        if getattr(self, "_handle", None):
            _lib.fg_engine_free(self._handle)
```
<!-- context:end -->

## Connections
- [[Engine_2]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32