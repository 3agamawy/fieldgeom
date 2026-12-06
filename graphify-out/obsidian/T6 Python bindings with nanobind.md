---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L39"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# T6: Python bindings with nanobind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Smaller and faster to compile than pybind11, and it exchanges arrays without copies

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T5 | **Benchmarks: in-house harness, JSON output** | The brief requires accuracy to be reported with speed and comparisons at equal accuracy. A result record therefore needs error and bound fields, and memory, which general harnesses do not carry | Cheap |

Open in VS Code: [docs/DECISIONS.md:42](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:42)
<!-- context:end -->

## Connections
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Assembly_Representation_Mapping