---
source_file: "src/core/json_value.cpp"
type: "code"
community: "Community 184"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# json_value.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/core/json_value.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp) · 436 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-05 · `bd78b524d` · graph: the shape file, a graph saved as JSON and read back strictly

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (436 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/core/json_value.h"
>
> #include <charconv>
> #include <cmath>
> #include <system_error>
>
> namespace fg {
>
> const JsonValue* JsonValue::get(std::string_view name) const {
>   for (const auto& member : members) {
>     if (member.first == name) {
>       return &member.second;
>     }
>   }
>   return nullptr;
> }
>
> namespace {
>
> class Parser {
>  public:
>   Parser(std::string_view text, const JsonLimits& limits, JsonError& error)
>       : text_(text), limits_(limits), error_(error) {}
>
>   bool document(JsonValue& out) {
>     if (text_.size() > limits_.max_bytes) {
>       return fail("the text is longer than " + std::to_string(limits_.max_bytes) + " bytes");
>     }
>     if (text_.substr(0, 3) == "\xEF\xBB\xBF") {
>       at_ = 3;
>     }
>     skip_space();
>     if (at_ == text_.size()) {
>       return fail("the text is empty");
>     }
>     if (!value(out, 0)) {
>       return false;
>     }
>     skip_space();
>     if (at_ != text_.size()) {
>       return fail("something follows the end of the document");
>     }
>     return true;
>   }
>
>  private:
>   bool fail(std::string message) {
>     if (error_.message.empty()) {
>       error_.line = line_;
>       error_.column = static_cast<std::uint32_t>(at_ - line_start_) + 1;
>       error_.message = std::move(message);
>     }
>     return false;
>   }
>
>   bool more() const { return at_ < text_.size(); }
>   char peek() const { return text_[at_]; }
>
>   void skip_space() {
>     while (more()) {
>       const char c = peek();
>       if (c == '\n') {
>         ++line_;
>         line_start_ = at_ + 1;
>       } else if (c != ' ' && c != '\t' && c != '\r') {
>         return;
>       }
>       ++at_;
>     }
>   }
>
>   bool word(std::string_view expected) {
>     if (text_.substr(at_, expected.size()) != expected) {
>       return fail("this is not a JSON value");
>     }
>     at_ += expected.size();
>     return true;
>   }
>
>   bool value(JsonValue& out, std::uint32_t depth) {
>     out = JsonValue{};
>     out.line = line_;
>     if (!more()) {
>       return fail("the text ends where a value is expected");
>     }
>     const char c = peek();
>     if (c == '{') {
>       return object(out, depth);
>     }
>     if (c == '[') {
>       return array(out, depth);
>     }
>     if (c == '"') {
>       out.type = JsonValue::Type::String;
>       return string(out.text);
>     }
>     if (c == 't') {
>       out.type = JsonValue::Type::Bool;
>       out.flag = true;
>       return word("true");
>     }
>     if (c == 'f') {
>       out.type = JsonValue::Type::Bool;
>       return word("false");
>     }
>     if (c == 'n') {
>       return word("null");
>     }
>     if (c == '-' || (c >= '0' && c <= '9')) {
>       return number(out);
>     }
>     return fail("this is not a JSON value");
>   }
>
>   bool object(JsonValue& out, std::uint32_t depth) {
>     if (depth >= limits_.max_depth) {
>       return fail("more than " + std::to_string(limits_.max_depth) + " levels inside each other");
>     }
>     out.type = JsonValue::Type::Object;
>     ++at_;
>     skip_space();
>     if (more() && peek() == '}') {
>       ++at_;
>       return true;
>     }
>     for (;;) {
>       skip_space();
>       if (!more() || peek() != '"') {
>         return fail("a member name in quotes is expected");
>       }
>       std::string name;
>       if (!string(name)) {
>         return false;
>       }
>       if (out.get(name) != nullptr) {
>         return fail("the name \"" + name + "\" is used twice in one object");
>       }
>       skip_space();
>       if (!more() || peek() != ':') {
>         return fail("a colon is expected after the name \"" + name + "\"");
>       }
>       ++at_;
>       skip_space();
>       JsonValue member;
>       if (!value(member, depth + 1)) {
>         return false;
>       }
>       out.members.push_back(JsonMember{std::move(name), std::move(member)});
>       skip_space();
>       if (more() && peek() == ',') {
>         ++at_;
>         continue;
>       }
>       if (more() && peek() == '}') {
>         ++at_;
>         return true;
>       }
>       return fail(more() ? "a comma or a closing brace is expected"
>                          : "the text ends inside an object");
>     }
>   }
>
>   bool array(JsonValue& out, std::uint32_t depth) {
>     if (depth >= limits_.max_depth) {
>       return fail("more than " + std::to_string(limits_.max_depth) + " levels inside each other");
>     }
>     out.type = JsonValue::Type::Array;
>     ++at_;
>     skip_space();
>     if (more() && peek() == ']') {
>       ++at_;
>       return true;
>     }
>     for (;;) {
>       skip_space();
>       JsonValue item;
>       if (!value(item, depth + 1)) {
>         return false;
>       }
>       out.items.push_back(std::move(item));
>       skip_space();
>       if (more() && peek() == ',') {
>         ++at_;
>         continue;
>       }
>       if (more() && peek() == ']') {
>         ++at_;
>         return true;
>       }
>       return fail(more() ? "a comma or a closing bracket is expected"
>                          : "the text ends inside an array");
>     }
>   }
>
>   static void append_utf8(std::string& out, std::uint32_t code) {
>     if (code < 0x80) {
>       out += static_cast<char>(code);
>     } else if (code < 0x800) {
>       out += static_cast<char>(0xC0 | (code >> 6));
>       out += static_cast<char>(0x80 | (code & 0x3F));
>     } else if (code < 0x10000) {
>       out += static_cast<char>(0xE0 | (code >> 12));
>       out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
>       out += static_cast<char>(0x80 | (code & 0x3F));
>     } else {
>       out += static_cast<char>(0xF0 | (code >> 18));
>       out += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
>       out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
>       out += static_cast<char>(0x80 | (code & 0x3F));
>     }
>   }
>
>   bool hex4(std::uint32_t& out) {
>     if (text_.size() - at_ < 4) {
>       return fail("the text ends inside a \\u escape");
>     }
>     out = 0;
>     for (int i = 0; i < 4; ++i) {
>       const char c = text_[at_ + static_cast<std::size_t>(i)];
>       std::uint32_t digit = 0;
>       if (c >= '0' && c <= '9') {
>         digit = static_cast<std::uint32_t>(c - '0');
>       } else if (c >= 'a' && c <= 'f') {
>         digit = static_cast<std::uint32_t>(c - 'a') + 10;
>       } else if (c >= 'A' && c <= 'F') {
>         digit = static_cast<std::uint32_t>(c - 'A') + 10;
>       } else {
>         return fail("a \\u escape needs four hexadecimal digits");
>       }
>       out = out * 16 + digit;
>     }
>     at_ += 4;
>     return true;
>   }
>
>   // One character of a string that is not ASCII: checks that it is well-formed UTF-8 (no
>   // overlong form, no surrogate, nothing above U+10FFFF) and copies it.
>   bool utf8(std::string& out) {
>     const auto byte = [&](std::size_t i) { return static_cast<unsigned char>(text_[at_ + i]); };
>     const unsigned char lead = byte(0);
>     std::size_t length = 0;
>     std::uint32_t code = 0;
>     std::uint32_t least = 0;
>     if (lead >= 0xC2 && lead <= 0xDF) {
>       length = 2;
>       code = lead & 0x1FU;
>       least = 0x80;
>     } else if (lead >= 0xE0 && lead <= 0xEF) {
>       length = 3;
>       code = lead & 0x0FU;
>       least = 0x800;
>     } else if (lead >= 0xF0 && lead <= 0xF4) {
>       length = 4;
>       code = lead & 0x07U;
>       least = 0x10000;
>     } else {
>       return fail("the text is not valid UTF-8");
>     }
>     if (text_.size() - at_ < length) {
>       return fail("the text is not valid UTF-8");
>     }
>     for (std::size_t i = 1; i < length; ++i) {
>       if ((byte(i) & 0xC0U) != 0x80U) {
>         return fail("the text is not valid UTF-8");
>       }
>       code = (code << 6) | (byte(i) & 0x3FU);
>     }
>     if (code < least || code > 0x10FFFF || (code >= 0xD800 && code <= 0xDFFF)) {
>       return fail("the text is not valid UTF-8");
>     }
>     out.append(text_.substr(at_, length));
>     at_ += length;
>     return true;
>   }
>
>   bool string(std::string& out) {
>     ++at_;  // the opening quote
>     for (;;) {
>       if (!more()) {
>         return fail("the text ends inside a string");
>       }
>       const unsigned char c = static_cast<unsigned char>(peek());
>       if (c == '"') {
>         ++at_;
>         return true;
>       }
>       if (c < 0x20) {
>         return fail("a control character inside a string must be written as an escape");
>       }
>       if (c >= 0x80) {
>         if (!utf8(out)) {
>           return false;
>         }
>         continue;
>       }
>       if (c != '\\') {
>         out += static_cast<char>(c);
>         ++at_;
>         continue;
>       }
>       ++at_;
>       if (!more()) {
>         return fail("the text ends inside a string");
>       }
>       const char escape = peek();
>       ++at_;
>       switch (escape) {
>         case '"':
>         case '\\':
>         case '/':
>           out += escape;
>           break;
>         case 'b':
>           out += '\b';
>           break;
>         case 'f':
>           out += '\f';
>           break;
>         case 'n':
>           out += '\n';
>           break;
>         case 'r':
>           out += '\r';
>           break;
>         case 't':
>           out += '\t';
>           break;
>         case 'u': {
>           std::uint32_t code = 0;
>           if (!hex4(code)) {
>             return false;
>           }
>           if (code >= 0xDC00 && code <= 0xDFFF) {
>             return fail("a \\u escape holds the second half of a pair without the first");
>           }
>           if (code >= 0xD800 && code <= 0xDBFF) {
>             std::uint32_t low = 0;
>             if (text_.substr(at_, 2) != "\\u") {
>               return fail("a \\u escape holds the first half of a pair without the second");
>             }
>             at_ += 2;
>             if (!hex4(low)) {
>               return false;
>             }
>             if (low < 0xDC00 || low > 0xDFFF) {
>               return fail("a \\u escape holds the first half of a pair without the second");
>             }
>             code = 0x10000 + ((code - 0xD800) << 10) + (low - 0xDC00);
>           }
>           append_utf8(out, code);
>           break;
>         }
>         default:
>           --at_;
>           return fail("this escape is not one JSON has");
>       }
>     }
>   }
>
>   bool number(JsonValue& out) {
>     const std::size_t start = at_;
>     const auto digits = [&] {
>       const std::size_t from = at_;
>       while (more() && peek() >= '0' && peek() <= '9') {
>         ++at_;
>       }
>       return at_ - from;
>     };
>     bool plain = true;
>     if (peek() == '-') {
>       plain = false;
>       ++at_;
>     }
>     const std::size_t whole_at = at_;
>     const std::size_t whole = digits();
>     if (whole == 0) {
>       return fail("a digit is expected");
>     }
>     if (whole > 1 && text_[whole_at] == '0') {
>       at_ = whole_at;
>       return fail("a number must not start with a zero that means nothing");
>     }
>     if (more() && peek() == '.') {
>       plain = false;
>       ++at_;
>       if (digits() == 0) {
>         return fail("a digit is expected after the decimal point");
>       }
>     }
>     if (more() && (peek() == 'e' || peek() == 'E')) {
>       plain = false;
>       ++at_;
>       if (more() && (peek() == '+' || peek() == '-')) {
>         ++at_;
>       }
>       if (digits() == 0) {
>         return fail("a digit is expected in the exponent");
>       }
>     }
>     const char* const first = text_.data() + start;
>     const char* const last = text_.data() + at_;
>     out.type = JsonValue::Type::Number;
>     const std::from_chars_result r = std::from_chars(first, last, out.number);
>     if (r.ec != std::errc() || r.ptr != last || !std::isfinite(out.number)) {
>       at_ = start;
>       return fail("this number is outside what a float64 holds");
>     }
>     if (plain) {
>       const std::from_chars_result c = std::from_chars(first, last, out.count);
>       out.is_count = c.ec == std::errc() && c.ptr == last;
>     }
>     return true;
>   }
>
>   std::string_view text_;
>   const JsonLimits& limits_;
>   JsonError& error_;
>   std::size_t at_ = 0;
>   std::size_t line_start_ = 0;
>   std::uint32_t line_ = 1;
> };
>
> }  // namespace
>
> bool parse_json(std::string_view text, JsonValue& out, JsonError& error, const JsonLimits& limits) {
>   error = JsonError{};
>   Parser parser(text, limits, error);
>   if (parser.document(out)) {
>     return true;
>   }
>   out = JsonValue{};
>   return false;
> }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[JsonValueget()]] - `contains` [EXTRACTED]
- [[Parser]] - `contains` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[json_value.h]] - `imports` [EXTRACTED]
- [[parse_json()]] - `contains` [EXTRACTED]
- [[system_error]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184