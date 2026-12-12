---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 15"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_15
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:79](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:79)

graphify keeps one node for all the test cases of a file. They are:

- [`Cli.SaysHowItIsUsed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:79)
- [`Cli.WrongUsageIsAnErrorWithAReason`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:93)
- [`Cli.InspectSaysWhatIsInAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:110)
- [`Cli.TheExitCodeSaysWhetherTheModelHasErrors`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:122)
- [`Cli.FingerprintPrintsTheCodeAndTheEquation`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:141)
- [`Cli.ProbeSaysWhatTheFieldIsAtAPoint`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:163)
- [`Cli.ProbeAndViewTakeTheOverlapCheck`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:188): --overlap-check (plans/P6.md, item 4). box_overlapping.stp holds two boxes in one shell: exact faces only, so the search before found nothing there.
- [`Cli.ProbeNamesTheOccurrenceAndWritesJson`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:208)
- [`Cli.ProbeReadsManyPointsFromAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:236)
- [`Cli.ProbeRefusesWhatItCannotAnswer`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:280)
- [`Cli.ProbeAnswersForAShapeFileAndNamesTheNode`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:310): A shape file is probed like a STEP file. It has no part and no face of a file to name: the answer names the node of the graph whose surface is nearest.
- [`Cli.ViewCutsAShapeFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:352): `fg view` cuts a shape file like any other model. There are no edges to draw, and that is not called "no solid": the shape has a field.
- [`Cli.FeaturesListsEveryFeatureWithItsStateAndAccountsForEverySurface`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:382): `fg features`: what the shape is as a design. Every feature with its state, every surface accounted for, every reference counted by how it was resolved.
- [`Cli.FeaturesSaysWhatAnEditDidToAFeature`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:428): An edit from the command line: a parameter is set by a command before the field is built. The hole that is too wide (criterion 26) says what happened, where, and what to do.
- [`Cli.ViewWritesOnePagePerModelAndAnIndex`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:478)
- [`Cli.ViewCallsAFileWithoutASolidNoSolidAndNotFailed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:517)
- [`Slices.ThePlanesCutAcrossEachAxisAndReachBeyondTheModel`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:606): The planes cut the box of the field across each axis and reach beyond it on every side.
- [`Slices.EverySampleIsTheProbeAtItsPointAndThePageCarriesItsBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:650): What the picture shows is what the probe says: every sample of every slice is the probe at its point, bit for bit, and the page carries those very bits. The same holds for a shape file, which has no imported solid at all.
- [`Slices.AModelWithoutAFieldOrWithoutABoxHasNoneAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:712)
- [`Cli.ViewTakesTheNumberOfSlices`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:734)
- [`Cli.ViewDrawsTheSurfaceOfAShapeFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:763): A shape file is drawn as a shaded surface (docs/specs/P2.md, criterion 39). The page holds the very triangles that the engine made, and says what they are for.
- [`View.ThePageHoldsTheReportAndTheEdges`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:815)
- [`View.ThePageHoldsTheFingerprintOfEverySolid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:846)
- [`View.AnEdgeThatCannotBeDrawnIsListedAndNotLeftOut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:859)
- [`View.NamesFromAFileCannotBreakThePage`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:878)
- [`Cli.SimulateTriesAToolInVersionsOfADesign`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:904)
- [`Cli.ProbeGivesTheTwoCurvaturesOfTheSurface`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:970): Mark 111: `fg probe --curvature` gives the two curvatures the API gives.
- [`Cli.DfmAsksTheFourQuestionsAboutMakingAPart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:1010): Mark 117: `fg dfm` prints the API's own answer, and its exit code says whether it found something.
- [`Cli.MeshWritesAnStlWithTheRecordOfEveryTriangle`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:1102): Mark 120: the STL that `fg mesh` writes reads back with the same triangles, each triangle has its record beside it, and the parts have no open edge.
- [`Cli.FeaturesListsTheRoundFeaturesOfAnImportedPart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:1165): Mark 125 on the command line: `fg features` lists the round features of an imported part, and its list is the API's.
<!-- context:end -->

## Connections
- [[AModelWithoutAFieldOrWithoutABoxHasNoneAndSaysWhy]] - `references` [EXTRACTED]
- [[AnEdgeThatCannotBeDrawnIsListedAndNotLeftOut]] - `references` [EXTRACTED]
- [[Cli]] - `references` [EXTRACTED]
- [[DfmAsksTheFourQuestionsAboutMakingAPart]] - `references` [EXTRACTED]
- [[EverySampleIsTheProbeAtItsPointAndThePageCarriesItsBits]] - `references` [EXTRACTED]
- [[FeaturesListsEveryFeatureWithItsStateAndAccountsForEverySurface]] - `references` [EXTRACTED]
- [[FeaturesListsTheRoundFeaturesOfAnImportedPart]] - `references` [EXTRACTED]
- [[FeaturesSaysWhatAnEditDidToAFeature]] - `references` [EXTRACTED]
- [[FingerprintPrintsTheCodeAndTheEquation]] - `references` [EXTRACTED]
- [[InspectSaysWhatIsInAFile]] - `references` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[MeshWritesAnStlWithTheRecordOfEveryTriangle]] - `references` [EXTRACTED]
- [[NamesFromAFileCannotBreakThePage]] - `references` [EXTRACTED]
- [[ProbeAndViewTakeTheOverlapCheck]] - `references` [EXTRACTED]
- [[ProbeAnswersForAShapeFileAndNamesTheNode]] - `references` [EXTRACTED]
- [[ProbeGivesTheTwoCurvaturesOfTheSurface]] - `references` [EXTRACTED]
- [[ProbeNamesTheOccurrenceAndWritesJson]] - `references` [EXTRACTED]
- [[ProbeReadsManyPointsFromAFile]] - `references` [EXTRACTED]
- [[ProbeRefusesWhatItCannotAnswer]] - `references` [EXTRACTED]
- [[ProbeSaysWhatTheFieldIsAtAPoint]] - `references` [EXTRACTED]
- [[SaysHowItIsUsed]] - `references` [EXTRACTED]
- [[SimulateTriesAToolInVersionsOfADesign]] - `references` [EXTRACTED]
- [[Slices]] - `references` [EXTRACTED]
- [[TheExitCodeSaysWhetherTheModelHasErrors]] - `references` [EXTRACTED]
- [[ThePageHoldsTheFingerprintOfEverySolid]] - `references` [EXTRACTED]
- [[ThePageHoldsTheReportAndTheEdges]] - `references` [EXTRACTED]
- [[ThePlanesCutAcrossEachAxisAndReachBeyondTheModel]] - `references` [EXTRACTED]
- [[View_6]] - `references` [EXTRACTED]
- [[ViewCallsAFileWithoutASolidNoSolidAndNotFailed]] - `references` [EXTRACTED]
- [[ViewCutsAShapeFile]] - `references` [EXTRACTED]
- [[ViewDrawsTheSurfaceOfAShapeFile]] - `references` [EXTRACTED]
- [[ViewTakesTheNumberOfSlices]] - `references` [EXTRACTED]
- [[ViewWritesOnePagePerModelAndAnIndex]] - `references` [EXTRACTED]
- [[WrongUsageIsAnErrorWithAReason]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[count()]] - `calls` [EXTRACTED]
- [[data()_2]] - `calls` [EXTRACTED]
- [[fresh_folder()]] - `calls` [EXTRACTED]
- [[json_number()]] - `calls` [EXTRACTED]
- [[load()]] - `calls` [EXTRACTED]
- [[load_path()]] - `calls` [EXTRACTED]
- [[next_text()]] - `calls` [EXTRACTED]
- [[number_at()]] - `calls` [EXTRACTED]
- [[parsed()]] - `calls` [EXTRACTED]
- [[read_file()_4]] - `calls` [EXTRACTED]
- [[run()_5]] - `calls` [EXTRACTED]
- [[scene_20]] - `calls` [EXTRACTED]
- [[shape()_1]] - `calls` [EXTRACTED]
- [[unbase64()]] - `calls` [EXTRACTED]
- [[without_a_box()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_15