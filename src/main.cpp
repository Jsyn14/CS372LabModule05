#include <iostream>
#include <vector>
#include <string>
#include "SmartList.hpp"
#include "Tree.hpp"

int main() {
    // --- SmartList sanity ---
    SmartList<int> L{1,2,3};
    L.push_front(0);
    L.push_back(4);
    std::vector<int> got;
    for (auto x : L) got.push_back(x);
    std::cout << "SmartList size=" << L.size() << " contents:";
    for (auto x : got) std::cout << ' ' << x;
    std::cout << "\n";

    // --- Tree insert + parent links ---
    Tree<int> T;
    for (int x : {14,17,11,9,53,13}) T.insert(x); // std::less => usual BST ordering

    // Check parent pointers by walking from a leaf to root
    if (auto n = T.findNode(13)) {
        std::cout << "13";
        while (auto p = n->parent.lock()) { std::cout << " <- " << p->value; n = p; }
        std::cout << "\n";
    }

    // --- Level-order traversal ---
    std::cout << "BFS:";
    level_order(T, [](int const& v){ std::cout << ' ' << v; });
    std::cout << "\n";

    // --- Prune: drop leaves ---
    auto T1 = prune(T);
    std::cout << "BFS after prune:";
    level_order(T1, [](int const& v){ std::cout << ' ' << v; });
    std::cout << "\n";

    return 0;
}
