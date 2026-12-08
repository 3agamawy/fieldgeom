---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 29"
location: "L580"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_29
---

# .merge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:580](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:580)

```cpp
  // A surface that is no face there still cuts a curve. Two stretches that lie between the same
  // faces, with nothing else at the corner between them, are one edge.
  void merge() {
    std::vector<std::uint32_t> ends(corners_.size(), 0);
    for (const Edge& e : edges_) {
      ++ends[e.c0];
      ++ends[e.c1];
    }
    const auto follows = [&](const Edge& a, const Edge& b, double turn) {
      bool same = a.curve == b.curve && a.c1 == b.c0 && ends[a.c1] == 2 && a.t1 == b.t0 + turn;
      for (std::size_t i = 0; i < 2; ++i) {
        same = same && a.use[i].carrier == b.use[i].carrier && a.use[i].out == b.use[i].out &&
               a.use[i].forward == b.use[i].forward;
      }
      return same;
    };
    std::vector<Edge> out;
    std::size_t first = 0;  // of the curve at hand
    const auto close = [&] {
      if (out.size() < first + 2 || curves_[out.back().curve].kind == CurveKind::BSpline) return;
      if (!follows(out.back(), out[first], kTurn)) return;
      out[first].t0 = out.back().t0 - kTurn;
      out[first].c0 = out.back().c0;
      out.pop_back();
    };
    for (const Edge& e : edges_) {
      if (!out.empty() && out.back().curve != e.curve) {
        close();
        first = out.size();
      }
      if (out.size() > first && follows(out.back(), e, 0.0)) {
        out.back().t1 = e.t1;
        out.back().c1 = e.c1;
      } else {
        out.push_back(e);
      }
    }
    close();
    edges_ = std::move(out);
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[dot-score()_1]] - `calls` [INFERRED]
- [[Builder]] - `method` [EXTRACTED]
- [[score()]] - `calls` [INFERRED]
- [[score()_1]] - `calls` [INFERRED]
- [[settle()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_29