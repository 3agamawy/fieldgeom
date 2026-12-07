---
source_file: "src/step/part21.cpp"
type: "code"
community: "Exchange-File Records"
location: "L1219"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# append_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:1219](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:1219)

```cpp
void append_value(const ExchangeFile& file, const Value& v, std::string& out, int depth) {
  switch (v.kind) {
    case ValueKind::Omitted:
      out.push_back('$');
      break;
    case ValueKind::Derived:
      out.push_back('*');
      break;
    case ValueKind::Integer:
      out += std::to_string(v.integer);
      break;
    case ValueKind::Real:
      append_real(out, v.real);
      break;
    case ValueKind::String:
      out.push_back('\'');
      for (const char c : file.string(v)) {
        if (c == '\'') out.push_back('\'');
        if (c == '\\') out.push_back('\\');
        out.push_back(c);
      }
      out.push_back('\'');
      break;
    case ValueKind::Enum:
      out.push_back('.');
      out += file.enum_name(v);
      out.push_back('.');
      break;
    case ValueKind::Binary:
      out.push_back('"');
      out += file.string(v);
      out.push_back('"');
      break;
    case ValueKind::Ref:
      out.push_back('#');
      out += std::to_string(v.ref);
      break;
    case ValueKind::Other:
      out += file.string(v);
      break;
    case ValueKind::List: {
      out.push_back('(');
      bool first = true;
      for (const Value& item : file.items(v)) {
        if (!first) out.push_back(',');
        first = false;
        if (depth < 256) append_value(file, item, out, depth + 1);
      }
      out.push_back(')');
      break;
    }
    case ValueKind::Typed:
      out += file.type_name(v);
      out.push_back('(');
      if (depth < 256) append_value(file, file.inner(v), out, depth + 1);
      out.push_back(')');
      break;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-enum_name()]] - `calls` [INFERRED]
- [[dot-inner()]] - `calls` [INFERRED]
- [[dot-items()_1]] - `calls` [INFERRED]
- [[dot-string()_1]] - `calls` [INFERRED]
- [[dot-type_name()]] - `calls` [INFERRED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[append_real()]] - `calls` [EXTRACTED]
- [[append_value()]] - `calls` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]
- [[string_47]] - `references` [EXTRACTED]
- [[to_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records