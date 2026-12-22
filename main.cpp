#include <iostream>

struct Grade {
  float value;
  float weight;

  float result = value * weight;
};

int main() {
  Grade grade = {1.5, 6};
  std::cout << grade.result << "\n";

  return 0;
}
