#include <algorithm>
#include <utility>

#include "station_tree.hpp"

struct StationTree::Node {
    explicit Node(std::shared_ptr<Station> station) : data(std::move(station)) {
    }

    std::shared_ptr<Station> data;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

StationTree::StationTree() : root_(nullptr), size_(0) {
}

StationTree::StationTree(StationTree &&other) noexcept : root_(std::move(other.root_)), size_(other.size_) {
    other.size_ = 0;
}

StationTree &StationTree::operator=(StationTree &&other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = other.size_;
        other.size_ = 0;
    }
    return *this;
}

StationTree::~StationTree() = default;

bool StationTree::insert(Station station) {
    if (insert(root_, station)) {
        ++size_;
        return true;
    }
    return false;
}

bool StationTree::insert(std::unique_ptr<Node> &node, Station &station) {
    if (node == nullptr) {
        node = std::make_unique<Node>(std::make_shared<Station>(std::move(station)));
        return true;
    }
    if (station < *node->data) {
        return insert(node->left, station);
    }
    if (*node->data < station) {
        return insert(node->right, station);
    }
    return false;
}

bool StationTree::remove(const Station &key) {
    if (remove(root_, key)) {
        --size_;
        return true;
    }
    return false;
}

bool StationTree::remove(std::unique_ptr<Node> &node, const Station &key) {
    if (node == nullptr) {
        return false;
    }
    if (key < *node->data) {
        return remove(node->left, key);
    }
    if (*node->data < key) {
        return remove(node->right, key);
    }
    if (node->left == nullptr) {
        node = std::move(node->right);
        return true;
    }
    if (node->right == nullptr) {
        node = std::move(node->left);
        return true;
    }
    std::unique_ptr<Node> *successor = &node->right;
    while ((*successor)->left != nullptr) {
        successor = &(*successor)->left;
    }
    node->data = std::move((*successor)->data);
    *successor = std::move((*successor)->right);
    return true;
}

std::weak_ptr<Station> StationTree::find(const Station &key) const {
    const Node *node = root_.get();
    while (node != nullptr) {
        if (key < *node->data) {
            node = node->left.get();
        } else if (*node->data < key) {
            node = node->right.get();
        } else {
            return node->data;
        }
    }
    return std::weak_ptr<Station>();
}

Selection StationTree::select(const Selector &selector) const {
    Selection result;
    select(root_.get(), selector, result);
    return result;
}

void StationTree::select(const Node *node, const Selector &selector, Selection &result) {
    if (node == nullptr) {
        return;
    }
    select(node->left.get(), selector, result);
    if (selector.matches(*node->data)) {
        result.push_back(node->data);
    }
    select(node->right.get(), selector, result);
}

Selection StationTree::select_reverse(const Selector &selector) const {
    Selection result;
    select_reverse(root_.get(), selector, result);
    return result;
}

void StationTree::select_reverse(const Node *node, const Selector &selector, Selection &result) {
    if (node == nullptr) {
        return;
    }
    select_reverse(node->right.get(), selector, result);
    if (selector.matches(*node->data)) {
        result.push_back(node->data);
    }
    select_reverse(node->left.get(), selector, result);
}

std::size_t StationTree::size() const {
    return size_;
}

std::size_t StationTree::height() const {
    return height(root_.get());
}

std::size_t StationTree::height(const Node *node) {
    if (node == nullptr) {
        return 0;
    }
    return 1 + std::max(height(node->left.get()), height(node->right.get()));
}

bool StationTree::empty() const {
    return size_ == 0;
}
