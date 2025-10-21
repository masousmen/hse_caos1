#include "execvpe.hpp"

#include <syscalls.hpp>

#include <c-strings.hpp>

#include <cerrno>          // ENOENT ENOTDIR EACCES
#include <linux/limits.h>  // PATH_MAX

int ExecVPE(const char* file, const char** argv, const char** envp) {
    const char* const default_path = "/usr/local/bin:/bin:/usr/bin";
    if (StrStr(file, "/") != nullptr) {
        ExecVE(file, argv, envp);
        return -1;
    }
    const char* path = nullptr;
    for (size_t i = 0; envp[i] != nullptr; ++i) {
        if (StrNCmp(envp[i], "PATH=", 5) == 0) {
            path = envp[i];
            path += 5;
            break;
        }
    }
    if (path == nullptr) {
        for (size_t i = 0; Environ[i] != nullptr; ++i) {
            if (StrNCmp(Environ[i], "PATH=", 5) == 0) {
                path = Environ[i];
                path += 5;
                break;
            }
        }
    }
    if (path == nullptr) {
        path = default_path;
    }
    char current[PATH_MAX + 1];
    while (*path != '\0') {
        size_t last = 0;
        if (*path == ':') {
            ++path;
        }
        while (*path != ':' && *path != '\0') {
            current[last++] = *path;
            ++path;
        }
        current[last] = '/';
        current[last + 1] = '\0';
        ExecVE(StrCat(current, file), argv, envp);
        if (Errno != ENOENT && Errno != ENOTDIR && Errno != EACCES) {
            return -1;
        }
    }
    return -1;
}
