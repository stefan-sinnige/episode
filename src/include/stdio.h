/*
 * stdio.h  --  ISO/IEC 9899:1999 (E)  -- Section 7.19
 *
 * Copyright (C) 2002-2003 Stefan Sinnige.
 * 
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 * 
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#ifndef __STDIO_H__
#define __STDIO_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __size_t
#define __size_t
typedef unsigned int size_t;
#endif

typedef struct __FILE FILE;
typedef long fpos_t;

#ifndef NULL
#define NULL ((void*)0)
#endif

#define _IOFBF  2
#define _IOLBF  1
#define _IONBF  0

#define BUFSIZ  1024

#define EOF     ((int)-1)

#define FOPEN_MAX       20
#define FILENAME_MAX    256

#define L_tmpnam        34

#ifndef SEEK_SET
#define SEEK_SET    0
#endif
#ifndef SEEK_CUR
#define SEEK_CUR    1
#endif
#ifndef SEEK_END
#define SEEK_END    2
#endif

#define TMP_MAX     26

#ifdef INTERNAL

class RFile;

/* The types supported by the FILE structure. */

#define __IOCONSOLE     0x01                /* Console                      */
#define __IOFILE        0x02                /* File system file             */

/* The flags that are used by the FILE structure. */

#define __IOOPEN        0x0001              /* FILE structure in use        */
#define __IOLBF         0x0002              /* Line buffering               */
#define __IOFBF         0x0004              /* Full buffering               */
#define __IOBFO         0x0008              /* Buffer locally owned         */
#define __IORD          0x0010              /* Read allowed                 */
#define __IOWR          0x0020              /* Write allowed                */
#define __IOEOF         0x8000              /* EOF indicator                */
#define __IOERR         0x4000              /* Error indicator              */

#define __IOBFMASK	(__IOLBF | __IOFBF | __IOBFO)

/* The flags that are used by the file-device structure */

#define __IOFDTMP       0x01                /* The file is a tmpfile        */

struct __FILE
{
    /* GENERAL */

    unsigned char fd_;                      /* File descriptor index        */
    unsigned char type_;                    /* Device type                  */
    unsigned int flags_;                    /* Flags                        */

    /* LAYER 2 - Buffering */

    char          *buf_;                    /* The I/O buffer               */
    size_t         nbuf_;                   /* Size of buf_ buffer          */
    char          *bufep_;                  /* Buffer end pointer           */
    char          *bufcp_;                  /* Buffer current pointer       */
    char           unget_[4];               /* The unget buffer             */
    unsigned char  nunget_;                 /* Nr chars in unget_ buffer    */

    int (*getc_)(FILE*);                           /* Get a character       */
    int (*putc_)(FILE*, int);                      /* Put a character       */
    int (*ungetc_)(FILE*, int);                    /* Push a character back */
    int (*read_)(FILE*, char*, size_t);            /* Read function         */
    int (*write_)(FILE*, const char*, size_t);     /* Write function        */
    int (*flush_)(FILE*);                          /* Flush the stream      */
    int (*tell_)(FILE*, fpos_t*);                  /* Get the position      */
    int (*seek_)(FILE*, long, int);                /* Set the position      */

    /* LAYER 1 - Physical */

    int (*_read)(FILE*, char*, size_t);            /* Device read           */
    int (*_write)(FILE*, const char*, size_t);     /* Device write          */
    int (*_close)(FILE*);                          /* Device close          */
    int (*_seek)(FILE*, long, int);                /* Device seek           */

    union 
    {
        /* Specific file device data (type_ == __IOFILE)                    */

        struct 
        {
            RFile *fsfile_;                        /* The file-session file */
            char* name_;                           /* The name of the file  */
            unsigned char flags_;                  /* Flags                 */
            fpos_t pos_;                           /* Position indicator    */
        } file_;

    } device_;
};

/* LAYER 1 - Set device function pointers */

void __setNoDevice(FILE*);
void __setConsoleDevice(FILE*);
void __setFileDevice(FILE*);

#endif /* INTERNAL */

__declspec(dllexport) FILE* __stdin();
__declspec(dllexport) FILE* __stdout();
__declspec(dllexport) FILE* __stderr();

#define stdin  (__stdin())
#define stdout (__stdout())
#define stderr (__stderr())

#ifndef __va_list
#define __va_list
typedef char* va_list;
#endif

__declspec(dllexport) int remove(const char* filename);
__declspec(dllexport) int rename(const char*, const char*);
__declspec(dllexport) FILE* tmpfile(void);
__declspec(dllexport) char* tmpnam(char *s);
__declspec(dllexport) int fclose(FILE*);
__declspec(dllexport) int fflush(FILE*);
__declspec(dllexport) FILE* fopen(const char*, const char*);
__declspec(dllexport) FILE* freopen(const char*, const char*, FILE*);
__declspec(dllexport) void setbuf(FILE*, char*);
__declspec(dllexport) int setvbuf(FILE*, char*, int, size_t);
__declspec(dllexport) int fprintf(FILE*, const char*, ...);
__declspec(dllexport) int fscanf(FILE*, const char*, ...);
__declspec(dllexport) int printf(const char*, ...);
__declspec(dllexport) int scanf(const char*, ...);
__declspec(dllexport) int snprintf(char*, size_t, const char*, ...);
__declspec(dllexport) int sprintf(char*, const char*, ...);
__declspec(dllexport) int sscanf(const char*, const char*, ...);
__declspec(dllexport) int vfprintf(FILE*, const char*, va_list);
__declspec(dllexport) int vfscanf(FILE*, const char*, va_list);
__declspec(dllexport) int vprintf(const char*, va_list);
__declspec(dllexport) int vscanf(const char*, va_list);
__declspec(dllexport) int vsnprintf(char*, size_t, const char*, va_list);
__declspec(dllexport) int vsprintf(char*, const char*, va_list);
__declspec(dllexport) int vsscanf(const char*, const char*, va_list);

__declspec(dllexport) int fgetc(FILE*);
__declspec(dllexport) char* fgets(char*, int, FILE*);
__declspec(dllexport) int fputc(int, FILE*);
__declspec(dllexport) int fputs(const char*, FILE*);
#define getc              fgetc
#define getchar           getc(stdin)
#define gets(s,n,stream)  fgets(s,BUFSIZ,stdin)
#define putc              fputc
#define putchar           putc(stdout)
#define puts(s)           fputs(s,stdout)
__declspec(dllexport) int ungetc(int, FILE*);
__declspec(dllexport) size_t fread(void*, size_t, size_t, FILE*);
__declspec(dllexport) size_t fwrite(const void*, size_t, size_t, FILE*);
__declspec(dllexport) int fgetpos(FILE*, fpos_t*);
__declspec(dllexport) int fseek(FILE*, long, int);
__declspec(dllexport) int fsetpos(FILE*, const fpos_t*);
__declspec(dllexport) long ftell(FILE*);
__declspec(dllexport) void rewind(FILE*);
__declspec(dllexport) void clearerr(FILE*);
__declspec(dllexport) int feof(FILE*);
__declspec(dllexport) int ferror(FILE*);
__declspec(dllexport) void perror(const char*);

#ifdef __cplusplus
}
#endif

#endif /* __STDIO_H__ */

