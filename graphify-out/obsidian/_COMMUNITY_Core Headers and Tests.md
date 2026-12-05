---
type: community
members: 34
---

# Core Headers and Tests

**Members:** 34 nodes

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
- [[program.h|include/fieldgeom/compile/program.h]]: 1
- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 1
- [[job.h|include/fieldgeom/core/job.h]]: 1
- [[json.h|include/fieldgeom/core/json.h]]: 1
- [[vec.h|include/fieldgeom/core/vec.h]]: 1
- [[graph.h|include/fieldgeom/graph/graph.h]]: 1
- [[importer.h|include/fieldgeom/io/importer.h]]: 1
- [[report.h|include/fieldgeom/io/report.h]]: 1
- [[source.h|include/fieldgeom/io/source.h]]: 1
- [[primitive.h|include/fieldgeom/prim/primitive.h]]: 1
- [[part21.h|include/fieldgeom/step/part21.h]]: 1
- [[reader_impl.h|src/step/reader_impl.h]]: 1
- [[schema.h|src/step/schema.h]]: 1
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 1
- [[real_files_test.cpp|tests/real_files_test.cpp]]: 1
- [[spline_test.cpp|tests/spline_test.cpp]]: 1
<!-- context:end -->

## Members
- [[P1 criterion 12 every real file under samples loads]] - concept - docs/specs/P1.md
- [[The tests are told where samples and the test data live]] - concept - tests/CMakeLists.txt
- [[array_4]] - concept
- [[check.h]] - code - include/fieldgeom/brep/check.h
- [[compare]] - concept
- [[cstddef]] - concept
- [[cstdint]] - concept
- [[diagnostic.h]] - code - include/fieldgeom/core/diagnostic.h
- [[engine.h]] - code - include/fieldgeom/api/engine.h
- [[graph.h]] - code - include/fieldgeom/graph/graph.h
- [[importer.h]] - code - include/fieldgeom/io/importer.h
- [[job.h]] - code - include/fieldgeom/core/job.h
- [[json.h]] - code - include/fieldgeom/core/json.h
- [[model.h]] - code - include/fieldgeom/brep/model.h
- [[part21.h]] - code - include/fieldgeom/step/part21.h
- [[primitive.h]] - code - include/fieldgeom/prim/primitive.h
- [[program.h]] - code - include/fieldgeom/compile/program.h
- [[reader_impl.h]] - code - src/step/reader_impl.h
- [[real_files_test.cpp]] - code - tests/real_files_test.cpp
- [[report.h]] - code - include/fieldgeom/io/report.h
- [[schema.h]] - code - src/step/schema.h
- [[source.h]] - code - include/fieldgeom/io/source.h
- [[span_7]] - concept
- [[spline_test.cpp]] - code - tests/spline_test.cpp
- [[string_36]] - concept
- [[string_view_21]] - concept
- [[tessellate.h]] - code - include/fieldgeom/brep/tessellate.h
- [[unordered_map_3]] - concept
- [[unordered_set_1]] - concept
- [[variant]] - concept
- [[vec.h]] - code - include/fieldgeom/core/vec.h
- [[vector_36]] - concept
- [[view.cpp]] - code - apps/fg/view.cpp
- [[view.h]] - code - apps/fg/view.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Core_Headers_and_Tests
SORT file.name ASC
```

## Connections to other communities
- 49 edges to [[_COMMUNITY_Community 60]]
- 36 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 13 edges to [[_COMMUNITY_Community 18]]
- 13 edges to [[_COMMUNITY_Community 120]]
- 11 edges to [[_COMMUNITY_Community 99]]
- 10 edges to [[_COMMUNITY_Reader Test Helpers]]
- 7 edges to [[_COMMUNITY_Fuzz Test]]
- 6 edges to [[_COMMUNITY_Community 34]]
- 6 edges to [[_COMMUNITY_Community 30]]
- 6 edges to [[_COMMUNITY_Edge Tessellation]]
- 6 edges to [[_COMMUNITY_Spline and Edge Tests]]
- 5 edges to [[_COMMUNITY_Community 45]]
- 5 edges to [[_COMMUNITY_Community 71]]
- 5 edges to [[_COMMUNITY_Community 36]]
- 5 edges to [[_COMMUNITY_Assembly Data Model]]
- 5 edges to [[_COMMUNITY_View Page Builder]]
- 5 edges to [[_COMMUNITY_B-rep Topology Types]]
- 5 edges to [[_COMMUNITY_Community 16]]
- 4 edges to [[_COMMUNITY_Exchange-File Records]]
- 4 edges to [[_COMMUNITY_Topology Checks]]
- 4 edges to [[_COMMUNITY_Engine Facade]]
- 4 edges to [[_COMMUNITY_Surface and Curve Kinds]]
- 4 edges to [[_COMMUNITY_Benchmark Harness API]]
- 3 edges to [[_COMMUNITY_Inspect Report Writer]]
- 3 edges to [[_COMMUNITY_Part Record]]
- 3 edges to [[_COMMUNITY_Community 100]]
- 3 edges to [[_COMMUNITY_Model Check Results]]
- 3 edges to [[_COMMUNITY_Assembly Reader]]
- 3 edges to [[_COMMUNITY_Topology Reader]]
- 3 edges to [[_COMMUNITY_Community 95]]
- 3 edges to [[_COMMUNITY_Community 35]]
- 3 edges to [[_COMMUNITY_Community 27]]
- 3 edges to [[_COMMUNITY_Community 93]]
- 2 edges to [[_COMMUNITY_Community 122]]
- 2 edges to [[_COMMUNITY_JSON Writer]]
- 2 edges to [[_COMMUNITY_Byte Sources]]
- 2 edges to [[_COMMUNITY_Model Extent]]
- 2 edges to [[_COMMUNITY_Job Progress]]
- 2 edges to [[_COMMUNITY_Job Context]]
- 2 edges to [[_COMMUNITY_Importer Interface]]
- 2 edges to [[_COMMUNITY_B-spline Forms]]
- 2 edges to [[_COMMUNITY_Diagnostic Severity]]
- 2 edges to [[_COMMUNITY_Real Files Tests]]
- 2 edges to [[_COMMUNITY_Community 103]]
- 2 edges to [[_COMMUNITY_Community 132]]
- 2 edges to [[_COMMUNITY_Community 74]]
- 2 edges to [[_COMMUNITY_Format Sources and Process]]
- 2 edges to [[_COMMUNITY_Geometry Reader]]
- 2 edges to [[_COMMUNITY_Benchmark Build and Tests]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Community 123]]
- 1 edge to [[_COMMUNITY_File Header]]
- 1 edge to [[_COMMUNITY_STEP Attribute Names]]
- 1 edge to [[_COMMUNITY_Community 129]]
- 1 edge to [[_COMMUNITY_Diagnostic Record]]
- 1 edge to [[_COMMUNITY_Community 134]]
- 1 edge to [[_COMMUNITY_Engine Import Jobs]]
- 1 edge to [[_COMMUNITY_Community 133]]
- 1 edge to [[_COMMUNITY_Community 128]]
- 1 edge to [[_COMMUNITY_Community 127]]
- 1 edge to [[_COMMUNITY_Community 111]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Community 116]]
- 1 edge to [[_COMMUNITY_Community 125]]
- 1 edge to [[_COMMUNITY_Parameter Value Kinds]]
- 1 edge to [[_COMMUNITY_Community 92]]
- 1 edge to [[_COMMUNITY_Community 101]]
- 1 edge to [[_COMMUNITY_Units Reader]]
- 1 edge to [[_COMMUNITY_Community 75]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_Community 10]]
- 1 edge to [[_COMMUNITY_Community 94]]

## Top bridge nodes
- [[importer.h]] - degree 37, connects to 11 communities
- [[string_36]] - degree 33, connects to 10 communities
- [[program.h]] - degree 27, connects to 10 communities
- [[vec.h]] - degree 30, connects to 9 communities
- [[spline_test.cpp]] - degree 41, connects to 8 communities