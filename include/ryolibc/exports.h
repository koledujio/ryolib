#ifndef RYOLIBC_EXPORTS_H
#define RYOLIBC_EXPORTS_H

#if defined (RYOLIBC_STATIC)
    #define RYOLIBC_API
#elif defined(__vita__) || defined(__PSP2__) || defined(RYO_VITA)
    #define RYOLIBC_API
#elif defined(_WIN32) || defined(__CYGWIN__)
    #if defined(RYOLIBC_BUILD)
        #define RYOLIBC_API __declspec(dllexport)
    #else
        #define RYOLIBC_API __declspec(dllimport)
    #endif
#elif defined(__APPLE__) || defined(__ELF__)
    #define RYOLIBC_API __attribute__((visibility("default")))
#else
    #define RYOLIBC_API
#endif

typedef int RYBOOL;
#define RYTRUE  1
#define RYFALSE 0

#endif // RYOLIBC_EXPORTS_H