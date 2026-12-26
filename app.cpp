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
      table.add(buildGrade());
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

  Grade buildGrade() {
    setRaw(false);
    std::cout << Cursor::VISIBLE;

    std::string course;
    std::string value;
    std::string weight;

    std::println("\n");

    std::print("Course Name: ");
    std::cin >> course;

    std::print("\n");

    std::print("Grade Value: ");
    std::cin >> value;

    std::print("\n");

    std::print("Grade Weight: ");
    std::cin >> weight;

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
