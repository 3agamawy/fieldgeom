---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 272"
location: "L514"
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
> the machine runs it, and integrals with bounds.
>
> **C1. Cusp test and the tool-sweep tests**
>
> - **Planned / Roadmap (Modelled, not yet measured):** the first cut. A ball-end tool leaves a cusp
>   between two passes, and the engine has to give its height. The expected height is
>   `R - sqrt(R^2 - (s/2)^2)`, which is 0.6251 um for `R` = 2 mm and `s` = 100 um (arithmetic, from
>   the brief). With it come the tests that are specific to sweeps. The proposed marks are a
>   half-width of 1 nm for the reference on the processor, 50 nm for the float32 path on the GPU, and
>   the same bits from MSVC and clang-cl ([[specsC1|specs/C1.md]]).
> - **Before it starts:** the marks are explained in plain language and confirmed with the owner.
>
> **C2. Guaranteed interval culling for tool sweeps**
>
> - **Planned / Roadmap (Modelled, not yet measured):** culling that changes no answer. With it and
>   without it, value, gradient, patch id and status are the same bit for bit on randomised scenes.
>   The workload is synthetic: at least 500,000 cutter locations, a raster finishing pattern of a
>   ball-end tool over a smooth analytic surface on a block of 100 mm, with time and memory reported.
>   It is designed for 16 GB of memory.
>
> **C3. Cut playback, 3-axis and 3+2**
>
> - **Planned / Roadmap (Modelled, not yet measured):** tools from a revolved profile (ball, flat,
>   bull), stock, toolpaths in the controller-neutral internal format, and a reader for G-code with
>   G0 to G3 in absolute coordinates. The sweep sits behind the sweep interface. On the page:
>   scrubbing along the timeline, the remaining stock against the uploaded part as a map of
>   deviation, flags for gouges and collisions, engagement, and a click on a point of the surface
>   that shows which move cut it. Small cases are validated against a brute-force reference.
> - **Implemented & Measured:** no cut is played back. What exists is a simulation that moves a tool,
>   as a set of balls, against part and fixture and returns the least clearance
>   ([[SIMULATE|reports/SIMULATE.md]]).
> - **Before it starts:** what the toolpath format keeps ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]],
>   B10).
>
> **#13. Calibrated tool twin with two envelopes**
>
> - **Goes with:** C3 and Q2.2.
> - **Planned / Roadmap (Modelled, not yet measured):** when a vendor's STEP of a tool and its holder
>   is imported, the fluted 3D geometry is spun about the spindle axis `Z` and projected to 2D masks
>   in `(r, z)`, one for what cuts and one for what does not. The raw helical flutes and clamp screws
>   are never subtracted from the stock of a spinning tool ([[docsDECISIONS|DECISIONS.md]], X2). The
>   gauge length `Z` and the cutting contour are then joined with, or replaced by, a presetter's
>   optical or laser scan of the real tool (for example a DXF silhouette from a ZOLLER »smile«, or an
>   ISO 13399 profile), with radial runout as an interval `[r_min(z), r_max(z)]`.
> - **Implemented & Measured:** in simulations a tool is a set of balls. A ball-nosed tip is exact,
>   and a holder is covered by balls up to 1.5 mm too large ([[docsDECISIONS|DECISIONS.md]], G36). The
>   brief already plans the tool as a revolved profile (C3). No tool file and no presetter data is
>   read.
> - **Open:** sample data from the owner, a vendor tool STEP and a presetter export. Both would be
>   private files and stay on this computer. A DXF reader is a new importer. What presetters export
>   has not been checked against a real file.
>
> **#14. G-code certifier before cycle start, with crash attribution**
>
> - **Goes with:** C3 and Q3.3.
> - **Planned / Roadmap (Modelled, not yet measured):** the calibrated tool assembly, widened by its
>
> *… 67 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:514](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:514)
<!-- context:end -->

## Connections
- [[13. Calibrated tool twin with two envelopes]] - `contains` [EXTRACTED]
- [[14. G-code certifier before cycle start, with crash attribution]] - `contains` [EXTRACTED]
- [[15. Cutter offsets for general cutters, by convex support functions]] - `contains` [EXTRACTED]
- [[16. CAD and CAM integrals with bounds]] - `contains` [EXTRACTED]
- [[17. Tools that do not spin, and force waves per flute]] - `contains` [EXTRACTED]
- [[C1. Cusp test and the tool-sweep tests]] - `contains` [EXTRACTED]
- [[C2. Guaranteed interval culling for tool sweeps]] - `contains` [EXTRACTED]
- [[C3. Cut playback, 3-axis and 3+2]] - `contains` [EXTRACTED]
- [[C4. Simple toolpath generators]] - `contains` [EXTRACTED]
- [[Gate G1. Thesis check]] - `contains` [EXTRACTED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_272