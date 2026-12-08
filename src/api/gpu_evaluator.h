// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The field of a scene on the graphics card (docs/reports/STEP5.md, stage 3).
#pragma once

#include <memory>
#include <mutex>
#include <string>

#include "fieldgeom/api/engine.h"
#include "fieldgeom/compile/program.h"
#include "fieldgeom/eval/evaluator.h"

namespace fg::api {

// Answers points on the card where EvalOptions::within_mm allows it. The reference answers the
// rest: what the card cannot certify, or not well enough.
class GpuEvaluator final : public eval::Evaluator {
 public:
  // Null, with `why`: there is no card, or the field is not made of closed solids in their places.
  static std::shared_ptr<GpuEvaluator> create(std::shared_ptr<const compile::Program> program,
                                              unsigned threads, std::string& why);
  ~GpuEvaluator() override;

  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override;
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
  std::size_t batch() const override;

  GpuUse use() const;  // since it was made

 private:
  GpuEvaluator();
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

// The evaluator of the scene that was asked about last, so that the next job on it need not prepare
// it again.
struct GpuKeeper {
  std::shared_ptr<GpuEvaluator> get(const std::shared_ptr<const compile::Program>& program,
                                    unsigned threads, std::string& why);

 private:
  std::mutex mutex_;
  std::shared_ptr<const compile::Program> program_;
  std::shared_ptr<GpuEvaluator> evaluator_;
  std::string why_;
};

}  // namespace fg::api
