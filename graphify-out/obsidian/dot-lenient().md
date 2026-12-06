---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .lenient()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:176](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:176)

```cpp
  void lenient(std::string_view what, std::string message) {
    diags_.add_once(Severity::Info, "step.lenient." + std::string(what), {}, line_,
                    std::move(message), "read as if it were written in the standard form");
  }
```
<!-- context:end -->

## Connections
- [[dot-parse_enum()]] - `calls` [EXTRACTED]
- [[dot-parse_number()]] - `calls` [EXTRACTED]
- [[dot-parse_string()]] - `calls` [EXTRACTED]
- [[dot-read_keyword()]] - `calls` [EXTRACTED]
- [[dot-run()]] - `calls` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]
- [[string_3]] - `references` [EXTRACTED]
- [[string_view_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names