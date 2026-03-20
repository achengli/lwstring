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
#ifndef LWSTRING_H
#define LWSTRING_H

/**
 * \brief           Enable or disable malloc native, if malloc is not
 *                  native, lwmem_malloc will be used.
 */
#define LWSTRING_NATIVE_MALLOC 0

#if LWSTRING_NATIVE_MALLOC == 1
#include <stdlib.h>
#define lwmem_malloc malloc
#else
#include <lwmem/lwmem.h>
#endif

char *lwstring_trim (char *string);
char *lwstring_trim_left (char *string);
char *lwstring_trim_right (char *string);
unsigned long lwstring_split (const char *string, char **split, const char *delimiter);
char *lwstring_join (const char **split, const char *glue);
char *lwstring_repeat (const char *pattern, unsigned times);
char *lwstring_reverse (char *string);

#endif
