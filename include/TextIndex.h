#pragma once

#include "IDictionary.h"
#include "ISet.h"
#include <string>
#include <vector>
#include <sstream>

namespace lab {

class TextIndex {
private:
    static std::vector<std::string> SplitIntoWords(const std::string& text) {
        std::vector<std::string> words;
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
    static IDictionary<std::string, int> BuildIndex(const std::string& text, int pageSize) {
        IDictionary<std::string, int> index;
        std::vector<std::string> words = SplitIntoWords(text);
        
        int currentPage = 1;
        int currentLength = 0;

        for (const auto& word : words) {
            int wordLength = word.length();
            int neededLength = (currentLength == 0) ? wordLength : (wordLength + 1);
            int limit = GetPageLimit(currentPage, pageSize);

            if (currentLength + neededLength > limit) {
                currentPage++;
                currentLength = wordLength;
            } else {
                currentLength += neededLength;
            }

            if (!index.ContainsKey(word)) {
                index.Add(word, currentPage);
            }
        }

        return index;
    }
};

}