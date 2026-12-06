---
source_file: "tests/cli_test.cpp"
type: "code"
community: "CLI Tests"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/CLI_Tests
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:57)

graphify keeps one node for all the test cases of a file. They are:

- [`Cli.SaysHowItIsUsed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:57)
- [`Cli.WrongUsageIsAnErrorWithAReason`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:70)
- [`Cli.InspectSaysWhatIsInAFile`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:87)
- [`Cli.TheExitCodeSaysWhetherTheModelHasErrors`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:99)
- [`Cli.ViewWritesOnePagePerModelAndAnIndex`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:109)
- [`Cli.ViewCallsAFileWithoutASolidNoSolidAndNotFailed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:146)
- [`View.ThePageHoldsTheReportAndTheEdges`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:174)
- [`View.AnEdgeThatCannotBeDrawnIsListedAndNotLeftOut`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:205)
- [`View.NamesFromAFileCannotBreakThePage`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:224)
<!-- context:end -->

## Connections
- [[AnEdgeThatCannotBeDrawnIsListedAndNotLeftOut]] - `references` [EXTRACTED]
- [[Cli]] - `references` [EXTRACTED]
- [[InspectSaysWhatIsInAFile]] - `references` [EXTRACTED]
- [[NamesFromAFileCannotBreakThePage]] - `references` [EXTRACTED]
- [[SaysHowItIsUsed]] - `references` [EXTRACTED]
- [[TheExitCodeSaysWhetherTheModelHasErrors]] - `references` [EXTRACTED]
- [[ThePageHoldsTheReportAndTheEdges]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[ViewCallsAFileWithoutASolidNoSolidAndNotFailed]] - `references` [EXTRACTED]
- [[ViewWritesOnePagePerModelAndAnIndex]] - `references` [EXTRACTED]
- [[WrongUsageIsAnErrorWithAReason]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[count()]] - `calls` [EXTRACTED]
- [[data()]] - `calls` [EXTRACTED]
- [[fresh_folder()]] - `calls` [EXTRACTED]
- [[read_file()_1]] - `calls` [EXTRACTED]
- [[run()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/CLI_Tests