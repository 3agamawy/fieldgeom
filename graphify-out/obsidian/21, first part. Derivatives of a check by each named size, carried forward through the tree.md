---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 272"
location: "L1183"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_272
---

# #21, first part. Derivatives of a check by each named size, carried forward through the tree

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan › Phase 2: cuts, and CAM for the shop floor
> **#21, first part. Derivatives of a check by each named size, carried forward through the tree**
>
> - **Goes with:** #34, #18 and the rest of #21 in Phase 4.
> - **Moved here by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U58). The step was
>   listed whole in Phase 4. Its first part runs here, so that a search over designs is steered and
>   not guessed. The rest, boundary integrals and inverse fitting, stays in Phase 4.
> - **Implemented & Measured (today, 2026-12-11):** every answer carries the gradient in space,
>   taken from the piece of the shape that wins at the point. Sizes have names and are changed by
>   command. No derivative by a size is computed.
> - **Planned / Roadmap (Modelled, not yet measured):**
>   - **The derivative of a distance, and of each check of #34, by each named size**, carried
>     forward through the tree by the rule the gradient in space follows: at a min or a max the
>     answer takes the derivative of the piece that wins. It is kept apart from the gradient in
>     space. A design has tens of sizes and a check has thousands of points, which is the case
>     forward propagation is cheap for: one more pass for each size, and no stored tape.
>   - **As intervals over a range of sizes:** a proof that a requirement holds for every size
>     between two values. A search can then drop a whole range of sizes at once.
>   - **Where the winning piece changes** there is no single derivative. The answer says so. It is
>     never an average of the two sides.
>   - First order only. Nothing of second order runs through the tree on the GPU (#10).
>   - Pass marks, to be written and confirmed before it starts: the derivative agrees with
>     differences of the float64 reference at seeded points and sizes, within a stated bound; the
>     interval encloses the derivative at every sampled size of its range; a requirement proven
>     over a range holds at every sampled size in it; a place where the winner changes is reported.
> - **Where it stands in the order:** in milestone 3, right after #34.
> - **Open (our note):** it steers sizes, not structure: how many holes, or which features exist,
>   still needs the search of #34. And it is local: the paper read for #21 needed another search to
>   find a start ([[REFERENCES_1|REFERENCES.md]], Fayolle and Maltsev 2025).
>

Open in VS Code: [docs/ROADMAP.md:1183](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:1183)
<!-- context:end -->

## Connections
- [[Phase 2 cuts, and CAM for the shop floor]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_272