---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 28"
location: "L316"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .evaluate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::gpu::Engine::evaluate` · in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:316](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:316)

```text
  bool evaluate(std::span<const Vec3> points, std::span<Answer> out, BrickTimes& times,
                std::string& why) override {
    use();
    const Clock::time_point start = Clock::now();
    times = {};
    const std::size_t n = std::min(points.size(), out.size());
    for (std::size_t at = 0; at < n && run_.ok(); at += kBatch) {
      const std::size_t count = std::min(kBatch, n - at);
      run_.check(cudaMemcpy(points_.data(), points.data() + at, count * sizeof(Vec3),
                            cudaMemcpyHostToDevice));
      run_.check(cudaDeviceSynchronize());
      const Clock::time_point kernel = Clock::now();
      ask<<<static_cast<unsigned>((count + 255) / 256), 256>>>(
          view_, reinterpret_cast<const double*>(points_.data()), answers_.data(),
          static_cast<unsigned>(count));
      run_.check(cudaGetLastError());
      run_.check(cudaDeviceSynchronize());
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
- [[dot-ok()_1]] - `calls` [INFERRED]
- [[dot-use()_1]] - `calls` [EXTRACTED]
- [[dot-why()_1]] - `calls` [INFERRED]
- [[Answer]] - `references` [EXTRACTED]
- [[BrickTimes]] - `references` [EXTRACTED]
- [[Engine]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[since()_1]] - `calls` [EXTRACTED]
- [[span_11]] - `references` [EXTRACTED]
- [[string_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28