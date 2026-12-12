---
source_file: "include/fieldgeom/core/json.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# json.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/json.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json.h) · 57 lines

Recent commits:

- 2026-12-05 · `bd78b524d` · graph: the shape file, a graph saved as JSON and read back strictly
- 2026-12-03 · `1f4a21ed9` · P1: inspection report, engine facade, fg inspect and fg view

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A writer for JSON with a fixed form, so that the same data always give the same bytes: keys
// in the order they are written, two spaces per level, numbers in the shortest form that reads
// back exactly. Text that is not valid UTF-8 is written with replacement characters, and '<' is
// escaped so that a report can stand inside a web page.
```

> [!abstract]- Full source (57 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // A writer for JSON with a fixed form, so that the same data always give the same bytes: keys
> // in the order they are written, two spaces per level, numbers in the shortest form that reads
> // back exactly. Text that is not valid UTF-8 is written with replacement characters, and '<' is
> // escaped so that a report can stand inside a web page.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <string_view>
> #include <vector>
>
> namespace fg {
>
> class JsonWriter {
>  public:
>   // A container that is opened `on_one_line` stays on one line with everything inside it.
>   JsonWriter& begin_object(bool on_one_line = false);
>   JsonWriter& end_object();
>   JsonWriter& begin_array(bool on_one_line = false);
>   JsonWriter& end_array();
>   // Inside an object: the name of the value that follows.
>   JsonWriter& key(std::string_view name);
>
>   JsonWriter& text(std::string_view value);
>   JsonWriter& number(double value);  // null when it is not finite
>   // Like number, and minus zero keeps its sign ("-0"): for data that must read back bit for bit.
>   JsonWriter& exact(double value);
>   // A number of which only the precision of a 32-bit float is kept: for data that is drawn.
>   JsonWriter& single(double value);
>   JsonWriter& integer(std::int64_t value);
>   JsonWriter& count(std::uint64_t value);
>   JsonWriter& flag(bool value);
>   JsonWriter& null();
>
>   // What was written, with a newline at its end. The writer is empty afterwards.
>   std::string take();
>
>  private:
>   struct Level {
>     bool one_line = false;
>     bool empty = true;
>   };
>   void before_value();
>   void separate();
>   void close(char bracket);
>
>   std::string out_;
>   std::vector<Level> levels_;
>   bool after_key_ = false;
> };
>
> // `value` as a JSON string, quotes included.
> std::string json_string(std::string_view value);
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `contains` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[document.h]] - `imports` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[face.h]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[fgchecks.cpp]] - `imports` [EXTRACTED]
- [[json.cpp]] - `imports` [EXTRACTED]
- [[native.cpp]] - `imports` [EXTRACTED]
- [[pack.h]] - `imports` [EXTRACTED]
- [[patch_id_test.cpp]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[probe.h]] - `imports` [EXTRACTED]
- [[recognise.h]] - `imports` [EXTRACTED]
- [[report.cpp]] - `imports` [EXTRACTED]
- [[report_test.cpp]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[service_test.cpp]] - `imports` [EXTRACTED]
- [[shape.cpp]] - `imports` [EXTRACTED]
- [[shape_test.cpp]] - `imports` [EXTRACTED]
- [[simulate.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[view.cpp]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]
- [[view_slices.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344