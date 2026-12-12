---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:108](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:108)

```cpp
  std::string get(const std::string& path, int expect = 200) {
    const auto r = http_->Get("/api/v1" + path);
    EXPECT_TRUE(r) << path;
    if (!r) return "null";
    EXPECT_EQ(r->status, expect) << path << " " << r->body.substr(0, 300);
    return r->body;
  }
```
<!-- context:end -->

## Connections
- [[dot-ended()]] - `calls` [EXTRACTED]
- [[dot-listed()]] - `calls` [EXTRACTED]
- [[dot-result()_2]] - `calls` [EXTRACTED]
- [[ServiceTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[crossings()_1]] - `calls` [EXTRACTED]
- [[string_116]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43