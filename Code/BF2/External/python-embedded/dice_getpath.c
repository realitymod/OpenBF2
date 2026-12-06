/* Module search path of the bundled interpreter.

   [CHOSEN, not recovered] Replaces Modules/getpath.c and PC/getpathp.c. The standard library and
   the separately built extension modules ship with the binaries, laid out relative to this
   library's own file:

     Windows   <root>/dice_py.dll           <root>/bin/<arch>/pylib-2.7.18.zip, .../lib-dynload
     Linux     <root>/bin/amd-64/libdice_py.so   (pylib-2.7.18.zip and lib-dynload beside it)

   The path is fixed before Py_Initialize, so the codec registry's first `import encodings` finds
   the bundled zip. PYTHONHOME, PYTHONPATH, the registry and any installed Python are ignored.
   sys.prefix and sys.exec_prefix are the runtime directory; sys.executable is the host program. */

#include "Python.h"
#include "osdefs.h"

#include <string.h>

#ifdef MS_WINDOWS
#include <windows.h>
extern HMODULE PyWin_DLLhModule;    /* PC/dl_nt.c */
#define DICE_PY_SEP '\\'
#ifdef _WIN64
#define DICE_PY_RUNTIME_SUBDIR "\\bin\\win64"
#else
#define DICE_PY_RUNTIME_SUBDIR "\\bin\\win32"
#endif
#else
#include <dlfcn.h>
#include <unistd.h>
#define DICE_PY_SEP '/'
#define DICE_PY_RUNTIME_SUBDIR ""
#endif

#define DICE_PY_STDLIB_ZIP "pylib-2.7.18.zip"
#define DICE_PY_EXTENSION_DIR "lib-dynload"

static char runtime_dir[MAXPATHLEN + 1];
static char program_path[MAXPATHLEN + 1];
static char module_search_path[2 * (MAXPATHLEN + 1) + 1];
static int calculated = 0;

static void
strip_last_component(char *path)
{
    char *sep = strrchr(path, DICE_PY_SEP);
    if (sep != NULL)
        *sep = '\0';
    else
        path[0] = '\0';
}

static void
calculate_paths(void)
{
    char library_path[MAXPATHLEN + 1];
    size_t length;

    library_path[0] = '\0';
    program_path[0] = '\0';
#ifdef MS_WINDOWS
    GetModuleFileNameA(PyWin_DLLhModule, library_path, MAXPATHLEN);
    GetModuleFileNameA(NULL, program_path, MAXPATHLEN);
#else
    {
        Dl_info info;
        ssize_t n;
        if (dladdr((void *)&calculate_paths, &info) && info.dli_fname != NULL)
            strncpy(library_path, info.dli_fname, MAXPATHLEN);
        n = readlink("/proc/self/exe", program_path, MAXPATHLEN);
        program_path[n > 0 ? n : 0] = '\0';
    }
#endif
    library_path[MAXPATHLEN] = '\0';
    program_path[MAXPATHLEN] = '\0';

    strip_last_component(library_path);
    length = strlen(library_path) + strlen(DICE_PY_RUNTIME_SUBDIR);
    if (length > MAXPATHLEN)
        Py_FatalError("dice_py: runtime directory path is too long");
    strcpy(runtime_dir, library_path);
    strcat(runtime_dir, DICE_PY_RUNTIME_SUBDIR);

    PyOS_snprintf(module_search_path, sizeof(module_search_path), "%s%c%s%c%s%c%s",
                  runtime_dir, DICE_PY_SEP, DICE_PY_STDLIB_ZIP, DELIM,
                  runtime_dir, DICE_PY_SEP, DICE_PY_EXTENSION_DIR);
    calculated = 1;
}

char *
Py_GetPath(void)
{
    if (!calculated)
        calculate_paths();
    return module_search_path;
}

char *
Py_GetPrefix(void)
{
    if (!calculated)
        calculate_paths();
    return runtime_dir;
}

char *
Py_GetExecPrefix(void)
{
    return Py_GetPrefix();
}

char *
Py_GetProgramFullPath(void)
{
    if (!calculated)
        calculate_paths();
    return program_path;
}
