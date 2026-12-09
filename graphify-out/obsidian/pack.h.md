---
source_file: "apps/service/pack.h"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# pack.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/service/pack.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/pack.h) · 69 lines

Recent commits:

- 2026-12-08 · `c645b8dea` · service: the engine behind a local web interface, with jobs, probes and comparisons

Opening comment:

```cpp
// Large results for the page: numbers as plain arrays behind a small JSON header.
//
//   "FGB1"            4 bytes
//   header length     uint32, with the spaces that fill the header up
//   header            JSON: {"meta": {...}, "arrays": {"value": {"type", "offset", "count"}, ...}}
//   the arrays        each offset counts from the end of the header and is a multiple of 8, and so
//                     is the place where the header ends
//
// Everything is little-endian. Types: f64, f32, u32, u8, i8.
```

> [!abstract]- Full source (69 lines)
> ```cpp
> // Large results for the page: numbers as plain arrays behind a small JSON header.
> //
> //   "FGB1"            4 bytes
> //   header length     uint32, with the spaces that fill the header up
> //   header            JSON: {"meta": {...}, "arrays": {"value": {"type", "offset", "count"}, ...}}
> //   the arrays        each offset counts from the end of the header and is a multiple of 8, and so
> //                     is the place where the header ends
> //
> // Everything is little-endian. Types: f64, f32, u32, u8, i8.
> #pragma once
>
> #include <cmath>
> #include <cstdint>
> #include <cstring>
> #include <limits>
> #include <span>
> #include <string>
> #include <string_view>
>
> #include "fieldgeom/core/json.h"
>
> namespace fg::service {
>
> static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<double>::is_iec559);
>
> // The nearest float32 that is not below the number: a bound stays a bound.
> inline float up(double v) {
>   const float f = static_cast<float>(v);
>   return static_cast<double>(f) < v ? std::nextafter(f, std::numeric_limits<float>::infinity()) : f;
> }
>
> class Pack {
>  public:
>   template <typename T>
>   void add(std::string_view name, std::string_view type, std::span<const T> values) {
>     arrays_.key(name).begin_object(true);
>     arrays_.key("type").text(type);
>     arrays_.key("offset").count(data_.size());
>     arrays_.key("count").count(values.size());
>     arrays_.end_object();
>     if (!values.empty()) {
>       data_.append(reinterpret_cast<const char*>(values.data()), values.size_bytes());
>     }
>     data_.resize((data_.size() + 7) / 8 * 8);
>   }
>
>   // `meta` is a JSON value. The pack is empty afterwards.
>   std::string take(std::string_view meta) {
>     arrays_.end_object();
>     std::string header = "{\"meta\":" + std::string(meta) + ",\"arrays\":" + arrays_.take() + "}";
>     header.resize((header.size() + 7) / 8 * 8, ' ');
>     const auto length = static_cast<std::uint32_t>(header.size());
>     std::string out = "FGB1";
>     out.append(reinterpret_cast<const char*>(&length), 4);
>     out += header;
>     out += data_;
>     data_.clear();
>     arrays_.begin_object();
>     return out;
>   }
>
>   Pack() { arrays_.begin_object(); }
>
>  private:
>   JsonWriter arrays_;
>   std::string data_;
> };
>
> }  // namespace fg::service
> ```
<!-- context:end -->

## Connections
- [[Pack]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[span_34]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[string_view_38]] - `imports` [EXTRACTED]
- [[up()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284