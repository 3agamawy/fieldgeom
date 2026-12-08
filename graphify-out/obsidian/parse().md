---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Community 279"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# parse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:30)

```cpp
Parsed parse(std::string_view text) {
  Parsed p;
  p.file = fg::step::parse_exchange_file(text, p.diags, fg::null_job_context());
  return p;
}
```
<!-- context:end -->

## Connections
- [[Parsed]] - `references` [EXTRACTED]
- [[TEST()_23]] - `calls` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[string_view_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279