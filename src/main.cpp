#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include <cstdio>

#define popen _popen
#define pclose _pclose

namespace fs = std::filesystem;
  std::string validCommands[] = {"echo", "exit", "type"};


bool is_valid_command(const std::string& command) {
    auto begin = std::begin(validCommands);
    auto end = std::end(validCommands);

    // Use std::find to search for the value
    auto found_it = std::find(begin, end, command);


    return found_it != end;
}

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

void ExecuteFile(const std::string& path) 
{

  char buffer[128];
  std::string result;  

  FILE* pipe = popen(path.c_str(), "r");
  
  if(!pipe)
  {
    std::cerr << "Failed to run program." << std::endl;
    return;
  }
  
  try {
    while(fgets(buffer, sizeof(buffer), pipe) != nullptr)
    {
      result += buffer;
    }
  }
  catch(...)
  {
    pclose(pipe);
    throw;
  }

  int status = _pclose(pipe);
  if(status == -1)
  {
    std::cerr << "An error occured." << std::endl;
    return;
  }


  std::cout << result;
}

std::string SearchPathInEnv(const std::string& input) 
{
    const char* envPath = std::getenv("PATH");
    if(envPath != nullptr)
    {
      std::string path(envPath);
      size_t pos = 0;

      while ((pos = path.find(':')) != std::string::npos) {
        std::string dir = path.substr(0, pos);
        std::string fullPath = dir + "/" + input;

        if (std::ifstream(fullPath).good() && has_executable_permission(fullPath)) {
          return fullPath;
          break;
        }

        path.erase(0, pos + 1);
      }
    }

    return "";

}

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
   
    if(input.find("type ") == 0)
    {
      std::string command = input.substr(5);
    
      if (is_valid_command(command)) {
        std::cout << command << " is a shell builtin" << std::endl;
      }
      else {
      
        std::string path = SearchPathInEnv(command);
        if(path != "" && has_executable_permission(path))
        {
          std::cout << command << " is " << path << std::endl;
        }
        else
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
    
      std::string file = "";
    
      int dpos = input.find(" ");
      file = dpos != std::string::npos ? input.substr(0, dpos) : input;
      std::string path = SearchPathInEnv(file);
      if(path != "" && has_executable_permission(path))
      {
        ExecuteFile(input);
      }
      else
      {
        std::cout << input << ": not found" << std::endl;
      }
    }

  }
}
