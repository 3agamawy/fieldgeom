---
source_file: "src/gpu/brick_engine.cu"
type: "code"
community: "Community 202"
location: "L1147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_202
---

# probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_engine.cu]] · [src/gpu/brick_engine.cu:1147](vscode://file/C:/Users/3agamawy/fieldgeom/src/gpu/brick_engine.cu:1147)

```text
template <class R>
static bool probe(IntervalOp op, std::span<const Bounds<R>> a, std::span<const Bounds<R>> b,
                  std::span<Bounds<R>> out, std::string& why, int device) {
  if (!card_there(device, why)) {
    return false;
  }
  if (a.size() != b.size() || a.size() != out.size()) {
    why = "the three lists are not of one length";
    return false;
  }
  if (a.empty()) {
    return true;
  }
  const std::size_t bytes = a.size() * sizeof(Bounds<R>);
  void* on_card[3] = {nullptr, nullptr, nullptr};
  cudaError_t e = cudaSetDevice(device);
  for (void*& p : on_card) {
    if (e == cudaSuccess) {
      e = cudaMalloc(&p, bytes);
    }
  }
  if (e == cudaSuccess) {
    e = cudaMemcpy(on_card[0], a.data(), bytes, cudaMemcpyHostToDevice);
  }
  if (e == cudaSuccess) {
    e = cudaMemcpy(on_card[1], b.data(), bytes, cudaMemcpyHostToDevice);
  }
  if (e == cudaSuccess) {
    const unsigned n = static_cast<unsigned>(a.size());
    interval_ops<R><<<(n + 255U) / 256U, 256>>>(
        static_cast<std::uint32_t>(op), static_cast<const Bounds<R>*>(on_card[0]),
        static_cast<const Bounds<R>*>(on_card[1]), static_cast<Bounds<R>*>(on_card[2]), n);
    e = cudaGetLastError();
  }
  if (e == cudaSuccess) {
    e = cudaDeviceSynchronize();
  }
  if (e == cudaSuccess) {
    e = cudaMemcpy(out.data(), on_card[2], bytes, cudaMemcpyDeviceToHost);
  }
  for (void* p : on_card) {
    if (p != nullptr) {
      cudaFree(p);
    }
  }
  if (e != cudaSuccess) {
    why = cudaGetErrorString(e);
    return false;
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[Bounds]] - `references` [EXTRACTED]
- [[IntervalOp]] - `references` [EXTRACTED]
- [[brick_engine.cu]] - `contains` [EXTRACTED]
- [[card_there()]] - `calls` [EXTRACTED]
- [[interval_probe()]] - `calls` [EXTRACTED]
- [[span_34]] - `references` [EXTRACTED]
- [[string_106]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_202