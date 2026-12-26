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
LongString_0_sysvq0asl const strlit_0_I10014141937541576719_bitkbkdqb1 = {
  .fullLen_0 = IL64(26128), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function bitwise_and\012case number/bool/array-True\012tol 0\012in x1 bool 2,3 : 0 0 1 0 1 0\012arg x2 bool 1\012out bool 2,3 : 0 0 1 0 1 0\012case number/bool/True-array\012tol 0\012arg x1 bool 1\012in x2 bool 2,3 : 0 0 1 0 1 0\012out bool 2,3 : 0 0 1 0 1 0\012case number/bool/array-False\012tol 0\012in x1 bool 2,3 : 0 0 1 0 1 0\012arg x2 bool 0\012out bool 2,3 : 0 0 0 0 0 0\012case number/bool/False-array\012tol 0\012arg x1 bool 0\012in x2 bool 2,3 : 0 0 1 0 1 0\012out bool 2,3 : 0 0 0 0 0 0\012case int8/edges\012tol 0\012in x1 int8 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 127 127 127 127 127 127 127 127 127 127 127 127 127 127 127 127 126 126 126 126 126 126 126 126 126 126 126 126 126 126 126 126 63 63 63 63 63 63 63 63 63 63 63 63 63 63 63 63 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127\012in x2 int8 256 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127\012out int8 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 0 1 1 0 1 0 1 1 0 1 1 0 0 1 0 0 2 2 2 2 2 2 2 2 2 0 0 2 0 0 0 1 2 3 3 2 3 2 3 3 2 1 1 2 0 1 0 1 2 3 7 2 7 6 7 7 6 5 1 6 0 1 0 0 2 2 2 10 10 10 10 10 10 8 8 2 0 0 0 1 2 3 7 10 127 126 63 127 126 125 121 118 0 1 0 0 2 2 6 10 126 126 62 126 126 124 120 118 0 0 0 1 2 3 7 10 63 62 63 63 62 61 57 54 0 1 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 0 2 2 6 10 126 126 62 -2 -2 -4 -8 -10 -128 -128 0 1 0 1 5 8 125 124 61 -3 -4 -3 -7 -12 -128 -127 0 1 0 1 1 8 121 120 57 -7 -8 -7 -7 -16 -128 -127 0 0 2 2 6 2 118 118 54 -10 -10 -12 -16 -10 -128 -128 0 0 0 0 0 0 0 0 0 -128 -128 -128 -128 -128 -128 -128 0 1 0 1 1 0 1 0 1 -127 -128 -127 -127 -128 -128 -127\012case int8/random\012tol 0\012in x1 int8 16 : 92 8 -40 98 -74 85 -14 -20 74 -122 -102 102 92 16 -127 -113\012in x2 int8 16 : 98 -25 73 -19 -62 -27 -15 -16 30 -35 108 -34 36 0 -107 94\012out int8 16 : 64 0 72 96 -126 69 -16 -32 10 -124 8 70 4 0 -127 14\012case int16/edges\012tol 0\012in x1 int16 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767\012in x2 int16 256 : 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767\012out int16 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 0 1 1 0 1 0 1 1 0 1 1 0 0 1 0 0 2 2 2 2 2 2 2 2 2 0 0 2 0 0 0 1 2 3 3 2 3 2 3 3 2 1 1 2 0 1 0 1 2 3 7 2 7 6 7 7 6 5 1 6 0 1 0 0 2 2 2 10 10 10 10 10 10 8 8 2 0 0 0 1 2 3 7 10 32767 32766 16383 32767 32766 32765 32761 32758 0 1 0 0 2 2 6 10 32766 32766 16382 32766 32766 32764 32760 32758 0 0 0 1 2 3 7 10 16383 16382 16383 16383 16382 16381 16377 16374 0 1 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 0 2 2 6 10 32766 32766 16382 -2 -2 -4 -8 -10 -32768 -32768 0 1 0 1 5 8 32765 32764 16381 -3 -4 -3 -7 -12 -32768 -32767 0 1 0 1 1 8 32761 32760 16377 -7 -8 -7 -7 -16 -32768 -32767 0 0 2 2 6 2 32758 32758 16374 -10 -10 -12 -16 -10 -32768 -32768 0 0 0 0 0 0 0 0 0 -32768 -32768 -32768 -32768 -32768 -32768 -32768 0 1 0 1 1 0 1 0 1 -32767 -32768 -32767 -32767 -32768 -32768 -32767\012case int16/random\012tol 0\012in x1 int16 16 : 55 94 92 11 70 -55 -4 26 8796 14656 23802 -2780 -2604 15970 4591 -12537\012in x2 int16 16 : 85 -76 9 -9 79 1 -42 -93 -25232 -20532 -7244 12334 9920 -11465 -10728 19725\012out int16 16 : 21 20 8 3 70 1 -44 2 80 10560 16560 12324 9408 4642 4104 19717\012case int32/edges\012tol 0\012in x1 int32 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647\012in x2 int32 256 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647\012out int32 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 0 1 1 0 1 0 1 1 0 1 1 0 0 1 0 0 2 2 2 2 2 2 2 2 2 0 0 2 0 0 0 1 2 3 3 2 3 2 3 3 2 1 1 2 0 1 0 1 2 3 7 2 7 6 7 7 6 5 1 6 0 1 0 0 2 2 2 10 10 10 10 10 10 8 8 2 0 0 0 1 2 3 7 10 2147483647 2147483646 1073741823 2147483647 2147483646 2147483645 2147483641 2147483638 0 1 0 0 2 2 6 10 2147483646 2147483646 1073741822 2147483646 2147483646 2147483644 2147483640 2147483638 0 0 0 1 2 3 7 10 1073741823 1073741822 1073741823 1073741823 1073741822 1073741821 1073741817 1073741814 0 1 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 0 2 2 6 10 2147483646 2147483646 1073741822 -2 -2 -4 -8 -10 -2147483648 -2147483648 0 1 0 1 5 8 2147483645 2147483644 1073741821 -3 -4 -3 -7 -12 -2147483648 -2147483647 0 1 0 1 1 8 2147483641 2147483640 1073741817 -7 -8 -7 -7 -16 -2147483648 -2147483647 0 0 2 2 6 2 2147483638 2147483638 1073741814 -10 -10 -12 -16 -10 -2147483648 -2147483648 0 0 0 0 0 0 0 0 0 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 0 1 0 1 1 0 1 0 1 -2147483647 -2147483648 -2147483647 -2147483647 -2147483648 -2147483648 -2147483647\012case int32/random\012tol 0\012in x1 int32 16 : 79 77 -91 56 21 -95 -52 30 32328850 -1757668889 1357120454 -13400192 -1519160684 1353490410 733910976 -263958048\012in x2 int32 16 : 95 85 55 81 -13 -79 -63 57 642626792 1585271113 -867300816 1920736304 -870882132 -1245302233 -943688356 908229048\012out int32 16 : 79 69 37 16 17 -95 -64 24 5047424 373035329 1078198784 1915749376 -2079104892 277090850 58725696 805327264\012case int64/edges\012tol 0\012in x1 int64 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807\012in x2 int64 256 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807\012out int64 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 0 1 1 0 1 0 1 1 0 1 1 0 0 1 0 0 2 2 2 2 2 2 2 2 2 0 0 2 0 0 0 1 2 3 3 2 3 2 3 3 2 1 1 2 0 1 0 1 2 3 7 2 7 6 7 7 6 5 1 6 0 1 0 0 2 2 2 10 10 10 10 10 10 8 8 2 0 0 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 9223372036854775807 9223372036854775806 9223372036854775805 9223372036854775801 9223372036854775798 0 1 0 0 2 2 6 10 9223372036854775806 9223372036854775806 4611686018427387902 9223372036854775806 9223372036854775806 9223372036854775804 9223372036854775800 9223372036854775798 0 0 0 1 2 3 7 10 4611686018427387903 4611686018427387902 4611686018427387903 4611686018427387903 4611686018427387902 4611686018427387901 4611686018427387897 4611686018427387894 0 1 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 0 2 2 6 10 9223372036854775806 9223372036854775806 4611686018427387902 -2 -2 -4 -8 -10 -9223372036854775808 -9223372036854775808 0 1 0 1 5 8 9223372036854775805 9223372036854775804 4611686018427387901 -3 -4 -3 -7 -12 -9223372036854775808 -9223372036854775807 0 1 0 1 1 8 9223372036854775801 9223372036854775800 4611686018427387897 -7 -8 -7 -7 -16 -9223372036854775808 -9223372036854775807 0 0 2 2 6 2 9223372036854775798 9223372036854775798 4611686018427387894 -10 -10 -12 -16 -10 -9223372036854775808 -9223372036854775808 0 0 0 0 0 0 0 0 0 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 0 1 0 1 1 0 1 0 1 -9223372036854775807 -9223372036854775808 -9223372036854775807 -9223372036854775807 -9223372036854775808 -9223372036854775808 -9223372036854775807\012case int64/random\012tol 0\012in x1 int64 16 : 16 -68 -91 20 80 -20 -95 -29 130295777420414232 2713945348706961813 1175551444355082304 2607310893888418512 6970458910595104806 997795312978002850 1183944018099994168 668152195338641626\012in x2 int64 16 : -52 -51 10 18 -41 -99 -32 -96 5309699820388131 1115815111252382736 4220757172781954799 3407778235559291907 120169148703877022 4124741112486350712 3158641518822346872 1262128372171130100\012out int64 16 : 0 -116 0 16 80 -116 -96 -96 779556170501376 371558969413468176 1157465000971411520 2596892808074862592 47297898747002886 655273746320491296 19200263676252216 72550179542302928\012case uint8/edges\012tol 0\012in x1 uint8 81 : 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 255 255 255 255 255 255 255 255 255 254 254 254 254 254 254 254 254 254 127 127 127 127 127 127 127 127 127\012in x2 uint8 81 : 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127\012out uint8 81 : 0 0 0 0 0 0 0 0 0 0 1 0 1 1 0 1 0 1 0 0 2 2 2 2 2 2 2 0 1 2 3 3 2 3 2 3 0 1 2 3 7 2 7 6 7 0 0 2 2 2 10 10 10 10 0 1 2 3 7 10 255 254 127 0 0 2 2 6 10 254 254 126 0 1 2 3 7 10 127 126 127\012case uint8/random\012tol 0\012in x1 uint8 16 : 14 28 80 42 82 23 71 57 64 96 254 2 0 45 112 87\012in x2 uint8 16 : 75 74 53 49 63 88 9 39 176 228 126 3 224 13 247 201\012out uint8 16 : 10 8 16 32 18 16 1 33 0 96 126 2 0 13 112 65\012case uint16/edges\012tol 0\012in x1 uint16 81 : 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 65535 65535 65535 65535 65535 65535 65535 65535 65535 65534 65534 65534 65534 65534 65534 65534 65534 65534 32767 32767 32767 32767 32767 32767 32767 32767 32767\012in x2 uint16 81 : 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767\012out uint16 81 : 0 0 0 0 0 0 0 0 0 0 1 0 1 1 0 1 0 1 0 0 2 2 2 2 2 2 2 0 1 2 3 3 2 3 2 3 0 1 2 3 7 2 7 6 7 0 0 2 2 2 10 10 10 10 0 1 2 3 7 10 65535 65534 32767 0 0 2 2 6 10 65534 65534 32766 0 1 2 3 7 10 32767 32766 32767\012case uint16/random\012tol 0\012in x1 uint16 16 : 87 91 26 47 24 72 6 2 22452 28448 11728 63216 43450 50000 7328 58343\012in x2 uint16 16 : 91 70 73 77 64 38 92 60 33515 27719 35589 37048 51685 54868 27644 48456\012out uint16 16 : 83 66 8 13 0 0 4 0 672 27648 2304 37040 35232 49744 2208 41280\012case uint32/edges\012tol 0\012in x1 uint32 81 : 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 4294967295 4294967295 4294967295 4294967295 4294967295 4294967295 4294967295 4294967295 4294967295 4294967294 4294967294 4294967294 4294967294 4294967294 4294967294 4294967294 4294967294 4294967294 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647\012in x2 uint32 81 : 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647\012out uint32 81 : 0 0 0 0 0 0 0 0 0 0 1 0 1 1 0 1 0 1 0 0 2 2 2 2 2 2 2 0 1 2 3 3 2 3 2 3 0 1 2 3 7 2 7 6 7 0 0 2 2 2 10 10 10 10 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 0 2 2 6 10 4294967294 4294967294 2147483646 0 1 2 3 7 10 2147483647 2147483646 2147483647\012case uint32/random\012tol 0\012in x1 uint32 16 : 42 53 15 90 75 41 4 15 488000111 271608979 3491200084 1604495756 3171092755 1160468272 701853200 1979732200\012in x2 uint32 16 : 15 4 20 50 93 13 44 30 4078891396 3262712128 2814102934 663462696 1617332382 977670574 1881229071 1826769904\012out uint32 16 : 10 4 4 18 73 9 4 14 286670852 3147776 2148748308 126001416 537004050 135456 536954368 1677738208\012case uint64/edges\012tol 0\012in x1 uint64 81 : 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807\012in x2 uint64 81 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807\012out uint64 81 : 0 0 0 0 0 0 0 0 0 0 1 0 1 1 0 1 0 1 0 0 2 2 2 2 2 2 2 0 1 2 3 3 2 3 2 3 0 1 2 3 7 2 7 6 7 0 0 2 2 2 10 10 10 10 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 0 2 2 6 10 18446744073709551614 18446744073709551614 9223372036854775806 0 1 2 3 7 10 9223372036854775807 9223372036854775806 9223372036854775807\012case uint64/random\012tol 0\012in x1 uint64 16 : 16 46 43 23 85 51 33 24 4043160005094368178 5431661895734091360 1710909683952621327 971615503445511545 1789459883824174885 24214800769338636 1893979297995101776 592658710296159687\012in x2 uint64 16 : 53 89 24 79 75 93 9 68 2899644367420880700 46829411015582819 2378892529589467140 3692963740973365096 1333329888424126816 1129210842944609379 4205536504017398480 574468711987966224\012out uint64 16 : 16 8 8 7 65 17 1 0 2890202723399328560 9010572012110944 72627153140748292 90083142500697448 1189073756352823584 566261946354688 1893763793647895120 15912359778214144\012case bool/all\012tol 0\012in x1 bool 4 : 0 0 1 1\012in x2 bool 4 : 0 1 0 1\012out bool 4 : 0 0 0 1\012case mixed/int8+int64\012tol 0\012in x1 int8 12 : 127 -128 -1 25 63 72 27 1 54 12 50 -10\012in x2 int64 12 : 9223372036854775807 -9223372036854775808 -87 81 7 -10 7 -39 -93 -35 -67 -38\012out int64 12 : 127 -9223372036854775808 -87 17 7 64 3 1 34 12 48 -46\012case mixed/uint8+int16\012tol 0\012in x1 uint8 12 : 255 0 84 23 78 21 26 82 13 95 55 78\012in x2 int16 12 : 32767 -32768 50 -93 24 86 57 -66 34 10 44 -95\012out int16 12 : 255 0 16 3 8 20 24 18 0 10 36 0\012case mixed/uint8+uint64\012tol 0\012in x1 uint8 12 : 255 0 31 12 15 84 93 26 75 74 3 44\012in x2 uint64 12 : 18446744073709551615 0 3 89 26 51 77 22 39 49 41 21\012out uint64 12 : 255 0 3 8 10 16 77 18 3 0 1 4\012case mixed/int32+uint32\012tol 0\012in x1 int32 12 : 2147483647 -2147483648 -86 59 -36 33 -5 64 -23 19 -2 -82\012in x2 uint32 12 : 4294967295 0 23 88 65 32 29 22 3 29 15 70\012out int64 12 : 2147483647 0 2 24 64 32 25 0 1 17 14 6\012case mixed/bool+int16\012tol 0\012in x1 bool 3 : 1 0 1\012in x2 int16 3 : 3 3 -2\012out int16 3 : 1 0 0\012case number/int8/array-3\012tol 0\012in x1 int8 2,3 : 127 -128 4 -74 -66 -77\012arg x2 int 3\012out int8 2,3 : 3 0 0 2 2 3\012case number/int8/3-array\012tol 0\012arg x1 int 3\012in x2 int8 2,3 : 127 -128 4 -74 -66 -77\012out int8 2,3 : 3 0 0 2 2 3\012case number/int16/array-3\012tol 0\012in x1 int16 2,3 : 32767 -32768 91 17 -44 93\012arg x2 int 3\012out int16 2,3 : 3 0 3 1 0 1\012case number/int16/3-array\012tol 0\012arg x1 int 3\012in x2 int16 2,3 : 32767 -32768 91 17 -44 93\012out int16 2,3 : 3 0 3 1 0 1\012case number/int32/array-3\012tol 0\012in x1 int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg x2 int 3\012out int32 2,3 : 3 0 0 3 2 3\012case number/int32/3-array\012tol 0\012arg x1 int 3\012in x2 int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012out int32 2,3 : 3 0 0 3 2 3\012case number/int64/array-3\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg x2 int 3\012out int64 2,3 : 3 0 3 0 1 3\012case number/int64/3-array\012tol 0\012arg x1 int 3\012in x2 int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012out int64 2,3 : 3 0 3 0 1 3\012case number/uint8/array-3\012tol 0\012in x1 uint8 2,3 : 255 0 93 45 10 28\012arg x2 int 3\012out uint8 2,3 : 3 0 1 1 2 0\012case number/uint8/3-array\012tol 0\012arg x1 int 3\012in x2 uint8 2,3 : 255 0 93 45 10 28\012out uint8 2,3 : 3 0 1 1 2 0\012case number/uint16/array-3\012tol 0\012in x1 uint16 2,3 : 65535 0 2 63 59 11\012arg x2 int 3\012out uint16 2,3 : 3 0 2 3 3 3\012case number/uint16/3-array\012tol 0\012arg x1 int 3\012in x2 uint16 2,3 : 65535 0 2 63 59 11\012out uint16 2,3 : 3 0 2 3 3 3\012case number/uint32/array-3\012tol 0\012in x1 uint32 2,3 : 4294967295 0 82 57 10 76\012arg x2 int 3\012out uint32 2,3 : 3 0 2 1 2 0\012case number/uint32/3-array\012tol 0\012arg x1 int 3\012in x2 uint32 2,3 : 4294967295 0 82 57 10 76\012out uint32 2,3 : 3 0 2 1 2 0\012case number/uint64/array-3\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg x2 int 3\012out uint64 2,3 : 3 0 3 2 3 2\012case number/uint64/3-array\012tol 0\012arg x1 int 3\012in x2 uint64 2,3 : 18446744073709551615 0 23 38 95 26\012out uint64 2,3 : 3 0 3 2 3 2\012"}
;
string_0_sysvq0asl const bitwiseAndCases_0_bitkbkdqb1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I10014141937541576719_bitkbkdqb1)}
;
