#include "check.cpp"

#define FINAL_NUMBER 60
#define PRIZE_NUMBER_SIZE 6

bool isLastOption(int combination[]) {
  for(int i = 1;i < PRIZE_NUMBER_SIZE;i++) {
    int expectedNumber = FINAL_NUMBER - (PRIZE_NUMBER_SIZE - i);
    if(combination[i] != expectedNumber)
      return false;
  }
  return true;
}

void increaseNumber(int combination[], int position) {
  if(position < 0) return;

  int maxNumberAtPosition = FINAL_NUMBER - (PRIZE_NUMBER_SIZE - 1 - position);
  if(combination[position] < maxNumberAtPosition) {
    combination[position]++;
    for(int i = position + 1;i < PRIZE_NUMBER_SIZE;i++)
      combination[i] = combination[i - 1] + 1;
  } else {
    increaseNumber(combination, position - 1);
  }
}

void runAllPossibilities(std::vector<std::vector<int>> entries) {
  int matches = 0;
  for(int initial = 1;initial < FINAL_NUMBER - PRIZE_NUMBER_SIZE;initial++) {
    // Generate combinations, must start with initial and have PRIZE_NUMBER_SIZE numbers, should not exceed FINAL_NUMBER
    // All valid combinations must be generated in ascending order
    // Example: initial = 1, PRIZE_NUMBER_SIZE = 6, FINAL_NUMBER = 10
    // Valid combinations:
    // 1 2 3 4 5 6
    // 1 2 3 4 5 7
    // 1 2 3 4 5 8

    int currentCombination[PRIZE_NUMBER_SIZE];
    for(int i = 0;i < PRIZE_NUMBER_SIZE; i++)
      currentCombination[i] = (initial + i);

    do{
      int count = checkNumbers(entries,currentCombination,true);

      // if(count > 1) {
      //   for(int i = 0;i < PRIZE_NUMBER_SIZE;i++)
      //     std::cout << currentCombination[i] << " ";
      //   std::cout << ": " << count << " hits" << std::endl;
      // }
      if(count >= 1) matches++;

      increaseNumber(currentCombination, PRIZE_NUMBER_SIZE - 1);
    }while(!isLastOption(currentCombination));
  }

  std::cout << "Total matches found: " << matches << std::endl;
}

int main(int argc, char** argv) {
  if(argc < 2) return 1;

  auto entries = getEntriesFromFile(argv[1]);
  runAllPossibilities(entries);

  return 0;
}
