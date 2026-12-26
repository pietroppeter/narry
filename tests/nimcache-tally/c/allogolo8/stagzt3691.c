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
LongString_0_sysvq0asl const strlit_0_I10830099623800191197_stagzt3691 = {
  .fullLen_0 = IL64(13287), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function stack\012case bool/2x3+2x3-axis0\012tol 0\012in x0 bool 2,3 : 1 0 0 1 1 1\012in x1 bool 2,3 : 1 0 1 1 0 0\012arg axis int 0\012out bool 2,2,3 : 1 0 0 1 1 1 1 0 1 1 0 0\012case bool/2x3+2x3-axis1\012tol 0\012in x0 bool 2,3 : 1 0 0 1 1 1\012in x1 bool 2,3 : 1 0 1 1 0 0\012arg axis int 1\012out bool 2,2,3 : 1 0 0 1 0 1 1 1 1 1 0 0\012case bool/2x3+2x3-axis-1\012tol 0\012in x0 bool 2,3 : 1 0 0 1 1 1\012in x1 bool 2,3 : 1 0 1 1 0 0\012arg axis int -1\012out bool 2,3,2 : 1 1 0 0 0 1 1 1 1 0 1 0\012case bool/2x3+2x3-axis-2\012tol 0\012in x0 bool 2,3 : 1 0 0 1 1 1\012in x1 bool 2,3 : 1 0 1 1 0 0\012arg axis int -2\012out bool 2,2,3 : 1 0 0 1 0 1 1 1 1 1 0 0\012case bool/2x3+2x3-axis2\012tol 0\012in x0 bool 2,3 : 1 0 0 1 1 1\012in x1 bool 2,3 : 1 0 1 1 0 0\012arg axis int 2\012out bool 2,3,2 : 1 1 0 0 0 1 1 1 1 0 1 0\012case bool/rows\012tol 0\012in x0 bool 4 : 0 1 0 0\012in x1 bool 4 : 0 0 1 0\012in x2 bool 4 : 0 1 0 0\012arg axis int 0\012out bool 3,4 : 0 1 0 0 0 0 1 0 0 1 0 0\012case int8/2x3+2x3-axis0\012tol 0\012in x0 int8 2,3 : 127 -128 23 19 73 -99\012in x1 int8 2,3 : 127 -128 19 65 -53 -84\012arg axis int 0\012out int8 2,2,3 : 127 -128 23 19 73 -99 127 -128 19 65 -53 -84\012case int8/2x3+2x3-axis1\012tol 0\012in x0 int8 2,3 : 127 -128 23 19 73 -99\012in x1 int8 2,3 : 127 -128 19 65 -53 -84\012arg axis int 1\012out int8 2,2,3 : 127 -128 23 127 -128 19 19 73 -99 65 -53 -84\012case int8/2x3+2x3-axis-1\012tol 0\012in x0 int8 2,3 : 127 -128 23 19 73 -99\012in x1 int8 2,3 : 127 -128 19 65 -53 -84\012arg axis int -1\012out int8 2,3,2 : 127 127 -128 -128 23 19 19 65 73 -53 -99 -84\012case int8/2x3+2x3-axis-2\012tol 0\012in x0 int8 2,3 : 127 -128 23 19 73 -99\012in x1 int8 2,3 : 127 -128 19 65 -53 -84\012arg axis int -2\012out int8 2,2,3 : 127 -128 23 127 -128 19 19 73 -99 65 -53 -84\012case int8/2x3+2x3-axis2\012tol 0\012in x0 int8 2,3 : 127 -128 23 19 73 -99\012in x1 int8 2,3 : 127 -128 19 65 -53 -84\012arg axis int 2\012out int8 2,3,2 : 127 127 -128 -128 23 19 19 65 73 -53 -99 -84\012case int8/rows\012tol 0\012in x0 int8 4 : 127 -128 -3 20\012in x1 int8 4 : 20 -3 -128 127\012in x2 int8 4 : 127 -128 -3 20\012arg axis int 0\012out int8 3,4 : 127 -128 -3 20 20 -3 -128 127 127 -128 -3 20\012case int64/2x3+2x3-axis0\012tol 0\012in x0 int64 2,3 : 9223372036854775807 -9223372036854775808 -15 37 -76 12\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -58 -4 83 -74\012arg axis int 0\012out int64 2,2,3 : 9223372036854775807 -9223372036854775808 -15 37 -76 12 9223372036854775807 -9223372036854775808 -58 -4 83 -74\012case int64/2x3+2x3-axis1\012tol 0\012in x0 int64 2,3 : 9223372036854775807 -9223372036854775808 -15 37 -76 12\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -58 -4 83 -74\012arg axis int 1\012out int64 2,2,3 : 9223372036854775807 -9223372036854775808 -15 9223372036854775807 -9223372036854775808 -58 37 -76 12 -4 83 -74\012case int64/2x3+2x3-axis-1\012tol 0\012in x0 int64 2,3 : 9223372036854775807 -9223372036854775808 -15 37 -76 12\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -58 -4 83 -74\012arg axis int -1\012out int64 2,3,2 : 9223372036854775807 9223372036854775807 -9223372036854775808 -9223372036854775808 -15 -58 37 -4 -76 83 12 -74\012case int64/2x3+2x3-axis-2\012tol 0\012in x0 int64 2,3 : 9223372036854775807 -9223372036854775808 -15 37 -76 12\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -58 -4 83 -74\012arg axis int -2\012out int64 2,2,3 : 9223372036854775807 -9223372036854775808 -15 9223372036854775807 -9223372036854775808 -58 37 -76 12 -4 83 -74\012case int64/2x3+2x3-axis2\012tol 0\012in x0 int64 2,3 : 9223372036854775807 -9223372036854775808 -15 37 -76 12\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -58 -4 83 -74\012arg axis int 2\012out int64 2,3,2 : 9223372036854775807 9223372036854775807 -9223372036854775808 -9223372036854775808 -15 -58 37 -4 -76 83 12 -74\012case int64/rows\012tol 0\012in x0 int64 4 : 9223372036854775807 -9223372036854775808 86 -17\012in x1 int64 4 : -17 86 -9223372036854775808 9223372036854775807\012in x2 int64 4 : 9223372036854775807 -9223372036854775808 86 -17\012arg axis int 0\012out int64 3,4 : 9223372036854775807 -9223372036854775808 86 -17 -17 86 -9223372036854775808 9223372036854775807 9223372036854775807 -9223372036854775808 86 -17\012case uint8/2x3+2x3-axis0\012tol 0\012in x0 uint8 2,3 : 255 0 53 39 5 34\012in x1 uint8 2,3 : 255 0 100 52 75 81\012arg axis int 0\012out uint8 2,2,3 : 255 0 53 39 5 34 255 0 100 52 75 81\012case uint8/2x3+2x3-axis1\012tol 0\012in x0 uint8 2,3 : 255 0 53 39 5 34\012in x1 uint8 2,3 : 255 0 100 52 75 81\012arg axis int 1\012out uint8 2,2,3 : 255 0 53 255 0 100 39 5 34 52 75 81\012case uint8/2x3+2x3-axis-1\012tol 0\012in x0 uint8 2,3 : 255 0 53 39 5 34\012in x1 uint8 2,3 : 255 0 100 52 75 81\012arg axis int -1\012out uint8 2,3,2 : 255 255 0 0 53 100 39 52 5 75 34 81\012case uint8/2x3+2x3-axis-2\012tol 0\012in x0 uint8 2,3 : 255 0 53 39 5 34\012in x1 uint8 2,3 : 255 0 100 52 75 81\012arg axis int -2\012out uint8 2,2,3 : 255 0 53 255 0 100 39 5 34 52 75 81\012case uint8/2x3+2x3-axis2\012tol 0\012in x0 uint8 2,3 : 255 0 53 39 5 34\012in x1 uint8 2,3 : 255 0 100 52 75 81\012arg axis int 2\012out uint8 2,3,2 : 255 255 0 0 53 100 39 52 5 75 34 81\012case uint8/rows\012tol 0\012in x0 uint8 4 : 255 0 54 17\012in x1 uint8 4 : 17 54 0 255\012in x2 uint8 4 : 255 0 54 17\012arg axis int 0\012out uint8 3,4 : 255 0 54 17 17 54 0 255 255 0 54 17\012case uint64/2x3+2x3-axis0\012tol 0\012in x0 uint64 2,3 : 18446744073709551615 0 67 1 77 85\012in x1 uint64 2,3 : 18446744073709551615 0 90 72 10 39\012arg axis int 0\012out uint64 2,2,3 : 18446744073709551615 0 67 1 77 85 18446744073709551615 0 90 72 10 39\012case uint64/2x3+2x3-axis1\012tol 0\012in x0 uint64 2,3 : 18446744073709551615 0 67 1 77 85\012in x1 uint64 2,3 : 18446744073709551615 0 90 72 10 39\012arg axis int 1\012out uint64 2,2,3 : 18446744073709551615 0 67 18446744073709551615 0 90 1 77 85 72 10 39\012case uint64/2x3+2x3-axis-1\012tol 0\012in x0 uint64 2,3 : 18446744073709551615 0 67 1 77 85\012in x1 uint64 2,3 : 18446744073709551615 0 90 72 10 39\012arg axis int -1\012out uint64 2,3,2 : 18446744073709551615 18446744073709551615 0 0 67 90 1 72 77 10 85 39\012case uint64/2x3+2x3-axis-2\012tol 0\012in x0 uint64 2,3 : 18446744073709551615 0 67 1 77 85\012in x1 uint64 2,3 : 18446744073709551615 0 90 72 10 39\012arg axis int -2\012out uint64 2,2,3 : 18446744073709551615 0 67 18446744073709551615 0 90 1 77 85 72 10 39\012case uint64/2x3+2x3-axis2\012tol 0\012in x0 uint64 2,3 : 18446744073709551615 0 67 1 77 85\012in x1 uint64 2,3 : 18446744073709551615 0 90 72 10 39\012arg axis int 2\012out uint64 2,3,2 : 18446744073709551615 18446744073709551615 0 0 67 90 1 72 77 10 85 39\012case uint64/rows\012tol 0\012in x0 uint64 4 : 18446744073709551615 0 33 82\012in x1 uint64 4 : 82 33 0 18446744073709551615\012in x2 uint64 4 : 18446744073709551615 0 33 82\012arg axis int 0\012out uint64 3,4 : 18446744073709551615 0 33 82 82 33 0 18446744073709551615 18446744073709551615 0 33 82\012case float32/2x3+2x3-axis0\012tol 0\012in x0 float32 2,3 : beeec1c3 3e827051 be092e01 3ff8cf07 bf47e1d5 3f519a47\012in x1 float32 2,3 : 3ff923e9 3ee04c2f bfaaf0a4 bffa59c1 be4489bc 3f9e4ca3\012arg axis int 0\012out float32 2,2,3 : beeec1c3 3e827051 be092e01 3ff8cf07 bf47e1d5 3f519a47 3ff923e9 3ee04c2f bfaaf0a4 bffa59c1 be4489bc 3f9e4ca3\012case float32/2x3+2x3-axis1\012tol 0\012in x0 float32 2,3 : beeec1c3 3e827051 be092e01 3ff8cf07 bf47e1d5 3f519a47\012in x1 float32 2,3 : 3ff923e9 3ee04c2f bfaaf0a4 bffa59c1 be4489bc 3f9e4ca3\012arg axis int 1\012out float32 2,2,3 : beeec1c3 3e827051 be092e01 3ff923e9 3ee04c2f bfaaf0a4 3ff8cf07 bf47e1d5 3f519a47 bffa59c1 be4489bc 3f9e4ca3\012case float32/2x3+2x3-axis-1\012tol 0\012in x0 float32 2,3 : beeec1c3 3e827051 be092e01 3ff8cf07 bf47e1d5 3f519a47\012in x1 float32 2,3 : 3ff923e9 3ee04c2f bfaaf0a4 bffa59c1 be4489bc 3f9e4ca3\012arg axis int -1\012out float32 2,3,2 : beeec1c3 3ff923e9 3e827051 3ee04c2f be092e01 bfaaf0a4 3ff8cf07 bffa59c1 bf47e1d5 be4489bc 3f519a47 3f9e4ca3\012case float32/2x3+2x3-axis-2\012tol 0\012in x0 float32 2,3 : beeec1c3 3e827051 be092e01 3ff8cf07 bf47e1d5 3f519a47\012in x1 float32 2,3 : 3ff923e9 3ee04c2f bfaaf0a4 bffa59c1 be4489bc 3f9e4ca3\012arg axis int -2\012out float32 2,2,3 : beeec1c3 3e827051 be092e01 3ff923e9 3ee04c2f bfaaf0a4 3ff8cf07 bf47e1d5 3f519a47 bffa59c1 be4489bc 3f9e4ca3\012case float32/2x3+2x3-axis2\012tol 0\012in x0 float32 2,3 : beeec1c3 3e827051 be092e01 3ff8cf07 bf47e1d5 3f519a47\012in x1 float32 2,3 : 3ff923e9 3ee04c2f bfaaf0a4 bffa59c1 be4489bc 3f9e4ca3\012arg axis int 2\012out float32 2,3,2 : beeec1c3 3ff923e9 3e827051 3ee04c2f be092e01 bfaaf0a4 3ff8cf07 bffa59c1 bf47e1d5 be4489bc 3f519a47 3f9e4ca3\012case float32/rows\012tol 0\012in x0 float32 4 : 3f9c8420 3ecd15a1 3f8da70f 3e3a8df1\012in x1 float32 4 : 3e3a8df1 3f8da70f 3ecd15a1 3f9c8420\012in x2 float32 4 : 3f9c8420 3ecd15a1 3f8da70f 3e3a8df1\012arg axis int 0\012out float32 3,4 : 3f9c8420 3ecd15a1 3f8da70f 3e3a8df1 3e3a8df1 3f8da70f 3ecd15a1 3f9c8420 3f9c8420 3ecd15a1 3f8da70f 3e3a8df1\012case float64/2x3+2x3-axis0\012tol 0\012in x0 float64 2,3 : 3ff1b0afc9c3002a bfaec44533e326c0 bfeb49aa6bf4959c bffdd2b59bcaee46 bfe21daab94108ac bfffc27f239c3538\012in x1 float64 2,3 : bfe429165e7d14f8 bfcc49e2db6fa3d0 3fc37f74589ffac0 bfdea9a7f9cb8b50 3fee2ecf6f6320d4 3ff360508c37b5ba\012arg axis int 0\012out float64 2,2,3 : 3ff1b0afc9c3002a bfaec44533e326c0 bfeb49aa6bf4959c bffdd2b59bcaee46 bfe21daab94108ac bfffc27f239c3538 bfe429165e7d14f8 bfcc49e2db6fa3d0 3fc37f74589ffac0 bfdea9a7f9cb8b50 3fee2ecf6f6320d4 3ff360508c37b5ba\012case float64/2x3+2x3-axis1\012tol 0\012in x0 float64 2,3 : 3ff1b0afc9c3002a bfaec44533e326c0 bfeb49aa6bf4959c bffdd2b59bcaee46 bfe21daab94108ac bfffc27f239c3538\012in x1 float64 2,3 : bfe429165e7d14f8 bfcc49e2db6fa3d0 3fc37f74589ffac0 bfdea9a7f9cb8b50 3fee2ecf6f6320d4 3ff360508c37b5ba\012arg axis int 1\012out float64 2,2,3 : 3ff1b0afc9c3002a bfaec44533e326c0 bfeb49aa6bf4959c bfe429165e7d14f8 bfcc49e2db6fa3d0 3fc37f74589ffac0 bffdd2b59bcaee46 bfe21daab94108ac bfffc27f239c3538 bfdea9a7f9cb8b50 3fee2ecf6f6320d4 3ff360508c37b5ba\012case float64/2x3+2x3-axis-1\012tol 0\012in x0 float64 2,3 : 3ff1b0afc9c3002a bfaec44533e326c0 bfeb49aa6bf4959c bffdd2b59bcaee46 bfe21daab94108ac bfffc27f239c3538\012in x1 float64 2,3 : bfe429165e7d14f8 bfcc49e2db6fa3d0 3fc37f74589ffac0 bfdea9a7f9cb8b50 3fee2ecf6f6320d4 3ff360508c37b5ba\012arg axis int -1\012out float64 2,3,2 : 3ff1b0afc9c3002a bfe429165e7d14f8 bfaec44533e326c0 bfcc49e2db6fa3d0 bfeb49aa6bf4959c 3fc37f74589ffac0 bffdd2b59bcaee46 bfdea9a7f9cb8b50 bfe21daab94108ac 3fee2ecf6f6320d4 bfffc27f239c3538 3ff360508c37b5ba\012case float64/2x3+2x3-axis-2\012tol 0\012in x0 float64 2,3 : 3ff1b0afc9c3002a bfaec44533e326c0 bfeb49aa6bf4959c bffdd2b59bcaee46 bfe21daab94108ac bfffc27f239c3538\012in x1 float64 2,3 : bfe429165e7d14f8 bfcc49e2db6fa3d0 3fc37f74589ffac0 bfdea9a7f9cb8b50 3fee2ecf6f6320d4 3ff360508c37b5ba\012arg axis int -2\012out float64 2,2,3 : 3ff1b0afc9c3002a bfaec44533e326c0 bfeb49aa6bf4959c bfe429165e7d14f8 bfcc49e2db6fa3d0 3fc37f74589ffac0 bffdd2b59bcaee46 bfe21daab94108ac bfffc27f239c3538 bfdea9a7f9cb8b50 3fee2ecf6f6320d4 3ff360508c37b5ba\012case float64/2x3+2x3-axis2\012tol 0\012in x0 float64 2,3 : 3ff1b0afc9c3002a bfaec44533e326c0 bfeb49aa6bf4959c bffdd2b59bcaee46 bfe21daab94108ac bfffc27f239c3538\012in x1 float64 2,3 : bfe429165e7d14f8 bfcc49e2db6fa3d0 3fc37f74589ffac0 bfdea9a7f9cb8b50 3fee2ecf6f6320d4 3ff360508c37b5ba\012arg axis int 2\012out float64 2,3,2 : 3ff1b0afc9c3002a bfe429165e7d14f8 bfaec44533e326c0 bfcc49e2db6fa3d0 bfeb49aa6bf4959c 3fc37f74589ffac0 bffdd2b59bcaee46 bfdea9a7f9cb8b50 bfe21daab94108ac 3fee2ecf6f6320d4 bfffc27f239c3538 3ff360508c37b5ba\012case float64/rows\012tol 0\012in x0 float64 4 : bfbb6c3af869bfa0 bfe2cbd798b642c4 bff1a656b0966a70 bff8bc86bcfb7aaa\012in x1 float64 4 : bff8bc86bcfb7aaa bff1a656b0966a70 bfe2cbd798b642c4 bfbb6c3af869bfa0\012in x2 float64 4 : bfbb6c3af869bfa0 bfe2cbd798b642c4 bff1a656b0966a70 bff8bc86bcfb7aaa\012arg axis int 0\012out float64 3,4 : bfbb6c3af869bfa0 bfe2cbd798b642c4 bff1a656b0966a70 bff8bc86bcfb7aaa bff8bc86bcfb7aaa bff1a656b0966a70 bfe2cbd798b642c4 bfbb6c3af869bfa0 bfbb6c3af869bfa0 bfe2cbd798b642c4 bff1a656b0966a70 bff8bc86bcfb7aaa\012case mixed/int8+float32\012tol 0\012in x0 int8 3 : 127 -128 -81\012in x1 float32 3 : 3f12d38d 3d464c01 3fb47f0a\012arg axis int 0\012out float32 2,3 : 42fe0000 c3000000 c2a20000 3f12d38d 3d464c01 3fb47f0a\012case complex128/2x3+2x3/axis-1\012tol 0\012in x0 complex128 2,3 : bffbb3ded8250720 bfb4387003a9f1c0 bfd2c5707d619f60 3ff6483b47d2d026 3ff7730ce7ca1724 3ffc94abba983dc4 bffd87f72d2a92f8 3fe799bc352abb4c 3ff8b0fb72aef8f8 bff388c1e5abb5f6 bfe848012036f2a0 bffdafadab34acac\012in x1 complex128 2,3 : 3fddece229b714f0 bff3c2c4116c305e bfed133e1840c7ec 3ff7ef25d5308876 3ff33580a534f66c 3ff3fac34ce8af8e 3ffc26330935ef3a bff809913a729ab2 bfed4125092b0b5c 3fdaec5a2f39ad50 3ff1fe103e096484 bfe72e221cc88774\012arg axis int 1\012out complex128 2,2,3 : bffbb3ded8250720 bfb4387003a9f1c0 bfd2c5707d619f60 3ff6483b47d2d026 3ff7730ce7ca1724 3ffc94abba983dc4 3fddece229b714f0 bff3c2c4116c305e bfed133e1840c7ec 3ff7ef25d5308876 3ff33580a534f66c 3ff3fac34ce8af8e bffd87f72d2a92f8 3fe799bc352abb4c 3ff8b0fb72aef8f8 bff388c1e5abb5f6 bfe848012036f2a0 bffdafadab34acac 3ffc26330935ef3a bff809913a729ab2 bfed4125092b0b5c 3fdaec5a2f39ad50 3ff1fe103e096484 bfe72e221cc88774\012case complex64/2x3+2x3/axis-1\012tol 0\012in x0 complex64 2,3 : 3f45943d bfe304e0 3fd52be5 3d1c839f bf1a8612 3f4e8008 3f366da3 bfc54d12 3e8f2a13 be4d99c6 3f9171c7 bf60ae70\012in x1 complex64 2,3 : 3f4473a0 3fca03f0 bf0cdbea 3ff1a38d beb8878b 3fee27b8 bfd8f018 3f45746a bea3716f 3f77f3e3 be247733 3f2fe2be\012arg axis int 1\012out complex64 2,2,3 : 3f45943d bfe304e0 3fd52be5 3d1c839f bf1a8612 3f4e8008 3f4473a0 3fca03f0 bf0cdbea 3ff1a38d beb8878b 3fee27b8 3f366da3 bfc54d12 3e8f2a13 be4d99c6 3f9171c7 bf60ae70 bfd8f018 3f45746a bea3716f 3f77f3e3 be247733 3f2fe2be\012"}
;
string_0_sysvq0asl const stackCases_0_stagzt3691 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I10830099623800191197_stagzt3691)}
;
