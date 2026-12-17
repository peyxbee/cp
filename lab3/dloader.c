#include <stdio.h>
#include "dloader.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

typedef int (*run_fn)(int *);

int dloader_run(const char *lib_name,
                const char *entry_name,
                int *result)
{
    run_fn run;
    int status;

#ifdef _WIN32

    HMODULE lib = LoadLibraryA(lib_name);

    if (lib == NULL)
    {
        printf("Cannot load %s (error %lu).\n",
               lib_name,
               (unsigned long)GetLastError());

        return -1;
    }

    run = (run_fn)(void *)GetProcAddress(lib, entry_name);

    if (run == NULL)
    {
        printf("Cannot find function %s.\n", entry_name);
        FreeLibrary(lib);
        return -1;
    }

    status = run(result);
    FreeLibrary(lib);

#else

    void *lib = dlopen(lib_name, RTLD_LAZY);
    const char *error;

    if (lib == NULL)
    {
        printf("Cannot load %s: %s\n", lib_name, dlerror());
        return -1;
    }

    dlerror();
    run = (run_fn)dlsym(lib, entry_name);
    error = dlerror();

    if (error != NULL || run == NULL)
    {
        printf("Cannot find function %s.\n", entry_name);
        dlclose(lib);
        return -1;
    }

    status = run(result);
    dlclose(lib);

#endif

    return status;
}