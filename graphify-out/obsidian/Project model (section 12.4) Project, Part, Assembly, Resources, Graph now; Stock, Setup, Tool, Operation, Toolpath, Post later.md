---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1111"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Project model (section 12.4): Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later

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

Open in VS Code: [docs/ARCHITECTURE.md:1111](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1111)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[A project is saved as canonical JSON plus resources named by content hash]] - `references` [EXTRACTED]
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - `references` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - `references` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3