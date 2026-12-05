---
type: community
members: 11
---

# No Silent Skips

**Members:** 11 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[importer.h|include/fieldgeom/io/importer.h]]: 5
- [[fgview_page.html|apps/fg/view_page.html]]: 1
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
<!-- context:end -->

## Members
- [[Accounting]] - code - include/fieldgeom/io/importer.h
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[P1.9 census, accounting, diagnostics]] - concept - docs/TASKS.md
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[ignored_3]] - code - include/fieldgeom/io/importer.h
- [[instances_3]] - code - include/fieldgeom/io/importer.h
- [[reported_2]] - code - include/fieldgeom/io/importer.h
- [[used_2]] - code - include/fieldgeom/io/importer.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/No_Silent_Skips
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_Entity Census Entries]]
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_View Page and Decisions]]
- 2 edges to [[_COMMUNITY_P1 Work Items]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Open Questions and Later Items]]
- 1 edge to [[_COMMUNITY_Modules and Layering]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Importer Interface]]

## Top bridge nodes
- [[Accounting]] - degree 9, connects to 3 communities
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - degree 7, connects to 3 communities
- [[P1.9 census, accounting, diagnostics]] - degree 4, connects to 3 communities
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - degree 4, connects to 2 communities
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - degree 4, connects to 2 communities