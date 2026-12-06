---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L149"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# F6: inside or outside by rays: six fixed directions; a ray is given up within 4 x tau of a face's edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F6 | **Inside or outside by rays: six fixed directions, and a ray is given up when it crosses a face's surface within `4 x tau` of the face's edges, on the face or beside it** | In a file with gaps a ray that close to an edge may pass both faces or neither. Found by the check against real files. A known limit is in `OPEN_QUESTIONS.md`, A6 | Cheap |

Open in VS Code: [docs/DECISIONS.md:149](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:149)
<!-- context:end -->

## Connections
- [[A6 inside or outside by rays in a file with large gaps a known limit, not a question for the user]] - `references` [EXTRACTED]
- [[Two defects were found by the check on real files and fixed, each with a test of its own]] - `references` [EXTRACTED]
- [[by_rays()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity