#include <gtest/gtest.h>
#include "BST.h"
#include "ISet.h"
#include "IDictionary.h"
#include "TextIndex.h"
#include "Person.h"
#include "IndexBuilder.h"
#include "SortedArrayDictionary.h"

TEST(ISet, AddAndContains) {
    lab::ISet<int> set;
    set.Add(10);
    set.Add(20);
    set.Add(10);

    EXPECT_EQ(set.Size(), 2);
    EXPECT_TRUE(set.Contains(10));
    EXPECT_TRUE(set.Contains(20));
    EXPECT_FALSE(set.Contains(30));
}

TEST(ISet, Remove) {
    lab::ISet<int> set;
    set.Add(1);
    set.Add(2);
    
    set.Remove(1);
    
    EXPECT_EQ(set.Size(), 1);
    EXPECT_FALSE(set.Contains(1));
    EXPECT_TRUE(set.Contains(2));
}

TEST(IDictionary, AddAndGet) {
    lab::IDictionary<std::string, int> dict;
    dict.Add("apple", 1);
    dict.Add("banana", 2);

    EXPECT_EQ(dict.Size(), 2);
    EXPECT_TRUE(dict.ContainsKey("apple"));
    EXPECT_EQ(dict.Get("apple"), 1);
    EXPECT_EQ(dict.Get("banana"), 2);
}

TEST(IDictionary, GetThrowsOnMissing) {
    lab::IDictionary<std::string, int> dict;
    EXPECT_THROW(dict.Get("nonexistent"), std::out_of_range);
}

TEST(IDictionary, AddDuplicateKey) {
    lab::IDictionary<std::string, int> dict;
    dict.Add("key", 1);
    dict.Add("key", 2);
    
    EXPECT_EQ(dict.Size(), 1);
    EXPECT_EQ(dict.Get("key"), 1);
}

TEST(TextIndex, PageLogic) {
    std::string text = "1 22 333 4444 55555 6 77 888 9999 00000";
    auto index = lab::TextIndex::BuildIndex(text, 20);
    
    EXPECT_EQ(index.Get("1"), 1);
    EXPECT_EQ(index.Get("22"), 1);
    EXPECT_EQ(index.Get("333"), 1);
    EXPECT_EQ(index.Get("4444"), 2);
}

TEST(TextIndex, TenthPageLimit) {
    std::string text = "";
    for (int i = 0; i < 20; ++i) {
        text += std::string(1, 'a' + i) + " ";
    }
    
    auto index = lab::TextIndex::BuildIndex(text, 4);
    
    EXPECT_EQ(index.Get("a"), 1);
    EXPECT_EQ(index.Get("b"), 2); 
    EXPECT_EQ(index.Get("c"), 2);
    EXPECT_EQ(index.Get("d"), 3);
    
    EXPECT_GE(index.Get("s"), 10); 
    EXPECT_LE(index.Get("s"), 11);
}

TEST(TextIndex, EmptyText) {
    auto index = lab::TextIndex::BuildIndex("", 10);
    EXPECT_EQ(index.Size(), 0);
}

TEST(IndexBuilder, BuildIndex) {
    std::vector<lab::Person> people;
    people.emplace_back("Ivan", "Ivanov", 1990);
    people.emplace_back("Petr", "Ivanov", 1985);
    people.emplace_back("Anna", "Sidorova", 1995);
    people.emplace_back("Oleg", "Petrov", 2000);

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