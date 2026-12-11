---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 250"
location: "L864"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_250
---

# .say()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:864](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:864)

```cpp
  // A step asks the field one or more times: the first question takes half of the step, the
  // next half of what is left, and so on.
  void say(std::size_t done, std::size_t of) {
    if (of > 0) {
      asks_ += done == 0 ? 1 : 0;
      const double width = std::ldexp(1.0, -std::max(asks_, 1));
      const double share = std::min(1.0, static_cast<double>(done) / static_cast<double>(of));
      sub_ = std::max(sub_, 1.0 - 2.0 * width + width * share);
    }
    std::string text = "looking for the surface";
    double at = 0.1 * sub_;
    if (round_ > 0) {
      const double width = 0.9 * std::ldexp(1.0, -round_);
      at = 1.0 - 2.0 * width + width * (step_ + sub_) / kSteps;
      text = "round " + std::to_string(round_) + ": " + name_;
    }
    if (of > 0) text += ", " + std::to_string(done) + " of " + std::to_string(of) + " points";
    last_ = std::max(last_, at);
    job_.report(text, last_);
  }
```
<!-- context:end -->

## Connections
- [[dot-Builder()_2]] - `calls` [EXTRACTED]
- [[dot-begin()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[size_t_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_250