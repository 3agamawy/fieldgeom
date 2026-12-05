---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L260"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Wang et al. 2024: Implicit Swept Volume SDF

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority A
> **Wang, Zhang, Zhang, Zeng, Yu, Xu, Xu, Gao. Implicit Swept Volume SDF: Enabling Continuous Collision-Free Trajectory Generation for Arbitrary Shapes**
>
> - **Venue / year:** ACM Transactions on Graphics 43(4), SIGGRAPH 2024. arXiv 2405.00362.
> - **Link:** https://arxiv.org/abs/2405.00362
> - **File:** `Wang-2024-ImplicitSweptVolumeSDF.pdf`
> - **Status:** Read (the swept-volume sections, implementation notes, results and limitations in
>   full; the robot trajectory-optimization sections were skimmed, they are not relevant to us).
> - **Phase it matters for:** Phase 2: C3 (one pruning idea for the inverted-trajectory sweep). Phase
>   3: M4.
> - **Sign convention:** Negative inside. Same as ours.
> - **Summary:** The usual swept-volume field, the smallest tool distance over the whole motion, is a
>   true distance outside the swept volume and under-reports depth inside it. The paper recovers the
>   true depth inside by shrinking a ball around the query point until no sample inside the ball
>   lies outside the swept volume.
> - **What it means for our design:**
>   - It confirms the distance class of our sweep node: the inverted-trajectory minimum is EXACT
>     outside the swept volume and a LOWER BOUND on depth inside. In the stock model the sweeps are
>     subtracted, so "inside the sweep" is the air side of the stock. Material-side distances are
>     the exact ones, and air-side distances are lower bounds, which is what collision needs.
>   - Their repair for the inside is iterative and sample-based: sample the ball, find the worst
>     violation, shrink the radius by it, repeat. It converges in the limit but a finite sample set
>     gives no bound, and they report it is far from real time in 3D. For us it is a possible
>     fallback when a certified air-side distance is needed, not a core method. The witness test
>     from the previous entry is cheaper and gives a certificate at most points: take the nearest
>     point on the tool at the minimizing instant, and check that it is not inside the tool at any
>     other instant.
>   - One idea is worth taking for M4. To find the global minimum over the motion parameter they
>     first replace the tool by a bounding sphere, whose distance along the motion has a closed
>     form, and use it to discard the time intervals that cannot contain the minimum. Turned into an
>     interval bound, this is a rigorous pruning rule for our branch-and-bound over the motion
>     parameter. Their own search inside the remaining intervals uses a fixed time resolution and
>     gradient descent, which is not guaranteed.
>   - Neighbouring query points give good starting values, which they report as a 4 to 5 times
>     speed-up. Coherent batches matter for our evaluation API as well.
> - **Brief section 4:** No claim in section 4 concerns this paper. The brief lists it in M4 as an
>   alternative sweep method to "evaluate or stub". Recommendation: stub it behind the sweep
>   interface as an optional exact-interior refinement and do not put it on the critical path.
>

Open in VS Code: [docs/refs/READING_LIST.md:260](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:260)
<!-- context:end -->

## Connections
- [[Composition rules for distance classes union, intersection, difference, offset, sweep]] - `conceptually_related_to` [EXTRACTED]
- [[M4 continuous 5-axis swept volumes]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority A papers]] - `references` [EXTRACTED]
- [[Sweep methods LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers