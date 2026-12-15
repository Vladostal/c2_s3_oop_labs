#include <sstream>
#include <stdexcept>
#include <gtest/gtest.h>

#include "criterion.hpp"
#include "library.hpp"
#include "menu.hpp"
#include "records.hpp"

class LibraryTest : public ::testing::Test {
protected:
    void SetUp() override {
        factory.add<HomeLoan>("home");
        factory.add<ReadingRoomLoan>("reading_room");
        criteria.add<YearCriterion>("year");
        criteria.add<AuthorCriterion>("author");

        tolstoy = commands.add_book(Book{0, "War and Peace", "Tolstoy", 1869});
        pushkin = commands.add_book(Book{0, "Onegin", "Pushkin", 1833});
        ivan = commands.add_reader(Reader{0, "Ivan"});
    }

    LoanFactory factory;
    CriterionRegistry criteria;
    LibraryRepository repository;
    LibraryCommands commands{repository, factory};
    LibraryQueries queries{repository};
    int tolstoy = 0;
    int pushkin = 0;
    int ivan = 0;
};

TEST_F(LibraryTest, FactoryKnowsRegisteredKinds) {
    EXPECT_EQ(factory.kinds().size(), 2u);
}

TEST_F(LibraryTest, FactoryCreatesHomeLoan) {
    auto loan = factory.create("home", LoanParams{1, tolstoy, ivan, 7});
    ASSERT_NE(loan, nullptr);
    EXPECT_TRUE(loan->can_take_out());
}

TEST_F(LibraryTest, FactoryUnknownKindThrows) {
    EXPECT_THROW(factory.create("unknown", LoanParams{1, tolstoy, ivan, 7}), std::invalid_argument);
}

TEST_F(LibraryTest, ReadingRoomLoanStaysInLibrary) {
    ReadingRoomLoan loan(LoanParams{1, tolstoy, ivan, 1});
    EXPECT_FALSE(loan.can_take_out());
}

TEST_F(LibraryTest, LoanKindsHaveDifferentMaxDays) {
    HomeLoan home(LoanParams{1, tolstoy, ivan, 7});
    ReadingRoomLoan room(LoanParams{2, tolstoy, ivan, 1});
    EXPECT_GT(home.max_days(), room.max_days());
}

TEST_F(LibraryTest, CreateAndFindLoan) {
    int id = commands.create_loan("home", tolstoy, ivan, 7);
    auto found = queries.find_loan(id);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->book.author, "Tolstoy");
}

TEST_F(LibraryTest, CreateLoanForMissingBookThrows) {
    EXPECT_ANY_THROW(commands.create_loan("home", 999, ivan, 7));
}

TEST_F(LibraryTest, UpdateLoanDays) {
    int id = commands.create_loan("home", tolstoy, ivan, 7);
    EXPECT_TRUE(commands.update_loan_days(id, 10));
    auto found = queries.find_loan(id);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->loan.days(), 10);
}

TEST_F(LibraryTest, RemoveLoan) {
    int id = commands.create_loan("home", tolstoy, ivan, 7);
    EXPECT_TRUE(commands.remove_loan(id));
    EXPECT_FALSE(queries.find_loan(id).has_value());
}

TEST_F(LibraryTest, SelectByAuthor) {
    commands.create_loan("home", tolstoy, ivan, 7);
    commands.create_loan("reading_room", pushkin, ivan, 1);
    auto criterion = criteria.create("author", "Pushkin");
    ASSERT_NE(criterion, nullptr);
    EXPECT_EQ(queries.select(*criterion).size(), 1u);
}

TEST_F(LibraryTest, CountByYear) {
    commands.create_loan("home", tolstoy, ivan, 7);
    commands.create_loan("home", pushkin, ivan, 3);
    auto criterion = criteria.create("year", "1869");
    ASSERT_NE(criterion, nullptr);
    EXPECT_EQ(queries.count(*criterion), 1u);
}

TEST_F(LibraryTest, RemoveLoansByCriterion) {
    commands.create_loan("home", tolstoy, ivan, 7);
    commands.create_loan("home", pushkin, ivan, 3);
    auto criterion = criteria.create("author", "Tolstoy");
    ASSERT_NE(criterion, nullptr);
    EXPECT_EQ(commands.remove_loans(*criterion), 1u);
    EXPECT_EQ(queries.loans().size(), 1u);
}

TEST_F(LibraryTest, AverageDays) {
    commands.create_loan("home", tolstoy, ivan, 7);
    commands.create_loan("home", pushkin, ivan, 3);
    EXPECT_DOUBLE_EQ(queries.average_days(), 5.0);
}

TEST_F(LibraryTest, TopByDays) {
    commands.create_loan("home", tolstoy, ivan, 7);
    commands.create_loan("home", pushkin, ivan, 3);
    auto top = queries.top_by_days(1);
    ASSERT_EQ(top.size(), 1u);
    EXPECT_EQ(top[0].loan.days(), 7);
}

TEST_F(LibraryTest, BooksAndReaders) {
    auto books = queries.books();
    auto readers = queries.readers();

    ASSERT_EQ(books.size(), 2u);
    EXPECT_EQ(books[0].id, tolstoy);
    EXPECT_EQ(books[0].title, "War and Peace");
    EXPECT_EQ(books[1].id, pushkin);
    ASSERT_EQ(readers.size(), 1u);
    EXPECT_EQ(readers[0].id, ivan);
    EXPECT_EQ(readers[0].name, "Ivan");
}

TEST_F(LibraryTest, InvalidBookAndReader) {
    EXPECT_THROW(commands.add_book(Book{0, "Onegin", "Pushkin", 0}), std::invalid_argument);
    EXPECT_THROW(commands.add_reader(Reader{0, ""}), std::invalid_argument);
    EXPECT_EQ(queries.books().size(), 2u);
    EXPECT_EQ(queries.readers().size(), 1u);
}

TEST_F(LibraryTest, FindBookAndReader) {
    auto book = queries.find_book(pushkin);
    auto reader = queries.find_reader(ivan);

    ASSERT_TRUE(book);
    ASSERT_TRUE(reader);
    EXPECT_EQ(book->title, "Onegin");
    EXPECT_EQ(book->author, "Pushkin");
    EXPECT_EQ(book->year, 1833);
    EXPECT_EQ(reader->name, "Ivan");
}

TEST_F(LibraryTest, UpdateBookAndReaderInLoan) {
    int id = commands.create_loan("home", tolstoy, ivan, 7);

    EXPECT_TRUE(commands.update_book(Book{tolstoy, "Anna Karenina", "Leo Tolstoy", 1877}));
    EXPECT_TRUE(commands.update_reader(Reader{ivan, "Ivan Petrov"}));

    auto found = queries.find_loan(id);
    ASSERT_TRUE(found);
    EXPECT_EQ(found->book.id, tolstoy);
    EXPECT_EQ(found->book.title, "Anna Karenina");
    EXPECT_EQ(found->reader.id, ivan);
    EXPECT_EQ(found->reader.name, "Ivan Petrov");
    EXPECT_EQ(queries.count(YearCriterion("1869")), 0u);
    EXPECT_EQ(queries.count(YearCriterion("1877")), 1u);
    EXPECT_EQ(queries.count(AuthorCriterion("Leo Tolstoy")), 1u);
}

TEST_F(LibraryTest, InvalidUpdateKeepsBookAndReader) {
    EXPECT_THROW(commands.update_book(Book{pushkin, "New title", "Pushkin", -1}), std::invalid_argument);
    EXPECT_THROW(commands.update_reader(Reader{ivan, ""}), std::invalid_argument);

    auto book = queries.find_book(pushkin);
    auto reader = queries.find_reader(ivan);
    ASSERT_TRUE(book);
    ASSERT_TRUE(reader);
    EXPECT_EQ(book->title, "Onegin");
    EXPECT_EQ(reader->name, "Ivan");
}

TEST_F(LibraryTest, MissingBookAndReader) {
    EXPECT_FALSE(queries.find_book(999));
    EXPECT_FALSE(queries.find_reader(999));
    EXPECT_FALSE(commands.update_book(Book{999, "Onegin", "Pushkin", 1833}));
    EXPECT_FALSE(commands.update_reader(Reader{999, "Petr"}));
    EXPECT_FALSE(commands.remove_book(999));
    EXPECT_FALSE(commands.remove_reader(999));
}

TEST_F(LibraryTest, RemoveBookAndReaderAfterLastLoan) {
    int first = commands.create_loan("home", tolstoy, ivan, 7);
    int second = commands.create_loan("reading_room", pushkin, ivan, 1);

    EXPECT_THROW(commands.remove_book(tolstoy), std::logic_error);
    EXPECT_THROW(commands.remove_reader(ivan), std::logic_error);
    EXPECT_EQ(queries.loans().size(), 2u);

    EXPECT_TRUE(commands.remove_loan(first));
    EXPECT_TRUE(commands.remove_book(tolstoy));
    EXPECT_FALSE(queries.find_book(tolstoy));
    EXPECT_THROW(commands.remove_reader(ivan), std::logic_error);

    EXPECT_TRUE(commands.remove_loan(second));
    EXPECT_TRUE(commands.remove_reader(ivan));
    EXPECT_FALSE(queries.find_reader(ivan));
    EXPECT_TRUE(queries.find_book(pushkin));
}

TEST_F(LibraryTest, CreateLoanForMissingReaderThrows) {
    EXPECT_THROW(commands.create_loan("home", tolstoy, 999, 7), std::invalid_argument);
    EXPECT_TRUE(queries.loans().empty());
}

TEST_F(LibraryTest, InvalidLoanDays) {
    EXPECT_THROW(commands.create_loan("home", tolstoy, ivan, 0), std::invalid_argument);
    EXPECT_THROW(commands.create_loan("home", tolstoy, ivan, -1), std::invalid_argument);
    EXPECT_THROW(commands.create_loan("home", tolstoy, ivan, 15), std::invalid_argument);
    EXPECT_THROW(commands.create_loan("reading_room", pushkin, ivan, 2), std::invalid_argument);
    EXPECT_TRUE(queries.loans().empty());
}

TEST_F(LibraryTest, InvalidUpdateKeepsOldDays) {
    int id = commands.create_loan("home", tolstoy, ivan, 14);

    EXPECT_THROW(commands.update_loan_days(id, 15), std::invalid_argument);
    EXPECT_THROW(commands.update_loan_days(id, 0), std::invalid_argument);
    auto found = queries.find_loan(id);
    ASSERT_TRUE(found);
    EXPECT_EQ(found->loan.days(), 14);
}

TEST_F(LibraryTest, MissingLoan) {
    EXPECT_FALSE(queries.find_loan(999));
    EXPECT_FALSE(commands.update_loan_days(999, 7));
    EXPECT_FALSE(commands.remove_loan(999));
}

TEST_F(LibraryTest, EmptyLoans) {
    EXPECT_DOUBLE_EQ(queries.average_days(), 0.0);
    EXPECT_TRUE(queries.top_by_days(3).empty());
    EXPECT_TRUE(queries.select(AuthorCriterion("Tolstoy")).empty());
    EXPECT_EQ(commands.remove_loans(YearCriterion("1869")), 0u);
}

TEST_F(LibraryTest, FractionalAverageDays) {
    commands.create_loan("home", tolstoy, ivan, 4);
    commands.create_loan("reading_room", pushkin, ivan, 1);

    EXPECT_DOUBLE_EQ(queries.average_days(), 2.5);
}

TEST_F(LibraryTest, InvalidCriterion) {
    EXPECT_THROW(criteria.create("unknown", "Tolstoy"), std::invalid_argument);
    EXPECT_THROW(criteria.create("year", "1869abc"), std::invalid_argument);
    EXPECT_THROW(criteria.create("year", "9999999999999"), std::invalid_argument);
    EXPECT_THROW(criteria.create("year", ""), std::invalid_argument);
}

TEST_F(LibraryTest, RemoveByYearLeavesOtherLoans) {
    int anna = commands.add_book(Book{0, "Anna Karenina", "Tolstoy", 1877});
    commands.create_loan("home", tolstoy, ivan, 7);
    commands.create_loan("home", anna, ivan, 4);
    commands.create_loan("reading_room", pushkin, ivan, 1);

    EXPECT_EQ(queries.count(AuthorCriterion("Tolstoy")), 2u);
    EXPECT_EQ(commands.remove_loans(YearCriterion("1869")), 1u);
    auto result = queries.select(AuthorCriterion("Tolstoy"));
    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0].book.id, anna);
    EXPECT_EQ(queries.loans().size(), 2u);
}

TEST_F(LibraryTest, TopDoesNotChangeLoanOrder) {
    int first = commands.create_loan("home", tolstoy, ivan, 3);
    int second = commands.create_loan("home", pushkin, ivan, 7);
    int third = commands.create_loan("home", tolstoy, ivan, 7);

    EXPECT_TRUE(queries.top_by_days(0).empty());
    auto top = queries.top_by_days(10);
    ASSERT_EQ(top.size(), 3u);
    EXPECT_EQ(top[0].loan.id(), second);
    EXPECT_EQ(top[1].loan.id(), third);
    EXPECT_EQ(top[2].loan.id(), first);
    EXPECT_EQ(queries.loans()[0].loan.id(), first);
}

TEST_F(LibraryTest, MenuReadsNamesWithSpaces) {
    std::istringstream input("1\n1\nAnna Karenina\nLeo Tolstoy\n1877\n2\n1\nIvan Petrov\n3\n1\n4\n5\n7\n"
                             "8\n1\nLeo Tolstoy\n12\n0\n");
    std::ostringstream output;
    Menu menu(commands, queries, factory, criteria, input, output);
    menu.run();

    auto loans = queries.loans();
    ASSERT_EQ(loans.size(), 1u);
    EXPECT_EQ(loans[0].book.title, "Anna Karenina");
    EXPECT_EQ(loans[0].reader.name, "Ivan Petrov");
    EXPECT_NE(output.str().find("Количество выдач: 1"), std::string::npos);
    EXPECT_NE(output.str().find("Leo Tolstoy"), std::string::npos);
}

TEST_F(LibraryTest, MenuContinuesAfterInvalidInput) {
    std::istringstream input("abc\n3\n99\n2\n1\nPetr\n1\n1\nOnegin\n");
    std::ostringstream output;
    Menu menu(commands, queries, factory, criteria, input, output);
    menu.run();

    EXPECT_EQ(queries.readers().size(), 2u);
    EXPECT_EQ(queries.books().size(), 2u);
    EXPECT_TRUE(queries.loans().empty());
}

TEST_F(LibraryTest, MenuEditsFindsAndRemovesRecords) {
    std::stringstream input;
    input << "1\n3\n" << tolstoy << "\nAnna Karenina\nTolstoy\n1877\n"
          << "2\n3\n" << ivan << "\nIvan Petrov\n"
          << "1\n2\n" << tolstoy << "\n"
          << "2\n2\n" << ivan << "\n"
          << "1\n4\n" << tolstoy << "\n"
          << "2\n4\n" << ivan << "\n0\n";
    std::ostringstream output;
    Menu menu(commands, queries, factory, criteria, input, output);
    menu.run();

    EXPECT_NE(output.str().find("Anna Karenina"), std::string::npos);
    EXPECT_NE(output.str().find("Ivan Petrov"), std::string::npos);
    EXPECT_FALSE(queries.find_book(tolstoy));
    EXPECT_FALSE(queries.find_reader(ivan));
}
