#include "app.h"

App::App(Table &table) : table(table) { isRunning = false; }

App::~App() {
  setRaw(false);
  std::cout << Cursor::VISIBLE;
}

void App::setRaw(bool raw) {
  if (raw)
    system("stty -icanon -echo");
  else
    system("stty icanon echo");
};

void App::readInput() {
  char input;
  std::cin >> input;

  switch (input) {
  case 'j':
    table.move(1);
    break;

  case 'k':
    table.move(-1);
    break;

  case 'a':
    table.add(buildGrade(false));
    break;

  case 'e':
    table.edit(buildGrade(true));
    break;

  case 'd':
    table.remove();
    break;

  case 'q':
    isRunning = false;
    setRaw(false);
    std::cout << Cursor::VISIBLE;
    break;

  default:
    break;
  }
}

std::string App::prompt(std::string label, std::string &current) {
  if (current.empty())
    std::print("{}: ", label);
  else
    std::print("{}: [{}]: ", label, current);

  std::string input;
  std::getline(std::cin, input);

  return input.empty() ? current : input;
}

Grade App::buildGrade(bool edit) {
  setRaw(false);
  std::cout << Cursor::VISIBLE;

  // if edit is true, it gets the values from the selected grade, else ""
  std::string course = edit ? table.getSelectedGrade().course : "";
  std::string value =
      edit ? std::format("{:.1f}", table.getSelectedGrade().value) : "";
  std::string weight =
      edit ? std::format("{:.0f}", table.getSelectedGrade().weight) : "";

  std::println("\n");

  course = prompt("Course Name", course);
  value = prompt("Grade Value", value);
  weight = prompt("Grade Weight", weight);

  float valueFloat;
  float weightFloat;

  try {
    valueFloat = std::stof(value);
    weightFloat = std::stof(weight);
  } catch (const std::exception &) {
    std::println("Invalid number, please try again.");
  }

  return Grade{course, valueFloat, weightFloat};
}

void App::run() {
  isRunning = true;

  while (isRunning) {
    // this could be written better but im too lazy
    setRaw(true);
    std::cout << Cursor::INVISIBLE;

    table.print();

    readInput();
  }
}
