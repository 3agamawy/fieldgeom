---
source_file: "include/fieldgeom/core/json_value.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# json_value.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/json_value.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json_value.h) · 59 lines

Recent commits:

- 2026-12-11 · `a92c91617` · Linux: the header the fix touched matches the format check again
- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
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

> [!abstract]- Full source (59 lines)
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
> struct JsonMember;  // one named member of an object: defined below
>
> struct JsonValue {
>   enum class Type : std::uint8_t { Null, Bool, Number, String, Array, Object };
>   Type type = Type::Null;
>   bool flag = false;                // Bool
>   double number = 0.0;              // Number
>   bool is_count = false;            // Number: written as plain digits that fit 64 bits, as an id is
>   std::uint64_t count = 0;          // the digits, when is_count
>   std::string text;                 // String, as UTF-8
>   std::vector<JsonValue> items;     // Array
>   std::vector<JsonMember> members;  // Object, in the order of the text
>   std::uint32_t line = 0;           // where the value starts, from 1
>
>   // The member of an object with this name, or null.
>   const JsonValue* get(std::string_view name) const;
> };
>
> // A named type and not std::pair: a pair of a type that is still being defined does not compile
> // with every standard library.
> struct JsonMember {
>   std::string first;  // the name
>   JsonValue second;   // the value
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
- [[JsonMember]] - `contains` [EXTRACTED]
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
- [[string_141]] - `imports` [EXTRACTED]
- [[string_view_44]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344