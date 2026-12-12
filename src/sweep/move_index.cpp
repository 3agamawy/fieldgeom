// Sign convention: NEGATIVE inside.
#include "fieldgeom/sweep/move_index.h"

#include <algorithm>
#include <numeric>
#include <vector>

namespace fg::sweep {

namespace {

class BoxTree final : public MoveIndex {
 public:
  BoxTree(std::span<const Entry> entries, std::span<const Box3> boxes,
          std::span<const double> rounds) {
    const std::size_t n = entries.size();
    // The middle of each box, and the entries in an order that the halving sorts as it goes.
    std::vector<Vec3> middle(n);
    std::vector<std::uint32_t> order(n);
    std::iota(order.begin(), order.end(), 0U);
    for (std::size_t i = 0; i < n; ++i) {
      middle[i] = 0.5 * boxes[i].lo + 0.5 * boxes[i].hi;
    }
    nodes_.reserve(2 * (n / kLeafEntries + 1));
    build(entries, boxes, rounds, middle, order, 0, n, 1);
    entries_.reserve(n);
    boxes_.reserve(n);
    rounds_.reserve(n);
    for (const std::uint32_t i : order) {
      entries_.push_back(entries[i]);
      boxes_.push_back(boxes[i]);
      rounds_.push_back(rounds[i]);
    }
  }

  std::span<const IndexNode> nodes() const override { return nodes_; }
  std::span<const Entry> entries() const override { return entries_; }
  std::span<const Box3> boxes() const override { return boxes_; }
  std::span<const double> rounds() const override { return rounds_; }
  IndexStats stats() const override {
    IndexStats s;
    s.entries = entries_.size();
    s.nodes = nodes_.size();
    s.leaves = leaves_;
    s.depth = depth_;
    s.bytes = nodes_.size() * sizeof(IndexNode) + entries_.size() * sizeof(Entry) +
              boxes_.size() * sizeof(Box3) + rounds_.size() * sizeof(double);
    return s;
  }

 private:
  // The node over order[lo, hi), and everything below it. Returns its number.
  std::uint32_t build(std::span<const Entry> entries, std::span<const Box3> boxes,
                      std::span<const double> rounds, const std::vector<Vec3>& middle,
                      std::vector<std::uint32_t>& order, std::size_t lo, std::size_t hi,
                      std::size_t depth) {
    const auto self = static_cast<std::uint32_t>(nodes_.size());
    nodes_.emplace_back();
    Box3 box = boxes[order[lo]];
    Vec3 least = middle[order[lo]];
    Vec3 most = least;
    std::uint32_t earliest = entries[order[lo]].move;
    double round = rounds[order[lo]];
    for (std::size_t i = lo + 1; i < hi; ++i) {
      const std::uint32_t e = order[i];
      box = hull(box, boxes[e]);
      const Vec3& c = middle[e];
      least = {std::min(least.x, c.x), std::min(least.y, c.y), std::min(least.z, c.z)};
      most = {std::max(most.x, c.x), std::max(most.y, c.y), std::max(most.z, c.z)};
      earliest = std::min(earliest, entries[e].move);
      round = std::max(round, rounds[e]);
    }
    nodes_[self].box = box;
    nodes_[self].round = round;
    nodes_[self].earliest = earliest;
    depth_ = std::max(depth_, depth);
    if (hi - lo <= kLeafEntries) {
      // Within a leaf by move and stage: what a standard library leaves of the halving above is
      // then no part of the tree.
      std::sort(order.begin() + static_cast<std::ptrdiff_t>(lo),
                order.begin() + static_cast<std::ptrdiff_t>(hi),
                [&](std::uint32_t a, std::uint32_t b) {
                  if (entries[a].move != entries[b].move) return entries[a].move < entries[b].move;
                  if (entries[a].stage != entries[b].stage) {
                    return entries[a].stage < entries[b].stage;
                  }
                  return a < b;
                });
      nodes_[self].first = static_cast<std::uint32_t>(lo);
      nodes_[self].count = static_cast<std::uint32_t>(hi - lo);
      ++leaves_;
      return self;
    }
    const Vec3 side = most - least;
    const int axis = side.x >= side.y && side.x >= side.z ? 0 : (side.y >= side.z ? 1 : 2);
    const auto key = [&](std::uint32_t e) {
      return axis == 0 ? middle[e].x : (axis == 1 ? middle[e].y : middle[e].z);
    };
    // By place along the longest side, and by move and stage where two are at the same place:
    // the order then depends on nothing but the entries.
    const auto before = [&](std::uint32_t a, std::uint32_t b) {
      const double ka = key(a);
      const double kb = key(b);
      if (ka != kb) return ka < kb;
      if (entries[a].move != entries[b].move) return entries[a].move < entries[b].move;
      if (entries[a].stage != entries[b].stage) return entries[a].stage < entries[b].stage;
      return a < b;
    };
    const std::size_t mid = lo + (hi - lo) / 2;
    std::nth_element(order.begin() + static_cast<std::ptrdiff_t>(lo),
                     order.begin() + static_cast<std::ptrdiff_t>(mid),
                     order.begin() + static_cast<std::ptrdiff_t>(hi), before);
    build(entries, boxes, rounds, middle, order, lo, mid, depth + 1);
    const std::uint32_t second = build(entries, boxes, rounds, middle, order, mid, hi, depth + 1);
    nodes_[self].second = second;
    return self;
  }

  std::vector<IndexNode> nodes_;
  std::vector<Entry> entries_;
  std::vector<Box3> boxes_;
  std::vector<double> rounds_;
  std::size_t leaves_ = 0;
  std::size_t depth_ = 0;
};

}  // namespace

std::shared_ptr<const MoveIndex> make_box_tree(std::span<const Entry> entries,
                                               std::span<const Box3> boxes,
                                               std::span<const double> rounds) {
  if (entries.empty() || entries.size() != boxes.size() || entries.size() != rounds.size()) {
    return nullptr;
  }
  return std::make_shared<BoxTree>(entries, boxes, rounds);
}

}  // namespace fg::sweep
