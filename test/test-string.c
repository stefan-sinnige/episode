/*
 * Copyright (C) 2002, Stefan Sinnige.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include <string.h>

extern int printf(const char*, ...);

char arr1[6] = "hello";
char arr2[20];

int
test_string()
{
    char *tok;
    int errors = 0;

    printf("[string.h]\n");
    memcpy(arr2, arr1, 6);
    if (arr1[0] != arr2[0] || arr1[1] != arr2[1] || arr1[2] != arr2[2] ||
        arr1[3] != arr2[3] || arr1[4] != arr2[4]) {
        printf("memcpy not functioning properly\n");
    }
    memmove(arr1, &(arr1[2]), 3);
    if (arr1[0] != 'l' || arr1[1] != 'l' || arr1[2] != 'o') {
        printf("memmove not functioning properly\n");
    }
    strncpy(arr1, "hello world", 5);
    if (arr1[0] != 'h' || arr1[1] != 'e' || arr1[2] != 'l' || arr1[3] != 'l' ||
        arr1[4] != 'o')  {
        printf("strncpy not functioning properly\n");
    }
    strcpy(arr2, arr1);
    if (arr1[0] != arr2[0] || arr1[1] != arr2[1] || arr1[2] != arr2[2] ||
        arr1[3] != arr2[3] || arr1[4] != arr2[4]) {
        printf("strcpy not functioning properly\n");
    }
    strcat(arr2, " ");
    if (arr2[5] != ' ') {
        printf("strcat not functioning properly\n");
    }
    strncat(arr2, "world!!!", 5);
    arr2[11] = '\0';
    if (arr2[6] != 'w' || arr2[10] != 'd' || arr2[11] != '\0') {
        printf("strncat not functioning properly\n");
    }
    if (memcmp(arr1, arr2, 5) != 0) {
        printf("memcmp not functioning properly\n");
    }
    if (strcmp(arr2, "hello world") != 0) {
        printf("strcmp not functioning properly\n");
    }
    if (strncmp(arr1, "hello world", 5) != 0) {
        printf("strncmp not functioning properly\n");
    }
    if (memchr(arr1, (int)'e', 3) == NULL) {
        printf("memchr not functioning properly\n");
    }
    if (strchr(arr1, 'e') == NULL) {
        printf("strchr not functioning properly\n");
    }
    if (strcspn(arr2, "wdr") != 6) {
        printf("strcspn not functioning properly\n");
    }
    if (strpbrk(arr2, "wdr") != &(arr2[6])) {
        printf("strpbrk not functioning properly\n");
    }
    if (strrchr(arr2, 'w') != &(arr2[6])) {
        printf("strrchr not functioning properly\n");
    }
    if (strspn(arr2, "hleo") != 5) {
        printf("strspn not functioning properly\n");
    }
    if (strstr(arr2, "world") != &(arr2[6])) {
        printf("strstr not functioning properly\n");
    }
    tok = strtok(arr2, " ");
    if (tok != &(arr2[0])) {
        printf("strtok [1] not functioning properly\n");
    }
    tok = strtok((char*)NULL, " ");
    if (tok != &(arr2[6])) {
        printf("strtok [2] not functioning properly\n");
    }
    memset(arr1, 'a', 6);
    if (arr1[0] != arr1[1]) {
        printf("memset not functioning properly\n");
    }
    strcpy(arr2, "hello world");
    if (strlen(arr2) != 11) {
        printf("strlen not functioning properly\n");
    }
    return errors;
}

