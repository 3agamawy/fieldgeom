---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 14"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# Swept

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:84](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:84)

```cpp
class Swept {
 public:
  // Null, with `why` filled in, when the tool or a move cannot be used: see problem_of(), and
  // every move must have finite ends. At least one move.
  static std::shared_ptr<const Swept> make(Profile tool, std::vector<Move> moves,
                                           std::string* why = nullptr);

  // A move whose box is certainly farther than the best answer so far is not asked. That changes
  // no bit of the answer: the lower end of every move is never below what its box says.
  SweptSample eval(const Vec3& p) const { return sample(p, cull_); }
  SweptRange range(const IVec3& box) const { return over(box, cull_); }
  // The same with every move asked. For the tests that compare the two.
  SweptSample eval_all(const Vec3& p) const { return sample(p, false); }
  SweptRange range_all(const IVec3& box) const { return over(box, false); }

  const Profile& tool() const { return tool_; }
  std::span<const Move> moves() const { return moves_; }
  const Box3& bounds() const { return bounds_; }                  // contains the whole swept solid
  const std::array<std::uint8_t, 32>& id() const { return id_; }  // a hash of tool and moves
  // The same tool along the first `count` moves only. Null when count is 0 or too large.
  std::shared_ptr<const Swept> first(std::size_t count) const;
  // The same swept solid, whose eval() and range() ask every move. The same id.
  std::shared_ptr<const Swept> asking_every_move() const;
  // How many of the moves a point has to ask: those whose box is not certainly farther than the
  // answer. For reports.
  std::size_t asked(const Vec3& p) const;

 private:
  struct Plain {
    Interval value;
    std::uint32_t move = 0;
    std::uint32_t stage = 0;
    double at = 0.0;
  };
  Swept() = default;
  Plain plain(const IVec3& p, bool cull, bool box) const;
  SweptSample sample(const Vec3& p, bool cull) const;
  SweptRange over(const IVec3& box, bool cull) const;

  Profile tool_;
  std::vector<Move> moves_;
  std::vector<Box3> boxes_;   // by move: a box that contains what the tool sweeps on that move
  std::vector<IVec3> spans_;  // by move: to - from
  Box3 bounds_;
  std::array<std::uint8_t, 32> id_{};
  bool cull_ = true;
};
```
<!-- context:end -->

## Connections
- [[dot-Swept()_2]] - `method` [EXTRACTED]
- [[dot-asked()_1]] - `method` [EXTRACTED]
- [[dot-asking_every_move()]] - `method` [EXTRACTED]
- [[dot-bounds()]] - `method` [EXTRACTED]
- [[dot-eval()_12]] - `method` [EXTRACTED]
- [[dot-eval_all()]] - `method` [EXTRACTED]
- [[dot-first()]] - `method` [EXTRACTED]
- [[dot-id()_2]] - `method` [EXTRACTED]
- [[dot-make()_1]] - `method` [EXTRACTED]
- [[dot-moves()]] - `method` [EXTRACTED]
- [[dot-over()]] - `method` [EXTRACTED]
- [[dot-range()_10]] - `method` [EXTRACTED]
- [[dot-range_all()]] - `method` [EXTRACTED]
- [[dot-sample()]] - `method` [EXTRACTED]
- [[dot-tool()]] - `method` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Move]] - `references` [EXTRACTED]
- [[Plain_1]] - `method` [EXTRACTED]
- [[Profile_5]] - `references` [EXTRACTED]
- [[Stockparts()]] - `references` [INFERRED]
- [[Sweptasked()]] - `method` [EXTRACTED]
- [[Sweptasking_every_move()]] - `method` [EXTRACTED]
- [[Sweptfirst()]] - `method` [EXTRACTED]
- [[Sweptmake()]] - `method` [EXTRACTED]
- [[Sweptover()]] - `method` [EXTRACTED]
- [[Sweptsample()]] - `method` [EXTRACTED]
- [[array_4]] - `references` [EXTRACTED]
- [[boxes_]] - `defines` [EXTRACTED]
- [[cull_]] - `defines` [EXTRACTED]
- [[spans_]] - `defines` [EXTRACTED]
- [[sweep.h]] - `contains` [EXTRACTED]
- [[uint8_t_6]] - `references` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14