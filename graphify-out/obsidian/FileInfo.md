---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Inspect Report Writer"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# FileInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::FileInfo` · in [[importer.h]] · [include/fieldgeom/io/importer.h:94](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:94)

```cpp
struct FileInfo {
  std::string name;  // without directories
  std::string format;
  std::uint64_t bytes = 0;
  std::uint32_t lines = 0;
  std::vector<std::string> schemas;  // as the file states them
  std::string application_protocol;  // "AP203", "AP214", "AP242", or empty when not recognized
  std::string originating_system;    // as stated by the file, like the two below
  std::string preprocessor;
  std::string time_stamp;
  bool complete = false;  // the end of the file was reached in good order
};
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[application_protocol]] - `defines` [EXTRACTED]
- [[bytes]] - `defines` [EXTRACTED]
- [[complete]] - `defines` [EXTRACTED]
- [[format]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[lines]] - `defines` [EXTRACTED]
- [[name_14]] - `defines` [EXTRACTED]
- [[originating_system_1]] - `defines` [EXTRACTED]
- [[preprocessor]] - `defines` [EXTRACTED]
- [[schemas_1]] - `defines` [EXTRACTED]
- [[string_25]] - `references` [EXTRACTED]
- [[time_stamp_1]] - `defines` [EXTRACTED]
- [[uint32_t_16]] - `references` [EXTRACTED]
- [[uint64_t_19]] - `references` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]
- [[write_file()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer