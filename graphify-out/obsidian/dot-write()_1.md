---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 224"
location: "L349"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_224
---

# .write()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:349](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:349)

```cpp
  // `exact`: an offset above needs the true distance, not only the side.
  void write(const Term& t, const std::string& before, const std::string& after, std::size_t indent,
             const std::string& outer_name, bool exact) {
    const std::string& name = outer_name.empty() ? t.name : outer_name;
    const Term* in = t.in.empty() ? nullptr : &t.in[0];
    if ((t.op == Op::Min || t.op == Op::Max) && t.in.size() == 1) {
      // Looked through, with what is behind a minus kept in brackets.
      return write(*in, before + "(", ")" + after, indent, name, exact);
    }
    if (t.op == Op::Negate) {
      if (in->op == Op::Negate) return write(in->in[0], before, after, indent, name, exact);
      const bool sum = is_sum(*in, exact);
      return write(*in, before + (sum ? "-(" : "-"), (sum ? ")" : "") + after, indent, name, exact);
    }
    if (t.op == Op::Grow) return write(*in, before, plus(-t.by) + after, indent, name, true);
    if (t.op == Op::Leaf) {
      out += std::string(indent, ' ') + before + leaf(t, exact) + after + comment(name);
      return;
    }
    out += std::string(indent, ' ') + before + (t.op == Op::Min ? "min(" : "max(") + comment(name);
    for (std::size_t i = 0; i < t.in.size(); ++i) {
      write(t.in[i], "", i + 1 < t.in.size() ? "," : "", indent + 2, "", exact);
    }
    out += std::string(indent, ' ') + ")" + after + "\n";
  }
```
<!-- context:end -->

## Connections
- [[dot-comment()]] - `calls` [EXTRACTED]
- [[dot-is_sum()]] - `calls` [EXTRACTED]
- [[dot-leaf()_1]] - `calls` [EXTRACTED]
- [[dot-write()_1]] - `calls` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]
- [[Writer]] - `method` [EXTRACTED]
- [[plus()]] - `calls` [EXTRACTED]
- [[size_t_27]] - `references` [EXTRACTED]
- [[string_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_224