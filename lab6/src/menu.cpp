#include <algorithm>
#include <charconv>
#include <iterator>
#include <stdexcept>

#include "menu.hpp"

template <class T>
static void print_records(std::ostream &out, const std::vector<T> &records) {
    if (records.empty()) {
        out << "Нет записей\n";
        return;
    }
    std::ranges::copy(records, std::ostream_iterator<T>(out, "\n"));
}

Menu::Menu(LibraryCommands &commands, const LibraryQueries &queries, const LoanFactory &factory,
           const CriterionRegistry &criteria, std::istream &in, std::ostream &out)
    : commands_(commands), queries_(queries), factory_(factory), criteria_(criteria), in_(in), out_(out) {
}

void Menu::run() {
    while (in_) {
        print_help();
        try {
            int command = read_int("Команда: ");
            switch (command) {
                case 1:
                    books_menu();
                    break;
                case 2:
                    readers_menu();
                    break;
                case 3:
                    create_loan();
                    break;
                case 4:
                    find_loan();
                    break;
                case 5:
                    update_loan();
                    break;
                case 6:
                    remove_loan();
                    break;
                case 7:
                    select_loans();
                    break;
                case 8:
                    count_loans();
                    break;
                case 9:
                    out_ << "Средний срок в днях: " << queries_.average_days() << "\n";
                    break;
                case 10:
                    show_top();
                    break;
                case 11:
                    remove_loans_by_criterion();
                    break;
                case 12:
                    list_all();
                    break;
                case 0:
                    return;
                default:
                    out_ << "Нет такой команды\n";
            }
        } catch (const std::exception &error) {
            if (!in_) {
                return;
            }
            out_ << error.what() << "\n";
        }
    }
}

void Menu::print_help() const {
    out_ << "\n--- Лабораторная 6, вариант 4 ---\n"
         << "1. Книги\n"
         << "2. Читатели\n"
         << "3. Выдать книгу\n"
         << "4. Найти выдачу по id\n"
         << "5. Изменить срок выдачи\n"
         << "6. Удалить выдачу\n"
         << "7. Найти выдачи по условию\n"
         << "8. Посчитать выдачи по условию\n"
         << "9. Средний срок выдачи\n"
         << "10. Топ-N выдач по сроку\n"
         << "11. Удалить выдачи по условию\n"
         << "12. Вывести все записи\n"
         << "0. Выход\n";
}

std::string Menu::read_string(const std::string &prompt) {
    out_ << prompt;
    std::string value;
    if (!std::getline(in_, value)) {
        throw std::runtime_error("Ошибка ввода");
    }
    std::size_t first = value.find_first_not_of(" \t\r");
    if (first == std::string::npos) {
        throw std::invalid_argument("Строка не может быть пустой");
    }
    std::size_t last = value.find_last_not_of(" \t\r");
    return value.substr(first, last - first + 1);
}

int Menu::read_int(const std::string &prompt) {
    std::string value = read_string(prompt);
    int number = 0;
    const char *end = value.data() + value.size();
    auto result = std::from_chars(value.data(), end, number);
    if (result.ec != std::errc() || result.ptr != end) {
        throw std::invalid_argument("Нужно ввести целое число");
    }
    return number;
}

std::unique_ptr<Criterion> Menu::read_criterion() {
    out_ << "Выберите критерий поиска:\n";
    std::string name = choose(criteria_.names());
    return criteria_.create(name, read_string(name + ": "));
}

int Menu::read_action() {
    out_ << "1. Добавить\n"
         << "2. Найти по id\n"
         << "3. Изменить\n"
         << "4. Удалить\n"
         << "0. Назад\n";
    int action = read_int("Действие: ");
    if (action < 0 || action > 4) {
        throw std::invalid_argument("Нет такого действия");
    }
    return action;
}

Book Menu::read_book(int id) {
    Book book;
    book.id = id;
    book.title = read_string("Название: ");
    book.author = read_string("Автор: ");
    book.year = read_int("Год издания: ");
    return book;
}

void Menu::books_menu() {
    int action = read_action();
    if (action == 0) {
        return;
    }
    if (action == 1) {
        int id = commands_.add_book(read_book());
        out_ << "Книга добавлена, id = " << id << "\n";
        return;
    }

    int id = read_int("id книги: ");
    auto book = queries_.find_book(id);
    if (!book) {
        out_ << "Книга не найдена\n";
        return;
    }
    out_ << *book << "\n";
    if (action == 3) {
        commands_.update_book(read_book(id));
        out_ << "Книга изменена\n";
    } else if (action == 4) {
        commands_.remove_book(id);
        out_ << "Книга удалена\n";
    }
}

void Menu::readers_menu() {
    int action = read_action();
    if (action == 0) {
        return;
    }
    if (action == 1) {
        int id = commands_.add_reader(Reader{0, read_string("Имя читателя: ")});
        out_ << "Читатель добавлен, id = " << id << "\n";
        return;
    }

    int id = read_int("id читателя: ");
    auto reader = queries_.find_reader(id);
    if (!reader) {
        out_ << "Читатель не найден\n";
        return;
    }
    out_ << *reader << "\n";
    if (action == 3) {
        commands_.update_reader(Reader{id, read_string("Новое имя читателя: ")});
        out_ << "Читатель изменен\n";
    } else if (action == 4) {
        commands_.remove_reader(id);
        out_ << "Читатель удален\n";
    }
}

void Menu::create_loan() {
    out_ << "Выберите вид выдачи:\n";
    std::string kind = choose(factory_.kinds());
    int book_id = read_int("id книги: ");
    int reader_id = read_int("id читателя: ");
    int days = read_int("Количество дней: ");
    int id = commands_.create_loan(kind, book_id, reader_id, days);
    out_ << "Книга выдана, id выдачи = " << id << "\n";
}

void Menu::find_loan() {
    int id = read_int("id выдачи: ");
    auto record = queries_.find_loan(id);
    if (!record) {
        out_ << "Выдача не найдена\n";
        return;
    }
    out_ << *record << "\n";
    out_ << "Максимальный срок в днях: " << record->loan.max_days() << "\n";
    out_ << "Можно выносить: " << (record->loan.can_take_out() ? "да" : "нет") << "\n";
}

void Menu::update_loan() {
    int id = read_int("id выдачи: ");
    int days = read_int("Новый срок в днях: ");
    if (commands_.update_loan_days(id, days)) {
        out_ << "Срок выдачи изменен\n";
    } else {
        out_ << "Выдача не найдена\n";
    }
}

void Menu::remove_loan() {
    int id = read_int("id выдачи: ");
    if (commands_.remove_loan(id)) {
        out_ << "Выдача удалена\n";
    } else {
        out_ << "Выдача не найдена\n";
    }
}

void Menu::select_loans() {
    auto criterion = read_criterion();
    print_records(out_, queries_.select(*criterion));
}

void Menu::count_loans() {
    auto criterion = read_criterion();
    out_ << "Количество выдач: " << queries_.count(*criterion) << "\n";
}

void Menu::show_top() {
    int n = read_int("Введите N: ");
    if (n < 0) {
        throw std::invalid_argument("Число не может быть отрицательным");
    }
    print_records(out_, queries_.top_by_days(n));
}

void Menu::remove_loans_by_criterion() {
    auto criterion = read_criterion();
    std::size_t count = commands_.remove_loans(*criterion);
    out_ << "Удалено выдач: " << count << "\n";
}

void Menu::list_all() const {
    out_ << "Книги:\n";
    print_records(out_, queries_.books());
    out_ << "Читатели:\n";
    print_records(out_, queries_.readers());
    out_ << "Выдачи:\n";
    print_records(out_, queries_.loans());
}

std::string Menu::choose(const std::vector<std::string> &options) {
    for (std::size_t i = 0; i < options.size(); ++i) {
        out_ << i + 1 << ". " << options[i] << "\n";
    }
    int number = read_int("Введите номер: ");
    if (number <= 0 || static_cast<std::size_t>(number) > options.size()) {
        throw std::invalid_argument("Нет такого пункта");
    }
    return options[number - 1];
}
