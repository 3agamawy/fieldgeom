---
source_file: "docs/specs/TEST_PLAN.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L25"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Rule 7: every reader is tested with damaged and randomly corrupted input

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]] › Test plan › Rules
> 7. **Untrusted input.** Every reader is tested with damaged and randomly corrupted input. A crash
>    or a hang is a failure.

Open in VS Code: [docs/specs/TEST_PLAN.md:25](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/TEST_PLAN.md:25)
<!-- context:end -->

## Connections
- [[Test rules (seven)]] - `references` [EXTRACTED]
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - `semantically_similar_to` [INFERRED]
- [[reader_fuzz_test.cpp]] - `implements` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Assembly_Representation_Mapping