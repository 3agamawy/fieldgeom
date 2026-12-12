---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 272"
location: "L955"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_272
---

# Phase 2: cuts, and CAM for the shop floor

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan
> **Phase 2: cuts, and CAM for the shop floor**
>
> **Started on 2026-12-11, on the owner's order** ([[docsDECISIONS|DECISIONS.md]], U57). C1 to C4 and
> Gate G1 are the brief's steps. #13 to #17 were added on 2026-12-10: calibrated tools, checking
> G-code before the machine runs it, and integrals with bounds. #29 and #30 were added on
> 2026-12-11 (U55): the same bits on every operating system, and one panel for designs and
> imported parts. #31, #32 and #33 were added the same day as engineering and safety items (U56):
> how the stock is held and what its answers may claim, frames across several bodies, and the
> limits of memory and time. The fourth item of that word, integrals with bounds and cutter
> engagement, is step #16.
>
> **The order is the owner's, in four milestones, with a stop and a report after each (U57):**
>
> 1. **Specs and foundations: #31, #32, #33 and C1.** Built on 2026-12-11
>    ([[specsPHASE_2_M1|specs/PHASE_2_M1.md]], [[reportsPHASE_2_M1|reports/PHASE_2_M1.md]]).
> 2. **Culling at scale: C2** ([[C2|specs/C2.md]]).
> 3. **Design with AI, then playback, G-code and the early CAM steps.** First the four steps the
>    owner added on 2026-12-11 (U58): #34, the first part of #21, #35 and the second part of #20.
>    Then C3, C4, #15, #16, #29 and #30 ([[C3|specs/C3.md]]).
> 4. **The gate, and the measured tool: Gate G1, then #13 and #14.** The work stops and reports
>    before this milestone, so that the owner confirms the gate and gives the presetter's files.
>
> **Tools are nominal until milestone 4**, by the owner's word: ball, flat and bull ends as stacks
> of round stages in `(r, z)`, every number an interval and every stage with its zone of the tool,
> so that a tool measured on a presetter plugs in as the same thing with wider intervals. #17 is
> not named in the order of milestones. It stands after #14, because its force half wants the
> measured tool.
>
> **The four steps for design with AI (U58).** The engine is fast at changing a design and
> checking it, and slow at a first draft: it has no fillet and no shell, and a language model
> knows other tools' words better than ours. The four steps turn the first draft into a search
> that runs on the speed the engine has: the design carries its requirements and the engine
> referees every variant (#34), each check says how it changes with each size (#21, first part),
> rounded edges and shells become exact features (#35), and designs are written in words the
> models already know (#20, second part). They stand before C3 because C3 defines the flags for
> gouges and collisions, which are verdicts of the same kind as #34's, and because milled parts
> have corner radii.
>
> **#31. Stock state during sweeps and cuts, with the status of every answer kept honest**
>
> - **Goes with:** C1, C2, C3 and #19, and [[docsARCHITECTURE|ARCHITECTURE.md]], sections 3.2, 7.4
>   and 8.
> - **Added by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U56), as an engineering and
>   safety item of Phase 2: "Explicit stock-state handling during sweeps/cuts: Clarify how stock state and swept cuts are represented and keep exact vs. lower-bound status honest where `max(A, -B)` or sweeps only provide bounds."
> - **Implemented & Measured (2026-12-11, milestone 1;
>   [[reportsPHASE_2_M1|reports/PHASE_2_M1.md]], marks 153 to 158):**
>   - **How the stock is held** (`fieldgeom/process/stock.h`). The stock is a node of the graph:
>     the starting shape minus one swept solid for every cut, `max(A, -B)` with negative inside.
>     The stock after move `i` is state `i`, state 0 is the starting shape, and every answer names
>     the state it was made on. Each of the 8 states of a stock of 7 moves gives, at 300 points,
>     the bits of a stock built with only those moves.
>   - **What an answer may claim.** In the material the answer is the true distance, certified: at
>     1,500 points it is within 4.3e-14 mm of an independent reference. In the air it is a lower
>     bound, and exact only with a witness, a point of the surface found that near: of 600 points
>     in what was cut away, 452 were exact with a witness and 148 a lower bound, and 25,104 tries
>     found no material nearer than an answer allows. Above the ridge between two passes the
>     answer is bound-only and says "at least". Above the middle of a groove it is certified.
>   - **Limits.** "Is it above this, is it below that" is answered yes or no only where the bound
>     of the value proves it, and "cannot say" otherwise.
>   - **Leaving moves out changes no bit**: 1,000 points and 1,000 boxes on a cube with 60 moves,
>
> *… 439 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:955](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:955)
<!-- context:end -->

## Connections
- [[13. Calibrated tool twin with two envelopes]] - `contains` [EXTRACTED]
- [[14. G-code certifier before cycle start, with crash attribution]] - `contains` [EXTRACTED]
- [[15. Cutter offsets for general cutters, by convex support functions]] - `contains` [EXTRACTED]
- [[16. CAD and CAM integrals with bounds]] - `contains` [EXTRACTED]
- [[17. Tools that do not spin, and force waves per flute]] - `contains` [EXTRACTED]
- [[20, second part. An authoring vocabulary the models already know]] - `contains` [EXTRACTED]
- [[21, first part. Derivatives of a check by each named size, carried forward through the tree]] - `contains` [EXTRACTED]
- [[29. A trigonometry of the engine's own the same bits on every operating system]] - `contains` [EXTRACTED]
- [[30. One panel for both kinds of part sizes of recognised features on an imported part]] - `contains` [EXTRACTED]
- [[31. Stock state during sweeps and cuts, with the status of every answer kept honest]] - `contains` [EXTRACTED]
- [[32. Frames of several bodies explicit transforms and precision rules from machine zero to the tool]] - `contains` [EXTRACTED]
- [[33. GPU memory and time limits large parts and heavy sweeps are tiled or fall back, and say so]] - `contains` [EXTRACTED]
- [[34. Requirements as code the engine referees a design against what is asked of it]] - `contains` [EXTRACTED]
- [[35. Fillet, chamfer and shell as exact features of a design]] - `contains` [EXTRACTED]
- [[C1. Cusp test and the tool-sweep tests]] - `contains` [EXTRACTED]
- [[C2. Guaranteed interval culling for tool sweeps]] - `contains` [EXTRACTED]
- [[C3. Cut playback, 3-axis and 3+2]] - `contains` [EXTRACTED]
- [[C4. Simple toolpath generators]] - `contains` [EXTRACTED]
- [[Gate G1. Thesis check]] - `contains` [EXTRACTED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_272