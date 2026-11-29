"""Functional tests for simplewc output and file handling."""

import os
import unittest

from cli import CliTestCase


class TestCounts(CliTestCase):

    CONTENTS = {
        "normal": b"hello world\nfoo bar baz\n",
        "empty": b"",
        "no_trailing_newline": b"one\nlast line",
        "newlines_only": b"\n\n\n",
        "whitespace_only": b"\t\v\f\r \n",
        "repeated_spaces": b"  lead  and  trail  \n",
        "crlf": b"dos\r\nline\r\n",
        "nul_bytes": b"ab\0cd ef\n\0\n\0",
        "utf8": "h\u00e9llo w\u00f6rld \u2603\n".encode(),
        "every_byte_value": bytes(range(256)) * 4,
        "long_line": b"x " * 500000 + b"\n",
        "many_lines": b"a\n" * 200000,
        "single_char": b"x",
    }

    def test_contents(self):
        for label, data in self.CONTENTS.items():
            with self.subTest(label=label):
                self.assert_matches_wc(self.write(label, data))

    def test_exact_output_format(self):
        name = self.write("a", b"hello world\nfoo bar baz\n")
        res = self.run_cmd(name)

        self.assertEqual(res.stdout, b"2 5 24 a\n")

    def test_dev_null(self):
        res = self.run_cmd("/dev/null")

        self.assertEqual(res.returncode, 0)
        self.assertEqual(res.stdout, b"0 0 0 /dev/null\n")

    def test_absolute_path_printed_as_given(self):
        name = self.write("a", b"a\n")
        path = os.path.join(self.dir, name)

        res = self.run_cmd(path)

        self.assertEqual(
            res.stdout,
            ("1 1 2 %s\n" % path).encode(),
        )


class TestFileNames(CliTestCase):

    def test_names(self):
        for name in [
            "with space",
            "tab\tname",
            "\u00e9t\u00e9",
            "a" * 255,
            "-",
            "*",
            '"quote',
        ]:
            with self.subTest(name=name):
                self.assert_matches_wc(self.write(name, b"a b\n"))

    def test_dash_name_after_double_dash(self):
        self.write("-x", b"a b\n")
        res = self.run_cmd("--", "-x")

        self.assertEqual(res.returncode, 0)
        self.assertEqual(res.stdout, b"1 2 4 -x\n")

    def test_dash_name_with_dot_slash(self):
        self.write("-x", b"a b\n")
        res = self.run_cmd("./-x")

        self.assertEqual(res.returncode, 0)
        self.assertEqual(res.stdout, b"1 2 4 ./-x\n")

    def test_symlink(self):
        self.write("target", b"a b c\n")
        os.symlink("target", os.path.join(self.dir, "link"))

        self.assert_matches_wc("link")


class TestMultipleFiles(CliTestCase):

    def test_two_files_total(self):
        a = self.write("a", b"hello world\nfoo bar baz\n")
        b = self.write("b", b"ab cd ef\n")

        self.assert_matches_wc(a, b)

    def test_many_files_total(self):
        names = [
            self.write(
                "f%d" % i,
                b"w" * i + b"\n" * (i % 3),
            )
            for i in range(50)
        ]

        self.assert_matches_wc(*names)

    def test_same_file_twice(self):
        a = self.write("a", b"x y z\n")

        self.assert_matches_wc(a, a)

    def test_empty_files_total(self):
        a = self.write("a", b"")
        b = self.write("b", b"")

        self.assert_matches_wc(a, b)

    def test_total_is_a_file_name(self):
        # A file named "total" is printed like any other.
        t = self.write("total", b"a\n")
        res = self.run_cmd(t, t)

        self.assertEqual(
            res.stdout,
            b"1 1 2 total\n"
            b"1 1 2 total\n"
            b"2 2 4 total\n",
        )


if __name__ == "__main__":
    unittest.main()