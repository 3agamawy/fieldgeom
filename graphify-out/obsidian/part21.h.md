---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# part21.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/step/part21.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h) · 155 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-03 · `a617feb57` · P1.2: exchange-file parser

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The exchange-file layer of the STEP reader (the "Part 21" text format): the text of a file as
// a table of instances, each with its id, its type name or names, its parameters and its line.
// Nothing in this layer knows what an entity means.
//
// The file is untrusted input. A damaged or hostile file produces diagnostics, never a crash, a
// hang or memory use beyond a small multiple of the file's size. After a syntax error the parser
// reports it, skips to the end of that instance and continues.
```

> [!abstract]- Full source (155 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The exchange-file layer of the STEP reader (the "Part 21" text format): the text of a file as
> // a table of instances, each with its id, its type name or names, its parameters and its line.
> // Nothing in this layer knows what an entity means.
> //
> // The file is untrusted input. A damaged or hostile file produces diagnostics, never a crash, a
> // hang or memory use beyond a small multiple of the file's size. After a syntax error the parser
> // reports it, skips to the end of that instance and continues.
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <span>
> #include <string>
> #include <string_view>
> #include <utility>
> #include <vector>
>
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/job.h"
>
> namespace fg::step {
>
> enum class ValueKind : std::uint8_t {
>   Omitted,  // $
>   Derived,  // *
>   Integer,
>   Real,
>   String,  // decoded to UTF-8
>   Enum,    // .NAME.
>   Binary,  // "1F": the characters between the quotation marks
>   Ref,     // #123
>   List,    // ( ... )
>   Typed,   // KEYWORD( one parameter )
>   Other    // a form of the format's third edition that is kept as text and not interpreted
> };
>
> // One parameter. 16 bytes. Which members are meaningful depends on `kind`:
> //   Integer  integer            Real    real             Ref    ref (the id), aux (see target())
> //   String, Binary, Other       span: offset and length in ExchangeFile::text
> //   Enum     aux: index into ExchangeFile::names
> //   List     span: first element and element count in ExchangeFile::values
> //   Typed    aux: index of the keyword in names. span.first: index of its parameter in values
> struct ValueSpan {
>   std::uint32_t first;
>   std::uint32_t count;
> };
>
> struct Value {
>   ValueKind kind = ValueKind::Omitted;
>   std::uint32_t aux = 0;
>   union {
>     std::int64_t integer;
>     double real;
>     std::uint64_t ref;
>     ValueSpan span;
>   };
>   Value() : ref(0) {}
> };
>
> // "KEYWORD( parameters )".
> struct Record {
>   std::uint32_t type = 0;   // index into ExchangeFile::names
>   std::uint32_t first = 0;  // its parameters are values[first .. first + count)
>   std::uint32_t count = 0;
> };
>
> struct Instance {
>   std::uint64_t id = 0;
>   std::uint32_t line = 0;          // the line its "#id" stands on, from 1
>   std::uint32_t first_record = 0;  // records[first_record .. first_record + record_count)
>   std::uint32_t record_count = 0;
>   bool complex = false;  // written as "( A(...) B(...) )": several types in one instance
> };
>
> struct Header {
>   std::vector<std::string> description;
>   std::string implementation_level;
>   std::string name;
>   std::string time_stamp;
>   std::vector<std::string> author;
>   std::vector<std::string> organization;
>   std::string preprocessor_version;
>   std::string originating_system;
>   std::string authorization;
>   std::vector<std::string> schemas;
> };
>
> class ExchangeFile {
>  public:
>   Header header;
>   std::vector<Record> header_records;  // every entity of the header section, as written
>   std::vector<Instance> instances;     // in file order
>   std::vector<Record> records;
>   std::vector<Value> values;
>   std::vector<std::string> names;  // every distinct keyword and enumeration value, upper case
>   std::string text;                // contents of strings and binaries
>   std::uint32_t data_sections = 0;
>   std::uint32_t lines = 0;
>   bool is_step = false;    // the file began with the format's opening marker
>   bool complete = false;   // the closing marker was reached
>   bool cancelled = false;  // the job was cancelled while reading
>
>   std::span<const Record> records_of(const Instance& i) const {
>     return {records.data() + i.first_record, i.record_count};
>   }
>   std::span<const Value> params(const Record& r) const {
>     return {values.data() + r.first, r.count};
>   }
>   std::string_view type_name(const Record& r) const { return names[r.type]; }
>
>   // For a List value: its elements. For anything else: empty.
>   std::span<const Value> items(const Value& v) const {
>     if (v.kind != ValueKind::List) return {};
>     return {values.data() + v.span.first, v.span.count};
>   }
>   // For a Typed value: its keyword and its parameter.
>   std::string_view type_name(const Value& typed) const { return names[typed.aux]; }
>   const Value& inner(const Value& typed) const { return values[typed.span.first]; }
>   // For an Enum value: its name without the full stops.
>   std::string_view enum_name(const Value& v) const { return names[v.aux]; }
>   // For a String, Binary or Other value: its content.
>   std::string_view string(const Value& v) const {
>     return std::string_view(text).substr(v.span.first, v.span.count);
>   }
>
>   // Index into `instances` of the instance with this id, or -1 when the file defines none.
>   std::int64_t find(std::uint64_t id) const;
>   // For a Ref value: index into `instances` of the instance it names, or -1.
>   std::int64_t target(const Value& v) const {
>     return v.kind == ValueKind::Ref ? static_cast<std::int64_t>(v.aux) - 1 : -1;
>   }
>
>   // Set by the parser: ids in increasing order with the index of their instance.
>   std::vector<std::pair<std::uint64_t, std::uint32_t>> id_index;
> };
>
> struct ParseLimits {
>   std::uint32_t max_nesting = 64;  // lists inside lists
> };
>
> // Parses the text of an exchange file. Never throws on bad input: findings go to `diagnostics`.
> // Diagnostic codes of this layer: step.not_step, step.syntax, step.truncated, step.duplicate_id,
> // step.header, step.section_skipped, step.trailing_data, step.undefined_references,
> // step.string_codepage and step.lenient.* (a non-standard form that was accepted).
> ExchangeFile parse_exchange_file(std::string_view bytes, Diagnostics& diagnostics, JobContext& job,
>                                  const ParseLimits& limits = {});
>
> // A canonical one-line text form of a value or an instance, for tests and for people. Reals are
> // written with the fewest digits that read back to the same number. This is not a STEP writer.
> std::string to_text(const ExchangeFile& file, const Value& value);
> std::string to_text(const ExchangeFile& file, const Instance& instance);
>
> }  // namespace fg::step
> ```
<!-- context:end -->

## Connections
- [[ExchangeFile]] - `contains` [EXTRACTED]
- [[Header]] - `contains` [EXTRACTED]
- [[Instance]] - `contains` [EXTRACTED]
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - `implements` [INFERRED]
- [[ParseLimits]] - `contains` [EXTRACTED]
- [[Record]] - `contains` [EXTRACTED]
- [[Value]] - `contains` [EXTRACTED]
- [[ValueKind]] - `contains` [EXTRACTED]
- [[ValueSpan]] - `contains` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[part21.cpp]] - `imports` [EXTRACTED]
- [[part21_test.cpp]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[string_view_44]] - `imports` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344