---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L341"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Behandish, Nelaturi, de Kleer 2018: Automated Process Planning for Hybrid Manufacturing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority A
> **Behandish, Nelaturi, de Kleer. Automated Process Planning for Hybrid Manufacturing**
>
> - **Venue / year:** Computer-Aided Design, 2018 (SPM 2018 special issue). arXiv 1805.07035.
> - **Link:** https://arxiv.org/abs/1805.07035
> - **File:** `Behandish-2018-HybridManufacturingPlanning.pdf`
> - **Status:** Read (sections 1 to 5 and the results and conclusion in full; the Boolean-algebra
>   proofs in sections 6 to 8 were skimmed).
> - **Phase it matters for:** Phase 3: M6.
> - **Sign convention:** Not applicable. Shapes are point sets and indicator functions.
> - **Summary:** Each additive or subtractive capability, in each setup, contributes one
>   "primitive": the best shape that capability alone can make. A process plan is a Boolean
>   expression over those primitives, and because a finite set of primitives cuts space into a
>   finite set of cells, both the manufacturability test and the search for a cheap plan can be
>   done symbolically on those cells.
> - **What it means for our design:**
>   - This is the baseline for M6. Accessibility is a configuration-space question: the set of tool
>     placements that do not collide with the part, and the region the cutting portion can reach
>     while staying in that set (the maximal removable region). They compute it for all placements
>     at once by convolving sampled indicator functions with the FFT.
>   - A field kernel answers the same question one placement at a time with a bound: the tool is
>     collision-free at a placement when the part's field is positive, with margin, over the tool.
>     For M6 the comparison is therefore accuracy and time: the FFT gives every placement at grid
>     resolution, the field gives chosen placements with certified clearance.
>   - A plan as a Boolean expression of shapes is the same object as our field graph, so plans,
>     intermediate workpiece states and removal volumes can all be nodes in one graph. Their plan
>     cost is volume removed or deposited, which is our mass-properties query with a bound.
>   - Their interchangeability test uses a global tolerance, and partly cut cells are handled by
>     splitting. Certified bounds on cell volumes and distances would make that test rigorous.
> - **Brief section 4, verified:**
>   - "C-space accessibility via FFT convolution": **confirmed.** Minkowski sums and differences are
>     computed as level sets of convolutions of indicator functions, evaluated by FFT in
>     O(n log n), and the paper notes this is well suited to GPUs. It speaks of samples, and the
>     grid is a voxel grid in effect.
>   - "A*/IDA* over Boolean plans": **partly confirmed.** This paper names A* best-first search as
>     an example of the standard search it uses. It does not mention IDA*. See the Harabin 2022
>     entry for whether the later papers do.
>   - "Baseline for feature-free planning": **confirmed.** It positions itself against feature
>     recognition and builds on the group's earlier machining-only planner.
>
>
> ---
>

Open in VS Code: [docs/refs/READING_LIST.md:341](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:341)

Groups it belongs to:

- Feature-free process planning (PARC), the baseline for M6: with [[Behandish et al. 2019 Automated Process Planning for Turning]], [[Harabin, Behandish 2022 Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes]], [[Harabin et al. 2024 Deep Neural Implicit Representation of Accessibility]], [[M6 accessibility and sequencing against the PARC baseline]]
<!-- context:end -->

## Connections
- [[Harabin, Behandish 2022 Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes]] - `semantically_similar_to` [INFERRED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[M6 accessibility and sequencing against the PARC baseline]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority A papers]] - `references` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers