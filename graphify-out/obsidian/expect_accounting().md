---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L400"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# expect_accounting()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:400](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:400)

```cpp
// Criterion 7: every instance is used, ignored by a stated rule, or reported.
void expect_accounting(const fg::io::ImportResult& r) {
  const auto& a = r.accounting;
  EXPECT_EQ(a.instances, a.used + a.ignored + a.reported);
  std::uint64_t count = 0, used = 0, ignored = 0, reported = 0;
  for (const auto& c : r.census) {
    EXPECT_EQ(c.count, c.used + c.ignored + c.reported) << c.type;
    count += c.count;
    used += c.used;
    ignored += c.ignored;
    reported += c.reported;
  }
  EXPECT_EQ(count, a.instances);
  EXPECT_EQ(used, a.used);
  EXPECT_EQ(ignored, a.ignored);
  EXPECT_EQ(reported, a.reported);
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_4]] - `calls` [EXTRACTED]
- [[TEST_P()]] - `calls` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests