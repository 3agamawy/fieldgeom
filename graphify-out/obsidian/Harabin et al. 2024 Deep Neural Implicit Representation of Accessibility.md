---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L629"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Harabin et al. 2024: Deep Neural Implicit Representation of Accessibility

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Feature-free process planning (PARC)
> **Harabin, Mirzendehdel, Behandish. Deep Neural Implicit Representation of Accessibility for Multi-Axis Manufacturing**
>
> - **Venue / year:** arXiv 2409.02115, 2024.
> - **Link:** https://arxiv.org/abs/2409.02115
> - **File:** `Harabin-2024-NeuralAccessibility.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 3: M6.
> - **Summary:** Trains a neural network to stand in for the collision measure over positions and
>   tool orientations, because storing one voxel array per orientation becomes too large.
> - **What it means for our design:** It states the weak point of the FFT baseline: time and memory
>   grow with the number of orientations times the number of voxels. A field kernel stores nothing
>   per orientation and evaluates on demand. A learned field has no error bound, so it is a
>   comparison point only.
> - **Brief section 4:** Supports the PARC claims above.
>

Open in VS Code: [docs/refs/READING_LIST.md:629](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:629)

Groups it belongs to:

- Feature-free process planning (PARC), the baseline for M6: with [[Behandish, Nelaturi, de Kleer 2018 Automated Process Planning for Hybrid Manufacturing]], [[Behandish et al. 2019 Automated Process Planning for Turning]], [[Harabin, Behandish 2022 Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes]], [[M6 accessibility and sequencing against the PARC baseline]]
<!-- context:end -->

## Connections
- [[M6 accessibility and sequencing against the PARC baseline]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers