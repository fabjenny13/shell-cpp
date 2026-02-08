#include <iostream>
#include <string>
#include <cstdlib>
#include <filesystem>
#include <fstream>


namespace fs = std::filesystem;

bool has_executable_permission(const fs::path& path) {
    std::error_code ec;
    auto perms = fs::status(path, ec).permissions();
    if (ec) {
        return false; // If there's an error accessing the file, treat it as not executable
    }
    return (perms & fs::perms::owner_exec) != fs::perms::none ||
           (perms & fs::perms::group_exec) != fs::perms::none ||
           (perms & fs::perms::others_exec) != fs::perms::none;
}

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  std::string validCommands[] = {"echo", "exit", "type"};

  const char* envPath = std::getenv("PATH");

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
    else if(envPath != nullptr)
    {
      std::string path(envPath);
      size_t pos = 0;
      bool found = false;

      while ((pos = path.find(':')) != std::string::npos) {
        std::string dir = path.substr(0, pos);
        std::string fullPath = dir + "/" + command;

        if (std::ifstream(fullPath).good() && has_executable_permission(fullPath)) {
          std::cout << command << " is " << fullPath << std::endl;
          found = true;
          break;
        }

        path.erase(0, pos + 1);
      }

      if (!found) {
        std::cout << command << ": not found" << std::endl;
      }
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
