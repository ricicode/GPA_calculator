#pragma once

#include <string>

struct Grade {
  std::string course;
  float value;
  float weight;

  float result = value * weight;
};
