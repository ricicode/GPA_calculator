#pragma once

#include "grade.h"
#include "terminal.h"
#include <cstddef>
#include <ostream>
#include <print>
#include <sstream>
#include <vector>

class Table {
private:
  std::size_t size;
  float calculateGPA();
  std::string buildHelp();

public:
  std::size_t selectedRow;
  std::vector<Grade> grades;
  float currentGPA;

  Table(float currentGPA);

  void move(int step);
  void add(Grade grade);
  void edit(Grade grade);
  void remove();
  void print();
  Grade getSelectedGrade();
};
