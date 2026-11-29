"""Functional tests: help and usage errors."""

import unittest

from cli import USAGE, CliTestCase


class TestHelp(CliTestCase):

    def test_h_prints_usage_on_stdout(self):
        res = self.run_cmd("-h")

        self.assertEqual(res.returncode, 0)
        self.assertTrue(res.stdout.startswith(USAGE))
        self.assertIn(b"-h", res.stdout.split(USAGE, 1)[1])
        self.assertEqual(res.stderr, b"")

    def test_h_before_files_does_not_count(self):
        name = self.write("a", b"a b\n")
        res = self.run_cmd("-h", name)

        self.assertEqual(res.returncode, 0)
        self.assertTrue(res.stdout.startswith(USAGE))
        self.assertNotIn(b" a\n", res.stdout)

    def test_hh(self):
        res = self.run_cmd("-hh")

        self.assertEqual(res.returncode, 0)
        self.assertTrue(res.stdout.startswith(USAGE))


class TestUsageErrors(CliTestCase):

    def test_no_arguments(self):
        self.assert_usage_error(
            self.run_cmd(),
            rb"simplewc: missing file operand\n",
        )

    def test_only_double_dash(self):
        self.assert_usage_error(
            self.run_cmd("--"),
            rb"simplewc: missing file operand\n",
        )

    def test_unknown_option(self):
        name = self.write("a", b"a\n")

        self.assert_usage_error(
            self.run_cmd("-x", name),
            rb"invalid option -- 'x'",
        )

    def test_unknown_option_after_h(self):
        # Options are handled in order: -h wins before -x is seen.
        res = self.run_cmd("-h", "-x")

        self.assertEqual(res.returncode, 0)
        self.assertTrue(res.stdout.startswith(USAGE))

    def test_long_option(self):
        self.assert_usage_error(
            self.run_cmd("--help"),
            rb"invalid option -- '-'",
        )


if __name__ == "__main__":
    unittest.main()
