---
source_file: "src/core/json_value.cpp"
type: "code"
community: "Expected Face Loops"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# Parser

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:21)

```cpp
class Parser {
 public:
  Parser(std::string_view text, const JsonLimits& limits, JsonError& error)
      : text_(text), limits_(limits), error_(error) {}

  bool document(JsonValue& out) {
    if (text_.size() > limits_.max_bytes) {
      return fail("the text is longer than " + std::to_string(limits_.max_bytes) + " bytes");
    }
    if (text_.substr(0, 3) == "\xEF\xBB\xBF") {
      at_ = 3;
    }
    skip_space();
    if (at_ == text_.size()) {
      return fail("the text is empty");
    }
    if (!value(out, 0)) {
      return false;
    }
    skip_space();
    if (at_ != text_.size()) {
      return fail("something follows the end of the document");
    }
    return true;
  }

 private:
  bool fail(std::string message) {
    if (error_.message.empty()) {
      error_.line = line_;
      error_.column = static_cast<std::uint32_t>(at_ - line_start_) + 1;
      error_.message = std::move(message);
    }
    return false;
  }

  bool more() const { return at_ < text_.size(); }
  char peek() const { return text_[at_]; }

  void skip_space() {
    while (more()) {
      const char c = peek();
      if (c == '\n') {
        ++line_;
        line_start_ = at_ + 1;
      } else if (c != ' ' && c != '\t' && c != '\r') {
        return;
      }
      ++at_;
    }
  }

  bool word(std::string_view expected) {
    if (text_.substr(at_, expected.size()) != expected) {
      return fail("this is not a JSON value");
    }
    at_ += expected.size();
    return true;
  }

  bool value(JsonValue& out, std::uint32_t depth) {
    out = JsonValue{};
    out.line = line_;
    if (!more()) {
      return fail("the text ends where a value is expected");
    }
    const char c = peek();
    if (c == '{') {
      return object(out, depth);
    }
    if (c == '[') {
      return array(out, depth);
    }
    if (c == '"') {
      out.type = JsonValue::Type::String;
      return string(out.text);
    }
    if (c == 't') {
      out.type = JsonValue::Type::Bool;
      out.flag = true;
```
*… 320 more lines: [src/core/json_value.cpp:21-420](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:21)*
<!-- context:end -->

## Connections
- [[dot-Parser()]] - `method` [EXTRACTED]
- [[dot-append_utf8()]] - `method` [EXTRACTED]
- [[dot-array()]] - `method` [EXTRACTED]
- [[dot-document()]] - `method` [EXTRACTED]
- [[dot-fail()_2]] - `method` [EXTRACTED]
- [[dot-hex4()]] - `method` [EXTRACTED]
- [[dot-more()]] - `method` [EXTRACTED]
- [[dot-number()_2]] - `method` [EXTRACTED]
- [[dot-object()]] - `method` [EXTRACTED]
- [[dot-peek()_1]] - `method` [EXTRACTED]
- [[dot-skip_space()_1]] - `method` [EXTRACTED]
- [[dot-string()]] - `method` [EXTRACTED]
- [[dot-utf8()]] - `method` [EXTRACTED]
- [[dot-value()_1]] - `method` [EXTRACTED]
- [[dot-word()]] - `method` [EXTRACTED]
- [[JsonError]] - `references` [EXTRACTED]
- [[JsonLimits]] - `references` [EXTRACTED]
- [[at_]] - `defines` [EXTRACTED]
- [[json_value.cpp]] - `contains` [EXTRACTED]
- [[line__1]] - `defines` [EXTRACTED]
- [[line_start__1]] - `defines` [EXTRACTED]
- [[size_t_14]] - `references` [EXTRACTED]
- [[string_view_27]] - `references` [EXTRACTED]
- [[text_]] - `defines` [EXTRACTED]
- [[uint32_t_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops