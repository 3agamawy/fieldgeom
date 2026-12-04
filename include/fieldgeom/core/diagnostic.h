// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Diagnostics: what an importer or a check found, where, and what it means for the result.
// Nothing in the engine fails silently. Whatever cannot be used is reported through these.
#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace fg {

enum class Severity : std::uint8_t { Info, Warning, Error };

const char* to_string(Severity s) noexcept;

// Where a piece of imported data came from. The type name points into static storage (a name
// from the importer's own table), so copies are cheap and never dangle.
struct SourceRef {
  std::uint64_t entity_id = 0;   // "#1234" in a STEP file. 0: not tied to one instance
  std::string_view entity_type;  // "ADVANCED_FACE"
};

struct Diagnostic {
  Severity severity = Severity::Info;
  std::string code;             // stable identifier, e.g. "step.syntax"
  std::uint64_t entity_id = 0;  // 0: not about one instance
  std::string entity_type;      // may be empty
  std::uint32_t line = 0;       // line in the file, from 1. 0: unknown
  std::string message;          // what was found
  std::string effect;           // what it means for the result
};

// A list of diagnostics with a cap per code, so that a file with a million faults cannot use
// unbounded memory. Everything is counted. Beyond the cap, entries are counted and not kept.
class Diagnostics {
 public:
  explicit Diagnostics(std::size_t max_per_code = 50);

  void add(Diagnostic d);
  void add(Severity severity, std::string_view code, SourceRef where, std::uint32_t line,
           std::string message, std::string effect = {});

  // Like add(), but only the first entry under a code is kept. Later ones are counted. For
  // findings that repeat without adding information, such as a spelling the reader tolerates.
  void add_once(Severity severity, std::string_view code, SourceRef where, std::uint32_t line,
                std::string message, std::string effect = {});

  // The kept entries, in the order they were added.
  const std::vector<Diagnostic>& items() const noexcept { return items_; }

  // How many were added with this severity, kept or not.
  std::uint64_t total(Severity s) const noexcept { return totals_[static_cast<int>(s)]; }
  bool has_errors() const noexcept { return total(Severity::Error) != 0; }

  struct CodeCount {
    std::string code;
    std::uint64_t total = 0;  // added
    std::uint64_t kept = 0;   // present in items()
  };
  // One entry per code, sorted by code.
  std::vector<CodeCount> by_code() const;
  // How many were added under this code, kept or not.
  std::uint64_t count(std::string_view code) const;

 private:
  struct Counts {
    std::uint64_t total = 0;
    std::uint64_t kept = 0;
  };
  std::size_t max_per_code_;
  std::vector<Diagnostic> items_;
  std::map<std::string, Counts, std::less<>> counts_;
  std::uint64_t totals_[3] = {0, 0, 0};
};

}  // namespace fg
