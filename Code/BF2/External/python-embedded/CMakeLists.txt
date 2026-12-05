# dice_py: the bundled CPython 2.7.18 interpreter, its separately built extension modules and the
# standard-library zip. Included by the root project on every platform.
#
# [CHOSEN, not recovered] Retail ships CPython 2.3.4 as dice_py; Project Reality's scripts need 2.7.
# The build follows upstream's Windows split: the core and the modules listed in PC/config.c (Linux:
# unix/config.c) are built into dice_py, modules with an external dependency or a large table are
# separate. README.md records the layout and every local change.
#
# Targets:
#   dice_py             dice_py.dll / libdice_py.so
#   dice_py_modules     the extension modules in lib-dynload
#   dice_py_stdlib      pylib-2.7.18.zip
#   dice_py_runtime     all three
#
# dice_py_stage(<target>) copies the runtime next to an executable and, on Linux, sets its rpath.
#
# Also configurable on its own (Code/Build/python/build_python.cmd does this for the batch
# harnesses); DICE_PY_OUT then selects the output directory.

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    cmake_minimum_required(VERSION 3.21)
    project(dice_py LANGUAGES C CXX)
endif()

set(DICE_PY_SRC "${CMAKE_CURRENT_SOURCE_DIR}/py-src-2.7.18")
get_filename_component(DICE_PY_BF2_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
set(DICE_PY_SQLITE "${DICE_PY_BF2_ROOT}/External/sqlite-3.46.1")
set(DICE_PY_BUILDCONFIG_H "${DICE_PY_BF2_ROOT}/Core/BuildConfig.h")
if(NOT DEFINED DICE_PY_OUT)
    set(DICE_PY_OUT "${CMAKE_BINARY_DIR}/dice_py")
endif()
set(DICE_PY_STDLIB_ZIP "${DICE_PY_OUT}/pylib-2.7.18.zip")

if(WIN32)
    set(DICE_PY_CONFIG_DIR "${DICE_PY_SRC}/PC")
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(DICE_PY_ARCH_DIR "bin/win64")   # must match DICE_PY_RUNTIME_SUBDIR in dice_getpath.c
        set(DICE_PY_DLL_ID "2.7")
    else()
        set(DICE_PY_ARCH_DIR "bin/win32")
        set(DICE_PY_DLL_ID "2.7-32")
    endif()
else()
    if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8 OR NOT CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
        message(FATAL_ERROR "dice_py: unix/pyconfig.h is configure's output for Linux x86-64 only.")
    endif()
    set(DICE_PY_CONFIG_DIR "${CMAKE_CURRENT_SOURCE_DIR}/unix")
    set(DICE_PY_ARCH_DIR "bin/amd-64")
endif()

# Every consumer of Python.h needs these three: Include/, the platform pyconfig.h, and this
# directory for nothing else today but kept so local headers have one home.
set(DICE_PY_INCLUDE_DIRS "${DICE_PY_SRC}/Include" "${DICE_PY_CONFIG_DIR}")

# -------------------------------------------------------------------------------------------------
# Core sources: PCbuild/pythoncore.vcxproj's list, with the platform units below.
# -------------------------------------------------------------------------------------------------
set(dice_py_core_units
    Modules/_bisectmodule.c Modules/_codecsmodule.c Modules/_collectionsmodule.c Modules/_csv.c
    Modules/_functoolsmodule.c Modules/_heapqmodule.c Modules/_hotshot.c Modules/_json.c
    Modules/_localemodule.c Modules/_lsprof.c Modules/_math.c Modules/_randommodule.c Modules/_sre.c
    Modules/_struct.c Modules/_weakref.c Modules/arraymodule.c Modules/audioop.c Modules/binascii.c
    Modules/cmathmodule.c Modules/cPickle.c Modules/cStringIO.c Modules/datetimemodule.c
    Modules/errnomodule.c Modules/future_builtins.c Modules/gcmodule.c Modules/itertoolsmodule.c
    Modules/main.c Modules/mathmodule.c Modules/md5.c Modules/md5module.c Modules/mmapmodule.c
    Modules/operator.c Modules/parsermodule.c Modules/posixmodule.c Modules/rotatingtree.c
    Modules/sha256module.c Modules/sha512module.c Modules/shamodule.c Modules/signalmodule.c
    Modules/stropmodule.c Modules/symtablemodule.c Modules/threadmodule.c Modules/timemodule.c
    Modules/xxsubtype.c Modules/zipimport.c Modules/zlibmodule.c Modules/getbuildinfo.c
    Modules/cjkcodecs/_codecs_cn.c Modules/cjkcodecs/_codecs_hk.c Modules/cjkcodecs/_codecs_iso2022.c
    Modules/cjkcodecs/_codecs_jp.c Modules/cjkcodecs/_codecs_kr.c Modules/cjkcodecs/_codecs_tw.c
    Modules/cjkcodecs/multibytecodec.c
    Modules/_io/_iomodule.c Modules/_io/bufferedio.c Modules/_io/bytesio.c Modules/_io/fileio.c
    Modules/_io/iobase.c Modules/_io/stringio.c Modules/_io/textio.c
    Objects/abstract.c Objects/boolobject.c Objects/bufferobject.c Objects/bytes_methods.c
    Objects/bytearrayobject.c Objects/capsule.c Objects/cellobject.c Objects/classobject.c
    Objects/cobject.c Objects/codeobject.c Objects/complexobject.c Objects/descrobject.c
    Objects/dictobject.c Objects/enumobject.c Objects/exceptions.c Objects/fileobject.c
    Objects/floatobject.c Objects/frameobject.c Objects/funcobject.c Objects/genobject.c
    Objects/intobject.c Objects/iterobject.c Objects/listobject.c Objects/longobject.c
    Objects/memoryobject.c Objects/methodobject.c Objects/moduleobject.c Objects/object.c
    Objects/obmalloc.c Objects/rangeobject.c Objects/setobject.c Objects/sliceobject.c
    Objects/stringobject.c Objects/structseq.c Objects/tupleobject.c Objects/typeobject.c
    Objects/unicodectype.c Objects/unicodeobject.c Objects/weakrefobject.c
    Parser/acceler.c Parser/bitset.c Parser/firstsets.c Parser/grammar.c Parser/grammar1.c
    Parser/listnode.c Parser/metagrammar.c Parser/myreadline.c Parser/node.c Parser/parser.c
    Parser/parsetok.c Parser/tokenizer.c
    Python/_warnings.c Python/asdl.c Python/ast.c Python/bltinmodule.c Python/ceval.c
    Python/codecs.c Python/compile.c Python/dtoa.c Python/errors.c Python/formatter_string.c
    Python/formatter_unicode.c Python/frozen.c Python/future.c Python/getargs.c
    Python/getcompiler.c Python/getcopyright.c Python/getopt.c Python/getplatform.c
    Python/getversion.c Python/graminit.c Python/import.c Python/importdl.c Python/marshal.c
    Python/modsupport.c Python/mysnprintf.c Python/mystrtoul.c Python/peephole.c Python/pyarena.c
    Python/pyctype.c Python/pyfpe.c Python/pymath.c Python/pystate.c Python/pystrcmp.c
    Python/pystrtod.c Python/Python-ast.c Python/pythonrun.c Python/random.c Python/structmember.c
    Python/symtable.c Python/sysmodule.c Python/thread.c Python/traceback.c
)
if(WIN32)
    # PC/getpathp.c is replaced by dice_getpath.c.
    list(APPEND dice_py_core_units
        Modules/imageop.c PC/_subprocess.c PC/_winreg.c PC/config.c PC/dl_nt.c PC/import_nt.c
        PC/msvcrtmodule.c Python/dynload_win.c)
else()
    # Modules/getpath.c is replaced by dice_getpath.c; config.c is unix/config.c.
    list(APPEND dice_py_core_units Modules/pwdmodule.c Modules/fcntlmodule.c Python/dynload_shlib.c)
endif()

set(dice_py_core_sources "${CMAKE_CURRENT_SOURCE_DIR}/dice_getpath.c")
foreach(unit IN LISTS dice_py_core_units)
    list(APPEND dice_py_core_sources "${DICE_PY_SRC}/${unit}")
endforeach()
if(NOT WIN32)
    list(APPEND dice_py_core_sources "${DICE_PY_CONFIG_DIR}/config.c")
endif()

# zlib 1.2.11 bundled with CPython, as upstream's Windows build uses it. Kept in its own object
# library so its symbols can be hidden on Linux: `bf2` links the engine's zlib 1.2.3, and an exported
# copy here would let the dynamic linker bind one image's calls to the other's implementation.
set(dice_py_zlib_sources "")
foreach(unit IN ITEMS adler32 compress crc32 deflate gzclose gzlib gzread gzwrite infback inffast
                      inflate inftrees trees uncompr zutil)
    list(APPEND dice_py_zlib_sources "${DICE_PY_SRC}/Modules/zlib/${unit}.c")
endforeach()

foreach(source IN LISTS dice_py_core_sources dice_py_zlib_sources)
    if(NOT EXISTS "${source}")
        message(FATAL_ERROR "dice_py: source is missing: ${source}")
    endif()
endforeach()

# -------------------------------------------------------------------------------------------------
# Shared compile settings for everything built from the CPython tree.
# -------------------------------------------------------------------------------------------------
function(dice_py_configure target)
    target_include_directories("${target}" PRIVATE ${DICE_PY_INCLUDE_DIRS})
    # Code/BF2 compile lines state an image (AGENTS.md); dice_py is shared by every image and
    # contains no image-dependent code, so it takes the dedicated value as the old builds did.
    target_compile_definitions("${target}" PRIVATE NDEBUG DEDICATED=1)
    if(MSVC)
        target_compile_definitions("${target}" PRIVATE WIN32 _CRT_SECURE_NO_WARNINGS
                                                       _CRT_NONSTDC_NO_DEPRECATE)
        target_compile_options("${target}" PRIVATE "/FI${DICE_PY_BUILDCONFIG_H}" /O2 /W1)
        # One CRT per image, shared with the engine (see bf2_use_static_msvc_runtime).
        set_property(TARGET "${target}" PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")
    else()
        target_compile_options("${target}" PRIVATE "-include${DICE_PY_BUILDCONFIG_H}"
            -fno-strict-aliasing -fwrapv -O2 -g -w)
        set_target_properties("${target}" PROPERTIES POSITION_INDEPENDENT_CODE ON)
    endif()
    set_target_properties("${target}" PROPERTIES FOLDER "BF2/dice_py")
endfunction()

add_library(dice_py_zlib OBJECT ${dice_py_zlib_sources})
dice_py_configure(dice_py_zlib)
target_compile_definitions(dice_py_zlib PRIVATE Py_BUILD_CORE)
set_target_properties(dice_py_zlib PROPERTIES C_VISIBILITY_PRESET hidden)

add_library(dice_py SHARED ${dice_py_core_sources} $<TARGET_OBJECTS:dice_py_zlib>)
dice_py_configure(dice_py)
target_include_directories(dice_py PRIVATE "${DICE_PY_SRC}/Python" "${DICE_PY_SRC}/Modules/zlib")
target_compile_definitions(dice_py PRIVATE Py_BUILD_CORE)
set_target_properties(dice_py PROPERTIES
    OUTPUT_NAME "dice_py"
    RUNTIME_OUTPUT_DIRECTORY "${DICE_PY_OUT}"
    LIBRARY_OUTPUT_DIRECTORY "${DICE_PY_OUT}"
    ARCHIVE_OUTPUT_DIRECTORY "${DICE_PY_OUT}"
    PDB_OUTPUT_DIRECTORY "${DICE_PY_OUT}"
)
foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
    string(TOUPPER "${config}" config_upper)
    foreach(kind IN ITEMS RUNTIME LIBRARY ARCHIVE PDB)
        set_target_properties(dice_py PROPERTIES "${kind}_OUTPUT_DIRECTORY_${config_upper}" "${DICE_PY_OUT}")
    endforeach()
endforeach()
if(WIN32)
    target_compile_definitions(dice_py PRIVATE _USRDLL Py_ENABLE_SHARED "MS_DLL_ID=\"${DICE_PY_DLL_ID}\"")
    target_link_libraries(dice_py PRIVATE ws2_32 advapi32 user32 shell32)
else()
    # 2.7.18's configure reports linux2 on every kernel; Makefile.pre.in passes it to this unit only.
    set_source_files_properties("${DICE_PY_SRC}/Python/getplatform.c" PROPERTIES
        COMPILE_DEFINITIONS "PLATFORM=\"linux2\"")
    set(THREADS_PREFER_PTHREAD_FLAG ON)
    find_package(Threads REQUIRED)
    target_link_libraries(dice_py PRIVATE Threads::Threads ${CMAKE_DL_LIBS} m)
    include(CheckFunctionExists)
    check_function_exists(openpty DICE_PY_OPENPTY_IN_LIBC)
    if(NOT DICE_PY_OPENPTY_IN_LIBC)
        target_link_libraries(dice_py PRIVATE util)
    endif()
    target_link_options(dice_py PRIVATE -Wl,--no-undefined)
    set_target_properties(dice_py PROPERTIES C_VISIBILITY_PRESET default)
endif()

# -------------------------------------------------------------------------------------------------
# Extension modules, built as upstream's PCbuild/*.vcxproj (Windows) and setup.py (Linux) build them.
# -------------------------------------------------------------------------------------------------
set(DICE_PY_MODULE_OUT "${DICE_PY_OUT}/lib-dynload")
set(dice_py_module_targets "")

function(dice_py_add_module name)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "SOURCES;DEFINES;INCLUDES;LIBS;OBJECTS")
    set(target "dice_py_mod_${name}")
    set(sources "")
    foreach(unit IN LISTS arg_SOURCES)
        list(APPEND sources "${DICE_PY_SRC}/${unit}")
    endforeach()
    add_library("${target}" MODULE ${sources} ${arg_OBJECTS})
    dice_py_configure("${target}")
    target_compile_definitions("${target}" PRIVATE ${arg_DEFINES})
    target_include_directories("${target}" PRIVATE ${arg_INCLUDES})
    target_link_libraries("${target}" PRIVATE dice_py ${arg_LIBS})
    set_target_properties("${target}" PROPERTIES
        OUTPUT_NAME "${name}"
        PREFIX ""
        LIBRARY_OUTPUT_DIRECTORY "${DICE_PY_MODULE_OUT}"
        PDB_OUTPUT_DIRECTORY "${DICE_PY_MODULE_OUT}"
    )
    foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
        string(TOUPPER "${config}" config_upper)
        set_target_properties("${target}" PROPERTIES
            "LIBRARY_OUTPUT_DIRECTORY_${config_upper}" "${DICE_PY_MODULE_OUT}"
            "PDB_OUTPUT_DIRECTORY_${config_upper}" "${DICE_PY_MODULE_OUT}")
    endforeach()
    if(WIN32)
        set_target_properties("${target}" PROPERTIES SUFFIX ".pyd")
        # PC/pyconfig.h names the import library python27.lib; dice_py.lib is linked instead.
        target_link_options("${target}" PRIVATE /NODEFAULTLIB:python27.lib)
    else()
        set_target_properties("${target}" PROPERTIES SUFFIX ".so"
            BUILD_RPATH "\$ORIGIN/.." INSTALL_RPATH "\$ORIGIN/.." BUILD_WITH_INSTALL_RPATH TRUE)
        target_link_options("${target}" PRIVATE -Wl,--no-undefined)
    endif()
    set(dice_py_module_targets ${dice_py_module_targets} "${target}" PARENT_SCOPE)
endfunction()

if(WIN32)
    set(dice_py_winsock ws2_32)
else()
    set(dice_py_sqlite_libs Threads::Threads m)
endif()

dice_py_add_module(_socket SOURCES Modules/socketmodule.c LIBS ${dice_py_winsock})
dice_py_add_module(select SOURCES Modules/selectmodule.c LIBS ${dice_py_winsock})
dice_py_add_module(unicodedata SOURCES Modules/unicodedata.c)

# SQLite is linked into _sqlite3 instead of shipping as a separate library; its symbols stay
# private to the module.
add_library(dice_py_sqlite OBJECT "${DICE_PY_SQLITE}/sqlite3.c")
dice_py_configure(dice_py_sqlite)
target_compile_definitions(dice_py_sqlite PRIVATE SQLITE_OMIT_LOAD_EXTENSION=1)
set_target_properties(dice_py_sqlite PROPERTIES C_VISIBILITY_PRESET hidden)
dice_py_add_module(_sqlite3
    SOURCES Modules/_sqlite/cache.c Modules/_sqlite/connection.c Modules/_sqlite/cursor.c
            Modules/_sqlite/microprotocols.c Modules/_sqlite/module.c
            Modules/_sqlite/prepare_protocol.c Modules/_sqlite/row.c Modules/_sqlite/statement.c
            Modules/_sqlite/util.c
    OBJECTS $<TARGET_OBJECTS:dice_py_sqlite>
    DEFINES "MODULE_NAME=\"sqlite3\"" SQLITE_OMIT_LOAD_EXTENSION=1
    INCLUDES "${DICE_PY_SQLITE}" "${DICE_PY_SRC}/Modules/_sqlite"
    LIBS ${dice_py_sqlite_libs})

set(dice_py_expat_units Modules/expat/xmlparse.c Modules/expat/xmlrole.c Modules/expat/xmltok.c)
if(WIN32)
    dice_py_add_module(pyexpat
        SOURCES Modules/pyexpat.c ${dice_py_expat_units}
        DEFINES PYEXPAT_EXPORTS XML_STATIC
        INCLUDES "${DICE_PY_SRC}/Modules/expat")
    dice_py_add_module(_elementtree
        SOURCES Modules/_elementtree.c ${dice_py_expat_units}
        DEFINES USE_PYEXPAT_CAPI XML_STATIC
        INCLUDES "${DICE_PY_SRC}/Modules/expat")
    dice_py_add_module(_multiprocessing
        SOURCES Modules/_multiprocessing/multiprocessing.c Modules/_multiprocessing/pipe_connection.c
                Modules/_multiprocessing/semaphore.c Modules/_multiprocessing/socket_connection.c
                Modules/_multiprocessing/win32_functions.c
        INCLUDES "${DICE_PY_SRC}/Modules/_multiprocessing"
        LIBS ws2_32)
else()
    dice_py_add_module(pyexpat
        SOURCES Modules/pyexpat.c ${dice_py_expat_units}
        DEFINES HAVE_EXPAT_CONFIG_H=1 XML_POOR_ENTROPY=1
        INCLUDES "${DICE_PY_SRC}/Modules/expat")
    dice_py_add_module(_elementtree
        SOURCES Modules/_elementtree.c
        DEFINES HAVE_EXPAT_CONFIG_H=1 XML_POOR_ENTROPY=1 USE_PYEXPAT_CAPI
        INCLUDES "${DICE_PY_SRC}/Modules/expat")
    dice_py_add_module(_multiprocessing
        SOURCES Modules/_multiprocessing/multiprocessing.c Modules/_multiprocessing/socket_connection.c
                Modules/_multiprocessing/semaphore.c
        INCLUDES "${DICE_PY_SRC}/Modules/_multiprocessing")
endif()

add_custom_target(dice_py_modules DEPENDS ${dice_py_module_targets})

# -------------------------------------------------------------------------------------------------
# pylib-2.7.18.zip: Lib/ as .py source, without tests, GUI and packaging tools, or modules whose
# C side is not built.
# -------------------------------------------------------------------------------------------------
file(GLOB_RECURSE dice_py_stdlib_files RELATIVE "${DICE_PY_SRC}/Lib" CONFIGURE_DEPENDS
     "${DICE_PY_SRC}/Lib/*.py")
list(FILTER dice_py_stdlib_files EXCLUDE REGEX
     "^(test|idlelib|lib-tk|lib2to3|ensurepip|ctypes|bsddb|msilib|curses|plat-[^/]+|site-packages)/")
list(FILTER dice_py_stdlib_files EXCLUDE REGEX "/tests?/")
list(SORT dice_py_stdlib_files)
set(dice_py_stdlib_list "${DICE_PY_OUT}/pylib-2.7.18.files")
string(REPLACE ";" "\n" dice_py_stdlib_lines "${dice_py_stdlib_files}")
file(CONFIGURE OUTPUT "${dice_py_stdlib_list}" CONTENT "${dice_py_stdlib_lines}\n")
set(dice_py_stdlib_deps "")
foreach(file IN LISTS dice_py_stdlib_files)
    list(APPEND dice_py_stdlib_deps "${DICE_PY_SRC}/Lib/${file}")
endforeach()
add_custom_command(
    OUTPUT "${DICE_PY_STDLIB_ZIP}"
    COMMAND "${CMAKE_COMMAND}" -DLIST=${dice_py_stdlib_list} -DOUTPUT=${DICE_PY_STDLIB_ZIP}
            -P "${CMAKE_CURRENT_SOURCE_DIR}/make_stdlib_zip.cmake"
    WORKING_DIRECTORY "${DICE_PY_SRC}/Lib"
    DEPENDS ${dice_py_stdlib_deps} "${dice_py_stdlib_list}" "${CMAKE_CURRENT_SOURCE_DIR}/make_stdlib_zip.cmake"
    COMMENT "dice_py: writing pylib-2.7.18.zip"
    VERBATIM
)
add_custom_target(dice_py_stdlib DEPENDS "${DICE_PY_STDLIB_ZIP}")
set_target_properties(dice_py_stdlib dice_py_modules PROPERTIES FOLDER "BF2/dice_py")

add_custom_target(dice_py_runtime DEPENDS dice_py dice_py_modules dice_py_stdlib)
set_target_properties(dice_py_runtime PROPERTIES FOLDER "BF2/dice_py")

# -------------------------------------------------------------------------------------------------
# dice_py_stage(<target>): runtime next to an executable.
#   Windows: <dir>/dice_py.dll, <dir>/bin/<arch>/pylib-2.7.18.zip, <dir>/bin/<arch>/lib-dynload/
#   Linux:   <dir>/bin/amd-64/{libdice_py.so, pylib-2.7.18.zip, lib-dynload/}
# -------------------------------------------------------------------------------------------------
if(NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(DICE_PY_ARCH_DIR "${DICE_PY_ARCH_DIR}" PARENT_SCOPE)
    set(DICE_PY_INCLUDE_DIRS "${DICE_PY_INCLUDE_DIRS}" PARENT_SCOPE)
endif()
set(dice_py_module_files "")
foreach(target IN LISTS dice_py_module_targets)
    list(APPEND dice_py_module_files "$<TARGET_FILE:${target}>")
endforeach()
set_property(GLOBAL PROPERTY DICE_PY_MODULE_FILES "${dice_py_module_files}")
set_property(GLOBAL PROPERTY DICE_PY_STDLIB_ZIP "${DICE_PY_STDLIB_ZIP}")
set_property(GLOBAL PROPERTY DICE_PY_ARCH_DIR "${DICE_PY_ARCH_DIR}")

function(dice_py_stage target)
    get_property(module_files GLOBAL PROPERTY DICE_PY_MODULE_FILES)
    get_property(stdlib_zip GLOBAL PROPERTY DICE_PY_STDLIB_ZIP)
    get_property(arch_dir GLOBAL PROPERTY DICE_PY_ARCH_DIR)
    set(runtime_dir "$<TARGET_FILE_DIR:${target}>/${arch_dir}")
    if(WIN32)
        set(library_dir "$<TARGET_FILE_DIR:${target}>")
    else()
        set(library_dir "${runtime_dir}")
        set_target_properties("${target}" PROPERTIES
            BUILD_RPATH "\$ORIGIN/${arch_dir}"
            INSTALL_RPATH "\$ORIGIN/${arch_dir}"
            BUILD_WITH_INSTALL_RPATH TRUE)
    endif()
    target_link_libraries("${target}" PRIVATE dice_py)
    # A separate target that runs on every build: the executable does not relink when only the
    # DLL's internals, a module or the zip change, so a POST_BUILD step would leave stale copies.
    add_custom_target("${target}_dice_py_runtime"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${runtime_dir}/lib-dynload"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:dice_py>" "${library_dir}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${stdlib_zip}" "${runtime_dir}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${module_files} "${runtime_dir}/lib-dynload"
        COMMENT "Staging the dice_py runtime beside ${target}"
        VERBATIM
    )
    set_target_properties("${target}_dice_py_runtime" PROPERTIES FOLDER "BF2/dice_py")
    add_dependencies("${target}_dice_py_runtime" dice_py_runtime)
    add_dependencies("${target}" "${target}_dice_py_runtime")
endfunction()

list(LENGTH dice_py_core_sources dice_py_core_count)
list(LENGTH dice_py_module_targets dice_py_module_count)
list(LENGTH dice_py_stdlib_files dice_py_stdlib_count)
message(STATUS "dice_py: CPython 2.7.18, ${dice_py_core_count} core units, "
               "${dice_py_module_count} extension modules, ${dice_py_stdlib_count} stdlib files")
