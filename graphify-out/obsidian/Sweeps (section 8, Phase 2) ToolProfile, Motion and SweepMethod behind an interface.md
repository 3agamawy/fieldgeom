---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Reading List Papers"
location: "L811"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Sweeps (section 8, Phase 2): ToolProfile, Motion and SweepMethod behind an interface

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

Open in VS Code: [docs/ARCHITECTURE.md:811](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:811)
<!-- context:end -->

## Connections
- [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]] - `cites` [EXTRACTED]
- [[Inverted trajectory the swept field is the smallest tool distance over the motion]] - `references` [EXTRACTED]
- [[Module sweep (fgsweep, Phase 2) tool profile, motion, sweep methods]] - `references` [INFERRED]
- [[Sweep methods LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4]] - `references` [EXTRACTED]
- [[Tool sweeps behind an interface stock = base shape minus the union of swept tools]] - `references` [INFERRED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reading_List_Papers