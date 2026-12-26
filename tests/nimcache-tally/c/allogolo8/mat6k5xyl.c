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
LongString_0_sysvq0asl const strlit_0_I2713675623182146477_mat6k5xyl = {
  .fullLen_0 = IL64(55878), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function matmul\012case int8/2x3@3x4\012tol 0\012in x1 int8 2,3 : 127 -128 -25 61 -58 16\012in x2 int8 3,4 : 127 -128 -62 64 -93 -29 -42 -13 84 -82 -64 58\012out int8 2,4 : 77 2 126 -106 -107 -14 -66 -46\012case int8/3@3\012tol 0\012in x1 int8 3 : 127 -128 92\012in x2 int8 3 : 127 -128 21\012out int8 - : -115\012case int8/2x3@3\012tol 0\012in x1 int8 2,3 : 127 -128 40 -52 -86 24\012in x2 int8 3 : 127 -128 -29\012out int8 2 : 121 124\012case int8/3@3x2\012tol 0\012in x1 int8 3 : 127 -128 38\012in x2 int8 3,2 : 127 -128 93 2 83 95\012out int8 2 : -45 -102\012case int8/1x1@1x1\012tol 0\012in x1 int8 1,1 : 127\012in x2 int8 1,1 : 127\012out int8 1,1 : 1\012case int8/2x2x3@3x2\012tol 0\012in x1 int8 2,2,3 : 127 -128 -47 -41 56 -6 -91 -85 -96 -64 84 -30\012in x2 int8 3,2 : 127 -128 65 -4 -51 -4\012out int8 2,2,2 : -34 60 19 -72 102 84 -114 40\012case int8/4x2@3x2x5\012tol 0\012in x1 int8 4,2 : 127 -128 38 -40 -30 -6 -45 -60\012in x2 int8 3,2,5 : 127 -128 9 -7 100 -59 95 -14 -49 92 58 85 -36 -11 -35 -22 -22 78 91 -86 -61 3 10 5 -97 -79 61 44 3 74\012out int8 3,4,5 : -127 0 119 7 -100 18 40 -122 -98 120 -128 -58 70 -8 32 -127 60 -77 -73 -36 -58 43 36 11 -93 12 14 120 38 62 -72 -114 100 40 30 -10 55 12 -101 79 61 -3 -10 -5 -31 74 -22 -100 70 10 0 56 -52 88 -94 61 45 -18 107 -75\012case int8/2x1x3x4@5x4x2\012tol 0\012in x1 int8 2,1,3,4 : 127 -128 -65 49 -45 36 -89 41 13 -54 59 32 34 -31 -96 -17 90 -4 -38 52 -73 26 34 67\012in x2 int8 5,4,2 : 127 -128 2 48 -15 55 -33 49 -2 -81 -59 -23 12 -30 32 58 96 -98 -27 -92 62 -32 -97 92 50 -38 -34 -86 53 17 -61 -83 36 -51 -39 80 -24 63 -60 11\012out int8 2,5,3,2 : 127 -22 -29 -6 114 45 -106 9 2 -71 28 19 -47 30 61 38 -68 -114 -84 -14 60 98 77 -63 -8 -49 -20 19 6 110 113 79 36 10 92 -127 65 109 -16 30 -116 -11 54 4 68 108 -69 110 -17 -127 -38 -102 93 -93 125 47 -92 -76 -30 -22\012case int8/0x3@3x2\012tol 0\012in x1 int8 0,3 :\012in x2 int8 3,2 : 127 -128 -23 26 10 28\012out int8 0,2 :\012case int8/2x0@0x3\012tol 0\012in x1 int8 2,0 :\012in x2 int8 0,3 :\012out int8 2,3 : 0 0 0 0 0 0\012case int8/5x7@7x6\012tol 0\012in x1 int8 5,7 : 127 -128 80 25 15 -97 91 87 12 12 -59 -90 49 98 99 13 56 -54 -53 -8 97 -54 64 98 55 41 37 49 -74 4 87 64 80 45 -19\012in x2 int8 7,6 : 127 -128 -69 70 -65 62 -21 80 20 -9 89 61 -26 95 -58 -79 -57 -96 35 15 41 -4 26 4 -41 73 2 99 -26 -89 -82 -35 3 80 -24 -14 9 60 -91 92 -26 -20\012out int8 5,6 : -86 -123 72 87 79 -95 14 -38 91 80 3 118 112 -27 2 10 -74 -124 -43 -75 127 -23 30 45 -5 126 -76 -13 -27 -98\012case int8/7@2x7x3\012tol 0\012in x1 int8 7 : 127 -128 54 22 -88 -44 -99\012in x2 int8 2,7,3 : 127 -128 -61 -84 -47 63 -67 -40 -63 59 98 68 -69 -74 -53 56 15 54 11 39 87 -97 -10 37 47 -79 7 59 92 -96 83 -33 -58 -75 18 84 -65 -55 76 -30 37 66\012out int8 2,3 : -56 -61 22 -125 17 41\012case int32/2x3@3x4\012tol 0\012in x1 int32 2,3 : 2147483647 -2147483648 49 -73 -22 -45\012in x2 int32 3,4 : 2147483647 -2147483648 46 -13 -23 21 -85 37 -44 60 28 58\012out int32 2,4 : 2147481493 2940 -2147482322 2855 -2147481089 2147480486 -2748 -2475\012case int32/3@3\012tol 0\012in x1 int32 3 : 2147483647 -2147483648 -54\012in x2 int32 3 : 2147483647 -2147483648 -85\012out int32 - : 4591\012case int32/2x3@3\012tol 0\012in x1 int32 2,3 : 2147483647 -2147483648 45 23 95 -22\012in x2 int32 3 : 2147483647 -2147483648 -75\012out int32 2 : -3374 1627\012case int32/3@3x2\012tol 0\012in x1 int32 3 : 2147483647 -2147483648 70\012in x2 int32 3,2 : 2147483647 -2147483648 68 1 2 38\012out int32 2 : 141 2660\012case int32/1x1@1x1\012tol 0\012in x1 int32 1,1 : 2147483647\012in x2 int32 1,1 : 2147483647\012out int32 1,1 : 1\012case int32/2x2x3@3x2\012tol 0\012in x1 int32 2,2,3 : 2147483647 -2147483648 -10 -43 25 7 37 -78 1 72 55 50\012in x2 int32 3,2 : 2147483647 -2147483648 66 72 -33 75\012out int32 2,2,2 : 331 2147482898 -2147482186 -2147481323 2147478430 2147478107 1908 7710\012case int32/4x2@3x2x5\012tol 0\012in x1 int32 4,2 : 2147483647 -2147483648 -50 -86 -79 -98 -11 46\012in x2 int32 3,2,5 : 2147483647 -2147483648 -79 -4 44 15 65 -36 -65 -19 10 33 -21 2 -45 56 -50 54 93 -12 -6 -70 29 8 -58 -8 38 90 -53 -56\012out int32 3,4,5 : -2147483647 0 -2147483569 -2147483644 2147483604 -1240 -5590 7046 5790 -566 2147482257 2147477278 9769 6686 -1614 -2147482947 -2147480658 -787 -2946 -1358 -10 2147483615 -2147483627 2147483646 -2147483603 -5316 2650 -3594 -8098 3282 -6278 2293 -3633 -9272 4731 2466 -2663 2715 4256 -57 6 70 2147483619 2147483640 58 988 232 -9190 4158 7716 1258 1806 -11111 4562 10070 -302 2518 3821 -2526 -1938\012case int32/2x1x3x4@5x4x2\012tol 0\012in x1 int32 2,1,3,4 : 2147483647 -2147483648 -33 -24 87 -32 17 -41 85 76 -90 99 76 -14 77 -7 10 0 74 76 62 0 14 -32\012in x2 int32 5,4,2 : 2147483647 -2147483648 -39 22 -82 -45 2 -59 75 -51 -48 -35 -76 19 79 -70 -36 -89 21 82 59 -71 96 4 -47 84 -73 72 -70 -17 -32 73 -56 -15 -72 -78 -21 21 82 61\012out int32 2,5,3,2 : -2147480989 -2147480747 2147483333 -2147482698 -2147479119 2147483529 -2147483111 1104 3530 -124 17388 -15635 2147479433 -2147481312 -6737 -11738 2730 5453 3125 -1275 -1631 1722 -6411 21369 -1219 2147481506 -6287 -953 -224 -3054 -5858 -3360 -5926 -7814 -1274 1258 -33 -1433 1130 -4424 1058 -656 841 -13407 11302 -5840 -4478 -6640 -7716 3556 -8082 5130 -2870 2634 -5439 1142 4118 6040 -6390 -2588\012case int32/0x3@3x2\012tol 0\012in x1 int32 0,3 :\012in x2 int32 3,2 : 2147483647 -2147483648 -8 -70 -56 59\012out int32 0,2 :\012case int32/2x0@0x3\012tol 0\012in x1 int32 2,0 :\012in x2 int32 0,3 :\012out int32 2,3 : 0 0 0 0 0 0\012case int32/5x7@7x6\012tol 0\012in x1 int32 5,7 : 2147483647 -2147483648 65 -29 75 45 77 -66 62 8 41 -70 -93 -83 -14 -63 47 20 -87 29 -56 85 24 90 -49 -76 76 -3 -59 -99 12 -70 26 -20 -50\012in x2 int32 7,6 : 2147483647 -2147483648 78 -62 -26 -99 93 66 27 63 48 82 -27 4 -30 50 -20 -39 18 62 27 -12 -81 -37 -82 50 -39 100 34 42 49 -86 -92 71 31 40 42 10 -17 -61 39 35\012out int32 5,6 : 2147480661 2147482760 2147472463 -2147473990 8023 -2147477366 4051 10334 10090 -634 -7289 224 -551 -10134 -1986 -4216 -9463 -10807 -2147474983 2147472188 -722 -691 766 -8401 2147467704 2147475342 -7849 3091 526 -1613\012case int32/7@2x7x3\012tol 0\012in x1 int32 7 : 2147483647 -2147483648 40 94 92 -98 92\012in x2 int32 2,7,3 : 2147483647 -2147483648 56 38 -4 15 5 53 91 -26 -18 -97 -6 -74 -75 -77 69 27 60 -6 0 70 -7 -95 -74 2 68 32 -73 -22 -55 -44 -39 61 39 67 -46 -98 85 -32 100 59\012out int32 2,3 : 10271 2147469954 2147468568 3216 -2147468305 2147482459\012case int64/2x3@3x4\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -69 -84 -41 -31\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 -21 14 -19 -36 -62 -99 -39 94 -27 -9\012out int64 2,4 : -9223372036854773116 9223372036854769322 -9223372036854773924 -9223372036854775201 2072 -1438 5143 3162\012case int64/3@3\012tol 0\012in x1 int64 3 : 9223372036854775807 -9223372036854775808 38\012in x2 int64 3 : 9223372036854775807 -9223372036854775808 35\012out int64 - : 1331\012case int64/2x3@3\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 14 -66 95 20\012in x2 int64 3 : 9223372036854775807 -9223372036854775808 27\012out int64 2 : 379 -9223372036854775202\012case int64/3@3x2\012tol 0\012in x1 int64 3 : 9223372036854775807 -9223372036854775808 -13\012in x2 int64 3,2 : 9223372036854775807 -9223372036854775808 -34 -19 -71 37\012out int64 2 : 924 -481\012case int64/1x1@1x1\012tol 0\012in x1 int64 1,1 : 9223372036854775807\012in x2 int64 1,1 : 9223372036854775807\012out int64 1,1 : 1\012case int64/2x2x3@3x2\012tol 0\012in x1 int64 2,2,3 : 9223372036854775807 -9223372036854775808 82 -66 -62 84 -90 -58 -59 -100 40 -35\012in x2 int64 3,2 : 9223372036854775807 -9223372036854775808 -74 83 21 7\012out int64 2,2,2 : 1723 574 6418 -4558 3143 -5227 -3595 3075\012case int64/4x2@3x2x5\012tol 0\012in x1 int64 4,2 : 9223372036854775807 -9223372036854775808 68 34 -1 81 78 26\012in x2 int64 3,2,5 : 9223372036854775807 -9223372036854775808 80 -1 96 99 -28 -85 25 -6 -16 14 -1 73 -61 37 -3 45 -75 10 48 -60 10 -17 1 -15 19 28 17 85\012out int64 3,4,5 : -9223372036854775807 -9223372036854775808 9223372036854775728 1 -96 3298 -952 2550 782 6324 -9223372036854767788 9223372036854773540 -6965 2026 -582 2496 -728 4030 572 7332 -9223372036854775792 9223372036854775794 1 -73 -9223372036854775747 170 850 1462 2414 -3808 3013 -257 3646 -6148 871 -286 1014 1092 3744 -4498 9223372036854775760 -9223372036854775748 -10 17 -1 2754 -3434 1632 -578 2958 -1263 1599 2258 1394 6884 3354 -4186 1508 -884 2288\012case int64/2x1x3x4@5x4x2\012tol 0\012in x1 int64 2,1,3,4 : 9223372036854775807 -9223372036854775808 21 -3 59 1 55 -48 64 41 67 95 -29 21 -11 3 100 33 81 75 83 67 -71 -12\012in x2 int64 5,4,2 : 9223372036854775807 -9223372036854775808 63 -3 59 50 65 -27 -86 -81 1 48 -11 45 66 -25 40 -35 31 60 75 91 -47 20 -38 100 6 71 62 9 57 -42 -60 -24 -98 -1 53 61 98 57\012out int64 2,5,3,2 : -9223372036854774763 1131 -9223372036854775679 -9223372036854771765 12647 662 9223372036854775465 -9223372036854774707 -8846 -1056 70 -2576 -9223372036854774132 -9223372036854773922 8772 2040 4391 8217 1169 -9223372036854775593 -1562 8482 7383 5924 879 -9223372036854774674 -5427 -798 5003 7925 -9223372036854774910 9223372036854775114 11633 1926 9223372036854774977 9223372036854772381 2834 2787 -4508 -4746 -7082 -6402 -1475 1334 7573 7351 636 -5586 717 -1634 5695 9922 -7838 12922 -607 175 2409 6783 -16485 -7074\012case int64/0x3@3x2\012tol 0\012in x1 int64 0,3 :\012in x2 int64 3,2 : 9223372036854775807 -9223372036854775808 39 -24 14 28\012out int64 0,2 :\012case int64/2x0@0x3\012tol 0\012in x1 int64 2,0 :\012in x2 int64 0,3 :\012out int64 2,3 : 0 0 0 0 0 0\012case int64/5x7@7x6\012tol 0\012in x1 int64 5,7 : 9223372036854775807 -9223372036854775808 -71 -49 -1 39 87 -15 -20 10 50 31 -27 -78 -63 -32 97 -2 14 -72 -68 72 -39 -94 29 81 96 41 -62 -32 -46 20 -10 -5 -32\012in x2 int64 7,6 : 9223372036854775807 -9223372036854775808 -41 20 58 -48 4 27 15 95 -52 -47 40 83 -57 -61 -10 -41 -65 -89 -33 -61 37 -44 -26 -22 -59 -67 17 -95 11 21 -10 -48 49 -53 4 0 27 54 94 -53\012out int64 5,6 : 1149 -691 7723 -9223372036854765615 8911 9223372036854774340 9223372036854771478 9223372036854770399 -5570 -10853 -6208 1670 -9223372036854773291 -9223372036854770263 -5302 -11249 -12716 6729 -6759 -11202 -3768 -6121 18152 -14001 -3129 -6347 3800 -3512 -4155 8397\012case int64/7@2x7x3\012tol 0\012in x1 int64 7 : 9223372036854775807 -9223372036854775808 86 -29 -16 -87 35\012in x2 int64 2,7,3 : 9223372036854775807 -9223372036854775808 84 -51 -94 75 -93 3 27 7 -78 88 -79 73 -81 42 -23 -57 -92 81 7 67 28 -86 70 35 -31 -23 -11 -85 100 -36 -58 67 -66 66 43 -65 -48 25 52 -47\012out int64 2,3 : 9223372036854761998 -9223372036854769620 -9223372036854769622 9223372036854766925 -9223372036854767207 9223372036854771741\012case uint8/2x3@3x4\012tol 0\012in x1 uint8 2,3 : 255 0 71 63 93 51\012in x2 uint8 3,4 : 255 0 37 37 87 85 93 59 72 82 9 25\012out uint8 2,4 : 249 190 90 202 180 55 175 133\012case uint8/3@3\012tol 0\012in x1 uint8 3 : 255 0 91\012in x2 uint8 3 : 255 0 16\012out uint8 - : 177\012case uint8/2x3@3\012tol 0\012in x1 uint8 2,3 : 255 0 42 97 19 43\012in x2 uint8 3 : 255 0 3\012out uint8 2 : 127 32\012case uint8/3@3x2\012tol 0\012in x1 uint8 3 : 255 0 60\012in x2 uint8 3,2 : 255 0 35 10 27 36\012out uint8 2 : 85 112\012case uint8/1x1@1x1\012tol 0\012in x1 uint8 1,1 : 255\012in x2 uint8 1,1 : 255\012out uint8 1,1 : 1\012case uint8/2x2x3@3x2\012tol 0\012in x1 uint8 2,2,3 : 255 0 16 84 1 3 41 21 36 0 42 89\012in x2 uint8 3,2 : 255 0 89 42 79 45\012out uint8 2,2,2 : 241 208 242 177 64 198 17 137\012case uint8/4x2@3x2x5\012tol 0\012in x1 uint8 4,2 : 255 0 4 94 75 87 34 70\012in x2 uint8 3,2,5 : 255 0 71 63 27 64 88 87 43 59 19 47 39 80 24 91 71 82 79 52 5 38 26 86 34 88 44 16 35 38\012out uint8 3,4,5 : 1 0 185 193 229 124 80 14 198 22 117 232 94 18 246 94 16 56 32 184 237 209 217 176 232 182 206 184 66 120 126 230 75 73 180 104 168 154 58 104 251 218 230 170 222 100 192 72 50 124 95 22 14 23 224 186 20 212 254 232\012case uint8/2x1x3x4@5x4x2\012tol 0\012in x1 uint8 2,1,3,4 : 255 0 93 68 99 88 40 13 70 46 30 50 47 51 100 85 21 80 73 4 48 65 60 26\012in x2 uint8 5,4,2 : 255 0 88 67 80 5 33 71 19 66 26 40 60 41 78 47 42 81 89 82 11 10 48 44 48 14 94 95 79 74 32 23 39 43 96 92 60 52 91 63\012out uint8 2,5,3,2 : 213 173 10 107 92 126 113 31 159 17 34 56 149 1 254 79 36 166 3 240 216 205 134 16 209 117 20 148 184 176 142 224 191 121 66 101 1 181 3 87 38 234 173 185 37 207 237 210 6 10 87 76 162 109 240 116 187 23 254 2\012case uint8/0x3@3x2\012tol 0\012in x1 uint8 0,3 :\012in x2 uint8 3,2 : 255 0 88 37 9 69\012out uint8 0,2 :\012case uint8/2x0@0x3\012tol 0\012in x1 uint8 2,0 :\012in x2 uint8 0,3 :\012out uint8 2,3 : 0 0 0 0 0 0\012case uint8/5x7@7x6\012tol 0\012in x1 uint8 5,7 : 255 0 38 30 37 10 24 22 87 30 53 19 83 77 3 3 77 77 76 20 96 39 91 86 40 2 84 90 24 89 99 55 64 62 62\012in x2 uint8 7,6 : 255 0 3 25 42 51 72 59 51 57 70 55 90 61 65 23 5 4 97 39 28 91 44 1 56 82 9 74 74 48 95 35 99 29 55 0 11 98 97 51 15 82\012out uint8 5,6 : 145 8 46 151 252 35 71 47 242 74 238 250 64 153 99 156 241 191 79 35 116 10 188 6 65 49 226 123 29 134\012case uint8/7@2x7x3\012tol 0\012in x1 uint8 7 : 255 0 69 36 60 98 74\012in x2 uint8 2,7,3 : 255 0 100 32 72 75 70 93 31 49 0 91 40 36 99 83 54 21 22 26 80 26 60 34 74 17 86 2 14 3 46 36 95 3 57 32 22 54 91 34 0 93\012out uint8 2,3 : 69 177 33 220 162 65\012case uint64/2x3@3x4\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 14 7 52 25\012in x2 uint64 3,4 : 18446744073709551615 0 5 71 25 39 85 31 80 31 15 30\012out uint64 2,4 : 1121 434 205 349 3293 2803 4830 2859\012case uint64/3@3\012tol 0\012in x1 uint64 3 : 18446744073709551615 0 57\012in x2 uint64 3 : 18446744073709551615 0 35\012out uint64 - : 1996\012case uint64/2x3@3\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 34 66 48 53\012in x2 uint64 3 : 18446744073709551615 0 34\012out uint64 2 : 1157 1736\012case uint64/3@3x2\012tol 0\012in x1 uint64 3 : 18446744073709551615 0 99\012in x2 uint64 3,2 : 18446744073709551615 0 55 66 93 11\012out uint64 2 : 9208 1089\012case uint64/1x1@1x1\012tol 0\012in x1 uint64 1,1 : 18446744073709551615\012in x2 uint64 1,1 : 18446744073709551615\012out uint64 1,1 : 1\012case uint64/2x2x3@3x2\012tol 0\012in x1 uint64 2,2,3 : 18446744073709551615 0 67 99 96 17 57 46 82 11 89 9\012in x2 uint64 3,2 : 18446744073709551615 0 54 29 52 11\012out uint64 2,2,2 : 3485 737 5969 2971 6691 2236 5263 2680\012case uint64/4x2@3x2x5\012tol 0\012in x1 uint64 4,2 : 18446744073709551615 0 7 71 75 44 33 49\012in x2 uint64 3,2,5 : 18446744073709551615 0 67 89 30 65 41 31 43 62 47 23 96 58 25 88 6 30 88 52 98 6 77 44 52 23 41 79 1 42\012out uint64 3,4,5 : 1 0 18446744073709551549 18446744073709551527 18446744073709551586 4608 2911 2670 3676 4612 2785 1804 6389 8567 4978 3152 2009 3730 5044 4028 18446744073709551569 18446744073709551593 18446744073709551520 18446744073709551558 18446744073709551591 6577 587 2802 6654 3867 7397 1989 8520 8222 4163 5863 1053 4638 6226 3373 18446744073709551518 18446744073709551610 18446744073709551539 18446744073709551572 18446744073709551564 2319 2953 6148 379 3346 8362 2254 9251 3344 5748 4361 2207 6412 1501 3774\012case uint64/2x1x3x4@5x4x2\012tol 0\012in x1 uint64 2,1,3,4 : 18446744073709551615 0 23 73 26 37 98 26 21 31 61 90 92 30 99 31 35 55 15 9 3 67 90 74\012in x2 uint64 5,4,2 : 18446744073709551615 0 60 99 53 19 18 74 94 64 13 0 100 70 100 91 73 47 3 55 95 24 22 88 14 14 24 24 57 26 96 22 73 70 88 48 75 33 73 28\012out uint64 2,5,3,2 : 2534 5839 7856 7449 6692 10888 9506 8189 15325 10890 17477 13804 3718 6929 11891 7897 9401 12076 8305 2190 9334 4372 13155 4604 6981 2733 14402 7558 15406 7491 7513 7145 4222 6396 10119 13819 22038 15639 6405 4109 17553 13226 16893 11078 4343 5822 10598 12498 10627 5264 3529 2398 13884 5618 19044 12015 9177 5837 18267 8468\012case uint64/0x3@3x2\012tol 0\012in x1 uint64 0,3 :\012in x2 uint64 3,2 : 18446744073709551615 0 66 37 77 85\012out uint64 0,2 :\012case uint64/2x0@0x3\012tol 0\012in x1 uint64 2,0 :\012in x2 uint64 0,3 :\012out uint64 2,3 : 0 0 0 0 0 0\012case uint64/5x7@7x6\012tol 0\012in x1 uint64 5,7 : 18446744073709551615 0 78 4 36 40 44 30 9 58 82 97 44 45 48 82 9 17 48 25 8 16 85 80 51 75 52 79 12 41 59 36 39 93 95\012in x2 uint64 7,6 : 18446744073709551615 0 66 83 42 24 78 24 3 76 46 34 87 46 9 13 25 13 91 88 31 87 34 73 42 13 25 92 59 46 11 81 81 25 36 66 49 20 58 4 15 69\012out uint64 5,6 : 11259 8528 7452 5767 6268 8614 19943 15825 13670 21266 13894 18237 11361 6687 7711 16885 10443 9708 25808 16975 14281 21781 15798 20370 18911 16806 16580 14304 12163 19564\012case uint64/7@2x7x3\012tol 0\012in x1 uint64 7 : 18446744073709551615 0 89 35 69 32 6\012in x2 uint64 2,7,3 : 18446744073709551615 0 47 24 17 40 73 94 73 49 35 1 23 86 7 100 27 17 67 39 1 11 36 77 81 70 1 86 71 0 83 85 26 7 6 31 8 48 11 78 48 80\012out uint64 2,3 : 13402 16623 7518 11755 11496 3804\012case bool/2x3@3x4\012tol 0\012in x1 bool 2,3 : 1 1 0 1 0 0\012in x2 bool 3,4 : 1 0 1 0 1 0 1 1 0 1 0 0\012out bool 2,4 : 1 0 1 1 1 0 1 0\012case bool/3@3\012tol 0\012in x1 bool 3 : 0 1 1\012in x2 bool 3 : 0 1 1\012out bool - : 1\012case bool/2x3@3\012tol 0\012in x1 bool 2,3 : 0 0 1 1 0 1\012in x2 bool 3 : 1 1 1\012out bool 2 : 1 1\012case bool/3@3x2\012tol 0\012in x1 bool 3 : 0 0 1\012in x2 bool 3,2 : 1 0 0 0 1 1\012out bool 2 : 1 1\012case bool/1x1@1x1\012tol 0\012in x1 bool 1,1 : 0\012in x2 bool 1,1 : 1\012out bool 1,1 : 0\012case bool/2x2x3@3x2\012tol 0\012in x1 bool 2,2,3 : 0 1 0 1 1 1 1 0 1 1 0 1\012in x2 bool 3,2 : 1 1 0 0 1 0\012out bool 2,2,2 : 0 0 1 1 1 1 1 1\012case bool/4x2@3x2x5\012tol 0\012in x1 bool 4,2 : 0 0 0 1 1 1 1 0\012in x2 bool 3,2,5 : 1 1 0 0 1 0 0 1 0 1 0 1 1 1 1 0 0 1 0 1 0 0 1 0 0 1 1 0 1 0\012out bool 3,4,5 : 0 0 0 0 0 0 0 1 0 1 1 1 1 0 1 1 1 0 0 1 0 0 0 0 0 0 0 1 0 1 0 1 1 1 1 0 1 1 1 1 0 0 0 0 0 1 1 0 1 0 1 1 1 1 0 0 0 1 0 0\012case bool/2x1x3x4@5x4x2\012tol 0\012in x1 bool 2,1,3,4 : 1 1 0 1 0 0 0 1 0 1 0 1 0 0 1 1 0 0 1 0 0 1 0 0\012in x2 bool 5,4,2 : 1 1 0 1 1 1 1 0 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 0 1 1 1 1 1 1 1 1 0 1 0 1 1 1 0 1\012out bool 2,5,3,2 : 1 1 1 0 1 1 1 1 0 1 1 1 0 1 0 0 0 1 1 1 1 1 1 1 0 1 0 1 0 1 1 1 1 1 0 1 1 1 1 1 1 0 1 0 1 0 0 1 1 1 1 1 1 1 1 1 1 1 0 1\012case bool/0x3@3x2\012tol 0\012in x1 bool 0,3 :\012in x2 bool 3,2 : 0 0 1 0 1 1\012out bool 0,2 :\012case bool/2x0@0x3\012tol 0\012in x1 bool 2,0 :\012in x2 bool 0,3 :\012out bool 2,3 : 0 0 0 0 0 0\012case bool/5x7@7x6\012tol 0\012in x1 bool 5,7 : 0 0 1 1 1 1 1 1 1 0 1 1 0 0 0 1 1 1 1 0 0 0 1 0 1 0 1 0 1 0 1 1 0 0 1\012in x2 bool 7,6 : 0 1 1 0 1 1 0 1 0 0 1 1 1 0 0 0 1 1 1 1 1 0 1 0 0 1 0 0 1 0 0 1 0 0 1 0 0 1 1 0 1 0\012out bool 5,6 : 1 1 1 0 1 1 1 1 1 0 1 1 1 1 1 0 1 1 1 1 1 0 1 1 1 1 1 0 1 1\012case bool/7@2x7x3\012tol 0\012in x1 bool 7 : 0 0 1 1 0 1 1\012in x2 bool 2,7,3 : 0 0 1 0 1 0 0 1 0 0 1 0 1 1 1 0 1 1 0 0 0 1 0 0 1 0 0 0 1 1 0 1 1 1 1 1 0 0 1 0 0 0\012out bool 2,3 : 0 1 1 0 1 1\012case float32/whole/2x3@3x4\012tol 0\012in x1 float32 2,3 : 42fe0000 c3000000 428a0000 42a00000 c2000000 c2b40000\012in x2 float32 3,4 : 42fe0000 c3000000 c2960000 c1400000 42500000 40a00000 c29c0000 c29a0000 40a00000 42c80000 c21c0000 c24c0000\012out float32 2,4 : 46196800 c61c3000 c50b8000 45966800 45fb7000 c6979000 40c00000 45be7000\012case float32/positive/2x3@3x4\012tol 4\012in x1 float32 2,3 : 3f021e52 3f8b8752 3f10acef 3f1d642f 3fb9884d 3f898ff9\012in x2 float32 3,4 : 3f3e9fc7 3f7679df 3f5f65d4 3fb0f372 3f91055c 3f817da7 3f1a5331 3f3a5b5a 3f805443 3f06ab15 3f33fe7b 3f06223f\012out float32 2,4 : 400b868a 3ff1d87d 3fbfbf32 3fe569a1 404b5c00 4027e9b1 400a9e92 401df6c6\012case float32/whole/3@3\012tol 0\012in x1 float32 3 : 42fe0000 c3000000 42080000\012in x2 float32 3 : 42fe0000 c3000000 c0a00000\012out float32 - : 46fcae00\012case float32/positive/3@3\012tol 4\012in x1 float32 3 : 3fb41479 3fbc4a33 3f4b4624\012in x2 float32 3 : 3f87c390 3f47b638 3f2b9869\012out float32 - : 404b026e\012case float32/whole/2x3@3\012tol 0\012in x1 float32 2,3 : 42fe0000 c3000000 41f00000 c1400000 c2c40000 c2a60000\012in x2 float32 3 : 42fe0000 c3000000 41000000\012out float32 2 : 46ffe200 4621d000\012case float32/positive/2x3@3\012tol 4\012in x1 float32 2,3 : 3fb05c4f 3f364206 3f65c1cd 3f0a0b80 3f0d2aed 3f7f94f4\012in x2 float32 3 : 3f6a64ef 3fa6a4dc 3fb1a921\012out float32 2 : 405bc870 40263b07\012case float32/whole/3@3x2\012tol 0\012in x1 float32 3 : 42fe0000 c3000000 c2080000\012in x2 float32 3,2 : 42fe0000 c3000000 42580000 40000000 c1800000 c0c00000\012out float32 2 : 46188400 c67ed000\012case float32/positive/3@3x2\012tol 4\012in x1 float32 3 : 3fb40623 3f600fcb 3fa77739\012in x2 float32 3,2 : 3f476ffd 3f4cf541 3f8a1361 3f562fb6 3fb3f50d 3f4a2afd\012out float32 2 : 4078452a 40390e84\012case float32/whole/1x1@1x1\012tol 0\012in x1 float32 1,1 : 42fe0000\012in x2 float32 1,1 : 42fe0000\012out float32 1,1 : 467c0400\012case float32/positive/1x1@1x1\012tol 4\012in x1 float32 1,1 : 3f268736\012in x2 float32 1,1 : 3f218d1b\012out float32 1,1 : 3ed22da6\012case float32/whole/2x2x3@3x2\012tol 0\012in x1 float32 2,2,3 : 42fe0000 c3000000 42be0000 c1400000 42600000 429c0000 c2960000 c2300000 42b60000 c1d00000 420c0000 42180000\012in x2 float32 3,2 : 42fe0000 c3000000 c1500000 c29c0000 3f800000 42180000\012out float32 2,2,2 : 468bc000 c5266000 c507e000 43040000 c60a7800 4680d400 c5687000 44ff4000\012case float32/positive/2x2x3@3x2\012tol 4\012in x1 float32 2,2,3 : 3f9c1809 3f8d210a 3f450fb9 3f82ca3a 3f9b7882 3f009e6a 3f765e4a 3f22bd4b 3f9f452c 3f4d1f23 3f32612a 3f203e80\012in x2 float32 3,2 : 3f623bc1 3fbe549f 3f6b83ca 3f1c0887 3f45d7ea 3f732e59\012out float32 2,2,2 : 402bf6a4 404ddc40 401a27f5 402f2a0b 4019675a 404007a6 3fea9bd2 400d7cd4\012case float32/whole/4x2@3x2x5\012tol 0\012in x1 float32 4,2 : 42fe0000 c3000000 c2920000 c1500000 c2b60000 c0c00000 429c0000 c2c60000\012in x2 float32 3,2,5 : 42fe0000 c3000000 41d00000 c2a20000 c1900000 423c0000 c1f00000 c2540000 42600000 42500000 42920000 c1f80000 c0a00000 41000000 42a60000 429a0000 c1100000 c0e00000 42140000 c2a60000 c0a00000 c2780000 c1500000 42b80000 428c0000 429a0000 c2040000 42100000 42860000 c2700000\012out float32 3,4,5 : 461e0400 c6420000 461d9800 c6885e00 c60bb800 c61a6800 46181800 c4972000 45a20800 441f8000 c638fc00 4638d000 c5000000 45dbd800 44a5c000 45a42800 c5db3000 45e35800 c6395800 c5ccc000 c4124000 c52e1000 43828000 c5688000 46a55a00 c5c5d000 4514c000 43e40000 c4852000 c59ba000 c5de0800 4533b000 43f88000 c46d8000 c5dc7800 c4f12000 c4bee000 43978000 c53df000 46658c00 c623ec00 c5642000 c5c39800 45424000 46817400 c41f0000 459ad800 43f08000 c5ed1800 c5875000 c0e00000 45b68000 4471c000 c6091800 c5bbd000 c5fa6800 c4c42000 c58f1000 4407c000 46322000\012case float32/positive/4x2@3x2x5\012tol 4\012in x1 float32 4,2 : 3f6eb634 3f9bffab 3fa2ff87 3f9f7455 3fa56c65 3fb8a1cd 3fbdd03a 3fbf1e4a\012in x2 float32 3,2,5 : 3f3a2979 3fb19336 3f54fd32 3f43a9bb 3f47466c 3f98bda1 3f9d914c 3f46325e 3f26f979 3f29333d 3f4213a6 3f75bba1 3f0b7fd2 3f1e2f19 3fb4bb68 3f7dce79 3f03820d 3f26fffc 3f5af974 3f37a2df 3f6eed75 3fb1c6bd 3f5fb121 3f94725f 3f993eaf 3fbc1f13 3f4202c9 3f8958c5 3fb68627 3fbc5221\012out float32 3,4,5 : 4008791f 4032cef5 3fdc13ed 3fc0f955 3fc403a7 401a6738 40533540 40018816 3fe49588 3fe8452f 402a4e9c 40646317 400c496c 3ff6dc16 3ffacc89 40370b92 40794c2b 4018f19a 4006ddac 4009092a 3ff525b0 3fc2b4bf 3fa6cdd5 3fcf2fe9 400c36f0 400cd45d 3fee5f8c 3fc0d702 3fed1c23 402c43cc 401a3ad4 3ffda292 3fd295fd 40021284 403701e1 4026b0b8 400c307e 3fe41b95 400c61bb 404a8d7c 402a5565 400dff5f 4007d763 40346f81 403a347a 40413d2a 402d9d29 401cc33b 405034d0 4056df37 4054df57 4038d6ae 402b548d 4063905b 406ad858 40650544 404c3bd7 40397757 407654de 407e377c\012case float32/whole/2x1x3x4@5x4x2\012tol 0\012in x1 float32 2,1,3,4 : 42fe0000 c3000000 c1980000 42ac0000 c2c00000 c2980000 c1a00000 c2540000 c2280000 42820000 41c00000 426c0000 42820000 41980000 c1200000 c1300000 41f00000 41880000 42240000 c2540000 c2b60000 41700000 41f80000 c2640000\012in x2 float32 5,4,2 : 42fe0000 c3000000 c24c0000 42900000 c29a0000 c2480000 c1a80000 c1800000 41300000 41700000 42580000 42820000 c2b20000 c2980000 42c80000 42be0000 c2440000 c1b00000 40400000 c22c0000 42b20000 42980000 c1800000 41800000 c1900000 c1880000 42920000 42100000 c2100000 c1f80000 c21c0000 41980000 42340000 42300000 41300000 c1880000 42ba0000 424c0000 c24c0000 c2a80000\012out float32 2,5,3,2 : 46ae5400 c6ca5400 c5b0f800 46076000 c6376000 45f74000 45954000 4547f000 c607a000 c61a9c00 45d4e000 45e68000 c6172800 45252000 455d8000 453c4000 45575000 44604000 c65f7000 c58e0000 c4812000 c4ba6000 45120000 45567000 c4e6c000 c3d68000 c586c800 43fa0000 c4f40000 c5d0e800 46017c00 c5c42000 4460c000 c56ea000 c6532000 463ce800 44bf6000 44f0a000 c5f0a800 c5ce2000 c6072800 c5ff0800 c5702000 c546f000 45406000 445b4000 45ff7800 452f1000 447b8000 c3a00000 44a18000 c5080000 45700000 422c0000 452cd000 45387000 45fba800 45ecb000 44e88000 4503e000\012case float32/positive/2x1x3x4@5x4x2\012tol 4\012in x1 float32 2,1,3,4 : 3f84ae06 3f8082c5 3f7a0f12 3fa4f7de 3fac1af3 3f9a295b 3f3ea0ad 3f8a6d93 3f9686ae 3f19f807 3f6137b5 3f994c26 3f8efca7 3faa4e2d 3f536fec 3f51496f 3f99d7b3 3f5abc3a 3f3ef80e 3f3124f7 3f96d8d1 3fa45734 3f56dc35 3faad74f\012in x2 float32 5,4,2 : 3f970abb 3f3e4686 3f08a224 3fa82c7b 3f6d83eb 3faadbb5 3f836ca0 3fa4c3bb 3f8ea2cb 3f35bb87 3f4cf460 3f91b3c1 3facc6b9 3f9dc718 3f9e729f 3f307c91 3f84ea2b 3f9fe21f 3f04e258 3f41e324 3f0cc626 3faea7b4 3f54cd39 3fab2e64 3f9cc1b3 3f818a11 3f58de1a 3f8e863a 3f1da13b 3f0433ef 3f7efba5 3fa06d75 3f18a79e 3fa03565 3f9bd205 3fa5d563 3f80bff5 3fa0c0a5 3fb18663 3fae231b\012out float32 2,5,3,2 : 407f44ae 40a1ad1d 4080fb7c 409ef869 40704b3d 408c2acd 409beda7 407e289e 4099ce03 407f49f9 408ec8ac 405b7d2c 404d2ed4 40a3920a 40551bd9 40a1ba87 4040cf50 40973f8d 408029ca 40892c9f 40867bc1 408e231c 406bcb0d 40742bf1 4093879a 40b280de 409089f6 40b4caa5 407ead7e 409f878d 4068934d 40977662 4051b85d 4079c0de 4087331e 40acd672 408dfad7 4078e8ac 4078c2b1 404e3b6d 40a40a10 408816ab 403effe0 4093f243 402b5394 4082ef0d 405d8439 40abfcd6 40745a5b 40820577 405608cc 405ae54b 408c111b 40975006 40880378 40a8af74 405de17e 408faa66 409ec0c3 40c043cc\012case float32/whole/0x3@3x2\012tol 0\012in x1 float32 0,3 :\012in x2 float32 3,2 : 42fe0000 c3000000 c20c0000 c2960000 425c0000 c2c60000\012out float32 0,2 :\012case float32/positive/0x3@3x2\012tol 4\012in x1 float32 0,3 :\012in x2 float32 3,2 : 3fa73993 3f9b2a9b 3faaeae4 3f44c81b 3f9277cd 3f957a10\012out float32 0,2 :\012case float32/whole/2x0@0x3\012tol 0\012in x1 float32 2,0 :\012in x2 float32 0,3 :\012out float32 2,3 : 00000000 00000000 00000000 00000000 00000000 00000000\012case float32/positive/2x0@0x3\012tol 4\012in x1 float32 2,0 :\012in x2 float32 0,3 :\012out float32 2,3 : 00000000 00000000 00000000 00000000 00000000 00000000\012case float32/whole/5x7@7x6\012tol 0\012in x1 float32 5,7 : 42fe0000 c3000000 42b20000 c25c0000 41880000 c1f00000 41b80000 41980000 428c0000 bf800000 42740000 42880000 c21c0000 c2b20000 42800000 c2b20000 c1c00000 42200000 c0400000 41200000 42be0000 c1700000 422c0000 c2c40000 41a80000 c2b20000 42640000 423c0000 41e00000 c24c0000 c2440000 c2880000 422c0000 425c0000 c2c80000\012in x2 float32 7,6 : 42fe0000 c3000000 c2440000 c2800000 42340000 42aa0000 42a40000 c2c60000 42b80000 42960000 c2300000 42bc0000 c23c0000 41f00000 c21c0000 42b80000 42bc0000 c28c0000 c2380000 41400000 c1980000 42bc0000 c2ba0000 c2a40000 c2ac0000 c2a80000 c2a20000 c0800000 c2860000 c2b20000 42c60000 42740000 427c0000 c29c0000 42480000 42be0000 429c0000 c28a0000 c29c0000 c2c40000 42400000 c2b00000\012out float32 5,6 : 44a7c000 c5c89800 c6c71c00 c6659000 46b5fa00 c6120000 c62fe400 c625c800 45526000 46a56000 c692a400 44a74000 46092000 c5a61000 c68a2a00 c696c200 45be0800 c6365400 46ada000 4527d000 466e4000 c6348400 c5267000 4685a200 c49c0000 45b5f000 4599c800 c62eac00 43918000 46832c00\012case float32/positive/5x7@7x6\012tol 4\012in x1 float32 5,7 : 3fb66faa 3f4a67be 3f030dd4 3f1a2ffe 3fbc34c6 3f1982c9 3faedf8f 3f7a2739 3fa5439d 3f815ead 3f5fbc3e 3fb121b0 3f953178 3f404bf9 3f763290 3f8f3b42 3f9d4287 3f5f5589 3fbcd9a8 3f56f67f 3faf5430 3fa44dca 3f12e95f 3fae3949 3facb7e4 3facf59b 3f874fed 3f84fe95 3f4d5f03 3f13d8a4 3f6c05ef 3fb631eb 3f9330cb 3f4957fb 3f1800d6\012in x2 float32 7,6 : 3fb52ef1 3f972743 3f537e65 3f74b012 3f616f78 3f2bc228 3f263d7d 3f9c929e 3f572323 3f59baac 3fa7209f 3f1d3118 3f3a3ed2 3f87fd8a 3f5a3b97 3f8df297 3f0c6e78 3f61f750 3faf78db 3f1ca688 3f0b19e3 3f42aba3 3f27b9a6 3fae333b 3fb4c262 3f21e8a8 3f8a0450 3f8190a7 3f77b2d4 3f91a2ce 3fa4bf27 3f3ea5a4 3f426278 3f751e24 3f1844cf 3fb12641 3fabb657 3f0b5f02 3fb7305b 3f396bb2 3facda25 3f6ed875\012out float32 5,6 : 41068f55 40b5dada 40d34062 40c3999f 40d2c9fc 40cfb4b0 4109dfa8 40cfcf0b 40d5cab5 40dc1b92 40d709d1 40ed6386 4112df62 40d4ba63 40ee3deb 40e5f682 40ea910c 40f72187 411b13d0 40d64ea4 40e5da9b 40ec41da 40db30bd 41038a6a 40f21779 40a47f6f 40ac9e9c 40b6b792 40a8fee2 40d3076b\012case float32/whole/7@2x7x3\012tol 0\012in x1 float32 7 : 42fe0000 c3000000 429e0000 c2540000 42840000 c2960000 42540000\012in x2 float32 2,7,3 : 42fe0000 c3000000 42ba0000 c2920000 42640000 40a00000 c2280000 429e0000 429a0000 42b60000 c2b60000 c20c0000 c2480000 42a60000 429e0000 c2920000 c1980000 40a00000 c1300000 42b00000 41100000 c0c00000 42480000 c2800000 41200000 41f00000 c2700000 41d00000 41880000 42300000 42480000 c1880000 42280000 41400000 c2300000 42ac0000 bf800000 c28a0000 428a0000 41f00000 42440000 c2380000\012out float32 2,3 : 4693d800 c4664000 46bed200 c3350000 46165800 c48de000\012case float32/positive/7@2x7x3\012tol 4\012in x1 float32 7 : 3fb9f9ec 3f8f7ac9 3f7dc2d6 3fb5873d 3fb3c0a0 3fbc3163 3f191cc4\012in x2 float32 2,7,3 : 3f9463b8 3f0f342b 3fae147b 3fac117a 3f8dc7a7 3f245dab 3f1acd20 3f4edd48 3f3a29cc 3f64766a 3f6a4314 3f00593a 3f0e740b 3fb61aeb 3f2e1051 3f99c522 3f8f5dd6 3f125b03 3f65d3eb 3f02ed8c 3f9e8b88 3f92e44d 3f22844e 3f512e71 3f83d9a3 3f1b2bf7 3f9f4656 3fb70218 3f081147 3facdf01 3fa4e567 3f8ac994 3f93f56d 3f15e000 3f6126c5 3f33f91d 3f14e614 3f42ece5 3f0abbf1 3f83e7a7 3f121e89 3fafda7d\012out float32 2,3 : 41024142 4101a8bf 40d53dac 4105c237 40cb986b 4102a746\012case float32/views\012tol 0\012in x1 float32 3,4 : 42840000 42c20000 c1980000 c2880000 c3000000 420c0000 bf800000 42500000 42fe0000 42c60000 42a60000 c2080000\012in x2 float32 4,3 : 42fe0000 42980000 424c0000 c3000000 c2440000 41b00000 42700000 c1880000 42500000 c1900000 c0e00000 c29c0000\012out float32 3,3 : c576e000 4484c000 46196000 c6a9c800 c6383800 c61a2800 460d6400 4562c000 46741c00\012case float64/whole/2x3@3x4\012tol 0\012in x1 float64 2,3 : 405fc00000000000 c060000000000000 4050000000000000 4055000000000000 401c000000000000 4041800000000000\012in x2 float64 3,4 : 405fc00000000000 c060000000000000 c055c00000000000 c047000000000000 c048800000000000 4014000000000000 4030000000000000 4058400000000000 3ff0000000000000 4031000000000000 4030000000000000 c043800000000000\012out float64 2,4 : 40d5f04000000000 c0cee00000000000 c0c7948000000000 c0d4448000000000 40c43c0000000000 c0c3c50000000000 c0b9ec0000000000 c0b1c60000000000\012case float64/positive/2x3@3x4\012tol 4\012in x1 float64 2,3 : 3fe53a8bf5ec6f4b 3fef6c55fbe5b388 3ff148cb2f10d040 3fef42fc524639ba 3ff0a3acfd81814a 3fe52bddefc8cf35\012in x2 float64 3,4 : 3fe81ab13b530550 3ff589a4e3a8f7fc 3ff0641170e92352 3fe8b217e62bd0a8 3fe6ad33cc0a9cae 3fe9b03c5bf99ffe 3ff797b1a2eebc30 3fe847a5a3ea8b0d 3ff60459f6519cf8 3fe19754c0664d11 3ff78370e2c8591c 3ff31a94ad92c37a\012out float64 2,4 : 400574f0d35c4527 4002337f20046474 400db88efd10a9ba 40045ffe97b5de3d 400310e45cd04de1 40041bd3585b4d12 400c0d64348fb148 4002a9e0b456ff45\012case float64/whole/3@3\012tol 0\012in x1 float64 3 : 405fc00000000000 c060000000000000 4040000000000000\012in x2 float64 3 : 405fc00000000000 c060000000000000 c04e000000000000\012out float64 - : 40dde04000000000\012case float64/positive/3@3\012tol 4\012in x1 float64 3 : 3ff7f7450d4fdaf6 3ff4267957c84662 3fe3490cb2b08cff\012in x2 float64 3 : 3fedb79b118e0e21 3ff392e61c83573c 3ff1d80ebf69da0c\012out float64 - : 400cd4a73d1ef4fe\012case float64/whole/2x3@3\012tol 0\012in x1 float64 2,3 : 405fc00000000000 c060000000000000 0000000000000000 c045000000000000 c050800000000000 4038000000000000\012in x2 float64 3 : 405fc00000000000 c060000000000000 4030000000000000\012out float64 2 : 40dfc04000000000 40ab540000000000\012case float64/positive/2x3@3\012tol 4\012in x1 float64 2,3 : 3fe2b5572334bfc5 3ff7814a36e86632 3ff421e847b8d483 3ff3e8435233d8d8 3ff506e857de5083 3fe86fa7f40594dc\012in x2 float64 3 : 3ff34372c1b88130 3ff309546e62548f 3ff1b09aac8f797a\012out float64 2 : 400ebe4ae6a4732e 400f3f2fc324d9c0\012case float64/whole/3@3x2\012tol 0\012in x1 float64 3 : 405fc00000000000 c060000000000000 4057800000000000\012in x2 float64 3,2 : 405fc00000000000 c060000000000000 4057800000000000 c046800000000000 4014000000000000 c053000000000000\012out float64 2 : 40b1d70000000000 c0d13a0000000000\012case float64/positive/3@3x2\012tol 4\012in x1 float64 3 : 3ff24f2277eff8c4 3fe4e0a5e838a22b 3ff71833f6bdda3b\012in x2 float64 3,2 : 3feeb0223852f036 3fe30b91e77ed792 3feb4e3edc4d3c54 3ff59f4dce4e9415 3fe79e1800c2ae29 3feef4e30fb0edce\012out float64 2 : 4005c160cc4d3bb8 4007ac32124737f0\012case float64/whole/1x1@1x1\012tol 0\012in x1 float64 1,1 : 405fc00000000000\012in x2 float64 1,1 : 405fc00000000000\012out float64 1,1 : 40cf808000000000\012case float64/positive/1x1@1x1\012tol 4\012in x1 float64 1,1 : 3fe48ccb35f59dd9\012in x2 float64 1,1 : 3fe9719c4588eca7\012out float64 1,1 : 3fe056f44ac49a3a\012case float64/whole/2x2x3@3x2\012tol 0\012in x1 float64 2,2,3 : 405fc00000000000 c060000000000000 4051400000000000 4058000000000000 c046000000000000 c052800000000000 4043800000000000 c058c00000000000 4053400000000000 4056000000000000 4037000000000000 c008000000000000\012in x2 float64 3,2 : 405fc00000000000 c060000000000000 c054000000000000 4046000000000000 c020000000000000 4052400000000000\012out float64 2,2,2 : 40d9364000000000 c0d074c000000000 40cfd80000000000 c0d32a8000000000 40c7f08000000000 c0ad1e0000000000 40c2480000000000 c0c4738000000000\012case float64/positive/2x2x3@3x2\012tol 4\012in x1 float64 2,2,3 : 3ff6ac6a5a3fe860 3fec6d95c0dd1da8 3fe78a83827834e5 3fea0b0b31d147d0 3ff4517698022504 3ff1d2a8c749311d 3fec32be32a51a11 3fe9ec536b327c17 3ff28094b33167f3 3fee6dce46982af8 3ff4916d7a22db26 3ff0835499746448\012in x2 float64 3,2 : 3ff151d896dcce7e 3fe41a2cf062f886 3fee7b4c76364301 3fe164762e7f75e5 3ff4459c61fc1592 3ff00732dbb0b632\012out float64 2,2,2 : 400a7f8bba7f8280 4000e14baf1732f5 400c04005586c58e 400289ec3d7b4bc5 40098682e98f0044 400137e173b0e74b 400c7de0e19b29ba 4002a3acc833cd84\012case float64/whole/4x2@3x2x5\012tol 0\012in x1 float64 4,2 : 405fc00000000000 c060000000000000 4038000000000000 c047800000000000 c045000000000000 4036000000000000 402c000000000000 4036000000000000\012in x2 float64 3,2,5 : 405fc00000000000 c060000000000000 c04e000000000000 c053c00000000000 4042000000000000 c053000000000000 c03a000000000000 c04d800000000000 c055800000000000 4042800000000000 4050800000000000 c042800000000000 c056800000000000 4044000000000000 4022000000000000 c050800000000000 c053000000000000 4051000000000000 4047000000000000 4051400000000000 4052c00000000000 c056c00000000000 c037000000000000 c036000000000000 4053c00000000000 4049000000000000 4054000000000000 c008000000000000 c041000000000000 4031000000000000\012out float64 3,4,5 : 40d9404000000000 c0c9400000000000 c051000000000000 408e780000000000 c064800000000000 40b9dc0000000000 c09ce80000000000 4094d40000000000 40a0c40000000000 c08b580000000000 c0bb5e0000000000 40b2c40000000000 4093180000000000 4096480000000000 c085d00000000000 405a800000000000 c0a2780000000000 c0a0b40000000000 c0a76c0000000000 4094980000000000 40d06f8000000000 40b3a50000000000 c0d3a98000000000 c089400000000000 c0be090000000000 40b24e0000000000 40a4f80000000000 c0b4ec0000000000 c092c80000000000 c0a7a60000000000 c0b0800000000000 c05d800000000000 40b49c0000000000 c084e00000000000 4091d00000000000 c080800000000000 c0a11c0000000000 406d800000000000 4098900000000000 4099b00000000000 40a86a0000000000 c0d5494000000000 c0a3d20000000000 4098580000000000 40beb10000000000 c081300000000000 c0b7380000000000 c079b00000000000 4090b80000000000 4091240000000000 c0a0040000000000 40b5ce0000000000 408c200000000000 4066000000000000 c0a7000000000000 40a0cc0000000000 407e600000000000 c078400000000000 c090800000000000 4097200000000000\012case float64/positive/4x2@3x2x5\012tol 4\012in x1 float64 4,2 : 3fee3f46f587b110 3fef89e08a00ca14 3ff56d7a2ec99d14 3ff398961e17e90c 3ff3df06f0cf773a 3fe792939ea92912 3fee9c0c967a9ce3 3fe0d0500e66b038\012in x2 float64 3,2,5 : 3fea74a7a1246f9d 3fe9ca17c64f7c70 3fe425f71d47deab 3fe1ef840120ab50 3ff5c646e750e404 3ff367f496bee95e 3fe39a91bde28675 3fecb8c550a704fc 3fef068c15ae5572 3fe21e0864d1c0ac 3ff2a67c434b32ee 3fec1a34b544eb0f 3ff1f49c03644557 3fe0773c4d9d68a3 3fe05969d601468e 3ff65ebac3f9d97e 3fe4b17d7bc35a3e 3ff1c0524db6f297 3fe26e74719800e2 3ff096e5baa0d986 3feb9fa0786fab67 3ff380f322fb1488 3fed5031725b3015 3ff4474d50859654 3fe37f3701f5e3d7 3fe6a2b22f4b077c 3ff4b17eaf60a25e 3ff0bdb7956f976a 3ff1d4ec05dfde6e 3fe1cd3a21a33bd1\012out float64 3,4,5 : 3fffa128ea30f160 3ff5d954eb8e9ce9 3ff7ad1769dfc355 3ff7c404416f6059 3ffd8285083c8157 4004bdca3cecff01 3ffd461b274e770c 3fff1481f968687c 3fff025ec7e650b1 400420b95ddbc5a7 3ffeb941d2dae5a2 3ff73c2e3fbb446f 3ff7172654e9b613 3ff690a03bc4b10e 4000dba13920e574 3ff6d97eae07eb28 3ff17c1020315cd2 3ff12e9a196bff95 3ff0baa0553ae7a0 3ff9968c015d2d5e 4003d68e8a05056b 3ff77a9efbba020f 40013bcfa8d16473 3ff0dd6167f23d78 3ff813bcbd2a0c9e 400a2ff9a6015eb1 3fff7d65d07847fb 4006e4c9cfc20ad6 3ff6500cdaa5b301 3fff44026ba63ddf 4003d21cd7014927 3ff91299bd0a6576 4001b02667a53158 3ff10376a2714981 3ff65f7b9a1fb809 3ffd980489dbedc8 3ff2e08835b73e00 3ffa80997287ee8b 3fe96f4a92ff8185 3ff08937f8c20c96 3ff835b4f9905ee0 40036a487195a597 3ffe5a7e296610d5 40025f059564d142 3ff1fcaa8e6af588 40002de5a67e5827 4009bb68a8a13fd7 400410ed75d3eb3f 40087f9e351f1660 3ff7f4ecb9025c9b 3ff97d9d10e1941a 4003bbad6116af26 3ffe88f553a26696 40032906de5df071 3ff2a9f18b491d50 3ff328875dde24a9 3ffd877512595239 3ff6d0e73fedaebd 3ffcc446abe9413b 3fec00d6fd243c23\012case float64/whole/2x1x3x4@5x4x2\012tol 0\012in x1 float64 2,1,3,4 : 405fc00000000000 c060000000000000 c036000000000000 3ff0000000000000 4036000000000000 4045800000000000 4055000000000000 c03a000000000000 c024000000000000 402a000000000000 c02a000000000000 4055800000000000 c049800000000000 c055800000000000 c042800000000000 4032000000000000 4052000000000000 c057800000000000 c02c000000000000 403d000000000000 4055000000000000 c057c00000000000 4045800000000000 404a800000000000\012in x2 float64 5,4,2 : 405fc00000000000 c060000000000000 c057000000000000 c041000000000000 c058400000000000 c04f800000000000 404f800000000000 c047000000000000 c04c000000000000 c054400000000000 4037000000000000 4047000000000000 4055400000000000 c026000000000000 c047000000000000 c042000000000000 c059000000000000 4059000000000000 4054800000000000 4045000000000000 3ff0000000000000 404b000000000000 4014000000000000 4057c00000000000 c036000000000000 4052c00000000000 4052000000000000 c041000000000000 c042000000000000 404f000000000000 c055c00000000000 c052800000000000 c055800000000000 403d000000000000 c04b000000000000 c014000000000000 4054400000000000 c028000000000000 4024000000000000 c056c00000000000\012out float64 2,5,3,2 : 40dd658000000000 c0c4a20000000000 c0c5620000000000 c0c05b0000000000 40b0750000000000 c0a1f60000000000 c0c7620000000000 c0cf308000000000 40bf9d0000000000 406a000000000000 c0b06a0000000000 c098240000000000 c0d6ab4000000000 40b8570000000000 4094000000000000 40b7b80000000000 40a3660000000000 40bb660000000000 c0c6148000000000 40c84b8000000000 409ce80000000000 40bc980000000000 c0b6e20000000000 c0c0550000000000 c0b6960000000000 40b1900000000000 40a2340000000000 409bd40000000000 c041800000000000 c0bf590000000000 40b80e0000000000 40c5658000000000 40d47c4000000000 c0b9480000000000 40d2240000000000 c0c8be8000000000 c0a82e0000000000 c050800000000000 c0c1070000000000 c0c5930000000000 c0b6280000000000 c0ca798000000000 c09dac0000000000 c0c1940000000000 c0ccdc8000000000 40b4830000000000 c0cf050000000000 40c6fb8000000000 c0b4b80000000000 c0b1af0000000000 c0c4418000000000 40b5ce0000000000 c0ccff8000000000 40c0290000000000 40b8450000000000 c0a1860000000000 c09ea00000000000 4055c00000000000 409dfc0000000000 c0a2f80000000000\012case float64/positive/2x1x3x4@5x4x2\012tol 4\012in x1 float64 2,1,3,4 : 3ff769fab2193dd2 3fe862b945a66ba7 3ff38ed4312c2d2a 3fe2807b63288a94 3fe218d3b1cf5303 3ff3afb9f0704c1e 3fe2b22aa3300902 3fef2d0f718e2a31 3fe0441a60a0ce2a 3fec99d4181da065 3ff5ae5d1e5fa868 3ff0039532bc23be 3ff72a8fe75daccc 3fec7861ca9e803e 3ff0ebe3b9e84e6e 3fe0ecca45918cf8 3fede7eefd97890c 3ff1b45452b8ab6e 3ff38ec10d2b8598 3ff2ef3415700804 3fef659f0e2ab4ed 3ff19d731ac33227 3fe59a04bb6f884c 3ff1944abe489bb1\012in x2 float64 5,4,2 : 3ff02f763c6e22f2 3fe641a4018eaa36 3ff4111ec7c089be 3ff5be79bdbea212 3ff7af5b1b926ce4 3fe45af16365c95f 3ff09e366534b862 3fe59f451038a83b 3fe2ca9db5c350b1 3ff127a89229af8e 3ff0d573b98fbc0c 3fe4be91fa4d6de5 3ff7ab20db882dbc 3ff68ab60d7af36c 3ff72249c4f563aa 3fef4c91a0a0fc56 3fe0f8f7e3a32a5c 3ff1e944624f5ddf 3fe3ca7000455506 3ff175c109ad6c18 3fe506ca078f61eb 3ff01cfee4c55254 3fe20e6a4bb4f544 3ff18c674ee32013 3ff709811239bef5 3fe5207bf1b18f25 3fe41c443d118476 3ff0049d848565da 3ff608508d7db0a4 3fef8feff4bb202e 3ff68247e6f642c4 3ff0604d3c35ba82 3ff01e52528d5e38 3fea13a3416cd556 3fe23eb37dbb4fb1 3fe611dde4a6299e 3ff00c5ab80bb5b7 3fe9b2fd87a0e46a 3ff34cbc00540b98 3fee2ec7f70204ab\012out float64 2,5,3,2 : 4013626435bf60e9 4009c5f0d4ec46b5 400fef93cdea5ee5 4008c35afe98668d 4012b8f4a3038d10 4008d9f7d8961939 401138a3b86ed678 4011671aa73422ce 400f323b78ebe0aa 400970abb2789592 4012c3166aad1de9 40100cc4dbe42fee 400303e43157f114 401156f656abf3cc 3fffe99f7d944c7b 400d0fba0dc1ab97 40023858b3dba4d6 401006ed4de3e36a 401454857d7f9d29 400c363a3d82c60e 400e19d85d363f24 40096db7cbf0891d 40124534992aa184 400cbb061f01c029 400ea84ba96b9b04 4009f5f9ddb0c9e5 40084265d26d28dc 4005949e41195740 400cb47478fb721e 400880e46f9fcaee 4012c817d90210a5 4009f84ad978c141 40157caaa32518a1 400dd8ef34eda6b0 40120e0efbb6cb25 400acd90426d6eba 4010764806cb6c94 40108bc1debd595e 4014edcff30dd0f0 40126552d3c6093b 4011495f68c505bf 400e54b9ed09832b 40027e0eb0d004f6 4010f292ee5afc36 400535273b2421bc 40132167a3a998be 40021e50464f62a1 4010bd0c5797e846 4013607ea4fadfd9 400b72da6646c55c 40158e5d59314c59 4010910994397a3f 401251b7e5dc0b05 400c528c3b11dbef 400d512caf37718d 4009223757732f3c 4010e749631476b6 400cfb0ece95b570 400cf2b29f27408f 4009192656b568d9\012case float64/whole/0x3@3x2\012tol 0\012in x1 float64 0,3 :\012in x2 float64 3,2 : 405fc00000000000 c060000000000000 404e800000000000 3ff0000000000000 403a000000000000 c057400000000000\012out float64 0,2 :\012case float64/positive/0x3@3x2\012tol 4\012in x1 float64 0,3 :\012in x2 float64 3,2 : 3feb90e18c86e0e3 3ff6541329cb2fd6 3ff12e6b7c46a51f 3ff035a6810544a5 3fea08e46832bba5 3ff558355ccab5a5\012out float64 0,2 :\012case float64/whole/2x0@0x3\012tol 0\012in x1 float64 2,0 :\012in x2 float64 0,3 :\012out float64 2,3 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000\012case float64/positive/2x0@0x3\012tol 4\012in x1 float64 2,0 :\012in x2 float64 0,3 :\012out float64 2,3 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000\012case float64/whole/5x7@7x6\012tol 0\012in x1 float64 5,7 : 405fc00000000000 c060000000000000 4057c00000000000 c02e000000000000 c04f800000000000 c04a000000000000 4049800000000000 4048000000000000 c050400000000000 4057800000000000 c049800000000000 4041000000000000 c049000000000000 c04d800000000000 404c800000000000 4048000000000000 4056400000000000 c056000000000000 c04d000000000000 c04a800000000000 404b000000000000 4034000000000000 404a800000000000 4033000000000000 c047800000000000 c04a800000000000 4039000000000000 c038000000000000 c053400000000000 4051400000000000 c039000000000000 4028000000000000 4034000000000000 c028000000000000 4048800000000000\012in x2 float64 7,6 : 405fc00000000000 c060000000000000 c041000000000000 404b000000000000 4034000000000000 404d000000000000 c058400000000000 c033000000000000 404c800000000000 c040000000000000 4050000000000000 c03f000000000000 bff0000000000000 4022000000000000 c018000000000000 4000000000000000 c056000000000000 4008000000000000 403a000000000000 c050800000000000 c02a000000000000 c037000000000000 c04a800000000000 c040000000000000 c045000000000000 c038000000000000 c02e000000000000 c020000000000000 4047800000000000 4056000000000000 c020000000000000 c056400000000000 4032000000000000 4050400000000000 4053400000000000 403e000000000000 4036000000000000 c04d800000000000 c028000000000000 c02e000000000000 4055000000000000 c057000000000000\012out float64 5,6 : 40df7d0000000000 c0c1480000000000 c0c8980000000000 40bea80000000000 c0cf0d0000000000 4072f00000000000 40c0e78000000000 40b9120000000000 c0b7340000000000 40aa880000000000 c0cf348000000000 40caa08000000000 40b09e0000000000 4094b00000000000 4085200000000000 c047800000000000 c0932c0000000000 c0ba690000000000 c0a2500000000000 4065200000000000 40b1130000000000 40a6c00000000000 409fb40000000000 c083a00000000000 c0cedc8000000000 40b4690000000000 40b5410000000000 c0c0578000000000 40c0be0000000000 c0c3de0000000000\012case float64/positive/5x7@7x6\012tol 4\012in x1 float64 5,7 : 3ff3b366650801ea 3ff13f75054369c4 3ff77ec069540d5d 3fe9b75b589630c3 3fe51236467bfd95 3fec4101128f0da4 3ff5cc30a9c51cfc 3fe7ce462f4cf728 3fea7c632b51b9af 3ff2ef02513dd40a 3fe3cb4743b4fc7a 3ff4cf38ec92d0d0 3ff56ff5e3ef99ac 3ff0b0874112f6b4 3fe74c242daffaaa 3ff729836eac12a4 3ff60c9523dc107e 3ff06b17eab9d9de 3fe4f085fd84bfcd 3fe287e9a1fbf236 3fe7459f0d86934d 3ff72a5e40b3ac28 3ff4bcc377800611 3fe3f2090bc1a9d3 3fe8f116e45a2159 3ff01a9088b20a7e 3fe9ddb6a6c82b2b 3fe018879b8a5566 3ff55e20db170a08 3ff13c78a89cf350 3ff2096e3a7e99c2 3fe7b3b087f80c17 3ff6761381b264d8 3ff5f4e5c045be21 3fe5288b8e460c12\012in x2 float64 7,6 : 3ff3ea2ccb81f17c 3fefa5f5b266c5a9 3fe2b32d5862825b 3fe5f5794fc55bce 3ff1fe1e46f56dc8 3ff5bc1a44406d14 3febafe4f6464893 3fe2a92e19647a85 3ff4088bcd17c194 3ff216d6eddc7bd6 3ff545cac8b652ce 3ff2319357f552b8 3ff489b0bef61452 3ff786d99f19b0c5 3ff3f2d888e5dbac 3fe1cbca88f63e5f 3ff69f2d1c376e7e 3ff13f79882bcdf0 3fe0530f221dd41f 3fefea84559cb841 3fec875a69fc5ad9 3ff5d598c310441e 3ff1b7a80db0ff3d 3fe3edd677871739 3fe2287fae1fc0a3 3fe6067730b9d394 3ff3c7f7cf39eb06 3ff16b905379a4ae 3ff214c7ec719392 3fe84cab80ac43fa 3feb1ef9d8609307 3ff482d466aef6fa 3ff707bf61eaa034 3fecdcf3472d9f16 3feecf8e8a2fc662 3ff2524c4d647812 3ff370950f1a4d3b 3ff1dfc391bfeabe 3fe8d57f32dc190f 3fe67604bb9c2746 3ff6b7abc5e44eaa 3feb77dac2a246d8\012out float64 5,6 : 401e263e748afb62 401fa81caf9705e9 401f0906d272adaf 4019c9447a0badbb 4022a002412d0715 401ea6410b348bdf 401a78559d5b5461 401d69eac306db35 401f602c4931ad3e 4019387a36a70e7e 40211262f9db6a49 401c1e8e402d0fb7 4018c9862aece1fe 401a7a1414ec62d4 401c4fcee3a0db02 40183159a0c3e20f 402050c0a1a4f375 401a2d0bd56d9430 4017f43b19c4c324 4018b0a71a8bad91 401af4cc6bc336da 4018303781a92698 401ee6f6859d383f 401ae0cd3c22dafd 401cba8d8f8981c4 401f3cde4f3328d9 4020d68f6a41d101 401c0268096c7f3f 402263a545d2a7b4 401faeaf2b62c3cd\012case float64/whole/7@2x7x3\012tol 0\012in x1 float64 7 : 405fc00000000000 c060000000000000 403a000000000000 0000000000000000 4050c00000000000 c055000000000000 c043800000000000\012in x2 float64 2,7,3 : 405fc00000000000 c060000000000000 c057000000000000 4026000000000000 4026000000000000 4035000000000000 c018000000000000 4032000000000000 c042000000000000 c04c000000000000 c04b000000000000 404d800000000000 4042800000000000 4045000000000000 c045800000000000 401c000000000000 c051c00000000000 c055c00000000000 4056000000000000 4046800000000000 404e800000000000 4053000000000000 c024000000000000 4050000000000000 4053800000000000 4008000000000000 c03e000000000000 4018000000000000 4042800000000000 c04e000000000000 4055800000000000 4041000000000000 c042000000000000 c04a800000000000 c056c00000000000 404c800000000000 4055800000000000 4049000000000000 4058800000000000 402a000000000000 4050c00000000000 c028000000000000\012out float64 2,3 : 40c9700000000000 c0c3de8000000000 c0c9e60000000000 c0c6610000000000 c0ca910000000000 40b93f0000000000\012case float64/positive/7@2x7x3\012tol 4\012in x1 float64 7 : 3ff6c3971987ed66 3fef1ccbd564c730 3ff44ce007fba928 3fe756afc3aa115f 3fe8278c354356ef 3fe9a3b7e33242a9 3ff1f1c9139b7d28\012in x2 float64 2,7,3 : 3ff551ea8ab680fe 3ff30b44b6d8453d 3fee110cc36c51eb 3ff40b13c1369e2c 3ff157a7b3045480 3fe0898b401bdf29 3fe5dc0395fb4967 3febfb5068fb71b0 3ff019a08d99dc54 3ff13c89e4602a73 3ff0683876339af8 3ff1956ee4aea40c 3ff290a84c9400c2 3ff638238aa5159b 3ff7164e27bc50ba 3fec7e7a1dbb4eed 3ff12e19e4e19fb2 3ff24168af9e8832 3fea12d898214fee 3fe1d1877098150c 3fe03c39d1aa697f 3fe3784d0d3072dc 3feaee1d51bdda9f 3ff120290e3efd06 3fe1179a2db024bb 3fefa2af945bfd59 3fe38eca7b6b887b 3fe605da12daa9ba 3ff675a9896cd08e 3ff674d28da070a0 3fe7563df1c8c0bf 3fe03113a13ad038 3ff77351d7cf527e 3fede522e0ffb193 3ff3dca72eff00ed 3fe81932d63bba10 3fe5ccddc8f17055 3fe04a4fb90842bf 3ff4feb20305bd30 3ff096326965d954 3ff03dcc795ce21d 3fe14dc7ad45e0eb\012out float64 2,3 : 401d13c0587691d8 401c8cf8d01357ff 4019f59a73f1e8bd 4014d09b695da1ef 401b2aeeb47630d6 401cc5aafba067a8\012case float64/views\012tol 0\012in x1 float64 3,4 : c04d000000000000 c04d800000000000 4036000000000000 c030000000000000 c060000000000000 4051000000000000 c000000000000000 4037000000000000 405fc00000000000 4020000000000000 c058400000000000 3ff0000000000000\012in x2 float64 4,3 : 405fc00000000000 4054800000000000 c058c00000000000 c060000000000000 4024000000000000 c057400000000000 c033000000000000 c055800000000000 4049800000000000 4052400000000000 4050000000000000 c03e000000000000\012out float64 3,3 : c095e00000000000 c0c0230000000000 40c90f8000000000 c0d6b2c000000000 c0bfec0000000000 40b5b40000000000 40d09f4000000000 40d2750000000000 c0d1dd8000000000\012case mixed/int8@float32\012tol 0\012in x1 int8 2,3 : 127 -128 -11 63 23 -87\012in x2 float32 3,2 : 42fe0000 c3000000 c2ac0000 42c60000 c0e00000 c1d00000\012out float32 2,2 : 46d49c00 c6dfc400 45cf4000 c55c5000\012case complex128/whole/2x3@3x2\012tol 0\012in x1 complex128 2,3 : 4010000000000000 4000000000000000 8000000000000000 4018000000000000 bff0000000000000 3ff0000000000000 4010000000000000 4010000000000000 c010000000000000 401c000000000000 4008000000000000 3ff0000000000000\012in x2 complex128 3,2 : 0000000000000000 4000000000000000 4020000000000000 c000000000000000 4008000000000000 c014000000000000 4020000000000000 4008000000000000 401c000000000000 c010000000000000 4010000000000000 c018000000000000\012out complex128 2,2 : 4037000000000000 4042800000000000 4034000000000000 4050800000000000 4044000000000000 4046000000000000 4014000000000000 404b000000000000\012case complex128/whole/3@3\012tol 0\012in x1 complex128 3 : 4010000000000000 4010000000000000 8000000000000000 c010000000000000 bff0000000000000 4008000000000000\012in x2 complex128 3 : 0000000000000000 4020000000000000 4020000000000000 401c000000000000 4008000000000000 4010000000000000\012out complex128 - : c033000000000000 4014000000000000\012case complex128/whole/2x3@3\012tol 0\012in x1 complex128 2,3 : 4010000000000000 4000000000000000 8000000000000000 4018000000000000 bff0000000000000 3ff0000000000000 4010000000000000 4010000000000000 c010000000000000 401c000000000000 4008000000000000 3ff0000000000000\012in x2 complex128 3 : 0000000000000000 4020000000000000 4020000000000000 401c000000000000 4008000000000000 4010000000000000\012out complex128 2 : c050400000000000 4053c00000000000 c05b000000000000 4052c00000000000\012case complex128/whole/2x2x3@3x4\012tol 0\012in x1 complex128 2,2,3 : 4010000000000000 8000000000000000 8000000000000000 c008000000000000 bff0000000000000 c010000000000000 4010000000000000 c008000000000000 c010000000000000 4008000000000000 4008000000000000 401c000000000000 4000000000000000 c018000000000000 4018000000000000 bff0000000000000 3ff0000000000000 c01c000000000000 4010000000000000 8000000000000000 401c000000000000 4008000000000000 3ff0000000000000 401c000000000000\012in x2 complex128 3,4 : 0000000000000000 c010000000000000 4020000000000000 4008000000000000 4008000000000000 c020000000000000 4020000000000000 c01c000000000000 401c000000000000 3ff0000000000000 4010000000000000 c000000000000000 4000000000000000 4000000000000000 c000000000000000 401c000000000000 c014000000000000 4014000000000000 4008000000000000 c010000000000000 c010000000000000 c014000000000000 c018000000000000 4018000000000000\012out complex128 2,2,4 : 403c000000000000 c036000000000000 401c000000000000 c020000000000000 4000000000000000 c031000000000000 4054c00000000000 c010000000000000 c057400000000000 c033000000000000 4051000000000000 4031000000000000 c008000000000000 c055800000000000 c04f000000000000 c05b800000000000 4048800000000000 403f000000000000 403f000000000000 c054c00000000000 c050c00000000000 bff0000000000000 4014000000000000 403e000000000000 4018000000000000 c032000000000000 4058400000000000 403b000000000000 4049800000000000 c046800000000000 c049800000000000 c035000000000000\012case complex128/positive/4x5@5x3\012tol 0\012whole 4\012in x1 complex128 4,5 : 3fef114f704ac754 bfc50fe971241c5a 3faf7f3cc559a7c0 bf88f3d29647a5cd 3fc0a1c9a7dfe0a0 3fb122ac657883ed 3ff0a00214652276 3fc681a0138d2c95 3feea193a4f79eec bfb789368b569374 3fe79a2f330a5488 bfc8317c16c32155 3fe09fa697b8a0a4 3fc4ade4effa0d07 3ff9a753c57f9b24 bfc206fa8b447718 3fd44b0fb2e426e8 3fc07a85d1340f32 3ff1c9a08fd88ab0 3fbdab2324f849f4 3ffcd2d72fb48562 3f782c3085cdc900 3fd05d1170fcf330 bfb0e9732674718d 3fb6ad3ad5dcff80 bfb2b777a816a930 3fe504958e8f9d24 bfb56eba0c6c5f40 3ff0b26947fce1ba 3fa05a8efb90ee33 3fe9a2dbf4fa6ba4 bfbeed7f3dc54f17 3fe7e919f5581a6c 3fa491b032a890ad 3ffd718ce21c4520 bfc179d688448caa 3ff77b68c75525b4 3f9db0e02a0ea59a 3fd5ce1208878c60 3fb16de22e8b57d3\012in x2 complex128 5,3 : 3fb6529e17b8e2a0 bfc671eb6766fb0c 3ffefd5b49f26d70 3fa133f7e2270dc7 3fe5f9f57563d534 bfa643578c208467 3ffeabf0286e5068 3fa83f6aafc47187 3ffaed7268f6ce3e 3fc52259d044d0d7 3ff019a734e86352 3fbd3b5b4edd20c0 3fdd52c1563cbfe8 bfb8589957bad8fa 3fe1675c91d02838 bfbd6acdc7934354 3ff31a9509244d76 3fc3e0624ca91a54 3feb73ba7c8a55ec 3fc57db5f4994b04 3ff170eb7303e216 3fbfe1c43864a8ca 3ff726b9259b5fa0 3f93d00abb96234d 3fef9b9d5e7ccdc4 bfaf0a47363a2b7a 3fe6beeae5c409bc bfc6601116f72017 3ffe3afe4e842922 bfc397fdc58039d0\012out complex128 4,3 : 40005602238507de bf85067721b4d2b6 400ec26da4db4c60 bfc7e17267200630 4010a61e6db3f45a bfbb277316934db7 4008c4db40941708 3fc7535711ce249a 40111d1fc940b211 bfc69b30a39c3738 40160dbceb4f9970 3fd8733826ff35ce 40025ca666e21528 bfddc40d6ff9b63b 4015c65fd4db4d4c bfcbaa1726c89328 4012311e6c242ca7 bfd925b4080fa00b 400f3bacabed1a97 3fa55a0c93f616c9 40169175932a5eed bfb93d2cf45f0efa 401926b8f8569e85 3fd1c2df2fe5c462\012case complex64/whole/2x3@3x2\012tol 0\012in x1 complex64 2,3 : 41000000 c0a00000 40c00000 c0c00000 40400000 40800000 c0400000 bf800000 c0c00000 c0400000 c0000000 40e00000\012in x2 complex64 3,2 : c0000000 41000000 40a00000 c0c00000 40a00000 c0e00000 40800000 00000000 40000000 c0e00000 c0800000 40800000\012out complex64 2,2 : 42380000 c1300000 40c00000 c2ca0000 41000000 42040000 c2820000 c20c0000\012case complex64/whole/3@3\012tol 0\012in x1 complex64 3 : 41000000 c0400000 40c00000 c0c00000 40400000 c0000000\012in x2 complex64 3 : c0000000 40800000 40a00000 40000000 40a00000 c0800000\012out complex64 - : 42340000 c0000000\012case complex64/whole/2x3@3\012tol 0\012in x1 complex64 2,3 : 41000000 c0a00000 40c00000 c0c00000 40400000 40800000 c0400000 bf800000 c0c00000 c0400000 c0000000 40e00000\012in x2 complex64 3 : c0000000 40800000 40a00000 40000000 40a00000 c0800000\012out complex64 2 : 429a0000 42000000 40800000 40c00000\012case complex64/whole/2x2x3@3x4\012tol 0\012in x1 complex64 2,2,3 : 41000000 bf800000 40c00000 c0400000 40400000 40800000 c0400000 bf800000 c0c00000 40c00000 c0000000 c0e00000 c0a00000 40000000 c0c00000 40e00000 40800000 c0400000 bf800000 c0000000 c0400000 c0c00000 40e00000 80000000\012in x2 complex64 3,4 : c0000000 c0e00000 40a00000 c0400000 40a00000 40800000 40800000 c0400000 40000000 40400000 c0800000 40800000 41000000 40800000 c0c00000 40000000 c0e00000 40400000 00000000 c0e00000 c0e00000 40800000 40800000 80000000\012out complex64 2,2,4 : c20c0000 c2740000 42540000 c1600000 42860000 41300000 41300000 41900000 40800000 42700000 c2860000 c1f00000 c2240000 42400000 3f800000 c28e0000 c1e00000 42700000 c2300000 c25c0000 c2fa0000 426c0000 41c00000 c22c0000 c2440000 41300000 41c80000 c2300000 c2380000 c2380000 42400000 41c80000\012case complex64/positive/4x5@5x3\012tol 0\012whole 4\012in x1 complex64 4,5 : 3ff0ee2e bda19131 3fc18a58 bd7eee9a 3f258a60 be1f204f 3f39b978 bb53eabf 3fcfc091 bd470554 3f1a1299 bce0b163 3fa4f1fb 3e1835b7 3fb504af 3e18ee5b 3f881176 3e16050d 3eb7d58e bc0478c3 3f3822bb bc9ea82f 3fe30f7e be24dade 3e37f829 be1ada1a 3f4cff21 bd8de8ea 3f796ab0 bc67456a 3e82aef2 bd9559d3 3fc725d1 bcf8166a 3fe42643 bda8e426 3f146762 bca6e1e0 3fd6554b bbfd65d8\012in x2 complex64 5,3 : 3f0f8a01 bdaa574a 3f94e9af 3d984e49 3f9eb89f 3dca4977 3f8c31b3 3dccac97 3ece807e 3d5c554a 3f8d7a21 3d878cc4 3ffc368d be3560bd 3fc149ec 3de05dfa 3feb8869 bbe6a02f 3cd54a33 3e3cb0d9 3fd7c563 be281ef8 3f6100b2 3d5bbc9b 3fd3815a 3cf0c6ba 3f38d40e 3e2b8328 3f6bf0a8 be2b3463\012out complex64 4,3 : 40d52399 bee0088a 40c68d4a 3d58601f 40ea9c05 bee7020b 40a4724a 3eef034d 40ad1ca6 3f263915 40c0bb10 3f287efd 408a9e4a be7e6c98 40793f57 be785380 4099878c bef94810 41020a99 be8cf146 40ba1e7c 3e630bc0 40ec11ef bede27d5\012"}
;
string_0_sysvq0asl const matmulCases_0_mat6k5xyl = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I2713675623182146477_mat6k5xyl)}
;
