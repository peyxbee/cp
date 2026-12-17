#include <stdio.h>
#include <dlfcn.h>
#include "dloader.h"

typedef int (*run_fn)(int *);

int dloader_run(const char *lib_name,
                const char *entry_name,
                int *result)
{
    run_fn run;
    int status;
    const char *error;

    void *lib = dlopen(lib_name, RTLD_LAZY);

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

    return status;
}