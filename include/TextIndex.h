#pragma once

#include "BSTDictionary.h"
#include "DynamicArray.h"
#include "BSTSet.h"
#include <string>
#include <sstream>

namespace lab {

class TextIndex {
private:
    static DynamicArray<std::string> SplitIntoWords(const std::string& text) {
        DynamicArray<std::string> words;
        std::stringstream ss(text);
        std::string word;
        while (ss >> word) {
            words.push_back(word);
        }
        return words;
    }

    static int GetPageLimit(int pageNumber, int maxSize) {
        if (pageNumber == 1) {
            return maxSize / 2;
        }
        if (pageNumber % 10 == 0) {
            return (maxSize * 3) / 4;
        }
        return maxSize;
    }

public:
    static BSTDictionary<std::string, DynamicArray<int>> BuildIndex(const std::string& text, int pageSize) {
        BSTDictionary<std::string, DynamicArray<int>> index;
        DynamicArray<std::string> words = SplitIntoWords(text);

        int currentPage = 1;
        int currentLength = 0;

        for (std::size_t i = 0; i < words.size(); ++i) {
            const std::string& word = words[i];

            int wordLength = word.length();
            int neededLength = (currentLength == 0) ? wordLength : (wordLength + 1);
            int limit = GetPageLimit(currentPage, pageSize);

            if (currentLength + neededLength > limit) {
                currentPage++;
                currentLength = wordLength;
            } else {
                currentLength += neededLength;
            }

            DynamicArray<int> pages;
            if (index.ContainsKey(word)) {
                pages = index.Get(word);
            }

            if (pages.empty() || pages[pages.size() - 1] != currentPage) {
                pages.push_back(currentPage);
                index.Remove(word);
                index.Add(word, pages);
            }
        }

        return index;
    }

    static BSTSet<std::string> GetUniqueWords(const std::string& text) {
        BSTSet<std::string> uniqueWords;
        DynamicArray<std::string> words = SplitIntoWords(text);

        for (std::size_t i = 0; i < words.size(); ++i) {
            uniqueWords.Add(words[i]);
        }

        return uniqueWords;
    }
};

}