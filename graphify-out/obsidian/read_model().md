---
source_file: "tests/report_test.cpp"
type: "code"
community: "Community 169"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# read_model()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report_test.cpp]] · [tests/report_test.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:60)

```cpp
fg::io::ImportResult read_model(const std::string& name) {
  std::string bytes;
  EXPECT_TRUE(read_file(kModels / name, bytes)) << name;
  return fg::step::read(bytes, name, fg::null_job_context());
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_34]] - `calls` [EXTRACTED]
- [[TEST_P()_1]] - `calls` [EXTRACTED]
- [[read_file()_3]] - `calls` [EXTRACTED]
- [[report_test.cpp]] - `contains` [EXTRACTED]
- [[string_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169