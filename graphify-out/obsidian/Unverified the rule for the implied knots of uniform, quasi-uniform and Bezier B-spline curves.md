---
source_file: "docs/OPEN_QUESTIONS.md"
type: "concept"
community: "Community 144"
location: "L200"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_144
---

# Unverified: the rule for the implied knots of uniform, quasi-uniform and Bezier B-spline curves

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsOPEN_QUESTIONS|docs/OPEN_QUESTIONS.md]] › Open questions
> **B. Needed before a later item can start**
>
> **B1. CUDA Toolkit, before P3. Answered: yes, 2026-12-06** (`DECISIONS.md`, U24). It is unpacked
> to `D:\cuda-12.6.2` (`ENVIRONMENT.md`). The question as it was asked:
>
> - What: CUDA 12.6 Update 1 or 2, which fits the installed driver, installed to D: or E:. A
>   multi-gigabyte download from NVIDIA. Details in `ENVIRONMENT.md`.
> - Yes: I install it when P2 is done and go straight on to P3.
> - No answer: I stop after P2 and ask again.
>
> **B2. Node.js with npm, before P4.** Needed to build and test the browser UI. Not needed to run the
> engine. Its licence has not been checked yet and will be before I ask you to approve the install.
>
> - Yes: installed when P3 is done. No answer: I stop after P3 and ask.
>
> **B3. Python packages for P2.** nanobind, NumPy and pytest go into the project's own `.venv`, as
> `ENVIRONMENT.md` has said since the first gate. Nothing system-wide. I will do this at the start of
> the bindings work unless you object.
>
> **B4. Pass criteria for P3 to P6.** The brief says both "confirm pass criteria with me before each
> item starts" and "do P1 to P6 in order without waiting for me between items".
>
> - Proposal: before each item I write its spec with criteria in plain language and commit it. I go
>   on without waiting if the criteria stay within the outline in `specs/TEST_PLAN.md`. I stop if
>   they have to depart from it. You can change any criterion at any time.
> - If you prefer to confirm each one: say so, and I stop before every item with its spec.
>
> **B5 to B9: what the CAD and CAM layers (Phase 4) will need from the engine.** Raised 2026-12-06,
> when you asked what the engine must consider now. Not needed for step 3. None blocks Phase 1.
> Each is due at the item named, so that nothing built before it has to be redone.
>
> **B5. A true distance next to openings: the Exact mode. Due before C1 (Phase 2).** A part written
> as block minus cutters gives only a lower bound next to an opening, and says so (bound-only; the
> witness interactive, page 14). Viewing and inside or outside are unaffected. A tool offset, a
> clearance or a gouge check needs the true distance there. ARCHITECTURE 6.2 plans it as
> `Certify::Exact`, a search for the true nearest point when the witness check fails.
>
> **B6. Updating after an edit. Due when the brick cache is designed (P3).** Nothing yet says what
> is recomputed when one feature changes. For interactive design only the region the edit touches
> should be, so the cache needs to know which bricks a node can affect. Cheap to design into the
> cache, costly to add after it.
>
> **B7. Faces that touch or coincide. Due before the CAD layer (M7), cheap at any time.** Parts
> stacked face to face, as designers do, leave two surfaces in one place, and the engine refuses to
> certify such a tie (the RC chassis showed it on 2026-12-06; sinking the parts 1 mm into each other
> cleared it). The CAD layer needs a rule, such as joining coplanar faces when a union is built.
>
> **B8. Names for edges and corners, not only faces. Due before curve tracing (M5) and drawings
> (Q4).** Dimensions, chamfers, fillets and inspected features point at edges. Identity today is per
> face. An edge can be named as the pair of faces that meet there, which should be written into the
> identity scheme before anything refers to edges.
>
> **B9. Attributes on faces and features. Due before the CAD application (Q1) and inspection (Q5).**
> Tolerances, surface finish, material and thread data. The shape file holds names only. Its format
> is versioned, so they can be added later with a migration; leaving room for them earlier makes
> that migration trivial.
>
> **B10. What the toolpath format keeps. Due before C3, which defines it. You asked on 2026-12-06 to
> be reminded then.** G-code is to be one output of the toolpath and not its form, so the format has
> to keep what G-code loses. The plan already keeps arcs as arcs and the tool axis as a direction
>
> *… 67 more lines in the source.*

Open in VS Code: [docs/OPEN_QUESTIONS.md:200](vscode://file/C:/Users/3agamawy/fieldgeom/docs/OPEN_QUESTIONS.md:200)
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [INFERRED]
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - `references` [EXTRACTED]
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_144