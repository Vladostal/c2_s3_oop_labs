#pragma once
#include <cstddef>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "criterion.hpp"
#include "records.hpp"

class LibraryRepository {
public:
    std::map<int, Book> &books();

    const std::map<int, Book> &books() const;

    std::map<int, Reader> &readers();

    const std::map<int, Reader> &readers() const;

    std::map<int, std::unique_ptr<Loan>> &loans();

    const std::map<int, std::unique_ptr<Loan>> &loans() const;

    LoanRecord make_record(const Loan &loan) const;

    int next_id();

private:
    std::map<int, Book> books_;
    std::map<int, Reader> readers_;
    std::map<int, std::unique_ptr<Loan>> loans_;
    int next_id_ = 1;
};

class LibraryCommands {
public:
    LibraryCommands(LibraryRepository &repository, const LoanFactory &factory);

    int add_book(Book book);

    bool update_book(Book book);

    bool remove_book(int book_id);

    int add_reader(Reader reader);

    bool update_reader(Reader reader);

    bool remove_reader(int reader_id);

    int create_loan(const std::string &kind, int book_id, int reader_id, int days);

    bool update_loan_days(int loan_id, int days);

    bool remove_loan(int loan_id);

    std::size_t remove_loans(const Criterion &criterion);

private:
    LibraryRepository &repository_;
    const LoanFactory &factory_;
};

class LibraryQueries {
public:
    explicit LibraryQueries(const LibraryRepository &repository);

    std::vector<Book> books() const;

    std::vector<Reader> readers() const;

    std::vector<LoanRecord> loans() const;

    std::optional<Book> find_book(int book_id) const;

    std::optional<Reader> find_reader(int reader_id) const;

    std::optional<LoanRecord> find_loan(int loan_id) const;

    std::vector<LoanRecord> select(const Criterion &criterion) const;

    std::size_t count(const Criterion &criterion) const;

    double average_days() const;

    std::vector<LoanRecord> top_by_days(std::size_t n) const;

private:
    const LibraryRepository &repository_;
};
