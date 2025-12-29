#include <iostream>
#include <vector>
#include <cstdlib>
#include <fstream>
#include <string>
#include <sstream>

void printEntry(std::vector<int> entry) {
  for(int i = 0;i < entry.size();i++)
    std::cout << entry[i] << " ";
  std::cout << "(" << entry.size() << ")";
}

bool checkEntry(std::vector<int> entry, int prizeNumbers[]) {
  if(entry.size() == 6) {
    for(int i=0;i < 6;i++) {
      if(entry[i] != prizeNumbers[i]) return false;
      return true;
    }
  }

  int i = 0;
  while(entry.size() > 6 - i){
    int number = entry.front();
    entry.erase(entry.begin());

    int sortedNumber = prizeNumbers[i];
    if(number != sortedNumber) continue;
    i++;
  }

  // If i is 6, all numbers were found
  return i == 6;
}

int checkNumbers(std::vector<std::vector<int>> entries, int prizeNumbers[], bool silent = false) {
  int sortedPrizeNumbers[6];
  std::vector<std::vector<int>> positiveResults, negativeResults;

  // Sort prize numbers as ascending
  for(int i = 0;i < 6;i++)
    sortedPrizeNumbers[i] = prizeNumbers[i];
  for(int i = 0;i < 6;i++)
    for(int j = i + 1;j < 6;j++)
      if(sortedPrizeNumbers[i] > sortedPrizeNumbers[j]) {
        int temp = sortedPrizeNumbers[i];
        sortedPrizeNumbers[i] = sortedPrizeNumbers[j];
        sortedPrizeNumbers[j] = temp;
      }

  if(!silent) {
    std::cout << "Sequência premiada: ";
    for(int i = 0;i < 6;i++) std::cout << sortedPrizeNumbers[i] << " ";
    std::cout << std::endl;
  }

  for(int i = 0;i < entries.size();i++) {
    std::vector<int> entry = entries[i];
    if(!checkEntry(entry, prizeNumbers))
      negativeResults.push_back(entry);
    else
      positiveResults.push_back(entry);
  }

  if(!silent) {
    std::cout << "\nResultados positivos: " << positiveResults.size() << std::endl;
    for(int i = 0;i < positiveResults.size();i++) {
      printEntry(positiveResults[i]);
      std::cout << std::endl;
    }
    std::cout << "\nResultados negativos: " << negativeResults.size() << std::endl;
    for(int i = 0;i < negativeResults.size();i++) {
      printEntry(negativeResults[i]);
      std::cout << std::endl;
    }
  }

  return positiveResults.size();
}

std::vector<std::vector<int>> getEntriesFromFile(const char* filename) {
  std::ifstream file(filename);
  if(!file.is_open()) exit(2);

  std::vector<std::vector<int>> entries;
  while(!file.eof()) {
    std::string line;
    std::getline(file, line);
    std::vector<int> numbers;
    std::istringstream iss(line);
    std::string part;
    while(iss >> part) numbers.push_back(std::atoi(part.c_str()));
    if(!numbers.size()) break;
    entries.push_back(numbers);
  }
  file.close();

  return entries;
}
