---
source_file: "src/core/sha256.cpp"
type: "code"
community: "Web Stack Licences"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# Sha256::block()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::Sha256::block` · in [[sha256.cpp]] · [src/core/sha256.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/sha256.cpp:27)

```cpp
void Sha256::block(const std::uint8_t* p) {
  std::uint32_t w[64];
  for (int i = 0; i < 16; ++i) {
    w[i] = (std::uint32_t{p[4 * i]} << 24) | (std::uint32_t{p[4 * i + 1]} << 16) |
           (std::uint32_t{p[4 * i + 2]} << 8) | std::uint32_t{p[4 * i + 3]};
  }
  for (int i = 16; i < 64; ++i) {
    const std::uint32_t s0 = std::rotr(w[i - 15], 7) ^ std::rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
    const std::uint32_t s1 = std::rotr(w[i - 2], 17) ^ std::rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
    w[i] = w[i - 16] + s0 + w[i - 7] + s1;
  }
  std::uint32_t a = state_[0], b = state_[1], c = state_[2], d = state_[3];
  std::uint32_t e = state_[4], f = state_[5], g = state_[6], h = state_[7];
  for (int i = 0; i < 64; ++i) {
    const std::uint32_t big1 = std::rotr(e, 6) ^ std::rotr(e, 11) ^ std::rotr(e, 25);
    const std::uint32_t choose = (e & f) ^ (~e & g);
    const std::uint32_t t1 = h + big1 + choose + kRound[i] + w[i];
    const std::uint32_t big0 = std::rotr(a, 2) ^ std::rotr(a, 13) ^ std::rotr(a, 22);
    const std::uint32_t majority = (a & b) ^ (a & c) ^ (b & c);
    const std::uint32_t t2 = big0 + majority;
    h = g;
    g = f;
    f = e;
    e = d + t1;
    d = c;
    c = b;
    b = a;
    a = t1 + t2;
  }
  state_[0] += a;
  state_[1] += b;
  state_[2] += c;
  state_[3] += d;
  state_[4] += e;
  state_[5] += f;
  state_[6] += g;
  state_[7] += h;
}
```
<!-- context:end -->

## Connections
- [[Sha256]] - `method` [EXTRACTED]
- [[sha256.cpp]] - `contains` [EXTRACTED]
- [[uint8_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences