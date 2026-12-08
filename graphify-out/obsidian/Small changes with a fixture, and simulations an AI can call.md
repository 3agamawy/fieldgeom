---
source_file: "docs/reports/SIMULATE.md"
type: "document"
community: "Community 300"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_300
---

# Small changes with a fixture, and simulations an AI can call

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[SIMULATE|docs/reports/SIMULATE.md]]
> **Small changes with a fixture, and simulations an AI can call**
>
> 2026-12-08, GTX 1080 and i7-8700K. Second part of "small changes, with a fixture" (`TASKS.md`,
> `OPEN_QUESTIONS.md`, B15). The first part is `FORMULA.md`.
>
> | Agreed mark | Result |
> |---|---|
> | Changing one hole gives exactly the same result as preparing everything again | The same to the last bit: the table of faces on three designs, and the scores of 12 versions of `milled_part` |
> | The fixture is not prepared a second time | 2 solids are prepared in the first call and 0 in every later one, also when the fixture is moved |
> | Design versions and simulations a second are measured | Below |
>
> **Versions and simulations a second**
>
> A part that is a design, a fixture of two solids (one design and one STEP file), and a 6 mm
> ball-nosed tool in a holder (79 balls). 100 straight motions of 100 places each, asked from Python.
>
> | | `block_with_hole` | `milled_part` |
> |---|---|---|
> | First call, fixture prepared and copied to the GPU | 160 ms | 157 ms |
> | The same call again | 2.5 ms | 6.9 ms |
> | 1,000 versions in one call | 1.19 s | 4.78 s |
> | Versions a second, 100 motions each | 837 | 209 |
> | Motions a second | 83,700 | 20,900 |
>
> The motions and the fixture stay on the GPU between calls. A version is a new formula, worked out in
> 0.004 ms (`block_with_hole`) to 0.1 ms (`milled_part`). `milled_part` is slower because its formula
> has 18 shapes.
>
> **Three ways in**
>
> - **C++:** `Engine::simulate` is a job with progress and cancel (`api/simulate.h`).
> - **Python:** `python/fieldgeom`, over a small C interface with ctypes and numpy. Numbers go across as
>   arrays, without text. The engine stays loaded for as long as the program holds it.
> - **`fg simulate setup.json`:** a command for trying things out. It starts from nothing each time.
>
> Every motion gets the least clearance that is certain, the clearance found, what is nearest (part or
> fixture, which face), with the tool or with the holder, at which step, and how many places cut in or
> cannot be told. A version that cannot be built says why, and all its places count as unsure.
>
> **A changed design without starting over**
>
> The table of faces is now only needed for some of the distances and for pictures. Its check against
> the formula took 85% to 95% of the time and runs on several threads now. Curves where two surfaces
> meet are remembered, so a change works out only those that it moved.
>
> | Design | From the start, 1 thread | After a change, 4 threads |
> |---|---|---|
> | `block_with_hole` | 7.7 ms | 3.6 ms |
> | `demo_block` | 18.9 ms | 6.7 ms |
> | `milled_part` | 262 ms | 91 ms |
>
> **Doubtful spots**
>
> Until now one doubtful spot made the engine refuse the whole table of a design. A table in which a
> few faces cannot be evaluated is now kept, and only the places near them stay open. There the
> formula's answer is used, which knows one end of the distance. Pictures of such a design come from
> the formula.
>
> | 3,000 random designs, 207 of them empty | Before | Now |
> |---|---|---|
>
> *… 17 more lines in the source.*

Open in VS Code: [docs/reports/SIMULATE.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/SIMULATE.md:1)
<!-- context:end -->

## Connections
- [[A changed design without starting over]] - `contains` [EXTRACTED]
- [[Doubtful spots]] - `contains` [EXTRACTED]
- [[SIMULATE]] - `contains` [EXTRACTED]
- [[Three ways in]] - `contains` [EXTRACTED]
- [[Versions and simulations a second]] - `contains` [EXTRACTED]
- [[What it does not do_3]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_300