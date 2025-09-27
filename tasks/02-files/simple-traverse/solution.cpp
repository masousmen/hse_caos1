#include <cstdio>
#include <dirent.h>
#include <iostream>
#include <string>

void dfs_on_directory(const std::string& base_path,
                      const std::string& add_path) {
    std::string path = base_path;
    if (add_path != "") {
        path += "/" + add_path;
    }
    DIR* dir = opendir(path.c_str());
    struct dirent* current;
    while ((current = readdir(dir))) {
        std::string file_name = current->d_name;
        std::string new_add_path;
        if (file_name == "." || file_name == "..") {
            continue;
        }
        if (add_path != "") {
            new_add_path = add_path + "/" + file_name;
        } else {
            new_add_path = file_name;
        }
        std::string new_path = path + "/" + file_name;
        if (file_name[0] == '.' && current->d_type == DT_REG) {
            continue;
        }
        if (current->d_type == DT_REG) {
            std::cout << "f " + new_add_path << "\n";
        } else if (current->d_type == DT_LNK) {
            std::cout << "l " + new_add_path << "\n";
        } else if (current->d_type == DT_DIR) {
            std::cout << "d " + new_add_path + "/" << "\n";
            dfs_on_directory(base_path, new_add_path);
        }
    }
    closedir(dir);
}

int main(int argc, const char* argv[]) {
    if (argc < 2) {
        return 0;
    }
    auto path = argv[1];
    dfs_on_directory(path, "");
    return 0;
}
