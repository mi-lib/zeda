/* ZEDA - Elementary Data and Algorithms
 * Copyright (C) 1998 Tomomichi Sugihara (Zhidao)
 */
/*! \file zeda_compat.h
 * \brief for OS compatibility.
 * \author Zhidao
 */

#ifndef __ZEDA_COMPAT_H__
#define __ZEDA_COMPAT_H__

/* for Windows */
#if defined( __Windows ) || defined( _WIN16 ) || defined( _WIN32 ) || defined( __WIN32__ )
# ifndef __WINDOWS__
#  define __WINDOWS__ /* unify compiler-dependent macros */
# endif
# ifdef __BORLANDC__ /* Borland C++ */
#  include <vcl.h>
# endif
# ifdef _MSC_VER /* Microsoft Visual C++ (or Clang) */
#  ifndef NOMINMAX
#   define NOMINMAX /* not to define notorious min/max macros */
#  endif
#  include <windows.h>
#  ifndef _DEFINED_BYTE
#  define _DEFINED_BYTE 1
#  endif
#  undef min /* undefine notorious min/max macros */
#  undef max
# endif
#endif

/* for Linux kernel modules */
#ifdef __KERNEL__
# include <linux/kernel.h> /* for printk() and sprintf() */
# include <linux/types.h>  /* for size-fixed integers, bool, uint and ulong */
# include <linux/string.h>
# include <linux/ctype.h>
# include <linux/slab.h>   /* for kcalloc(), krealloc() and kfree() */
# include <asm/byteorder.h>
# ifndef _DEFINED_UINT
#  define _DEFINED_UINT 1  /* uint and ulong are defined in linux/types.h */
# endif /* _DEFINED_UINT */
# ifndef _DEFINED_BOOL
#  define _DEFINED_BOOL 1  /* bool, true and false are defined in linux/types.h and linux/stddef.h */
# endif /* _DEFINED_BOOL */
#endif /* __KERNEL__ */

/* if not on Windows, make all functions conforming to POSIX.1 avalable. */
#if defined( __WINDOWS__ )
#include <io.h> /* for _get_osfhandle() */
#else
#if !defined( __USE_POSIX )
#define __USE_POSIX
#endif /* __USE_POSIX */
#if !defined( _POSIX_C_SOURCE )
#define _POSIX_C_SOURCE 1
#endif /* _POSIX_C_SOURCE */
#endif /* __WINDOWS__ */

/* int8_t already defined in Windows. */
#ifdef __WINDOWS__
# ifndef _DEFINED_INT8
# define _DEFINED_INT8 1
# endif /* _DEFINED_INT8 */
#endif /* __WINDOWS__ */

/* null device */
#ifndef ZEDA_NULL_DEVICE
# if defined( __WINDOWS__ ) && !defined( __CYGWIN__ )
#  define ZEDA_NULL_DEVICE "NUL"
# else
#  define ZEDA_NULL_DEVICE "/dev/null"
# endif
#endif /* ZEDA_NULL_DEVICE */

/* NetBSD and GNU C already defines uint and ulong in sys/types.h */
#if defined( _NETBSD_SOURCE ) || defined( __USE_GNU ) || defined( __USE_MISC )
#define _DEFINED_UINT 1
#endif

/* endian */
#if defined( __WINDOWS__ )
#define __BYTE_ORDER __BYTE_ORDER__
#define __BIG_ENDIAN __ORDER_BIG_ENDIAN__
#define __LITTLE_ENDIAN __ORDER_LITTLE_ENDIAN__
#elif defined( __APPLE__ )
#define __BYTE_ORDER __BYTE_ORDER__
#elif defined( __KERNEL__ )
/* asm/byteorder.h defines either __LITTLE_ENDIAN or __BIG_ENDIAN, which must not be defined both. */
# ifdef __LITTLE_ENDIAN
#  define __BYTE_ORDER __LITTLE_ENDIAN
# else
#  define __BYTE_ORDER __BIG_ENDIAN
# endif
#else
#include <endian.h>
#endif /* __WINDOWS__ || __APPLE__ || __KERNEL__ */

/* for symbol visibility in DLLs */
#ifdef __EXPORT
#undef __EXPORT
#endif

#if defined(__GNUC__) && (__GNUC__ * 100 + __GNUC_MINOR__) >= 303
# define __EXPORT extern __attribute__((visibility("default")))
#else
# define __EXPORT extern
#endif

#ifdef __FASTCALL
#undef __FASTCALL
#endif

#if defined(__WINDOWS__) && !defined(__CYGWIN__)
# define __FASTCALL __fastcall
#elif defined(__GNUC__) && (__GNUC__ * 100 + __GNUC_MINOR__) >= 303
# define __FASTCALL extern __attribute__((regparm(3)))
#else
# define __FASTCALL extern
#endif

#endif /* __ZEDA_COMPAT_H__ */
