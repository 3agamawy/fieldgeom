---
source_file: "docs/specs/C1.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L111"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# C1 proposed pass criteria: the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsC1|docs/specs/C1.md]] › C1 specification (formerly M1): closed-form cusp test and property tests
> **Proposed pass criteria (please confirm or change)**
>
> 1. **Cusp.** The closed-form height lies inside the reported enclosure, and the half-width is at
>    most 50 nm (the brief's criterion).
> 2. **Tighter target, proposed:** half-width at most **1 nm** for the CPU float64 reference. I
>    expect this to be achievable because float64 resolves about 1e-13 mm at this scale and the
>    search tolerance is ours to choose, but it is a target until measured. The 50 nm figure would
>    then be kept for the FP32 GPU path in M3.
> 3. **Lower bound.** Zero violations over at least 100 random scenes with at least 200 query points
>    each.
> 4. **Declared classes.** Zero failures of the EXACT and over-claim tests.
> 5. **Booleans, offsets, sweeps, ranges, intervals, kernels.** Zero failures.
> 6. **Determinism.** Bit-identical results across runs and thread counts. Proposed in addition:
>    bit-identical between MSVC and clang-cl, which holds if the kernels use only correctly rounded
>    operations. Say if you would rather not require this.
> 7. **Both compilers** build without warnings and pass every test.
>
> The M1 report will state every measured number: the enclosure, the half-width, the time, the
> number of boxes, the scene and point counts, and the seeds.

Open in VS Code: [docs/specs/C1.md:111](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C1.md:111)
<!-- context:end -->

## Connections
- [[N5 kernels use only correctly rounded operations]] - `references` [INFERRED]
- [[U14 the C1 pass criteria are explained and confirmed before C1 starts]] - `references` [INFERRED]
- [[specsC1]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Assembly_Representation_Mapping