---
source_file: "tests/export_test.cpp"
type: "code"
community: "Community 211"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export_test.cpp]] · [tests/export_test.cpp:71](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp:71)

graphify keeps one node for all the test cases of a file. They are:

- [`ExportMesh.TheCornersOfABoxLieOnItsEdgesAndCorners`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp:71): Mark 118, between planes.
- [`ExportMesh.TheRimOfAHoleLiesOnItsCircleAndTheFileReadsBack`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp:108): Mark 118, between a plane and a cylinder, and mark 120.
- [`ExportMesh.ConcaveEdgesAreConcaveAndFiveDegreesStaySharp`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp:167): Marks 109 and 119: a pocket with sharp walls has concave edges of 90 degrees, and a crease of 5 degrees between two records stays an edge.
- [`ExportMesh.ATightRoundOfOneRecordGetsNoEdge`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/export_test.cpp:225): Mark 119: one record, no edge, however tightly the face turns. And two faces of one piece that an offset rounds into each other are smooth.
<!-- context:end -->

## Connections
- [[ATightRoundOfOneRecordGetsNoEdge]] - `references` [EXTRACTED]
- [[ConcaveEdgesAreConcaveAndFiveDegreesStaySharp]] - `references` [EXTRACTED]
- [[ExportMesh]] - `references` [EXTRACTED]
- [[TheCornersOfABoxLieOnItsEdgesAndCorners]] - `references` [EXTRACTED]
- [[TheRimOfAHoleLiesOnItsCircleAndTheFileReadsBack]] - `references` [EXTRACTED]
- [[export_test.cpp]] - `contains` [EXTRACTED]
- [[made()_2]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[to_box_corner()]] - `calls` [EXTRACTED]
- [[to_box_edge()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211