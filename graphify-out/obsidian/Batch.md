---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 39"
location: "L149"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_39
---

# Batch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:149](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:149)

```cpp
// Where everything of one batch is. Filled step by step.
struct Batch {
  Plan plan;
  PartsT<float> parts;
  PartsT<double> exact;
  // The parents.
  const Place* parent;
  const float* parent_upper;
  const u32* parent_block;
  const u32* face0;
  const u32* use0;
  const u32* face;
  const u32* vote0;
  const u32* vote;
  const u32* use;
  u32 p0;
  // The children.
  Place* place;
  CellSum* cell;
  Fate* fate;
  // Children and their parent's uses, in chunks.
  u32* item0;
  u32* item_of;
  CellSum* item;
  u32* stay;  // how many of the chunk stay, and then where they go
  // Children and their parent's faces.
  u32* seg0;
  u32* seg_of;
  FaceSum* seg;
  Anchors<float>* rim;  // the points of the face's boundary nearest to q
  u32* keep;
  // And the boundaries of those faces, in chunks.
  u32* part0;
  u32* part_of;
  VoteSum* part;
  u32* left;
  // The new lists.
  u32* new_face;
  u32* new_vote0;
  u32* new_vote;
  u32* new_use;
  float* new_lower;
  float* new_limit;

  FG_HD u32 parent_of(u32 child) const { return p0 + child / 8; }
  FG_HD P<float> centre(u32 child) const { return low(centre_of(plan, place[child])); }
  FG_HD float H(u32 child) const { return static_cast<float>(corner_of(plan, place[child].level)); }
  FG_HD u32 ref_of(u32 s) const { return face0[parent_of(seg_of[s])] + (s - seg0[seg_of[s]]); }
  FG_HD const FaceT<float>& face_of(u32 ref) const { return parts.faces[face[ref] & ~kInBit]; }
  // What float32 may be off when a feature is compared with others.
  FG_HD float pad(float err) const {
    return 8.0F * err + static_cast<float>(10.0 * (plan.eps + kSame) + kStray);
  }
  FG_HD void corners(u32 child, Corners<float>& o) const {
    o.start(centre(child), static_cast<float>(half_of(plan, place[child].level) * (1.0 + 1e-6)));
  }

  FG_HD bool use_stays(u32 child, const P<float>& c, float h, const Corners<float>& at,
                       u32 id) const {
    const UseT<float>& u = parts.uses[id];
    const CurveT<float>& k = parts.curves[u.curve];
    const float T = cell[child].upper + 2.0F * h;
    const NearT<float> n = near_to(k, u.n, c);
    if (k.kind == kDark) {
      return n.dist - k.err <= T + static_cast<float>(plan.slack) + 0.01F;
    }
    return !(n.dist - k.err - k.off > T + pad(k.err)) && span(k, c, h) != kNone &&
           !(k.kind == kPoint && beaten(parts, u, c, h)) && !at.beats(c, k, n.x, pad(k.err));
  }
  FG_HD void feet(u32 s, const FaceT<float>& f, Corners<float>& o) const {
    Corners<float> at;
    corners(seg_of[s], at);
    feet_of(f, at, seg[s].q, H(seg_of[s]), seg[s].wide, o);
    o.measure(rim[s]);
  }
  FG_HD bool vote_stays(u32 s, const Corners<float>& at, u32 id) const {
    const FaceSum& f = seg[s];
    const UseT<float>& u = parts.uses[id];
    const CurveT<float>& k = parts.curves[u.curve];
    const NearT<float> n = near_to(k, u.n, f.q);
```
*… 120 more lines: [include/fieldgeom/brep/brick_tree.h:148-347](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:148)*
<!-- context:end -->

## Connections
- [[dot-H()]] - `method` [EXTRACTED]
- [[dot-centre()_1]] - `method` [EXTRACTED]
- [[dot-corners()_2]] - `method` [EXTRACTED]
- [[dot-decide()]] - `method` [EXTRACTED]
- [[dot-face_of()]] - `method` [EXTRACTED]
- [[dot-faces_from()]] - `method` [EXTRACTED]
- [[dot-feet()]] - `method` [EXTRACTED]
- [[dot-is_open()]] - `method` [EXTRACTED]
- [[dot-pad()]] - `method` [EXTRACTED]
- [[dot-parent_of()]] - `method` [EXTRACTED]
- [[dot-ref_of()]] - `method` [EXTRACTED]
- [[dot-use_stays()]] - `method` [EXTRACTED]
- [[dot-uses_from()]] - `method` [EXTRACTED]
- [[dot-vote_stays()]] - `method` [EXTRACTED]
- [[dot-votes_from()]] - `method` [EXTRACTED]
- [[dot-write()_2]] - `method` [EXTRACTED]
- [[Anchors]] - `references` [EXTRACTED]
- [[CellSum]] - `references` [EXTRACTED]
- [[FaceSum]] - `references` [EXTRACTED]
- [[Fate]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[Place_1]] - `references` [EXTRACTED]
- [[Plan]] - `references` [EXTRACTED]
- [[VoteSum]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[cell_3]] - `defines` [EXTRACTED]
- [[exact_6]] - `defines` [EXTRACTED]
- [[face_21]] - `defines` [EXTRACTED]
- [[face0_1]] - `defines` [EXTRACTED]
- [[fate_1]] - `defines` [EXTRACTED]
- [[item]] - `defines` [EXTRACTED]
- [[item0]] - `defines` [EXTRACTED]
- [[item_of]] - `defines` [EXTRACTED]
- [[keep]] - `defines` [EXTRACTED]
- [[left_2]] - `defines` [EXTRACTED]
- [[new_face]] - `defines` [EXTRACTED]
- [[new_limit]] - `defines` [EXTRACTED]
- [[new_lower]] - `defines` [EXTRACTED]
- [[new_use]] - `defines` [EXTRACTED]
- [[new_vote]] - `defines` [EXTRACTED]
- [[new_vote0]] - `defines` [EXTRACTED]
- [[p0_2]] - `defines` [EXTRACTED]
- [[parent_2]] - `defines` [EXTRACTED]
- [[parent_block]] - `defines` [EXTRACTED]
- [[parent_upper]] - `defines` [EXTRACTED]
- [[part_10]] - `defines` [EXTRACTED]
- [[part0]] - `defines` [EXTRACTED]
- [[part_of]] - `defines` [EXTRACTED]
- [[parts_4]] - `defines` [EXTRACTED]
- [[place_8]] - `defines` [EXTRACTED]
- [[plan_1]] - `defines` [EXTRACTED]
- [[rim_1]] - `defines` [EXTRACTED]
- [[seg]] - `defines` [EXTRACTED]
- [[seg0]] - `defines` [EXTRACTED]
- [[seg_of]] - `defines` [EXTRACTED]
- [[stay]] - `defines` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]
- [[use_6]] - `defines` [EXTRACTED]
- [[use0_1]] - `defines` [EXTRACTED]
- [[vote_2]] - `defines` [EXTRACTED]
- [[vote0_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_39