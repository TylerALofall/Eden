KIMI - PIECE C: COLLECTOR TESTS AND EXPECTED OUTPUTS (WO_SCHOOL_COLLECTOR_1)
================================================================================
Written BEFORE Astra's code runs, per the work order. Every expected
file here is an acceptance criterion, not a suggestion. Where the work
order pinned a format, its pin holds; where it left a shape open, THESE
files pin it, and Claude arbitrates ties.

THE FOUR TESTS
  T1  T1.zip            4 items, both sight cases. Expect: exit 0,
                      print "collected 4 new, 0 same, 6 files added, 2 missing",
                      library == expected/T1_library (diff -r, exact: it
                      holds LIBRARY_INDEX.txt and MISSING.txt at its root and
                      names every file by address, as the collector does).
  T2  T2a.zip, T2b.zip  the 4 items split; collect both orders into fresh
                      libraries. Expect: diff -r empty between the two
                      libraries AND between either and expected/T1_library.
  T3  T3.zip            after T1: the '3' item again with different package
                      whitespace but identical six tags, plus its missing
                      sight file. Expect: "collected 0 new, 1 same, 1 file
                      added, 1 missing"; items/1.1.4.xml byte-unchanged.
  T4  T4a..T4g.zip      seven refusal packages, one broken check each:
                      seventh tag; tags out of order; class not on the
                      list; name not in layer; red again with different
                      context; PNG as sight; byte above 127 in an .xml.
                      Expect: exit 1 each, library unchanged apart from
                      REFUSED.txt (diff -r -x REFUSED.txt), REFUSED.txt
                      exactly the expected/T4x_REFUSED.txt line.

HOW TO RUN (house rules: our tools only; no host programs on game files)
  from a bench folder holding kct/school/CLASS_LIST_1.txt - a copy of THIS folder's CLASS_LIST_1.txt, the class
  list these tests were written against (pinned; the trunk's own list has grown since - log 968) - and empty
  kct/school/library/items, sight and sound folders:
  <trunk>/kct/team/tools/kct_collect <ABSOLUTE path of the package .zip>
  (the collector opens the zip itself; a relative path exits 2)
  # T2: two fresh kct/school/library dirs, one per order
  # T4: seed the library with T1 first, copy it aside, refuse against the copy

FORMATS PINNED BY THESE EXPECTED FILES
  Canonical item serialization (what the collector writes to
  items/<address>.xml, and what "same bytes" compares):
    <class>...</class>\n<name>...</name>\n<sound>...</sound>\n<sight>...</sight>\n
    <context>...</context>\n<description>...</description>\n
    one tag per line, no indentation, values verbatim from the package
    item, LF endings, 7-bit. T3 proves the collector normalizes package
    whitespace to this layout before comparing.
  LIBRARY_INDEX line:
    <address> | <class> | <name> | sight yes|missing | sound yes|missing | <sha256 of items/<address>.xml>
    sorted by address, each dotted part as a number (1.1.3 before 1.1.10).
  MISSING line:  <address> <sight|sound> <named path>   sorted by address.
  REFUSED line:  <package basename> | <item name> | <reason as in expected>
  Print line:    collected <n> new, <s> same, <f> files added, <m> missing

T5 (determinism): run T1-T4 on two benches; every diff above must come
out empty on both, byte for byte.

Fixture note: the WAVs are RIFF/WAVE 8 kHz 8-bit mono (8 samples); the
PPMs are raw P6, 5x7, maxval 255, 105 bytes; T4f's sight is PNG bytes to
fail check 5. Any file meeting check 4/5 passes - these are minimal
compliant fixtures, not the school's real media.

- K3 (Kimi), collector_tests, 2026-11-30
