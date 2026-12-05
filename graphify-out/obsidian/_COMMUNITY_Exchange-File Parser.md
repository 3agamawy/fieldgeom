---
type: community
members: 93
---

# Exchange-File Parser

**Members:** 93 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[part21.cpp|src/step/part21.cpp]]: 79
- names from outside the repository: 9
- [[specsP1|docs/specs/P1.md]]: 2
- [[part21.h|include/fieldgeom/step/part21.h]]: 2
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
<!-- context:end -->

## Members
- [[dot-Parser()]] - code - src/step/part21.cpp
- [[dot-at_end()]] - code - src/step/part21.cpp
- [[dot-bump()]] - code - src/step/part21.cpp
- [[dot-cur()]] - code - src/step/part21.cpp
- [[dot-expect_semicolon()]] - code - src/step/part21.cpp
- [[dot-fail()]] - code - src/step/part21.cpp
- [[dot-fail_eof()]] - code - src/step/part21.cpp
- [[dot-fail_expected()]] - code - src/step/part21.cpp
- [[dot-intern()]] - code - src/step/part21.cpp
- [[dot-interpret_header()]] - code - src/step/part21.cpp
- [[dot-lenient()]] - code - src/step/part21.cpp
- [[dot-link()]] - code - src/step/part21.cpp
- [[dot-list_param()]] - code - src/step/part21.cpp
- [[dot-looking_at()]] - code - src/step/part21.cpp
- [[dot-looks_like_instance_start()]] - code - src/step/part21.cpp
- [[dot-operator()()]] - code - src/step/part21.cpp
- [[dot-operator()()_1]] - code - src/step/part21.cpp
- [[dot-parse_binary()]] - code - src/step/part21.cpp
- [[dot-parse_data_section()]] - code - src/step/part21.cpp
- [[dot-parse_enum()]] - code - src/step/part21.cpp
- [[dot-parse_header()]] - code - src/step/part21.cpp
- [[dot-parse_instance()]] - code - src/step/part21.cpp
- [[dot-parse_list_body()]] - code - src/step/part21.cpp
- [[dot-parse_number()]] - code - src/step/part21.cpp
- [[dot-parse_param()]] - code - src/step/part21.cpp
- [[dot-parse_record()]] - code - src/step/part21.cpp
- [[dot-parse_string()]] - code - src/step/part21.cpp
- [[dot-peek()]] - code - src/step/part21.cpp
- [[dot-push()]] - code - src/step/part21.cpp
- [[dot-read_keyword()]] - code - src/step/part21.cpp
- [[dot-read_uint()]] - code - src/step/part21.cpp
- [[dot-read_word()]] - code - src/step/part21.cpp
- [[dot-report_failure()]] - code - src/step/part21.cpp
- [[dot-resync()]] - code - src/step/part21.cpp
- [[dot-rollback()]] - code - src/step/part21.cpp
- [[dot-run()]] - code - src/step/part21.cpp
- [[dot-settle()]] - code - src/step/part21.cpp
- [[dot-shown()]] - code - src/step/part21.cpp
- [[dot-skip_comment()]] - code - src/step/part21.cpp
- [[dot-skip_section()]] - code - src/step/part21.cpp
- [[dot-skip_signature()]] - code - src/step/part21.cpp
- [[dot-skip_space()]] - code - src/step/part21.cpp
- [[dot-string_param()]] - code - src/step/part21.cpp
- [[Data]] - code - src/step/part21.cpp
- [[ExchangeFilefind()]] - code - src/step/part21.cpp
- [[Header_1]] - code - src/step/part21.cpp
- [[Layer 1 the exchange file (ISO 10303-21) read into a table of instances]] - concept - docs/specs/P1.md
- [[Mode]] - code - src/step/part21.cpp
- [[NameEq]] - code - src/step/part21.cpp
- [[NameHash]] - code - src/step/part21.cpp
- [[ParseLimits]] - code - include/fieldgeom/step/part21.h
- [[Parser]] - code - src/step/part21.cpp
- [[R9 the reader stops after a fixed amount of work per file and says so]] - rationale - docs/DECISIONS.md
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - rationale - docs/specs/P1.md
- [[append_real()]] - code - src/step/part21.cpp
- [[append_utf8()]] - code - src/step/part21.cpp
- [[begin_]] - code - src/step/part21.cpp
- [[cstring]] - concept
- [[end_]] - code - src/step/part21.cpp
- [[eof_]] - code - src/step/part21.cpp
- [[error_]] - code - src/step/part21.cpp
- [[error_line_]] - code - src/step/part21.cpp
- [[failed_]] - code - src/step/part21.cpp
- [[hex_value()]] - code - src/step/part21.cpp
- [[int64_t]] - code
- [[is_digit()]] - code - src/step/part21.cpp
- [[is_ignored()]] - code - src/step/part21.cpp
- [[is_letter()]] - code - src/step/part21.cpp
- [[is_lower()]] - code - src/step/part21.cpp
- [[is_upper()]] - code - src/step/part21.cpp
- [[limits_]] - code - src/step/part21.cpp
- [[line_]] - code - src/step/part21.cpp
- [[line_start_]] - code - src/step/part21.cpp
- [[max_nesting]] - code - include/fieldgeom/step/part21.h
- [[name_index_]] - code - src/step/part21.cpp
- [[p_]] - code - src/step/part21.cpp
- [[parse_exchange_file()]] - code - src/step/part21.cpp
- [[part21.cpp]] - code - src/step/part21.cpp
- [[pending_line_]] - code - src/step/part21.cpp
- [[pending_word_]] - code - src/step/part21.cpp
- [[prev_line_]] - code - src/step/part21.cpp
- [[size_t]] - code
- [[stack_]] - code - src/step/part21.cpp
- [[string]] - code
- [[string_view]] - code
- [[to_upper()]] - code - src/step/part21.cpp
- [[token_]] - code - src/step/part21.cpp
- [[truncation_reported_]] - code - src/step/part21.cpp
- [[uint32_t]] - code
- [[uint64_t]] - code
- [[unordered_map]] - code
- [[utf8_sequence()]] - code - src/step/part21.cpp
- [[vector]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Exchange-File_Parser
SORT file.name ASC
```

## Connections to other communities
- 15 edges to [[_COMMUNITY_Exchange-File Records]]
- 5 edges to [[_COMMUNITY_Core Headers and Tests]]
- 4 edges to [[_COMMUNITY_Job Context]]
- 3 edges to [[_COMMUNITY_Diagnostics Counts]]
- 2 edges to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_P1 Work Items]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Reader Main Pass]]
- 1 edge to [[_COMMUNITY_JSON Writer]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_View Page and Decisions]]
- 1 edge to [[_COMMUNITY_Reading List Papers]]
- 1 edge to [[_COMMUNITY_Test Plan Rules]]

## Top bridge nodes
- [[Parser]] - degree 74, connects to 5 communities
- [[part21.cpp]] - degree 52, connects to 5 communities
- [[parse_exchange_file()]] - degree 8, connects to 4 communities
- [[dot-Parser()]] - degree 6, connects to 3 communities
- [[ParseLimits]] - degree 6, connects to 2 communities