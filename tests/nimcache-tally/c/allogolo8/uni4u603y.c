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
LongString_0_sysvq0asl const strlit_0_I14000028624185029207_uni4u603y = {
  .fullLen_0 = IL64(11250), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function unique_values\012case bool/special\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012out bool 2 : 0 1\012case bool/3x4\012tol 0\012in x bool 3,4 : 1 0 0 0 0 0 0 1 0 0 0 1\012out bool 2 : 0 1\012case bool/empty\012tol 0\012in x bool 0 :\012out bool 0 :\012case bool/one\012tol 0\012in x bool 1 : 1\012out bool 1 : 1\012case bool/many\012tol 0\012in x bool 60 : 1 1 1 0 1 0 1 1 1 1 1 0 1 0 1 1 1 0 0 1 1 0 0 0 0 1 0 1 0 0 0 1 1 1 0 1 0 0 1 1 0 0 0 0 0 1 0 0 0 0 1 0 0 1 0 1 1 1 0 1\012out bool 2 : 0 1\012case bool/many-of-few\012tol 0\012in x bool 40 : 0 1 1 0 1 1 0 1 1 1 1 1 1 1 1 1 1 1 1 0 1 1 1 1 0 1 1 1 1 1 1 1 1 0 1 1 1 1 1 0\012out bool 2 : 0 1\012case int8/special\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012out int8 6 : -128 0 1 2 3 127\012case int8/3x4\012tol 0\012in x int8 3,4 : 127 -128 62 27 49 0 -82 0 -7 50 0 78\012out int8 10 : -128 -82 -7 0 27 49 50 62 78 127\012case int8/empty\012tol 0\012in x int8 0 :\012out int8 0 :\012case int8/one\012tol 0\012in x int8 1 : 3\012out int8 1 : 3\012case int8/many\012tol 0\012in x int8 60 : 127 -128 -99 -31 67 2 16 74 -68 12 -52 15 -37 88 71 79 71 -98 -100 -81 -31 -99 84 -26 81 -62 -97 35 -50 -85 83 -25 5 33 -20 -50 78 54 65 39 45 -85 50 -95 -2 -63 -84 -43 6 39 -97 -32 -22 63 -99 -100 34 -31 -5 -2\012out int8 49 : -128 -100 -99 -98 -97 -95 -85 -84 -81 -68 -63 -62 -52 -50 -43 -37 -32 -31 -26 -25 -22 -20 -5 -2 2 5 6 12 15 16 33 34 35 39 45 50 54 63 65 67 71 74 78 79 81 83 84 88 127\012case int8/many-of-few\012tol 0\012in x int8 40 : -31 67 67 127 -31 -99 67 127 -128 -99 -31 -31 -31 -31 -128 67 -99 67 -31 127 -128 67 -99 127 67 -128 127 -31 67 67 -99 -31 -99 67 -99 -99 -31 -128 67 127\012out int8 5 : -128 -99 -31 67 127\012case int64/special\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012out int64 6 : -9223372036854775808 0 1 2 3 9223372036854775807\012case int64/3x4\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 0 -23 0 -92 -7 -57 0 64 0 0\012out int64 8 : -9223372036854775808 -92 -57 -23 -7 0 64 9223372036854775807\012case int64/empty\012tol 0\012in x int64 0 :\012out int64 0 :\012case int64/one\012tol 0\012in x int64 1 : 3\012out int64 1 : 3\012case int64/many\012tol 0\012in x int64 60 : 9223372036854775807 -9223372036854775808 -74 -47 12 4 -87 -36 -10 -93 -21 -89 72 90 20 -43 -59 -71 -85 -90 -90 -17 -7 -95 -68 -36 28 96 90 -97 4 35 4 -83 31 30 9 -56 66 -95 -52 -88 -33 -62 -74 4 -42 -64 -86 42 -8 10 -56 61 -76 -37 -12 -94 6 4\012out int64 50 : -9223372036854775808 -97 -95 -94 -93 -90 -89 -88 -87 -86 -85 -83 -76 -74 -71 -68 -64 -62 -59 -56 -52 -47 -43 -42 -37 -36 -33 -21 -17 -12 -10 -8 -7 4 6 9 10 12 20 28 30 31 35 42 61 66 72 90 96 9223372036854775807\012case int64/many-of-few\012tol 0\012in x int64 40 : -74 -74 -74 -47 12 -9223372036854775808 -9223372036854775808 -47 -74 9223372036854775807 12 12 -47 -47 -9223372036854775808 9223372036854775807 -9223372036854775808 9223372036854775807 -74 -47 -74 9223372036854775807 12 9223372036854775807 9223372036854775807 -47 9223372036854775807 -9223372036854775808 -74 -74 -47 -9223372036854775808 9223372036854775807 -9223372036854775808 9223372036854775807 9223372036854775807 12 -9223372036854775808 12 -9223372036854775808\012out int64 5 : -9223372036854775808 -74 -47 12 9223372036854775807\012case uint8/special\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012out uint8 5 : 0 1 2 3 255\012case uint8/3x4\012tol 0\012in x uint8 3,4 : 0 0 0 11 0 91 0 98 0 61 0 47\012out uint8 6 : 0 11 47 61 91 98\012case uint8/empty\012tol 0\012in x uint8 0 :\012out uint8 0 :\012case uint8/one\012tol 0\012in x uint8 1 : 3\012out uint8 1 : 3\012case uint8/many\012tol 0\012in x uint8 60 : 255 0 55 79 20 68 67 52 84 63 94 67 88 31 98 70 3 88 79 72 46 12 44 39 37 56 89 91 44 56 53 59 28 25 37 17 66 59 0 69 38 17 93 44 33 80 96 48 69 0 14 56 35 59 99 99 100 42 74 1\012out uint8 45 : 0 1 3 12 14 17 20 25 28 31 33 35 37 38 39 42 44 46 48 52 53 55 56 59 63 66 67 68 69 70 72 74 79 80 84 88 89 91 93 94 96 98 99 100 255\012case uint8/many-of-few\012tol 0\012in x uint8 40 : 55 55 55 55 20 20 20 0 79 55 55 79 20 79 79 0 255 55 255 0 255 55 0 79 55 0 255 20 55 255 20 20 79 0 20 79 55 79 255 79\012out uint8 5 : 0 20 55 79 255\012case uint64/special\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012out uint64 5 : 0 1 2 3 18446744073709551615\012case uint64/3x4\012tol 0\012in x uint64 3,4 : 0 0 54 72 4 0 0 74 0 26 0 51\012out uint64 7 : 0 4 26 51 54 72 74\012case uint64/empty\012tol 0\012in x uint64 0 :\012out uint64 0 :\012case uint64/one\012tol 0\012in x uint64 1 : 3\012out uint64 1 : 3\012case uint64/many\012tol 0\012in x uint64 60 : 18446744073709551615 0 41 72 90 95 4 97 63 14 28 46 96 69 16 73 21 99 90 86 36 83 19 27 99 94 99 53 13 54 49 91 1 3 84 76 48 7 67 22 89 85 32 20 84 60 62 64 89 94 86 5 1 48 72 70 73 92 95 85\012out uint64 47 : 0 1 3 4 5 7 13 14 16 19 20 21 22 27 28 32 36 41 46 48 49 53 54 60 62 63 64 67 69 70 72 73 76 83 84 85 86 89 90 91 92 94 95 96 97 99 18446744073709551615\012case uint64/many-of-few\012tol 0\012in x uint64 40 : 0 0 90 72 0 72 72 90 0 72 0 18446744073709551615 18446744073709551615 90 18446744073709551615 90 18446744073709551615 90 90 90 90 72 41 41 0 72 90 18446744073709551615 72 72 0 90 90 41 0 90 90 18446744073709551615 18446744073709551615 0\012out uint64 5 : 0 41 72 90 18446744073709551615\012case float32/special\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012out float32 9 : ff800000 bfc00000 80000000 3a83126f 40200000 40e00000 7f800000 7fc00000 7fc00000\012case float32/3x4\012tol 0\012in x float32 3,4 : 3f822139 bf112c26 00000000 bfdf7b69 3fc10b9f bfd45f55 bf23ed60 bffc946e 3ea4eac4 00000000 3d86262a 3f55337c\012out float32 11 : bffc946e bfdf7b69 bfd45f55 bf23ed60 bf112c26 00000000 3d86262a 3ea4eac4 3f55337c 3f822139 3fc10b9f\012case float32/empty\012tol 0\012in x float32 0 :\012out float32 0 :\012case float32/one\012tol 0\012in x float32 1 : 40200000\012out float32 1 : 40200000\012case float32/many\012tol 0\012in x float32 60 : 3f850add 3cddc1dd 3fba0e98 3d275b83 3f8c9a09 bf91b00e 3ee97a66 3fe5fdd2 bea2b77b bfd72e4c 3fef76cf 3f87c234 be802e50 3f254fbf bfc49245 bf1d5000 3f3a3a3e 3f6d0aaf bff46f57 baf18491 bf7d4bb2 bfa1eada 3fc7a09c bdc65a83 3f9f3e40 3e8bba22 bf80e216 bfe60580 3f24c296 3fd29faa bf1f3250 bf3f902c befba22f 3fecf2c2 bfe0178f bfb71f64 3ffa9ac6 bffca78b 3f5564ce 3f288067 bf873dd2 3e44280a bfc9af00 bf0b76cb 3f3aee68 be777d7a 3f5910a8 bce2df98 3f8ff325 3f4d30db bf208f80 bf51398b bf13f931 bf94010f 3f8a5b38 3fe8ab24 bfe4ea6d bfd86b5a 3e8cbe99 bfd9f288\012out float32 60 : bffca78b bff46f57 bfe60580 bfe4ea6d bfe0178f bfd9f288 bfd86b5a bfd72e4c bfc9af00 bfc49245 bfb71f64 bfa1eada bf94010f bf91b00e bf873dd2 bf80e216 bf7d4bb2 bf51398b bf3f902c bf208f80 bf1f3250 bf1d5000 bf13f931 bf0b76cb befba22f bea2b77b be802e50 be777d7a bdc65a83 bce2df98 baf18491 3cddc1dd 3d275b83 3e44280a 3e8bba22 3e8cbe99 3ee97a66 3f24c296 3f254fbf 3f288067 3f3a3a3e 3f3aee68 3f4d30db 3f5564ce 3f5910a8 3f6d0aaf 3f850add 3f87c234 3f8a5b38 3f8c9a09 3f8ff325 3f9f3e40 3fba0e98 3fc7a09c 3fd29faa 3fe5fdd2 3fe8ab24 3fecf2c2 3fef76cf 3ffa9ac6\012case float32/many-of-few\012tol 0\012in x float32 40 : 3cddc1dd 3d275b83 3fba0e98 3f8c9a09 3cddc1dd 3f850add 3fba0e98 3d275b83 3cddc1dd 3cddc1dd 3d275b83 3f850add 3f8c9a09 3d275b83 3fba0e98 3d275b83 3f8c9a09 3cddc1dd 3d275b83 3f8c9a09 3fba0e98 3d275b83 3f8c9a09 3f850add 3d275b83 3f850add 3f850add 3fba0e98 3fba0e98 3f850add 3d275b83 3d275b83 3f8c9a09 3cddc1dd 3d275b83 3f8c9a09 3d275b83 3d275b83 3f8c9a09 3fba0e98\012out float32 5 : 3cddc1dd 3d275b83 3f850add 3f8c9a09 3fba0e98\012case float64/special\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012out float64 9 : fff0000000000000 bff8000000000000 8000000000000000 3f50624dd2f1a9fc 4004000000000000 401c000000000000 7ff0000000000000 7ff8000000000000 7ff8000000000000\012case float64/3x4\012tol 0\012in x float64 3,4 : bff88a79eef121f2 0000000000000000 0000000000000000 0000000000000000 0000000000000000 bffb25eb4b258900 0000000000000000 3fe803379137d9f8 bfe61b148c0c3898 0000000000000000 0000000000000000 0000000000000000\012out float64 5 : bffb25eb4b258900 bff88a79eef121f2 bfe61b148c0c3898 0000000000000000 3fe803379137d9f8\012case float64/empty\012tol 0\012in x float64 0 :\012out float64 0 :\012case float64/one\012tol 0\012in x float64 1 : 4004000000000000\012out float64 1 : 4004000000000000\012case float64/many\012tol 0\012in x float64 60 : bffaeb76ee9e9d0c 3fef0e267cb97b5c 3ffce8fdd385c3a6 3fe902df051cfd80 bfda516acac65af8 bff90d7e16aa006e bfee272b92cb1e64 3fd49e86ab671a00 3fb83f9a0a459180 3fccdf51608f5d00 3ff2e61fbdb4be58 3ffce19a06c44eb6 bfee6fc979fd23dc 3fd6a545d96bb5e0 bfe8ac6dd3ca8738 3fee224e234008b4 bfd4b036bce03a98 bffb05730416c702 bffb03a4267296d4 bffbf9472be60a4e bfd133dfd819abb8 3ff58b1099f7377c 3fe4341d84be710c bfed4811a39cdfec 3fd522606fc95e58 3fd7b95349e87ba0 bff06b0d983f4cf0 bfd772839014ff58 3fe6b8a98269735c bfefebdce671fde8 bfc79abc5fde2f00 3fc97f0d19a12d00 3fde1b6727c94768 3ffeae47893e0e62 3fd96f7a37b4a8d0 3ff522f407dcb320 bffecaedae9dafd0 3fae8ed4b9c06380 3fe6fa379913b100 bfd57515950d1cd0 3fdd72ce72f346c0 bfeb40b2f6be82a4 3fe3dae715589ee4 3fe3c5925873df4c bfdb613451c36618 3fc55f3ce6d07920 bffb4715ffce6cc6 3fdb30c08ead69b8 bfdcb5b566447508 bfe7ad7082164520 bfc61296d4001900 3ff142a1d337b996 3fee01d9c572c350 3fe508639ca13984 3fdd10751abb78c8 bfe6a4392054a16c 3ff4626cc86b0382 3ff9b2cb744d6706 bf8b621ef7857100 3fda5a7c7bd48bb0\012out float64 60 : bffecaedae9dafd0 bffbf9472be60a4e bffb4715ffce6cc6 bffb05730416c702 bffb03a4267296d4 bffaeb76ee9e9d0c bff90d7e16aa006e bff06b0d983f4cf0 bfefebdce671fde8 bfee6fc979fd23dc bfee272b92cb1e64 bfed4811a39cdfec bfeb40b2f6be82a4 bfe8ac6dd3ca8738 bfe7ad7082164520 bfe6a4392054a16c bfdcb5b566447508 bfdb613451c36618 bfda516acac65af8 bfd772839014ff58 bfd57515950d1cd0 bfd4b036bce03a98 bfd133dfd819abb8 bfc79abc5fde2f00 bfc61296d4001900 bf8b621ef7857100 3fae8ed4b9c06380 3fb83f9a0a459180 3fc55f3ce6d07920 3fc97f0d19a12d00 3fccdf51608f5d00 3fd49e86ab671a00 3fd522606fc95e58 3fd6a545d96bb5e0 3fd7b95349e87ba0 3fd96f7a37b4a8d0 3fda5a7c7bd48bb0 3fdb30c08ead69b8 3fdd10751abb78c8 3fdd72ce72f346c0 3fde1b6727c94768 3fe3c5925873df4c 3fe3dae715589ee4 3fe4341d84be710c 3fe508639ca13984 3fe6b8a98269735c 3fe6fa379913b100 3fe902df051cfd80 3fee01d9c572c350 3fee224e234008b4 3fef0e267cb97b5c 3ff142a1d337b996 3ff2e61fbdb4be58 3ff4626cc86b0382 3ff522f407dcb320 3ff58b1099f7377c 3ff9b2cb744d6706 3ffce19a06c44eb6 3ffce8fdd385c3a6 3ffeae47893e0e62\012case float64/many-of-few\012tol 0\012in x float64 40 : bfda516acac65af8 bfda516acac65af8 3fef0e267cb97b5c 3ffce8fdd385c3a6 3ffce8fdd385c3a6 3fef0e267cb97b5c bfda516acac65af8 bffaeb76ee9e9d0c bffaeb76ee9e9d0c bfda516acac65af8 3fe902df051cfd80 bffaeb76ee9e9d0c 3fe902df051cfd80 bffaeb76ee9e9d0c 3ffce8fdd385c3a6 bffaeb76ee9e9d0c 3ffce8fdd385c3a6 3fef0e267cb97b5c 3ffce8fdd385c3a6 bffaeb76ee9e9d0c 3fef0e267cb97b5c 3fe902df051cfd80 3fef0e267cb97b5c bfda516acac65af8 bffaeb76ee9e9d0c 3fe902df051cfd80 3ffce8fdd385c3a6 3ffce8fdd385c3a6 3fe902df051cfd80 bffaeb76ee9e9d0c 3ffce8fdd385c3a6 3fef0e267cb97b5c 3fe902df051cfd80 bffaeb76ee9e9d0c 3fe902df051cfd80 3fef0e267cb97b5c bffaeb76ee9e9d0c 3ffce8fdd385c3a6 3fe902df051cfd80 3fe902df051cfd80\012out float64 5 : bffaeb76ee9e9d0c bfda516acac65af8 3fe902df051cfd80 3fef0e267cb97b5c 3ffce8fdd385c3a6\012"}
;
string_0_sysvq0asl const uniqueValuesCases_0_uni4u603y = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I14000028624185029207_uni4u603y)}
;
