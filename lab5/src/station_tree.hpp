#pragma once
#include <cstddef>
#include <memory>

#include "selection.hpp"
#include "selector.hpp"
#include "station.hpp"

class StationTree {
public:
    StationTree();

    StationTree(const StationTree &other) = delete;

    StationTree &operator=(const StationTree &other) = delete;

    StationTree(StationTree &&other) noexcept;

    StationTree &operator=(StationTree &&other) noexcept;

    ~StationTree();

    bool insert(Station station);

    bool remove(const Station &key);

    std::weak_ptr<Station> find(const Station &key) const;

    Selection select(const Selector &selector) const;

    Selection select_reverse(const Selector &selector) const;

    std::size_t size() const;

    std::size_t height() const;

    bool empty() const;

private:
    struct Node;

    static bool insert(std::unique_ptr<Node> &node, Station &station);

    static bool remove(std::unique_ptr<Node> &node, const Station &key);

    static void select(const Node *node, const Selector &selector, Selection &result);

    static void select_reverse(const Node *node, const Selector &selector, Selection &result);

    static std::size_t height(const Node *node);

    std::unique_ptr<Node> root_;
    std::size_t size_;
};
