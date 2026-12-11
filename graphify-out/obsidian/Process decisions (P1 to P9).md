---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 173"
location: "L109"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_173
---

# Process decisions (P1 to P9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions
> **Numerics**
>
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N1 | **Distance class is tracked per side (outside, inside), with a Lipschitz bound** | One class per node hides the most useful fact about stock: its material side is exact. It is also needed to reject offsets that would give the wrong shape | Expensive after M1 |
> | N2 | **Tape instructions are whole primitives, not arithmetic operations** | Identity, closest point, class and tight ranges are properties of primitives | Expensive after M1 |
> | N3 | **Intervals round outward with `nextafter`. The rounding mode is never changed** | No hidden global state, safe with threads and optimizers. Costs at most one extra unit in the last place per operation | Cheap, it is inside one class |
> | N4 | **The CPU reference evaluates points as degenerate intervals** | The reported error bound is then rigorous. A faster plain-float64 path can be added later and tested against it | Cheap |
> | N5 | **Kernels use only correctly rounded operations (add, subtract, multiply, divide, square root)** | Makes results reproducible across compilers and makes interval enclosures simple to prove. Trigonometry is confined to building transforms | Moderate |
> | N6 | **No fast-math, no fused multiply-add contraction, checked by a test** | Both silently break N3 to N5 | Cheap |
> | N7 | **Culling is value-preserving: a primitive is dropped only when ranges prove it cannot win** | Makes "identical with and without culling" true by construction | Moderate |
> | N8 | **GPU backend: CUDA 12.x, behind the backend interface** (needs your approval to install, asked when P3 is next) | The only GPU here is an NVIDIA GTX 1080. CUDA offers arithmetic with a chosen rounding direction, which interval bounds on the GPU need. CUDA 13 dropped this card, so 12.x is the ceiling | Moderate, the interface isolates it |
> | N9 | **An imported solid is one leaf whose value is the exact distance to its trimmed faces. It is not tessellated and not converted to a Boolean expression** | It is EXACT on both sides, where a Boolean expression is only a bound away from the surface, and every value keeps its face | Expensive after P2 |
> | N10 | **The sign of an imported solid comes from the nearest face, edge or vertex (Bærentzen and Aanæs 2005). Ray crossing parity is the fallback where that rule cannot decide, and the independent check in tests** | Local, exact for a valid shell, and uses the topology STEP states. Winding numbers are global, approximate and slow, and are kept as the replacement fallback if real files need them  …
> | N11 | **The tolerance of a file is measured at import and `2 x tau` is part of every error bound** | A STEP file defines its solid only up to the exporter's tolerance. Reporting less would be a false claim | Cheap |
> | N12 | **A face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume. Results that could depend on it report status unknown** | Real files load and are exact where they can be. Nothing is dropped or guessed | Moderate |
> | N13 | **The in-trim test is three-valued (inside, outside, undecided), computed on intervals** | No decision near a face boundary is ever forced, and the cost of an undecided one is a known, tiny addition to the error bound | Cheap |
> | N14 | **On the GPU, ranges may be formed from the value at the cell centre and the rate bound alone (Barbier 2025). Replacing far parts of a tree by a constant may classify cells but never answers a certified query** | Cheaper than interval kernels on the GPU with about the same pruning. The second half keeps certified results exact | Cheap, decided again with measurements in P3 |
>

Open in VS Code: [docs/DECISIONS.md:110](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:110)
<!-- context:end -->

## Connections
- [[Process P1 reference papers only from the brief's links and legitimate open copies]] - `references` [EXTRACTED]
- [[Process P2 the git author identity is set for this repository only]] - `references` [EXTRACTED]
- [[Process P3 legal and patent observations are reported in chat only]] - `references` [EXTRACTED]
- [[Process P4 sample CAD files from outside our generator stay in samples, which git ignores]] - `references` [EXTRACTED]
- [[Process P5 each plan item gets a spec with pass criteria before it starts and a report with measured numbers when it ends]] - `references` [EXTRACTED]
- [[Process P6 entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)]] - `references` [EXTRACTED]
- [[Process P7 the exchange-file syntax follows a publicly hosted committee draft of the format's third edition]] - `references` [EXTRACTED]
- [[Process P8 assembly placement follows the PDM Schema Usage Guide, release 4.3]] - `references` [EXTRACTED]
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_173