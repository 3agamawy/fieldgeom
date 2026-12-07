---
source_file: "include/fieldgeom/step/part21.h"
type: "code"
community: "Exchange-File Records"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# ExchangeFile

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::ExchangeFile` · in [[part21.h]] · [include/fieldgeom/step/part21.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/step/part21.h:88)

```cpp
class ExchangeFile {
 public:
  Header header;
  std::vector<Record> header_records;  // every entity of the header section, as written
  std::vector<Instance> instances;     // in file order
  std::vector<Record> records;
  std::vector<Value> values;
  std::vector<std::string> names;  // every distinct keyword and enumeration value, upper case
  std::string text;                // contents of strings and binaries
  std::uint32_t data_sections = 0;
  std::uint32_t lines = 0;
  bool is_step = false;    // the file began with the format's opening marker
  bool complete = false;   // the closing marker was reached
  bool cancelled = false;  // the job was cancelled while reading

  std::span<const Record> records_of(const Instance& i) const {
    return {records.data() + i.first_record, i.record_count};
  }
  std::span<const Value> params(const Record& r) const {
    return {values.data() + r.first, r.count};
  }
  std::string_view type_name(const Record& r) const { return names[r.type]; }

  // For a List value: its elements. For anything else: empty.
  std::span<const Value> items(const Value& v) const {
    if (v.kind != ValueKind::List) return {};
    return {values.data() + v.span.first, v.span.count};
  }
  // For a Typed value: its keyword and its parameter.
  std::string_view type_name(const Value& typed) const { return names[typed.aux]; }
  const Value& inner(const Value& typed) const { return values[typed.span.first]; }
  // For an Enum value: its name without the full stops.
  std::string_view enum_name(const Value& v) const { return names[v.aux]; }
  // For a String, Binary or Other value: its content.
  std::string_view string(const Value& v) const {
    return std::string_view(text).substr(v.span.first, v.span.count);
  }

  // Index into `instances` of the instance with this id, or -1 when the file defines none.
  std::int64_t find(std::uint64_t id) const;
  // For a Ref value: index into `instances` of the instance it names, or -1.
  std::int64_t target(const Value& v) const {
    return v.kind == ValueKind::Ref ? static_cast<std::int64_t>(v.aux) - 1 : -1;
  }

  // Set by the parser: ids in increasing order with the index of their instance.
  std::vector<std::pair<std::uint64_t, std::uint32_t>> id_index;
};
```
<!-- context:end -->

## Connections
- [[dot-Parser()_1]] - `references` [EXTRACTED]
- [[dot-enum_name()]] - `method` [EXTRACTED]
- [[dot-find()_3]] - `method` [EXTRACTED]
- [[dot-inner()]] - `method` [EXTRACTED]
- [[dot-items()_1]] - `method` [EXTRACTED]
- [[dot-params()_1]] - `method` [EXTRACTED]
- [[dot-records_of()]] - `method` [EXTRACTED]
- [[dot-string()_1]] - `method` [EXTRACTED]
- [[dot-target()_1]] - `method` [EXTRACTED]
- [[dot-type_name()]] - `method` [EXTRACTED]
- [[ExchangeFilefind()]] - `method` [EXTRACTED]
- [[Header]] - `references` [EXTRACTED]
- [[Instance]] - `references` [EXTRACTED]
- [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]] - `implements` [INFERRED]
- [[Parsed]] - `references` [EXTRACTED]
- [[Parser_1]] - `references` [EXTRACTED]
- [[Reader]] - `references` [EXTRACTED]
- [[ReaderReader()]] - `references` [EXTRACTED]
- [[Readerremove_cycles()]] - `references` [INFERRED]
- [[Record]] - `references` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[append_value()]] - `references` [EXTRACTED]
- [[cancelled_2]] - `defines` [EXTRACTED]
- [[complete_3]] - `defines` [EXTRACTED]
- [[data_sections]] - `defines` [EXTRACTED]
- [[dump()_1]] - `references` [EXTRACTED]
- [[header_2]] - `defines` [EXTRACTED]
- [[header_records]] - `defines` [EXTRACTED]
- [[id_index]] - `defines` [EXTRACTED]
- [[instances_2]] - `defines` [EXTRACTED]
- [[is_step]] - `defines` [EXTRACTED]
- [[lines_1]] - `defines` [EXTRACTED]
- [[names]] - `defines` [EXTRACTED]
- [[pair_2]] - `references` [EXTRACTED]
- [[parse_exchange_file()]] - `references` [EXTRACTED]
- [[part21.h]] - `contains` [EXTRACTED]
- [[records]] - `defines` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[text_1]] - `defines` [EXTRACTED]
- [[to_text()]] - `references` [EXTRACTED]
- [[uint32_t_35]] - `references` [EXTRACTED]
- [[uint64_t_19]] - `references` [EXTRACTED]
- [[values]] - `defines` [EXTRACTED]
- [[vector_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records