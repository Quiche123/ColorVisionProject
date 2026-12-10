#ifndef COLOR_H
#define COLOR_H
#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <cstring>
#include <sstream>
#include <fstream>
#include <vector>

class Color {
    public:
        std::string colorName;
        std::string hexCode;
        int redVal;
        int greenVal;
        int blueVal;
        float grayVal;
        
        void hexToVal();
        void getColorVal();
};

#endif
