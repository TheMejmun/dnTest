//
// Created by Sam on 2024-03-23.
//

#ifndef DN_TEST_H
#define DN_TEST_H

#include <cstdio>
#if __has_include("dnLog/logger.h")
    #include "dnLog/logger.h"
    #define DN_TEST_USE_LOGGER
#else
    #include <iostream>
#endif
#include <functional>
#include <mutex>
#include <iostream>

// Use dnLog if available, otherwise manually unpack and print
template<typename... ARGS>
static void log(ARGS &&... args){
#ifdef DN_TEST_USE_LOGGER
    dn::log::i("\tError:", message);
#else
    ((std::cout << args << " "), ...);
    std::cout << std::endl;
#endif
}

extern int testCounter;
extern int testCaseCounter;
extern int errorCounter;
extern std::mutex TQM;
extern std::vector<std::function<void()>> TQ;

// https://stackoverflow.com/questions/13923425/c-preprocessor-concatenation-with-variable

#define TEST_REGISTRY \
    int testCounter = 0; \
    int testCaseCounter = 0; \
    int errorCounter = 0; \
    std::mutex TQM{}; \
    std::vector<std::function<void()>> TQ{};

#define STATIC(name) \
    static void name(); \
    static int _##name##_var = (name(), 0) ; \
    static void name()

#define REGISTER(unit_name) \
    static void _register_##unit_name##_body(const char *UNIT_NAME); \
    STATIC(_register_##unit_name) { \
        const char* UNIT_NAME = #unit_name; \
        std::lock_guard<std::mutex> GUARD{TQM}; \
        _register_##unit_name##_body(UNIT_NAME); \
    } \
    static void _register_##unit_name##_body(const char *UNIT_NAME)

#define TEST(test_name) \
    TQ.emplace_back([=](){ log(UNIT_NAME, "\b:", #test_name); ++testCounter; }); \
    TQ.emplace_back([](){}); \
    TQ[TQ.size() - 1] = [=]()

static void expect(bool boolean, const char *message) {
    ++testCaseCounter;
    if (!boolean) {
        ++errorCounter;
        log("\tError:", message);
    }
}

#endif //DN_TEST_H
