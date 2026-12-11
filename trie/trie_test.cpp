#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "trie.h"

TEST_CASE("Trie: empty trie") {
    Trie bor;


    for (int i = 0; i < 26; i++) {
        CHECK(!bor.find_string(std::string(1, char(i+'a'))));
    }
}

TEST_CASE("Trie: one char test") {
    Trie bor;

    bor.add_string("z");


    for (int i = 0; i < 25; i++) {
        CHECK(!bor.find_string(std::string(1, char(i+'a'))));
    }
    CHECK(bor.find_string(std::string(1, char(25+'a'))));
}

TEST_CASE("Trie: find strings in text") {
    Trie bor;

    std::vector<std::string> text(1000);

    for (int i = 0; i < 1000; i++) {
        text[i] = std::string(10 * i, char('a'+(i * i)% 26));
        bor.add_string(text[i]);
    }

    for (int j = 0; j < 1000; j++) {
        std::string s;
        if (j % 2) {
            s = text[j];
            CHECK(bor.find_string(s));
        } else {
            s = "A";
            CHECK(!bor.find_string(s));
        }  
    }
}