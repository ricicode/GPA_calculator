#include "app.cpp"
#include "table.cpp"
#include <vector>

int main() {
  Table table{};
  App app(table);

  app.run();

  return 0;
}
