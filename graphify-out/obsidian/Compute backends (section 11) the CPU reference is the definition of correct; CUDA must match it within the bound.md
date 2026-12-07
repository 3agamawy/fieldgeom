---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 106"
location: "L980"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_106
---

# Compute backends (section 11): the CPU reference is the definition of correct; CUDA must match it within the bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **10. Queries**
>
> All queries take a **scene** (program, spatial index, evaluator) and return an enclosure or a
> status with every number.
>
> As built in step 2 (`include/fieldgeom/query/query.h`): `probe`, `closest_point`, `slice_points`
> and `slice` exist, and they take the compiled `compile::Program`. The `Scene` of the sketch below
> arrives with the spatial index in P3. `closest_point` gives a point only where the witness check
> certifies it (`found`), because the search behind the rest is not built yet. `fg probe` and the
> slices of `fg view` are clients of these, and a slice sample is bit for bit the probe at its point.
>
> ```cpp
> namespace fg::query {
>
> struct Enclosure { double lo, hi; };
>
> struct Closest { Vec3 point; double distance, error_bound; eval::PatchId patch;
>                  ElementRef element;                 // face interior, edge or vertex, with its index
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

Open in VS Code: [docs/ARCHITECTURE.md:980](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:980)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [INFERRED]
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `semantically_similar_to` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers (not decided) workstation, hosted, customer server, WebGPU]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_106