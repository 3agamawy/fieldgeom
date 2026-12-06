---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Parameter Value Kinds"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Parameter_Value_Kinds
---

# ValueKind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ValueKind` · in [[part21.h]] · [include/fieldgeom/step/part21.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:25)

```cpp
enum class ValueKind : std::uint8_t {
  Omitted,  // $
  Derived,  // *
  Integer,
  Real,
  String,  // decoded to UTF-8
  Enum,    // .NAME.
  Binary,  // "1F": the characters between the quotation marks
  Ref,     // #123
  List,    // ( ... )
  Typed,   // KEYWORD( one parameter )
  Other    // a form of the format's third edition that is kept as text and not interpreted
};
```
<!-- context:end -->

## Connections
- [[Binary]] - `case_of` [EXTRACTED]
- [[Derived]] - `case_of` [EXTRACTED]
- [[Enum]] - `case_of` [EXTRACTED]
- [[Integer]] - `case_of` [EXTRACTED]
- [[List_2]] - `case_of` [EXTRACTED]
- [[Omitted]] - `case_of` [EXTRACTED]
- [[Other_1]] - `case_of` [EXTRACTED]
- [[Real]] - `case_of` [EXTRACTED]
- [[Ref]] - `case_of` [EXTRACTED]
- [[String_52]] - `case_of` [EXTRACTED]
- [[Typed]] - `case_of` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[part21.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Parameter_Value_Kinds