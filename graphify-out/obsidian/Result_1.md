---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L245"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# Result

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:245](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:245)

```python
class Result:
    """Scores of simulated motions. Every array is (versions, motions).

    clearance   the least clearance that is known, negative when the tool cuts in. FAR: none is
    bound       how far off it can be
    at_least    the true clearance of the tool's balls is certainly not less than this
    step        at which step of the motion
    what        what is nearest there: 0 the part, 1 the first of `around`
    node, face  and which face of it
    patch       the same as one provenance record of 64 bits, see face_id()
    cuts        steps at which the tool cuts in
    unsure      steps at which nobody can tell
    way_out     (versions, motions, 3): the direction away from what is nearest
    problems    {version: why it cannot be built}. Its scores say that nothing is known
    """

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

    def clear(self, margin: float = 0.0) -> np.ndarray:
        """True where the tool is certainly more than `margin` away at every step."""
        return self.at_least - self.miss > margin
```
<!-- context:end -->

## Connections
- [[dot-__init__()_1]] - `method` [EXTRACTED]
- [[dot-clear()]] - `method` [EXTRACTED]
- [[dot-simulate()_2]] - `calls` [EXTRACTED]
- [[Scores of simulated motions. Every array is (versions, motions). clearance the…]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188