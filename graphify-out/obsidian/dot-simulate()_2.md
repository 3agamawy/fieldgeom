---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 230"
location: "L305"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# .simulate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:305](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:305)

```python
    def simulate(
        self, part: Scene | None, motions: Motions, around=(), sizes=None, tolerance=0.01,
        by_faces=False,
    ) -> Result:
        """Scores every motion against every version of the part.

        around: (scene, place) for the fixture and whatever else stands there. A place is x, y, z,
        or an origin with three axes. sizes: {name: values}, one value for each version.
        by_faces: for one version of a complex design and very many motions.
        """
        around = list(around)
        handles = (c.c_void_p * max(1, len(around)))(*(s._handle for s, _ in around))
        frames = np.array([_frame(at) for _, at in around], dtype=np.float64)
        names = list(sizes or {})
        values = np.zeros(0)
        if names:
            rows = np.broadcast_arrays(*(np.atleast_1d(sizes[n]) for n in names))
            values = np.ascontiguousarray(np.stack(rows, axis=-1), dtype=np.float64)
        why = c.create_string_buffer(_ROOM)
        handle = _lib.fg_simulate(
            self._handle,
            None if part is None else part._handle,
            handles,
            frames.ctypes.data,
            len(around),
            motions._handle,
            "\n".join(names).encode(),
            values.ctypes.data,
            values.size,
            tolerance,
            by_faces,
            why,
            _ROOM,
        )
        if not handle:
            raise Error(_said(why))
        return Result(handle, motions)
```
<!-- context:end -->

## Connections
- [[Engine_2]] - `method` [EXTRACTED]
- [[Motions_1]] - `references` [EXTRACTED]
- [[Result_1]] - `calls` [EXTRACTED]
- [[Scene_2]] - `references` [EXTRACTED]
- [[Scores every motion against every version of the part. around (scene, place)…]] - `rationale_for` [EXTRACTED]
- [[_frame()]] - `calls` [EXTRACTED]
- [[_said()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230