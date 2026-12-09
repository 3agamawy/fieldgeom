---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 161"
location: "L187"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_161
---

# .__del__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:187](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:187)

```python
    def __del__(self):
        if getattr(self, "_handle", None):
            _lib.fg_motions_free(self._handle)
```
<!-- context:end -->

## Connections
- [[Motions_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_161