// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
#include "fieldgeom/process/float32.h"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

#include "fieldgeom/sweep/packed.h"

namespace fg::process {

namespace {

class Float32 final : public eval::Evaluator {
 public:
  Float32(Ask32 ask, bool stock) : ask_(std::move(ask)), stock_(stock) {}

  void eval(std::span<const Vec3> points, const eval::EvalOptions&,
            std::span<eval::Sample> out) const override {
    std::vector<sweep::f32::Query> queries;
    queries.reserve(points.size());
    for (const Vec3& p : points) queries.push_back(sweep::query_of(p));
    const std::vector<sweep::f32::Answer> said = run(queries);
    for (std::size_t i = 0; i < points.size() && i < out.size(); ++i) {
      const double lo = said[i].lo;
      const double hi = said[i].hi;
      eval::Sample s;
      if (!std::isfinite(lo) || !std::isfinite(hi)) {
        s.error_bound = std::numeric_limits<double>::infinity();
        s.status = eval::Status::Unknown;
      } else {
        s.value = 0.5 * lo + 0.5 * hi;
        s.error_bound = 0.5 * hi - 0.5 * lo;
        const bool exact = stock_ ? hi < 0.0 : lo > 0.0;
        s.status = exact ? eval::Status::Certified : eval::Status::BoundOnly;
      }
      out[i] = s;
    }
  }

  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override {
    std::vector<sweep::f32::Query> queries;
    queries.reserve(boxes.size());
    for (const Box3& b : boxes) queries.push_back(sweep::query_of(b));
    const std::vector<sweep::f32::Answer> said = run(queries);
    for (std::size_t i = 0; i < boxes.size() && i < out.size(); ++i) {
      out[i] = {static_cast<double>(said[i].lo), static_cast<double>(said[i].hi)};
    }
  }

 private:
  std::vector<sweep::f32::Answer> run(const std::vector<sweep::f32::Query>& queries) const {
    std::vector<sweep::f32::Answer> said(queries.size());
    std::string why;
    if (!ask_(queries, said, why)) {
      throw std::runtime_error(why.empty() ? "the float32 path failed" : why);
    }
    return said;
  }

  Ask32 ask_;
  bool stock_;
};

}  // namespace

std::unique_ptr<eval::Evaluator> make_float32_evaluator(Ask32 ask, bool stock) {
  if (!ask) {
    return nullptr;
  }
  return std::make_unique<Float32>(std::move(ask), stock);
}

}  // namespace fg::process
