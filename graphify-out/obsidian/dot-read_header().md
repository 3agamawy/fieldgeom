---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Exchange-File Records"
location: "L197"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .read_header()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::read_header` · in [[reader_impl.h]] · [src/step/reader_impl.h:197](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:197)

```cpp
  void read_header();
```

Defined at [src/step/reader.cpp:363](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:363):

```cpp
void Reader::read_header() {
  io::FileInfo& f = out_.file;
  f.lines = file_.lines;
  f.schemas = file_.header.schemas;
  f.originating_system = file_.header.originating_system;
  f.preprocessor = file_.header.preprocessor_version;
  f.time_stamp = file_.header.time_stamp;
  f.complete = file_.complete;
  for (const std::string& schema : f.schemas) {
    std::string upper;
    for (char c : schema) upper.push_back(c >= 'a' && c <= 'z' ? static_cast<char>(c - 32) : c);
    const auto has = [&](std::string_view s) { return upper.find(s) != std::string::npos; };
    if (has("AP242")) {
      f.application_protocol = "AP242";
    } else if (has("AP214") || has("AUTOMOTIVE_DESIGN")) {
      f.application_protocol = "AP214";
    } else if (has("AP203") || has("CONFIG_CONTROL_DESIGN") ||
               has("CONFIGURATION_CONTROL_3D_DESIGN")) {
      f.application_protocol = "AP203";
    }
    if (!f.application_protocol.empty()) break;
  }
  if (f.application_protocol.empty() && !f.schemas.empty()) {
    diags_.add(Severity::Warning, "step.unknown_schema", {}, 0,
               "the file is written to the schema " + f.schemas[0] +
                   ", which is not one this reader was made for (AP203, AP214, AP242)",
               "it is read with what those have in common. Types of other schemas show up as "
               "unknown");
  }
}
```
<!-- context:end -->

## Connections
- [[dot-run()_1]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `references` [INFERRED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records