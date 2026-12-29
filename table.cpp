#include "table.h"

Table::Table(float currentGPA) {
  this->currentGPA = currentGPA;

  grades = {};
  grades.reserve(5);

  selectedRow = 0;
  size = grades.size();
}

void Table::move(int step) {
  if (grades.empty())
    return;

  selectedRow = (selectedRow + step + size) % size;
}

void Table::add(Grade grade) {
  grades.push_back(grade);
  size++;
}

void Table::edit(Grade other) {
  if (grades.empty())
    return;

  grades[selectedRow] = other;
}

void Table::remove() {
  if (grades.empty())
    return;

  grades.erase(grades.begin() + selectedRow);
  size--;

  // set the selected row to the first one or the previous one
  // makes it look smooth
  selectedRow == 0 ? selectedRow = 0 : selectedRow--;
}

void Table::print() {
  std::ostringstream buffer;

  // CLEAR THE SCREEN BEFORE PRINTING
  std::print(buffer, "{}\033[H", Colors::CLEAR_SCREEN);

  // HEADER
  std::println(buffer, " {:<6} | {:>6} | {:>6} ", "COURSE", "VALUE", "WEIGHT");
  std::println(buffer, "{:-^8}+{:-^8}+{:-^8}", "", "", "");

  // BODY
  for (std::size_t i = 0; i < grades.size(); ++i) {
    const std::string_view &red = (i == selectedRow) ? Colors::RED : "";
    const std::string_view &reset = (i == selectedRow) ? Colors::RESET : "";

    std::println(buffer, "{} {:<6} | {:>6.1f} | {:>6.0f} {}", red,
                 grades[i].course, grades[i].value, grades[i].weight, reset);
  }

  // GPA AND COMMANDS
  std::println(buffer, "\n");
  std::println(buffer, "GPA: {:.2f}", calculateGPA());
  std::println(buffer, "\n");
  std::println(buffer, "{}", buildHelp());

  std::print("{}", buffer.view());
}

std::string Table::buildHelp() {
  return "[J] Down    [K] Up    [A] Add New Grade    [E] Edit Selected Grade "
         "   [D] Delete Selected "
         "Grade    [Q] "
         "Quit";
}

float Table::calculateGPA() {
  if (grades.empty())
    return currentGPA != 0 ? currentGPA : 0.0;

  float sum = 0;
  float weights = 0;

  for (Grade grade : grades) {
    sum += grade.result;
    weights += grade.weight;
  }

  // weights could theoretically be 0, but i dont think anyone would do that
  float gpa = sum / weights;

  if (currentGPA != 0.0)
    return (gpa + currentGPA) / 2;
  else
    return sum / weights;
}

Grade Table::getSelectedGrade() {
  if (grades.empty())
    return {};

  return grades[selectedRow];
}
