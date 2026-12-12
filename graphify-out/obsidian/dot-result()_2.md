---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .result()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:146)

```cpp
  Unpacked result(const std::string& job) {
    EXPECT_EQ(ended("jobs", job), "succeeded");
    return unpack(get("/jobs/" + job + "/result"));
  }
```
<!-- context:end -->

## Connections
- [[dot-ended()]] - `calls` [EXTRACTED]
- [[dot-get()_6]] - `calls` [EXTRACTED]
- [[ServiceTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[Unpacked]] - `references` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]
- [[unpack()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43