---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 248"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# Motions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:159](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:159)

```python
class Motions:
    """Motions of a tool. Make them once and use them often: they stay on the GPU.

    places: (motions, steps, 3), where the tip is. axes: the same, the way from the tip to the
    holder. Without them the tool stands upright.
    """

    def __init__(self, tool: Tool, places, axes=None):
        places = _doubles(places, None, None, 3)
        self.runs, self.steps = places.shape[:2]
        self.tool = tool
        turns = None
        if axes is not None:
            turns = _doubles(turns_to(axes), self.runs, self.steps, 4)
        why = c.create_string_buffer(_ROOM)
        self._handle = _lib.fg_motions(
            tool.balls.ctypes.data,
            len(tool.balls),
            places.ctypes.data,
            None if turns is None else turns.ctypes.data,
            self.runs,
            self.steps,
            why,
            _ROOM,
        )
        if not self._handle:
            raise Error(_said(why))

    def __del__(self):
        if getattr(self, "_handle", None):
            _lib.fg_motions_free(self._handle)
```
<!-- context:end -->

## Connections
- [[dot-__del__()_1]] - `method` [EXTRACTED]
- [[dot-__init__()_4]] - `references` [EXTRACTED]
- [[dot-__init__()_8]] - `method` [EXTRACTED]
- [[dot-simulate()_2]] - `references` [EXTRACTED]
- [[Motions of a tool. Make them once and use them often they stay on the GPU.…]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248