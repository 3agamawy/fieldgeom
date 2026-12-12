---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 31"
location: "L1172"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_31
---

# Commands as built in step 2c: eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 10. Queries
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

Open in VS Code: [docs/ARCHITECTURE.md:1172](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1172)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[L8 edits are eleven typed commands, applied all or none; their JSON form comes with the service (P4)]] - `references` [EXTRACTED]
- [[history.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_31