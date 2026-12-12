---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L261"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# .__init__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:261](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:261)

```python
    def __init__(self, handle, motions: Motions):
        try:
            numbers = np.zeros(6, dtype=np.uint64)
            seconds = np.zeros(3)
            device = c.create_string_buffer(_ROOM)
            _lib.fg_result_about(handle, numbers.ctypes.data, seconds.ctypes.data, device, _ROOM)
            versions, runs, self.solids, self.prepared, copied, self.devices = map(int, numbers)
            self.copied = bool(copied)
            self.preparing, self.building, self.scoring = map(float, seconds)
            self.device = _said(device)
            floats = np.zeros((versions, runs, 6), dtype=np.float32)
            counts = np.zeros((versions, runs, 6), dtype=np.uint32)
            self.node = np.zeros((versions, runs), dtype=np.uint64)
            _lib.fg_result_read(
                handle, floats.ctypes.data, counts.ctypes.data, self.node.ctypes.data
            )
            self.patch = np.zeros((versions, runs), dtype=np.uint64)
            _lib.fg_result_patches(handle, self.patch.ctypes.data)
            self.clearance, self.bound, self.at_least = (floats[..., k] for k in range(3))
            self.way_out = floats[..., 3:]
            pose, self.ball, self.what, self.face, self.cuts, self.unsure = (
                counts[..., k] for k in range(6)
            )
            self.step = pose % motions.steps
            self.miss = motions.tool.miss
            self.problems = {}
            # Only a version that cannot be built is unsure at every step of every motion.
            for v in np.flatnonzero((self.unsure == motions.steps).all(axis=1)):
                text = c.create_string_buffer(_ROOM)
                _lib.fg_result_problem(handle, int(v), text, _ROOM)
                if text.value:
                    self.problems[int(v)] = _said(text)
        finally:
            _lib.fg_result_free(handle)
```
<!-- context:end -->

## Connections
- [[Motions_1]] - `references` [EXTRACTED]
- [[Result_1]] - `method` [EXTRACTED]
- [[_said()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188