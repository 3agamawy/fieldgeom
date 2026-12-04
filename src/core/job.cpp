#include "fieldgeom/core/job.h"

namespace fg {

namespace {
class NullJobContext final : public JobContext {
 public:
  void report(std::string_view, double) override {}
  bool cancelled() const override { return false; }
};
}  // namespace

JobContext& null_job_context() noexcept {
  static NullJobContext context;
  return context;
}

}  // namespace fg
