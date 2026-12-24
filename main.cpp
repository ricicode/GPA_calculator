#include "app.cpp"
#include "table.cpp"
#include <iostream>
#include <vector>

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
  App *app = new App(table);

  app->run();

  std::cout << "\n";
  std::cout << "GPA: " << calculate(table->grades) << "\n";

  return 0;
}
