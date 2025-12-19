
#include "dnTest/test.h"

TEST_REGISTRY

int main() {
#ifdef DNTEST_USE_LOGGER
    dn::log::init(true, false, false, false);
#endif

    for (auto &test: TQ) {
        test();
    }

    log(errorCounter, "/", testCaseCounter, "test cases failed in", testCounter, "tests");

#ifdef DNTEST_USE_LOGGER
    dn::log::flush();
#endif

    return 0;
}
