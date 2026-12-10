#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <cstring>
#include <sstream>
#include <fstream>
#include <vector>
#include "Color.h"

bool validHex(std::string testHex) {
  if (testHex.length() != 7 || testHex.at(0) != '#') {
    return false;
  }
  for (int i = 1; i < 7; i++) {
    if ( (testHex.at(i) < '0' || testHex.at(i) > '9') &&
    (testHex.at(i) < 'A' || testHex.at(i) > 'F') &&
    (testHex.at(i) < 'a' || testHex.at(i) > 'f') ) {
      return false;
    }
  }
  return true;
}

// Ensures any hex code inputs are valid entries.

bool validName(std::string name, std::vector<Color> colorList) {
  for (Color x : colorList) {
    if(x.colorName == name) {
        return false;
      }
  }
  return true;
}

// Ensures no name repeats.

void writeToTxt(Color x) {
  std::ofstream FileWrite;
  FileWrite.open("colordata.txt", std::ios::app);
  FileWrite << x.colorName << " " << x.hexCode << " " <<
  x.redVal << " " << x.greenVal << " " <<
  x.blueVal << " " << x.grayVal << "\n";
  FileWrite.close();
  return;
}

// Writes to file for documentation.

Color clashCheck(Color name, std::vector<Color> &colorList) {
  int avgDiff;
  for (Color x : colorList) {
    avgDiff = abs(x.grayVal - name.grayVal);
    if (avgDiff <= 30) {
      return x;   
    }
  }
  colorList.push_back(name);
  return name;
}

// Checks for similarity to any other color already in the list.

int main() {
    
  std::string tempConvert;
  Color colorOne;
  Color colorTwo;
  Color colorCont;
  Color colorTest;
  float avgDiff;
  bool validEntry = false;
  std::vector<Color> colorList;
  bool quit = false;

  do {
    std::cout << "Enter the first color's name (no spaces): ";
    std::cin >> colorOne.colorName;
    validEntry = validName(colorOne.colorName, colorList);
    if (!validEntry) {
      std::cout << "This name is already in use. Please enter a new name.\n";
    }
  } while(!validEntry);
  validEntry = false;

  // Grabs a valid color name that is not currently in use in the vector.

  do {
    std::cout << "Enter the first color's hex code (i.e. '#c4728b'): ";
    std::cin >> colorOne.hexCode;
    validEntry = validHex(colorOne.hexCode);
    if (!validEntry) {
      std::cout << "Your entry is invalid. Please enter the hex code according to the format given.\n";
    }
  } while(!validEntry);
  validEntry = false;

  // Grabs a valid hexcode in the proper formate (includes # at the start, only hex digits)

  std::cout << "So, your first color is " << colorOne.colorName << " and it's hex code is " << colorOne.hexCode << "\n";
  colorOne.getColorVal();

  colorList.push_back(colorOne);
  writeToTxt(colorOne);

  // Saves color to both the vector and the .txt file

  do {
    std::cout << "Enter the second color's name (no spaces): ";
    std::cin >> colorTwo.colorName;
    validEntry = validName(colorTwo.colorName, colorList);
    if (!validEntry) {
      std::cout << "This name is already in use. Please enter a new name.\n";
    }
  } while(!validEntry);
  validEntry = false;

  // Grabs a valid color name that is not currently in use in the vector.

  do {
    std::cout << "Enter the second color's hex code (i.e. '#c4728b'): ";
    std::cin >> colorTwo.hexCode;
    validEntry = validHex(colorTwo.hexCode);
    if (!validEntry) {
      std::cout << "Your entry is invalid. Please enter the hex code according to the format given.\n";
    }
  } while(!validEntry);
  validEntry = false;

  std::cout << "So, your second color is " << colorTwo.colorName << " and it's hex code is " << colorTwo.hexCode << "\n";
  colorTwo.getColorVal();

  colorList.push_back(colorTwo);
  writeToTxt(colorTwo);

  avgDiff = abs(colorOne.grayVal - colorTwo.grayVal);

  if (avgDiff > 30) {
      std::cout << "Your colors are very different. There is no issue.\n";
  } else if (avgDiff > 10) {
      std::cout << "Your colors are somewhat different. There will likely be no issue.\n";
  } else {
      std::cout << "Your colors are too similar. Please change the values to make the difference more stark.\n";
  }

  do {
    std::cout << "Enter the next color's name. (no spaces, 'quit' to quit): ";
    std::cin >> colorCont.colorName;
    if (colorCont.colorName != "quit") {
      do {
        validEntry = validName(colorCont.colorName, colorList);
        if (!validEntry) {
          std::cout << "This name is already in use. Please enter a new name: ";
          std::cin >> colorCont.colorName;
        }
      } while(!validEntry);
      validEntry = false;

      do {
        std::cout << "Enter the next color's hex code (i.e. '#c4728b'): ";
        std::cin >> colorCont.hexCode;
        validEntry = validHex(colorCont.hexCode);
        if (!validEntry) {
          std::cout << "Your entry is invalid. Please enter the hex code according to the format given.\n";
        }
      } while(!validEntry);
      validEntry = false;
    
      std::cout << "So, your next color is " << colorCont.colorName << " and it's hex code is " << colorCont.hexCode << "\n";
      colorCont.getColorVal();

      colorTest = clashCheck(colorCont, colorList);
      if (colorTest.colorName != colorCont.colorName) {
        std::cout << colorCont.colorName << " is too similar to " << colorTest.colorName <<
        ". This color will be not be added.\n";
      } else {
        std::cout << "This color is different enough. " << colorCont.colorName <<
        " successfully added!\n";
        writeToTxt(colorCont);
      }
    } else {
      quit = true;
    }
  } while(!quit);

  return 0;
}
