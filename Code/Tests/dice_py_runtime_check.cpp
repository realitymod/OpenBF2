// [TEMP] [CHOSEN, not recovered] Runtime check of the bundled interpreter (External/python-embedded).
// Starts dice_py from its staged layout, with the working directory elsewhere and no installed
// Python required, then exercises the module split, the standard-library zip and an
// initialize/finalize cycle as PythonHost performs it. Exits non-zero on the first failure.

#include <Python.h>

#include <cstdio>

namespace
{
const char* const kChecks = R"PY(
import sys
assert sys.version_info[:3] == (2, 7, 18), sys.version
assert sys.maxunicode == 0xFFFF, 'expected a UCS2 build'
assert len(sys.path) == 2, sys.path
assert sys.path[0].endswith('/pylib-2.7.18.zip'), sys.path
assert sys.path[1].endswith('/lib-dynload'), sys.path

builtin = ['_sre', '_struct', '_collections', '_functools', '_heapq', '_json', '_io', '_random',
           '_md5', '_sha', '_sha256', '_sha512', 'datetime', 'math', 'time', 'zlib', 'cPickle',
           'cStringIO', 'itertools', 'operator', 'array', 'binascii', '_codecs', '_multibytecodec',
           '_codecs_jp', 'posix', 'pwd', 'fcntl', 'errno', 'signal', '_locale', 'thread',
           'zipimport', '_weakref', '_symtable', 'mmap', '_csv', 'parser', '_lsprof', '_hotshot',
           '_bisect', 'future_builtins', 'strop', 'cmath', 'audioop', 'gc', '_ast', 'marshal', 'imp',
           '_warnings']
for name in builtin:
    assert name in sys.builtin_module_names, name
    __import__(name)

for name in ['_socket', 'select', 'unicodedata', '_sqlite3', 'pyexpat', '_elementtree',
             '_multiprocessing']:
    module = __import__(name)
    assert module.__file__ == sys.path[1] + '/' + name + '.so', module.__file__

for name in ['_ssl', '_hashlib', '_ctypes', 'bz2', 'readline']:
    try:
        __import__(name)
    except ImportError:
        pass
    else:
        raise AssertionError(name + ' is not part of the bundled runtime')

import hashlib
assert hashlib.sha1('abc').hexdigest() == 'a9993e364706816aba3e25717850c26c9cd0d89d'
assert hashlib.md5('abc').hexdigest() == '900150983cd24fb0d6963f7d28e17f72'

import sqlite3
db = sqlite3.connect(':memory:')
db.execute('create table t (x integer)')
db.execute('insert into t values (42)')
assert db.execute('select x from t').fetchone() == (42,)

import zlib
data = 'bf2' * 1000
assert zlib.decompress(zlib.compress(data)) == data

assert u'\u017c\u00f3\u0142w'.encode('utf-8') == '\xc5\xbc\xc3\xb3\xc5\x82w'
assert u'b\u00fccher.example'.encode('idna') == 'xn--bcher-kva.example'

import socket
s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.bind(('127.0.0.1', 0))
port = s.getsockname()[1]
assert port != 16567
s.settimeout(2.0)
s.sendto('ping', ('127.0.0.1', port))
assert s.recvfrom(16)[0] == 'ping'
s.close()

# PRISM's accept loop: an idle non-blocking accept must report errno.EWOULDBLOCK or EAGAIN.
import errno
listener = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
listener.bind(('127.0.0.1', 0))
listener.listen(1)
listener.setblocking(0)
try:
    listener.accept()
except socket.error, e:
    assert e.args[0] in (errno.EWOULDBLOCK, errno.EAGAIN), e
else:
    raise AssertionError('accept on an idle non-blocking socket must fail')
listener.close()

import subprocess
assert subprocess.Popen(['/bin/echo', 'ok'], stdout=subprocess.PIPE).communicate()[0] == 'ok\n'

import collections, datetime, heapq, json, os, random, re, struct, time, urllib2, zipfile
import xml.etree.cElementTree as ET
assert ET.fromstring('<a><b/></a>')[0].tag == 'b'
assert json.loads(json.dumps({'a': [1, 2]})) == {u'a': [1, 2]}
assert re.match(r'(\d+)', '1658').group(1) == '1658'
)PY";

bool runChecks(int cycle)
{
    Py_Initialize();
    const int failed = PyRun_SimpleString(const_cast<char*>(kChecks));
    Py_Finalize();
    if (failed)
        std::fprintf(stderr, "dice_py_runtime_check: checks failed in cycle %d\n", cycle);
    return failed == 0;
}
}

int main()
{
    // PythonHost::initialize skips `import site` the same way.
    Py_NoSiteFlag = 1;
    for (int cycle = 1; cycle <= 2; ++cycle)
        if (!runChecks(cycle))
            return 1;
    std::printf("dice_py_runtime_check: ok\n");
    return 0;
}
