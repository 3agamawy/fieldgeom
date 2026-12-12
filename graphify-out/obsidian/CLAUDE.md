---
source_file: "CLAUDE.md"
type: "document"
community: "Community 73"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_73
---

# CLAUDE.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [CLAUDE.md](vscode://file/C:/Users/3agamawy/fieldgeom/CLAUDE.md) · 151 lines

Recent commits:

- 2026-12-11 · `936a3bb5d` · Documents: the report of the first milestone of Phase 2, the specs of the next two, and the owner's answers
- 2026-12-11 · `7df99710b` · Documents: the report of Phase 1.5, and the steps added to the plan on 2026-12-11
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `98917dd85` · docs: STEP export and cutting force planned, first part of the Python layer moved to Phase 1
- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references
- 2026-12-08 · `38314dd79` · docs: P4 as built, decisions and environment
- 2026-12-07 · `1540b687a` · tools: gentle.ps1 runs a command with few processors and a memory cap
- 2026-12-07 · `297306b25` · docs: step 4, the GPU speed check, measured
- 2026-12-04 · `a3f262147` · docs: the user's first two STEP files read at GATE S1; they are private
- and 4 earlier

### Full text

#### fieldgeom

GPU-native, field-based geometry engine and, ultimately, a CAD/CAM product built on it (C++20
library, GPU backend, Python bindings, CLI, benchmark harness, and a web app).

**The full brief is `docs/PROJECT_BRIEF.md` (version 2, STEP first). Read it before doing anything.**
It is the authority; this file only restates the parts that must never be forgotten. Earlier
versions are in `docs/archive/` and are kept for reference only. Current status and the next gate
are in `docs/TASKS.md`.

##### Where the project is going (brief sections 1, 5 and 6)

- End goal (Phase 4, built last): a CAD/CAM product for customers: design, toolpaths, simulation,
  drawings, inspection, and G-code for our own controllers. Nothing built in Phases 1 to 3 may have
  to be thrown away or redesigned for it.
- First deliverable (Phase 1, items P1 to P6): upload a STEP model in the browser UI, the engine
  converts it to its signed-distance representation on the GPU, and the user can see it, probe it
  and check that it is correct.
- Phase 2 (cuts, items C1 to C4) starts only after the user approves Phase 1. The user ordered
  Phase 2 on 2026-12-11, in four milestones with a stop and a report after each
  (`docs/DECISIONS.md`, U57): (1) #31, #32, #33 and C1; (2) C2; (3) #34, #21 first part, #35, #20 second part (the four steps for design with AI, U58), then C3,
  C4, #15, #16, #29, #30;
  (4) Gate G1, then #13 and #14. Tools are nominal until milestone 4. Milestone 1 is built
  (`docs/reports/PHASE_2_M1.md`) and its marks accepted (U59). Milestone 2, C2, is started, with
  marks 168 to 175 (`docs/specs/C2.md`).
- Out of scope until their phase: cutting, toolpaths and machining simulation (Phase 2), everything
  in Phase 4. Not planned at all: B-rep modeling operations, a B-rep kernel, wear physics, error
  compensation, controller firmware. STEP export and force physics were on that list until the
  user's word of 2026-12-10 (`docs/DECISIONS.md`, U39). They are planned now, each in its phase:
  selective STEP export as step #22 (Phase 4), and cutting force, wall deflection and chatter as
  the second half of step #17 (Phase 2).
- The plan in full, every phase and step in one sequence, is in `docs/ROADMAP.md`: the brief's
  steps (P, C, M, Q and the gates) and the 22 steps the user added on 2026-12-10, #1 to #22
  (`docs/DECISIONS.md`, U34), with #23 to #27 added to Phase 1.5 on 2026-12-11 (U47, U49), and #28
  (a code for each feature) added to Phase 3 the same day as a step for later (U53), and #29 (a
  trigonometry of the engine's own) and #30 (one panel for designs and imported parts) added to
  the end of Phase 2 (U55), and #31 (stock state), #32 (frames) and #33 (GPU limits) added to
  Phase 2 as engineering and safety steps (U56), and #34 (requirements as code) and #35 (fillet,
  chamfer and shell as exact features) added to the start of milestone 3 of Phase 2, with a
  first part of #21 and a second part of #20 moved up beside them (U58). The added
  steps are part of the one plan, never a track beside it:
  an addition goes into the list, table or section that already exists, at its place (U38). Built
  of them: #1 to #7, the first part of #20, and all of Phase 1.5, #8 to #12 and #23 to #27, on the
  user's order of 2026-12-11 (U51, `docs/reports/PHASE_1_5.md`), and the first milestone of
  Phase 2, #31 to #33 and C1 (U57, `docs/reports/PHASE_2_M1.md`). The others are planned only: no
  step starts without its pass criteria confirmed. The approaches ruled out with them are in
  `docs/DECISIONS.md`, X1 to X8.

##### Decisions already made (brief section 2)

- Source of truth: analytic composite fields. ADF/bricks are a cache.
- 3D-native. No 2D slicing.
- STEP reading is our own and read-only: parse STEP and convert it to fields. No B-rep modeling
  kernel (no B-rep Booleans, fillets or healing). Do not use OpenCascade or another B-rep kernel. If
  our own reader cannot reach the goal, stop and ask before using any external reader.
- One model for all uses: the field graph IS the design model. It must be parametric (named
  parameters), editable, serializable (deterministic, versioned format) and diffable.
- Product-ready from day one:
  - The engine and the app are separate. The engine exposes a stable, versioned API (C++, Python
    and a service interface). Every UI, including the Phase 1 viewer, is a client of it.
  - Long-running work runs as cancellable jobs with progress reporting. The engine never blocks the
    UI.
  - Edits are commands on the field graph (undo/redo, history).
  - Picking and selection use persistent identity (patch_id).
  - Importers and exporters are plugins behind interfaces.
  - The project model is designed now and implemented only as far as each phase needs: Project >
    Parts and assemblies > Stock > Setups (work coordinate system, fixture) > Tools > Operations >
    Toolpaths (controller-neutral internal format) > Post-processors (one per target controller).
- Every result carries an error bound. Interval arithmetic for bounds and culling, not sampled
  culling.
- Persistent identity from day one: each surface patch maps back to the face (and assembly
  instance) that created it, later also the feature or tool move. Identity survives edits.
- CPU reference implementation first, in float64. The GPU must match it within the stated bound.
- Local coordinate frame per brick for FP32 precision on the GPU.
- Sign convention: NEGATIVE inside (union = min). State it at the top of every API file. Several
  reference papers use positive inside.
- Units: millimetres internally. Convert STEP units on import. Deterministic, seeded, no hidden
  global state.
- Platform: a web application. The browser UI is a client of the engine's versioned service
  interface. In Phase 1 the service runs locally and uses the local GPU. Where the GPU runs for
  customers is not decided, so the engine must not depend on that choice.

##### Working agreements (brief section 8)

- Plan first. Ask the user about any fork that is expensive to undo.
- Tests before implementation. Every accuracy or speed claim comes from a test or benchmark that was
  actually run, with the numbers shown.
- Never state a number that was not measured. Say what could not be verified.
- Keep what is built apart from what is planned, in every document: **Implemented & Measured**, with
  the report and its date, against **Planned / Roadmap (Modelled, not yet measured)**. Credit prior
  art for each building block (`docs/REFERENCES.md`; `docs/DECISIONS.md`, U35).
- Keep `docs/DECISIONS.md` (engineering rationale), `docs/OPEN_QUESTIONS.md` and `docs/TASKS.md`
  current.
- Small commits, one concern each.
- Before asking the user to confirm something, explain it in plain language: what is being measured
  or decided, what counts as a pass, and what changes if the answer is yes or no.
- Confirm pass criteria with the user before each plan item starts.

##### Gates (brief section 9)

- GATE 0: after the documents in brief section 9 are revised. `docs/ARCHITECTURE.md` is not
  approved until the user says so, and P1 does not start before that. Passed on 2026-12-03: what
  the user's approval is taken to cover is in `docs/DECISIONS.md` (U15).
- After that approval, P1 to P6 run in order without waiting between items. Stop only when a pass
  criterion fails, when a decision is expensive to undo, and at GATE 1 (after P6). By the user's
  word of 2026-12-10, steps #1 to #7 of the plan (`docs/ROADMAP.md`) also run before GATE 1
  (`docs/DECISIONS.md`, U36), each with its pass criteria confirmed first. So does the first part
  of #20, shapes written in Python, right after #5 (U40). On 2026-12-11 the user ordered all of
  Phase 1.5 built, which was read as GATE 1 passed (U51). Phase 2 did not start before the user
  said so: the order came on 2026-12-11 (U57). It runs in four milestones. Stop and report at the
  end of each, and before Gate G1, #13 and #14.
- Each stop ends with a summary of at most 15 lines: what exists, what the reading changed, and the
  questions.

##### Other standing rules from the brief

- Legal or patent observations: one line in chat only. Never in the repo, commits or docs.
- Ask before copying third-party code or documents, or adopting a dependency whose license would
  constrain us. This ships as a product: prefer permissively licensed dependencies and flag any
  copyleft one before adding it.
- The ISO STEP standards are paywalled. Do not copy their text. Use public documentation, public
  EXPRESS schemas and sample files, and list anything that could not be obtained in
  `docs/OPEN_QUESTIONS.md`.
- Verify the license of sample STEP files before using them. `samples/` is never committed.
- The user's own STEP files (in `samples/step/`) are private and secret. They, and anything made
  from them (reports, view pages, pictures), stay on this computer only: never committed, pushed or
  sent to any service. Write nothing about the parts into the repo (no file names, sizes, shapes,
  counts or writing system). `docs/DECISIONS.md`, U16.
- Reference PDFs live in `docs/refs/` and are never committed. Never copy their text or figures into
  code or docs. Download from open sources only, never from shadow libraries.
- Keep the spatial structure, the swept-volume method and all GPU code behind interfaces.
- Do not install anything without asking. CUDA 12.6.2 is approved and unpacked in `D:\cuda-12.6.2`.
  Node.js 26.14.0 is approved and unpacked in `D:\node-v26.14.0` (not on PATH).

##### Build and test (Windows, MSVC)

```powershell
./tools/build.ps1                    # configure + build + run tests (loads the MSVC environment itself)
./tools/build.ps1 -Preset clang-cl   # second compiler; run both before committing
./tools/build.ps1 -Bench -Format     # also run the benchmark harness and the format check
./tools/build.ps1 -Quick             # while working: every test but the 73 slow ones (tests/slow_tests.txt)
```

The development computer cannot take a full load: heavy runs have made it restart. Run every build,
test and benchmark through `tools/gentle.ps1` (few processors, a memory cap), one at a time:

```powershell
pwsh tools/gentle.ps1 pwsh -NoProfile -File tools/build.ps1
```

Details, other platforms and the toolchain inventory: `docs/ENVIRONMENT.md`.
<!-- context:end -->

## Connections
- [[Decisions already made (brief section 2)]] - `references` [EXTRACTED]
- [[Download rules open sources only, no paywall bypass, no shadow libraries]] - `references` [EXTRACTED]
- [[GATE 0 stop after the section 9 documents; ARCHITECTURE is not approved until the user says so]] - `references` [EXTRACTED]
- [[Legal and patent concerns do not steer design and stay out of the repo]] - `references` [EXTRACTED]
- [[No B-rep modeling kernel and no OpenCascade; ask before using any external reader]] - `references` [EXTRACTED]
- [[Sign convention negative inside (union = min)]] - `references` [EXTRACTED]
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - `references` [EXTRACTED]
- [[U16 the user's own STEP files are private and secret and stay on this computer only]] - `references` [EXTRACTED]
- [[Working agreements (brief section 8)]] - `references` [EXTRACTED]
- [[archivePROJECT_BRIEF_v1]] - `references` [INFERRED]
- [[archivePROJECT_BRIEF_v2_step_first_draft]] - `references` [INFERRED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]
- [[docsPROJECT_BRIEF]] - `references` [EXTRACTED]
- [[docsTASKS]] - `references` [EXTRACTED]
- [[toolsbuild.ps1]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_73