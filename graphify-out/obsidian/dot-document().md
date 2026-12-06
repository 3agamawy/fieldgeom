---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .document()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:26](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:26)

```cpp
  bool document(JsonValue& out) {
    if (text_.size() > limits_.max_bytes) {
      return fail("the text is longer than " + std::to_string(limits_.max_bytes) + " bytes");
    }
    if (text_.substr(0, 3) == "\xEF\xBB\xBF") {
      at_ = 3;
    }
    skip_space();
    if (at_ == text_.size()) {
      return fail("the text is empty");
    }
    if (!value(out, 0)) {
      return false;
    }
    skip_space();
    if (at_ != text_.size()) {
      return fail("something follows the end of the document");
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_2]] - `calls` [EXTRACTED]
- [[dot-skip_space()_1]] - `calls` [EXTRACTED]
- [[dot-value()_1]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]
- [[parse_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names