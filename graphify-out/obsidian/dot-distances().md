---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L337"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# .distances()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:337](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:337)

```python
    def distances(self, scene: Scene, points, within: float = 0.001, faces: bool = False):
        """The distances at points (n, 3), how far off each can be, and which are exact.

        The others are only bounds. within=0 asks the slow reference. With faces=True a fourth
        array follows: the provenance record of the nearest face at each point, see face_id().
        """
        points = _doubles(points, None, 3)
        n = len(points)
        value, error, state = np.zeros(n), np.zeros(n), np.zeros(n, dtype=np.uint8)
        patch = np.zeros(n, dtype=np.uint64) if faces else None
        why = c.create_string_buffer(_ROOM)
        if _lib.fg_distances(
            self._handle,
            scene._handle,
            points.ctypes.data,
            n,
            within,
            value.ctypes.data,
            error.ctypes.data,
            state.ctypes.data,
            patch.ctypes.data if faces else None,
            why,
            _ROOM,
        ):
            raise Error(_said(why))
        if faces:
            return value, error, state.astype(bool), patch
        return value, error, state.astype(bool)
```
<!-- context:end -->

## Connections
- [[Engine_2]] - `method` [EXTRACTED]
- [[Scene_2]] - `references` [EXTRACTED]
- [[The distances at points (n, 3), how far off each can be, and which are exact.…]] - `rationale_for` [EXTRACTED]
- [[_doubles()]] - `calls` [EXTRACTED]
- [[_said()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188