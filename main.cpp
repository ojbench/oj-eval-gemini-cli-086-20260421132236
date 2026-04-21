#include <iostream>
#include <vector>
#include <algorithm>

struct Node {
    int left;
    int right;
    int depth;
};

std::vector<Node> tree;

void calculate_depth(int u, int d) {
    if (u == -1) return;
    tree[u].depth = d;
    if (tree[u].left != -1) calculate_depth(tree[u].left, d + 1);
    if (tree[u].right != -1) calculate_depth(tree[u].right, d + 1);
}

void swap_nodes(int u, int k) {
    if (u == -1) return;
    if (tree[u].depth % k == 0) {
        std::swap(tree[u].left, tree[u].right);
    }
    if (tree[u].left != -1) swap_nodes(tree[u].left, k);
    if (tree[u].right != -1) swap_nodes(tree[u].right, k);
}

void inorder(int u) {
    if (u == -1) return;
    inorder(tree[u].left);
    std::cout << u << " ";
    inorder(tree[u].right);
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    int n;
    if (!(std::cin >> n)) return 0;
    tree.assign(n + 1, {-1, -1, 0});
    for (int i = 1; i <= n; ++i) {
        std::cin >> tree[i].left >> tree[i].right;
    }

    calculate_depth(1, 1);

    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        int k;
        if (!(std::cin >> k)) break;
        swap_nodes(1, k);
        inorder(1);
        std::cout << "\n";
    }

    return 0;
}
