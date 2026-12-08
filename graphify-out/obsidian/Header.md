---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Header

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Header` · in [[part21.h]] · [include/fieldgeom/step/part21.h:75](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:75)

```cpp
struct Header {
  std::vector<std::string> description;
  std::string implementation_level;
  std::string name;
  std::string time_stamp;
  std::vector<std::string> author;
  std::vector<std::string> organization;
  std::string preprocessor_version;
  std::string originating_system;
  std::string authorization;
  std::vector<std::string> schemas;
};
```
<!-- context:end -->

## Connections
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[author]] - `defines` [EXTRACTED]
- [[authorization]] - `defines` [EXTRACTED]
- [[description]] - `defines` [EXTRACTED]
- [[implementation_level]] - `defines` [EXTRACTED]
- [[name_27]] - `defines` [EXTRACTED]
- [[organization]] - `defines` [EXTRACTED]
- [[originating_system_1]] - `defines` [EXTRACTED]
- [[part21.h]] - `contains` [EXTRACTED]
- [[preprocessor_version]] - `defines` [EXTRACTED]
- [[schemas_1]] - `defines` [EXTRACTED]
- [[string_53]] - `references` [EXTRACTED]
- [[time_stamp_1]] - `defines` [EXTRACTED]
- [[vector_58]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records