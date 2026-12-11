---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 289"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_289
---

# count()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:43)

```cpp
std::size_t count(std::string_view text, std::string_view what) {
  std::size_t n = 0;
  for (std::size_t at = text.find(what); at != std::string_view::npos;
       at = text.find(what, at + what.size())) {
    ++n;
  }
  return n;
}
```
<!-- context:end -->

## Connections
- [[TEST()_6]] - `calls` [EXTRACTED]
- [[TEST()_4]] - `calls` [INFERRED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_35]] - `references` [EXTRACTED]
- [[string_view_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_289