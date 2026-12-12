---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 380"
location: "L123"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_380
---

# Reader, report and view decisions as built in P1 (R1 to R9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | S7 | **The STEP reader produces neutral B-rep data (`fg::brep`) and knows nothing about fields. The kernel knows nothing about STEP** | A second CAD format is a second importer. The reader can be tested without the kernel | Moderate |

Open in VS Code: [docs/DECISIONS.md:123](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:123)
<!-- context:end -->

## Connections
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - `references` [EXTRACTED]
- [[R2 a part is one group of representations that describe the same shape]] - `references` [EXTRACTED]
- [[R3 a saved view (draughting model) places nothing]] - `references` [EXTRACTED]
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - `references` [EXTRACTED]
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `references` [EXTRACTED]
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - `references` [EXTRACTED]
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - `references` [EXTRACTED]
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - `references` [EXTRACTED]
- [[R9 the reader stops after a fixed amount of work per file and says so]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_380