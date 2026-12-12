---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 414"
location: "L160"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_414
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:160](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:160)

graphify keeps one node for all the test cases of a file. They are:

- [`DirectView.MissesNoWallAndCertifiesOnlyWhatIsProven`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:160)
- [`DirectView.AThinPlateInACoarseCellIsNeverSkipped`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:205)
- [`DirectView.WithACutStartsEveryRayAtThePlaneAndShowsTheCut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:303): Mark 144: plan A with a cut.
- [`Witnesses.APieceEndsWhereItsFaceEnds`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:444)
- [`Witnesses.LieOnTheSurfaceWithTheReferencesRecordAndCoverIt`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:490)
- [`Witnesses.ARefillAfterADragEqualsACacheMadeFromNothing`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:611)
- [`Witnesses.AChangeOfHowThePiecesAreCombinedMakesEverythingDirty`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:649)
- [`Witnesses.APieceJoinedOnOrCutAwayDirtiesItsOwnBoxOnly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:667): What an edit of an imported part does: a plug is joined on and a cutter taken away. Each can change the shape in its own box only. A piece the shape is cut down to changes it everywhere.
<!-- context:end -->

## Connections
- [[AChangeOfHowThePiecesAreCombinedMakesEverythingDirty]] - `references` [EXTRACTED]
- [[APieceEndsWhereItsFaceEnds]] - `references` [EXTRACTED]
- [[APieceJoinedOnOrCutAwayDirtiesItsOwnBoxOnly]] - `references` [EXTRACTED]
- [[ARefillAfterADragEqualsACacheMadeFromNothing]] - `references` [EXTRACTED]
- [[AThinPlateInACoarseCellIsNeverSkipped]] - `references` [EXTRACTED]
- [[DirectView]] - `references` [EXTRACTED]
- [[LieOnTheSurfaceWithTheReferencesRecordAndCoverIt]] - `references` [EXTRACTED]
- [[MissesNoWallAndCertifiesOnlyWhatIsProven]] - `references` [EXTRACTED]
- [[WithACutStartsEveryRayAtThePlaneAndShowsTheCut]] - `references` [EXTRACTED]
- [[Witnesses_1]] - `references` [EXTRACTED]
- [[block()]] - `calls` [EXTRACTED]
- [[by_cell()]] - `calls` [EXTRACTED]
- [[cameras()]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[from_file()]] - `calls` [EXTRACTED]
- [[judge()]] - `calls` [EXTRACTED]
- [[judge_ends()]] - `calls` [EXTRACTED]
- [[made()_4]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[plate()]] - `calls` [EXTRACTED]
- [[ring()_1]] - `calls` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]
- [[witnesses_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_414