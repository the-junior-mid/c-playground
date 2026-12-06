#include <stdio.h>
#include <assert.h>
#include "String.h"
#include "test.h"


void * get_vec_slot(const vector *v, size_t index) {
    return (unsigned char *)v->items + (index * v->elem_size);
}

int test_string_new() {
    char *str = "Hello, World!\n";
    String s = string_new(str);
    ASSERT_MSG(string_len(&s) == get_str_len(str), "expected 14, found %lu", string_len(&s));

    for (size_t i = 0; i < string_len(&s); i++) {
        char *c = get_vec_slot(&s.v, i);
        ASSERT_MSG(*c == str[i], "expected '%c' at index %lu, found '%c'", str[i], i, *c);
    }

    string_destroy(&s);

    return 0;
}

int test_string_null() {
    char *str = "";
    String s = string_new(str);
    assert(string_len(&s) == get_str_len(str));

    for (size_t i = 0; i < string_len(&s); i++) {
        char *c = get_vec_slot(&s.v, i);
        ASSERT_MSG(*c == str[i], "expected '%c' at index %lu, found '%c'", str[i], i, *c);
    }

    string_destroy(&s);

    return 0;
}

int test_string_push_str() {
    char *str = "";
    String s = string_new(str);
    assert(string_len(&s) == 0);

    char *str_ext = "The quick brown fox jumps over the lazy dog!?\n";

    assert(string_push_str(&s, str_ext) == 0);
    assert(string_len(&s) == get_str_len(str_ext));

    for (size_t i = 0; i < string_len(&s); i++) {
        char *c = get_vec_slot(&s.v, i);
        ASSERT_MSG(*c == str_ext[i], "expected '%c' at index %lu, found '%c'", str_ext[i], i, *c);
    }

    string_destroy(&s);

    return 0;
}

int test_string_push() {
    char *str = "The quick brown fox jumps over the lazy dog!?\n";
    String s = string_new(str);
    assert(string_len(&s) == get_str_len(str));

    for (size_t i = 0; i < string_len(&s); i++) {
        char *c = get_vec_slot(&s.v, i);
        ASSERT_MSG(*c == str[i], "expected '%c' at index %lu, found '%c'", str[i], i, *c);
    }

    char str_ext = 'Y';

    assert(string_push(&s, str_ext) == 0);
    assert(string_len(&s) == get_str_len(str) + 1);

    char *new_str = "The quick brown fox jumps over the lazy dog!?\nY";
    for (size_t i = 0; i < string_len(&s); i++) {
        char *c = get_vec_slot(&s.v, i);
        ASSERT_MSG(*c == new_str[i], "expected '%c' at index %lu, found '%c'", new_str[i], i, *c);
    }

    string_destroy(&s);

    return 0;
}

int test_string_pop() {
    char *str = "The quick brown fox jumps over the lazy dog!?\n";
    String s = string_new(str);
    assert(string_len(&s) == get_str_len(str));
    for (size_t i = 0; i < string_len(&s); i++) {
        char *c = get_vec_slot(&s.v, i);
        ASSERT_MSG(*c == str[i], "expected '%c' at index %lu, found '%c'", str[i], i, *c);
    }

    size_t len = get_str_len(str);
    for (size_t i = 0; i < len; i++) {
        char out;
        assert(string_pop(&s, &out) == 0);
        assert(string_len(&s) == (len - 1) - i);
        char c = str[(len - 1) - i];
        ASSERT_MSG(out == c, "expected '%c' at index %lu, found '%c'", c, i, out);
    }
    ASSERT_MSG(str[len - 1] == '\n', "the original str was mutated");
    
    string_destroy(&s);

    return 0;
}

int test_string_remove() {
    char *str = "The quick brown fox jumps over the lazy dog!?\n";
    String s = string_new(str);
    assert(string_len(&s) == get_str_len(str));
    for (size_t i = 0; i < string_len(&s); i++) {
        char *c = get_vec_slot(&s.v, i);
        ASSERT_MSG(*c == str[i], "expected '%c' at index %lu, found '%c'", str[i], i, *c);
    }

    size_t len = get_str_len(str);
    for (size_t i = 0; i < len; i++) {
        char out;
        assert(string_remove(&s, 0, &out) == 0);
        assert(string_len(&s) == (len - 1) - i);
        char c = str[i];
        ASSERT_MSG(out == c, "expected '%c' at index %lu, found '%c'", c, i, out);
    }
    ASSERT_MSG(str[0] == 'T', "the original str was mutated");

    string_destroy(&s);

    return 0;
}

int test_string_insert() {
    char *str = "The quick brown fox jumps over the lazy dog!?\n";
    String s = string_new(str);
    assert(string_len(&s) == get_str_len(str));
    for (size_t i = 0; i < string_len(&s); i++) {
        char *c = get_vec_slot(&s.v, i);
        ASSERT_MSG(*c == str[i], "expected '%c' at index %lu, found '%c'", str[i], i, *c);
    }

    char c_a = 'A';
    char *str_a = "The quickA brown fox jumps over the lazy dog!?\n";
    assert(string_insert(&s, 9, c_a) == 0);
    for (size_t i = 0; i < s.v.len; i++) {
        char c = *(char *)get_vec_slot(&s.v, i);
        ASSERT_MSG(c == str_a[i], "expected '%c' at index %lu, found '%c'", str_a[i], i, c);
    }

    string_destroy(&s);

    return 0;
}

int test_string_insert_str() {
    char *str1 = "The quick brown fox and then dies\n";
    char *str2 = " jumps over the lazy dog!?\n";
    String s = string_new(str1);
    assert(string_len(&s) == get_str_len(str1));

    char *str3 = "The quick brown fox jumps over the lazy dog!?\n and then dies\n";
    assert(string_insert_str(&s, 19, str2) == 0);
    for (size_t i = 0; i < s.v.len; i++) {
        char c = *(char *)get_vec_slot(&s.v, i);
        ASSERT_MSG(c == str3[i], "expected '%c' at index %lu, found '%c'", str3[i], i, c);
    }

    string_destroy(&s);

    return 0;
}

int main()
{
    TEST_STATUS(test_string_new());
    TEST_STATUS(test_string_null());
    TEST_STATUS(test_string_push_str());
    TEST_STATUS(test_string_push());
    TEST_STATUS(test_string_pop());
    TEST_STATUS(test_string_remove());
    TEST_STATUS(test_string_insert());
    TEST_STATUS(test_string_insert_str());

    return 0;
}