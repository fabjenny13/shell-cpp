#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  std::string validCommands[] = {"echo", "exit", "type"};

  while(true)
  {
  std::cout << "$ ";

  std::string input = "";

  while(input == "")
  {
    getline(std::cin, input);
  }

  if(input.find("type ") == 0)
  {
    std::string command = input.substr(5);

    auto begin = std::begin(validCommands);
    auto end = std::end(validCommands);

    // Use std::find to search for the value
    auto found_it = std::find(begin, end, command);

    // Check if the returned iterator is not the end iterator
    if (found_it != end) {
      std::cout << command << " is a shell builtin" << std::endl;
    }
    else {
      std::cout << command << ": not found" << std::endl;
    }
  }
  else if(input == "exit")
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
