---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# race.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/race.py](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py) · 298 lines

Recent commits:

- 2026-12-07 · `a3f72ff5c` · Bench: fieldgeom against Open CASCADE and CadQuery

Opening comment:

```python
"""Times Open CASCADE and CadQuery on the jobs that bench/engine_race.cpp times for fieldgeom.

  race.py prep <folder> <number of BenchCAD parts>   the parts as STEP, and the points to ask about
  race.py run <folder>                               after fg_engine_race: the other half, and a
                                                     check that the answers are the same

Open CASCADE is a test tool here and no part of the engine (docs/PROJECT_BRIEF.md). It is called
from Python, one call for each step, which adds about a microsecond to a call. Every time is the
middle one of three, except the distances, which are timed once. Results: <folder>/occt.jsonl.
"""
```

> [!abstract]- Full source (298 lines)
> ```python
> """Times Open CASCADE and CadQuery on the jobs that bench/engine_race.cpp times for fieldgeom.
>
>   race.py prep <folder> <number of BenchCAD parts>   the parts as STEP, and the points to ask about
>   race.py run <folder>                               after fg_engine_race: the other half, and a
>                                                      check that the answers are the same
>
> Open CASCADE is a test tool here and no part of the engine (docs/PROJECT_BRIEF.md). It is called
> from Python, one call for each step, which adds about a microsecond to a call. Every time is the
> middle one of three, except the distances, which are timed once. Results: <folder>/occt.jsonl.
> """
> import glob
> import json
> import multiprocessing as mp
> import os
> import random
> import struct
> import sys
> import time
>
> import cadquery as cq
> from OCP.BRep import BRep_Builder
> from OCP.BRepAlgoAPI import BRepAlgoAPI_Common, BRepAlgoAPI_Cut, BRepAlgoAPI_Fuse
> from OCP.BRepBndLib import BRepBndLib
> from OCP.BRepBuilderAPI import BRepBuilderAPI_MakeVertex
> from OCP.BRepClass3d import BRepClass3d_SolidClassifier
> from OCP.BRepExtrema import BRepExtrema_DistShapeShape
> from OCP.BRepMesh import BRepMesh_IncrementalMesh
> from OCP.BRepPrimAPI import (BRepPrimAPI_MakeBox, BRepPrimAPI_MakeCone, BRepPrimAPI_MakeCylinder,
>                              BRepPrimAPI_MakeSphere, BRepPrimAPI_MakeTorus)
> from OCP.BRepTools import BRepTools
> from OCP.Bnd import Bnd_Box
> from OCP.STEPControl import STEPControl_Reader
> from OCP.TopAbs import TopAbs_FACE, TopAbs_IN, TopAbs_SOLID
> from OCP.TopExp import TopExp_Explorer
> from OCP.TopLoc import TopLoc_Location
> from OCP.TopTools import TopTools_ListOfShape
> from OCP.TopoDS import TopoDS_Compound
> from OCP.gp import gp_Ax2, gp_Ax3, gp_Dir, gp_Pnt, gp_Trsf
>
> ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
> DESIGNS = ["oracle/03-box-through-hole", "oracle/10-rect-pattern-holes",
>            "oracle/11-circular-pattern-flange", "oracle/13-combine-join", "oracle/18-hole-features",
>            "oracle/40-box-sphere-torus", "shape/block_with_hole", "shape/demo_block",
>            "shape/milled_part", "shape/rounded_pocket"]
> WORKERS = 8
> POINTS = 10000
>
>
> def middle(work):
>     times = []
>     for _ in range(3):
>         start = time.perf_counter()
>         out = work()
>         times.append(time.perf_counter() - start)
>     return sorted(times)[1], out
>
>
> # ------------------------------------------------------------ building a design, step by step
> def document(name):
>     return json.load(open(f"{ROOT}/tests/data/{name}.shape.json", encoding="utf-8"))
>
>
> def walk(doc, make, join):
>     """The same pieces and the same cuts as in the design's formula."""
>     params = {p["id"]: p["value"] for p in doc.get("params", [])}
>     nodes = {n["id"]: n for n in doc["nodes"]}
>
>     def build(i):
>         n = nodes[i]
>         a = [params[x["param"]] if isinstance(x, dict) else x for x in n.get("args", [])]
>         shapes = [build(j) for j in n.get("inputs", [])]
>         if n["kind"] in ("union", "difference", "intersection"):
>             return join(n["kind"], shapes)
>         return make(n["kind"], a, shapes)
>     return build(doc["root"])
>
>
> def occt_make(kind, a, shapes):
>     down = lambda h: gp_Ax2(gp_Pnt(0, 0, -h / 2), gp_Dir(0, 0, 1))
>     if kind == "box":
>         return BRepPrimAPI_MakeBox(gp_Pnt(-a[0] / 2, -a[1] / 2, -a[2] / 2), *a).Shape()
>     if kind == "cylinder":
>         return BRepPrimAPI_MakeCylinder(down(a[1]), a[0] / 2, a[1]).Shape()
>     if kind == "cone":
>         return BRepPrimAPI_MakeCone(down(a[2]), a[0] / 2, a[1] / 2, a[2]).Shape()
>     if kind == "sphere":
>         return BRepPrimAPI_MakeSphere(a[0] / 2).Shape()
>     if kind == "torus":
>         return BRepPrimAPI_MakeTorus(a[0] / 2, a[1] / 2).Shape()
>     assert kind == "transform", kind
>     t = gp_Trsf()
>     if len(a) == 3:
>         a = a + [1, 0, 0, 0, 1, 0, 0, 0, 1]
>     t.SetTransformation(gp_Ax3(gp_Pnt(*a[:3]), gp_Dir(*a[9:]), gp_Dir(*a[3:6])), gp_Ax3())
>     return shapes[0].Moved(TopLoc_Location(t))
>
>
> def occt_join(kind, shapes):
>     op = {"union": BRepAlgoAPI_Fuse, "difference": BRepAlgoAPI_Cut,
>           "intersection": BRepAlgoAPI_Common}[kind]()
>     first, rest = TopTools_ListOfShape(), TopTools_ListOfShape()
>     first.Append(shapes[0])
>     for s in shapes[1:]:
>         rest.Append(s)
>     op.SetArguments(first)
>     op.SetTools(rest)
>     op.SetRunParallel(True)
>     op.Build()
>     op.SimplifyResult()
>     return op.Shape()
>
>
> def cq_make(kind, a, shapes):
>     z, low = cq.Vector(0, 0, 1), lambda h: cq.Vector(0, 0, -h / 2)
>     if kind == "box":
>         return cq.Solid.makeBox(*a, cq.Vector(-a[0] / 2, -a[1] / 2, -a[2] / 2))
>     if kind == "cylinder":
>         return cq.Solid.makeCylinder(a[0] / 2, a[1], low(a[1]), z)
>     if kind == "cone":
>         return cq.Solid.makeCone(a[0] / 2, a[1] / 2, a[2], low(a[2]), z)
>     if kind == "sphere":
>         return cq.Solid.makeSphere(a[0] / 2, angleDegrees1=-90)
>     if kind == "torus":
>         return cq.Solid.makeTorus(a[0] / 2, a[1] / 2)
>     assert kind == "transform", kind
>     if len(a) == 3:
>         return shapes[0].moved(cq.Location(cq.Vector(*a)))
>     return shapes[0].moved(cq.Location(cq.Plane(origin=a[:3], xDir=a[3:6], normal=a[9:])))
>
>
> def cq_join(kind, shapes):
>     return getattr(shapes[0], {"union": "fuse", "difference": "cut",
>                                "intersection": "intersect"}[kind])(*shapes[1:]).clean()
>
>
> # ------------------------------------------------------------------------------------ jobs
> def occt_open(path):
>     reader = STEPControl_Reader()
>     assert int(reader.ReadFile(path)) == 1, path
>     reader.TransferRoots()
>     return reader.OneShape()
>
>
> def parts_of(shape, kind):
>     out, e = [], TopExp_Explorer(shape, kind)
>     while e.More():
>         out.append(e.Current())
>         e.Next()
>     return out
>
>
> def occt_ask(shape, points):
>     # Against the faces: to a solid, the distance of a point inside it is 0.
>     faces = TopoDS_Compound()
>     builder = BRep_Builder()
>     builder.MakeCompound(faces)
>     for f in parts_of(shape, TopAbs_FACE):
>         builder.Add(faces, f)
>     side = BRepClass3d_SolidClassifier(parts_of(shape, TopAbs_SOLID)[0])
>     far = BRepExtrema_DistShapeShape()
>     far.LoadS1(faces)
>     out = []
>     for p in points:
>         q = gp_Pnt(*p)
>         far.LoadS2(BRepBuilderAPI_MakeVertex(q).Vertex())
>         far.Perform()
>         side.Perform(q, 1e-7)
>         out.append(-far.Value() if side.State() == TopAbs_IN else far.Value())
>     return out
>
>
> def cq_ask(shape, points):
>     solid = cq.Shape.cast(parts_of(shape, TopAbs_SOLID)[0])
>     faces = cq.Compound.makeCompound(solid.Faces())
>     out = []
>     for p in points:
>         d = faces.distance(cq.Vertex.makeVertex(*p))
>         out.append(-d if solid.isInside(cq.Vector(*p), 1e-7) else d)
>     return out
>
>
> held = {}
>
>
> def worker(job):
>     """One share of the points. The file is opened before the clock starts."""
>     which, path, points = job
>     if held.get("path") != path:
>         held.update(path=path, shape=occt_open(path))
>     if points is None:
>         time.sleep(0.3)  # so that every worker takes one of these
>         return os.getpid()
>     return (occt_ask if which == "occt" else cq_ask)(held["shape"], points)
>
>
> def ask(pool, which, path, points):
>     # Not before all of them are there: with little memory some fail to start, and are tried again.
>     while len(set(pool.map(worker, [(which, path, None)] * WORKERS, 1))) < WORKERS:
>         pass
>     size = 25
>     jobs = [(which, path, points[i:i + size]) for i in range(0, len(points), size)]
>     start = time.perf_counter()
>     answers = pool.map(worker, jobs, 1)
>     return time.perf_counter() - start, [d for part in answers for d in part]
>
>
> # ---------------------------------------------------------------------------------- stages
> def prep(folder, count):
>     os.makedirs(f"{folder}/designs", exist_ok=True)
>     files = []
>     for name in DESIGNS:
>         shape = walk(document(name), cq_make, cq_join)
>         path = f"{folder}/designs/{name.split('/')[1]}.step"
>         cq.exporters.export(cq.Workplane().add(shape), path)
>         print(name, "solids", len(shape.Solids()), "faces", len(shape.Faces()), flush=True)
>         files.append(path)
>     steps = sorted(glob.glob(f"{ROOT}/samples/benchcad/edit-bench/steps/*.step"))
>     files += random.Random(20261207).sample(steps, count)
>     kept = []
>     for path in files:
>         shape = occt_open(path)
>         if len(parts_of(shape, TopAbs_SOLID)) != 1:
>             continue
>         box = Bnd_Box()
>         BRepBndLib.AddOptimal_s(shape, box, False, False)
>         b = box.Get()
>         rng = random.Random(os.path.basename(path))
>         stem = os.path.splitext(os.path.basename(path))[0]
>         with open(f"{folder}/{stem}.pts", "wb") as f:
>             for _ in range(POINTS):
>                 f.write(struct.pack("3d", *(b[i] + (1.4 * rng.random() - 0.2) * (b[i + 3] - b[i])
>                                             for i in range(3))))
>         kept.append(path.replace("\\", "/"))
>     json.dump(kept, open(f"{folder}/files.json", "w"), indent=1)
>     print("parts with one solid:", len(kept), "of", len(files))
>
>
> def run(folder):
>     ours = {}
>     for line in open(f"{folder}/fg.jsonl", encoding="utf-8"):
>         row = json.loads(line)
>         ours[row["name"]] = row
>     designs = {n.split("/")[1]: n for n in DESIGNS}
>     done = set()
>     if os.path.exists(f"{folder}/occt.jsonl"):
>         done = {json.loads(l)["name"] for l in open(f"{folder}/occt.jsonl")}
>     with mp.Pool(WORKERS) as pool, open(f"{folder}/occt.jsonl", "a") as out:
>         for path in json.load(open(f"{folder}/files.json")):
>             name = os.path.splitext(os.path.basename(path))[0]
>             mine = ours.get(name, {})
>             # A part that our engine cannot answer everywhere is no fair comparison.
>             if name in done or not mine.get("ok") or mine["sure"] != mine["points"]:
>                 continue
>             raw = open(f"{folder}/{name}.pts", "rb").read()
>             points = list(struct.iter_unpack("3d", raw))
>             row = {"name": name}
>             row["open_occt"], shape = middle(lambda: occt_open(path))
>             row["open_cq"], _ = middle(lambda: cq.importers.importStep(path))
>             if name in designs:
>                 doc = document(designs[name])
>                 row["build_occt"], built = middle(lambda: walk(doc, occt_make, occt_join))
>                 row["build_cq"], _ = middle(lambda: walk(doc, cq_make, cq_join))
>                 row["faces_built"] = len(parts_of(built, TopAbs_FACE))
>             row["faces"] = len(parts_of(shape, TopAbs_FACE))
>
>             def draw(work):
>                 times = []
>                 for _ in range(3):
>                     BRepTools.Clean_s(shape)
>                     start = time.perf_counter()
>                     work()
>                     times.append(time.perf_counter() - start)
>                 return sorted(times)[1]
>             tol = mine["tolerance"]
>             row["draw_occt"] = draw(lambda: BRepMesh_IncrementalMesh(shape, tol, False, 0.5, True))
>             row["draw_cq"] = draw(lambda: cq.Shape.cast(shape).tessellate(tol, 0.5))
>             row["ask_occt"], a = ask(pool, "occt", path, points)
>             row["ask_cq"], b = ask(pool, "cq", path, points)
>             worst = [0.0, 0.0, 0.0]
>             off = 0
>             tags = [name] + ([name + ".shape"] if name in designs else [])
>             for n, tag in enumerate(tags):
>                 for k, (slow, fast, _) in enumerate(
>                         struct.iter_unpack("3d", open(f"{folder}/{tag}.ans", "rb").read())):
>                     worst[n] = max(worst[n], abs(slow - a[k]), abs(fast - a[k]))
>                     off += abs(slow - a[k]) > 1e-3 or abs(fast - a[k]) > 1.1e-3
>             worst[2] = max(abs(x - y) for x, y in zip(a, b))
>             row.update(off=off, worst_step=worst[0], worst_design=worst[1], worst_cq=worst[2])
>             out.write(json.dumps(row) + "\n")
>             out.flush()
>             print(name, {k: round(v, 4) for k, v in row.items() if k != "name"}, flush=True)
>
>
> if __name__ == "__main__":
>     if sys.argv[1] == "prep":
>         prep(sys.argv[2], int(sys.argv[3]))
>     else:
>         run(sys.argv[2])
> ```
<!-- context:end -->

## Connections
- [[Json]] - `imports` [EXTRACTED]
- [[Times Open CASCADE and CadQuery on the jobs that benchengine_race.cpp times…]] - `rationale_for` [EXTRACTED]
- [[ask()_4]] - `contains` [EXTRACTED]
- [[cadquery]] - `imports` [EXTRACTED]
- [[cq_ask()]] - `contains` [EXTRACTED]
- [[cq_join()]] - `contains` [EXTRACTED]
- [[cq_make()]] - `contains` [EXTRACTED]
- [[document()]] - `contains` [EXTRACTED]
- [[glob]] - `imports` [EXTRACTED]
- [[middle()]] - `contains` [EXTRACTED]
- [[multiprocessing]] - `imports` [EXTRACTED]
- [[occt_ask()]] - `contains` [EXTRACTED]
- [[occt_join()]] - `contains` [EXTRACTED]
- [[occt_make()]] - `contains` [EXTRACTED]
- [[occt_open()]] - `contains` [EXTRACTED]
- [[ocp_bnd]] - `imports_from` [EXTRACTED]
- [[ocp_brep]] - `imports_from` [EXTRACTED]
- [[ocp_brepalgoapi]] - `imports_from` [EXTRACTED]
- [[ocp_brepbndlib]] - `imports_from` [EXTRACTED]
- [[ocp_brepbuilderapi]] - `imports_from` [EXTRACTED]
- [[ocp_brepclass3d]] - `imports_from` [EXTRACTED]
- [[ocp_brepextrema]] - `imports_from` [EXTRACTED]
- [[ocp_brepmesh]] - `imports_from` [EXTRACTED]
- [[ocp_brepprimapi]] - `imports_from` [EXTRACTED]
- [[ocp_breptools]] - `imports_from` [EXTRACTED]
- [[ocp_gp]] - `imports_from` [EXTRACTED]
- [[ocp_stepcontrol]] - `imports_from` [EXTRACTED]
- [[ocp_topabs]] - `imports_from` [EXTRACTED]
- [[ocp_topexp]] - `imports_from` [EXTRACTED]
- [[ocp_toploc]] - `imports_from` [EXTRACTED]
- [[ocp_topods]] - `imports_from` [EXTRACTED]
- [[ocp_toptools]] - `imports_from` [EXTRACTED]
- [[os]] - `imports` [EXTRACTED]
- [[parts_of()]] - `contains` [EXTRACTED]
- [[prep()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[run()_7]] - `contains` [EXTRACTED]
- [[struct]] - `imports` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]
- [[time]] - `imports` [EXTRACTED]
- [[walk()_1]] - `contains` [EXTRACTED]
- [[worker()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68