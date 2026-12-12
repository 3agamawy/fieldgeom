---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 272"
location: "L932"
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
> It starts only after the owner approves Phase 1. Nothing of it is built. C1 to C4 and Gate G1 are
> the brief's steps. #13 to #17 were added on 2026-12-10: calibrated tools, checking G-code before
> the machine runs it, and integrals with bounds. #29 and #30 were added on 2026-12-11, at the end
> of the phase by the owner's word (U55). They are not about cuts: the same bits on every operating
> system, and one panel for designs and imported parts. #31, #32 and #33 were added the same day as
> engineering and safety items (U56): how the stock is held and what its answers may claim, frames
> across several bodies, and the limits of GPU memory and time. Each stands before the step that
> needs it. The fourth item of that word, integrals with bounds and cutter engagement, is step #16.
>
> **#31. Stock state during sweeps and cuts, with the status of every answer kept honest**
>
> - **Goes with:** C1, C2, C3 and #19, and [[docsARCHITECTURE|ARCHITECTURE.md]], sections 3.2, 7.4
>   and 8.
> - **Added by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U56), as an engineering and
>   safety item of Phase 2: "Explicit stock-state handling during sweeps/cuts: Clarify how stock state and swept cuts are represented and keep exact vs. lower-bound status honest where `max(A, -B)` or sweeps only provide bounds."
> - **Implemented & Measured (today, 2026-12-11):** no cut is made and no stock is kept. What exists
>   is the ground it stands on. Every answer says certified, bound-only or unknown, and a witness
>   check lifts bound-only to certified only where it succeeds
>   ([[docsARCHITECTURE|ARCHITECTURE.md]], sections 6.1 and 6.2). The rules for union, intersection
>   and difference are held side by side by the property tests of P2: the sides declared exact are
>   compared with brute-force distances, the sides declared lower bound are attacked by searches for
>   a counterexample. How the stock is to be held is written in the architecture and not built.
> - **Planned / Roadmap (Modelled, not yet measured):**
>   - **How the stock is held.** The stock is a node of the graph: the starting block minus the
>     union of the swept volumes of the moves made so far, `max(A, -B)` with negative inside. Each
>     move adds one sweep leaf. The spatial cache keeps a list of leaves for each cell, prunes it,
>     and records the first move that may have reached the cell. The stock after move `i` is a
>     state of the model like any other: it has a number, and a result names the state it was made
>     on (#27).
>   - **What an answer may claim.** Inside the stock, "how much material is left here" is the exact
>     distance. In the air, the distance to the material is a lower bound near cusps and wherever
>     two cuts meet, and exact only where the witness check succeeds. A sweep method that gives an
>     enclosure of its minimum, and not the minimum, gives bound-only. Pruning may not change a
>     status (C2).
>   - **Where the status goes.** The deviation map, the flags for gouges and collisions, the
>     engagement and the first-cut move of C3 each say whether they rest on an exact value or on a
>     bound. A flag is raised only by a value whose bound proves it. "Cannot say here" is an answer
>     of its own.
>   - Pass marks, to be written and confirmed before it starts: on small cases the sides declared
>     exact match a brute-force reference within the stated bound; the sides declared lower bound
>     survive a search for counterexamples; a known cusp case is not called exact; with and
>     without pruning the status is the same bit for bit; no answer is certified without a witness.
> - **Where it stands in the order:** first in Phase 2, before C1. The first cut already reads a
>   stock after two passes, so the rule for what its answer may claim comes before it.
> - **Open (our note):** the places where two cuts meet stay bound-only, and say so, until #19 in
>   Phase 3 gives exact distances there. The record of a cut face, which move made it, is designed
>   with this step, and the question of the record's width comes back with it
>   ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], step #1).
>
> **#32. Frames of several bodies: explicit transforms and precision rules from machine zero to the tool**
>
> - **Goes with:** #2, #11, C3, #13 and #14, and the project model
>   ([[docsARCHITECTURE|ARCHITECTURE.md]], sections 7.5 and 12.4).
> - **Added by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U56), as an engineering and
>   safety item of Phase 2: "Multi-body coordinate frames & precision rules: Define explicit transforms and local-frame `float32` / interval-bound rules across machine zero, fixture, stock, and tool so large coordinates or multi-part assemblies do not lose precision or mix frames."
> - **Implemented & Measured (today, 2026-12-11):** for one part, a query point is moved into the
>   frame of its brick in float64 before any float32 number is squared (#2): the same part 2,000 mm
>   away gives 0 of 46,000 points outside the bound. A brick holds its faces relative to the centre
>
> *… 249 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:932](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:932)
<!-- context:end -->

## Connections
- [[13. Calibrated tool twin with two envelopes]] - `contains` [EXTRACTED]
- [[14. G-code certifier before cycle start, with crash attribution]] - `contains` [EXTRACTED]
- [[15. Cutter offsets for general cutters, by convex support functions]] - `contains` [EXTRACTED]
- [[16. CAD and CAM integrals with bounds]] - `contains` [EXTRACTED]
- [[17. Tools that do not spin, and force waves per flute]] - `contains` [EXTRACTED]
- [[29. A trigonometry of the engine's own the same bits on every operating system]] - `contains` [EXTRACTED]
- [[30. One panel for both kinds of part sizes of recognised features on an imported part]] - `contains` [EXTRACTED]
- [[31. Stock state during sweeps and cuts, with the status of every answer kept honest]] - `contains` [EXTRACTED]
- [[32. Frames of several bodies explicit transforms and precision rules from machine zero to the tool]] - `contains` [EXTRACTED]
- [[33. GPU memory and time limits large parts and heavy sweeps are tiled or fall back, and say so]] - `contains` [EXTRACTED]
- [[C1. Cusp test and the tool-sweep tests]] - `contains` [EXTRACTED]
- [[C2. Guaranteed interval culling for tool sweeps]] - `contains` [EXTRACTED]
- [[C3. Cut playback, 3-axis and 3+2]] - `contains` [EXTRACTED]
- [[C4. Simple toolpath generators]] - `contains` [EXTRACTED]
- [[Gate G1. Thesis check]] - `contains` [EXTRACTED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_272