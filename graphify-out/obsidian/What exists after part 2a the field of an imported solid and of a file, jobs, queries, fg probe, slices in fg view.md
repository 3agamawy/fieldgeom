---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Web Stack Licences"
location: "L12"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# What exists after part 2a: the field of an imported solid and of a file, jobs, queries, fg probe, slices in fg view

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`
> **What exists**
>
> - **The field of an imported solid** (`src/brep`, `src/prim`): exact distance to planes, cylinders,
>   cones, spheres and tori trimmed by lines, circles and ellipses, with the sign, the nearest face,
>   the closest point and an error bound.
> - **The field of a file** (`fg::api::Scene`): one graph for the whole import. Assemblies are placed,
>   and a part used many times is stored once.
> - **Jobs** (`fg::api::Engine`, interface 0.2.0): loading and evaluating a batch run as jobs with
>   progress and cancel, on any number of threads.
> - **Queries** (`fg::query`): probe, closest point, slice.
> - **`fg probe <file> <x> <y> <z>`** and `--points <file>`, as text or JSON.
> - **Slices in `fg view`**: planes through the field, drawn in the 3D view with four layers
>   (distance with contour lines, nearest face, error bound, status) and a read-out under the pointer.
>

Open in VS Code: [docs/reports/P2.md:12](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:12)
<!-- context:end -->

## Connections
- [[reportsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Web_Stack_Licences