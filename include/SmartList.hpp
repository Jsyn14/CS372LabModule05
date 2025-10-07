#pragma once
#include <memory>
#include <utility>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <iterator>

// Singly-linked list using unique_ptr for next.
// No raw delete anywhere; nodes free recursively when unique_ptrs destruct.

template <typename T>
class SmartList {
private:
    struct Node {
        T value;
        std::unique_ptr<Node> next;
        explicit Node(T v) : value(std::move(v)), next(nullptr) {}
    };

    std::unique_ptr<Node> head_;
    Node* tail_;                // non-owning observer pointer for O(1) push_back
    std::size_t size_ = 0;

public:
    SmartList() : head_(nullptr), tail_(nullptr), size_(0) {}

    SmartList(std::initializer_list<T> init) : SmartList() {
        for (auto const& x : init) push_back(x);
    }

    // Rule of five
    ~SmartList() = default;
    SmartList(SmartList const& other) : SmartList() {
        for (auto const& x : other) push_back(x);
    }
    SmartList& operator=(SmartList const& other) {
        if (this == &other) return *this;
        SmartList tmp;
        for (auto const& x : other) tmp.push_back(x);
        swap(tmp);
        return *this;
    }
    SmartList(SmartList&& other) noexcept
        : head_(std::move(other.head_)), tail_(other.tail_), size_(other.size_) {
        other.tail_ = nullptr;
        other.size_ = 0;
    }
    SmartList& operator=(SmartList&& other) noexcept {
        if (this == &other) return *this;
        head_ = std::move(other.head_);
        tail_ = other.tail_;
        size_ = other.size_;
        other.tail_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    void swap(SmartList& other) noexcept {
        using std::swap;
        swap(head_, other.head_);
        swap(tail_, other.tail_);
        swap(size_, other.size_);
    }

    bool empty() const noexcept { return size_ == 0; }
    std::size_t size() const noexcept { return size_; }

    void push_front(T v) {
        auto n = std::make_unique<Node>(std::move(v));
        if (!head_) {
            tail_ = n.get();
        } else {
            n->next = std::move(head_);
        }
        head_ = std::move(n);
        ++size_;
    }

    void push_back(T v) {
        auto n = std::make_unique<Node>(std::move(v));
        Node* n_raw = n.get();
        if (!head_) {
            head_ = std::move(n);
            tail_ = n_raw;
        } else {
            tail_->next = std::move(n);
            tail_ = n_raw;
        }
        ++size_;
    }

    void pop_front() {
        if (!head_) throw std::out_of_range("pop_front on empty SmartList");
        head_ = std::move(head_->next);
        --size_;
        if (!head_) tail_ = nullptr;
    }

    T& front() {
        if (!head_) throw std::out_of_range("front on empty SmartList");
        return head_->value;
    }
    T const& front() const {
        if (!head_) throw std::out_of_range("front on empty SmartList");
        return head_->value;
    }

    // Forward iterator (const and non-const via proxy)
    template <bool IsConst>
    class basic_iterator {
        using NodePtr = typename std::conditional<IsConst, Node const*, Node*>::type;
        NodePtr cur_;
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = typename std::conditional<IsConst, T const*, T*>::type;
        using reference = typename std::conditional<IsConst, T const&, T&>::type;
        using iterator_category = std::forward_iterator_tag;

        basic_iterator() : cur_(nullptr) {}
        explicit basic_iterator(NodePtr p) : cur_(p) {}

        reference operator*() const { return cur_->value; }
        pointer operator->() const { return &cur_->value; }

        basic_iterator& operator++() { cur_ = cur_->next.get(); return *this; }
        basic_iterator operator++(int) { auto tmp = *this; ++(*this); return tmp; }

        friend bool operator==(basic_iterator a, basic_iterator b){ return a.cur_==b.cur_; }
        friend bool operator!=(basic_iterator a, basic_iterator b){ return !(a==b); }
    };

    using iterator = basic_iterator<false>;
    using const_iterator = basic_iterator<true>;

    iterator begin() { return iterator(head_.get()); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(head_.get()); }
    const_iterator end() const { return const_iterator(nullptr); }
    const_iterator cbegin() const { return const_iterator(head_.get()); }
    const_iterator cend() const { return const_iterator(nullptr); }
};
