---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# .__init__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:128](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:128)

```python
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
```
<!-- context:end -->

## Connections
- [[Scene_3]] - `method` [EXTRACTED]
- [[_said()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188