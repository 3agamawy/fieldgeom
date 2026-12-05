---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L456"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Snyder 1992: Interval Analysis for Computer Graphics

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Intervals and Lipschitz bounds
> **Snyder. Interval Analysis for Computer Graphics**
>
> - **Venue / year:** SIGGRAPH 1992.
> - **Link:** https://microsoft.com/en-us/research/wp-content/uploads/2017/01/snyder0_siggraph92.pdf
> - **File:** `Snyder-1992-IntervalAnalysis.pdf`
> - **Status:** Skimmed. Second pass: re-read the parts on range bounds, mean value forms, the
>   uniqueness test and constrained minimization.
> - **Phase it matters for:** Phase 1: P2 (ranges and the interval evaluator) and P5 (certified
>   closest point on B-spline faces). Every later phase uses it.
> - **Summary:** Shows that two generic algorithms, constraint solving and constrained global
>   minimization, can be driven entirely by functions that return a guaranteed range over a box,
>   and that the answers stay correct in floating point.
> - **What it means for our design:**
>   - The "range over a box" function is the interface every leaf and operator must provide. Leaves
>     get hand-written tight ranges where the generic rule is loose.
>   - Branch-and-bound minimization over boxes is the template for the certified closest point, for
>     the minimum over the motion parameter in general sweeps, and for the certified cusp height
>     in M1.
>   - The guarantee only holds if every interval operation rounds outward, which we must do
>     explicitly on the CPU and plan for on the GPU.
>   - Second pass, for P5 (trimmed B-spline faces): its minimization keeps a lower and an upper
>     bound on the minimum while it subdivides, and its uniqueness test (an interval Newton step
>     that maps a box into itself) proves that a box holds exactly one solution. Together they are
>     the plan for certified closest points on spline faces: the result stays LOWER BOUND until the
>     two bounds are closer than the tolerance.
>   - Mean value forms give tighter ranges than plain interval evaluation on small boxes. That is
>     the same idea as the "centre value plus rate times radius" enclosure in the architecture.
> - **Brief section 4:** No claim concerns it. It is the basis of the "interval arithmetic, not
>   sampled culling" decision in section 2.
>

Open in VS Code: [docs/refs/READING_LIST.md:456](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:456)
<!-- context:end -->

## Connections
- [[CertifyExact a failed check escalates to a branch-and-bound closest-point search]] - `cites` [EXTRACTED]
- [[Freeform faces (P5) certified branch-and-bound over the parameter domain, after Snyder 1992]] - `cites` [EXTRACTED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `conceptually_related_to` [EXTRACTED]
- [[Measured by a certified branch-and-bound height search over ranges, not by sampling]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[Reference documents and reading rules (brief section 11)]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers