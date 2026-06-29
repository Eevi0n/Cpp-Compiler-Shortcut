#include <iostream>
#include <string>
#include <filesystem>
#include <chrono>

int main(){
    // Asks user for path and saves it
    std::cout << "What is the path to the file you want complied?" << std::endl;
    
    std::string path;
    std::string exe_name;
    std::cin >> path;

    // Checks that path exists
    while(!std::filesystem::exists(path)){
        std::cout << "File Not Found! Re-check your path." << std::endl;
        std::cin >> path;
    }

    std::string old_path;
    std::string new_path;

    char period_loc;
    for(int i = path.size() - 1; i >= 0; i--){
        char let = path.at(i);

        // finds where the .cpp starts
        if(let == '.'){
            period_loc = i;
        }
        // gets the name of the file from the path
        if(let == '\\'){
            new_path = path.substr(0, i + 1);
            exe_name = path.substr(i + 1, period_loc - i - 1);
            break;
        }
    }

    // Saves builds and runs exe
    std::string build_command = "g++ " + path + " -o " + exe_name + ".exe";
    std::string run_command = ".\\" + exe_name + ".exe";

    auto start = std::chrono::high_resolution_clock::now();

    std::cout << "\nFile Found!\nCompiling...\n" << std::endl;

    system(build_command.c_str());
    auto end = std::chrono::high_resolution_clock::now();
    auto time_elapsed = std::chrono::duration_cast<std::chrono::seconds>(end-start);
    std::cout << "Compiling Complete!\nTime Elapsed: " << time_elapsed << "\nRunning!\n\n==============================================\n" << std::endl;
    system(run_command.c_str());
    // moves it to the cpp script location
    std::filesystem::rename(".\\" + exe_name + ".exe", new_path + exe_name + ".exe");
    return 0;
}