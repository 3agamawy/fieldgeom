---
source_file: "src/scan/compare.cpp"
type: "code"
community: "Community 395"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_395
---

# read_out()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compare.cpp]] · [src/scan/compare.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/src/scan/compare.cpp:13)

```cpp
ReadOut read_out(std::span<const eval::Sample> samples) {
  ReadOut out;
  out.samples = samples.size();
  double sum = 0.0;
  for (std::size_t i = 0; i < samples.size(); ++i) {
    const eval::Sample& s = samples[i];
    const bool sound = std::isfinite(s.value) && std::isfinite(s.error_bound);
    if (s.status == eval::Status::Certified && sound) {
      ++out.certified;
      sum += std::abs(s.value);
      out.most_out = std::max(out.most_out, s.value);
      out.most_in = std::min(out.most_in, s.value);
      out.widest_bound = std::max(out.widest_bound, s.error_bound);
      if (out.worst == kNone || std::abs(s.value) > std::abs(samples[out.worst].value)) {
        out.worst = i;
      }
    } else if (s.status == eval::Status::BoundOnly && sound) {
      ++out.bound_only;
      const double least = std::abs(s.value) - s.error_bound;
      if (least > out.at_least) {
        out.at_least = least;
        out.farthest = i;
      }
    } else {
      ++out.unknown;
    }
  }
  if (out.certified > 0) out.mean_size = sum / static_cast<double>(out.certified);
  return out;
}
```
<!-- context:end -->

## Connections
- [[ReadOut]] - `references` [EXTRACTED]
- [[Sample_36]] - `references` [EXTRACTED]
- [[compare.cpp]] - `contains` [EXTRACTED]
- [[span_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_395