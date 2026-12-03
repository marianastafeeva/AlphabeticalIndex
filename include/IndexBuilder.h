#pragma once

#include "BSTDictionary.h"
#include "Person.h"
#include "DynamicArray.h"

namespace lab {

class IndexBuilder {
public:
    static BSTDictionary<std::string, DynamicArray<Person*>> BuildLastNameIndex(DynamicArray<Person>& people) {
        BSTDictionary<std::string, DynamicArray<Person*>> index;

        for (std::size_t i = 0; i < people.size(); ++i) {
            const Person& person = people[i];
            std::string key = person.GetLastName();
            
            DynamicArray<Person*> list;
            if (index.ContainsKey(key)) {
                list = index.Get(key);
            }
            list.push_back(&people[i]);
            
            index.Remove(key);
            index.Add(key, list);
        }

        return index;
    }
};

}