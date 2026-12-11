---
source_file: "docs/reports/P4.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# reports/P4.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/P4.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P4.md) · 20 lines

Recent commits:

- 2026-12-10 · `96a9aa885` · docs: the reports of P6 and of the viewer's marks (P4)

### Full text

#### P4 report: the web viewer

Date: 2026-12-10, on this computer (Windows 10, GTX 1080). The marks are those of `specs/P4.md`. The
tests named here are part of the full suites, which pass with both compilers (`reports/P6.md`).

**Still to come: your own check.** The brief lets that decide: you load your STEP file and can
verify the geometry by eye and by number. `docs/RUNBOOK.md` says how to start and what to try.

| # | Mark | Measured | Pass? |
|---|---|---|---|
| 43 | A probe gives the engine's numbers bit for bit | 10,000 points on 4 test models: value, bound, status and gradient are the same bits (`ServiceTest.AProbeGivesTheEnginesOwnNumbersBitForBit`) | yes |
| 44 | A click lands on the surface, within 1e-5 mm | 2,000 rays on models with a known formula, 1,055 hits, the worst place 3.3e-8 mm off; no ray goes through a wall (`Ray.AClickLandsOnTheSurfaceAndNeverGoesThroughAWall`) | yes |
| 45 | Loading shows progress, can be cancelled, leaves nothing behind | `Engine.AJobReportsProgressAndCanBeCancelled`, `Engine.ALoadThatFailsOrIsCancelledPublishesNothing`, `ServiceTest.AClosedModelLeavesNothingBehind` | yes |
| 46 | Without the key, or from another page, a request is refused | `ServiceTest.OnlyItsOwnPageMayAsk`, `ServiceTest.WithoutAnAddressOnlyThisComputerIsServed`, `ServiceListen.*`. From a second computer, through the firewall rule of the runbook: not tried | yes, on this computer |
| 47 | A 0.1 mm step shows as 0.1 mm, within 0.001 mm | steps of +0.1 and -0.1 mm put into an STL of `box.stp` show as +0.1 and -0.1 mm (`ServiceTest.TheMapFindsAStepOfATenthOfAMillimetre`) | yes |
| 48 | What was not read is listed, with the reason | `ServiceTest.WhatWasNotReadIsSaid`, and on the page in the browser test | yes |
| 49 | Every function works in a real browser, with pictures | `apps/web/test/browser.mjs` in Microsoft Edge: every step worked, 14 pictures in `out/web` (not in git) | yes |
| 50 | A part like those in `samples/demo`: outline within 1 s, solid within 5 s | `part`, `part_bore_0.001_larger`, `part_turned`: outline after 0.76, 0.82 and 0.80 s, solid after 2.94, 3.05 and 2.99 s | yes |
| 51 | No copyleft or unknown licence in the page | react 19.3.1, react-dom 19.3.1, scheduler 0.28.0, three 0.187.0, and cpp-httplib 0.67.0 in the service: all MIT. `apps/web/build.mjs` stops on any licence it does not know | yes |
| 52 | The runbook says how to start it, and its steps were followed here | the build, the page's build and the browser test were run as it says; the double-click on `start_viewer.bat` was not, because nobody was at the computer | yes, but for the double-click |
<!-- context:end -->

## Connections
- [[P4 report the web viewer]] - `contains` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84