---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Python Bindings Plan"
location: "L39"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Python_Bindings_Plan
---

# T6: Python bindings with nanobind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Smaller and faster to compile than pybind11, and it exchanges arrays without copies

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T6 | **Python bindings: nanobind** | Smaller and faster-compiling than pybind11, with direct support for exchanging arrays without copies, including arrays on a GPU, which fits the batch API. BSD-3-Clause. Used from P2 | Moderate once bindings exist |

Open in VS Code: [docs/DECISIONS.md:39](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:39)
<!-- context:end -->

## Connections
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Python_Bindings_Plan