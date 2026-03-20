/**
 * @file    lwstring.c
 * @brief   Lightweight string library
 */

/*
 * Copyright (c) 2026 Yassin Achengli Benmouais
 * 
 * Permission is hereby granted, free of charge, to any person
 * obtaining a copy of this software and associated documentation
 * files (the "Software"), to deal in the Software without restriction,
 * including without limitation the rights to use, copy, modify, merge,
 * publish, distribute, sublicense, and/or sell copies of the Software,
 * and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
 * OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE
 * AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
 * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
 * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
 * OTHER DEALINGS IN THE SOFTWARE.
 *
 * This file is part of LwSTRING - Lightweight string library.
 *
 * Author:          Yassin Achengli Benmouais <yassin_achengli@hotmail.com>
 * Version:         v0.0.1
 */
#include "lwstring/lwstring.h"
#include "lwmem/lwmem.h"

#include <string.h>

/**
 * \brief           Trim (remove trailling consecutive white spaces at 
 *                  beginning and ending of the string.
 * \param[in]       string: String to be trimmed
 * \return          The string trimmed, NULL for otherwise.
 */
char *lwstring_trim (char *string)
{
    if (!lwstring_trim_left (string)) {
        return NULL;
    }

    if (!lwstring_trim_right (string)) {
        return NULL;
    }

    return string;
}

/**
 * \brief           Trim (remove trailling consecutive white spaces at 
 *                  beginning.
 * \param[in]       string: String to be trimmed
 * \return          The string trimmed, NULL for otherwise.
 */
char *lwstring_trim_left (char *string)
{
    unsigned    idx;
    char        tmp [strlen (string) + 1];

    memset (tmp, 0, strlen (string) + 1);

    for (idx = 0; idx < strlen (string) && string[idx] == ' '; idx++) {}

    memcpy (tmp, string + idx, strlen (string) - idx);
    memcpy (string, tmp, strlen(tmp) + 1);

    return string;
}

/**
 * \brief           Trim (remove trailling consecutive white spaces at 
 *                  ending.
 * \param[in]       string: String to be trimmed
 * \return          The string trimmed, NULL for otherwise.
 */
char *lwstring_trim_right (char *string)
{
    return lwstring_reverse (lwstring_trim_left (lwstring_reverse (string)));
}

/**
 * \brief           Convert the input string into an array of strings divided by `delimiter`.
 * \param[in]       string: String to be splitted.
 * \param[out]      split: Pointer of strings, shall not be allocated.
 * \param[in]       delimiter: String to delimite between two different strings.
 * \return          number of splits
 */
unsigned long lwstring_split (const char *string, char **split, const char *delimiter)
{
    char            *start;
    unsigned long   len;
    unsigned long   num_of_items;
    unsigned        idx;

    for (start = (char *) string, num_of_items = 0; \
            (start = strstr (start+1, delimiter)); num_of_items++) {}

    split = lwmem_malloc (sizeof (char *) * (num_of_items + 2));
    
    for (idx = 0, start = (char *) string; \
            start; start = strstr (start+1, delimiter), idx++) {
        const char *next = strstr (start + 1, delimiter);
        len = (next != NULL) ? next - start : (strlen(string) - 1);
        split[idx] = lwmem_malloc (len + 1);
        memset (split[idx], 0, len + 1);
        memcpy (split[idx], start, len);
    }

    return num_of_items;
}

/**
 * \brief           Join a split of strings in a single string by `glue` separator.
 * \param[out]      split: array of strings.
 * \param[in]       glue: string to join all of them.
 * \return          the string grouping all split strings.
 */
char *lwstring_join (const char **split, const char *glue)
{
    char            *string;
    unsigned        number_of_gaps  = 0;
    unsigned        string_len      = 0;
    unsigned        string_idx      = 0;
    unsigned        idx;
    const unsigned  glue_len        = strlen(glue);

    for (number_of_gaps = 0; split[number_of_gaps] != NULL; number_of_gaps++) {
        string_len += strlen(split[number_of_gaps]);
    }

    string_len  += (number_of_gaps - 1) * glue_len;
    string      = lwmem_malloc (string_len + 1);

    for (idx = 0; idx < number_of_gaps; idx++) {
        memcpy (string + string_idx, split[idx], strlen(split[idx]));
        memcpy (string + string_idx + strlen (split[idx]), glue, glue_len);
        string_idx += strlen(split[idx]) + glue_len;
    }
    
    return string;
}

/**
 * \brief           Repeat string defined by `pattern` a number of times
 *                  defined by `times`.
 * \param[in]       pattern: String to repeat.
 * \param[in]       times: Number of times to repeat it.
 * \return          Resulting string of `times` x `pattern`.
 */
char *lwstring_repeat (const char *pattern, unsigned times)
{
    char            *string;
    unsigned        idx;
    const unsigned  string_len = strlen (pattern) * times + 1;

    string  = lwmem_malloc (string_len);

    memset (string, 0, string_len);
    
    for (idx = 0; idx < times; idx++) {
        memcpy (string + idx * strlen (pattern), pattern, strlen(pattern));
    }

    return string;
}

/**
 * \brief           String flipped from right to left.
 * \param[in]       string: String to be flipped
 * \return          flipped string.
 */
char *lwstring_reverse (char *string)
{
    unsigned    idx;
    char        tmp [strlen(string) + 1];

    for (idx = strlen (string) - 1; idx >= 0; idx--) {
        tmp[strlen (string) - idx + 1] = string[idx];
    }

    memcpy(string, tmp, strlen(tmp));

    return string;
}
