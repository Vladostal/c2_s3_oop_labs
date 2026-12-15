#include <algorithm>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <utility>

#include "library.hpp"

std::map<int, Book> &LibraryRepository::books() {
    return books_;
}

const std::map<int, Book> &LibraryRepository::books() const {
    return books_;
}

std::map<int, Reader> &LibraryRepository::readers() {
    return readers_;
}

const std::map<int, Reader> &LibraryRepository::readers() const {
    return readers_;
}

std::map<int, std::unique_ptr<Loan>> &LibraryRepository::loans() {
    return loans_;
}

const std::map<int, std::unique_ptr<Loan>> &LibraryRepository::loans() const {
    return loans_;
}

LoanRecord LibraryRepository::make_record(const Loan &loan) const {
    auto book = books_.find(loan.book_id());
    auto reader = readers_.find(loan.reader_id());
    if (book == books_.end() || reader == readers_.end()) {
        throw std::out_of_range("Не найдена книга или читатель для выдачи");
    }
    return LoanRecord{loan, book->second, reader->second};
}

int LibraryRepository::next_id() {
    return next_id_++;
}

LibraryCommands::LibraryCommands(LibraryRepository &repository, const LoanFactory &factory)
    : repository_(repository), factory_(factory) {
}

static void check_book(const Book &book) {
    if (book.title.empty() || book.author.empty() || book.year <= 0) {
        throw std::invalid_argument("Проверьте название, автора и год издания книги");
    }
}

static void check_reader(const Reader &reader) {
    if (reader.name.empty()) {
        throw std::invalid_argument("Имя читателя не может быть пустым");
    }
}

int LibraryCommands::add_book(Book book) {
    check_book(book);
    int id = repository_.next_id();
    book.id = id;
    repository_.books().emplace(id, std::move(book));
    return id;
}

bool LibraryCommands::update_book(Book book) {
    auto it = repository_.books().find(book.id);
    if (it == repository_.books().end()) {
        return false;
    }
    check_book(book);
    it->second = std::move(book);
    return true;
}

bool LibraryCommands::remove_book(int book_id) {
    if (std::ranges::any_of(repository_.loans(), [book_id](const auto &item) {
        return item.second->book_id() == book_id;
    })) {
        throw std::logic_error("Нельзя удалить книгу, пока она выдана");
    }
    return repository_.books().erase(book_id) != 0;
}

int LibraryCommands::add_reader(Reader reader) {
    check_reader(reader);
    int id = repository_.next_id();
    reader.id = id;
    repository_.readers().emplace(id, std::move(reader));
    return id;
}

bool LibraryCommands::update_reader(Reader reader) {
    auto it = repository_.readers().find(reader.id);
    if (it == repository_.readers().end()) {
        return false;
    }
    check_reader(reader);
    it->second = std::move(reader);
    return true;
}

bool LibraryCommands::remove_reader(int reader_id) {
    if (std::ranges::any_of(repository_.loans(), [reader_id](const auto &item) {
        return item.second->reader_id() == reader_id;
    })) {
        throw std::logic_error("Нельзя удалить читателя, пока у него есть выданные книги");
    }
    return repository_.readers().erase(reader_id) != 0;
}

int LibraryCommands::create_loan(const std::string &kind, int book_id, int reader_id, int days) {
    if (!repository_.books().contains(book_id)) {
        throw std::invalid_argument("Книга не найдена");
    }
    if (!repository_.readers().contains(reader_id)) {
        throw std::invalid_argument("Читатель не найден");
    }
    int id = repository_.next_id();
    auto loan = factory_.create(kind, LoanParams{id, book_id, reader_id, days});
    repository_.loans().emplace(id, std::move(loan));
    return id;
}

bool LibraryCommands::update_loan_days(int loan_id, int days) {
    auto it = repository_.loans().find(loan_id);
    if (it == repository_.loans().end()) {
        return false;
    }
    it->second->set_days(days);
    return true;
}

bool LibraryCommands::remove_loan(int loan_id) {
    return repository_.loans().erase(loan_id) != 0;
}

std::size_t LibraryCommands::remove_loans(const Criterion &criterion) {
    return std::erase_if(repository_.loans(), [this, &criterion](const auto &item) {
        return criterion.matches(repository_.make_record(*item.second));
    });
}

LibraryQueries::LibraryQueries(const LibraryRepository &repository) : repository_(repository) {
}

std::vector<Book> LibraryQueries::books() const {
    std::vector<Book> result;
    result.reserve(repository_.books().size());
    std::ranges::transform(repository_.books(), std::back_inserter(result), [](const auto &item) {
        return item.second;
    });
    return result;
}

std::vector<Reader> LibraryQueries::readers() const {
    std::vector<Reader> result;
    result.reserve(repository_.readers().size());
    std::ranges::transform(repository_.readers(), std::back_inserter(result), [](const auto &item) {
        return item.second;
    });
    return result;
}

std::vector<LoanRecord> LibraryQueries::loans() const {
    std::vector<LoanRecord> result;
    result.reserve(repository_.loans().size());
    std::ranges::transform(repository_.loans(), std::back_inserter(result), [this](const auto &item) {
        return repository_.make_record(*item.second);
    });
    return result;
}

std::optional<Book> LibraryQueries::find_book(int book_id) const {
    auto it = repository_.books().find(book_id);
    if (it == repository_.books().end()) {
        return std::nullopt;
    }
    return it->second;
}

std::optional<Reader> LibraryQueries::find_reader(int reader_id) const {
    auto it = repository_.readers().find(reader_id);
    if (it == repository_.readers().end()) {
        return std::nullopt;
    }
    return it->second;
}

std::optional<LoanRecord> LibraryQueries::find_loan(int loan_id) const {
    auto it = repository_.loans().find(loan_id);
    if (it == repository_.loans().end()) {
        return std::nullopt;
    }
    return repository_.make_record(*it->second);
}

std::vector<LoanRecord> LibraryQueries::select(const Criterion &criterion) const {
    std::vector<LoanRecord> result;
    std::ranges::copy_if(loans(), std::back_inserter(result), [&criterion](const LoanRecord &record) {
        return criterion.matches(record);
    });
    return result;
}

std::size_t LibraryQueries::count(const Criterion &criterion) const {
    return std::ranges::count_if(repository_.loans(), [this, &criterion](const auto &item) {
        return criterion.matches(repository_.make_record(*item.second));
    });
}

double LibraryQueries::average_days() const {
    const auto &data = repository_.loans();
    if (data.empty()) {
        return 0.0;
    }
    double sum = std::accumulate(data.begin(), data.end(), 0.0, [](double total, const auto &item) {
        return total + item.second->days();
    });
    return sum / data.size();
}

std::vector<LoanRecord> LibraryQueries::top_by_days(std::size_t n) const {
    n = std::min(n, repository_.loans().size());
    if (n == 0) {
        return {};
    }
    std::vector<const Loan *> data;
    data.reserve(repository_.loans().size());
    std::ranges::transform(repository_.loans(), std::back_inserter(data), [](const auto &item) {
        return item.second.get();
    });
    std::partial_sort(data.begin(), data.begin() + n, data.end(), [](const Loan *a, const Loan *b) {
        if (a->days() == b->days()) {
            return a->id() < b->id();
        }
        return a->days() > b->days();
    });

    std::vector<LoanRecord> result;
    result.reserve(n);
    std::transform(data.begin(), data.begin() + n, std::back_inserter(result), [this](const Loan *loan) {
        return repository_.make_record(*loan);
    });
    return result;
}
