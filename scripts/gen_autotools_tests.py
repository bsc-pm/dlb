#!/usr/bin/env python3
"""Generate tests/Makefile.am and tests/run-test.sh from the Meson test definitions.

Run from the top source directory:

    python3 scripts/gen_autotools_tests.py

Meson is the source of truth. Edit the meson.build files, rerun this script
and commit the regenerated files.
"""

import json
import os
import re
import shlex
import subprocess
import sys
import tempfile

DLB_HEADER = """\
#################################################################################
#  Copyright 2009-2026 Barcelona Supercomputing Center                          #
#                                                                               #
#  This file is part of the DLB library.                                        #
#                                                                               #
#  DLB is free software: you can redistribute it and/or modify                  #
#  it under the terms of the GNU Lesser General Public License as published by  #
#  the Free Software Foundation, either version 3 of the License, or            #
#  (at your option) any later version.                                          #
#                                                                               #
#  DLB is distributed in the hope that it will be useful,                       #
#  but WITHOUT ANY WARRANTY; without even the implied warranty of               #
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the                #
#  GNU Lesser General Public License for more details.                          #
#                                                                               #
#  You should have received a copy of the GNU Lesser General Public License     #
#  along with DLB.  If not, see <https://www.gnu.org/licenses/>.                #
#################################################################################
"""

MAKEFILE_HEADER = """\
# GENERATED FILE. DO NOT EDIT.
#
# Generated from the Meson test definitions by scripts/gen_autotools_tests.py.
# To regenerate, run from the top source directory:
#
#     python3 scripts/gen_autotools_tests.py
#
"""

RUNTEST_HEADER = """\
# GENERATED FILE. DO NOT EDIT.
#
# Generated from the Meson test definitions by scripts/gen_autotools_tests.py.
# To regenerate, run from the top source directory:
#
#     python3 scripts/gen_autotools_tests.py
#
# Used as LOG_COMPILER by Automake's test harness: $1 is the test program and
# the remaining arguments are passed through to it. Sets the per-test
# environment, then runs the test.
"""

# Only these variables are copied from Meson's per-test env into run-test.sh.
# Everything else (PYTHONPATH, LD_LIBRARY_PATH, ...) points into Meson's
# temporary build dir and is set in AM_TESTS_ENVIRONMENT instead.
EXPORTED_ENV_VARS = ("DLB_ARGS",)

SKIP_SUITES = {"meson-only"}

TESTS_DIR = "tests"


def run_meson_introspect(builddir, what):
    out = subprocess.run(
        ["meson", "introspect", f"--{what}", builddir],
        check=True, capture_output=True, text=True,
    ).stdout
    return json.loads(out)


def canonical(path):
    """Automake's canonical name: every non-alphanumeric char becomes '_'."""
    return re.sub(r"[^A-Za-z0-9@_]", "_", path)


def build_source_map(targets, srcroot):
    """Map absolute output filename -> list of sources relative to tests/."""
    result = {}
    base = os.path.join(srcroot, TESTS_DIR)
    for tgt in targets:
        srcs = []
        for group in tgt.get("target_sources", []):
            srcs += group.get("sources", [])
        rel = [os.path.relpath(s, base) for s in srcs]
        for fn in tgt.get("filename", []):
            result[os.path.realpath(fn)] = rel
    return result


def autotools_path(test, builddir):
    """Program path relative to tests/ (what goes in check_PROGRAMS).

    REVIEW: adapt this to however your Meson layout maps to tests/unit/...
    By default we reuse the path of the executable inside the Meson build dir,
    stripped of the leading 'tests/'.
    """
    exe = os.path.relpath(os.path.realpath(test["cmd"][0]), os.path.realpath(builddir))
    prefix = TESTS_DIR + os.sep
    return exe[len(prefix):] if exe.startswith(prefix) else exe


def detect_language(sources):
    """'fortran' if any source is Fortran, else 'c'. Case-insensitive, so .F90 counts."""
    for s in sources:
        if os.path.splitext(s)[1].lower() in {".f", ".f90"}:
            return "fortran"
        if os.path.splitext(s)[1].lower() == ".c":
            return "c"
        if os.path.splitext(s)[1].lower() == ".py":
            return "python"
    return "unknown"


def main():
    if not os.path.isdir(TESTS_DIR):
        sys.exit(f"error: '{TESTS_DIR}' not found; run from the top source directory")

    srcroot = os.getcwd()

    with tempfile.TemporaryDirectory(prefix="meson-gen-") as builddir:
        subprocess.run(["meson", "setup", builddir], check=True)
        tests = run_meson_introspect(builddir, "tests")
        targets = run_meson_introspect(builddir, "targets")
        srcmap = build_source_map(targets, srcroot)

        real_builddir = os.path.realpath(builddir)
        entries = []
        for t in tests:
            suites = {s.split(":")[-1] for s in t.get("suite", [])}
            if suites & SKIP_SUITES:
                continue

            exe = os.path.realpath(t["cmd"][0])
            env = {k: v for k, v in (t.get("env") or {}).items()
                   if k in EXPORTED_ENV_VARS}
            if exe.startswith(real_builddir + os.sep):
                kind = "program"
                path = autotools_path(t, builddir)
                sources = srcmap.get(exe, [path + ".c"])
                language = detect_language(sources)
            else:
                # Interpreted test: cmd = [interpreter, script, args...]
                kind = "script"
                script = os.path.realpath(t["cmd"][1])
                path = os.path.relpath(script, os.path.join(srcroot, TESTS_DIR))
                sources = []
                language = detect_language(script)
            entries.append({
                "name": t["name"],
                "kind": kind,
                "path": path,
                "sources": sources,
                "language": language,
                "env": env,
                "should_fail": any(s.split(":")[-1] == "xfail" for s in t.get("suite", [])),
            })

    write_makefile_am(entries)
    write_run_test(entries)
    print(f"Generated {len(entries)} tests in {TESTS_DIR}/")


def write_makefile_am(entries):
    c_programs = [e for e in entries if e["kind"] == "program" and e["language"] == "c"]
    f_programs = [e for e in entries if e["kind"] == "program" and e["language"] == "fortran"]
    scripts = [e for e in entries if e["kind"] == "script"]

    lines = []
    lines.append(DLB_HEADER)
    lines.append(MAKEFILE_HEADER)
    lines.append("COMMON_CPPFLAGS = -I$(top_builddir) -I$(top_builddir)/src -I$(top_srcdir)/src"
                 " -I$(top_srcdir)/src/apis -I$(top_srcdir)/tests/unit")
    lines.append("COMMON_CFLAGS = $(AC_CFLAGS)")
    lines.append("COMMON_FCFLAGS = $(AC_FCFLAGS) -I$(top_srcdir)/src/apis")
    lines.append("AM_LDFLAGS = $(AC_LDFLAGS) -static")
    lines.append("")
    lines.append("if HAVE_HWLOC")
    lines.append("COMMON_CPPFLAGS += $(HWLOC_CPPFLAGS) -DHWLOC_LIB")
    lines.append("AM_LDFLAGS += $(HWLOC_LDFLAGS)")
    lines.append("endif")
    lines.append("")
    lines.append("if HAVE_NVTX")
    lines.append("COMMON_CPPFLAGS += $(NVTX_CPPFLAGS)")
    lines.append("endif")
    lines.append("")
    lines.append("AM_CPPFLAGS = $(COMMON_CPPFLAGS) $(PERFO_CPPFLAGS)")
    lines.append("AM_CFLAGS = $(COMMON_CFLAGS) $(PERFO_CFLAGS)")
    lines.append("AM_FCFLAGS = $(COMMON_FCFLAGS) $(PERFO_FCFLAGS)")
    lines.append("LDADD = $(top_builddir)/libdlb.la")
    lines.append("")
    lines.append("AM_TESTS_ENVIRONMENT = \\")
    lines.append("  PYTHONPATH='$(abs_top_builddir)/src/apis/python_bindings'; export PYTHONPATH; \\")
    lines.append("  DLB_ABI_DIR='$(top_srcdir)/tests/abi'; export DLB_ABI_DIR; \\")
    lines.append("  DLB_LIB_DIR='$(top_builddir)/.libs'; export DLB_LIB_DIR;")
    lines.append("")
    lines.append("check_PROGRAMS =")
    lines.append("XFAIL_TESTS =")
    lines.append("")

    for e in c_programs:
        lines.append(f"check_PROGRAMS += {e['path']}")
        lines.append(f"{canonical(e['path'])}_SOURCES = {' '.join(e['sources'])}")
        if e["should_fail"]:
            lines.append(f"XFAIL_TESTS += {e['path']}")
        lines.append("")

    lines.append("if HAVE_FORTRAN")
    lines.append("")
    for e in f_programs:
        lines.append(f"check_PROGRAMS += {e['path']}")
        lines.append(f"{canonical(e['path'])}_SOURCES = {' '.join(e['sources'])}")
        if e["should_fail"]:
            lines.append(f"XFAIL_TESTS += {e['path']}")
        lines.append("")
    lines.append("endif # HAVE_FORTRAN")
    lines.append("")


    lines.append("if DEBUG_LIB")
    lines.append("DEBUG_LD_ADD = $(top_builddir)/libdlb_dbg.la")
    lines.append("")
    for e in c_programs:
        lines.append(f"check_PROGRAMS += {e['path']}_dbg")
        lines.append(f"{canonical(e['path'])}_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)")
        lines.append(f"{canonical(e['path'])}_dbg_CFLAGS = $(COMMON_CFLAGS) $(DEBUG_CFLAGS)")
        lines.append(f"{canonical(e['path'])}_dbg_SOURCES = {' '.join(e['sources'])}")
        lines.append(f"{canonical(e['path'])}_dbg_LDADD = $(DEBUG_LD_ADD)")
        if e["should_fail"]:
            lines.append(f"XFAIL_TESTS += {e['path']}_dbg")
        lines.append("")

    lines.append("if HAVE_FORTRAN")
    lines.append("")
    for e in f_programs:
        lines.append(f"check_PROGRAMS += {e['path']}_dbg")
        lines.append(f"{canonical(e['path'])}_dbg_CPPFLAGS = $(COMMON_CPPFLAGS) $(DEBUG_CPPFLAGS)")
        lines.append(f"{canonical(e['path'])}_dbg_FCFLAGS = $(COMMON_FCFLAGS) $(DEBUG_FCFLAGS)")
        lines.append(f"{canonical(e['path'])}_dbg_SOURCES = {' '.join(e['sources'])}")
        lines.append(f"{canonical(e['path'])}_dbg_LDADD = $(DEBUG_LD_ADD)")
        if e["should_fail"]:
            lines.append(f"XFAIL_TESTS += {e['path']}_dbg")
        lines.append("")
    lines.append("endif # HAVE_FORTRAN")
    lines.append("")

    lines.append("endif # DEBUG_LIB")
    lines.append("")

    lines.append("SCRIPT_TESTS =")
    lines.append("")
    lines.append("if HAVE_PYTHON36")
    lines.append("")
    for e in scripts:
        lines.append(f"SCRIPT_TESTS += {e['path']}")
        if e["should_fail"]:
            lines.append(f"XFAIL_TESTS += {e['path']}")
    lines.append("")
    lines.append("endif # HAVE_PYTHON36")
    lines.append("")

    lines.append("TESTS = $(check_PROGRAMS) $(SCRIPT_TESTS)")
    lines.append("EXTRA_DIST = run-test.sh $(SCRIPT_TESTS)")
    lines.append("")
    lines.append("TEST_EXTENSIONS = .py")
    lines.append("LOG_COMPILER = $(SHELL) $(srcdir)/run-test.sh")
    lines.append("PY_LOG_COMPILER = $(SHELL) $(srcdir)/run-test.sh $(PYTHON)")
    lines.append("")

    with open(os.path.join(TESTS_DIR, "Makefile.am"), "w") as f:
        f.write("\n".join(lines))


def write_run_test(entries):
    lines = []
    lines.append("#!/bin/sh")
    lines.append(DLB_HEADER)
    lines.append(RUNTEST_HEADER)
    lines.append("set_env() {")
    lines.append('  case "$1" in')
    for e in entries:
        test_name = shlex.quote(os.path.basename(e['path']))
        lines.append(f"  {test_name}|{test_name}_dbg)")
        for var, val in sorted(e["env"].items()):
            lines.append(f"    {var}={shlex.quote(str(val))}; export {var}")
        lines.append("    ;;")
    lines.append("esac")
    lines.append("}")
    lines.append("")
    lines.append('for arg in "$@"; do')
    lines.append('  set_env "$(basename "$arg")"')
    lines.append("done")
    lines.append("")
    lines.append("if command -v timeout >/dev/null 2>&1; then")
    lines.append("  exec timeout -k 5 30 \"$@\"")
    lines.append("fi")
    lines.append('exec "$@"')

    path = os.path.join(TESTS_DIR, "run-test.sh")
    with open(path, "w") as f:
        f.write("\n".join(lines))
    os.chmod(path, 0o755)


if __name__ == "__main__":
    main()
