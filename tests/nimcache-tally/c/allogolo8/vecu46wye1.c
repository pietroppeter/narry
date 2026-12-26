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
LongString_0_sysvq0asl const strlit_0_I6710847638368387441_vecu46wye1 = {
  .fullLen_0 = IL64(24391), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function vecdot\012case int8/whole/3+3/-1\012tol 0\012in x1 int8 3 : 127 -128 90\012in x2 int8 3 : 127 -128 61\012arg axis int -1\012out int8 - : 115\012case int8/whole/2x3+2x3/-1\012tol 0\012in x1 int8 2,3 : 127 -128 -71 26 22 -93\012in x2 int8 2,3 : 127 -128 83 90 56 91\012arg axis int -1\012out int8 2 : -4 -27\012case int8/whole/2x3+3/-1\012tol 0\012in x1 int8 2,3 : 127 -128 -23 8 -90 42\012in x2 int8 3 : 127 -128 30\012arg axis int -1\012out int8 2 : 79 -28\012case int8/whole/4x2x3+2x3/-1\012tol 0\012in x1 int8 4,2,3 : 127 -128 -51 46 -65 -36 -20 22 21 -5 -29 -76 -97 88 -82 -65 88 0 14 -36 55 78 -36 -76\012in x2 int8 2,3 : 127 -128 -49 90 78 24\012arg axis int -1\012out int8 4,2 : -60 -2 15 72 -109 -10 107 84\012case int8/whole/2x1x3+4x3/-1\012tol 0\012in x1 int8 2,1,3 : 127 -128 22 -32 32 -25\012in x2 int8 4,3 : 127 -128 2 -36 100 -41 -74 -87 46 -41 100 -64\012arg axis int -1\012out int8 2,4 : 45 -98 -66 41 -18 1 -30 -32\012case int8/whole/3x2+3x2/-2\012tol 0\012in x1 int8 3,2 : 127 -128 83 5 -56 49\012in x2 int8 3,2 : 127 -128 35 -90 -8 33\012arg axis int -2\012out int8 2 : 26 -113\012case int8/whole/4x3x2+3x2/-2\012tol 0\012in x1 int8 4,3,2 : 127 -128 -14 -7 -79 28 -58 -14 -58 -60 -1 -50 -20 15 53 -86 44 90 -69 -58 -43 -49 74 -43\012in x2 int8 3,2 : 127 -128 38 99 -21 -96\012arg axis int -2\012out int8 4,2 : 104 -53 -77 -116 86 126 81 45\012case int8/whole/2x0+2x0/-1\012tol 0\012in x1 int8 2,0 :\012in x2 int8 2,0 :\012arg axis int -1\012out int8 2 : 0 0\012case int8/whole/0x3+3/-1\012tol 0\012in x1 int8 0,3 :\012in x2 int8 3 : 127 -128 -95\012arg axis int -1\012out int8 0 :\012case int8/whole/3x4+3x4/0\012tol 0\012in x1 int8 3,4 : 127 -128 20 -68 -45 -99 -27 -66 98 13 -47 -58\012in x2 int8 3,4 : 127 -128 -91 2 71 -19 -53 -20 -90 14 -59 -80\012arg axis int 0\012out int8 4 : 18 15 80 -64\012case int64/whole/3+3/-1\012tol 0\012in x1 int64 3 : 9223372036854775807 -9223372036854775808 71\012in x2 int64 3 : 9223372036854775807 -9223372036854775808 21\012arg axis int -1\012out int64 - : 1492\012case int64/whole/2x3+2x3/-1\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 98 -33 77 97\012in x2 int64 2,3 : 9223372036854775807 -9223372036854775808 90 -3 -54 15\012arg axis int -1\012out int64 2 : 8821 -2604\012case int64/whole/2x3+3/-1\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -86 -50 -74 -29\012in x2 int64 3 : 9223372036854775807 -9223372036854775808 -26\012arg axis int -1\012out int64 2 : 2237 804\012case int64/whole/4x2x3+2x3/-1\012tol 0\012in x1 int64 4,2,3 : 9223372036854775807 -9223372036854775808 74 63 78 7 -70 64 -17 -37 -45 93 -64 -70 -46 -80 26 51 8 70 42 -83 -36 2\012in x2 int64 2,3 : 9223372036854775807 -9223372036854775808 -30 -34 72 -53\012arg axis int -1\012out int64 4,2 : -2219 3103 580 -6911 1444 1889 -1268 124\012case int64/whole/2x1x3+4x3/-1\012tol 0\012in x1 int64 2,1,3 : 9223372036854775807 -9223372036854775808 60 23 -82 60\012in x2 int64 4,3 : 9223372036854775807 -9223372036854775808 77 -41 -49 -15 3 19 -89 6 97 82\012arg axis int -1\012out int64 2,4 : 4621 -859 -5343 -9223372036854770894 -9223372036854771211 2175 -6829 -2896\012case int64/whole/3x2+3x2/-2\012tol 0\012in x1 int64 3,2 : 9223372036854775807 -9223372036854775808 54 -97 -46 77\012in x2 int64 3,2 : 9223372036854775807 -9223372036854775808 6 -36 -97 -26\012arg axis int -2\012out int64 2 : 4787 1490\012case int64/whole/4x3x2+3x2/-2\012tol 0\012in x1 int64 4,3,2 : 9223372036854775807 -9223372036854775808 98 -74 -100 -7 -99 -24 78 -43 47 -97 -15 87 -65 -66 69 82 49 56 -43 98 -100 -37\012in x2 int64 3,2 : 9223372036854775807 -9223372036854775808 75 -61 52 -56\012arg axis int -2\012out int64 4,2 : 2151 4906 -9223372036854767415 8055 9223372036854774536 9223372036854775242 9223372036854767334 -3906\012case int64/whole/2x0+2x0/-1\012tol 0\012in x1 int64 2,0 :\012in x2 int64 2,0 :\012arg axis int -1\012out int64 2 : 0 0\012case int64/whole/0x3+3/-1\012tol 0\012in x1 int64 0,3 :\012in x2 int64 3 : 9223372036854775807 -9223372036854775808 40\012arg axis int -1\012out int64 0 :\012case int64/whole/3x4+3x4/0\012tol 0\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 1 65 -20 39 -79 -96 20 -37 22 -37\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 88 92 91 50 30 48 58 16 85 41\012arg axis int 0\012out int64 4 : -659 1358 -412 -145\012case uint8/whole/3+3/-1\012tol 0\012in x1 uint8 3 : 255 0 65\012in x2 uint8 3 : 255 0 87\012arg axis int -1\012out uint8 - : 24\012case uint8/whole/2x3+2x3/-1\012tol 0\012in x1 uint8 2,3 : 255 0 7 5 45 27\012in x2 uint8 2,3 : 255 0 6 60 8 41\012arg axis int -1\012out uint8 2 : 43 231\012case uint8/whole/2x3+3/-1\012tol 0\012in x1 uint8 2,3 : 255 0 2 49 25 100\012in x2 uint8 3 : 255 0 99\012arg axis int -1\012out uint8 2 : 199 123\012case uint8/whole/4x2x3+2x3/-1\012tol 0\012in x1 uint8 4,2,3 : 255 0 58 57 47 23 1 7 16 99 43 75 91 33 91 87 45 5 89 67 28 69 38 75\012in x2 uint8 2,3 : 255 0 7 10 46 38\012arg axis int -1\012out uint8 4,2 : 151 22 111 186 34 58 107 168\012case uint8/whole/2x1x3+4x3/-1\012tol 0\012in x1 uint8 2,1,3 : 255 0 44 65 52 72\012in x2 uint8 4,3 : 255 0 53 10 2 1 37 35 82 95 20 11\012arg axis int -1\012out uint8 2,4 : 29 34 243 133 167 58 145 71\012case uint8/whole/3x2+3x2/-2\012tol 0\012in x1 uint8 3,2 : 255 0 23 62 21 97\012in x2 uint8 3,2 : 255 0 37 83 71 55\012arg axis int -2\012out uint8 2 : 39 241\012case uint8/whole/4x3x2+3x2/-2\012tol 0\012in x1 uint8 4,3,2 : 255 0 30 10 24 83 37 49 84 19 16 72 63 38 26 10 95 52 37 6 38 5 1 72\012in x2 uint8 3,2 : 255 0 23 0 5 81\012arg axis int -2\012out uint8 4,2 : 43 67 183 200 242 116 74 200\012case uint8/whole/2x0+2x0/-1\012tol 0\012in x1 uint8 2,0 :\012in x2 uint8 2,0 :\012arg axis int -1\012out uint8 2 : 0 0\012case uint8/whole/0x3+3/-1\012tol 0\012in x1 uint8 0,3 :\012in x2 uint8 3 : 255 0 7\012arg axis int -1\012out uint8 0 :\012case uint8/whole/3x4+3x4/0\012tol 0\012in x1 uint8 3,4 : 255 0 26 53 16 23 70 23 84 5 28 70\012in x2 uint8 3,4 : 255 0 77 4 56 61 36 85 74 15 16 94\012arg axis int 0\012out uint8 4 : 201 198 106 43\012case uint64/whole/3+3/-1\012tol 0\012in x1 uint64 3 : 18446744073709551615 0 49\012in x2 uint64 3 : 18446744073709551615 0 25\012arg axis int -1\012out uint64 - : 1226\012case uint64/whole/2x3+2x3/-1\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 68 76 53 3\012in x2 uint64 2,3 : 18446744073709551615 0 96 31 31 80\012arg axis int -1\012out uint64 2 : 6529 4239\012case uint64/whole/2x3+3/-1\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 55 95 36 11\012in x2 uint64 3 : 18446744073709551615 0 48\012arg axis int -1\012out uint64 2 : 2641 433\012case uint64/whole/4x2x3+2x3/-1\012tol 0\012in x1 uint64 4,2,3 : 18446744073709551615 0 44 2 62 12 48 45 25 70 75 60 25 96 37 68 5 83 0 18 22 14 62 42\012in x2 uint64 2,3 : 18446744073709551615 0 15 14 37 54\012arg axis int -1\012out uint64 4,2 : 661 2970 327 6995 530 5619 330 4758\012case uint64/whole/2x1x3+4x3/-1\012tol 0\012in x1 uint64 2,1,3 : 18446744073709551615 0 52 45 86 98\012in x2 uint64 4,3 : 18446744073709551615 0 5 90 17 6 66 5 1 21 97 69\012arg axis int -1\012out uint64 2,4 : 261 222 18446744073709551602 3567 445 6100 3498 16049\012case uint64/whole/3x2+3x2/-2\012tol 0\012in x1 uint64 3,2 : 18446744073709551615 0 23 88 91 40\012in x2 uint64 3,2 : 18446744073709551615 0 81 64 84 21\012arg axis int -2\012out uint64 2 : 9508 6472\012case uint64/whole/4x3x2+3x2/-2\012tol 0\012in x1 uint64 4,3,2 : 18446744073709551615 0 77 87 77 6 6 86 91 30 63 37 80 64 31 82 89 52 50 94 96 82 35 62\012in x2 uint64 3,2 : 18446744073709551615 0 46 15 12 58\012arg axis int -2\012out uint64 4,2 : 4467 1653 4936 2596 2414 4246 4786 4826\012case uint64/whole/2x0+2x0/-1\012tol 0\012in x1 uint64 2,0 :\012in x2 uint64 2,0 :\012arg axis int -1\012out uint64 2 : 0 0\012case uint64/whole/0x3+3/-1\012tol 0\012in x1 uint64 0,3 :\012in x2 uint64 3 : 18446744073709551615 0 69\012arg axis int -1\012out uint64 0 :\012case uint64/whole/3x4+3x4/0\012tol 0\012in x1 uint64 3,4 : 18446744073709551615 0 16 88 60 26 64 100 87 50 63 31\012in x2 uint64 3,4 : 18446744073709551615 0 39 4 62 55 33 80 19 75 97 53\012arg axis int 0\012out uint64 4 : 5374 5180 8847 9995\012case bool/whole/3+3/-1\012tol 0\012in x1 bool 3 : 0 0 1\012in x2 bool 3 : 0 1 0\012arg axis int -1\012out bool - : 0\012case bool/whole/2x3+2x3/-1\012tol 0\012in x1 bool 2,3 : 0 0 0 1 0 1\012in x2 bool 2,3 : 0 1 0 0 0 0\012arg axis int -1\012out bool 2 : 0 0\012case bool/whole/2x3+3/-1\012tol 0\012in x1 bool 2,3 : 0 0 1 0 1 0\012in x2 bool 3 : 0 1 0\012arg axis int -1\012out bool 2 : 0 1\012case bool/whole/4x2x3+2x3/-1\012tol 0\012in x1 bool 4,2,3 : 0 0 1 1 0 1 1 1 1 0 0 0 1 1 1 1 0 0 1 1 0 0 0 0\012in x2 bool 2,3 : 0 0 1 0 1 0\012arg axis int -1\012out bool 4,2 : 1 0 1 0 1 0 0 0\012case bool/whole/2x1x3+4x3/-1\012tol 0\012in x1 bool 2,1,3 : 1 0 1 1 1 1\012in x2 bool 4,3 : 0 1 1 1 0 1 0 1 1 0 1 0\012arg axis int -1\012out bool 2,4 : 1 1 1 0 1 1 1 1\012case bool/whole/3x2+3x2/-2\012tol 0\012in x1 bool 3,2 : 0 0 1 1 0 1\012in x2 bool 3,2 : 0 0 0 0 1 0\012arg axis int -2\012out bool 2 : 0 0\012case bool/whole/4x3x2+3x2/-2\012tol 0\012in x1 bool 4,3,2 : 1 1 1 0 1 0 1 0 1 1 0 1 1 1 0 0 1 0 1 0 0 1 0 1\012in x2 bool 3,2 : 1 1 1 1 1 1\012arg axis int -2\012out bool 4,2 : 1 1 1 1 1 1 1 1\012case bool/whole/2x0+2x0/-1\012tol 0\012in x1 bool 2,0 :\012in x2 bool 2,0 :\012arg axis int -1\012out bool 2 : 0 0\012case bool/whole/0x3+3/-1\012tol 0\012in x1 bool 0,3 :\012in x2 bool 3 : 0 1 1\012arg axis int -1\012out bool 0 :\012case bool/whole/3x4+3x4/0\012tol 0\012in x1 bool 3,4 : 1 0 1 1 1 1 1 1 1 0 0 1\012in x2 bool 3,4 : 1 1 0 0 1 1 0 1 1 1 1 1\012arg axis int 0\012out bool 4 : 1 1 0 1\012case float32/whole/3+3/-1\012tol 0\012in x1 float32 3 : 42fe0000 c3000000 c26c0000\012in x2 float32 3 : 42fe0000 c3000000 c2740000\012arg axis int -1\012out float32 - : 470d1000\012case float32/whole/2x3+2x3/-1\012tol 0\012in x1 float32 2,3 : 42fe0000 c3000000 42900000 42840000 c2240000 41500000\012in x2 float32 2,3 : 42fe0000 c3000000 41800000 429a0000 c1a00000 c27c0000\012arg axis int -1\012out float32 2 : 47038100 459ed800\012case float32/whole/2x3+3/-1\012tol 0\012in x1 float32 2,3 : 42fe0000 c3000000 c2a40000 42980000 c2240000 42780000\012in x2 float32 3 : 42fe0000 c3000000 41c00000\012arg axis int -1\012out float32 2 : 46eea200 46800800\012case float32/whole/4x2x3+2x3/-1\012tol 0\012in x1 float32 4,2,3 : 42fe0000 c3000000 42ba0000 42c60000 42bc0000 c2820000 c25c0000 c20c0000 42280000 c2080000 42940000 c2340000 c28c0000 c2680000 42280000 c2280000 c2b00000 c2400000 c2800000 c1400000 c2c80000 428a0000 c28a0000 c2900000\012in x2 float32 2,3 : 42fe0000 c3000000 42be0000 c25c0000 c29e0000 42a40000\012arg axis int -1\012out float32 4,2 : 47218400 c68e3200 44b9a000 c5ef9000 451dc000 45a67000 c67b7000 c584c000\012case float32/whole/2x1x3+4x3/-1\012tol 0\012in x1 float32 2,1,3 : 42fe0000 c3000000 c29c0000 42a00000 c25c0000 c2100000\012in x2 float32 4,3 : 42fe0000 c3000000 42b40000 429e0000 c2ae0000 c1100000 428e0000 423c0000 c1e00000 42600000 c2840000 c2a20000\012arg axis int -1\012out float32 2,4 : 46c72a00 46aade00 45a20800 46aaec00 465a2000 46329400 45803800 462c4800\012case float32/whole/3x2+3x2/-2\012tol 0\012in x1 float32 3,2 : 42fe0000 c3000000 429e0000 42b20000 c1a80000 c20c0000\012in x2 float32 3,2 : 42fe0000 c3000000 41f00000 c2340000 41b00000 c2ac0000\012arg axis int -2\012out float32 2 : 468cea00 46707400\012case float32/whole/4x3x2+3x2/-2\012tol 0\012in x1 float32 4,3,2 : 42fe0000 c3000000 c0000000 c2be0000 c2ae0000 c2a40000 c2860000 c1400000 c2400000 c1900000 42940000 428c0000 c1e80000 c2240000 42240000 c0800000 427c0000 42980000 428c0000 c0c00000 41200000 41f00000 c29e0000 c2b80000\012in x2 float32 3,2 : 42fe0000 c3000000 c2540000 42ac0000 42400000 42440000\012arg axis int -2\012out float32 4,2 : 463c6c00 45832000 c516d000 4555a000 c5310000 4606d000 458ec000 c4910000\012case float32/whole/2x0+2x0/-1\012tol 0\012in x1 float32 2,0 :\012in x2 float32 2,0 :\012arg axis int -1\012out float32 2 : 00000000 00000000\012case float32/whole/0x3+3/-1\012tol 0\012in x1 float32 0,3 :\012in x2 float32 3 : 42fe0000 c3000000 42960000\012arg axis int -1\012out float32 0 :\012case float32/whole/3x4+3x4/0\012tol 0\012in x1 float32 3,4 : 42fe0000 c3000000 42800000 c2280000 c2440000 42b80000 42c40000 c2b20000 c28a0000 42c80000 42140000 c2aa0000\012in x2 float32 3,4 : 42fe0000 c3000000 41880000 42b00000 42c20000 422c0000 429c0000 c2880000 c1600000 42bc0000 c2680000 41f00000\012arg axis int 0\012out float32 4 : 4640d800 46e85800 45cdd000 c3420000\012case float32/positive/3+3/-1\012tol 4\012in x1 float32 3 : 3fb3abff 3fa41c7a 3f1f3aef\012in x2 float32 3 : 3f6a7999 3fbac564 3f5aae7f\012arg axis int -1\012out float32 - : 406c04b0\012case float32/positive/2x3+2x3/-1\012tol 4\012in x1 float32 2,3 : 3f8dc160 3f8c6be1 3f8ab056 3f7c9ec9 3f96fb36 3f905ccf\012in x2 float32 2,3 : 3f23a585 3f434993 3f64465b 3f8c057d 3f537104 3f965bda\012arg axis int -1\012out float32 2 : 4020b3bd 40583a28\012case float32/positive/2x3+3/-1\012tol 4\012in x1 float32 2,3 : 3fb61ec3 3f2189f7 3fb23486 3fb81a0f 3f7f8d94 3f6e3dbf\012in x2 float32 3 : 3fa4e07a 3f7c7df1 3f9fe78d\012arg axis int -1\012out float32 2 : 40863804 407ffd51\012case float32/positive/4x2x3+2x3/-1\012tol 4\012in x1 float32 4,2,3 : 3f28ec02 3f94d7e8 3f95908f 3f621c47 3f90c69a 3f0c66b9 3f84621e 3f75f0b0 3f3cd86a 3f112bb5 3f872e88 3fb87e80 3f8cd836 3f934d85 3fb8943f 3fa8857d 3f9f8fcd 3f57dfb3 3f072a44 3fb4fd03 3f307a88 3fac8e90 3fb607f8 3fa61af9\012in x2 float32 2,3 : 3f4c93dd 3f458653 3f7001a7 3f906d6c 3f757f05 3f626b52\012arg axis int -1\012out float32 4,2 : 402147c7 40243e9d 4010992b 403b5b21 4047a0e1 405b5082 400a30c6 40810b52\012case float32/positive/2x1x3+4x3/-1\012tol 4\012in x1 float32 2,1,3 : 3fa9db79 3fbf18c7 3f9da626 3f35facd 3f7c5f00 3fbc24d7\012in x2 float32 4,3 : 3fb8bff5 3f9660ed 3f0e1b53 3fb90151 3f28acd0 3f9e806b 3f880cbc 3f167a80 3f880796 3fa3ed77 3f9d544a 3fbb3a25\012arg axis int -1\012out float32 2,4 : 408b4bbd 408da85e 406633f6 40aac0cb 4040023a 405fd0e2 40396a66 4088b509\012case float32/positive/3x2+3x2/-2\012tol 4\012in x1 float32 3,2 : 3fae9440 3f96b2b7 3fb94a4d 3fa372c2 3f8b1a98 3f3795da\012in x2 float32 3,2 : 3f989b75 3facc878 3fb1f79a 3f01e43e 3faa1d78 3f352fab\012arg axis int -2\012out float32 2 : 40a2a8a6 402fa924\012case float32/positive/4x3x2+3x2/-2\012tol 4\012in x1 float32 4,3,2 : 3fbbb4fb 3f8dda5d 3f5530d9 3f9d4027 3f9c3ee3 3fbd729b 3fa636a5 3f6c3752 3f16bf69 3fb457ad 3f42c6c4 3f7ce126 3fa7fd4b 3f2408d0 3fbe57b5 3f7f3c17 3f5bfe88 3f3acfd6 3fa4fd7f 3f844458 3f8220e4 3fa2e37d 3f9e3917 3fbbc8b2\012in x2 float32 3,2 : 3fa5f25d 3f06423e 3f9386fb 3fabf5cc 3f7ac00a 3f5523ec\012arg axis int -2\012out float32 4,2 : 4081d033 405db0cf 4046e055 404cbef1 40883a76 40121d26 4081b727 405e4585\012case float32/positive/2x0+2x0/-1\012tol 4\012in x1 float32 2,0 :\012in x2 float32 2,0 :\012arg axis int -1\012out float32 2 : 00000000 00000000\012case float32/positive/0x3+3/-1\012tol 4\012in x1 float32 0,3 :\012in x2 float32 3 : 3f53ad14 3f2f5060 3f17cf1a\012arg axis int -1\012out float32 0 :\012case float32/positive/3x4+3x4/0\012tol 4\012in x1 float32 3,4 : 3f9f7db9 3fb2f4f8 3f067fbb 3f86c64f 3f8e59f4 3f6429f7 3f569224 3f9b6f86 3f5ae899 3f0e169b 3f72ebc8 3f5184dd\012in x2 float32 3,4 : 3f84a9e9 3fb69410 3fa3586e 3f34cca6 3fa7a3dc 3f66e4e4 3f465c0d 3fbca74c 3fa9369c 3f766cb7 3f893af8 3fae8cd0\012arg axis int 0\012out float32 4 : 4078379a 4055459a 40159582 406990d8\012case float64/whole/3+3/-1\012tol 0\012in x1 float64 3 : 405fc00000000000 c060000000000000 c052000000000000\012in x2 float64 3 : 405fc00000000000 c060000000000000 c022000000000000\012arg axis int -1\012out float64 - : 40e0312000000000\012case float64/whole/2x3+2x3/-1\012tol 0\012in x1 float64 2,3 : 405fc00000000000 c060000000000000 0000000000000000 4050400000000000 c053800000000000 c022000000000000\012in x2 float64 2,3 : 405fc00000000000 c060000000000000 4034000000000000 c055000000000000 c046000000000000 4028000000000000\012arg axis int -1\012out float64 2 : 40dfc04000000000 c0a0b00000000000\012case float64/whole/2x3+3/-1\012tol 0\012in x1 float64 2,3 : 405fc00000000000 c060000000000000 404f800000000000 c055800000000000 c054c00000000000 c042000000000000\012in x2 float64 3 : 405fc00000000000 c060000000000000 c058800000000000\012arg axis int -1\012out float64 2 : 40d9b8c000000000 40a93c0000000000\012case float64/whole/4x2x3+2x3/-1\012tol 0\012in x1 float64 4,2,3 : 405fc00000000000 c060000000000000 4050c00000000000 c044800000000000 4056800000000000 4032000000000000 4051800000000000 c04b000000000000 4052800000000000 c051800000000000 c052400000000000 c031000000000000 404f000000000000 c03f000000000000 c037000000000000 c04e000000000000 c040800000000000 c054c00000000000 404b000000000000 c056800000000000 c056c00000000000 c057400000000000 c049800000000000 c051c00000000000\012in x2 float64 2,3 : 405fc00000000000 c060000000000000 c051400000000000 c047000000000000 c040800000000000 4050000000000000\012arg axis int -1\012out float64 4,2 : 40db3c8000000000 4051000000000000 40c4e40000000000 40b1bd0000000000 40ca3a8000000000 c096dc0000000000 40d8144000000000 4096240000000000\012case float64/whole/2x1x3+4x3/-1\012tol 0\012in x1 float64 2,1,3 : 405fc00000000000 c060000000000000 4057400000000000 4008000000000000 c033000000000000 404c800000000000\012in x2 float64 4,3 : 405fc00000000000 c060000000000000 c056800000000000 4057400000000000 404f800000000000 c04d800000000000 4054c00000000000 c057c00000000000 404c800000000000 4039000000000000 4008000000000000 c04d000000000000\012arg axis int -1\012out float64 2,4 : 40d793c000000000 c09b300000000000 40db588000000000 c0a4560000000000 c0a21a0000000000 c0b0b90000000000 40b4b70000000000 c0a9b00000000000\012case float64/whole/3x2+3x2/-2\012tol 0\012in x1 float64 3,2 : 405fc00000000000 c060000000000000 c02e000000000000 c010000000000000 c044800000000000 4057400000000000\012in x2 float64 3,2 : 405fc00000000000 c060000000000000 c000000000000000 4051000000000000 c024000000000000 4033000000000000\012arg axis int -2\012out float64 2 : 40d02e4000000000 40d175c000000000\012case float64/whole/4x3x2+3x2/-2\012tol 0\012in x1 float64 4,3,2 : 405fc00000000000 c060000000000000 c031000000000000 c033000000000000 c045800000000000 c034000000000000 4052000000000000 4052c00000000000 4046000000000000 c030000000000000 c045000000000000 4056400000000000 4042800000000000 c024000000000000 401c000000000000 402c000000000000 c044000000000000 c032000000000000 c020000000000000 c037000000000000 c04a000000000000 4045800000000000 c052800000000000 404a800000000000\012in x2 float64 3,2 : 405fc00000000000 c060000000000000 4052c00000000000 c04c000000000000 4014000000000000 4046800000000000\012arg axis int -2\012out float64 4,2 : 40cc978000000000 40d0290000000000 40c7e50000000000 c0b25b0000000000 40b3a00000000000 c073a00000000000 c0b4a60000000000 40a6d20000000000\012case float64/whole/2x0+2x0/-1\012tol 0\012in x1 float64 2,0 :\012in x2 float64 2,0 :\012arg axis int -1\012out float64 2 : 0000000000000000 0000000000000000\012case float64/whole/0x3+3/-1\012tol 0\012in x1 float64 0,3 :\012in x2 float64 3 : 405fc00000000000 c060000000000000 402a000000000000\012arg axis int -1\012out float64 0 :\012case float64/whole/3x4+3x4/0\012tol 0\012in x1 float64 3,4 : 405fc00000000000 c060000000000000 c054800000000000 c045000000000000 c008000000000000 4042000000000000 c037000000000000 c058400000000000 4040000000000000 c054000000000000 c03e000000000000 4022000000000000\012in x2 float64 3,4 : 405fc00000000000 c060000000000000 c024000000000000 c038000000000000 4020000000000000 c049000000000000 4055c00000000000 4051c00000000000 c000000000000000 c051800000000000 403b000000000000 c050000000000000\012arg axis int 0\012out float64 4 : 40cf548000000000 40d3b60000000000 c09f1c0000000000 c0b9370000000000\012case float64/positive/3+3/-1\012tol 4\012in x1 float64 3 : 3ff6c860974f3e9c 3fe5bf627f1a5da6 3fe2ee067ac021f4\012in x2 float64 3 : 3fea60e0c30f9ffc 3ff3d83651fe2414 3ff741546fd6fed8\012arg axis int -1\012out float64 - : 4007030a7ccc6f91\012case float64/positive/2x3+2x3/-1\012tol 4\012in x1 float64 2,3 : 3fe0acb72fb0f329 3ff166512eda545d 3ff65c092a3cae0a 3ff72fcebbbaa5d2 3fe801659871c596 3ff3eeb2096c4d84\012in x2 float64 2,3 : 3fea9cd641df05a1 3fec7003fba7b7e1 3feace046dc7f5c4 3ff1d9fe062923db 3fe413bb3a135082 3ff15a465ca02740\012arg axis int -1\012out float64 2 : 40049018c8d5104b 400b824f04fc7fe2\012case float64/positive/2x3+3/-1\012tol 4\012in x1 float64 2,3 : 3ff4aa8b9d9ec8fe 3fe74e7ac075d2d6 3fe5da0d8d18b411 3fe41c31a8bfe069 3ff38c5adef77232 3fe5738bd0c53f3c\012in x2 float64 3 : 3ff7b66be710aed8 3fe74d04cf864a3c 3fe39cfa42c239ac\012arg axis int -1\012out float64 2 : 4006e7aea43f2b56 4001dae06f79a135\012case float64/positive/4x2x3+2x3/-1\012tol 4\012in x1 float64 4,2,3 : 3feeb54d806830db 3ff7112457b5eee6 3ff146a6ab88323a 3ff49628c0f33236 3fef0443a7d41c29 3ff3d5befff82998 3ff503d97c4a5b68 3fe32a6183509aff 3ff708288b0ccae4 3fedab4b9953f5d0 3ff412b93b1e4640 3fe1b046add472e1 3ff6429362f816d1 3fec88168969e165 3ff21dec77dc1c98 3ff60eb8a02fd04e 3fe89048df9a43b5 3fe1a7f434156ff0 3fef60d76465e3be 3ff05fedab04f75b 3fe154f70caee6f5 3ff0cd3ed28e2b12 3ff4910c21cdad52 3fe2b105fcbd8ed6\012in x2 float64 2,3 : 3fee9de93582ef04 3ff7b9fb35828a9b 3fe386d7e34d9827 3ff6ff588df6c8fc 3fe756dcac87f18d 3ff7ce9c7e0a2ca6\012arg axis int -1\012out float64 4,2 : 400db8227ac9e555 40119a822b0d260f 40082f878e0ae2b7 40088fae865d860e 400ac100f499a8ae 400ae61532d94a0e 40064a653de2dbf9 400a872d113c8ec5\012case float64/positive/2x1x3+4x3/-1\012tol 4\012in x1 float64 2,1,3 : 3ff1a726561cf71f 3ff710248c53bf30 3fe4bbd877e2573e 3ff5145c3f083bc6 3feb6dbe9271ba26 3ff4fe0b5cb915d1\012in x2 float64 4,3 : 3fe2094183dba3f1 3fe53c49705ea71f 3ff5bc8d1c0ee40d 3fe4fe1de3c646b3 3ff7806ce08c5eac 3fee87bf2e2a7762 3fe73a04380ec449 3fea83d2c30d39ea 3ff4f3c06a57b833 3ff20bf2dd1d0a9a 3ff3c29ab6202fb8 3ff14fae1d39b662\012arg axis int -1\012out float64 2,4 : 4003ab4e7d1b5530 400bac80bb2da352 4006bfcd78072997 400dce29d8ba0237 4008c01b5e3983f0 400b002605fc71e6 400b13a5a8e137ab 400fb689d7eae072\012case float64/positive/3x2+3x2/-2\012tol 4\012in x1 float64 3,2 : 3fe274e665b00930 3fe90b77a9244a49 3fe5100348d84dc6 3ff54f70f4a148fe 3ff63b37da988a1e 3ff18d6a8c934c3b\012in x2 float64 3,2 : 3fecea0d3d7f1c5f 3fed741c80ca0f7c 3fecc423e1bc8c4c 3ff3c56796233fa2 3ff53568cb08efd4 3ff04fe6ebb98e03\012arg axis int -2\012out float64 2 : 4007a310b2245404 400be07b3fd8b3f9\012case float64/positive/4x3x2+3x2/-2\012tol 4\012in x1 float64 4,3,2 : 3ff033663b01498e 3ff0a9c3178d9ac4 3ff0b6b87adf6bf8 3ff2614e67bbd502 3ff56505006d79be 3fe972be5c5c4f86 3ff4317919f02943 3fe9c5d5d30b1f9e 3fe2a097b24617fa 3ff266c48d9cca78 3fe7a334e05ac9fc 3ff348757f9af5a4 3ff204b7349044fc 3fea1e5dc67dd4f1 3ff69b0efc17a884 3fe216d30e4bcfa2 3ff50a0afe7eb262 3ff774c959698219 3fe31dd639cf4513 3fed5a1b729ebebf 3fe0216b35252859 3fe8b5cc2f0aba1a 3fe3a69607c05e7a 3ff08779eb96010e\012in x2 float64 3,2 : 3fe6136c356eed75 3ff453950d7c7ca1 3feec84b37a4dd2f 3ff5d4c70eaa0354 3ff6d7577b3718e6 3ff7c41f6f7525a3\012arg axis int -2\012out float64 4,2 : 400ce5f79092f590 401049754fabf47f 4003e18ea4563cb4 401187c574521196 40100d80c57b9025 400fe2edb723136a 3ffc60f894d18a10 400e06f9830486cf\012case float64/positive/2x0+2x0/-1\012tol 4\012in x1 float64 2,0 :\012in x2 float64 2,0 :\012arg axis int -1\012out float64 2 : 0000000000000000 0000000000000000\012case float64/positive/0x3+3/-1\012tol 4\012in x1 float64 0,3 :\012in x2 float64 3 : 3fe698bc63ec816a 3ff385fcdf479e40 3ff778e9c7e86893\012arg axis int -1\012out float64 0 :\012case float64/positive/3x4+3x4/0\012tol 4\012in x1 float64 3,4 : 3ff581073a49d75c 3ff2b447f299a4b3 3fe04535c59c5c19 3ff3b31de007399a 3ff256db54ecb384 3ff7df8c9c906654 3ff0fa17246eb10c 3ff016591f4fffba 3ff6851669a50b84 3ff55f0dbaf8e94c 3fe371176645ff34 3fe06a6dec33b482\012in x2 float64 3,4 : 3ff2a6ec57df958a 3ff148fdde00c38e 3fe9273b9c5db6a9 3feca845f6775292 3ff14344ce5475f6 3fe4193a152a6a97 3fe26affce7d5770 3fe67d6f5e508615 3ff1172fc83f4e80 3ff00f791d27d126 3fed758d3009eddf 3ff5885d52e6515e\012arg axis int 0\012out float64 4 : 40113a3b9c5a28cd 400c53917b0717d9 3ff91d67b9fd7b00 4003ff453bb70283\012case mixed/int8+float32\012tol 0\012in x1 int8 2,3 : 127 -128 55 -77 -79 59\012in x2 float32 2,3 : 42fe0000 c3000000 c2680000 c28a0000 42b40000 c2700000\012out float32 2 : 46e51600 c5a6c800\012case complex128/whole/3x4\012tol 0\012in x1 complex128 3,4 : c01c000000000000 4014000000000000 4010000000000000 4014000000000000 c014000000000000 4008000000000000 401c000000000000 4000000000000000 c010000000000000 4000000000000000 c010000000000000 c000000000000000 4018000000000000 c000000000000000 c020000000000000 4008000000000000 c01c000000000000 3ff0000000000000 0000000000000000 c018000000000000 c020000000000000 4018000000000000 c000000000000000 c010000000000000\012in x2 complex128 3,4 : c020000000000000 c000000000000000 c014000000000000 4000000000000000 c000000000000000 c018000000000000 c018000000000000 4014000000000000 4008000000000000 4010000000000000 4020000000000000 3ff0000000000000 c010000000000000 c018000000000000 4000000000000000 4000000000000000 4010000000000000 c01c000000000000 c014000000000000 4010000000000000 401c000000000000 c020000000000000 c010000000000000 401c000000000000\012out complex128 3 : c010000000000000 4065400000000000 c04e000000000000 c053000000000000 c066e00000000000 401c000000000000\012case complex64/whole/3x4\012tol 0\012in x1 complex64 3,4 : 40e00000 c0400000 40000000 40c00000 c0c00000 bf800000 41000000 80000000 c0a00000 3f800000 c0a00000 3f800000 c0e00000 c1000000 00000000 c0e00000 40800000 c0a00000 40400000 c0000000 c0800000 c0a00000 80000000 bf800000\012in x2 complex64 3,4 : 41000000 40400000 40800000 3f800000 40c00000 40000000 41000000 c0000000 40c00000 80000000 3f800000 c0e00000 bf800000 40000000 40e00000 c0400000 40a00000 00000000 00000000 40e00000 40400000 00000000 c0800000 40a00000\012out complex64 3 : 42ae0000 3f800000 c1f00000 425c0000 c1300000 42640000\012"}
;
string_0_sysvq0asl const vecdotCases_0_vecu46wye1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I6710847638368387441_vecu46wye1)}
;
