#include "check.cpp"

int main(int argc, char** argv) {
  if(argc < 3) return 1;

  std::vector<std::vector<int>> entries = getEntriesFromFile(argv[1]);

  if(argc < 8) return 3;

  int numbersToCheck[6];
  for(int i = 0;i < 6;i++) numbersToCheck[i] = atoi(argv[i + 2]);
  checkNumbers(entries, numbersToCheck);

  return 0;
}
