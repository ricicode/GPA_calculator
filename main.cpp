#include <iomanip>
#include <iostream>
#include <print>
#include <vector>

struct Grade {
  float value;
  float weight;

  float result = value * weight;
};

float calculate(const std::vector<Grade> &grades) {
  float sum = 0;
  int weights = 0;

  for (Grade grade : grades) {
    sum += grade.result;
    weights += grade.weight;
  }

  return sum / weights;
}

void printTable(const std::vector<Grade> &grades) {
  // HEADER
  std::println("{:>6} | {:>6}", "VALUE", "WEIGHT");
  std::println("{:-^7}+{:-^7}", "", "");

  // BODY
  for (const Grade &grade : grades) {
    std::println("{:>6.1f} | {:>6.0f}", grade.value, grade.weight);
  }
}

int main() {
  Grade ZAL = {1.5, 6};
  Grade ZDM = {2.5, 5};
  Grade ZSO = {1.5, 5};
  Grade ZPS = {2, 6};
  Grade ZMT = {1, 3};
  Grade ZWA = {2, 5};

  std::vector<Grade> grades = {ZAL, ZDM, ZSO, ZPS, ZMT, ZWA};

  std::vector<Grade> table;

  printTable(grades);
  std::cout << "\n";
  std::cout << "GPA: " << calculate(grades) << "\n";

  return 0;
}
