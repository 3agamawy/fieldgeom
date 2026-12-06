---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# part21.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/step/part21.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp) · 1,313 lines

Recent commits:

- 2026-12-03 · `a617feb5` · P1.2: exchange-file parser

> [!abstract]- Full source (1,313 lines)
> ```cpp
> #include "fieldgeom/step/part21.h"
>
> #include <algorithm>
> #include <charconv>
> #include <cmath>
> #include <cstring>
> #include <system_error>
> #include <unordered_map>
>
> namespace fg::step {
>
> std::int64_t ExchangeFile::find(std::uint64_t id) const {
>   const auto it = std::lower_bound(id_index.begin(), id_index.end(), id,
>                                    [](const std::pair<std::uint64_t, std::uint32_t>& e,
>                                       std::uint64_t v) { return e.first < v; });
>   if (it == id_index.end() || it->first != id) return -1;
>   return it->second;
> }
>
> namespace {
>
> constexpr bool is_upper(char c) { return c >= 'A' && c <= 'Z'; }
> constexpr bool is_lower(char c) { return c >= 'a' && c <= 'z'; }
> constexpr bool is_digit(char c) { return c >= '0' && c <= '9'; }
> constexpr bool is_letter(char c) { return is_upper(c) || is_lower(c) || c == '_'; }
> constexpr char to_upper(char c) { return is_lower(c) ? static_cast<char>(c - 'a' + 'A') : c; }
> constexpr int hex_value(char c) {
>   if (is_digit(c)) return c - '0';
>   if (c >= 'A' && c <= 'F') return c - 'A' + 10;
>   if (c >= 'a' && c <= 'f') return c - 'a' + 10;
>   return -1;
> }
> // Bytes the format ignores wherever they stand: line breaks and the other control characters.
> constexpr bool is_ignored(unsigned char c) { return c < 0x20 || c == 0x7F; }
>
> struct NameHash {
>   using is_transparent = void;
>   std::size_t operator()(std::string_view s) const noexcept {
>     return std::hash<std::string_view>{}(s);
>   }
> };
> struct NameEq {
>   using is_transparent = void;
>   bool operator()(std::string_view a, std::string_view b) const noexcept { return a == b; }
> };
>
> void append_utf8(std::string& out, std::uint32_t cp) {
>   if (cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) cp = 0xFFFD;
>   if (cp < 0x80) {
>     out.push_back(static_cast<char>(cp));
>   } else if (cp < 0x800) {
>     out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
>     out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
>   } else if (cp < 0x10000) {
>     out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
>     out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
>     out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
>   } else {
>     out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
>     out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
>     out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
>     out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
>   }
> }
>
> // Length of the well-formed UTF-8 sequence at p, or 0 when there is none.
> std::size_t utf8_sequence(const char* p, const char* end) {
>   const auto b0 = static_cast<unsigned char>(p[0]);
>   std::size_t n = 0;
>   unsigned char lo = 0x80;
>   unsigned char hi = 0xBF;
>   if (b0 >= 0xC2 && b0 <= 0xDF) {
>     n = 2;
>   } else if (b0 >= 0xE0 && b0 <= 0xEF) {
>     n = 3;
>     if (b0 == 0xE0) lo = 0xA0;  // no overlong forms
>     if (b0 == 0xED) hi = 0x9F;  // no surrogates
>   } else if (b0 >= 0xF0 && b0 <= 0xF4) {
>     n = 4;
>     if (b0 == 0xF0) lo = 0x90;
>     if (b0 == 0xF4) hi = 0x8F;
>   } else {
>     return 0;
>   }
>   if (static_cast<std::size_t>(end - p) < n) return 0;
>   const auto b1 = static_cast<unsigned char>(p[1]);
>   if (b1 < lo || b1 > hi) return 0;
>   for (std::size_t i = 2; i < n; ++i) {
>     const auto b = static_cast<unsigned char>(p[i]);
>     if (b < 0x80 || b > 0xBF) return 0;
>   }
>   return n;
> }
>
> class Parser {
>  public:
>   Parser(std::string_view bytes, ExchangeFile& file, Diagnostics& diags, JobContext& job,
>          const ParseLimits& limits)
>       : begin_(bytes.data()),
>         p_(bytes.data()),
>         end_(bytes.data() + bytes.size()),
>         file_(file),
>         diags_(diags),
>         job_(job),
>         limits_(limits) {}
>
>   void run();
>
>  private:
>   enum class Mode { Header, Data };
>
>   // --- the content cursor: p_ always stands on a content byte or at the end -----------------
>   void settle() {
>     while (p_ < end_ && is_ignored(static_cast<unsigned char>(*p_))) {
>       if (*p_ == '\n') {
>         ++line_;
>         line_start_ = true;
>       } else if (*p_ == '\r' && (p_ + 1 >= end_ || p_[1] != '\n')) {
>         ++line_;
>         line_start_ = true;
>       }
>       ++p_;
>     }
>   }
>   bool at_end() const { return p_ >= end_; }
>   char cur() const { return p_ < end_ ? *p_ : '\0'; }
>   void bump() {
>     prev_line_ = line_;
>     line_start_ = false;
>     ++p_;
>     settle();
>   }
>   // The content byte after the current one, without moving.
>   char peek() const {
>     const char* q = p_ + 1;
>     while (q < end_ && is_ignored(static_cast<unsigned char>(*q))) ++q;
>     return q < end_ ? *q : '\0';
>   }
>   // True when the next content bytes spell `upper`, letters in either case. Moves nothing.
>   bool looking_at(std::string_view upper) const {
>     const char* q = p_;
>     for (const char want : upper) {
>       while (q < end_ && is_ignored(static_cast<unsigned char>(*q))) ++q;
>       if (q >= end_ || to_upper(*q) != want) return false;
>       ++q;
>     }
>     return true;
>   }
>
>   // --- diagnostics -------------------------------------------------------------------------
>   bool fail(std::string message) {  // something unexpected stands at the cursor
>     if (!failed_) {
>       failed_ = true;
>       error_ = std::move(message);
>       error_line_ = line_;
>     }
>     return false;
>   }
>   bool fail_expected(std::string message) {  // something is missing after the last token
>     if (!failed_) {
>       failed_ = true;
>       error_ = std::move(message);
>       error_line_ = at_end() ? line_ : prev_line_;
>     }
>     return false;
>   }
>   bool fail_eof(std::string_view inside) {
>     if (!failed_) {
>       failed_ = true;
>       eof_ = true;
>       error_ = "the file ends inside " + std::string(inside);
>       error_line_ = line_;
>     }
>     return false;
>   }
>   void lenient(std::string_view what, std::string message) {
>     diags_.add_once(Severity::Info, "step.lenient." + std::string(what), {}, line_,
>                     std::move(message), "read as if it were written in the standard form");
>   }
>   std::string shown(char c) const {
>     if (at_end()) return "the end of the file";
>     if (static_cast<unsigned char>(c) >= 0x80) return "a byte outside the basic character set";
>     return std::string("'") + c + "'";
>   }
>
>   // --- tokens ------------------------------------------------------------------------------
>   void skip_space();
>   bool skip_comment();
>   std::string read_word();
>   bool read_uint(std::uint64_t& out);
>   bool read_keyword(std::uint32_t& name);
>   std::uint32_t intern(std::string_view name);
>   bool parse_string();
>   bool parse_binary();
>   bool parse_enum();
>   bool parse_number();
>   bool parse_param(std::uint32_t depth);
>   bool parse_list_body(std::uint32_t depth, std::uint32_t& first, std::uint32_t& count);
>   void push(const Value& v) { stack_.push_back(v); }
>
>   // --- structure ---------------------------------------------------------------------------
>   bool parse_record();
>   bool parse_instance();
>   void parse_header();
>   void parse_data_section();
>   void skip_section(std::string_view name, std::uint32_t line);
>   void skip_signature(std::uint32_t line);
>   bool expect_semicolon(std::string_view after);
>   void resync(Mode mode);
>   bool looks_like_instance_start() const;
>   void report_failure(std::uint64_t id, std::uint32_t skipped_from);
>   void rollback(std::size_t records, std::size_t values, std::size_t text) {
>     file_.records.resize(records);
>     file_.values.resize(values);
>     file_.text.resize(text);
>     stack_.clear();
>   }
>   void link();
>   void interpret_header();
>   std::string string_param(const Record& r, std::size_t i) const;
>   std::vector<std::string> list_param(const Record& r, std::size_t i) const;
>
>   const char* begin_;
>   const char* p_;
>   const char* end_;
>   ExchangeFile& file_;
>   Diagnostics& diags_;
>   JobContext& job_;
>   ParseLimits limits_;
>
>   std::uint32_t line_ = 1;
>   std::uint32_t prev_line_ = 1;
>   bool line_start_ = true;
>
>   bool failed_ = false;
>   bool eof_ = false;
>   std::string error_;
>   std::uint32_t error_line_ = 0;
>   bool truncation_reported_ = false;
>
>   std::vector<Value> stack_;
>   std::string token_;
>   std::string pending_word_;
>   std::uint32_t pending_line_ = 0;
>   std::unordered_map<std::string, std::uint32_t, NameHash, NameEq> name_index_;
> };
>
> void Parser::skip_space() {
>   for (;;) {
>     const char c = cur();
>     if (c == ' ') {
>       bump();
>     } else if (c == '/' && peek() == '*') {
>       if (!skip_comment()) return;
>     } else if (c == '\\' && p_ + 2 < end_ && (p_[1] == 'N' || p_[1] == 'F') && p_[2] == '\\') {
>       // A print-control directive between tokens: no meaning for the data.
>       bump();
>       bump();
>       bump();
>     } else {
>       return;
>     }
>   }
> }
>
> // At "/*". Returns false when the comment never ends.
> bool Parser::skip_comment() {
>   const std::uint32_t start = line_;
>   bump();
>   bump();
>   while (!at_end()) {
>     if (cur() == '*') {
>       bump();
>       if (cur() == '/') {
>         bump();
>         return true;
>       }
>     } else {
>       bump();
>     }
>   }
>   fail_eof("a comment that begins on line " + std::to_string(start));
>   return false;
> }
>
> // A run of letters, digits, '_' and '-', in upper case: section keywords and the file markers.
> std::string Parser::read_word() {
>   std::string word;
>   while (is_letter(cur()) || is_digit(cur()) || cur() == '-') {
>     word.push_back(to_upper(cur()));
>     bump();
>   }
>   return word;
> }
>
> bool Parser::read_uint(std::uint64_t& out) {
>   if (!is_digit(cur())) return false;
>   std::uint64_t v = 0;
>   bool overflow = false;
>   while (is_digit(cur())) {
>     const auto d = static_cast<std::uint64_t>(cur() - '0');
>     if (v > (UINT64_MAX - d) / 10) overflow = true;
>     v = v * 10 + d;
>     bump();
>   }
>   if (overflow) return fail("an instance number is too large");
>   out = v;
>   return true;
> }
>
> std::uint32_t Parser::intern(std::string_view name) {
>   const auto it = name_index_.find(name);
>   if (it != name_index_.end()) return it->second;
>   const auto index = static_cast<std::uint32_t>(file_.names.size());
>   file_.names.emplace_back(name);
>   name_index_.emplace(std::string(name), index);
>   return index;
> }
>
> bool Parser::read_keyword(std::uint32_t& name) {
>   token_.clear();
>   if (cur() == '!') {
>     token_.push_back('!');
>     bump();
>   }
>   if (!is_letter(cur())) return fail("expected a type name and found " + shown(cur()));
>   bool lower = false;
>   while (is_letter(cur()) || is_digit(cur())) {
>     lower = lower || is_lower(cur());
>     token_.push_back(to_upper(cur()));
>     bump();
>   }
>   if (lower) lenient("lowercase", "a type name is written in lower case");
>   name = intern(token_);
>   return true;
> }
>
> // At the opening apostrophe. Pushes a String value.
> bool Parser::parse_string() {
>   const std::size_t start = file_.text.size();
>   std::string& out = file_.text;
>   char page = 'A';  // which ISO 8859 part the \S\ directive addresses
>   bump();
>   for (;;) {
>     if (at_end()) return fail_eof("a string");
>     const char c = cur();
>     if (c == '\'') {
>       bump();
>       if (cur() != '\'') break;  // the closing apostrophe
>       out.push_back('\'');
>       bump();
>     } else if (c == '\\') {
>       const char* q = p_ + 1;
>       const std::size_t left = static_cast<std::size_t>(end_ - q);
>       if (left >= 1 && q[0] == '\\') {
>         out.push_back('\\');
>         bump();
>         bump();
>       } else if (left >= 3 && q[0] == 'S' && q[1] == '\\') {
>         const auto shifted = static_cast<std::uint32_t>(static_cast<unsigned char>(q[2])) + 128;
>         if (page == 'A') {
>           append_utf8(out, shifted);
>         } else {
>           append_utf8(out, 0xFFFD);
>           diags_.add_once(Severity::Warning, "step.string_codepage", {}, line_,
>                           std::string("a string uses the character set ISO 8859-") +
>                               static_cast<char>('1' + (page - 'A')) + ", which is not converted",
>                           "each such character is replaced by a placeholder. Names can be "
>                           "affected, geometry cannot");
>         }
>         for (int i = 0; i < 4; ++i) bump();
>       } else if (left >= 3 && q[0] == 'P' && q[1] >= 'A' && q[1] <= 'I' && q[2] == '\\') {
>         page = q[1];
>         for (int i = 0; i < 4; ++i) bump();
>       } else if (left >= 4 && q[0] == 'X' && q[1] == '\\' && hex_value(q[2]) >= 0 &&
>                  hex_value(q[3]) >= 0) {
>         append_utf8(out, static_cast<std::uint32_t>(hex_value(q[2]) * 16 + hex_value(q[3])));
>         for (int i = 0; i < 5; ++i) bump();
>       } else if (left >= 3 && q[0] == 'X' && (q[1] == '2' || q[1] == '4') && q[2] == '\\') {
>         const int digits = q[1] == '2' ? 4 : 8;
>         for (int i = 0; i < 4; ++i) bump();
>         std::uint32_t high = 0;  // a pending first half of a surrogate pair
>         for (;;) {
>           if (at_end()) return fail_eof("a string");
>           if (cur() == '\\') break;
>           std::uint32_t cp = 0;
>           int n = 0;
>           while (n < digits && hex_value(cur()) >= 0) {
>             cp = cp * 16 + static_cast<std::uint32_t>(hex_value(cur()));
>             bump();
>             ++n;
>           }
>           if (n != digits) {
>             lenient("escape", "a string has a malformed \\X2\\ or \\X4\\ sequence");
>             break;
>           }
>           const bool low_half = digits == 4 && cp >= 0xDC00 && cp <= 0xDFFF;
>           if (high != 0 && !low_half) append_utf8(out, 0xFFFD);  // a first half left alone
>           if (digits == 4 && cp >= 0xD800 && cp <= 0xDBFF) {
>             high = cp;
>             continue;
>           }
>           if (low_half && high != 0) cp = 0x10000 + ((high - 0xD800) << 10) + (cp - 0xDC00);
>           high = 0;
>           append_utf8(out, cp);
>         }
>         if (high != 0) append_utf8(out, 0xFFFD);
>         // The terminator is \X0\ .
>         if (cur() == '\\' && static_cast<std::size_t>(end_ - p_) >= 4 && p_[1] == 'X' &&
>             p_[2] == '0' && p_[3] == '\\') {
>           for (int i = 0; i < 4; ++i) bump();
>         }
>       } else if (left >= 2 && (q[0] == 'N' || q[0] == 'F') && q[1] == '\\') {
>         for (int i = 0; i < 3; ++i) bump();  // print control: not part of the text
>       } else {
>         lenient("escape", "a string has a backslash that begins no known sequence");
>         out.push_back('\\');
>         bump();
>       }
>     } else if (static_cast<unsigned char>(c) >= 0x80) {
>       const std::size_t n = utf8_sequence(p_, end_);
>       if (n != 0) {
>         out.append(p_, n);
>         for (std::size_t i = 0; i < n; ++i) bump();
>       } else {
>         lenient("latin1", "a string has bytes that are not UTF-8");
>         append_utf8(out, static_cast<unsigned char>(c));  // read as ISO 8859-1
>         bump();
>       }
>     } else {
>       out.push_back(c);
>       bump();
>     }
>   }
>   Value v;
>   v.kind = ValueKind::String;
>   v.span.first = static_cast<std::uint32_t>(start);
>   v.span.count = static_cast<std::uint32_t>(out.size() - start);
>   push(v);
>   return true;
> }
>
> // At the opening quotation mark. Pushes a Binary value holding the characters as written.
> bool Parser::parse_binary() {
>   const std::size_t start = file_.text.size();
>   bump();
>   for (;;) {
>     if (at_end()) return fail_eof("a binary value");
>     const char c = cur();
>     if (c == '"') {
>       bump();
>       break;
>     }
>     if (hex_value(c) < 0) return fail("a binary value may hold only hexadecimal digits");
>     file_.text.push_back(to_upper(c));
>     bump();
>   }
>   Value v;
>   v.kind = ValueKind::Binary;
>   v.span.first = static_cast<std::uint32_t>(start);
>   v.span.count = static_cast<std::uint32_t>(file_.text.size() - start);
>   push(v);
>   return true;
> }
>
> // At the opening full stop. Pushes an Enum value.
> bool Parser::parse_enum() {
>   bump();
>   token_.clear();
>   bool lower = false;
>   while (is_letter(cur()) || is_digit(cur())) {
>     lower = lower || is_lower(cur());
>     token_.push_back(to_upper(cur()));
>     bump();
>   }
>   if (token_.empty()) return fail("expected an enumeration name after '.'");
>   if (cur() != '.') return fail_expected("an enumeration value must end with '.'");
>   bump();
>   if (lower) lenient("lowercase", "an enumeration value is written in lower case");
>   Value v;
>   v.kind = ValueKind::Enum;
>   v.aux = intern(token_);
>   push(v);
>   return true;
> }
>
> // At a sign, a digit, or a full stop that a digit follows. Pushes an Integer or a Real.
> bool Parser::parse_number() {
>   token_.clear();
>   if (cur() == '+') {
>     bump();  // from_chars takes no leading plus sign
>   } else if (cur() == '-') {
>     token_.push_back('-');
>     bump();
>   }
>   std::size_t int_digits = 0;
>   while (is_digit(cur())) {
>     token_.push_back(cur());
>     bump();
>     ++int_digits;
>   }
>   bool real = false;
>   bool negative_exponent = false;
>   if (cur() == '.') {
>     real = true;
>     token_.push_back('.');
>     bump();
>     std::size_t frac_digits = 0;
>     while (is_digit(cur())) {
>       token_.push_back(cur());
>       bump();
>       ++frac_digits;
>     }
>     if (int_digits == 0 && frac_digits == 0) return fail("a number has no digits");
>     if (int_digits == 0) lenient("number", "a real number has no digit before its decimal point");
>   } else if (int_digits == 0) {
>     return fail("expected digits after the sign");
>   }
>   if (cur() == 'E' || cur() == 'e') {
>     if (cur() == 'e') lenient("number", "a real number has a lower-case exponent mark");
>     if (!real) lenient("number", "a real number has an exponent and no decimal point");
>     real = true;
>     token_.push_back('E');
>     bump();
>     if (cur() == '+' || cur() == '-') {
>       negative_exponent = cur() == '-';
>       token_.push_back(cur());
>       bump();
>     }
>     if (!is_digit(cur())) return fail("the exponent of a number has no digits");
>     while (is_digit(cur())) {
>       token_.push_back(cur());
>       bump();
>     }
>   }
>   Value v;
>   const char* first = token_.data();
>   const char* last = token_.data() + token_.size();
>   if (real) {
>     double d = 0.0;
>     const auto r = std::from_chars(first, last, d);
>     if (r.ec == std::errc::result_out_of_range) {
>       // Too small to represent is zero. Too large is an error.
>       if (!negative_exponent) return fail("a real number is too large to represent");
>       d = token_[0] == '-' ? -0.0 : 0.0;
>     } else if (r.ec != std::errc() || r.ptr != last) {
>       return fail("a number is malformed");
>     }
>     v.kind = ValueKind::Real;
>     v.real = d;
>   } else {
>     std::int64_t i = 0;
>     const auto r = std::from_chars(first, last, i);
>     if (r.ec == std::errc::result_out_of_range) return fail("an integer is too large to represent");
>     if (r.ec != std::errc() || r.ptr != last) return fail("a number is malformed");
>     v.kind = ValueKind::Integer;
>     v.integer = i;
>   }
>   push(v);
>   return true;
> }
>
> // Parses one parameter and pushes exactly one value.
> bool Parser::parse_param(std::uint32_t depth) {
>   const char c = cur();
>   Value v;
>   switch (c) {
>     case '$':
>       bump();
>       push(v);
>       return true;
>     case '*':
>       bump();
>       v.kind = ValueKind::Derived;
>       push(v);
>       return true;
>     case '\'':
>       return parse_string();
>     case '"':
>       return parse_binary();
>     case '(': {
>       if (depth >= limits_.max_nesting) {
>         return fail("lists are nested more than " + std::to_string(limits_.max_nesting) + " deep");
>       }
>       bump();
>       std::uint32_t first = 0;
>       std::uint32_t count = 0;
>       if (!parse_list_body(depth + 1, first, count)) return false;
>       v.kind = ValueKind::List;
>       v.span.first = first;
>       v.span.count = count;
>       push(v);
>       return true;
>     }
>     case '#':
>       if (is_digit(peek())) {
>         bump();
>         std::uint64_t id = 0;
>         if (!read_uint(id)) return false;
>         v.kind = ValueKind::Ref;
>         v.ref = id;
>         push(v);
>         return true;
>       }
>       [[fallthrough]];
>     case '@':
>     case '<': {
>       // Value instance names, constant names and resource references of the third edition.
>       const std::size_t start = file_.text.size();
>       const bool resource = c == '<';
>       file_.text.push_back(c);
>       bump();
>       while (!at_end() && (resource ? cur() != '>' : (is_letter(cur()) || is_digit(cur())))) {
>         file_.text.push_back(cur());
>         bump();
>       }
>       if (resource) {
>         if (at_end()) return fail_eof("a resource reference");
>         file_.text.push_back('>');
>         bump();
>       }
>       if (file_.text.size() - start < 2) return fail("expected a name after " + shown(c));
>       v.kind = ValueKind::Other;
>       v.span.first = static_cast<std::uint32_t>(start);
>       v.span.count = static_cast<std::uint32_t>(file_.text.size() - start);
>       push(v);
>       return true;
>     }
>     case '.':
>       if (is_digit(peek())) return parse_number();
>       return parse_enum();
>     default:
>       break;
>   }
>   if (c == '+' || c == '-' || is_digit(c)) return parse_number();
>   if (is_letter(c) || c == '!') {
>     std::uint32_t name = 0;
>     if (!read_keyword(name)) return false;
>     skip_space();
>     if (cur() != '(') return fail_expected("expected '(' after the type name of a typed value");
>     bump();
>     skip_space();
>     if (depth >= limits_.max_nesting) {
>       return fail("lists are nested more than " + std::to_string(limits_.max_nesting) + " deep");
>     }
>     if (!parse_param(depth + 1)) return false;
>     skip_space();
>     if (cur() != ')') return fail_expected("expected ')' to close a typed value");
>     bump();
>     const Value inner = stack_.back();
>     stack_.pop_back();
>     v.kind = ValueKind::Typed;
>     v.aux = name;
>     v.span.first = static_cast<std::uint32_t>(file_.values.size());
>     v.span.count = 1;
>     file_.values.push_back(inner);
>     push(v);
>     return true;
>   }
>   if (at_end()) return fail_eof("a parameter list");
>   return fail("expected a value and found " + shown(c));
> }
>
> // After '('. Parses up to and including the matching ')'. The elements end up next to each
> // other in file_.values.
> bool Parser::parse_list_body(std::uint32_t depth, std::uint32_t& first, std::uint32_t& count) {
>   const std::size_t base = stack_.size();
>   skip_space();
>   if (cur() == ')') {
>     bump();
>   } else {
>     for (;;) {
>       if (!parse_param(depth)) return false;
>       skip_space();
>       if (cur() == ',') {
>         bump();
>         skip_space();
>       } else if (cur() == ')') {
>         bump();
>         break;
>       } else if (at_end()) {
>         return fail_eof("a parameter list");
>       } else {
>         return fail("expected ',' or ')' and found " + shown(cur()));
>       }
>     }
>   }
>   first = static_cast<std::uint32_t>(file_.values.size());
>   count = static_cast<std::uint32_t>(stack_.size() - base);
>   file_.values.insert(file_.values.end(), stack_.begin() + static_cast<std::ptrdiff_t>(base),
>                       stack_.end());
>   stack_.resize(base);
>   return true;
> }
>
> bool Parser::parse_record() {
>   std::uint32_t name = 0;
>   if (!read_keyword(name)) return false;
>   skip_space();
>   if (cur() != '(') {
>     if (at_end()) return fail_eof("an instance");
>     return fail_expected("expected '(' after the type name");
>   }
>   bump();
>   Record r;
>   r.type = name;
>   if (!parse_list_body(0, r.first, r.count)) return false;
>   file_.records.push_back(r);
>   return true;
> }
>
> // At '#'. Appends one instance, or fails without leaving anything behind.
> bool Parser::parse_instance() {
>   Instance inst;
>   inst.line = line_;
>   inst.first_record = static_cast<std::uint32_t>(file_.records.size());
>   bump();
>   if (!is_digit(cur())) return fail("an instance name must be '#' followed by digits");
>   if (!read_uint(inst.id)) return false;
>   skip_space();
>   if (cur() != '=') {
>     if (at_end()) return fail_eof("an instance");
>     return fail_expected("expected '=' after the instance name");
>   }
>   bump();
>   skip_space();
>   if (cur() == '(') {
>     inst.complex = true;
>     bump();
>     skip_space();
>     while (cur() != ')') {
>       if (at_end()) return fail_eof("an instance");
>       if (!parse_record()) return false;
>       skip_space();
>     }
>     bump();
>     if (file_.records.size() == inst.first_record) {
>       return fail("a complex instance needs at least one record");
>     }
>   } else if (is_letter(cur()) || cur() == '!') {
>     if (!parse_record()) return false;
>   } else if (at_end()) {
>     return fail_eof("an instance");
>   } else if (cur() == '&') {
>     return fail("the SCOPE construct of the format's first edition is not supported");
>   } else {
>     return fail("expected a type name and found " + shown(cur()));
>   }
>   skip_space();
>   if (cur() != ';') {
>     if (at_end()) return fail_eof("an instance");
>     return fail_expected("expected ';' at the end of the instance");
>   }
>   bump();
>   inst.record_count = static_cast<std::uint32_t>(file_.records.size() - inst.first_record);
>   file_.instances.push_back(inst);
>   return true;
> }
>
> bool Parser::looks_like_instance_start() const {
>   const char* q = p_;
>   if (q >= end_ || *q != '#') return false;
>   ++q;
>   const char* digits = q;
>   while (q < end_ && (is_digit(*q) || is_ignored(static_cast<unsigned char>(*q)))) ++q;
>   if (q == digits) return false;
>   while (q < end_ && (*q == ' ' || is_ignored(static_cast<unsigned char>(*q)))) ++q;
>   return q < end_ && *q == '=';
> }
>
> // Skips the rest of a damaged instance. Stops in front of the next thing that looks like the
> // start of an instance, or after the next ';' that such a start or a section keyword follows.
> void Parser::resync(Mode mode) {
>   bool in_string = false;
>   while (!at_end()) {
>     const char c = cur();
>     // "#12 =" at the start of a line begins an instance even when an unclosed string makes the
>     // rest look quoted. Elsewhere it does so outside strings only.
>     if (c == '#' && (line_start_ || !in_string) && looks_like_instance_start()) return;
>     if (in_string) {
>       if (c == '\'') in_string = false;
>       bump();
>     } else if (c == '\'') {
>       in_string = true;
>       bump();
>     } else if (c == '/' && peek() == '*') {
>       const bool failed = failed_;
>       if (!skip_comment()) {
>         failed_ = failed;  // the end of the file inside a comment, while skipping anyway
>         return;
>       }
>     } else if (c == ';') {
>       bump();
>       skip_space();
>       const char n = cur();
>       if (at_end() || n == '#') return;
>       if (mode == Mode::Header && (is_letter(n) || n == '!')) return;
>       if (mode == Mode::Data && (n == 'E' || n == 'e')) return;  // ENDSEC, END-ISO-10303-21
>     } else {
>       bump();
>     }
>   }
> }
>
> void Parser::report_failure(std::uint64_t id, std::uint32_t skipped_from) {
>   SourceRef where;
>   where.entity_id = id;
>   std::string effect;
>   if (eof_) {
>     effect = "everything before this point was read";
>     truncation_reported_ = true;
>   } else {
>     const std::uint32_t to = at_end() ? line_ : (line_start_ ? line_ - 1 : line_);
>     effect = "this instance is not read";
>     if (to > skipped_from) {
>       effect =
>           "lines " + std::to_string(skipped_from) + " to " + std::to_string(to) + " are not read";
>     }
>     effect += ". Anything that refers to a skipped instance is reported as unusable";
>   }
>   diags_.add(Severity::Error, eof_ ? "step.truncated" : "step.syntax", where, error_line_, error_,
>              effect);
>   failed_ = false;
>   eof_ = false;
>   error_.clear();
> }
>
> bool Parser::expect_semicolon(std::string_view after) {
>   skip_space();
>   if (cur() == ';') {
>     bump();
>     return true;
>   }
>   if (!truncation_reported_) {
>     diags_.add(Severity::Error, at_end() ? "step.truncated" : "step.syntax", {},
>                at_end() ? line_ : prev_line_, "expected ';' after " + std::string(after),
>                "reading continues");
>     if (at_end()) truncation_reported_ = true;
>   }
>   return false;
> }
>
> void Parser::parse_header() {
>   for (;;) {
>     skip_space();
>     if (failed_) {  // the file ended inside a comment
>       report_failure(0, line_);
>       return;
>     }
>     if (at_end()) return;
>     const std::uint32_t line = line_;
>     if (!is_letter(cur()) && cur() != '!') {
>       fail("expected a header entity and found " + shown(cur()));
>       bump();
>       resync(Mode::Header);
>       report_failure(0, line);
>       continue;
>     }
>     // Look at the word without consuming a section keyword that belongs to the caller.
>     const char* save_p = p_;
>     const std::uint32_t save_line = line_;
>     const std::string word = read_word();
>     if (word == "ENDSEC") {
>       expect_semicolon("ENDSEC");
>       return;
>     }
>     if (word == "DATA" || word == "END-ISO-10303-21" || word == "ANCHOR" || word == "REFERENCE") {
>       diags_.add(Severity::Error, "step.syntax", {}, line,
>                  "the header section is not closed by ENDSEC", "reading continues");
>       pending_word_ = word;
>       pending_line_ = line;
>       return;
>     }
>     p_ = save_p;
>     line_ = save_line;
>     const std::size_t rec0 = file_.records.size();
>     const std::size_t val0 = file_.values.size();
>     const std::size_t text0 = file_.text.size();
>     bool ok = parse_record();
>     if (ok) {
>       skip_space();
>       if (cur() == ';') {
>         bump();
>       } else {
>         ok = at_end() ? fail_eof("the header section")
>                       : fail_expected("expected ';' at the end of the header entity");
>       }
>     }
>     if (ok) {
>       file_.header_records.push_back(file_.records.back());
>       file_.records.pop_back();
>     } else {
>       const bool eof = eof_;
>       rollback(rec0, val0, text0);
>       if (!eof) resync(Mode::Header);
>       report_failure(0, line);
>       if (eof) return;
>     }
>   }
> }
>
> void Parser::parse_data_section() {
>   skip_space();
>   if (cur() == '(') {  // the third edition allows DATA('name', ('schema'));
>     const std::size_t val0 = file_.values.size();
>     const std::size_t text0 = file_.text.size();
>     const std::uint32_t line = line_;
>     bump();
>     std::uint32_t first = 0;
>     std::uint32_t count = 0;
>     if (!parse_list_body(0, first, count)) {
>       const bool eof = eof_;
>       rollback(file_.records.size(), val0, text0);
>       if (!eof) resync(Mode::Data);
>       report_failure(0, line);
>       if (eof) return;
>     } else {
>       expect_semicolon("DATA(...)");
>     }
>   } else {
>     expect_semicolon("DATA");
>   }
>   ++file_.data_sections;
>   const std::size_t total = static_cast<std::size_t>(end_ - begin_);
>   for (;;) {
>     skip_space();
>     if (failed_) {
>       report_failure(0, line_);
>       return;
>     }
>     if (at_end()) return;
>     const std::uint32_t line = line_;
>     if (cur() == '#') {
>       const std::size_t rec0 = file_.records.size();
>       const std::size_t val0 = file_.values.size();
>       const std::size_t text0 = file_.text.size();
>       const char* start = p_;
>       if (!parse_instance()) {
>         // Read the id again for the report: parse_instance may have failed before or after it.
>         std::uint64_t id = 0;
>         for (const char* q = start + 1; q < end_ && is_digit(*q); ++q) {
>           const auto d = static_cast<std::uint64_t>(*q - '0');
>           if (id > (UINT64_MAX - d) / 10) {
>             id = 0;  // not a usable number
>             break;
>           }
>           id = id * 10 + d;
>         }
>         const bool eof = eof_;
>         rollback(rec0, val0, text0);
>         if (!eof) {
>           if (p_ == start) bump();  // always move forward
>           resync(Mode::Data);
>         }
>         report_failure(id, line);
>         if (eof) return;
>       }
>       if ((file_.instances.size() & 0x1FFF) == 0) {
>         if (job_.cancelled()) {
>           file_.cancelled = true;
>           return;
>         }
>         job_.report(
>             "reading the file",
>             total == 0 ? 1.0 : static_cast<double>(p_ - begin_) / static_cast<double>(total));
>       }
>       continue;
>     }
>     if (is_letter(cur())) {
>       const std::string word = read_word();
>       if (word == "ENDSEC") {
>         expect_semicolon("ENDSEC");
>         return;
>       }
>       if (word == "END-ISO-10303-21" || word == "DATA" || word == "HEADER") {
>         diags_.add(Severity::Error, "step.syntax", {}, line,
>                    "a data section is not closed by ENDSEC", "reading continues");
>         pending_word_ = word;
>         pending_line_ = line;
>         return;
>       }
>       fail("expected an instance and found the word " + word);
>       error_line_ = line;
>     } else {
>       fail("expected an instance and found " + shown(cur()));
>       bump();
>     }
>     resync(Mode::Data);
>     report_failure(0, line);
>   }
> }
>
> // Skips a section that is recognized and not interpreted, up to and including its ENDSEC.
> void Parser::skip_section(std::string_view name, std::uint32_t line) {
>   diags_.add(Severity::Info, "step.section_skipped", {}, line,
>              "the file has a section named " + std::string(name) + ", which is not interpreted",
>              "nothing in it is used. Geometry is never stored there");
>   while (!at_end()) {
>     const char c = cur();
>     if (c == '\'') {
>       bump();
>       while (!at_end() && cur() != '\'') bump();
>       if (!at_end()) bump();
>     } else if (c == '<') {
>       while (!at_end() && cur() != '>') bump();
>     } else if (is_letter(c)) {
>       if (read_word() == "ENDSEC") {
>         expect_semicolon("ENDSEC");
>         return;
>       }
>     } else {
>       bump();
>     }
>   }
> }
>
> // A signature section stands after the closing marker: the word SIGNATURE (already consumed),
> // base64 text, ENDSEC and a semicolon. Line breaks carry no meaning, so the base64 text may run
> // into the words around it. The section ends at the first ENDSEC that a semicolon follows, which
> // base64 text cannot contain.
> void Parser::skip_signature(std::uint32_t line) {
>   diags_.add(Severity::Info, "step.section_skipped", {}, line,
>              "the file has a section named SIGNATURE, which is not interpreted",
>              "the signature is not checked");
>   while (!at_end()) {
>     if (looking_at("ENDSEC")) {
>       for (int i = 0; i < 6; ++i) bump();
>       skip_space();
>       if (cur() == ';') {
>         bump();
>         return;
>       }
>     } else {
>       bump();
>     }
>   }
> }
>
> void Parser::run() {
>   settle();
>   if (end_ - p_ >= 3 && static_cast<unsigned char>(p_[0]) == 0xEF &&
>       static_cast<unsigned char>(p_[1]) == 0xBB && static_cast<unsigned char>(p_[2]) == 0xBF) {
>     lenient("bom", "the file begins with a byte order mark");
>     p_ += 3;
>     settle();
>   }
>   skip_space();
>   if (read_word() != "ISO-10303-21") {
>     diags_.add(Severity::Error, "step.not_step", {}, 1, "the file does not begin with ISO-10303-21",
>                "it is not read as a STEP file");
>     file_.lines = line_;
>     return;
>   }
>   file_.is_step = true;
>   expect_semicolon("ISO-10303-21");
>   bool seen_header = false;
>   for (;;) {
>     std::string word;
>     std::uint32_t line = 0;
>     if (!pending_word_.empty()) {
>       word = std::move(pending_word_);
>       pending_word_.clear();
>       line = pending_line_;
>     } else {
>       skip_space();
>       if (failed_) report_failure(0, line_);
>       if (at_end()) break;
>       line = line_;
>       word = read_word();
>       if (word.empty()) {
>         diags_.add(Severity::Error, "step.syntax", {}, line,
>                    "expected a section and found " + shown(cur()), "the character is skipped");
>         bump();
>         continue;
>       }
>     }
>     if (word == "HEADER") {
>       expect_semicolon("HEADER");
>       parse_header();
>       seen_header = true;
>     } else if (word == "DATA") {
>       parse_data_section();
>     } else if (word == "ANCHOR" || word == "REFERENCE") {
>       skip_section(word, line);
>     } else if (word == "END-ISO-10303-21") {
>       expect_semicolon("END-ISO-10303-21");
>       file_.complete = true;
>       break;
>     } else {
>       diags_.add(Severity::Error, "step.syntax", {}, line,
>                  "expected a section and found the word " + word, "the word is skipped");
>     }
>     if (file_.cancelled) break;
>   }
>   if (file_.complete) {
>     for (;;) {
>       skip_space();
>       if (at_end() && !failed_) break;
>       const std::uint32_t line = line_;
>       if (!failed_ && looking_at("SIGNATURE")) {
>         for (int i = 0; i < 9; ++i) bump();
>         skip_signature(line);
>         continue;
>       }
>       // Anything else, including a comment that never ends.
>       failed_ = false;
>       eof_ = false;
>       error_.clear();
>       diags_.add(Severity::Warning, "step.trailing_data", {}, line,
>                  "there is text after END-ISO-10303-21", "it is not read");
>       break;
>     }
>   } else if (!file_.cancelled && !truncation_reported_) {
>     diags_.add(Severity::Error, "step.truncated", {}, line_,
>                "the file ends before END-ISO-10303-21", "everything before this point was read");
>   }
>   if (!seen_header && !file_.cancelled) {
>     diags_.add(Severity::Warning, "step.header", {}, 1, "the file has no header section",
>                "the schema and the writing system are unknown");
>   }
>   file_.lines = line_;
>   link();
>   interpret_header();
> }
>
> // Builds the id index, reports ids defined twice, and resolves every reference.
> void Parser::link() {
>   auto& index = file_.id_index;
>   index.reserve(file_.instances.size());
>   for (std::size_t i = 0; i < file_.instances.size(); ++i) {
>     index.emplace_back(file_.instances[i].id, static_cast<std::uint32_t>(i));
>   }
>   // Pairs are ordered by id and then by position, so the first definition of an id comes first.
>   if (!std::is_sorted(index.begin(), index.end())) std::sort(index.begin(), index.end());
>   std::size_t out = 0;
>   for (std::size_t i = 0; i < index.size(); ++i) {
>     if (out > 0 && index[out - 1].first == index[i].first) {
>       const Instance& dup = file_.instances[index[i].second];
>       SourceRef where;
>       where.entity_id = dup.id;
>       diags_.add(Severity::Error, "step.duplicate_id", where, dup.line,
>                  "the instance name #" + std::to_string(dup.id) + " is defined a second time",
>                  "references to it use the first definition. This second one is not used");
>       continue;
>     }
>     index[out++] = index[i];
>   }
>   index.resize(out);
>   std::uint64_t undefined = 0;
>   std::uint64_t first_undefined = 0;
>   for (Value& v : file_.values) {
>     if (v.kind != ValueKind::Ref) continue;
>     const std::int64_t target = file_.find(v.ref);
>     v.aux = target < 0 ? 0 : static_cast<std::uint32_t>(target) + 1;
>     if (target < 0 && undefined++ == 0) first_undefined = v.ref;
>   }
>   if (undefined != 0) {
>     diags_.add(Severity::Info, "step.undefined_references", {}, 0,
>                std::to_string(undefined) +
>                    " reference(s) name an instance that the file does not define, the first "
>                    "being #" +
>                    std::to_string(first_undefined),
>                "each one that the reader needs is reported again where it is used");
>   }
> }
>
> std::string Parser::string_param(const Record& r, std::size_t i) const {
>   const auto params = file_.params(r);
>   if (i >= params.size() || params[i].kind != ValueKind::String) return {};
>   return std::string(file_.string(params[i]));
> }
>
> std::vector<std::string> Parser::list_param(const Record& r, std::size_t i) const {
>   std::vector<std::string> out;
>   const auto params = file_.params(r);
>   if (i >= params.size()) return out;
>   for (const Value& v : file_.items(params[i])) {
>     if (v.kind == ValueKind::String) out.emplace_back(file_.string(v));
>   }
>   return out;
> }
>
> void Parser::interpret_header() {
>   bool has_schema = false;
>   for (const Record& r : file_.header_records) {
>     const std::string_view name = file_.type_name(r);
>     Header& h = file_.header;
>     if (name == "FILE_DESCRIPTION") {
>       h.description = list_param(r, 0);
>       h.implementation_level = string_param(r, 1);
>     } else if (name == "FILE_NAME") {
>       h.name = string_param(r, 0);
>       h.time_stamp = string_param(r, 1);
>       h.author = list_param(r, 2);
>       h.organization = list_param(r, 3);
>       h.preprocessor_version = string_param(r, 4);
>       h.originating_system = string_param(r, 5);
>       h.authorization = string_param(r, 6);
>     } else if (name == "FILE_SCHEMA") {
>       h.schemas = list_param(r, 0);
>       has_schema = !h.schemas.empty();
>     }
>   }
>   if (!has_schema && !file_.header_records.empty()) {
>     diags_.add(Severity::Warning, "step.header", {}, 0, "the header names no schema (FILE_SCHEMA)",
>                "entity types are read by name all the same");
>   }
> }
>
> void append_real(std::string& out, double d) {
>   char buf[40];
>   const auto r = std::to_chars(buf, buf + sizeof buf, d);
>   const std::string_view s(buf, static_cast<std::size_t>(r.ptr - buf));
>   out.append(s);
>   // Keep reals recognizable: "2." and not "2".
>   if (s.find_first_of(".en") == std::string_view::npos) out.push_back('.');
> }
>
> void append_value(const ExchangeFile& file, const Value& v, std::string& out, int depth) {
>   switch (v.kind) {
>     case ValueKind::Omitted:
>       out.push_back('$');
>       break;
>     case ValueKind::Derived:
>       out.push_back('*');
>       break;
>     case ValueKind::Integer:
>       out += std::to_string(v.integer);
>       break;
>     case ValueKind::Real:
>       append_real(out, v.real);
>       break;
>     case ValueKind::String:
>       out.push_back('\'');
>       for (const char c : file.string(v)) {
>         if (c == '\'') out.push_back('\'');
>         if (c == '\\') out.push_back('\\');
>         out.push_back(c);
>       }
>       out.push_back('\'');
>       break;
>     case ValueKind::Enum:
>       out.push_back('.');
>       out += file.enum_name(v);
>       out.push_back('.');
>       break;
>     case ValueKind::Binary:
>       out.push_back('"');
>       out += file.string(v);
>       out.push_back('"');
>       break;
>     case ValueKind::Ref:
>       out.push_back('#');
>       out += std::to_string(v.ref);
>       break;
>     case ValueKind::Other:
>       out += file.string(v);
>       break;
>     case ValueKind::List: {
>       out.push_back('(');
>       bool first = true;
>       for (const Value& item : file.items(v)) {
>         if (!first) out.push_back(',');
>         first = false;
>         if (depth < 256) append_value(file, item, out, depth + 1);
>       }
>       out.push_back(')');
>       break;
>     }
>     case ValueKind::Typed:
>       out += file.type_name(v);
>       out.push_back('(');
>       if (depth < 256) append_value(file, file.inner(v), out, depth + 1);
>       out.push_back(')');
>       break;
>   }
> }
>
> }  // namespace
>
> ExchangeFile parse_exchange_file(std::string_view bytes, Diagnostics& diagnostics, JobContext& job,
>                                  const ParseLimits& limits) {
>   ExchangeFile file;
>   Parser parser(bytes, file, diagnostics, job, limits);
>   parser.run();
>   return file;
> }
>
> std::string to_text(const ExchangeFile& file, const Value& value) {
>   std::string out;
>   append_value(file, value, out, 0);
>   return out;
> }
>
> std::string to_text(const ExchangeFile& file, const Instance& instance) {
>   std::string out = "#" + std::to_string(instance.id) + "=";
>   if (instance.complex) out.push_back('(');
>   for (const Record& r : file.records_of(instance)) {
>     out += file.type_name(r);
>     out.push_back('(');
>     bool first = true;
>     for (const Value& v : file.params(r)) {
>       if (!first) out.push_back(',');
>       first = false;
>       append_value(file, v, out, 0);
>     }
>     out.push_back(')');
>   }
>   if (instance.complex) out.push_back(')');
>   return out;
> }
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[dot-expect_semicolon()]] - `contains` [EXTRACTED]
- [[dot-intern()]] - `contains` [EXTRACTED]
- [[dot-interpret_header()]] - `contains` [EXTRACTED]
- [[dot-link()]] - `contains` [EXTRACTED]
- [[dot-list_param()]] - `contains` [EXTRACTED]
- [[dot-looks_like_instance_start()]] - `contains` [EXTRACTED]
- [[dot-parse_binary()]] - `contains` [EXTRACTED]
- [[dot-parse_data_section()]] - `contains` [EXTRACTED]
- [[dot-parse_enum()]] - `contains` [EXTRACTED]
- [[dot-parse_header()]] - `contains` [EXTRACTED]
- [[dot-parse_instance()]] - `contains` [EXTRACTED]
- [[dot-parse_list_body()]] - `contains` [EXTRACTED]
- [[dot-parse_number()]] - `contains` [EXTRACTED]
- [[dot-parse_param()]] - `contains` [EXTRACTED]
- [[dot-parse_record()]] - `contains` [EXTRACTED]
- [[dot-parse_string()]] - `contains` [EXTRACTED]
- [[dot-read_keyword()]] - `contains` [EXTRACTED]
- [[dot-read_uint()]] - `contains` [EXTRACTED]
- [[dot-read_word()]] - `contains` [EXTRACTED]
- [[dot-report_failure()]] - `contains` [EXTRACTED]
- [[dot-resync()]] - `contains` [EXTRACTED]
- [[dot-run()]] - `contains` [EXTRACTED]
- [[dot-skip_comment()]] - `contains` [EXTRACTED]
- [[dot-skip_section()]] - `contains` [EXTRACTED]
- [[dot-skip_signature()]] - `contains` [EXTRACTED]
- [[dot-skip_space()]] - `contains` [EXTRACTED]
- [[dot-string_param()]] - `contains` [EXTRACTED]
- [[ExchangeFilefind()]] - `contains` [EXTRACTED]
- [[NameEq]] - `contains` [EXTRACTED]
- [[NameHash]] - `contains` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[Parser_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[append_real()]] - `contains` [EXTRACTED]
- [[append_utf8()]] - `contains` [EXTRACTED]
- [[append_value()]] - `contains` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[hex_value()]] - `contains` [EXTRACTED]
- [[is_digit()]] - `contains` [EXTRACTED]
- [[is_ignored()]] - `contains` [EXTRACTED]
- [[is_letter()]] - `contains` [EXTRACTED]
- [[is_lower()]] - `contains` [EXTRACTED]
- [[is_upper()]] - `contains` [EXTRACTED]
- [[parse_exchange_file()]] - `contains` [EXTRACTED]
- [[part21.h]] - `imports` [EXTRACTED]
- [[system_error]] - `imports` [EXTRACTED]
- [[to_text()]] - `contains` [EXTRACTED]
- [[to_upper()]] - `contains` [EXTRACTED]
- [[unordered_map_3]] - `imports` [EXTRACTED]
- [[utf8_sequence()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names