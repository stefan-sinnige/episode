/*
 * string.h  --  ISO/IEC 9899:1999 (E)  -- Section 7.21
 *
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

#ifndef __STRING_H__
#define __STRING_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __size_t
#define __size_t
typedef unsigned int size_t;
#endif

#ifndef NULL
#define NULL ((void*)0)
#endif

__declspec(dllexport) void *memcpy(void*, const void*, size_t);
__declspec(dllexport) char* strcpy(char*, const char*);
__declspec(dllexport) char* strncpy(char*, const char*, size_t);
__declspec(dllexport) int strcmp(const char*, const char*);
__declspec(dllexport) char *strchr(const char*, int);
__declspec(dllexport) char *strrchr(const char*, int);
__declspec(dllexport) size_t strlen(const char*);
__declspec(dllexport) void *memset(void*, int, size_t);

/*#define memcpy _e32memcpy*/
void *_e32memcpy(void*, const void*, size_t);
void *memmove(void*, const void*, size_t);
char* strcpy(char*, const char*);
char* strncpy(char*, const char*, size_t);
char* strcat(char*, const char*);
char* strncat(char*, const char*, size_t);
int memcmp(const void*, const void*, size_t);
int strcmp(const char*, const char*);
int strcoll(const char*, const char*);
int strncmp(const char*, const char*, size_t);
size_t strxfrm(char*, const char*, size_t);
void *memchr(const void*, int, size_t);
char *strchr(const char*, int);
size_t strcspn(const char*, const char*);
char *strpbrk(const char*, const char*);
char *strrchr(const char*, int);
size_t strspn(const char*, const char*);
char *strstr(const char*, const char*);
char *strtok(char*, const char*);
void *memset(void*, int, size_t);
char *strerror(int);
size_t strlen(const char*);

#ifdef __cplusplus
}
#endif

#endif /* __STRING_H__ */

