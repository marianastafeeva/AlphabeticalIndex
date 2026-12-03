#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <random>

#include "BSTDictionary.h"
#include "SortedArrayDictionary.h"

using namespace std::chrono;

void runBench(int N, std::ofstream& csv) {
    std::cout << "Running benchmark for N = " << N << "...\n";

    std::vector<std::string> data;
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(1, N * 10);
    
    for (int i = 0; i < N; ++i) {
        data.push_back("word" + std::to_string(dist(rng)));
    }

    double bst_insert_us = 0, bst_search_us = 0;
    double arr_insert_us = 0, arr_search_us = 0;

    {
        lab::BSTDictionary<std::string, int> dict;
        auto start = high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            dict.Add(data[i], i);
        }
        auto end = high_resolution_clock::now();
        bst_insert_us = duration<double, std::micro>(end - start).count();

        start = high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            dict.ContainsKey(data[i]);
        }
        end = high_resolution_clock::now();
        bst_search_us = duration<double, std::micro>(end - start).count();
    }

    {
        lab::SortedArrayDictionary<std::string, int> dict;
        auto start = high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            dict.Add(data[i], i);
        }
        auto end = high_resolution_clock::now();
        arr_insert_us = duration<double, std::micro>(end - start).count();

        start = high_resolution_clock::now();
        for (int i = 0; i < N; ++i) {
            dict.ContainsKey(data[i]);
        }
        end = high_resolution_clock::now();
        arr_search_us = duration<double, std::micro>(end - start).count();
    }

    std::cout << "  BST Insert: " << bst_insert_us << " us, Search: " << bst_search_us << " us\n";
    std::cout << "  Arr Insert: " << arr_insert_us << " us, Search: " << arr_search_us << " us\n";

    csv << N << "," 
        << bst_insert_us << "," << bst_search_us << "," 
        << arr_insert_us << "," << arr_search_us << "\n";
}

int main() {
    std::ofstream csv("../results/tables/bench.csv");
    if (!csv.is_open()) {
        std::cerr << "Cannot open results/tables/bench.csv\n";
        return 1;
    }

    csv << "N,BST_Insert,BST_Search,Array_Insert,Array_Search\n";

    std::vector<int> sizes = {100, 1000, 10000};
    
    for (int N : sizes) {
        runBench(N, csv);
    }

    csv.close();
    std::cout << "Results saved to ../results/tables/bench.csv\n";
    return 0;
}