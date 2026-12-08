---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 193"
location: "L921"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_193
---

# Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **8. Sweeps (Phase 2)**
>
> ```cpp
> namespace fg::sweep {
>
> struct ToolProfile;      // closed 2D outline in (r, z) made of lines and arcs, revolved about z
>
> class Motion {
>  public:
>   virtual RigidTransform pose(double t) const = 0;                         // t in [0, 1]
>   virtual TransformRange pose_range(double t0, double t1) const = 0;       // encloses every pose
>   virtual ~Motion() = default;
> };
>
> struct SweepSample { double value, error_bound, t_star; Vec3 witness; };
>
> class SweepMethod {
>  public:
>   virtual SweepSample eval(const ToolProfile&, const Motion&, const Vec3& p,
>                            double t_hint) const = 0;
>   virtual eval::Range range(const ToolProfile&, const Motion&, const Box3&) const = 0;
>   virtual DistanceClass distance_class() const = 0;
>   virtual ~SweepMethod() = default;
> };
>
> }  // namespace fg::sweep
> ```
>
> Nothing here is built in Phase 1. It is kept in the architecture because the leaf interface, the
> tape and the cache are shaped so that a sweep is one more leaf kind.
>
> The swept field at `p` is the smallest tool distance over the motion, computed by following `p`
> backward in the tool's frame (the inverted trajectory, as in Sullivan 2012 and Wang 2025).
>
> | Method | Plan item | How the minimum is found | Guarantee |
> |---|---|---|---|
> | `LinearMoveSweep` | C1 | A convex tool moved along a line gives a convex function of `t`. Bracketing shrinks an interval that must contain the minimum | The value error is at most the bracket width times the move length, reported in `error_bound` |
> | `InvertedTrajectorySweep` | C3 (3-axis and 3+2), M4 (continuous 5-axis) | Branch-and-bound over `t` using `pose_range` and the tool's range function. A bounding sphere prunes far intervals (idea from Wang 2024). `t_hint` reuses the neighbouring answer (Sellán 2021) | Certified enclosure of the minimum, or bound-only if the budget runs out |
> | `ImplicitSvsdf`, `SpacetimeContinuation`, `ConservativeDepthBuffer` | M4 | Alternatives behind the same interface | As each paper provides. None gives a certified bound |
>
> A tool is a revolved profile. The distance to a surface of revolution is attained in the plane
> through the point and the axis, so an exact 2D profile distance gives an exact 3D tool distance.
>
> Hasegawa 2018, now read, profiles a sampled-field milling simulator: computing the swept tool's
> distances takes most of the time and combining fields very little. That supports where this design
> puts its effort.
>

Open in VS Code: [docs/ARCHITECTURE.md:922](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:922)
<!-- context:end -->

## Connections
- [[Bank, Bugdayci 2026 FusionCut, B-rep cutter-workpiece engagement]] - `cites` [EXTRACTED]
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[Hart 1996 Sphere Tracing]] - `cites` [EXTRACTED]
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - `references` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - `references` [EXTRACTED]
- [[Module query (fgquery) probe, closest point, casts, slices, clearance, deviation, mass properties]] - `references` [INFERRED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [EXTRACTED]
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - `references` [INFERRED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_193