---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Face-Set Leaf and Numerics"
location: "L109"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Keeter 2020: Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority A
> **Keeter. Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces**
>
> - **Venue / year:** ACM Transactions on Graphics 39(4), SIGGRAPH 2020.
> - **Link:** https://www.mattkeeter.com/research/mpr/keeter_mpr20.pdf
> - **File:** `Keeter-2020-MassivelyParallelRendering.pdf`
> - **Status:** Read.
> - **Phase it matters for:** Phase 1: P3 (GPU hierarchy and per-region simplification). Then Phase 2:
>   C2.
> - **Sign convention:** Negative inside, union = min. Same as ours.
> - **Summary:** A shape written as one arithmetic expression is flattened into an instruction tape
>   and run by an interpreter on the GPU. Space is split into tiles, each tile is evaluated once with
>   interval arithmetic, tiles proven inside or outside are dropped, and every remaining tile gets
>   its own shortened tape before being split again.
> - **What it means for our design:**
>   - This is the evaluation pattern we adopt: a tape, interval evaluation per region, and a pruned
>     tape per region. The pruning rule is simple and sound. At each min or max, if the two argument
>     intervals do not overlap, one side can never win inside the region and its whole subtree is
>     dropped. This kind of pruning leaves every value in the region unchanged, which is exactly the
>     M2 pass criterion (results with culling identical to results without).
>   - The hierarchy is deliberately shallow with a large branching factor (64 children per level,
>     three levels in 3D) so that all threads in a GPU work group run the same tape. A deep octree
>     with a different workload on every branch is what he calls GPU-unfriendly. Our cache interface
>     must therefore not assume a binary octree. A wide, shallow grid of bricks fits both this paper
>     and the brief's per-brick local frames.
>   - It is an interpreter, not generated code. He measures the interpreter at about 19 times slower
>     per evaluation than a compiled kernel for the same expression, and still far faster overall
>     because the tapes become so short. Compiling a kernel per model took seconds. We follow the
>     interpreter route.
>   - His tape works at the level of single arithmetic operations. He notes that carrying metadata
>     such as bounding boxes through arbitrary arithmetic is an open problem. We need metadata on
>     every leaf (distance class, patch identity, closest point), so our tape works at the level of
>     whole primitives and sweeps. That keeps identity and exactness attached, and it shortens tapes.
>   - Things that are not closed-form expressions are handled in his earlier CPU work as "oracles":
>     black boxes that offer point, interval and derivative evaluation. A swept-volume node is
>     exactly such an oracle. The paper leaves oracles on the GPU as future work, so there is no
>     published recipe for our M3/M4 combination.
>   - Interval arithmetic on the GPU uses CUDA's operations with an explicit rounding direction. He
>     observes that ordinary rounding gave the same pictures at the same speed. That is acceptable
>     for rendering and not for certified bounds, so we keep directed rounding. It is also the
>     reason ENVIRONMENT.md prefers CUDA over the portable GPU APIs.
>   - Smooth blends cannot be pruned the way min and max can, and his blend-heavy model is the
>     slowest by a wide margin. Expect the same for M7 blends.
> - **Brief section 4, verified:**
>   - "Interval arithmetic over a spatial hierarchy with a simplified expression per region":
>     **confirmed.**
>   - "Needs only C0 continuity": **confirmed.** The paper says so and presents it as the reason
>     warps and blends that are not Lipschitz are allowed.
>   - "Does not address distance exactness": **confirmed.** The method only ever uses the sign of
>     the expression. Nothing in it depends on, checks or reports whether the value is a distance.
> - **Other numbers worth keeping (as reported):** Average tape length fell from 6056 clauses to 356
>   per tile and 28 per subtile on the text benchmark. A 961-clause architectural model rendered at
>   1024^3 voxels in 22.6 ms on a GTX 1080 Ti. Our card is a GTX 1080, the next model down, so these
>   times are an upper limit on what to expect, not a prediction.
>

Open in VS Code: [docs/refs/READING_LIST.md:109](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:109)
<!-- context:end -->

## Connections
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - `conceptually_related_to` [EXTRACTED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `conceptually_related_to` [EXTRACTED]
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - `cites` [EXTRACTED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority A papers]] - `references` [EXTRACTED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `cites` [EXTRACTED]
- [[Subdivision a cell is split when its pruned program has too many leaves; the hierarchy is wide and shallow]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics