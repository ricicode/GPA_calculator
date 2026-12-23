#include "grade.cpp"
#include <cstddef>
#include <print>
#include <vector>

namespace Colors {
std::string RESET = "\033[0m";
std::string RED = "\033[41m";
} // namespace Colors

class Table {
public:
  std::size_t selectedRow;
  std::vector<Grade> grades;
  std::size_t size;

  Table(std::vector<Grade> grades) {
    this->grades = grades;
    selectedRow = 0;
    size = grades.size();
  }

  void move(int step) { selectedRow = (selectedRow + step + size) % size; }

  void print() {
    // HEADER
    std::println("{:>6} | {:>6}", "VALUE", "WEIGHT");
    std::println("{:-^7}+{:-^7}", "", "");

    // BODY
    for (std::size_t i = 0; i < grades.size(); ++i) {
      if (i == selectedRow)
        std::println("{}{:>6.1f} | {:>6.0f}{}", Colors::RED, grades[i].value,
                     grades[i].weight, Colors::RESET);
      else
        std::println("{:>6.1f} | {:>6.0f}", grades[i].value, grades[i].weight);
    }
  }
};
