#pragma once

#include "Person.h"
#include "IDictionary.h"
#include <vector>
#include <string>

namespace lab {

class IndexBuilder {
public:
    static IDictionary<std::string, std::vector<Person*>> BuildLastNameIndex(std::vector<Person>& people) {
        IDictionary<std::string, std::vector<Person*>> index;

        for (auto& person : people) {
            std::string key = person.GetLastName();
            std::vector<Person*> list;
            
            if (index.ContainsKey(key)) {
                list = index.Get(key);
            }
            list.push_back(&person);
            
            index.Remove(key);
            index.Add(key, list);
        }

        return index;
    }
};

}