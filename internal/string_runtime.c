#include "../lotus.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>

#include "string_runtime.h"
#include "../utils/string_utils.h"

void _stringRetain(LotusString *str) {
    if (str->references) str->references++;
}

void _stringRelease(LotusString *str) {
    // don't release static strings
    if (!str->references) return;
    if (--str->references) return;
    free(str->data);
    free(str);
}

bool _stringEquals(const LotusString *left, const LotusString *right) {
    return left->length == right->length && memcmp(left->data, right->data, left->length) == 0;
}

LotusString *_concat(LotusString *str1, LotusString *str2) {
    if (str2->length >= SIZE_MAX - str1->length) {
        fprintf(stderr, "String is too long\n");
        exit(EXIT_FAILURE);
    }
    LotusString *result = lotusStringCreate(str1->length + str2->length);
    char *data = result->data;

    memcpy(data, str1->data, str1->length);
    memcpy(data + str1->length, str2->data, str2->length);

    data[result->length] = '\0';
    result->data = data;
    return result;
}

LotusString *_concatOwned(LotusString *left, LotusString *right) {
    if (!right->length) {
        _stringRelease(right);
        return left;
    }
    if (!left->length) {
        _stringRelease(left);
        return right;
    }
    if (right->length >= SIZE_MAX - left->length) {
        fprintf(stderr, "String is too long\n");
        exit(EXIT_FAILURE);
    }
    if (left->references == 1) {
        size_t length = left->length + right->length;
        char *data = realloc(left->data, length + 1);
        if (!data) {
            fprintf(stderr, "Cannot grow string\n");
            exit(EXIT_FAILURE);
        }
        memcpy(data + left->length, right->data, right->length);
        data[length] = '\0';
        left->data = data;
        left->length = length;
        _stringRelease(right);
        return left;
    }
    LotusString *result = _concat(left, right);
    _stringRelease(left);
    _stringRelease(right);
    return result;
}
