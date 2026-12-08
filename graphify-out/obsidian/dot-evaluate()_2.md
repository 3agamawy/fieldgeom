---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 28"
location: "L407"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::evaluate` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:407](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:407)

```text
  bool evaluate(std::span<const Vec3> points, std::span<Answer> out, BrickTimes& times,
                std::string& why) override {
    use();
    const Clock::time_point start = Clock::now();
    times = {};
    const std::size_t n = std::min(points.size(), out.size());
    const std::size_t most = kBatch / (1 + places_ / 4);
    points_.resize(std::min(most, n));
    answers_.resize(std::min(most, n));
    for (std::size_t at = 0; at < n && run_.ok(); at += most) {
      const std::size_t count = std::min(most, n - at);
      run_.check(cudaMemcpy(points_.data(), points.data() + at, count * sizeof(Vec3),
                            cudaMemcpyHostToDevice));
      run_.check(cudaDeviceSynchronize());
      const Clock::time_point kernel = Clock::now();
      const auto* at_points = reinterpret_cast<const double*>(points_.data());
      const Again again = none_again(count);
      const auto quick = alone_ ? ask<true, false> : ask<false, false>;
      quick<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
          solids(), at_points, answers_.data(), again, 0U, static_cast<unsigned>(count));
      run_.check(cudaGetLastError());
      const auto fine = alone_ ? ask<true, true> : ask<false, true>;
      in_pieces(again, 1U << 18, [&](unsigned from, unsigned some) {
        fine<<<(some + 255U) / 256U, 256>>>(solids(), at_points, answers_.data(), again, from, some);
      });
      times.kernel += since(kernel);
      run_.check(cudaMemcpy(out.data() + at, answers_.data(), count * sizeof(Answer),
                            cudaMemcpyDeviceToHost));
    }
    times.total = since(start);
    why = run_.why();
    return run_.ok();
  }
```
<!-- context:end -->

## Connections
- [[dot-check()]] - `calls` [INFERRED]
- [[dot-in_pieces()]] - `calls` [EXTRACTED]
- [[dot-none_again()]] - `calls` [EXTRACTED]
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-solids()_1]] - `calls` [EXTRACTED]
- [[dot-use()_2]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Answer]] - `references` [EXTRACTED]
- [[BrickTimes]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[since()_1]] - `calls` [EXTRACTED]
- [[span_12]] - `references` [EXTRACTED]
- [[string_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28