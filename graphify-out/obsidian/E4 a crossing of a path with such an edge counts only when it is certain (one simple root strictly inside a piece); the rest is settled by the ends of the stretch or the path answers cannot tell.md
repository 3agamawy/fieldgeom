---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 352"
location: "L206"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_352
---

# E4: a crossing of a path with such an edge counts only when it is certain (one simple root strictly inside a piece); the rest is settled by the ends of the stretch or the path answers "cannot tell"

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | L1 | **Features, face names and datums are records beside the graph** (`fg::graph`, `graph/feature.h`) **and are stored in the shape file** (members `datums` and `features`). The file version stays 1: a file without them reads as before | One model and one file. The records add no evaluation code, so no result of the field can change because of them | Medium: files will hold them |
> | L2 | **The kinds of feature are a fixed catalogue of 27**, and each says how its named faces must show on the finished part: somewhere, all the way round its axis, or nowhere (an opening). A kind that is not in the catalogue is refused. `base` and `other` are for what is no standard feature | A state can only be worked out against a stated rule. A new kind is one more line | Cheap |
> | L3 | **The state of a feature is never stored. It is worked out from the field after every edit**: ok, changed, broken, not checked, waiting or missing, with what failed, where, and what to do. The worst finding gives the state | A stored state can be stale. `RFC 0024` of SolidCraft was the model for "what, where, remedy" (idea only) | Cheap |
> | L4 | **A face is looked at by sampling the field** (`feature/check.h`): 20,000 seeded points per primitive (4,000 per imported solid) are put on the surface of its leaf, and the whole shape is evaluated there. A point shows when the field is zero within 1e-9 mm and the answer names that face. A round face is cut into 72 sectors of 5 degrees | There is no B-rep to look a face up in, and this uses …
> | L5 | **"Not checked" is a state of its own and is never reported as ok**: a ring asked of an imported or a flat face, a face that lies exactly in another face, a required face that has no name, a pattern that does not say what it repeats | Never fail silently: what was not looked at is said | Cheap |
> | L6 | **A reference is resolved by its name only**: found by name, waiting (its maker is suppressed), missing (its maker was deleted) or not found. There is no code that picks the nearest face | P2 criterion 27. A reference that moves to another face without a word is the worst failure of history-based CAD | Costly to weaken: models would start to depend on guesses |
> | L7 | **A face name is (feature, role, number) and holds where the face comes from now (node, face).** Rebuilding a feature from other nodes keeps its names and moves their origins, in one command | Whatever refers to "the wall of H1" still finds it after the hole became a counterbored one | Medium |
> | L8 | **Edits are eleven typed commands, applied all or none** (`graph/history.h`). The shape that results must pass the graph's own rules and the records' rules, or nothing is changed. Their JSON form comes with the service (P4), under the names already given | `ARCHITECTURE.md`, section 12.3. Nothing can leave a shape half edited | Cheap |
> | L9 | **Undo and redo move along a list of whole shapes. An edit after an undo drops what was undone** | A shape is a value, so there is no inverse operation to get wrong. The architecture's branches are not needed before there is a UI that shows them | Cheap |
> | L10 | **A node whose removal would leave a Boolean with too few inputs cannot be removed alone.** A feature whose maker or face node is gone is not an error in a file: it is the state "missing" | The graph's rules are not relaxed for the feature layer. A file must be able to hold a model that waits for a repair | Cheap |
> | L11 | **Every face of the shape is either in a feature (named by it, or under one of its makers) or listed as unrecognised.** An import starts with every face unrecognised. Recognising features in an import is not built | P2 criterion 28: nothing is left unaccounted for, and nothing is claimed that was not declared | Cheap |
> | L12 | **A datum holds fixed numbers or parameters**: point, axis, plane or frame, in world millimetres | Enough to carry reference geometry through a file. A datum taken from a face (the axis of a hole) needs derived geometry and comes with M7 | Cheap |
> | L13 | **`fg features` lists features, states, datums, unrecognised surfaces and reference counts. `--set name=value` on `features` and `probe` changes a parameter by a command before the field is built, and never writes the file.** Exit code 2 when a feature is changed, broken or missing | The edit path can be tried by hand without a UI | Cheap |
> | L14 | **The outside check uses thirteen reference parts of SolidCraft under the MIT licence**, with the notice in `tests/data/oracle/NOTICE.md`. Each is built here from our own primitives; where a tool cuts through, it reaches 1 mm beyond. 100,000 points in the quick run, 1,000,000 with `FG_TEST_TIER=full` | U21 (criterion 29), and your yes to reusing these cases with their notice. A volume that …
> | L15 | **A new module, `feature`** (`fg::feature`), above `eval` and beside `query` in the layering | Working out a state needs the compiled field. The records themselves stay in `graph`, which knows nothing about evaluation | Cheap |

Open in VS Code: [docs/DECISIONS.md:207](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:207)
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `references` [EXTRACTED]
- [[P2 criterion 31, in-trim a surface point is on the right side of such an edge; cannot tell is allowed, a confident wrong answer fails]] - `references` [EXTRACTED]
- [[trim.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_352