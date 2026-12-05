---
type: community
members: 33
---

# Core Headers and Tests

**Members:** 33 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 11
- [[view.cpp|apps/fg/view.cpp]]: 1
- [[view.h|apps/fg/view.h]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
- [[engine.h|include/fieldgeom/api/engine.h]]: 1
- [[check.h|include/fieldgeom/brep/check.h]]: 1
- [[model.h|include/fieldgeom/brep/model.h]]: 1
- [[tessellate.h|include/fieldgeom/brep/tessellate.h]]: 1
- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 1
- [[job.h|include/fieldgeom/core/job.h]]: 1
- [[json.h|include/fieldgeom/core/json.h]]: 1
- [[vec.h|include/fieldgeom/core/vec.h]]: 1
- [[importer.h|include/fieldgeom/io/importer.h]]: 1
- [[report.h|include/fieldgeom/io/report.h]]: 1
- [[source.h|include/fieldgeom/io/source.h]]: 1
- [[part21.h|include/fieldgeom/step/part21.h]]: 1
- [[vec.cpp|src/core/vec.cpp]]: 1
- [[reader_impl.h|src/step/reader_impl.h]]: 1
- [[schema.h|src/step/schema.h]]: 1
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 1
- [[part21_test.cpp|tests/part21_test.cpp]]: 1
- [[real_files_test.cpp|tests/real_files_test.cpp]]: 1
- [[spline_test.cpp|tests/spline_test.cpp]]: 1
<!-- context:end -->

## Members
- [[P1 criterion 12 every real file under samples loads]] - concept - docs/specs/P1.md
- [[The tests are told where samples and the test data live]] - concept - tests/CMakeLists.txt
- [[algorithm]] - concept
- [[check.h]] - code - include/fieldgeom/brep/check.h
- [[cmath]] - concept
- [[cstddef]] - concept
- [[cstdint]] - concept
- [[diagnostic.h]] - code - include/fieldgeom/core/diagnostic.h
- [[engine.h]] - code - include/fieldgeom/api/engine.h
- [[importer.h]] - code - include/fieldgeom/io/importer.h
- [[job.h]] - code - include/fieldgeom/core/job.h
- [[json.h]] - code - include/fieldgeom/core/json.h
- [[model.h]] - code - include/fieldgeom/brep/model.h
- [[part21.h]] - code - include/fieldgeom/step/part21.h
- [[part21_test.cpp]] - code - tests/part21_test.cpp
- [[reader_impl.h]] - code - src/step/reader_impl.h
- [[real_files_test.cpp]] - code - tests/real_files_test.cpp
- [[report.h]] - code - include/fieldgeom/io/report.h
- [[schema.h]] - code - src/step/schema.h
- [[source.h]] - code - include/fieldgeom/io/source.h
- [[span_3]] - concept
- [[spline_test.cpp]] - code - tests/spline_test.cpp
- [[string_29]] - concept
- [[string_view_18]] - concept
- [[tessellate.h]] - code - include/fieldgeom/brep/tessellate.h
- [[unordered_map_3]] - concept
- [[unordered_set_1]] - concept
- [[utility]] - concept
- [[vec.cpp]] - code - src/core/vec.cpp
- [[vec.h]] - code - include/fieldgeom/core/vec.h
- [[vector_27]] - concept
- [[view.cpp]] - code - apps/fg/view.cpp
- [[view.h]] - code - apps/fg/view.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Core_Headers_and_Tests
SORT file.name ASC
```

## Connections to other communities
- 62 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 15 edges to [[_COMMUNITY_fg Tool Build]]
- 12 edges to [[_COMMUNITY_Vectors and Frames]]
- 10 edges to [[_COMMUNITY_Diagnostics Test Helpers]]
- 9 edges to [[_COMMUNITY_Modules and Layering]]
- 8 edges to [[_COMMUNITY_Edge Tessellation]]
- 8 edges to [[_COMMUNITY_Reader Test Helpers]]
- 8 edges to [[_COMMUNITY_Topology Checks]]
- 7 edges to [[_COMMUNITY_B-rep Topology Types]]
- 7 edges to [[_COMMUNITY_B-rep Model Geometry]]
- 7 edges to [[_COMMUNITY_Library Sources and Version]]
- 6 edges to [[_COMMUNITY_View Page Builder]]
- 6 edges to [[_COMMUNITY_Reader Main Pass]]
- 5 edges to [[_COMMUNITY_Assembly Data Model]]
- 5 edges to [[_COMMUNITY_Exchange-File Records]]
- 5 edges to [[_COMMUNITY_Exchange-File Parser]]
- 5 edges to [[_COMMUNITY_Topology Reader]]
- 5 edges to [[_COMMUNITY_Benchmark Harness API]]
- 4 edges to [[_COMMUNITY_Engine Import Jobs]]
- 4 edges to [[_COMMUNITY_Engine Facade]]
- 4 edges to [[_COMMUNITY_B-spline Forms]]
- 4 edges to [[_COMMUNITY_Assembly Reader]]
- 4 edges to [[_COMMUNITY_Spline and Edge Tests]]
- 3 edges to [[_COMMUNITY_JSON Writer]]
- 3 edges to [[_COMMUNITY_Model Check Results]]
- 3 edges to [[_COMMUNITY_Importer Interface]]
- 3 edges to [[_COMMUNITY_Diagnostic Severity]]
- 3 edges to [[_COMMUNITY_Surface and Curve Kinds]]
- 3 edges to [[_COMMUNITY_Inspect Report Writer]]
- 3 edges to [[_COMMUNITY_Harness JSON Output]]
- 3 edges to [[_COMMUNITY_Geometry Reader]]
- 2 edges to [[_COMMUNITY_Entity Schema Table]]
- 2 edges to [[_COMMUNITY_Part Record]]
- 2 edges to [[_COMMUNITY_Bounding Box Reach]]
- 2 edges to [[_COMMUNITY_Byte Sources]]
- 2 edges to [[_COMMUNITY_Entity Census Entries]]
- 2 edges to [[_COMMUNITY_Job Progress]]
- 2 edges to [[_COMMUNITY_Job Context]]
- 2 edges to [[_COMMUNITY_Real Files Tests]]
- 2 edges to [[_COMMUNITY_Format Sources and Process]]
- 2 edges to [[_COMMUNITY_P1 Work Items]]
- 2 edges to [[_COMMUNITY_Units Reader]]
- 2 edges to [[_COMMUNITY_Benchmark Build and Tests]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_File Header]]
- 1 edge to [[_COMMUNITY_STEP Attribute Names]]
- 1 edge to [[_COMMUNITY_Model Extent]]
- 1 edge to [[_COMMUNITY_Diagnostic Record]]
- 1 edge to [[_COMMUNITY_Edge Record]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]
- 1 edge to [[_COMMUNITY_No Silent Skips]]
- 1 edge to [[_COMMUNITY_Damage Records]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Entity Lookup]]
- 1 edge to [[_COMMUNITY_Entity Roles]]
- 1 edge to [[_COMMUNITY_Parameter Value Kinds]]
- 1 edge to [[_COMMUNITY_Parser Tests]]
- 1 edge to [[_COMMUNITY_Schema Classification]]
- 1 edge to [[_COMMUNITY_GoogleTest and Dependencies]]
- 1 edge to [[_COMMUNITY_Test Plan Rules]]

## Top bridge nodes
- [[importer.h]] - degree 37, connects to 12 communities
- [[algorithm]] - degree 16, connects to 11 communities
- [[spline_test.cpp]] - degree 41, connects to 10 communities
- [[cmath]] - degree 16, connects to 10 communities
- [[model.h]] - degree 30, connects to 9 communities