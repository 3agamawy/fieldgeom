---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1138"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult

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

Open in VS Code: [docs/ARCHITECTURE.md:1138](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1138)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]]
<!-- context:end -->

## Connections
- [[Diagnostic]] - `implements` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[ImportResult]] - `implements` [EXTRACTED]
- [[Importer]] - `implements` [EXTRACTED]
- [[Importers and exporters are plugins behind interfaces]] - `references` [INFERRED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [INFERRED]
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - `references` [EXTRACTED]
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - `references` [EXTRACTED]
- [[StepImporter]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3