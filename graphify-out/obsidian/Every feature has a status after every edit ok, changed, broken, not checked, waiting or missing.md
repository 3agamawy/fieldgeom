---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 213"
location: "L201"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_213
---

# Every feature has a status after every edit: ok, changed, broken, not checked, waiting or missing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 9. Added to step 2 on 2026-12-05 (`docs/DECISIONS.md`, U19)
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

Open in VS Code: [docs/specs/P2.md:201](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:201)
<!-- context:end -->

## Connections
- [[L3 the state of a feature is never stored; it is worked out from the field after every edit, with what failed, where, and what to do]] - `references` [EXTRACTED]
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_213