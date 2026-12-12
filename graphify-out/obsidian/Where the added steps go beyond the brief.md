---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 292"
location: "L1670"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_292
---

# Where the added steps go beyond the brief

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan
> **Where the added steps go beyond the brief**
>
> The steps added on 2026-12-10 and on 2026-12-11 are part of the plan. This table lists the points where they say
> more than the brief or an earlier decision did, and how each point stands.
>
> | Point | The brief or an earlier decision | The added step | Standing |
> |---|---|---|---|
> | STEP export | Brief section 6: not planned at all. [[docsPRODUCT_ROADMAP\|PRODUCT_ROADMAP.md]], section 2. [[docsOPEN_QUESTIONS\|OPEN_QUESTIONS.md]], C2 | #22: selective analytic STEP export in Phase 4 | Confirmed by the owner on 2026-12-10 (U39). The brief's line is changed |
> | Cutting force, deflection, chatter | Brief section 6: force and wear physics not planned. U29: out for now, can be added later | #17: force per flute, thin-wall deflection and chatter in Phase 2 | Confirmed by the owner on 2026-12-10 (U39). The brief's line is changed. Wear stays out |
> | A phase between Gate 1 and Phase 2 | Brief section 5: Phase 2 follows Gate 1 | Phase 1.5, #8 to #12, and since 2026-12-11 #23 to #27 | New |
> | Edits on an imported part | Brief section 6: B-rep modelling operations are not planned. M7: parametric editing, in Phase 3 | #23 and #24: round features of an imported part are recognised, and edited as field operations with undo, in Phase 1.5 | Added by the owner on 2026-12-11 (U47). Consistent with the brief: the field is edited, the STEP file and its faces are not |
> | The viewer after Phase 1 | Brief section 5, P4: a viewer to see, probe and check a model. Q1: the CAD application, in Phase 4 | #25 to #27: the viewer reaches the controls the engine already has for one open model, a parameter change is evaluated in place, and earlier results are marked stale after an edit | Added by the owner on 2026-12-11 (U49). No new engine capability. Heavy batch work stays …
> | Steps #1 to #7 before Gate 1 | Brief section 9: Gate 1 follows P6 | #1 to #7 run in Phase 1 | Decided by the owner on 2026-12-10 (U36) |
> | First part of #20 before Gate 1 | Brief section 9: Gate 1 follows P6 | Shapes written in Python, after #5 | Decided by the owner on 2026-12-10 (U40) |
> | Gate G1 | Brief section 5: after C4 | After C4, #15, #16, #29 and #30, and before #13 and #14: the work stops there and the owner confirms the gate | The owner's order of 2026-12-11 (U57) |
> | Design with AI | Brief section 5: the CAD modelling layer is M7, in Phase 3. #20 and #21 stood in Phases 3 and 4 | #34 requirements as code, the first part of #21, #35 exact fillets, chamfers and shells, and the second part of #20, at the start of milestone 3 of Phase 2 | Added by the owner on 2026-12-11 (U58). Consistent: no B-rep kernel, and the features lower to fields |
> | The order of Phase 2 | Brief section 5: C1, C2, C3, C4, then the gate | Four milestones: #31, #32, #33 and C1; C2; C3, C4, #15, #16, #29 and #30; the gate, then #13 and #14. Nominal tools until then | The owner's order of 2026-12-11 (U57) |
> | The same bits on every operating system | N5: kernels use only correctly rounded operations, trigonometry is confined to building transforms. G67: two stored results keep Linux bits of their own | #29: a trigonometry of the engine's own, at the end of Phase 2 | Added by the owner on 2026-12-11 (U55). Fingerprints of parts with cones change once |
> | Stock state and the status of its answers | [[docsARCHITECTURE\|ARCHITECTURE.md]], sections 3.2, 7.4 and 8: the stock is the block minus the union of sweeps, exact inside and a lower bound outside | #31: a step of its own with pass marks, first in Phase 2. Built: in the air an answer is exact only with a witness | Added by the owner on 2026-12-11 (U56). Consistent, and stricter than the architec …
> | Frames across several bodies | #2: the local-frame guard for one part. Section 12.4: setups are named in the project model | #32: explicit transforms and precision rules from machine zero to the tool, before C1 | Added by the owner on 2026-12-11 (U56). Consistent |
> | Limits of GPU memory and time | P6, item 3: memory for large parts. C2: designed for 16 GB | #33: tiling or a stated fallback for large parts and heavy sweeps, in milestone 1 since the owner's order (U57) | Added by the owner on 2026-12-11 (U56). New for sweeps |
> | Integrals and engagement | #16 of 2026-12-10 | The same step, named again with its method | Named again by the owner on 2026-12-11 (U56). No second step |
> | Sizes on an imported part | Brief section 6: B-rep modelling operations are not planned. #24: resize, move and remove of a recognised feature | #30: the same edits shown as sizes with names, in the panel a design uses | Added by the owner on 2026-12-11 (U55). Consistent: the faces of the file stay as they are |
> | A licence | U13: no licence yet | #7: an explicit `LICENSE` | Set aside by the owner on 2026-12-10 (U37, C9), and dropped on 2026-12-11 (U45) |
> | Linux and CI | T2: MSVC and clang-cl on Windows | #3: a headless Linux preset and CI | New |
> | Tool geometry | Brief section 3: a tool is a revolved 2D profile | Built as a stack of round stages in `(r, z)` with interval numbers (C1, U57). #13 fills them from a measurement. #17 adds the raw 3D solid for tools that do not spin | Consistent |
> | B-rep kernel | Brief section 2: no B-rep modelling kernel | Unchanged. #22 rebuilds loops only at export. #24 edits the field and leaves the faces of the file as they are | Consistent. U33 draws the same line |
>

Open in VS Code: [docs/ROADMAP.md:1670](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:1670)
<!-- context:end -->

## Connections
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_292