//Authored by Dr,Lewis.
//Assisted by Jayson Hamiton
//Also assisted by ChatGPT-4.

#pragma once
#include <memory>
#include <functional>
#include <queue>
#include <initializer_list>
#include <stdexcept>
#include <utility>

// Mutable BST Tree<T> with smart pointers and a parent weak_ptr.
// Parent is weak_ptr to avoid reference cycles.

template <typename T, typename Compare = std::less<T>>
class Tree {
public:
    struct Node {
        T value;
        std::shared_ptr<Node> left;
        std::shared_ptr<Node> right;
        std::weak_ptr<Node> parent; // non-owning back-link
        explicit Node(T v) : value(std::move(v)), left(nullptr), right(nullptr), parent() {}
    };

    using NodePtr = std::shared_ptr<Node>;

private:
    NodePtr root_;
    Compare comp_;

public:
    Tree() = default;
    explicit Tree(NodePtr r, Compare c = Compare{}) : root_(std::move(r)), comp_(c) {}

    Tree(std::initializer_list<T> init) : root_(nullptr), comp_(Compare{}) {
        for (auto const& x : init) insert(x);
    }

    NodePtr root() const { return root_; }
    bool empty() const { return !root_; }

    // Insert value respecting BST invariant defined by Compare
    void insert(T x) {
        auto n = std::make_shared<Node>(std::move(x));
        if (!root_) { root_ = n; return; }
        auto cur = root_;
        std::shared_ptr<Node> parent;
        while (cur) {
            parent = cur;
            if (comp_(n->value, cur->value)) {
                cur = cur->left;
            } else if (comp_(cur->value, n->value)) {
                cur = cur->right;
            } else {
                return; // no duplicates
            }
        }
        if (comp_(n->value, parent->value)) {
            parent->left = n;
        } else {
            parent->right = n;
        }
        n->parent = parent;
    }

    // Find and return node pointer (or nullptr)
    NodePtr findNode(T const& x) const {
        auto cur = root_;
        while (cur) {
            if (comp_(x, cur->value)) cur = cur->left;
            else if (comp_(cur->value, x)) cur = cur->right;
            else return cur;
        }
        return nullptr;
    }

    // In-order traversal (callable accepts const T&)
    template <typename Visit>
    void inorder(Visit visit) const {
        inorderImpl(root_, visit);
    }

private:
    template <typename Visit>
    static void inorderImpl(NodePtr const& n, Visit& visit) {
        if (!n) return;
        inorderImpl(n->left, visit);
        visit(n->value);
        inorderImpl(n->right, visit);
    }
};

// ---- Standalone level-order (BFS) traversal ----
// Visits nodes level by level from the root; callable takes const T&

template <typename T, typename Compare, typename Visit>
void level_order(Tree<T,Compare> const& tree, Visit visit) {
    using NodePtr = typename Tree<T,Compare>::NodePtr;
    if (tree.empty()) return;
    std::queue<NodePtr> q;
    q.push(tree.root());
    while (!q.empty()) {
        auto n = q.front(); q.pop();
        visit(n->value);
        if (n->left) q.push(n->left);
        if (n->right) q.push(n->right);
    }
}

// ---- Standalone prune ----
// Returns a new Tree<T,Compare> that contains all non-leaf nodes of the original.
// Leaves are nodes with no children.

template <typename T, typename Compare>
typename Tree<T,Compare>::NodePtr prune_impl(typename Tree<T,Compare>::NodePtr const& n) {
    if (!n) return nullptr;
    auto L = prune_impl<T,Compare>(n->left);
    auto R = prune_impl<T,Compare>(n->right);
    if (!L && !R) {
        // n was a leaf -> drop it
        return nullptr;
    }
    // keep node, rebuild with pruned children
    auto nn = std::make_shared<typename Tree<T,Compare>::Node>(n->value);
    nn->left = L; if (L) L->parent = nn;
    nn->right = R; if (R) R->parent = nn;
    return nn;
}

template <typename T, typename Compare = std::less<T>>
Tree<T,Compare> prune(Tree<T,Compare> const& tree) {
    Tree<T,Compare> out;
    auto newRoot = prune_impl<T,Compare>(tree.root());
    if (newRoot) out = Tree<T,Compare>(newRoot);
    return out;
}
