---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reference Rules and Papers"
location: "L1011"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Barbier et al. 2025: Lipschitz Pruning of primitive-based SDFs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude
> **Barbier, Sanchez, Paris, Michel, Lambert, Boubekeur, Paulin, Thonat. Lipschitz Pruning: Hierarchical Simplification of Primitive-Based SDFs**
>
> - **Venue / year:** Computer Graphics Forum 44(2) (Eurographics 2025). Open access (CC BY).
> - **Link:** https://diglib.eg.org/handle/10.1111/cgf70057
> - **File:** `Barbier-2025-LipschitzPruning.pdf`, retrieved in the second pass.
>   (`Barbier-2025-LipschitzPruningSlides.pdf` is a talk deck with almost no extractable text.)
> - **Status:** Skimmed (the method, the pruning rule, the far-field treatment, the comparison with
>   interval and affine arithmetic, the limitations).
> - **Phase it matters for:** Phase 1: P2 (range rule) and P3 (culling on the GPU). Phase 2: C2.
> - **Summary:** For each cell of a grid hierarchy over a tree of distance primitives joined by
>   Boolean or smooth operators, builds a smaller tree that gives the same value inside the cell.
>   A branch is judged from values at the cell centre and the cell radius, using only the fact that
>   each field changes by at most a known amount per unit length. It runs on the GPU and splits a
>   cell into 4 x 4 x 4 children per level.
> - **What it means for our design:**
>   - It confirms the pruning rule of the architecture from an independent source. For a union, a
>     branch is dropped over a cell when its value at the centre exceeds the smallest value there
>     by more than twice the cell radius times the rate bound. With ranges formed as centre value
>     plus and minus rate times radius, that is our rule "lower bound above the smallest upper
>     bound". The pruned tree gives the same value inside the cell, which is the property the
>     "identical with and without culling" criterion rests on.
>   - It reports that these centre-based bounds prune about as well as interval or affine
>     arithmetic for trees of distance primitives. Consequence for P3: the GPU can form ranges
>     from one point evaluation per leaf plus a rounding margin, and needs interval kernels only
>     where no rate bound exists. The CPU reference keeps both enclosures and intersects them.
>   - It also replaces far-away parts of the tree by a constant. That keeps a lower bound, not the
>     same value. In our terms it may classify cells and step rays, and it may not answer a value
>     query that is reported as certified.
>   - It names sweeps as future work, so the sweep leaves of Phase 2 are not covered by it.
> - **Brief section 4:** Extends the Keeter claim (a simplified expression per region, on the GPU)
>   to distance trees without interval arithmetic. It does not address certified error bounds or
>   identity.
>

Open in VS Code: [docs/refs/READING_LIST.md:1011](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1011)
<!-- context:end -->

## Connections
- [[Added by Claude (first pass)]] - `references` [EXTRACTED]
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - `conceptually_related_to` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `cites` [EXTRACTED]
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `conceptually_related_to` [EXTRACTED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `cites` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `cites` [EXTRACTED]
- [[Reference documents and reading rules (brief section 11)]] - `cites` [EXTRACTED]
- [[Resolved since the first pass Hasegawa, Kabaldin, Barbier, Hart, Saye]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reference_Rules_and_Papers