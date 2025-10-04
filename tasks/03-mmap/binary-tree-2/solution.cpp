#include <cstdint>
#include <fcntl.h>
#include <iostream>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

struct Node {
    int32_t key;
    int32_t left_idx;
    int32_t right_idx;
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        return -1;
    }
    auto path = argv[1];
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        return -1;
    }
    struct stat info;
    if (fstat(fd, &info) < 0) {
        return -1;
    }
    size_t file_size = info.st_size;
    void* raw_data = mmap(NULL, file_size, PROT_READ, MAP_PRIVATE, fd, 0);
    Node* nodes = static_cast<Node*>(raw_data);
    std::vector<int32_t> node_path;
    int32_t idx = 0;
    Node cur_node;
    bool is_root = true;
    while (!node_path.empty() || !(idx == 0 && !is_root)) {
        while (!(idx == 0 && !is_root)) {
            cur_node = nodes[idx];
            node_path.push_back(idx);
            idx = cur_node.right_idx;
            is_root = false;
        }
        is_root = false;
        idx = node_path.back();
        cur_node = nodes[idx];
        node_path.pop_back();
        std::cout << cur_node.key << " ";
        idx = cur_node.left_idx;
    }
    close(fd);
    std::cout << "\n";
}
