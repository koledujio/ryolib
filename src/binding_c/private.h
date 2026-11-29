#ifndef RYOLIBC_BINDING_PRIVATE_H
#define RYOLIBC_BINDING_PRIVATE_H

#include "ryolib/debug.h"

#include <exception>

#define RYO_C_REQUIRE(condition, result)                                         \
    if (!(condition)) {                                                           \
        ryo::error_set("Invalid C bridge argument: %s", #condition);              \
        return result;                                                            \
    }

#define RYO_C_REQUIRE_VOID(condition)                                            \
    if (!(condition)) {                                                           \
        ryo::error_set("Invalid C bridge argument: %s", #condition);              \
        return;                                                                   \
    }

#define RYO_C_TRY try {
#define RYO_C_CATCH(result)                                                      \
    } catch (const std::exception& e) {                                          \
        ryo::error_set("C bridge exception: %s", e.what());                      \
        return result;                                                           \
    } catch (...) {                                                              \
        ryo::error_set("C bridge exception");                                    \
        return result;                                                           \
    }

#define RYO_C_CATCH_VOID                                                         \
    } catch (const std::exception& e) {                                          \
        ryo::error_set("C bridge exception: %s", e.what());                      \
    } catch (...) {                                                              \
        ryo::error_set("C bridge exception");                                    \
    }

#endif // RYOLIBC_BINDING_PRIVATE_H
