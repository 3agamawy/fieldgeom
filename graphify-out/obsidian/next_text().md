---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L499"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# next_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:499](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:499)

```cpp
// The text of the next `"key": "..."` at or after `from`, which moves past it.
std::string_view next_text(std::string_view json, std::string_view key, std::size_t& from) {
  const std::string mark = "\"" + std::string(key) + "\": \"";
  const std::size_t at = json.find(mark, from);
  if (at == std::string_view::npos) return {};
  const std::size_t begin = at + mark.size();
  const std::size_t end = json.find('"', begin);
  from = end;
  return json.substr(begin, end - begin);
}
```
<!-- context:end -->

## Connections
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_4]] - `references` [EXTRACTED]
- [[string_view_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan