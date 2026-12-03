#include <gtest/gtest.h>
#include "BST.h"
#include "BSTSet.h"
#include "BSTDictionary.h"
#include "TextIndex.h"
#include "Person.h"
#include "IndexBuilder.h"
#include "SortedArrayDictionary.h"
#include "DynamicArray.h"
#include <string>

TEST(ISet, AddAndContains) {
    lab::BSTSet<int> set;
    set.Add(10);
    set.Add(20);
    set.Add(10);

    EXPECT_EQ(set.Size(), 2);
    EXPECT_TRUE(set.Contains(10));
    EXPECT_TRUE(set.Contains(20));
    EXPECT_FALSE(set.Contains(30));
}

TEST(ISet, Remove) {
    lab::BSTSet<int> set;
    set.Add(1);
    set.Add(2);
    
    set.Remove(1);
    
    EXPECT_EQ(set.Size(), 1);
    EXPECT_FALSE(set.Contains(1));
    EXPECT_TRUE(set.Contains(2));
}

TEST(IDictionary, AddAndGet) {
    lab::BSTDictionary<std::string, int> dict;
    dict.Add("apple", 1);
    dict.Add("banana", 2);

    EXPECT_EQ(dict.Size(), 2);
    EXPECT_TRUE(dict.ContainsKey("apple"));
    EXPECT_EQ(dict.Get("apple"), 1);
    EXPECT_EQ(dict.Get("banana"), 2);
}

TEST(IDictionary, GetThrowsOnMissing) {
    lab::BSTDictionary<std::string, int> dict;
    EXPECT_THROW(dict.Get("nonexistent"), std::out_of_range);
}

TEST(IDictionary, AddDuplicateKey) {
    lab::BSTDictionary<std::string, int> dict;
    dict.Add("key", 1);
    dict.Add("key", 2);
    
    EXPECT_EQ(dict.Size(), 1);
    EXPECT_EQ(dict.Get("key"), 1);
}

TEST(TextIndex, PageLogic) {
    std::string text = "1 22 333 4444 55555 6 77 888 9999 00000";
    auto index = lab::TextIndex::BuildIndex(text, 20);
    
    auto pages1 = index.Get("1");
    EXPECT_EQ(pages1.size(), 1);
    EXPECT_EQ(pages1[0], 1);
    
    auto pages4444 = index.Get("4444");
    EXPECT_EQ(pages4444.size(), 1);
    EXPECT_EQ(pages4444[0], 2);
}

TEST(TextIndex, MultiplePages) {
    std::string text = "apple banana apple";
    auto index = lab::TextIndex::BuildIndex(text, 10);
    
    auto pages = index.Get("apple");
    EXPECT_EQ(pages.size(), 2);
    EXPECT_EQ(pages[0], 1);
    EXPECT_EQ(pages[1], 3);
}

TEST(TextIndex, TenthPageLimit) {
    std::string text = "";
    for (int i = 0; i < 20; ++i) {
        text += std::string(1, 'a' + i) + " ";
    }
    
    auto index = lab::TextIndex::BuildIndex(text, 4);
    
    auto pagesA = index.Get("a");
    EXPECT_EQ(pagesA[0], 1);
    
    auto pagesB = index.Get("b");
    EXPECT_EQ(pagesB[0], 2); 
    
    auto pagesC = index.Get("c");
    EXPECT_EQ(pagesC[0], 2);
    
    auto pagesD = index.Get("d");
    EXPECT_EQ(pagesD[0], 3);
    
    auto pagesS = index.Get("s");
    EXPECT_GE(pagesS[0], 10); 
    EXPECT_LE(pagesS[0], 11);
}

TEST(TextIndex, EmptyText) {
    auto index = lab::TextIndex::BuildIndex("", 10);
    EXPECT_EQ(index.Size(), 0);
}

TEST(IndexBuilder, BuildIndex) {
    lab::DynamicArray<lab::Person> people;
    people.push_back(lab::Person("Ivan", "Ivanov", 1990));
    people.push_back(lab::Person("Petr", "Ivanov", 1985));
    people.push_back(lab::Person("Anna", "Sidorova", 1995));
    people.push_back(lab::Person("Oleg", "Petrov", 2000));

    auto index = lab::IndexBuilder::BuildLastNameIndex(people);

    EXPECT_EQ(index.Size(), 3);

    auto ivanovs = index.Get("Ivanov");
    EXPECT_EQ(ivanovs.size(), 2);

    auto sidorovs = index.Get("Sidorova");
    EXPECT_EQ(sidorovs.size(), 1);
    EXPECT_EQ(sidorovs[0]->GetFirstName(), "Anna");
}

TEST(SortedArrayDictionary, AddAndGet) {
    lab::SortedArrayDictionary<std::string, int> dict;
    dict.Add("apple", 1);
    dict.Add("banana", 2);
    dict.Add("cherry", 3);

    EXPECT_EQ(dict.Size(), 3);
    EXPECT_TRUE(dict.ContainsKey("banana"));
    EXPECT_EQ(dict.Get("cherry"), 3);
}

TEST(SortedArrayDictionary, Overwrite) {
    lab::SortedArrayDictionary<std::string, int> dict;
    dict.Add("apple", 1);
    dict.Add("apple", 99);

    EXPECT_EQ(dict.Size(), 1);
    EXPECT_EQ(dict.Get("apple"), 99);
}

TEST(SortedArrayDictionary, GetThrowsOnMissing) {
    lab::SortedArrayDictionary<std::string, int> dict;
    EXPECT_THROW(dict.Get("missing"), std::out_of_range);
}

TEST(SortedArrayDictionary, Remove) {
    lab::SortedArrayDictionary<std::string, int> dict;
    dict.Add("a", 1);
    dict.Add("b", 2);
    dict.Add("c", 3);

    dict.Remove("b");

    EXPECT_EQ(dict.Size(), 2);
    EXPECT_FALSE(dict.ContainsKey("b"));
    EXPECT_TRUE(dict.ContainsKey("a"));
    EXPECT_TRUE(dict.ContainsKey("c"));
}