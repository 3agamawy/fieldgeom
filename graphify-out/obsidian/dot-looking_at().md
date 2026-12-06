---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .looking_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:140](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:140)

```cpp
  // True when the next content bytes spell `upper`, letters in either case. Moves nothing.
  bool looking_at(std::string_view upper) const {
    const char* q = p_;
    for (const char want : upper) {
      while (q < end_ && is_ignored(static_cast<unsigned char>(*q))) ++q;
      if (q >= end_ || to_upper(*q) != want) return false;
      ++q;
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-run()]] - `calls` [EXTRACTED]
- [[dot-skip_signature()]] - `calls` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]
- [[is_ignored()]] - `calls` [EXTRACTED]
- [[string_view_2]] - `references` [EXTRACTED]
- [[to_upper()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names