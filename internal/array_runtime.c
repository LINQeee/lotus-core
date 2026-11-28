#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#include "../lotus.h"
#include "array_runtime.h"
#include "string_runtime.h"

static size_t elementSize(NativeType type) {
    switch (type) {
        case LOTUS_I32: return sizeof(int32_t);
        case LOTUS_I64: return sizeof(int64_t);
        case LOTUS_F32: return sizeof(float);
        case LOTUS_F64: return sizeof(double);
        case LOTUS_BOOL: return sizeof(bool);
        case LOTUS_STRING: return sizeof(LotusString *);
        default: fprintf(stderr, "Invalid array element type\n"); exit(1);
    }
}

LotusArray *_arrayCreate(int32_t length, int32_t elementType) {
    size_t stride = elementSize(elementType);
    if (length < 0 || (size_t)length > (SIZE_MAX - sizeof(LotusArray)) / stride) {
        fprintf(stderr, "Array size must be nonnegative and fit in memory\n");
        exit(1);
    }
    size_t bytes = sizeof(LotusArray) + (size_t)length * stride;
    LotusArray *array = malloc(bytes);
    if (!array) {
        fprintf(stderr, "Cannot allocate array of length %d\n", length);
        exit(1);
    }
    memset(array, 0, bytes);
    array->references = 1;
    array->length = length;
    array->elementType = elementType;
    if (elementType == LOTUS_STRING) {
        static LotusString empty = {0, "", 0};
        for (int32_t i = 0; i < length; i++) ((LotusString **)array->data)[i] = &empty;
    }
    return array;
}

void *_arrayAt(LotusArray *array, int32_t index) {
    if (index < 0 || index >= array->length) {
        fprintf(stderr, "Array index %d out of bounds for length %d\n", index, array->length);
        exit(1);
    }
    return array->data + (size_t)index * elementSize(array->elementType);
}

int32_t _arrayLength(const LotusArray *array) {
    return array->length;
}
void _arrayRetain(LotusArray *array) {
    array->references++;
}
void _arrayRelease(LotusArray *array) {
    if (--array->references) return;
    if (array->elementType == LOTUS_STRING)
        for (int32_t i = 0; i < array->length; i++) _stringRelease(((LotusString **)array->data)[i]);
    free(array);
}
