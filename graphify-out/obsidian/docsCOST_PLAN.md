---
source_file: "docs/COST_PLAN.md"
type: "document"
community: "Community 280"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_280
---

# docs/COST_PLAN.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/COST_PLAN.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/COST_PLAN.md) · 118 lines

Recent commits:

- 2026-12-08 · `4fe5492f3` · Report on freeform faces, and what is left without a side
- 2026-12-08 · `3c814be7e` · Report on the last 1% of the distances, and freeform design noted for M7
- 2026-12-05 · `3d4ec6f41` · docs: step 2 starts, with fields without STEP and the feature layer
- 2026-12-04 · `f0e0731b7` · fg view: a file without a solid is called "no solid", not "failed"
- 2026-12-03 · `c5e9514e5` · docs: cost plan with early edge view and hard gate after step 1

### Full text

#### Cost plan

**Status:** instruction from the user (pasted in chat on 2026-12-03, changed in chat the same day:
the view starts in step 1, the slices move into step 2, and there is a hard gate after step 1).
Where it conflicts with the order and scope in `PROJECT_BRIEF.md` sections 5 and 9, this file wins
until the user says otherwise.

##### Why

Phase 1 as planned (P1 to P6) is estimated at 28 to 52 hours, about $730 to $1,350 at the measured
$26 an hour on Fable 5.2. That is too much to commit to in one go. The aim now is to see real results
early, check what each module looks like, and decide whether to go on before spending more.
The hours and costs below are estimates, not measurements.

##### New order

| Step | Deliverable | Est. hours | Est. cost |
|---|---|---|---|
| 1. Finish P1, with the edge view | `fg inspect` on the public NIST and STEPcode samples and on any file in `samples/step/`: entities, units, topology, tolerance, unsupported list. `fg view model.step` writes the first version of the view: a 3D edge outline beside the inspect report (see "The view") | 2-4 | $52-104 |
| **GATE S1 (hard)** | The user checks the views and `samples/step/`. Step 2 does not start until the user says so (see below) | | |
| 2. P2, slimmed, with slices | `fg probe`: distance, sign, face and instance id, error bound and status at any point. As each part lands, the view gains slices coloured by distance and by face id, then the error-bound heat map | 7-12 | $182-312 |
| 3. Finish the view | Legend, layout and speed on the largest file, and whatever step 2 left unfinished in the view | 0.5-1 | $13-26 |
| 4. GPU speed check | GPU against CPU at equal error bound on the imported part's field. Ask before installing CUDA | 5-9 | $130-234 |

Total: 14.5 to 26 hours, about $377 to $676 (before the view moved forward: $338 to $598).

**Changed on 2026-12-05** (`DECISIONS.md`, U18 to U20). GATE S1 is open. Step 2 grows and is built
in three parts with a cost line after each, and a new step follows it:

| Step | Deliverable | Est. hours | Est. cost |
|---|---|---|---|
| 2a | Step 2 as above | 7-12 | $182-312 |
| 2b | Fields without STEP (`specs/P2.md`, section 9) | 0.5-1 | $13-26 |
| 2c | Feature layer with datums, face names and status (same section) | 3.5-6.5 | $91-169 |
| 2d | B-spline edge curves, behind its own gate; then raise A5 again | 2-4 | $52-104 |

Steps 2a to 2c: 11 to 19.5 hours, about $286 to $507 at $26 an hour (given in chat as $275 to $490,
at $25). Steps 2a to 4, with 2d: 18.5 to 33.5 hours, about $481 to $871. All of these are
estimates. The hourly rate was measured on Fable 5.2 only, and step 1 came in below its estimate.

Later, as their own steps and after step 4 unless you say otherwise: commands that design features
from primitives (3-6 h), recognising features on imported parts (8-15 h, plus 3-6 h for features
that interact), fillets, shells, patterns, drafts and threads (M7, 10-20 h). Freeform shapes
designed here, by you or by the AI, belong to M7 too (your question of 2026-12-08). Not estimated yet.

**The view (`fg view`):**
- One self-contained HTML file per model, written under `out/view/`, which git ignores because the
  file holds the geometry of the sample files. It works offline: plain WebGL and JavaScript inside
  the file, no web service, no Node, no React, nothing loaded from the internet.
- Step 1: a 3D outline of every edge that can be rotated, zoomed and panned, coloured by face or by
  assembly instance. Clicking an edge shows its edge id, face ids, instance and STEP entity number.
  Beside it, the `fg inspect` report: units and the conversion applied, bounding box in mm, entity
  census, unsupported list, warnings, measured tolerance.
- Edges are drawn from the reader's curves, B-spline edges included, at a stated chord tolerance.
  An edge that cannot be drawn is listed in the page, never left out silently.
- `fg view` reads the model through the engine facade like any other client. The page is laid out
  so that step 2 adds slice layers to it rather than replacing it.
- It is not the P4 viewer. Expect part of it to be redone when P4 is built.

**Kept cheap to check independently later:** step 1 adds the model's bounding box (per solid and in
total, in mm) to `fg inspect --json`. Step 2 adds `fg probe --points <file> --json`, which takes a
list of points and writes the results in a fixed machine-readable form, besides the one-point form.
An independent check against Open CASCADE (OCCT), used only in tests and never in the product, was
discussed on 2026-12-03 and deferred. Estimate if added: $90-155, mostly in step 2. It would change
the brief's rule against OpenCascade, so it needs the user's yes. Raise it again at GATE S1.

**Slimmed P2:** keep pass criteria 1 to 18 and 22 of `specs/P2.md`. Skip the Python bindings (19).
Run determinism across runs and thread counts always. Run clang-cl, and determinism across the two
compilers (20, 21), only at checkpoints. Use the quick test tier while developing and the full tier
once at the end of the step.

**Step 4:** use the largest real files, because a small part can make a GPU look slow (Schnos 2021
measured 0.66x of the CPU on one small part). Compare at equal error bound only. Report the bound the
GPU achieves.

**Deferred until the user says go:** the full web viewer (P4), freeform faces (P5), real-file
hardening (P6), Python bindings.

##### GATE S1: hard stop after step 1

After step 1, stop and wait for the user. Do not start step 2 in any form: no spec changes, tests,
code or prototypes for it. Step 2 starts only when the user, having checked, says explicitly to
start step 2. A general "continue", or a reply about something else, does not open the gate. The
rule in `PROJECT_BRIEF.md` section 9 that P1 to P6 run without waiting does not apply here.

Besides the usual stop report, the gate report lists:
1. Every file in `samples/step/` and every public sample, with the path of its view and whether it
   loaded, partly loaded (and what was left out), holds no solid, or failed.
2. How to open the views. Claude can open them in the browser pane when asked.

What the user checks:
- In each view: is the shape right, is the size right in mm, are the assembly parts in the right
  places, are faces missing or extra?
- In `samples/step/`: are the right files there, and did each one load? The folder was empty on
  2026-12-03, so until the user adds files only the public samples can be checked.

##### Stops

Stop after each step with a report of at most 12 lines. Step 1 ends at GATE S1.

1. What exists and how to look at it.
2. Measured cost so far, summed from this session's token usage as before, and against the estimate.
3. What this step tells us, and what it cannot tell us.
4. The next step's estimate. Say so if it has grown.

What to watch for:
- Step 1: the census of entity types. If most real files use freeform faces or edges, say that P5
  cannot wait. Also the edges the view could not draw.
- Step 2: the share of certified, bound-only and unknown results on real files, and the size of the
  bounds.
- Step 4: speed on the large files, at equal bound.

##### Cost habits

- Specs and reports at most one page. Do not revise `ARCHITECTURE.md` unless a decision changes.
- Keep test and build output short.
- Tell the user before any step that you expect to cost more than its estimate.
- The user may switch the model or effort level in the session. Do not assume either.
<!-- context:end -->

## Connections
- [[A stop report of at most 12 lines after each step]] - `references` [EXTRACTED]
- [[Cost habits short specs and reports, short build output, warn before an overrun]] - `references` [EXTRACTED]
- [[Deferred until the user says go P4, P5, P6 and the Python bindings]] - `references` [EXTRACTED]
- [[Estimated total of the four steps 14.5 to 26 hours, about $377 to $676 (estimates, not measurements)]] - `references` [EXTRACTED]
- [[GATE S1 (hard) step 2 starts only when the user explicitly says so]] - `references` [EXTRACTED]
- [[Phase 1 build plan in the current order (steps 1 to 4, Gate S1)]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - `references` [EXTRACTED]
- [[Step 2 P2 slimmed, with slices (fg probe)]] - `references` [EXTRACTED]
- [[Step 3 finish the view]] - `references` [EXTRACTED]
- [[Step 4 GPU speed check at equal error bound]] - `references` [EXTRACTED]
- [[The cost plan decides the order of work where it conflicts with the brief]] - `references` [EXTRACTED]
- [[docsTASKS]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_280