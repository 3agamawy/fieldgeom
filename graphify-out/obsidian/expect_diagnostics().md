---
source_file: "tests/reader_test.cpp"
type: "code"
community: "Generated-File Test Cases"
location: "L374"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Generated-File_Test_Cases
---

# expect_diagnostics()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_test.cpp]] · [tests/reader_test.cpp:374](vscode://file/C:/Users/3agamawy/fieldgeom/tests/reader_test.cpp:374)

```cpp
// What was reported. Each expected entry names a code and how often it must occur: at one
// instance and line when those are given, in the whole file otherwise. With `exact_codes`,
// nothing else may be reported as a warning or an error.
void expect_diagnostics(const fg::io::ImportResult& r, const XFile& x) {
  std::map<std::string, std::uint64_t> totals;
  for (const XDiag& d : x.diags) {
    totals[d.code] += d.n;
    if (d.id == 0 && d.line == 0) continue;
    std::uint32_t n = 0;
    for (const auto& got : r.diagnostics.items()) {
      if (got.code == d.code && (d.id == 0 || got.entity_id == d.id) &&
          (d.line == 0 || got.line == d.line)) {
        ++n;
      }
    }
    EXPECT_EQ(n, d.n) << d.code << " at #" << d.id << ", line " << d.line;
  }
  for (const auto& [code, n] : totals) EXPECT_EQ(r.diagnostics.count(code), n) << code;
  if (x.diags.empty()) EXPECT_EQ(r.accounting.reported, 0u);
  if (!x.exact_codes) return;
  for (const auto& got : r.diagnostics.items()) {
    if (got.severity == fg::Severity::Info) continue;
    EXPECT_TRUE(totals.count(got.code))
        << "unexpected " << fg::to_string(got.severity) << " " << got.code << " at #"
        << got.entity_id << ", line " << got.line << ": " << got.message;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [INFERRED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST_P()]] - `calls` [EXTRACTED]
- [[XFile]] - `references` [EXTRACTED]
- [[reader_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Generated-File_Test_Cases