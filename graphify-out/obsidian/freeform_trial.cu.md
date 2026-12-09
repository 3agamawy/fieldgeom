---
source_file: "bench/freeform_trial.cu"
type: "code"
community: "Community 286"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_286
---

# freeform_trial.cu

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/freeform_trial.cu](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cu) · 457 lines

Recent commits:

- 2026-12-08 · `2e9e35cc4` · bench: the freeform trial as it passed, and its result

Opening comment:

```text
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The trial of docs/specs/FREEFORM_GPU.md on the GPU: freeform_trial.h says how the faces are
// prepared. A point goes down the hierarchy, nearest box first. On a piece it walks to the low
// point of the distance with Newton's steps, all in float32.
```

> [!abstract]- Full source (457 lines)
> ```text
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The trial of docs/specs/FREEFORM_GPU.md on the GPU: freeform_trial.h says how the faces are
> // prepared. A point goes down the hierarchy, nearest box first. On a piece it walks to the low
> // point of the distance with Newton's steps, all in float32.
> #include <cuda_runtime.h>
>
> #include <algorithm>
> #include <chrono>
> #include <cmath>
>
> #include "freeform_trial.h"
>
> namespace fg::trial {
> namespace {
>
> constexpr float kEps = 5.97e-8F;
> constexpr float kGap = 5e-5F;
> constexpr int kPlaces = 4;  // places that may be the nearest
>
> struct View {
>   double centre[3];
>   const Piece* pieces;
>   const Node* nodes;
>   const Side* sides;
>   const SideNode* side_nodes;
> };
>
> __device__ float3 operator-(float3 a, float3 b) {
>   return make_float3(a.x - b.x, a.y - b.y, a.z - b.z);
> }
> __device__ float3 operator+(float3 a, float3 b) {
>   return make_float3(a.x + b.x, a.y + b.y, a.z + b.z);
> }
> __device__ float3 operator*(float s, float3 a) { return make_float3(s * a.x, s * a.y, s * a.z); }
> __device__ float dot(float3 a, float3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
> __device__ float3 cross(float3 a, float3 b) {
>   return make_float3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
> }
>
> struct Spot {
>   float3 at, u, v, uu, uv, vv;
> };
>
> __device__ Spot evaluate(const float3 (&c)[4][4], float s, float t) {
>   float3 a[4];  // the coefficients of s^i, and their first two derivatives in t
>   float3 b[4];
>   float3 d[4];
>   for (int i = 0; i < 4; ++i) {
>     a[i] = c[i][0] + t * (c[i][1] + t * (c[i][2] + t * c[i][3]));
>     b[i] = c[i][1] + t * (2.0F * c[i][2] + (3.0F * t) * c[i][3]);
>     d[i] = 2.0F * c[i][2] + (6.0F * t) * c[i][3];
>   }
>   Spot o;
>   o.at = a[0] + s * (a[1] + s * (a[2] + s * a[3]));
>   o.u = a[1] + s * (2.0F * a[2] + (3.0F * s) * a[3]);
>   o.uu = 2.0F * a[2] + (6.0F * s) * a[3];
>   o.v = b[0] + s * (b[1] + s * (b[2] + s * b[3]));
>   o.uv = b[1] + s * (2.0F * b[2] + (3.0F * s) * b[3]);
>   o.vv = d[0] + s * (d[1] + s * (d[2] + s * d[3]));
>   return o;
> }
>
> enum In : int { kNo, kMaybe, kYes };
>
> __device__ float cross2(const float* a, const float* b, const float* p) {
>   return (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0]);
> }
>
> // PatchFace::inside, with the parameters in millimetres.
> __device__ int inside(const View& v, std::uint32_t root, const float (&p)[2]) {
>   const auto away = [&](const SideNode& n) {
>     const float x = fmaxf(fmaxf(n.lo[0] - p[0], p[0] - n.hi[0]), 0.0F);
>     const float y = fmaxf(fmaxf(n.lo[1] - p[1], p[1] - n.hi[1]), 0.0F);
>     return sqrtf(x * x + y * y) * (1.0F - 4.0F * kEps);
>   };
>   float best = kFar;
>   std::uint32_t which = kNone;
>   float part = 0.0F;
>   std::uint32_t stack[32];
>   int depth = 0;
>   stack[depth++] = root;
>   while (depth > 0) {
>     const SideNode& node = v.side_nodes[stack[--depth]];
>     if (away(node) > fmaxf(best, node.band)) {
>       continue;
>     }
>     if (node.child[0] != kNone) {
>       const bool left = away(v.side_nodes[node.child[0]]) <= away(v.side_nodes[node.child[1]]);
>       stack[depth++] = node.child[left ? 1 : 0];
>       stack[depth++] = node.child[left ? 0 : 1];
>       continue;
>     }
>     for (std::uint32_t i = 0; i < node.count; ++i) {
>       const Side& e = v.sides[node.first + i];
>       const float d[2] = {e.b[0] - e.a[0], e.b[1] - e.a[1]};
>       const float len2 = d[0] * d[0] + d[1] * d[1];
>       const float run = (p[0] - e.a[0]) * d[0] + (p[1] - e.a[1]) * d[1];
>       const float at = len2 > 0.0F ? fminf(fmaxf(run / len2, 0.0F), 1.0F) : 0.0F;
>       const float x = p[0] - e.a[0] - at * d[0];
>       const float y = p[1] - e.a[1] - at * d[1];
>       const float off = sqrtf(x * x + y * y);
>       if (off <= e.band) {
>         return kMaybe;
>       }
>       if (off < best) {
>         best = off;
>         which = node.first + i;
>         part = at;
>       }
>     }
>   }
>   if (which == kNone) {
>     return kMaybe;
>   }
>   const Side& e = v.sides[which];
>   const bool left = cross2(e.a, e.b, p) > 0.0F;
>   const std::uint32_t other = part <= 0.0F ? e.before : (part >= 1.0F ? e.after : kNone);
>   if (other == kNone) {
>     return left ? kYes : kNo;
>   }
>   const Side& o = v.sides[other];
>   const bool also = cross2(o.a, o.b, p) > 0.0F;
>   const Side& in = part <= 0.0F ? o : e;
>   const Side& out = part <= 0.0F ? e : o;
>   const float turn =
>       (in.b[0] - in.a[0]) * (out.b[1] - out.a[1]) - (in.b[1] - in.a[1]) * (out.b[0] - out.a[0]);
>   return (turn > 0.0F ? left && also : left || also) ? kYes : kNo;
> }
>
> // What is known about a point so far.
> struct State {
>   float best = kFar;  // a place this near is certain
>   int count = 0;
>   float lo[kPlaces];
>   float hi[kPlaces];
>   int side[kPlaces];
>   bool open = false;
>
>   __device__ void add(float l, float h, int s) {
>     if (l > best) {
>       return;
>     }
>     if (count == kPlaces) {
>       int kept = 0;
>       for (int i = 0; i < count; ++i) {
>         if (!(lo[i] > best)) {
>           lo[kept] = lo[i];
>           hi[kept] = hi[i];
>           side[kept++] = side[i];
>         }
>       }
>       count = kept;
>       if (count == kPlaces) {  // join the new one to the last
>         lo[count - 1] = fminf(lo[count - 1], l);
>         hi[count - 1] = fminf(hi[count - 1], h);
>         side[count - 1] = side[count - 1] == s ? s : 0;
>         return;
>       }
>     }
>     lo[count] = l;
>     hi[count] = h;
>     side[count++] = s;
>   }
> };
>
> __device__ void look(const View& v, const Piece& piece, const double3& at, State& state,
>                      float& open_at) {
>   const float3 p = make_float3(float(at.x - piece.centre[0]), float(at.y - piece.centre[1]),
>                                float(at.z - piece.centre[2]));
>   float3 c[4][4];
>   for (int i = 0; i < 4; ++i) {
>     for (int j = 0; j < 4; ++j) {
>       c[i][j] = make_float3(piece.c[i][j][0], piece.c[i][j][1], piece.c[i][j][2]);
>     }
>   }
>   // Start at the foot on the tangent plane of the middle.
>   const float3 w = p - c[0][0];
>   const float e0 = dot(c[1][0], c[1][0]);
>   const float f0 = dot(c[1][0], c[0][1]);
>   const float g0 = dot(c[0][1], c[0][1]);
>   const float det0 = e0 * g0 - f0 * f0;
>   const float x0 = dot(w, c[1][0]);
>   const float y0 = dot(w, c[0][1]);
>   const auto clamp = [](float x) { return fminf(fmaxf(x, -0.5F), 0.5F); };
>   float s = det0 > 0.0F ? clamp((x0 * g0 - y0 * f0) / det0) : 0.0F;
>   float t = det0 > 0.0F ? clamp((y0 * e0 - x0 * f0) / det0) : 0.0F;
>   Spot q = evaluate(c, s, t);
>   float3 d = q.at - p;
>   float gu = dot(d, q.u);
>   float gv = dot(d, q.v);
>   for (int round = 0; round < 12; ++round) {
>     const float e = dot(q.u, q.u);
>     const float f = dot(q.u, q.v);
>     const float g = dot(q.v, q.v);
>     const bool stay_u = (s <= -0.5F && gu >= 0.0F) || (s >= 0.5F && gu <= 0.0F);
>     const bool stay_v = (t <= -0.5F && gv >= 0.0F) || (t >= 0.5F && gv <= 0.0F);
>     float a = e + dot(d, q.uu);
>     float m = f + dot(d, q.uv);
>     float b = g + dot(d, q.vv);
>     if (!(a > 0.0F && b > 0.0F && a * b - m * m > 1e-3F * e * g)) {
>       a = e;
>       m = f;
>       b = g;
>     }
>     float ds = 0.0F;
>     float dt = 0.0F;
>     if (!stay_u && !stay_v) {
>       const float det = a * b - m * m;
>       ds = (m * gv - b * gu) / det;
>       dt = (m * gu - a * gv) / det;
>       // Where the step leaves the piece, go along its side to the lowest place there.
>       const float s1 = clamp(s + ds);
>       const float t1 = clamp(t + dt);
>       if (s1 != s + ds) {
>         ds = s1 - s;
>         dt = -(gv + m * ds) / b;
>       } else if (t1 != t + dt) {
>         dt = t1 - t;
>         ds = -(gu + m * dt) / a;
>       }
>     } else if (!stay_u) {
>       ds = -gu / a;
>     } else if (!stay_v) {
>       dt = -gv / b;
>     }
>     const float s1 = clamp(s + ds);
>     const float t1 = clamp(t + dt);
>     const float moved = fabsf(s1 - s) + fabsf(t1 - t);
>     if (!(moved > 1e-7F)) {
>       break;
>     }
>     s = s1;
>     t = t1;
>     q = evaluate(c, s, t);
>     d = q.at - p;
>     gu = dot(d, q.u);
>     gv = dot(d, q.v);
>     if (moved < 2e-4F) {
>       break;  // the next step would be below rounding
>     }
>   }
>   const float r = sqrtf(dot(d, d));
>   const float err = piece.err + 4.0F * kEps * (fabsf(p.x) + fabsf(p.y) + fabsf(p.z));
>   // What the slope that is left can still mean, up to the sides of the piece.
>   const float drop = fminf(fminf((-0.5F - s) * gu, (0.5F - s) * gu), 0.0F) +
>                      fminf(fminf((-0.5F - t) * gv, (0.5F - t) * gv), 0.0F);
>   const float3 n = cross(q.u, q.v);
>   const float len = sqrtf(dot(n, n));
>   const float up = len > 0.0F ? -dot(d, n) / len : 0.0F;
>   // The least the second derivatives can be anywhere on the piece, and what they can then take off
>   // between the place found and a side of the piece.
>   const auto z = [&](int i, int j) { return fabsf(dot(d, c[i][j])); };
>   const float z21 = z(2, 1), z22 = z(2, 2), z23 = z(2, 3), z31 = z(3, 1), z32 = z(3, 2);
>   const float z12 = z(1, 2), z13 = z(1, 3), z33 = z(3, 3);
>   const float turn_uu = 2.0F * z21 + z22 + 0.5F * z23 + 6.0F * z(3, 0) + 3.0F * z31 + 1.5F * z32 +
>                         0.75F * z33;
>   const float turn_vv = 2.0F * z12 + z22 + 0.5F * z32 + 6.0F * z(0, 3) + 3.0F * z13 + 1.5F * z23 +
>                         0.75F * z33;
>   const float turn_uv = 2.0F * (z12 + z21 + z22) + 1.5F * (z13 + z31 + z23 + z32) + 1.125F * z33;
>   const float a = dot(q.u, q.u) + dot(d, q.uu) - piece.vary[0] - turn_uu - r * piece.loss[0];
>   const float m = fabsf(dot(q.u, q.v) + dot(d, q.uv)) + piece.vary[1] + turn_uv + r * piece.loss[1];
>   const float b = dot(q.v, q.v) + dot(d, q.vv) - piece.vary[2] - turn_vv - r * piece.loss[2];
>   const bool proven = a > 0.0F && b > 0.0F && a * b > 1.00001F * m * m;
>   const auto least = [m](float x, float y) {
>     const float at = y > m ? m / y : 1.0F;
>     return x + (y * at - 2.0F * m) * at;
>   };
>   const float bend = proven ? 0.0F : fminf(fminf(least(a, b), least(b, a)), 0.0F);
>   float lo = sqrtf(fmaxf(r * r + 2.0F * drop + bend, 0.0F)) - err;
>   lo = fmaxf(lo, 0.0F);
>   if (lo > state.best) {
>     return;
>   }
>   int in = kYes;
>   if (piece.root != kNone) {
>     const float uv[2] = {piece.uv[0] + piece.uv[1] * s, piece.uv[2] + piece.uv[3] * t};
>     in = inside(v, piece.root, uv);
>   }
>   if (in == kYes) {
>     state.best = fminf(state.best, r + err);
>   }
>   if (proven && in == kNo) {
>     if (r - lo > err + kGap) {
>       open_at = fminf(open_at, lo);  // not settled where the low point is
>     }
>     return;
>   }
>   const bool end = (s <= -0.5F && (piece.ends & 1) != 0) || (s >= 0.5F && (piece.ends & 2) != 0) ||
>                    (t <= -0.5F && (piece.ends & 4) != 0) || (t >= 0.5F && (piece.ends & 8) != 0);
>   if (proven && in == kMaybe && end) {
>     return;
>   }
>   if (r - lo > err + kGap) {
>     open_at = fminf(open_at, lo);
>   }
>   const int side = r > 4.0F * err && fabsf(up) > 0.9F * r ? (up > 0.0F ? 1 : -1) : 0;
>   state.add(lo, in == kYes ? r + err : kFar, side);
> }
>
> __device__ Answer answer(const View& v, const double4& query) {
>   const double3 at = make_double3(query.x, query.y, query.z);
>   const float3 p = make_float3(float(at.x - v.centre[0]), float(at.y - v.centre[1]),
>                                float(at.z - v.centre[2]));
>   const float rough = 2.0F * kEps * (fabsf(p.x) + fabsf(p.y) + fabsf(p.z));
>   State state;
>   state.best = float(query.w) * (1.0F + 2.0F * kEps);
>   float open_at = kFar;  // a place that is not settled, and may be this near
>   std::uint32_t stack[48];
>   float when[48];
>   int depth = 0;
>   int looks = 0;
>   std::uint32_t now = 0;
>   for (;;) {
>     // Down to a piece.
>     while ((now & kIsPiece) == 0) {
>       const Node& node = v.nodes[now];
>       float away[2];
>       for (int k = 0; k < 2; ++k) {
>         const float x = fmaxf(fmaxf(node.lo[k][0] - p.x, p.x - node.hi[k][0]), 0.0F);
>         const float y = fmaxf(fmaxf(node.lo[k][1] - p.y, p.y - node.hi[k][1]), 0.0F);
>         const float z = fmaxf(fmaxf(node.lo[k][2] - p.z, p.z - node.hi[k][2]), 0.0F);
>         away[k] = sqrtf(x * x + y * y + z * z) * (1.0F - 4.0F * kEps) - rough;
>       }
>       const int near = away[0] <= away[1] ? 0 : 1;
>       if (away[1 - near] <= state.best) {
>         when[depth] = away[1 - near];
>         stack[depth++] = node.child[1 - near];
>       }
>       if (away[near] <= state.best) {
>         now = node.child[near];
>         continue;
>       }
>       now = kNone;
>       break;
>     }
>     if (now != kNone) {
>       look(v, v.pieces[now & ~kIsPiece], at, state, open_at);
>       ++looks;
>     }
>     do {
>       --depth;
>     } while (depth >= 0 && when[depth] > state.best);
>     if (depth < 0 || looks > 4000) {
>       break;
>     }
>     now = stack[depth];
>   }
>   Answer out{kFar, state.best, 0, 0, std::uint16_t(looks)};
>   bool first = true;
>   if (float(query.w) * (1.0F - 2.0F * kEps) <= state.best) {
>     out.lo = float(query.w) * (1.0F - 2.0F * kEps);
>     first = false;
>   }
>   for (int i = 0; i < state.count; ++i) {
>     if (state.lo[i] > state.best) {
>       continue;
>     }
>     out.lo = fminf(out.lo, state.lo[i]);
>     out.side = first || out.side == state.side[i] ? std::int8_t(state.side[i]) : std::int8_t(0);
>     first = false;
>   }
>   out.open = open_at <= state.best || looks > 4000 ||
>                      out.hi - out.lo > 1e-4F
>                  ? 1
>                  : 0;
>   return out;
> }
>
> __global__ void ask(View v, const double4* points, Answer* out, int n) {
>   const int i = int(blockIdx.x * blockDim.x + threadIdx.x);
>   if (i < n) {
>     out[i] = answer(v, points[i]);
>   }
> }
>
> using Clock = std::chrono::steady_clock;
> double since(Clock::time_point from) {
>   return std::chrono::duration<double>(Clock::now() - from).count();
> }
>
> struct Memory {
>   std::vector<void*> all;
>   bool bad = false;
>
>   ~Memory() {
>     for (void* m : all) {
>       cudaFree(m);
>     }
>   }
>   template <class T>
>   T* room(std::size_t n) {
>     void* m = nullptr;
>     bad = bad || cudaMalloc(&m, std::max<std::size_t>(n, 1) * sizeof(T)) != cudaSuccess;
>     all.push_back(m);
>     return static_cast<T*>(m);
>   }
>   template <class T>
>   const T* copy(const std::vector<T>& from) {
>     T* to = room<T>(from.size());
>     if (!bad && !from.empty()) {
>       bad = cudaMemcpy(to, from.data(), from.size() * sizeof(T), cudaMemcpyHostToDevice) !=
>             cudaSuccess;
>     }
>     return to;
>   }
> };
>
> }  // namespace
>
> bool search(const Part& part, const std::vector<Query>& points, std::vector<Answer>& out,
>             double& kernel, double& total, std::string& why) {
>   Memory memory;
>   View v{};
>   std::copy(part.centre, part.centre + 3, v.centre);
>   v.pieces = memory.copy(part.pieces);
>   v.nodes = memory.copy(part.nodes);
>   v.sides = memory.copy(part.sides);
>   v.side_nodes = memory.copy(part.side_nodes);
>   const std::size_t n = points.size();
>   auto* in = memory.room<double4>(n);
>   auto* back = memory.room<Answer>(n);
>   if (memory.bad) {
>     why = "not enough memory";
>     return false;
>   }
>   out.resize(n);
>   cudaDeviceSynchronize();
>   const Clock::time_point start = Clock::now();
>   cudaMemcpy(in, points.data(), n * sizeof(Query), cudaMemcpyHostToDevice);
>   cudaDeviceSynchronize();
>   const Clock::time_point begun = Clock::now();
>   // In steps that stay far below the two seconds after which Windows restarts the GPU.
>   std::size_t step = 16384;
>   for (std::size_t at = 0; at < n;) {
>     const std::size_t now = std::min(step, n - at);
>     const Clock::time_point from = Clock::now();
>     ask<<<int((now + 63) / 64), 64>>>(v, in + at, back + at, int(now));
>     const cudaError_t e = cudaDeviceSynchronize();
>     if (e != cudaSuccess) {
>       why = cudaGetErrorString(e);
>       return false;
>     }
>     at += now;
>     if (since(from) < 0.1) {
>       step = std::min<std::size_t>(step * 4, 1U << 20);
>     } else if (since(from) > 0.5) {
>       step = std::max<std::size_t>(step / 4, 1024);
>     }
>   }
>   kernel = since(begun);
>   cudaMemcpy(out.data(), back, n * sizeof(Answer), cudaMemcpyDeviceToHost);
>   total = since(start);
>   return true;
> }
>
> }  // namespace fg::trial
> ```
<!-- context:end -->

## Connections
- [[Clock_3]] - `contains` [EXTRACTED]
- [[In]] - `contains` [EXTRACTED]
- [[Memory_2]] - `contains` [EXTRACTED]
- [[Spot]] - `contains` [EXTRACTED]
- [[State]] - `contains` [EXTRACTED]
- [[View_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[answer()]] - `contains` [EXTRACTED]
- [[ask()_3]] - `contains` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cross()_2]] - `contains` [EXTRACTED]
- [[cross2()_1]] - `contains` [EXTRACTED]
- [[cuda_runtime]] - `imports` [EXTRACTED]
- [[dot()_2]] - `contains` [EXTRACTED]
- [[evaluate()_3]] - `contains` [EXTRACTED]
- [[freeform_trial.h]] - `imports` [EXTRACTED]
- [[inside()_3]] - `contains` [EXTRACTED]
- [[look()_1]] - `contains` [EXTRACTED]
- [[operator-()_1]] - `contains` [EXTRACTED]
- [[search()]] - `contains` [EXTRACTED]
- [[since()_3]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_286