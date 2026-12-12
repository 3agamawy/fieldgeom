---
source_file: "tests/patch_id_test.cpp"
type: "code"
community: "Community 230"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_id_test.cpp]] · [tests/patch_id_test.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:48)

graphify keeps one node for all the test cases of a file. They are:

- [`PatchId.TheLayoutIsPinned`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:48): Mark 60.
- [`PatchId.EveryRoleKeepsItsValueAndItsName`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:74)
- [`PatchId.PackingAndUnpackingGiveTheTupleBack`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:93): Mark 61.
- [`PatchId.WhatDoesNotFitIsRefusedAndNeverCutShort`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:128)
- [`PatchId.RecordsSortByRoleThenOperationThenParents`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:147)
- [`PatchId.EveryRoleGoesThroughJsonAndComesBackWithTheSameBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:161): Mark 62, second half: a record of every role through the JSON that the command line and the service write, and back.
- [`PatchId.JsonWhoseNumbersDoNotAgreeWithItsIdIsRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:188)
- [`PatchId.AnAnswerNamesTheRoleOfItsLeaf`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:210): What an answer says: the role by the kind of leaf, and the three numbers as before step #1.
- [`PatchId.ANodeIdThatTheRecordCannotHoldIsRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:237): Mark 63.
- [`PatchId.MorePlacementsThanTheRecordCanHoldAreRefused`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:254)
<!-- context:end -->

## Connections
- [[ANodeIdThatTheRecordCannotHoldIsRefused]] - `references` [EXTRACTED]
- [[AnAnswerNamesTheRoleOfItsLeaf]] - `references` [EXTRACTED]
- [[EveryRoleGoesThroughJsonAndComesBackWithTheSameBits]] - `references` [EXTRACTED]
- [[EveryRoleKeepsItsValueAndItsName]] - `references` [EXTRACTED]
- [[Graph]] - `references` [INFERRED]
- [[JsonWhoseNumbersDoNotAgreeWithItsIdIsRefused]] - `references` [EXTRACTED]
- [[MorePlacementsThanTheRecordCanHoldAreRefused]] - `references` [EXTRACTED]
- [[PackingAndUnpackingGiveTheTupleBack]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[RecordsSortByRoleThenOperationThenParents]] - `references` [EXTRACTED]
- [[TheLayoutIsPinned]] - `references` [EXTRACTED]
- [[WhatDoesNotFitIsRefusedAndNeverCutShort]] - `references` [EXTRACTED]
- [[compile_text()]] - `calls` [EXTRACTED]
- [[has()_1]] - `calls` [EXTRACTED]
- [[patch_id_test.cpp]] - `contains` [EXTRACTED]
- [[shape()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_230