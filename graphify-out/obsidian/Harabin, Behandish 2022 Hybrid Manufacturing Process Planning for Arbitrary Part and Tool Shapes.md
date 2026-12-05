---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L596"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Harabin, Behandish 2022: Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Feature-free process planning (PARC)
> **Harabin, Behandish. Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes**
>
> - **Venue / year:** arXiv 2205.11805, 2022.
> - **Link:** https://arxiv.org/abs/2205.11805
> - **File:** `Harabin-2022-HybridPlanningArbitraryShapes.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M6.
> - **Summary:** Defines each additive or subtractive action for arbitrary part and tool shapes by
>   morphological operations computed as convolutions on voxel grids, allows plans that overshoot
>   and then correct, scores plans by deposited and removed volume, and searches the plan space.
> - **What it means for our design:** Same role as the 2018 paper: the M6 baseline. Plan cost is a
>   volume, which is our mass-properties query. Their voxel edge length is the accuracy limit of
>   every volume and every accessibility answer.
> - **Brief section 4, verified:** "A*/IDA* over Boolean plans": **confirmed here.** This paper
>   names iterative-deepening A* as its search algorithm and lists it as a contribution. The 2018
>   paper names only A*. "FFT convolution on voxels": **confirmed**, and described as suitable for
>   GPUs.
>

Open in VS Code: [docs/refs/READING_LIST.md:596](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:596)

Groups it belongs to:

- Feature-free process planning (PARC), the baseline for M6: with [[Behandish, Nelaturi, de Kleer 2018 Automated Process Planning for Hybrid Manufacturing]], [[Behandish et al. 2019 Automated Process Planning for Turning]], [[Harabin et al. 2024 Deep Neural Implicit Representation of Accessibility]], [[M6 accessibility and sequencing against the PARC baseline]]
<!-- context:end -->

## Connections
- [[Behandish, Nelaturi, de Kleer 2018 Automated Process Planning for Hybrid Manufacturing]] - `semantically_similar_to` [INFERRED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[M6 accessibility and sequencing against the PARC baseline]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers