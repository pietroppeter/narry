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
LongString_0_sysvq0asl const strlit_0_I4906613986997122218_seabo21cc = {
  .fullLen_0 = IL64(42486), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function searchsorted\012case int8/left\012tol 0\012in x1 int8 24 : -128 -128 -93 -86 -53 -32 -19 0 0 1 1 2 2 3 3 3 6 56 61 79 85 127 127 127\012in x2 int8 24 : 3 0 127 1 3 -128 0 2 127 1 2 3 127 -128 -48 -63 -51 -88 6 -26 24 29 -93 -67\012arg side str left\012out int64 24 : 13 7 21 9 13 0 7 11 21 9 11 13 21 0 5 4 5 3 16 6 17 17 2 4\012case int8/left-2d\012tol 0\012in x1 int8 24 : -128 -128 -93 -86 -53 -32 -19 0 0 1 1 2 2 3 3 3 6 56 61 79 85 127 127 127\012in x2 int8 3,4 : 3 0 127 1 3 -128 0 2 127 1 2 3\012arg side str left\012out int64 3,4 : 13 7 21 9 13 0 7 11 21 9 11 13\012case int8/left-empty\012tol 0\012in x1 int8 0 :\012in x2 int8 3 : 3 0 127\012arg side str left\012out int64 3 : 0 0 0\012case int8/left-one\012tol 0\012in x1 int8 1 : -128\012in x2 int8 24 : 3 0 127 1 3 -128 0 2 127 1 2 3 127 -128 -48 -63 -51 -88 6 -26 24 29 -93 -67\012arg side str left\012out int64 24 : 1 1 1 1 1 0 1 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1\012case int8/right\012tol 0\012in x1 int8 24 : -128 -128 -93 -86 -53 -32 -19 0 0 1 1 2 2 3 3 3 6 56 61 79 85 127 127 127\012in x2 int8 24 : 3 0 127 1 3 -128 0 2 127 1 2 3 127 -128 -48 -63 -51 -88 6 -26 24 29 -93 -67\012arg side str right\012out int64 24 : 16 9 24 11 16 2 9 13 24 11 13 16 24 2 5 4 5 3 17 6 17 17 3 4\012case int8/right-2d\012tol 0\012in x1 int8 24 : -128 -128 -93 -86 -53 -32 -19 0 0 1 1 2 2 3 3 3 6 56 61 79 85 127 127 127\012in x2 int8 3,4 : 3 0 127 1 3 -128 0 2 127 1 2 3\012arg side str right\012out int64 3,4 : 16 9 24 11 16 2 9 13 24 11 13 16\012case int8/right-empty\012tol 0\012in x1 int8 0 :\012in x2 int8 3 : 3 0 127\012arg side str right\012out int64 3 : 0 0 0\012case int8/right-one\012tol 0\012in x1 int8 1 : -128\012in x2 int8 24 : 3 0 127 1 3 -128 0 2 127 1 2 3 127 -128 -48 -63 -51 -88 6 -26 24 29 -93 -67\012arg side str right\012out int64 24 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case int8/sorter\012tol 0\012in x1 int8 24 : 3 0 127 1 3 -128 0 2 127 1 2 3 127 -128 -48 -63 -51 -88 6 -26 24 29 -93 -67\012in x2 int8 24 : -128 -128 -93 -86 -53 -32 -19 0 0 1 1 2 2 3 3 3 6 56 61 79 85 127 127 127\012in sorter int64 24 : 5 13 22 17 23 15 16 14 19 1 6 3 9 7 10 0 4 11 18 20 21 2 8 12\012out int64 24 : 0 0 2 4 6 8 9 9 9 11 11 13 13 15 15 15 18 21 21 21 21 21 21 21\012case int16/left\012tol 0\012in x1 int16 24 : -32768 -32768 -87 -77 -62 -40 -35 -24 0 0 1 1 2 2 3 3 3 34 49 58 75 32767 32767 32767\012in x2 int16 24 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3 32767 -32768 -13 -46 -44 -71 -38 -9 66 11 4 10\012arg side str left\012out int64 24 : 14 8 21 10 14 0 8 12 21 10 12 14 21 0 8 5 5 4 6 8 20 17 17 17\012case int16/left-2d\012tol 0\012in x1 int16 24 : -32768 -32768 -87 -77 -62 -40 -35 -24 0 0 1 1 2 2 3 3 3 34 49 58 75 32767 32767 32767\012in x2 int16 3,4 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3\012arg side str left\012out int64 3,4 : 14 8 21 10 14 0 8 12 21 10 12 14\012case int16/left-empty\012tol 0\012in x1 int16 0 :\012in x2 int16 3 : 3 0 32767\012arg side str left\012out int64 3 : 0 0 0\012case int16/left-one\012tol 0\012in x1 int16 1 : -32768\012in x2 int16 24 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3 32767 -32768 -13 -46 -44 -71 -38 -9 66 11 4 10\012arg side str left\012out int64 24 : 1 1 1 1 1 0 1 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1\012case int16/right\012tol 0\012in x1 int16 24 : -32768 -32768 -87 -77 -62 -40 -35 -24 0 0 1 1 2 2 3 3 3 34 49 58 75 32767 32767 32767\012in x2 int16 24 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3 32767 -32768 -13 -46 -44 -71 -38 -9 66 11 4 10\012arg side str right\012out int64 24 : 17 10 24 12 17 2 10 14 24 12 14 17 24 2 8 5 5 4 6 8 20 17 17 17\012case int16/right-2d\012tol 0\012in x1 int16 24 : -32768 -32768 -87 -77 -62 -40 -35 -24 0 0 1 1 2 2 3 3 3 34 49 58 75 32767 32767 32767\012in x2 int16 3,4 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3\012arg side str right\012out int64 3,4 : 17 10 24 12 17 2 10 14 24 12 14 17\012case int16/right-empty\012tol 0\012in x1 int16 0 :\012in x2 int16 3 : 3 0 32767\012arg side str right\012out int64 3 : 0 0 0\012case int16/right-one\012tol 0\012in x1 int16 1 : -32768\012in x2 int16 24 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3 32767 -32768 -13 -46 -44 -71 -38 -9 66 11 4 10\012arg side str right\012out int64 24 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case int16/sorter\012tol 0\012in x1 int16 24 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3 32767 -32768 -13 -46 -44 -71 -38 -9 66 11 4 10\012in x2 int16 24 : -32768 -32768 -87 -77 -62 -40 -35 -24 0 0 1 1 2 2 3 3 3 34 49 58 75 32767 32767 32767\012in sorter int64 24 : 5 13 17 15 16 18 14 19 1 6 3 9 7 10 0 4 11 22 23 21 20 2 8 12\012out int64 24 : 0 0 2 2 3 5 6 6 8 8 10 10 12 12 14 14 14 20 20 20 21 21 21 21\012case int32/left\012tol 0\012in x1 int32 24 : -2147483648 -2147483648 -95 -89 -68 -63 -51 -47 -39 -17 0 0 1 1 2 2 3 3 3 10 36 2147483647 2147483647 2147483647\012in x2 int32 24 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3 2147483647 -2147483648 3 80 51 -18 -23 -25 -9 92 5 42\012arg side str left\012out int64 24 : 16 10 21 12 16 0 10 14 21 12 14 16 21 0 16 21 21 9 9 9 10 21 19 21\012case int32/left-2d\012tol 0\012in x1 int32 24 : -2147483648 -2147483648 -95 -89 -68 -63 -51 -47 -39 -17 0 0 1 1 2 2 3 3 3 10 36 2147483647 2147483647 2147483647\012in x2 int32 3,4 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3\012arg side str left\012out int64 3,4 : 16 10 21 12 16 0 10 14 21 12 14 16\012case int32/left-empty\012tol 0\012in x1 int32 0 :\012in x2 int32 3 : 3 0 2147483647\012arg side str left\012out int64 3 : 0 0 0\012case int32/left-one\012tol 0\012in x1 int32 1 : -2147483648\012in x2 int32 24 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3 2147483647 -2147483648 3 80 51 -18 -23 -25 -9 92 5 42\012arg side str left\012out int64 24 : 1 1 1 1 1 0 1 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1\012case int32/right\012tol 0\012in x1 int32 24 : -2147483648 -2147483648 -95 -89 -68 -63 -51 -47 -39 -17 0 0 1 1 2 2 3 3 3 10 36 2147483647 2147483647 2147483647\012in x2 int32 24 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3 2147483647 -2147483648 3 80 51 -18 -23 -25 -9 92 5 42\012arg side str right\012out int64 24 : 19 12 24 14 19 2 12 16 24 14 16 19 24 2 19 21 21 9 9 9 10 21 19 21\012case int32/right-2d\012tol 0\012in x1 int32 24 : -2147483648 -2147483648 -95 -89 -68 -63 -51 -47 -39 -17 0 0 1 1 2 2 3 3 3 10 36 2147483647 2147483647 2147483647\012in x2 int32 3,4 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3\012arg side str right\012out int64 3,4 : 19 12 24 14 19 2 12 16 24 14 16 19\012case int32/right-empty\012tol 0\012in x1 int32 0 :\012in x2 int32 3 : 3 0 2147483647\012arg side str right\012out int64 3 : 0 0 0\012case int32/right-one\012tol 0\012in x1 int32 1 : -2147483648\012in x2 int32 24 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3 2147483647 -2147483648 3 80 51 -18 -23 -25 -9 92 5 42\012arg side str right\012out int64 24 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case int32/sorter\012tol 0\012in x1 int32 24 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3 2147483647 -2147483648 3 80 51 -18 -23 -25 -9 92 5 42\012in x2 int32 24 : -2147483648 -2147483648 -95 -89 -68 -63 -51 -47 -39 -17 0 0 1 1 2 2 3 3 3 10 36 2147483647 2147483647 2147483647\012in sorter int64 24 : 5 13 19 18 17 20 1 6 3 9 7 10 0 4 11 14 22 23 16 15 21 2 8 12\012out int64 24 : 0 0 2 2 2 2 2 2 2 5 6 6 8 8 10 10 12 12 12 17 17 21 21 21\012case int64/left\012tol 0\012in x1 int64 24 : -9223372036854775808 -9223372036854775808 -96 -85 -66 -64 -63 -35 -13 0 0 0 1 1 2 2 3 3 3 28 62 9223372036854775807 9223372036854775807 9223372036854775807\012in x2 int64 24 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3 9223372036854775807 -9223372036854775808 13 -76 1 -98 35 -95 87 3 -66 59\012arg side str left\012out int64 24 : 16 9 21 12 16 0 9 14 21 12 14 16 21 0 19 4 12 2 20 3 21 16 4 20\012case int64/left-2d\012tol 0\012in x1 int64 24 : -9223372036854775808 -9223372036854775808 -96 -85 -66 -64 -63 -35 -13 0 0 0 1 1 2 2 3 3 3 28 62 9223372036854775807 9223372036854775807 9223372036854775807\012in x2 int64 3,4 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012arg side str left\012out int64 3,4 : 16 9 21 12 16 0 9 14 21 12 14 16\012case int64/left-empty\012tol 0\012in x1 int64 0 :\012in x2 int64 3 : 3 0 9223372036854775807\012arg side str left\012out int64 3 : 0 0 0\012case int64/left-one\012tol 0\012in x1 int64 1 : -9223372036854775808\012in x2 int64 24 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3 9223372036854775807 -9223372036854775808 13 -76 1 -98 35 -95 87 3 -66 59\012arg side str left\012out int64 24 : 1 1 1 1 1 0 1 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1\012case int64/right\012tol 0\012in x1 int64 24 : -9223372036854775808 -9223372036854775808 -96 -85 -66 -64 -63 -35 -13 0 0 0 1 1 2 2 3 3 3 28 62 9223372036854775807 9223372036854775807 9223372036854775807\012in x2 int64 24 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3 9223372036854775807 -9223372036854775808 13 -76 1 -98 35 -95 87 3 -66 59\012arg side str right\012out int64 24 : 19 12 24 14 19 2 12 16 24 14 16 19 24 2 19 4 14 2 20 3 21 19 5 20\012case int64/right-2d\012tol 0\012in x1 int64 24 : -9223372036854775808 -9223372036854775808 -96 -85 -66 -64 -63 -35 -13 0 0 0 1 1 2 2 3 3 3 28 62 9223372036854775807 9223372036854775807 9223372036854775807\012in x2 int64 3,4 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012arg side str right\012out int64 3,4 : 19 12 24 14 19 2 12 16 24 14 16 19\012case int64/right-empty\012tol 0\012in x1 int64 0 :\012in x2 int64 3 : 3 0 9223372036854775807\012arg side str right\012out int64 3 : 0 0 0\012case int64/right-one\012tol 0\012in x1 int64 1 : -9223372036854775808\012in x2 int64 24 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3 9223372036854775807 -9223372036854775808 13 -76 1 -98 35 -95 87 3 -66 59\012arg side str right\012out int64 24 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case int64/sorter\012tol 0\012in x1 int64 24 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3 9223372036854775807 -9223372036854775808 13 -76 1 -98 35 -95 87 3 -66 59\012in x2 int64 24 : -9223372036854775808 -9223372036854775808 -96 -85 -66 -64 -63 -35 -13 0 0 0 1 1 2 2 3 3 3 28 62 9223372036854775807 9223372036854775807 9223372036854775807\012in sorter int64 24 : 5 13 17 19 15 22 1 6 3 9 16 7 10 0 4 11 21 14 18 23 20 2 8 12\012out int64 24 : 0 0 3 4 5 6 6 6 6 6 6 6 8 8 11 11 13 13 13 18 20 21 21 21\012case uint8/left\012tol 0\012in x1 uint8 24 : 0 0 0 0 1 1 2 2 3 3 3 22 30 52 52 76 87 89 94 99 99 255 255 255\012in x2 uint8 24 : 3 0 255 1 3 0 0 2 255 1 2 3 255 0 11 12 12 53 44 95 73 25 75 21\012arg side str left\012out int64 24 : 8 0 21 4 8 0 0 6 21 4 6 8 21 0 11 11 11 15 13 19 15 12 15 11\012case uint8/left-2d\012tol 0\012in x1 uint8 24 : 0 0 0 0 1 1 2 2 3 3 3 22 30 52 52 76 87 89 94 99 99 255 255 255\012in x2 uint8 3,4 : 3 0 255 1 3 0 0 2 255 1 2 3\012arg side str left\012out int64 3,4 : 8 0 21 4 8 0 0 6 21 4 6 8\012case uint8/left-empty\012tol 0\012in x1 uint8 0 :\012in x2 uint8 3 : 3 0 255\012arg side str left\012out int64 3 : 0 0 0\012case uint8/left-one\012tol 0\012in x1 uint8 1 : 0\012in x2 uint8 24 : 3 0 255 1 3 0 0 2 255 1 2 3 255 0 11 12 12 53 44 95 73 25 75 21\012arg side str left\012out int64 24 : 1 0 1 1 1 0 0 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1\012case uint8/right\012tol 0\012in x1 uint8 24 : 0 0 0 0 1 1 2 2 3 3 3 22 30 52 52 76 87 89 94 99 99 255 255 255\012in x2 uint8 24 : 3 0 255 1 3 0 0 2 255 1 2 3 255 0 11 12 12 53 44 95 73 25 75 21\012arg side str right\012out int64 24 : 11 4 24 6 11 4 4 8 24 6 8 11 24 4 11 11 11 15 13 19 15 12 15 11\012case uint8/right-2d\012tol 0\012in x1 uint8 24 : 0 0 0 0 1 1 2 2 3 3 3 22 30 52 52 76 87 89 94 99 99 255 255 255\012in x2 uint8 3,4 : 3 0 255 1 3 0 0 2 255 1 2 3\012arg side str right\012out int64 3,4 : 11 4 24 6 11 4 4 8 24 6 8 11\012case uint8/right-empty\012tol 0\012in x1 uint8 0 :\012in x2 uint8 3 : 3 0 255\012arg side str right\012out int64 3 : 0 0 0\012case uint8/right-one\012tol 0\012in x1 uint8 1 : 0\012in x2 uint8 24 : 3 0 255 1 3 0 0 2 255 1 2 3 255 0 11 12 12 53 44 95 73 25 75 21\012arg side str right\012out int64 24 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case uint8/sorter\012tol 0\012in x1 uint8 24 : 3 0 255 1 3 0 0 2 255 1 2 3 255 0 11 12 12 53 44 95 73 25 75 21\012in x2 uint8 24 : 0 0 0 0 1 1 2 2 3 3 3 22 30 52 52 76 87 89 94 99 99 255 255 255\012in sorter int64 24 : 1 5 6 13 3 9 7 10 0 4 11 14 15 16 23 21 18 17 20 22 19 2 8 12\012out int64 24 : 0 0 0 0 4 4 6 6 8 8 8 15 16 17 17 20 20 20 20 21 21 21 21 21\012case uint16/left\012tol 0\012in x1 uint16 24 : 0 0 0 0 1 1 2 2 3 3 3 6 8 28 37 37 45 71 76 78 83 65535 65535 65535\012in x2 uint16 24 : 3 0 65535 1 3 0 0 2 65535 1 2 3 65535 0 91 39 92 58 43 58 69 41 18 36\012arg side str left\012out int64 24 : 8 0 21 4 8 0 0 6 21 4 6 8 21 0 21 16 21 17 16 17 17 16 13 14\012case uint16/left-2d\012tol 0\012in x1 uint16 24 : 0 0 0 0 1 1 2 2 3 3 3 6 8 28 37 37 45 71 76 78 83 65535 65535 65535\012in x2 uint16 3,4 : 3 0 65535 1 3 0 0 2 65535 1 2 3\012arg side str left\012out int64 3,4 : 8 0 21 4 8 0 0 6 21 4 6 8\012case uint16/left-empty\012tol 0\012in x1 uint16 0 :\012in x2 uint16 3 : 3 0 65535\012arg side str left\012out int64 3 : 0 0 0\012case uint16/left-one\012tol 0\012in x1 uint16 1 : 0\012in x2 uint16 24 : 3 0 65535 1 3 0 0 2 65535 1 2 3 65535 0 91 39 92 58 43 58 69 41 18 36\012arg side str left\012out int64 24 : 1 0 1 1 1 0 0 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1\012case uint16/right\012tol 0\012in x1 uint16 24 : 0 0 0 0 1 1 2 2 3 3 3 6 8 28 37 37 45 71 76 78 83 65535 65535 65535\012in x2 uint16 24 : 3 0 65535 1 3 0 0 2 65535 1 2 3 65535 0 91 39 92 58 43 58 69 41 18 36\012arg side str right\012out int64 24 : 11 4 24 6 11 4 4 8 24 6 8 11 24 4 21 16 21 17 16 17 17 16 13 14\012case uint16/right-2d\012tol 0\012in x1 uint16 24 : 0 0 0 0 1 1 2 2 3 3 3 6 8 28 37 37 45 71 76 78 83 65535 65535 65535\012in x2 uint16 3,4 : 3 0 65535 1 3 0 0 2 65535 1 2 3\012arg side str right\012out int64 3,4 : 11 4 24 6 11 4 4 8 24 6 8 11\012case uint16/right-empty\012tol 0\012in x1 uint16 0 :\012in x2 uint16 3 : 3 0 65535\012arg side str right\012out int64 3 : 0 0 0\012case uint16/right-one\012tol 0\012in x1 uint16 1 : 0\012in x2 uint16 24 : 3 0 65535 1 3 0 0 2 65535 1 2 3 65535 0 91 39 92 58 43 58 69 41 18 36\012arg side str right\012out int64 24 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case uint16/sorter\012tol 0\012in x1 uint16 24 : 3 0 65535 1 3 0 0 2 65535 1 2 3 65535 0 91 39 92 58 43 58 69 41 18 36\012in x2 uint16 24 : 0 0 0 0 1 1 2 2 3 3 3 6 8 28 37 37 45 71 76 78 83 65535 65535 65535\012in sorter int64 24 : 1 5 6 13 3 9 7 10 0 4 11 22 23 15 21 18 17 19 20 14 16 2 8 12\012out int64 24 : 0 0 0 0 4 4 6 6 8 8 8 11 11 12 13 13 16 19 19 19 19 21 21 21\012case uint32/left\012tol 0\012in x1 uint32 24 : 0 0 0 0 0 1 1 2 2 3 3 3 22 23 25 36 40 46 61 70 91 4294967295 4294967295 4294967295\012in x2 uint32 24 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3 4294967295 0 79 39 37 27 68 28 7 42 42 20\012arg side str left\012out int64 24 : 9 0 21 5 9 0 0 7 21 5 7 9 21 0 20 16 16 15 19 15 12 17 17 12\012case uint32/left-2d\012tol 0\012in x1 uint32 24 : 0 0 0 0 0 1 1 2 2 3 3 3 22 23 25 36 40 46 61 70 91 4294967295 4294967295 4294967295\012in x2 uint32 3,4 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3\012arg side str left\012out int64 3,4 : 9 0 21 5 9 0 0 7 21 5 7 9\012case uint32/left-empty\012tol 0\012in x1 uint32 0 :\012in x2 uint32 3 : 3 0 4294967295\012arg side str left\012out int64 3 : 0 0 0\012case uint32/left-one\012tol 0\012in x1 uint32 1 : 0\012in x2 uint32 24 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3 4294967295 0 79 39 37 27 68 28 7 42 42 20\012arg side str left\012out int64 24 : 1 0 1 1 1 0 0 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1\012case uint32/right\012tol 0\012in x1 uint32 24 : 0 0 0 0 0 1 1 2 2 3 3 3 22 23 25 36 40 46 61 70 91 4294967295 4294967295 4294967295\012in x2 uint32 24 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3 4294967295 0 79 39 37 27 68 28 7 42 42 20\012arg side str right\012out int64 24 : 12 5 24 7 12 5 5 9 24 7 9 12 24 5 20 16 16 15 19 15 12 17 17 12\012case uint32/right-2d\012tol 0\012in x1 uint32 24 : 0 0 0 0 0 1 1 2 2 3 3 3 22 23 25 36 40 46 61 70 91 4294967295 4294967295 4294967295\012in x2 uint32 3,4 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3\012arg side str right\012out int64 3,4 : 12 5 24 7 12 5 5 9 24 7 9 12\012case uint32/right-empty\012tol 0\012in x1 uint32 0 :\012in x2 uint32 3 : 3 0 4294967295\012arg side str right\012out int64 3 : 0 0 0\012case uint32/right-one\012tol 0\012in x1 uint32 1 : 0\012in x2 uint32 24 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3 4294967295 0 79 39 37 27 68 28 7 42 42 20\012arg side str right\012out int64 24 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case uint32/sorter\012tol 0\012in x1 uint32 24 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3 4294967295 0 79 39 37 27 68 28 7 42 42 20\012in x2 uint32 24 : 0 0 0 0 0 1 1 2 2 3 3 3 22 23 25 36 40 46 61 70 91 4294967295 4294967295 4294967295\012in sorter int64 24 : 1 5 6 13 3 9 7 10 0 4 11 20 23 17 19 16 15 21 22 18 14 2 8 12\012out int64 24 : 0 0 0 0 0 4 4 6 6 8 8 8 13 13 13 15 17 19 19 20 21 21 21 21\012case uint64/left\012tol 0\012in x1 uint64 24 : 0 0 0 0 1 1 2 2 3 3 3 4 24 33 36 45 61 63 75 86 96 18446744073709551615 18446744073709551615 18446744073709551615\012in x2 uint64 24 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3 18446744073709551615 0 20 97 10 85 7 46 78 28 89 3\012arg side str left\012out int64 24 : 8 0 21 4 8 0 0 6 21 4 6 8 21 0 12 21 12 19 12 16 19 13 20 8\012case uint64/left-2d\012tol 0\012in x1 uint64 24 : 0 0 0 0 1 1 2 2 3 3 3 4 24 33 36 45 61 63 75 86 96 18446744073709551615 18446744073709551615 18446744073709551615\012in x2 uint64 3,4 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012arg side str left\012out int64 3,4 : 8 0 21 4 8 0 0 6 21 4 6 8\012case uint64/left-empty\012tol 0\012in x1 uint64 0 :\012in x2 uint64 3 : 3 0 18446744073709551615\012arg side str left\012out int64 3 : 0 0 0\012case uint64/left-one\012tol 0\012in x1 uint64 1 : 0\012in x2 uint64 24 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3 18446744073709551615 0 20 97 10 85 7 46 78 28 89 3\012arg side str left\012out int64 24 : 1 0 1 1 1 0 0 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1\012case uint64/right\012tol 0\012in x1 uint64 24 : 0 0 0 0 1 1 2 2 3 3 3 4 24 33 36 45 61 63 75 86 96 18446744073709551615 18446744073709551615 18446744073709551615\012in x2 uint64 24 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3 18446744073709551615 0 20 97 10 85 7 46 78 28 89 3\012arg side str right\012out int64 24 : 11 4 24 6 11 4 4 8 24 6 8 11 24 4 12 21 12 19 12 16 19 13 20 11\012case uint64/right-2d\012tol 0\012in x1 uint64 24 : 0 0 0 0 1 1 2 2 3 3 3 4 24 33 36 45 61 63 75 86 96 18446744073709551615 18446744073709551615 18446744073709551615\012in x2 uint64 3,4 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012arg side str right\012out int64 3,4 : 11 4 24 6 11 4 4 8 24 6 8 11\012case uint64/right-empty\012tol 0\012in x1 uint64 0 :\012in x2 uint64 3 : 3 0 18446744073709551615\012arg side str right\012out int64 3 : 0 0 0\012case uint64/right-one\012tol 0\012in x1 uint64 1 : 0\012in x2 uint64 24 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3 18446744073709551615 0 20 97 10 85 7 46 78 28 89 3\012arg side str right\012out int64 24 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case uint64/sorter\012tol 0\012in x1 uint64 24 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3 18446744073709551615 0 20 97 10 85 7 46 78 28 89 3\012in x2 uint64 24 : 0 0 0 0 1 1 2 2 3 3 3 4 24 33 36 45 61 63 75 86 96 18446744073709551615 18446744073709551615 18446744073709551615\012in sorter int64 24 : 1 5 6 13 3 9 7 10 0 4 11 23 18 16 14 21 19 20 17 22 15 2 8 12\012out int64 24 : 0 0 0 0 4 4 6 6 8 8 8 12 15 16 16 16 17 17 17 19 20 21 21 21\012case float32/left\012tol 0\012in x1 float32 26 : ff800000 bfde37d1 bfc00000 bfc00000 bfba61e0 bfaa9103 bf9c1fec bf704a20 be920b55 b984ae99 80000000 00000000 00000000 80000000 3a83126f 3e2bd5d9 3f56218f 3f9fcdfb 3fe9f83f 3fee0a7b 40200000 40200000 40e00000 7f800000 7fc00000 7fc00000\012in x2 float32 26 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000 3f890698 bf2183b6 bf13e2dc bf997981 3fcd736f bff1bedd bd8942e6 3fa8f7f1 be73a5e2 3ffe98b9 bfd59de5 3fa3e76b\012arg side str left\012out int64 26 : 20 10 10 24 2 23 20 0 10 10 24 14 2 22 17 8 8 7 18 1 9 18 9 20 2 18\012case float32/left-2d\012tol 0\012in x1 float32 26 : ff800000 bfde37d1 bfc00000 bfc00000 bfba61e0 bfaa9103 bf9c1fec bf704a20 be920b55 b984ae99 80000000 00000000 00000000 80000000 3a83126f 3e2bd5d9 3f56218f 3f9fcdfb 3fe9f83f 3fee0a7b 40200000 40200000 40e00000 7f800000 7fc00000 7fc00000\012in x2 float32 3,4 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f\012arg side str left\012out int64 3,4 : 20 10 10 24 2 23 20 0 10 10 24 14\012case float32/left-empty\012tol 0\012in x1 float32 0 :\012in x2 float32 3 : 40200000 80000000 00000000\012arg side str left\012out int64 3 : 0 0 0\012case float32/left-one\012tol 0\012in x1 float32 1 : ff800000\012in x2 float32 26 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000 3f890698 bf2183b6 bf13e2dc bf997981 3fcd736f bff1bedd bd8942e6 3fa8f7f1 be73a5e2 3ffe98b9 bfd59de5 3fa3e76b\012arg side str left\012out int64 26 : 1 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float32/right\012tol 0\012in x1 float32 26 : ff800000 bfde37d1 bfc00000 bfc00000 bfba61e0 bfaa9103 bf9c1fec bf704a20 be920b55 b984ae99 80000000 00000000 00000000 80000000 3a83126f 3e2bd5d9 3f56218f 3f9fcdfb 3fe9f83f 3fee0a7b 40200000 40200000 40e00000 7f800000 7fc00000 7fc00000\012in x2 float32 26 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000 3f890698 bf2183b6 bf13e2dc bf997981 3fcd736f bff1bedd bd8942e6 3fa8f7f1 be73a5e2 3ffe98b9 bfd59de5 3fa3e76b\012arg side str right\012out int64 26 : 22 14 14 26 4 24 22 1 14 14 26 15 4 23 17 8 8 7 18 1 9 18 9 20 2 18\012case float32/right-2d\012tol 0\012in x1 float32 26 : ff800000 bfde37d1 bfc00000 bfc00000 bfba61e0 bfaa9103 bf9c1fec bf704a20 be920b55 b984ae99 80000000 00000000 00000000 80000000 3a83126f 3e2bd5d9 3f56218f 3f9fcdfb 3fe9f83f 3fee0a7b 40200000 40200000 40e00000 7f800000 7fc00000 7fc00000\012in x2 float32 3,4 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f\012arg side str right\012out int64 3,4 : 22 14 14 26 4 24 22 1 14 14 26 15\012case float32/right-empty\012tol 0\012in x1 float32 0 :\012in x2 float32 3 : 40200000 80000000 00000000\012arg side str right\012out int64 3 : 0 0 0\012case float32/right-one\012tol 0\012in x1 float32 1 : ff800000\012in x2 float32 26 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000 3f890698 bf2183b6 bf13e2dc bf997981 3fcd736f bff1bedd bd8942e6 3fa8f7f1 be73a5e2 3ffe98b9 bfd59de5 3fa3e76b\012arg side str right\012out int64 26 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float32/sorter\012tol 0\012in x1 float32 26 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000 3f890698 bf2183b6 bf13e2dc bf997981 3fcd736f bff1bedd bd8942e6 3fa8f7f1 be73a5e2 3ffe98b9 bfd59de5 3fa3e76b\012in x2 float32 26 : ff800000 bfde37d1 bfc00000 bfc00000 bfba61e0 bfaa9103 bf9c1fec bf704a20 be920b55 b984ae99 80000000 00000000 00000000 80000000 3a83126f 3e2bd5d9 3f56218f 3f9fcdfb 3fe9f83f 3fee0a7b 40200000 40200000 40e00000 7f800000 7fc00000 7fc00000\012in sorter int64 26 : 7 19 24 4 12 17 15 16 22 20 1 2 8 9 11 14 25 21 18 23 0 6 13 5 3 10\012out int64 26 : 0 2 3 3 5 5 5 6 8 10 10 10 10 10 14 15 15 16 19 19 20 20 22 23 24 24\012case float64/left\012tol 0\012in x1 float64 26 : fff0000000000000 bfffc484a1384b22 bff8000000000000 bff8000000000000 bff3ba98b3dd3de6 bff08c8d10e47ad6 bfdfb9feb03cc490 8000000000000000 0000000000000000 0000000000000000 8000000000000000 3f50624dd2f1a9fc 3fcbe40a32a05240 3fcd7f9ed7c01260 3fd7a8922e3dff18 3fdb1b56729e79c0 3fea556db6c350e0 3fef92c9428d0c94 3fefb59cd89eba3c 3ffc2c2d5860b9a2 4004000000000000 4004000000000000 401c000000000000 7ff0000000000000 7ff8000000000000 7ff8000000000000\012in x2 float64 26 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000 bfddc2a533ecb248 3fc808335931cb20 bff9db12b35f3bee bffe0b56b5cd2cb4 3ff5423319746e7e 3ff4da77b346d46e bfd95149a2a66378 3fe5e73c4236ea78 bfe19ac8fcf23010 3fff399747045cec 3ffeb82f6528b1b4 3ff0a79b54066fdc\012arg side str left\012out int64 26 : 20 7 7 24 2 23 20 0 7 7 24 11 2 22 7 12 2 2 19 19 7 16 6 20 20 19\012case float64/left-2d\012tol 0\012in x1 float64 26 : fff0000000000000 bfffc484a1384b22 bff8000000000000 bff8000000000000 bff3ba98b3dd3de6 bff08c8d10e47ad6 bfdfb9feb03cc490 8000000000000000 0000000000000000 0000000000000000 8000000000000000 3f50624dd2f1a9fc 3fcbe40a32a05240 3fcd7f9ed7c01260 3fd7a8922e3dff18 3fdb1b56729e79c0 3fea556db6c350e0 3fef92c9428d0c94 3fefb59cd89eba3c 3ffc2c2d5860b9a2 4004000000000000 4004000000000000 401c000000000000 7ff0000000000000 7ff8000000000000 7ff8000000000000\012in x2 float64 3,4 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc\012arg side str left\012out int64 3,4 : 20 7 7 24 2 23 20 0 7 7 24 11\012case float64/left-empty\012tol 0\012in x1 float64 0 :\012in x2 float64 3 : 4004000000000000 8000000000000000 0000000000000000\012arg side str left\012out int64 3 : 0 0 0\012case float64/left-one\012tol 0\012in x1 float64 1 : fff0000000000000\012in x2 float64 26 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000 bfddc2a533ecb248 3fc808335931cb20 bff9db12b35f3bee bffe0b56b5cd2cb4 3ff5423319746e7e 3ff4da77b346d46e bfd95149a2a66378 3fe5e73c4236ea78 bfe19ac8fcf23010 3fff399747045cec 3ffeb82f6528b1b4 3ff0a79b54066fdc\012arg side str left\012out int64 26 : 1 1 1 1 1 1 1 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float64/right\012tol 0\012in x1 float64 26 : fff0000000000000 bfffc484a1384b22 bff8000000000000 bff8000000000000 bff3ba98b3dd3de6 bff08c8d10e47ad6 bfdfb9feb03cc490 8000000000000000 0000000000000000 0000000000000000 8000000000000000 3f50624dd2f1a9fc 3fcbe40a32a05240 3fcd7f9ed7c01260 3fd7a8922e3dff18 3fdb1b56729e79c0 3fea556db6c350e0 3fef92c9428d0c94 3fefb59cd89eba3c 3ffc2c2d5860b9a2 4004000000000000 4004000000000000 401c000000000000 7ff0000000000000 7ff8000000000000 7ff8000000000000\012in x2 float64 26 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000 bfddc2a533ecb248 3fc808335931cb20 bff9db12b35f3bee bffe0b56b5cd2cb4 3ff5423319746e7e 3ff4da77b346d46e bfd95149a2a66378 3fe5e73c4236ea78 bfe19ac8fcf23010 3fff399747045cec 3ffeb82f6528b1b4 3ff0a79b54066fdc\012arg side str right\012out int64 26 : 22 11 11 26 4 24 22 1 11 11 26 12 4 23 7 12 2 2 19 19 7 16 6 20 20 19\012case float64/right-2d\012tol 0\012in x1 float64 26 : fff0000000000000 bfffc484a1384b22 bff8000000000000 bff8000000000000 bff3ba98b3dd3de6 bff08c8d10e47ad6 bfdfb9feb03cc490 8000000000000000 0000000000000000 0000000000000000 8000000000000000 3f50624dd2f1a9fc 3fcbe40a32a05240 3fcd7f9ed7c01260 3fd7a8922e3dff18 3fdb1b56729e79c0 3fea556db6c350e0 3fef92c9428d0c94 3fefb59cd89eba3c 3ffc2c2d5860b9a2 4004000000000000 4004000000000000 401c000000000000 7ff0000000000000 7ff8000000000000 7ff8000000000000\012in x2 float64 3,4 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc\012arg side str right\012out int64 3,4 : 22 11 11 26 4 24 22 1 11 11 26 12\012case float64/right-empty\012tol 0\012in x1 float64 0 :\012in x2 float64 3 : 4004000000000000 8000000000000000 0000000000000000\012arg side str right\012out int64 3 : 0 0 0\012case float64/right-one\012tol 0\012in x1 float64 1 : fff0000000000000\012in x2 float64 26 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000 bfddc2a533ecb248 3fc808335931cb20 bff9db12b35f3bee bffe0b56b5cd2cb4 3ff5423319746e7e 3ff4da77b346d46e bfd95149a2a66378 3fe5e73c4236ea78 bfe19ac8fcf23010 3fff399747045cec 3ffeb82f6528b1b4 3ff0a79b54066fdc\012arg side str right\012out int64 26 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float64/sorter\012tol 0\012in x1 float64 26 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000 bfddc2a533ecb248 3fc808335931cb20 bff9db12b35f3bee bffe0b56b5cd2cb4 3ff5423319746e7e 3ff4da77b346d46e bfd95149a2a66378 3fe5e73c4236ea78 bfe19ac8fcf23010 3fff399747045cec 3ffeb82f6528b1b4 3ff0a79b54066fdc\012in x2 float64 26 : fff0000000000000 bfffc484a1384b22 bff8000000000000 bff8000000000000 bff3ba98b3dd3de6 bff08c8d10e47ad6 bfdfb9feb03cc490 8000000000000000 0000000000000000 0000000000000000 8000000000000000 3f50624dd2f1a9fc 3fcbe40a32a05240 3fcd7f9ed7c01260 3fd7a8922e3dff18 3fdb1b56729e79c0 3fea556db6c350e0 3fef92c9428d0c94 3fefb59cd89eba3c 3ffc2c2d5860b9a2 4004000000000000 4004000000000000 401c000000000000 7ff0000000000000 7ff8000000000000 7ff8000000000000\012in sorter int64 26 : 7 17 16 4 12 22 14 20 1 2 8 9 11 15 21 25 19 18 24 23 0 6 13 5 3 10\012out int64 26 : 0 1 3 3 5 5 6 8 8 8 8 12 14 14 14 14 15 15 15 18 20 20 22 23 24 24\012case number/int8/3-left\012tol 0\012in x1 int8 6 : -128 -77 -74 -66 4 127\012arg x2 int 3\012arg side str left\012out int64 - : 4\012case number/int8/3-right\012tol 0\012in x1 int8 6 : -128 -77 -74 -66 4 127\012arg x2 int 3\012arg side str right\012out int64 - : 4\012case number/int8/3-sorter\012tol 0\012in x1 int8 6 : 127 -128 4 -74 -66 -77\012arg x2 int 3\012in sorter int64 6 : 1 5 3 4 2 0\012out int64 - : 4\012case number/int8/0.5-left\012tol 0\012in x1 int8 6 : -128 -77 -74 -66 4 127\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 4\012case number/int8/0.5-right\012tol 0\012in x1 int8 6 : -128 -77 -74 -66 4 127\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 4\012case number/int8/0.5-sorter\012tol 0\012in x1 int8 6 : 127 -128 4 -74 -66 -77\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 1 5 3 4 2 0\012out int64 - : 4\012case number/int8/-74-left\012tol 0\012in x1 int8 6 : -128 -77 -74 -66 4 127\012arg x2 int -74\012arg side str left\012out int64 - : 2\012case number/int8/-74-right\012tol 0\012in x1 int8 6 : -128 -77 -74 -66 4 127\012arg x2 int -74\012arg side str right\012out int64 - : 3\012case number/int8/-74-sorter\012tol 0\012in x1 int8 6 : 127 -128 4 -74 -66 -77\012arg x2 int -74\012in sorter int64 6 : 1 5 3 4 2 0\012out int64 - : 2\012case number/int16/3-left\012tol 0\012in x1 int16 6 : -32768 -44 17 91 93 32767\012arg x2 int 3\012arg side str left\012out int64 - : 2\012case number/int16/3-right\012tol 0\012in x1 int16 6 : -32768 -44 17 91 93 32767\012arg x2 int 3\012arg side str right\012out int64 - : 2\012case number/int16/3-sorter\012tol 0\012in x1 int16 6 : 32767 -32768 91 17 -44 93\012arg x2 int 3\012in sorter int64 6 : 1 4 3 2 5 0\012out int64 - : 2\012case number/int16/0.5-left\012tol 0\012in x1 int16 6 : -32768 -44 17 91 93 32767\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 2\012case number/int16/0.5-right\012tol 0\012in x1 int16 6 : -32768 -44 17 91 93 32767\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 2\012case number/int16/0.5-sorter\012tol 0\012in x1 int16 6 : 32767 -32768 91 17 -44 93\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 1 4 3 2 5 0\012out int64 - : 2\012case number/int16/17-left\012tol 0\012in x1 int16 6 : -32768 -44 17 91 93 32767\012arg x2 int 17\012arg side str left\012out int64 - : 2\012case number/int16/17-right\012tol 0\012in x1 int16 6 : -32768 -44 17 91 93 32767\012arg x2 int 17\012arg side str right\012out int64 - : 3\012case number/int16/17-sorter\012tol 0\012in x1 int16 6 : 32767 -32768 91 17 -44 93\012arg x2 int 17\012in sorter int64 6 : 1 4 3 2 5 0\012out int64 - : 2\012case number/int32/3-left\012tol 0\012in x1 int32 6 : -2147483648 -85 22 24 55 2147483647\012arg x2 int 3\012arg side str left\012out int64 - : 2\012case number/int32/3-right\012tol 0\012in x1 int32 6 : -2147483648 -85 22 24 55 2147483647\012arg x2 int 3\012arg side str right\012out int64 - : 2\012case number/int32/3-sorter\012tol 0\012in x1 int32 6 : 2147483647 -2147483648 24 55 22 -85\012arg x2 int 3\012in sorter int64 6 : 1 5 4 2 3 0\012out int64 - : 2\012case number/int32/0.5-left\012tol 0\012in x1 int32 6 : -2147483648 -85 22 24 55 2147483647\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 2\012case number/int32/0.5-right\012tol 0\012in x1 int32 6 : -2147483648 -85 22 24 55 2147483647\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 2\012case number/int32/0.5-sorter\012tol 0\012in x1 int32 6 : 2147483647 -2147483648 24 55 22 -85\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 1 5 4 2 3 0\012out int64 - : 2\012case number/int32/22-left\012tol 0\012in x1 int32 6 : -2147483648 -85 22 24 55 2147483647\012arg x2 int 22\012arg side str left\012out int64 - : 2\012case number/int32/22-right\012tol 0\012in x1 int32 6 : -2147483648 -85 22 24 55 2147483647\012arg x2 int 22\012arg side str right\012out int64 - : 3\012case number/int32/22-sorter\012tol 0\012in x1 int32 6 : 2147483647 -2147483648 24 55 22 -85\012arg x2 int 22\012in sorter int64 6 : 1 5 4 2 3 0\012out int64 - : 2\012case number/int64/3-left\012tol 0\012in x1 int64 6 : -9223372036854775808 -77 12 31 73 9223372036854775807\012arg x2 int 3\012arg side str left\012out int64 - : 2\012case number/int64/3-right\012tol 0\012in x1 int64 6 : -9223372036854775808 -77 12 31 73 9223372036854775807\012arg x2 int 3\012arg side str right\012out int64 - : 2\012case number/int64/3-sorter\012tol 0\012in x1 int64 6 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg x2 int 3\012in sorter int64 6 : 1 2 3 5 4 0\012out int64 - : 2\012case number/int64/0.5-left\012tol 0\012in x1 int64 6 : -9223372036854775808 -77 12 31 73 9223372036854775807\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 2\012case number/int64/0.5-right\012tol 0\012in x1 int64 6 : -9223372036854775808 -77 12 31 73 9223372036854775807\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 2\012case number/int64/0.5-sorter\012tol 0\012in x1 int64 6 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 1 2 3 5 4 0\012out int64 - : 2\012case number/int64/12-left\012tol 0\012in x1 int64 6 : -9223372036854775808 -77 12 31 73 9223372036854775807\012arg x2 int 12\012arg side str left\012out int64 - : 2\012case number/int64/12-right\012tol 0\012in x1 int64 6 : -9223372036854775808 -77 12 31 73 9223372036854775807\012arg x2 int 12\012arg side str right\012out int64 - : 3\012case number/int64/12-sorter\012tol 0\012in x1 int64 6 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg x2 int 12\012in sorter int64 6 : 1 2 3 5 4 0\012out int64 - : 2\012case number/uint8/3-left\012tol 0\012in x1 uint8 6 : 0 10 28 45 93 255\012arg x2 int 3\012arg side str left\012out int64 - : 1\012case number/uint8/3-right\012tol 0\012in x1 uint8 6 : 0 10 28 45 93 255\012arg x2 int 3\012arg side str right\012out int64 - : 1\012case number/uint8/3-sorter\012tol 0\012in x1 uint8 6 : 255 0 93 45 10 28\012arg x2 int 3\012in sorter int64 6 : 1 4 5 3 2 0\012out int64 - : 1\012case number/uint8/0.5-left\012tol 0\012in x1 uint8 6 : 0 10 28 45 93 255\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 1\012case number/uint8/0.5-right\012tol 0\012in x1 uint8 6 : 0 10 28 45 93 255\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 1\012case number/uint8/0.5-sorter\012tol 0\012in x1 uint8 6 : 255 0 93 45 10 28\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 1 4 5 3 2 0\012out int64 - : 1\012case number/uint8/28-left\012tol 0\012in x1 uint8 6 : 0 10 28 45 93 255\012arg x2 int 28\012arg side str left\012out int64 - : 2\012case number/uint8/28-right\012tol 0\012in x1 uint8 6 : 0 10 28 45 93 255\012arg x2 int 28\012arg side str right\012out int64 - : 3\012case number/uint8/28-sorter\012tol 0\012in x1 uint8 6 : 255 0 93 45 10 28\012arg x2 int 28\012in sorter int64 6 : 1 4 5 3 2 0\012out int64 - : 2\012case number/uint16/3-left\012tol 0\012in x1 uint16 6 : 0 2 11 59 63 65535\012arg x2 int 3\012arg side str left\012out int64 - : 2\012case number/uint16/3-right\012tol 0\012in x1 uint16 6 : 0 2 11 59 63 65535\012arg x2 int 3\012arg side str right\012out int64 - : 2\012case number/uint16/3-sorter\012tol 0\012in x1 uint16 6 : 65535 0 2 63 59 11\012arg x2 int 3\012in sorter int64 6 : 1 2 5 4 3 0\012out int64 - : 2\012case number/uint16/0.5-left\012tol 0\012in x1 uint16 6 : 0 2 11 59 63 65535\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 1\012case number/uint16/0.5-right\012tol 0\012in x1 uint16 6 : 0 2 11 59 63 65535\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 1\012case number/uint16/0.5-sorter\012tol 0\012in x1 uint16 6 : 65535 0 2 63 59 11\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 1 2 5 4 3 0\012out int64 - : 1\012case number/uint16/11-left\012tol 0\012in x1 uint16 6 : 0 2 11 59 63 65535\012arg x2 int 11\012arg side str left\012out int64 - : 2\012case number/uint16/11-right\012tol 0\012in x1 uint16 6 : 0 2 11 59 63 65535\012arg x2 int 11\012arg side str right\012out int64 - : 3\012case number/uint16/11-sorter\012tol 0\012in x1 uint16 6 : 65535 0 2 63 59 11\012arg x2 int 11\012in sorter int64 6 : 1 2 5 4 3 0\012out int64 - : 2\012case number/uint32/3-left\012tol 0\012in x1 uint32 6 : 0 10 57 76 82 4294967295\012arg x2 int 3\012arg side str left\012out int64 - : 1\012case number/uint32/3-right\012tol 0\012in x1 uint32 6 : 0 10 57 76 82 4294967295\012arg x2 int 3\012arg side str right\012out int64 - : 1\012case number/uint32/3-sorter\012tol 0\012in x1 uint32 6 : 4294967295 0 82 57 10 76\012arg x2 int 3\012in sorter int64 6 : 1 4 3 5 2 0\012out int64 - : 1\012case number/uint32/0.5-left\012tol 0\012in x1 uint32 6 : 0 10 57 76 82 4294967295\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 1\012case number/uint32/0.5-right\012tol 0\012in x1 uint32 6 : 0 10 57 76 82 4294967295\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 1\012case number/uint32/0.5-sorter\012tol 0\012in x1 uint32 6 : 4294967295 0 82 57 10 76\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 1 4 3 5 2 0\012out int64 - : 1\012case number/uint32/57-left\012tol 0\012in x1 uint32 6 : 0 10 57 76 82 4294967295\012arg x2 int 57\012arg side str left\012out int64 - : 2\012case number/uint32/57-right\012tol 0\012in x1 uint32 6 : 0 10 57 76 82 4294967295\012arg x2 int 57\012arg side str right\012out int64 - : 3\012case number/uint32/57-sorter\012tol 0\012in x1 uint32 6 : 4294967295 0 82 57 10 76\012arg x2 int 57\012in sorter int64 6 : 1 4 3 5 2 0\012out int64 - : 2\012case number/uint64/3-left\012tol 0\012in x1 uint64 6 : 0 23 26 38 95 18446744073709551615\012arg x2 int 3\012arg side str left\012out int64 - : 1\012case number/uint64/3-right\012tol 0\012in x1 uint64 6 : 0 23 26 38 95 18446744073709551615\012arg x2 int 3\012arg side str right\012out int64 - : 1\012case number/uint64/3-sorter\012tol 0\012in x1 uint64 6 : 18446744073709551615 0 23 38 95 26\012arg x2 int 3\012in sorter int64 6 : 1 2 5 3 4 0\012out int64 - : 1\012case number/uint64/0.5-left\012tol 0\012in x1 uint64 6 : 0 23 26 38 95 18446744073709551615\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 1\012case number/uint64/0.5-right\012tol 0\012in x1 uint64 6 : 0 23 26 38 95 18446744073709551615\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 1\012case number/uint64/0.5-sorter\012tol 0\012in x1 uint64 6 : 18446744073709551615 0 23 38 95 26\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 1 2 5 3 4 0\012out int64 - : 1\012case number/uint64/26-left\012tol 0\012in x1 uint64 6 : 0 23 26 38 95 18446744073709551615\012arg x2 int 26\012arg side str left\012out int64 - : 2\012case number/uint64/26-right\012tol 0\012in x1 uint64 6 : 0 23 26 38 95 18446744073709551615\012arg x2 int 26\012arg side str right\012out int64 - : 3\012case number/uint64/26-sorter\012tol 0\012in x1 uint64 6 : 18446744073709551615 0 23 38 95 26\012arg x2 int 26\012in sorter int64 6 : 1 2 5 3 4 0\012out int64 - : 2\012case number/float32/3-left\012tol 0\012in x1 float32 6 : bfec32f6 bfb4f46f bfb08955 3fa2c29e 3fa8db35 3fe82f73\012arg x2 int 3\012arg side str left\012out int64 - : 6\012case number/float32/3-right\012tol 0\012in x1 float32 6 : bfec32f6 bfb4f46f bfb08955 3fa2c29e 3fa8db35 3fe82f73\012arg x2 int 3\012arg side str right\012out int64 - : 6\012case number/float32/3-sorter\012tol 0\012in x1 float32 6 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg x2 int 3\012in sorter int64 6 : 3 0 5 4 2 1\012out int64 - : 6\012case number/float32/0.5-left\012tol 0\012in x1 float32 6 : bfec32f6 bfb4f46f bfb08955 3fa2c29e 3fa8db35 3fe82f73\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 3\012case number/float32/0.5-right\012tol 0\012in x1 float32 6 : bfec32f6 bfb4f46f bfb08955 3fa2c29e 3fa8db35 3fe82f73\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 3\012case number/float32/0.5-sorter\012tol 0\012in x1 float32 6 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 3 0 5 4 2 1\012out int64 - : 3\012case number/float32/-1.3791910409927368-left\012tol 0\012in x1 float32 6 : bfec32f6 bfb4f46f bfb08955 3fa2c29e 3fa8db35 3fe82f73\012arg x2 float bff6112aa0000000\012arg side str left\012out int64 - : 2\012case number/float32/-1.3791910409927368-right\012tol 0\012in x1 float32 6 : bfec32f6 bfb4f46f bfb08955 3fa2c29e 3fa8db35 3fe82f73\012arg x2 float bff6112aa0000000\012arg side str right\012out int64 - : 3\012case number/float32/-1.3791910409927368-sorter\012tol 0\012in x1 float32 6 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg x2 float bff6112aa0000000\012in sorter int64 6 : 3 0 5 4 2 1\012out int64 - : 2\012case number/float64/3-left\012tol 0\012in x1 float64 6 : bff61d2ce89884c4 bfe904d47ea6288c 3ff41b4425901172 3ff8c028b0103084 3ffa9bce89bc2c7c 3ffda27959cdea16\012arg x2 int 3\012arg side str left\012out int64 - : 6\012case number/float64/3-right\012tol 0\012in x1 float64 6 : bff61d2ce89884c4 bfe904d47ea6288c 3ff41b4425901172 3ff8c028b0103084 3ffa9bce89bc2c7c 3ffda27959cdea16\012arg x2 int 3\012arg side str right\012out int64 - : 6\012case number/float64/3-sorter\012tol 0\012in x1 float64 6 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg x2 int 3\012in sorter int64 6 : 3 0 1 4 5 2\012out int64 - : 6\012case number/float64/0.5-left\012tol 0\012in x1 float64 6 : bff61d2ce89884c4 bfe904d47ea6288c 3ff41b4425901172 3ff8c028b0103084 3ffa9bce89bc2c7c 3ffda27959cdea16\012arg x2 float 3fe0000000000000\012arg side str left\012out int64 - : 2\012case number/float64/0.5-right\012tol 0\012in x1 float64 6 : bff61d2ce89884c4 bfe904d47ea6288c 3ff41b4425901172 3ff8c028b0103084 3ffa9bce89bc2c7c 3ffda27959cdea16\012arg x2 float 3fe0000000000000\012arg side str right\012out int64 - : 2\012case number/float64/0.5-sorter\012tol 0\012in x1 float64 6 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg x2 float 3fe0000000000000\012in sorter int64 6 : 3 0 1 4 5 2\012out int64 - : 2\012case number/float64/1.2566567866607241-left\012tol 0\012in x1 float64 6 : bff61d2ce89884c4 bfe904d47ea6288c 3ff41b4425901172 3ff8c028b0103084 3ffa9bce89bc2c7c 3ffda27959cdea16\012arg x2 float 3ff41b4425901172\012arg side str left\012out int64 - : 2\012case number/float64/1.2566567866607241-right\012tol 0\012in x1 float64 6 : bff61d2ce89884c4 bfe904d47ea6288c 3ff41b4425901172 3ff8c028b0103084 3ffa9bce89bc2c7c 3ffda27959cdea16\012arg x2 float 3ff41b4425901172\012arg side str right\012out int64 - : 3\012case number/float64/1.2566567866607241-sorter\012tol 0\012in x1 float64 6 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg x2 float 3ff41b4425901172\012in sorter int64 6 : 3 0 1 4 5 2\012out int64 - : 2\012"}
;
string_0_sysvq0asl const searchsortedCases_0_seabo21cc = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I4906613986997122218_seabo21cc)}
;
