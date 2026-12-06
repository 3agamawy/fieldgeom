---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L20"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# P2 foundation: Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **2. What gets built**
>
> **2.1 Foundation (the part of the old M1 spec that is not about sweeps)**
>
> | Module | In P2 |
> |---|---|
> | core | `Interval` with outward rounding, boxes, status enums, seeded random numbers |
> | prim | plane, sphere, box, cylinder, capsule, cone, torus. Each with value, range, gradient, closest point and face number |
> | graph | nodes, named parameters, distance-class inference, validation, uniform scale |
> | compile | program and tape, the two-function leaf interface |
> | eval | CPU reference evaluator: `eval` and `range` on enclosures, the witness check |
> | query | probe and closest point |
>
> Two differences from the old M1 list, both deliberate:
>
> - **The witness check moves into P2.** The old plan had it in M2. An assembly is a union, and a
>   union can only report "certified" through the witness check, so P2 needs it.
> - **The revolved 2D profile moves out.** Only tools need it (C1), or revolution surfaces (P5). It
>   is built with whichever comes first.
>
> **2.2 The face-set leaf**
>
> As designed in `docs/ARCHITECTURE.md` section 4. Built in this order, each step with its tests
> first:
>
> 1. Closest point on an edge: line segment, circular arc, elliptical arc.
> 2. Foot points of the five surfaces, including the special positions (axis, centre, apex).
> 3. The in-trim test, three-valued: inside, outside, or **undecided**. Comparisons are made on
>    intervals. When one cannot be decided, the point is within a known, tiny distance of the
>    boundary, and that distance is added to the error bound. No decision is ever forced.
> 4. Distance to one face, then to a solid, by exhaustive search over the faces.
> 5. Sign from the nearest face, edge or vertex, with the per-edge and per-vertex data prepared at
>    import. Features where the rule cannot decide are marked.
> 6. The fallback and second opinion: crossing parity along rays.
> 7. The face hierarchy, and `leaf_range`.
> 8. Bound-only faces.
> 9. Assemblies: union of placed instances, instance table, witness check across instances.
> 10. The shell orientation check (sign at a point outside the bounding box).
>
> **2.3 Around it**
>
> - The engine facade grows from "import" to "import, compile, evaluate", still through jobs.
> - **Python bindings** (nanobind): load a file, evaluate batches as NumPy arrays, read diagnostics.
>   This needs nanobind, NumPy and pytest in the project's own `.venv`, as `docs/ENVIRONMENT.md`
>   already says. Nothing is installed system-wide.
> - `fg probe <file> x y z` in the command-line tool.
>

Open in VS Code: [docs/specs/P2.md:20](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:20)
<!-- context:end -->

## Connections
- [[The revolved 2D profile moves out of P2 and is built with C1 or P5, whichever comes first]] - `references` [EXTRACTED]
- [[The witness check moves into P2]] - `references` [EXTRACTED]
- [[specsC1]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping