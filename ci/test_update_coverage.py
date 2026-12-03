import tempfile
import sys
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path
from unittest.mock import patch

import update_coverage as coverage


class InstructionCoverageTests(unittest.TestCase):
    def write_function(self, root, name, count):
        path = root / "test" / f"{name}.s"
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text("/* 0000 80000000 00000000 */ nop\n" * count)

    def test_bucket_boundaries_and_totals(self):
        counts = [1, 99, 100, 199, 200, 299, 300, 399, 400, 499,
                  500, 699, 700, 999, 1000, 1499, 1500, 1999, 2000]
        totals = [3] * 11
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for i, count in enumerate(counts):
                self.write_function(root, f"f{i}", count)
            buckets = coverage.instruction_buckets(
                {"src/test.c": {f"f{i}" for i in range(len(counts))}}, totals, root)
        self.assertEqual(buckets[:9], [[1, 2]] * 9)
        self.assertEqual(buckets[9:], [[2, 1], [3, 0]])
        self.assertEqual(sum(sum(pair) for pair in buckets), sum(totals))

    def test_hand_asm_copies_of_compiler_output_are_owners(self):
        def owner(line):
            match = coverage.PRAGMA_RE.search(line)
            return match and (match.group(1) or match.group(2))
        self.assertEqual(owner('#pragma GLOBAL_ASM("asm/us/nonmatchings/a/func_80000000.s")'), "func_80000000")
        self.assertEqual(owner('#pragma GLOBAL_ASM("hand_asm/23D10/func_80024974_manual.s")'), "func_80024974")
        self.assertEqual(owner('#pragma GLOBAL_ASM("hand_asm/fragments/x/func_86106784_rodata_manual.s")'), "func_86106784")
        self.assertIsNone(owner('#pragma GLOBAL_ASM("hand_asm/C2C0/func_8000B6C0.s")'))

    def test_matchings_tree_is_used_for_hand_asm_owners(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            path = root / "matchings" / "test" / "f.s"
            path.parent.mkdir(parents=True)
            path.write_text("/* 0000 80000000 00000000 */ nop\n" * 150)
            buckets = coverage.instruction_buckets({"src/test.c": {"f"}}, [1] * 11, root / "nonmatchings")
        self.assertEqual(buckets[1], [0, 1])

    def test_baseline_totals_are_read_from_existing_table(self):
        buckets = [[3, 2]] * 11
        snapshot = coverage.CoverageSnapshot(33, 55, 60, {}, buckets)
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "COVERAGE.md"
            path.write_text(coverage.render(snapshot, {}), encoding="utf-8")
            with patch.object(coverage, "BASELINE_TOTAL", 55):
                self.assertEqual(coverage.baseline_bucket_totals(path), [5] * 11)
            with self.assertRaisesRegex(ValueError, "baseline coverage table"):
                coverage.baseline_bucket_totals(path)

    def test_missing_assembly_fails_instead_of_inventing_size(self):
        with tempfile.TemporaryDirectory() as directory:
            with self.assertRaisesRegex(ValueError, "missing original assembly"):
                coverage.instruction_buckets({"src/test.c": {"absent"}}, [1] * 11, Path(directory))

    def test_directives_are_excluded_and_bucket_overflow_fails(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.write_function(root, "f", 2)
            with (root / "test/f.s").open("a") as output:
                output.write("/* 0000 80000000 00000000 */ .word 0\n")
            buckets = coverage.instruction_buckets({"src/test.c": {"f"}}, [1] * 11, root)
            self.assertEqual(buckets[0], [0, 1])
            with self.assertRaisesRegex(ValueError, "exceeds its baseline total"):
                coverage.instruction_buckets({"src/test.c": {"f"}}, [0] * 11, root)

    def test_svg_is_valid_deterministic_and_contains_counts(self):
        buckets = [[100, 25]] + [[0, 0] for _ in range(10)]
        graph = coverage.render_graph(buckets)
        ET.fromstring(graph)
        self.assertEqual(graph, coverage.render_graph(buckets))
        self.assertIn("100 C upstream; 25 open; 125 total", graph)

    def test_percentages_round_down(self):
        self.assertEqual(coverage.floor_percent(8399, 8400), "99.9%")
        self.assertEqual(coverage.floor_percent(9999, 10000), "99.9%")
        self.assertEqual(coverage.floor_percent(8400, 8400), "100.0%")
        self.assertEqual(coverage.floor_percent(1, 3), "33.3%")
        self.assertEqual(coverage.floor_percent(2, 3), "66.6%")
        self.assertEqual(coverage.floor_percent(1, 10000), "0.0%")
        self.assertEqual(coverage.floor_percent(0, 0), "0.0%")
        buckets = [[8399, 1]] + [[0, 0] for _ in range(10)]
        snapshot = coverage.CoverageSnapshot(8399, 8400, 8399 / 8400 * 100, {"src/a.c": 1}, buckets)
        rendered = coverage.render(snapshot, {"src/a.c": 8400})
        self.assertIn("| 0–99 | 8,399 | 1 | 8,400 | 99.9% |", rendered)
        self.assertIn("(99.9%)", rendered)
        self.assertIn("| `src/a.c` | 1 | 8,400 | 99.9% |", rendered)
        self.assertNotIn("100.0%", rendered)

    def test_check_detects_missing_or_stale_graph(self):
        buckets = [[1, 0]] + [[0, 0] for _ in range(10)]
        snapshot = coverage.CoverageSnapshot(1, 1, 100.0, {}, buckets)
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            argv = ["update_coverage.py", "--repo-root", str(root)]
            with patch.object(coverage, "snapshot", return_value=snapshot):
                with patch.object(sys, "argv", argv):
                    self.assertEqual(coverage.main(), 0)
                with patch.object(sys, "argv", argv + ["--check"]):
                    self.assertEqual(coverage.main(), 0)
                    graph = root / "docs/coverage.svg"
                    graph.write_text("stale")
                    self.assertEqual(coverage.main(), 1)
                    graph.unlink()
                    self.assertEqual(coverage.main(), 1)


if __name__ == "__main__":
    unittest.main()
