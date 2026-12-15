#include <algorithm>
#include <iterator>
#include <stdexcept>

#include "records.hpp"

Loan::Loan(const LoanParams &params)
    : id_(params.id), book_id_(params.book_id), reader_id_(params.reader_id), days_(params.days) {
}

int Loan::id() const {
    return id_;
}

int Loan::book_id() const {
    return book_id_;
}

int Loan::reader_id() const {
    return reader_id_;
}

int Loan::days() const {
    return days_;
}

void Loan::check_days(int days) const {
    if (days <= 0 || days > max_days()) {
        throw std::invalid_argument("Допустимый срок выдачи в днях от 1 до " + std::to_string(max_days()));
    }
}

void Loan::set_days(int days) {
    check_days(days);
    days_ = days;
}

HomeLoan::HomeLoan(const LoanParams &params) : Loan(params) {
    check_days(params.days);
}

std::string HomeLoan::kind() const {
    return "выдача на дом";
}

int HomeLoan::max_days() const {
    return 14;
}

bool HomeLoan::can_take_out() const {
    return true;
}

ReadingRoomLoan::ReadingRoomLoan(const LoanParams &params) : Loan(params) {
    check_days(params.days);
}

std::string ReadingRoomLoan::kind() const {
    return "выдача в читальный зал";
}

int ReadingRoomLoan::max_days() const {
    return 1;
}

bool ReadingRoomLoan::can_take_out() const {
    return false;
}

std::unique_ptr<Loan> LoanFactory::create(const std::string &kind, const LoanParams &params) const {
    auto it = creators_.find(kind);
    if (it == creators_.end()) {
        throw std::invalid_argument("Неизвестный вид выдачи");
    }
    return it->second(params);
}

std::vector<std::string> LoanFactory::kinds() const {
    std::vector<std::string> result;
    std::ranges::transform(creators_, std::back_inserter(result), [](const auto &item) {
        return item.first;
    });
    return result;
}

std::ostream &operator<<(std::ostream &out, const Book &book) {
    out << book.id << " " << book.title << " (" << book.author << ", " << book.year << ")";
    return out;
}

std::ostream &operator<<(std::ostream &out, const Reader &reader) {
    out << reader.id << " " << reader.name;
    return out;
}

std::ostream &operator<<(std::ostream &out, const LoanRecord &record) {
    out << record.loan.id() << " " << record.loan.kind() << ", книга: " << record.book
        << ", читатель: " << record.reader << ", дней: " << record.loan.days();
    return out;
}
