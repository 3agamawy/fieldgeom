---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "Diagnostic Severity"
location: "L34"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Diagnostic_Severity
---

# Never fail silently: unsupported or malformed STEP entities are reported in the API and UI

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - Imported geometry: a B-rep face-set leaf kind with its own face BVH, exact closest point on trimmed analytic faces (plane, cylinder, cone, sphere, torus), and a robust sign strategy that you propose and validate (edge and vertex pseudo-normals, winding numbers, or both). It must support the same leaf interface as primitives (value, range, gradient, closest point, face id) so culling and the witn …

Open in VS Code: [docs/PROJECT_BRIEF.md:34](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:34)

Groups it belongs to:

- Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible: with [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]], [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]], [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]]
<!-- context:end -->

## Connections
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [EXTRACTED]
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - `references` [INFERRED]
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - `references` [INFERRED]
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - `references` [INFERRED]
- [[P1 STEP reader (own, read-only)]] - `references` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `references` [EXTRACTED]
- [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Diagnostic_Severity