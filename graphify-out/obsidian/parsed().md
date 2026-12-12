---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 234"
location: "L962"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_234
---

# parsed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:962](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:962)

```cpp
fg::JsonValue parsed(const std::string& text) {
  fg::JsonValue v;
  fg::JsonError bad;
  EXPECT_TRUE(fg::parse_json(text, v, bad)) << bad.message << "\n" << text.substr(0, 300);
  return v;
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[TEST()_6]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_62]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_234