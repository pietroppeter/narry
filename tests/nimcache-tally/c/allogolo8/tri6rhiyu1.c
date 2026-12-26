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
LongString_0_sysvq0asl const strlit_0_I7081721984351666400_tri6rhiyu1 = {
  .fullLen_0 = IL64(25698), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function triu\012case bool/3x4/k0\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012arg k int 0\012out bool 3,4 : 1 0 0 1 0 1 0 0 0 0 0 1\012case bool/3x4/k1\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012arg k int 1\012out bool 3,4 : 0 0 0 1 0 0 0 0 0 0 0 1\012case bool/3x4/k-1\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012arg k int -1\012out bool 3,4 : 1 0 0 1 0 1 0 0 0 0 0 1\012case bool/3x4/k2\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012arg k int 2\012out bool 3,4 : 0 0 0 1 0 0 0 0 0 0 0 0\012case bool/3x4/k-3\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012arg k int -3\012out bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012case bool/3x4/k9\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012arg k int 9\012out bool 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case bool/3x4/k-9\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012arg k int -9\012out bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012case bool/2x4x3\012tol 0\012in x bool 2,4,3 : 1 1 1 1 1 0 0 1 0 1 0 1 1 1 1 0 1 1 0 0 0 0 1 1\012out bool 2,4,3 : 1 1 1 0 1 0 0 0 0 0 0 0 1 1 1 0 1 1 0 0 0 0 0 0\012case bool/2x4x3/k-1\012tol 0\012in x bool 2,4,3 : 1 1 1 1 1 0 0 1 0 1 0 1 1 1 1 0 1 1 0 0 0 0 1 1\012arg k int -1\012out bool 2,4,3 : 1 1 1 1 1 0 0 1 0 0 0 1 1 1 1 0 1 1 0 0 0 0 0 1\012case bool/0x3\012tol 0\012in x bool 0,3 :\012out bool 0,3 :\012case bool/3x4-transposed\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 1 0 0 1\012arg view str transposed\012out bool 4,3 : 1 0 1 0 1 0 0 0 0 0 0 0\012case int8/3x4/k0\012tol 0\012in x int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012arg k int 0\012out int8 3,4 : 127 -128 17 63 0 7 -71 10 0 0 63 -9\012case int8/3x4/k1\012tol 0\012in x int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012arg k int 1\012out int8 3,4 : 0 -128 17 63 0 0 -71 10 0 0 0 -9\012case int8/3x4/k-1\012tol 0\012in x int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012arg k int -1\012out int8 3,4 : 127 -128 17 63 -42 7 -71 10 0 100 63 -9\012case int8/3x4/k2\012tol 0\012in x int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012arg k int 2\012out int8 3,4 : 0 0 17 63 0 0 0 10 0 0 0 0\012case int8/3x4/k-3\012tol 0\012in x int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012arg k int -3\012out int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012case int8/3x4/k9\012tol 0\012in x int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012arg k int 9\012out int8 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int8/3x4/k-9\012tol 0\012in x int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012arg k int -9\012out int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012case int8/2x4x3\012tol 0\012in x int8 2,4,3 : 127 -128 -5 -89 -51 -75 51 82 -54 -19 22 -49 78 61 3 9 -75 -84 72 19 29 24 67 -75\012out int8 2,4,3 : 127 -128 -5 0 -51 -75 0 0 -54 0 0 0 78 61 3 0 -75 -84 0 0 29 0 0 0\012case int8/2x4x3/k-1\012tol 0\012in x int8 2,4,3 : 127 -128 -5 -89 -51 -75 51 82 -54 -19 22 -49 78 61 3 9 -75 -84 72 19 29 24 67 -75\012arg k int -1\012out int8 2,4,3 : 127 -128 -5 -89 -51 -75 0 82 -54 0 0 -49 78 61 3 9 -75 -84 0 19 29 0 0 -75\012case int8/0x3\012tol 0\012in x int8 0,3 :\012out int8 0,3 :\012case int8/3x4-transposed\012tol 0\012in x int8 3,4 : 127 -128 17 63 -42 7 -71 10 -62 100 63 -9\012arg view str transposed\012out int8 4,3 : 127 -42 -62 0 7 100 0 0 63 0 0 0\012case int16/3x4/k0\012tol 0\012in x int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012arg k int 0\012out int16 3,4 : 32767 -32768 85 67 0 62 -10 77 0 0 -67 58\012case int16/3x4/k1\012tol 0\012in x int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012arg k int 1\012out int16 3,4 : 0 -32768 85 67 0 0 -10 77 0 0 0 58\012case int16/3x4/k-1\012tol 0\012in x int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012arg k int -1\012out int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 0 46 -67 58\012case int16/3x4/k2\012tol 0\012in x int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012arg k int 2\012out int16 3,4 : 0 0 85 67 0 0 0 77 0 0 0 0\012case int16/3x4/k-3\012tol 0\012in x int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012arg k int -3\012out int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012case int16/3x4/k9\012tol 0\012in x int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012arg k int 9\012out int16 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int16/3x4/k-9\012tol 0\012in x int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012arg k int -9\012out int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012case int16/2x4x3\012tol 0\012in x int16 2,4,3 : 32767 -32768 -96 -27 -99 43 -8 -74 19 -53 15 34 -84 -28 -65 -74 -19 5 50 65 25 87 -27 -64\012out int16 2,4,3 : 32767 -32768 -96 0 -99 43 0 0 19 0 0 0 -84 -28 -65 0 -19 5 0 0 25 0 0 0\012case int16/2x4x3/k-1\012tol 0\012in x int16 2,4,3 : 32767 -32768 -96 -27 -99 43 -8 -74 19 -53 15 34 -84 -28 -65 -74 -19 5 50 65 25 87 -27 -64\012arg k int -1\012out int16 2,4,3 : 32767 -32768 -96 -27 -99 43 0 -74 19 0 0 34 -84 -28 -65 -74 -19 5 0 65 25 0 0 -64\012case int16/0x3\012tol 0\012in x int16 0,3 :\012out int16 0,3 :\012case int16/3x4-transposed\012tol 0\012in x int16 3,4 : 32767 -32768 85 67 -58 62 -10 77 -9 46 -67 58\012arg view str transposed\012out int16 4,3 : 32767 -58 -9 0 62 46 0 0 -67 0 0 0\012case int32/3x4/k0\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012arg k int 0\012out int32 3,4 : 2147483647 -2147483648 85 -97 0 33 -18 -5 0 0 -55 -57\012case int32/3x4/k1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012arg k int 1\012out int32 3,4 : 0 -2147483648 85 -97 0 0 -18 -5 0 0 0 -57\012case int32/3x4/k-1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012arg k int -1\012out int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 0 -38 -55 -57\012case int32/3x4/k2\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012arg k int 2\012out int32 3,4 : 0 0 85 -97 0 0 0 -5 0 0 0 0\012case int32/3x4/k-3\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012arg k int -3\012out int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012case int32/3x4/k9\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012arg k int 9\012out int32 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int32/3x4/k-9\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012arg k int -9\012out int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012case int32/2x4x3\012tol 0\012in x int32 2,4,3 : 2147483647 -2147483648 22 -71 -36 -90 68 -14 52 13 -15 -86 17 74 18 -40 -73 58 36 -68 -48 63 5 76\012out int32 2,4,3 : 2147483647 -2147483648 22 0 -36 -90 0 0 52 0 0 0 17 74 18 0 -73 58 0 0 -48 0 0 0\012case int32/2x4x3/k-1\012tol 0\012in x int32 2,4,3 : 2147483647 -2147483648 22 -71 -36 -90 68 -14 52 13 -15 -86 17 74 18 -40 -73 58 36 -68 -48 63 5 76\012arg k int -1\012out int32 2,4,3 : 2147483647 -2147483648 22 -71 -36 -90 0 -14 52 0 0 -86 17 74 18 -40 -73 58 0 -68 -48 0 0 76\012case int32/0x3\012tol 0\012in x int32 0,3 :\012out int32 0,3 :\012case int32/3x4-transposed\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 85 -97 51 33 -18 -5 14 -38 -55 -57\012arg view str transposed\012out int32 4,3 : 2147483647 51 14 0 33 -38 0 0 -55 0 0 0\012case int64/3x4/k0\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012arg k int 0\012out int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 0 -1 82 98 0 0 87 74\012case int64/3x4/k1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012arg k int 1\012out int64 3,4 : 0 -9223372036854775808 48 -8 0 0 82 98 0 0 0 74\012case int64/3x4/k-1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012arg k int -1\012out int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 0 80 87 74\012case int64/3x4/k2\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012arg k int 2\012out int64 3,4 : 0 0 48 -8 0 0 0 98 0 0 0 0\012case int64/3x4/k-3\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012arg k int -3\012out int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012case int64/3x4/k9\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012arg k int 9\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int64/3x4/k-9\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012arg k int -9\012out int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012case int64/2x4x3\012tol 0\012in x int64 2,4,3 : 9223372036854775807 -9223372036854775808 68 -23 -53 64 70 100 -20 -26 25 3 -76 -8 -95 -100 48 -53 -6 83 -65 -59 -12 62\012out int64 2,4,3 : 9223372036854775807 -9223372036854775808 68 0 -53 64 0 0 -20 0 0 0 -76 -8 -95 0 48 -53 0 0 -65 0 0 0\012case int64/2x4x3/k-1\012tol 0\012in x int64 2,4,3 : 9223372036854775807 -9223372036854775808 68 -23 -53 64 70 100 -20 -26 25 3 -76 -8 -95 -100 48 -53 -6 83 -65 -59 -12 62\012arg k int -1\012out int64 2,4,3 : 9223372036854775807 -9223372036854775808 68 -23 -53 64 0 100 -20 0 0 3 -76 -8 -95 -100 48 -53 0 83 -65 0 0 62\012case int64/0x3\012tol 0\012in x int64 0,3 :\012out int64 0,3 :\012case int64/3x4-transposed\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 48 -8 -22 -1 82 98 61 80 87 74\012arg view str transposed\012out int64 4,3 : 9223372036854775807 -22 61 0 -1 80 0 0 87 0 0 0\012case uint8/3x4/k0\012tol 0\012in x uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012arg k int 0\012out uint8 3,4 : 255 0 75 80 0 60 12 87 0 0 91 68\012case uint8/3x4/k1\012tol 0\012in x uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012arg k int 1\012out uint8 3,4 : 0 0 75 80 0 0 12 87 0 0 0 68\012case uint8/3x4/k-1\012tol 0\012in x uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012arg k int -1\012out uint8 3,4 : 255 0 75 80 90 60 12 87 0 97 91 68\012case uint8/3x4/k2\012tol 0\012in x uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012arg k int 2\012out uint8 3,4 : 0 0 75 80 0 0 0 87 0 0 0 0\012case uint8/3x4/k-3\012tol 0\012in x uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012arg k int -3\012out uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012case uint8/3x4/k9\012tol 0\012in x uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012arg k int 9\012out uint8 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint8/3x4/k-9\012tol 0\012in x uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012arg k int -9\012out uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012case uint8/2x4x3\012tol 0\012in x uint8 2,4,3 : 255 0 71 88 58 77 39 96 86 62 44 8 9 28 95 34 55 11 66 24 61 14 94 2\012out uint8 2,4,3 : 255 0 71 0 58 77 0 0 86 0 0 0 9 28 95 0 55 11 0 0 61 0 0 0\012case uint8/2x4x3/k-1\012tol 0\012in x uint8 2,4,3 : 255 0 71 88 58 77 39 96 86 62 44 8 9 28 95 34 55 11 66 24 61 14 94 2\012arg k int -1\012out uint8 2,4,3 : 255 0 71 88 58 77 0 96 86 0 0 8 9 28 95 34 55 11 0 24 61 0 0 2\012case uint8/0x3\012tol 0\012in x uint8 0,3 :\012out uint8 0,3 :\012case uint8/3x4-transposed\012tol 0\012in x uint8 3,4 : 255 0 75 80 90 60 12 87 18 97 91 68\012arg view str transposed\012out uint8 4,3 : 255 90 18 0 60 97 0 0 91 0 0 0\012case uint16/3x4/k0\012tol 0\012in x uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012arg k int 0\012out uint16 3,4 : 65535 0 84 90 0 81 32 98 0 0 70 74\012case uint16/3x4/k1\012tol 0\012in x uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012arg k int 1\012out uint16 3,4 : 0 0 84 90 0 0 32 98 0 0 0 74\012case uint16/3x4/k-1\012tol 0\012in x uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012arg k int -1\012out uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012case uint16/3x4/k2\012tol 0\012in x uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012arg k int 2\012out uint16 3,4 : 0 0 84 90 0 0 0 98 0 0 0 0\012case uint16/3x4/k-3\012tol 0\012in x uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012arg k int -3\012out uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012case uint16/3x4/k9\012tol 0\012in x uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012arg k int 9\012out uint16 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint16/3x4/k-9\012tol 0\012in x uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012arg k int -9\012out uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012case uint16/2x4x3\012tol 0\012in x uint16 2,4,3 : 65535 0 47 1 82 68 10 63 78 42 71 45 32 93 21 36 64 62 73 56 43 97 15 44\012out uint16 2,4,3 : 65535 0 47 0 82 68 0 0 78 0 0 0 32 93 21 0 64 62 0 0 43 0 0 0\012case uint16/2x4x3/k-1\012tol 0\012in x uint16 2,4,3 : 65535 0 47 1 82 68 10 63 78 42 71 45 32 93 21 36 64 62 73 56 43 97 15 44\012arg k int -1\012out uint16 2,4,3 : 65535 0 47 1 82 68 0 63 78 0 0 45 32 93 21 36 64 62 0 56 43 0 0 44\012case uint16/0x3\012tol 0\012in x uint16 0,3 :\012out uint16 0,3 :\012case uint16/3x4-transposed\012tol 0\012in x uint16 3,4 : 65535 0 84 90 50 81 32 98 0 75 70 74\012arg view str transposed\012out uint16 4,3 : 65535 50 0 0 81 75 0 0 70 0 0 0\012case uint32/3x4/k0\012tol 0\012in x uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012arg k int 0\012out uint32 3,4 : 4294967295 0 69 51 0 52 26 75 0 0 17 84\012case uint32/3x4/k1\012tol 0\012in x uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012arg k int 1\012out uint32 3,4 : 0 0 69 51 0 0 26 75 0 0 0 84\012case uint32/3x4/k-1\012tol 0\012in x uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012arg k int -1\012out uint32 3,4 : 4294967295 0 69 51 31 52 26 75 0 91 17 84\012case uint32/3x4/k2\012tol 0\012in x uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012arg k int 2\012out uint32 3,4 : 0 0 69 51 0 0 0 75 0 0 0 0\012case uint32/3x4/k-3\012tol 0\012in x uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012arg k int -3\012out uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012case uint32/3x4/k9\012tol 0\012in x uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012arg k int 9\012out uint32 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint32/3x4/k-9\012tol 0\012in x uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012arg k int -9\012out uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012case uint32/2x4x3\012tol 0\012in x uint32 2,4,3 : 4294967295 0 46 0 38 60 36 90 42 60 11 18 15 58 82 77 77 0 39 81 34 73 73 61\012out uint32 2,4,3 : 4294967295 0 46 0 38 60 0 0 42 0 0 0 15 58 82 0 77 0 0 0 34 0 0 0\012case uint32/2x4x3/k-1\012tol 0\012in x uint32 2,4,3 : 4294967295 0 46 0 38 60 36 90 42 60 11 18 15 58 82 77 77 0 39 81 34 73 73 61\012arg k int -1\012out uint32 2,4,3 : 4294967295 0 46 0 38 60 0 90 42 0 0 18 15 58 82 77 77 0 0 81 34 0 0 61\012case uint32/0x3\012tol 0\012in x uint32 0,3 :\012out uint32 0,3 :\012case uint32/3x4-transposed\012tol 0\012in x uint32 3,4 : 4294967295 0 69 51 31 52 26 75 81 91 17 84\012arg view str transposed\012out uint32 4,3 : 4294967295 31 81 0 52 91 0 0 17 0 0 0\012case uint64/3x4/k0\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012arg k int 0\012out uint64 3,4 : 18446744073709551615 0 66 12 0 14 89 23 0 0 72 48\012case uint64/3x4/k1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012arg k int 1\012out uint64 3,4 : 0 0 66 12 0 0 89 23 0 0 0 48\012case uint64/3x4/k-1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012arg k int -1\012out uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 0 20 72 48\012case uint64/3x4/k2\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012arg k int 2\012out uint64 3,4 : 0 0 66 12 0 0 0 23 0 0 0 0\012case uint64/3x4/k-3\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012arg k int -3\012out uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012case uint64/3x4/k9\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012arg k int 9\012out uint64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint64/3x4/k-9\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012arg k int -9\012out uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012case uint64/2x4x3\012tol 0\012in x uint64 2,4,3 : 18446744073709551615 0 97 37 24 48 38 84 49 23 48 65 73 64 11 94 64 19 86 8 12 90 65 79\012out uint64 2,4,3 : 18446744073709551615 0 97 0 24 48 0 0 49 0 0 0 73 64 11 0 64 19 0 0 12 0 0 0\012case uint64/2x4x3/k-1\012tol 0\012in x uint64 2,4,3 : 18446744073709551615 0 97 37 24 48 38 84 49 23 48 65 73 64 11 94 64 19 86 8 12 90 65 79\012arg k int -1\012out uint64 2,4,3 : 18446744073709551615 0 97 37 24 48 0 84 49 0 0 65 73 64 11 94 64 19 0 8 12 0 0 79\012case uint64/0x3\012tol 0\012in x uint64 0,3 :\012out uint64 0,3 :\012case uint64/3x4-transposed\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 66 12 85 14 89 23 15 20 72 48\012arg view str transposed\012out uint64 4,3 : 18446744073709551615 85 15 0 14 20 0 0 72 0 0 0\012case float32/3x4/k0\012tol 0\012in x float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012arg k int 0\012out float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 00000000 bff631c0 bf009d46 3feee717 00000000 00000000 3f0c3a63 be1bc67f\012case float32/3x4/k1\012tol 0\012in x float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012arg k int 1\012out float32 3,4 : 00000000 bfa13bfd bf56ee88 bf21051a 00000000 00000000 bf009d46 3feee717 00000000 00000000 00000000 be1bc67f\012case float32/3x4/k-1\012tol 0\012in x float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012arg k int -1\012out float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 00000000 3f43cb3b 3f0c3a63 be1bc67f\012case float32/3x4/k2\012tol 0\012in x float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012arg k int 2\012out float32 3,4 : 00000000 00000000 bf56ee88 bf21051a 00000000 00000000 00000000 3feee717 00000000 00000000 00000000 00000000\012case float32/3x4/k-3\012tol 0\012in x float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012arg k int -3\012out float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012case float32/3x4/k9\012tol 0\012in x float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012arg k int 9\012out float32 3,4 : 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000\012case float32/3x4/k-9\012tol 0\012in x float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012arg k int -9\012out float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012case float32/2x4x3\012tol 0\012in x float32 2,4,3 : 3f17a670 3f1f1065 bf52ffd5 3eb222e0 bfa02ada bff87997 3fb40b1d 3f88f764 3f98401e 3e888588 3feb94ac 3f45623f 3e66afc2 3fcc795a beef772f bfd80ea2 3feba736 bdf49926 bf47de59 bf81cf13 bfe40485 3ead7f97 be9084a0 bf884fcf\012out float32 2,4,3 : 3f17a670 3f1f1065 bf52ffd5 00000000 bfa02ada bff87997 00000000 00000000 3f98401e 00000000 00000000 00000000 3e66afc2 3fcc795a beef772f 00000000 3feba736 bdf49926 00000000 00000000 bfe40485 00000000 00000000 00000000\012case float32/2x4x3/k-1\012tol 0\012in x float32 2,4,3 : 3f17a670 3f1f1065 bf52ffd5 3eb222e0 bfa02ada bff87997 3fb40b1d 3f88f764 3f98401e 3e888588 3feb94ac 3f45623f 3e66afc2 3fcc795a beef772f bfd80ea2 3feba736 bdf49926 bf47de59 bf81cf13 bfe40485 3ead7f97 be9084a0 bf884fcf\012arg k int -1\012out float32 2,4,3 : 3f17a670 3f1f1065 bf52ffd5 3eb222e0 bfa02ada bff87997 00000000 3f88f764 3f98401e 00000000 00000000 3f45623f 3e66afc2 3fcc795a beef772f bfd80ea2 3feba736 bdf49926 00000000 bf81cf13 bfe40485 00000000 00000000 bf884fcf\012case float32/0x3\012tol 0\012in x float32 0,3 :\012out float32 0,3 :\012case float32/3x4-transposed\012tol 0\012in x float32 3,4 : 3fefc25d bfa13bfd bf56ee88 bf21051a 3f478d07 bff631c0 bf009d46 3feee717 bfa7c86e 3f43cb3b 3f0c3a63 be1bc67f\012arg view str transposed\012out float32 4,3 : 3fefc25d 3f478d07 bfa7c86e 00000000 bff631c0 3f43cb3b 00000000 00000000 3f0c3a63 00000000 00000000 00000000\012case float32/special\012tol 0\012in x float32 3,4 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f\012out float32 3,4 : 40200000 80000000 00000000 7fc00000 00000000 7f800000 40200000 ff800000 00000000 00000000 7fc00000 3a83126f\012case float64/3x4/k0\012tol 0\012in x float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012arg k int 0\012out float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 0000000000000000 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 0000000000000000 0000000000000000 3ff416429f233370 bfea3016878e1240\012case float64/3x4/k1\012tol 0\012in x float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012arg k int 1\012out float64 3,4 : 0000000000000000 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 0000000000000000 0000000000000000 3ff0500f1fa784da 3ffd772991e2c786 0000000000000000 0000000000000000 0000000000000000 bfea3016878e1240\012case float64/3x4/k-1\012tol 0\012in x float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012arg k int -1\012out float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 0000000000000000 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012case float64/3x4/k2\012tol 0\012in x float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012arg k int 2\012out float64 3,4 : 0000000000000000 0000000000000000 bff0eb2815a05676 3fccd86ff4b8c990 0000000000000000 0000000000000000 0000000000000000 3ffd772991e2c786 0000000000000000 0000000000000000 0000000000000000 0000000000000000\012case float64/3x4/k-3\012tol 0\012in x float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012arg k int -3\012out float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012case float64/3x4/k9\012tol 0\012in x float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012arg k int 9\012out float64 3,4 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000\012case float64/3x4/k-9\012tol 0\012in x float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012arg k int -9\012out float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012case float64/2x4x3\012tol 0\012in x float64 2,4,3 : bfff7657f61bbd9a bffdf876dc08ce20 bffcffbc98c2bca6 bfe119460229e274 bffec4e9404cba6e bfd2484c5a7e39c0 bfe7f7b3b6727d90 bff63d87991e00dc 3ffe9684f9d0560c bfdbb633932dc6b0 3ff6079900df8594 bfe882e4d7f86570 3fe6ba731c7548f0 3ffa653662cad94e bf9426f468b86d80 bff033ec2e760e52 3fcc8421e6eb24c0 3fe6e2cf4900846c 3ff624d6867bd8d6 bff149b108c41400 bffa921be07ff0b6 3ff0a1dba23e8eb0 3ff7e79b35ff9672 bff62e1478bced58\012out float64 2,4,3 : bfff7657f61bbd9a bffdf876dc08ce20 bffcffbc98c2bca6 0000000000000000 bffec4e9404cba6e bfd2484c5a7e39c0 0000000000000000 0000000000000000 3ffe9684f9d0560c 0000000000000000 0000000000000000 0000000000000000 3fe6ba731c7548f0 3ffa653662cad94e bf9426f468b86d80 0000000000000000 3fcc8421e6eb24c0 3fe6e2cf4900846c 0000000000000000 0000000000000000 bffa921be07ff0b6 0000000000000000 0000000000000000 0000000000000000\012case float64/2x4x3/k-1\012tol 0\012in x float64 2,4,3 : bfff7657f61bbd9a bffdf876dc08ce20 bffcffbc98c2bca6 bfe119460229e274 bffec4e9404cba6e bfd2484c5a7e39c0 bfe7f7b3b6727d90 bff63d87991e00dc 3ffe9684f9d0560c bfdbb633932dc6b0 3ff6079900df8594 bfe882e4d7f86570 3fe6ba731c7548f0 3ffa653662cad94e bf9426f468b86d80 bff033ec2e760e52 3fcc8421e6eb24c0 3fe6e2cf4900846c 3ff624d6867bd8d6 bff149b108c41400 bffa921be07ff0b6 3ff0a1dba23e8eb0 3ff7e79b35ff9672 bff62e1478bced58\012arg k int -1\012out float64 2,4,3 : bfff7657f61bbd9a bffdf876dc08ce20 bffcffbc98c2bca6 bfe119460229e274 bffec4e9404cba6e bfd2484c5a7e39c0 0000000000000000 bff63d87991e00dc 3ffe9684f9d0560c 0000000000000000 0000000000000000 bfe882e4d7f86570 3fe6ba731c7548f0 3ffa653662cad94e bf9426f468b86d80 bff033ec2e760e52 3fcc8421e6eb24c0 3fe6e2cf4900846c 0000000000000000 bff149b108c41400 bffa921be07ff0b6 0000000000000000 0000000000000000 bff62e1478bced58\012case float64/0x3\012tol 0\012in x float64 0,3 :\012out float64 0,3 :\012case float64/3x4-transposed\012tol 0\012in x float64 3,4 : bfdcd57a7927ac08 bff92e8a189b8efe bff0eb2815a05676 3fccd86ff4b8c990 3ff2b9a631731aa8 3ffb20dbe54691f6 3ff0500f1fa784da 3ffd772991e2c786 bfe2225fb6561f50 3ff21defd0e747e6 3ff416429f233370 bfea3016878e1240\012arg view str transposed\012out float64 4,3 : bfdcd57a7927ac08 3ff2b9a631731aa8 bfe2225fb6561f50 0000000000000000 3ffb20dbe54691f6 3ff21defd0e747e6 0000000000000000 0000000000000000 3ff416429f233370 0000000000000000 0000000000000000 0000000000000000\012case float64/special\012tol 0\012in x float64 3,4 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc\012out float64 3,4 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 0000000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 0000000000000000 7ff8000000000000 3f50624dd2f1a9fc\012"}
;
string_0_sysvq0asl const triuCases_0_tri6rhiyu1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I7081721984351666400_tri6rhiyu1)}
;
