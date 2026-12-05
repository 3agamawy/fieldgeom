---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L298"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Sellán, Aigerman, Jacobson 2021: Swept Volumes via Spacetime Numerical Continuation

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority A
> **Sellán, Aigerman, Jacobson. Swept Volumes via Spacetime Numerical Continuation**
>
> - **Venue / year:** ACM Transactions on Graphics 40(4), SIGGRAPH 2021.
> - **Link:** https://www.dgp.toronto.edu/projects/swept-volumes/swept-volumes.pdf (the host refused
>   connections on 2026-12-03; the copy read here is the Internet Archive capture of that same
>   author-hosted file)
> - **File:** `Sellan-2021-SweptVolumesSpacetime.pdf`
> - **Status:** Read.
> - **Phase it matters for:** Phase 2: C3 (reusing the neighbouring answer). Phase 3: M4.
> - **Sign convention:** Negative inside. Same as ours.
> - **Summary:** To mesh the surface of a swept volume, the method grows outward from a few seed
>   points on that surface across a sparse voxel grid, and carries along the instant at which the
>   moving shape was closest, re-optimizing that instant locally at each step so that no global
>   search over time is needed.
> - **What it means for our design:**
>   - It states the distance class of the sweep field directly: the minimum over time of the
>     shape's signed distance is exact outside the swept volume and under-reports depth inside.
>     This is the same finding as Wang 2024 and it is what our sweep node declares.
>   - The valuable idea is coherence of the minimizing instant: it is piecewise continuous over
>     space, so a neighbour's value is an excellent starting point. Our sweep evaluation should
>     accept a hint for the motion parameter, and the cache should store the minimizing instant
>     per brick, both as a warm start and as the source of the "first move that cut this cell"
>     record.
>   - It is a surface-extraction method, and its output is a mesh at a chosen grid resolution. It
>     does not provide a field that can be queried anywhere with a bound, so it cannot be our
>     primary sweep evaluator. Its place behind the sweep interface is as a fast way to find which
>     bricks a 5-axis sweep touches, if interval culling over the motion turns out to be too slow.
>   - It carries no guarantee, and the authors say so: there is no proof of correctness, and a run
>     of missed global minima could in principle drop or wrongly keep whole patches. They report
>     never having seen it. Anything it produces would need to be checked by our own interval
>     tests before it is trusted.
>   - Sampling the motion at fixed time steps ("stamping") is their baseline and they show its
>     cost: the number of time samples needed grows with the grid resolution, and the work scales
>     with volume, not surface. This is the weakness of the Schnös-style voxel simulator and of
>     the baseline we will build in M3.
>   - They note that R-function sweeps avoid the minimization but distort values away from the
>     surface, which rules out offsets. That matters when R-functions are evaluated for blends in
>     M7.
>   - The authors consider it too slow for interactive use and call GPU parallelization
>     non-trivial. Timings are from a laptop CPU.
> - **Brief section 4:** No section 4 claim concerns this paper. It is listed in M4 as an alternative
>   to "evaluate or stub". Recommendation: stub.
>

Open in VS Code: [docs/refs/READING_LIST.md:298](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:298)
<!-- context:end -->

## Connections
- [[M4 continuous 5-axis swept volumes]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority A papers]] - `references` [EXTRACTED]
- [[Stock update and provenance (Phase 2) first_cut_move is recorded at insertion time]] - `conceptually_related_to` [EXTRACTED]
- [[Sweep methods LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers