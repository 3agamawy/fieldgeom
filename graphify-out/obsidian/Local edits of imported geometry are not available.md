---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Community 47"
location: "L45"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_47
---

# Local edits of imported geometry are not available

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 2. Proposed breakdown of Phase 4 › Q1. CAD application
> - **A design made in Q1 leaves as STEP only for its faces of exact analytic form.** Until
>   2026-12-10 this line said that a design cannot be exported as STEP at all, because the brief
>   ruled out STEP export and a B-rep kernel. Step #22 of the plan ([[ROADMAP|ROADMAP.md]]) changed
>   that, and you confirmed it (`docs/DECISIONS.md`, U39): a selective export, written by the engine
>   itself, of the faces that have an exact analytic form. What other faces do in such a file is
>   settled in the step's spec. A design can also be exported as a mesh, as drawings and as
>   toolpaths. The B-rep kernel stays ruled out.
> - **Local edits of imported geometry are not available** (move this face, delete this fillet).
>   Those are B-rep modeling operations. What works on an imported part is adding and removing
>   material with field features.

Open in VS Code: [docs/PRODUCT_ROADMAP.md:57](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:57)
<!-- context:end -->

## Connections
- [[No B-rep modeling kernel and no OpenCascade; ask before using any external reader]] - `conceptually_related_to` [EXTRACTED]
- [[Q1 CAD application]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_47