---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .settle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:113](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:113)

```cpp
  // --- the content cursor: p_ always stands on a content byte or at the end -----------------
  void settle() {
    while (p_ < end_ && is_ignored(static_cast<unsigned char>(*p_))) {
      if (*p_ == '\n') {
        ++line_;
        line_start_ = true;
      } else if (*p_ == '\r' && (p_ + 1 >= end_ || p_[1] != '\n')) {
        ++line_;
        line_start_ = true;
      }
      ++p_;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-bump()]] - `calls` [EXTRACTED]
- [[dot-run()]] - `calls` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]
- [[is_ignored()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names