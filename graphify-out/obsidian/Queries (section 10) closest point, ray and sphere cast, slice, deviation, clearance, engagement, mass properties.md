---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "CAM, CMM and Queries"
location: "L891"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/CAM_CMM_and_Queries
---

# Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **10. Queries**
>
> All queries take a **scene** (program, spatial index, evaluator) and return an enclosure or a
> status with every number.
>
> ```cpp
> namespace fg::query {
>
> struct Enclosure { double lo, hi; };
>
> struct Closest { Vec3 point; double distance, error_bound; eval::PatchId patch;
>                  FeatureRef feature;                 // face interior, edge or vertex, with its index
>                  eval::Status status; };
> Closest closest_point(const Scene&, const Vec3& p, const ClosestOptions&);
>
> struct Hit { bool hit; double t, error_bound; Vec3 point, normal; eval::PatchId patch; eval::Status status; };
> Hit ray_cast(const Scene&, const Ray&, double t_max);                  // also the basis of picking
> Hit sphere_cast(const Scene&, const Ray&, double radius, double t_max);
>
> struct SliceRequest { Frame3 plane; double width, height; std::uint32_t nx, ny; };
> void slice(const Scene&, const SliceRequest&, std::span<eval::Sample> out);   // cross-section views
>
> void deviation(const Scene& reference, std::span<const Vec3> points,
>                std::span<eval::Sample> out);         // e.g. STL vertices against the STEP-derived field
>
> struct Clearance { Enclosure distance; eval::PatchId nearest; };
> Clearance clearance(const Scene& moving, const Scene& fixed);    // lo > 0 means certainly no collision
>
> struct Engagement { Enclosure volume_mm3; EngagementMap on_tool_surface; };
> Engagement engagement(const Scene& stock, const sweep::ToolProfile&, const sweep::Motion&);
>
> struct MassProperties { Enclosure volume; std::array<Enclosure, 3> centroid; std::array<Enclosure, 6> inertia; };
> MassProperties mass_properties(const Scene&, double tolerance);
>
> }  // namespace fg::query
> ```
>
> | Query | Needs | Method | First used |
> |---|---|---|---|
> | Probe (value, bound, face at a point) | `eval` | direct | P2, P4 click-to-probe |
> | Closest point | exact distance | witness check, then branch-and-bound | P2 |
> | Ray cast, picking | lower bounds are enough to step safely; the hit itself is on the exact zero set | sphere tracing over the cache (Hart 1996) | P4 |
> | Slice | `eval` on a grid | batch evaluation | P4 cross-sections |
> | Deviation | exact distance at given points | certified tier; bound-only results are reported as such | P4, STEP against STL |
> | Sphere cast, probe contact (CMM) | exact distance near convex edges | sphere cast, then the certified tier at the contact | Q5 |
> | Collision, clearance | outside lower bounds only | branch-and-bound over boxes covering the moving body, using `range` | C3 |
> | Thickness | inside distance | exact for stock and for imported solids | C3 |
> | Engagement | volume enclosure and the engaged region of the tool surface | interval subdivision of space and of the tool surface (the surface map because force models consume it, Bank 2026) | C3 |
> | Mass properties | volume and moment enclosures | interval subdivision: cells certainly inside are integrated exactly, boundary cells are split until the enclosure is narrower than the tolerance | M7 |
>

Open in VS Code: [docs/ARCHITECTURE.md:891](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:891)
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

#graphify/concept #graphify/EXTRACTED #community/CAM_CMM_and_Queries