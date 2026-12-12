---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L316"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# .__init__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:316](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:316)

```python
    def __init__(self, threads: int | None = None, gpu: bool = True):
        why = c.create_string_buffer(_ROOM)
        self._handle = _lib.fg_engine(threads or min(8, os.cpu_count() or 1), gpu, why, _ROOM)
        if not self._handle:
            raise Error(_said(why))
```
<!-- context:end -->

## Connections
- [[Engine_2]] - `method` [EXTRACTED]
- [[_said()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188