---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# Parser

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:95](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:95)

```cpp
class Parser {
 public:
  Parser(std::string_view bytes, ExchangeFile& file, Diagnostics& diags, JobContext& job,
         const ParseLimits& limits)
      : begin_(bytes.data()),
        p_(bytes.data()),
        end_(bytes.data() + bytes.size()),
        file_(file),
        diags_(diags),
        job_(job),
        limits_(limits) {}

  void run();

 private:
  enum class Mode { Header, Data };

  // --- the content cursor: p_ always stands on a content byte or at the end -----------------
  void settle() {
    while (p_ < end_ && is_ignored(static_cast<unsigned char>(*p_))) {
      if (*p_ == '\n') {
        ++line_;
        line_start_ = true;
      } else if (*p_ == '\r' && (p_ + 1 >= end_ || p_[1] != '\n')) {
        ++line_;
        line_start_ = true;
      }
      ++p_;
    }
  }
  bool at_end() const { return p_ >= end_; }
  char cur() const { return p_ < end_ ? *p_ : '\0'; }
  void bump() {
    prev_line_ = line_;
    line_start_ = false;
    ++p_;
    settle();
  }
  // The content byte after the current one, without moving.
  char peek() const {
    const char* q = p_ + 1;
    while (q < end_ && is_ignored(static_cast<unsigned char>(*q))) ++q;
    return q < end_ ? *q : '\0';
  }
  // True when the next content bytes spell `upper`, letters in either case. Moves nothing.
  bool looking_at(std::string_view upper) const {
    const char* q = p_;
    for (const char want : upper) {
      while (q < end_ && is_ignored(static_cast<unsigned char>(*q))) ++q;
      if (q >= end_ || to_upper(*q) != want) return false;
      ++q;
    }
    return true;
  }

  // --- diagnostics -------------------------------------------------------------------------
  bool fail(std::string message) {  // something unexpected stands at the cursor
    if (!failed_) {
      failed_ = true;
      error_ = std::move(message);
      error_line_ = line_;
    }
    return false;
  }
  bool fail_expected(std::string message) {  // something is missing after the last token
    if (!failed_) {
      failed_ = true;
      error_ = std::move(message);
      error_line_ = at_end() ? line_ : prev_line_;
    }
    return false;
  }
  bool fail_eof(std::string_view inside) {
    if (!failed_) {
      failed_ = true;
      eof_ = true;
      error_ = "the file ends inside " + std::string(inside);
      error_line_ = line_;
    }
    return false;
```
*… 72 more lines: [src/step/part21.cpp:95-246](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:95)*
<!-- context:end -->

## Connections
- [[dot-Parser()_1]] - `method` [EXTRACTED]
- [[dot-at_end()]] - `method` [EXTRACTED]
- [[dot-bump()]] - `method` [EXTRACTED]
- [[dot-cur()]] - `method` [EXTRACTED]
- [[dot-expect_semicolon()]] - `method` [EXTRACTED]
- [[dot-fail()]] - `method` [EXTRACTED]
- [[dot-fail_eof()]] - `method` [EXTRACTED]
- [[dot-fail_expected()]] - `method` [EXTRACTED]
- [[dot-intern()]] - `method` [EXTRACTED]
- [[dot-interpret_header()]] - `method` [EXTRACTED]
- [[dot-lenient()]] - `method` [EXTRACTED]
- [[dot-link()]] - `method` [EXTRACTED]
- [[dot-list_param()]] - `method` [EXTRACTED]
- [[dot-looking_at()]] - `method` [EXTRACTED]
- [[dot-looks_like_instance_start()]] - `method` [EXTRACTED]
- [[dot-parse_binary()]] - `method` [EXTRACTED]
- [[dot-parse_data_section()]] - `method` [EXTRACTED]
- [[dot-parse_enum()]] - `method` [EXTRACTED]
- [[dot-parse_header()]] - `method` [EXTRACTED]
- [[dot-parse_instance()]] - `method` [EXTRACTED]
- [[dot-parse_list_body()]] - `method` [EXTRACTED]
- [[dot-parse_number()]] - `method` [EXTRACTED]
- [[dot-parse_param()]] - `method` [EXTRACTED]
- [[dot-parse_record()]] - `method` [EXTRACTED]
- [[dot-parse_string()]] - `method` [EXTRACTED]
- [[dot-peek()]] - `method` [EXTRACTED]
- [[dot-push()]] - `method` [EXTRACTED]
- [[dot-read_keyword()]] - `method` [EXTRACTED]
- [[dot-read_uint()]] - `method` [EXTRACTED]
- [[dot-read_word()]] - `method` [EXTRACTED]
- [[dot-report_failure()]] - `method` [EXTRACTED]
- [[dot-resync()]] - `method` [EXTRACTED]
- [[dot-rollback()]] - `method` [EXTRACTED]
- [[dot-run()]] - `method` [EXTRACTED]
- [[dot-settle()]] - `method` [EXTRACTED]
- [[dot-shown()]] - `method` [EXTRACTED]
- [[dot-skip_comment()]] - `method` [EXTRACTED]
- [[dot-skip_section()]] - `method` [EXTRACTED]
- [[dot-skip_signature()]] - `method` [EXTRACTED]
- [[dot-skip_space()]] - `method` [EXTRACTED]
- [[dot-string_param()]] - `method` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]] - `implements` [INFERRED]
- [[Mode]] - `contains` [EXTRACTED]
- [[NameEq]] - `references` [EXTRACTED]
- [[NameHash]] - `references` [EXTRACTED]
- [[P1.2 exchange-file parser, tests first]] - `implements` [INFERRED]
- [[ParseLimits]] - `references` [EXTRACTED]
- [[Process P7 the exchange-file syntax follows a publicly hosted committee draft of the format's third edition]] - `rationale_for` [INFERRED]
- [[Value]] - `references` [EXTRACTED]
- [[begin_]] - `defines` [EXTRACTED]
- [[end_]] - `defines` [EXTRACTED]
- [[eof_]] - `defines` [EXTRACTED]
- [[error_]] - `defines` [EXTRACTED]
- [[error_line_]] - `defines` [EXTRACTED]
- [[failed_]] - `defines` [EXTRACTED]
- [[limits_]] - `defines` [EXTRACTED]
- [[line__1]] - `defines` [EXTRACTED]
- [[line_start__1]] - `defines` [EXTRACTED]
- [[name_index_]] - `defines` [EXTRACTED]
- [[p_]] - `defines` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]
- [[pending_line_]] - `defines` [EXTRACTED]
- [[pending_word_]] - `defines` [EXTRACTED]
- [[prev_line_]] - `defines` [EXTRACTED]
- [[stack_]] - `defines` [EXTRACTED]
- [[string_3]] - `references` [EXTRACTED]
- [[token_]] - `defines` [EXTRACTED]
- [[truncation_reported_]] - `defines` [EXTRACTED]
- [[uint32_t_3]] - `references` [EXTRACTED]
- [[unordered_map]] - `references` [EXTRACTED]
- [[vector_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names