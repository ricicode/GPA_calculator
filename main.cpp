#include "table.cpp"
#include <iostream>
#include <vector>

namespace Cursor {
std::string INVISIBLE = "\033[?25l";
std::string VISIBLE = "\033[?25h";
} // namespace Cursor

float calculate(const std::vector<Grade> &grades) {
  float sum = 0;
  int weights = 0;

  for (Grade grade : grades) {
    sum += grade.result;
    weights += grade.weight;
  }

  return sum / weights;
}

int main() {
  Grade ZAL = {1.5, 6};
  Grade ZDM = {2.5, 5};
  Grade ZSO = {1.5, 5};
  Grade ZPS = {2, 6};
  Grade ZMT = {1, 3};
  Grade ZWA = {2, 5};

  std::vector<Grade> grades = {ZAL, ZDM, ZSO, ZPS, ZMT, ZWA};

  Table *table = new Table(grades);
  char input;
  bool isRunning = true;

  while (isRunning) {
    std::cout << Cursor::INVISIBLE;

    table->print();
    std::cin >> input;

    switch (input) {
    case 'j':
      table->move(-1);
      break;

    case 'k':
      table->move(1);
      break;

    case 'q':
      isRunning = false;
      break;

    default:
      break;
    }

    std::cout << "\n";
    std::cout << "GPA: " << calculate(grades) << "\n";
  }

  std::cout << Cursor::VISIBLE;
  return 0;
}
