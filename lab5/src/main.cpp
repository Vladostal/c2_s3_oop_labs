#include <iostream>

#include "all_selector.hpp"
#include "line_selector.hpp"
#include "station_tree.hpp"

int main() {
    StationTree tree;
    tree.insert(Station("Tverskaya", "Green", 700));
    tree.insert(Station("Arbatskaya", "Blue", 400));
    tree.insert(Station("Lubyanka", "Red", 900));
    tree.insert(Station("Sokolniki", "Red", 300));
    tree.insert(Station("Chistye", "Red", 600));
    tree.insert(Station("Paveletskaya", "Green", 800));
    tree.insert(Station("Kievskaya", "Blue", 1100));

    std::cout << "In-order traversal:" << std::endl;
    std::cout << tree.select(AllSelector());

    LineSelector red("Red");
    Selection selection = tree.select(red);
    std::cout << "Selection line = Red:" << std::endl;
    std::cout << selection;

    tree.remove(Station("", "", 900));
    std::cout << "After removing flow 900: " << selection.size() << " refs, " << selection.expired_count()
              << " expired" << std::endl;
    std::cout << selection;

    std::cout << "size = " << tree.size() << ", height = " << tree.height() << std::endl;
    return 0;
}
