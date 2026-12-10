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
  Patches patches;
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

  template <class Limit, class See>
  FG_HD bool pieces_of(const UseT<float>& u, u32 child, int tries, const Limit& limit,
                       const See& see) const {
    const P<double> c = centre_of(plan, place[child]);
    return each_piece(patches, u.by, plan.mid.x + c.x, plan.mid.y + c.y, plan.mid.z + c.z,
                      {0.0F, 0.0F, 0.0F}, 0.0F, tries, limit, see);
  }
  // A place of a part of a freeform face, nearer than `reach` to the centre of a child and about
  // the nearest. A little nearer is not worth a longer search. Without one, far is `reach`.
  struct OnPatch {
    float far;
    P<float> x;
  };
  FG_HD OnPatch on_patch(const UseT<float>& u, u32 child, float reach) const {
    const P<float> at = centre(child);
    const float little = 0.25F * H(child);
    OnPatch o{reach, at};
    float limit = reach;
    pieces_of(
        u, child, kTriesToFind, [&limit] { return limit; },
        [&](const PatchFootF& f) {
          if (f.told == kHere && f.far < o.far) {
```
*… 163 more lines: [include/fieldgeom/brep/brick_tree.h:148-390](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:148)*
<!-- context:end -->

## Connections
- [[dot-H()]] - `method` [EXTRACTED]
- [[dot-centre()_1]] - `method` [EXTRACTED]
- [[dot-corners()_4]] - `method` [EXTRACTED]
- [[dot-decide()]] - `method` [EXTRACTED]
- [[dot-face_of()]] - `method` [EXTRACTED]
- [[dot-faces_from()]] - `method` [EXTRACTED]
- [[dot-feet()]] - `method` [EXTRACTED]
- [[dot-is_open()]] - `method` [EXTRACTED]
- [[dot-on_patch()]] - `method` [EXTRACTED]
- [[dot-pad()]] - `method` [EXTRACTED]
- [[dot-parent_of()]] - `method` [EXTRACTED]
- [[dot-patch_near()]] - `method` [EXTRACTED]
- [[dot-pieces_of()]] - `method` [EXTRACTED]
- [[dot-ref_of()]] - `method` [EXTRACTED]
- [[dot-use_stays()]] - `method` [EXTRACTED]
- [[dot-uses_from()]] - `method` [EXTRACTED]
- [[dot-vote_stays()]] - `method` [EXTRACTED]
- [[dot-votes_from()]] - `method` [EXTRACTED]
- [[dot-write()_3]] - `method` [EXTRACTED]
- [[Anchors]] - `references` [EXTRACTED]
- [[CellSum]] - `references` [EXTRACTED]
- [[FaceSum]] - `references` [EXTRACTED]
- [[Fate]] - `references` [EXTRACTED]
- [[OnPatch]] - `contains` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[Place_1]] - `references` [EXTRACTED]
- [[Plan]] - `references` [EXTRACTED]
- [[VoteSum]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[cell_4]] - `defines` [EXTRACTED]
- [[exact_6]] - `defines` [EXTRACTED]
- [[face_31]] - `defines` [EXTRACTED]
- [[face0_1]] - `defines` [EXTRACTED]
- [[fate_1]] - `defines` [EXTRACTED]
- [[item_1]] - `defines` [EXTRACTED]
- [[item0]] - `defines` [EXTRACTED]
- [[item_of]] - `defines` [EXTRACTED]
- [[keep]] - `defines` [EXTRACTED]
- [[left_3]] - `defines` [EXTRACTED]
- [[new_face]] - `defines` [EXTRACTED]
- [[new_limit]] - `defines` [EXTRACTED]
- [[new_lower]] - `defines` [EXTRACTED]
- [[new_use]] - `defines` [EXTRACTED]
- [[new_vote]] - `defines` [EXTRACTED]
- [[new_vote0]] - `defines` [EXTRACTED]
- [[p0_2]] - `defines` [EXTRACTED]
- [[parent_3]] - `defines` [EXTRACTED]
- [[parent_block]] - `defines` [EXTRACTED]
- [[parent_upper]] - `defines` [EXTRACTED]
- [[part_14]] - `defines` [EXTRACTED]
- [[part0]] - `defines` [EXTRACTED]
- [[part_of]] - `defines` [EXTRACTED]
- [[parts_6]] - `defines` [EXTRACTED]
- [[patches_3]] - `defines` [EXTRACTED]
- [[place_9]] - `defines` [EXTRACTED]
- [[plan_1]] - `defines` [EXTRACTED]
- [[rim_1]] - `defines` [EXTRACTED]
- [[seg]] - `defines` [EXTRACTED]
- [[seg0]] - `defines` [EXTRACTED]
- [[seg_of]] - `defines` [EXTRACTED]
- [[stay]] - `defines` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]
- [[use_4]] - `defines` [EXTRACTED]
- [[use0_1]] - `defines` [EXTRACTED]
- [[vote_2]] - `defines` [EXTRACTED]
- [[vote0_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_39