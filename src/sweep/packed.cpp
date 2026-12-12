// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
#include "fieldgeom/sweep/packed.h"

#include <algorithm>
#include <cmath>
#include <thread>

#include "fieldgeom/core/interval.h"

namespace fg::sweep {

namespace {

using f32::F;
using M = IntervalMath<float>;

// A float32 range that contains the float64 one. The stepping is that of interval_math.h.
F enclose(const Interval& a) {
  float lo = static_cast<float>(a.lo());
  float hi = static_cast<float>(a.hi());
  if (static_cast<double>(lo) > a.lo()) lo = M::down(lo);
  if (static_cast<double>(hi) < a.hi()) hi = M::up(hi);
  return {lo, hi};
}
bool finite(const F& a) { return std::isfinite(a.lo) && std::isfinite(a.hi); }

// A number as at + rest, from the centre.
bool place(double x, double centre, float& at, F& rest) {
  const Interval d = Interval(x) - Interval(centre);
  at = static_cast<float>(d.mid());
  if (!std::isfinite(at)) return false;
  const Interval left = d - Interval(static_cast<double>(at));
  rest = enclose(left);
  return finite(rest);
}

}  // namespace

std::shared_ptr<const Packed> Packed::make(const Swept& swept, const Vec3& centre,
                                           const Box3* block, std::string* why) {
  const auto refuse = [&](const char* what) {
    if (why != nullptr) *why = what;
    return std::shared_ptr<const Packed>();
  };
  const double c[3] = {centre.x, centre.y, centre.z};
  if (!std::isfinite(c[0]) || !std::isfinite(c[1]) || !std::isfinite(c[2])) {
    return refuse("the centre is not finite");
  }
  const MoveIndex& index = swept.index();
  if (index.stats().depth + 2 > static_cast<std::size_t>(f32::kStack)) {
    return refuse("the index of the moves is deeper than the float32 kernel walks");
  }
  std::shared_ptr<Packed> out(new Packed());
  for (int i = 0; i < 3; ++i) out->frame_.centre[i] = c[i];

  for (const Stage& s : swept.tool().stages) {
    const f32::Stage t{enclose(s.radius),
                       enclose(s.corner),
                       enclose(s.bottom),
                       enclose(s.top),
                       enclose(s.radius - s.corner),
                       enclose(s.bottom + s.corner)};
    if (!finite(t.radius) || !finite(t.corner) || !finite(t.bottom) || !finite(t.top) ||
        !finite(t.inner) || !finite(t.knee)) {
      return refuse("a number of the tool does not fit float32");
    }
    out->stages_.push_back(t);
  }

  out->moves_.reserve(swept.moves().size());
  for (std::size_t i = 0; i < swept.moves().size(); ++i) {
    const Vec3& from = swept.moves()[i].from;
    const IVec3& span = swept.spans()[i];
    const double at[3] = {from.x, from.y, from.z};
    const Interval over[3] = {span.x, span.y, span.z};
    f32::Move m{};
    for (int k = 0; k < 3; ++k) {
      m.span[k] = enclose(over[k]);
      if (!place(at[k], c[k], m.at[k], m.rest[k]) || !finite(m.span[k])) {
        return refuse("a move does not fit float32");
      }
    }
    out->moves_.push_back(m);
  }

  // A box from the centre, rounded outward, and how far around it the entry reaches, rounded up.
  const auto box_of = [&](const Box3& b, double round, float* lo, float* hi, float& around) {
    const double low[3] = {b.lo.x, b.lo.y, b.lo.z};
    const double high[3] = {b.hi.x, b.hi.y, b.hi.z};
    bool ok = true;
    for (int k = 0; k < 3; ++k) {
      lo[k] = enclose(Interval(low[k]) - Interval(c[k])).lo;
      hi[k] = enclose(Interval(high[k]) - Interval(c[k])).hi;
      ok = ok && std::isfinite(lo[k]) && std::isfinite(hi[k]);
    }
    around = enclose(Interval(round)).hi;
    return ok && std::isfinite(around);
  };
  out->nodes_.reserve(index.nodes().size());
  for (const IndexNode& n : index.nodes()) {
    f32::Node t{};
    if (!box_of(n.box, n.round, t.lo, t.hi, t.round)) {
      return refuse("a box of the index does not fit float32");
    }
    t.second = n.second;
    t.first = n.first;
    t.count = n.count;
    out->nodes_.push_back(t);
  }
  out->entries_.reserve(index.entries().size());
  for (std::size_t i = 0; i < index.entries().size(); ++i) {
    f32::Entry t{};
    if (!box_of(index.boxes()[i], index.rounds()[i], t.lo, t.hi, t.round)) {
      return refuse("a box of the index does not fit float32");
    }
    t.move = index.entries()[i].move;
    t.stage = index.entries()[i].stage;
    out->entries_.push_back(t);
  }

  if (block != nullptr) {
    const double corner[6] = {block->lo.x, block->lo.y, block->lo.z,
                              block->hi.x, block->hi.y, block->hi.z};
    for (int k = 0; k < 6; ++k) {
      if (!place(corner[k], c[k % 3], out->frame_.block_at[k], out->frame_.block_rest[k])) {
        return refuse("the block does not fit float32");
      }
    }
    out->frame_.has_block = 1U;
    out->has_block_ = true;
  }
  return out;
}

f32::View Packed::view() const {
  f32::View v = frame_;
  v.stages = stages_.data();
  v.moves = moves_.data();
  v.nodes = nodes_.data();
  v.entries = entries_.data();
  v.entry_count = static_cast<std::uint32_t>(entries_.size());
  return v;
}

std::size_t Packed::bytes() const {
  return stages_.size() * sizeof(f32::Stage) + moves_.size() * sizeof(f32::Move) +
         nodes_.size() * sizeof(f32::Node) + entries_.size() * sizeof(f32::Entry);
}

void Packed::answer(std::span<const f32::Query> queries, std::span<f32::Answer> out, bool every,
                    unsigned threads) const {
  const f32::View v = view();
  const std::size_t n = std::min(queries.size(), out.size());
  const auto run = [&](std::size_t from, std::size_t to) {
    for (std::size_t i = from; i < to; ++i) {
      out[i] = f32::answer(v, queries[i], every);
    }
  };
  threads = static_cast<unsigned>(
      std::min<std::size_t>(std::max(1U, threads), std::max<std::size_t>(1, n)));
  if (threads <= 1) {
    run(0, n);
    return;
  }
  std::vector<std::thread> workers;
  for (unsigned t = 0; t < threads; ++t) {
    workers.emplace_back(run, n * t / threads, n * (t + 1) / threads);
  }
  for (std::thread& w : workers) w.join();
}

f32::Query query_of(const Vec3& p) {
  f32::Query q{};
  q.at[0] = p.x;
  q.at[1] = p.y;
  q.at[2] = p.z;
  return q;
}

f32::Query query_of(const Box3& box) {
  const double lo[3] = {box.lo.x, box.lo.y, box.lo.z};
  const double hi[3] = {box.hi.x, box.hi.y, box.hi.z};
  f32::Query q{};
  for (int k = 0; k < 3; ++k) {
    const double middle = 0.5 * lo[k] + 0.5 * hi[k];
    q.at[k] = middle;
    const double reach = std::max((Interval(hi[k]) - Interval(middle)).hi(),
                                  (Interval(middle) - Interval(lo[k])).hi());
    q.rad[k] = reach > 0.0 ? enclose(Interval(reach)).hi : 0.0F;
  }
  return q;
}

}  // namespace fg::sweep
