#include "../src/Table/table.hpp"
#include <algorithm>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <string>

using std::string;
using TableType = Table<size_t, string>;
using ElemType = Elem<size_t, std::shared_ptr<string>>;

TEST(MoveConstructor, BasicTest) {
  vector::Vector<ElemType> elems;

  for (size_t i = 0; i < 4; ++i) {
    auto info = std::make_shared<string>(std::to_string(i));

    ElemType elem_i(i, info);
    elems.append(elem_i);
  }

  TableType table(std::move(elems));

  EXPECT_EQ(table.current_size(), 4);

  std::cout << "AFTER MOVE CONSTRUCTOR" << std::endl;
  std::cout << table << std::endl;
}

TEST(AddElement, BasicTest) {
  TableType table;
  EXPECT_EQ(table.current_size(), 0);

  auto info1 = std::make_shared<string>("First");

  table.add(1, info1);
  EXPECT_EQ(table.current_size(), 1);

  auto info2 = std::make_shared<string>("Second");

  table.add(2, info2);
  EXPECT_EQ(table.current_size(), 2);
}

TEST(AddElement, DupKeyTest) {
  TableType table;
  auto info1 = std::make_shared<string>("First");
  auto info2 = std::make_shared<string>("Second");
  auto info3 = std::make_shared<string>("Third");

  table.add(1, info1);
  table.add(2, info2);
  table.add(3, info3);

  EXPECT_THROW(table.add(1, std::make_shared<string>("foo")),
               std::invalid_argument);
}

TEST(FindElement, BasicTest) {
  TableType table;
  table.add(1, std::make_shared<string>("First"));
  table.add(2, std::make_shared<string>("Second"));

  EXPECT_NO_THROW({
    const auto &elem = table.find(1);
    EXPECT_EQ(elem.key_, 1);
    EXPECT_EQ(*elem.data_, "First");
  });

  EXPECT_NO_THROW({
    const auto &elem = table.find(2);
    EXPECT_EQ(elem.key_, 2);
    EXPECT_EQ(*elem.data_, "Second");
  });
}

TEST(FindElement, ThrowsWhenNotFound) {
  TableType table;

  EXPECT_THROW(table.find(42), std::invalid_argument);

  table.add(1, std::make_shared<string>("First"));
  EXPECT_THROW(table.find(2), std::invalid_argument);
}

TEST(RemoveElement, BasicTest) {
  TableType table;

  table.add(1, std::make_shared<string>("First"));
  table.add(2, std::make_shared<string>("Second"));
  table.add(3, std::make_shared<string>("Third"));

  EXPECT_NO_THROW(table.remove(1));
  EXPECT_THROW(table.find(1),
               std::invalid_argument); // Check for successful deletion
}

TEST(RemoveElement, EmptyTable) {
  TableType table;
  EXPECT_THROW(table.remove(1), std::invalid_argument);
}

TEST(RemoveElement, LastElement) {
  TableType table;

  table.add(1, std::make_shared<string>("First"));
  table.remove(1);

  EXPECT_EQ(table.current_size(), 0);
}

TEST(RemoveElement, NonExistingElement) {
  TableType table;

  table.add(1, std::make_shared<string>("First"));

  EXPECT_THROW(table.remove(4);, std::invalid_argument);
}

// TODO:
TEST(CollectGarbage, BasicTest) {
  TableType table;
  table.add(1, std::make_shared<string>("First"));
  table.add(2, std::make_shared<string>("Second"));
  table.add(3, std::make_shared<string>("Third"));
  table.add(4, std::make_shared<string>("Fourth"));
  std::cout << "BEFORE DELETION" << std::endl << table << std::endl;
  table.remove(2);
  table.remove(3);

  std::cout << "AFTER DELETION" << std::endl << table << std::endl;
  table.add(5, std::make_shared<string>("Fifth"));
  std::cout << "AFTER INSERT 5 && garbage_collect" << std::endl
            << table << std::endl;

  EXPECT_EQ(table.current_size(), 3);
}

TEST(Iterator, BacicTest) {
  TableType table;
  table.add(1, std::make_shared<string>("First"));
  table.add(2, std::make_shared<string>("Second"));
  table.add(3, std::make_shared<string>("Third"));
  table.add(4, std::make_shared<string>("Fourth"));
  size_t key_sum = 0;

  std::for_each(table.begin(), table.end(),
                [&key_sum](const auto &elem) { key_sum += elem.key_; });

  EXPECT_EQ(key_sum, 10);
}

TEST(Iterator, BacicTestReverse) {
  TableType table;
  table.add(1, std::make_shared<string>("First"));
  table.add(2, std::make_shared<string>("Second"));
  table.add(3, std::make_shared<string>("Third"));
  table.add(4, std::make_shared<string>("Fourth"));
  size_t key_sum = 0;

  std::for_each(table.rbegin(), table.rend(),
                [&key_sum](const auto &elem) { key_sum += elem.key_; });

  EXPECT_EQ(key_sum, 10);
}

TEST(Iterator, WriteTest) {
  TableType table;
  table.add(1, std::make_shared<string>("First"));
  table.add(2, std::make_shared<string>("Second"));
  table.add(3, std::make_shared<string>("Third"));
  table.add(4, std::make_shared<string>("Fourth"));

  std::for_each(table.begin(), table.end(), [](auto &elem) { elem.key_ += 1; });

  size_t index = 0;
  for (auto &elem : table) {
    ++index;
    EXPECT_EQ(elem.key_, index + 1);
  }
}

TEST(Iterator, NonBusyTest) {
  TableType table;
  table.add(1, std::make_shared<string>("First"));
  table.add(2, std::make_shared<string>("Second"));
  table.add(3, std::make_shared<string>("Third"));
  table.add(4, std::make_shared<string>("Fourth"));

  table.remove(2);
  table.remove(3);

  size_t key_sum = 0;

  std::for_each(table.begin(), table.end(),
                [&key_sum](const auto &elem) { key_sum += elem.key_; });

  EXPECT_EQ(key_sum, 5);
}

TEST(Iterator, NonBusyTestReverse) {
  TableType table;
  table.add(1, std::make_shared<string>("First"));
  table.add(2, std::make_shared<string>("Second"));
  table.add(3, std::make_shared<string>("Third"));
  table.add(4, std::make_shared<string>("Fourth"));

  table.remove(1);
  table.remove(3);

  size_t key_sum = 0;

  std::for_each(table.rbegin(), table.rend(),
                [&key_sum](const auto &elem) { key_sum += elem.key_; });

  EXPECT_EQ(key_sum, 6);
}

TEST(OutputTest, BasicTest) {
  TableType table;
  table.add(1, std::make_shared<string>("First"));
  table.add(2, std::make_shared<string>("Second"));
  table.add(3, std::make_shared<string>("Third"));
  table.add(4, std::make_shared<string>("Fourth"));

  EXPECT_NO_THROW(table.output(std::cout));
}

// TODO: load big amount of data from json and test table

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  static_assert(std::bidirectional_iterator<TableIterator<size_t, string>>);
  return RUN_ALL_TESTS();
}
