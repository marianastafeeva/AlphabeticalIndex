#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <random>

#include "TextIndex.h"
#include "DynamicArray.h"

using namespace std::chrono;

// Те же правила разбиения на страницы, что в TextIndex::GetPageLimit
static int pageLimit(int pageNumber, int maxSize) {
    if (pageNumber == 1) return maxSize / 2;
    if (pageNumber % 10 == 0) return (maxSize * 3) / 4;
    return maxSize;
}

// Поиск БЕЗ индекса: проходим по всему тексту и считаем страницы
static std::vector<int> naiveSearch(const std::vector<std::string>& words,
                                    int pageSize, const std::string& query) {
    std::vector<int> pages;
    int currentPage = 1, currentLength = 0;
    for (const auto& w : words) {
        int len = (int)w.size();
        int needed = (currentLength == 0) ? len : len + 1;
        if (currentLength + needed > pageLimit(currentPage, pageSize)) {
            ++currentPage;
            currentLength = len;
        } else {
            currentLength += needed;
        }
        if (w == query && (pages.empty() || pages.back() != currentPage)) {
            pages.push_back(currentPage);
        }
    }
    return pages;
}

void runBench(int wordCount, int queryCount, int pageSize, std::ofstream& csv) {
    std::cout << "N = " << wordCount << ", queries = " << queryCount << "...\n";

    // Текст: словарь в 10 раз меньше длины текста, слова повторяются, как в реальном тексте
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(1, std::max(1, wordCount / 10));
    std::vector<std::string> words;
    std::string text;
    for (int i = 0; i < wordCount; ++i) {
        words.push_back("word" + std::to_string(dist(rng)));
        if (i) text += ' ';
        text += words.back();
    }

    // Запросы: половина есть в тексте, половина нет
    std::vector<std::string> queries;
    for (int i = 0; i < queryCount; ++i) {
        if (i % 2 == 0) queries.push_back(words[rng() % words.size()]);
        else            queries.push_back("missing" + std::to_string(i));
    }

    volatile std::size_t sink = 0; // чтобы компилятор не выкинул поиск

    // ---- Построение индекса ----
    auto t0 = steady_clock::now();
    auto index = lab::TextIndex::BuildIndex(text, pageSize);
    auto t1 = steady_clock::now();
    double build_us = duration<double, std::micro>(t1 - t0).count();

    // ---- Поиск через индекс ----
    t0 = steady_clock::now();
    for (const auto& q : queries) {
        if (index.ContainsKey(q)) {
            auto pages = index.Get(q);
            sink = sink + pages.size();
        }
    }
    t1 = steady_clock::now();
    double index_total_us = duration<double, std::micro>(t1 - t0).count();

    // ---- Поиск без индекса ----
    t0 = steady_clock::now();
    for (const auto& q : queries) {
        sink = sink + naiveSearch(words, pageSize, q).size();
    }
    t1 = steady_clock::now();
    double naive_total_us = duration<double, std::micro>(t1 - t0).count();

    double index_per_q = index_total_us / queryCount;
    double naive_per_q = naive_total_us / queryCount;
    double breakeven = build_us / (naive_per_q - index_per_q);

    std::cout << "  Build index:        " << build_us << " us\n";
    std::cout << "  Search w/o index:   " << naive_per_q << " us/query\n";
    std::cout << "  Search with index:  " << index_per_q << " us/query\n";
    std::cout << "  Speedup:            x" << naive_per_q / index_per_q << "\n";
    std::cout << "  Break-even after:   " << breakeven << " queries\n";

    csv << wordCount << "," << queryCount << "," << build_us << ","
        << naive_per_q << "," << index_per_q << ","
        << naive_per_q / index_per_q << "," << breakeven << "\n";
}

int main() {
    std::ofstream csv("../results/tables/index_vs_scan.csv");
    if (!csv.is_open()) {
        std::cerr << "Cannot open ../results/tables/index_vs_scan.csv\n";
        return 1;
    }
    csv << "N,Queries,Build_us,Naive_per_query_us,Index_per_query_us,Speedup,Breakeven_queries\n";

    for (int n : {1000, 10000, 100000}) {
        runBench(n, 1000, 200, csv);
    }
    std::cout << "Saved to ../results/tables/index_vs_scan.csv\n";
    return 0;
}