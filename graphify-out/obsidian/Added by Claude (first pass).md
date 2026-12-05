---
source_file: "docs/refs/READING_LIST.md"
type: "concept"
community: "Reference Rules and Papers"
location: "L987"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Added by Claude (first pass)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list
> **Added by Claude**
>
> Nine papers found during the first pass. Barbier 2025 and Hart 1996 were retrieved and read in
> the second pass. Saye was retrieved from the author's own page on 2026-12-04 and is not read yet.
> Dekkers and Farjana still could not be downloaded from an open source. All three are marked "Not
> read". They matter for M7 only. Nine more papers, found in the second pass for the STEP-first plan,
> have their own section after this one.
>
> **Bálint, Valasek, Gergó. Operations on Signed Distance Functions**
>
> - **Venue / year:** Acta Cybernetica 24(1), 2019, 17-28. Open access.
> - **Link:** https://cyber.bibl.u-szeged.hu/index.php/actcybern/article/view/4004
> - **File:** `Balint-2019-OperationsOnSDFs.pdf`
> - **Status:** Skimmed (the offset theorem, its corollary and the remarks).
> - **Phase it matters for:** Phase 1: P2 (the offset rows of the distance-class table).
> - **Summary:** Proves that subtracting a constant from an exact signed distance function gives an
>   exact signed distance function of the offset shape only on the far side of the offset surface,
>   and shows by counterexample that it fails on the near side at convex features.
> - **What it means for our design:** It confirms the offset rule in our distance-class algebra,
>   which I had derived separately: growing a shape keeps the outside exact and makes the inside a
>   lower bound, and shrinking does the reverse. The pre-print in priority A cites a 2023 follow-up
>   by the same authors on distance estimates, which I did not obtain.
> - **Brief section 4:** Supports "min/max composition gives bounds elsewhere" for the offset case.
>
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
> **Keeter. Implicit kernels for solid modeling**
>
> - **Venue / year:** Talk slides, January 2018, author's site.
>
> *… 115 more lines in the source.*

Open in VS Code: [docs/refs/READING_LIST.md:987](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:987)
<!-- context:end -->

## Connections
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `references` [EXTRACTED]
- [[Bálint, Valasek, Gergó 2019 Operations on Signed Distance Functions]] - `references` [EXTRACTED]
- [[Dekkers et al. 2004 CSG with soft blending using Lipschitz-based implicit surfaces (not retrieved)]] - `references` [EXTRACTED]
- [[Farjana, Han 2018 Persistent Identification of Topological Entities in CAD (not retrieved)]] - `references` [EXTRACTED]
- [[Hart 1996 Sphere Tracing]] - `references` [EXTRACTED]
- [[Ju et al. 2002 Dual Contouring of Hermite Data]] - `references` [EXTRACTED]
- [[Keeter 2018 Implicit kernels for solid modeling (libfive talk slides)]] - `references` [EXTRACTED]
- [[Kobbelt et al. 2001 Feature Sensitive Surface Extraction from Volume Data]] - `references` [EXTRACTED]
- [[Saye 2015 High-Order Quadrature for Implicitly Defined Surfaces and Volumes]] - `references` [EXTRACTED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reference_Rules_and_Papers