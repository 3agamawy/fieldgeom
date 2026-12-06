---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L164"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# P2 criterion 19: Python equals C++ bit for bit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 19 | Python equals C++ | the bindings add nothing and lose nothing | the same batch gives bit-identical numbers through both |
> | 20 | Determinism | same input, same output | bit-identical across runs, thread counts, and the two compilers |
> | 21 | Build | clean on both compilers | MSVC and clang-cl build without warnings and pass every test |
> | 22 | Real files | it works on real exporter output | for every file in `samples/`: the sign by the normal rule agrees with ray parity on random points away from bound-only faces, and the share of certified, bound-only and unknown results is reported. **If no real file is available, the report says so in its first line** |

Open in VS Code: [docs/specs/P2.md:164](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:164)
<!-- context:end -->

## Connections
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - `references` [EXTRACTED]
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity