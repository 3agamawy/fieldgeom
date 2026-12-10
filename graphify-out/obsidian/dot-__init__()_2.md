---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 143"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_143
---

# .__init__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:166](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:166)

```python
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
```
<!-- context:end -->

## Connections
- [[Motions_1]] - `method` [EXTRACTED]
- [[Tool]] - `references` [EXTRACTED]
- [[_doubles()]] - `calls` [EXTRACTED]
- [[_said()]] - `calls` [EXTRACTED]
- [[turns_to()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_143