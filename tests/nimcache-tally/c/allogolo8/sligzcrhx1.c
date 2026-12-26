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
LongString_0_sysvq0asl const strlit_0_I1740549636878050161_sligzcrhx1 = {
  .fullLen_0 = IL64(18764), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function slice\012case float64/7/::\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start none\012arg stop none\012arg step none\012out float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012case float64/7/1::\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 1\012arg stop none\012arg step none\012out float64 6 : bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012case float64/7/:3:\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start none\012arg stop int 3\012arg step none\012out float64 3 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0\012case float64/7/2:5:\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 2\012arg stop int 5\012arg step none\012out float64 3 : bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40\012case float64/7/::2\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start none\012arg stop none\012arg step int 2\012out float64 4 : bff14201f0d97f7e bfd265f166b2f3b0 bfcf6e0828af7f40 3fe4289681830200\012case float64/7/1::2\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 1\012arg stop none\012arg step int 2\012out float64 3 : bfff9f6aeb69cbd8 bfdc5888c44f17d0 3ff163e658b3b84a\012case float64/7/::-1\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start none\012arg stop none\012arg step int -1\012out float64 7 : 3fe4289681830200 3ff163e658b3b84a bfcf6e0828af7f40 bfdc5888c44f17d0 bfd265f166b2f3b0 bfff9f6aeb69cbd8 bff14201f0d97f7e\012case float64/7/::-2\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start none\012arg stop none\012arg step int -2\012out float64 4 : 3fe4289681830200 bfcf6e0828af7f40 bfd265f166b2f3b0 bff14201f0d97f7e\012case float64/7/5:1:-1\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 5\012arg stop int 1\012arg step int -1\012out float64 4 : 3ff163e658b3b84a bfcf6e0828af7f40 bfdc5888c44f17d0 bfd265f166b2f3b0\012case float64/7/5::-2\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 5\012arg stop none\012arg step int -2\012out float64 3 : 3ff163e658b3b84a bfdc5888c44f17d0 bfff9f6aeb69cbd8\012case float64/7/-3::\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int -3\012arg stop none\012arg step none\012out float64 3 : bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012case float64/7/:-2:\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start none\012arg stop int -2\012arg step none\012out float64 5 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40\012case float64/7/-5:-1:2\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int -5\012arg stop int -1\012arg step int 2\012out float64 2 : bfd265f166b2f3b0 bfcf6e0828af7f40\012case float64/7/10:20:\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 10\012arg stop int 20\012arg step none\012out float64 0 :\012case float64/7/-20:3:\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int -20\012arg stop int 3\012arg step none\012out float64 3 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0\012case float64/7/3:3:\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 3\012arg stop int 3\012arg step none\012out float64 0 :\012case float64/7/4:2:\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 4\012arg stop int 2\012arg step none\012out float64 0 :\012case float64/7/2:4:-1\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 2\012arg stop int 4\012arg step int -1\012out float64 0 :\012case float64/7/::3\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start none\012arg stop none\012arg step int 3\012out float64 3 : bff14201f0d97f7e bfdc5888c44f17d0 3fe4289681830200\012case float64/7/6::-3\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 6\012arg stop none\012arg step int -3\012out float64 3 : 3fe4289681830200 bfdc5888c44f17d0 bff14201f0d97f7e\012case float64/7/20::-1\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 20\012arg stop none\012arg step int -1\012out float64 7 : 3fe4289681830200 3ff163e658b3b84a bfcf6e0828af7f40 bfdc5888c44f17d0 bfd265f166b2f3b0 bfff9f6aeb69cbd8 bff14201f0d97f7e\012case float64/7/:-20:-1\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start none\012arg stop int -20\012arg step int -1\012out float64 7 : 3fe4289681830200 3ff163e658b3b84a bfcf6e0828af7f40 bfdc5888c44f17d0 bfd265f166b2f3b0 bfff9f6aeb69cbd8 bff14201f0d97f7e\012case float64/7/0:7:7\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 0\012arg stop int 7\012arg step int 7\012out float64 1 : bff14201f0d97f7e\012case float64/7/6:0:-7\012tol 0\012in x float64 7 : bff14201f0d97f7e bfff9f6aeb69cbd8 bfd265f166b2f3b0 bfdc5888c44f17d0 bfcf6e0828af7f40 3ff163e658b3b84a 3fe4289681830200\012arg axis int 0\012arg start int 6\012arg stop int 0\012arg step int -7\012out float64 1 : 3fe4289681830200\012case float64/2x3x4/axis0/1::2\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis int 0\012arg start int 1\012arg stop none\012arg step int 2\012out float64 1,3,4 : bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012case float64/2x3x4/axis1/1::2\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis int 1\012arg start int 1\012arg stop none\012arg step int 2\012out float64 2,1,4 : 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0\012case float64/2x3x4/axis2/1::2\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis int 2\012arg start int 1\012arg stop none\012arg step int 2\012out float64 2,3,2 : bfff6f9d13a9a25a 3fecd6445962a858 bfd316e791d66508 bfcfb7d7dd1c8cb0 3fd544ad41f1c638 bff2e3cab35adcf0 bfde59f7dbc5a0a0 3fffb50eaf334fdc 3fef47f3eb61c6d8 3ff1717974ad57a0 3ff8461bcab6f038 3fec87056e5cc180\012case float64/2x3x4/axis-1/1::2\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis int -1\012arg start int 1\012arg stop none\012arg step int 2\012out float64 2,3,2 : bfff6f9d13a9a25a 3fecd6445962a858 bfd316e791d66508 bfcfb7d7dd1c8cb0 3fd544ad41f1c638 bff2e3cab35adcf0 bfde59f7dbc5a0a0 3fffb50eaf334fdc 3fef47f3eb61c6d8 3ff1717974ad57a0 3ff8461bcab6f038 3fec87056e5cc180\012case int16/7/::\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start none\012arg stop none\012arg step none\012out int16 7 : 32767 -32768 -8 8 34 88 46\012case int16/7/1::\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 1\012arg stop none\012arg step none\012out int16 6 : -32768 -8 8 34 88 46\012case int16/7/:3:\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start none\012arg stop int 3\012arg step none\012out int16 3 : 32767 -32768 -8\012case int16/7/2:5:\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 2\012arg stop int 5\012arg step none\012out int16 3 : -8 8 34\012case int16/7/::2\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start none\012arg stop none\012arg step int 2\012out int16 4 : 32767 -8 34 46\012case int16/7/1::2\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 1\012arg stop none\012arg step int 2\012out int16 3 : -32768 8 88\012case int16/7/::-1\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start none\012arg stop none\012arg step int -1\012out int16 7 : 46 88 34 8 -8 -32768 32767\012case int16/7/::-2\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start none\012arg stop none\012arg step int -2\012out int16 4 : 46 34 -8 32767\012case int16/7/5:1:-1\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 5\012arg stop int 1\012arg step int -1\012out int16 4 : 88 34 8 -8\012case int16/7/5::-2\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 5\012arg stop none\012arg step int -2\012out int16 3 : 88 8 -32768\012case int16/7/-3::\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int -3\012arg stop none\012arg step none\012out int16 3 : 34 88 46\012case int16/7/:-2:\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start none\012arg stop int -2\012arg step none\012out int16 5 : 32767 -32768 -8 8 34\012case int16/7/-5:-1:2\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int -5\012arg stop int -1\012arg step int 2\012out int16 2 : -8 34\012case int16/7/10:20:\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 10\012arg stop int 20\012arg step none\012out int16 0 :\012case int16/7/-20:3:\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int -20\012arg stop int 3\012arg step none\012out int16 3 : 32767 -32768 -8\012case int16/7/3:3:\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 3\012arg stop int 3\012arg step none\012out int16 0 :\012case int16/7/4:2:\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 4\012arg stop int 2\012arg step none\012out int16 0 :\012case int16/7/2:4:-1\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 2\012arg stop int 4\012arg step int -1\012out int16 0 :\012case int16/7/::3\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start none\012arg stop none\012arg step int 3\012out int16 3 : 32767 8 46\012case int16/7/6::-3\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 6\012arg stop none\012arg step int -3\012out int16 3 : 46 8 32767\012case int16/7/20::-1\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 20\012arg stop none\012arg step int -1\012out int16 7 : 46 88 34 8 -8 -32768 32767\012case int16/7/:-20:-1\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start none\012arg stop int -20\012arg step int -1\012out int16 7 : 46 88 34 8 -8 -32768 32767\012case int16/7/0:7:7\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 0\012arg stop int 7\012arg step int 7\012out int16 1 : 32767\012case int16/7/6:0:-7\012tol 0\012in x int16 7 : 32767 -32768 -8 8 34 88 46\012arg axis int 0\012arg start int 6\012arg stop int 0\012arg step int -7\012out int16 1 : 46\012case int16/2x3x4/axis0/1::2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis int 0\012arg start int 1\012arg stop none\012arg step int 2\012out int16 1,3,4 : -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012case int16/2x3x4/axis1/1::2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis int 1\012arg start int 1\012arg stop none\012arg step int 2\012out int16 2,1,4 : -49 -64 92 20 -5 -37 31 -67\012case int16/2x3x4/axis2/1::2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis int 2\012arg start int 1\012arg stop none\012arg step int 2\012out int16 2,3,2 : -32768 -32 -64 20 -86 76 -10 3 -37 -67 -69 -17\012case int16/2x3x4/axis-1/1::2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis int -1\012arg start int 1\012arg stop none\012arg step int 2\012out int16 2,3,2 : -32768 -32 -64 20 -86 76 -10 3 -37 -67 -69 -17\012case bool/7/::\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start none\012arg stop none\012arg step none\012out bool 7 : 0 0 0 1 0 1 0\012case bool/7/1::\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 1\012arg stop none\012arg step none\012out bool 6 : 0 0 1 0 1 0\012case bool/7/:3:\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start none\012arg stop int 3\012arg step none\012out bool 3 : 0 0 0\012case bool/7/2:5:\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 2\012arg stop int 5\012arg step none\012out bool 3 : 0 1 0\012case bool/7/::2\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start none\012arg stop none\012arg step int 2\012out bool 4 : 0 0 0 0\012case bool/7/1::2\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 1\012arg stop none\012arg step int 2\012out bool 3 : 0 1 1\012case bool/7/::-1\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start none\012arg stop none\012arg step int -1\012out bool 7 : 0 1 0 1 0 0 0\012case bool/7/::-2\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start none\012arg stop none\012arg step int -2\012out bool 4 : 0 0 0 0\012case bool/7/5:1:-1\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 5\012arg stop int 1\012arg step int -1\012out bool 4 : 1 0 1 0\012case bool/7/5::-2\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 5\012arg stop none\012arg step int -2\012out bool 3 : 1 1 0\012case bool/7/-3::\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int -3\012arg stop none\012arg step none\012out bool 3 : 0 1 0\012case bool/7/:-2:\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start none\012arg stop int -2\012arg step none\012out bool 5 : 0 0 0 1 0\012case bool/7/-5:-1:2\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int -5\012arg stop int -1\012arg step int 2\012out bool 2 : 0 0\012case bool/7/10:20:\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 10\012arg stop int 20\012arg step none\012out bool 0 :\012case bool/7/-20:3:\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int -20\012arg stop int 3\012arg step none\012out bool 3 : 0 0 0\012case bool/7/3:3:\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 3\012arg stop int 3\012arg step none\012out bool 0 :\012case bool/7/4:2:\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 4\012arg stop int 2\012arg step none\012out bool 0 :\012case bool/7/2:4:-1\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 2\012arg stop int 4\012arg step int -1\012out bool 0 :\012case bool/7/::3\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start none\012arg stop none\012arg step int 3\012out bool 3 : 0 1 0\012case bool/7/6::-3\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 6\012arg stop none\012arg step int -3\012out bool 3 : 0 1 0\012case bool/7/20::-1\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 20\012arg stop none\012arg step int -1\012out bool 7 : 0 1 0 1 0 0 0\012case bool/7/:-20:-1\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start none\012arg stop int -20\012arg step int -1\012out bool 7 : 0 1 0 1 0 0 0\012case bool/7/0:7:7\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 0\012arg stop int 7\012arg step int 7\012out bool 1 : 0\012case bool/7/6:0:-7\012tol 0\012in x bool 7 : 0 0 0 1 0 1 0\012arg axis int 0\012arg start int 6\012arg stop int 0\012arg step int -7\012out bool 1 : 0\012case bool/2x3x4/axis0/1::2\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis int 0\012arg start int 1\012arg stop none\012arg step int 2\012out bool 1,3,4 : 1 1 0 1 0 0 0 1 1 0 0 1\012case bool/2x3x4/axis1/1::2\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis int 1\012arg start int 1\012arg stop none\012arg step int 2\012out bool 2,1,4 : 1 0 0 1 0 0 0 1\012case bool/2x3x4/axis2/1::2\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis int 2\012arg start int 1\012arg stop none\012arg step int 2\012out bool 2,3,2 : 1 1 0 1 0 0 1 1 0 1 0 1\012case bool/2x3x4/axis-1/1::2\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis int -1\012arg start int 1\012arg stop none\012arg step int 2\012out bool 2,3,2 : 1 1 0 1 0 0 1 1 0 1 0 1\012"}
;
string_0_sysvq0asl const sliceCases_0_sligzcrhx1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I1740549636878050161_sligzcrhx1)}
;
