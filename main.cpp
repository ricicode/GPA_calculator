#include "app.h"
#include <print>

int main() {
  float gpa;
  std::print("Your current GPA: ");
  std::cin >> gpa;

  Table table(gpa);
  App app(table);

  app.run();

  return 0;
}
