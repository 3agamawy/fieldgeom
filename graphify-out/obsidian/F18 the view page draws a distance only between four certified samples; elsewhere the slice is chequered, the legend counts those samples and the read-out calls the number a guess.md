---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 76"
location: "L162"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_76
---

# F18: the view page draws a distance only between four certified samples; elsewhere the slice is chequered, the legend counts those samples and the read-out calls the number a guess

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions
> **Reader, report and view, as built in P1**
>
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | R1 | **Who reports a fault: the instance where it is found. What depends on it reports `step.unusable`.** Error: something in a returned solid is wrong or missing, or the file is damaged. Warning: shape-like content that is not converted, or something suspicious. Info: a skip that is by design | One fault gives one message at the place to look, and the severity says whether the solid can be trus …
> | R2 | **A part is one group of representations that describe the same shape.** Placements come from the relationship between two representations or from a mapped item, whichever the file uses | Both assembly mechanisms give the same tree. Tested on generated files of both kinds | Moderate |
> | R3 | **A saved view (draughting model) places nothing.** A mapped item in it shows a part and is not an assembly placement | Found on two public NIST files, which read with phantom components or false errors before | Cheap |
> | R4 | **B-spline curves of edges are read as data, for drawing and measuring only.** The edge stays "not exact yet" with a warning until P5 | The edge view and the bounding box need them now. Nothing in the field model depends on them yet | Cheap |
> | R5 | **Bounding boxes hold vertices and edges: exact along lines, circles and ellipses, within a stated chord tolerance along B-splines.** Faces that can bulge beyond their edges are counted, not guessed | An honest box today. The exact box of such faces comes with the field (P2, P5) | Cheap |
> | R6 | **The JSON report has a fixed layout and is compared byte for byte with a stored copy per test file.** `FG_UPDATE_REPORTS=1` rewrites the copies after a deliberate change | Any change in what the reader makes of a file shows up as a diff to read | Cheap |
> | R7 | **An import job runs on its own thread, polls for cancel, and publishes its result only if it succeeds** | `ARCHITECTURE.md` section 12. A thread pool can replace the threads behind the same interface | Cheap |
> | R8 | **`fg view` writes one page that holds its data as JSON in inert script blocks, with every "<" escaped, and builds all text with `textContent`** | A name inside an uploaded file must not be able to run as script in the page. Tested with a hostile name | Cheap |
> | R9 | **The reader stops after a fixed amount of work per file and says so** | A small hostile file can otherwise ask for unbounded work (one face repeated a million times) | Cheap |
>

Open in VS Code: [docs/DECISIONS.md:163](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:163)
<!-- context:end -->

## Connections
- [[A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered]] - `rationale_for` [EXTRACTED]
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[view_page()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_76