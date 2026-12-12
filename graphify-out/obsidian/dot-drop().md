---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L115"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .drop()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:115](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:115)

```cpp
  void drop(const std::string& path, int expect = 200) {
    const auto r = http_->Delete("/api/v1" + path);
    ASSERT_TRUE(r);
    EXPECT_EQ(r->status, expect) << path;
  }
```
<!-- context:end -->

## Connections
- [[ServiceTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[string_116]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43