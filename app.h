#pragma once

#include "table.h"
#include "terminal.h"
#include <cstdlib>
#include <exception>
#include <iostream>
#include <print>
#include <string>

class App {
private:
  void setRaw(bool raw);
  void readInput();
  std::string prompt(std::string label, std::string &current);
  Grade buildGrade(bool edit);

public:
  Table &table;
  bool isRunning;

  App(Table &table);
  ~App();
  void run();
};
