// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// What long-running engine work sees of the job it runs in: a place to report progress and a
// cancellation flag to poll. The job system itself is in fieldgeom/api.
#pragma once

#include <string_view>

namespace fg {

class JobContext {
 public:
  virtual ~JobContext() = default;

  // `stage` names the current step in a few words. `fraction` is the share of the whole job that
  // is done, from 0 to 1. May be called often. Implementations must be cheap and thread-safe.
  virtual void report(std::string_view stage, double fraction) = 0;

  // True once the job has been asked to stop. Work must poll this and return early.
  virtual bool cancelled() const = 0;
};

// A context that reports nowhere and is never cancelled.
JobContext& null_job_context() noexcept;

}  // namespace fg
