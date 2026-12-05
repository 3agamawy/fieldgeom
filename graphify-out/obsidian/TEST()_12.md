---
source_file: "tests/report_test.cpp"
type: "code"
community: "Python Tools and Fixtures"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report_test.cpp]] · [tests/report_test.cpp:67](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:67)

graphify keeps one node for all the test cases of a file. They are:

- [`Json.StringsAreEscaped`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:67): ------------------------------------------------------------------------------------ the writer
- [`Json.NothingInAStringCanEndAScriptBlock`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:75)
- [`Json.TextThatIsNotUtf8IsReplaced`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:83)
- [`Json.NumbersAreShortAndReadBackExactly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:94)
- [`Json.TheLayoutIsFixed`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:120)
- [`StoredReport.IsWhatInspectPrints`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:149): `fg inspect --json` gives, byte for byte, the report that is stored for the file. To store the reports again after a deliberate change, run the tests once with FG_UPDATE_REPORTS=1 and read the differences before committing them.
- [`Report.EveryModelHasAStoredReportAndNoReportIsLeftOver`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:193)
- [`Report.NamesTheFileWithoutItsFolders`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:206)
- [`Report.TheTextFormSaysTheSame`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:216)
- [`Report.TheTotalBoxHoldsEveryPlacedPart`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:262)
- [`Report.AModelWithoutSolidsHasNoBox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:287)
<!-- context:end -->

## Connections
- [[AModelWithoutSolidsHasNoBox]] - `references` [EXTRACTED]
- [[EveryModelHasAStoredReportAndNoReportIsLeftOver]] - `references` [EXTRACTED]
- [[Json]] - `references` [EXTRACTED]
- [[NamesTheFileWithoutItsFolders]] - `references` [EXTRACTED]
- [[NothingInAStringCanEndAScriptBlock]] - `references` [EXTRACTED]
- [[NumbersAreShortAndReadBackExactly]] - `references` [EXTRACTED]
- [[Report]] - `references` [EXTRACTED]
- [[StringsAreEscaped]] - `references` [EXTRACTED]
- [[TextThatIsNotUtf8IsReplaced]] - `references` [EXTRACTED]
- [[TheLayoutIsFixed]] - `references` [EXTRACTED]
- [[TheTextFormSaysTheSame]] - `references` [EXTRACTED]
- [[TheTotalBoxHoldsEveryPlacedPart]] - `references` [EXTRACTED]
- [[model_names()]] - `calls` [EXTRACTED]
- [[read_model()]] - `calls` [EXTRACTED]
- [[report_test.cpp]] - `contains` [EXTRACTED]
- [[walk()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures