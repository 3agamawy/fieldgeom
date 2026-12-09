---
source_file: "src/api/gpu_evaluator.h"
type: "code"
community: "Community 337"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_337
---

# .create()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::GpuEvaluator::create` · in [[gpu_evaluator.h]] · [src/api/gpu_evaluator.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.h:33)

```cpp
  // Null, with `why`: there is no card, or the field is not made of closed solids in their places.
  // `memory`: the bytes the card may take (EngineConfig::gpu_memory), 0 for what it has free.
  static std::shared_ptr<GpuEvaluator> create(std::shared_ptr<const compile::Program> program,
                                              unsigned threads, std::string& why,
                                              std::uint64_t memory = 0);
```

Defined at [src/api/gpu_evaluator.cpp:129](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:129):

```cpp
std::shared_ptr<GpuEvaluator> GpuEvaluator::create(std::shared_ptr<const compile::Program> program,
                                                   unsigned threads, std::string& why,
                                                   std::uint64_t memory) {
  if (gpu::devices() == 0) {
    why = "there is no graphics card to use";
    return nullptr;
  }
  const Clock::time_point start = Clock::now();
  const std::size_t limit = room_on_card(memory);
  std::vector<gpu::Place> places;
  for (const compile::Instr& i : program->tape) {
    if (i.op != compile::Op::Leaf && i.op != compile::Op::Min) {
      why = "the field is more than solids in their places";
      return nullptr;
    }
  }
  if (program->leaves.empty() || program->leaves.size() > kMostPlaces) {
    why = program->leaves.empty() ? "there is no solid" : "there are too many placed solids";
    return nullptr;
  }
  std::shared_ptr<GpuEvaluator> out(new GpuEvaluator());
  for (std::uint32_t i = 0; i < program->leaves.size(); ++i) {
    const compile::Leaf& leaf = program->leaves[i];
    gpu::Place place;
    if (leaf.kind != compile::LeafKind::FaceSet || !frame_of(leaf.place, place.at)) {
      why = "the field is more than solids in their places";
      return nullptr;
    }
    place.solid = leaf.resource;
    place.box = program->face_sets[leaf.resource]->info().bounds;
    places.push_back(place);
    out->impl_->leaf.push_back(i);
  }
  // Around several solids there are points that are near to none of them.
  brep::BrickOptions options = places.size() > 1 ? brep::motion_options() : brep::BrickOptions{};
  options.threads = threads;
  options.cells =
      static_cast<std::uint32_t>(kMostCells / std::max<std::size_t>(1, program->face_sets.size()));
  // One solid where it was read can go to the card a part of space at a time.
  const bool one = program->face_sets.size() == 1 && places.size() == 1 && places[0].at == Frame3{};
  std::vector<std::shared_ptr<gpu::BrickEngine>> solids;
  std::uint64_t held = 0;
  for (const std::shared_ptr<const brep::FaceSet>& set : program->face_sets) {
    const std::shared_ptr<const brep::brick::Tables> tables = brep::brick_tables(*set, options);
    if (tables == nullptr) {
      why = "a solid is not closed, or has a face without a box";
      return nullptr;
    }
    // The allowance the bricks were proven with, which is also the reference's: about twice the
    // largest gap of the file. One gap alone would state too little.
    out->impl_->slack = std::max(out->impl_->slack, tables->plan.slack);
    double seconds = 0.0;
    solids.push_back(gpu::BrickEngine::build(*tables, seconds, why, 0, limit));
    if (solids.back() == nullptr && one && gpu::short_of_memory(why)) {
      const std::string first = why;
      const double slack = out->impl_->slack;
      out = in_parts(program, options, limit, why);
      if (out == nullptr) {
        why = first + "; " + why;
        return nullptr;
      }
      out->impl_->slack = slack;
      out->impl_->leaf.push_back(0);
      break;
    }
    if (solids.back() == nullptr) return nullptr;
    held += solids.back()->bytes();
  }
  if (out->impl_->whole == nullptr) {
    out->impl_->card = gpu::BrickEngine::join(std::move(solids), places, why);
    if (out->impl_->card == nullptr) return nullptr;
    out->impl_->use.groups = 1;
    out->impl_->use.memory = held;
  }
  out->impl_->threads = std::max(1U, threads);
  out->impl_->reference = eval::make_reference_evaluator(program, threads);
  out->impl_->program = std::move(program);
  out->impl_->use.used = true;
  out->impl_->use.device = out->impl_->card->device();
  out->impl_->use.preparing = std::chrono::duration<double>(Clock::now() - start).count();
```
<!-- context:end -->

## Connections
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-in_parts()]] - `calls` [INFERRED]
- [[GpuEvaluator]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[room_on_card()]] - `calls` [EXTRACTED]
- [[shared_ptr_28]] - `references` [EXTRACTED]
- [[string_77]] - `references` [EXTRACTED]
- [[uint64_t_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_337