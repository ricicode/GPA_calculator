#pragma once

#include "grade.cpp"
#include <cstddef>
#include <ostream>
#include <print>
#include <sstream>
#include <vector>

namespace Colors {
std::string RESET = "\033[0m";
std::string CLEAR_SCREEN = "\033[2J";
std::string RED = "\033[41m";
} // namespace Colors

class Table {
public:
  std::size_t selectedRow;
  std::vector<Grade> &grades;
  std::size_t size;

  Table(std::vector<Grade> &grades) : grades(grades) {
    selectedRow = 0;
    size = grades.size();
  }

  void move(int step) {
    selectedRow = (selectedRow + step + size) % size;
    print();
  }

  void add(Grade grade) {
    grades.push_back(grade);
    size++;
  }

  void remove() {
    if (grades.empty())
      return;

    grades.erase(grades.begin() + selectedRow);
    size--;

    selectedRow == 0 ? selectedRow = 0 : selectedRow--;
  }

  void print() {
    std::ostringstream buffer;

    // CLEAR THE SCREEN BEFORE PRINTING
    std::print(buffer, "{}\033[H", Colors::CLEAR_SCREEN);

    // HEADER
    std::println(buffer, "{:>6} | {:>6}", "VALUE", "WEIGHT");
    std::println(buffer, "{:-^7}+{:-^7}", "", "");

    // BODY
    for (std::size_t i = 0; i < grades.size(); ++i) {
      if (i == selectedRow)
        std::println(buffer, "{}{:>6.1f} | {:>6.0f}{}", Colors::RED,
                     grades[i].value, grades[i].weight, Colors::RESET);
      else
        std::println(buffer, "{:>6.1f} | {:>6.0f}", grades[i].value,
                     grades[i].weight);
    }

    std::print("{}", buffer.view());
  }
};
