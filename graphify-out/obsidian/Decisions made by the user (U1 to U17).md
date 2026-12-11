---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 9"
location: "L6"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_9
---

# Decisions made by the user (U1 to U17)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions
> **Decided by you**
>
> From brief version 2, section 10, unless another source is named.
>
> | # | Decision |
> |---|---|
> | U1 | The CAD user model is both API-first and feature history. API-first comes first. Feature history is an ordered view over the same graph, added in M7 |
> | U2 | The names `fieldgeom` and `fg` are kept |
> | U3 | GoogleTest and nanobind are acceptable |
> | U4 | "Identical" for culling means value, gradient, patch id and status, bit for bit. It applies at C2 |
> | U5 | The 500,000-move workload is a raster finishing pattern of a ball-end tool over a smooth analytic surface on a 100 mm block. Design for 16 GB of RAM. It applies at C2 |
> | U6 | Coincident and tangent surfaces: ties are broken by index and reported as bound-only. This stands through Phase 2. Touching faces between assembly instances are listed in the P6 report |
> | U7 | A minimal command-line tool in P1 to inspect a STEP file. Python bindings from P2 |
> | U8 | Named parameters only. Expressions in M7. Angles in radians |
> | U9 | The platform is a web application |
> | U10 | CUDA is not installed until you approve it when P3 is next. If approved it is a 12.x release on D: or E: |
> | U11 | The three definitions for the thesis check (which CPU reference, which hardware, what "equal error" means) are settled with you before gate G1 |
> | U12 | Naming of faces that an edit splits or merges is done in M7, only as far as feature history needs it |
> | U13 | The project's own code has no licence yet |
> | U14 | The C1 pass criteria are not decided. They are explained and confirmed before C1 starts |
> | U15 | **GATE 0, 2026-12-03.** You wrote "approved" while the GATE 0 documents were being finished. I read it as approval of `ARCHITECTURE.md` and of the P1 and P2 pass criteria. It does not cover CUDA, Node.js or the Phase 4 roadmap. This reading is question A4 in `OPEN_QUESTIONS.md` |
> | U16 | **Your own STEP files are private and secret, 2026-12-04.** They are kept on this computer only: never committed, never pushed, never sent to a service. The same holds for what is made from them (reports, view pages, pictures). Nothing about the parts is written into this repository: no file names, sizes, shapes, counts or writing system |
> | U17 | **The index of the views calls a file without a solid "no solid", not "failed", 2026-12-04.** You asked whether the many "partly" rows and the one "failed" meant failed tests. They did not. Your decision: change only that word, keep its colour, keep "loaded" and "partly" and everything else. "failed" remains for a file that cannot be read or a page that cannot be written |
> | U18 | **Step 2 started, 2026-12-05.** You said it is time to start step 2, which opens GATE S1 |
> | U19 | **Step 2 also gets fields without STEP and a feature layer, 2026-12-05** (`specs/P2.md`, sections 9 and 10). This pulls part of M7 and Phase 4 forward: the records only, not design commands, recognition or new node kinds. With it: datums, face names by role, a status for every feature, features that overlap and never just touch, one saved format. Tolerances and material come later. About a …
> | U20 | **B-spline edge curves are their own step right after step 2, behind its own gate and before step 3, 2026-12-05** (was question A3) |
> | U21 | **Pass criteria 23 to 29 confirmed, 2026-12-05.** You answered "yes" to the table of the seven criteria for the shape file and the feature layer (`specs/P2.md`, section 10) |
> | U22 | **Part 2d started and its pass criteria 30 to 35 confirmed, 2026-12-06** (`specs/P2.md`, sections 11 and 12). Hyperbola and parabola edges are read in it together with the B-spline edge curves. Meshes, sheets and wireframe wait until a part of yours needs one (`OPEN_QUESTIONS.md`, A8). You also allowed me to read, from the view pages of your two own files, the shares of slice samples by st …
> | U23 | **Step 3 started, with a shaded 3D view for shape files added to it, 2026-12-06** (`specs/P2.md`, section 13). Its pass criteria 36 to 39 were given to you that day, and you started the step without changing them. The targets of criterion 38 are set with you from the numbers measured in the step |
> | U24 | **Step 4 started, 2026-12-06.** You approved the CUDA download and the pass marks 40 to 42 (`specs/STEP4.md`), and that I go straight through to the speed result. This answers B1 and ends U10 |
> | U25 | **The heavy work moves to the GPU before the web viewer is built, 2026-12-07.** In three stages (`reports/STEP5.md`): preparing a part, keeping the data on the GPU and solving the leftover points there, then `fg view` and `fg probe`. The processor keeps reading the file, giving the GPU its work, single points, and the exact reference that judges the GPU. Not covered: shape files, the shade …
> | U26 | **What the GPU work is for: an AI that optimises toolpaths and designs by running thousands of simulations quickly, 2026-12-07.** So the measure is simulations a second, and the work must be able to spread over many GPUs. The time for one part is not the measure |
> | U27 | **Designs are for milling unless you say a part is made additively, 2026-12-07.** They must respect milling DFM, design for cost, and proper GD&T. Both GD&T standards are kept, ASME Y14.5 and ISO, as a choice for the user |
> | U28 | **A fixture is supplied by the user, or else the engine comes up with one together with the toolpath, 2026-12-07.** The user says what comes first, for example cost, speed or finish, and the search follows that |
> | U29 | **Force, wear and other cutting physics stay out for now and can be added later, 2026-12-07.** The brief's line stands. To keep it possible, scores are exchangeable parts of the search, and the cutting simulation keeps how much material the tool is in (`ARCHITECTURE.md`, "Engagement"). **Changed on 2026-12-10 (U39):** force, wall deflection and chatter are planned for Phase 2, as the secon …
> | U30 | **Every part gives its implicit field equation, and that is called the fingerprint of the part, 2026-12-07.** Asked for as work after what is running now. A part that is moved or turned keeps its fingerprint. Any change to the part itself changes it. |
> | U31 | **The four marks for the fingerprint, agreed on 2026-12-07.** 1. The same part, moved or turned, gives the same one. 2. A change of 0.001 mm or more gives another one, and so does a mirrored part. 3. The equation gives the engine's distances within 0.001 mm. 4. A part with faces that are not evaluated is marked as incomplete. Report: `reports/FINGERPRINT.md` |
> | U32 | **A part that is designed here gives its field as one formula, straight from the design and without a STEP file, 2026-12-07.** The viewer shows it. STEP files, where the formula has to be worked out from the faces, come after |
> | U33 | **The engine may work out the faces, edges and corners of a part that is designed here, 2026-12-07.** Chosen over a second GPU engine that works on the formula alone. The formula stays the design. The table is made from it, made again after every change, only read, and never healed: where it cannot be made, the engine says so and gives the marked bounds it gives today. So it is no B-rep mo …
> | U34 | **22 steps added to the plan, 2026-12-10** (#1 to #22 in [[ROADMAP\|ROADMAP.md]]). You gave the steps, their phases (1, 1.5, 2, 3 and 4), the approaches ruled out (X1 to X8 below) and the references ([[REFERENCES_1\|REFERENCES.md]]) in one message, as a pass over the documents only. I take the steps as planned: none is started, and each still has its pass marks confirmed with you first. Tw …
> | U35 | **Measured and planned are never mixed, and prior art is credited, 2026-12-10.** Every document keeps "Implemented & Measured" apart from "Planned / Roadmap (Modelled, not yet measured)". The README says where fieldgeom sits next to other systems, with the four points you gave, a comparison table and a paragraph of credit. Written with two limits of mine: under each point, what is built an …
> | U36 | **Steps #1 to #7 run in Phase 1, before the GATE 1 review, 2026-12-10.** Your words: "any items stated in phase 1 should run in phase 1 ie before the gate" (`OPEN_QUESTIONS.md`, B17). I had recommended the review first. GATE 1 now comes after P6 and after steps #1 to #7 ([[ROADMAP\|ROADMAP.md]]). As for every step of the plan, the pass marks of each are confirmed with you before it starts, …
> | U37 | **The licence is set aside, 2026-12-10.** Your words: "not sure disregard for now, but notify me if it comes up again" (`OPEN_QUESTIONS.md`, C9). No `LICENSE` file is added and U13 stands. The rest of step #7 does not wait for it. I raise it again when something makes it matter: when step #7 is otherwise done, when someone asks to reuse or contribute code, or when a dependency's licence co …
> | U38 | **The roadmap is the project's one plan, 2026-12-10.** I had written the 22 steps of U34 as a roadmap beside the plan: a section of their own in the README, a list of their own at the end of `TASKS.md`, a table of their own for their sources. Your words: "all this should be set as one continous section of phases and steps, the original tasks plus the new additions", "you are treating the r …
> | U39 | **STEP export and cutting force are planned, 2026-12-10.** I asked the two questions of C8 in plain words: should the brief be changed so that STEP export (step #22) is planned for Phase 4, and so that cutting force, wall deflection and chatter (the second half of step #17) are planned for Phase 2. Your words: "yes to both". So brief section 6 no longer lists STEP export or force physics a …
> | U40 | **The first part of step #20 moves to Phase 1, after #5, 2026-12-10.** You asked whether the code and the added steps hold the idea of geometry as code. My answer: the field graph and the shape file do, but nobody can write a shape in Python until #20, which stood at the end of Phase 3, after the format it would test is frozen. Your words: "ok lets move 20 up then". The first part (the bas …
>

Open in VS Code: [docs/DECISIONS.md:6](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:6)
<!-- context:end -->

## Connections
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - `references` [EXTRACTED]
- [[U11 the three thesis-check definitions are settled before gate G1]] - `references` [EXTRACTED]
- [[U12 naming of faces that an edit splits or merges is done in M7]] - `references` [EXTRACTED]
- [[U13 the project's own code has no licence yet]] - `references` [EXTRACTED]
- [[U14 the C1 pass criteria are explained and confirmed before C1 starts]] - `references` [EXTRACTED]
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - `references` [EXTRACTED]
- [[U16 the user's own STEP files are private and secret and stay on this computer only]] - `references` [EXTRACTED]
- [[U17 the view index calls a file without a solid no solid, not failed]] - `references` [EXTRACTED]
- [[U1 the CAD user model is API-first first; feature history comes later as a view over the same graph]] - `references` [EXTRACTED]
- [[U2 the names fieldgeom and fg are kept]] - `references` [EXTRACTED]
- [[U3 GoogleTest and nanobind are acceptable]] - `references` [EXTRACTED]
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - `references` [EXTRACTED]
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - `references` [EXTRACTED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `references` [EXTRACTED]
- [[U7 a minimal command-line tool in P1 to inspect a STEP file; Python bindings from P2]] - `references` [EXTRACTED]
- [[U8 named parameters only; expressions in M7; angles in radians]] - `references` [EXTRACTED]
- [[U9 the platform is a web application]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_9