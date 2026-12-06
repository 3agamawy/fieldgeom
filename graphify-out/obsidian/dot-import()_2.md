---
source_file: "tests/api_test.cpp"
type: "code"
community: "View Page Builder"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# .import()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:58)

```cpp
  fg::io::ImportResult import(fg::io::ByteSource& source, const fg::io::ImportOptions&,
                              fg::JobContext& job) const override {
    if (source.size() > 10) throw std::runtime_error("boom");
    job.report("working", 0.25);
    seen_->started.set_value();
    fg::io::ImportResult out;
    out.parts.emplace_back();  // something a careless engine could publish
    const auto give_up = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    while (!job.cancelled() && std::chrono::steady_clock::now() < give_up) {
      std::this_thread::yield();
    }
    seen_->cancelled = job.cancelled();
    seen_->finished = true;
    out.cancelled = job.cancelled();
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[dot-size()]] - `calls` [INFERRED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[TestImporter]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder