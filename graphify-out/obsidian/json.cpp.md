---
source_file: "src/core/json.cpp"
type: "code"
community: "Assembly Representation Mapping"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# json.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/core/json.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json.cpp) · 221 lines

Recent commits:

- 2026-12-05 · `bd78b524` · graph: the shape file, a graph saved as JSON and read back strictly
- 2026-12-03 · `1f4a21ed` · P1: inspection report, engine facade, fg inspect and fg view

> [!abstract]- Full source (221 lines)
> ```cpp
> #include "fieldgeom/core/json.h"
>
> #include <charconv>
> #include <cmath>
>
> namespace fg {
> namespace {
>
> // The length of the valid UTF-8 sequence that starts at s[i], or 0.
> std::size_t utf8_length(std::string_view s, std::size_t i) {
>   const auto byte = [&](std::size_t k) { return static_cast<unsigned char>(s[k]); };
>   const unsigned char c = byte(i);
>   std::size_t n = 0;
>   std::uint32_t least = 0;
>   std::uint32_t code = 0;
>   if (c < 0x80) {
>     return 1;
>   } else if ((c & 0xE0) == 0xC0) {
>     n = 2;
>     least = 0x80;
>     code = c & 0x1Fu;
>   } else if ((c & 0xF0) == 0xE0) {
>     n = 3;
>     least = 0x800;
>     code = c & 0x0Fu;
>   } else if ((c & 0xF8) == 0xF0) {
>     n = 4;
>     least = 0x10000;
>     code = c & 0x07u;
>   } else {
>     return 0;
>   }
>   if (i + n > s.size()) return 0;
>   for (std::size_t k = 1; k < n; ++k) {
>     if ((byte(i + k) & 0xC0) != 0x80) return 0;
>     code = (code << 6) | (byte(i + k) & 0x3Fu);
>   }
>   const bool surrogate = code >= 0xD800 && code <= 0xDFFF;
>   return code >= least && code <= 0x10FFFF && !surrogate ? n : 0;
> }
>
> void append_string(std::string& out, std::string_view value) {
>   static const char kHex[] = "0123456789abcdef";
>   out += '"';
>   for (std::size_t i = 0; i < value.size();) {
>     const unsigned char c = static_cast<unsigned char>(value[i]);
>     if (c == '"' || c == '\\') {
>       out += '\\';
>       out += static_cast<char>(c);
>       ++i;
>     } else if (c == '\n') {
>       out += "\\n";
>       ++i;
>     } else if (c == '\t') {
>       out += "\\t";
>       ++i;
>     } else if (c < 0x20 || c == 0x7F || c == '<') {
>       out += "\\u00";
>       out += kHex[c >> 4];
>       out += kHex[c & 15];
>       ++i;
>     } else if (c < 0x80) {
>       out += static_cast<char>(c);
>       ++i;
>     } else if (const std::size_t n = utf8_length(value, i); n != 0) {
>       out.append(value, i, n);
>       i += n;
>     } else {
>       out += "\\ufffd";
>       ++i;
>     }
>   }
>   out += '"';
> }
>
> }  // namespace
>
> std::string json_string(std::string_view value) {
>   std::string out;
>   append_string(out, value);
>   return out;
> }
>
> void JsonWriter::separate() {
>   if (levels_.empty()) return;
>   Level& level = levels_.back();
>   if (!level.empty) out_ += level.one_line ? ", " : ",";
>   if (!level.one_line) {
>     out_ += '\n';
>     out_.append(2 * levels_.size(), ' ');
>   }
>   level.empty = false;
> }
>
> void JsonWriter::before_value() {
>   if (after_key_) {
>     after_key_ = false;
>   } else {
>     separate();
>   }
> }
>
> JsonWriter& JsonWriter::begin_object(bool on_one_line) {
>   before_value();
>   out_ += '{';
>   levels_.push_back({on_one_line || (!levels_.empty() && levels_.back().one_line), true});
>   return *this;
> }
>
> JsonWriter& JsonWriter::begin_array(bool on_one_line) {
>   before_value();
>   out_ += '[';
>   levels_.push_back({on_one_line || (!levels_.empty() && levels_.back().one_line), true});
>   return *this;
> }
>
> void JsonWriter::close(char bracket) {
>   if (levels_.empty()) return;
>   const Level level = levels_.back();
>   levels_.pop_back();
>   if (!level.one_line && !level.empty) {
>     out_ += '\n';
>     out_.append(2 * levels_.size(), ' ');
>   }
>   out_ += bracket;
> }
>
> JsonWriter& JsonWriter::end_object() {
>   close('}');
>   return *this;
> }
>
> JsonWriter& JsonWriter::end_array() {
>   close(']');
>   return *this;
> }
>
> JsonWriter& JsonWriter::key(std::string_view name) {
>   separate();
>   append_string(out_, name);
>   out_ += ": ";
>   after_key_ = true;
>   return *this;
> }
>
> JsonWriter& JsonWriter::text(std::string_view value) {
>   before_value();
>   append_string(out_, value);
>   return *this;
> }
>
> JsonWriter& JsonWriter::number(double value) {
>   before_value();
>   if (!std::isfinite(value)) {
>     out_ += "null";
>     return *this;
>   }
>   if (value == 0.0) value = 0.0;  // no "-0"
>   char buffer[40];
>   const auto end = std::to_chars(buffer, buffer + sizeof buffer, value).ptr;
>   out_.append(buffer, end);
>   return *this;
> }
>
> JsonWriter& JsonWriter::exact(double value) {
>   if (value == 0.0 && std::signbit(value)) {
>     before_value();
>     out_ += "-0";
>     return *this;
>   }
>   return number(value);
> }
>
> JsonWriter& JsonWriter::single(double value) {
>   before_value();
>   float narrow = static_cast<float>(value);
>   if (!std::isfinite(narrow)) {
>     out_ += "null";
>     return *this;
>   }
>   if (narrow == 0.0f) narrow = 0.0f;
>   char buffer[40];
>   const auto end = std::to_chars(buffer, buffer + sizeof buffer, narrow).ptr;
>   out_.append(buffer, end);
>   return *this;
> }
>
> JsonWriter& JsonWriter::integer(std::int64_t value) {
>   before_value();
>   out_ += std::to_string(value);
>   return *this;
> }
>
> JsonWriter& JsonWriter::count(std::uint64_t value) {
>   before_value();
>   out_ += std::to_string(value);
>   return *this;
> }
>
> JsonWriter& JsonWriter::flag(bool value) {
>   before_value();
>   out_ += value ? "true" : "false";
>   return *this;
> }
>
> JsonWriter& JsonWriter::null() {
>   before_value();
>   out_ += "null";
>   return *this;
> }
>
> std::string JsonWriter::take() {
>   std::string out = std::move(out_);
>   out += '\n';
>   out_.clear();
>   levels_.clear();
>   after_key_ = false;
>   return out;
> }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[JsonWriterbefore_value()]] - `contains` [EXTRACTED]
- [[JsonWriterbegin_array()]] - `contains` [EXTRACTED]
- [[JsonWriterbegin_object()]] - `contains` [EXTRACTED]
- [[JsonWriterclose()]] - `contains` [EXTRACTED]
- [[JsonWritercount()]] - `contains` [EXTRACTED]
- [[JsonWriterend_array()]] - `contains` [EXTRACTED]
- [[JsonWriterend_object()]] - `contains` [EXTRACTED]
- [[JsonWriterexact()]] - `contains` [EXTRACTED]
- [[JsonWriterflag()]] - `contains` [EXTRACTED]
- [[JsonWriterinteger()]] - `contains` [EXTRACTED]
- [[JsonWriterkey()]] - `contains` [EXTRACTED]
- [[JsonWriternull()]] - `contains` [EXTRACTED]
- [[JsonWriternumber()]] - `contains` [EXTRACTED]
- [[JsonWriterseparate()]] - `contains` [EXTRACTED]
- [[JsonWritersingle()]] - `contains` [EXTRACTED]
- [[JsonWritertake()]] - `contains` [EXTRACTED]
- [[JsonWritertext()]] - `contains` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[append_string()_1]] - `contains` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[json.h]] - `imports` [EXTRACTED]
- [[json_string()]] - `contains` [EXTRACTED]
- [[utf8_length()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping