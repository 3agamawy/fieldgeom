---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Edge Tessellation"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# part21_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/part21_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp) · 774 lines

Recent commits:

- 2026-12-03 · `a617feb5` · P1.2: exchange-file parser

Opening comment:

```cpp
// Tests for the exchange-file layer of the STEP reader (P1 pass criteria 1 and 2): every kind of
// token and instance the format allows is read correctly, and damaged text is reported with the
// right line and does not take the rest of the file with it.
```

> [!abstract]- Full source (774 lines)
> ```cpp
> // Tests for the exchange-file layer of the STEP reader (P1 pass criteria 1 and 2): every kind of
> // token and instance the format allows is read correctly, and damaged text is reported with the
> // right line and does not take the rest of the file with it.
> #include <gtest/gtest.h>
>
> #include <chrono>
> #include <cmath>
> #include <cstdio>
> #include <limits>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/step/part21.h"
>
> namespace {
>
> using fg::Severity;
> using fg::step::ExchangeFile;
> using fg::step::Instance;
> using fg::step::ValueKind;
>
> struct Parsed {
>   ExchangeFile file;
>   fg::Diagnostics diags;
> };
>
> Parsed parse(std::string_view text) {
>   Parsed p;
>   p.file = fg::step::parse_exchange_file(text, p.diags, fg::null_job_context());
>   return p;
> }
>
> // Seven lines, so the data of wrap() begins on line 8.
> const char kHead[] =
>     "ISO-10303-21;\nHEADER;\nFILE_DESCRIPTION((''),'2;1');\n"
>     "FILE_NAME('n','t',(''),(''),'p','o','a');\nFILE_SCHEMA(('S'));\nENDSEC;\nDATA;\n";
> const char kTail[] = "ENDSEC;\nEND-ISO-10303-21;\n";
>
> std::string wrap(std::string_view data) { return std::string(kHead) + std::string(data) + kTail; }
>
> std::string dump(const ExchangeFile& f) {
>   std::string out;
>   for (const Instance& i : f.instances) {
>     if (!out.empty()) out.push_back('\n');
>     out += fg::step::to_text(f, i);
>   }
>   return out;
> }
>
> std::vector<std::string> codes(const fg::Diagnostics& d) {
>   std::vector<std::string> out;
>   for (const auto& item : d.items()) out.push_back(item.code);
>   return out;
> }
>
> const fg::Diagnostic* first(const fg::Diagnostics& d, std::string_view code) {
>   for (const auto& item : d.items()) {
>     if (item.code == code) return &item;
>   }
>   return nullptr;
> }
>
> std::string all_messages(const fg::Diagnostics& d) {
>   std::string out;
>   for (const auto& item : d.items()) {
>     out += item.code + " line " + std::to_string(item.line) + ": " + item.message + " [" +
>            item.effect + "]\n";
>   }
>   return out;
> }
>
> // --- well-formed input -------------------------------------------------------------------------
>
> TEST(Part21, MinimalFileAndHeader) {
>   const auto p = parse(
>       "ISO-10303-21;\n"
>       "HEADER;\n"
>       "FILE_DESCRIPTION(('a part','second line'),'2;1');\n"
>       "FILE_NAME('bracket.stp','2026-12-03T10:00:00',('A. Author','B'),('Org'),'pre 1.0',"
>       "'sys 2.0','auth');\n"
>       "FILE_SCHEMA(('AUTOMOTIVE_DESIGN { 1 0 10303 214 1 1 1 1 }'));\n"
>       "ENDSEC;\n"
>       "DATA;\n"
>       "#10=CARTESIAN_POINT('origin',(0.,0.,0.));\n"
>       "ENDSEC;\n"
>       "END-ISO-10303-21;\n");
>   EXPECT_TRUE(p.diags.items().empty()) << all_messages(p.diags);
>   EXPECT_TRUE(p.file.is_step);
>   EXPECT_TRUE(p.file.complete);
>   EXPECT_FALSE(p.file.cancelled);
>   EXPECT_EQ(p.file.data_sections, 1u);
>   EXPECT_EQ(p.file.lines, 11u);
>   const auto& h = p.file.header;
>   EXPECT_EQ(h.description, (std::vector<std::string>{"a part", "second line"}));
>   EXPECT_EQ(h.implementation_level, "2;1");
>   EXPECT_EQ(h.name, "bracket.stp");
>   EXPECT_EQ(h.time_stamp, "2026-12-03T10:00:00");
>   EXPECT_EQ(h.author, (std::vector<std::string>{"A. Author", "B"}));
>   EXPECT_EQ(h.organization, (std::vector<std::string>{"Org"}));
>   EXPECT_EQ(h.preprocessor_version, "pre 1.0");
>   EXPECT_EQ(h.originating_system, "sys 2.0");
>   EXPECT_EQ(h.authorization, "auth");
>   EXPECT_EQ(h.schemas, (std::vector<std::string>{"AUTOMOTIVE_DESIGN { 1 0 10303 214 1 1 1 1 }"}));
>   EXPECT_EQ(p.file.header_records.size(), 3u);
>
>   ASSERT_EQ(p.file.instances.size(), 1u);
>   const Instance& i = p.file.instances[0];
>   EXPECT_EQ(i.id, 10u);
>   EXPECT_EQ(i.line, 8u);
>   EXPECT_FALSE(i.complex);
>   EXPECT_EQ(fg::step::to_text(p.file, i), "#10=CARTESIAN_POINT('origin',(0.,0.,0.))");
> }
>
> TEST(Part21, EveryParameterKind) {
>   const auto p = parse(
>       wrap("#1=T($,*,12,-7,+3,1.5,-2.,1.E5,-3.25E-2,'text',.T.,.MILLI.,\"1F\",#2,(1,2,(3,4)),(),"
>            "LENGTH_MEASURE(25.4),X(('a','b')));\n"
>            "#2=U();\n"));
>   EXPECT_TRUE(p.diags.items().empty()) << all_messages(p.diags);
>   EXPECT_EQ(dump(p.file),
>             "#1=T($,*,12,-7,3,1.5,-2.,1e+05,-0.0325,'text',.T.,.MILLI.,\"1F\",#2,(1,2,(3,4)),(),"
>             "LENGTH_MEASURE(25.4),X(('a','b')))\n"
>             "#2=U()");
>   ASSERT_EQ(p.file.instances.size(), 2u);
>   const auto params = p.file.params(p.file.records_of(p.file.instances[0])[0]);
>   ASSERT_EQ(params.size(), 18u);
>   EXPECT_EQ(params[0].kind, ValueKind::Omitted);
>   EXPECT_EQ(params[1].kind, ValueKind::Derived);
>   EXPECT_EQ(params[2].kind, ValueKind::Integer);
>   EXPECT_EQ(params[2].integer, 12);
>   EXPECT_EQ(params[3].integer, -7);
>   EXPECT_EQ(params[4].integer, 3);
>   EXPECT_EQ(params[5].kind, ValueKind::Real);
>   EXPECT_EQ(params[5].real, 1.5);
>   EXPECT_EQ(params[6].real, -2.0);
>   EXPECT_EQ(params[7].real, 1.0e5);
>   EXPECT_EQ(params[8].real, -3.25e-2);
>   EXPECT_EQ(params[9].kind, ValueKind::String);
>   EXPECT_EQ(p.file.string(params[9]), "text");
>   EXPECT_EQ(params[10].kind, ValueKind::Enum);
>   EXPECT_EQ(p.file.enum_name(params[10]), "T");
>   EXPECT_EQ(p.file.enum_name(params[11]), "MILLI");
>   EXPECT_EQ(params[12].kind, ValueKind::Binary);
>   EXPECT_EQ(p.file.string(params[12]), "1F");
>   EXPECT_EQ(params[13].kind, ValueKind::Ref);
>   EXPECT_EQ(params[13].ref, 2u);
>   EXPECT_EQ(p.file.target(params[13]), 1);
>   EXPECT_EQ(params[14].kind, ValueKind::List);
>   ASSERT_EQ(p.file.items(params[14]).size(), 3u);
>   EXPECT_EQ(p.file.items(p.file.items(params[14])[2]).size(), 2u);
>   EXPECT_EQ(p.file.items(params[15]).size(), 0u);
>   EXPECT_EQ(params[16].kind, ValueKind::Typed);
>   EXPECT_EQ(p.file.type_name(params[16]), "LENGTH_MEASURE");
>   EXPECT_EQ(p.file.inner(params[16]).real, 25.4);
>   EXPECT_EQ(p.file.inner(params[17]).kind, ValueKind::List);
>   EXPECT_EQ(p.file.target(params[2]), -1);  // not a reference
> }
>
> TEST(Part21, Strings) {
>   const std::string data =
>       "#1=S('',"
>       "'it''s',"
>       R"('a\\b',)"
>       R"('\S\D',)"
>       R"('\X\E9',)"
>       R"('\X2\00E903A9\X0\',)"
>       R"('\X4\0001F600\X0\',)"
>       R"('\X2\D83DDE00\X0\',)"
>       "'\xC3\xA9',"
>       "'\xE9',"
>       R"('a\N\b',)"
>       "'semi;colon #12 = /* not a comment */',"
>       R"('\PB\\S\D',)"
>       R"('bad \Q escape',)"
>       "'abc\ndef');\n";
>   const auto p = parse(wrap(data));
>   ASSERT_EQ(p.file.instances.size(), 1u) << all_messages(p.diags);
>   const auto params = p.file.params(p.file.records_of(p.file.instances[0])[0]);
>   const std::vector<std::string> expected = {
>       "",
>       "it's",
>       "a\\b",
>       "\xC3\x84",          // A with diaeresis: 'D' shifted up by 128 in ISO 8859-1
>       "\xC3\xA9",          // e with acute accent
>       "\xC3\xA9\xCE\xA9",  // e with acute accent, capital omega
>       "\xF0\x9F\x98\x80",  // U+1F600
>       "\xF0\x9F\x98\x80",  // the same from a surrogate pair
>       "\xC3\xA9",          // UTF-8 written directly
>       "\xC3\xA9",          // one ISO 8859-1 byte
>       "ab",                // the print-control directive is not text
>       "semi;colon #12 = /* not a comment */",
>       "\xEF\xBF\xBD",  // another code page: a placeholder
>       "bad \\Q escape",
>       "abcdef",  // a line break inside a string is not part of it
>   };
>   ASSERT_EQ(params.size(), expected.size());
>   for (std::size_t i = 0; i < expected.size(); ++i) {
>     ASSERT_EQ(params[i].kind, ValueKind::String) << i;
>     EXPECT_EQ(p.file.string(params[i]), expected[i]) << "string " << i;
>   }
>   EXPECT_EQ(p.diags.count("step.lenient.latin1"), 1u);
>   EXPECT_EQ(p.diags.count("step.lenient.escape"), 1u);
>   EXPECT_EQ(p.diags.count("step.string_codepage"), 1u);
>   EXPECT_FALSE(p.diags.has_errors()) << all_messages(p.diags);
> }
>
> TEST(Part21, ComplexInstances) {
>   const auto p =
>       parse(wrap("#5=(A(1)B()C('x',(2)));\n"
>                  "#6 = ( NAMED_UNIT(*)\n   SI_UNIT(.MILLI.,.METRE.)\n"
>                  "   LENGTH_UNIT() );\n"
>                  "#7=(A(1));\n"
>                  "#8=A(1);\n"));
>   EXPECT_TRUE(p.diags.items().empty()) << all_messages(p.diags);
>   EXPECT_EQ(dump(p.file),
>             "#5=(A(1)B()C('x',(2)))\n"
>             "#6=(NAMED_UNIT(*)SI_UNIT(.MILLI.,.METRE.)LENGTH_UNIT())\n"
>             "#7=(A(1))\n"
>             "#8=A(1)");
>   ASSERT_EQ(p.file.instances.size(), 4u);
>   EXPECT_TRUE(p.file.instances[0].complex);
>   EXPECT_EQ(p.file.instances[0].record_count, 3u);
>   EXPECT_EQ(p.file.type_name(p.file.records_of(p.file.instances[1])[1]), "SI_UNIT");
>   EXPECT_TRUE(p.file.instances[2].complex);
>   EXPECT_EQ(p.file.instances[2].record_count, 1u);
>   EXPECT_FALSE(p.file.instances[3].complex);
>   EXPECT_EQ(p.file.instances[1].line, 9u);
>   EXPECT_EQ(p.file.instances[2].line, 12u);
> }
>
> TEST(Part21, ReferencesForwardBackwardAndUndefined) {
>   const auto p =
>       parse(wrap("#1=A(#3,#2);\n#2=B(#1);\n#3=C(#99);\n"
>                  "#18446744073709551615=D(#1);\n"));
>   ASSERT_EQ(p.file.instances.size(), 4u) << all_messages(p.diags);
>   const auto a = p.file.params(p.file.records_of(p.file.instances[0])[0]);
>   EXPECT_EQ(p.file.target(a[0]), 2);
>   EXPECT_EQ(p.file.target(a[1]), 1);
>   const auto c = p.file.params(p.file.records_of(p.file.instances[2])[0]);
>   EXPECT_EQ(p.file.target(c[0]), -1);
>   EXPECT_EQ(p.file.find(1), 0);
>   EXPECT_EQ(p.file.find(3), 2);
>   EXPECT_EQ(p.file.find(18446744073709551615ull), 3);
>   EXPECT_EQ(p.file.find(99), -1);
>   EXPECT_EQ(p.file.find(0), -1);
>   EXPECT_EQ(codes(p.diags), (std::vector<std::string>{"step.undefined_references"}));
> }
>
> TEST(Part21, CommentsAnywhereBetweenTokens) {
>   const auto p =
>       parse(wrap("/* before */ #1 /* a */ = /* b */ A /* c */ ( /* d */ 1 /* e */ , "
>                  "/* f */ 2 /* g */ ) /* h */ ; /* i */\n"
>                  "#2=B('/* in a string */');\n"
>                  "/* over\n   several\n   lines */\n"
>                  "#3=C(/**/);\n"));
>   EXPECT_TRUE(p.diags.items().empty()) << all_messages(p.diags);
>   EXPECT_EQ(dump(p.file), "#1=A(1,2)\n#2=B('/* in a string */')\n#3=C()");
>   ASSERT_EQ(p.file.instances.size(), 3u);
>   EXPECT_EQ(p.file.instances[2].line, 13u);
> }
>
> TEST(Part21, LineBreaksAreNotSignificantEvenInsideTokens) {
>   const auto p =
>       parse(wrap("#1=CARTESIAN_\nPOINT('',(1.2\n5,3.0E\n1,-\n7.));\n"
>                  "#1\n0=B(#\n1,.T\n.);\n"
>                  "#11\t=\tC\t(\t1\t)\t;\n"));
>   EXPECT_TRUE(p.diags.items().empty()) << all_messages(p.diags);
>   EXPECT_EQ(dump(p.file), "#1=CARTESIAN_POINT('',(1.25,30.,-7.))\n#10=B(#1,.T.)\n#11=C(1)");
>   ASSERT_EQ(p.file.instances.size(), 3u);
>   EXPECT_EQ(p.file.instances[0].line, 8u);
>   EXPECT_EQ(p.file.instances[1].line, 13u);
>   EXPECT_EQ(p.file.instances[2].line, 17u);
> }
>
> TEST(Part21, LineNumbersWithEveryLineEnding) {
>   for (const char* nl : {"\n", "\r\n", "\r"}) {
>     std::string text;
>     for (const char* line :
>          {"ISO-10303-21;", "HEADER;", "FILE_DESCRIPTION((''),'2;1');",
>           "FILE_NAME('n','t',(''),(''),'p','o','a');", "FILE_SCHEMA(('S'));", "ENDSEC;", "DATA;",
>           "#1=A();", "#2=B(", "1);", "", "#3=C();", "ENDSEC;", "END-ISO-10303-21;"}) {
>       text += line;
>       text += nl;
>     }
>     const auto p = parse(text);
>     EXPECT_TRUE(p.diags.items().empty()) << all_messages(p.diags);
>     ASSERT_EQ(p.file.instances.size(), 3u);
>     EXPECT_EQ(p.file.instances[0].line, 8u);
>     EXPECT_EQ(p.file.instances[1].line, 9u);
>     EXPECT_EQ(p.file.instances[2].line, 12u);
>     EXPECT_EQ(p.file.lines, 15u);
>   }
> }
>
> TEST(Part21, SeveralDataSectionsAndTheParameterForm) {
>   const auto p = parse(std::string(kHead) +
>                        "#1=A();\nENDSEC;\nDATA('second',('SCHEMA_B'));\n#2=B(#1);\n" + kTail);
>   EXPECT_TRUE(p.diags.items().empty()) << all_messages(p.diags);
>   EXPECT_EQ(p.file.data_sections, 2u);
>   EXPECT_EQ(dump(p.file), "#1=A()\n#2=B(#1)");
>   EXPECT_TRUE(p.file.complete);
> }
>
> TEST(Part21, SectionsOfTheThirdEditionAreSkippedAndReported) {
>   const auto p = parse(
>       "ISO-10303-21;\nHEADER;\nFILE_DESCRIPTION((''),'4;1');\n"
>       "FILE_NAME('n','t',(''),(''),'p','o','a');\nFILE_SCHEMA(('S'));\nENDSEC;\n"
>       "ANCHOR;\n<origin>=#1;\n<label>='text; ENDSEC; more';\nENDSEC;\n"
>       "REFERENCE;\n#5=<http://example.org/part.stp#origin>;\nENDSEC;\n"
>       "DATA;\n#1=A(#5,@7,#NAMED,<frag>);\nENDSEC;\n"
>       "END-ISO-10303-21;\n"
>       "SIGNATURE\nMIIBxjCCAS+gAwIBAgIBADANBgkq/+==\nENDSEC;\n");
>   EXPECT_TRUE(p.file.complete);
>   EXPECT_EQ(dump(p.file), "#1=A(#5,@7,#NAMED,<frag>)");
>   EXPECT_EQ(p.diags.count("step.section_skipped"), 3u);
>   EXPECT_EQ(p.diags.count("step.undefined_references"), 1u);  // #5 is defined outside the data
>   EXPECT_FALSE(p.diags.has_errors()) << all_messages(p.diags);
>   const auto params = p.file.params(p.file.records_of(p.file.instances[0])[0]);
>   EXPECT_EQ(params[1].kind, ValueKind::Other);
>   EXPECT_EQ(p.file.string(params[1]), "@7");
>   EXPECT_EQ(p.file.string(params[3]), "<frag>");
> }
>
> TEST(Part21, SignatureSections) {
>   const std::string body = wrap("#1=A();\n");
>   {
>     // Line breaks carry no meaning, so the base64 text may run into the words around it. The
>     // second signature even spells ENDSEC inside its text.
>     const auto p = parse(body + "SIGNATURE\nQUJD\nENDSEC;\nSIGNATURE\nABENDSECAB+/==\nENDSEC ;\n");
>     EXPECT_EQ(p.diags.count("step.section_skipped"), 2u);
>     EXPECT_EQ(p.diags.items().size(), 2u) << all_messages(p.diags);
>     EXPECT_EQ(p.diags.items()[1].line, 14u);
>   }
>   {
>     // Text after a signature that is not another signature.
>     const auto p = parse(body + "SIGNATURE\nQUJD\nENDSEC;\n#2=B();\n");
>     EXPECT_EQ(codes(p.diags),
>               (std::vector<std::string>{"step.section_skipped", "step.trailing_data"}));
>     EXPECT_EQ(dump(p.file), "#1=A()");
>   }
>   {
>     // A signature that never ends is still only a skipped section: the model was read whole.
>     const auto p = parse(body + "SIGNATURE\nQUJD\n");
>     EXPECT_EQ(codes(p.diags), (std::vector<std::string>{"step.section_skipped"}));
>     EXPECT_TRUE(p.file.complete);
>   }
>   {
>     // A comment that never ends, after the closing marker.
>     const auto p = parse(body + "/* no end");
>     EXPECT_EQ(codes(p.diags), (std::vector<std::string>{"step.trailing_data"}));
>     EXPECT_TRUE(p.file.complete);
>   }
> }
>
> TEST(Part21, UserDefinedKeyword) {
>   const auto p = parse(wrap("#1=!MY_TYPE(1,!OTHER(2));\n"));
>   EXPECT_TRUE(p.diags.items().empty()) << all_messages(p.diags);
>   EXPECT_EQ(dump(p.file), "#1=!MY_TYPE(1,!OTHER(2))");
> }
>
> TEST(Part21, NonStandardFormsAreAcceptedAndCounted) {
>   const auto p =
>       parse(wrap("#1=cartesian_point('',(1.e5,.5,-.25,1E3),.t.);\n"
>                  "#2=Line();\n"));
>   EXPECT_EQ(dump(p.file), "#1=CARTESIAN_POINT('',(1e+05,0.5,-0.25,1000.),.T.)\n#2=LINE()");
>   EXPECT_FALSE(p.diags.has_errors()) << all_messages(p.diags);
>   EXPECT_EQ(p.diags.count("step.lenient.lowercase"), 3u);
>   EXPECT_EQ(p.diags.count("step.lenient.number"), 4u);
>   // Only the first of each is kept. The rest are counted.
>   EXPECT_EQ(p.diags.items().size(), 2u);
>   EXPECT_EQ(first(p.diags, "step.lenient.lowercase")->line, 8u);
>   EXPECT_EQ(first(p.diags, "step.lenient.lowercase")->severity, Severity::Info);
> }
>
> TEST(Part21, ByteOrderMark) {
>   const auto p = parse("\xEF\xBB\xBF" + wrap("#1=A();\n"));
>   EXPECT_TRUE(p.file.is_step);
>   EXPECT_EQ(dump(p.file), "#1=A()");
>   EXPECT_EQ(codes(p.diags), (std::vector<std::string>{"step.lenient.bom"}));
> }
>
> TEST(Part21, Numbers) {
>   const auto p =
>       parse(wrap("#1=N(9223372036854775807,-9223372036854775808,0,-0,007,0.1,123456789.123456789,"
>                  "1.7976931348623157E308,4.9E-324,1.E-400,-1.E-400,2.2250738585072014E-308,"
>                  "0.30000000000000004,1.E22,1.E23,6.02214076E+23);\n"
>                  "#2=N(9223372036854775808);\n"
>                  "#3=N(1.E400);\n"
>                  "#4=N(-);\n"
>                  "#5=N(1.E);\n"
>                  "#6=N(7);\n"));
>   ASSERT_EQ(p.file.instances.size(), 2u) << all_messages(p.diags);
>   const auto n = p.file.params(p.file.records_of(p.file.instances[0])[0]);
>   ASSERT_EQ(n.size(), 16u);
>   EXPECT_EQ(n[0].integer, std::numeric_limits<std::int64_t>::max());
>   EXPECT_EQ(n[1].integer, std::numeric_limits<std::int64_t>::min());
>   EXPECT_EQ(n[2].integer, 0);
>   EXPECT_EQ(n[3].integer, 0);
>   EXPECT_EQ(n[4].integer, 7);
>   // Decimal text is converted to the nearest float64, as the compiler converts a literal.
>   EXPECT_EQ(n[5].real, 0.1);
>   EXPECT_EQ(n[6].real, 123456789.123456789);
>   EXPECT_EQ(n[7].real, std::numeric_limits<double>::max());
>   EXPECT_EQ(n[8].real, std::numeric_limits<double>::denorm_min());
>   EXPECT_EQ(n[9].real, 0.0);  // too small to represent: zero
>   EXPECT_FALSE(std::signbit(n[9].real));
>   EXPECT_EQ(n[10].real, 0.0);
>   EXPECT_TRUE(std::signbit(n[10].real));
>   EXPECT_EQ(n[11].real, std::numeric_limits<double>::min());
>   EXPECT_EQ(n[12].real, 0.30000000000000004);
>   EXPECT_EQ(n[13].real, 1.0e22);
>   EXPECT_EQ(n[14].real, 1.0e23);
>   EXPECT_EQ(n[15].real, 6.02214076e23);
>   EXPECT_EQ(p.file.instances[1].id, 6u);
>   // Four instances with numbers that cannot be read, each reported on its own line.
>   EXPECT_EQ(p.diags.count("step.syntax"), 4u);
>   std::vector<std::uint32_t> lines;
>   std::vector<std::uint64_t> ids;
>   for (const auto& d : p.diags.items()) {
>     lines.push_back(d.line);
>     ids.push_back(d.entity_id);
>   }
>   EXPECT_EQ(lines, (std::vector<std::uint32_t>{9, 10, 11, 12}));
>   EXPECT_EQ(ids, (std::vector<std::uint64_t>{2, 3, 4, 5}));
> }
>
> TEST(Part21, TextFormIsAFixedPoint) {
>   // Reading the text form of what was read gives the same text form again.
>   const std::string data =
>       "#1=T($,*,12,-7,+3,1.5,-2.,1.E5,-3.25E-2,'it''s a \\\\ test',.T.,\"1F\",#2,(1,2,(3,4)),(),"
>       "LENGTH_MEASURE(25.4),X(('a','b')));\n"
>       "#2=(A(1)B()C('x',(2)));\n#3=!U(0.1,1.E-7,123456.789);\n";
>   const auto a = parse(wrap(data));
>   ASSERT_EQ(a.file.instances.size(), 3u) << all_messages(a.diags);
>   std::string again;
>   for (const Instance& i : a.file.instances) again += fg::step::to_text(a.file, i) + ";\n";
>   const auto b = parse(wrap(again));
>   EXPECT_EQ(dump(a.file), dump(b.file));
>   EXPECT_FALSE(b.diags.has_errors()) << all_messages(b.diags);
> }
>
> // --- damaged input -----------------------------------------------------------------------------
>
> struct Damage {
>   const char* name;
>   const char* data;                   // goes between the standard head and tail
>   const char* code;                   // the diagnostic expected
>   std::uint32_t line;                 // its line
>   std::uint64_t id;                   // its instance, 0 for none
>   std::vector<std::uint64_t> remain;  // ids of the instances that must survive
> };
>
> TEST(Part21, DamagedInstancesAreReportedAndTheRestIsRead) {
>   const std::vector<Damage> cases = {
>       {"unbalanced parentheses", "#1=A(1);\n#2=B((1,2);\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       {"one parenthesis too many",
>        "#1=A(1);\n#2=B(1,2));\n#3=C(3);\n",
>        "step.syntax",
>        9,
>        2,
>        {1, 3}},
>       {"missing equals sign", "#1=A(1);\n#2 B(1);\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       {"missing semicolon", "#1=A(1);\n#2=B(1)\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       {"missing type name", "#1=A(1);\n#2=(1);\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       {"missing comma", "#1=A(1);\n#2=B(1 2);\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       {"bad character", "#1=A(1);\n#2=B(1,%);\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       {"bad instance name", "#1=A(1);\n#x=B(1);\n#3=C(3);\n", "step.syntax", 9, 0, {1, 3}},
>       {"instance number too large",
>        "#1=A(1);\n#18446744073709551616=B(1);\n#3=C(3);\n",
>        "step.syntax",
>        9,
>        0,
>        {1, 3}},
>       {"junk between instances", "#1=A(1);\n@@@@\n#3=C(3);\n", "step.syntax", 9, 0, {1, 3}},
>       {"a stray word", "#1=A(1);\nBANANA;\n#3=C(3);\n", "step.syntax", 9, 0, {1, 3}},
>       {"unfinished enumeration", "#1=A(1);\n#2=B(.T);\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       {"bad binary", "#1=A(1);\n#2=B(\"1G\");\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       {"empty complex instance", "#1=A(1);\n#2=();\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       {"scope construct", "#1=A(1);\n#2=&SCOPE;\n#3=C(3);\n", "step.syntax", 9, 2, {1, 3}},
>       // The unclosed string swallows the next line. Both lines are reported as not read.
>       {"unterminated string",
>        "#1=A(1);\n#2=B('abc);\n#3=C('x');\n#4=D(4);\n",
>        "step.syntax",
>        10,
>        2,
>        {1, 4}},
>       {"instance spread over lines",
>        "#1=A(1);\n#2=B(1,\n2,\n(3,\n4);\n#3=C(3);\n",
>        "step.syntax",
>        12,
>        2,
>        {1, 3}},
>   };
>   for (const Damage& c : cases) {
>     SCOPED_TRACE(c.name);
>     const auto p = parse(wrap(c.data));
>     std::vector<std::uint64_t> ids;
>     for (const Instance& i : p.file.instances) ids.push_back(i.id);
>     EXPECT_EQ(ids, c.remain) << all_messages(p.diags);
>     ASSERT_EQ(p.diags.items().size(), 1u) << all_messages(p.diags);
>     const fg::Diagnostic& d = p.diags.items()[0];
>     EXPECT_EQ(d.code, c.code);
>     EXPECT_EQ(d.severity, Severity::Error);
>     EXPECT_EQ(d.line, c.line) << d.message;
>     EXPECT_EQ(d.entity_id, c.id) << d.message;
>     EXPECT_FALSE(d.message.empty());
>     EXPECT_FALSE(d.effect.empty());
>     EXPECT_TRUE(p.file.complete);
>   }
> }
>
> TEST(Part21, TheEffectNamesTheLinesThatWereSkipped) {
>   const auto p = parse(wrap("#1=A(1);\n#2=B('abc);\n#3=C('x');\n#4=D(4);\n"));
>   ASSERT_EQ(p.diags.items().size(), 1u);
>   EXPECT_NE(p.diags.items()[0].effect.find("lines 9 to 10 are not read"), std::string::npos)
>       << p.diags.items()[0].effect;
> }
>
> TEST(Part21, TruncatedFiles) {
>   struct Case {
>     const char* name;
>     std::string text;
>     std::uint32_t line;
>     std::size_t instances;
>   };
>   const std::string head = kHead;
>   const std::vector<Case> cases = {
>       {"inside a parameter list", head + "#1=A();\n#2=B(1,", 9, 1},
>       {"inside a string", head + "#1=A();\n#2=B('abc", 9, 1},
>       {"inside a comment", head + "#1=A();\n/* never closed\n#2=B();\n", 11, 1},
>       {"after an instance name", head + "#1=A();\n#2", 9, 1},
>       {"before the end of the section", head + "#1=A();\n#2=B();\n", 10, 2},
>       {"before the closing marker", head + "#1=A();\nENDSEC;\n", 10, 1},
>       {"inside the header", "ISO-10303-21;\nHEADER;\nFILE_DESCRIPTION((''),", 3, 0},
>       {"after the opening marker", "ISO-10303-21;\n", 2, 0},
>   };
>   for (const Case& c : cases) {
>     SCOPED_TRACE(c.name);
>     const auto p = parse(c.text);
>     EXPECT_TRUE(p.file.is_step);
>     EXPECT_FALSE(p.file.complete);
>     EXPECT_EQ(p.file.instances.size(), c.instances);
>     EXPECT_EQ(p.diags.count("step.truncated"), 1u) << all_messages(p.diags);
>     const fg::Diagnostic* d = first(p.diags, "step.truncated");
>     ASSERT_NE(d, nullptr);
>     EXPECT_EQ(d->severity, Severity::Error);
>     EXPECT_EQ(d->line, c.line) << d->message;
>   }
> }
>
> TEST(Part21, NotAStepFile) {
>   for (const std::string& text :
>        {std::string(), std::string("hello world"), std::string("\x00\x01\x02\xFF", 4),
>         std::string("ISO-10303-22;\nHEADER;\n"), std::string("#1=A();\n"),
>         std::string("PK\x03\x04 a zip archive")}) {
>     const auto p = parse(text);
>     EXPECT_FALSE(p.file.is_step);
>     EXPECT_TRUE(p.file.instances.empty());
>     EXPECT_EQ(codes(p.diags), (std::vector<std::string>{"step.not_step"}));
>   }
> }
>
> TEST(Part21, DuplicateInstanceNames) {
>   const auto p = parse(wrap("#1=A();\n#1=B();\n#2=C(#1);\n#1=D();\n"));
>   ASSERT_EQ(p.file.instances.size(), 4u);
>   EXPECT_EQ(p.diags.count("step.duplicate_id"), 2u);
>   std::vector<std::uint32_t> lines;
>   for (const auto& d : p.diags.items()) {
>     EXPECT_EQ(d.entity_id, 1u);
>     lines.push_back(d.line);
>   }
>   EXPECT_EQ(lines, (std::vector<std::uint32_t>{9, 11}));
>   // References use the first definition.
>   const auto c = p.file.params(p.file.records_of(p.file.instances[2])[0]);
>   EXPECT_EQ(p.file.target(c[0]), 0);
>   EXPECT_EQ(p.file.find(1), 0);
> }
>
> TEST(Part21, NestingIsLimited) {
>   const auto nested = [](std::size_t depth) {
>     return "#1=A(" + std::string(depth, '(') + std::string(depth, ')') + ");\n#2=B();\n";
>   };
>   {
>     const auto p = parse(wrap(nested(64)));
>     EXPECT_FALSE(p.diags.has_errors()) << all_messages(p.diags);
>     EXPECT_EQ(p.file.instances.size(), 2u);
>   }
>   {
>     const auto p = parse(wrap(nested(65)));
>     EXPECT_EQ(p.diags.count("step.syntax"), 1u);
>     ASSERT_EQ(p.file.instances.size(), 1u);
>     EXPECT_EQ(p.file.instances[0].id, 2u);
>   }
>   {
>     // A hostile depth must not exhaust the stack.
>     const auto p = parse(wrap(nested(200000)));
>     EXPECT_EQ(p.diags.count("step.syntax"), 1u);
>     ASSERT_EQ(p.file.instances.size(), 1u);
>   }
>   {
>     std::string deep = "#1=A(";
>     for (int i = 0; i < 5000; ++i) deep += "T(";
>     deep += "1";
>     deep += std::string(5000, ')');
>     deep += ");\n#2=B();\n";
>     const auto p = parse(wrap(deep));
>     EXPECT_EQ(p.diags.count("step.syntax"), 1u);
>     ASSERT_EQ(p.file.instances.size(), 1u);
>   }
> }
>
> TEST(Part21, DamagedStructure) {
>   {
>     // A data section that is not closed before the end marker.
>     const auto p = parse(std::string(kHead) + "#1=A();\nEND-ISO-10303-21;\n");
>     EXPECT_EQ(p.file.instances.size(), 1u);
>     EXPECT_TRUE(p.file.complete);
>     ASSERT_EQ(p.diags.items().size(), 1u) << all_messages(p.diags);
>     EXPECT_EQ(p.diags.items()[0].code, "step.syntax");
>     EXPECT_EQ(p.diags.items()[0].line, 9u);
>   }
>   {
>     // A header entity with a syntax error: the others are still read.
>     const auto p = parse(
>         "ISO-10303-21;\nHEADER;\nFILE_DESCRIPTION((''),'2;1');\n"
>         "FILE_NAME('n',;\nFILE_SCHEMA(('S'));\nENDSEC;\nDATA;\n#1=A();\n" +
>         std::string(kTail));
>     EXPECT_EQ(p.file.instances.size(), 1u);
>     EXPECT_EQ(p.file.header.schemas, (std::vector<std::string>{"S"}));
>     ASSERT_EQ(p.diags.items().size(), 1u) << all_messages(p.diags);
>     EXPECT_EQ(p.diags.items()[0].code, "step.syntax");
>     EXPECT_EQ(p.diags.items()[0].line, 4u);
>   }
>   {
>     // No schema named.
>     const auto p = parse(
>         "ISO-10303-21;\nHEADER;\nFILE_DESCRIPTION((''),'2;1');\nENDSEC;\nDATA;\n"
>         "#1=A();\n" +
>         std::string(kTail));
>     EXPECT_EQ(p.file.instances.size(), 1u);
>     EXPECT_EQ(codes(p.diags), (std::vector<std::string>{"step.header"}));
>     EXPECT_EQ(p.diags.items()[0].severity, Severity::Warning);
>   }
>   {
>     // No header at all.
>     const auto p = parse("ISO-10303-21;\nDATA;\n#1=A();\n" + std::string(kTail));
>     EXPECT_EQ(p.file.instances.size(), 1u);
>     EXPECT_EQ(codes(p.diags), (std::vector<std::string>{"step.header"}));
>   }
>   {
>     // The header runs into the data section.
>     const auto p =
>         parse("ISO-10303-21;\nHEADER;\nFILE_SCHEMA(('S'));\nDATA;\n#1=A();\n" + std::string(kTail));
>     EXPECT_EQ(p.file.instances.size(), 1u);
>     EXPECT_EQ(codes(p.diags), (std::vector<std::string>{"step.syntax"}));
>     EXPECT_EQ(p.diags.items()[0].line, 4u);
>   }
>   {
>     // Text after the end marker.
>     const auto p = parse(wrap("#1=A();\n") + "something else\n");
>     EXPECT_EQ(p.file.instances.size(), 1u);
>     EXPECT_EQ(codes(p.diags), (std::vector<std::string>{"step.trailing_data"}));
>     EXPECT_EQ(p.diags.items()[0].line, 11u);
>   }
>   {
>     // An unknown word where a section should begin.
>     const auto p = parse(
>         "ISO-10303-21;\nHEADER;\nFILE_SCHEMA(('S'));\nENDSEC;\nBANANA;\nDATA;\n"
>         "#1=A();\n" +
>         std::string(kTail));
>     EXPECT_EQ(p.file.instances.size(), 1u);
>     EXPECT_TRUE(p.file.complete);
>     EXPECT_GE(p.diags.count("step.syntax"), 1u);
>     EXPECT_EQ(first(p.diags, "step.syntax")->line, 5u);
>   }
> }
>
> TEST(Part21, ManyErrorsAreCountedAndCapped) {
>   std::string data;
>   for (int i = 1; i <= 1000; ++i) data += "#" + std::to_string(i) + "=A(;\n";
>   data += "#2000=B();\n";
>   const auto p = parse(wrap(data));
>   ASSERT_EQ(p.file.instances.size(), 1u);
>   EXPECT_EQ(p.diags.count("step.syntax"), 1000u);
>   EXPECT_EQ(p.diags.items().size(), 50u);  // the default cap per code
>   EXPECT_EQ(p.diags.total(Severity::Error), 1000u);
> }
>
> // --- jobs --------------------------------------------------------------------------------------
>
> class RecordingJob final : public fg::JobContext {
>  public:
>   explicit RecordingJob(int cancel_after) : cancel_after_(cancel_after) {}
>   void report(std::string_view stage, double fraction) override {
>     stages.emplace_back(stage);
>     fractions.push_back(fraction);
>   }
>   bool cancelled() const override { return cancel_after_ >= 0 && polls_++ >= cancel_after_; }
>   std::vector<std::string> stages;
>   std::vector<double> fractions;
>
>  private:
>   int cancel_after_;
>   mutable int polls_ = 0;
> };
>
> std::string many_instances(int count) {
>   std::string data;
>   data.reserve(static_cast<std::size_t>(count) * 48);
>   for (int i = 1; i <= count; ++i) {
>     data += "#" + std::to_string(i) + "=CARTESIAN_POINT('',(" + std::to_string(i) +
>             ".5,-2.25E-1,#" + std::to_string(count - i + 1) + "));\n";
>   }
>   return data;
> }
>
> TEST(Part21, ProgressIsReportedAndCancellationStopsTheWork) {
>   const std::string text = wrap(many_instances(50000));
>   {
>     RecordingJob job(-1);
>     fg::Diagnostics diags;
>     const auto file = fg::step::parse_exchange_file(text, diags, job);
>     EXPECT_EQ(file.instances.size(), 50000u);
>     EXPECT_FALSE(file.cancelled);
>     ASSERT_GE(job.fractions.size(), 5u);
>     for (std::size_t i = 0; i < job.fractions.size(); ++i) {
>       EXPECT_GT(job.fractions[i], 0.0);
>       EXPECT_LE(job.fractions[i], 1.0);
>       if (i > 0) EXPECT_GE(job.fractions[i], job.fractions[i - 1]);
>     }
>   }
>   {
>     RecordingJob job(2);
>     fg::Diagnostics diags;
>     const auto file = fg::step::parse_exchange_file(text, diags, job);
>     EXPECT_TRUE(file.cancelled);
>     EXPECT_FALSE(file.complete);
>     EXPECT_GT(file.instances.size(), 0u);
>     EXPECT_LT(file.instances.size(), 50000u);
>     EXPECT_FALSE(diags.has_errors());  // a cancelled read is not a damaged file
>   }
> }
>
> TEST(Part21, LargeFile) {
>   const int count = 300000;
>   const std::string text = wrap(many_instances(count));
>   fg::Diagnostics diags;
>   const auto t0 = std::chrono::steady_clock::now();
>   const auto file = fg::step::parse_exchange_file(text, diags, fg::null_job_context());
>   const double seconds =
>       std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
>   ASSERT_EQ(file.instances.size(), static_cast<std::size_t>(count));
>   EXPECT_TRUE(diags.items().empty());
>   EXPECT_EQ(file.names.size(), 4u);  // three header entities and CARTESIAN_POINT
>   // Every reference resolves: instance i names instance count - i + 1.
>   for (const int i : {1, 2, 150000, 299999, 300000}) {
>     const Instance& inst = file.instances[static_cast<std::size_t>(i) - 1];
>     EXPECT_EQ(inst.id, static_cast<std::uint64_t>(i));
>     const auto params = file.params(file.records_of(inst)[0]);
>     const auto coords = file.items(params[1]);
>     ASSERT_EQ(coords.size(), 3u);
>     EXPECT_EQ(coords[0].real, static_cast<double>(i) + 0.5);
>     EXPECT_EQ(coords[1].real, -0.225);
>     EXPECT_EQ(file.target(coords[2]), count - i);
>   }
>   std::printf("[ measured ] %d instances, %.1f MB, read in %.3f s (%.0f MB/s)\n", count,
>               static_cast<double>(text.size()) / 1.0e6, seconds,
>               static_cast<double>(text.size()) / 1.0e6 / seconds);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[Damage]] - `contains` [EXTRACTED]
- [[P1 criterion 1 exchange-file parsing]] - `implements` [INFERRED]
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - `implements` [INFERRED]
- [[P1 tests by module]] - `implements` [INFERRED]
- [[P1.2 exchange-file parser, tests first]] - `references` [INFERRED]
- [[Parsed]] - `contains` [EXTRACTED]
- [[RecordingJob]] - `contains` [EXTRACTED]
- [[TEST()_15]] - `contains` [EXTRACTED]
- [[all_messages()]] - `contains` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[codes()_1]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[dump()]] - `contains` [EXTRACTED]
- [[fg_tests smoke, core, part21, reader, reader fuzz, real files, spline, API, report, CLI, interval, primitive, graph, compile, evaluator, kernel, face set, solid leaf, assembly, determinism, s_6b2dce06]] - `references` [EXTRACTED]
- [[first()]] - `contains` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[limits]] - `imports` [EXTRACTED]
- [[many_instances()]] - `contains` [EXTRACTED]
- [[parse()]] - `contains` [EXTRACTED]
- [[part21.h]] - `imports` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[string_view_32]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]
- [[wrap()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation