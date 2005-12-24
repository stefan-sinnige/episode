/*
 * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 * NOTE: WHEN COMPLEX ARITHMETIC IS SUPPORTED, THIS HEADER FILE CAN BE
 * MOVED TO THE include DIRECTORY
 * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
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

#ifndef __COMPLEX_H__
#define __COMPLEX_H__

/*
 * For the Microsoft environment, the complex type is not supported by
 * the compiler. Therefore, a class is defined that simulates the complex 
 * type. This means that this header file can only be used in the C++ 
 * environment.
 *
 * The GNU environment supports the complex type by default for both the
 * C and C++ environments.
 */
 
#ifdef _MSC_VER  
    #ifndef __cplusplus
        #error \
        The complex.h header file cannot be used in the Microsoft Visual \
        C environment. Use the C++ environment instead.
    #endif

    class __complex__ {
    public:
        __complex__(double re = 0.0, double im = 0.0) : re_(re), im_(im) {}    
        double real() const { 
            return re_;
        }
        double imag() const { 
            return im_;
        }
        friend __complex__ operator+(__complex__ w, __complex__ y) {
            return __complex__(w.re_ + y.re_, 
                               w.im_ + y.im_); 
        }
        friend __complex__ operator-(__complex__ w, __complex__ y) {
            return __complex__(w.re_ - y.re_, 
                               w.im_ - y.im_); 
        }
        friend __complex__ operator*(__complex__ w, __complex__ y) {
            return __complex__(w.re_ * y.re_ - w.im_ * y.im_, 
                               w.re_ * y.im_ + w.im_ * y.re_); 
        }
        friend __complex__ operator/(__complex__ w, __complex__ y) {
            return __complex__((w.re_ * y.re_ + w.im_ * y.im_)/
                                   (y.re_*y.re_ + y.im_*y.im_), 
                               (w.im_ * y.re_ - w.re_ * y.im_)/
                                   (y.re_*y.re_ + y.im_*y.im_)); 
        }
        __complex__& operator+=(__complex__ w) {
            return *this = *this + w;
        }
        __complex__& operator-=(__complex__ w) {
            return *this = *this - w;
        }
        __complex__& operator*=(__complex__ w) {
            return *this = *this * w;
        }
        __complex__& operator/=(__complex__ w) {
            return *this = *this / w;
        }
        __complex__& operator++() {
            ++ re_;
            return *this;
        }
        __complex__& operator++(int) {
            re_ ++;
            return *this;
        }
        __complex__& operator--() {
            -- re_;
            return *this;
        }
        __complex__& operator--(int) {
            re_ --;
            return *this;
        }
    private:
        double re_;
        double im_;
    };

    #define _Complex_I __complex__(0.0,1.0)
    #define __DOUBLE_COMPLEX __complex__
#elif defined(__GNUC__)
    #define _Complex_I 1.0iF
    #define __DOUBLE_COMPLEX double complex

    #ifdef __cplusplus
    extern "C" {
    #endif
#endif

#define complex     _Complex
#define _Complex    __complex__
#define I _Complex_I

__declspec(dllexport) __DOUBLE_COMPLEX cacos (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX cacos (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX casin (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX catan (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX ccos (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX csin (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX ctan (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX cacosh (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX casinh (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX catanh (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX ccosh (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX csinh (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX ctanh (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX cexp (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX clog (__DOUBLE_COMPLEX z);
__declspec(dllexport) double           cabs (__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX cpow (__DOUBLE_COMPLEX x, 
                                             __DOUBLE_COMPLEX y);
__declspec(dllexport) __DOUBLE_COMPLEX csqrt (__DOUBLE_COMPLEX z);
__declspec(dllexport) double           carg (__DOUBLE_COMPLEX z);
__declspec(dllexport) double           cimag(__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX cproj(__DOUBLE_COMPLEX z);
__declspec(dllexport) __DOUBLE_COMPLEX conj(__DOUBLE_COMPLEX z);
__declspec(dllexport) double           creal(__DOUBLE_COMPLEX z);

#ifdef __GNUC__
    #ifdef __cplusplus
    }
    #endif
#endif

#endif /* _COMPLEX_H */
