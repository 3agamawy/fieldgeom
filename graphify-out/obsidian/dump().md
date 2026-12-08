---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Community 145"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# dump()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:44)

```cpp
std::string dump(const ExchangeFile& f) {
  std::string out;
  for (const Instance& i : f.instances) {
    if (!out.empty()) out.push_back('\n');
    out += fg::step::to_text(f, i);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[string_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145