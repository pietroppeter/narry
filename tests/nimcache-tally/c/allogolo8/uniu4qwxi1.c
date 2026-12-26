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
LongString_0_sysvq0asl const strlit_0_I11523185382364359501_uniu4qwxi1 = {
  .fullLen_0 = IL64(40029), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function unique_all\012case bool/special/values\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012arg part str values\012out bool 2 : 0 1\012case bool/special/indices\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012arg part str indices\012out int64 2 : 1 0\012case bool/special/inverse_indices\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012arg part str inverse_indices\012out int64 6 : 1 0 0 1 1 0\012case bool/special/counts\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012arg part str counts\012out int64 2 : 3 3\012case bool/few-3x10/values\012tol 0\012in x bool 3,10 : 1 0 1 0 1 0 0 0 1 1 0 1 0 1 1 0 1 0 1 1 1 1 1 1 1 0 1 0 1 0\012arg part str values\012out bool 2 : 0 1\012case bool/few-3x10/indices\012tol 0\012in x bool 3,10 : 1 0 1 0 1 0 0 0 1 1 0 1 0 1 1 0 1 0 1 1 1 1 1 1 1 0 1 0 1 0\012arg part str indices\012out int64 2 : 1 0\012case bool/few-3x10/inverse_indices\012tol 0\012in x bool 3,10 : 1 0 1 0 1 0 0 0 1 1 0 1 0 1 1 0 1 0 1 1 1 1 1 1 1 0 1 0 1 0\012arg part str inverse_indices\012out int64 3,10 : 1 0 1 0 1 0 0 0 1 1 0 1 0 1 1 0 1 0 1 1 1 1 1 1 1 0 1 0 1 0\012case bool/few-3x10/counts\012tol 0\012in x bool 3,10 : 1 0 1 0 1 0 0 0 1 1 0 1 0 1 1 0 1 0 1 1 1 1 1 1 1 0 1 0 1 0\012arg part str counts\012out int64 2 : 12 18\012case bool/wide/values\012tol 0\012in x bool 40 : 1 0 1 1 1 0 0 0 1 1 1 1 1 0 0 0 1 0 0 0 0 1 0 1 0 0 0 1 1 1 1 0 0 0 1 0 0 1 1 1\012arg part str values\012out bool 2 : 0 1\012case bool/wide/indices\012tol 0\012in x bool 40 : 1 0 1 1 1 0 0 0 1 1 1 1 1 0 0 0 1 0 0 0 0 1 0 1 0 0 0 1 1 1 1 0 0 0 1 0 0 1 1 1\012arg part str indices\012out int64 2 : 1 0\012case bool/wide/inverse_indices\012tol 0\012in x bool 40 : 1 0 1 1 1 0 0 0 1 1 1 1 1 0 0 0 1 0 0 0 0 1 0 1 0 0 0 1 1 1 1 0 0 0 1 0 0 1 1 1\012arg part str inverse_indices\012out int64 40 : 1 0 1 1 1 0 0 0 1 1 1 1 1 0 0 0 1 0 0 0 0 1 0 1 0 0 0 1 1 1 1 0 0 0 1 0 0 1 1 1\012case bool/wide/counts\012tol 0\012in x bool 40 : 1 0 1 1 1 0 0 0 1 1 1 1 1 0 0 0 1 0 0 0 0 1 0 1 0 0 0 1 1 1 1 0 0 0 1 0 0 1 1 1\012arg part str counts\012out int64 2 : 20 20\012case bool/one/values\012tol 0\012in x bool 1 : 1\012arg part str values\012out bool 1 : 1\012case bool/one/indices\012tol 0\012in x bool 1 : 1\012arg part str indices\012out int64 1 : 0\012case bool/one/inverse_indices\012tol 0\012in x bool 1 : 1\012arg part str inverse_indices\012out int64 1 : 0\012case bool/one/counts\012tol 0\012in x bool 1 : 1\012arg part str counts\012out int64 1 : 1\012case bool/empty/values\012tol 0\012in x bool 0 :\012arg part str values\012out bool 0 :\012case bool/empty/indices\012tol 0\012in x bool 0 :\012arg part str indices\012out int64 0 :\012case bool/empty/inverse_indices\012tol 0\012in x bool 0 :\012arg part str inverse_indices\012out int64 0 :\012case bool/empty/counts\012tol 0\012in x bool 0 :\012arg part str counts\012out int64 0 :\012case bool/scalar/values\012tol 0\012in x bool - : 1\012arg part str values\012out bool 1 : 1\012case bool/scalar/indices\012tol 0\012in x bool - : 1\012arg part str indices\012out int64 1 : 0\012case bool/scalar/inverse_indices\012tol 0\012in x bool - : 1\012arg part str inverse_indices\012out int64 - : 0\012case bool/scalar/counts\012tol 0\012in x bool - : 1\012arg part str counts\012out int64 1 : 1\012case bool/2x0/values\012tol 0\012in x bool 2,0 :\012arg part str values\012out bool 0 :\012case bool/2x0/indices\012tol 0\012in x bool 2,0 :\012arg part str indices\012out int64 0 :\012case bool/2x0/inverse_indices\012tol 0\012in x bool 2,0 :\012arg part str inverse_indices\012out int64 2,0 :\012case bool/2x0/counts\012tol 0\012in x bool 2,0 :\012arg part str counts\012out int64 0 :\012case bool/same/values\012tol 0\012in x bool 2,2 : 1 1 1 1\012arg part str values\012out bool 1 : 1\012case bool/same/indices\012tol 0\012in x bool 2,2 : 1 1 1 1\012arg part str indices\012out int64 1 : 0\012case bool/same/inverse_indices\012tol 0\012in x bool 2,2 : 1 1 1 1\012arg part str inverse_indices\012out int64 2,2 : 0 0 0 0\012case bool/same/counts\012tol 0\012in x bool 2,2 : 1 1 1 1\012arg part str counts\012out int64 1 : 4\012case int8/special/values\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012arg part str values\012out int8 6 : -128 0 1 2 3 127\012case int8/special/indices\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012arg part str indices\012out int64 6 : 5 1 3 7 0 2\012case int8/special/inverse_indices\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012arg part str inverse_indices\012out int64 12 : 4 1 5 2 4 0 1 3 5 2 3 4\012case int8/special/counts\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012arg part str counts\012out int64 6 : 1 2 2 2 3 2\012case int8/few-3x10/values\012tol 0\012in x int8 3,10 : 0 2 3 2 0 1 -128 1 2 127 3 3 1 3 0 3 0 1 127 127 2 127 1 0 2 2 0 0 1 127\012arg part str values\012out int8 6 : -128 0 1 2 3 127\012case int8/few-3x10/indices\012tol 0\012in x int8 3,10 : 0 2 3 2 0 1 -128 1 2 127 3 3 1 3 0 3 0 1 127 127 2 127 1 0 2 2 0 0 1 127\012arg part str indices\012out int64 6 : 6 0 5 1 2 9\012case int8/few-3x10/inverse_indices\012tol 0\012in x int8 3,10 : 0 2 3 2 0 1 -128 1 2 127 3 3 1 3 0 3 0 1 127 127 2 127 1 0 2 2 0 0 1 127\012arg part str inverse_indices\012out int64 3,10 : 1 3 4 3 1 2 0 2 3 5 4 4 2 4 1 4 1 2 5 5 3 5 2 1 3 3 1 1 2 5\012case int8/few-3x10/counts\012tol 0\012in x int8 3,10 : 0 2 3 2 0 1 -128 1 2 127 3 3 1 3 0 3 0 1 127 127 2 127 1 0 2 2 0 0 1 127\012arg part str counts\012out int64 6 : 1 7 6 6 5 5\012case int8/wide/values\012tol 0\012in x int8 40 : 127 -128 -9 75 -98 -71 -4 -22 17 -64 -53 76 44 -66 -95 64 -60 50 69 -77 -9 -22 39 1 35 -49 -41 -96 54 32 -92 64 -86 64 61 97 -66 63 -6 12\012arg part str values\012out int8 35 : -128 -98 -96 -95 -92 -86 -77 -71 -66 -64 -60 -53 -49 -41 -22 -9 -6 -4 1 12 17 32 35 39 44 50 54 61 63 64 69 75 76 97 127\012case int8/wide/indices\012tol 0\012in x int8 40 : 127 -128 -9 75 -98 -71 -4 -22 17 -64 -53 76 44 -66 -95 64 -60 50 69 -77 -9 -22 39 1 35 -49 -41 -96 54 32 -92 64 -86 64 61 97 -66 63 -6 12\012arg part str indices\012out int64 35 : 1 4 27 14 30 32 19 5 13 9 16 10 25 26 7 2 38 6 23 39 8 29 24 22 12 17 28 34 37 15 18 3 11 35 0\012case int8/wide/inverse_indices\012tol 0\012in x int8 40 : 127 -128 -9 75 -98 -71 -4 -22 17 -64 -53 76 44 -66 -95 64 -60 50 69 -77 -9 -22 39 1 35 -49 -41 -96 54 32 -92 64 -86 64 61 97 -66 63 -6 12\012arg part str inverse_indices\012out int64 40 : 34 0 15 31 1 7 17 14 20 9 11 32 24 8 3 29 10 25 30 6 15 14 23 18 22 12 13 2 26 21 4 29 5 29 27 33 8 28 16 19\012case int8/wide/counts\012tol 0\012in x int8 40 : 127 -128 -9 75 -98 -71 -4 -22 17 -64 -53 76 44 -66 -95 64 -60 50 69 -77 -9 -22 39 1 35 -49 -41 -96 54 32 -92 64 -86 64 61 97 -66 63 -6 12\012arg part str counts\012out int64 35 : 1 1 1 1 1 1 1 1 2 1 1 1 1 1 2 2 1 1 1 1 1 1 1 1 1 1 1 1 1 3 1 1 1 1 1\012case int8/one/values\012tol 0\012in x int8 1 : 3\012arg part str values\012out int8 1 : 3\012case int8/one/indices\012tol 0\012in x int8 1 : 3\012arg part str indices\012out int64 1 : 0\012case int8/one/inverse_indices\012tol 0\012in x int8 1 : 3\012arg part str inverse_indices\012out int64 1 : 0\012case int8/one/counts\012tol 0\012in x int8 1 : 3\012arg part str counts\012out int64 1 : 1\012case int8/empty/values\012tol 0\012in x int8 0 :\012arg part str values\012out int8 0 :\012case int8/empty/indices\012tol 0\012in x int8 0 :\012arg part str indices\012out int64 0 :\012case int8/empty/inverse_indices\012tol 0\012in x int8 0 :\012arg part str inverse_indices\012out int64 0 :\012case int8/empty/counts\012tol 0\012in x int8 0 :\012arg part str counts\012out int64 0 :\012case int8/scalar/values\012tol 0\012in x int8 - : 3\012arg part str values\012out int8 1 : 3\012case int8/scalar/indices\012tol 0\012in x int8 - : 3\012arg part str indices\012out int64 1 : 0\012case int8/scalar/inverse_indices\012tol 0\012in x int8 - : 3\012arg part str inverse_indices\012out int64 - : 0\012case int8/scalar/counts\012tol 0\012in x int8 - : 3\012arg part str counts\012out int64 1 : 1\012case int8/2x0/values\012tol 0\012in x int8 2,0 :\012arg part str values\012out int8 0 :\012case int8/2x0/indices\012tol 0\012in x int8 2,0 :\012arg part str indices\012out int64 0 :\012case int8/2x0/inverse_indices\012tol 0\012in x int8 2,0 :\012arg part str inverse_indices\012out int64 2,0 :\012case int8/2x0/counts\012tol 0\012in x int8 2,0 :\012arg part str counts\012out int64 0 :\012case int8/same/values\012tol 0\012in x int8 2,2 : 1 1 1 1\012arg part str values\012out int8 1 : 1\012case int8/same/indices\012tol 0\012in x int8 2,2 : 1 1 1 1\012arg part str indices\012out int64 1 : 0\012case int8/same/inverse_indices\012tol 0\012in x int8 2,2 : 1 1 1 1\012arg part str inverse_indices\012out int64 2,2 : 0 0 0 0\012case int8/same/counts\012tol 0\012in x int8 2,2 : 1 1 1 1\012arg part str counts\012out int64 1 : 4\012case int64/special/values\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012arg part str values\012out int64 6 : -9223372036854775808 0 1 2 3 9223372036854775807\012case int64/special/indices\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012arg part str indices\012out int64 6 : 5 1 3 7 0 2\012case int64/special/inverse_indices\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012arg part str inverse_indices\012out int64 12 : 4 1 5 2 4 0 1 3 5 2 3 4\012case int64/special/counts\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012arg part str counts\012out int64 6 : 1 2 2 2 3 2\012case int64/few-3x10/values\012tol 0\012in x int64 3,10 : 3 3 2 3 -9223372036854775808 0 3 2 -9223372036854775808 9223372036854775807 1 3 1 1 3 9223372036854775807 -9223372036854775808 -9223372036854775808 3 -9223372036854775808 1 3 3 2 9223372036854775807 2 2 3 0 9223372036854775807\012arg part str values\012out int64 6 : -9223372036854775808 0 1 2 3 9223372036854775807\012case int64/few-3x10/indices\012tol 0\012in x int64 3,10 : 3 3 2 3 -9223372036854775808 0 3 2 -9223372036854775808 9223372036854775807 1 3 1 1 3 9223372036854775807 -9223372036854775808 -9223372036854775808 3 -9223372036854775808 1 3 3 2 9223372036854775807 2 2 3 0 9223372036854775807\012arg part str indices\012out int64 6 : 4 5 10 2 0 9\012case int64/few-3x10/inverse_indices\012tol 0\012in x int64 3,10 : 3 3 2 3 -9223372036854775808 0 3 2 -9223372036854775808 9223372036854775807 1 3 1 1 3 9223372036854775807 -9223372036854775808 -9223372036854775808 3 -9223372036854775808 1 3 3 2 9223372036854775807 2 2 3 0 9223372036854775807\012arg part str inverse_indices\012out int64 3,10 : 4 4 3 4 0 1 4 3 0 5 2 4 2 2 4 5 0 0 4 0 2 4 4 3 5 3 3 4 1 5\012case int64/few-3x10/counts\012tol 0\012in x int64 3,10 : 3 3 2 3 -9223372036854775808 0 3 2 -9223372036854775808 9223372036854775807 1 3 1 1 3 9223372036854775807 -9223372036854775808 -9223372036854775808 3 -9223372036854775808 1 3 3 2 9223372036854775807 2 2 3 0 9223372036854775807\012arg part str counts\012out int64 6 : 5 2 4 5 10 4\012case int64/wide/values\012tol 0\012in x int64 40 : 9223372036854775807 -9223372036854775808 -97 42 -66 -37 58 -68 77 -58 -71 84 50 35 45 -62 -69 62 75 -5 88 13 31 -1 73 -65 4 10 -23 90 -73 -55 12 -19 -49 68 42 -75 90 -89\012arg part str values\012out int64 38 : -9223372036854775808 -97 -89 -75 -73 -71 -69 -68 -66 -65 -62 -58 -55 -49 -37 -23 -19 -5 -1 4 10 12 13 31 35 42 45 50 58 62 68 73 75 77 84 88 90 9223372036854775807\012case int64/wide/indices\012tol 0\012in x int64 40 : 9223372036854775807 -9223372036854775808 -97 42 -66 -37 58 -68 77 -58 -71 84 50 35 45 -62 -69 62 75 -5 88 13 31 -1 73 -65 4 10 -23 90 -73 -55 12 -19 -49 68 42 -75 90 -89\012arg part str indices\012out int64 38 : 1 2 39 37 30 10 16 7 4 25 15 9 31 34 5 28 33 19 23 26 27 32 21 22 13 3 14 12 6 17 35 24 18 8 11 20 29 0\012case int64/wide/inverse_indices\012tol 0\012in x int64 40 : 9223372036854775807 -9223372036854775808 -97 42 -66 -37 58 -68 77 -58 -71 84 50 35 45 -62 -69 62 75 -5 88 13 31 -1 73 -65 4 10 -23 90 -73 -55 12 -19 -49 68 42 -75 90 -89\012arg part str inverse_indices\012out int64 40 : 37 0 1 25 8 14 28 7 33 11 5 34 27 24 26 10 6 29 32 17 35 22 23 18 31 9 19 20 15 36 4 12 21 16 13 30 25 3 36 2\012case int64/wide/counts\012tol 0\012in x int64 40 : 9223372036854775807 -9223372036854775808 -97 42 -66 -37 58 -68 77 -58 -71 84 50 35 45 -62 -69 62 75 -5 88 13 31 -1 73 -65 4 10 -23 90 -73 -55 12 -19 -49 68 42 -75 90 -89\012arg part str counts\012out int64 38 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 1 1 1 1 1 1 1 1 1 1 2 1\012case int64/one/values\012tol 0\012in x int64 1 : 3\012arg part str values\012out int64 1 : 3\012case int64/one/indices\012tol 0\012in x int64 1 : 3\012arg part str indices\012out int64 1 : 0\012case int64/one/inverse_indices\012tol 0\012in x int64 1 : 3\012arg part str inverse_indices\012out int64 1 : 0\012case int64/one/counts\012tol 0\012in x int64 1 : 3\012arg part str counts\012out int64 1 : 1\012case int64/empty/values\012tol 0\012in x int64 0 :\012arg part str values\012out int64 0 :\012case int64/empty/indices\012tol 0\012in x int64 0 :\012arg part str indices\012out int64 0 :\012case int64/empty/inverse_indices\012tol 0\012in x int64 0 :\012arg part str inverse_indices\012out int64 0 :\012case int64/empty/counts\012tol 0\012in x int64 0 :\012arg part str counts\012out int64 0 :\012case int64/scalar/values\012tol 0\012in x int64 - : 3\012arg part str values\012out int64 1 : 3\012case int64/scalar/indices\012tol 0\012in x int64 - : 3\012arg part str indices\012out int64 1 : 0\012case int64/scalar/inverse_indices\012tol 0\012in x int64 - : 3\012arg part str inverse_indices\012out int64 - : 0\012case int64/scalar/counts\012tol 0\012in x int64 - : 3\012arg part str counts\012out int64 1 : 1\012case int64/2x0/values\012tol 0\012in x int64 2,0 :\012arg part str values\012out int64 0 :\012case int64/2x0/indices\012tol 0\012in x int64 2,0 :\012arg part str indices\012out int64 0 :\012case int64/2x0/inverse_indices\012tol 0\012in x int64 2,0 :\012arg part str inverse_indices\012out int64 2,0 :\012case int64/2x0/counts\012tol 0\012in x int64 2,0 :\012arg part str counts\012out int64 0 :\012case int64/same/values\012tol 0\012in x int64 2,2 : 1 1 1 1\012arg part str values\012out int64 1 : 1\012case int64/same/indices\012tol 0\012in x int64 2,2 : 1 1 1 1\012arg part str indices\012out int64 1 : 0\012case int64/same/inverse_indices\012tol 0\012in x int64 2,2 : 1 1 1 1\012arg part str inverse_indices\012out int64 2,2 : 0 0 0 0\012case int64/same/counts\012tol 0\012in x int64 2,2 : 1 1 1 1\012arg part str counts\012out int64 1 : 4\012case uint8/special/values\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012arg part str values\012out uint8 5 : 0 1 2 3 255\012case uint8/special/indices\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012arg part str indices\012out int64 5 : 1 3 7 0 2\012case uint8/special/inverse_indices\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012arg part str inverse_indices\012out int64 12 : 3 0 4 1 3 0 0 2 4 1 2 3\012case uint8/special/counts\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012arg part str counts\012out int64 5 : 3 2 2 3 2\012case uint8/few-3x10/values\012tol 0\012in x uint8 3,10 : 0 2 1 255 0 0 0 3 2 255 3 3 2 0 1 3 3 0 255 255 2 0 2 2 2 3 255 255 255 1\012arg part str values\012out uint8 5 : 0 1 2 3 255\012case uint8/few-3x10/indices\012tol 0\012in x uint8 3,10 : 0 2 1 255 0 0 0 3 2 255 3 3 2 0 1 3 3 0 255 255 2 0 2 2 2 3 255 255 255 1\012arg part str indices\012out int64 5 : 0 2 1 7 3\012case uint8/few-3x10/inverse_indices\012tol 0\012in x uint8 3,10 : 0 2 1 255 0 0 0 3 2 255 3 3 2 0 1 3 3 0 255 255 2 0 2 2 2 3 255 255 255 1\012arg part str inverse_indices\012out int64 3,10 : 0 2 1 4 0 0 0 3 2 4 3 3 2 0 1 3 3 0 4 4 2 0 2 2 2 3 4 4 4 1\012case uint8/few-3x10/counts\012tol 0\012in x uint8 3,10 : 0 2 1 255 0 0 0 3 2 255 3 3 2 0 1 3 3 0 255 255 2 0 2 2 2 3 255 255 255 1\012arg part str counts\012out int64 5 : 7 3 7 6 7\012case uint8/wide/values\012tol 0\012in x uint8 40 : 255 0 100 86 44 89 21 27 94 25 31 66 43 61 87 24 91 53 83 29 76 83 30 12 25 68 53 64 9 64 26 91 9 66 95 67 29 34 61 56\012arg part str values\012out uint8 31 : 0 9 12 21 24 25 26 27 29 30 31 34 43 44 53 56 61 64 66 67 68 76 83 86 87 89 91 94 95 100 255\012case uint8/wide/indices\012tol 0\012in x uint8 40 : 255 0 100 86 44 89 21 27 94 25 31 66 43 61 87 24 91 53 83 29 76 83 30 12 25 68 53 64 9 64 26 91 9 66 95 67 29 34 61 56\012arg part str indices\012out int64 31 : 1 28 23 6 15 9 30 7 19 22 10 37 12 4 17 39 13 27 11 35 25 20 18 3 14 5 16 8 34 2 0\012case uint8/wide/inverse_indices\012tol 0\012in x uint8 40 : 255 0 100 86 44 89 21 27 94 25 31 66 43 61 87 24 91 53 83 29 76 83 30 12 25 68 53 64 9 64 26 91 9 66 95 67 29 34 61 56\012arg part str inverse_indices\012out int64 40 : 30 0 29 23 13 25 3 7 27 5 10 18 12 16 24 4 26 14 22 8 21 22 9 2 5 20 14 17 1 17 6 26 1 18 28 19 8 11 16 15\012case uint8/wide/counts\012tol 0\012in x uint8 40 : 255 0 100 86 44 89 21 27 94 25 31 66 43 61 87 24 91 53 83 29 76 83 30 12 25 68 53 64 9 64 26 91 9 66 95 67 29 34 61 56\012arg part str counts\012out int64 31 : 1 2 1 1 1 2 1 1 2 1 1 1 1 1 2 1 2 2 2 1 1 1 2 1 1 1 2 1 1 1 1\012case uint8/one/values\012tol 0\012in x uint8 1 : 3\012arg part str values\012out uint8 1 : 3\012case uint8/one/indices\012tol 0\012in x uint8 1 : 3\012arg part str indices\012out int64 1 : 0\012case uint8/one/inverse_indices\012tol 0\012in x uint8 1 : 3\012arg part str inverse_indices\012out int64 1 : 0\012case uint8/one/counts\012tol 0\012in x uint8 1 : 3\012arg part str counts\012out int64 1 : 1\012case uint8/empty/values\012tol 0\012in x uint8 0 :\012arg part str values\012out uint8 0 :\012case uint8/empty/indices\012tol 0\012in x uint8 0 :\012arg part str indices\012out int64 0 :\012case uint8/empty/inverse_indices\012tol 0\012in x uint8 0 :\012arg part str inverse_indices\012out int64 0 :\012case uint8/empty/counts\012tol 0\012in x uint8 0 :\012arg part str counts\012out int64 0 :\012case uint8/scalar/values\012tol 0\012in x uint8 - : 3\012arg part str values\012out uint8 1 : 3\012case uint8/scalar/indices\012tol 0\012in x uint8 - : 3\012arg part str indices\012out int64 1 : 0\012case uint8/scalar/inverse_indices\012tol 0\012in x uint8 - : 3\012arg part str inverse_indices\012out int64 - : 0\012case uint8/scalar/counts\012tol 0\012in x uint8 - : 3\012arg part str counts\012out int64 1 : 1\012case uint8/2x0/values\012tol 0\012in x uint8 2,0 :\012arg part str values\012out uint8 0 :\012case uint8/2x0/indices\012tol 0\012in x uint8 2,0 :\012arg part str indices\012out int64 0 :\012case uint8/2x0/inverse_indices\012tol 0\012in x uint8 2,0 :\012arg part str inverse_indices\012out int64 2,0 :\012case uint8/2x0/counts\012tol 0\012in x uint8 2,0 :\012arg part str counts\012out int64 0 :\012case uint8/same/values\012tol 0\012in x uint8 2,2 : 1 1 1 1\012arg part str values\012out uint8 1 : 1\012case uint8/same/indices\012tol 0\012in x uint8 2,2 : 1 1 1 1\012arg part str indices\012out int64 1 : 0\012case uint8/same/inverse_indices\012tol 0\012in x uint8 2,2 : 1 1 1 1\012arg part str inverse_indices\012out int64 2,2 : 0 0 0 0\012case uint8/same/counts\012tol 0\012in x uint8 2,2 : 1 1 1 1\012arg part str counts\012out int64 1 : 4\012case uint64/special/values\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012arg part str values\012out uint64 5 : 0 1 2 3 18446744073709551615\012case uint64/special/indices\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012arg part str indices\012out int64 5 : 1 3 7 0 2\012case uint64/special/inverse_indices\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012arg part str inverse_indices\012out int64 12 : 3 0 4 1 3 0 0 2 4 1 2 3\012case uint64/special/counts\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012arg part str counts\012out int64 5 : 3 2 2 3 2\012case uint64/few-3x10/values\012tol 0\012in x uint64 3,10 : 1 3 0 2 0 3 0 3 2 18446744073709551615 1 18446744073709551615 3 3 18446744073709551615 2 3 2 18446744073709551615 0 0 0 2 2 2 0 1 1 0 2\012arg part str values\012out uint64 5 : 0 1 2 3 18446744073709551615\012case uint64/few-3x10/indices\012tol 0\012in x uint64 3,10 : 1 3 0 2 0 3 0 3 2 18446744073709551615 1 18446744073709551615 3 3 18446744073709551615 2 3 2 18446744073709551615 0 0 0 2 2 2 0 1 1 0 2\012arg part str indices\012out int64 5 : 2 0 3 1 9\012case uint64/few-3x10/inverse_indices\012tol 0\012in x uint64 3,10 : 1 3 0 2 0 3 0 3 2 18446744073709551615 1 18446744073709551615 3 3 18446744073709551615 2 3 2 18446744073709551615 0 0 0 2 2 2 0 1 1 0 2\012arg part str inverse_indices\012out int64 3,10 : 1 3 0 2 0 3 0 3 2 4 1 4 3 3 4 2 3 2 4 0 0 0 2 2 2 0 1 1 0 2\012case uint64/few-3x10/counts\012tol 0\012in x uint64 3,10 : 1 3 0 2 0 3 0 3 2 18446744073709551615 1 18446744073709551615 3 3 18446744073709551615 2 3 2 18446744073709551615 0 0 0 2 2 2 0 1 1 0 2\012arg part str counts\012out int64 5 : 8 4 8 6 4\012case uint64/wide/values\012tol 0\012in x uint64 40 : 18446744073709551615 0 79 59 90 100 43 10 27 30 36 87 21 31 58 61 74 46 55 14 57 57 63 25 71 41 71 87 62 2 100 60 89 2 75 98 57 95 68 40\012arg part str values\012out uint64 34 : 0 2 10 14 21 25 27 30 31 36 40 41 43 46 55 57 58 59 60 61 62 63 68 71 74 75 79 87 89 90 95 98 100 18446744073709551615\012case uint64/wide/indices\012tol 0\012in x uint64 40 : 18446744073709551615 0 79 59 90 100 43 10 27 30 36 87 21 31 58 61 74 46 55 14 57 57 63 25 71 41 71 87 62 2 100 60 89 2 75 98 57 95 68 40\012arg part str indices\012out int64 34 : 1 29 7 19 12 23 8 9 13 10 39 25 6 17 18 20 14 3 31 15 28 22 38 24 16 34 2 11 32 4 37 35 5 0\012case uint64/wide/inverse_indices\012tol 0\012in x uint64 40 : 18446744073709551615 0 79 59 90 100 43 10 27 30 36 87 21 31 58 61 74 46 55 14 57 57 63 25 71 41 71 87 62 2 100 60 89 2 75 98 57 95 68 40\012arg part str inverse_indices\012out int64 40 : 33 0 26 17 29 32 12 2 6 7 9 27 4 8 16 19 24 13 14 3 15 15 21 5 23 11 23 27 20 1 32 18 28 1 25 31 15 30 22 10\012case uint64/wide/counts\012tol 0\012in x uint64 40 : 18446744073709551615 0 79 59 90 100 43 10 27 30 36 87 21 31 58 61 74 46 55 14 57 57 63 25 71 41 71 87 62 2 100 60 89 2 75 98 57 95 68 40\012arg part str counts\012out int64 34 : 1 2 1 1 1 1 1 1 1 1 1 1 1 1 1 3 1 1 1 1 1 1 1 2 1 1 1 2 1 1 1 1 2 1\012case uint64/one/values\012tol 0\012in x uint64 1 : 3\012arg part str values\012out uint64 1 : 3\012case uint64/one/indices\012tol 0\012in x uint64 1 : 3\012arg part str indices\012out int64 1 : 0\012case uint64/one/inverse_indices\012tol 0\012in x uint64 1 : 3\012arg part str inverse_indices\012out int64 1 : 0\012case uint64/one/counts\012tol 0\012in x uint64 1 : 3\012arg part str counts\012out int64 1 : 1\012case uint64/empty/values\012tol 0\012in x uint64 0 :\012arg part str values\012out uint64 0 :\012case uint64/empty/indices\012tol 0\012in x uint64 0 :\012arg part str indices\012out int64 0 :\012case uint64/empty/inverse_indices\012tol 0\012in x uint64 0 :\012arg part str inverse_indices\012out int64 0 :\012case uint64/empty/counts\012tol 0\012in x uint64 0 :\012arg part str counts\012out int64 0 :\012case uint64/scalar/values\012tol 0\012in x uint64 - : 3\012arg part str values\012out uint64 1 : 3\012case uint64/scalar/indices\012tol 0\012in x uint64 - : 3\012arg part str indices\012out int64 1 : 0\012case uint64/scalar/inverse_indices\012tol 0\012in x uint64 - : 3\012arg part str inverse_indices\012out int64 - : 0\012case uint64/scalar/counts\012tol 0\012in x uint64 - : 3\012arg part str counts\012out int64 1 : 1\012case uint64/2x0/values\012tol 0\012in x uint64 2,0 :\012arg part str values\012out uint64 0 :\012case uint64/2x0/indices\012tol 0\012in x uint64 2,0 :\012arg part str indices\012out int64 0 :\012case uint64/2x0/inverse_indices\012tol 0\012in x uint64 2,0 :\012arg part str inverse_indices\012out int64 2,0 :\012case uint64/2x0/counts\012tol 0\012in x uint64 2,0 :\012arg part str counts\012out int64 0 :\012case uint64/same/values\012tol 0\012in x uint64 2,2 : 1 1 1 1\012arg part str values\012out uint64 1 : 1\012case uint64/same/indices\012tol 0\012in x uint64 2,2 : 1 1 1 1\012arg part str indices\012out int64 1 : 0\012case uint64/same/inverse_indices\012tol 0\012in x uint64 2,2 : 1 1 1 1\012arg part str inverse_indices\012out int64 2,2 : 0 0 0 0\012case uint64/same/counts\012tol 0\012in x uint64 2,2 : 1 1 1 1\012arg part str counts\012out int64 1 : 4\012case float32/special/values\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012arg part str values\012out float32 9 : ff800000 bfc00000 80000000 3a83126f 40200000 40e00000 7f800000 7fc00000 7fc00000\012case float32/special/indices\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012arg part str indices\012out int64 9 : 7 4 1 11 0 13 5 3 10\012case float32/special/inverse_indices\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012arg part str inverse_indices\012out int64 14 : 4 2 2 7 1 6 4 0 2 2 8 3 1 5\012case float32/special/counts\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012arg part str counts\012out int64 9 : 1 2 4 1 2 1 1 1 1\012case float32/few-3x10/values\012tol 0\012in x float32 3,10 : 7fc00000 00000000 80000000 bfc00000 40200000 00000000 80000000 7fc00000 80000000 bfc00000 80000000 7fc00000 7f800000 40200000 80000000 00000000 7fc00000 3a83126f 3a83126f 00000000 40200000 40e00000 40200000 7f800000 bfc00000 00000000 80000000 7fc00000 80000000 7fc00000\012arg part str values\012out float32 12 : bfc00000 00000000 3a83126f 40200000 40e00000 7f800000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000\012case float32/few-3x10/indices\012tol 0\012in x float32 3,10 : 7fc00000 00000000 80000000 bfc00000 40200000 00000000 80000000 7fc00000 80000000 bfc00000 80000000 7fc00000 7f800000 40200000 80000000 00000000 7fc00000 3a83126f 3a83126f 00000000 40200000 40e00000 40200000 7f800000 bfc00000 00000000 80000000 7fc00000 80000000 7fc00000\012arg part str indices\012out int64 12 : 3 1 17 4 21 12 0 7 11 16 27 29\012case float32/few-3x10/inverse_indices\012tol 0\012in x float32 3,10 : 7fc00000 00000000 80000000 bfc00000 40200000 00000000 80000000 7fc00000 80000000 bfc00000 80000000 7fc00000 7f800000 40200000 80000000 00000000 7fc00000 3a83126f 3a83126f 00000000 40200000 40e00000 40200000 7f800000 bfc00000 00000000 80000000 7fc00000 80000000 7fc00000\012arg part str inverse_indices\012out int64 3,10 : 6 1 1 0 3 1 1 7 1 0 1 8 5 3 1 1 9 2 2 1 3 4 3 5 0 1 1 10 1 11\012case float32/few-3x10/counts\012tol 0\012in x float32 3,10 : 7fc00000 00000000 80000000 bfc00000 40200000 00000000 80000000 7fc00000 80000000 bfc00000 80000000 7fc00000 7f800000 40200000 80000000 00000000 7fc00000 3a83126f 3a83126f 00000000 40200000 40e00000 40200000 7f800000 bfc00000 00000000 80000000 7fc00000 80000000 7fc00000\012arg part str counts\012out int64 12 : 3 12 2 4 1 2 1 1 1 1 1 1\012case float32/wide/values\012tol 0\012in x float32 40 : 3f2fce61 3dde8c45 3f336a0c be2072cf bfc01a28 bfb100c3 bf821732 bedd485c 3fc464cc 3fa7c998 3ffe638d bfdc4069 3f53c214 be275bb7 be394b1b bf4a70fa 3e8bb6dd bc5742d0 bfd6b0f4 3f477b5c 3f525d99 3ebcf8a1 3e4ffe2c 3fc3cb6a 3f5fcdf6 bf8f9df1 3ed5ee22 3ef9803b be293463 3fa64f47 3fde8319 bff34f2b 3ff570aa 3fa10bd7 bff9ad7d 3ff23d9a 3f72a2dd 3f7f9310 3f0b251f bf92770b\012arg part str values\012out float32 40 : bff9ad7d bff34f2b bfdc4069 bfd6b0f4 bfc01a28 bfb100c3 bf92770b bf8f9df1 bf821732 bf4a70fa bedd485c be394b1b be293463 be275bb7 be2072cf bc5742d0 3dde8c45 3e4ffe2c 3e8bb6dd 3ebcf8a1 3ed5ee22 3ef9803b 3f0b251f 3f2fce61 3f336a0c 3f477b5c 3f525d99 3f53c214 3f5fcdf6 3f72a2dd 3f7f9310 3fa10bd7 3fa64f47 3fa7c998 3fc3cb6a 3fc464cc 3fde8319 3ff23d9a 3ff570aa 3ffe638d\012case float32/wide/indices\012tol 0\012in x float32 40 : 3f2fce61 3dde8c45 3f336a0c be2072cf bfc01a28 bfb100c3 bf821732 bedd485c 3fc464cc 3fa7c998 3ffe638d bfdc4069 3f53c214 be275bb7 be394b1b bf4a70fa 3e8bb6dd bc5742d0 bfd6b0f4 3f477b5c 3f525d99 3ebcf8a1 3e4ffe2c 3fc3cb6a 3f5fcdf6 bf8f9df1 3ed5ee22 3ef9803b be293463 3fa64f47 3fde8319 bff34f2b 3ff570aa 3fa10bd7 bff9ad7d 3ff23d9a 3f72a2dd 3f7f9310 3f0b251f bf92770b\012arg part str indices\012out int64 40 : 34 31 11 18 4 5 39 25 6 15 7 14 28 13 3 17 1 22 16 21 26 27 38 0 2 19 20 12 24 36 37 33 29 9 23 8 30 35 32 10\012case float32/wide/inverse_indices\012tol 0\012in x float32 40 : 3f2fce61 3dde8c45 3f336a0c be2072cf bfc01a28 bfb100c3 bf821732 bedd485c 3fc464cc 3fa7c998 3ffe638d bfdc4069 3f53c214 be275bb7 be394b1b bf4a70fa 3e8bb6dd bc5742d0 bfd6b0f4 3f477b5c 3f525d99 3ebcf8a1 3e4ffe2c 3fc3cb6a 3f5fcdf6 bf8f9df1 3ed5ee22 3ef9803b be293463 3fa64f47 3fde8319 bff34f2b 3ff570aa 3fa10bd7 bff9ad7d 3ff23d9a 3f72a2dd 3f7f9310 3f0b251f bf92770b\012arg part str inverse_indices\012out int64 40 : 23 16 24 14 4 5 8 10 35 33 39 2 27 13 11 9 18 15 3 25 26 19 17 34 28 7 20 21 12 32 36 1 38 31 0 37 29 30 22 6\012case float32/wide/counts\012tol 0\012in x float32 40 : 3f2fce61 3dde8c45 3f336a0c be2072cf bfc01a28 bfb100c3 bf821732 bedd485c 3fc464cc 3fa7c998 3ffe638d bfdc4069 3f53c214 be275bb7 be394b1b bf4a70fa 3e8bb6dd bc5742d0 bfd6b0f4 3f477b5c 3f525d99 3ebcf8a1 3e4ffe2c 3fc3cb6a 3f5fcdf6 bf8f9df1 3ed5ee22 3ef9803b be293463 3fa64f47 3fde8319 bff34f2b 3ff570aa 3fa10bd7 bff9ad7d 3ff23d9a 3f72a2dd 3f7f9310 3f0b251f bf92770b\012arg part str counts\012out int64 40 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float32/one/values\012tol 0\012in x float32 1 : 40200000\012arg part str values\012out float32 1 : 40200000\012case float32/one/indices\012tol 0\012in x float32 1 : 40200000\012arg part str indices\012out int64 1 : 0\012case float32/one/inverse_indices\012tol 0\012in x float32 1 : 40200000\012arg part str inverse_indices\012out int64 1 : 0\012case float32/one/counts\012tol 0\012in x float32 1 : 40200000\012arg part str counts\012out int64 1 : 1\012case float32/empty/values\012tol 0\012in x float32 0 :\012arg part str values\012out float32 0 :\012case float32/empty/indices\012tol 0\012in x float32 0 :\012arg part str indices\012out int64 0 :\012case float32/empty/inverse_indices\012tol 0\012in x float32 0 :\012arg part str inverse_indices\012out int64 0 :\012case float32/empty/counts\012tol 0\012in x float32 0 :\012arg part str counts\012out int64 0 :\012case float32/scalar/values\012tol 0\012in x float32 - : 40200000\012arg part str values\012out float32 1 : 40200000\012case float32/scalar/indices\012tol 0\012in x float32 - : 40200000\012arg part str indices\012out int64 1 : 0\012case float32/scalar/inverse_indices\012tol 0\012in x float32 - : 40200000\012arg part str inverse_indices\012out int64 - : 0\012case float32/scalar/counts\012tol 0\012in x float32 - : 40200000\012arg part str counts\012out int64 1 : 1\012case float32/2x0/values\012tol 0\012in x float32 2,0 :\012arg part str values\012out float32 0 :\012case float32/2x0/indices\012tol 0\012in x float32 2,0 :\012arg part str indices\012out int64 0 :\012case float32/2x0/inverse_indices\012tol 0\012in x float32 2,0 :\012arg part str inverse_indices\012out int64 2,0 :\012case float32/2x0/counts\012tol 0\012in x float32 2,0 :\012arg part str counts\012out int64 0 :\012case float32/same/values\012tol 0\012in x float32 2,2 : 3f800000 3f800000 3f800000 3f800000\012arg part str values\012out float32 1 : 3f800000\012case float32/same/indices\012tol 0\012in x float32 2,2 : 3f800000 3f800000 3f800000 3f800000\012arg part str indices\012out int64 1 : 0\012case float32/same/inverse_indices\012tol 0\012in x float32 2,2 : 3f800000 3f800000 3f800000 3f800000\012arg part str inverse_indices\012out int64 2,2 : 0 0 0 0\012case float32/same/counts\012tol 0\012in x float32 2,2 : 3f800000 3f800000 3f800000 3f800000\012arg part str counts\012out int64 1 : 4\012case float64/special/values\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012arg part str values\012out float64 9 : fff0000000000000 bff8000000000000 8000000000000000 3f50624dd2f1a9fc 4004000000000000 401c000000000000 7ff0000000000000 7ff8000000000000 7ff8000000000000\012case float64/special/indices\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012arg part str indices\012out int64 9 : 7 4 1 11 0 13 5 3 10\012case float64/special/inverse_indices\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012arg part str inverse_indices\012out int64 14 : 4 2 2 7 1 6 4 0 2 2 8 3 1 5\012case float64/special/counts\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012arg part str counts\012out int64 9 : 1 2 4 1 2 1 1 1 1\012case float64/few-3x10/values\012tol 0\012in x float64 3,10 : 0000000000000000 3f50624dd2f1a9fc bff8000000000000 7ff0000000000000 7ff8000000000000 bff8000000000000 bff8000000000000 8000000000000000 bff8000000000000 7ff8000000000000 8000000000000000 bff8000000000000 401c000000000000 4004000000000000 fff0000000000000 7ff8000000000000 3f50624dd2f1a9fc 0000000000000000 bff8000000000000 8000000000000000 4004000000000000 4004000000000000 bff8000000000000 8000000000000000 4004000000000000 7ff8000000000000 8000000000000000 fff0000000000000 4004000000000000 fff0000000000000\012arg part str values\012out float64 11 : fff0000000000000 bff8000000000000 0000000000000000 3f50624dd2f1a9fc 4004000000000000 401c000000000000 7ff0000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000\012case float64/few-3x10/indices\012tol 0\012in x float64 3,10 : 0000000000000000 3f50624dd2f1a9fc bff8000000000000 7ff0000000000000 7ff8000000000000 bff8000000000000 bff8000000000000 8000000000000000 bff8000000000000 7ff8000000000000 8000000000000000 bff8000000000000 401c000000000000 4004000000000000 fff0000000000000 7ff8000000000000 3f50624dd2f1a9fc 0000000000000000 bff8000000000000 8000000000000000 4004000000000000 4004000000000000 bff8000000000000 8000000000000000 4004000000000000 7ff8000000000000 8000000000000000 fff0000000000000 4004000000000000 fff0000000000000\012arg part str indices\012out int64 11 : 14 2 0 1 13 12 3 4 9 15 25\012case float64/few-3x10/inverse_indices\012tol 0\012in x float64 3,10 : 0000000000000000 3f50624dd2f1a9fc bff8000000000000 7ff0000000000000 7ff8000000000000 bff8000000000000 bff8000000000000 8000000000000000 bff8000000000000 7ff8000000000000 8000000000000000 bff8000000000000 401c000000000000 4004000000000000 fff0000000000000 7ff8000000000000 3f50624dd2f1a9fc 0000000000000000 bff8000000000000 8000000000000000 4004000000000000 4004000000000000 bff8000000000000 8000000000000000 4004000000000000 7ff8000000000000 8000000000000000 fff0000000000000 4004000000000000 fff0000000000000\012arg part str inverse_indices\012out int64 3,10 : 2 3 1 6 7 1 1 2 1 8 2 1 5 4 0 9 3 2 1 2 4 4 1 2 4 10 2 0 4 0\012case float64/few-3x10/counts\012tol 0\012in x float64 3,10 : 0000000000000000 3f50624dd2f1a9fc bff8000000000000 7ff0000000000000 7ff8000000000000 bff8000000000000 bff8000000000000 8000000000000000 bff8000000000000 7ff8000000000000 8000000000000000 bff8000000000000 401c000000000000 4004000000000000 fff0000000000000 7ff8000000000000 3f50624dd2f1a9fc 0000000000000000 bff8000000000000 8000000000000000 4004000000000000 4004000000000000 bff8000000000000 8000000000000000 4004000000000000 7ff8000000000000 8000000000000000 fff0000000000000 4004000000000000 fff0000000000000\012arg part str counts\012out int64 11 : 3 7 7 2 5 1 1 1 1 1 1\012case float64/wide/values\012tol 0\012in x float64 40 : 3fee141506361004 bfe447e6f04411dc bfe953568c12a650 3ff3438a4e44a0fa 3fe0123926aae530 3fc55d6c7dc70250 3ff84f8a6a21de92 bffe1fef3b946e76 bff6a579acd0dd14 bffae5c1a3ee16b0 bfef44408eafcc3c bfd5768b3f061630 3f97271e9fed6c80 3fde29789b6006b8 3fef4a94bd39ad00 bfebe6f08cfd9b20 3fb3cb182718c800 3fe2a74348f37d04 3ff84f2c86454f52 bfe884a448358558 bfdb8f2e41f5f5e0 3fc14234a7107b80 bfeeb11dde9eecf8 bff55f8621cfa770 bfe8baf658171804 3fee695aa294938c bff7dd30b1631e2a bff2429a335ad3ac bfc219dc38e1c850 3fe23ef6aa782c94 bfc352ae1a94b240 bff265574d46087c bff6f7c515210452 bff7472794e87914 3fe7f849561c8de4 bffd526b3109db9c bff5c0fcb1e467ce bff5e5760e98cc44 bff9f48b92b70a5c bfed70d499587b5c\012arg part str values\012out float64 40 : bffe1fef3b946e76 bffd526b3109db9c bffae5c1a3ee16b0 bff9f48b92b70a5c bff7dd30b1631e2a bff7472794e87914 bff6f7c515210452 bff6a579acd0dd14 bff5e5760e98cc44 bff5c0fcb1e467ce bff55f8621cfa770 bff265574d46087c bff2429a335ad3ac bfef44408eafcc3c bfeeb11dde9eecf8 bfed70d499587b5c bfebe6f08cfd9b20 bfe953568c12a650 bfe8baf658171804 bfe884a448358558 bfe447e6f04411dc bfdb8f2e41f5f5e0 bfd5768b3f061630 bfc352ae1a94b240 bfc219dc38e1c850 3f97271e9fed6c80 3fb3cb182718c800 3fc14234a7107b80 3fc55d6c7dc70250 3fde29789b6006b8 3fe0123926aae530 3fe23ef6aa782c94 3fe2a74348f37d04 3fe7f849561c8de4 3fee141506361004 3fee695aa294938c 3fef4a94bd39ad00 3ff3438a4e44a0fa 3ff84f2c86454f52 3ff84f8a6a21de92\012case float64/wide/indices\012tol 0\012in x float64 40 : 3fee141506361004 bfe447e6f04411dc bfe953568c12a650 3ff3438a4e44a0fa 3fe0123926aae530 3fc55d6c7dc70250 3ff84f8a6a21de92 bffe1fef3b946e76 bff6a579acd0dd14 bffae5c1a3ee16b0 bfef44408eafcc3c bfd5768b3f061630 3f97271e9fed6c80 3fde29789b6006b8 3fef4a94bd39ad00 bfebe6f08cfd9b20 3fb3cb182718c800 3fe2a74348f37d04 3ff84f2c86454f52 bfe884a448358558 bfdb8f2e41f5f5e0 3fc14234a7107b80 bfeeb11dde9eecf8 bff55f8621cfa770 bfe8baf658171804 3fee695aa294938c bff7dd30b1631e2a bff2429a335ad3ac bfc219dc38e1c850 3fe23ef6aa782c94 bfc352ae1a94b240 bff265574d46087c bff6f7c515210452 bff7472794e87914 3fe7f849561c8de4 bffd526b3109db9c bff5c0fcb1e467ce bff5e5760e98cc44 bff9f48b92b70a5c bfed70d499587b5c\012arg part str indices\012out int64 40 : 7 35 9 38 26 33 32 8 37 36 23 31 27 10 22 39 15 2 24 19 1 20 11 30 28 12 16 21 5 13 4 29 17 34 0 25 14 3 18 6\012case float64/wide/inverse_indices\012tol 0\012in x float64 40 : 3fee141506361004 bfe447e6f04411dc bfe953568c12a650 3ff3438a4e44a0fa 3fe0123926aae530 3fc55d6c7dc70250 3ff84f8a6a21de92 bffe1fef3b946e76 bff6a579acd0dd14 bffae5c1a3ee16b0 bfef44408eafcc3c bfd5768b3f061630 3f97271e9fed6c80 3fde29789b6006b8 3fef4a94bd39ad00 bfebe6f08cfd9b20 3fb3cb182718c800 3fe2a74348f37d04 3ff84f2c86454f52 bfe884a448358558 bfdb8f2e41f5f5e0 3fc14234a7107b80 bfeeb11dde9eecf8 bff55f8621cfa770 bfe8baf658171804 3fee695aa294938c bff7dd30b1631e2a bff2429a335ad3ac bfc219dc38e1c850 3fe23ef6aa782c94 bfc352ae1a94b240 bff265574d46087c bff6f7c515210452 bff7472794e87914 3fe7f849561c8de4 bffd526b3109db9c bff5c0fcb1e467ce bff5e5760e98cc44 bff9f48b92b70a5c bfed70d499587b5c\012arg part str inverse_indices\012out int64 40 : 34 20 17 37 30 28 39 0 7 2 13 22 25 29 36 16 26 32 38 19 21 27 14 10 18 35 4 12 24 31 23 11 6 5 33 1 9 8 3 15\012case float64/wide/counts\012tol 0\012in x float64 40 : 3fee141506361004 bfe447e6f04411dc bfe953568c12a650 3ff3438a4e44a0fa 3fe0123926aae530 3fc55d6c7dc70250 3ff84f8a6a21de92 bffe1fef3b946e76 bff6a579acd0dd14 bffae5c1a3ee16b0 bfef44408eafcc3c bfd5768b3f061630 3f97271e9fed6c80 3fde29789b6006b8 3fef4a94bd39ad00 bfebe6f08cfd9b20 3fb3cb182718c800 3fe2a74348f37d04 3ff84f2c86454f52 bfe884a448358558 bfdb8f2e41f5f5e0 3fc14234a7107b80 bfeeb11dde9eecf8 bff55f8621cfa770 bfe8baf658171804 3fee695aa294938c bff7dd30b1631e2a bff2429a335ad3ac bfc219dc38e1c850 3fe23ef6aa782c94 bfc352ae1a94b240 bff265574d46087c bff6f7c515210452 bff7472794e87914 3fe7f849561c8de4 bffd526b3109db9c bff5c0fcb1e467ce bff5e5760e98cc44 bff9f48b92b70a5c bfed70d499587b5c\012arg part str counts\012out int64 40 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float64/one/values\012tol 0\012in x float64 1 : 4004000000000000\012arg part str values\012out float64 1 : 4004000000000000\012case float64/one/indices\012tol 0\012in x float64 1 : 4004000000000000\012arg part str indices\012out int64 1 : 0\012case float64/one/inverse_indices\012tol 0\012in x float64 1 : 4004000000000000\012arg part str inverse_indices\012out int64 1 : 0\012case float64/one/counts\012tol 0\012in x float64 1 : 4004000000000000\012arg part str counts\012out int64 1 : 1\012case float64/empty/values\012tol 0\012in x float64 0 :\012arg part str values\012out float64 0 :\012case float64/empty/indices\012tol 0\012in x float64 0 :\012arg part str indices\012out int64 0 :\012case float64/empty/inverse_indices\012tol 0\012in x float64 0 :\012arg part str inverse_indices\012out int64 0 :\012case float64/empty/counts\012tol 0\012in x float64 0 :\012arg part str counts\012out int64 0 :\012case float64/scalar/values\012tol 0\012in x float64 - : 4004000000000000\012arg part str values\012out float64 1 : 4004000000000000\012case float64/scalar/indices\012tol 0\012in x float64 - : 4004000000000000\012arg part str indices\012out int64 1 : 0\012case float64/scalar/inverse_indices\012tol 0\012in x float64 - : 4004000000000000\012arg part str inverse_indices\012out int64 - : 0\012case float64/scalar/counts\012tol 0\012in x float64 - : 4004000000000000\012arg part str counts\012out int64 1 : 1\012case float64/2x0/values\012tol 0\012in x float64 2,0 :\012arg part str values\012out float64 0 :\012case float64/2x0/indices\012tol 0\012in x float64 2,0 :\012arg part str indices\012out int64 0 :\012case float64/2x0/inverse_indices\012tol 0\012in x float64 2,0 :\012arg part str inverse_indices\012out int64 2,0 :\012case float64/2x0/counts\012tol 0\012in x float64 2,0 :\012arg part str counts\012out int64 0 :\012case float64/same/values\012tol 0\012in x float64 2,2 : 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012arg part str values\012out float64 1 : 3ff0000000000000\012case float64/same/indices\012tol 0\012in x float64 2,2 : 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012arg part str indices\012out int64 1 : 0\012case float64/same/inverse_indices\012tol 0\012in x float64 2,2 : 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012arg part str inverse_indices\012out int64 2,2 : 0 0 0 0\012case float64/same/counts\012tol 0\012in x float64 2,2 : 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012arg part str counts\012out int64 1 : 4\012"}
;
string_0_sysvq0asl const uniqueAllCases_0_uniu4qwxi1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I11523185382364359501_uniu4qwxi1)}
;
