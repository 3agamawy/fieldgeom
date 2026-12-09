---
source_file: "docs/reports/VIEWER_FIXES.md"
type: "document"
community: "Community 348"
location: "L64"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_348
---

# Where a drawing's time goes (item 8)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsVIEWER_FIXES|docs/reports/VIEWER_FIXES.md]] › The eleven fixes from the test of the web viewer
> **Where a drawing's time goes (item 8)**
>
> Seconds, final build, one run each, through the service under `tools/gentle.ps1` (8 processors).
> Each step's time holds the time it waited for the field's answers; "field" is the sum of those
> waits. "Write" is turning the cells into the result, and pictures on the way.
>
> | Part, evaluator | Rounds | Grow | Crossings | Corners | Triangles | Check | Write | Field | Time to the solid |
> |---|---|---|---|---|---|---|---|---|---|
> | Exact, card | 6 | 0.062 | 0.640 | 0.303 | 0.125 | 0.437 | 0.105 | 0.146 | 1.968 |
> | Freeform, card | 5 | 0.073 | 0.625 | 0.357 | 0.173 | 0.396 | 0.269 | 0.251 | 3.135 |
> | Exact, processor | 6 | 0.758 | 1.503 | 0.615 | 0.244 | 1.963 | 0.231 | 3.646 | 5.518 |
> | Freeform, processor | 5 | 9.109 | 15.227 | 8.603 | 8.117 | 21.714 | 0.461 | 61.419 | 63.902 |
>
> With the card, no step is large: the field's answers take 7 to 8% of the time. The steps add up to
> 1.67 s of the exact part's 1.968 s and 1.89 s of the freeform part's 3.135 s; the rest is reading
> the file, building the bricks and fetching the result. Without the card the field's
> answers take 96% of the freeform part's time. So the only change to the work itself was to
> share the processor's points over the threads a few at a time (before, each thread took one
> stretch and the others waited for the slowest). A picture is sent after a round once 1 s has gone
> by since the start (then every 3 s), so that a part drawn in under a second is not slowed by it.
>

Open in VS Code: [docs/reports/VIEWER_FIXES.md:64](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/VIEWER_FIXES.md:64)
<!-- context:end -->

## Connections
- [[The eleven fixes from the test of the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_348