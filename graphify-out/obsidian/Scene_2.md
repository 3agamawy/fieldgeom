---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L125"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# Scene

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:125](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:125)

```python
class Scene:
    """A part, a fixture or anything else that was loaded."""

    def __init__(self, handle):
        self._handle = handle
        box = np.zeros(6)
        text = c.create_string_buffer(_ROOM)
        length = _lib.fg_scene_about(handle, box.ctypes.data, text, _ROOM)
        if length >= _ROOM:
            text = c.create_string_buffer(length + 1)
            _lib.fg_scene_about(handle, box.ctypes.data, text, length + 1)
        about = json.loads(_said(text))
        self.box = box.reshape(2, 3)
        self.is_design = about["design"]
        self.sizes = about["sizes"]

    def __del__(self):
        if getattr(self, "_handle", None):
            _lib.fg_scene_free(self._handle)

    def round_features(self) -> dict:
        """The round features of an imported part: holes, countersinks, seats, bosses, cones and
        round walls, each `recognized`, `ambiguous` or `unsupported` with its reason. The list is
        the engine's own, the one `fg features --json` prints under "round". A design has no
        imported solid, and so an empty list."""
        text = c.create_string_buffer(_ROOM)
        length = _lib.fg_round_features(self._handle, text, _ROOM)
        if length >= _ROOM:
            text = c.create_string_buffer(length + 1)
            length = _lib.fg_round_features(self._handle, text, length + 1)
        if length < 0:
            raise Error(_said(text))
        return json.loads(_said(text))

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
- [[dot-__del__()_2]] - `method` [EXTRACTED]
- [[dot-__init__()_3]] - `method` [EXTRACTED]
- [[dot-changed()]] - `method` [EXTRACTED]
- [[dot-distances()]] - `references` [EXTRACTED]
- [[dot-load()_4]] - `references` [EXTRACTED]
- [[dot-load_bytes()]] - `calls` [EXTRACTED]
- [[dot-round_features()_1]] - `method` [EXTRACTED]
- [[dot-simulate()_2]] - `references` [EXTRACTED]
- [[A part, a fixture or anything else that was loaded.]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188