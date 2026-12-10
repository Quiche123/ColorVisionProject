#include "Color.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <cstring>
#include <sstream>
#include <fstream>
#include <vector>

void Color::hexToVal() {
  redVal = std::stoi (hexCode.substr(1,2),nullptr,16);
  greenVal = std::stoi (hexCode.substr(3,2),nullptr,16);
  blueVal = std::stoi (hexCode.substr(5,2),nullptr,16);
  return;
}

void Color::getColorVal() {
  hexToVal();
  grayVal = (redVal) * 0.299 + (greenVal) * 0.587 + (blueVal) * 0.114;
  return;
}