---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 15"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_15
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:70](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:70)

graphify keeps one node for all the test cases of a file. They are:

- [`Cli.SaysHowItIsUsed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:70)
- [`Cli.WrongUsageIsAnErrorWithAReason`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:84)
- [`Cli.InspectSaysWhatIsInAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:101)
- [`Cli.TheExitCodeSaysWhetherTheModelHasErrors`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:113)
- [`Cli.FingerprintPrintsTheCodeAndTheEquation`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:132)
- [`Cli.ProbeSaysWhatTheFieldIsAtAPoint`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:154)
- [`Cli.ProbeAndViewTakeTheOverlapCheck`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:177): --overlap-check (plans/P6.md, item 4). box_overlapping.stp holds two boxes in one shell: exact faces only, so the search before found nothing there.
- [`Cli.ProbeNamesTheOccurrenceAndWritesJson`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:197)
- [`Cli.ProbeReadsManyPointsFromAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:217)
- [`Cli.ProbeRefusesWhatItCannotAnswer`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:261)
- [`Cli.ProbeAnswersForAShapeFileAndNamesTheNode`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:291): A shape file is probed like a STEP file. It has no part and no face of a file to name: the answer names the node of the graph whose surface is nearest.
- [`Cli.ViewCutsAShapeFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:333): `fg view` cuts a shape file like any other model. There are no edges to draw, and that is not called "no solid": the shape has a field.
- [`Cli.FeaturesListsEveryFeatureWithItsStateAndAccountsForEverySurface`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:363): `fg features`: what the shape is as a design. Every feature with its state, every surface accounted for, every reference counted by how it was resolved.
- [`Cli.FeaturesSaysWhatAnEditDidToAFeature`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:409): An edit from the command line: a parameter is set by a command before the field is built. The hole that is too wide (criterion 26) says what happened, where, and what to do.
- [`Cli.ViewWritesOnePagePerModelAndAnIndex`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:459)
- [`Cli.ViewCallsAFileWithoutASolidNoSolidAndNotFailed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:498)
- [`Slices.ThePlanesCutAcrossEachAxisAndReachBeyondTheModel`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:587): The planes cut the box of the field across each axis and reach beyond it on every side.
- [`Slices.EverySampleIsTheProbeAtItsPointAndThePageCarriesItsBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:631): What the picture shows is what the probe says: every sample of every slice is the probe at its point, bit for bit, and the page carries those very bits. The same holds for a shape file, which has no imported solid at all.
- [`Slices.AModelWithoutAFieldOrWithoutABoxHasNoneAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:693)
- [`Cli.ViewTakesTheNumberOfSlices`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:715)
- [`Cli.ViewDrawsTheSurfaceOfAShapeFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:744): A shape file is drawn as a shaded surface (docs/specs/P2.md, criterion 39). The page holds the very triangles that the engine made, and says what they are for.
- [`View.ThePageHoldsTheReportAndTheEdges`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:796)
- [`View.ThePageHoldsTheFingerprintOfEverySolid`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:827)
- [`View.AnEdgeThatCannotBeDrawnIsListedAndNotLeftOut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:840)
- [`View.NamesFromAFileCannotBreakThePage`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:859)
- [`Cli.SimulateTriesAToolInVersionsOfADesign`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:885)
<!-- context:end -->

## Connections
- [[AModelWithoutAFieldOrWithoutABoxHasNoneAndSaysWhy]] - `references` [EXTRACTED]
- [[AnEdgeThatCannotBeDrawnIsListedAndNotLeftOut]] - `references` [EXTRACTED]
- [[Cli]] - `references` [EXTRACTED]
- [[EverySampleIsTheProbeAtItsPointAndThePageCarriesItsBits]] - `references` [EXTRACTED]
- [[FeaturesListsEveryFeatureWithItsStateAndAccountsForEverySurface]] - `references` [EXTRACTED]
- [[FeaturesSaysWhatAnEditDidToAFeature]] - `references` [EXTRACTED]
- [[FingerprintPrintsTheCodeAndTheEquation]] - `references` [EXTRACTED]
- [[InspectSaysWhatIsInAFile]] - `references` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[NamesFromAFileCannotBreakThePage]] - `references` [EXTRACTED]
- [[ProbeAndViewTakeTheOverlapCheck]] - `references` [EXTRACTED]
- [[ProbeAnswersForAShapeFileAndNamesTheNode]] - `references` [EXTRACTED]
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
- [[data()_1]] - `calls` [EXTRACTED]
- [[fresh_folder()]] - `calls` [EXTRACTED]
- [[json_number()]] - `calls` [EXTRACTED]
- [[load()]] - `calls` [EXTRACTED]
- [[load_path()]] - `calls` [EXTRACTED]
- [[next_text()]] - `calls` [EXTRACTED]
- [[number_at()]] - `calls` [EXTRACTED]
- [[read_file()_3]] - `calls` [EXTRACTED]
- [[run()_4]] - `calls` [EXTRACTED]
- [[scene_17]] - `calls` [EXTRACTED]
- [[shape()_1]] - `calls` [EXTRACTED]
- [[unbase64()]] - `calls` [EXTRACTED]
- [[without_a_box()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_15