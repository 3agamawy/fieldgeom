// Large results for the page: numbers as plain arrays behind a small JSON header.
//
//   "FGB1"            4 bytes
//   header length     uint32, with the spaces that fill the header up
//   header            JSON: {"meta": {...}, "arrays": {"value": {"type", "offset", "count"}, ...}}
//   the arrays        each offset counts from the end of the header and is a multiple of 8, and so
//                     is the place where the header ends
//
// Everything is little-endian. Types: f64, f32, u32, u8, i8.
#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <span>
#include <string>
#include <string_view>

#include "fieldgeom/core/json.h"

namespace fg::service {

static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<double>::is_iec559);

// The nearest float32 that is not below the number: a bound stays a bound.
inline float up(double v) {
  const float f = static_cast<float>(v);
  return static_cast<double>(f) < v ? std::nextafter(f, std::numeric_limits<float>::infinity()) : f;
}

class Pack {
 public:
  template <typename T>
  void add(std::string_view name, std::string_view type, std::span<const T> values) {
    arrays_.key(name).begin_object(true);
    arrays_.key("type").text(type);
    arrays_.key("offset").count(data_.size());
    arrays_.key("count").count(values.size());
    arrays_.end_object();
    if (!values.empty()) {
      data_.append(reinterpret_cast<const char*>(values.data()), values.size_bytes());
    }
    data_.resize((data_.size() + 7) / 8 * 8);
  }

  // `meta` is a JSON value. The pack is empty afterwards.
  std::string take(std::string_view meta) {
    arrays_.end_object();
    std::string header = "{\"meta\":" + std::string(meta) + ",\"arrays\":" + arrays_.take() + "}";
    header.resize((header.size() + 7) / 8 * 8, ' ');
    const auto length = static_cast<std::uint32_t>(header.size());
    std::string out = "FGB1";
    out.append(reinterpret_cast<const char*>(&length), 4);
    out += header;
    out += data_;
    data_.clear();
    arrays_.begin_object();
    return out;
  }

  Pack() { arrays_.begin_object(); }

 private:
  JsonWriter arrays_;
  std::string data_;
};

}  // namespace fg::service
