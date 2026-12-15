#pragma once
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct Book {
    int id = 0;
    std::string title;
    std::string author;
    int year = 0;
};

std::ostream &operator<<(std::ostream &out, const Book &book);

struct Reader {
    int id = 0;
    std::string name;
};

std::ostream &operator<<(std::ostream &out, const Reader &reader);

struct LoanParams {
    int id = 0;
    int book_id = 0;
    int reader_id = 0;
    int days = 0;
};

class Loan {
public:
    explicit Loan(const LoanParams &params);

    virtual ~Loan() = default;

    int id() const;

    int book_id() const;

    int reader_id() const;

    int days() const;

    void set_days(int days);

    virtual std::string kind() const = 0;

    virtual int max_days() const = 0;

    virtual bool can_take_out() const = 0;

protected:
    void check_days(int days) const;

    Loan(const Loan &other) = default;

    Loan &operator=(const Loan &other) = default;

private:
    int id_;
    int book_id_;
    int reader_id_;
    int days_;
};

class HomeLoan : public Loan {
public:
    explicit HomeLoan(const LoanParams &params);

    std::string kind() const override;

    int max_days() const override;

    bool can_take_out() const override;
};

class ReadingRoomLoan : public Loan {
public:
    explicit ReadingRoomLoan(const LoanParams &params);

    std::string kind() const override;

    int max_days() const override;

    bool can_take_out() const override;
};

class LoanFactory {
public:
    using Creator = std::function<std::unique_ptr<Loan>(const LoanParams &)>;

    template <class T>
    void add(const std::string &kind) {
        creators_[kind] = [](const LoanParams &params) { return std::make_unique<T>(params); };
    }

    std::unique_ptr<Loan> create(const std::string &kind, const LoanParams &params) const;

    std::vector<std::string> kinds() const;

private:
    std::map<std::string, Creator> creators_;
};

struct LoanRecord {
    const Loan &loan;
    const Book &book;
    const Reader &reader;
};

std::ostream &operator<<(std::ostream &out, const LoanRecord &record);
