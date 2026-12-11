---
source_file: "docs/specs/P4.md"
type: "document"
community: "Community 307"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_307
---

# P4: the web viewer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP4|docs/specs/P4.md]]
> **P4: the web viewer**
>
> Started on 2026-12-08 on your word. What the brief asks for: load a STEP file in the browser, look at
> it, and check with numbers that it is right. Your own check at the end decides: **you load your STEP
> file and can verify the geometry by eye and by number.**
>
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
> **How it is built**
>
> - `fg_service` is a small program around the engine. It listens on this computer only and wants a key
>   that it makes at each start. It connects to nothing. Files stay in memory: nothing is
>   written to disk, and a file is forgotten when it is closed or the program ends.
> - Started with `--listen ADDRESS` it also answers the others on the local network at that one
>   address, still only with the key (`docs/RUNBOOK.md`, decision G51). It never listens on every
>   address at once.
> - The page draws. It does not compute geometry: a click is a ray that the engine follows in the
>   field, never in the triangles.
> - Cuts for looking may come from the GPU, within 0.001 mm, and show their own bound. A probe is always
>   the reference, with every bit.
>
> **Pass marks**
>
> | # | Mark |
> |---|---|
> | 43 | A probe through the service gives the same numbers as the engine, bit for bit, at 10,000 points on the test models |
> | 44 | A click on a surface lands on it: at 2,000 rays on models with a known formula the place found is within 1e-5 mm of the true one, and no ray goes through a wall |
> | 45 | Loading shows progress and can be cancelled. A cancelled load leaves nothing behind |
> | 46 | A request without the key, or sent by another web page, is refused. With `--listen`, the same at that address, and a request to any other name is refused |
> | 47 | The map against an STL finds an error put there on purpose: a 0.1 mm step shows as 0.1 mm within 0.001 mm |
> | 48 | What the reader did not convert is listed on the page, with the reason |
> | 49 | Every function above works in a real browser on the test models, shown with pictures |
> | 50 | On this computer, a part like those in `samples/demo` is on screen as an outline within 1 second and as a solid within 5 seconds |
> | 51 | No copyleft or unknown licence in what the page is built from |
> | 52 | `docs/RUNBOOK.md` says how to start it and what to try, and its steps were followed here |
>
> **Not in this step**
>
> Saved projects, editing, several users, freeform faces on the GPU. Near freeform faces the solid and
> the cuts are slow: that work comes right after this step, starting with a small trial.

Open in VS Code: [docs/specs/P4.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P4.md:1)
<!-- context:end -->

## Connections
- [[How it is built]] - `contains` [EXTRACTED]
- [[Not in this step_1]] - `contains` [EXTRACTED]
- [[Pass marks_1]] - `contains` [EXTRACTED]
- [[What you get]] - `contains` [EXTRACTED]
- [[specsP4]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_307