---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# .changed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:159](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:159)

```python
    def changed(self, **sizes) -> "Scene":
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
- [[26. Warm re-evaluation in place when a parameter changes]] - `references` [INFERRED]
- [[Scene_2]] - `method` [EXTRACTED]
- [[The same design with other sizes.]] - `rationale_for` [EXTRACTED]
- [[_said()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188