/*
 * stdlib.cpp -- ISO/IEC 9899:1999 (E) - Section 7.19
 *
 * Copyright (C) 2002 Stefan Sinnige.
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

#include <stdio.h>
#include <e32math.h>
#include <e32std.h>
#include <e32cons.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <tls.h>

#if defined (_MSC_VER)
#pragma warning(disable:4244 4701)
#endif

/* ======================================================================
 * File Server Session Functions
 * ====================================================================== */

RFs*
increase_FS_count()
{
    struct __tls* tls = (struct __tls*)(Dll::Tls());
    if ((tls->fs_refcount_)++ == 0)
    {
        int result = tls->fs_.Connect();
        if (result != KErrNone)
        {
            return (RFs*)NULL;
        }
    }
    return &(tls->fs_);
}

void
decrease_FS_count()
{
    struct __tls* tls = (struct __tls*)(Dll::Tls());
    if (tls->fs_refcount_ > 0)
    {
        if (--(tls->fs_refcount_) == 0)
        {
            tls->fs_.Close();
        }
    }
}

/* ======================================================================
 * Low-level Not-Supported Functions (Layer 1)
 * ====================================================================== */

int
__nodevice_write(FILE* /* stream */, const char* /* s */, size_t /* n */)
{
    return EOF;
}

int
__nodevice_read(FILE* /* stream */, char* /* s */, size_t /* n */)
{
    return EOF;
}

int
__nodevice_close(FILE* stream)
{
    stream->flags_ &= ~__IOOPEN;
    return 0;
}

int
__nodevice_seek(FILE* /* stream */, long /* offset */, int /* whence */)
{
    return EOF;
}

void
__setNoDevice(FILE* stream)
{
    stream->_read   = __nodevice_read;
    stream->_write  = __nodevice_write;
    stream->_close  = __nodevice_close;
    stream->_seek   = __nodevice_seek;
}

/* ======================================================================
 * Low-level Console Functions (Layer 1)
 * ====================================================================== */

CConsoleBase*
__openConsole()
{
    struct __tls* tls = (struct __tls*)(Dll::Tls());
    if (tls->console_ == 0) 
    {
        _LIT(KTxtConsole,"Console");
        tls->console_ = (void*) Console::NewL(
                            KTxtConsole, 
                            TSize(KConsFullScreen, KConsFullScreen));
    }
    return (CConsoleBase*) tls->console_;
}

int
__console_write(FILE* /* stream */, const char* s, size_t n)
{
    CConsoleBase *console;              /* The console to use               */
    TPtr desc((TUint8*)s, n, n);        /* The descriptor containing 's'    */
    console = __openConsole();
    console->Write(desc);
    return n;
}

int
__console_read(FILE* /* stream */, char* s, size_t n)
{
    size_t i;                           /* Index to the 's' buffer          */
    CConsoleBase *console;              /* The console to use               */
    console = __openConsole();
    for(i=0;i<n;++i)
    {
        s[i] = (char)console->Getch();
    }
    return n;
}

int
__console_close(FILE* stream)
{
    stream->flags_ &= ~__IOOPEN;
    return 0;
}

int
__console_seek(FILE* /* stream */, long /* offset */, int /* whence */)
{
    return EOF;
}

void
__setConsoleDevice(FILE* stream)
{
    stream->type_   = __IOCONSOLE;
    stream->_read   = __console_read;
    stream->_write  = __console_write;
    stream->_close  = __console_close;
    stream->_seek   = __console_seek;
}

/* ======================================================================
 * Low-level File Functions (Layer 1)
 * ====================================================================== */

int
__file_write(FILE* stream, const char* s, size_t n)
{
    TPtrC8 bufDesc((TText8*)s, n);
    if (stream->device_.file_.fsfile_->Write(bufDesc, n) == KErrNone)
    {
        return n;
    }
    else
    {
        stream->flags_ |= __IOERR;
        return -1;
    }
}

int
__file_read(FILE* stream, char* s, size_t n)
{
    TPtr8 bufDesc((TText8*)s, n);
    if (stream->device_.file_.fsfile_->Read(bufDesc, n) == KErrNone)
    {
        int nread = bufDesc.Length();
        return ((nread == 0) && (n != 0)) ? EOF : nread;
    }
    else
    {
        stream->flags_ |= __IOERR;
        return -2;
    }
}

int
__file_close(FILE* stream)
{
    /* If the file was craeted by tmpfile, we should remove it now. */

    stream->device_.file_.fsfile_->Close();
    if (stream->device_.file_.flags_ & __IOFDTMP)
    {
        (void) remove(stream->device_.file_.name_);
    }

    stream->flags_ &= ~__IOOPEN;
    free(stream->device_.file_.name_);
    delete stream->device_.file_.fsfile_;
    return 0;
}

int
__file_seek(FILE* stream, long offset, int whence)
{
    int position;
    TSeek mode;

    /* Map the 'whence' to the EPOC mode. */

    switch (whence)
    {
        case SEEK_SET:
            mode = ESeekStart;
            break;
        case SEEK_END:
            mode = ESeekEnd;
            break;
        case SEEK_CUR:
            mode = ESeekCurrent;
            break;
        default:
            /* TODO: set 'errno' to appropriate error */
            return -1;
    }

    position = offset;
    if (stream->device_.file_.fsfile_->Seek(mode, position) != KErrNone)
    {
        return EOF;
    }
    stream->device_.file_.pos_ = position;
    return 0;
}

void
__setFileDevice(FILE* stream)
{
    stream->type_   = __IOFILE;
    stream->_read   = __file_read;
    stream->_write  = __file_write;
    stream->_close  = __file_close;
    stream->_seek   = __file_seek;
}

/* ======================================================================
 * Generic Layer 2 I/O functions
 * ====================================================================== */

void
__advance_fpos(FILE* stream, fpos_t pos)
{
    /* Only file-devices have a position */

    if (stream->type_ == __IOFILE)
    {
        stream->device_.file_.pos_ += pos;
    }
}

/* ======================================================================
 * Character-based I/O functions (Layer 2)
 * ====================================================================== */

int
__char_getc(FILE* stream)
{
    char c;
    int nread;

    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    if (stream->nunget_) {
        return stream->unget_[--stream->nunget_];
    }
    nread = stream->_read(stream, &c, 1);
    if (nread < 0)
    {
        if (nread == EOF)
        {
            stream->flags_ |= __IOEOF;
        }
        return EOF;
    }
    else
    {
        __advance_fpos(stream, 1);
        return c;
    }
}

int
__char_putc(FILE* stream, int c)
{
    char ch = c;
    int nwrite;

    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }
    nwrite = stream->_write(stream, &ch, 1);
    if (nwrite == 1)
    {
        __advance_fpos(stream, 1);
        return c;
    }
    else
    {
        return EOF;
    }
}

int
__char_ungetc(FILE* stream, int c)
{
    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    /* If the unget buffer is full then return EOF, otherwise append
     * it to the unget buffer */

    if (stream->nunget_ >= 4) {
        return EOF;
    }
    stream->unget_[stream->nunget_++] = (unsigned char) c;
    return c;
}

int
__char_read(FILE* stream, char* s, size_t n)
{
    int nread;

    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    /* First get the characters from the unget buffer */

    while (stream->nunget_ && n) {
        *s++ = stream->unget_[--stream->nunget_];
        ++n;
    }

    /* If there is still more to read, get them from the device. */

    nread = stream->_read(stream, s, n);
    if (nread < 0)
    {
        if (nread == EOF)
        {
            stream->flags_ |= __IOEOF;
        }
        return EOF;
    }
    else
    {
        __advance_fpos(stream, nread);
        return nread;
    }
}

int
__char_write(FILE* stream, const char* s, size_t n)
{
    int nwrite;

    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    nwrite =  stream->_write(stream, s, n);
    __advance_fpos(stream, nwrite);
    return nwrite;
}

int
__char_flush(FILE* /* stream */)
{
    return 0;
}

int
__char_tell(FILE* stream, fpos_t* pos)
{
    if (stream->type_ != __IOFILE)
    {
        /* TODO: set 'errno' to appropriate error */
        return -1;
    }
    else
    {
        *pos = stream->device_.file_.pos_;
        return 0;
    }
}

int
__char_seek(FILE* stream, long offset, int whence)
{
    if (stream->type_ != __IOFILE)
    {
        /* TODO: set 'errno' to appropriate error */
        return -1;
    }
    if ( stream->_seek(stream, offset, whence) != EOF)
    {
        stream->nunget_ = 0;       
        return 0;
    }
    return -1;
}

void
__setcharbuffered(FILE* stream)
{
    stream->buf_    = 0;
    stream->getc_   = __char_getc;
    stream->putc_   = __char_putc;
    stream->ungetc_ = __char_ungetc;
    stream->read_   = __char_read;
    stream->write_  = __char_write;
    stream->flush_  = __char_flush;
    stream->tell_   = __char_tell;
    stream->seek_   = __char_seek;
}

/* ======================================================================
 * Buffer-based I/O functions (Layer 2)
 * ====================================================================== */

int
__buf_getc(FILE* stream)
{
    int  nread;

    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    /* First check the unget buffer */

    if (stream->nunget_) 
    {
        return stream->unget_[--stream->nunget_];
    }

    /* If all buffers are empty, read new data */

    if (stream->bufcp_ >= stream->bufep_) 
    {
        nread = stream->_read(stream, stream->buf_, stream->nbuf_);
        if (nread < 0)
        {
            stream->bufcp_ = stream->bufep_ = stream->buf_;
            if (nread == EOF)
            {
                stream->flags_ |= __IOEOF;
            }
            return EOF;
        }
        else
        {
            stream->bufep_ = stream->buf_ + nread;
            stream->bufcp_ = stream->buf_;
        }
    }

    /* Get the character at the current position. */

    __advance_fpos(stream, 1);
    return *(stream->bufcp_++);
}

int
__buf_putc(FILE* stream, int c)
{
    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    /* If there is no room left, flush the buffer and make room. */

    if (stream->bufcp_ >= stream->bufep_)
    {
        if (stream->nbuf_)
        {
            if (stream->flush_(stream) == EOF) 
            {
                return EOF;
            }
        }
        else
        {
            return EOF;
        }
    }

    /* Append the character to the current position */
    
    __advance_fpos(stream, 1);
    *(stream->bufcp_++) = c;
    return c;
}

int
__buf_ungetc(FILE* stream, int c)
{
    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    /* If the unget buffer is full then return EOF, otherwise append
     * it to the unget buffer */

    if (stream->nunget_ >= 4) {
        return EOF;
    }
    stream->unget_[stream->nunget_++] = (unsigned char) c;
    return c;
}

int
__buf_read(FILE* stream, char* s, size_t n)
{
    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    char  *target = s;      /* Pointer to buffer to copy to  */
    size_t nread  = 0;      /* Number of chars actually read */
  
    /* First get the characters from the unget buffer */

    while (stream->nunget_ && n) {
        *s++ = stream->unget_[--stream->nunget_];
        ++n;
    }

    /* If anything left to read, get them from the buffer. */

    while (nread < n)
    {
        size_t i;

        i = stream->bufep_ - stream->bufcp_;
        if (i <= (n - nread))
        {
            memcpy(target, stream->bufcp_, i);
            nread  += i;
            target += i;
            i = stream->_read(stream, stream->buf_, stream->nbuf_);
            if (i == EOF)
            {
                stream->bufcp_ = stream->bufep_ = stream->buf_;
                __advance_fpos(stream, nread);
                return nread;
            }
            stream->bufep_ = stream->buf_ + i;
            stream->bufcp_ = stream->buf_;
        }
        else
        {
            memcpy(target, stream->bufcp_, n - nread);
            stream->bufcp_ += n - nread;
            nread += n - nread;
        }
    }
    __advance_fpos(stream, nread);
    return nread;
}

int
__buf_write(FILE* stream, const char* s, size_t n)
{
    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    const char *source = s;     /* Pointer to buffer left to copy        */
    size_t      nwritten = 0;   /* Number of characters actually written */
    
    while (nwritten < n)
    {
        size_t i;
        
        i = stream->bufep_ - stream->bufcp_;
        if (i < (n - nwritten))
        {
            /* What is left in the buffer is not large enough. Fill the
             * buffer and write it away to make room for more. */
             
            memcpy(stream->bufep_, source, i);
            nwritten += i;
            source   += i;
            if (stream->flush_(stream) == EOF)
            {
                __advance_fpos(stream, nwritten);
                return nwritten;
            }
        }
        else
        {
            /* What is left in the buffer is enough. Fill it. */

            memcpy(stream->bufcp_, source, n-nwritten);
            stream->bufcp_ += n-nwritten;
            nwritten = n;
        }
    }
    __advance_fpos(stream, nwritten);
    return nwritten;
}

int
__buf_flush(FILE* stream)
{
    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    if (stream->bufcp_ > stream->buf_)
    {
        size_t i;
        i = stream->_write(stream, stream->buf_, stream->bufcp_ - stream->buf_);
        stream->bufcp_ = stream->buf_;
        if (i == EOF)
        {
            return EOF;
        }
    }
    return 0;
}

int
__buf_tell(FILE* stream, fpos_t* pos)
{
    if (stream->type_ != __IOFILE)
    {
        /* TODO: set 'errno' to appropriate error */
        return -1;
    }
    else
    {
        *pos = stream->device_.file_.pos_;
        return 0;
    }
}

int
__buf_seek(FILE* stream, long offset, int whence)
{
    if (stream->type_ != __IOFILE)
    {
        /* TODO: set 'errno' to appropriate error */
        return -1;
    }
    if ( stream->_seek(stream, offset, whence) != EOF)
    {
        /* Clear the unget and the buffer */
        stream->nunget_ = 0;
        stream->bufcp_ = stream->buf_;
        return 0;
    }
    return -1;
}

void
__setfullbuffered(FILE* stream)
{
    stream->flags_ |= __IOFBF;
    stream->getc_   = __buf_getc;
    stream->putc_   = __buf_putc;
    stream->ungetc_ = __buf_ungetc;
    stream->read_   = __buf_read;
    stream->write_  = __buf_write;
    stream->flush_  = __buf_flush;
    stream->tell_   = __buf_tell;
    stream->seek_   = __buf_seek;
}

/* ======================================================================
 * Line-based I/O functions (Layer 2)
 * ====================================================================== */

int
__line_putc(FILE* stream, int c)
{
    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    /* Initially same functionality as the buffered stream. */
    
    if (__buf_putc(stream, c) == EOF)
    {
        return EOF;
    }
    
    /* If the character is a '\n', flush the buffer. */
    if (c == '\n')
    {
        if (stream->flush_(stream) == EOF)
        {
            return EOF;
        }
    }
    return c;
}

int
__line_write(FILE* stream, const char* s, size_t n)
{
    if (!(stream->flags_ & __IOOPEN)) {
        return EOF;
    }

    const char *newline;        /* Pointer to the last newline character. */
    size_t      nwritten = 0;   /* Number of characters actually written */
   
    /* Initially the same functionality as the buffered stream. */

    nwritten = __buf_write(stream, s, n);
    if (nwritten != n)
    {
        return nwritten;
    }
   
    /* If there is a '\n' in the buffer, find the last one and flush
     * the buffer until that point.*/

    newline = stream->bufcp_ - 1;
    while ((newline > stream->buf_) && (*newline != '\n'))
    {
        --newline;
    }
    if (newline >= stream->buf_)
    {
        const char *src;    /* Source and destination for overlapping move */
        char *dst;    
        int i;              /* Number of characters to write to the output */

        /* Write everything up to and including the last '\n' */

        i = newline - stream->buf_ + 1;
        if (stream->_write(stream, stream->buf_, i) != i)
        {
            return nwritten;
        }
        
        /* Move remaining buffer contents to the start of the buffer and
         * update the buffer current pointer. */

        src = newline + 1;
        dst = stream->buf_;
        while (src < stream->bufcp_)
        {
            *dst++ = *src++;
        }
        stream->bufcp_ -= i;
    }

    return nwritten;
}

void
__setlinebuffered(FILE* stream)
{
    stream->flags_ |= _IOLBF;
    stream->getc_   = __buf_getc;
    stream->putc_   = __line_putc;
    stream->ungetc_ = __buf_ungetc;
    stream->read_   = __buf_read;
    stream->write_  = __line_write;
    stream->flush_  = __buf_flush;
    stream->tell_   = __buf_tell;
    stream->seek_   = __buf_seek;
}

/* ======================================================================
 * Internal Functions
 * ====================================================================== */

FILE*
__stdin()
{
    struct __tls* tls = (struct __tls*)(Dll::Tls());
    return tls->fds_[0];
}

FILE*
__stdout()
{
    struct __tls* tls = (struct __tls*)(Dll::Tls());
    return tls->fds_[1];
}

FILE*
__stderr()
{
    struct __tls* tls = (struct __tls*)(Dll::Tls());
    return tls->fds_[2];
}

int
__vfprintf(struct __FILE* stream, const char* format, va_list arg)
{
    const char   *hexdecimal    = "0123456789abcdef";
    const char   *heXdecimal    = "0123456789ABCDEF";
    const char   *decimal       = hexdecimal;           /* Uses only 0-9    */
    const char   *octal         = hexdecimal;           /* Uses only 0-7    */
    const char   *nan           = "nan";                /* Not-A-Number     */
    const char   *Nan           = "NAN";                /* Not-A-Number     */
    const char   *inf           = "inf";                /* Infinite         */
    const char   *Inf           = "INF";                /* Infinite         */
    const char   *nullstring    = "(null)";             /* If '%s' is null  */
    int           done;         /* Flow control                             */
    char         buf[BUFSIZ];   /* Temporary buffer for conversions         */
    char         *target;       /* Points to the target buffer              */
    char         *endtrg;       /* Points to the end of an intermediate trg */
    int           nwritten = 0; /* Number of bytes written                  */
    unsigned char flags;        /* Conversion spec: flags                   */
    unsigned int  fieldwidth;   /* Conversion spec: field width             */
    unsigned int  precision;    /* Conversion spec: precision               */
    unsigned int  lengthmod;    /* Conversion spec: length modifier         */
    unsigned char convspec;     /* Conversion spec: conversion specifier    */
    unsigned int  base;         /* Number base (8, 10 or 16)                */
    const char   *digits;       /* Digits for conversion                    */
    char          sep;          /* Floating point sep (f,F,e,E,g,G,a,A)     */
    const char   *nanstring;    /* Floating point strig for NaN             */
    const char   *infstring;    /* Floating point strig for Infinity        */
    char          sign;         /* The sign                                 */
    union {                     /* The value, associated to the specifier   */
        uintmax_t   d;          /*    Decimal (d,i,u,o,x,X,c)               */
        double      f;          /*    Floating point (f,F,e,E,g,G,a,A)      */
        const char *s;          /*    String (s)                            */
        void       *p;          /*    Pointer (p)                           */
    } value;                    
    char          pad;          /* The padding character to use             */
    int           padding;      /* Number of padding characters             */
  
    #define NO_PREC     0xFFFF  /* No precision specified                   */

    #define F_LEFT_JUSTIFIED 1  /* Flags: Justify to the left               */
    #define F_PRECEDE_SIGN   2  /* Flags: Precede with sign for signed ints */
    #define F_PREFIX_SPACE   4  /* Flags: Prefix space if no sign appears   */
    #define F_ALTERNATIVE    8  /* Flags: Alternative form                  */
    #define F_PAD_ZERO      16  /* Flags: Pad with zero                     */

    #define M_CHAR           1  /* Modifier: (un-)signed char               */
    #define M_SHORT          2  /* Modifier: (un-)signed short              */
    #define M_LONG           3  /* Modifier: (un-)signed long               */
    #define M_LONGLONG       4  /* Modifier: (un-)signed long long          */
    #define M_INTMAX         5  /* Modifier: (u-)inmax_t size               */
    #define M_SIZET          6  /* Modifier: size_t size                    */
    #define M_PTRDIFF        7  /* Modifier: ptrdiff_t size                 */
    #define M_LONGDOUBLE     8  /* Modifier: long double                    */

    #define S_INT            1  /* Specifier: decimal signed integer        */
    #define S_UNSIGNED       2  /* Specifier: decimal unsigned integer      */
    #define S_DOUBLE_DOT     3  /* Specifier: double as [-]ddd.ddd          */
    #define S_DOUBLE_E       4  /* Specifier: double as [-]d.dddE[+-]dd     */
    #define S_DOUBLE_G       5  /* Specifier: double as either of the two   */
    #define S_DOUBLE_HEX     6  /* Specifier: double as [-]0xh.hhhhp[+-]d   */
    #define S_CHAR           7  /* Specifier: character                     */
    #define S_STRING         8  /* Specifier: string                        */
    #define S_POINTER        9  /* Specifier: pointer                       */
  
    #undef  SIGNED_ARG 
    #define SIGNED_ARG                                                      \
            value.d =                                                       \
                ((lengthmod == M_CHAR) ? (signed char)va_arg(arg, int) :    \
                 (lengthmod == M_SHORT) ? (signed short)va_arg(arg, int) :  \
                 (lengthmod == M_LONG) ? va_arg(arg, signed long) :         \
                 (lengthmod == M_LONGLONG) ? va_arg(arg, intmax_t) :        \
                 (lengthmod == M_INTMAX) ? va_arg(arg, intmax_t) :          \
                 (lengthmod == M_PTRDIFF) ? va_arg(arg, ptrdiff_t) :        \
                 va_arg(arg, int));
    #undef  UNSIGNED_ARG 
    #define UNSIGNED_ARG                                                    \
            value.d =                                                       \
                ((lengthmod == M_CHAR) ? (unsigned char)va_arg(arg, int) :  \
                 (lengthmod == M_SHORT) ? (unsigned short)va_arg(arg, int) :\
                 (lengthmod == M_LONG) ? va_arg(arg, unsigned long) :       \
                 (lengthmod == M_LONGLONG) ? va_arg(arg, uintmax_t) :       \
                 (lengthmod == M_INTMAX) ? va_arg(arg, uintmax_t) :         \
                 (lengthmod == M_PTRDIFF) ? va_arg(arg, ptrdiff_t) :        \
                 va_arg(arg, unsigned int));
    #define SET_SIGN                                                        \
                    if ((intmax_t)value.d < 0) {                            \
                        sign = '-';                                         \
                        value.d = -((intmax_t)value.d);                     \
                    } 
    #undef  FLOATING_ARG 
    #define FLOATING_ARG                                                    \
            value.f =                                                       \
                ((lengthmod == M_LONGDOUBLE) ? va_arg(arg, long double) :   \
                 va_arg(arg, double));

    /*
     * Check the arguments
     */

    if (!(stream) || 
        !(stream->flags_ & __IOOPEN) || 
        !(stream->flags_ & __IOWR))
    {
        return EOF;
    }
    
    /*
     * Scan over the format string and copy one by one. When a 
     * conversion specification is encounterd ('%'), it will
     * be handled accordingly.
     */

    while (*format)
    {
        if (*format == '%')
        {
            /* Accept the '%' character and special case of '%%' */

            if (*++format == '%') 
            {
                stream->putc_(stream, '%');
                ++ nwritten;
                continue;
            }
            
            /* Initialize the conversion buffer pointers. This buffer is
             * used for all conversions, except for the 's' and 'n'. */

            target = buf;
            endtrg = target;
    
            /* Zero or more conversion specifier flags */
            
            done = 0;
            flags = 0;
            pad = ' ';
            while (!done)
            {
                switch(*format)
                {
                    case '-': 
                        flags |= F_LEFT_JUSTIFIED;
                        flags ^= (flags & F_PAD_ZERO);
                        ++format;
                        break;
                    case '+':
                        flags |= F_PRECEDE_SIGN;
                        flags ^= (flags & F_PREFIX_SPACE);
                        ++format;
                        break;
                    case ' ':
                        if (!(flags & F_PRECEDE_SIGN))
                        {
                            flags |= F_PREFIX_SPACE;
                        }
                        ++format;
                        break;
                    case '#':
                        flags |= F_ALTERNATIVE;
                        ++format;
                        break;
                    case '0':
                        if (!(flags & F_LEFT_JUSTIFIED))
                        {
                            flags |= F_PAD_ZERO;
                        }
                        ++format;
                        break;
                    default:
                        done = 1;
                        break;
                }
            }

            /* Optional field width */

            fieldwidth = 0;
            if (*format == '*')
            {
                ++format;
                fieldwidth = va_arg(arg, int);
            }
            else
            if (*format >= '1' && *format <= '9')
            {
                do
                {
                    fieldwidth = fieldwidth*10 + (*format - '0');
                    ++format;
                }
                while (*format >= '0' && *format <= '9');
            }
            
            /* Optional precision */

            precision = NO_PREC;
            if (*format == '.')
            {
                precision = 0;
                ++format;
                if (*format == '*')
                {
                    ++format;
                    precision = va_arg(arg, int);
                }
                else
                if (*format >= '0' && *format <= '9')
                {
                    do
                    {
                        precision = precision*10 + (*format - '0');
                        ++format;
                    }
                    while (*format >= '0' && *format <= '9');
                }
                flags ^= (flags & F_PAD_ZERO);
            }

            /* Optional length modifier */

            lengthmod = 0;
            switch(*format)
            {
                case 'h':
                    ++format;
                    if (*format == 'h') 
                    {
                        ++format;
                        lengthmod = M_CHAR;
                    }
                    else
                    {
                        lengthmod = M_SHORT;
                    }
                    break;
                case 'l':
                    ++format;
                    if (*format == 'l') 
                    {
                        ++format;
                        lengthmod = M_LONGLONG;
                    }
                    else
                    {
                        lengthmod = M_LONG;
                    }
                    break;
                case 'j':
                    ++format;
                    lengthmod = M_INTMAX;
                    break;
                case 'z':
                    ++format;
                    lengthmod = M_SIZET;
                    break;
                case 't':
                    ++format;
                    lengthmod = M_PTRDIFF;
                    break;
                case 'L':
                    ++format;
                    lengthmod = M_LONGDOUBLE;
                    break;
            }

            /* Conversion specifier */

            convspec = 0;
            sign = '+';
            switch(*format)
            {
                case 'd':
                case 'i':
                    ++format;
                    SIGNED_ARG;
                    SET_SIGN;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    digits = decimal;
                    convspec = S_INT;
                    base = 10;
                    precision = (precision == NO_PREC) ? 1 : precision;
                    break;
                case 'o':
                    ++format;
                    UNSIGNED_ARG;
                    flags &= ~F_PRECEDE_SIGN & ~F_PREFIX_SPACE;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    digits = octal;
                    convspec = S_UNSIGNED;
                    base = 8;
                    precision = (precision == NO_PREC) ? 1 : precision;
                    break;
                case 'u':
                    ++format;
                    UNSIGNED_ARG;
                    flags &= ~F_PRECEDE_SIGN & ~F_PREFIX_SPACE;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    digits = decimal;
                    convspec = S_UNSIGNED;
                    base = 10;
                    precision = (precision == NO_PREC) ? 1 : precision;
                    break;
                case 'x': 
                    ++format;
                    UNSIGNED_ARG;
                    flags &= ~F_PRECEDE_SIGN & ~F_PREFIX_SPACE;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    digits = hexdecimal;
                    convspec = S_UNSIGNED;
                    base = 16;
                    precision = (precision == NO_PREC) ? 1 : precision;
                    break;
                case 'X':
                    ++format;
                    UNSIGNED_ARG;
                    flags &= ~F_PRECEDE_SIGN & ~F_PREFIX_SPACE;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    digits = heXdecimal;
                    convspec = S_UNSIGNED;
                    base = 16;
                    precision = (precision == NO_PREC) ? 1 : precision;
                    break;
                case 'f':
                    ++format;
                    FLOATING_ARG;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    nanstring = nan;
                    infstring = inf;
                    convspec = S_DOUBLE_DOT;
                    precision = (precision == NO_PREC) ? 6 : precision;
                    break;
                case 'F':
                    ++format;
                    FLOATING_ARG;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    nanstring = Nan;
                    infstring = Inf;
                    convspec = S_DOUBLE_DOT;
                    precision = (precision == NO_PREC) ? 6 : precision;
                    break;
                case 'e':
                    ++format;
                    FLOATING_ARG;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    nanstring = nan;
                    infstring = inf;
                    sep = 'e';
                    convspec = S_DOUBLE_E;
                    precision = (precision == NO_PREC) ? 6 : precision;
                    break;
                case 'E':
                    ++format;
                    FLOATING_ARG;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    nanstring = Nan;
                    infstring = Inf;
                    sep = 'E';
                    convspec = S_DOUBLE_E;
                    precision = (precision == NO_PREC) ? 6 : precision;
                    break;
                case 'g':
                    ++format;
                    FLOATING_ARG;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    nanstring = nan;
                    infstring = inf;
                    sep = 'e';
                    convspec = S_DOUBLE_G;
                    precision = (precision == NO_PREC) ? 6 : precision;
                    if (precision == 0) 
                    {
                        precision = 1;
                    }
                    break;
                case 'G':
                    ++format;
                    FLOATING_ARG;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    nanstring = Nan;
                    infstring = Inf;
                    sep = 'E';
                    convspec = S_DOUBLE_G;
                    precision = (precision == NO_PREC) ? 6 : precision;
                    if (precision == 0) 
                    {
                        precision = 1;
                    }
                    break;
                case 'a':
                    ++format;
                    FLOATING_ARG;
                    digits = hexdecimal;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    nanstring = nan;
                    infstring = inf;
                    sep = 'p';
                    convspec = S_DOUBLE_HEX;
                            /* THIS IS NOT RIGHT : */
                    precision = (precision == NO_PREC) ? 1 : precision;
                    break;
                case 'A':
                    ++format;
                    FLOATING_ARG;
                    digits = heXdecimal;
                    pad = (flags & F_PAD_ZERO) ? '0' : ' ';
                    nanstring = Nan;
                    infstring = Inf;
                    sep = 'P';
                    convspec = S_DOUBLE_HEX;
                            /* THIS IS NOT RIGHT : */
                    precision = (precision == NO_PREC) ? 1 : precision;
                    break;
                case 'c':
                    ++format;
                    lengthmod = M_CHAR;
                    UNSIGNED_ARG;
                    flags &= ~F_PRECEDE_SIGN & ~F_PREFIX_SPACE;
                    convspec = S_CHAR;
                    precision = (precision == NO_PREC) ? 1 : precision;
                    break;
                case 's':
                    ++format;
                    value.s = va_arg(arg, const char *);
                    convspec = S_STRING;
                    if (value.s == 0) 
                    {
                        value.s = nullstring;
                    }
                    precision = (precision == NO_PREC) ? strlen(value.s) 
                                                       : precision;
                    break;
                case 'p':
                    ++format;
                    flags |= F_ALTERNATIVE;
                    lengthmod = M_PTRDIFF;
                    precision = sizeof(void*) * 2;
                    UNSIGNED_ARG;
                    flags ^= (flags & F_PRECEDE_SIGN);
                    digits = hexdecimal;
                    convspec = S_UNSIGNED;
                    base = 16;
                    break;
                case 'n':
                    ++format;
                    value.p = (void*)va_arg(arg, signed int*);
                    *((int*)value.p) = nwritten;
                    continue;
            }

            /* Actual conversion. The end result is that 'target' points
             * to the start of the conversion and 'endtrg' to the first
             * byte just after the conversion. */

            if (convspec == S_INT || convspec == S_UNSIGNED)
            {
                char *startp, *endp;

                /* Numbers are converted into the target buffer from right
                 * to left. The end-result has to be corrected. */

                while (value.d >= base) 
                {
                    *endtrg++ = digits[value.d % base];
                    value.d /= base;
                }
                *endtrg++ = digits[value.d];

                /* Precision padding */

                padding = precision - (ptrdiff_t)(endtrg - target);
                for (; padding > 0; --padding) 
                {
                    *endtrg++ = '0';
                }
                
                /* Add the sign if we need to */

                if (sign == '-' || (flags & F_PRECEDE_SIGN))
                {
                    *endtrg++ = sign;
                }
                else
                if (sign == '+' && (flags & F_PREFIX_SPACE))
                {
                    *endtrg++ = ' ';
                }

                /* Alternative form */

                if (flags & F_ALTERNATIVE)
                {
                    if ((endtrg == (target+1)) && (*target == '0'))
                    {
                        /* A zero value stays zero. */
                    }
                    else
                    {
                        if (base == 8) 
                        {
                            *endtrg++ = '0';
                        }
                        else
                        if (base == 16) 
                        {
                            *endtrg++ = (digits == hexdecimal ? 'x' : 'X');
                            *endtrg++ = '0';
                        }
                    }
                }

                /* Swap it */
                
                startp = target;
                endp   = endtrg;
                for(;endp > startp;)
                {
                    char swap = *startp;
                    *startp++ = *--endp;
                    *endp = swap;
                }
            }
            else
            if (convspec == S_DOUBLE_DOT)
            {
                char sign;                      /* The sign character       */
                char signadded;                 /* Flag set when sign added */
                char dotadded;                  /* Flag set when dot added */
                double rounded;                 /* The rounded value        */
                double fractional, integral;    /* Fractional/integral part */
                double multiplier;              /* Multiplier for fractions */
                char swap, *endp, *startp;      /* Used for memory swap     */

double_dot:
                sign = '+';
                signadded = dotadded = 0;

                /* Check for nan or infinite values. If these are true, the
                 * display 'nan' or 'inf' and bail out. */

                if (isnan(value.f))
                {
                    strcpy(endtrg, nanstring);
                    endtrg += strlen(nanstring);
                    goto adjust;
                }
                if (isinf(value.f))
                {
                    strcpy(endtrg, infstring);
                    endtrg += strlen(infstring);
                    goto adjust;
                }
               
                /* First, round it up to the specified number of decimals */

                (void) Math::Round(rounded, value.f, precision);
                
                /* Get the sign of the value and ensure it is positive */

                if (rounded < 0)
                {
                    sign = '-';
                    rounded = - rounded;
                }
                
                /* Get the integral part. This is done in reverse order so
                 * at the end we have to swap everything around. This can
                 * be quite large (maximum about 308 characters!). */ 

                fractional = modf(rounded, &integral);
                while (integral)
                {
                    double digit = modf(integral*0.1, &integral);
                    *endtrg++ = (char)((digit + 0.01) * 10.0) + '0';
                }

                /* Add the sign or space */

                if (sign == '-' || (flags & F_PRECEDE_SIGN))
                {
                    *endtrg++ = sign;
                    signadded = 1;
                }
                else
                {
                    if (flags & F_PREFIX_SPACE)
                    {
                        *endtrg++ = ' ';
                        signadded = 1;
                    }
                }

                /* Swap the integral part */

                startp = target;
                endp   = endtrg;
                for (;endp > startp;)
                {
                    swap      = *--endp;
                    *endp     = *target;
                    *startp++ = swap;
                }

                /* Display the dot. Ensure that a character appears before 
                 * it. */

                if (!((precision == 0) && !(flags & F_ALTERNATIVE)))
                {
                    if (target == (endtrg - signadded)) {
                        *endtrg++ = '0';
                    }
                    *endtrg++ = '.';
                    dotadded = 1;
                }

                /* Display the fractional part ('precision' digits). */

                multiplier = 10.0;
                while (precision && fractional)
                {
                    (void) modf(fractional * multiplier, &integral);
                    *endtrg++ = ((int)integral % 10) + '0';
                    --precision;
                    multiplier *= 10.0;
                }

                /* Pad the rest of the precision with zeros */

                while (precision)
                {
                    *endtrg++ = '0';
                    --precision;
                }

                /* Strip zeros (and perhaps the '.') if needed */

                if ((convspec == S_DOUBLE_G) && !(flags & F_ALTERNATIVE) &&
                    dotadded)
                {
                    while (*(endtrg-1) == '0') --endtrg;
                    if (*(endtrg-1) == '.')
                        --endtrg;
                }
            }
            else
            if (convspec == S_DOUBLE_E)
            {
                char sign;                      /* The sign character       */
                char signadded;                 /* Flag set when sign added */
                char dotadded;                  /* Flag set when dot added  */
                double fractional, integral;    /* Fractional/Integral part */
                double multiplier;              /* Multiplier for fractions */
                char scratch[310];              /* Integral scratch (E+308) */
                char *endp, *startp;            /* Temporary pointers       */
                int exponent, expdigit;         /* The exponent calculated  */

double_e:
                sign = '+';
                signadded = dotadded = 0;
                exponent = 0;

                /* Check for nan or infinite values. If these are true, the
                 * display 'nan' or 'inf' and bail out. */

                if (isnan(value.f))
                {
                    strcpy(endtrg, nanstring);
                    endtrg += strlen(nanstring);
                    goto adjust;
                }
                if (isinf(value.f))
                {
                    strcpy(endtrg, infstring);
                    endtrg += strlen(infstring);
                    goto adjust;
                }
                
                /* Get the sign of the value and ensure it is positive */

                if (value.f < 0)
                {
                    sign = '-';
                    value.f = - value.f;
                }
                
                /* Get the the integral part in the scratch buffer in
                 * reverse order. */

                endp = scratch;
                fractional = modf(value.f, &integral);
                while (integral)
                {
                    double digit = modf(integral*0.1, &integral);
                    *endp++ = (char)((digit + 0.01) * 10.0) + '0';
                }
                startp = scratch;

                /* Add the sign or space */

                if (sign == '-' || (flags & F_PRECEDE_SIGN))
                {
                    *endtrg++ = sign;
                    signadded = 1;
                }
                else
                {
                    if (flags & F_PREFIX_SPACE)
                    {
                        *endtrg++ = ' ';
                        signadded = 1;
                    }
                }

                /* Get the first character of the integral part. If there
                 * is no integral part, get the first fractional digit while
                 * keeping track of the exponent (if the fractional part is
                 * not zero) */

                if (startp != endp)
                {
                    *endtrg++ = *--endp;
                }
                else
                {
                    if (fractional != 0.0)
                    {
                        do
                        {
                            --exponent;
                            fractional = modf(fractional * 10.0, &integral);
                        } while ((int)integral == 0);
                        *endtrg++ = (int)integral + '0';
                    }
                }

                /* Display the dot. Ensure that a character appears before 
                 * it. */

                if (!((precision == 0) && !(flags & F_ALTERNATIVE)))
                {
                    if (target == (endtrg - signadded)) {
                        *endtrg++ = '0';
                    }
                    *endtrg++ = '.';
                    dotadded = 1;
                }

                /* Add the fractional part from the integral part and
                 * keep track of the exponent. If there are any more
                 * integral digits left, correct the exponent accordingly. */

                while (precision && startp < endp)
                {
                    *endtrg++ = *--endp;
                    --precision;
                    ++exponent;
                }
                exponent += endp - startp;

                /* For more precision, get it from the fractional part */

                multiplier = 10.0;
                while (precision && fractional)
                {
                    (void) modf(fractional * multiplier, &integral);
                    *endtrg++ = ((int)integral % 10) + '0';
                    --precision;
                    multiplier *= 10.0;
                }

                /* Pad the rest of the precision with zeros */

                while (precision)
                {
                    *endtrg++ = '0';
                    --precision;
                }

                /* Strip zeros (and perhaps the '.') if needed */

                if ((convspec == S_DOUBLE_G) && !(flags & F_ALTERNATIVE) &&
                    dotadded)
                {
                    while (*(endtrg-1) == '0') --endtrg;
                    if (*(endtrg-1) == '.')
                        --endtrg;
                }

                /* Output the exponent marker and its sign. Ensure that the
                 * exponent is always positive. */

                if (exponent < 0)
                {
                    sign = '-';
                    exponent = -exponent;
                }
                else
                {   
                    sign = '+';
                }
                *endtrg++ = sep;
                *endtrg++ = sign;

                /* Output the exponent (either 2 or 3 digits) */
                
                expdigit = exponent / 100;
                if (expdigit)
                {
                    *endtrg++ = expdigit + '0';
                }
                expdigit  = (exponent % 100) / 10;
                *endtrg++ = expdigit + '0';
                expdigit  = exponent % 10;
                *endtrg++ = expdigit + '0';
            }
            else
            if (convspec == S_DOUBLE_G)
            {
                double fractional, integral;    /* Fractional/Integral part */
                int integralcount = 0;          /* Number of integeral dig. */
                int exponent;                   /* The exponent calculated  */

                /* Check for nan or infinite values. If these are true, the
                 * display 'nan' or 'inf' and bail out. */

                if (isnan(value.f))
                {
                    strcpy(endtrg, nanstring);
                    endtrg += strlen(nanstring);
                    goto adjust;
                }
                if (isinf(value.f))
                {
                    strcpy(endtrg, infstring);
                    endtrg += strlen(infstring);
                    goto adjust;
                }
                
                /* Don't care about sign here, ensure the value is positive */

                if (value.f < 0)
                {
                    value.f = - value.f;
                }
                
                /* Count the exponent of the integral part. */

                exponent = -1;
                fractional = modf(value.f, &integral);
                while (integral)
                {
                    (void) modf(integral*0.1, &integral);
                    ++exponent;
                    ++integralcount;
                }

                /* If we do not have an integral part, then calculate the
                 * exponent from the fractional part. */

                if (integralcount == 0)
                {
                    exponent = 0;
                    do
                    {
                        --exponent;
                        fractional = modf(fractional * 10.0, &integral);
                    } while ((int)integral == 0);
                }

                /* Do the actual conversion [f,F] or [e,E] by jumping to
                 * the associated conversion code. We have to adjust the 
                 * precision because it has different meanings. */

                if (exponent < -4 || exponent >= (int)precision)
                {
                    --precision;
                    goto double_e;
                }
                else
                {
                    if (integralcount == 0)
                    {
                        precision = 0 - exponent + 1;
                    }
                    else
                    {
                        precision -= integralcount;
                    }
                    goto double_dot;
                }
            }
            else
            if (convspec == S_DOUBLE_HEX)
            {
                char sign;                  /* The sign character           */
                __ieee_64__ hex;            /* IEEE 754 representation      */
                uint32_t bitmask;           /* Bitmask for mantisse display */
                unsigned char shift;        /* Bitmask shift                */
                int exponent;               /* The exponent to display      */
                char *startp, *endp;        /* Used for swapping            */
                
                #define SIGN_MASK  0x80000000
                #define EXPO_MASK  0x7FF00000
                #define BITMASK_HX 0x000F0000
                #define BITMASK_LX 0xF0000000

                /* Check for nan or infinite values. If these are true, the
                 * display 'nan' or 'inf' and bail out. */

                if (isnan(value.f))
                {
                    strcpy(endtrg, nanstring);
                    endtrg += strlen(nanstring);
                    goto adjust;
                }
                if (isinf(value.f))
                {
                    strcpy(endtrg, infstring);
                    endtrg += strlen(infstring);
                    goto adjust;
                }
                
                hex.d = value.f;

                /* Add the sign or space */

                sign = (hex.highlow.hx & SIGN_MASK) ? '-' : '+';
                if (sign == '-' || (flags & F_PRECEDE_SIGN))
                {
                    *endtrg++ = sign;
                }
                else
                {
                    if (flags & F_PREFIX_SPACE)
                    {
                        *endtrg++ = ' ';
                    }
                }
                
                /* Add the hex marker */

                *endtrg++ = '0';
                *endtrg++ = (digits == hexdecimal ? 'x' : 'X');

                /* Assume the float is normalized */

                *endtrg++ = '1';
                
                /* Display the dot, if need to */

                if (!((precision == 0) &&  !(flags & F_ALTERNATIVE)))
                {
                    *endtrg++ = '.';
                }

                /* Display the mantisse */

                shift = 16;
                bitmask = BITMASK_HX;
                while (precision && bitmask)
                {
                    *endtrg++ = digits[(bitmask & hex.highlow.hx) >> shift];
                    bitmask >>= 4;
                    shift -= 4;
                    --precision;
                }
                shift = 32;
                bitmask = BITMASK_LX;
                while (precision && bitmask)
                {
                    *endtrg++ = digits[(bitmask & hex.highlow.lx) >> shift];
                    bitmask >>= 4;
                    shift -= 4;
                    --precision;
                }

                /* Display the separator */

                *endtrg++ = sep;

                /* Display the sign of the exponent and make it positive */

                exponent = ((hex.highlow.hx & EXPO_MASK) >> 20) - 1023;
                if (exponent < 0)
                {
                    *endtrg++ = '-';
                    exponent = -exponent;
                }
                else
                {
                    *endtrg++ = '+';
                }

                /* Output the exponent in reverse order and swap it */
                
                startp = endtrg;
                endp   = endtrg;
                while (exponent >= 10) 
                {
                    *endp++ = digits[exponent % 10];
                    exponent /= 10;
                }
                *endp++ = digits[exponent];
                endtrg = endp;
                for(;endp > startp;)
                {
                    char swap = *startp;
                    *startp++ = *--endp;
                    *endp = swap;
                }
            }
            else
            if (convspec == S_CHAR)
            {
                *endtrg++ = (char) value.d;
            }
            else
            if (convspec == S_STRING)
            {
                size_t len;

                /* Determine the length of the string to copy and trim it 
                 * down to the precision if necessary. */

                len = strlen(value.s);
                if ((precision > 0) && (len > precision)) 
                {
                    len = precision;
                }
                strncpy(endtrg, value.s, len);
                endtrg += len;
            }

            /* All conversions end up here. Right now, the 'target' points to
             * the start of the converted part and 'endtrg' to the first byte
             * after it. Apply the left and right adjustment padding now. */

adjust:
            padding = fieldwidth - (ptrdiff_t)(endtrg - target);
            if (padding > 0)
            {
                if ((flags & F_LEFT_JUSTIFIED) == 0)
                {
                    for(;padding;--padding)
                    {
                        stream->putc_(stream, pad);
                        ++ nwritten;
                    }
                }
                stream->write_(stream, target, (ptrdiff_t)(endtrg - target));
                nwritten += (ptrdiff_t)(endtrg - target);
                if ((flags & F_LEFT_JUSTIFIED) != 0)
                {
                    for(;padding;--padding)
                    {
                        stream->putc_(stream, pad);
                        ++ nwritten;
                    }
                }
            }
            else
            {
                stream->write_(stream, target, (ptrdiff_t)(endtrg - target));
                nwritten += (ptrdiff_t)(endtrg - target);
            }
        }
        else
        {
            /* No conversion specifier, just copy the character */
            stream->putc_(stream, *format++);
            nwritten ++;
        }
    }
    return nwritten;
}

int
__vfscanf(struct __FILE* stream, const char* format, va_list arg)
{
    const char   *hexdecimal    = "0123456789abcdef";
    const char   *decimal       = "0123456789";
    const char   *octal         = "01234567";
    int           done;         /* Flow control                             */
    unsigned char flags;        /* Conversion spec: flags                   */
    int           fieldwidth;   /* Conversion spec: field width             */
    unsigned int  lengthmod;    /* Conversion spec: length modifier         */
    unsigned char convspec;     /* Conversion spec: conversion specifier    */
    unsigned int  base;         /* Number base (8, 10 or 16)                */
    const char   *digits;       /* Digits for conversion                    */
    int           nread = 0;    /* Number of characters read                */
    int           assigned = 0; /* The number of assigned specifiers        */
    union {                     /* The value, associated to the specifier   */
        void     *d;            /*    Decimal (d,i,u,o,x,X,p)               */
        void     *f;            /*    Floating (a,A,e,E,f,F,g,G)            */
        void     *s;            /*    String (c,s)                          */
    } value;                    
    int           c;            /* A character read from the stream         */
    char          buf[BUFSIZ];  /* Temporary buffer for conversion          */
    char         *source;       /* Pointer to the source buffer             */
    char         *endsrc;       /* Pointer to the end of the source         */
    char         *endptr;       /* Pointer to the end of converted char.    */

    #define F_SUPPRESS       1  /* Flags: suppress assignment               */
    #define F_INVERSE        2  /* Flags: inverse regular expression        */

    #define M_CHAR           1  /* Modifier: (un-)signed char               */
    #define M_SHORT          2  /* Modifier: (un-)signed short              */
    #define M_LONG           3  /* Modifier: (un-)signed long               */
    #define M_LONGLONG       4  /* Modifier: (un-)signed long long          */
    #define M_INTMAX         5  /* Modifier: (u-)inmax_t size               */
    #define M_SIZET          6  /* Modifier: size_t size                    */
    #define M_PTRDIFF        7  /* Modifier: ptrdiff_t size                 */
    #define M_LONGDOUBLE     8  /* Modifier: long double                    */

    #define S_INT            1  /* Specifier: decimal signed integer        */
    #define S_UNSIGNED       2  /* Specifier: decimal unsigned integer      */
    #define S_DOUBLE_DOT     3  /* Specifier: double as [-]ddd.ddd          */
    #define S_DOUBLE_E       4  /* Specifier: double as [-]d.dddE[+-]dd     */
    #define S_DOUBLE_G       5  /* Specifier: double as either of the two   */
    #define S_DOUBLE_HEX     6  /* Specifier: double as [-]0xh.hhhhp[+-]d   */
    #define S_CHAR           7  /* Specifier: character                     */
    #define S_STRING         8  /* Specifier: string                        */
    #define S_POINTER        9  /* Specifier: pointer                       */
    #define S_REGEXP        10  /* Specifier: regular expression            */
  
    #define GETC()                                                          \
        c = fgetc(stream);                                                  \
        if (c != EOF) ++nread;
    #define UNGETC()                                                        \
        c = ungetc(c, stream);                                              \
        if (c != EOF) --nread;
    #define SKIPSPACE()                                                     \
        while ((c != EOF) && isspace(c))                                    \
        {                                                                   \
            GETC();                                                         \
        } 
    #undef  SIGNED_ARG 
    #define SIGNED_ARG                                                      \
        if ((flags & F_SUPPRESS) == 0)                                      \
            value.d = va_arg(arg, void*);
    #undef  UNSIGNED_ARG 
    #define UNSIGNED_ARG                                                    \
        if ((flags & F_SUPPRESS) == 0)                                      \
            value.d = va_arg(arg, void*);
    #undef  FLOATING_ARG 
    #define FLOATING_ARG                                                    \
        if ((flags & F_SUPPRESS) == 0)                                      \
            value.f = va_arg(arg, void*);
    #undef STRING_ARG
    #define STRING_ARG                                                      \
        if ((flags & F_SUPPRESS) == 0)                                      \
            value.s = va_arg(arg, void *);

    /*
     * Check the arguments
     */

    if (!(stream->flags_ & __IOOPEN))
    {
        return 0;
    }

    /*
     * Scan over the format string and process every conversion specifier.
     */

    if (format) 
    {
        GETC();
    }
    
    while (*format)
    {
        /* At this point, 'c' is the next non-matched character. */
        
        if (*format == '%')
        {
            /* Accept the '%' and special case of '%' */

            if (*++format == '%')
            {
                if (c == EOF) 
                {
                    goto input_failure;
                }
                if (c != '%')
                {
                    goto conversion_failure;
                }
                GETC();
                continue;
            }

            /* The optional assignment suppressor */

            flags = 0;
            if (*format == '*')
            {
                ++format;
                flags |= F_SUPPRESS;
            }

            /* Optional field width */

            fieldwidth = 0;
            if (*format >= '1' && *format <= '9')
            {
                do
                {
                    fieldwidth = fieldwidth*10 + (*format - '0');
                    ++format;
                }
                while (*format >= '0' && *format <= '9');
            }

            /* Optional length modifier */

            lengthmod = 0;
            switch(*format)
            {
                case 'h':
                    ++format;
                    if (*format == 'h') 
                    {
                        ++format;
                        lengthmod = M_CHAR;
                    }
                    else
                    {
                        lengthmod = M_SHORT;
                    }
                    break;
                case 'l':
                    ++format;
                    if (*format == 'l') 
                    {
                        ++format;
                        lengthmod = M_LONGLONG;
                    }
                    else
                    {
                        lengthmod = M_LONG;
                    }
                    break;
                case 'j':
                    ++format;
                    lengthmod = M_INTMAX;
                    break;
                case 'z':
                    ++format;
                    lengthmod = M_SIZET;
                    break;
                case 't':
                    ++format;
                    lengthmod = M_PTRDIFF;
                    break;
                case 'L':
                    ++format;
                    lengthmod = M_LONGDOUBLE;
                    break;
            }

            /* Conversion specifier */

            convspec = 0;
            switch(*format)
            {
                case 'd':
                case 'i':
                    ++format;
                    SIGNED_ARG;
                    digits = decimal;
                    convspec = S_INT;
                    base = 10;
                    break;
                case 'o':
                    ++format;
                    UNSIGNED_ARG;
                    digits = octal;
                    convspec = S_UNSIGNED;
                    base = 8;
                    break;
                case 'u':
                    ++format;
                    UNSIGNED_ARG;
                    digits = decimal;
                    convspec = S_UNSIGNED;
                    base = 10;
                    break;
                case 'p':
                    lengthmod = M_PTRDIFF;
                case 'x': 
                case 'X':
                    ++format;
                    UNSIGNED_ARG;
                    digits = hexdecimal;
                    convspec = S_UNSIGNED;
                    base = 16;
                    break;
                case 'f':
                case 'F':
                    ++format;
                    FLOATING_ARG;
                    convspec = S_DOUBLE_DOT;
                    break;
                case 'e':
                case 'E':
                    ++format;
                    FLOATING_ARG;
                    convspec = S_DOUBLE_E;
                    break;
                case 'g':
                case 'G':
                    ++format;
                    FLOATING_ARG;
                    convspec = S_DOUBLE_G;
                    break;
                case 'a':
                case 'A':
                    ++format;
                    FLOATING_ARG;
                    convspec = S_DOUBLE_HEX;
                    break;
                case 'c':
                    ++format;
                    lengthmod = M_CHAR;
                    UNSIGNED_ARG;
                    convspec = S_CHAR;
                    break;
                case 's':
                    ++format;
                    STRING_ARG;
                    convspec = S_STRING;
                    break;
                case '[':
                    ++format;
                    STRING_ARG;
                    convspec = S_REGEXP;
                    break;
                case 'n':
                    ++format;
                    value.d = (void*)va_arg(arg, signed int*);
                    *((int*)value.d) = nread;
                    continue;
            }

            /* Check if we have an argument if we need one */

            if (!(flags & F_SUPPRESS) && !value.d)
            {
                goto conversion_failure;
            }
            
            /* Skip spaces and get the first non-space character (or EOF) 
             * (7.19.6.2-8) */
            
            if ((convspec != S_CHAR) && (convspec != S_REGEXP))
            {
                SKIPSPACE();
                if (c == EOF)
                {
                    goto input_failure;
                }
            }

            /* Actual conversion. The end result is that 'target' points
             * to the start of the conversion and 'endtrg' to the first
             * byte just after the conversion. */

            if (convspec == S_INT || convspec == S_UNSIGNED)
            {
                source = buf;
                endsrc = source;
                fieldwidth = fieldwidth == 0 ? BUFSIZ : fieldwidth;

                /* Copy any sign to the buffer, if there is a sign, then
                 * copy any white space after it. */

                if (c == '-' || c == '+')
                {
                    do
                    {
                        *endsrc++ = c;
                        --fieldwidth;
                        GETC();
                    } while(isspace(c) && (fieldwidth > 0));
                    if (c == EOF) 
                    {
                        /* Having only a sign is not allowed */
                        goto conversion_failure;
                    }
                }
                
                /* In case of base 16, we might have 0[xX] */

                if (base == 16 && c == '0') 
                {
                    *endsrc++ = c;
                    GETC();
                    if (tolower(c) == 'x')
                    {
                        *endsrc++ = c;
                        GETC();
                    }
                }

                /* Copy as much characters to the buffer */

                done = 0;
                fieldwidth -= (endsrc - source);
                for(done = 0; !done && fieldwidth > 0; --fieldwidth)
                {
                    if (strchr(digits, tolower(c)))
                    {
                        *endsrc++ = c;
                        GETC();
                        if (c == EOF)
                        {
                            done = 1;
                        }
                    }
                    else
                    {
                        done = 1;
                    }
                }

                /* Zero-terminate the source buffer */

                *endsrc++ = 0;

                /* If we are to suppress assignment, it stops here. */

                if ((flags & F_SUPPRESS))
                {
                    continue;
                }
                
                /* Convert it using the strtol/strtoll/stroul/strtoull */

                if (convspec == S_INT)
                {
                    switch(lengthmod)
                    {
                        case M_CHAR:
                            *((char*)value.d) 
                                = strtol(source, &endptr, base);
                            break;
                        case M_SHORT:
                            *((short*)value.d) 
                                = strtol(source, &endptr, base);
                            break;
                        case M_LONG:
                            *((long*)value.d) 
                                = strtol(source, &endptr, base);
                            break;
                        case M_LONGLONG:
                            *((__longlong*)value.d) 
                                = strtoll(source, &endptr, base);
                            break;
                        case M_INTMAX:
                            *((intmax_t*)value.d) 
                                = strtoll(source, &endptr, base);
                            break;
                        case M_SIZET:
                            *((size_t*)value.d) 
                                = strtoll(source, &endptr, base);
                            break;
                        case M_PTRDIFF:
                            *((ptrdiff_t*)value.d) 
                                = strtoll(source, &endptr, base);
                            break;
                        default:
                            *((int*)value.d) 
                                = strtoll(source, &endptr, base);
                            break;
                    }
                }
                else
                {
                    switch(lengthmod)
                    {
                        case M_CHAR:
                            *((unsigned char*)value.d) 
                                = strtoul(source, &endptr, base);
                            break;
                        case M_SHORT:
                            *((unsigned short*)value.d) 
                                = strtoul(source, &endptr, base);
                            break;
                        case M_LONG:
                            *((unsigned long*)value.d) 
                                = strtoul(source, &endptr, base);
                            break;
                        case M_LONGLONG:
                            *((unsigned __longlong*)value.d) 
                                = strtoull(source, &endptr, base);
                            break;
                        case M_INTMAX:
                            *((uintmax_t*)value.d) 
                                = strtoull(source, &endptr, base);
                            break;
                        case M_SIZET:
                            *((size_t*)value.d) 
                                = strtoull(source, &endptr, base);
                            break;
                        case M_PTRDIFF:
                            *((ptrdiff_t*)value.d) 
                                = strtoull(source, &endptr, base);
                            break;
                        default:
                            *((unsigned int*)value.d) 
                                = strtoull(source, &endptr, base);
                            break;
                    }
                }

                /* Check for errors from the strto[u]l[l] functions */

                if (endptr != endsrc-1)
                {
                    goto conversion_failure;
                }
                ++assigned;
            }
            else
            if (convspec == S_DOUBLE_DOT ||
                convspec == S_DOUBLE_E   ||
                convspec == S_DOUBLE_G   ||
                convspec == S_DOUBLE_HEX)
            {
                #define F_ISIGN     1       /* Integral sign            */
                #define F_ESIGN     2       /* Exponent sign            */
                #define F_DOT       4       /* Fractional dot           */
                #define F_SEP       8       /* Exponent separator       */
                #define F_BASE_0   16       /* '0' part of 0x base      */
                #define F_BASE_X   32       /* 'x' part of 0x base      */

                unsigned short seen = 0;
                source = buf;
                endsrc = source;
                fieldwidth = fieldwidth == 0 ? BUFSIZ : fieldwidth;
                done = 0;

                /* Handle the special case of the NaN and Infinite numbers. 
                 * The NaN may be followed by "(..)" and the infinity may be
                 * 'inf' or 'infinity' */

                if (tolower(c) == 'n')
                {
                    char* cp = "nan";
                    do
                    {
                        if (*cp && *cp++ == tolower(c))
                        {
                            *endsrc++ = c;
                            GETC();
                        }
                        else
                        if (*cp == 0)
                        {
                            done = 1;
                        }
                        else
                        {
                            goto conversion_failure;
                        }
                    }
                    while (!done);
                    if (c == '(')
                    {
                        do
                        {
                            *endsrc++ = c;
                            GETC();
                        } while (c != ')' && c != EOF);
                        if (c == EOF)
                        {
                            goto input_failure;
                        }
                        *endsrc++ = c;
                        GETC();
                    }
                }
                else
                if (tolower(c) == 'i')
                {
                    int i = 0;
                    char *cp = "infinity";
                    do
                    {
                        if (*cp && *cp++ == tolower(c))
                        {
                            *endsrc++ = c;
                            ++i;
                            GETC();
                        }
                        else
                        if (*cp == 0)
                        {
                            done = 1;
                        }
                        else
                        {
                            if (i == 3)
                            {
                                done = 1;
                            }
                            else
                            {
                                goto conversion_failure;
                            }
                        }
                    }
                    while (!done);
                }

                /* If not done at this point, the number is not a NaN or 
                 * an infinite number. Get the floating number */

                while (!done && fieldwidth > 0)
                {
                    /* Check the validity of the current character. If it
                     * fails, then done is set to 1. */
                    
                    switch(c)
                    {
                        case '-': case '+':
                            if ((seen & F_ISIGN) == 0)
                            {
                                seen |= F_ISIGN;
                            }
                            else
                            if (((seen & F_ESIGN) == 0) && 
                                ((seen & F_SEP)   != 0))
                            {
                                seen |= F_ESIGN;
                            }
                            else
                            {
                                done = 1;
                            }
                            break;
                        case '0': 
                            if (convspec == S_DOUBLE_HEX)
                            {
                                if ((seen & F_BASE_0) == 0)
                                {
                                    seen |= F_BASE_0;
                                }
                                else
                                if ((seen & F_BASE_X) == 0)
                                {
                                    done = 1;
                                }
                            }
                            break;
                        case '1': case '2': case '3': case '4': case '5': 
                        case '6': case '7': case '8': case '9':
                            break;
                        case '.':
                            if (((seen & F_DOT) == 0) &&
                                ((seen & F_SEP) == 0))
                            {
                                seen |= F_DOT;
                            }
                            else
                            {
                                done = 1;
                            }
                            break;
                        case 'a': case 'A': case 'b': case 'B': 
                        case 'c': case 'C': case 'd': case 'D':
                        case 'f': case 'F':
                            if (convspec == S_DOUBLE_HEX)
                            {
                                if ((seen & F_SEP) != 0)
                                {
                                    done = 1;
                                }
                            }
                            else
                            {
                                done = 1;
                            }
                            break;
                        case 'e': case 'E':
                            if (convspec == S_DOUBLE_HEX)
                            {
                                if ((seen & F_SEP) != 0)
                                {
                                    done = 1;
                                }
                            }
                            else
                            {
                                if ((seen & F_SEP) == 0)
                                {
                                    seen |= F_SEP;
                                }
                                else
                                {
                                    done = 1;
                                }
                            }
                            break;
                        case 'p': case 'P':
                            if ((convspec == S_DOUBLE_HEX) &&
                                ((seen & F_SEP) == 0))
                            {
                                seen |= F_SEP;
                            }
                            break;
                        case 'x': case 'X':
                            if (convspec == S_DOUBLE_HEX)
                            {
                                if (((seen & F_BASE_0) != 0) &&
                                    ((seen & F_BASE_X) == 0))
                                {
                                    seen |= F_BASE_X;
                                }
                                else
                                {
                                    done = 1;
                                }
                            }
                            else
                            {
                                done = 1;
                            }
                            break;
                        case 0:
                        case EOF:
                            done = 1;
                            break;
                    }
                    
                    /* If not done, the current character is part of the
                     * floating point specification */

                    if (!done)
                    {
                        *endsrc++ = c;
                        --fieldwidth;
                        GETC();
                    }
                }

                /* Zero-terminate the source buffer */

                *endsrc++ = 0;

                /* If we are to suppress assignment, it stops here. */

                if ((flags & F_SUPPRESS))
                {
                    continue;
                }
                
                /* Convert it using the strtof/strtod/strold */

                switch(lengthmod)
                {
                    case M_LONG:
                        *((double*)value.f) 
                            = strtod(source, &endptr);
                        break;
                    case M_LONGDOUBLE:
                        *((long double*)value.f) 
                            = strtold(source, &endptr);
                        break;
                    default:
                        *((float*)value.f) 
                            = strtof(source, &endptr);
                        break;
                }

                /* Check for errors from the strto[l][df] functions */

                if (endptr != endsrc-1)
                {
                    goto conversion_failure;
                }
                ++assigned;
            }
            else
            if (convspec == S_CHAR)
            {
                int nread = 0;       /* Number of characters processed   */

                /* Copy as much into the internal buffer */

                fieldwidth = fieldwidth == 0 ? 1 : fieldwidth;
                source = buf;
                endsrc = source;
                while ((c != EOF) && (fieldwidth > 0))
                {
                    ++nread, --fieldwidth;
                    *endsrc++ = c;
                    GETC();
                }

                /* If we are to suppress assignment, it stops here. */

                if ((flags & F_SUPPRESS))
                {
                    continue;
                }

                /* Copy the string */

                strncpy((char*)value.s, source, nread);
            }
            else
            if (convspec == S_STRING)
            {
                /* Copy as much into the internal buffer */

                fieldwidth = fieldwidth == 0 ? BUFSIZ : fieldwidth;
                source = buf;
                endsrc = source;
                while ((c != EOF) && !isspace(c) && (fieldwidth > 0))
                {
                    --fieldwidth;
                    *endsrc++ = c;
                    GETC();
                }
                *endsrc++ = 0;

                /* If we are to suppress assignment, it stops here. */

                if ((flags & F_SUPPRESS))
                {
                    continue;
                }

                /* Copy the string */

                strcpy((char*)value.s, source);
                ++assigned;
            }
            else
            if (convspec == S_REGEXP)
            {
                const char *scanstart;  /* Start of the scan expression     */
                const char *scanend;    /* End of the scan expression       */
                const char *scanrun;    /* Run of the scan expression       */

                /* Setup the internal buffer */

                fieldwidth = fieldwidth == 0 ? BUFSIZ : fieldwidth;
                source = buf;
                endsrc = source;

                /* Scan through the format specifier. */

                if (*format == '^')
                {
                    flags |= F_INVERSE;
                    ++format;
                }
                scanstart = format;
                do
                {
                    ++format;
                } while (*format && (*format != ']'));
                if (*format == 0)
                {
                    goto conversion_failure;
                }
                scanend = format - 1;
                ++format;

                /* Accept input as long as fieldwidth allows it and the
                 * regular expression accepts it. We check character for
                 * character against the expression. */

                while ((c != EOF) && (fieldwidth > 0))
                {
                    scanrun = scanstart;
                    while (scanrun <= scanend)
                    {
                        if ((scanrun <= (scanend-2)) &&
                            (*(scanrun+1) == '-') &&
                            (*(scanrun+2) != ']'))
                        {
                            /* Check for ".-." Note that the ISO/IEC spec
                             * does not say that this has to be implemented,
                             * bit it is quite common to do so. */

                            if ((c >= *scanrun) && (c <= *(scanrun+2)))
                            {
                                if (flags & F_INVERSE)
                                {
                                    goto done_scan;
                                }
                                break;
                            }
                            scanrun += 3;
                        }
                        else
                        {
                            /* Check for single character */

                            if (c == *scanrun)
                            {
                                if (flags & F_INVERSE)
                                {
                                    goto done_scan;
                                }
                                break;
                            }
                            ++scanrun;
                        }
                    }
                    
                    if ((scanrun > scanend) && !(flags & F_INVERSE))
                    {
                        goto done_scan;
                    }
                    else
                    {
                        --fieldwidth;
                        *endsrc++ = c;
                        GETC();
                    }
                }
done_scan:
                *endsrc++ = 0;

                /* If we are to suppress assignment, it stops here. */

                if ((flags & F_SUPPRESS))
                {
                    continue;
                }

                /* Copy the string */

                strcpy((char*)value.s, source);
                ++assigned;
            }
        }
        else
        if (isspace(*format))
        {
            /* Skip all white space (7.19.6.2-5) */
            ++format;
            SKIPSPACE();
        }
        else
        {
            /* Match the character directly (7.19.6.2-6) */
            if (c != *format)
            {
                goto conversion_failure;
            }
            else
            {
                ++format;
            }
        }
    }
conversion_failure:
    return assigned;
input_failure:
    return assigned ? assigned : EOF;
}

/* ======================================================================
 * Exported Functions
 * ====================================================================== */

int
remove(const char* filename)
{
    RFs *session;
    int result; 
    TPtrC filenameDesc((const TText*)filename);

    /* Connect to the File Server, delete the file and disconnect. */

    session = increase_FS_count();
    result = session->Delete(filenameDesc);
    decrease_FS_count();

    /* TODO: Map the EPOC error code to the standard error code */

    switch (result)
    {
        case KErrNone:
            result = 0;
            break;
        default:
            result = 1;
            break;
    }

    return result;
}

int
rename(const char* oldName, const char* newName)
{
    RFs *session;
    int result; 
    TPtrC oldDesc((const TText*)oldName);
    TPtrC newDesc((const TText*)newName);

    /* Connect to the File Server, rename the file and disconnect. Note
     * that RFs::Rename has the possibility to move the file over directories
     * if the old and new represent different directories. */

    session = increase_FS_count();
    result = session->Rename(oldDesc, newDesc);
    decrease_FS_count();

    /* TODO: Map the EPOC error code to the standard error code */

    switch (result)
    {
        case KErrNone:
            result = 0;
            break;
        default:
            result = 1;
            break;
    }

    return result;
}

FILE*
tmpfile()
{
    FILE* fp = fopen(tmpnam((char*)NULL), "wb");
    if (fp)
    {
        fp->device_.file_.flags_ |= __IOFDTMP;
    }
    return fp;
}

char*
tmpnam(char *s)
{
    RFs *session;                           /* File server session */
    RFile file;                             /* The file to test existence */
    char *buf;                              /* The actual buffer pointer */
    int tries = 0;                          /* Number of tries */
    int done = 0;                           /* Flag if we are done */
    int result = 0;                         /* Generic result variable */

    /* Connect to the File Server */

    session = increase_FS_count();

    /* Set the buffer to write to. This is either the buffer passed as
     * parameter or the static tmpnam_ buffer. */

    if (s != (char*) NULL)
    {
        buf = s;
    }
    else
    {
        struct __tls * tls = (struct __tls*) Dll::Tls();
        buf = tls->tmpnam_;
    }

    /* Ensure that the base directory exists to hold the temporary files. */

    result = session->MkDirAll(_L("\\System\\Temp\\"));
    if ((result != KErrNone) && (result != KErrAlreadyExists))
    {
        return (char*)NULL;
    }

    /* Create a name and check if the file exists. Repeat this
     * as long as necessary or until we tried TMP_MAX times. */

    /* TO DO: In order to make it thread-safe and process-safe we'll have to
     * add the process and thread IDs as part of the name. */

    do
    {
        sprintf(buf, "\\System\\Temp\\t%x", tries++); 
        TPtrC bufDesc((const TText*)buf);
        result = file.Open(*session, bufDesc, EFileShareAny);
        if (result == KErrNone)
        {
            file.Close();
        }
        else
        {
            done = true;
        }
    }
    while (!done && (tries <= TMP_MAX));

    /* Disconnect from the file server and return the result. */

    decrease_FS_count();
    return (done ? buf : (char*)NULL);
}

int
fclose(FILE* stream)
{
    if (stream)
    {
        fflush(stream);
        return close(stream->fd_);
    }
    return EOF;
}

int
fflush(FILE* stream)
{
    int ret = 0;            /* Return value (0 is successfull)          */

    /* Check if we have to flush all streams */
    
    if (stream == 0)
    {
        int i;
        struct __tls* tls = (struct __tls*)(Dll::Tls());
        
        for (i = 0; i < FOPEN_MAX && !ret; ++i)
        {
            if (tls->fds_[i])
            {
                ret = fflush(tls->fds_[i]);
            }
        }
    }
    else
    {
        ret = stream->flush_(stream);
    }

    return ret;
}

FILE*
fopen(const char* filename, const char* mode)
{
    int oflag = 0;      /* Open flags */
    int fd = 0;        /* File descriptor */

    /* Convert the 'fopen' flags into 'open' flags. Although it can
     * accept more than required, this is smaller and accept the
     * specified modes correctly. */

    while (*mode)
    {
        switch (*mode)
        {
            case 'r':
                oflag |= O_RDONLY;
                break;
            case 'w':
                oflag |= O_WRONLY | O_CREAT | O_TRUNC;
                break;
            case 'a':
                oflag |= O_WRONLY | O_CREAT | O_APPEND;
                break;
            case 'b':
                /* Everything is binary */
                break;
            case '+':
                oflag |= O_RDWR;
                break;
            default:
                return (FILE*) NULL;
        }
        ++mode;
    }
    if (oflag == 0)
    {
        return (FILE*)NULL;
    }

    /* Open the file */

    fd = open(filename, oflag);
    if (fd != -1)
    {
        struct __tls* tls = (struct __tls*)(Dll::Tls());
        return tls->fds_[fd];
    }
    return (FILE*)NULL;
}

FILE*
freopen(const char* filename, const char* mode, FILE* stream)
{
    FILE* fp;                   /* The file descriptor for the new file.    */
    unsigned char fd1, fd2;     /* The two file descriptor indices          */
    
    /* We only support redirection of stdin/stdout/stderr to a file. This
     * means that a NULL filename is not allowed and that the stream's
     * file-descriptor is eitehr 0, 1 or 2 */

    if ((filename == (const char*)NULL) || (stream->type_ != __IOCONSOLE))
    {
        return (FILE*)NULL;
    }

    /* Try to open the file */

    fp = fopen(filename, mode);
    if (fp == (FILE*)NULL)
    {
        return fp;
    }

    /* Close the stream and swap the two FILE pointers in the fds_ array
     * and fix their fd_ variable. */

    (void) fclose(stream); 

    fd1 = stream->fd_;
    fd2 = fp->fd_;
    struct __tls* tls = (struct __tls*)(Dll::Tls());
    tls->fds_[fd1] = fp;
    tls->fds_[fd1]->fd_ = fd1;
    tls->fds_[fd2] = stream;
    tls->fds_[fd2]->fd_ = fd2;
    return stream;
}

void
setbuf(FILE* stream, char* buf)
{
    int mode = (buf ? _IOFBF : _IONBF);
    (void) setvbuf(stream, buf, mode, BUFSIZ);
}

int
setvbuf(FILE* stream, char* buf, int mode, size_t size)
{
    /* Check parameters */

    if (!(stream) || 
        !(stream->flags_ & __IOOPEN)) 
    {
        return EOF;
    }

    /* Setup the layer 2 functions according to the buffering mode */

    stream->flags_ &= ~__IOBFMASK;
    switch(mode)
    {
        case _IONBF:
            __setcharbuffered(stream);
            break;
        case _IOLBF:
            __setlinebuffered(stream);
            break;
        case _IOFBF:
            __setfullbuffered(stream);
            break;
        default:
            return -1;
    }

    /* Initialize the unget buffer */

    stream->nunget_ = 0;

    /* Setup the buffer to use. At first, remove any buffer already allocated
     * if the library was the owner. */

    if (stream->flags_ & __IOBFO)
    {
        free(stream->buf_);
    }
  
    /* If we are the buffer owner, allocate the buffer with the specified
     * size. Otherwise, take the buffer specified in the parameter list. */

    if (buf == 0)
    {
        stream->buf_    = (char*)malloc(size);
        stream->flags_ |= __IOBFO;
    }
    else
    {
        stream->buf_   = buf;
    }
    stream->nbuf_ = size;

    /* Setup the buffer pointers, based on the I/O mode */

    stream->bufcp_ = stream->buf_;
    stream->bufep_ = stream->buf_;
    if (stream->flags_ & __IOWR )
    {
        stream->bufep_ += stream->nbuf_;
    }
    
    return 0;
}

int
fprintf(FILE* stream, const char* format, ...)
{
    int ret;                    /* The return value                         */
    va_list ap;                 /* The variable argument list               */

    va_start(ap, format);
    ret = vfprintf(stream, format, ap);
    va_end(ap);
    return ret;
}

int
fscanf(FILE* stream, const char* format, ...)
{
    int ret;                    /* The return value                         */
    va_list ap;                 /* The variable argument list               */

    va_start(ap, format);
    ret = vfscanf(stream, format, ap);
    va_end(ap);
    return ret;
}

int
printf(const char* format, ...)
{
    int ret;                    /* The return value                         */
    va_list ap;                 /* The variable argument list               */

    va_start(ap, format);
    ret = vfprintf(__stdout(), format, ap);
    va_end(ap);
    return ret;
}

int
scanf(const char* format, ...)
{
    int ret;                    /* The return value                         */
    va_list ap;                 /* The variable argument list               */

    va_start(ap, format);
    ret = vfscanf(__stdin(), format, ap);
    va_end(ap);
    return ret;
}

int
snprintf(char* s, size_t n, const char* format, ...)
{
    int ret;                    /* The return value                         */
    va_list ap;                 /* The variable argument list               */

    va_start(ap, format);    
    ret = vsnprintf(s, n, format, ap);
    va_end(ap);
    return ret;
}

int
sprintf(char* s, const char* format, ...)
{
    int ret;                    /* The return value                         */
    va_list ap;                 /* The variable argument list               */

    va_start(ap, format);    
    ret = vsprintf(s, format, ap);
    va_end(ap);
    return ret;
}

int
sscanf(const char* s, const char* format, ...)
{
    int ret;                    /* The return value                         */
    va_list ap;                 /* The variable argument list               */

    va_start(ap, format);
    ret = vsscanf(s, format, ap);
    va_end(ap);
    return ret;
}

int 
vfprintf(FILE* stream, const char* format, va_list ap)
{
    int ret;                    /* The return value                         */

    ret = __vfprintf(stream, format, ap);
    if (fflush(stream) == EOF) 
    {
        ret = EOF;
    }
    return ret;
}

int 
vfscanf(FILE* stream, const char* format, va_list ap)
{
    return __vfscanf(stream, format, ap);
}

int 
vprintf(const char* format, va_list ap)
{
    int ret;                    /* The return value                         */

    ret = vfprintf(__stdout(), format, ap);
    return ret;
}

int 
vscanf(const char* format, va_list ap)
{
    int ret;                    /* The return value                         */

    ret = vfscanf(__stdin(), format, ap);
    return ret;
}

int 
vsnprintf(char* s, size_t n, const char* format, va_list ap)
{
    int ret;                    /* The return value                         */
    struct __FILE stream;       /* The dummy FILE stream                    */

    /* Construct the output string into a temporary buffer owned by stream */

    __setNoDevice(&stream);
    stream.buf_ = 0;
    stream.flags_ |= __IOOPEN;
    stream.flags_ |= __IOWR;
    setvbuf(&stream, (char*) NULL, _IOFBF, 0xFFFF);
    ret = __vfprintf(&stream, format, ap);

    /* Copy at most 'n' characters to 's' and ensure it is zero terminated */

    if ((n != 0) && (s != (char *)NULL))
    {
        strncpy(s, stream.buf_, n-1);
        s[n-1] = 0;
    }
    return ret;
}

int 
vsprintf(char* s, const char* format, va_list ap)
{
    int ret;                    /* The return value                         */
    struct __FILE stream;       /* The dummy FILE stream                    */

    __setNoDevice(&stream);
    stream.buf_ = 0;
    stream.flags_ |= __IOOPEN;
    stream.flags_ |= __IOWR;
    setvbuf(&stream, s, _IOFBF, 0xFFFF);
    ret = __vfprintf(&stream, format, ap);
    s[ret] = 0;
    return ret;
}

int 
vsscanf(const char* s, const char* format, va_list ap)
{
    int ret;                    /* The return value                         */
    struct __FILE stream;       /* The dummy FILE stream                    */

    __setNoDevice(&stream);
    stream.buf_ = 0;
    stream.flags_ |= __IOOPEN;
    stream.flags_ |= __IORD;
    setvbuf(&stream, (char*)s, _IOFBF, 0xFFFF);
    stream.bufep_ = stream.bufcp_ + strlen(s);
    ret = __vfscanf(&stream, format, ap);
    return ret;
}

int
fgetc(FILE* stream)
{
    /* Check arguments */

    if (!stream)
    {
        return EOF;
    }

    /* Get the character from the stream */

    return stream->getc_(stream);
}

char*
fgets(char *s, int n, FILE* stream)
{
    int c;
    char *dst = s;
    for (; n > 1; --n)
    {
        c = fgetc(stream);
        if (c == EOF)
        {
            break;
        }
        *dst++ = (char) c;
        if (c == '\n')
        {
            break;
        }
    }
    if (s == dst)
    {
        return (char*) NULL;
    }
    *dst = 0;
    return s;
}

int
fputc(int c, FILE* stream)
{
    /* Check arguments */

    if (!stream)
    {
        return EOF;
    }

    /* Put the character from the stream */

    return stream->putc_(stream, c);
}

int
fputs(const char* s, FILE* stream)
{
    return stream->write_(stream, s, strlen(s));
}

int
ungetc(int c, FILE* stream)
{
    /* Check arguments */

    if (!stream)
    {
        return EOF;
    }

    /* Unget the character from the stream */

    return stream->ungetc_(stream, c);
}

size_t
fread(void* ptr, size_t size, size_t nmemb, FILE* stream)
{
    char* dst;                  /* The destination buffer               */
    size_t s;                   /* Running counter for 'size'           */
    size_t nmemb_read;          /* Number of members successfully read  */
    int c;                      /* Character read                       */

    dst = (char*)ptr;
    for (nmemb_read = 0; nmemb_read < nmemb; ++nmemb_read)
    {
        for (s = 0; s < size; ++s)
        {
            c = fgetc(stream);
            if (c == EOF)
            {
                goto done;
            }
            *dst++ = (char) c;
        }
    }
done:
    return nmemb_read;
}

size_t
fwrite(const void* ptr, size_t size, size_t nmemb, FILE* stream)
{
    const char *src;            /* The source buffer                    */
    size_t s;                   /* Running counter for 'size'           */
    size_t nmemb_written;       /* Number of successfully written       */
    
    src = (const char*) ptr;
    for (nmemb_written = 0; nmemb_written < nmemb; ++nmemb_written)
    {
        for (s = 0; s < size; ++s)
        {
            if (fputc(*src++, stream) == EOF)
            {
                goto done;
            }
        }
    }
done:
    return nmemb_written;
}

int
fgetpos(FILE* stream, fpos_t *pos)
{
    if (!stream || !pos) 
    {
        /* TODO: set 'errno' to appropriate error */
        return -1;
    }
    return stream->tell_(stream, pos);
}

int
fseek(FILE* stream, long offset, int whence)
{
    if (!stream) 
    {
        /* TODO: set 'errno' to appropriate error */
        return -1;
    }
    return stream->seek_(stream, offset, whence);
}

int
fsetpos(FILE* stream, const fpos_t* pos)
{
    return fseek(stream, *pos, SEEK_SET);
}

long
ftell(FILE *stream)
{
    fpos_t offset;
    if (fgetpos(stream, &offset) == 0)
    {
        return (long) offset;
    }
    else
    {
        /* The error number is already set by 'fgetpos'. */
        return -1;
    }
}

void
rewind(FILE *stream)
{
    (void) fseek(stream, 0, SEEK_SET);
    __seterrno(0);
}

void clearerr(FILE* stream)
{
    if (stream)
    {
        stream->flags_ &= ~(__IOERR | __IOEOF);
    }
}

int feof(FILE* stream)
{
    if (stream)
    {
        return (stream->flags_ & __IOEOF);
    }
    return 0;
}

int ferror(FILE* stream)
{
    if (stream)
    {
        return (stream->flags_ & __IOERR);
    }
    return 0;
}

void perror(const char*)
{
    /* TO DO */
}

/* vi:set ai ts=4 expandtab: */
