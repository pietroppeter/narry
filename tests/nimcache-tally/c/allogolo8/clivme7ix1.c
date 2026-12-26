#define NIM_INTBITS 64
/* GENERATED CODE. DO NOT EDIT. */

#ifdef __cplusplus
#  if __cplusplus >= 201103L
#    /* nullptr is more type safe (less implicit conversions than 0) */
#    define NIM_NIL nullptr
#  else
#    // both `((void*)0)` and `NULL` would cause codegen to emit
#    // error: assigning to 'Foo *' from incompatible type 'void *'
#    // but codegen could be fixed if need. See also potential caveat regarding
#    // NULL.
#    // However, `0` causes other issues, see #13798
#    define NIM_NIL 0
#  endif
#else
#  include <stdbool.h>
#  define NIM_NIL NULL
#endif

#ifdef __cplusplus
#define NB8 bool
#elif (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901)
// see #13798: to avoid conflicts for code emitting `#include <stdbool.h>`
#define NB8 _Bool
#else
typedef unsigned char NB8; // best effort
#endif

/* Assembler-name prefix for `__asm__` symbol labels: Mach-O prepends an
   underscore to C identifiers, ELF/PE(x64) do not. Used via string-literal
   concatenation: __asm__(NIM_ASM_PREFIX "write"). */
#ifdef __APPLE__
#define NIM_ASM_PREFIX "_"
#else
#define NIM_ASM_PREFIX ""
#endif

/* The spin-wait hint behind `std/atomics`'s `cpuRelax` (the `CpuRelax`
   intrinsic row). A macro rather than a builtin named on the Nimony side,
   because WHICH instruction it is depends on the target the C compiler is
   configured for, which Nimony does not know: `__builtin_ia32_pause` does not
   exist off x86 and there is no ARM builtin portable across GCC and clang to
   name instead. Every arm is a hint and nothing more, so a target with no
   spelling for it gets an empty statement — the loop still spins correctly,
   it just does not tell the core it is waiting. */
#if defined(__GNUC__) || defined(__clang__)
#  if defined(__i386__) || defined(__x86_64__)
#    define NIM_CPU_RELAX() __builtin_ia32_pause()
#  elif defined(__aarch64__) || defined(__arm__)
#    define NIM_CPU_RELAX() __asm__ __volatile__("yield" ::: "memory")
#  else
#    define NIM_CPU_RELAX() ((void)0)
#  endif
#elif defined(_MSC_VER) && (defined(_M_IX86) || defined(_M_X64))
#  include <intrin.h>
#  define NIM_CPU_RELAX() _mm_pause()
#else
#  define NIM_CPU_RELAX() ((void)0)
#endif

typedef unsigned char NC8;

typedef float NF32;
typedef double NF64;
#if defined(__BORLANDC__) || defined(_MSC_VER)
typedef signed char NI8;
typedef signed short int NI16;
typedef signed int NI32;
typedef __int64 NI64;
/* XXX: Float128? */
typedef unsigned char NU8;
typedef unsigned short int NU16;
typedef unsigned int NU32;
typedef unsigned __int64 NU64;
#elif defined(HAVE_STDINT_H)
#ifndef USE_NIM_NAMESPACE
#  include <stdint.h>
#endif
typedef int8_t NI8;
typedef int16_t NI16;
typedef int32_t NI32;
typedef int64_t NI64;
typedef uint8_t NU8;
typedef uint16_t NU16;
typedef uint32_t NU32;
typedef uint64_t NU64;
#elif defined(HAVE_CSTDINT)
#ifndef USE_NIM_NAMESPACE
#  include <cstdint>
#endif
typedef std::int8_t NI8;
typedef std::int16_t NI16;
typedef std::int32_t NI32;
typedef std::int64_t NI64;
typedef std::uint8_t NU8;
typedef std::uint16_t NU16;
typedef std::uint32_t NU32;
typedef std::uint64_t NU64;
#else
/* Unknown compiler/version, do our best */
#ifdef __INT8_TYPE__
typedef __INT8_TYPE__ NI8;
#else
typedef signed char NI8;
#endif
#ifdef __INT16_TYPE__
typedef __INT16_TYPE__ NI16;
#else
typedef signed short int NI16;
#endif
#ifdef __INT32_TYPE__
typedef __INT32_TYPE__ NI32;
#else
typedef signed int NI32;
#endif
#ifdef __INT64_TYPE__
typedef __INT64_TYPE__ NI64;
#else
typedef long long int NI64;
#endif
/* XXX: Float128? */
#ifdef __UINT8_TYPE__
typedef __UINT8_TYPE__ NU8;
#else
typedef unsigned char NU8;
#endif
#ifdef __UINT16_TYPE__
typedef __UINT16_TYPE__ NU16;
#else
typedef unsigned short int NU16;
#endif
#ifdef __UINT32_TYPE__
typedef __UINT32_TYPE__ NU32;
#else
typedef unsigned int NU32;
#endif
#ifdef __UINT64_TYPE__
typedef __UINT64_TYPE__ NU64;
#else
typedef unsigned long long int NU64;
#endif
#endif

#ifdef NIM_INTBITS
#  if NIM_INTBITS == 64
typedef NI64 NI;
typedef NU64 NU;
#  elif NIM_INTBITS == 32
typedef NI32 NI;
typedef NU32 NU;
#  elif NIM_INTBITS == 16
typedef NI16 NI;
typedef NU16 NU;
#  elif NIM_INTBITS == 8
typedef NI8 NI;
typedef NU8 NU;
#  else
#    error "invalid bit width for int"
#  endif
#endif

#define NIM_TRUE true
#define NIM_FALSE false

#define _GNU_SOURCE

// Include math.h to use `NAN` that should be defined in C compilers supports C99.
#include <math.h>

// Define NAN in case math.h doesn't define it.
// NAN definition copied from math.h included in the Windows SDK version 10.0.14393.0
#ifndef NAN
#  ifndef _HUGE_ENUF
#    define _HUGE_ENUF  1e+300  // _HUGE_ENUF*_HUGE_ENUF must overflow
#  endif
#  define NAN_INFINITY ((float)(_HUGE_ENUF * _HUGE_ENUF))
#  define NAN ((float)(NAN_INFINITY * 0.0F))
#endif

#ifndef INF
#  ifdef INFINITY
#    define INF INFINITY
#  elif defined(HUGE_VAL)
#    define INF  HUGE_VAL
#  elif defined(_MSC_VER)
#    include <float.h>
#    define INF (DBL_MAX+DBL_MAX)
#  else
#    define INF (1.0 / 0.0)
#  endif
#endif

#if defined(__GNUC__) || defined(_MSC_VER)
#  define IL64(x) x##LL
#else /* works only without LL */
#  define IL64(x) ((NI64)x)
#endif


/* ------------ ignore typical warnings in Nim-generated files ------------- */
#if defined(__GNUC__) || defined(__clang__)
#  pragma GCC diagnostic ignored "-Wswitch-bool"
#  pragma GCC diagnostic ignored "-Wformat"
#  pragma GCC diagnostic ignored "-Wpointer-sign"
#  if defined(__clang__)
#    pragma GCC diagnostic ignored "-Wincompatible-pointer-types-discards-qualifiers"
#  else
#    pragma GCC diagnostic ignored "-Wdiscarded-qualifiers"
#  endif
#endif



/* ------------------------------------------------------------------- */
#ifdef  __cplusplus
#  define NIM_EXTERNC extern "C"
#else
#  define NIM_EXTERNC
#endif

#if defined(WIN32) || defined(_WIN32) /* only Windows has this mess... */
#  define N_LIB_PRIVATE
#  define N_CDECL(rettype, name) rettype __cdecl name
#  define N_STDCALL(rettype, name) rettype __stdcall name
#  define N_SYSCALL(rettype, name) rettype __syscall name
#  define N_FASTCALL(rettype, name) rettype __fastcall name
#  define N_THISCALL(rettype, name) rettype __thiscall name
#  define N_SAFECALL(rettype, name) rettype __stdcall name
/* function pointers with calling convention: */
#  define N_CDECL_PTR(rettype, name) rettype (__cdecl *name)
#  define N_STDCALL_PTR(rettype, name) rettype (__stdcall *name)
#  define N_SYSCALL_PTR(rettype, name) rettype (__syscall *name)
#  define N_FASTCALL_PTR(rettype, name) rettype (__fastcall *name)
#  define N_THISCALL_PTR(rettype, name) rettype (__thiscall *name)
#  define N_SAFECALL_PTR(rettype, name) rettype (__stdcall *name)

#  ifdef __EMSCRIPTEN__
#    define N_LIB_EXPORT  NIM_EXTERNC __declspec(dllexport) __attribute__((used))
#    define N_LIB_EXPORT_VAR  __declspec(dllexport) __attribute__((used))
#  else
#    define N_LIB_EXPORT  NIM_EXTERNC __declspec(dllexport)
#    define N_LIB_EXPORT_VAR  __declspec(dllexport)
#  endif
#  define N_LIB_IMPORT  extern __declspec(dllimport)
#else
#  define N_LIB_PRIVATE __attribute__((visibility("hidden")))
#  if defined(__GNUC__)
#    define N_CDECL(rettype, name) rettype name
#    define N_STDCALL(rettype, name) rettype name
#    define N_SYSCALL(rettype, name) rettype name
#    define N_FASTCALL(rettype, name) __attribute__((fastcall)) rettype name
#    define N_SAFECALL(rettype, name) rettype name
/*   function pointers with calling convention: */
#    define N_CDECL_PTR(rettype, name) rettype (*name)
#    define N_STDCALL_PTR(rettype, name) rettype (*name)
#    define N_SYSCALL_PTR(rettype, name) rettype (*name)
#    define N_FASTCALL_PTR(rettype, name) __attribute__((fastcall)) rettype (*name)
#    define N_SAFECALL_PTR(rettype, name) rettype (*name)
#  else
#    define N_CDECL(rettype, name) rettype name
#    define N_STDCALL(rettype, name) rettype name
#    define N_SYSCALL(rettype, name) rettype name
#    define N_FASTCALL(rettype, name) rettype name
#    define N_SAFECALL(rettype, name) rettype name
/*   function pointers with calling convention: */
#    define N_CDECL_PTR(rettype, name) rettype (*name)
#    define N_STDCALL_PTR(rettype, name) rettype (*name)
#    define N_SYSCALL_PTR(rettype, name) rettype (*name)
#    define N_FASTCALL_PTR(rettype, name) rettype (*name)
#    define N_SAFECALL_PTR(rettype, name) rettype (*name)
#  endif
#  ifdef __EMSCRIPTEN__
#    define N_LIB_EXPORT NIM_EXTERNC __attribute__((visibility("default"), used))
#    define N_LIB_EXPORT_VAR  __attribute__((visibility("default"), used))
#  else
#    define N_LIB_EXPORT NIM_EXTERNC __attribute__((visibility("default")))
#    define N_LIB_EXPORT_VAR  __attribute__((visibility("default")))
#  endif
#  define N_LIB_IMPORT  extern
#endif

#if defined(__BORLANDC__) || defined(_MSC_VER) || defined(WIN32) || defined(_WIN32)
/* these compilers have a fastcall so use it: */
#  define N_NIMCALL(rettype, name) rettype __fastcall name
#  define N_NIMCALL_PTR(rettype, name) rettype (__fastcall *name)
#else
#  define N_NIMCALL(rettype, name) rettype name /* no modifier */
#  define N_NIMCALL_PTR(rettype, name) rettype (*name)
#endif

#define N_NOCONV(rettype, name) rettype name
/* specify no calling convention */
#define N_NOCONV_PTR(rettype, name) rettype (*name)

/* calling convention mess ----------------------------------------------- */
#if defined(__GNUC__) || defined(__TINYC__)
  /* these should support C99's inline */
#  define N_INLINE(rettype, name) inline rettype name
#elif defined(__BORLANDC__) || defined(_MSC_VER)
/* Borland's compiler is really STRANGE here; note that the __fastcall
   keyword cannot be before the return type, but __inline cannot be after
   the return type, so we do not handle this mess in the code generator
   but rather here. */
#  define N_INLINE(rettype, name) __inline rettype name
#else /* others are less picky: */
#  define N_INLINE(rettype, name) rettype __inline name
#endif

#define N_INLINE_PTR(rettype, name) rettype (*name)

#if defined(__GNUC__) || defined(__ICC__)
#  define N_NOINLINE __attribute__((__noinline__))
#elif defined(_MSC_VER)
#  define N_NOINLINE __declspec(noinline)
#else
#  define N_NOINLINE
#endif

#define N_NOINLINE_PTR(rettype, name) rettype (*name)

#if defined(_MSC_VER)
#  define NIM_ALIGN(x)  __declspec(align(x))
#  define NIM_ALIGNOF(x) __alignof(x)
#else
#  define NIM_ALIGN(x)  __attribute__((aligned(x)))
#  define NIM_ALIGNOF(x) __alignof__(x)
#endif

#include <stddef.h>


/*
  NIM_THREADVAR declaration based on
  https://stackoverflow.com/questions/18298280/how-to-declare-a-variable-as-thread-local-portably
*/
#if defined _WIN32
#  if defined _MSC_VER || defined __BORLANDC__
#    define NIM_THREADVAR __declspec(thread)
#  else
#    define NIM_THREADVAR __thread
#  endif
#elif defined _WIN32 && ( \
       defined _MSC_VER || \
       defined __ICL || \
       defined __BORLANDC__ )
#  define NIM_THREADVAR __declspec(thread)
#elif defined(__TINYC__) || defined(__GENODE__)
#  define NIM_THREADVAR
/* note that ICC (linux) and Clang are covered by __GNUC__ */
#elif defined __GNUC__ || \
       defined __SUNPRO_C || \
       defined __xlC__
#  define NIM_THREADVAR __thread
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112 && !defined __STDC_NO_THREADS__
#  define NIM_THREADVAR _Thread_local
#else
#  error "Cannot define NIM_THREADVAR"
#endif

/* define NIM_STATIC_ASSERT */
#if defined(__cplusplus)
#define NIM_STATIC_ASSERT(x, msg) static_assert((x), msg)
#else
#define NIM_STATIC_ASSERT(x, msg) _Static_assert((x), msg)
#endif

// Test to see if Nim and the C compiler agree on the size of a pointer.
NIM_STATIC_ASSERT(sizeof(NI) == sizeof(void*) && NIM_INTBITS == sizeof(NI)*8, "Pointer size mismatch between Nim and C/C++ backend. You probably need to setup the backend compiler for target CPU.");

N_INLINE(NB8, _Qlengc_div_sll_overflow)(long long int a, long long int b, long long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  if (a == (long long int)(((unsigned long long int)1) << (sizeof(long long int) * 8 - 1)) && b == -1) {
    *res = a;
    return NIM_TRUE;
  }
  *res = a / b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_div_sl_overflow)(long int a, long int b, long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  if (a == (long int)(((unsigned long int)1) << (sizeof(long int) * 8 - 1)) && b == -1) {
    *res = a;
    return NIM_TRUE;
  }
  *res = a / b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_div_ull_overflow)(unsigned long long int a, unsigned long long int b, unsigned long long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE; /* Overflow: division by zero */
  }
  *res = a / b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_div_ul_overflow)(unsigned long int a, unsigned long int b, unsigned long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a / b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_mod_sll_overflow)(long long int a, long long int b, long long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  if (a == (long long int)(((unsigned long long int)1) << (sizeof(long long int) * 8 - 1)) && b == -1) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a % b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_mod_sl_overflow)(long int a, long int b, long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  if (a == (long int)(((unsigned long int)1) << (sizeof(long int) * 8 - 1)) && b == -1) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a % b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_mod_ull_overflow)(unsigned long long int a, unsigned long long int b, unsigned long long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a % b;
  return NIM_FALSE;
}

N_INLINE(NB8, _Qlengc_mod_ul_overflow)(unsigned long int a, unsigned long int b, unsigned long int *res) {
  if (b == 0) {
    *res = 0;
    return NIM_TRUE;
  }
  *res = a % b;
  return NIM_FALSE;
}

/* Signed `div`/`mod` with a divisor of -1: `low(T) div -1` wraps to `low(T)`
   and `low(T) mod -1` is 0. C leaves `MIN / -1` and `MIN % -1` undefined
   (`-fwrapv` covers only `+`, `-` and `*`) and x86's `idiv` traps on them.
   `static`: a C99 `inline` definition alone leaves a call that is not
   inlined (`-O0`) without a definition to link against. */
#define NIM_SDIVMOD(bits) \
static N_INLINE(NI##bits, _Qlengc_sdiv##bits)(NI##bits a, NI##bits b) { \
  return b == -1 ? (NI##bits)(0u - (NU##bits)a) : (NI##bits)(a / b); \
} \
static N_INLINE(NI##bits, _Qlengc_smod##bits)(NI##bits a, NI##bits b) { \
  return b == -1 ? (NI##bits)0 : (NI##bits)(a % b); \
}
NIM_SDIVMOD(8)
NIM_SDIVMOD(16)
NIM_SDIVMOD(32)
NIM_SDIVMOD(64)
#undef NIM_SDIVMOD
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I18339747890511100671_clivme7ix1 = {
  .fullLen_0 = IL64(44108), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function clip\012case int8/scalars\012tol 0\012in x int8 32 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 -45 69 -55 40 -6 45 -89 77 114 -44 -76 79 0 50 116 -98\012arg min int 2\012arg max int 9\012out int8 32 : 2 2 2 3 7 9 9 9 9 2 2 2 2 2 2 2 2 9 2 9 2 9 2 9 9 2 2 9 2 9 9 2\012case int8/min-only\012tol 0\012in x int8 32 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 -45 69 -55 40 -6 45 -89 77 114 -44 -76 79 0 50 116 -98\012arg min int 2\012arg max none\012out int8 32 : 2 2 2 3 7 10 127 126 63 2 2 2 2 2 2 2 2 69 2 40 2 45 2 77 114 2 2 79 2 50 116 2\012case int8/max-only\012tol 0\012in x int8 32 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 -45 69 -55 40 -6 45 -89 77 114 -44 -76 79 0 50 116 -98\012arg min none\012arg max int 9\012out int8 32 : 0 1 2 3 7 9 9 9 9 -1 -2 -3 -7 -10 -128 -127 -45 9 -55 9 -6 9 -89 9 9 -44 -76 9 0 9 9 -98\012case int8/arrays\012tol 0\012in x int8 3,4 : 127 -128 -83 -63 -70 50 65 63 91 74 49 -43\012in min int8 4 : 127 -128 29 -74\012in max int8 4 : 127 -128 29 54\012out int8 3,4 : 127 -128 29 -63 127 -128 29 54 127 -128 29 -43\012case int16/scalars\012tol 0\012in x int16 32 : 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 -91 91 -13 -50 -39 -34 -95 67 18204 -354 -18540 21866 18560 32628 -13140 -9721\012arg min int 2\012arg max int 9\012out int16 32 : 2 2 2 3 7 9 9 9 9 2 2 2 2 2 2 2 2 9 2 2 2 2 2 9 9 2 2 9 9 9 2 2\012case int16/min-only\012tol 0\012in x int16 32 : 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 -91 91 -13 -50 -39 -34 -95 67 18204 -354 -18540 21866 18560 32628 -13140 -9721\012arg min int 2\012arg max none\012out int16 32 : 2 2 2 3 7 10 32767 32766 16383 2 2 2 2 2 2 2 2 91 2 2 2 2 2 67 18204 2 2 21866 18560 32628 2 2\012case int16/max-only\012tol 0\012in x int16 32 : 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 -91 91 -13 -50 -39 -34 -95 67 18204 -354 -18540 21866 18560 32628 -13140 -9721\012arg min none\012arg max int 9\012out int16 32 : 0 1 2 3 7 9 9 9 9 -1 -2 -3 -7 -10 -32768 -32767 -91 9 -13 -50 -39 -34 -95 9 9 -354 -18540 9 9 9 -13140 -9721\012case int16/arrays\012tol 0\012in x int16 3,4 : 32767 -32768 49 -19 8 -65 -22 -53 11 19 -64 -40\012in min int16 4 : 32767 -32768 -75 -27\012in max int16 4 : 32767 -32768 -75 -27\012out int16 3,4 : 32767 -32768 -75 -27 32767 -32768 -75 -27 32767 -32768 -75 -27\012case int32/scalars\012tol 0\012in x int32 32 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 65 -49 19 28 -88 -7 60 -23 1937925353 -1088531720 326149123 -460838066 1587305004 -1398829107 -1702199708 -1691010602\012arg min int 2\012arg max int 9\012out int32 32 : 2 2 2 3 7 9 9 9 9 2 2 2 2 2 2 2 9 2 9 9 2 2 9 2 9 2 9 2 9 2 2 2\012case int32/min-only\012tol 0\012in x int32 32 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 65 -49 19 28 -88 -7 60 -23 1937925353 -1088531720 326149123 -460838066 1587305004 -1398829107 -1702199708 -1691010602\012arg min int 2\012arg max none\012out int32 32 : 2 2 2 3 7 10 2147483647 2147483646 1073741823 2 2 2 2 2 2 2 65 2 19 28 2 2 60 2 1937925353 2 326149123 2 1587305004 2 2 2\012case int32/max-only\012tol 0\012in x int32 32 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 65 -49 19 28 -88 -7 60 -23 1937925353 -1088531720 326149123 -460838066 1587305004 -1398829107 -1702199708 -1691010602\012arg min none\012arg max int 9\012out int32 32 : 0 1 2 3 7 9 9 9 9 -1 -2 -3 -7 -10 -2147483648 -2147483647 9 -49 9 9 -88 -7 9 -23 9 -1088531720 9 -460838066 9 -1398829107 -1702199708 -1691010602\012case int32/arrays\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -98 -67 16 97 70 77 52 96 81 97\012in min int32 4 : 2147483647 -2147483648 42 -91\012in max int32 4 : 2147483647 -2147483648 42 -18\012out int32 3,4 : 2147483647 -2147483648 42 -67 2147483647 -2147483648 42 -18 2147483647 -2147483648 42 -18\012case int64/scalars\012tol 0\012in x int64 32 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 84 -70 -13 96 -46 16 -92 17 2582196851610288440 1375841933802045000 4290616844174175284 1262870535859202900 102503197718027832 423598437245628866 486645455224362980 1397286771483660491\012arg min int 2\012arg max int 9\012out int64 32 : 2 2 2 3 7 9 9 9 9 2 2 2 2 2 2 2 9 2 2 9 2 9 2 9 9 9 9 9 9 9 9 9\012case int64/min-only\012tol 0\012in x int64 32 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 84 -70 -13 96 -46 16 -92 17 2582196851610288440 1375841933802045000 4290616844174175284 1262870535859202900 102503197718027832 423598437245628866 486645455224362980 1397286771483660491\012arg min int 2\012arg max none\012out int64 32 : 2 2 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 2 2 2 2 2 2 2 84 2 2 96 2 16 2 17 2582196851610288440 1375841933802045000 4290616844174175284 1262870535859202900 102503197718027832 423598437245628866 486645455224362980 1397286771483660491\012case int64/max-only\012tol 0\012in x int64 32 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 84 -70 -13 96 -46 16 -92 17 2582196851610288440 1375841933802045000 4290616844174175284 1262870535859202900 102503197718027832 423598437245628866 486645455224362980 1397286771483660491\012arg min none\012arg max int 9\012out int64 32 : 0 1 2 3 7 9 9 9 9 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 9 -70 -13 9 -46 9 -92 9 9 9 9 9 9 9 9 9\012case int64/arrays\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 33 10 22 -66 -1 51 81 11 -54 28\012in min int64 4 : 9223372036854775807 -9223372036854775808 87 24\012in max int64 4 : 9223372036854775807 -9223372036854775808 99 24\012out int64 3,4 : 9223372036854775807 -9223372036854775808 87 24 9223372036854775807 -9223372036854775808 87 24 9223372036854775807 -9223372036854775808 87 24\012case uint8/scalars\012tol 0\012in x uint8 25 : 0 1 2 3 7 10 255 254 127 88 68 29 37 16 47 2 55 63 72 56 146 216 213 136 19\012arg min int 2\012arg max int 9\012out uint8 25 : 2 2 2 3 7 9 9 9 9 9 9 9 9 9 9 2 9 9 9 9 9 9 9 9 9\012case uint8/min-only\012tol 0\012in x uint8 25 : 0 1 2 3 7 10 255 254 127 88 68 29 37 16 47 2 55 63 72 56 146 216 213 136 19\012arg min int 2\012arg max none\012out uint8 25 : 2 2 2 3 7 10 255 254 127 88 68 29 37 16 47 2 55 63 72 56 146 216 213 136 19\012case uint8/max-only\012tol 0\012in x uint8 25 : 0 1 2 3 7 10 255 254 127 88 68 29 37 16 47 2 55 63 72 56 146 216 213 136 19\012arg min none\012arg max int 9\012out uint8 25 : 0 1 2 3 7 9 9 9 9 9 9 9 9 9 9 2 9 9 9 9 9 9 9 9 9\012case uint8/arrays\012tol 0\012in x uint8 3,4 : 255 0 76 18 99 65 23 91 6 96 21 43\012in min uint8 4 : 255 0 1 12\012in max uint8 4 : 255 0 2 56\012out uint8 3,4 : 255 0 2 18 255 0 2 56 255 0 2 43\012case uint16/scalars\012tol 0\012in x uint16 25 : 0 1 2 3 7 10 65535 65534 32767 7 52 85 26 64 41 77 3 37140 24590 39871 17608 59843 26364 36071 22692\012arg min int 2\012arg max int 9\012out uint16 25 : 2 2 2 3 7 9 9 9 9 7 9 9 9 9 9 9 3 9 9 9 9 9 9 9 9\012case uint16/min-only\012tol 0\012in x uint16 25 : 0 1 2 3 7 10 65535 65534 32767 7 52 85 26 64 41 77 3 37140 24590 39871 17608 59843 26364 36071 22692\012arg min int 2\012arg max none\012out uint16 25 : 2 2 2 3 7 10 65535 65534 32767 7 52 85 26 64 41 77 3 37140 24590 39871 17608 59843 26364 36071 22692\012case uint16/max-only\012tol 0\012in x uint16 25 : 0 1 2 3 7 10 65535 65534 32767 7 52 85 26 64 41 77 3 37140 24590 39871 17608 59843 26364 36071 22692\012arg min none\012arg max int 9\012out uint16 25 : 0 1 2 3 7 9 9 9 9 7 9 9 9 9 9 9 3 9 9 9 9 9 9 9 9\012case uint16/arrays\012tol 0\012in x uint16 3,4 : 65535 0 99 5 54 73 12 28 94 34 3 71\012in min uint16 4 : 65535 0 45 78\012in max uint16 4 : 65535 0 73 78\012out uint16 3,4 : 65535 0 73 78 65535 0 45 78 65535 0 45 78\012case uint32/scalars\012tol 0\012in x uint32 25 : 0 1 2 3 7 10 4294967295 4294967294 2147483647 51 93 75 35 82 50 57 50 75171048 4068588557 959674533 804806986 4115198212 3163919618 3945165202 1025188004\012arg min int 2\012arg max int 9\012out uint32 25 : 2 2 2 3 7 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9\012case uint32/min-only\012tol 0\012in x uint32 25 : 0 1 2 3 7 10 4294967295 4294967294 2147483647 51 93 75 35 82 50 57 50 75171048 4068588557 959674533 804806986 4115198212 3163919618 3945165202 1025188004\012arg min int 2\012arg max none\012out uint32 25 : 2 2 2 3 7 10 4294967295 4294967294 2147483647 51 93 75 35 82 50 57 50 75171048 4068588557 959674533 804806986 4115198212 3163919618 3945165202 1025188004\012case uint32/max-only\012tol 0\012in x uint32 25 : 0 1 2 3 7 10 4294967295 4294967294 2147483647 51 93 75 35 82 50 57 50 75171048 4068588557 959674533 804806986 4115198212 3163919618 3945165202 1025188004\012arg min none\012arg max int 9\012out uint32 25 : 0 1 2 3 7 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9 9\012case uint32/arrays\012tol 0\012in x uint32 3,4 : 4294967295 0 31 30 47 9 13 32 56 84 57 46\012in min uint32 4 : 4294967295 0 20 51\012in max uint32 4 : 4294967295 0 20 51\012out uint32 3,4 : 4294967295 0 20 51 4294967295 0 20 51 4294967295 0 20 51\012case uint64/scalars\012tol 0\012in x uint64 25 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 86 4 99 99 96 37 5 39 6580947119042590 85695601216670088 1798988333092572246 5158981427352971400 2148454930158105192 3252403262378797218 3734479648886388008 1490742944566557460\012arg min int 2\012arg max int 9\012out uint64 25 : 2 2 2 3 7 9 9 9 9 9 4 9 9 9 9 5 9 9 9 9 9 9 9 9 9\012case uint64/min-only\012tol 0\012in x uint64 25 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 86 4 99 99 96 37 5 39 6580947119042590 85695601216670088 1798988333092572246 5158981427352971400 2148454930158105192 3252403262378797218 3734479648886388008 1490742944566557460\012arg min int 2\012arg max none\012out uint64 25 : 2 2 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 86 4 99 99 96 37 5 39 6580947119042590 85695601216670088 1798988333092572246 5158981427352971400 2148454930158105192 3252403262378797218 3734479648886388008 1490742944566557460\012case uint64/max-only\012tol 0\012in x uint64 25 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 86 4 99 99 96 37 5 39 6580947119042590 85695601216670088 1798988333092572246 5158981427352971400 2148454930158105192 3252403262378797218 3734479648886388008 1490742944566557460\012arg min none\012arg max int 9\012out uint64 25 : 0 1 2 3 7 9 9 9 9 9 4 9 9 9 9 5 9 9 9 9 9 9 9 9 9\012case uint64/arrays\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 20 16 47 3 78 8 79 75 20 91\012in min uint64 4 : 18446744073709551615 0 23 20\012in max uint64 4 : 18446744073709551615 0 23 63\012out uint64 3,4 : 18446744073709551615 0 23 20 18446744073709551615 0 23 20 18446744073709551615 0 23 63\012case float32/scalars\012tol 0\012in x float32 48 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 bdd07fe1 bf8e6277 3ef10e00 bf308254 bf1cb3b7 becd8eb6 bfe80580 3e12a2c7 3fcc7b2a 3faac062 3f84a3a6 bfbbea60 4b9360bb c190f6a9 2a961b77 2f0995c3 44779909 c968e3a9 51594aa5 bcc42411 388cb23d aec43b9e b106375d d3d87365\012arg min float bfe0000000000000\012arg max float 3ff4000000000000\012out float32 48 : 00000000 80000000 3f800000 bf000000 3dcccccd 3f000000 3fa00000 3fa00000 bf000000 3fa00000 3eaaaaab 3fa00000 3fa00000 3fa00000 bf000000 00800000 00000001 34000000 3f800001 3fa00000 3fa00000 3fa00000 bf000000 7fc00000 bdd07fe1 bf000000 3ef10e00 bf000000 bf000000 becd8eb6 bf000000 3e12a2c7 3fa00000 3fa00000 3f84a3a6 bf000000 3fa00000 bf000000 2a961b77 2f0995c3 3fa00000 bf000000 3fa00000 bcc42411 388cb23d aec43b9e b106375d bf000000\012case float32/min-only\012tol 0\012in x float32 48 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 bdd07fe1 bf8e6277 3ef10e00 bf308254 bf1cb3b7 becd8eb6 bfe80580 3e12a2c7 3fcc7b2a 3faac062 3f84a3a6 bfbbea60 4b9360bb c190f6a9 2a961b77 2f0995c3 44779909 c968e3a9 51594aa5 bcc42411 388cb23d aec43b9e b106375d d3d87365\012arg min float bfe0000000000000\012arg max none\012out float32 48 : 00000000 80000000 3f800000 bf000000 3dcccccd 3f000000 3fc00000 40200000 bf000000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff bf000000 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 bf000000 7fc00000 bdd07fe1 bf000000 3ef10e00 bf000000 bf000000 becd8eb6 bf000000 3e12a2c7 3fcc7b2a 3faac062 3f84a3a6 bf000000 4b9360bb bf000000 2a961b77 2f0995c3 44779909 bf000000 51594aa5 bcc42411 388cb23d aec43b9e b106375d bf000000\012case float32/max-only\012tol 0\012in x float32 48 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 bdd07fe1 bf8e6277 3ef10e00 bf308254 bf1cb3b7 becd8eb6 bfe80580 3e12a2c7 3fcc7b2a 3faac062 3f84a3a6 bfbbea60 4b9360bb c190f6a9 2a961b77 2f0995c3 44779909 c968e3a9 51594aa5 bcc42411 388cb23d aec43b9e b106375d d3d87365\012arg min none\012arg max float 3ff4000000000000\012out float32 48 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fa00000 3fa00000 c0200000 3fa00000 3eaaaaab 3fa00000 3fa00000 3fa00000 ff7fffff 00800000 00000001 34000000 3f800001 3fa00000 3fa00000 3fa00000 ff800000 7fc00000 bdd07fe1 bf8e6277 3ef10e00 bf308254 bf1cb3b7 becd8eb6 bfe80580 3e12a2c7 3fa00000 3fa00000 3f84a3a6 bfbbea60 3fa00000 c190f6a9 2a961b77 2f0995c3 3fa00000 c968e3a9 3fa00000 bcc42411 388cb23d aec43b9e b106375d d3d87365\012case float32/arrays\012tol 0\012in x float32 3,4 : 3fb3efda bfd711f3 3f52a7a4 bfed4592 bf7c832c 3e78efa6 bf95f90c 3e9436bd bf691fc5 3e0338d1 3ea3a744 3f8c013b\012in min float32 4 : bf954a61 3f48c7c7 3f6a4cf4 bdbd3d4d\012in max float32 4 : bf382b1c 3f48c7c7 3f6a4cf4 bdbd3d4d\012out float32 3,4 : bf382b1c 3f48c7c7 3f6a4cf4 bdbd3d4d bf7c832c 3f48c7c7 3f6a4cf4 bdbd3d4d bf691fc5 3f48c7c7 3f6a4cf4 bdbd3d4d\012case float64/scalars\012tol 0\012in x float64 48 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 bffede2183f938e8 3fe9326b36c6f890 bff7adfae41b6272 3fd72d13e7dfdd58 3ff6e6e7c97193a8 bff508f0b5cd8834 bfea981ea201065c 3ffbf715a5caeb22 3fe7fc913e396628 3fc666acf884b530 3fed31b967ea8ef8 bff15a9fc4988e2e 41a6f864640a3695 413464746a167377 3f638b07fb2f9ef6 4217c488878d85af c03220734fd6bebe 40eede6920058f67 bef1b6e87f01a396 c19605489392d103 3fba3592e888d03a bea41b32fdf2674d c16fbe2a43afadfa bebed1eb4aac65e6\012arg min float bfe0000000000000\012arg max float 3ff4000000000000\012out float64 48 : 0000000000000000 8000000000000000 3ff0000000000000 bfe0000000000000 3fb999999999999a 3fe0000000000000 3ff4000000000000 3ff4000000000000 bfe0000000000000 3ff4000000000000 3fd5555555555555 3ff4000000000000 3ff4000000000000 3ff4000000000000 bfe0000000000000 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 3ff4000000000000 3ff4000000000000 3ff4000000000000 bfe0000000000000 7ff8000000000000 bfe0000000000000 3fe9326b36c6f890 bfe0000000000000 3fd72d13e7dfdd58 3ff4000000000000 bfe0000000000000 bfe0000000000000 3ff4000000000000 3fe7fc913e396628 3fc666acf884b530 3fed31b967ea8ef8 bfe0000000000000 3ff4000000000000 3ff4000000000000 3f638b07fb2f9ef6 3ff4000000000000 bfe0000000000000 3ff4000000000000 bef1b6e87f01a396 bfe0000000000000 3fba3592e888d03a bea41b32fdf2674d bfe0000000000000 bebed1eb4aac65e6\012case float64/min-only\012tol 0\012in x float64 48 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 bffede2183f938e8 3fe9326b36c6f890 bff7adfae41b6272 3fd72d13e7dfdd58 3ff6e6e7c97193a8 bff508f0b5cd8834 bfea981ea201065c 3ffbf715a5caeb22 3fe7fc913e396628 3fc666acf884b530 3fed31b967ea8ef8 bff15a9fc4988e2e 41a6f864640a3695 413464746a167377 3f638b07fb2f9ef6 4217c488878d85af c03220734fd6bebe 40eede6920058f67 bef1b6e87f01a396 c19605489392d103 3fba3592e888d03a bea41b32fdf2674d c16fbe2a43afadfa bebed1eb4aac65e6\012arg min float bfe0000000000000\012arg max none\012out float64 48 : 0000000000000000 8000000000000000 3ff0000000000000 bfe0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 bfe0000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff bfe0000000000000 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 bfe0000000000000 7ff8000000000000 bfe0000000000000 3fe9326b36c6f890 bfe0000000000000 3fd72d13e7dfdd58 3ff6e6e7c97193a8 bfe0000000000000 bfe0000000000000 3ffbf715a5caeb22 3fe7fc913e396628 3fc666acf884b530 3fed31b967ea8ef8 bfe0000000000000 41a6f864640a3695 413464746a167377 3f638b07fb2f9ef6 4217c488878d85af bfe0000000000000 40eede6920058f67 bef1b6e87f01a396 bfe0000000000000 3fba3592e888d03a bea41b32fdf2674d bfe0000000000000 bebed1eb4aac65e6\012case float64/max-only\012tol 0\012in x float64 48 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 bffede2183f938e8 3fe9326b36c6f890 bff7adfae41b6272 3fd72d13e7dfdd58 3ff6e6e7c97193a8 bff508f0b5cd8834 bfea981ea201065c 3ffbf715a5caeb22 3fe7fc913e396628 3fc666acf884b530 3fed31b967ea8ef8 bff15a9fc4988e2e 41a6f864640a3695 413464746a167377 3f638b07fb2f9ef6 4217c488878d85af c03220734fd6bebe 40eede6920058f67 bef1b6e87f01a396 c19605489392d103 3fba3592e888d03a bea41b32fdf2674d c16fbe2a43afadfa bebed1eb4aac65e6\012arg min none\012arg max float 3ff4000000000000\012out float64 48 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff4000000000000 3ff4000000000000 c004000000000000 3ff4000000000000 3fd5555555555555 3ff4000000000000 3ff4000000000000 3ff4000000000000 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 3ff4000000000000 3ff4000000000000 3ff4000000000000 fff0000000000000 7ff8000000000000 bffede2183f938e8 3fe9326b36c6f890 bff7adfae41b6272 3fd72d13e7dfdd58 3ff4000000000000 bff508f0b5cd8834 bfea981ea201065c 3ff4000000000000 3fe7fc913e396628 3fc666acf884b530 3fed31b967ea8ef8 bff15a9fc4988e2e 3ff4000000000000 3ff4000000000000 3f638b07fb2f9ef6 3ff4000000000000 c03220734fd6bebe 3ff4000000000000 bef1b6e87f01a396 c19605489392d103 3fba3592e888d03a bea41b32fdf2674d c16fbe2a43afadfa bebed1eb4aac65e6\012case float64/arrays\012tol 0\012in x float64 3,4 : 3fdbf9c85c5cb858 3ff861ae5f42065c 3fed5867645e3088 bfd66223a3c607a0 bfdcaee3a9553c80 3fffc7f4cd564684 3ff405f79a15054c bfc1a1c8548f7570 bff1d888665e1630 3febbf2d480eda34 bffd8c74c0b874ac 3ff0cce158cc02f8\012in min float64 4 : 3ff2a582b262c4f0 3fc7a8c62edddbe0 bfd1dab7bf38b3f0 3fc2a236eaf0d650\012in max float64 4 : 3ffd572ff3204b1e 3ff85a90c3849428 3ff2ad08da630164 3fe46265caca09c0\012out float64 3,4 : 3ff2a582b262c4f0 3ff85a90c3849428 3fed5867645e3088 3fc2a236eaf0d650 3ff2a582b262c4f0 3ff85a90c3849428 3ff2ad08da630164 3fc2a236eaf0d650 3ff2a582b262c4f0 3febbf2d480eda34 bfd1dab7bf38b3f0 3fe46265caca09c0\012case int8/float-bounds\012tol 0\012in x int8 3 : 1 5 9\012arg min float 4004000000000000\012arg max float 401e000000000000\012out float64 3 : 4004000000000000 4014000000000000 401e000000000000\012case int8/number-0.5-7\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012arg min float 3fe0000000000000\012arg max int 7\012out float64 2,3 : 401c000000000000 3fe0000000000000 4010000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case int8/number-2-7.5\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012arg min int 2\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 4000000000000000 4010000000000000 4000000000000000 4000000000000000 4000000000000000\012case int8/number-0.5-none\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012arg min float 3fe0000000000000\012arg max none\012out float64 2,3 : 405fc00000000000 3fe0000000000000 4010000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case int8/number-none-7.5\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012arg min none\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 c060000000000000 4010000000000000 c052800000000000 c050800000000000 c053400000000000\012case int8/number-array-7\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012in min int8 3 : 127 -128 29\012arg max int 7\012out int8 2,3 : 7 -128 7 7 -66 7\012case int8/number-array-7.5\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012in min int8 3 : 127 -128 29\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 c060000000000000 401e000000000000 401e000000000000 c050800000000000 401e000000000000\012case int8/number-array-none\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012in min int8 3 : 127 -128 29\012arg max none\012out int8 2,3 : 127 -128 29 127 -66 29\012case int8/number-2-array\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012arg min int 2\012in max float32 3 : bf5edbce beaa3c7e 3f1de381\012out float32 2,3 : bf5edbce beaa3c7e 3f1de381 bf5edbce beaa3c7e 3f1de381\012case int8/number-0.5-array\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012arg min float 3fe0000000000000\012in max float32 3 : bf5edbce beaa3c7e 3f1de381\012out float32 2,3 : bf5edbce beaa3c7e 3f1de381 bf5edbce beaa3c7e 3f000000\012case int8/number-none-array\012tol 0\012in x int8 2,3 : 127 -128 4 -74 -66 -77\012arg min none\012in max float32 3 : bf5edbce beaa3c7e 3f1de381\012out float32 2,3 : bf5edbce c3000000 3f1de381 c2940000 c2840000 c29a0000\012case int16/number-0.5-7\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012arg min float 3fe0000000000000\012arg max int 7\012out float64 2,3 : 401c000000000000 3fe0000000000000 401c000000000000 401c000000000000 3fe0000000000000 401c000000000000\012case int16/number-2-7.5\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012arg min int 2\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 4000000000000000 401e000000000000 401e000000000000 4000000000000000 401e000000000000\012case int16/number-0.5-none\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012arg min float 3fe0000000000000\012arg max none\012out float64 2,3 : 40dfffc000000000 3fe0000000000000 4056c00000000000 4031000000000000 3fe0000000000000 4057400000000000\012case int16/number-none-7.5\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012arg min none\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 c0e0000000000000 401e000000000000 401e000000000000 c046000000000000 401e000000000000\012case int16/number-array-7\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012in min int16 3 : 32767 -32768 -75\012arg max int 7\012out int16 2,3 : 7 -32768 7 7 -44 7\012case int16/number-array-7.5\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012in min int16 3 : 32767 -32768 -75\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 c0e0000000000000 401e000000000000 401e000000000000 c046000000000000 401e000000000000\012case int16/number-array-none\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012in min int16 3 : 32767 -32768 -75\012arg max none\012out int16 2,3 : 32767 -32768 91 32767 -44 93\012case int16/number-2-array\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012arg min int 2\012in max float32 3 : 3fa390e1 bf94613a bf9d7add\012out float32 2,3 : 3fa390e1 bf94613a bf9d7add 3fa390e1 bf94613a bf9d7add\012case int16/number-0.5-array\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012arg min float 3fe0000000000000\012in max float32 3 : 3fa390e1 bf94613a bf9d7add\012out float32 2,3 : 3fa390e1 bf94613a bf9d7add 3fa390e1 bf94613a bf9d7add\012case int16/number-none-array\012tol 0\012in x int16 2,3 : 32767 -32768 91 17 -44 93\012arg min none\012in max float32 3 : 3fa390e1 bf94613a bf9d7add\012out float32 2,3 : 3fa390e1 c7000000 bf9d7add 3fa390e1 c2300000 bf9d7add\012case int32/number-0.5-7\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg min float 3fe0000000000000\012arg max int 7\012out float64 2,3 : 401c000000000000 3fe0000000000000 401c000000000000 401c000000000000 401c000000000000 3fe0000000000000\012case int32/number-2-7.5\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg min int 2\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 4000000000000000 401e000000000000 401e000000000000 401e000000000000 4000000000000000\012case int32/number-0.5-none\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg min float 3fe0000000000000\012arg max none\012out float64 2,3 : 41dfffffffc00000 3fe0000000000000 4038000000000000 404b800000000000 4036000000000000 3fe0000000000000\012case int32/number-none-7.5\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg min none\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 c1e0000000000000 401e000000000000 401e000000000000 401e000000000000 c055400000000000\012case int32/number-array-7\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012in min int32 3 : 2147483647 -2147483648 42\012arg max int 7\012out int32 2,3 : 7 -2147483648 7 7 7 7\012case int32/number-array-7.5\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012in min int32 3 : 2147483647 -2147483648 42\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 c1e0000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case int32/number-array-none\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012in min int32 3 : 2147483647 -2147483648 42\012arg max none\012out int32 2,3 : 2147483647 -2147483648 42 2147483647 22 42\012case int32/number-2-array\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg min int 2\012in max float32 3 : 3f9141f3 3fb8f533 3f9329c0\012out float64 2,3 : 3ff2283e60000000 3ff71ea660000000 3ff2653800000000 3ff2283e60000000 3ff71ea660000000 3ff2653800000000\012case int32/number-0.5-array\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg min float 3fe0000000000000\012in max float32 3 : 3f9141f3 3fb8f533 3f9329c0\012out float64 2,3 : 3ff2283e60000000 3fe0000000000000 3ff2653800000000 3ff2283e60000000 3ff71ea660000000 3fe0000000000000\012case int32/number-none-array\012tol 0\012in x int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg min none\012in max float32 3 : 3f9141f3 3fb8f533 3f9329c0\012out float64 2,3 : 3ff2283e60000000 c1e0000000000000 3ff2653800000000 3ff2283e60000000 3ff71ea660000000 c055400000000000\012case int64/number-0.5-7\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg min float 3fe0000000000000\012arg max int 7\012out float64 2,3 : 401c000000000000 3fe0000000000000 3fe0000000000000 401c000000000000 401c000000000000 401c000000000000\012case int64/number-2-7.5\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg min int 2\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 4000000000000000 4000000000000000 401e000000000000 401e000000000000 401e000000000000\012case int64/number-0.5-none\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg min float 3fe0000000000000\012arg max none\012out float64 2,3 : 43e0000000000000 3fe0000000000000 3fe0000000000000 4028000000000000 4052400000000000 403f000000000000\012case int64/number-none-7.5\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg min none\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 c3e0000000000000 c053400000000000 401e000000000000 401e000000000000 401e000000000000\012case int64/number-array-7\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012in min int64 3 : 9223372036854775807 -9223372036854775808 87\012arg max int 7\012out int64 2,3 : 7 -9223372036854775808 7 7 7 7\012case int64/number-array-7.5\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012in min int64 3 : 9223372036854775807 -9223372036854775808 87\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 c3e0000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case int64/number-array-none\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012in min int64 3 : 9223372036854775807 -9223372036854775808 87\012arg max none\012out int64 2,3 : 9223372036854775807 -9223372036854775808 87 9223372036854775807 73 87\012case int64/number-2-array\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg min int 2\012in max float32 3 : bdedb40c bfc40264 3f51e855\012out float64 2,3 : bfbdb68180000000 bff8804c80000000 3fea3d0aa0000000 bfbdb68180000000 bff8804c80000000 3fea3d0aa0000000\012case int64/number-0.5-array\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg min float 3fe0000000000000\012in max float32 3 : bdedb40c bfc40264 3f51e855\012out float64 2,3 : bfbdb68180000000 bff8804c80000000 3fe0000000000000 bfbdb68180000000 bff8804c80000000 3fea3d0aa0000000\012case int64/number-none-array\012tol 0\012in x int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg min none\012in max float32 3 : bdedb40c bfc40264 3f51e855\012out float64 2,3 : bfbdb68180000000 c3e0000000000000 c053400000000000 bfbdb68180000000 bff8804c80000000 3fea3d0aa0000000\012case uint8/number-0.5-7\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012arg min float 3fe0000000000000\012arg max int 7\012out float64 2,3 : 401c000000000000 3fe0000000000000 401c000000000000 401c000000000000 401c000000000000 401c000000000000\012case uint8/number-2-7.5\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012arg min int 2\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 4000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint8/number-0.5-none\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012arg min float 3fe0000000000000\012arg max none\012out float64 2,3 : 406fe00000000000 3fe0000000000000 4057400000000000 4046800000000000 4024000000000000 403c000000000000\012case uint8/number-none-7.5\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012arg min none\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 0000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint8/number-array-7\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012in min uint8 3 : 255 0 1\012arg max int 7\012out uint8 2,3 : 7 0 7 7 7 7\012case uint8/number-array-7.5\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012in min uint8 3 : 255 0 1\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 0000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint8/number-array-none\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012in min uint8 3 : 255 0 1\012arg max none\012out uint8 2,3 : 255 0 93 255 10 28\012case uint8/number-2-array\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012arg min int 2\012in max float32 3 : bfa2fb77 bf3d83b6 bdbfe439\012out float32 2,3 : bfa2fb77 bf3d83b6 bdbfe439 bfa2fb77 bf3d83b6 bdbfe439\012case uint8/number-0.5-array\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012arg min float 3fe0000000000000\012in max float32 3 : bfa2fb77 bf3d83b6 bdbfe439\012out float32 2,3 : bfa2fb77 bf3d83b6 bdbfe439 bfa2fb77 bf3d83b6 bdbfe439\012case uint8/number-none-array\012tol 0\012in x uint8 2,3 : 255 0 93 45 10 28\012arg min none\012in max float32 3 : bfa2fb77 bf3d83b6 bdbfe439\012out float32 2,3 : bfa2fb77 bf3d83b6 bdbfe439 bfa2fb77 bf3d83b6 bdbfe439\012case uint16/number-0.5-7\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012arg min float 3fe0000000000000\012arg max int 7\012out float64 2,3 : 401c000000000000 3fe0000000000000 4000000000000000 401c000000000000 401c000000000000 401c000000000000\012case uint16/number-2-7.5\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012arg min int 2\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 4000000000000000 4000000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint16/number-0.5-none\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012arg min float 3fe0000000000000\012arg max none\012out float64 2,3 : 40efffe000000000 3fe0000000000000 4000000000000000 404f800000000000 404d800000000000 4026000000000000\012case uint16/number-none-7.5\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012arg min none\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 0000000000000000 4000000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint16/number-array-7\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012in min uint16 3 : 65535 0 45\012arg max int 7\012out uint16 2,3 : 7 0 7 7 7 7\012case uint16/number-array-7.5\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012in min uint16 3 : 65535 0 45\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 0000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint16/number-array-none\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012in min uint16 3 : 65535 0 45\012arg max none\012out uint16 2,3 : 65535 0 45 65535 59 45\012case uint16/number-2-array\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012arg min int 2\012in max float32 3 : bd41a8cf 3f518167 3fc30521\012out float32 2,3 : bd41a8cf 3f518167 3fc30521 bd41a8cf 3f518167 3fc30521\012case uint16/number-0.5-array\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012arg min float 3fe0000000000000\012in max float32 3 : bd41a8cf 3f518167 3fc30521\012out float32 2,3 : bd41a8cf 3f000000 3fc30521 bd41a8cf 3f518167 3fc30521\012case uint16/number-none-array\012tol 0\012in x uint16 2,3 : 65535 0 2 63 59 11\012arg min none\012in max float32 3 : bd41a8cf 3f518167 3fc30521\012out float32 2,3 : bd41a8cf 00000000 3fc30521 bd41a8cf 3f518167 3fc30521\012case uint32/number-0.5-7\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012arg min float 3fe0000000000000\012arg max int 7\012out float64 2,3 : 401c000000000000 3fe0000000000000 401c000000000000 401c000000000000 401c000000000000 401c000000000000\012case uint32/number-2-7.5\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012arg min int 2\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 4000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint32/number-0.5-none\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012arg min float 3fe0000000000000\012arg max none\012out float64 2,3 : 41efffffffe00000 3fe0000000000000 4054800000000000 404c800000000000 4024000000000000 4053000000000000\012case uint32/number-none-7.5\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012arg min none\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 0000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint32/number-array-7\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012in min uint32 3 : 4294967295 0 20\012arg max int 7\012out uint32 2,3 : 7 0 7 7 7 7\012case uint32/number-array-7.5\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012in min uint32 3 : 4294967295 0 20\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 0000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint32/number-array-none\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012in min uint32 3 : 4294967295 0 20\012arg max none\012out uint32 2,3 : 4294967295 0 82 4294967295 10 76\012case uint32/number-2-array\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012arg min int 2\012in max float32 3 : 3e33e7b5 bf7e2d06 bf36121e\012out float64 2,3 : 3fc67cf6a0000000 bfefc5a0c0000000 bfe6c243c0000000 3fc67cf6a0000000 bfefc5a0c0000000 bfe6c243c0000000\012case uint32/number-0.5-array\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012arg min float 3fe0000000000000\012in max float32 3 : 3e33e7b5 bf7e2d06 bf36121e\012out float64 2,3 : 3fc67cf6a0000000 bfefc5a0c0000000 bfe6c243c0000000 3fc67cf6a0000000 bfefc5a0c0000000 bfe6c243c0000000\012case uint32/number-none-array\012tol 0\012in x uint32 2,3 : 4294967295 0 82 57 10 76\012arg min none\012in max float32 3 : 3e33e7b5 bf7e2d06 bf36121e\012out float64 2,3 : 3fc67cf6a0000000 bfefc5a0c0000000 bfe6c243c0000000 3fc67cf6a0000000 bfefc5a0c0000000 bfe6c243c0000000\012case uint64/number-0.5-7\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg min float 3fe0000000000000\012arg max int 7\012out float64 2,3 : 401c000000000000 3fe0000000000000 401c000000000000 401c000000000000 401c000000000000 401c000000000000\012case uint64/number-2-7.5\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg min int 2\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 4000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint64/number-0.5-none\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg min float 3fe0000000000000\012arg max none\012out float64 2,3 : 43f0000000000000 3fe0000000000000 4037000000000000 4043000000000000 4057c00000000000 403a000000000000\012case uint64/number-none-7.5\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg min none\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 0000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint64/number-array-7\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012in min uint64 3 : 18446744073709551615 0 23\012arg max int 7\012out uint64 2,3 : 7 0 7 7 7 7\012case uint64/number-array-7.5\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012in min uint64 3 : 18446744073709551615 0 23\012arg max float 401e000000000000\012out float64 2,3 : 401e000000000000 0000000000000000 401e000000000000 401e000000000000 401e000000000000 401e000000000000\012case uint64/number-array-none\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012in min uint64 3 : 18446744073709551615 0 23\012arg max none\012out uint64 2,3 : 18446744073709551615 0 23 18446744073709551615 95 26\012case uint64/number-2-array\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg min int 2\012in max float32 3 : bf66a146 3c7133eb bfcf0297\012out float64 2,3 : bfecd428c0000000 3f8e267d60000000 bff9e052e0000000 bfecd428c0000000 3f8e267d60000000 bff9e052e0000000\012case uint64/number-0.5-array\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg min float 3fe0000000000000\012in max float32 3 : bf66a146 3c7133eb bfcf0297\012out float64 2,3 : bfecd428c0000000 3f8e267d60000000 bff9e052e0000000 bfecd428c0000000 3f8e267d60000000 bff9e052e0000000\012case uint64/number-none-array\012tol 0\012in x uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg min none\012in max float32 3 : bf66a146 3c7133eb bfcf0297\012out float64 2,3 : bfecd428c0000000 0000000000000000 bff9e052e0000000 bfecd428c0000000 3f8e267d60000000 bff9e052e0000000\012case float32/number-0.5-7\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg min float 3fe0000000000000\012arg max int 7\012out float32 2,3 : 3f000000 3fe82f73 3fa8db35 3f000000 3fa2c29e 3f000000\012case float32/number-2-7.5\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg min int 2\012arg max float 401e000000000000\012out float32 2,3 : 40000000 40000000 40000000 40000000 40000000 40000000\012case float32/number-0.5-none\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg min float 3fe0000000000000\012arg max none\012out float32 2,3 : 3f000000 3fe82f73 3fa8db35 3f000000 3fa2c29e 3f000000\012case float32/number-none-7.5\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg min none\012arg max float 401e000000000000\012out float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012case float32/number-array-7\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012in min float32 3 : bf954a61 3f48c7c7 3f6a4cf4\012arg max int 7\012out float32 2,3 : bf954a61 3fe82f73 3fa8db35 bf954a61 3fa2c29e 3f6a4cf4\012case float32/number-array-7.5\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012in min float32 3 : bf954a61 3f48c7c7 3f6a4cf4\012arg max float 401e000000000000\012out float32 2,3 : bf954a61 3fe82f73 3fa8db35 bf954a61 3fa2c29e 3f6a4cf4\012case float32/number-array-none\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012in min float32 3 : bf954a61 3f48c7c7 3f6a4cf4\012arg max none\012out float32 2,3 : bf954a61 3fe82f73 3fa8db35 bf954a61 3fa2c29e 3f6a4cf4\012case float32/number-2-array\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg min int 2\012in max float32 3 : bf382b1c bec37084 3ee79bfa\012out float32 2,3 : bf382b1c bec37084 3ee79bfa bf382b1c bec37084 3ee79bfa\012case float32/number-0.5-array\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg min float 3fe0000000000000\012in max float32 3 : bf382b1c bec37084 3ee79bfa\012out float32 2,3 : bf382b1c bec37084 3ee79bfa bf382b1c bec37084 3ee79bfa\012case float32/number-none-array\012tol 0\012in x float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg min none\012in max float32 3 : bf382b1c bec37084 3ee79bfa\012out float32 2,3 : bfb4f46f bec37084 3ee79bfa bfec32f6 bec37084 bfb08955\012case float64/number-0.5-7\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg min float 3fe0000000000000\012arg max int 7\012out float64 2,3 : 3fe0000000000000 3ff41b4425901172 3ffda27959cdea16 3fe0000000000000 3ff8c028b0103084 3ffa9bce89bc2c7c\012case float64/number-2-7.5\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg min int 2\012arg max float 401e000000000000\012out float64 2,3 : 4000000000000000 4000000000000000 4000000000000000 4000000000000000 4000000000000000 4000000000000000\012case float64/number-0.5-none\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg min float 3fe0000000000000\012arg max none\012out float64 2,3 : 3fe0000000000000 3ff41b4425901172 3ffda27959cdea16 3fe0000000000000 3ff8c028b0103084 3ffa9bce89bc2c7c\012case float64/number-none-7.5\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg min none\012arg max float 401e000000000000\012out float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012case float64/number-array-7\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012in min float64 3 : 3ff2a582b262c4f0 3fc7a8c62edddbe0 bfd1dab7bf38b3f0\012arg max int 7\012out float64 2,3 : 3ff2a582b262c4f0 3ff41b4425901172 3ffda27959cdea16 3ff2a582b262c4f0 3ff8c028b0103084 3ffa9bce89bc2c7c\012case float64/number-array-7.5\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012in min float64 3 : 3ff2a582b262c4f0 3fc7a8c62edddbe0 bfd1dab7bf38b3f0\012arg max float 401e000000000000\012out float64 2,3 : 3ff2a582b262c4f0 3ff41b4425901172 3ffda27959cdea16 3ff2a582b262c4f0 3ff8c028b0103084 3ffa9bce89bc2c7c\012case float64/number-array-none\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012in min float64 3 : 3ff2a582b262c4f0 3fc7a8c62edddbe0 bfd1dab7bf38b3f0\012arg max none\012out float64 2,3 : 3ff2a582b262c4f0 3ff41b4425901172 3ffda27959cdea16 3ff2a582b262c4f0 3ff8c028b0103084 3ffa9bce89bc2c7c\012case float64/number-2-array\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg min int 2\012in max float32 3 : 3feab980 3fc2d486 3f956847\012out float64 2,3 : 3ffd573000000000 3ff85a90c0000000 3ff2ad08e0000000 3ffd573000000000 3ff85a90c0000000 3ff2ad08e0000000\012case float64/number-0.5-array\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg min float 3fe0000000000000\012in max float32 3 : 3feab980 3fc2d486 3f956847\012out float64 2,3 : 3fe0000000000000 3ff41b4425901172 3ff2ad08e0000000 3fe0000000000000 3ff85a90c0000000 3ff2ad08e0000000\012case float64/number-none-array\012tol 0\012in x float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg min none\012in max float32 3 : 3feab980 3fc2d486 3f956847\012out float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ff2ad08e0000000 bff61d2ce89884c4 3ff85a90c0000000 3ff2ad08e0000000\012"}
;
string_0_sysvq0asl const clipCases_0_clivme7ix1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I18339747890511100671_clivme7ix1)}
;
