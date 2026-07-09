/*
** EPITECH PROJECT, 2025
** miniLibC
** File description:
** test
*/

#include <stdio.h>
#include <string.h>
#include <dlfcn.h>

typedef struct {
    int id;
    double value;
    char name[16];
} Data;

void *load_function(void *handle, const char *func_name)
{
    void *func_ptr = dlsym(handle, func_name);
    if (!func_ptr) {
        printf("Error: %s not found\n", func_name);
    }
    return func_ptr;
}

int test_strlen(void *my_handle, void *libc_handle)
{
    size_t (*my_strlen)(const char *) = (size_t (*)(const char *))load_function(my_handle, "strlen");
    size_t (*real_strlen)(const char *) = (size_t (*)(const char *))load_function(libc_handle, "strlen");

    if (my_strlen == real_strlen)
    {
        printf("Error: same pointers values on strlen\n");
        return 1;
    }

    const char *str = "Hello, Assembly!";

    if (my_strlen(str) == real_strlen(str))
        return 0;
    printf("Error on strlen\n");
    return 1;
}

int test_strchr(void *my_handle, void *libc_handle)
{
    char *(*my_strchr)(const char *, int) = (char *(*)(const char *, int))load_function(my_handle, "strchr");
    char *(*real_strchr)(const char *, int) = (char *(*)(const char *, int))load_function(libc_handle, "strchr");

    if (my_strchr == real_strchr)
    {
        printf("Error: same pointers values on strchr\n");
        return 1;
    }

    const char *str = "Hello, Assembly!";

    if (strcmp(my_strchr(str, 'A'), real_strchr(str, 'A')) == 0)
        return 0;
    printf("Error on strchr\n");
    return 1;
}

int test_strrchr(void *my_handle, void *libc_handle)
{
    char *(*my_strrchr)(const char *, int) = (char *(*)(const char *, int))load_function(my_handle, "strrchr");
    char *(*real_strrchr)(const char *, int) = (char *(*)(const char *, int))load_function(libc_handle, "strrchr");

    if (my_strrchr == real_strrchr)
    {
        printf("Error: same pointers values on strrchr\n");
        return 1;
    }

    const char *str = "Hello, Assembly!";

    if ((strcmp(my_strrchr(str, 'l'), real_strrchr(str, 'l')) == 0)
    && ((my_strrchr(str, 'k') == NULL) && (real_strrchr(str, 'k') == NULL))
    && (strcmp(my_strrchr(str, NULL), (real_strrchr(str, NULL))) == 0))
        return 0;
    printf("Error on strrchr\n");
    return 1;
}

int test_memset(void *my_handle, void *libc_handle)
{
    void *(*my_memset)(void *, int, size_t) = (void *(*)(void *, int, size_t))load_function(my_handle, "memset");
    void *(*real_memset)(void *, int, size_t) = (void *(*)(void *, int, size_t))load_function(libc_handle, "memset");

    if (my_memset == real_memset)
    {
        printf("Error: same pointers values on memset\n");
        return 1;
    }

    char str1[] = "Hello, Assembly!";
    char str2[] = "Hello, Assembly!";

    my_memset(str1, 'H', 7);
    memset(str2, 'H', 7);
    if (strcmp(str1, str2) == 0)
        return 0;
    printf("Error on memset\n");
    return 1;
}

int test_memcpy(void *my_handle, void *libc_handle)
{
    void *(*my_memcpy)(void *, const void *, size_t) = (void *(*)(void *, const void *, size_t))load_function(my_handle, "memcpy");
    void *(*real_memcpy)(void *, const void *, size_t) = (void *(*)(void *, const void *, size_t))load_function(libc_handle, "memcpy");

    if (my_memcpy == real_memcpy)
    {
        printf("Error: same pointers values on memcpy\n");
        return 1;
    }

    char source[] = "Hello, Asm";
    char str1[] = "Hello, Assembly!"; char str2[] = "Hello, Assembly!";
    char str3[] = "No changes!"; char str4[] = "No changes!";
    int int1[] = {1, 2, 3, 4, 5};
    char dst1[20]; char dst2[20]; char dst3[20] = {0}; char dst4[20] = {0}; int dst5[5] = {0};
    Data struct1 = {42, 3.14, "StructTest"}; Data struct2 = {0}; Data struct3 = {0};

    my_memcpy(str1, source, strlen(source) + 1); real_memcpy(str2, source, strlen(source) + 1);
    my_memcpy(str3, source, 0); real_memcpy(str4, source, 0);
    my_memcpy(dst1, source, strlen(source) + 1); real_memcpy(dst2, source, strlen(source) + 1);
    my_memcpy(dst3, source, (strlen(source) + 1) / 2); real_memcpy(dst4, source, (strlen(source) + 1) / 2);
    my_memcpy(dst5, int1, sizeof(int1));
    my_memcpy(&struct2, &struct1, sizeof(Data)); real_memcpy(&struct3, &struct1, sizeof(Data));
    dst3[strlen(source) / 2] = '\0'; dst4[strlen(source) / 2] = '\0';

    if (strcmp(str1, str2) == 0 && strcmp(str3, str4) == 0 && strcmp(dst1, dst2) == 0 && strcmp(dst3, dst4) == 0
    && memcmp(int1, dst5, sizeof(int1)) == 0 && memcmp(&struct2, &struct3, sizeof(Data)) == 0)
        return 0;
    printf("Error on memcpy\n");
    return 1;
}

int test_strcmp(void *my_handle, void *libc_handle)
{
    int (*my_strcmp)(const char *, const char *) = (int (*)(const char *, const char *))load_function(my_handle, "strcmp");
    int (*real_strcmp)(const char *, const char *) = (int (*)(const char *, const char *))load_function(libc_handle, "strcmp");

    if (my_strcmp == real_strcmp)
    {
        printf("Error: same pointers values on strcmp\n");
        return 1;
    }

    char str1[] = "Hello, Assembly!"; char str2[] = "Hello, Assembly!";
    char str3[] = "Hello"; char str4[] = "Hello, World!";
    char str5[] = ""; char str6[] = "Different";
    char str7[] = "Hello\0Hidden"; char str8[] = "hello, assembly!";

    int tests[] =
    {
        // Identical strings
        my_strcmp(str1, str2), real_strcmp(str1, str2),
        // Different lengths (prefix case)
        my_strcmp(str1, str3), real_strcmp(str1, str3),
        my_strcmp(str3, str1), real_strcmp(str3, str1),
        // // Different characters at different positions
        my_strcmp(str1, str4), real_strcmp(str1, str4),
        // // Empty string comparisons
        my_strcmp(str5, str5), real_strcmp(str5, str5),
        my_strcmp(str1, str5), real_strcmp(str1, str5),
        my_strcmp(str5, str1), real_strcmp(str5, str1),
        // // Strings with a null character inside
        my_strcmp(str1, str7), real_strcmp(str1, str7),
        my_strcmp(str7, str1), real_strcmp(str7, str1),
        // // Case sensitivity test
        my_strcmp(str1, str8), real_strcmp(str1, str8),
        my_strcmp(str8, str1), real_strcmp(str8, str1),
    };

    for (size_t i = 0; i < sizeof(tests) / (2 * sizeof(int)); i++) {
        if (tests[2 * i] != tests[2 * i + 1]) {
            printf("Error on strcmp test %zu\n", i);
            return 1;
        }
    }
    return 0;
}

int test_memmove(void *my_handle, void *libc_handle)
{
    void *(*my_memmove)(void *, const void *, size_t) = (void *(*)(void *, const void *, size_t))load_function(my_handle, "memmove");
    void *(*real_memmove)(void *, const void *, size_t) = (void *(*)(void *, const void *, size_t))load_function(libc_handle, "memmove");

    if (my_memmove == real_memmove)
    {
        printf("Error: same pointers values on memmove\n");
        return 1;
    }

    // Test Case 1: Identical non-overlapping regions
    {
        char str1[] = "Hello, Assembly!";
        char str2[] = "Hello, Assembly!";
        my_memmove(str1 + 7, str1, 7);
        real_memmove(str2 + 7, str2, 7);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Identical non-overlapping test failed\n");
            return 1;
        }
    }

    // Test Case 2: Non-overlapping regions with different content
    {
        char str1[] = "Hello, Assembly!";
        char str2[] = "Hello, World!";
        my_memmove(str1 + 7, str1, 7);
        real_memmove(str2 + 7, str2, 7);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Non-overlapping regions test failed\n");
            return 1;
        }
    }

    // Test Case 3: Overlapping regions (source starts before destination)
    {
        char str1[] = "Hello, Assembly!";
        char str2[] = "Hello, Assembly!";
        my_memmove(str1 + 7, str1, 7);
        real_memmove(str2 + 7, str2, 7);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Overlapping regions (source before destination) test failed\n");
            return 1;
        }
    }

    // Test Case 4: Overlapping regions (destination starts before source)
    {
        char str1[] = "Hello, Assembly!";
        char str2[] = "Hello, Assembly!";
        my_memmove(str1, str1 + 7, 7);
        real_memmove(str2, str2 + 7, 7);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Overlapping regions (destination before source) test failed\n");
            return 1;
        }
    }

    // Test Case 5: Moving zero bytes
    {
        char str1[] = "Hello, Assembly!";
        char str2[] = "Hello, Assembly!";
        my_memmove(str1 + 7, str1, 0);
        real_memmove(str2 + 7, str2, 0);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Zero bytes move test failed\n");
            return 1;
        }
    }

    // Test Case 6: Moving the entire string
    {
        char str1[] = "Hello, Assembly!";
        char str2[] = "Hello, Assembly!";
        my_memmove(str1 + 7, str1, strlen(str1) - 7);
        real_memmove(str2 + 7, str2, strlen(str2) - 7);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Full string move test failed\n");
            printf("%s\n%s\n", str1, str2);
            return 1;
        }
    }

    // Test Case 7: Moving a single byte
    {
        char str1[] = "Hello, Assembly!";
        char str2[] = "Hello, Assembly!";
        my_memmove(str1 + 7, str1, 1);
        real_memmove(str2 + 7, str2, 1);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Single byte move test failed\n");
            return 1;
        }
    }

    // Test Case 8: Memory overlap with larger regions
    {
        char str1[] = "Hello, Hello, Hello!";
        char str2[] = "Hello, Hello, Hello!";
        my_memmove(str1 + 6, str1, 12);
        real_memmove(str2 + 6, str2, 12);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Large memory overlap test failed\n");
            return 1;
        }
    }

    // Test Case 9: Edge case with strings of size 1
    {
        char str1[] = "H";
        char str2[] = "H";
        my_memmove(str1, str1, 1);
        real_memmove(str2, str2, 1);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Single character test failed\n");
            return 1;
        }
    }

    // Test Case 10: Edge case with an empty string
    {
        char str1[] = "";
        char str2[] = "";
        my_memmove(str1, str1, 0);
        real_memmove(str2, str2, 0);
        if (strcmp(str1, str2) != 0) {
            printf("Error: Empty string move test failed\n");
            return 1;
        }
    }

    // Test Case 11
    {
        char str1[] = "Hello,"; char str2[] = "Hello,"; char str3[] = ",olleH";
        my_memmove(str1, str3, 3);
        real_memmove(str2, str3, 3);
        if (strcmp(str1, str2) != 0) {
            printf("Error: special case memove 11\n");
            return 1;
        }
    }

    char buffer[20];
    char buffer2[20];
    char buffer3[20];
    char buffer4[20];
    char buffer5[20];

    memset(buffer, 'X', sizeof(buffer));
    memset(buffer2, 'A', sizeof(buffer2));
    memset(buffer3, 'X', sizeof(buffer3));
    memset(buffer4, 'X', sizeof(buffer4));
    memset(buffer5, 'X', sizeof(buffer5));

    // Test 1: Move from buffer2 to buffer (non-overlapping)
    char *returned_buffer = my_memmove(buffer, buffer2, 5);
    char *returned_buffer2 = real_memmove(buffer3, buffer2, 5);  // Base real_memmove for comparison
    if (strncmp(buffer, buffer3, 5) != 0) {
        printf("Test 1 Failed: real_memmove result does not match base real_memmove\n");
        return 1;
    }

    // Test 2: Move part of a string to another part of the same string (non-overlapping)
    char str[] = "Hello, World!";
    char str_base[] = "Hello, World!";
    my_memmove(str + 6, str, 6);  // Move "Hello," to the position after "World!"
    real_memmove(str_base + 6, str_base, 6);  // Base real_memmove for comparison
    if (strcmp(str, str_base) != 0) {
        printf("Test 2 Failed: real_memmove result does not match base real_memmove\n");
        printf("str: '%s' != str_base: '%s'\n", str, str_base); // Debug output
        return 1;
    }

    // Test 3: Move within overlapping memory (move a part of the string to the start)
    char str2[] = "Hello, World!";
    char str2_base[] = "Hello, World!";
    my_memmove(str2, str2 + 6, 6);  // Move "World!" to the start of the string
    real_memmove(str2_base, str2_base + 6, 6);  // Base real_memmove for comparison
    if (strcmp(str2, str2_base) != 0) {
        printf("Test 3 Failed: real_memmove result does not match base real_memmove\n");
        printf("str2: '%s' != str2_base: '%s'\n", str2, str2_base); // Debug output
        return 1;
    }

    // Test 4: Move zero bytes (no change)
    char str3[] = "Hello, World!";
    char str3_base[] = "Hello, World!";
    my_memmove(str3, str3, 0);  // No change should happen
    real_memmove(str3_base, str3_base, 0);  // Base real_memmove for comparison
    if (strcmp(str3, str3_base) != 0) {
        printf("Test 4 Failed: real_memmove result does not match base real_memmove\n");
        return 1;
    }

    // Test 5: Move data with overlap, source after destination (should shift left)
    char str4[] = "123456789";
    char str4_base[] = "123456789";
    my_memmove(str4 + 3, str4, 5);  // Move "45678" to the start
    real_memmove(str4_base + 3, str4_base, 5);  // Base real_memmove for comparison
    if (strcmp(str4, str4_base) != 0) {
        printf("Test 5 Failed: real_memmove result does not match base real_memmove\n");
        return 1;
    }

    // Test 6: Move data with overlap, destination after source (should shift right)
    char str5[] = "123456789";
    char str5_base[] = "123456789";
    my_memmove(str5 + 5, str5 + 3, 4);  // Move "5678" to the position after "1234"
    real_memmove(str5_base + 5, str5_base + 3, 4);  // Base real_memmove for comparison
    if (strcmp(str5, str5_base) != 0) {
        printf("Test 6 Failed: real_memmove result does not match base real_memmove\n");
        return 1;
    }

    // Test 7: Edge case - Move entire array to itself (no change)
    char str6[] = "Test123";
    char str6_base[] = "Test123";
    my_memmove(str6, str6, sizeof(str6));  // Moving entire array to itself
    real_memmove(str6_base, str6_base, sizeof(str6));  // Base real_memmove for comparison
    if (strcmp(str6, str6_base) != 0) {
        printf("Test 7 Failed: real_memmove result does not match base real_memmove\n");
        return 1;
    }
    return 0;
}

int test_strncmp(void *my_handle, void *libc_handle)
{
    int (*my_strncmp)(const char *, const char *, size_t) = (int (*)(const char *, const char *, size_t))load_function(my_handle, "strncmp");
    int (*real_strncmp)(const char *, const char *, size_t) = (int (*)(const char *, const char *, size_t))load_function(libc_handle, "strncmp");

    if (my_strncmp == real_strncmp)
    {
        printf("Error: same pointers values on strncmp\n");
        return 1;
    }

    char str1[] = "Hello, Assembly!"; char str2[] = "Hello, Assembly!";
    char str3[] = "Hello"; char str4[] = "Hello, World!";
    char str5[] = ""; char str6[] = "Different";
    char str7[] = "Hello\0Hidden"; char str8[] = "hello, assembly!";

    int tests[] =
    {
        my_strncmp(str1, str3, 4), real_strncmp(str1, str3, 4),
        // Identical strings
        my_strncmp(str1, str2, strlen(str2) + 1), real_strncmp(str1, str2, strlen(str2) + 1),
        // Different lengths (prefix case)
        my_strncmp(str1, str3, strlen(str3) + 1), real_strncmp(str1, str3, strlen(str3) + 1),
        my_strncmp(str3, str1, strlen(str1) + 1), real_strncmp(str3, str1, strlen(str1) + 1),
        // Different characters at different positions
        my_strncmp(str1, str4, strlen(str4) + 1), real_strncmp(str1, str4, strlen(str4) + 1),
        // Empty string comparisons
        my_strncmp(str5, str5, strlen(str5) + 1), real_strncmp(str5, str5, strlen(str5) + 1),
        my_strncmp(str1, str5, strlen(str5) + 1), real_strncmp(str1, str5, strlen(str5) + 1),
        my_strncmp(str5, str1, strlen(str1) + 1), real_strncmp(str5, str1, strlen(str1) + 1),
        // Strings with a null character inside
        my_strncmp(str1, str7, strlen(str7) + 1), real_strncmp(str1, str7, strlen(str7) + 1),
        my_strncmp(str7, str1, strlen(str1) + 1), real_strncmp(str7, str1, strlen(str1) + 1),
        // Case sensitivity test
        my_strncmp(str1, str8, strlen(str8) + 1), real_strncmp(str1, str8, strlen(str8) + 1),
        my_strncmp(str8, str1, strlen(str1) + 1), real_strncmp(str8, str1, strlen(str1) + 1),
        my_strncmp(str8, str1, 0), real_strncmp(str8, str1, 0)
    };

    for (size_t i = 0; i < sizeof(tests) / (2 * sizeof(int)); i++) {
        if (tests[2 * i] != tests[2 * i + 1]) {
            printf("Error on strncmp test %zu\n", i);
            return 1;
        }
    }
    return 0;
}

int test_strcasecmp(void *my_handle, void *libc_handle)
{
    int (*my_strcasecmp)(const char *, const char *) = (int (*)(const char *, const char *))load_function(my_handle, "strcasecmp");
    int (*real_strcasecmp)(const char *, const char *) = (int (*)(const char *, const char *))load_function(libc_handle, "strcasecmp");

    if (my_strcasecmp == real_strcasecmp)
    {
        printf("Error: same pointers values on strcasecmp\n");
        return 1;
    }

    char str1[] = "Hello, Assembly!"; char str2[] = "Hello, Assembly!";
    char str3[] = "Hello"; char str4[] = "Hello, World!";
    char str5[] = ""; char str6[] = "Different";
    char str7[] = "Hello\0Hidden"; char str8[] = "hello, assembly!";

    int tests[] =
    {
        // Identical strings
        my_strcasecmp(str1, str2), real_strcasecmp(str1, str2),
        // Different lengths (prefix case)
        my_strcasecmp(str1, str3), real_strcasecmp(str1, str3),
        my_strcasecmp(str3, str1), real_strcasecmp(str3, str1),
        // Different characters at different positions
        my_strcasecmp(str1, str4), real_strcasecmp(str1, str4),
        // Empty string comparisons
        my_strcasecmp(str5, str5), real_strcasecmp(str5, str5),
        my_strcasecmp(str1, str5), real_strcasecmp(str1, str5),
        my_strcasecmp(str5, str1), real_strcasecmp(str5, str1),
        // Strings with a null character inside
        my_strcasecmp(str1, str7), real_strcasecmp(str1, str7),
        my_strcasecmp(str7, str1), real_strcasecmp(str7, str1),
        // Case sensitivity test
        my_strcasecmp(str1, str8), real_strcasecmp(str1, str8),
        my_strcasecmp(str8, str1), real_strcasecmp(str8, str1)
    };

    for (size_t i = 0; i < sizeof(tests) / (2 * sizeof(int)); i++) {
        if (tests[2 * i] != tests[2 * i + 1]) {
            printf("Error on strcasecmp test %zu\n", i);
            return 1;
        }
    }
    return 0;
}

int test_strstr(void *my_handle, void *libc_handle)
{
    char *(*my_strstr)(const char *, const char *) = (char *(*)(const char *, const char *))load_function(my_handle, "strstr");
    char *(*real_strstr)(const char *, const char *) = (char *(*)(const char *, const char *))load_function(libc_handle, "strstr");

    if (my_strstr == real_strstr)
    {
        printf("Error: same pointers values on strstr\n");
        return 1;
    }

    char str1[] = "Hello, Assembly!"; char str2[] = "Hello";

    if ((strcmp(my_strstr(str1, str2), real_strstr(str1, str2)) == 0)
    && (strcmp(my_strstr(str2, ""), real_strstr(str2, "")) == 0)
    && (strcmp(my_strstr("", ""), real_strstr("", "")) == 0)
    && (my_strstr("", str2) == NULL) && (my_strstr(str2, str1) == NULL))
        return 0;
    return 1;
}

int test_strpbrk(void *my_handle, void *libc_handle)
{
    char *(*my_strpbrk)(const char *, const char *) = (char *(*)(const char *, const char *))load_function(my_handle, "strpbrk");
    char *(*real_strpbrk)(const char *, const char *) = (char *(*)(const char *, const char *))load_function(libc_handle, "strpbrk");

    if (my_strpbrk == real_strpbrk)
    {
        printf("Error: same pointers values on strpbrk\n");
        return 1;
    }
    char str1[] = "Hello, Assembly!"; char str2[] = "el"; char str3[] = "le"; char str4[] = "";

    char *out1 = my_strpbrk(str1, str2); char *out2 = real_strpbrk(str1, str2);
    char *out3 = my_strpbrk(str1, str3); char *out4 = real_strpbrk(str1, str3);
    char *out5 = my_strpbrk(str3, str1); char *out6 = real_strpbrk(str3, str1);
    char *out7 = my_strpbrk(str3, str4);
    char *out8 = my_strpbrk(str4, str3);
    char *out9 = my_strpbrk(str4, str4);

    if ((strcmp(out1, out2) == 0) && (strcmp(out3, out4) == 0)
    && (strcmp(out5, out6) == 0) && (out7 == NULL) && (out8 == NULL) && (out9 == NULL))
        return 0;
    return 1;
}

int test_strcspn(void *my_handle, void *libc_handle)
{
    size_t (*my_strcspn)(const char *, const char *) = (size_t (*)(const char *, const char *))load_function(my_handle, "strcspn");
    size_t (*real_strcspn)(const char *, const char *) = (size_t (*)(const char *, const char *))load_function(libc_handle, "strcspn");

    if (my_strcspn == real_strcspn)
    {
        printf("Error: same pointers values on strcspn\n");
        return 1;
    }
    char str1[] = "Hello, Assembly!"; char str2[] = "el"; char str3[] = "";

    int tests[] =
    {
        my_strcspn(str1, str2), real_strcspn(str1, str2),
        my_strcspn(str2, str1), real_strcspn(str2, str1),
        my_strcspn(str1, str3), real_strcspn(str1, str3),
        my_strcspn(str3, str1), real_strcspn(str3, str1),
        my_strcspn(str3, str3),  real_strcspn(str3, str3),
    };

    for (size_t i = 0; i < sizeof(tests) / (2 * sizeof(int)); i++) {
        if (tests[2 * i] != tests[2 * i + 1]) {
            printf("Error on strcasecmp test %zu\n", i);
            return 1;
        }
    }
    return 0;
}

int main()
{
    void *my_handle = dlopen("./libasm.so", RTLD_NOW);
    if (!my_handle)
    {
        printf("Error loading libasm\n");
        return 1;
    }
    void *libc_handle = dlopen("libc.so.6", RTLD_NOW);
    if (!libc_handle)
    {
        printf("Error loading libc\n");
        return 1;
    }

    int tests[] =
    {
        test_strlen(my_handle, libc_handle),
        test_strchr(my_handle, libc_handle),
        test_strrchr(my_handle, libc_handle),
        test_memset(my_handle, libc_handle),
        test_memcpy(my_handle, libc_handle),
        test_strcmp(my_handle, libc_handle),
        test_memmove(my_handle, libc_handle),
        test_strncmp(my_handle, libc_handle),
        test_strcasecmp(my_handle, libc_handle),
        test_strstr(my_handle, libc_handle),
        test_strpbrk(my_handle, libc_handle),
        test_strcspn(my_handle, libc_handle),
        84
    };

    for (int i = 0; tests[i]!= 84; i++)
    {
        if (tests[i])
        {
            return 84;
        }
    }
    return 0;
}
