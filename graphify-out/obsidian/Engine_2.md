---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 188"
location: "L313"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# Engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[__init__.py]] · [python/fieldgeom/__init__.py:313](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:313)

```python
class Engine:
    """Stays loaded, with what it has prepared, for as long as it is kept."""

    def __init__(self, threads: int | None = None, gpu: bool = True):
        why = c.create_string_buffer(_ROOM)
        self._handle = _lib.fg_engine(threads or min(8, os.cpu_count() or 1), gpu, why, _ROOM)
        if not self._handle:
            raise Error(_said(why))

    def __del__(self):
        if getattr(self, "_handle", None):
            _lib.fg_engine_free(self._handle)

    def load(self, path) -> Scene:
        """A STEP file or a shape file."""
        return self.load_bytes(Path(path).read_bytes(), Path(path).name)

    def load_bytes(self, data: bytes, name: str = "part") -> Scene:
        why = c.create_string_buffer(_ROOM)
        handle = _lib.fg_load(self._handle, name.encode(), data, len(data), why, _ROOM)
        if not handle:
            raise Error(f"{name}: {_said(why)}")
        return Scene(handle)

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
```
*… 10 more lines: [python/fieldgeom/__init__.py:313-402](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py:313)*
<!-- context:end -->

## Connections
- [[dot-__del__()]] - `method` [EXTRACTED]
- [[dot-__init__()]] - `method` [EXTRACTED]
- [[dot-distances()]] - `method` [EXTRACTED]
- [[dot-load()_4]] - `method` [EXTRACTED]
- [[dot-load_bytes()]] - `method` [EXTRACTED]
- [[dot-simulate()_2]] - `method` [EXTRACTED]
- [[Stays loaded, with what it has prepared, for as long as it is kept.]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188