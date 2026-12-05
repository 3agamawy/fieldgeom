---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Assembly Data Model"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Data_Model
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
- [[complete_1]] - `defines` [EXTRACTED]
- [[format]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[lines]] - `defines` [EXTRACTED]
- [[name_8]] - `defines` [EXTRACTED]
- [[originating_system]] - `defines` [EXTRACTED]
- [[preprocessor]] - `defines` [EXTRACTED]
- [[schemas]] - `defines` [EXTRACTED]
- [[string_20]] - `references` [EXTRACTED]
- [[time_stamp]] - `defines` [EXTRACTED]
- [[uint32_t_3]] - `references` [EXTRACTED]
- [[uint64_t_14]] - `references` [EXTRACTED]
- [[vector_5]] - `references` [EXTRACTED]
- [[write_file()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Data_Model