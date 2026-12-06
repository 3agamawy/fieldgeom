---
source_file: "tests/report_test.cpp"
type: "code"
community: "Step 1 Commands and Report"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# StoredReport

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report_test.cpp]] · [tests/report_test.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:144)

```cpp
// ---------------------------------------------------------------------------- the stored reports
class StoredReport : public testing::TestWithParam<std::string> {};
```
<!-- context:end -->

## Connections
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - `references` [INFERRED]
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - `references` [INFERRED]
- [[TEST_P()_1]] - `references` [EXTRACTED]
- [[TestWithParamstdstring]] - `inherits` [EXTRACTED]
- [[report_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Step_1_Commands_and_Report