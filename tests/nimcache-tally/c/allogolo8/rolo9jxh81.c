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
LongString_0_sysvq0asl const strlit_0_I16034866619930250132_rolo9jxh81 = {
  .fullLen_0 = IL64(65609), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function roll\012case bool/7/0\012tol 0\012in x bool 7 : 0 0 1 1 1 1 0\012arg shift int 0\012out bool 7 : 0 0 1 1 1 1 0\012case bool/2x3x4/0\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 0\012out bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012case bool/2x3x4/0-axis1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 0\012arg axis int 1\012out bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012case bool/7/1\012tol 0\012in x bool 7 : 0 0 1 1 1 1 0\012arg shift int 1\012out bool 7 : 0 0 0 1 1 1 1\012case bool/2x3x4/1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 1\012out bool 2,3,4 : 1 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1\012case bool/2x3x4/1-axis1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 1\012arg axis int 1\012out bool 2,3,4 : 0 0 1 0 0 1 1 1 1 1 0 1 0 1 1 1 1 1 1 1 0 0 1 0\012case bool/7/3\012tol 0\012in x bool 7 : 0 0 1 1 1 1 0\012arg shift int 3\012out bool 7 : 1 1 0 0 0 1 1\012case bool/2x3x4/3\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 3\012out bool 2,3,4 : 1 1 1 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0\012case bool/2x3x4/3-axis1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 3\012arg axis int 1\012out bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012case bool/7/-1\012tol 0\012in x bool 7 : 0 0 1 1 1 1 0\012arg shift int -1\012out bool 7 : 0 1 1 1 1 0 0\012case bool/2x3x4/-1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int -1\012out bool 2,3,4 : 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1 0\012case bool/2x3x4/-1-axis1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int -1\012arg axis int 1\012out bool 2,3,4 : 1 1 0 1 0 0 1 0 0 1 1 1 0 0 1 0 0 1 1 1 1 1 1 1\012case bool/7/-9\012tol 0\012in x bool 7 : 0 0 1 1 1 1 0\012arg shift int -9\012out bool 7 : 1 1 1 1 0 0 0\012case bool/2x3x4/-9\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int -9\012out bool 2,3,4 : 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1 0 1 1 1 1 1 0 1 0\012case bool/2x3x4/-9-axis1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int -9\012arg axis int 1\012out bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012case bool/7/7\012tol 0\012in x bool 7 : 0 0 1 1 1 1 0\012arg shift int 7\012out bool 7 : 0 0 1 1 1 1 0\012case bool/2x3x4/7\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 7\012out bool 2,3,4 : 0 1 0 0 1 1 1 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0\012case bool/2x3x4/7-axis1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 7\012arg axis int 1\012out bool 2,3,4 : 0 0 1 0 0 1 1 1 1 1 0 1 0 1 1 1 1 1 1 1 0 0 1 0\012case bool/7/100\012tol 0\012in x bool 7 : 0 0 1 1 1 1 0\012arg shift int 100\012out bool 7 : 1 0 0 0 1 1 1\012case bool/2x3x4/100\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 100\012out bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0\012case bool/2x3x4/100-axis1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 100\012arg axis int 1\012out bool 2,3,4 : 0 0 1 0 0 1 1 1 1 1 0 1 0 1 1 1 1 1 1 1 0 0 1 0\012case bool/2x3x4/(1,2)-axes(0,2)\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift ints 1,2\012arg axis ints 0,2\012out bool 2,3,4 : 1 1 1 1 1 0 0 0 1 1 0 1 1 1 0 1 0 1 1 1 1 0 0 0\012case bool/2x3x4/(1,-1)-axes(-1,-2)\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift ints 1,-1\012arg axis ints -1,-2\012out bool 2,3,4 : 1 1 1 0 0 0 0 1 1 0 1 1 0 0 0 1 1 0 1 1 1 1 1 1\012case bool/2x3x4/1-axes(0,1)\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift int 1\012arg axis ints 0,1\012out bool 2,3,4 : 0 1 1 1 1 1 1 1 0 0 1 0 0 0 1 0 0 1 1 1 1 1 0 1\012case bool/2x3x4/(1,1)-axes(2,2)\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift ints 1,1\012arg axis ints 2,2\012out bool 2,3,4 : 1 1 0 1 0 1 1 1 1 0 0 0 1 1 1 1 1 0 0 0 1 1 0 1\012case bool/2x3x4/(1,2,3)-axes(0,1,2)\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg shift ints 1,2,3\012arg axis ints 0,1,2\012out bool 2,3,4 : 0 1 0 0 1 1 1 0 1 1 1 1 1 0 1 1 0 1 0 0 1 1 1 0\012case bool/2x0x4/1\012tol 0\012in x bool 2,0,4 :\012arg shift int 1\012out bool 2,0,4 :\012case bool/2x0x4/1-axis1\012tol 0\012in x bool 2,0,4 :\012arg shift int 1\012arg axis int 1\012out bool 2,0,4 :\012case bool/transposed\012tol 0\012in x bool 3,4 : 0 1 1 1 1 1 0 1 0 0 1 0\012arg view str transposed\012arg shift int 1\012arg axis int 0\012out bool 4,3 : 1 1 0 0 1 0 1 1 0 1 0 1\012case bool/transposed-all\012tol 0\012in x bool 3,4 : 0 1 1 1 1 1 0 1 0 0 1 0\012arg view str transposed\012arg shift int 5\012out bool 4,3 : 0 1 1 1 0 0 1 0 1 1 0 1\012case int8/7/0\012tol 0\012in x int8 7 : 127 -128 10 -39 -20 -20 -50\012arg shift int 0\012out int8 7 : 127 -128 10 -39 -20 -20 -50\012case int8/2x3x4/0\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 0\012out int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012case int8/2x3x4/0-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 0\012arg axis int 1\012out int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012case int8/7/1\012tol 0\012in x int8 7 : 127 -128 10 -39 -20 -20 -50\012arg shift int 1\012out int8 7 : -50 127 -128 10 -39 -20 -20\012case int8/2x3x4/1\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 1\012out int8 2,3,4 : -63 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45\012case int8/2x3x4/1-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 1\012arg axis int 1\012out int8 2,3,4 : -74 40 -85 -83 127 -128 79 -17 -80 -56 -28 67 -72 -82 -45 -63 62 66 -33 58 22 -72 7 13\012case int8/7/3\012tol 0\012in x int8 7 : 127 -128 10 -39 -20 -20 -50\012arg shift int 3\012out int8 7 : -20 -20 -50 127 -128 10 -39\012case int8/2x3x4/3\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 3\012out int8 2,3,4 : -82 -45 -63 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72\012case int8/2x3x4/3-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 3\012arg axis int 1\012out int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012case int8/7/-1\012tol 0\012in x int8 7 : 127 -128 10 -39 -20 -20 -50\012arg shift int -1\012out int8 7 : -128 10 -39 -20 -20 -50 127\012case int8/2x3x4/-1\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int -1\012out int8 2,3,4 : -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63 127\012case int8/2x3x4/-1-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int -1\012arg axis int 1\012out int8 2,3,4 : -80 -56 -28 67 -74 40 -85 -83 127 -128 79 -17 22 -72 7 13 -72 -82 -45 -63 62 66 -33 58\012case int8/7/-9\012tol 0\012in x int8 7 : 127 -128 10 -39 -20 -20 -50\012arg shift int -9\012out int8 7 : 10 -39 -20 -20 -50 127 -128\012case int8/2x3x4/-9\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int -9\012out int8 2,3,4 : 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63 127 -128 79 -17 -80 -56 -28 67 -74\012case int8/2x3x4/-9-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int -9\012arg axis int 1\012out int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012case int8/7/7\012tol 0\012in x int8 7 : 127 -128 10 -39 -20 -20 -50\012arg shift int 7\012out int8 7 : 127 -128 10 -39 -20 -20 -50\012case int8/2x3x4/7\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 7\012out int8 2,3,4 : -72 7 13 -72 -82 -45 -63 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22\012case int8/2x3x4/7-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 7\012arg axis int 1\012out int8 2,3,4 : -74 40 -85 -83 127 -128 79 -17 -80 -56 -28 67 -72 -82 -45 -63 62 66 -33 58 22 -72 7 13\012case int8/7/100\012tol 0\012in x int8 7 : 127 -128 10 -39 -20 -20 -50\012arg shift int 100\012out int8 7 : -20 -50 127 -128 10 -39 -20\012case int8/2x3x4/100\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 100\012out int8 2,3,4 : -72 -82 -45 -63 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13\012case int8/2x3x4/100-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 100\012arg axis int 1\012out int8 2,3,4 : -74 40 -85 -83 127 -128 79 -17 -80 -56 -28 67 -72 -82 -45 -63 62 66 -33 58 22 -72 7 13\012case int8/2x3x4/(1,2)-axes(0,2)\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift ints 1,2\012arg axis ints 0,2\012out int8 2,3,4 : -33 58 62 66 7 13 22 -72 -45 -63 -72 -82 79 -17 127 -128 -28 67 -80 -56 -85 -83 -74 40\012case int8/2x3x4/(1,-1)-axes(-1,-2)\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift ints 1,-1\012arg axis ints -1,-2\012out int8 2,3,4 : 67 -80 -56 -28 -83 -74 40 -85 -17 127 -128 79 13 22 -72 7 -63 -72 -82 -45 58 62 66 -33\012case int8/2x3x4/1-axes(0,1)\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift int 1\012arg axis ints 0,1\012out int8 2,3,4 : -72 -82 -45 -63 62 66 -33 58 22 -72 7 13 -74 40 -85 -83 127 -128 79 -17 -80 -56 -28 67\012case int8/2x3x4/(1,1)-axes(2,2)\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift ints 1,1\012arg axis ints 2,2\012out int8 2,3,4 : 79 -17 127 -128 -28 67 -80 -56 -85 -83 -74 40 -33 58 62 66 7 13 22 -72 -45 -63 -72 -82\012case int8/2x3x4/(1,2,3)-axes(0,1,2)\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg shift ints 1,2,3\012arg axis ints 0,1,2\012out int8 2,3,4 : -72 7 13 22 -82 -45 -63 -72 66 -33 58 62 -56 -28 67 -80 40 -85 -83 -74 -128 79 -17 127\012case int8/2x0x4/1\012tol 0\012in x int8 2,0,4 :\012arg shift int 1\012out int8 2,0,4 :\012case int8/2x0x4/1-axis1\012tol 0\012in x int8 2,0,4 :\012arg shift int 1\012arg axis int 1\012out int8 2,0,4 :\012case int8/transposed\012tol 0\012in x int8 3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83\012arg view str transposed\012arg shift int 1\012arg axis int 0\012out int8 4,3 : -17 67 -83 127 -80 -74 -128 -56 40 79 -28 -85\012case int8/transposed-all\012tol 0\012in x int8 3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83\012arg view str transposed\012arg shift int 5\012out int8 4,3 : -28 -85 -17 67 -83 127 -80 -74 -128 -56 40 79\012case int64/7/0\012tol 0\012in x int64 7 : 9223372036854775807 -9223372036854775808 -18 -95 -78 -58 -20\012arg shift int 0\012out int64 7 : 9223372036854775807 -9223372036854775808 -18 -95 -78 -58 -20\012case int64/2x3x4/0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 0\012out int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012case int64/2x3x4/0-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 0\012arg axis int 1\012out int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012case int64/7/1\012tol 0\012in x int64 7 : 9223372036854775807 -9223372036854775808 -18 -95 -78 -58 -20\012arg shift int 1\012out int64 7 : -20 9223372036854775807 -9223372036854775808 -18 -95 -78 -58\012case int64/2x3x4/1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 1\012out int64 2,3,4 : 68 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13\012case int64/2x3x4/1-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 1\012arg axis int 1\012out int64 2,3,4 : 40 -96 74 65 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 -27 18 -13 68 -68 -7 -77 -16 10 -10 -34 61\012case int64/7/3\012tol 0\012in x int64 7 : 9223372036854775807 -9223372036854775808 -18 -95 -78 -58 -20\012arg shift int 3\012out int64 7 : -78 -58 -20 9223372036854775807 -9223372036854775808 -18 -95\012case int64/2x3x4/3\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 3\012out int64 2,3,4 : 18 -13 68 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27\012case int64/2x3x4/3-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 3\012arg axis int 1\012out int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012case int64/7/-1\012tol 0\012in x int64 7 : 9223372036854775807 -9223372036854775808 -18 -95 -78 -58 -20\012arg shift int -1\012out int64 7 : -9223372036854775808 -18 -95 -78 -58 -20 9223372036854775807\012case int64/2x3x4/-1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int -1\012out int64 2,3,4 : -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68 9223372036854775807\012case int64/2x3x4/-1-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int -1\012arg axis int 1\012out int64 2,3,4 : -81 38 -35 29 40 -96 74 65 9223372036854775807 -9223372036854775808 -55 86 10 -10 -34 61 -27 18 -13 68 -68 -7 -77 -16\012case int64/7/-9\012tol 0\012in x int64 7 : 9223372036854775807 -9223372036854775808 -18 -95 -78 -58 -20\012arg shift int -9\012out int64 7 : -18 -95 -78 -58 -20 9223372036854775807 -9223372036854775808\012case int64/2x3x4/-9\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int -9\012out int64 2,3,4 : -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40\012case int64/2x3x4/-9-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int -9\012arg axis int 1\012out int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012case int64/7/7\012tol 0\012in x int64 7 : 9223372036854775807 -9223372036854775808 -18 -95 -78 -58 -20\012arg shift int 7\012out int64 7 : 9223372036854775807 -9223372036854775808 -18 -95 -78 -58 -20\012case int64/2x3x4/7\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 7\012out int64 2,3,4 : -10 -34 61 -27 18 -13 68 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10\012case int64/2x3x4/7-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 7\012arg axis int 1\012out int64 2,3,4 : 40 -96 74 65 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 -27 18 -13 68 -68 -7 -77 -16 10 -10 -34 61\012case int64/7/100\012tol 0\012in x int64 7 : 9223372036854775807 -9223372036854775808 -18 -95 -78 -58 -20\012arg shift int 100\012out int64 7 : -58 -20 9223372036854775807 -9223372036854775808 -18 -95 -78\012case int64/2x3x4/100\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 100\012out int64 2,3,4 : -27 18 -13 68 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61\012case int64/2x3x4/100-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 100\012arg axis int 1\012out int64 2,3,4 : 40 -96 74 65 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 -27 18 -13 68 -68 -7 -77 -16 10 -10 -34 61\012case int64/2x3x4/(1,2)-axes(0,2)\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift ints 1,2\012arg axis ints 0,2\012out int64 2,3,4 : -77 -16 -68 -7 -34 61 10 -10 -13 68 -27 18 -55 86 9223372036854775807 -9223372036854775808 -35 29 -81 38 74 65 40 -96\012case int64/2x3x4/(1,-1)-axes(-1,-2)\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift ints 1,-1\012arg axis ints -1,-2\012out int64 2,3,4 : 29 -81 38 -35 65 40 -96 74 86 9223372036854775807 -9223372036854775808 -55 61 10 -10 -34 68 -27 18 -13 -16 -68 -7 -77\012case int64/2x3x4/1-axes(0,1)\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift int 1\012arg axis ints 0,1\012out int64 2,3,4 : -27 18 -13 68 -68 -7 -77 -16 10 -10 -34 61 40 -96 74 65 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29\012case int64/2x3x4/(1,1)-axes(2,2)\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift ints 1,1\012arg axis ints 2,2\012out int64 2,3,4 : -55 86 9223372036854775807 -9223372036854775808 -35 29 -81 38 74 65 40 -96 -77 -16 -68 -7 -34 61 10 -10 -13 68 -27 18\012case int64/2x3x4/(1,2,3)-axes(0,1,2)\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg shift ints 1,2,3\012arg axis ints 0,1,2\012out int64 2,3,4 : -10 -34 61 10 18 -13 68 -27 -7 -77 -16 -68 38 -35 29 -81 -96 74 65 40 -9223372036854775808 -55 86 9223372036854775807\012case int64/2x0x4/1\012tol 0\012in x int64 2,0,4 :\012arg shift int 1\012out int64 2,0,4 :\012case int64/2x0x4/1-axis1\012tol 0\012in x int64 2,0,4 :\012arg shift int 1\012arg axis int 1\012out int64 2,0,4 :\012case int64/transposed\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65\012arg view str transposed\012arg shift int 1\012arg axis int 0\012out int64 4,3 : 86 29 65 9223372036854775807 -81 40 -9223372036854775808 38 -96 -55 -35 74\012case int64/transposed-all\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65\012arg view str transposed\012arg shift int 5\012out int64 4,3 : -35 74 86 29 65 9223372036854775807 -81 40 -9223372036854775808 38 -96 -55\012case uint8/7/0\012tol 0\012in x uint8 7 : 255 0 54 61 47 60 3\012arg shift int 0\012out uint8 7 : 255 0 54 61 47 60 3\012case uint8/2x3x4/0\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 0\012out uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012case uint8/2x3x4/0-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 0\012arg axis int 1\012out uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012case uint8/7/1\012tol 0\012in x uint8 7 : 255 0 54 61 47 60 3\012arg shift int 1\012out uint8 7 : 3 255 0 54 61 47 60\012case uint8/2x3x4/1\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 1\012out uint8 2,3,4 : 27 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28\012case uint8/2x3x4/1-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 1\012arg axis int 1\012out uint8 2,3,4 : 86 47 84 30 255 0 58 49 82 61 32 35 67 34 28 27 61 54 51 42 36 40 16 92\012case uint8/7/3\012tol 0\012in x uint8 7 : 255 0 54 61 47 60 3\012arg shift int 3\012out uint8 7 : 47 60 3 255 0 54 61\012case uint8/2x3x4/3\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 3\012out uint8 2,3,4 : 34 28 27 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67\012case uint8/2x3x4/3-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 3\012arg axis int 1\012out uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012case uint8/7/-1\012tol 0\012in x uint8 7 : 255 0 54 61 47 60 3\012arg shift int -1\012out uint8 7 : 0 54 61 47 60 3 255\012case uint8/2x3x4/-1\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int -1\012out uint8 2,3,4 : 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27 255\012case uint8/2x3x4/-1-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int -1\012arg axis int 1\012out uint8 2,3,4 : 82 61 32 35 86 47 84 30 255 0 58 49 36 40 16 92 67 34 28 27 61 54 51 42\012case uint8/7/-9\012tol 0\012in x uint8 7 : 255 0 54 61 47 60 3\012arg shift int -9\012out uint8 7 : 54 61 47 60 3 255 0\012case uint8/2x3x4/-9\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int -9\012out uint8 2,3,4 : 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27 255 0 58 49 82 61 32 35 86\012case uint8/2x3x4/-9-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int -9\012arg axis int 1\012out uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012case uint8/7/7\012tol 0\012in x uint8 7 : 255 0 54 61 47 60 3\012arg shift int 7\012out uint8 7 : 255 0 54 61 47 60 3\012case uint8/2x3x4/7\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 7\012out uint8 2,3,4 : 40 16 92 67 34 28 27 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36\012case uint8/2x3x4/7-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 7\012arg axis int 1\012out uint8 2,3,4 : 86 47 84 30 255 0 58 49 82 61 32 35 67 34 28 27 61 54 51 42 36 40 16 92\012case uint8/7/100\012tol 0\012in x uint8 7 : 255 0 54 61 47 60 3\012arg shift int 100\012out uint8 7 : 60 3 255 0 54 61 47\012case uint8/2x3x4/100\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 100\012out uint8 2,3,4 : 67 34 28 27 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92\012case uint8/2x3x4/100-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 100\012arg axis int 1\012out uint8 2,3,4 : 86 47 84 30 255 0 58 49 82 61 32 35 67 34 28 27 61 54 51 42 36 40 16 92\012case uint8/2x3x4/(1,2)-axes(0,2)\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift ints 1,2\012arg axis ints 0,2\012out uint8 2,3,4 : 51 42 61 54 16 92 36 40 28 27 67 34 58 49 255 0 32 35 82 61 84 30 86 47\012case uint8/2x3x4/(1,-1)-axes(-1,-2)\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift ints 1,-1\012arg axis ints -1,-2\012out uint8 2,3,4 : 35 82 61 32 30 86 47 84 49 255 0 58 92 36 40 16 27 67 34 28 42 61 54 51\012case uint8/2x3x4/1-axes(0,1)\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift int 1\012arg axis ints 0,1\012out uint8 2,3,4 : 67 34 28 27 61 54 51 42 36 40 16 92 86 47 84 30 255 0 58 49 82 61 32 35\012case uint8/2x3x4/(1,1)-axes(2,2)\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift ints 1,1\012arg axis ints 2,2\012out uint8 2,3,4 : 58 49 255 0 32 35 82 61 84 30 86 47 51 42 61 54 16 92 36 40 28 27 67 34\012case uint8/2x3x4/(1,2,3)-axes(0,1,2)\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg shift ints 1,2,3\012arg axis ints 0,1,2\012out uint8 2,3,4 : 40 16 92 36 34 28 27 67 54 51 42 61 61 32 35 82 47 84 30 86 0 58 49 255\012case uint8/2x0x4/1\012tol 0\012in x uint8 2,0,4 :\012arg shift int 1\012out uint8 2,0,4 :\012case uint8/2x0x4/1-axis1\012tol 0\012in x uint8 2,0,4 :\012arg shift int 1\012arg axis int 1\012out uint8 2,0,4 :\012case uint8/transposed\012tol 0\012in x uint8 3,4 : 255 0 58 49 82 61 32 35 86 47 84 30\012arg view str transposed\012arg shift int 1\012arg axis int 0\012out uint8 4,3 : 49 35 30 255 82 86 0 61 47 58 32 84\012case uint8/transposed-all\012tol 0\012in x uint8 3,4 : 255 0 58 49 82 61 32 35 86 47 84 30\012arg view str transposed\012arg shift int 5\012out uint8 4,3 : 32 84 49 35 30 255 82 86 0 61 47 58\012case uint64/7/0\012tol 0\012in x uint64 7 : 18446744073709551615 0 65 59 24 18 27\012arg shift int 0\012out uint64 7 : 18446744073709551615 0 65 59 24 18 27\012case uint64/2x3x4/0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 0\012out uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012case uint64/2x3x4/0-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 0\012arg axis int 1\012out uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012case uint64/7/1\012tol 0\012in x uint64 7 : 18446744073709551615 0 65 59 24 18 27\012arg shift int 1\012out uint64 7 : 27 18446744073709551615 0 65 59 24 18\012case uint64/2x3x4/1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 1\012out uint64 2,3,4 : 93 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66\012case uint64/2x3x4/1-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 1\012arg axis int 1\012out uint64 2,3,4 : 25 58 47 74 18446744073709551615 0 40 62 17 81 84 16 15 37 66 93 15 37 85 70 17 65 25 65\012case uint64/7/3\012tol 0\012in x uint64 7 : 18446744073709551615 0 65 59 24 18 27\012arg shift int 3\012out uint64 7 : 24 18 27 18446744073709551615 0 65 59\012case uint64/2x3x4/3\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 3\012out uint64 2,3,4 : 37 66 93 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15\012case uint64/2x3x4/3-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 3\012arg axis int 1\012out uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012case uint64/7/-1\012tol 0\012in x uint64 7 : 18446744073709551615 0 65 59 24 18 27\012arg shift int -1\012out uint64 7 : 0 65 59 24 18 27 18446744073709551615\012case uint64/2x3x4/-1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int -1\012out uint64 2,3,4 : 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93 18446744073709551615\012case uint64/2x3x4/-1-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int -1\012arg axis int 1\012out uint64 2,3,4 : 17 81 84 16 25 58 47 74 18446744073709551615 0 40 62 17 65 25 65 15 37 66 93 15 37 85 70\012case uint64/7/-9\012tol 0\012in x uint64 7 : 18446744073709551615 0 65 59 24 18 27\012arg shift int -9\012out uint64 7 : 65 59 24 18 27 18446744073709551615 0\012case uint64/2x3x4/-9\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int -9\012out uint64 2,3,4 : 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93 18446744073709551615 0 40 62 17 81 84 16 25\012case uint64/2x3x4/-9-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int -9\012arg axis int 1\012out uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012case uint64/7/7\012tol 0\012in x uint64 7 : 18446744073709551615 0 65 59 24 18 27\012arg shift int 7\012out uint64 7 : 18446744073709551615 0 65 59 24 18 27\012case uint64/2x3x4/7\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 7\012out uint64 2,3,4 : 65 25 65 15 37 66 93 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17\012case uint64/2x3x4/7-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 7\012arg axis int 1\012out uint64 2,3,4 : 25 58 47 74 18446744073709551615 0 40 62 17 81 84 16 15 37 66 93 15 37 85 70 17 65 25 65\012case uint64/7/100\012tol 0\012in x uint64 7 : 18446744073709551615 0 65 59 24 18 27\012arg shift int 100\012out uint64 7 : 18 27 18446744073709551615 0 65 59 24\012case uint64/2x3x4/100\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 100\012out uint64 2,3,4 : 15 37 66 93 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65\012case uint64/2x3x4/100-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 100\012arg axis int 1\012out uint64 2,3,4 : 25 58 47 74 18446744073709551615 0 40 62 17 81 84 16 15 37 66 93 15 37 85 70 17 65 25 65\012case uint64/2x3x4/(1,2)-axes(0,2)\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift ints 1,2\012arg axis ints 0,2\012out uint64 2,3,4 : 85 70 15 37 25 65 17 65 66 93 15 37 40 62 18446744073709551615 0 84 16 17 81 47 74 25 58\012case uint64/2x3x4/(1,-1)-axes(-1,-2)\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift ints 1,-1\012arg axis ints -1,-2\012out uint64 2,3,4 : 16 17 81 84 74 25 58 47 62 18446744073709551615 0 40 65 17 65 25 93 15 37 66 70 15 37 85\012case uint64/2x3x4/1-axes(0,1)\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift int 1\012arg axis ints 0,1\012out uint64 2,3,4 : 15 37 66 93 15 37 85 70 17 65 25 65 25 58 47 74 18446744073709551615 0 40 62 17 81 84 16\012case uint64/2x3x4/(1,1)-axes(2,2)\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift ints 1,1\012arg axis ints 2,2\012out uint64 2,3,4 : 40 62 18446744073709551615 0 84 16 17 81 47 74 25 58 85 70 15 37 25 65 17 65 66 93 15 37\012case uint64/2x3x4/(1,2,3)-axes(0,1,2)\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg shift ints 1,2,3\012arg axis ints 0,1,2\012out uint64 2,3,4 : 65 25 65 17 37 66 93 15 37 85 70 15 81 84 16 17 58 47 74 25 0 40 62 18446744073709551615\012case uint64/2x0x4/1\012tol 0\012in x uint64 2,0,4 :\012arg shift int 1\012out uint64 2,0,4 :\012case uint64/2x0x4/1-axis1\012tol 0\012in x uint64 2,0,4 :\012arg shift int 1\012arg axis int 1\012out uint64 2,0,4 :\012case uint64/transposed\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74\012arg view str transposed\012arg shift int 1\012arg axis int 0\012out uint64 4,3 : 62 16 74 18446744073709551615 17 25 0 81 58 40 84 47\012case uint64/transposed-all\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74\012arg view str transposed\012arg shift int 5\012out uint64 4,3 : 84 47 62 16 74 18446744073709551615 17 25 0 81 58 40\012case float32/7/0\012tol 0\012in x float32 7 : be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227\012arg shift int 0\012out float32 7 : be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227\012case float32/2x3x4/0\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 0\012out float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012case float32/2x3x4/0-axis1\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 0\012arg axis int 1\012out float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012case float32/7/1\012tol 0\012in x float32 7 : be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227\012arg shift int 1\012out float32 7 : bfb34227 be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863\012case float32/2x3x4/1\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 1\012out float32 2,3,4 : 3e1bf922 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677\012case float32/2x3x4/1-axis1\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 1\012arg axis int 1\012out float32 2,3,4 : 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fbc6619 3f5a874d bf177677 3e1bf922 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13\012case float32/7/3\012tol 0\012in x float32 7 : be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227\012arg shift int 3\012out float32 7 : bfb2f3ab bdbdd863 bfb34227 be7a596a befe0280 be6403ea 3fc09a87\012case float32/2x3x4/3\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 3\012out float32 2,3,4 : 3f5a874d bf177677 3e1bf922 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619\012case float32/2x3x4/3-axis1\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 3\012arg axis int 1\012out float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012case float32/7/-1\012tol 0\012in x float32 7 : be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227\012arg shift int -1\012out float32 7 : befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227 be7a596a\012case float32/2x3x4/-1\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int -1\012out float32 2,3,4 : 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922 bfee45f1\012case float32/2x3x4/-1-axis1\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int -1\012arg axis int 1\012out float32 2,3,4 : 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 bfee45f1 3fe16c29 bfabeec8 3f5d3abe bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922 3fcf8265 3ff122b8 3e4c81ed 3f7c1848\012case float32/7/-9\012tol 0\012in x float32 7 : be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227\012arg shift int -9\012out float32 7 : be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227 be7a596a befe0280\012case float32/2x3x4/-9\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int -9\012out float32 2,3,4 : bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d\012case float32/2x3x4/-9-axis1\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int -9\012arg axis int 1\012out float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012case float32/7/7\012tol 0\012in x float32 7 : be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227\012arg shift int 7\012out float32 7 : be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227\012case float32/2x3x4/7\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 7\012out float32 2,3,4 : bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337\012case float32/2x3x4/7-axis1\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 7\012arg axis int 1\012out float32 2,3,4 : 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fbc6619 3f5a874d bf177677 3e1bf922 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13\012case float32/7/100\012tol 0\012in x float32 7 : be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab bdbdd863 bfb34227\012arg shift int 100\012out float32 7 : bdbdd863 bfb34227 be7a596a befe0280 be6403ea 3fc09a87 bfb2f3ab\012case float32/2x3x4/100\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 100\012out float32 2,3,4 : 3fbc6619 3f5a874d bf177677 3e1bf922 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13\012case float32/2x3x4/100-axis1\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 100\012arg axis int 1\012out float32 2,3,4 : 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fbc6619 3f5a874d bf177677 3e1bf922 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13\012case float32/2x3x4/(1,2)-axes(0,2)\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift ints 1,2\012arg axis ints 0,2\012out float32 2,3,4 : 3e4c81ed 3f7c1848 3fcf8265 3ff122b8 3e9b78e9 3fa67d13 bfb2a337 bd8dd1d8 bf177677 3e1bf922 3fbc6619 3f5a874d bfabeec8 3f5d3abe bfee45f1 3fe16c29 3fa3bc0f bf3e8369 3ffc2459 bfc80744 3f3c6325 bfbe9ff9 3fd3af9d bf7cf8ca\012case float32/2x3x4/(1,-1)-axes(-1,-2)\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift ints 1,-1\012arg axis ints -1,-2\012out float32 2,3,4 : bf3e8369 3ffc2459 bfc80744 3fa3bc0f bfbe9ff9 3fd3af9d bf7cf8ca 3f3c6325 3f5d3abe bfee45f1 3fe16c29 bfabeec8 3fa67d13 bfb2a337 bd8dd1d8 3e9b78e9 3e1bf922 3fbc6619 3f5a874d bf177677 3f7c1848 3fcf8265 3ff122b8 3e4c81ed\012case float32/2x3x4/1-axes(0,1)\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift int 1\012arg axis ints 0,1\012out float32 2,3,4 : 3fbc6619 3f5a874d bf177677 3e1bf922 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369\012case float32/2x3x4/(1,1)-axes(2,2)\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift ints 1,1\012arg axis ints 2,2\012out float32 2,3,4 : bfabeec8 3f5d3abe bfee45f1 3fe16c29 3fa3bc0f bf3e8369 3ffc2459 bfc80744 3f3c6325 bfbe9ff9 3fd3af9d bf7cf8ca 3e4c81ed 3f7c1848 3fcf8265 3ff122b8 3e9b78e9 3fa67d13 bfb2a337 bd8dd1d8 bf177677 3e1bf922 3fbc6619 3f5a874d\012case float32/2x3x4/(1,2,3)-axes(0,1,2)\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg shift ints 1,2,3\012arg axis ints 0,1,2\012out float32 2,3,4 : bd8dd1d8 3e9b78e9 3fa67d13 bfb2a337 3f5a874d bf177677 3e1bf922 3fbc6619 3ff122b8 3e4c81ed 3f7c1848 3fcf8265 bfc80744 3fa3bc0f bf3e8369 3ffc2459 bf7cf8ca 3f3c6325 bfbe9ff9 3fd3af9d 3fe16c29 bfabeec8 3f5d3abe bfee45f1\012case float32/2x0x4/1\012tol 0\012in x float32 2,0,4 :\012arg shift int 1\012out float32 2,0,4 :\012case float32/2x0x4/1-axis1\012tol 0\012in x float32 2,0,4 :\012arg shift int 1\012arg axis int 1\012out float32 2,0,4 :\012case float32/transposed\012tol 0\012in x float32 3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9\012arg view str transposed\012arg shift int 1\012arg axis int 0\012out float32 4,3 : 3f5d3abe bf3e8369 bfbe9ff9 bfee45f1 3ffc2459 3fd3af9d 3fe16c29 bfc80744 bf7cf8ca bfabeec8 3fa3bc0f 3f3c6325\012case float32/transposed-all\012tol 0\012in x float32 3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9\012arg view str transposed\012arg shift int 5\012out float32 4,3 : 3fa3bc0f 3f3c6325 3f5d3abe bf3e8369 bfbe9ff9 bfee45f1 3ffc2459 3fd3af9d 3fe16c29 bfc80744 bf7cf8ca bfabeec8\012case float64/7/0\012tol 0\012in x float64 7 : bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8\012arg shift int 0\012out float64 7 : bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8\012case float64/2x3x4/0\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 0\012out float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012case float64/2x3x4/0-axis1\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 0\012arg axis int 1\012out float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012case float64/7/1\012tol 0\012in x float64 7 : bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8\012arg shift int 1\012out float64 7 : bfef3c15360b31d8 bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8\012case float64/2x3x4/1\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 1\012out float64 2,3,4 : bfff6e1ceef152f8 bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980\012case float64/2x3x4/1-axis1\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 1\012arg axis int 1\012out float64 2,3,4 : bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590\012case float64/7/3\012tol 0\012in x float64 7 : bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8\012arg shift int 3\012out float64 7 : 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8 bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc\012case float64/2x3x4/3\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 3\012out float64 2,3,4 : bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328\012case float64/2x3x4/3-axis1\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 3\012arg axis int 1\012out float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012case float64/7/-1\012tol 0\012in x float64 7 : bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8\012arg shift int -1\012out float64 7 : bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8 bfead8fdb53196d0\012case float64/2x3x4/-1\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int -1\012out float64 2,3,4 : bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bfc45e2f394cb170\012case float64/2x3x4/-1-axis1\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int -1\012arg axis int 1\012out float64 2,3,4 : bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8\012case float64/7/-9\012tol 0\012in x float64 7 : bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8\012arg shift int -9\012out float64 7 : 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8 bfead8fdb53196d0 bfed9b6e0ab42c48\012case float64/2x3x4/-9\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int -9\012out float64 2,3,4 : bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa\012case float64/2x3x4/-9-axis1\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int -9\012arg axis int 1\012out float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012case float64/7/7\012tol 0\012in x float64 7 : bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8\012arg shift int 7\012out float64 7 : bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8\012case float64/2x3x4/7\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 7\012out float64 2,3,4 : bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648\012case float64/2x3x4/7-axis1\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 7\012arg axis int 1\012out float64 2,3,4 : bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590\012case float64/7/100\012tol 0\012in x float64 7 : bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0 3fee8a6d8bae30f8 bfef3c15360b31d8\012arg shift int 100\012out float64 7 : 3fee8a6d8bae30f8 bfef3c15360b31d8 bfead8fdb53196d0 bfed9b6e0ab42c48 3ffb8b2e3cf71570 3fea55932a7647bc 3feb59d73ad1a8d0\012case float64/2x3x4/100\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 100\012out float64 2,3,4 : bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590\012case float64/2x3x4/100-axis1\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 100\012arg axis int 1\012out float64 2,3,4 : bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590\012case float64/2x3x4/(1,2)-axes(0,2)\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift ints 1,2\012arg axis ints 0,2\012out float64 2,3,4 : bff602b1998f6e3e bfd9ada99aec2eb8 bff2e23c7b399302 bfd8759603c31b20 bff592360b11e006 3fcfeb2b29344590 3ff148b5c08bb648 bfe0ee474bb6dfc4 3fd73773c7f91980 bfff6e1ceef152f8 bfd61e82cff66328 bfe2f81452ed0dbc bfebeb39f254ac0c 3fe1b152d219bd58 bfc45e2f394cb170 bfe5db3c48d95ab4 3ff2000a1f6a3808 3ff5219c29e0e986 bfee9919a836ce94 bfef27f8206ccdac 3fdf11e575d30ef0 bff5035259a682fa bff2b3374a67bdfa bfedfbf4d82d72b4\012case float64/2x3x4/(1,-1)-axes(-1,-2)\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift ints 1,-1\012arg axis ints -1,-2\012out float64 2,3,4 : 3ff5219c29e0e986 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 bff5035259a682fa bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 3fe1b152d219bd58 bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fcfeb2b29344590 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 bfff6e1ceef152f8 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfd9ada99aec2eb8 bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e\012case float64/2x3x4/1-axes(0,1)\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift int 1\012arg axis ints 0,1\012out float64 2,3,4 : bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986\012case float64/2x3x4/(1,1)-axes(2,2)\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift ints 1,1\012arg axis ints 2,2\012out float64 2,3,4 : bfebeb39f254ac0c 3fe1b152d219bd58 bfc45e2f394cb170 bfe5db3c48d95ab4 3ff2000a1f6a3808 3ff5219c29e0e986 bfee9919a836ce94 bfef27f8206ccdac 3fdf11e575d30ef0 bff5035259a682fa bff2b3374a67bdfa bfedfbf4d82d72b4 bff602b1998f6e3e bfd9ada99aec2eb8 bff2e23c7b399302 bfd8759603c31b20 bff592360b11e006 3fcfeb2b29344590 3ff148b5c08bb648 bfe0ee474bb6dfc4 3fd73773c7f91980 bfff6e1ceef152f8 bfd61e82cff66328 bfe2f81452ed0dbc\012case float64/2x3x4/(1,2,3)-axes(0,1,2)\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg shift ints 1,2,3\012arg axis ints 0,1,2\012out float64 2,3,4 : bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 3ff148b5c08bb648 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bfd61e82cff66328 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 bff2e23c7b399302 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bfee9919a836ce94 bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2b3374a67bdfa bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfc45e2f394cb170\012case float64/2x0x4/1\012tol 0\012in x float64 2,0,4 :\012arg shift int 1\012out float64 2,0,4 :\012case float64/2x0x4/1-axis1\012tol 0\012in x float64 2,0,4 :\012arg shift int 1\012arg axis int 1\012out float64 2,0,4 :\012case float64/transposed\012tol 0\012in x float64 3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa\012arg view str transposed\012arg shift int 1\012arg axis int 0\012out float64 4,3 : 3fe1b152d219bd58 3ff5219c29e0e986 bff5035259a682fa bfc45e2f394cb170 bfee9919a836ce94 bff2b3374a67bdfa bfe5db3c48d95ab4 bfef27f8206ccdac bfedfbf4d82d72b4 bfebeb39f254ac0c 3ff2000a1f6a3808 3fdf11e575d30ef0\012case float64/transposed-all\012tol 0\012in x float64 3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa\012arg view str transposed\012arg shift int 5\012out float64 4,3 : 3ff2000a1f6a3808 3fdf11e575d30ef0 3fe1b152d219bd58 3ff5219c29e0e986 bff5035259a682fa bfc45e2f394cb170 bfee9919a836ce94 bff2b3374a67bdfa bfe5db3c48d95ab4 bfef27f8206ccdac bfedfbf4d82d72b4 bfebeb39f254ac0c\012"}
;
string_0_sysvq0asl const rollCases_0_rolo9jxh81 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I16034866619930250132_rolo9jxh81)}
;
