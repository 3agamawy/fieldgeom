---
source_file: "docs/interactives/README.md"
type: "document"
community: "Community 5"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_5
---

# interactives/README.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/README.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/README.md) · 35 lines

Recent commits:

- 2026-12-11 · `02f3c4630` · README: drop the step 1, step 2 and web viewer sections
- 2026-12-06 · `c23ddbba7` · docs: interactives for step 2, the test results and the witness check
- 2026-12-04 · `b0815fe86` · docs: interactive explainers in the README

### Full text

#### Interactive explainers

Fourteen small interactive pages that explain why fieldgeom models with distance fields and why it
runs them on the GPU. `index.html` shows them all on one page. Each `w*.html` is one interactive
and needs only `shim.js` beside it.

They are illustrations of the planned design, drawn with simple shapes. They do not run
fieldgeom's code. Every timing in them is modelled from published peak specifications, and the
values in the whole-stack comparison are typical examples. Nothing in them is a measurement.

| Page | Shows |
|---|---|
| `w01-stack.html` | a B-rep kernel and fieldgeom, layer by layer |
| `w02-plate-2d.html` | a plate with a hole as a B-rep and as a field, in 2D |
| `w03-face-set.html` | how a face-set leaf answers one query |
| `w04-bvh.html` | how a bounding volume hierarchy skips faces |
| `w05-plate-3d.html` | the plate in 3D, with the shells of the field |
| `w06-cpu-gpu-fields.html` | a CPU and a GPU rendering the same field |
| `w07-brep-pipeline.html` | B-rep Booleans, tessellation and drawing, three ways |
| `w08-brep-vs-field.html` | B-rep on the CPU against a field on the GPU, four jobs |
| `w09-gpu-generations.html` | field jobs on five chips, on one chart |
| `w10-two-chip-race.html` | a race between any two of those chips |
| `w11-whole-stack.html` | one field through design, viewing, machining and inspection |
| `w12-step2.html` | step 2 in four tabs: a file as a field, the shape file, the feature layer, curved edges |
| `w13-tests.html` | every pass criterion so far with its measured result, the public files, the check against Open CASCADE |
| `w14-witness.html` | certified or bound-only: the witness check on a slice of the demo block |

Pages 12 to 14 were added on 2026-12-06. Page 13 holds only measured numbers, copied from
`docs/reports/`. Pages 12 and 14 are 2D illustrations that quote measured results; the
bound-only region of page 14 has the same count as the engine on that slice (1,000 of 3,600
points).

The pages are served as a website from the `docs/` folder of the `main` branch (GitHub Pages),
which is why `docs/.nojekyll` exists. Seven of the pictures in `img/` are shown in the top-level README.
They were taken from these pages in a headless browser at their default settings.
<!-- context:end -->

## Connections
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Repository layout]] - `references` [EXTRACTED]
- [[Served by GitHub Pages from docs on main (docs.nojekyll)]] - `references` [EXTRACTED]
- [[The pages are modelled illustrations, not measurements]] - `references` [EXTRACTED]
- [[The pictures in img are what the top README shows, taken from the pages in a headless browser]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_5