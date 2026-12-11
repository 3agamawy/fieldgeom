---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 294"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_294
---

# json_value.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/json_value.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h) · 50 lines

Recent commits:

- 2026-12-05 · `bd78b524d` · graph: the shape file, a graph saved as JSON and read back strictly

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A reader for JSON text. It is strict: what the JSON grammar does not allow is refused, with the
// line, the column and the reason. A number is read as the float64 nearest to what is written, so
// a number written by JsonWriter reads back to the same bits. An object keeps its members in the
// order of the text, and a name used twice in one object is refused.
```

> [!abstract]- Full source (50 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A reader for JSON text. It is strict: what the JSON grammar does not allow is refused, with the
> // line, the column and the reason. A number is read as the float64 nearest to what is written, so
> // a number written by JsonWriter reads back to the same bits. An object keeps its members in the
> // order of the text, and a name used twice in one object is refused.
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <string>
> #include <string_view>
> #include <utility>
> #include <vector>
>
> namespace fg {
>
> struct JsonValue {
>   enum class Type : std::uint8_t { Null, Bool, Number, String, Array, Object };
>   Type type = Type::Null;
>   bool flag = false;             // Bool
>   double number = 0.0;           // Number
>   bool is_count = false;         // Number: written as plain digits that fit 64 bits, as an id is
>   std::uint64_t count = 0;       // the digits, when is_count
>   std::string text;              // String, as UTF-8
>   std::vector<JsonValue> items;  // Array
>   std::vector<std::pair<std::string, JsonValue>> members;  // Object, in the order of the text
>   std::uint32_t line = 0;                                  // where the value starts, from 1
>
>   // The member of an object with this name, or null.
>   const JsonValue* get(std::string_view name) const;
> };
>
> struct JsonError {
>   std::uint32_t line = 0;    // from 1
>   std::uint32_t column = 0;  // in bytes, from 1
>   std::string message;
> };
>
> struct JsonLimits {
>   std::size_t max_bytes = std::size_t{64} << 20;
>   std::uint32_t max_depth = 64;  // arrays and objects inside each other
> };
>
> // Reads one JSON document. False: `error` says where and why, and `out` holds nothing useful.
> // A byte order mark at the start is skipped. Text that is not valid UTF-8 is refused.
> bool parse_json(std::string_view text, JsonValue& out, JsonError& error,
>                 const JsonLimits& limits = {});
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[JsonError]] - `contains` [EXTRACTED]
- [[JsonLimits]] - `contains` [EXTRACTED]
- [[JsonValue]] - `contains` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[json_value.cpp]] - `imports` [EXTRACTED]
- [[patch_id_test.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[shape.cpp]] - `imports` [EXTRACTED]
- [[shape_test.cpp]] - `imports` [EXTRACTED]
- [[simulate.cpp]] - `imports` [EXTRACTED]
- [[string_122]] - `imports` [EXTRACTED]
- [[string_view_40]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_294