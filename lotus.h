#ifndef LOTUS_H
#define LOTUS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32
#define LOTUS_EXPORT __declspec(dllexport)
#define LOTUS_CALL __cdecl
#else
#define LOTUS_EXPORT __attribute__((visibility("default")))
#define LOTUS_CALL
#endif

#define LOTUS_COUNT(...) (sizeof((NativeType[]){__VA_ARGS__}) / sizeof(NativeType))

#define LOTUS_FUNCTION(function, return_type, ...)                      \
    reg(&(LotusFunctionInfo){.name = #function,                         \
                             .returnType = return_type,                 \
                             .argc = LOTUS_COUNT(__VA_ARGS__),          \
                             .args = (const NativeType[]){__VA_ARGS__}, \
                             .variadic = false,                         \
                             .fn = function})

#define LOTUS_VARIADIC(function, return_type, ...)                      \
    reg(&(LotusFunctionInfo){.name = #function,                         \
                             .returnType = return_type,                 \
                             .argc = LOTUS_COUNT(__VA_ARGS__),          \
                             .args = (const NativeType[]){__VA_ARGS__}, \
                             .variadic = true,                          \
                             .fn = function})

#define LOTUS_NATIVE_LIBRARY LOTUS_EXPORT void LOTUS_CALL lotusRegister(RegisterFunction reg)

typedef struct {
    size_t length;
    char *data;
    size_t references; // Zero marks static string literals
} LotusString;

// Native arguments are borrowed; memory results transfer one owned reference
typedef enum {
    LOTUS_I32,
    LOTUS_I64,
    LOTUS_F32,
    LOTUS_F64,
    LOTUS_BOOL,
    LOTUS_STRING,
    LOTUS_VOID,
    LOTUS_ANY,
    LOTUS_FUNCTION,
    LOTUS_UNKNOWN,
    LOTUS_I32_ARRAY,
    LOTUS_I64_ARRAY,
    LOTUS_F32_ARRAY,
    LOTUS_F64_ARRAY,
    LOTUS_BOOL_ARRAY,
    LOTUS_STRING_ARRAY,
    LOTUS_ARRAY
} NativeType;

// LOTUS_ANY arguments borrow a const LotusValue pointer for the duration of the call
typedef struct {
    NativeType type;

    union {
        int64_t i64;
        double f64;
        void *ptr;
    } value;
} LotusValue;

typedef struct {
    const char *name;
    bool variadic;
    NativeType returnType;
    int argc;
    const NativeType *args;
    void *fn;
} LotusFunctionInfo;

typedef void(LOTUS_CALL *RegisterFunction)(const LotusFunctionInfo *info);

#endif
