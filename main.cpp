#include <iomanip>
#include <iostream>
#include <vector>

struct Grade {
  float value;
  float weight;

  float result = value * weight;
};

float calculate(std::vector<Grade> grades) {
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

  // std::cout << calculate(grades) << "\n";

  std::vector<Grade> table;

  for (Grade grade : grades) {
    std::cout << "VALUE: " << std::setw(5) << grade.value << " | "
              << "WEIGHT: " << grade.weight << "\n";
  }

  return 0;
}
