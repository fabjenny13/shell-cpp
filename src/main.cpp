#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  while(true)
  {
  std::cout << "$ ";

  std::string input = "";

  while(input == "")
  {
    getline(std::cin, input);
  }

  if(input == "exit")
  {
    break;
  } 
  else if(input.find("echo ") == 0)
  {
    std::cout << input.substr(5) << std::endl;
  }
  else{
    std::cout << input << ": command not found" << std::endl;
  }
  
  

  }
}
