#pragma once

#include "table.cpp"
#include <cstdlib>
#include <iostream>

namespace Cursor {
std::string INVISIBLE = "\033[?25l";
std::string VISIBLE = "\033[?25h";
} // namespace Cursor

class App {
public:
  bool isRunning;
  Table *table;

  App(Table *table) {
    this->table = table;
    isRunning = false;
  }

  void setRaw(bool raw) {
    if (raw)
      system("stty -icanon -echo");
    else
      system("stty icanon echo");
  };

  void run() {
    char input;
    isRunning = true;
    setRaw(true);

    while (isRunning) {
      std::cout << Cursor::INVISIBLE;

      table->print();
      std::cin >> input;

      switch (input) {
      case 'j':
        table->move(1);
        break;

      case 'k':
        table->move(-1);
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
  }
};
