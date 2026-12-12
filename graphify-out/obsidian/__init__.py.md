---
source_file: "python/fieldgeom/__init__.py"
type: "code"
community: "Community 32"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# __init__.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [python/fieldgeom/__init__.py](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/__init__.py) · 402 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table

Opening comment:

```python
"""fieldgeom from Python: load parts, ask distances, and simulate very many tool motions.

The engine runs inside this process and stays loaded. Arrays are numpy arrays and are handed over
as they are. Lengths are in millimetres, and distances are negative inside the material.

    import numpy as np
    import fieldgeom as fg

    engine = fg.Engine()
    part = engine.load("part.shape.json")          # or a STEP file
    vise = engine.load("vise.shape.json")
    tool = fg.ball_nose(radius=3, length=45, holder_radius=12, holder_length=60)
    motions = fg.Motions(tool, places)             # places: (motions, steps, 3), where the tip is
    result = engine.simulate(part, motions, around=[(vise, (0, 0, -20))],
                             sizes={"hole_radius": np.linspace(4, 6, 1000)})
    result.clear(0.5)                              # (versions, motions): certainly 0.5 mm clear?

A motion is only looked at in the places it is given. Keep them closer together than the clearance
that matters.
"""
```

> [!abstract]- Full source (402 lines)
> ```python
> """fieldgeom from Python: load parts, ask distances, and simulate very many tool motions.
>
> The engine runs inside this process and stays loaded. Arrays are numpy arrays and are handed over
> as they are. Lengths are in millimetres, and distances are negative inside the material.
>
>     import numpy as np
>     import fieldgeom as fg
>
>     engine = fg.Engine()
>     part = engine.load("part.shape.json")          # or a STEP file
>     vise = engine.load("vise.shape.json")
>     tool = fg.ball_nose(radius=3, length=45, holder_radius=12, holder_length=60)
>     motions = fg.Motions(tool, places)             # places: (motions, steps, 3), where the tip is
>     result = engine.simulate(part, motions, around=[(vise, (0, 0, -20))],
>                              sizes={"hole_radius": np.linspace(4, 6, 1000)})
>     result.clear(0.5)                              # (versions, motions): certainly 0.5 mm clear?
>
> A motion is only looked at in the places it is given. Keep them closer together than the clearance
> that matters.
> """
>
> from __future__ import annotations
>
> import ctypes as c
> import json
> import os
> import sys
> from pathlib import Path
>
> import numpy as np
>
> _ABI = 3
> _ROOM = 4096
> FAR = 1e30  # a clearance this large: none is known
>
>
> def _find() -> c.CDLL:
>     name = "fieldgeom_native.dll" if sys.platform == "win32" else "libfieldgeom_native.so"
>     path = Path(os.environ.get("FIELDGEOM_NATIVE", Path(__file__).with_name(name)))
>     if not path.exists():
>         raise ImportError(f"{path} is missing: build the target fieldgeom_native")
>     lib = c.CDLL(str(path))
>     if lib.fg_abi() != _ABI:
>         raise ImportError(f"{path} is from another version of fieldgeom")
>     p, s, i, u32, u64, d = c.c_void_p, c.c_char_p, c.c_int, c.c_uint32, c.c_uint64, c.c_double
>     for function, result, arguments in (
>         ("fg_engine", p, (c.c_uint, i, p, i)),
>         ("fg_engine_free", None, (p,)),
>         ("fg_load", p, (p, s, s, u64, p, i)),
>         ("fg_scene_free", None, (p,)),
>         ("fg_scene_about", i, (p, p, p, i)),
>         ("fg_round_features", i, (p, p, i)),
>         ("fg_changed", p, (p, s, p, p, i)),
>         ("fg_distances", i, (p, p, p, u64, d, p, p, p, p, p, i)),
>         ("fg_tool", i, (p, p, i, p)),
>         ("fg_motions", p, (p, u32, p, p, u32, u32, p, i)),
>         ("fg_motions_free", None, (p,)),
>         ("fg_simulate", p, (p, p, p, p, u32, p, s, p, u64, d, i, p, i)),
>         ("fg_result_free", None, (p,)),
>         ("fg_result_about", None, (p, p, p, p, i)),
>         ("fg_result_read", None, (p, p, p, p)),
>         ("fg_result_patches", None, (p, p)),
>         ("fg_result_problem", None, (p, u32, p, i)),
>     ):
>         getattr(lib, function).restype = result
>         getattr(lib, function).argtypes = arguments
>     return lib
>
>
> _lib = _find()
>
> # The provenance record of a surface, the Face ID: one whole number of 64 bits that says which
> # surface an answer belongs to (include/fieldgeom/core/patch_id.h). These numbers are fixed.
> ROLES = {
>     0: "none",
>     1: "imported_face",
>     2: "primitive_face",
>     3: "feature_face",
>     16: "swept_cut",
>     17: "cutting_flute",
>     18: "non_center_core",
>     19: "neck_relief",
>     20: "shank",
>     21: "holder_taper",
>     32: "blend",
> }
> NO_FACE = 262143  # parent_a of an answer that names no face
>
>
> def face_id(patch):
>     """The four numbers of provenance records: role, op_id, parent_a, parent_b.
>
>     `patch` is one record or an array of them (uint64). For a face of today, op_id is the node
>     that owns the surface, parent_a the node's own face number and parent_b its placement.
>     """
>     bits = np.asarray(patch, dtype=np.uint64)
>     return (
>         (bits >> np.uint64(56)).astype(np.uint8),
>         (bits >> np.uint64(36)) & np.uint64(0xFFFFF),
>         ((bits >> np.uint64(18)) & np.uint64(0x3FFFF)).astype(np.uint32),
>         (bits & np.uint64(0x3FFFF)).astype(np.uint32),
>     )
>
>
> def face_id_text(patch) -> str:
>     """One record as the engine writes it in JSON: 16 hexadecimal digits."""
>     return f"{int(patch):016x}"
>
>
> class Error(RuntimeError):
>     """The engine says why it cannot do something."""
>
>
> def _said(text) -> str:
>     return text.value.decode("utf-8", "replace")
>
>
> def _doubles(values, *shape) -> np.ndarray:
>     out = np.ascontiguousarray(values, dtype=np.float64)
>     if len(shape) != out.ndim or any(n is not None and n != m for n, m in zip(shape, out.shape)):
>         raise ValueError(f"expected an array of shape {shape}, not {out.shape}")
>     return out
>
>
> class Scene:
>     """A part, a fixture or anything else that was loaded."""
>
>     def __init__(self, handle):
>         self._handle = handle
>         box = np.zeros(6)
>         text = c.create_string_buffer(_ROOM)
>         length = _lib.fg_scene_about(handle, box.ctypes.data, text, _ROOM)
>         if length >= _ROOM:
>             text = c.create_string_buffer(length + 1)
>             _lib.fg_scene_about(handle, box.ctypes.data, text, length + 1)
>         about = json.loads(_said(text))
>         self.box = box.reshape(2, 3)
>         self.is_design = about["design"]
>         self.sizes = about["sizes"]
>
>     def __del__(self):
>         if getattr(self, "_handle", None):
>             _lib.fg_scene_free(self._handle)
>
>     def round_features(self) -> dict:
>         """The round features of an imported part: holes, countersinks, seats, bosses, cones and
>         round walls, each `recognized`, `ambiguous` or `unsupported` with its reason. The list is
>         the engine's own, the one `fg features --json` prints under "round". A design has no
>         imported solid, and so an empty list."""
>         text = c.create_string_buffer(_ROOM)
>         length = _lib.fg_round_features(self._handle, text, _ROOM)
>         if length >= _ROOM:
>             text = c.create_string_buffer(length + 1)
>             length = _lib.fg_round_features(self._handle, text, length + 1)
>         if length < 0:
>             raise Error(_said(text))
>         return json.loads(_said(text))
>
>     def changed(self, **sizes) -> "Scene":
>         """The same design with other sizes."""
>         why = c.create_string_buffer(_ROOM)
>         values = np.array(list(sizes.values()), dtype=np.float64)
>         handle = _lib.fg_changed(
>             self._handle, "\n".join(sizes).encode(), values.ctypes.data, why, _ROOM
>         )
>         if not handle:
>             raise Error(_said(why))
>         return Scene(handle)
>
>
> class Tool:
>     """A tool as balls: x, y, z and radius, with the tip at 0 and the axis along z.
>
>     The tool can stick out of its balls by `miss`. The balls from number `holder` on are those of
>     the holder, and they can be larger than it by `larger`.
>     """
>
>     def __init__(self, balls, miss: float = 0.0, holder: int | None = None, larger: float = 0.0):
>         self.balls = np.ascontiguousarray(balls, dtype=np.float32).reshape(-1, 4)
>         self.miss = float(miss)
>         self.holder = len(self.balls) if holder is None else int(holder)
>         self.larger = float(larger)
>
>
> def ball_nose(radius, length, holder_radius=0.0, holder_length=0.0, miss=0.1, holder_miss=1.0):
>     """A ball-nosed tool, `length` from the tip to the holder.
>
>     The nose is exact, the shank as good as `miss`. The holder is taken too large, by up to about
>     1.5 times `holder_miss`. Smaller values take more balls, and so more time.
>     """
>     sizes = np.array(
>         [radius, length, holder_radius, holder_length, miss, holder_miss], dtype=np.float64
>     )
>     about = np.zeros(3)
>     count = _lib.fg_tool(sizes.ctypes.data, None, 0, about.ctypes.data)
>     if count <= 0:
>         raise ValueError("this is not a tool")
>     balls = np.zeros((count, 4), dtype=np.float32)
>     _lib.fg_tool(sizes.ctypes.data, balls.ctypes.data, count, about.ctypes.data)
>     return Tool(balls, about[1], about[0], about[2])
>
>
> def turns_to(axes) -> np.ndarray:
>     """The quaternions that turn the tool's axis from +z to these directions."""
>     a = np.asarray(axes, dtype=np.float64)
>     a = a / np.linalg.norm(a, axis=-1, keepdims=True)
>     q = np.stack([1.0 + a[..., 2], -a[..., 1], a[..., 0], np.zeros(a.shape[:-1])], axis=-1)
>     q[a[..., 2] < -1.0 + 1e-9] = (0.0, 1.0, 0.0, 0.0)
>     return q / np.linalg.norm(q, axis=-1, keepdims=True)
>
>
> class Motions:
>     """Motions of a tool. Make them once and use them often: they stay on the GPU.
>
>     places: (motions, steps, 3), where the tip is. axes: the same, the way from the tip to the
>     holder. Without them the tool stands upright.
>     """
>
>     def __init__(self, tool: Tool, places, axes=None):
>         places = _doubles(places, None, None, 3)
>         self.runs, self.steps = places.shape[:2]
>         self.tool = tool
>         turns = None
>         if axes is not None:
>             turns = _doubles(turns_to(axes), self.runs, self.steps, 4)
>         why = c.create_string_buffer(_ROOM)
>         self._handle = _lib.fg_motions(
>             tool.balls.ctypes.data,
>             len(tool.balls),
>             places.ctypes.data,
>             None if turns is None else turns.ctypes.data,
>             self.runs,
>             self.steps,
>             why,
>             _ROOM,
>         )
>         if not self._handle:
>             raise Error(_said(why))
>
>     def __del__(self):
>         if getattr(self, "_handle", None):
>             _lib.fg_motions_free(self._handle)
>
>
> class Result:
>     """Scores of simulated motions. Every array is (versions, motions).
>
>     clearance   the least clearance that is known, negative when the tool cuts in. FAR: none is
>     bound       how far off it can be
>     at_least    the true clearance of the tool's balls is certainly not less than this
>     step        at which step of the motion
>     what        what is nearest there: 0 the part, 1 the first of `around`
>     node, face  and which face of it
>     patch       the same as one provenance record of 64 bits, see face_id()
>     cuts        steps at which the tool cuts in
>     unsure      steps at which nobody can tell
>     way_out     (versions, motions, 3): the direction away from what is nearest
>     problems    {version: why it cannot be built}. Its scores say that nothing is known
>     """
>
>     def __init__(self, handle, motions: Motions):
>         try:
>             numbers = np.zeros(6, dtype=np.uint64)
>             seconds = np.zeros(3)
>             device = c.create_string_buffer(_ROOM)
>             _lib.fg_result_about(handle, numbers.ctypes.data, seconds.ctypes.data, device, _ROOM)
>             versions, runs, self.solids, self.prepared, copied, self.devices = map(int, numbers)
>             self.copied = bool(copied)
>             self.preparing, self.building, self.scoring = map(float, seconds)
>             self.device = _said(device)
>             floats = np.zeros((versions, runs, 6), dtype=np.float32)
>             counts = np.zeros((versions, runs, 6), dtype=np.uint32)
>             self.node = np.zeros((versions, runs), dtype=np.uint64)
>             _lib.fg_result_read(
>                 handle, floats.ctypes.data, counts.ctypes.data, self.node.ctypes.data
>             )
>             self.patch = np.zeros((versions, runs), dtype=np.uint64)
>             _lib.fg_result_patches(handle, self.patch.ctypes.data)
>             self.clearance, self.bound, self.at_least = (floats[..., k] for k in range(3))
>             self.way_out = floats[..., 3:]
>             pose, self.ball, self.what, self.face, self.cuts, self.unsure = (
>                 counts[..., k] for k in range(6)
>             )
>             self.step = pose % motions.steps
>             self.miss = motions.tool.miss
>             self.problems = {}
>             # Only a version that cannot be built is unsure at every step of every motion.
>             for v in np.flatnonzero((self.unsure == motions.steps).all(axis=1)):
>                 text = c.create_string_buffer(_ROOM)
>                 _lib.fg_result_problem(handle, int(v), text, _ROOM)
>                 if text.value:
>                     self.problems[int(v)] = _said(text)
>         finally:
>             _lib.fg_result_free(handle)
>
>     def clear(self, margin: float = 0.0) -> np.ndarray:
>         """True where the tool is certainly more than `margin` away at every step."""
>         return self.at_least - self.miss > margin
>
>
> def _frame(at) -> np.ndarray:
>     """A place (3 numbers), or an origin with x, y and z axes (4 by 3)."""
>     at = np.asarray(at, dtype=np.float64)
>     if at.shape == (3,):
>         return np.concatenate([at, np.eye(3).ravel()])
>     if at.shape != (4, 3) or not np.allclose(at[1:] @ at[1:].T, np.eye(3), atol=1e-9):
>         raise ValueError("a place is 3 numbers, or an origin and three unit axes (4 by 3)")
>     if np.linalg.det(at[1:]) < 0:
>         raise ValueError("the axes are mirrored")
>     return at.ravel()
>
>
> class Engine:
>     """Stays loaded, with what it has prepared, for as long as it is kept."""
>
>     def __init__(self, threads: int | None = None, gpu: bool = True):
>         why = c.create_string_buffer(_ROOM)
>         self._handle = _lib.fg_engine(threads or min(8, os.cpu_count() or 1), gpu, why, _ROOM)
>         if not self._handle:
>             raise Error(_said(why))
>
>     def __del__(self):
>         if getattr(self, "_handle", None):
>             _lib.fg_engine_free(self._handle)
>
>     def load(self, path) -> Scene:
>         """A STEP file or a shape file."""
>         return self.load_bytes(Path(path).read_bytes(), Path(path).name)
>
>     def load_bytes(self, data: bytes, name: str = "part") -> Scene:
>         why = c.create_string_buffer(_ROOM)
>         handle = _lib.fg_load(self._handle, name.encode(), data, len(data), why, _ROOM)
>         if not handle:
>             raise Error(f"{name}: {_said(why)}")
>         return Scene(handle)
>
>     def distances(self, scene: Scene, points, within: float = 0.001, faces: bool = False):
>         """The distances at points (n, 3), how far off each can be, and which are exact.
>
>         The others are only bounds. within=0 asks the slow reference. With faces=True a fourth
>         array follows: the provenance record of the nearest face at each point, see face_id().
>         """
>         points = _doubles(points, None, 3)
>         n = len(points)
>         value, error, state = np.zeros(n), np.zeros(n), np.zeros(n, dtype=np.uint8)
>         patch = np.zeros(n, dtype=np.uint64) if faces else None
>         why = c.create_string_buffer(_ROOM)
>         if _lib.fg_distances(
>             self._handle,
>             scene._handle,
>             points.ctypes.data,
>             n,
>             within,
>             value.ctypes.data,
>             error.ctypes.data,
>             state.ctypes.data,
>             patch.ctypes.data if faces else None,
>             why,
>             _ROOM,
>         ):
>             raise Error(_said(why))
>         if faces:
>             return value, error, state.astype(bool), patch
>         return value, error, state.astype(bool)
>
>     def simulate(
>         self, part: Scene | None, motions: Motions, around=(), sizes=None, tolerance=0.01,
>         by_faces=False,
>     ) -> Result:
>         """Scores every motion against every version of the part.
>
>         around: (scene, place) for the fixture and whatever else stands there. A place is x, y, z,
>         or an origin with three axes. sizes: {name: values}, one value for each version.
>         by_faces: for one version of a complex design and very many motions.
>         """
>         around = list(around)
>         handles = (c.c_void_p * max(1, len(around)))(*(s._handle for s, _ in around))
>         frames = np.array([_frame(at) for _, at in around], dtype=np.float64)
>         names = list(sizes or {})
>         values = np.zeros(0)
>         if names:
>             rows = np.broadcast_arrays(*(np.atleast_1d(sizes[n]) for n in names))
>             values = np.ascontiguousarray(np.stack(rows, axis=-1), dtype=np.float64)
>         why = c.create_string_buffer(_ROOM)
>         handle = _lib.fg_simulate(
>             self._handle,
>             None if part is None else part._handle,
>             handles,
>             frames.ctypes.data,
>             len(around),
>             motions._handle,
>             "\n".join(names).encode(),
>             values.ctypes.data,
>             values.size,
>             tolerance,
>             by_faces,
>             why,
>             _ROOM,
>         )
>         if not handle:
>             raise Error(_said(why))
>         return Result(handle, motions)
> ```
<!-- context:end -->

## Connections
- [[Engine_2]] - `contains` [EXTRACTED]
- [[Error]] - `contains` [EXTRACTED]
- [[Json]] - `imports` [EXTRACTED]
- [[Motions_1]] - `contains` [EXTRACTED]
- [[Result_1]] - `contains` [EXTRACTED]
- [[Scene_3]] - `contains` [EXTRACTED]
- [[Tool]] - `contains` [EXTRACTED]
- [[_doubles()]] - `contains` [EXTRACTED]
- [[_find()]] - `contains` [EXTRACTED]
- [[_frame()]] - `contains` [EXTRACTED]
- [[_said()]] - `contains` [EXTRACTED]
- [[ball_nose()]] - `contains` [EXTRACTED]
- [[block_with_hole.py]] - `imports_from` [EXTRACTED]
- [[ctypes]] - `imports` [EXTRACTED]
- [[face_id()]] - `contains` [EXTRACTED]
- [[face_id_text()]] - `contains` [EXTRACTED]
- [[fieldgeom from Python load parts, ask distances, and simulate very many tool…]] - `rationale_for` [EXTRACTED]
- [[numpy]] - `imports` [EXTRACTED]
- [[one_of_everything.py]] - `imports_from` [EXTRACTED]
- [[os]] - `imports` [EXTRACTED]
- [[pathlib]] - `imports_from` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]
- [[test_fieldgeom.py]] - `imports` [EXTRACTED]
- [[test_readme.py]] - `imports` [EXTRACTED]
- [[test_shapes.py]] - `imports_from` [EXTRACTED]
- [[turns_to()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32