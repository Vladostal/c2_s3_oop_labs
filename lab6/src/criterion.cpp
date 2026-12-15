#include <algorithm>
#include <charconv>
#include <iterator>
#include <stdexcept>
#include <utility>

#include "criterion.hpp"

YearCriterion::YearCriterion(const std::string &value) : year_(0) {
    const char *end = value.data() + value.size();
    auto result = std::from_chars(value.data(), end, year_);
    if (result.ec != std::errc() || result.ptr != end || year_ <= 0) {
        throw std::invalid_argument("Некорректный год издания");
    }
}

bool YearCriterion::matches(const LoanRecord &record) const {
    return record.book.year == year_;
}

AuthorCriterion::AuthorCriterion(std::string author) : author_(std::move(author)) {
}

bool AuthorCriterion::matches(const LoanRecord &record) const {
    return record.book.author == author_;
}

std::unique_ptr<Criterion> CriterionRegistry::create(const std::string &name, const std::string &value) const {
    auto it = creators_.find(name);
    if (it == creators_.end()) {
        throw std::invalid_argument("Неизвестный критерий поиска");
    }
    return it->second(value);
}

std::vector<std::string> CriterionRegistry::names() const {
    std::vector<std::string> result;
    std::ranges::transform(creators_, std::back_inserter(result), [](const auto &item) {
        return item.first;
    });
    return result;
}
