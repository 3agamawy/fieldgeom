---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 215"
location: "L293"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_215
---

# Part 2c, weaker than asked and not built: no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2c: the feature layer
> **Weaker than asked, and not built**
>
> - **A narrow break-out can be missed.** The state is worked out by sampling, and an opening is
>   seen only when a whole 5 degree sector of the wall shows nothing. Measured on the 30 mm block: a
>   hole of 30.2 mm is reported as changed, and holes of 30.01 and 30.05 mm, which do break out, are
>   **called ok**. The 35 mm hole of the criterion is far above this limit. Ranges of the field over
>   each sector would close it (`DECISIONS.md`, L4).
> - **The outside check is a coarse one.** One standard error is 0.02 to 0.12 % of a volume here,
>   and four are allowed, so a defect that moves a volume by less than 0.1 to 0.5 % could pass. It
>   shows that inside and outside are right, not that surfaces are placed to the micrometre. The
>   probes of 2a and of criterion 25 do that.
> - **Features in an import are not recognised.** Every face of an import is unrecognised until a
>   feature is declared by hand.
> - **Commands have no JSON form yet**, and the history keeps no branches (`DECISIONS.md`, L8, L9).
> - **Datums are fixed numbers or parameters**, not taken from faces.
> - **The view page does not show features.** `fg probe` and `fg features` do. The page's read-out
>   still names the node only.
> - **Not done from the plan:** the true bounding box on the public files where the box of the edges
>   is too small.
>

Open in VS Code: [docs/reports/P2.md:293](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:293)
<!-- context:end -->

## Connections
- [[A narrow break-out can be missed holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed]] - `references` [EXTRACTED]
- [[L11 every face of the shape is in a feature or listed as unrecognised; an import starts with every face unrecognised; recognition is not built]] - `references` [EXTRACTED]
- [[L8 edits are eleven typed commands, applied all or none; their JSON form comes with the service (P4)]] - `references` [EXTRACTED]
- [[Part 2c the feature layer; 335 of 335 tests pass on both compilers at the quick tier]] - `references` [EXTRACTED]
- [[The outside check is coarse a defect that moves a volume by less than 0.1 to 0.5 % could pass]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_215