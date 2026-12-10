---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 143"
location: "L274"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_143
---

# .load_bytes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:274](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:274)

```python
    def load_bytes(self, data: bytes, name: str = "part") -> Scene:
        why = c.create_string_buffer(_ROOM)
        handle = _lib.fg_load(self._handle, name.encode(), data, len(data), why, _ROOM)
        if not handle:
            raise Error(f"{name}: {_said(why)}")
        return Scene(handle)
```
<!-- context:end -->

## Connections
- [[dot-load()_4]] - `calls` [EXTRACTED]
- [[Engine_2]] - `method` [EXTRACTED]
- [[Scene_2]] - `calls` [EXTRACTED]
- [[_said()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_143