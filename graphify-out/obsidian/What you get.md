---
source_file: "docs/specs/P4.md"
type: "document"
community: "Community 307"
location: "L7"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_307
---

# What you get

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP4|docs/specs/P4.md]] › P4: the web viewer
> **What you get**
>
> - Open a STEP file, or a shape file made here, by dropping it on the page. A progress bar, and a
>   button that cancels. The bar moves by the points answered and names the round and step; a first
>   picture of the solid shows while it is still being drawn (since 2026-12-09).
> - The tree: parts, where the assembly puts them, and their faces.
> - The part as a shaded solid that you can turn. Its outline is there at once. The solid follows.
> - Click a spot: distance, error bound, face, and the place on the surface. Under "The face": the
>   face's numbers as the file gives them (radius and diameter, axis, half angle, end radii, both
>   radii of a torus, the normal of a plane), its edges and the faces next to it (since 2026-12-09).
> - A cut through the part at any height, coloured by distance or by error bound.
> - Colours by face.
> - Load an STL of the same part: a map of how far it is from the STEP file.
> - A list of everything in the file that was not read, and the loosest seams of the file: where its
>   edges and faces miss each other most.
> - For the solid and each cut: how much the GPU answered and how much the processor, or why the GPU
>   was not used.
> - Each open file keeps its own camera and cut when you switch between them. A finished solid stays
>   with the service while its file is open, so a reload shows it without drawing it again.
>

Open in VS Code: [docs/specs/P4.md:7](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P4.md:7)
<!-- context:end -->

## Connections
- [[P4 the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_307