#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <unistd.h>
#include <vector>

struct Node {
    int32_t key;
    int32_t left_idx;
    int32_t right_idx;
};

bool read_node(int fd, Node& result, int32_t idx) {
    char buf[sizeof(Node)];
    char* to_write = buf;
    size_t used = 0;
    while (used < sizeof(Node)) {
        ssize_t r =
            pread(fd, to_write, sizeof(Node) - used, idx * sizeof(Node) + used);
        if (r < 0) {
            return false;
        }
        used += r;
        to_write += r;
    }
    memcpy(&result, buf, sizeof(Node));
    return true;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        return -1;
    }
    auto path = argv[1];
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        return -1;
    }
    std::vector<std::pair<int32_t, Node>> node_path;
    int32_t idx = 0;
    Node cur_node;
    bool is_root = true;
    while (!node_path.empty() || !(idx == 0 && !is_root)) {
        while (!(idx == 0 && !is_root)) {
            read_node(fd, cur_node, idx);
            node_path.push_back({idx, cur_node});
            idx = cur_node.right_idx;
            is_root = false;
        }
        is_root = false;
        idx = node_path.back().first;
        cur_node = node_path.back().second;
        node_path.pop_back();
        std::cout << cur_node.key << " ";
        idx = cur_node.left_idx;
    }
    close(fd);
    std::cout << "\n";
}