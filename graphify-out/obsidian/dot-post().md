---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .post()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:101](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:101)

```cpp
  std::string post(const std::string& path, const std::string& body, int expect = 200) {
    const auto r = http_->Post("/api/v1" + path, body, "application/octet-stream");
    EXPECT_TRUE(r) << path;
    if (!r) return "null";
    EXPECT_EQ(r->status, expect) << path << " " << r->body;
    return r->body;
  }
```
<!-- context:end -->

## Connections
- [[dot-edit()_1]] - `calls` [EXTRACTED]
- [[dot-load()_2]] - `calls` [EXTRACTED]
- [[dot-load_text()]] - `calls` [EXTRACTED]
- [[dot-probe()_3]] - `calls` [EXTRACTED]
- [[ServiceTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43