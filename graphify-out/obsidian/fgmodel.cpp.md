---
source_file: "apps/fg/model.cpp"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# fg/model.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/model.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/model.cpp) · 115 lines

Recent commits:

- 2026-12-09 · `20a7aac99` · Engine, fg and the service take --overlap-check all|freeform
- 2026-12-05 · `6e7df464a` · fg: the features command, --set, and the feature in probe's answer

> [!abstract]- Full source (115 lines)
> ```cpp
> #include "model.h"
>
> #include <charconv>
> #include <cmath>
> #include <fstream>
> #include <sstream>
> #include <string_view>
>
> #include "fieldgeom/graph/history.h"
> #include "fieldgeom/graph/shape.h"
> #include "fieldgeom/io/source.h"
>
> namespace fg::cli {
> namespace {
>
> // The shortest text that reads back as the same number.
> std::string text_of(double v) {
>   char buffer[40];
>   const auto end = std::to_chars(buffer, buffer + sizeof buffer, v).ptr;
>   return std::string(buffer, end);
> }
>
> // The shape of `file` after the edits, as the text of a shape file. False: `err` says why.
> bool edited(const std::string& file, const std::vector<std::string>& sets,
>             const std::string& command, std::string& text, std::vector<std::string>& edits,
>             std::string& err) {
>   const auto refuse = [&](const std::string& why) {
>     err += command + ": " + why + "\n";
>     return false;
>   };
>   std::ifstream in(file, std::ios::binary);
>   if (!in) return refuse("cannot open \"" + file + "\"");
>   std::ostringstream all;
>   all << in.rdbuf();
>   const std::string bytes = all.str();
>   if (!graph::looks_like_shape(bytes)) {
>     return refuse("\"" + file + "\" is not a shape file: only a shape file has parameters to set");
>   }
>   graph::Shape shape;
>   Diagnostics found;
>   if (!graph::from_json(bytes, shape, found)) {
>     for (const Diagnostic& d : found.items())
>       err += command + ": " + d.code + ": " + d.message + "\n";
>     return refuse("\"" + file + "\" cannot be read, so nothing in it can be set");
>   }
>
>   std::vector<graph::Command> commands;
>   for (const std::string& set : sets) {
>     const std::size_t eq = set.find('=');
>     if (eq == std::string::npos || eq == 0 || eq + 1 == set.size()) {
>       return refuse("--set takes name=value, not \"" + set + "\"");
>     }
>     const std::string name = set.substr(0, eq);
>     std::string_view number = std::string_view(set).substr(eq + 1);
>     if (number.front() == '+') number.remove_prefix(1);
>     double value = 0.0;
>     const auto r = std::from_chars(number.data(), number.data() + number.size(), value);
>     if (r.ec != std::errc() || r.ptr != number.data() + number.size() || !std::isfinite(value)) {
>       return refuse("\"" + set.substr(eq + 1) + "\" is not a number");
>     }
>     const graph::Param* param = nullptr;
>     for (const graph::Param& p : shape.graph.params()) {
>       if (p.name != name) continue;
>       if (param != nullptr) return refuse("the shape has more than one parameter \"" + name + "\"");
>       param = &p;
>     }
>     if (param == nullptr) return refuse("the shape has no parameter \"" + name + "\"");
>     commands.push_back(graph::SetParam{param->id, value});
>     edits.push_back("parameter \"" + name + "\": " + text_of(param->value) + " -> " +
>                     text_of(value));
>   }
>   if (!graph::apply(shape, commands, found)) {
>     for (const Diagnostic& d : found.items())
>       err += command + ": " + d.code + ": " + d.message + "\n";
>     return refuse("the edit was refused, and nothing was changed");
>   }
>   text = graph::to_json(shape);
>   return true;
> }
>
> }  // namespace
>
> bool overlap_check(const std::string& text, brep::OverlapCheck& out) {
>   if (text == "all") {
>     out = brep::OverlapCheck::All;
>   } else if (text == "freeform") {
>     out = brep::OverlapCheck::Freeform;
>   } else {
>     return false;
>   }
>   return true;
> }
>
> Model load_model(api::Engine& engine, const std::string& file, const std::vector<std::string>& sets,
>                  const std::string& command, std::string& err) {
>   Model out;
>   std::unique_ptr<api::LoadJob> job;
>   if (sets.empty()) {
>     job = engine.load_file(file);
>   } else {
>     std::string text;
>     if (!edited(file, sets, command, text, out.edits, err)) return out;
>     job = engine.load(std::make_unique<io::MemorySource>(file, std::move(text)));
>   }
>   const api::JobState state = job->wait();
>   if (state != api::JobState::Succeeded) {
>     err += command + ": " +
>            (state == api::JobState::Failed ? job->failure() : std::string("cancelled")) + "\n";
>     return out;
>   }
>   out.scene = job->scene();
>   return out;
> }
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[L13 fg features lists features, states, datums, unrecognised surfaces and reference counts; --set name=value tries an edit without writing the file]] - `rationale_for` [INFERRED]
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - `references` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[edited()]] - `contains` [EXTRACTED]
- [[fgmodel.h]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[history.h]] - `imports` [EXTRACTED]
- [[load_model()]] - `contains` [EXTRACTED]
- [[overlap_check()]] - `contains` [EXTRACTED]
- [[shape.h]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[sstream]] - `imports` [EXTRACTED]
- [[string_view_38]] - `imports` [EXTRACTED]
- [[text_of()_2]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344