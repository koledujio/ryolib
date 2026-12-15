#ifndef RYOLIBC_BINDING_PRIVATE_H
#define RYOLIBC_BINDING_PRIVATE_H

#include "ryolib/debug/error.h"

#include <exception>

#define RYO_C_REQUIRE(condition, result)                                         \
    if (!(condition)) {                                                           \
        ryo::errorSet("Invalid C bridge argument: %s", #condition);              \
        return result;                                                            \
    }

#define RYO_C_REQUIRE_VOID(condition)                                            \
    if (!(condition)) {                                                           \
        ryo::errorSet("Invalid C bridge argument: %s", #condition);              \
        return;                                                                   \
    }

#define RYO_C_TRY try {
#define RYO_C_CATCH(result)                                                      \
    } catch (const std::exception& e) {                                          \
        ryo::errorSet("C bridge exception: %s", e.what());                      \
        return result;                                                           \
    } catch (...) {                                                              \
        ryo::errorSet("C bridge exception");                                    \
        return result;                                                           \
    }

#define RYO_C_CATCH_VOID                                                         \
    } catch (const std::exception& e) {                                          \
        ryo::errorSet("C bridge exception: %s", e.what());                      \
    } catch (...) {                                                              \
        ryo::errorSet("C bridge exception");                                    \
    }

#endif // RYOLIBC_BINDING_PRIVATE_H
