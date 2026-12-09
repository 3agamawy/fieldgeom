---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Community 200"
location: "L195"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_200
---

# Declaring, not designing: a feature is declared on nodes or faces that exist; building and recognising features are later steps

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

Open in VS Code: [docs/specs/P2.md:195](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:195)
<!-- context:end -->

## Connections
- [[Later, as their own steps commands that design features, recognising features on imported parts, fillets, shells, patterns, drafts and threads]] - `references` [INFERRED]
- [[Part 2c, the feature layer records over the graph that say what a piece of geometry is; field-native, no B-rep]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_200