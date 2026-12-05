---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L680"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Dutta et al. 2025: Implicit Neural Field-Based Process Planning for Multi-Axis Manufacturing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Field-based toolpath and process planning
> **Dutta, Zhang, Liu, Chen, Wang. Implicit Neural Field-Based Process Planning for Multi-Axis Manufacturing**
>
> - **Venue / year:** arXiv 2511.17578 (version 2, April 2026).
> - **Link:** https://arxiv.org/abs/2511.17578
> - **File:** `Dutta-2025-NeuralFieldProcessPlanning.pdf`
> - **Status:** Skimmed (abstract, introduction, the milling formulation and the conclusion, of 76
>   pages).
> - **Phase it matters for:** Phase 3: M5.
> - **Sign convention:** Negative inside for the part's distance field, same as ours.
> - **Summary:** Represents manufacturing layers and the toolpaths within them as level sets of
>   neural networks and optimizes them together. Collision avoidance is a penalty evaluated at
>   sample points on the tool against the part's distance field and the other layers. Shown for
>   multi-axis printing and for 5-axis rough milling, with physical tests.
> - **What it means for our design:** It is the nearest thing found to volumetric field-based
>   subtractive planning, so M5 is less unexplored than the brief assumed. What it does not do is
>   what we would add: its collision test is sampled and penalized with no guarantee, its fields
>   are trained networks with no error bound, and it does not control engagement or report
>   machined-surface accuracy. Layers as level sets of a field, and paths as level sets within a
>   layer, is the formulation "curve tracing as field intersection" in M5 should start from.
> - **Brief section 4, contradicted in part:** "Volumetric field-based subtractive toolpaths are not
>   established" should be narrowed. Field-based 5-axis roughing layers have been demonstrated
>   here. Engagement-controlled volumetric paths with guaranteed clearance have not been found.
>

Open in VS Code: [docs/refs/READING_LIST.md:680](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:680)
<!-- context:end -->

## Connections
- [[Literature context, as verified against the papers (brief section 4)]] - `conceptually_related_to` [EXTRACTED]
- [[M5 curve tracing and 3D constant engagement (research risk)]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers