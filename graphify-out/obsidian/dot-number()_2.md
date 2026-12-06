---
source_file: "src/core/json_value.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L361"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:361](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:361)

```cpp
  bool number(JsonValue& out) {
    const std::size_t start = at_;
    const auto digits = [&] {
      const std::size_t from = at_;
      while (more() && peek() >= '0' && peek() <= '9') {
        ++at_;
      }
      return at_ - from;
    };
    bool plain = true;
    if (peek() == '-') {
      plain = false;
      ++at_;
    }
    const std::size_t whole_at = at_;
    const std::size_t whole = digits();
    if (whole == 0) {
      return fail("a digit is expected");
    }
    if (whole > 1 && text_[whole_at] == '0') {
      at_ = whole_at;
      return fail("a number must not start with a zero that means nothing");
    }
    if (more() && peek() == '.') {
      plain = false;
      ++at_;
      if (digits() == 0) {
        return fail("a digit is expected after the decimal point");
      }
    }
    if (more() && (peek() == 'e' || peek() == 'E')) {
      plain = false;
      ++at_;
      if (more() && (peek() == '+' || peek() == '-')) {
        ++at_;
      }
      if (digits() == 0) {
        return fail("a digit is expected in the exponent");
      }
    }
    const char* const first = text_.data() + start;
    const char* const last = text_.data() + at_;
    out.type = JsonValue::Type::Number;
    const std::from_chars_result r = std::from_chars(first, last, out.number);
    if (r.ec != std::errc() || r.ptr != last || !std::isfinite(out.number)) {
      at_ = start;
      return fail("this number is outside what a float64 holds");
    }
    if (plain) {
      const std::from_chars_result c = std::from_chars(first, last, out.count);
      out.is_count = c.ec == std::errc() && c.ptr == last;
    }
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_2]] - `calls` [EXTRACTED]
- [[dot-more()]] - `calls` [EXTRACTED]
- [[dot-peek()_1]] - `calls` [EXTRACTED]
- [[dot-value()_1]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Parser]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names