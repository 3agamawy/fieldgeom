---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Real Files Tests"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# Units

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Units` · in [[importer.h]] · [include/fieldgeom/io/importer.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:27)

```cpp
// The units a part was written in. Everything in an ImportResult is already converted.
struct Units {
  double length_to_mm = 1.0;  // one length unit of the file, in millimetres
  double angle_to_rad = 1.0;  // one angle unit of the file, in radians
  std::string length_name = "millimetre";
  std::string angle_name = "radian";
  bool stated = false;  // false: the file states no units. Millimetres and radians were assumed
};
```
<!-- context:end -->

## Connections
- [[Part]] - `references` [EXTRACTED]
- [[angle_name]] - `defines` [EXTRACTED]
- [[angle_to_rad]] - `defines` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[length_name]] - `defines` [EXTRACTED]
- [[length_to_mm]] - `defines` [EXTRACTED]
- [[stated]] - `defines` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests