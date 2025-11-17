#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>      
#include <thread>      
#include <chrono>   
#include <random>     
#include <map>        
#include <iomanip>    
#include <functional> 

#include "container.h" 

constexpr int OPERATIONS_PER_FILE = 1000000;


void createFile(const std::string &filename, const std::map<std::string, double> &op_weights, int num_operations)
{
    std::vector<std::string> operations;
    std::vector<double> weights;
    for (const auto &pair : op_weights) {
        operations.push_back(pair.first);
        weights.push_back(pair.second);
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::discrete_distribution<> dist(weights.begin(), weights.end());
    std::uniform_int_distribution<> val_dist(0, 100);

    std::ofstream file(filename);
    for (int i = 0; i < num_operations; ++i) {
        std::string op = operations[dist(gen)];
        
        if (op.find("write") != std::string::npos) {
            file << op << " " << val_dist(gen) << "\n";
        }
        else {
            file << op << "\n";
        }
    }
}


void thread_worker(Container &data, const std::vector<std::string> &commands) {
    std::string cmd;
    size_t index;
    int value;

    for (const auto &line : commands) {
        std::stringstream ss(line);
        ss >> cmd;
        if (cmd == "read") {
            ss >> index;
            data.get(index);
        }
        else if (cmd == "write") {
            ss >> index >> value;
            data.set(index, value);
        }
        else if (cmd == "string") {
            (void)static_cast<std::string>(data);
        }
    }
}


double run_test(const std::vector<std::string> &filenames) {
    Container data_structure;
    std::vector<std::vector<std::string>> all_commands(filenames.size());

    for (size_t i = 0; i < filenames.size(); ++i) {
        std::ifstream file(filenames[i]);
        std::string line;
        while (std::getline(file, line)) {
            all_commands[i].push_back(line);
        }
    }

    std::vector<std::jthread> threads;
    
    auto start_time = std::chrono::high_resolution_clock::now();

    for (size_t i = 0; i < filenames.size(); ++i) {
        threads.emplace_back(thread_worker, 
                             std::ref(data_structure), 
                             std::cref(all_commands[i]));
    }

    threads.clear();

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end_time - start_time;

    return duration.count();
}

int main()
{
    std::cout << "Files creation step\n";

    std::map<std::string, double> freqs_variant4 = {
        {"read 0", 0.15}, {"write 0", 0.01},
        {"read 1", 0.50}, {"write 1", 0.03},
        {"read 2", 0.05}, {"write 2", 0.01},
        {"string", 0.25}
    };

    double equal_freq = 1.0 / 7.0;
    std::map<std::string, double> freqs_equal = {
        {"read 0", equal_freq}, {"write 0", equal_freq},
        {"read 1", equal_freq}, {"write 1", equal_freq},
        {"read 2", equal_freq}, {"write 2", equal_freq},
        {"string", equal_freq}
    };

    std::map<std::string, double> freqs_custom = {
        {"read 0", 0.05}, {"write 0", 0.30},
        {"read 1", 0.05}, {"write 1", 0.30},
        {"read 2", 0.05}, {"write 2", 0.20},
        {"string", 0.05}
    };


    for (int i = 1; i <= 3; ++i) {
        createFile("file_a" + std::to_string(i) + ".txt", freqs_variant4, OPERATIONS_PER_FILE);
        createFile("file_b" + std::to_string(i) + ".txt", freqs_equal, OPERATIONS_PER_FILE);
        createFile("file_c" + std::to_string(i) + ".txt", freqs_custom, OPERATIONS_PER_FILE);
    }

    std::cout << "Files cretaed successfully.\n\n";

    double results[3][3];
    std::string scenarios[3] = {"(a) Variant 4", "(b) Equal Freqs", "(c) Custom (non-proportional)"};

    for (int i = 0; i < 3; ++i) {
        char scenario_char = 'a' + i;
        for (int j = 0; j < 3; ++j) {
            int num_threads = j + 1;
            std::vector<std::string> files_for_run;
            for (int k = 1; k <= num_threads; ++k) {
                files_for_run.push_back("file_" + std::string(1, scenario_char) + 
                                        std::to_string(k) + ".txt");
            }

            std::cout << "Testing " << scenarios[i] << " with " 
                      << num_threads << " threads ";
            results[i][j] = run_test(files_for_run);
            std::cout << "Complete: " << std::fixed << std::setprecision(2) 
                      << results[i][j] << " ms\n";
        }
    }

    std::cout << "\n Results Table (ms)" << std::endl;
    std::cout << std::setw(25) << std::left << "Method of test"
              << std::setw(12) << std::right << "1 Thread"
              << std::setw(12) << std::right << "2 Threads"
              << std::setw(12) << std::right << "3 Threads" << std::endl;
    std::cout << std::string(80, '=') << std::endl;

    for (int i = 0; i < 3; ++i)
    {
        std::cout << std::setw(25) << std::left << scenarios[i]
                  << std::setw(12) << std::right << std::fixed << std::setprecision(2) << results[i][0]
                  << std::setw(12) << std::right << std::fixed << std::setprecision(2) << results[i][1]
                  << std::setw(12) << std::right << std::fixed << std::setprecision(2) << results[i][2]
                  << std::endl;
    }

    std::cout << "\nPress Enter to exit" << std::endl;
    std::cin.get();

    return 0;
}