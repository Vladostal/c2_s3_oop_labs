#pragma once
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "criterion.hpp"
#include "library.hpp"
#include "records.hpp"

class Menu {
public:
    Menu(LibraryCommands &commands, const LibraryQueries &queries, const LoanFactory &factory,
         const CriterionRegistry &criteria, std::istream &in, std::ostream &out);

    void run();

private:
    void print_help() const;

    std::string read_string(const std::string &prompt);

    int read_int(const std::string &prompt);

    std::unique_ptr<Criterion> read_criterion();

    int read_action();

    Book read_book(int id = 0);

    void books_menu();

    void readers_menu();

    void create_loan();

    void find_loan();

    void update_loan();

    void remove_loan();

    void select_loans();

    void count_loans();

    void show_top();

    void remove_loans_by_criterion();

    void list_all() const;

    std::string choose(const std::vector<std::string> &options);

    LibraryCommands &commands_;
    const LibraryQueries &queries_;
    const LoanFactory &factory_;
    const CriterionRegistry &criteria_;
    std::istream &in_;
    std::ostream &out_;
};
