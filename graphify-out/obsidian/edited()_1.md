---
source_file: "tests/shape_test.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L316"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# edited()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_test.cpp]] · [tests/shape_test.cpp:316](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_test.cpp:316)

```cpp
// The text of the block, with one thing in it replaced.
std::string edited(const std::string& from, const std::string& to) {
  std::string text = fg::graph::to_json(block_with_hole());
  const std::size_t at = text.find(from);
  EXPECT_NE(at, std::string::npos) << "the test looks for " << from << " in:\n" << text;
  if (at != std::string::npos) {
    text.replace(at, from.size(), to);
  }
  return text;
}
```
<!-- context:end -->

## Connections
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[block_with_hole()_1]] - `calls` [EXTRACTED]
- [[shape_test.cpp]] - `contains` [EXTRACTED]
- [[string_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission