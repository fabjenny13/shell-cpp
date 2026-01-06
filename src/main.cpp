#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // TODO: Uncomment the code below to pass the first stage
  std::cout << "$ ";

  std::string input;
  getline(std::cin, input);

  if(input != "")
  {
    std::cout << input << ": command not found";
  }
}
