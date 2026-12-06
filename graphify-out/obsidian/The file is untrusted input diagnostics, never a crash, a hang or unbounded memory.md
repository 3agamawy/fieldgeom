---
source_file: "docs/specs/P1.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L44"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# The file is untrusted input: diagnostics, never a crash, a hang or unbounded memory

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** After a syntax error the reader skips to the end of that instance, reports it and continues

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 2. What gets built › 2.1 Layer 1: the exchange file (ISO 10303-21)
> The file is untrusted input. A damaged or hostile file must produce diagnostics, never a crash, a
> hang or unbounded memory use. After a syntax error the reader skips to the end of that instance,
> reports it with its line number, and continues, so one bad line does not lose the file. Instances
> that depended on the bad one are reported as unusable.

Open in VS Code: [docs/specs/P1.md:44](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:44)
<!-- context:end -->

## Connections
- [[dot-resync()]] - `implements` [INFERRED]
- [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]] - `references` [EXTRACTED]
- [[R9 the reader stops after a fixed amount of work per file and says so]] - `semantically_similar_to` [INFERRED]
- [[Rule 7 every reader is tested with damaged and randomly corrupted input]] - `semantically_similar_to` [INFERRED]
- [[Spainhour, Whitlock, Weiss 2026 Spatially Accelerated Winding Numbers for Curved Geometry]] - `conceptually_related_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Assembly_Representation_Mapping