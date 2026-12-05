---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L83"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# S5: one facade fg::api with three faces (C++, Python, HTTP service); clients contain no geometry code

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S5 | **The engine and the applications are separate. One facade (`fg::api`) has three faces: C++, Python and an HTTP service. Clients contain no geometry code** | Required by the brief. It keeps the Phase 1 viewer and the Phase 4 applications replaceable front ends of one engine | Expensive once clients exist |

Open in VS Code: [docs/DECISIONS.md:83](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:83)
<!-- context:end -->

## Connections
- [[Engine]] - `rationale_for` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Product-ready from day one the engine and the app are separate]] - `references` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]
- [[The commands of fg are a library (cli, view and the embedded page), so the tests can run them; both are clients of the facade]] - `references` [INFERRED]
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - `semantically_similar_to` [INFERRED]
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Product_Readiness_and_Identity