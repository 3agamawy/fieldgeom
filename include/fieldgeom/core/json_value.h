// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A reader for JSON text. It is strict: what the JSON grammar does not allow is refused, with the
// line, the column and the reason. A number is read as the float64 nearest to what is written, so
// a number written by JsonWriter reads back to the same bits. An object keeps its members in the
// order of the text, and a name used twice in one object is refused.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace fg {

struct JsonMember;  // one named member of an object: defined below

struct JsonValue {
  enum class Type : std::uint8_t { Null, Bool, Number, String, Array, Object };
  Type type = Type::Null;
  bool flag = false;                // Bool
  double number = 0.0;              // Number
  bool is_count = false;            // Number: written as plain digits that fit 64 bits, as an id is
  std::uint64_t count = 0;          // the digits, when is_count
  std::string text;                 // String, as UTF-8
  std::vector<JsonValue> items;     // Array
  std::vector<JsonMember> members;  // Object, in the order of the text
  std::uint32_t line = 0;           // where the value starts, from 1

  // The member of an object with this name, or null.
  const JsonValue* get(std::string_view name) const;
};

// A named type and not std::pair: a pair of a type that is still being defined does not compile
// with every standard library.
struct JsonMember {
  std::string first;  // the name
  JsonValue second;   // the value
};

struct JsonError {
  std::uint32_t line = 0;    // from 1
  std::uint32_t column = 0;  // in bytes, from 1
  std::string message;
};

struct JsonLimits {
  std::size_t max_bytes = std::size_t{64} << 20;
  std::uint32_t max_depth = 64;  // arrays and objects inside each other
};

// Reads one JSON document. False: `error` says where and why, and `out` holds nothing useful.
// A byte order mark at the start is skipped. Text that is not valid UTF-8 is refused.
bool parse_json(std::string_view text, JsonValue& out, JsonError& error,
                const JsonLimits& limits = {});

}  // namespace fg
