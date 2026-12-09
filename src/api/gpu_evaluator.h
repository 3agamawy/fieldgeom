// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The field of a scene on the graphics card (docs/reports/STEP5.md, stage 3).
#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#include "fieldgeom/api/engine.h"
#include "fieldgeom/api/scene.h"
#include "fieldgeom/compile/program.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/gpu/brick_engine.h"

namespace fg::api {

// An evaluator that uses the card.
class CardEvaluator : public eval::Evaluator {
 public:
  virtual GpuUse use() const = 0;  // since it was made
};

// Answers points on the card where EvalOptions::within_mm allows it. The reference answers the
// rest: what the card cannot certify, or not well enough.
class GpuEvaluator final : public CardEvaluator {
 public:
  // Null, with `why`: there is no card, or the field is not made of closed solids in their places.
  // `memory`: the bytes the card may take, 0 for what it has free. When they were too few,
  // `needed` (if given) says how many it would need at least.
  static std::shared_ptr<GpuEvaluator> create(std::shared_ptr<const compile::Program> program,
                                              unsigned threads, std::string& why,
                                              std::uint64_t memory = 0,
                                              std::uint64_t* needed = nullptr);
  ~GpuEvaluator() override;

  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override;
  void range(std::span<const Box3> boxes, std::span<eval::Range> out) const override;
  std::size_t batch() const override;

  GpuUse use() const override;

 private:
  static std::shared_ptr<GpuEvaluator> make(std::shared_ptr<const compile::Program> program,
                                            unsigned threads, std::string& why,
                                            std::uint64_t memory, std::uint64_t& needed);
  static std::shared_ptr<GpuEvaluator> in_parts(std::shared_ptr<const compile::Program> program,
                                                const brep::BrickOptions& options,
                                                std::size_t limit, std::string& why,
                                                std::uint64_t& needed);
  void by_parts(std::span<const Vec3> points, std::span<brep::brick::Answer> out) const;
  GpuEvaluator();
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

// What a job wants of a design. It makes no difference for an import.
enum class Way {
  Formula,  // the formula alone
  Exact,    // the formula, and its faces for what that is not certain of
  Faces     // the faces alone
};

// The memory the bricks of all scenes of an engine share (EngineConfig::gpu_memory).
class CardBudget {
 public:
  // `given`: EngineConfig::gpu_memory. 0: learnt now.
  explicit CardBudget(std::uint64_t given);
  MemoryUse use() const;
  // What the next scene may take: what is left less a quarter of the whole, kept for smaller
  // files, or all that is left once no more than that quarter is.
  std::uint64_t share() const;
  void take(const void* who, std::uint64_t bytes);
  void give_back(const void* who);
  // Held while a scene's bricks are made, so that each sees what those before it took.
  std::mutex building;

 private:
  std::uint64_t allowed_ = 0;
  std::string from_;
  mutable std::mutex mutex_;
  std::vector<std::pair<const void*, std::uint64_t>> taken_;
};

// The faces of a design on the card, made the first time somebody needs them, within what the
// budget allows then. Its memory goes back to the budget when it is destroyed.
class DesignBricks {
 public:
  DesignBricks(std::shared_ptr<const Scene> scene, unsigned threads,
               std::shared_ptr<CardBudget> budget)
      : scene_(std::move(scene)), threads_(threads), budget_(std::move(budget)) {}
  ~DesignBricks();
  DesignBricks(const DesignBricks&) = delete;
  DesignBricks& operator=(const DesignBricks&) = delete;
  std::shared_ptr<GpuEvaluator> get(std::string& why);
  std::shared_ptr<GpuEvaluator> made() const;  // null: not yet
  // Not made for lack of memory: the bytes they would need at least. 0 otherwise.
  std::uint64_t needed() const;

 private:
  std::shared_ptr<const Scene> scene_;
  unsigned threads_;
  std::shared_ptr<CardBudget> budget_;
  mutable std::mutex mutex_;
  bool tried_ = false;
  std::shared_ptr<GpuEvaluator> made_;
  std::string why_;
  std::uint64_t needed_ = 0;
};

// The card with the formula of one design at a time, for every evaluator that uses one.
struct FormulaCard {
  std::mutex mutex;
  std::shared_ptr<gpu::BrickEngine> engine;
  std::uint64_t next = 1;
  std::uint64_t loaded = 0;  // whose formula is there
};

// The evaluators of every scene that was asked about and not forgotten, so that the next job on
// one need not prepare it again (plans/P6.md, item 1).
struct GpuKeeper {
  explicit GpuKeeper(std::uint64_t memory = 0) : budget_(std::make_shared<CardBudget>(memory)) {}
  // Null with `use.why`, and `use.needed` when it was for lack of memory.
  std::shared_ptr<CardEvaluator> get(const std::shared_ptr<const Scene>& scene, Way way,
                                     unsigned threads, GpuUse& use);
  void forget(const compile::Program* program);
  MemoryUse memory() const { return budget_->use(); }

 private:
  struct Kept {
    bool tried = false;
    std::shared_ptr<CardEvaluator> evaluator;
    std::string why;
  };
  struct Held {
    std::shared_ptr<const compile::Program> program;
    std::array<Kept, 3> kept;
    std::shared_ptr<DesignBricks> bricks;
  };
  std::shared_ptr<CardBudget> budget_;
  std::mutex mutex_;
  std::vector<Held> held_;
  std::shared_ptr<FormulaCard> card_ = std::make_shared<FormulaCard>();
};

}  // namespace fg::api
