Recamán's sequence: audit supporting Appendix A (2026-12-07)
Brandon Mikowski. Finite checks, not an occurrence record or a proof of omission.

Build with a C++17 compiler. The 10^16 passes each require several GB of RAM.
The 100 million literal edge-control pass is also memory intensive.

  for src in exit_audit inheritance_census audit_descent_literal cover_origins \
      strip_scan edge_controls break_edge_first break_higher_edge; do
    c++ -std=c++17 -O3 -Wall -Wextra -Wpedantic "$src.cpp" -o "$src"
  done

Small literal cross-check (Bash):
  ./audit_descent_literal > literal.txt
  ./exit_audit 3000000 checkpoints.txt > compressed.txt
  diff <(grep '^DD ' literal.txt) <(grep '^DD ' compressed.txt)

Find the corridor completion and run the two long enumerators:
  ./strip_scan 4000000000000 0 checkpoints.txt
  ./exit_audit 10000000000000000 checkpoints.txt
  ./inheritance_census 10000000000000000 checkpoints.txt > census.csv

Compare to strip-4e12.txt and exit-1e16.txt. The full census prints 32,436
post-fill candidates: 22,115 blocked first on low branches, 1 blocked first
at a singleton, and 10,320 blocked second on high branches.

Trace the first- and second-subtraction blockers to old writing blocks:
  ./cover_origins low-spans.txt checkpoints.txt > reproduced-low.txt
  ./cover_origins high-spans.txt checkpoints.txt > reproduced-high.txt
  python3 verify_low_witnesses.py census.csv reproduced-low.txt
  python3 verify_high_witnesses.py census.csv reproduced-high.txt

The supplied high-provenance.txt replay originally queried a slightly narrower
span in the second block. The witness verifier checks the returned source
against every candidate in the final census; high-spans.txt contains the
full spans for fresh runs.

Reproduce the edge counterexamples:
  ./edge_controls 100000000 > edge_controls_100m.txt
  python3 summarize_edges.py > reproduced-edges.txt
  diff -u edge_summary.txt reproduced-edges.txt
  ./break_edge_first 18078100 649116 647172 669114 18079400
  ./break_higher_edge 3883017801294 854443 852850 930058 3883017802365 4

The checkpoint file is derived from Benjamin Chaffin's independent landing log:
  curl -fsSL https://benchaffin.com/recaman/rec-landings-1e612.txt | python3 checkpoints.py > checkpoints.txt
