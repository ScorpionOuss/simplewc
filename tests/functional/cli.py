"""Shared helpers for simplewc functional tests."""

import os
import shlex
import subprocess
import tempfile
import unittest


# Force predictable wc output across different environments.
ENV = os.environ.copy()
ENV["LC_ALL"] = "C"

# The help output must begin with this prefix.
USAGE = b"Usage:"

# Allow the executable location to be overridden.
# By default, assume simplewc is in the repository root
# and cli.py is inside the tests directory.
REPO_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

COMMAND = shlex.split(
    os.environ.get(
        "SIMPLEWC",
        os.path.join(REPO_DIR, "simplewc"),
    )
)


class CliTestCase(unittest.TestCase):

    def setUp(self):
        self.dir = tempfile.mkdtemp(prefix="simplewc_test_")
        self.addCleanup(self.__remove_dir)

    def __remove_dir(self):
        # Restore permissions before removing the directory.
        for root, dirs, files in os.walk(self.dir):
            for name in dirs + files:
                path = os.path.join(root, name)

                if not os.path.islink(path):
                    os.chmod(path, 0o777)

        os.chmod(self.dir, 0o777)
        import shutil
        shutil.rmtree(self.dir)

    def write(self, name, data):
        """Create a file inside the test directory."""
        path = os.path.join(self.dir, name)

        with open(path, "wb") as f:
            f.write(data)

        return name

    def run_cmd(self, *args):
        """Execute simplewc with the supplied arguments."""
        return subprocess.run(
            [*COMMAND, *args],
            cwd=self.dir,
            env=ENV,
            stdin=subprocess.DEVNULL,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )

    def wc_counts(self, *names):
        """Obtain reference counts from the system wc command."""
        out = subprocess.run(
            ["wc", "--", *names],
            cwd=self.dir,
            env=ENV,
            stdin=subprocess.DEVNULL,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            check=True,
        ).stdout

        rows = []

        for line in out.decode().splitlines():
            l, w, b, name = line.split(None, 3)
            rows.append((int(l), int(w), int(b), name))

        return rows

    def assert_matches_wc(self, *names):
        """Compare simplewc output against the system wc."""
        res = self.run_cmd(*names)

        self.assertEqual(res.returncode, 0)
        self.assertEqual(res.stderr, b"")

        want = "".join(
            "%d %d %d %s\n" % row
            for row in self.wc_counts(*names)
        )

        self.assertEqual(res.stdout.decode(), want)

    def assert_usage_error(self, res, message):
        """Check that a command-line usage error is reported."""
        self.assertEqual(res.returncode, 1)
        self.assertEqual(res.stdout, b"")
        self.assertRegex(res.stderr, message)
        self.assertIn(b"Usage:", res.stderr)
