---
source_file: "python/fieldgeom/__init__.py"
type: "rationale"
community: "Community 235"
location: "L107"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_235
---

# The same design with other sizes.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[__init__.py|python/fieldgeom/__init__.py]] · [python/fieldgeom/__init__.py:107-115](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:107)

```python
        """The same design with other sizes."""
        why = c.create_string_buffer(_ROOM)
        values = np.array(list(sizes.values()), dtype=np.float64)
        handle = _lib.fg_changed(
            self._handle, "\n".join(sizes).encode(), values.ctypes.data, why, _ROOM
        )
        if not handle:
            raise Error(_said(why))
        return Scene(handle)
```
<!-- context:end -->

## Connections
- [[dot-changed()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_235