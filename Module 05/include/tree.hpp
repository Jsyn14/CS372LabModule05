#pragma once
// Tree.hpp — Binary Search Tree using smart pointers with parent back-links.
// Children: std::shared_ptr<Node>; Parent: std::weak_ptr<Node> (avoids cycles).
// Inserts are mutable (classic BST). Standalone level_order and prune provided.

#include <memory>
#include <functional>
#include <initializer_list>
#include <queue>
#include <stdexcept>
#include <utility>

template <typename T, typename Compare = std::less<T>>
class Tree {
public:
    struct Node {
        T value;
        std::shared_ptr<Node> left{};
        std::shared_ptr<Node> right{};
        std::weak_ptr<Node> parent{}; // non-owning backlink

        explicit Node(T v) : value(std::move(v)) {}
    };
    using NodePtr = std::shared_ptr<Node>;

private:
    NodePtr root_{};
    Compare comp_{};

public:
    Tree() = default;
    explicit Tree(Compare cmp) : comp_(cmp) {}
    explicit Tree(NodePtr r, Compare cmp = Compare{}) : root_(std::move(r)), comp_(cmp) {}

    Tree(std::initializer_list<T> init, Compare cmp = Compare{}) : comp_(cmp) {
        for (auto const& x : init) insert(x);
    }

    NodePtr root() const noexcept { return root_; }
    bool empty() const noexcept { return !root_; }

    // Insert while maintaining parent pointers
    void insert(T x) {
        if (!root_) {
            root_ = std::make_shared<Node>(std::move(x));
            // root has parent == nullptr (via default weak_ptr)
            return;
        }
        NodePtr cur = root_, prev = nullptr;
        while (cur) {
            prev = cur;
            if (comp_(x, cur->value)) {
                cur = cur->left;
            } else if (comp_(cur->value, x)) {
                cur = cur->right;
            } else {
                return; // no duplicates; ignore
            }
        }
        auto n = std::make_shared<Node>(std::move(x));
        n->parent = prev;
        if (comp_(n->value, prev->value)) {
            prev->left = n;
        } else {
            prev->right = n;
        }
    }

    // Find a node by value (returns shared_ptr you can read from)
    NodePtr findNode(T const& x) const {
        NodePtr cur = root_;
        while (cur) {
            if (comp_(x, cur->value)) cur = cur->left;
            else if (comp_(cur->value, x)) cur = cur->right;
            else return cur;
        }
        return nullptr;
    }

    // In-order traversal helper (optional)
    template <typename Visit>
    void inorder(Visit&& f) const {
        std::function<void(NodePtr)> dfs = [&](NodePtr n) {
            if (!n) return;
            dfs(n->left);
            f(n->value);
            dfs(n->right);
        };
        dfs(root_);
    }
};

// -------------------- Standalone algorithms --------------------

// Level-order (BFS) traversal that accepts any callable Visit(T const&).
template <typename T, typename Compare, typename Visit>
void level_order(Tree<T,Compare> const& tree, Visit&& visit) {
    using Node = typename Tree<T,Compare>::Node;
    using NodePtr = std::shared_ptr<Node>;

    if (tree.empty()) return;
    std::queue<NodePtr> q;
    q.push(tree.root());
    while (!q.empty()) {
        NodePtr n = q.front(); q.pop();
        visit(n->value);
        if (n->left)  q.push(n->left);
        if (n->right) q.push(n->right);
    }
}

// prune: return a NEW tree equal to the original with all leaves removed.
template <typename T, typename Compare>
Tree<T,Compare> prune(Tree<T,Compare> const& tree) {
    using Node = typename Tree<T,Compare>::Node;
    using NodePtr = std::shared_ptr<Node>;

    if (tree.empty()) return Tree<T,Compare>{};

    // Recursive copy that drops leaves and wires parent links.
    std::function<NodePtr(NodePtr, NodePtr)> copyWithoutLeaves =
        [&](NodePtr src, NodePtr parent) -> NodePtr {
            if (!src) return nullptr;
            bool isLeaf = (!src->left && !src->right);
            if (isLeaf) return nullptr;

            NodePtr dst = std::make_shared<Node>(src->value);
            dst->parent = parent;
            dst->left  = copyWithoutLeaves(src->left,  dst);
            dst->right = copyWithoutLeaves(src->right, dst);
            return dst;
        };

    NodePtr newRoot = copyWithoutLeaves(tree.root(), nullptr);
    return Tree<T,Compare>(std::move(newRoot));
}
