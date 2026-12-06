---
type: community
members: 26
---

# B-spline Forms

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[engine.h|include/fieldgeom/api/engine.h]]: 17
- [[engine.cpp|src/api/engine.cpp]]: 3
- names from outside the repository: 2
- [[importer.h|include/fieldgeom/io/importer.h]]: 2
<!-- context:end -->

## Members
- [[Accounting]] - code - include/fieldgeom/io/importer.h
- [[CensusEntry]] - code - include/fieldgeom/io/importer.h
- [[Deferred_1]] - code - include/fieldgeom/io/importer.h
- [[Ignored_4]] - code - include/fieldgeom/io/importer.h
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[P1.9 census, accounting, diagnostics]] - concept - docs/TASKS.md
- [[Read]] - code - include/fieldgeom/io/importer.h
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[Treatment]] - code - include/fieldgeom/io/importer.h
- [[Unknown_3]] - code - include/fieldgeom/io/importer.h
- [[Unsupported_2]] - code - include/fieldgeom/io/importer.h
- [[count_3]] - code - include/fieldgeom/io/importer.h
- [[ignored_2]] - code - include/fieldgeom/io/importer.h
- [[ignored_3]] - code - include/fieldgeom/io/importer.h
- [[instances_2]] - code - include/fieldgeom/io/importer.h
- [[kind_13]] - code - include/fieldgeom/io/importer.h
- [[reported_1]] - code - include/fieldgeom/io/importer.h
- [[reported_2]] - code - include/fieldgeom/io/importer.h
- [[treatment_1]] - code - include/fieldgeom/io/importer.h
- [[type_2]] - code - include/fieldgeom/io/importer.h
- [[uint64_t_24]] - code
- [[used_1]] - code - include/fieldgeom/io/importer.h
- [[used_2]] - code - include/fieldgeom/io/importer.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/B-spline_Forms
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Community 23]]
- 3 edges to [[_COMMUNITY_Diagnostics Counts]]
- 2 edges to [[_COMMUNITY_Community 25]]
- 2 edges to [[_COMMUNITY_Community 43]]
- 2 edges to [[_COMMUNITY_Community 46]]
- 2 edges to [[_COMMUNITY_Community 56]]
- 2 edges to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_File Header]]
- 1 edge to [[_COMMUNITY_Community 19]]
- 1 edge to [[_COMMUNITY_Explainer Pages]]

## Top bridge nodes
- [[CensusEntry]] - degree 14, connects to 3 communities
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - degree 7, connects to 3 communities
- [[Accounting]] - degree 9, connects to 2 communities
- [[Treatment]] - degree 8, connects to 2 communities
- [[uint64_t_24]] - degree 4, connects to 2 communities