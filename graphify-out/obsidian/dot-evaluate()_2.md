---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 132"
location: "L743"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# .evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::evaluate` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:743](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:743)

```text
  bool evaluate(std::uint32_t design, std::span<const Vec3> points,
                std::span<prim::formula::Answer> out, BrickTimes& times, std::string& why) override {
    use();
    times = {};
    if (design >= design_count_) {
      why = "there is no such design";
      return false;
    }
    const Clock::time_point start = Clock::now();
    const std::size_t n = std::min(points.size(), out.size());
    const std::size_t most = kBatch / (1 + most_steps_ / 32);
    points_.resize(std::min(most, n));
    said_design_.resize(std::min(most, n));
    for (std::size_t at = 0; at < n && run_.ok(); at += most) {
      const std::size_t count = std::min(most, n - at);
      run_.check(cudaMemcpy(points_.data(), points.data() + at, count * sizeof(Vec3),
                            cudaMemcpyHostToDevice));
      const Clock::time_point kernel = Clock::now();
      if (run_.ok()) {
        const auto ask = rims_ ? ask_design<prim::formula::kAll> : ask_design<prim::formula::kEdges>;
        ask<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
            designs_.data(), design, reinterpret_cast<const double*>(points_.data()),
            said_design_.data(), static_cast<unsigned>(count));
        run_.check(cudaGetLastError());
        run_.check(cudaDeviceSynchronize());
      }
      times.kernel += since(kernel);
      run_.check(cudaMemcpy(out.data() + at, said_design_.data(),
                            count * sizeof(prim::formula::Answer), cudaMemcpyDeviceToHost));
    }
    times.total = since(start);
    why = run_.why();
    return run_.ok();
  }
```
<!-- context:end -->

## Connections
- [[dot-ask_of()]] - `calls` [EXTRACTED]
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-data()_2]] - `calls` [EXTRACTED]
- [[dot-in_pieces()]] - `calls` [EXTRACTED]
- [[dot-limit()]] - `calls` [INFERRED]
- [[dot-none_again()]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-room()_4]] - `calls` [INFERRED]
- [[dot-solids()_1]] - `calls` [EXTRACTED]
- [[dot-use()_6]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Answer_13]] - `references` [EXTRACTED]
- [[BrickTimes]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[follow()]] - `calls` [EXTRACTED]
- [[since()_1]] - `calls` [EXTRACTED]
- [[span_6]] - `references` [EXTRACTED]
- [[string_20]] - `references` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132