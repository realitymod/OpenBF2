# Embedded Python

`[CHOSEN, not recovered]` Every image embeds CPython 2.7.18 as `dice_py`. Retail shipped
CPython 2.3.4 under the same name; Project Reality's scripts need 2.7. The runtime ships with
the binaries, so no platform needs an installed Python. See
[docs/building.md](../../../../docs/building.md#embedded-python) for the staged layout.

## Contents

| Path | What it is |
| --- | --- |
| `py-src-2.7.18/` | python.org `Python-2.7.18.tgz` (SHA-256 `da3080e3b488f648a3d7a4560ddee895284c3380b11d6de75edb986526b9a814`), unmodified |
| `CMakeLists.txt` | Builds `dice_py`, the extension modules and `pylib-2.7.18.zip`; defines `dice_py_stage()` |
| `dice_getpath.c` | Module search path; replaces `Modules/getpath.c` and `PC/getpathp.c` |
| `unix/config.c` | Linux built-in module table, mirroring `PC/config.c` |
| `unix/pyconfig.h` | `./configure --enable-unicode=ucs2 --with-threads --without-ensurepip` on Ubuntu 22.04 x86-64 |
| `make_stdlib_zip.cmake` | Writes the standard-library zip |

SQLite comes from `../sqlite-3.46.1/` (the 3.46.1 amalgamation, `sqlite-amalgamation-3460100.zip`,
SHA3-256 `af6aae8d3eccc608857c63cf56efbadc70da48b5c719446b353ed88dded1e288`).

## Modules

The split follows upstream's Windows build:

- **Built into `dice_py`:** the core and every module in 2.7.18's `PC/config.c`. On Linux,
  `unix/config.c` lists the same set with `posix` for `nt`, without `msvcrt`, `_subprocess`,
  `_winreg` and (64-bit, as `setup.py` does) `imageop`, and with `pwd`, `fcntl` and `_locale`.
  zlib is CPython's bundled 1.2.11, with hidden symbols on Linux so it cannot interpose with the
  engine's zlib 1.2.3.
- **Separate, in `lib-dynload`:** `_socket`, `select`, `unicodedata`, `_sqlite3` (SQLite linked
  in, `SQLITE_OMIT_LOAD_EXTENSION`), `pyexpat`, `_elementtree`, `_multiprocessing`. Each links
  `dice_py`; Linux modules find it through `$ORIGIN/..`.
- **Not built:** `_ssl` and `_hashlib` (no OpenSSL; `hashlib` falls back to the built-in `_md5`
  and `_sha*`), `_ctypes`, `bz2`, `_bsddb`, `_tkinter`, `_msi`, `winsound`, `readline`, test modules.

Both platforms use UCS2 (`sys.maxunicode == 0xFFFF`), as Windows must and as Project Reality's
retail Linux build did.

## Standard library

`pylib-2.7.18.zip` holds `Lib/*.py` as source; `zipimport` compiles imported modules in memory.
Left out: `test/`, every `test/` or `tests/` package, `idlelib/`, `lib-tk/`, `lib2to3/`,
`ensurepip/`, `ctypes/`, `bsddb/`, `msilib/`, `curses/`, `plat-*/` and `site-packages/`.

## Module search path

`dice_getpath.c` builds `sys.path` from the location of the `dice_py` file before `Py_Initialize`
runs, so the codec registry's first `import encodings` finds the zip:
`<runtime>/pylib-2.7.18.zip` and `<runtime>/lib-dynload`, where `<runtime>` is the directory of
`libdice_py.so` on Linux and `bin/win32` or `bin/win64` beside `dice_py.dll` on Windows.
`PYTHONHOME`, `PYTHONPATH` and installed Pythons are ignored. `sys.prefix` is `<runtime>`.
`PC/import_nt.c` still consults the `Software\Python\PythonCore\2.7` registry key for extension
modules, as upstream does.

## Local changes

Upstream built 2.7 with Visual Studio 2008. Building with the Universal CRT (Visual Studio 2015
and later, `_MSC_VER >= 1900`) needs three changes, each marked `OpenBF2:` in the source:

- `Modules/errnomodule.c`: Visual Studio 2010 added POSIX socket values to `errno.h`
  (`EWOULDBLOCK` 140 and others), which the module preferred over the `WSAE*` codes sockets
  actually raise, so `errno.EWOULDBLOCK != 10035` and Project Reality's PRISM accept loop logged
  every idle poll. They are undefined, as in Python 3, so the WSA values are exported.

- `Modules/timemodule.c`: the UCRT declares only `_timezone`, `_daylight` and `_tzname`; the plain
  names are mapped to them.
- `Modules/posixmodule.c`: `_PyVerify_fd` read the CRT's private `__pioinfo` table, which the UCRT
  does not export. The UCRT branch asks `_get_osfhandle` with a thread-local no-op invalid
  parameter handler, as Python 3.5 does. The Visual Studio 2005–2013 branch is unchanged.

## Batch scripts

The `Code/Build` and `Code/Tests` batch scripts link `OBJ\python\release\dice_py.lib`
(`OBJ\python\x64\release` on x64). `Code\Build\python\build_python.cmd [x86|x64]` builds this
project on its own and lays out `dice_py.dll`, `dice_py.lib` and `bin\win32\` (`bin\win64\`)
there. A script that runs Python copies the DLL and the `bin` directory beside its executable.

## Check

`ctest -R dice_py` (Linux, `-DBUILD_TESTING=ON`) runs `Code/Tests/dice_py_runtime_check.cpp`
against the staged runtime from another working directory.
