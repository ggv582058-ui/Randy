#include "RSRoyalSession44.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    assert(rs44_keep_session(true, true, false, true, 0));
    assert(rs44_keep_session(true, true, false, false, 429));
    assert(rs44_keep_session(true, true, false, false, 503));
    const int rejected[] = {200, 400, 401, 403, 409, 600};
    for (unsigned i = 0; i < sizeof rejected / sizeof *rejected; i++)
        assert(!rs44_keep_session(true, true, false, false, rejected[i]));
    assert(!rs44_keep_session(false, true, false, true, 0));
    assert(!rs44_keep_session(true, false, false, true, 0));
    assert(!rs44_keep_session(true, true, true, true, 0));
    puts("PASS session recovery: transport only; no expiry, activation or authorization bypass");
}
