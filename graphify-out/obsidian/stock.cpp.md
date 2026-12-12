---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 123"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# stock.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/process/stock.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp) · 184 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Units: millimetres. Sign convention: NEGATIVE inside.
```

> [!abstract]- Full source (184 lines)
> ```cpp
> // Units: millimetres. Sign convention: NEGATIVE inside.
> #include "fieldgeom/process/stock.h"
>
> #include <algorithm>
> #include <cmath>
>
> namespace fg::process {
>
> namespace {
>
> // `node` placed by a chain of frames, the outermost first: one Transform for each, the innermost
> // next to the node.
> graph::NodeId placed(graph::Graph& g, graph::NodeId node, const std::vector<Frame3>& chain) {
>   for (auto it = chain.rbegin(); it != chain.rend(); ++it) {
>     const Frame3& f = *it;
>     const graph::Scalar numbers[12] = {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z,
>                                        f.y.x,      f.y.y,      f.y.z,      f.z.x, f.z.y, f.z.z};
>     const graph::NodeId in[1] = {node};
>     node = g.add(graph::Kind::Transform, in, numbers);
>   }
>   return node;
> }
>
> }  // namespace
>
> Claim claim_of(const eval::Sample& s) {
>   switch (s.status) {
>     case eval::Status::Certified:
>       return Claim::Exact;
>     case eval::Status::BoundOnly:
>       return Claim::AtLeast;
>     case eval::Status::Unknown:
>       break;
>   }
>   return Claim::CannotSay;
> }
>
> Answer is_above(const eval::Sample& s, double limit) {
>   if (s.status == eval::Status::Certified) {
>     if (s.value - s.error_bound > limit) return Answer::Yes;
>     if (s.value + s.error_bound <= limit) return Answer::No;
>     return Answer::CannotSay;
>   }
>   if (s.status == eval::Status::BoundOnly) {
>     // Outside and at least so far: the distance is at least value - error_bound. Inside and at
>     // least so deep: it is at most value + error_bound.
>     if (s.value > 0.0 && s.value - s.error_bound > limit) return Answer::Yes;
>     if (s.value < 0.0 && s.value + s.error_bound <= limit) return Answer::No;
>   }
>   return Answer::CannotSay;
> }
>
> Answer is_below(const eval::Sample& s, double limit) {
>   if (s.status == eval::Status::Certified) {
>     if (s.value + s.error_bound < limit) return Answer::Yes;
>     if (s.value - s.error_bound >= limit) return Answer::No;
>     return Answer::CannotSay;
>   }
>   if (s.status == eval::Status::BoundOnly) {
>     if (s.value < 0.0 && s.value + s.error_bound < limit) return Answer::Yes;
>     if (s.value > 0.0 && s.value - s.error_bound >= limit) return Answer::No;
>   }
>   return Answer::CannotSay;
> }
>
> Stock::Stock(Frames frames, FrameId frame, graph::Graph base, graph::NodeId root,
>              compile::Resources resources)
>     : frames_(std::move(frames)),
>       frame_(frame),
>       base_(std::move(base)),
>       root_(root),
>       resources_(std::move(resources)) {}
>
> Stock::Stock(graph::Graph base, graph::NodeId root, compile::Resources resources)
>     : Stock(Frames(), Frames::machine(), std::move(base), root, std::move(resources)) {}
>
> bool Stock::cut(const sweep::Profile& tool, std::vector<sweep::Move> moves, FrameId programmed_in,
>                 std::string* why) {
>   if (!frames_.has(programmed_in)) {
>     if (why != nullptr) *why = "the frame the moves are given in does not exist";
>     return false;
>   }
>   std::shared_ptr<const sweep::Swept> swept = sweep::Swept::make(tool, std::move(moves), why);
>   if (swept == nullptr) {
>     return false;
>   }
>   const std::uint64_t n = swept->moves().size();
>   cuts_.push_back({std::move(swept), programmed_in, moves_ + 1});
>   moves_ += n;
>   return true;
> }
>
> bool Stock::cut(const sweep::Profile& tool, std::vector<sweep::Move> moves, std::string* why) {
>   return cut(tool, std::move(moves), frame_, why);
> }
>
> std::vector<Stock::Cut> Stock::parts(std::uint64_t state, bool sweeps) const {
>   std::vector<Cut> out;
>   for (const Cut& c : cuts_) {
>     if (c.first > state) break;
>     const std::uint64_t done =
>         std::min<std::uint64_t>(c.swept->moves().size(), state - c.first + 1);
>     Cut part = c;
>     if (done != c.swept->moves().size()) part.swept = c.swept->first(done);
>     if (every_move_) part.swept = part.swept->asking_every_move();
>     const bool known = std::any_of(out.begin(), out.end(),
>                                    [&](const Cut& k) { return k.swept->id() == part.swept->id(); });
>     if (!sweeps || !known) out.push_back(std::move(part));
>   }
>   return out;
> }
>
> compile::Compiled Stock::program(std::uint64_t state) const {
>   compile::Compiled none;
>   if (state > moves_) {
>     Diagnostic d;
>     d.severity = Severity::Error;
>     d.code = "stock.state";
>     d.message = "the stock has no state " + std::to_string(state) + ": its newest is " +
>                 std::to_string(moves_);
>     d.effect = "Nothing was compiled.";
>     none.diagnostics.push_back(std::move(d));
>     return none;
>   }
>   const std::vector<Cut> cuts = parts(state, false);
>   graph::Graph g = base_;
>   std::vector<graph::NodeId> inputs = {placed(g, root_, frames_.chain(frame_))};
>   for (const Cut& c : cuts) {
>     graph::ResourceId id;
>     id.hash = c.swept->id();
>     inputs.push_back(placed(g, g.add_sweep(id), frames_.chain(c.frame)));
>   }
>   const graph::NodeId root =
>       inputs.size() == 1 ? inputs[0] : g.add(graph::Kind::Difference, inputs, {});
>   const compile::Sweeps lookup = [&](const graph::ResourceId& id) {
>     for (const Cut& c : cuts) {
>       if (c.swept->id() == id.hash) return c.swept;
>     }
>     return std::shared_ptr<const sweep::Swept>();
>   };
>   return compile::compile(g, root, resources_, {}, lookup);
> }
>
> FramedField Stock::field(std::uint64_t state) const {
>   return {Frames::machine(), program(state).program};
> }
>
> std::vector<StockSample> Stock::probe(std::span<const Placed> points, std::uint64_t state) const {
>   const FramedField f = field(state);
>   std::vector<eval::Sample> samples(points.size());
>   if (f.program == nullptr || process::probe(frames_, f, points, samples, Mixing::Move)) {
>     return {};
>   }
>   std::vector<StockSample> out(points.size());
>   for (std::size_t i = 0; i < points.size(); ++i) {
>     out[i] = {samples[i], state, claim_of(samples[i])};
>   }
>   return out;
> }
>
> std::uint64_t Stock::move_of(PatchId record, std::uint64_t state) const {
>   if (record.role() != SurfaceRole::SweptCut || state > moves_) {
>     return 0;
>   }
>   const std::vector<Cut> sweeps = parts(state, true);
>   if (record.parent_b() >= sweeps.size()) {
>     return 0;
>   }
>   return sweeps[record.parent_b()].first + record.op_id();
> }
>
> SurfaceRole Stock::zone_of(PatchId record, std::uint64_t state) const {
>   if (record.role() != SurfaceRole::SweptCut || state > moves_) {
>     return SurfaceRole::None;
>   }
>   const std::vector<Cut> sweeps = parts(state, true);
>   if (record.parent_b() >= sweeps.size()) {
>     return SurfaceRole::None;
>   }
>   const auto& stages = sweeps[record.parent_b()].swept->tool().stages;
>   return record.parent_a() < stages.size() ? stages[record.parent_a()].role : SurfaceRole::None;
> }
>
> }  // namespace fg::process
> ```
<!-- context:end -->

## Connections
- [[StockStock()]] - `contains` [EXTRACTED]
- [[Stockcut()]] - `contains` [EXTRACTED]
- [[Stockfield()]] - `contains` [EXTRACTED]
- [[Stockmove_of()]] - `contains` [EXTRACTED]
- [[Stockparts()]] - `contains` [EXTRACTED]
- [[Stockprobe()]] - `contains` [EXTRACTED]
- [[Stockprogram()]] - `contains` [EXTRACTED]
- [[Stockzone_of()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[claim_of()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[is_above()]] - `contains` [EXTRACTED]
- [[is_below()]] - `contains` [EXTRACTED]
- [[placed()]] - `contains` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123