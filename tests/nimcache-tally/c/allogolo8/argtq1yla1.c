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
LongString_0_sysvq0asl const strlit_0_I974255416952688781_argtq1yla1 = {
  .fullLen_0 = IL64(68773), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function argsort\012case bool/n6\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012arg stable bool 1\012arg descending bool 0\012out int64 6 : 1 2 5 0 3 4\012case bool/n6-descending\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012arg stable bool 1\012arg descending bool 1\012out int64 6 : 0 3 4 1 2 5\012case bool/n0\012tol 0\012in x bool 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case bool/n0-descending\012tol 0\012in x bool 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case bool/n1\012tol 0\012in x bool 1 : 0\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case bool/n1-descending\012tol 0\012in x bool 1 : 0\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case bool/n2\012tol 0\012in x bool 2 : 1 0\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case bool/n2-descending\012tol 0\012in x bool 2 : 1 0\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case bool/n17\012tol 0\012in x bool 17 : 0 0 1 1 0 0 1 1 0 1 1 1 1 1 1 1 1\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 0 1 4 5 8 2 3 6 7 9 10 11 12 13 14 15 16\012case bool/n17-descending\012tol 0\012in x bool 17 : 0 0 1 1 0 0 1 1 0 1 1 1 1 1 1 1 1\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 2 3 6 7 9 10 11 12 13 14 15 16 0 1 4 5 8\012case bool/n100\012tol 0\012in x bool 100 : 1 1 0 1 1 0 1 1 1 0 1 1 1 1 1 0 1 0 0 0 1 0 0 1 1 0 0 1 0 1 0 1 0 1 0 1 1 0 1 0 1 1 1 1 0 1 1 1 1 0 0 1 1 0 1 1 0 1 0 1 1 1 1 0 1 1 0 1 1 1 1 0 1 1 1 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0 1 1 1 1 1 0 1 1 1 1\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 2 5 9 15 17 18 19 21 22 25 26 28 30 32 34 37 39 44 49 50 53 56 58 63 66 71 75 76 80 81 82 84 85 86 87 89 95 0 1 3 4 6 7 8 10 11 12 13 14 16 20 23 24 27 29 31 33 35 36 38 40 41 42 43 45 46 47 48 51 52 54 55 57 59 60 61 62 64 65 67 68 69 70 72 73 74 77 78 79 83 88 90 91 92 93 94 96 97 98 99\012case bool/n100-descending\012tol 0\012in x bool 100 : 1 1 0 1 1 0 1 1 1 0 1 1 1 1 1 0 1 0 0 0 1 0 0 1 1 0 0 1 0 1 0 1 0 1 0 1 1 0 1 0 1 1 1 1 0 1 1 1 1 0 0 1 1 0 1 1 0 1 0 1 1 1 1 0 1 1 0 1 1 1 1 0 1 1 1 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0 1 1 1 1 1 0 1 1 1 1\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 0 1 3 4 6 7 8 10 11 12 13 14 16 20 23 24 27 29 31 33 35 36 38 40 41 42 43 45 46 47 48 51 52 54 55 57 59 60 61 62 64 65 67 68 69 70 72 73 74 77 78 79 83 88 90 91 92 93 94 96 97 98 99 2 5 9 15 17 18 19 21 22 25 26 28 30 32 34 37 39 44 49 50 53 56 58 63 66 71 75 76 80 81 82 84 85 86 87 89 95\012case bool/3x4x5-axis0\012tol 0\012in x bool 3,4,5 : 0 1 0 0 0 1 0 0 0 0 0 1 1 0 0 1 1 1 1 0 1 1 0 1 1 1 0 0 0 0 0 0 0 0 1 1 1 0 0 1 1 0 0 1 0 1 0 1 1 0 1 0 1 1 0 0 1 0 0 0\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 0 2 0 0 0 0 0 0 0 0 0 1 1 0 0 2 0 1 1 0 1 0 1 1 2 1 1 1 1 1 1 2 0 1 2 0 1 2 2 2 2 1 2 2 1 2 2 2 2 2 2 0 2 2 1 1 2 0 0 1\012case bool/3x4x5-axis1\012tol 0\012in x bool 3,4,5 : 0 1 0 0 0 1 0 0 0 0 0 1 1 0 0 1 1 1 1 0 1 1 0 1 1 1 0 0 0 0 0 0 0 0 1 1 1 0 0 1 1 0 0 1 0 1 0 1 1 0 1 0 1 1 0 0 1 0 0 0\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 0 1 0 0 0 2 0 1 1 1 1 2 2 2 2 3 3 3 3 3 2 1 0 1 1 0 2 1 2 0 1 0 2 3 2 3 3 3 0 3 3 0 0 3 0 0 1 3 0 1 1 2 1 1 2 2 3 2 2 3\012case bool/3x4x5-axis2\012tol 0\012in x bool 3,4,5 : 0 1 0 0 0 1 0 0 0 0 0 1 1 0 0 1 1 1 1 0 1 1 0 1 1 1 0 0 0 0 0 0 0 0 1 1 1 0 0 1 1 0 0 1 0 1 0 1 1 0 1 0 1 1 0 0 1 0 0 0\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 0 2 3 4 1 1 2 3 4 0 0 3 4 1 2 4 0 1 2 3 2 0 1 3 4 1 2 3 4 0 0 1 2 3 4 2 3 0 1 4 1 2 4 0 3 1 4 0 2 3 1 4 0 2 3 0 2 3 4 1\012case bool/3x4x5-axis-1\012tol 0\012in x bool 3,4,5 : 0 1 0 0 0 1 0 0 0 0 0 1 1 0 0 1 1 1 1 0 1 1 0 1 1 1 0 0 0 0 0 0 0 0 1 1 1 0 0 1 1 0 0 1 0 1 0 1 1 0 1 0 1 1 0 0 1 0 0 0\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 0 2 3 4 1 1 2 3 4 0 0 3 4 1 2 4 0 1 2 3 2 0 1 3 4 1 2 3 4 0 0 1 2 3 4 2 3 0 1 4 1 2 4 0 3 1 4 0 2 3 1 4 0 2 3 0 2 3 4 1\012case bool/3x4x5-axis1-descending\012tol 0\012in x bool 3,4,5 : 0 1 0 0 0 1 0 0 0 0 0 1 1 0 0 1 1 1 1 0 1 1 0 1 1 1 0 0 0 0 0 0 0 0 1 1 1 0 0 1 1 0 0 1 0 1 0 1 1 0 1 0 1 1 0 0 1 0 0 0\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 1 0 2 3 0 3 2 3 0 1 0 3 0 1 2 2 1 1 2 3 0 0 0 0 0 1 3 1 1 2 3 1 2 2 3 2 2 3 3 1 0 3 1 0 0 1 0 2 1 1 2 1 0 2 2 3 2 3 3 3\012case int8/n12\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012arg stable bool 1\012arg descending bool 0\012out int64 12 : 5 1 6 3 9 7 10 0 4 11 2 8\012case int8/n12-descending\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012arg stable bool 1\012arg descending bool 1\012out int64 12 : 2 8 0 4 11 7 10 3 9 1 6 5\012case int8/n0\012tol 0\012in x int8 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case int8/n0-descending\012tol 0\012in x int8 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case int8/n1\012tol 0\012in x int8 1 : 127\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case int8/n1-descending\012tol 0\012in x int8 1 : 127\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case int8/n2\012tol 0\012in x int8 2 : 127 -128\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case int8/n2-descending\012tol 0\012in x int8 2 : 127 -128\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case int8/n17\012tol 0\012in x int8 17 : 127 127 -11 -15 127 127 127 -2 58 127 -78 -88 -92 30 -21 86 -6\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 12 11 10 14 3 2 16 7 13 8 15 0 1 4 5 6 9\012case int8/n17-descending\012tol 0\012in x int8 17 : 127 127 -11 -15 127 127 127 -2 58 127 -78 -88 -92 30 -21 86 -6\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 0 1 4 5 6 9 15 8 13 7 16 2 3 14 10 11 12\012case int8/n100\012tol 0\012in x int8 100 : 127 -128 -97 -56 86 -31 23 127 6 -99 127 -19 -73 127 127 127 73 34 49 -68 54 20 -32 84 -7 22 127 72 55 27 36 92 127 30 127 -71 -47 49 59 -37 127 27 100 127 -25 33 127 127 78 127 61 100 127 78 47 127 13 -47 10 -76 -54 127 127 98 35 -93 127 12 127 127 -82 -43 -71 -94 -84 127 127 -77 67 8 -62 -65 -89 -25 127 76 -69 127 3 61 -22 26 28 127 16 2 127 127 -25 90\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 1 9 2 73 65 82 74 70 77 59 12 35 72 86 19 81 80 3 60 36 57 71 39 22 5 44 83 98 90 11 24 95 88 8 79 58 67 56 94 21 25 6 91 29 41 92 33 45 17 64 30 54 18 37 20 28 38 50 89 78 27 16 85 48 53 23 4 99 31 63 42 51 0 7 10 13 14 15 26 32 34 40 43 46 47 49 52 55 61 62 66 68 69 75 76 84 87 93 96 97\012case int8/n100-descending\012tol 0\012in x int8 100 : 127 -128 -97 -56 86 -31 23 127 6 -99 127 -19 -73 127 127 127 73 34 49 -68 54 20 -32 84 -7 22 127 72 55 27 36 92 127 30 127 -71 -47 49 59 -37 127 27 100 127 -25 33 127 127 78 127 61 100 127 78 47 127 13 -47 10 -76 -54 127 127 98 35 -93 127 12 127 127 -82 -43 -71 -94 -84 127 127 -77 67 8 -62 -65 -89 -25 127 76 -69 127 3 61 -22 26 28 127 16 2 127 127 -25 90\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 0 7 10 13 14 15 26 32 34 40 43 46 47 49 52 55 61 62 66 68 69 75 76 84 87 93 96 97 42 51 63 31 99 4 23 48 53 85 16 27 78 50 89 38 28 20 18 37 54 30 64 17 45 33 92 29 41 91 6 25 21 94 56 67 58 79 8 88 95 24 11 90 44 83 98 5 22 39 71 36 57 60 3 80 81 19 86 35 72 12 59 77 70 74 82 65 73 2 9 1\012case int8/3x4x5-axis0\012tol 0\012in x int8 3,4,5 : 127 -128 76 57 -93 84 54 69 -89 50 -92 72 72 -44 -76 77 -92 54 -99 -38 77 -92 54 -99 -38 -92 72 72 -44 -76 84 54 69 -89 50 127 -128 76 57 -93 11 -29 3 66 10 -22 21 70 98 94 -62 -20 -77 -56 88 71 -48 -95 39 10\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 2 0 2 1 0 1 2 0 0 1 0 2 2 1 0 2 1 2 0 1 1 1 1 0 1 2 0 2 1 0 2 1 1 2 1 0 0 0 2 0 0 2 0 2 2 0 1 1 2 2 1 0 0 0 2 1 2 1 1 2\012case int8/3x4x5-axis1\012tol 0\012in x int8 3,4,5 : 127 -128 76 57 -93 84 54 69 -89 50 -92 72 72 -44 -76 77 -92 54 -99 -38 77 -92 54 -99 -38 -92 72 72 -44 -76 84 54 69 -89 50 127 -128 76 57 -93 11 -29 3 66 10 -22 21 70 98 94 -62 -20 -77 -56 88 71 -48 -95 39 10\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 2 0 3 3 0 3 3 1 1 2 1 1 2 2 3 0 2 0 0 1 1 3 0 0 3 0 0 2 2 1 2 2 1 1 0 3 1 3 3 2 2 3 3 2 0 1 0 2 3 3 0 2 0 0 2 3 1 1 1 1\012case int8/3x4x5-axis2\012tol 0\012in x int8 3,4,5 : 127 -128 76 57 -93 84 54 69 -89 50 -92 72 72 -44 -76 77 -92 54 -99 -38 77 -92 54 -99 -38 -92 72 72 -44 -76 84 54 69 -89 50 127 -128 76 57 -93 11 -29 3 66 10 -22 21 70 98 94 -62 -20 -77 -56 88 71 -48 -95 39 10\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 1 4 3 2 0 3 4 1 2 0 0 4 3 1 2 3 1 4 2 0 3 1 4 2 0 0 4 3 1 2 3 4 1 2 0 1 4 3 2 0 1 2 4 0 3 0 1 2 4 3 2 0 3 1 4 2 1 4 3 0\012case int8/3x4x5-axis-1\012tol 0\012in x int8 3,4,5 : 127 -128 76 57 -93 84 54 69 -89 50 -92 72 72 -44 -76 77 -92 54 -99 -38 77 -92 54 -99 -38 -92 72 72 -44 -76 84 54 69 -89 50 127 -128 76 57 -93 11 -29 3 66 10 -22 21 70 98 94 -62 -20 -77 -56 88 71 -48 -95 39 10\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 1 4 3 2 0 3 4 1 2 0 0 4 3 1 2 3 1 4 2 0 3 1 4 2 0 0 4 3 1 2 3 4 1 2 0 1 4 3 2 0 1 2 4 0 3 0 1 2 4 3 2 0 3 1 4 2 1 4 3 0\012case int8/3x4x5-axis1-descending\012tol 0\012in x int8 3,4,5 : 127 -128 76 57 -93 84 54 69 -89 50 -92 72 72 -44 -76 77 -92 54 -99 -38 77 -92 54 -99 -38 -92 72 72 -44 -76 84 54 69 -89 50 127 -128 76 57 -93 11 -29 3 66 10 -22 21 70 98 94 -62 -20 -77 -56 88 71 -48 -95 39 10\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 0 2 0 0 1 1 1 2 2 3 3 3 1 1 2 2 0 3 3 0 3 1 3 3 2 2 2 1 1 0 0 0 2 2 1 1 3 0 0 3 3 1 1 1 1 0 2 0 0 2 1 0 2 3 0 2 3 3 2 3\012case int16/n12\012tol 0\012in x int16 12 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3\012arg stable bool 1\012arg descending bool 0\012out int64 12 : 5 1 6 3 9 7 10 0 4 11 2 8\012case int16/n12-descending\012tol 0\012in x int16 12 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3\012arg stable bool 1\012arg descending bool 1\012out int64 12 : 2 8 0 4 11 7 10 3 9 1 6 5\012case int16/n0\012tol 0\012in x int16 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case int16/n0-descending\012tol 0\012in x int16 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case int16/n1\012tol 0\012in x int16 1 : 32767\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case int16/n1-descending\012tol 0\012in x int16 1 : 32767\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case int16/n2\012tol 0\012in x int16 2 : 32767 -32768\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case int16/n2-descending\012tol 0\012in x int16 2 : 32767 -32768\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case int16/n17\012tol 0\012in x int16 17 : 32767 -32768 32767 12 25 -70 32767 42 -13 -3 36 32767 32767 -66 32767 80 -48\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 1 5 13 16 8 9 3 4 10 7 15 0 2 6 11 12 14\012case int16/n17-descending\012tol 0\012in x int16 17 : 32767 -32768 32767 12 25 -70 32767 42 -13 -3 36 32767 32767 -66 32767 80 -48\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 0 2 6 11 12 14 15 7 10 4 3 9 8 16 13 5 1\012case int16/n100\012tol 0\012in x int16 100 : 32767 32767 -88 -86 -94 32767 32767 -9 32767 32767 -58 59 32767 15 -11 -53 32767 64 -38 51 -91 5 32767 60 30 20 32767 -83 31 -80 76 -93 32767 0 32767 -56 -74 48 -23 32767 86 32 32767 -56 32767 -38 32767 32767 -93 32767 12 32767 -67 76 57 -7 -46 32767 33 63 -48 37 14 32767 32767 49 13 51 96 89 66 32767 -88 75 83 12 -48 56 32767 81 80 32767 -65 -56 32767 32767 -90 59 -4 32767 -51 -77 92 42 -75 6 -97 32767 -71 32767\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 96 4 31 48 20 86 2 72 3 27 29 91 94 36 98 52 82 10 35 43 83 15 90 60 76 56 18 45 38 14 7 55 88 33 21 95 50 75 66 62 13 25 24 28 41 58 61 93 37 65 19 67 77 54 11 87 23 59 17 70 73 30 53 80 79 74 40 69 92 68 0 1 5 6 8 9 12 16 22 26 32 34 39 42 44 46 47 49 51 57 63 64 71 78 81 84 85 89 97 99\012case int16/n100-descending\012tol 0\012in x int16 100 : 32767 32767 -88 -86 -94 32767 32767 -9 32767 32767 -58 59 32767 15 -11 -53 32767 64 -38 51 -91 5 32767 60 30 20 32767 -83 31 -80 76 -93 32767 0 32767 -56 -74 48 -23 32767 86 32 32767 -56 32767 -38 32767 32767 -93 32767 12 32767 -67 76 57 -7 -46 32767 33 63 -48 37 14 32767 32767 49 13 51 96 89 66 32767 -88 75 83 12 -48 56 32767 81 80 32767 -65 -56 32767 32767 -90 59 -4 32767 -51 -77 92 42 -75 6 -97 32767 -71 32767\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 0 1 5 6 8 9 12 16 22 26 32 34 39 42 44 46 47 49 51 57 63 64 71 78 81 84 85 89 97 99 68 92 69 40 74 79 80 30 53 73 70 17 59 23 11 87 54 77 19 67 65 37 93 61 58 41 28 24 25 13 62 66 50 75 95 21 33 88 55 7 14 38 18 45 56 60 76 90 15 35 43 83 10 82 52 98 36 94 91 29 27 3 2 72 86 20 31 48 4 96\012case int16/3x4x5-axis0\012tol 0\012in x int16 3,4,5 : 32767 -32768 43 -43 29 -81 -83 38 43 28 52 -1 7 -64 34 86 -88 92 36 -94 86 -88 92 36 -94 52 -1 7 -64 34 -81 -83 38 43 28 32767 -32768 43 -43 29 -5 58 -46 -44 -74 -74 -61 -42 60 -79 -65 -42 74 75 -28 -82 -66 -3 75 71\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 2 0 2 2 1 0 0 2 1 2 1 1 0 0 2 2 1 2 1 0 1 1 0 0 2 2 2 1 0 0 2 2 1 1 1 0 0 1 0 1 0 2 1 1 0 1 1 0 2 1 0 0 2 2 0 1 2 0 2 2\012case int16/3x4x5-axis1\012tol 0\012in x int16 3,4,5 : 32767 -32768 43 -43 29 -81 -83 38 43 28 52 -1 7 -64 34 86 -88 92 36 -94 86 -88 92 36 -94 52 -1 7 -64 34 -81 -83 38 43 28 32767 -32768 43 -43 29 -5 58 -46 -44 -74 -74 -61 -42 60 -79 -65 -42 74 75 -28 -82 -66 -3 75 71\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 1 0 2 2 3 2 3 1 0 1 3 1 0 3 0 0 2 3 1 2 2 3 1 1 0 1 0 2 3 2 0 2 3 0 3 3 1 0 2 1 3 3 0 0 1 1 1 1 1 0 2 2 3 2 2 0 0 2 3 3\012case int16/3x4x5-axis2\012tol 0\012in x int16 3,4,5 : 32767 -32768 43 -43 29 -81 -83 38 43 28 52 -1 7 -64 34 86 -88 92 36 -94 86 -88 92 36 -94 52 -1 7 -64 34 -81 -83 38 43 28 32767 -32768 43 -43 29 -5 58 -46 -44 -74 -74 -61 -42 60 -79 -65 -42 74 75 -28 -82 -66 -3 75 71\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 1 3 4 2 0 1 0 4 2 3 3 1 2 4 0 4 1 3 0 2 4 1 3 0 2 3 1 2 4 0 1 0 4 2 3 1 3 4 2 0 4 2 3 0 1 4 0 1 2 3 0 1 4 2 3 0 1 2 4 3\012case int16/3x4x5-axis-1\012tol 0\012in x int16 3,4,5 : 32767 -32768 43 -43 29 -81 -83 38 43 28 52 -1 7 -64 34 86 -88 92 36 -94 86 -88 92 36 -94 52 -1 7 -64 34 -81 -83 38 43 28 32767 -32768 43 -43 29 -5 58 -46 -44 -74 -74 -61 -42 60 -79 -65 -42 74 75 -28 -82 -66 -3 75 71\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 1 3 4 2 0 1 0 4 2 3 3 1 2 4 0 4 1 3 0 2 4 1 3 0 2 3 1 2 4 0 1 0 4 2 3 1 3 4 2 0 4 2 3 0 1 4 0 1 2 3 0 1 4 2 3 0 1 2 4 3\012case int16/3x4x5-axis1-descending\012tol 0\012in x int16 3,4,5 : 32767 -32768 43 -43 29 -81 -83 38 43 28 52 -1 7 -64 34 86 -88 92 36 -94 86 -88 92 36 -94 52 -1 7 -64 34 -81 -83 38 43 28 32767 -32768 43 -43 29 -5 58 -46 -44 -74 -74 -61 -42 60 -79 -65 -42 74 75 -28 -82 -66 -3 75 71\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 0 2 3 1 2 3 1 0 3 0 2 3 1 0 1 1 0 2 2 3 3 1 0 2 1 0 2 3 0 3 1 0 2 3 2 2 3 1 1 0 0 0 2 2 3 2 2 3 3 2 1 1 1 1 0 3 3 0 0 1\012case int32/n12\012tol 0\012in x int32 12 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3\012arg stable bool 1\012arg descending bool 0\012out int64 12 : 5 1 6 3 9 7 10 0 4 11 2 8\012case int32/n12-descending\012tol 0\012in x int32 12 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3\012arg stable bool 1\012arg descending bool 1\012out int64 12 : 2 8 0 4 11 7 10 3 9 1 6 5\012case int32/n0\012tol 0\012in x int32 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case int32/n0-descending\012tol 0\012in x int32 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case int32/n1\012tol 0\012in x int32 1 : 2147483647\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case int32/n1-descending\012tol 0\012in x int32 1 : 2147483647\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case int32/n2\012tol 0\012in x int32 2 : 2147483647 -2147483648\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case int32/n2-descending\012tol 0\012in x int32 2 : 2147483647 -2147483648\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case int32/n17\012tol 0\012in x int32 17 : 2147483647 -2147483648 2147483647 2147483647 -59 -100 -31 49 74 2147483647 2147483647 62 -95 -9 24 86 -61\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 1 5 12 16 4 6 13 14 7 11 8 15 0 2 3 9 10\012case int32/n17-descending\012tol 0\012in x int32 17 : 2147483647 -2147483648 2147483647 2147483647 -59 -100 -31 49 74 2147483647 2147483647 62 -95 -9 24 86 -61\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 0 2 3 9 10 15 8 11 7 14 13 6 4 16 12 5 1\012case int32/n100\012tol 0\012in x int32 100 : 2147483647 -2147483648 2147483647 2147483647 48 21 -21 -27 54 2147483647 18 1 -9 -43 77 83 4 2147483647 7 2147483647 100 2147483647 -59 2147483647 2147483647 2147483647 -34 10 -94 -80 83 56 2147483647 64 2147483647 2147483647 2147483647 54 89 -78 2147483647 28 -8 39 -51 23 90 -59 2147483647 57 2147483647 2147483647 67 29 84 63 -48 2147483647 82 -26 -15 2147483647 2147483647 75 9 54 -96 55 -73 95 -42 29 55 -2 2147483647 2147483647 -44 93 3 -10 41 2147483647 27 76 2147483647 100 84 52 -21 0 -93 34 -83 2147483647 24 20 -50 86 2147483647 -51\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 1 66 28 90 92 29 39 68 22 47 44 99 96 56 76 13 70 26 7 59 6 88 60 79 12 42 73 89 11 78 16 18 64 27 10 95 5 45 94 82 41 53 71 91 43 80 4 87 8 37 65 67 72 31 49 55 33 52 63 83 14 58 15 30 54 86 97 38 46 77 69 20 85 0 2 3 9 17 19 21 23 24 25 32 34 35 36 40 48 50 51 57 61 62 74 75 81 84 93 98\012case int32/n100-descending\012tol 0\012in x int32 100 : 2147483647 -2147483648 2147483647 2147483647 48 21 -21 -27 54 2147483647 18 1 -9 -43 77 83 4 2147483647 7 2147483647 100 2147483647 -59 2147483647 2147483647 2147483647 -34 10 -94 -80 83 56 2147483647 64 2147483647 2147483647 2147483647 54 89 -78 2147483647 28 -8 39 -51 23 90 -59 2147483647 57 2147483647 2147483647 67 29 84 63 -48 2147483647 82 -26 -15 2147483647 2147483647 75 9 54 -96 55 -73 95 -42 29 55 -2 2147483647 2147483647 -44 93 3 -10 41 2147483647 27 76 2147483647 100 84 52 -21 0 -93 34 -83 2147483647 24 20 -50 86 2147483647 -51\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 0 2 3 9 17 19 21 23 24 25 32 34 35 36 40 48 50 51 57 61 62 74 75 81 84 93 98 20 85 69 77 46 38 97 54 86 15 30 58 14 83 63 52 33 55 49 31 67 72 8 37 65 87 4 80 43 91 53 71 41 82 94 45 5 95 10 27 64 18 16 78 11 89 73 42 12 79 60 6 88 59 7 26 70 13 76 56 96 44 99 22 47 68 39 29 92 90 28 66 1\012case int32/3x4x5-axis0\012tol 0\012in x int32 3,4,5 : 2147483647 -2147483648 61 -96 -51 61 40 23 -38 92 44 82 -74 -2 3 91 70 -17 -79 82 91 70 -17 -79 82 44 82 -74 -2 3 61 40 23 -38 92 2147483647 -2147483648 61 -96 -51 48 -77 5 77 79 75 19 -63 7 -34 73 49 -90 9 49 50 94 -74 23 96\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 2 0 1 0 0 1 2 1 0 2 0 1 2 1 0 2 1 2 1 1 1 2 2 1 2 0 0 2 1 1 1 2 0 0 2 0 0 0 0 0 0 1 0 2 1 2 1 0 2 0 2 0 1 2 1 1 2 1 2 2\012case int32/3x4x5-axis1\012tol 0\012in x int32 3,4,5 : 2147483647 -2147483648 61 -96 -51 61 40 23 -38 92 44 82 -74 -2 3 91 70 -17 -79 82 91 70 -17 -79 82 44 82 -74 -2 3 61 40 23 -38 92 2147483647 -2147483648 61 -96 -51 48 -77 5 77 79 75 19 -63 7 -34 73 49 -90 9 49 50 94 -74 23 96\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 2 0 2 0 0 1 1 3 3 2 3 3 1 1 3 0 2 0 2 1 1 3 1 3 3 2 2 0 0 1 0 0 2 2 0 3 1 3 1 2 0 0 2 1 1 3 1 3 2 2 2 2 1 3 0 1 3 0 0 3\012case int32/3x4x5-axis2\012tol 0\012in x int32 3,4,5 : 2147483647 -2147483648 61 -96 -51 61 40 23 -38 92 44 82 -74 -2 3 91 70 -17 -79 82 91 70 -17 -79 82 44 82 -74 -2 3 61 40 23 -38 92 2147483647 -2147483648 61 -96 -51 48 -77 5 77 79 75 19 -63 7 -34 73 49 -90 9 49 50 94 -74 23 96\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 1 3 4 2 0 3 2 1 0 4 2 3 4 0 1 3 2 1 4 0 3 2 1 4 0 2 3 4 0 1 3 2 1 0 4 1 3 4 2 0 1 2 0 3 4 2 4 3 1 0 2 3 1 4 0 2 3 0 1 4\012case int32/3x4x5-axis-1\012tol 0\012in x int32 3,4,5 : 2147483647 -2147483648 61 -96 -51 61 40 23 -38 92 44 82 -74 -2 3 91 70 -17 -79 82 91 70 -17 -79 82 44 82 -74 -2 3 61 40 23 -38 92 2147483647 -2147483648 61 -96 -51 48 -77 5 77 79 75 19 -63 7 -34 73 49 -90 9 49 50 94 -74 23 96\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 1 3 4 2 0 3 2 1 0 4 2 3 4 0 1 3 2 1 4 0 3 2 1 4 0 2 3 4 0 1 3 2 1 0 4 1 3 4 2 0 1 2 0 3 4 2 4 3 1 0 2 3 1 4 0 2 3 0 1 4\012case int32/3x4x5-axis1-descending\012tol 0\012in x int32 3,4,5 : 2147483647 -2147483648 61 -96 -51 61 40 23 -38 92 44 82 -74 -2 3 91 70 -17 -79 82 91 70 -17 -79 82 44 82 -74 -2 3 61 40 23 -38 92 2147483647 -2147483648 61 -96 -51 48 -77 5 77 79 75 19 -63 7 -34 73 49 -90 9 49 50 94 -74 23 96\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 0 2 0 2 1 3 3 1 1 3 1 1 3 3 2 2 0 2 0 0 3 1 3 1 2 0 0 2 2 0 2 2 0 0 1 1 3 1 3 3 1 3 0 0 3 2 2 1 3 0 3 1 3 2 2 0 0 2 1 1\012case int64/n12\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012arg stable bool 1\012arg descending bool 0\012out int64 12 : 5 1 6 3 9 7 10 0 4 11 2 8\012case int64/n12-descending\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012arg stable bool 1\012arg descending bool 1\012out int64 12 : 2 8 0 4 11 7 10 3 9 1 6 5\012case int64/n0\012tol 0\012in x int64 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case int64/n0-descending\012tol 0\012in x int64 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case int64/n1\012tol 0\012in x int64 1 : 9223372036854775807\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case int64/n1-descending\012tol 0\012in x int64 1 : 9223372036854775807\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case int64/n2\012tol 0\012in x int64 2 : 9223372036854775807 -9223372036854775808\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case int64/n2-descending\012tol 0\012in x int64 2 : 9223372036854775807 -9223372036854775808\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case int64/n17\012tol 0\012in x int64 17 : 9223372036854775807 -9223372036854775808 10 9223372036854775807 -95 9223372036854775807 45 -54 9223372036854775807 -34 9223372036854775807 80 76 3 -46 33 9223372036854775807\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 1 4 7 14 9 13 2 15 6 12 11 0 3 5 8 10 16\012case int64/n17-descending\012tol 0\012in x int64 17 : 9223372036854775807 -9223372036854775808 10 9223372036854775807 -95 9223372036854775807 45 -54 9223372036854775807 -34 9223372036854775807 80 76 3 -46 33 9223372036854775807\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 0 3 5 8 10 16 11 12 6 15 2 13 9 14 7 4 1\012case int64/n100\012tol 0\012in x int64 100 : 9223372036854775807 -9223372036854775808 -40 -82 61 87 -76 9223372036854775807 50 2 6 57 9223372036854775807 9223372036854775807 9223372036854775807 94 9223372036854775807 -8 47 9223372036854775807 48 70 -87 18 9223372036854775807 -81 -12 57 4 9223372036854775807 9223372036854775807 -45 -25 9223372036854775807 -93 9223372036854775807 71 -28 3 9223372036854775807 9223372036854775807 -11 80 -62 -69 9223372036854775807 -6 9223372036854775807 -90 73 9223372036854775807 61 47 9223372036854775807 -53 57 91 -61 6 38 9223372036854775807 9223372036854775807 62 55 -3 0 9223372036854775807 99 27 94 29 20 9223372036854775807 9223372036854775807 -59 91 -12 9223372036854775807 9223372036854775807 22 9223372036854775807 -99 9223372036854775807 49 -38 97 -62 9223372036854775807 -74 9223372036854775807 86 57 9223372036854775807 9223372036854775807 45 49 -12 -12 89 97\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 1 81 34 48 22 3 25 6 88 44 43 86 57 74 54 31 2 84 37 32 26 76 96 97 41 17 46 64 65 9 38 28 10 58 23 71 79 68 70 59 94 18 52 20 83 95 8 63 11 27 55 91 4 51 62 21 36 49 42 90 5 98 56 75 15 69 85 99 67 0 7 12 13 14 16 19 24 29 30 33 35 39 40 45 47 50 53 60 61 66 72 73 77 78 80 82 87 89 92 93\012case int64/n100-descending\012tol 0\012in x int64 100 : 9223372036854775807 -9223372036854775808 -40 -82 61 87 -76 9223372036854775807 50 2 6 57 9223372036854775807 9223372036854775807 9223372036854775807 94 9223372036854775807 -8 47 9223372036854775807 48 70 -87 18 9223372036854775807 -81 -12 57 4 9223372036854775807 9223372036854775807 -45 -25 9223372036854775807 -93 9223372036854775807 71 -28 3 9223372036854775807 9223372036854775807 -11 80 -62 -69 9223372036854775807 -6 9223372036854775807 -90 73 9223372036854775807 61 47 9223372036854775807 -53 57 91 -61 6 38 9223372036854775807 9223372036854775807 62 55 -3 0 9223372036854775807 99 27 94 29 20 9223372036854775807 9223372036854775807 -59 91 -12 9223372036854775807 9223372036854775807 22 9223372036854775807 -99 9223372036854775807 49 -38 97 -62 9223372036854775807 -74 9223372036854775807 86 57 9223372036854775807 9223372036854775807 45 49 -12 -12 89 97\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 0 7 12 13 14 16 19 24 29 30 33 35 39 40 45 47 50 53 60 61 66 72 73 77 78 80 82 87 89 92 93 67 85 99 15 69 56 75 98 5 90 42 49 36 21 62 4 51 11 27 55 91 63 8 83 95 20 18 52 94 59 70 68 79 71 23 10 58 28 38 9 65 64 46 17 41 26 76 96 97 32 37 84 2 31 54 74 57 43 86 44 88 6 25 3 22 48 34 81 1\012case int64/3x4x5-axis0\012tol 0\012in x int64 3,4,5 : 9223372036854775807 -9223372036854775808 -43 64 -16 60 -65 98 -83 76 -7 14 -31 -88 -75 61 -42 75 52 -1 61 -42 75 52 -1 -7 14 -31 -88 -75 60 -65 98 -83 76 9223372036854775807 -9223372036854775808 -43 64 -16 -68 -5 -77 -23 73 -53 -33 -10 -94 68 92 51 -92 -56 -11 100 71 -3 -63 73\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 2 0 2 2 0 2 0 1 2 1 0 1 2 0 0 0 1 1 2 1 1 1 0 1 1 1 2 2 1 2 1 0 0 1 2 2 0 2 0 0 0 2 1 0 2 0 1 0 0 0 2 2 1 2 1 1 2 0 1 2\012case int64/3x4x5-axis1\012tol 0\012in x int64 3,4,5 : 9223372036854775807 -9223372036854775808 -43 64 -16 60 -65 98 -83 76 -7 14 -31 -88 -75 61 -42 75 52 -1 61 -42 75 52 -1 -7 14 -31 -88 -75 60 -65 98 -83 76 9223372036854775807 -9223372036854775808 -43 64 -16 -68 -5 -77 -23 73 -53 -33 -10 -94 68 92 51 -92 -56 -11 100 71 -3 -63 73\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 2 0 0 2 2 1 1 2 1 0 3 3 3 3 3 0 2 1 0 1 1 3 3 1 1 2 2 1 2 3 0 0 0 0 0 3 1 2 3 2 0 1 2 1 2 1 0 0 3 1 2 2 1 2 0 3 3 3 0 3\012case int64/3x4x5-axis2\012tol 0\012in x int64 3,4,5 : 9223372036854775807 -9223372036854775808 -43 64 -16 60 -65 98 -83 76 -7 14 -31 -88 -75 61 -42 75 52 -1 61 -42 75 52 -1 -7 14 -31 -88 -75 60 -65 98 -83 76 9223372036854775807 -9223372036854775808 -43 64 -16 -68 -5 -77 -23 73 -53 -33 -10 -94 68 92 51 -92 -56 -11 100 71 -3 -63 73\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 1 2 4 3 0 3 1 0 4 2 3 4 2 0 1 1 4 3 0 2 1 4 3 0 2 3 4 2 0 1 3 1 0 4 2 1 2 4 3 0 2 0 3 1 4 3 0 1 2 4 2 3 4 1 0 3 2 1 4 0\012case int64/3x4x5-axis-1\012tol 0\012in x int64 3,4,5 : 9223372036854775807 -9223372036854775808 -43 64 -16 60 -65 98 -83 76 -7 14 -31 -88 -75 61 -42 75 52 -1 61 -42 75 52 -1 -7 14 -31 -88 -75 60 -65 98 -83 76 9223372036854775807 -9223372036854775808 -43 64 -16 -68 -5 -77 -23 73 -53 -33 -10 -94 68 92 51 -92 -56 -11 100 71 -3 -63 73\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 1 2 4 3 0 3 1 0 4 2 3 4 2 0 1 1 4 3 0 2 1 4 3 0 2 3 4 2 0 1 3 1 0 4 2 1 2 4 3 0 2 0 3 1 4 3 0 1 2 4 2 3 4 1 0 3 2 1 4 0\012case int64/3x4x5-axis1-descending\012tol 0\012in x int64 3,4,5 : 9223372036854775807 -9223372036854775808 -43 64 -16 60 -65 98 -83 76 -7 14 -31 -88 -75 61 -42 75 52 -1 61 -42 75 52 -1 -7 14 -31 -88 -75 60 -65 98 -83 76 9223372036854775807 -9223372036854775808 -43 64 -16 -68 -5 -77 -23 73 -53 -33 -10 -94 68 92 51 -92 -56 -11 100 71 -3 -63 73\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 0 2 1 0 1 3 3 3 3 3 1 1 2 1 0 2 0 0 2 2 3 1 2 3 2 0 0 0 0 0 2 2 1 2 3 1 3 3 1 1 3 3 3 0 0 2 2 1 2 3 1 0 0 3 1 0 1 2 1 2\012case uint8/n12\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012arg stable bool 1\012arg descending bool 0\012out int64 12 : 1 5 6 3 9 7 10 0 4 11 2 8\012case uint8/n12-descending\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012arg stable bool 1\012arg descending bool 1\012out int64 12 : 2 8 0 4 11 7 10 3 9 1 5 6\012case uint8/n0\012tol 0\012in x uint8 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case uint8/n0-descending\012tol 0\012in x uint8 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case uint8/n1\012tol 0\012in x uint8 1 : 255\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case uint8/n1-descending\012tol 0\012in x uint8 1 : 255\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case uint8/n2\012tol 0\012in x uint8 2 : 255 0\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case uint8/n2-descending\012tol 0\012in x uint8 2 : 255 0\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case uint8/n17\012tol 0\012in x uint8 17 : 255 0 76 15 39 33 18 255 22 62 46 255 59 76 84 47 255\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 1 3 6 8 5 4 10 15 12 9 2 13 14 0 7 11 16\012case uint8/n17-descending\012tol 0\012in x uint8 17 : 255 0 76 15 39 33 18 255 22 62 46 255 59 76 84 47 255\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 0 7 11 16 14 2 13 9 12 15 10 4 5 8 6 3 1\012case uint8/n100\012tol 0\012in x uint8 100 : 255 0 10 77 31 255 38 83 41 255 77 34 255 28 27 255 97 96 44 76 56 2 36 87 99 26 48 4 255 255 8 46 56 20 255 10 12 23 255 255 51 10 1 23 255 47 70 73 255 255 255 98 8 80 255 85 38 57 255 21 255 88 69 255 38 6 255 34 255 255 70 95 68 51 98 255 20 87 4 12 85 100 255 53 5 255 81 255 255 8 255 18 66 3 18 255 63 2 20 255\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 1 42 21 97 93 27 78 84 65 30 52 89 2 35 41 36 79 91 94 33 76 98 59 37 43 25 14 13 4 11 67 22 6 56 64 8 18 31 45 26 40 73 83 20 32 57 96 92 72 62 46 70 47 19 3 10 53 86 7 55 80 23 77 61 71 17 16 51 74 24 81 0 5 9 12 15 28 29 34 38 39 44 48 49 50 54 58 60 63 66 68 69 75 82 85 87 88 90 95 99\012case uint8/n100-descending\012tol 0\012in x uint8 100 : 255 0 10 77 31 255 38 83 41 255 77 34 255 28 27 255 97 96 44 76 56 2 36 87 99 26 48 4 255 255 8 46 56 20 255 10 12 23 255 255 51 10 1 23 255 47 70 73 255 255 255 98 8 80 255 85 38 57 255 21 255 88 69 255 38 6 255 34 255 255 70 95 68 51 98 255 20 87 4 12 85 100 255 53 5 255 81 255 255 8 255 18 66 3 18 255 63 2 20 255\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 0 5 9 12 15 28 29 34 38 39 44 48 49 50 54 58 60 63 66 68 69 75 82 85 87 88 90 95 99 81 24 51 74 16 17 71 61 23 77 55 80 7 86 53 3 10 19 47 46 70 62 72 92 96 57 20 32 83 40 73 26 45 31 18 8 6 56 64 22 11 67 4 13 14 25 37 43 59 33 76 98 91 94 36 79 2 35 41 30 52 89 65 84 27 78 93 21 97 42 1\012case uint8/3x4x5-axis0\012tol 0\012in x uint8 3,4,5 : 255 0 45 57 95 25 19 95 75 2 87 55 95 46 73 64 45 16 51 26 64 45 16 51 26 87 55 95 46 73 25 19 95 75 2 255 0 45 57 95 3 68 4 72 23 2 21 55 27 47 73 14 89 10 28 57 43 73 86 61\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 2 0 2 1 2 2 0 2 2 0 1 2 2 2 1 2 1 0 0 0 1 1 1 0 1 0 2 0 1 2 2 1 0 0 2 0 2 1 1 2 0 2 0 2 0 1 1 1 0 1 0 0 1 1 0 1 0 2 2 1\012case uint8/3x4x5-axis1\012tol 0\012in x uint8 3,4,5 : 255 0 45 57 95 25 19 95 75 2 87 55 95 46 73 64 45 16 51 26 64 45 16 51 26 87 55 95 46 73 25 19 95 75 2 255 0 45 57 95 3 68 4 72 23 2 21 55 27 47 73 14 89 10 28 57 43 73 86 61\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 1 0 3 2 1 3 1 0 3 3 2 3 1 0 2 0 2 2 1 0 2 3 0 1 2 0 2 3 0 0 1 0 1 3 1 3 1 2 2 3 1 2 0 2 0 0 1 1 1 2 3 3 3 0 1 2 0 2 3 3\012case uint8/3x4x5-axis2\012tol 0\012in x uint8 3,4,5 : 255 0 45 57 95 25 19 95 75 2 87 55 95 46 73 64 45 16 51 26 64 45 16 51 26 87 55 95 46 73 25 19 95 75 2 255 0 45 57 95 3 68 4 72 23 2 21 55 27 47 73 14 89 10 28 57 43 73 86 61\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 1 2 3 4 0 4 1 0 3 2 3 1 4 0 2 2 4 1 3 0 2 4 1 3 0 3 1 4 0 2 4 1 0 3 2 1 2 3 4 0 0 2 4 1 3 0 1 3 4 2 3 1 4 0 2 1 0 4 2 3\012case uint8/3x4x5-axis-1\012tol 0\012in x uint8 3,4,5 : 255 0 45 57 95 25 19 95 75 2 87 55 95 46 73 64 45 16 51 26 64 45 16 51 26 87 55 95 46 73 25 19 95 75 2 255 0 45 57 95 3 68 4 72 23 2 21 55 27 47 73 14 89 10 28 57 43 73 86 61\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 1 2 3 4 0 4 1 0 3 2 3 1 4 0 2 2 4 1 3 0 2 4 1 3 0 3 1 4 0 2 4 1 0 3 2 1 2 3 4 0 0 2 4 1 3 0 1 3 4 2 3 1 4 0 2 1 0 4 2 3\012case uint8/3x4x5-axis1-descending\012tol 0\012in x uint8 3,4,5 : 255 0 45 57 95 25 19 95 75 2 87 55 95 46 73 64 45 16 51 26 64 45 16 51 26 87 55 95 46 73 25 19 95 75 2 255 0 45 57 95 3 68 4 72 23 2 21 55 27 47 73 14 89 10 28 57 43 73 86 61\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 0 2 1 1 0 2 3 2 0 2 3 1 0 3 3 1 0 3 2 1 3 1 1 2 3 1 0 2 3 1 0 2 3 0 0 2 3 0 1 2 2 0 2 3 3 3 3 3 0 1 0 1 1 1 2 1 2 0 2 0\012case uint16/n12\012tol 0\012in x uint16 12 : 3 0 65535 1 3 0 0 2 65535 1 2 3\012arg stable bool 1\012arg descending bool 0\012out int64 12 : 1 5 6 3 9 7 10 0 4 11 2 8\012case uint16/n12-descending\012tol 0\012in x uint16 12 : 3 0 65535 1 3 0 0 2 65535 1 2 3\012arg stable bool 1\012arg descending bool 1\012out int64 12 : 2 8 0 4 11 7 10 3 9 1 5 6\012case uint16/n0\012tol 0\012in x uint16 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case uint16/n0-descending\012tol 0\012in x uint16 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case uint16/n1\012tol 0\012in x uint16 1 : 65535\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case uint16/n1-descending\012tol 0\012in x uint16 1 : 65535\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case uint16/n2\012tol 0\012in x uint16 2 : 65535 0\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case uint16/n2-descending\012tol 0\012in x uint16 2 : 65535 0\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case uint16/n17\012tol 0\012in x uint16 17 : 65535 65535 27 65535 96 61 65535 12 53 29 74 88 44 71 24 65535 11\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 16 7 14 2 9 12 8 5 13 10 11 4 0 1 3 6 15\012case uint16/n17-descending\012tol 0\012in x uint16 17 : 65535 65535 27 65535 96 61 65535 12 53 29 74 88 44 71 24 65535 11\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 0 1 3 6 15 4 11 10 13 5 8 12 9 2 14 7 16\012case uint16/n100\012tol 0\012in x uint16 100 : 65535 0 65535 65535 21 65535 71 67 65535 97 76 97 65535 95 65535 48 35 96 55 65535 63 65535 29 65535 72 81 75 25 46 65535 41 65535 62 90 9 65535 95 65535 53 75 65535 93 65535 43 35 48 62 15 34 27 45 58 87 65535 65535 36 5 65535 93 0 20 93 40 65535 18 32 93 79 65535 97 65535 65535 41 78 7 54 13 65535 50 97 46 65535 47 86 65535 65535 65535 54 91 17 40 72 87 27 51 37 11 6 65535 21\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 1 59 56 97 74 34 96 76 47 89 64 60 4 99 27 49 93 22 65 48 16 44 55 95 62 90 30 72 43 50 28 80 82 15 45 78 94 38 75 87 18 51 32 46 20 7 6 24 91 26 39 10 73 67 25 83 52 92 33 88 41 58 61 66 13 36 17 9 11 69 79 0 2 3 5 8 12 14 19 21 23 29 31 35 37 40 42 53 54 57 63 68 70 71 77 81 84 85 86 98\012case uint16/n100-descending\012tol 0\012in x uint16 100 : 65535 0 65535 65535 21 65535 71 67 65535 97 76 97 65535 95 65535 48 35 96 55 65535 63 65535 29 65535 72 81 75 25 46 65535 41 65535 62 90 9 65535 95 65535 53 75 65535 93 65535 43 35 48 62 15 34 27 45 58 87 65535 65535 36 5 65535 93 0 20 93 40 65535 18 32 93 79 65535 97 65535 65535 41 78 7 54 13 65535 50 97 46 65535 47 86 65535 65535 65535 54 91 17 40 72 87 27 51 37 11 6 65535 21\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 0 2 3 5 8 12 14 19 21 23 29 31 35 37 40 42 53 54 57 63 68 70 71 77 81 84 85 86 98 9 11 69 79 17 13 36 41 58 61 66 88 33 52 92 83 25 67 73 10 26 39 24 91 6 7 20 32 46 51 18 75 87 38 94 78 15 45 82 28 80 50 43 30 72 62 90 95 55 16 44 48 65 22 49 93 27 4 99 60 64 89 47 76 96 34 74 97 56 1 59\012case uint16/3x4x5-axis0\012tol 0\012in x uint16 3,4,5 : 65535 0 29 43 40 39 15 19 32 97 89 59 41 54 64 34 30 99 11 96 34 30 99 11 96 89 59 41 54 64 39 15 19 32 97 65535 0 29 43 40 95 34 91 0 87 50 57 63 86 38 20 41 52 48 94 59 72 29 40 59\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 1 0 0 2 0 0 0 0 0 2 2 1 1 1 0 0 1 1 0 1 2 1 2 1 2 2 2 1 1 1 1 2 0 2 2 2 0 2 2 2 0 2 1 0 1 1 1 2 2 0 0 0 2 0 1 1 2 0 1 0\012case uint16/3x4x5-axis1\012tol 0\012in x uint16 3,4,5 : 65535 0 29 43 40 39 15 19 32 97 89 59 41 54 64 34 30 99 11 96 34 30 99 11 96 89 59 41 54 64 39 15 19 32 97 65535 0 29 43 40 95 34 91 0 87 50 57 63 86 38 20 41 52 48 94 59 72 29 40 59\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 3 0 1 3 0 1 1 0 1 2 2 3 2 0 3 0 2 3 2 1 0 3 2 0 3 2 2 3 2 1 1 0 1 3 0 3 1 0 1 2 2 0 3 0 1 1 2 2 3 3 3 1 1 2 0 0 3 0 1 2\012case uint16/3x4x5-axis2\012tol 0\012in x uint16 3,4,5 : 65535 0 29 43 40 39 15 19 32 97 89 59 41 54 64 34 30 99 11 96 34 30 99 11 96 89 59 41 54 64 39 15 19 32 97 65535 0 29 43 40 95 34 91 0 87 50 57 63 86 38 20 41 52 48 94 59 72 29 40 59\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 1 2 4 3 0 1 2 3 0 4 2 3 1 4 0 3 1 0 4 2 3 1 0 4 2 2 3 1 4 0 1 2 3 0 4 1 2 4 3 0 3 1 4 2 0 4 0 1 2 3 0 1 3 2 4 2 3 0 4 1\012case uint16/3x4x5-axis-1\012tol 0\012in x uint16 3,4,5 : 65535 0 29 43 40 39 15 19 32 97 89 59 41 54 64 34 30 99 11 96 34 30 99 11 96 89 59 41 54 64 39 15 19 32 97 65535 0 29 43 40 95 34 91 0 87 50 57 63 86 38 20 41 52 48 94 59 72 29 40 59\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 1 2 4 3 0 1 2 3 0 4 2 3 1 4 0 3 1 0 4 2 3 1 0 4 2 2 3 1 4 0 1 2 3 0 4 1 2 4 3 0 3 1 4 2 0 4 0 1 2 3 0 1 3 2 4 2 3 0 4 1\012case uint16/3x4x5-axis1-descending\012tol 0\012in x uint16 3,4,5 : 65535 0 29 43 40 39 15 19 32 97 89 59 41 54 64 34 30 99 11 96 34 30 99 11 96 89 59 41 54 64 39 15 19 32 97 65535 0 29 43 40 95 34 91 0 87 50 57 63 86 38 20 41 52 48 94 59 72 29 40 59\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 0 2 3 2 1 2 3 2 0 3 1 1 0 1 2 3 0 1 3 0 3 1 0 1 2 1 0 1 3 0 2 2 3 2 1 0 3 2 0 3 0 3 0 1 2 3 1 1 2 0 1 2 2 3 3 2 0 3 0 1\012case uint32/n12\012tol 0\012in x uint32 12 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3\012arg stable bool 1\012arg descending bool 0\012out int64 12 : 1 5 6 3 9 7 10 0 4 11 2 8\012case uint32/n12-descending\012tol 0\012in x uint32 12 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3\012arg stable bool 1\012arg descending bool 1\012out int64 12 : 2 8 0 4 11 7 10 3 9 1 5 6\012case uint32/n0\012tol 0\012in x uint32 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case uint32/n0-descending\012tol 0\012in x uint32 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case uint32/n1\012tol 0\012in x uint32 1 : 4294967295\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case uint32/n1-descending\012tol 0\012in x uint32 1 : 4294967295\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case uint32/n2\012tol 0\012in x uint32 2 : 4294967295 0\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case uint32/n2-descending\012tol 0\012in x uint32 2 : 4294967295 0\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case uint32/n17\012tol 0\012in x uint32 17 : 4294967295 0 94 74 6 36 57 4294967295 51 4294967295 4294967295 11 0 11 93 4294967295 76\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 1 12 4 11 13 5 8 6 3 16 14 2 0 7 9 10 15\012case uint32/n17-descending\012tol 0\012in x uint32 17 : 4294967295 0 94 74 6 36 57 4294967295 51 4294967295 4294967295 11 0 11 93 4294967295 76\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 0 7 9 10 15 2 14 16 3 6 8 5 11 13 4 1 12\012case uint32/n100\012tol 0\012in x uint32 100 : 4294967295 0 4294967295 93 38 4294967295 4294967295 72 82 4 75 46 84 75 25 86 17 4294967295 4294967295 4 81 86 88 23 4294967295 99 56 64 4294967295 33 98 4294967295 99 56 79 78 34 6 63 5 70 4294967295 3 80 55 4294967295 44 59 87 4294967295 93 91 4294967295 87 36 13 28 69 4294967295 74 4294967295 32 35 4294967295 4294967295 97 28 43 76 40 4294967295 18 76 4294967295 88 4294967295 13 24 93 28 4294967295 4 38 5 4294967295 4294967295 60 4294967295 51 43 4294967295 4294967295 4294967295 38 4294967295 17 57 0 4294967295 4294967295\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 1 97 42 9 19 81 39 83 37 55 76 16 95 71 23 77 14 56 66 79 61 29 36 62 54 4 82 93 69 67 89 46 11 88 44 26 33 96 47 86 38 27 57 40 7 59 10 13 68 72 35 34 43 20 8 12 15 21 48 53 22 74 51 3 50 78 65 30 25 32 0 2 5 6 17 18 24 28 31 41 45 49 52 58 60 63 64 70 73 75 80 84 85 87 90 91 92 94 98 99\012case uint32/n100-descending\012tol 0\012in x uint32 100 : 4294967295 0 4294967295 93 38 4294967295 4294967295 72 82 4 75 46 84 75 25 86 17 4294967295 4294967295 4 81 86 88 23 4294967295 99 56 64 4294967295 33 98 4294967295 99 56 79 78 34 6 63 5 70 4294967295 3 80 55 4294967295 44 59 87 4294967295 93 91 4294967295 87 36 13 28 69 4294967295 74 4294967295 32 35 4294967295 4294967295 97 28 43 76 40 4294967295 18 76 4294967295 88 4294967295 13 24 93 28 4294967295 4 38 5 4294967295 4294967295 60 4294967295 51 43 4294967295 4294967295 4294967295 38 4294967295 17 57 0 4294967295 4294967295\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 0 2 5 6 17 18 24 28 31 41 45 49 52 58 60 63 64 70 73 75 80 84 85 87 90 91 92 94 98 99 25 32 30 65 3 50 78 51 22 74 48 53 15 21 12 8 20 43 34 35 68 72 10 13 59 7 40 57 27 38 86 47 96 26 33 44 88 11 46 67 89 69 4 82 93 54 62 36 29 61 56 66 79 14 77 23 71 16 95 55 76 37 39 83 9 19 81 42 1 97\012case uint32/3x4x5-axis0\012tol 0\012in x uint32 3,4,5 : 4294967295 0 93 73 91 92 59 11 86 1 40 75 73 16 27 13 14 44 28 49 13 14 44 28 49 40 75 73 16 27 92 59 11 86 1 4294967295 0 93 73 91 16 94 71 2 25 84 7 54 31 65 1 41 74 71 47 99 75 35 31 56\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 1 0 1 2 2 1 2 0 1 0 2 2 1 0 1 0 1 2 0 0 2 1 2 1 1 2 0 2 2 1 0 1 0 2 0 2 0 0 2 2 0 2 0 0 0 0 1 1 0 2 1 0 2 1 2 1 2 1 1 1\012case uint32/3x4x5-axis1\012tol 0\012in x uint32 3,4,5 : 4294967295 0 93 73 91 92 59 11 86 1 40 75 73 16 27 13 14 44 28 49 13 14 44 28 49 40 75 73 16 27 92 59 11 86 1 4294967295 0 93 73 91 16 94 71 2 25 84 7 54 31 65 1 41 74 71 47 99 75 35 31 56\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 3 0 1 2 1 2 3 3 3 2 1 1 2 0 3 0 2 0 1 0 0 3 2 1 2 1 0 0 0 1 2 2 1 3 0 3 1 3 2 3 2 1 3 0 0 0 2 1 1 2 1 3 0 3 3 3 0 2 2 1\012case uint32/3x4x5-axis2\012tol 0\012in x uint32 3,4,5 : 4294967295 0 93 73 91 92 59 11 86 1 40 75 73 16 27 13 14 44 28 49 13 14 44 28 49 40 75 73 16 27 92 59 11 86 1 4294967295 0 93 73 91 16 94 71 2 25 84 7 54 31 65 1 41 74 71 47 99 75 35 31 56\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 1 3 4 2 0 4 2 1 3 0 3 4 0 2 1 0 1 3 2 4 0 1 3 2 4 3 4 0 2 1 4 2 1 3 0 1 3 4 2 0 3 0 4 2 1 1 3 2 4 0 0 1 4 3 2 3 2 4 1 0\012case uint32/3x4x5-axis-1\012tol 0\012in x uint32 3,4,5 : 4294967295 0 93 73 91 92 59 11 86 1 40 75 73 16 27 13 14 44 28 49 13 14 44 28 49 40 75 73 16 27 92 59 11 86 1 4294967295 0 93 73 91 16 94 71 2 25 84 7 54 31 65 1 41 74 71 47 99 75 35 31 56\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 1 3 4 2 0 4 2 1 3 0 3 4 0 2 1 0 1 3 2 4 0 1 3 2 4 3 4 0 2 1 4 2 1 3 0 1 3 4 2 0 3 0 4 2 1 1 3 2 4 0 0 1 4 3 2 3 2 4 1 0\012case uint32/3x4x5-axis1-descending\012tol 0\012in x uint32 3,4,5 : 4294967295 0 93 73 91 92 59 11 86 1 40 75 73 16 27 13 14 44 28 49 13 14 44 28 49 40 75 73 16 27 92 59 11 86 1 4294967295 0 93 73 91 16 94 71 2 25 84 7 54 31 65 1 41 74 71 47 99 75 35 31 56\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 0 2 0 1 0 1 1 2 0 3 2 3 3 3 2 3 0 1 2 1 3 1 3 2 3 2 2 1 3 0 1 0 0 0 1 0 3 2 1 2 3 0 2 2 1 1 3 0 1 3 0 2 1 3 2 2 1 3 0 0\012case uint64/n12\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012arg stable bool 1\012arg descending bool 0\012out int64 12 : 1 5 6 3 9 7 10 0 4 11 2 8\012case uint64/n12-descending\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012arg stable bool 1\012arg descending bool 1\012out int64 12 : 2 8 0 4 11 7 10 3 9 1 5 6\012case uint64/n0\012tol 0\012in x uint64 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case uint64/n0-descending\012tol 0\012in x uint64 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case uint64/n1\012tol 0\012in x uint64 1 : 18446744073709551615\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case uint64/n1-descending\012tol 0\012in x uint64 1 : 18446744073709551615\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case uint64/n2\012tol 0\012in x uint64 2 : 18446744073709551615 0\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case uint64/n2-descending\012tol 0\012in x uint64 2 : 18446744073709551615 0\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case uint64/n17\012tol 0\012in x uint64 17 : 18446744073709551615 0 1 25 95 28 48 2 18446744073709551615 32 71 53 18446744073709551615 18446744073709551615 24 18446744073709551615 18446744073709551615\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 1 2 7 14 3 5 9 6 11 10 4 0 8 12 13 15 16\012case uint64/n17-descending\012tol 0\012in x uint64 17 : 18446744073709551615 0 1 25 95 28 48 2 18446744073709551615 32 71 53 18446744073709551615 18446744073709551615 24 18446744073709551615 18446744073709551615\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 0 8 12 13 15 16 4 10 11 6 9 5 3 14 7 2 1\012case uint64/n100\012tol 0\012in x uint64 100 : 18446744073709551615 0 19 15 16 18446744073709551615 11 18446744073709551615 18446744073709551615 18446744073709551615 32 17 18446744073709551615 18446744073709551615 39 92 32 18446744073709551615 42 39 18446744073709551615 55 42 3 18446744073709551615 88 62 52 71 89 7 77 47 5 60 89 49 18446744073709551615 18446744073709551615 65 30 18446744073709551615 0 28 63 18446744073709551615 8 88 61 18446744073709551615 18446744073709551615 62 24 61 39 18446744073709551615 0 18446744073709551615 18446744073709551615 47 51 48 18446744073709551615 28 19 87 18446744073709551615 28 62 91 18446744073709551615 18446744073709551615 22 36 46 72 16 18446744073709551615 55 18446744073709551615 50 18446744073709551615 27 68 30 94 82 55 97 73 3 84 67 54 16 100 21 29 18446744073709551615 7\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 1 42 56 23 90 33 30 99 46 6 3 4 76 94 11 2 64 96 72 52 82 43 63 67 97 40 84 10 16 73 14 19 54 18 22 74 32 59 61 36 80 60 27 93 21 78 87 34 48 53 26 51 68 44 39 92 83 28 75 89 31 86 91 65 25 47 29 35 69 15 85 88 95 0 5 7 8 9 12 13 17 20 24 37 38 41 45 49 50 55 57 58 62 66 70 71 77 79 81 98\012case uint64/n100-descending\012tol 0\012in x uint64 100 : 18446744073709551615 0 19 15 16 18446744073709551615 11 18446744073709551615 18446744073709551615 18446744073709551615 32 17 18446744073709551615 18446744073709551615 39 92 32 18446744073709551615 42 39 18446744073709551615 55 42 3 18446744073709551615 88 62 52 71 89 7 77 47 5 60 89 49 18446744073709551615 18446744073709551615 65 30 18446744073709551615 0 28 63 18446744073709551615 8 88 61 18446744073709551615 18446744073709551615 62 24 61 39 18446744073709551615 0 18446744073709551615 18446744073709551615 47 51 48 18446744073709551615 28 19 87 18446744073709551615 28 62 91 18446744073709551615 18446744073709551615 22 36 46 72 16 18446744073709551615 55 18446744073709551615 50 18446744073709551615 27 68 30 94 82 55 97 73 3 84 67 54 16 100 21 29 18446744073709551615 7\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 0 5 7 8 9 12 13 17 20 24 37 38 41 45 49 50 55 57 58 62 66 70 71 77 79 81 98 95 88 85 15 69 29 35 25 47 65 91 86 31 89 75 28 83 92 39 44 26 51 68 48 53 34 21 78 87 93 27 60 80 36 61 32 59 74 18 22 14 19 54 73 10 16 40 84 97 43 63 67 82 52 72 96 2 64 11 4 76 94 3 6 46 30 99 33 23 90 1 42 56\012case uint64/3x4x5-axis0\012tol 0\012in x uint64 3,4,5 : 18446744073709551615 0 11 86 70 27 84 14 91 50 8 66 6 12 52 34 61 24 47 41 34 61 24 47 41 8 66 6 12 52 27 84 14 91 50 18446744073709551615 0 11 86 70 66 82 87 52 53 97 5 86 18 67 26 90 47 43 72 23 100 75 82 65\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 1 0 0 1 1 1 2 1 1 0 0 0 0 0 1 2 1 1 0 0 2 1 1 2 2 0 1 0 2 1 2 1 1 2 0 0 0 0 2 2 0 2 2 0 0 2 0 2 0 2 1 2 2 1 2 1 2 2 1 1\012case uint64/3x4x5-axis1\012tol 0\012in x uint64 3,4,5 : 18446744073709551615 0 11 86 70 27 84 14 91 50 8 66 6 12 52 34 61 24 47 41 34 61 24 47 41 8 66 6 12 52 27 84 14 91 50 18446744073709551615 0 11 86 70 66 82 87 52 53 97 5 86 18 67 26 90 47 43 72 23 100 75 82 65\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 2 0 2 2 3 1 3 0 3 1 3 2 1 0 2 0 1 3 1 0 1 3 1 1 0 2 0 3 0 2 0 1 2 3 1 3 2 0 2 3 3 1 2 1 0 2 0 3 2 3 0 2 1 0 1 1 3 0 3 2\012case uint64/3x4x5-axis2\012tol 0\012in x uint64 3,4,5 : 18446744073709551615 0 11 86 70 27 84 14 91 50 8 66 6 12 52 34 61 24 47 41 34 61 24 47 41 8 66 6 12 52 27 84 14 91 50 18446744073709551615 0 11 86 70 66 82 87 52 53 97 5 86 18 67 26 90 47 43 72 23 100 75 82 65\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 1 2 4 3 0 2 0 4 1 3 2 0 3 4 1 2 0 4 3 1 2 0 4 3 1 2 0 3 4 1 2 0 4 1 3 1 2 4 3 0 3 4 0 1 2 1 3 4 2 0 0 3 2 4 1 0 4 2 3 1\012case uint64/3x4x5-axis-1\012tol 0\012in x uint64 3,4,5 : 18446744073709551615 0 11 86 70 27 84 14 91 50 8 66 6 12 52 34 61 24 47 41 34 61 24 47 41 8 66 6 12 52 27 84 14 91 50 18446744073709551615 0 11 86 70 66 82 87 52 53 97 5 86 18 67 26 90 47 43 72 23 100 75 82 65\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 1 2 4 3 0 2 0 4 1 3 2 0 3 4 1 2 0 4 3 1 2 0 4 3 1 2 0 3 4 1 2 0 4 1 3 1 2 4 3 0 3 4 0 1 2 1 3 4 2 0 0 3 2 4 1 0 4 2 3 1\012case uint64/3x4x5-axis1-descending\012tol 0\012in x uint64 3,4,5 : 18446744073709551615 0 11 86 70 27 84 14 91 50 8 66 6 12 52 34 61 24 47 41 34 61 24 47 41 8 66 6 12 52 27 84 14 91 50 18446744073709551615 0 11 86 70 66 82 87 52 53 97 5 86 18 67 26 90 47 43 72 23 100 75 82 65\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 0 1 3 1 0 3 2 1 0 2 1 3 0 3 1 2 0 2 2 3 3 2 0 2 3 0 1 2 3 1 2 0 3 0 2 1 3 1 1 0 1 3 0 3 2 0 2 1 0 1 2 0 3 2 3 3 1 2 1 0\012case float32/n14\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012arg stable bool 1\012arg descending bool 0\012out int64 14 : 7 4 12 1 2 8 9 11 0 6 13 5 3 10\012case float32/n14-descending\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012arg stable bool 1\012arg descending bool 1\012out int64 14 : 5 13 0 6 11 1 2 8 9 4 12 7 3 10\012case float32/n0\012tol 0\012in x float32 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case float32/n0-descending\012tol 0\012in x float32 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case float32/n1\012tol 0\012in x float32 1 : 3cbb37b7\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case float32/n1-descending\012tol 0\012in x float32 1 : 3cbb37b7\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case float32/n2\012tol 0\012in x float32 2 : 3fcc68c1 3f9868b9\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 1 0\012case float32/n2-descending\012tol 0\012in x float32 2 : 3fcc68c1 3f9868b9\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 0 1\012case float32/n17\012tol 0\012in x float32 17 : 80000000 80000000 3fd1c929 3ea37065 bf9e8cc0 bfc4b4c3 00000000 bfe7e6b8 bde30bf5 3ea37065 be261554 bff7d35f 3f467907 80000000 00000000 bf33e3d6 3f1792de\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 11 7 5 4 15 10 8 0 1 6 13 14 3 9 16 12 2\012case float32/n17-descending\012tol 0\012in x float32 17 : 80000000 80000000 3fd1c929 3ea37065 bf9e8cc0 bfc4b4c3 00000000 bfe7e6b8 bde30bf5 3ea37065 be261554 bff7d35f 3f467907 80000000 00000000 bf33e3d6 3f1792de\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 2 12 16 3 9 0 1 6 13 14 8 10 15 4 5 7 11\012case float32/n100\012tol 0\012in x float32 100 : be8738aa 3f4b26c5 3faa3d92 be8738aa bff3c2e6 be8738aa 3e3e4805 bf7e3245 bf55900a be8738aa be8738aa be8738aa 3f540c40 be8738aa 3f8970bf 3f8e6368 00000000 3fdb9a49 be8738aa be8738aa 80000000 bf5666af be8738aa be8738aa be8738aa 3fd1d599 be964fd7 be8738aa bfff5888 be8738aa bf455ce2 3ed9ba8c 3f045437 be8738aa be8738aa bf83eadb be75c2fe beacd054 bf8e2e2d be8738aa bee651ed beb2ca0e 3f6b2c1f be8738aa 3ec37227 3f8f37b7 3fd13306 be8738aa be8738aa bf0afdc4 bfc5887b 3fd2f33c be8738aa 3f75c22d bfff961f bff40f9e bfe559d9 3e2dbafb 3f92154c 3eb7deec 80000000 be8738aa bef50585 3e9f0bb1 80000000 bf9e05dd bfdd6978 3f09f0dd 3f62b276 bda2a87d bf2b0cae 3fc66ef6 be8738aa be8738aa bf25166d bf83ed00 be8f5fae bfec4631 3f611a2c bfae3898 be8738aa bf551b8b bfa44168 3fd24a75 be8738aa bfaf1e0a 3ffc05a6 be8738aa 3f435fa7 3e89ce33 bf643184 bf60f983 be8738aa be8738aa 3ebfade5 bfd4909f 00000000 bff72887 bf3cad56 bfeca229\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 54 28 97 55 4 99 77 56 66 95 50 85 79 82 65 38 75 35 7 90 91 21 8 81 30 98 70 74 49 62 40 41 37 26 76 0 3 5 9 10 11 13 18 19 22 23 24 27 29 33 34 39 43 47 48 52 61 72 73 80 84 87 92 93 36 69 16 20 60 64 96 57 6 89 63 59 94 44 31 32 67 88 1 12 78 68 42 53 14 15 45 58 2 71 46 25 83 51 17 86\012case float32/n100-descending\012tol 0\012in x float32 100 : be8738aa 3f4b26c5 3faa3d92 be8738aa bff3c2e6 be8738aa 3e3e4805 bf7e3245 bf55900a be8738aa be8738aa be8738aa 3f540c40 be8738aa 3f8970bf 3f8e6368 00000000 3fdb9a49 be8738aa be8738aa 80000000 bf5666af be8738aa be8738aa be8738aa 3fd1d599 be964fd7 be8738aa bfff5888 be8738aa bf455ce2 3ed9ba8c 3f045437 be8738aa be8738aa bf83eadb be75c2fe beacd054 bf8e2e2d be8738aa bee651ed beb2ca0e 3f6b2c1f be8738aa 3ec37227 3f8f37b7 3fd13306 be8738aa be8738aa bf0afdc4 bfc5887b 3fd2f33c be8738aa 3f75c22d bfff961f bff40f9e bfe559d9 3e2dbafb 3f92154c 3eb7deec 80000000 be8738aa bef50585 3e9f0bb1 80000000 bf9e05dd bfdd6978 3f09f0dd 3f62b276 bda2a87d bf2b0cae 3fc66ef6 be8738aa be8738aa bf25166d bf83ed00 be8f5fae bfec4631 3f611a2c bfae3898 be8738aa bf551b8b bfa44168 3fd24a75 be8738aa bfaf1e0a 3ffc05a6 be8738aa 3f435fa7 3e89ce33 bf643184 bf60f983 be8738aa be8738aa 3ebfade5 bfd4909f 00000000 bff72887 bf3cad56 bfeca229\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 86 17 51 83 25 46 71 2 58 45 15 14 53 42 68 78 12 1 88 67 32 31 44 94 59 63 89 6 57 16 20 60 64 96 69 36 0 3 5 9 10 11 13 18 19 22 23 24 27 29 33 34 39 43 47 48 52 61 72 73 80 84 87 92 93 76 26 37 41 40 62 49 74 70 98 30 81 8 21 91 90 7 35 75 38 65 82 79 85 50 95 66 56 77 99 4 55 97 28 54\012case float32/3x4x5-axis0\012tol 0\012in x float32 3,4,5 : 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 3fcf510c bf8d06d3 3f95121b bf2a2255 bf7fc327 be77dc2c 3f5e4bec 3fe9f6c7 bec84864 3f886cf9 bfef4710 3ff34720 3f0c1f31 3ed5071c bdab64df bf379e1a bf1dbd71 be4df935 bfab1569 bf784451\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 1 1 0 0 2 0 0 1 2 1 2 1 0 1 0 2 0 1 1 2 0 2 2 1 0 2 2 0 0 2 1 0 2 0 2 0 2 2 2 1 2 0 1 2 1 1 1 2 1 0 0 2 1 2 1 1 1 0 0 0\012case float32/3x4x5-axis1\012tol 0\012in x float32 3,4,5 : 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 3fcf510c bf8d06d3 3f95121b bf2a2255 bf7fc327 be77dc2c 3f5e4bec 3fe9f6c7 bec84864 3f886cf9 bfef4710 3ff34720 3f0c1f31 3ed5071c bdab64df bf379e1a bf1dbd71 be4df935 bfab1569 bf784451\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 1 3 0 0 2 3 1 2 3 0 0 0 1 1 3 2 2 3 2 1 2 0 3 3 1 0 2 1 0 3 3 3 2 2 0 1 1 0 1 2 2 0 3 3 0 3 3 2 0 3 1 1 0 1 2 0 2 1 2 1\012case float32/3x4x5-axis2\012tol 0\012in x float32 3,4,5 : 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 3fcf510c bf8d06d3 3f95121b bf2a2255 bf7fc327 be77dc2c 3f5e4bec 3fe9f6c7 bec84864 3f886cf9 bfef4710 3ff34720 3f0c1f31 3ed5071c bdab64df bf379e1a bf1dbd71 be4df935 bfab1569 bf784451\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 2 3 4 0 1 0 1 3 2 4 2 4 3 0 1 1 3 0 4 2 1 3 0 4 2 2 4 3 0 1 0 1 3 2 4 2 3 4 0 1 1 4 3 2 0 3 0 1 4 2 0 4 3 2 1 3 4 0 1 2\012case float32/3x4x5-axis-1\012tol 0\012in x float32 3,4,5 : 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 3fcf510c bf8d06d3 3f95121b bf2a2255 bf7fc327 be77dc2c 3f5e4bec 3fe9f6c7 bec84864 3f886cf9 bfef4710 3ff34720 3f0c1f31 3ed5071c bdab64df bf379e1a bf1dbd71 be4df935 bfab1569 bf784451\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 2 3 4 0 1 0 1 3 2 4 2 4 3 0 1 1 3 0 4 2 1 3 0 4 2 2 4 3 0 1 0 1 3 2 4 2 3 4 0 1 1 4 3 2 0 3 0 1 4 2 0 4 3 2 1 3 4 0 1 2\012case float32/3x4x5-axis1-descending\012tol 0\012in x float32 3,4,5 : 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 bef1c1b0 bfc1bbf6 3fff4617 bf8f1970 3f2b4811 3fd30b9e 3fef89bd bea33265 3e6cebbd bdd2f037 bf67b839 bf5f56f2 3fa58639 3e1b8031 3fb9bb20 3f0cb970 3f6e0cf7 bfde4fd0 bfc9446d 3d8dfdf2 3fcf510c bf8d06d3 3f95121b bf2a2255 bf7fc327 be77dc2c 3f5e4bec 3fe9f6c7 bec84864 3f886cf9 bfef4710 3ff34720 3f0c1f31 3ed5071c bdab64df bf379e1a bf1dbd71 be4df935 bfab1569 bf784451\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 2 2 3 2 1 0 0 1 1 3 3 1 2 3 0 1 3 0 0 2 1 1 0 1 2 3 3 2 2 0 0 2 1 0 3 2 0 3 3 1 0 2 1 2 1 1 1 0 1 2 3 3 2 0 3 2 0 3 3 0\012case float64/n14\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012arg stable bool 1\012arg descending bool 0\012out int64 14 : 7 4 12 1 2 8 9 11 0 6 13 5 3 10\012case float64/n14-descending\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012arg stable bool 1\012arg descending bool 1\012out int64 14 : 5 13 0 6 11 1 2 8 9 4 12 7 3 10\012case float64/n0\012tol 0\012in x float64 0 :\012arg stable bool 1\012arg descending bool 0\012out int64 0 :\012case float64/n0-descending\012tol 0\012in x float64 0 :\012arg stable bool 1\012arg descending bool 1\012out int64 0 :\012case float64/n1\012tol 0\012in x float64 1 : bfe6f431f6f22e40\012arg stable bool 1\012arg descending bool 0\012out int64 1 : 0\012case float64/n1-descending\012tol 0\012in x float64 1 : bfe6f431f6f22e40\012arg stable bool 1\012arg descending bool 1\012out int64 1 : 0\012case float64/n2\012tol 0\012in x float64 2 : bfdc2cc4d2177fe0 3ff751769d37f81a\012arg stable bool 1\012arg descending bool 0\012out int64 2 : 0 1\012case float64/n2-descending\012tol 0\012in x float64 2 : bfdc2cc4d2177fe0 3ff751769d37f81a\012arg stable bool 1\012arg descending bool 1\012out int64 2 : 1 0\012case float64/n17\012tol 0\012in x float64 17 : 3ff6e3cb520f1130 3fee829821b08000 8000000000000000 0000000000000000 3ff6e3cb520f1130 8000000000000000 3fd2aafaf60db840 3fff449ab62d854a 3fe66f53ae527274 0000000000000000 bfdaad906f0f5dd8 3ff6e3cb520f1130 0000000000000000 3fee3146b6345b1c 3ff6e3cb520f1130 bff0e06a7e9c529a 8000000000000000\012arg stable bool 1\012arg descending bool 0\012out int64 17 : 15 10 2 3 5 9 12 16 6 8 13 1 0 4 11 14 7\012case float64/n17-descending\012tol 0\012in x float64 17 : 3ff6e3cb520f1130 3fee829821b08000 8000000000000000 0000000000000000 3ff6e3cb520f1130 8000000000000000 3fd2aafaf60db840 3fff449ab62d854a 3fe66f53ae527274 0000000000000000 bfdaad906f0f5dd8 3ff6e3cb520f1130 0000000000000000 3fee3146b6345b1c 3ff6e3cb520f1130 bff0e06a7e9c529a 8000000000000000\012arg stable bool 1\012arg descending bool 1\012out int64 17 : 7 0 4 11 14 1 13 8 6 2 3 5 9 12 16 10 15\012case float64/n100\012tol 0\012in x float64 100 : 3fdb4edf629e2c48 3fdb4edf629e2c48 3fe78ab6b395fc74 bffbbafb939584d0 3fdb4edf629e2c48 3fd87bd522585b68 3fdb4edf629e2c48 3fd887e0670fd2d0 3fe97bc3f44b18c4 3fdb4edf629e2c48 3fd3a1a2d53dfd40 3fdb4edf629e2c48 3fdb4edf629e2c48 3ff05e9a62dc50de 8000000000000000 bff67457dab1bcda 3ff87f65b90621b0 3fdb4edf629e2c48 bfffb9de34cccd94 bfd4bdadbfa70bb0 3fdb4edf629e2c48 3fdb4edf629e2c48 bfed9e8a17cad520 3fdb4edf629e2c48 8000000000000000 3ff0638a246715da 3fdb4edf629e2c48 bfc521e6bf062870 bf8aa4ba66d5d100 3fb0fd4ef644d380 3fdb4edf629e2c48 3fcff3dd56393f50 3ffe6a6c072e0350 3ffdf2ba6b21a65a bff7e26699302896 3fbfd61eea7adf00 3ffde2500eb17dfa bff98e47f59ddfca 0000000000000000 bfe237178ed4cd6c 3ff914db0f2727c0 3fdb4edf629e2c48 3fdb4edf629e2c48 bfd497b3eb879218 bf9189bc0ffb8480 3fccd98067c64f70 3f8b81f7c591a400 0000000000000000 3ff475576ff2eec0 3fdb4edf629e2c48 bfe2cf25b938661c 3fea540c9e92fa0c 3ff76171167fdcba 3fdb4edf629e2c48 3ff34c88990f729a bfc0a040d981d0e0 bff7dbb5e9dacac4 bfd073914036a440 3fdb4edf629e2c48 3fdb4edf629e2c48 bffa21ced27bdcd8 3fdb4edf629e2c48 3fdb4edf629e2c48 3ff38d4a182ab662 bffc18df7be777b0 3fdb4edf629e2c48 3ff5a3e1305d0f6e bfc7747684162940 3fdb4edf629e2c48 3fe100698d238d94 bff45dea39185e92 3fdfbc7a65ca7b20 3fea428ccb2330d0 3fde8821e6536f20 3fdb4edf629e2c48 bfe307f13672add4 3fdb4edf629e2c48 bfb7b65724be4a00 0000000000000000 bff2568384e90008 3fdb4edf629e2c48 3ffa84d11c2a8d9c 3ff1155a3d216212 bfc6c6f08aef6b10 8000000000000000 bfda4c8921d1aba8 bfcf14f126328c70 3fe1cde2f975d204 3ff86e9c1ebbec66 bfc1bff87010f870 3fed0702c53b06ac bfeb3a2e2429d3ac 3ffe9e6cadcb78e2 3fd327d15bdb58d8 3fdb4edf629e2c48 bfcd7d7e5e5b7380 bff62c2e85e09e32 3ff20c5fb9630efc 3fee6e3cbb0cfcd0 3fdb4edf629e2c48\012arg stable bool 1\012arg descending bool 0\012out int64 100 : 18 64 3 60 37 34 56 15 96 70 79 22 91 75 50 39 85 19 43 57 86 95 67 83 27 89 55 77 44 28 14 24 38 47 78 84 46 29 35 45 31 93 10 5 7 0 1 4 6 9 11 12 17 20 21 23 26 30 41 42 49 53 58 59 61 62 65 68 74 76 80 94 99 73 71 69 87 2 8 72 51 90 98 13 25 82 97 54 63 48 66 52 88 16 40 81 36 33 32 92\012case float64/n100-descending\012tol 0\012in x float64 100 : 3fdb4edf629e2c48 3fdb4edf629e2c48 3fe78ab6b395fc74 bffbbafb939584d0 3fdb4edf629e2c48 3fd87bd522585b68 3fdb4edf629e2c48 3fd887e0670fd2d0 3fe97bc3f44b18c4 3fdb4edf629e2c48 3fd3a1a2d53dfd40 3fdb4edf629e2c48 3fdb4edf629e2c48 3ff05e9a62dc50de 8000000000000000 bff67457dab1bcda 3ff87f65b90621b0 3fdb4edf629e2c48 bfffb9de34cccd94 bfd4bdadbfa70bb0 3fdb4edf629e2c48 3fdb4edf629e2c48 bfed9e8a17cad520 3fdb4edf629e2c48 8000000000000000 3ff0638a246715da 3fdb4edf629e2c48 bfc521e6bf062870 bf8aa4ba66d5d100 3fb0fd4ef644d380 3fdb4edf629e2c48 3fcff3dd56393f50 3ffe6a6c072e0350 3ffdf2ba6b21a65a bff7e26699302896 3fbfd61eea7adf00 3ffde2500eb17dfa bff98e47f59ddfca 0000000000000000 bfe237178ed4cd6c 3ff914db0f2727c0 3fdb4edf629e2c48 3fdb4edf629e2c48 bfd497b3eb879218 bf9189bc0ffb8480 3fccd98067c64f70 3f8b81f7c591a400 0000000000000000 3ff475576ff2eec0 3fdb4edf629e2c48 bfe2cf25b938661c 3fea540c9e92fa0c 3ff76171167fdcba 3fdb4edf629e2c48 3ff34c88990f729a bfc0a040d981d0e0 bff7dbb5e9dacac4 bfd073914036a440 3fdb4edf629e2c48 3fdb4edf629e2c48 bffa21ced27bdcd8 3fdb4edf629e2c48 3fdb4edf629e2c48 3ff38d4a182ab662 bffc18df7be777b0 3fdb4edf629e2c48 3ff5a3e1305d0f6e bfc7747684162940 3fdb4edf629e2c48 3fe100698d238d94 bff45dea39185e92 3fdfbc7a65ca7b20 3fea428ccb2330d0 3fde8821e6536f20 3fdb4edf629e2c48 bfe307f13672add4 3fdb4edf629e2c48 bfb7b65724be4a00 0000000000000000 bff2568384e90008 3fdb4edf629e2c48 3ffa84d11c2a8d9c 3ff1155a3d216212 bfc6c6f08aef6b10 8000000000000000 bfda4c8921d1aba8 bfcf14f126328c70 3fe1cde2f975d204 3ff86e9c1ebbec66 bfc1bff87010f870 3fed0702c53b06ac bfeb3a2e2429d3ac 3ffe9e6cadcb78e2 3fd327d15bdb58d8 3fdb4edf629e2c48 bfcd7d7e5e5b7380 bff62c2e85e09e32 3ff20c5fb9630efc 3fee6e3cbb0cfcd0 3fdb4edf629e2c48\012arg stable bool 1\012arg descending bool 1\012out int64 100 : 92 32 33 36 81 40 16 88 52 66 48 63 54 97 82 25 13 98 90 51 72 8 2 87 69 71 73 0 1 4 6 9 11 12 17 20 21 23 26 30 41 42 49 53 58 59 61 62 65 68 74 76 80 94 99 7 5 10 93 31 45 35 29 46 14 24 38 47 78 84 28 44 77 55 89 27 83 67 95 86 57 43 19 85 39 50 75 91 22 79 70 96 15 56 34 37 60 3 64 18\012case float64/3x4x5-axis0\012tol 0\012in x float64 3,4,5 : 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3feb014efeaf3518 bfa25663b9eb0a00 bff06fc0de007f90 3ffb25b31e660cf2 bffe9b2e2f3ffb44 3fdc4015ef4e2830 3fa67c599e256980 bfd7e0c4bba72b40 3fcb3561e9c2ad10 bfe4618133b64e44 bff9e79f48a44ad6 3fd57a2a15f92090 bff96da2b2d58904 bfe7937f379096a8 3fe59c73fd7ecf00 bffcf281977cc35e bfedfb1fd2c3f170 bfde2ffe60b98e88 3fe19e80da3c2d2c 3feb8b18055021fc\012arg axis int 0\012arg stable bool 1\012out int64 3,4,5 : 1 0 0 0 2 1 1 2 0 2 0 0 2 1 0 2 1 1 1 2 0 1 2 1 1 2 2 0 1 1 2 1 1 0 2 0 0 2 0 0 2 2 1 2 0 0 0 1 2 0 1 2 0 2 1 1 2 0 2 1\012case float64/3x4x5-axis1\012tol 0\012in x float64 3,4,5 : 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3feb014efeaf3518 bfa25663b9eb0a00 bff06fc0de007f90 3ffb25b31e660cf2 bffe9b2e2f3ffb44 3fdc4015ef4e2830 3fa67c599e256980 bfd7e0c4bba72b40 3fcb3561e9c2ad10 bfe4618133b64e44 bff9e79f48a44ad6 3fd57a2a15f92090 bff96da2b2d58904 bfe7937f379096a8 3fe59c73fd7ecf00 bffcf281977cc35e bfedfb1fd2c3f170 bfde2ffe60b98e88 3fe19e80da3c2d2c 3feb8b18055021fc\012arg axis int 1\012arg stable bool 1\012out int64 3,4,5 : 2 0 0 1 2 3 3 1 2 1 0 2 3 0 3 1 1 2 3 0 1 3 3 2 1 0 0 2 1 2 3 1 0 3 0 2 2 1 0 3 3 3 2 2 0 2 0 0 1 1 1 1 3 3 2 0 2 1 0 3\012case float64/3x4x5-axis2\012tol 0\012in x float64 3,4,5 : 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3feb014efeaf3518 bfa25663b9eb0a00 bff06fc0de007f90 3ffb25b31e660cf2 bffe9b2e2f3ffb44 3fdc4015ef4e2830 3fa67c599e256980 bfd7e0c4bba72b40 3fcb3561e9c2ad10 bfe4618133b64e44 bff9e79f48a44ad6 3fd57a2a15f92090 bff96da2b2d58904 bfe7937f379096a8 3fe59c73fd7ecf00 bffcf281977cc35e bfedfb1fd2c3f170 bfde2ffe60b98e88 3fe19e80da3c2d2c 3feb8b18055021fc\012arg axis int 2\012arg stable bool 1\012out int64 3,4,5 : 1 2 0 3 4 3 2 1 0 4 0 3 1 4 2 1 0 2 3 4 1 0 2 3 4 0 3 1 4 2 3 2 1 0 4 1 2 0 3 4 4 2 1 0 3 4 2 1 3 0 0 2 3 1 4 0 1 2 3 4\012case float64/3x4x5-axis-1\012tol 0\012in x float64 3,4,5 : 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3feb014efeaf3518 bfa25663b9eb0a00 bff06fc0de007f90 3ffb25b31e660cf2 bffe9b2e2f3ffb44 3fdc4015ef4e2830 3fa67c599e256980 bfd7e0c4bba72b40 3fcb3561e9c2ad10 bfe4618133b64e44 bff9e79f48a44ad6 3fd57a2a15f92090 bff96da2b2d58904 bfe7937f379096a8 3fe59c73fd7ecf00 bffcf281977cc35e bfedfb1fd2c3f170 bfde2ffe60b98e88 3fe19e80da3c2d2c 3feb8b18055021fc\012arg axis int -1\012arg stable bool 1\012out int64 3,4,5 : 1 2 0 3 4 3 2 1 0 4 0 3 1 4 2 1 0 2 3 4 1 0 2 3 4 0 3 1 4 2 3 2 1 0 4 1 2 0 3 4 4 2 1 0 3 4 2 1 3 0 0 2 3 1 4 0 1 2 3 4\012case float64/3x4x5-axis1-descending\012tol 0\012in x float64 3,4,5 : 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bfe467ed588560b8 bffc2da840969160 bf8bf47f22bce200 3fd4e5e4e7df37a0 3ff123c6d8d72c84 bffad2b9364e2014 bfe035085e516e74 3fe87872a8d74680 bfeb838c370cc878 bfa1ae22199a8d80 3fe87fab335f1478 3fcf1ec763e44ec0 bfd4a3cf3e1bc8f0 bfff54719b00b844 3fe967f5f2e1508c 3fc533d5fd6d86f0 bffe9b9736a962b0 bff5d302e59dc5a6 3fc5a61acb96fd60 3ff2d73d06c8ece2 3feb014efeaf3518 bfa25663b9eb0a00 bff06fc0de007f90 3ffb25b31e660cf2 bffe9b2e2f3ffb44 3fdc4015ef4e2830 3fa67c599e256980 bfd7e0c4bba72b40 3fcb3561e9c2ad10 bfe4618133b64e44 bff9e79f48a44ad6 3fd57a2a15f92090 bff96da2b2d58904 bfe7937f379096a8 3fe59c73fd7ecf00 bffcf281977cc35e bfedfb1fd2c3f170 bfde2ffe60b98e88 3fe19e80da3c2d2c 3feb8b18055021fc\012arg axis int 1\012arg stable bool 1\012arg descending bool 1\012out int64 3,4,5 : 1 1 2 3 0 0 2 3 0 3 3 3 1 2 1 2 0 0 1 2 2 2 1 0 3 3 1 0 3 0 0 0 2 1 2 1 3 3 2 1 0 2 1 0 3 1 1 3 3 2 2 0 0 1 1 3 3 2 2 0\012"}
;
string_0_sysvq0asl const argsortCases_0_argtq1yla1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I974255416952688781_argtq1yla1)}
;
