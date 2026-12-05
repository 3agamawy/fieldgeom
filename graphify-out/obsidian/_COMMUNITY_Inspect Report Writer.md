---
type: community
members: 29
---

# Inspect Report Writer

**Members:** 29 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[report.cpp|src/io/report.cpp]]: 25
- names from outside the repository: 2
- [[importer.cpp|src/io/importer.cpp]]: 1
- [[source.cpp|src/io/source.cpp]]: 1
<!-- context:end -->

## Members
- [[base_name()]] - code - src/io/source.cpp
- [[box()]] - code - src/io/report.cpp
- [[box_text()]] - code - src/io/report.cpp
- [[closed()]] - code - src/io/report.cpp
- [[curve_name()]] - code - src/io/report.cpp
- [[edges_by_kind()]] - code - src/io/report.cpp
- [[faces_by_kind()]] - code - src/io/report.cpp
- [[kinds()]] - code - src/io/report.cpp
- [[many()]] - code - src/io/report.cpp
- [[num()]] - code - src/io/report.cpp
- [[point()]] - code - src/io/report.cpp
- [[report.cpp]] - code - src/io/report.cpp
- [[report_json()]] - code - src/io/report.cpp
- [[report_text()]] - code - src/io/report.cpp
- [[small()]] - code - src/io/report.cpp
- [[source()]] - code - src/io/report.cpp
- [[string_5]] - code
- [[string_view_4]] - code
- [[surface_name()]] - code - src/io/report.cpp
- [[to_string()]] - code - src/io/importer.cpp
- [[totals_of()]] - code - src/io/report.cpp
- [[vec()]] - code - src/io/report.cpp
- [[write_assembly()]] - code - src/io/report.cpp
- [[write_census()]] - code - src/io/report.cpp
- [[write_diagnostics()]] - code - src/io/report.cpp
- [[write_file()]] - code - src/io/report.cpp
- [[write_parts()]] - code - src/io/report.cpp
- [[write_shell()]] - code - src/io/report.cpp
- [[write_summary()]] - code - src/io/report.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Inspect_Report_Writer
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_JSON Writer]]
- 7 edges to [[_COMMUNITY_Model Extent]]
- 6 edges to [[_COMMUNITY_View Page Builder]]
- 4 edges to [[_COMMUNITY_Vectors and Frames]]
- 4 edges to [[_COMMUNITY_Report Totals]]
- 4 edges to [[_COMMUNITY_Diagnostics Counts]]
- 4 edges to [[_COMMUNITY_Inspect Report Contract]]
- 3 edges to [[_COMMUNITY_Library Sources and Version]]
- 3 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Assembly Data Model]]
- 2 edges to [[_COMMUNITY_Model Check Results]]
- 2 edges to [[_COMMUNITY_B-rep Topology Types]]
- 2 edges to [[_COMMUNITY_Diagnostics Test Helpers]]
- 1 edge to [[_COMMUNITY_Entity Census Entries]]
- 1 edge to [[_COMMUNITY_fg Tool Build]]

## Top bridge nodes
- [[report.cpp]] - degree 31, connects to 5 communities
- [[report_text()]] - degree 19, connects to 5 communities
- [[write_summary()]] - degree 10, connects to 5 communities
- [[report_json()]] - degree 15, connects to 4 communities
- [[write_parts()]] - degree 11, connects to 3 communities