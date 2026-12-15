#include <iostream>

#include "criterion.hpp"
#include "library.hpp"
#include "menu.hpp"
#include "records.hpp"

int main() {
    LoanFactory factory;
    factory.add<HomeLoan>("На дом");
    factory.add<ReadingRoomLoan>("Читальный зал");

    CriterionRegistry criteria;
    criteria.add<YearCriterion>("Год издания");
    criteria.add<AuthorCriterion>("Автор");

    LibraryRepository repository;
    LibraryCommands commands(repository, factory);
    LibraryQueries queries(repository);

    Menu menu(commands, queries, factory, criteria, std::cin, std::cout);
    menu.run();
    return 0;
}
