// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A verdict: the answer to "does this hold?", in one form for a design and for a cut
// (docs/specs/STEP_34.md, mark 183). It is yes or no only where a bound proves it, and
// "cannot say" otherwise. Nothing in it belongs to a design alone: the flags of a cut use it too.
#pragma once

#include <cmath>
#include <cstdint>
#include <string>

#include "fieldgeom/core/json.h"
#include "fieldgeom/core/patch_id.h"
#include "fieldgeom/core/vec.h"

namespace fg {

enum class Answer : std::uint8_t { Yes, No, CannotSay };
constexpr const char* to_string(Answer a) {
  switch (a) {
    case Answer::Yes:
      return "yes";
    case Answer::No:
      return "no";
    case Answer::CannotSay:
      return "cannot_say";
  }
  return "?";
}

// What a yes or a no rests on.
enum class Proof : std::uint8_t {
  None,        // nothing is proven: the answer is "cannot say"
  Everywhere,  // a bound that holds for the whole of what was asked about
  AtPoints     // a bound at every place that was looked at, `points` of them, `spacing` apart.
               // Between the places nothing is proven: what is smaller than the spacing can be
               // missed. A no needs one place only, so a no of this sort is a proof
};
constexpr const char* to_string(Proof p) {
  switch (p) {
    case Proof::None:
      return "none";
    case Proof::Everywhere:
      return "everywhere";
    case Proof::AtPoints:
      return "at_points";
  }
  return "?";
}

struct Verdict {
  Answer answer = Answer::CannotSay;
  Proof proof = Proof::None;
  bool has_value = false;
  double value = 0.0;  // what was measured, at the worst place
  double bound = 0.0;  // the true value is within this of `value`
  bool has_place = false;
  Vec3 at;                   // the worst place
  PatchId record;            // the face there. No face: none()
  std::uint64_t points = 0;  // AtPoints: the places looked at
  double spacing = 0.0;      // AtPoints: how far apart they are, mm
  std::string why;           // cannot say: why. Otherwise what the answer rests on, in words
};

// "The value is at least `limit`": yes where value - bound >= limit, no where value + bound <
// limit, and "cannot say" where the limit lies inside the bound. Value and bound are set.
inline Verdict at_least(double value, double bound, double limit) {
  Verdict v;
  v.has_value = true;
  v.value = value;
  v.bound = bound;
  if (!std::isfinite(value) || !std::isfinite(bound) || !std::isfinite(limit) || bound < 0.0) {
    v.why = "the value or its bound is not a number";
  } else if (value - bound >= limit) {
    v.answer = Answer::Yes;
  } else if (value + bound < limit) {
    v.answer = Answer::No;
  } else {
    v.why = "the limit lies inside the bound of the value";
  }
  return v;
}
// "The value is at most `limit`", the same way.
inline Verdict at_most(double value, double bound, double limit) {
  Verdict v;
  v.has_value = true;
  v.value = value;
  v.bound = bound;
  if (!std::isfinite(value) || !std::isfinite(bound) || !std::isfinite(limit) || bound < 0.0) {
    v.why = "the value or its bound is not a number";
  } else if (value + bound <= limit) {
    v.answer = Answer::Yes;
  } else if (value - bound > limit) {
    v.answer = Answer::No;
  } else {
    v.why = "the limit lies inside the bound of the value";
  }
  return v;
}

// The members of a verdict without the braces round them, always these nine in this order, for
// a caller that writes more members into the same object. What a verdict does not hold is null.
inline void write_members(const Verdict& v, JsonWriter& w) {
  w.key("answer").text(to_string(v.answer));
  w.key("proof").text(to_string(v.proof));
  w.key("value");
  v.has_value ? w.number(v.value) : w.null();
  w.key("bound");
  v.has_value ? w.number(v.bound) : w.null();
  w.key("at");
  if (v.has_place) {
    w.begin_array(true).number(v.at.x).number(v.at.y).number(v.at.z).end_array();
  } else {
    w.null();
  }
  w.key("face");
  v.record.none() ? w.null() : w.text(to_text(v.record));
  w.key("points").count(v.points);
  w.key("spacing").number(v.spacing);
  w.key("why").text(v.why);
}

}  // namespace fg
