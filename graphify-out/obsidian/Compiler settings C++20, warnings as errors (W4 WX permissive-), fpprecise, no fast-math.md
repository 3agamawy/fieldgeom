---
source_file: "docs/specs/M0.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L30"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Compiler settings: C++20, warnings as errors (/W4 /WX /permissive-), /fp:precise, no fast-math

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsM0|docs/specs/M0.md]] › M0 specification: repository, build, test runner, benchmark harness
> **Compiler settings**
>
> - C++20, no compiler extensions.
> - Warnings are errors: `/W4 /WX /permissive-` on MSVC and clang-cl.
> - Floating point: `/fp:precise`, and on clang-cl also `-ffp-contract=off`. No fast-math anywhere.
>   Interval arithmetic in M1 depends on this, and an M1 test will detect a violation.
>

Open in VS Code: [docs/specs/M0.md:30](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/M0.md:30)
<!-- context:end -->

## Connections
- [[C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH]] - `references` [INFERRED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [INFERRED]
- [[T2 MSVC is the primary compiler, clang-cl the second]] - `references` [INFERRED]
- [[specsM0]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Assembly_Representation_Mapping