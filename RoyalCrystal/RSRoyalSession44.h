#pragma once
#include <stdbool.h>
// Transport failures cannot extend a deadline or turn an invalid session valid.
static inline bool rs44_keep_session(bool wasValid, bool stillValid, bool activating, bool transportError, int status) {
    return wasValid && stillValid && !activating &&
        (transportError || status == 429 || (status >= 500 && status <= 599));
}
