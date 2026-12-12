---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 272"
location: "L1243"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_272
---

# #20, second part. An authoring vocabulary the models already know

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan › Phase 2: cuts, and CAM for the shop floor
> **#20, second part. An authoring vocabulary the models already know**
>
> - **Goes with:** #35, #34 and the first part of #20.
> - **Moved here by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U58). The rest of #20,
>   sub-assemblies, constraints and bindings to processes, stays in Phase 3.
> - **Implemented & Measured (today, 2026-12-11):** `python/fieldgeom/shapes.py` writes a shape as
>   plain Python functions and saves it as a shape file: 17 files rebuilt that way give the bytes
>   the engine writes (#20, first part, [[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]). Its
>   words are our own, and it has none for a fillet or a shell.
> - **Planned / Roadmap (Modelled, not yet measured):**
>   - **A second way to write a design**, in the style that language models write most: a chain
>     that starts on a plane and adds a box, a hole, a pattern, a fillet, a shell. It writes the
>     same shape file, so everything after it is unchanged. A word it does not have is refused by
>     name.
>   - The names and the code are our own. Nothing is copied from another library.
>   - **How fast a first draft is, measured.** A fixed list of parts described in words. For each:
>     the time and the number of tries from the words to a design that passes its requirements
>     (#34), here and with an established B-rep library as the baseline, with the model named.
>     This is the number the four steps are judged by.
>   - Pass marks, to be written and confirmed before it starts: scripts in the new style give the
>     bytes of the same parts written with `shapes.py`; the same script gives the same bytes on
>     every run; the first-draft measurement is run and reported with its conditions.
> - **Where it stands in the order:** in milestone 3, after #35, whose words it needs.
> - **Open (our note):** which baseline. CadQuery over Open CASCADE is installed here for tests
>   (A5). A link to a commercial CAD system would have to be set up by the owner.
>

Open in VS Code: [docs/ROADMAP.md:1243](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:1243)
<!-- context:end -->

## Connections
- [[Phase 2 cuts, and CAM for the shop floor]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_272