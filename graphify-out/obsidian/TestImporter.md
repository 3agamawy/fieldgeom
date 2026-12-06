---
source_file: "tests/api_test.cpp"
type: "code"
community: "Importer Registry Tests"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# TestImporter

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:49](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:49)

```cpp
// Reads "sources" that begin with TESTFORMAT. Works until it is cancelled (or, so that a broken
// engine cannot hang the tests, until 30 seconds have passed), or throws when the source says so.
class TestImporter final : public fg::io::Importer {
 public:
  explicit TestImporter(std::shared_ptr<Seen> seen) : seen_(std::move(seen)) {}
  fg::io::ImporterInfo info() const override { return {"TEST", {"tst"}, "1"}; }
  fg::io::Probe probe(fg::io::ByteSource& source) const override {
    char head[10] = {};
    const std::size_t n = source.read_at(0, head);
    return {std::string_view(head, n) == "TESTFORMAT", "a test"};
  }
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

 private:
  std::shared_ptr<Seen> seen_;
};
```
<!-- context:end -->

## Connections
- [[dot-TestImporter()]] - `method` [EXTRACTED]
- [[dot-import()_2]] - `method` [EXTRACTED]
- [[dot-info()_2]] - `method` [EXTRACTED]
- [[dot-probe()_1]] - `method` [EXTRACTED]
- [[Seen]] - `references` [EXTRACTED]
- [[api_test.cpp]] - `contains` [EXTRACTED]
- [[ioImporter]] - `inherits` [EXTRACTED]
- [[seen_]] - `defines` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests