---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 117"
location: "L177"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_117
---

# Added to step 2 on 2026-12-05: part 2a (slimmed P2 with slices), 2b (fields without STEP), 2c (the feature layer)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **9. Added to step 2 on 2026-12-05 (`docs/DECISIONS.md`, U19)**
>
> **Status of this section: agreed on 2026-12-05 (U19). Its pass criteria, in section 10, were
> confirmed the same day (U21).**
>
> Step 2 is built in three parts, with a cost line after each:
>
> - **2a.** Sections 1 to 8, slimmed as `docs/COST_PLAN.md` says, with the slice layers of the view.
> - **2b. Fields without STEP.** A shape file that `fg probe` and `fg view` accept. It is the graph's
>   own canonical JSON (`ARCHITECTURE.md`, "Serialization"), not a second format. A part without STEP
>   shows as slices only: a shaded 3D picture needs meshing (P4).
> - **2c. The feature layer.** Records over the graph that say what a piece of geometry is. It is
>   field-native: a feature points at nodes, or for an imported part at (node, face). No B-rep.
>
> What 2c holds:
>
> - **A catalogue** of standard kinds: holes of all kinds, pockets, slots, steps, bosses, ribs,
>   webs, domes, chamfers, fillets and blends, linear and circular patterns, mirror, shells, drafts,
>   turned shoulders and grooves, threads, engraving and embossing, dogbone corner reliefs.
> - **Declaring, not designing.** A feature is declared on nodes or faces that exist. Commands that
>   build a feature, recognising features on imported parts, and the new node kinds that fillets,
>   shells, drafts, patterns and threads need are later steps (`COST_PLAN.md`).
> - **Datums:** planes, axes, points and coordinate systems as named graph objects.
> - **Face names** stored as data (feature, role such as "wall" or "floor", origin, number). A name
>   that cannot be found never falls back to the nearest face.
> - **A status for every feature after every edit:** ok, changed, broken, not checked, waiting (its
>   maker is suppressed) or missing (its maker is deleted). A status other than ok says what failed,
>   on which entity and what to do.
> - **Relationships** (owns, depends on, adjacent to, pattern of), intent notes, and the regions of a
>   model that no feature covers.
> - **Features overlap, never just touch:** a through hole passes beyond both faces, a boss sinks
>   into its base. How often exactly touching faces still give bound-only results (U6) is measured.
> - Tolerances and material are later. They will attach to datums and face names.
>

Open in VS Code: [docs/specs/P2.md:177](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:177)
<!-- context:end -->

## Connections
- [[Changed on 2026-12-05 GATE S1 is open; step 2 is built in parts 2a, 2b and 2c with a cost line after each, and 2d (B-spline edge curves) follows behind its own gate]] - `references` [EXTRACTED]
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - `references` [EXTRACTED]
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - `references` [EXTRACTED]
- [[U19 step 2 also gets fields without STEP and a feature layer]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_117