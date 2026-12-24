#pragma once

struct Grade {
  float value;
  float weight;

  float result = value * weight;
};
