
#include "dnTest/test.h"

TEST_REGISTRY

int main() {
    log(true, false, false, false);

    for (auto &test: TQ) {
        test();
    }

    log(errorCounter, "/", testCaseCounter, "test cases failed in", testCounter, "tests");

#ifdef DN_TEST_USE_LOGGER
    dn::log::flush();
#endif

    return 0;
}
