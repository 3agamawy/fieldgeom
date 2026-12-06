---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Parser Tests"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Parser_Tests
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:68](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:68)

graphify keeps one node for all the test cases of a file. They are:

- [`Cli.SaysHowItIsUsed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:68)
- [`Cli.WrongUsageIsAnErrorWithAReason`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:82)
- [`Cli.InspectSaysWhatIsInAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:99)
- [`Cli.TheExitCodeSaysWhetherTheModelHasErrors`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:111)
- [`Cli.ProbeSaysWhatTheFieldIsAtAPoint`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:130)
- [`Cli.ProbeNamesTheOccurrenceAndWritesJson`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:151)
- [`Cli.ProbeReadsManyPointsFromAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:171)
- [`Cli.ProbeRefusesWhatItCannotAnswer`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:208)
- [`Cli.ProbeAnswersForAShapeFileAndNamesTheNode`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:238): A shape file is probed like a STEP file. It has no part and no face of a file to name: the answer names the node of the graph whose surface is nearest.
- [`Cli.ViewCutsAShapeFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:280): `fg view` cuts a shape file like any other model. There are no edges to draw, and that is not called "no solid": the shape has a field.
- [`Cli.ViewWritesOnePagePerModelAndAnIndex`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:309)
- [`Cli.ViewCallsAFileWithoutASolidNoSolidAndNotFailed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:348)
- [`Slices.ThePlanesCutAcrossEachAxisAndReachBeyondTheModel`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:436): The planes cut the box of the field across each axis and reach beyond it on every side.
- [`Slices.EverySampleIsTheProbeAtItsPointAndThePageCarriesItsBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:480): What the picture shows is what the probe says: every sample of every slice is the probe at its point, bit for bit, and the page carries those very bits. The same holds for a shape file, which has no imported solid at all.
- [`Slices.AModelWithoutAFieldOrWithoutABoxHasNoneAndSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:527)
- [`Cli.ViewTakesTheNumberOfSlices`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:547)
- [`View.ThePageHoldsTheReportAndTheEdges`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:570)
- [`View.AnEdgeThatCannotBeDrawnIsListedAndNotLeftOut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:601)
- [`View.NamesFromAFileCannotBreakThePage`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:620)
<!-- context:end -->

## Connections
- [[AModelWithoutAFieldOrWithoutABoxHasNoneAndSaysWhy]] - `references` [EXTRACTED]
- [[AnEdgeThatCannotBeDrawnIsListedAndNotLeftOut]] - `references` [EXTRACTED]
- [[Cli]] - `references` [EXTRACTED]
- [[EverySampleIsTheProbeAtItsPointAndThePageCarriesItsBits]] - `references` [EXTRACTED]
- [[InspectSaysWhatIsInAFile]] - `references` [EXTRACTED]
- [[NamesFromAFileCannotBreakThePage]] - `references` [EXTRACTED]
- [[ProbeAnswersForAShapeFileAndNamesTheNode]] - `references` [EXTRACTED]
- [[ProbeNamesTheOccurrenceAndWritesJson]] - `references` [EXTRACTED]
- [[ProbeReadsManyPointsFromAFile]] - `references` [EXTRACTED]
- [[ProbeRefusesWhatItCannotAnswer]] - `references` [EXTRACTED]
- [[ProbeSaysWhatTheFieldIsAtAPoint]] - `references` [EXTRACTED]
- [[SaysHowItIsUsed]] - `references` [EXTRACTED]
- [[Slices]] - `references` [EXTRACTED]
- [[TheExitCodeSaysWhetherTheModelHasErrors]] - `references` [EXTRACTED]
- [[ThePageHoldsTheReportAndTheEdges]] - `references` [EXTRACTED]
- [[ThePlanesCutAcrossEachAxisAndReachBeyondTheModel]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[ViewCallsAFileWithoutASolidNoSolidAndNotFailed]] - `references` [EXTRACTED]
- [[ViewCutsAShapeFile]] - `references` [EXTRACTED]
- [[ViewTakesTheNumberOfSlices]] - `references` [EXTRACTED]
- [[ViewWritesOnePagePerModelAndAnIndex]] - `references` [EXTRACTED]
- [[WrongUsageIsAnErrorWithAReason]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[count()]] - `calls` [EXTRACTED]
- [[data()]] - `calls` [EXTRACTED]
- [[fresh_folder()]] - `calls` [EXTRACTED]
- [[json_number()]] - `calls` [EXTRACTED]
- [[load()]] - `calls` [EXTRACTED]
- [[load_path()]] - `calls` [EXTRACTED]
- [[next_text()]] - `calls` [EXTRACTED]
- [[number_at()]] - `calls` [EXTRACTED]
- [[read_file()_2]] - `calls` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[scene_5]] - `calls` [EXTRACTED]
- [[shape()]] - `calls` [EXTRACTED]
- [[unbase64()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Parser_Tests