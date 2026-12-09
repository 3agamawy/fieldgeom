---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 184"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# .count()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:156](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:156)

```cpp
  // `sign` times the field of `t`, minus `grow`.
  Numbers count(const Term& t, int sign, double grow) const {
    if (t.op == Op::Negate) return count(t.in[0], -sign, grow);
    if (t.op == Op::Grow) return count(t.in[0], sign, grow + sign * t.by);
    if (t.op == Op::Leaf) return leaf(t, sign, grow);
    if (t.in.size() == 1) return count(t.in[0], sign, grow);
    const bool least = (t.op == Op::Min) == (sign > 0);
    std::vector<Numbers> parts;
    gather(t, sign, grow, least, parts);
    std::sort(parts.begin(), parts.end());
    Numbers out{least ? -1 : -2, static_cast<std::int64_t>(parts.size())};
    for (const Numbers& p : parts) {
      out.push_back(static_cast<std::int64_t>(p.size()));
      out.insert(out.end(), p.begin(), p.end());
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-count()_2]] - `calls` [EXTRACTED]
- [[dot-gather()]] - `calls` [EXTRACTED]
- [[dot-leaf()]] - `calls` [EXTRACTED]
- [[Counter_1]] - `method` [EXTRACTED]
- [[Numbers_1]] - `references` [EXTRACTED]
- [[Term]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184