#pragma once

#include "table.cpp"
#include <cstdlib>
#include <iostream>
#include <print>
#include <string>

namespace Cursor {
std::string INVISIBLE = "\033[?25l";
std::string VISIBLE = "\033[?25h";
} // namespace Cursor

class App {
public:
  bool isRunning;
  Table &table;

  App(Table &table) : table(table) { isRunning = false; }

  ~App() {}

  void setRaw(bool raw) {
    if (raw)
      system("stty -icanon -echo");
    else
      system("stty icanon echo");
  };

  void readInput() {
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

  std::string prompt(std::string label, std::string &current) {
    if (current.empty())
      std::print("{}: ", label);
    else
      std::print("{}: [{}]: ", label, current);

    std::string input;
    std::getline(std::cin, input);

    return input.empty() ? current : input;
  }

  Grade buildGrade(bool edit) {
    setRaw(false);
    std::cout << Cursor::VISIBLE;

    std::string course = edit ? table.getSelectedGrade().course : "";
    std::string value =
        edit ? std::format("{:.1f}", table.getSelectedGrade().value) : "";
    std::string weight =
        edit ? std::format("{:.0f}", table.getSelectedGrade().weight) : "";

    std::println("\n");

    course = prompt("Course Name", course);
    value = prompt("Grade Value", value);
    weight = prompt("Grade Weight", weight);

    return Grade{course, std::stof(value), std::stof(weight)};
  }

  void run() {
    isRunning = true;

    while (isRunning) {
      std::cout << Cursor::INVISIBLE;
      setRaw(true);

      table.print();

      readInput();
    }
  }
};
