---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Community 75"
location: "L158"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_75
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:158](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:158)

graphify keeps one node for all the test cases of a file. They are:

- [`Assembly.EachSolidIsStoredOnceAndPlacedByItsOccurrences`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:158): ----------------------------------------------------------------------------- structure Three solids, nine placements: the file's parts are stored once and placed by Transform nodes, and the leaves of the program are the placed parts of the importer's own walk.
- [`Assembly.ClearPointsAreCertifiedAndContactsAreBoundOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:194): ------------------------------------------------------------------- criteria 12 and 18 Where the nearest part's closest point is clear of the other parts the result is certified, equals the smallest part distance and names the right occurrence. Where that point lies on or in another part the result is bound-only. No result of any status says more than is true.
- [`Scene.APartAloneIsItsSolid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:271): --------------------------------------------------------------------------- one part A file with one part and no assembly: the field is the solid itself, placed by nothing.
- [`Scene.WhatASolidCannotAnswerIsInTheDiagnostics`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:314): ----------------------------------------------------------------- what cannot be answered The scene is built whatever the solids are like, and says what they cannot answer.
- [`Scene.AnImportWithoutASolidHasNoProgram`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:341): An import without a solid has no field, and the scene says so.
- [`Scene.TheSolidsThatAreFartherAreNotAskedAndNothingChanges`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:373): A solid that is certainly farther than another one is not asked, and no bit of the answer is another one for it (plans/P6.md, item 6): where parts touch, inside them and far away.
- [`Scene.AnAssemblyThatExpandsBeyondTheLimitIsRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:427): A file can place far more solids than it has lines. The solid is stored once whatever the number of placements, and beyond the limit no field is built and the scene says so.
- [`Scene.AnAssemblyThatBreaksItsPromisesIsReported`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:450): Importers promise an assembly without cycles and with every part in a component. A scene does not rely on it: what it cannot follow it leaves out, and it says so.
- [`Scene.TheCycleFileGivesTheAssemblyWithoutTheCycle`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:483): The file with a component that uses itself: the reader reports the cycle and leaves the use out, and the field is the rest of the assembly.
- [`Scene.ACancelledJobBuildsNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:493): A cancelled job publishes nothing.
- [`Scene.BuildingTwiceGivesTheSameField`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:502): The same file gives the same graph, the same program and the same answers every time.
<!-- context:end -->

## Connections
- [[ACancelledJobBuildsNothing]] - `references` [EXTRACTED]
- [[APartAloneIsItsSolid]] - `references` [EXTRACTED]
- [[AnAssemblyThatBreaksItsPromisesIsReported]] - `references` [EXTRACTED]
- [[AnAssemblyThatExpandsBeyondTheLimitIsRefused]] - `references` [EXTRACTED]
- [[AnImportWithoutASolidHasNoProgram]] - `references` [EXTRACTED]
- [[Assembly]] - `references` [EXTRACTED]
- [[BuildingTwiceGivesTheSameField]] - `references` [EXTRACTED]
- [[ClearPointsAreCertifiedAndContactsAreBoundOnly]] - `references` [EXTRACTED]
- [[EachSolidIsStoredOnceAndPlacedByItsOccurrences]] - `references` [EXTRACTED]
- [[Scene_37]] - `references` [EXTRACTED]
- [[TheCycleFileGivesTheAssemblyWithoutTheCycle]] - `references` [EXTRACTED]
- [[TheSolidsThatAreFartherAreNotAskedAndNothingChanges]] - `references` [EXTRACTED]
- [[WhatASolidCannotAnswerIsInTheDiagnostics]] - `references` [EXTRACTED]
- [[assembly_points()]] - `calls` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[face_cloud()]] - `calls` [INFERRED]
- [[full_tier()]] - `calls` [INFERRED]
- [[import_step()]] - `calls` [INFERRED]
- [[names()]] - `calls` [EXTRACTED]
- [[reference()]] - `calls` [EXTRACTED]
- [[scene_of()]] - `calls` [EXTRACTED]
- [[solid_points()]] - `calls` [INFERRED]
- [[to_string()_4]] - `calls` [INFERRED]
- [[tower()]] - `calls` [EXTRACTED]
- [[truth()]] - `calls` [EXTRACTED]
- [[twin_of()]] - `calls` [INFERRED]
- [[with_unevaluated_splines()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_75