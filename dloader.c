#include <stdio.h>
#include <windows.h>
#include "dloader.h"

typedef int (*run_fn)(int *);

int dloader_run(const char *lib_name,
                const char *entry_name,
                int *result)
{
    run_fn run;
    int status;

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

    return status;
}