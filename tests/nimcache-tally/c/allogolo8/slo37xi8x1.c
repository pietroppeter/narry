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
LongString_0_sysvq0asl const strlit_0_I11642723603514787034_slo37xi8x1 = {
  .fullLen_0 = IL64(18156), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function slogdet\012case no-rows\012in x float64 0,0 :\012answer sign float64 - : 3ff0000000000000\012answer logabsdet float64 - : 0000000000000000\012answer exact_sign float64 - : 3ff0000000000000\012answer exact_log2 float64 - : 0000000000000000\012answer exact_reach float64 - : 0000000000000000\012end\012case one-number\012in x float64 1,1 : c010000000000000\012answer sign float64 - : bff0000000000000\012answer logabsdet float64 - : 3ff62e42fefa39ef\012answer exact_sign float64 - : bff0000000000000\012answer exact_log2 float64 - : 4000000000000000\012answer exact_reach float64 - : 3ff0000000000000\012end\012case two-by-two\012in x float64 2,2 : 3ff0000000000000 4000000000000000 4008000000000000 4010000000000000\012answer sign float64 - : bff0000000000000\012answer logabsdet float64 - : 3fe62e42fefa39f1\012answer exact_sign float64 - : bff0000000000000\012answer exact_log2 float64 - : 3ff0000000000000\012answer exact_reach float64 - : 4024000000000000\012end\012case swap\012in x float64 2,2 : 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000\012answer sign float64 - : bff0000000000000\012answer logabsdet float64 - : 0000000000000000\012answer exact_sign float64 - : bff0000000000000\012answer exact_log2 float64 - : 0000000000000000\012answer exact_reach float64 - : 4000000000000000\012end\012case a-tiny-first-number\012in x float64 2,2 : 3bc79ca10c924223 3ff0000000000000 3ff0000000000000 3ff0000000000000\012answer sign float64 - : bff0000000000000\012answer logabsdet float64 - : 0000000000000000\012answer exact_sign float64 - : bff0000000000000\012answer exact_log2 float64 - : 0000000000000000\012answer exact_reach float64 - : 4000000000000000\012end\012case ring-of-moves\012in x float64 7,7 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000\012answer sign float64 - : 3ff0000000000000\012answer logabsdet float64 - : 0000000000000000\012answer exact_sign float64 - : 3ff0000000000000\012answer exact_log2 float64 - : 0000000000000000\012answer exact_reach float64 - : 401c000000000000\012end\012case identity\012in x float64 4,4 : 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000\012answer sign float64 - : 3ff0000000000000\012answer logabsdet float64 - : 0000000000000000\012answer exact_sign float64 - : 3ff0000000000000\012answer exact_log2 float64 - : 0000000000000000\012answer exact_reach float64 - : 4010000000000000\012end\012case zeros\012in x float64 3,3 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000\012answer sign float64 - : 0000000000000000\012answer logabsdet float64 - : fff0000000000000\012answer exact_sign float64 - : 0000000000000000\012answer exact_log2 float64 - : fff0000000000000\012answer exact_reach float64 - : fff0000000000000\012end\012case two-equal-rows\012in x float64 3,3 : 3ff0000000000000 4000000000000000 4008000000000000 3ff0000000000000 4000000000000000 4008000000000000 0000000000000000 3ff0000000000000 4014000000000000\012answer sign float64 - : 0000000000000000\012answer logabsdet float64 - : fff0000000000000\012answer exact_sign float64 - : 0000000000000000\012answer exact_log2 float64 - : fff0000000000000\012answer exact_reach float64 - : 401549a784bcd1b9\012end\012case whole-numbers-no-inverse\012in x float64 3,3 : 3ff0000000000000 4000000000000000 4008000000000000 4010000000000000 4014000000000000 4018000000000000 401c000000000000 4020000000000000 4022000000000000\012answer sign float64 - : 0000000000000000\012answer logabsdet float64 - : fff0000000000000\012answer exact_sign float64 - : 0000000000000000\012answer exact_log2 float64 - : fff0000000000000\012answer exact_reach float64 - : 401fa0a7eda4c113\012end\012case hilbert\012in x float64 8,8 : 3ff0000000000000 3fe0000000000000 3fd5555555555555 3fd0000000000000 3fc999999999999a 3fc5555555555555 3fc2492492492492 3fc0000000000000 3fe0000000000000 3fd5555555555555 3fd0000000000000 3fc999999999999a 3fc5555555555555 3fc2492492492492 3fc0000000000000 3fbc71c71c71c71c 3fd5555555555555 3fd0000000000000 3fc999999999999a 3fc5555555555555 3fc2492492492492 3fc0000000000000 3fbc71c71c71c71c 3fb999999999999a 3fd0000000000000 3fc999999999999a 3fc5555555555555 3fc2492492492492 3fc0000000000000 3fbc71c71c71c71c 3fb999999999999a 3fb745d1745d1746 3fc999999999999a 3fc5555555555555 3fc2492492492492 3fc0000000000000 3fbc71c71c71c71c 3fb999999999999a 3fb745d1745d1746 3fb5555555555555 3fc5555555555555 3fc2492492492492 3fc0000000000000 3fbc71c71c71c71c 3fb999999999999a 3fb745d1745d1746 3fb5555555555555 3fb3b13b13b13b14 3fc2492492492492 3fc0000000000000 3fbc71c71c71c71c 3fb999999999999a 3fb745d1745d1746 3fb5555555555555 3fb3b13b13b13b14 3fb2492492492492 3fc0000000000000 3fbc71c71c71c71c 3fb999999999999a 3fb745d1745d1746 3fb5555555555555 3fb3b13b13b13b14 3fb2492492492492 3fb1111111111111\012answer sign float64 - : 3ff0000000000000\012answer logabsdet float64 - : c052be9e8dd24d3e\012answer exact_sign float64 - : 3ff0000000000000\012answer exact_log2 float64 - : c05b0af1c01e4ada\012answer exact_reach float64 - : 41e9d1cdfdfc8301\012end\012case growth\012in x float64 12,12 : 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000\012answer sign float64 - : 3ff0000000000000\012answer logabsdet float64 - : 401e7f9c1e980fa9\012answer exact_sign float64 - : 3ff0000000000000\012answer exact_log2 float64 - : 4026000000000000\012answer exact_reach float64 - : 4028000000000000\012end\012case rows-of-many-sizes\012in x float64 5,5 : 3fe3012f6eb67eb8 bfc6020ffa06e960 bff7e7cd737171f4 bfbc1085cdeba400 3febc77b7e615dc0 40734d17c3641134 4087b1fc0d3e5ceb c094055d9292f063 c09544e227433387 4098280577374647 4114f4993e19b9f3 c0f5f22b70bf814c c13bafb1fdad7b6b c12829209ec2b525 412eca631a241be1 c1b750e7d9642d77 c1d6c52b6b7cdc9f c1cd3b600b03a5c3 4193f1617b27a2a0 41c416f5f273cede 4272e6342725f0ce c23c4900303ab7e9 c26708fa738a31f4 c2718fc6a7e62935 426f9c0e9c12014f\012answer sign float64 - : bff0000000000000\012answer logabsdet float64 - : 405177217922bdf1\012answer exact_sign float64 - : bff0000000000000\012answer exact_log2 float64 - : 4059327a6924faa1\012answer exact_reach float64 - : 4029121aa37e931c\012end\012case columns-of-many-sizes\012in x float64 5,5 : 3ff3b0d85930a794 c08954c09a5a9ca4 c0f3856ba3cc8894 41c1a7441fd16dc4 427801b0df3f4906 bff169daeb4bdb7a c083d62253838d62 413ae636c682a70c c1d9420761a4bfca c2623f6628a3d05c bff59db5429e3dca c092bfd8f031fd81 413e3d7df6ada290 c1930476789b8d8b 424978c3d7d6b11d 3fc34c3fc9288570 c06b40bcecc9ad26 c13c72fad5f552f9 c1c40d9fb46aa2fe 422a8b6a469af843 bfeec2f54379abf4 c091cb9dd4459cee 411c2aa4b9c879b5 41a32224d9b43c10 c2422ff49d0ba9fa\012answer sign float64 - : 3ff0000000000000\012answer logabsdet float64 - : 4051b13058414606\012answer exact_sign float64 - : 3ff0000000000000\012answer exact_log2 float64 - : 4059863d0076d02e\012answer exact_reach float64 - : 40279f428f1932a2\012end\012case huge\012in x float64 5,5 : 7e2f77ad9ddc3b86 fe3bfa1a3b55a0b8 fe2a67cba75d60e5 7e0f382dd827637c fe278f70cb8648e9 7e135cbb25641da8 7e33bb59af177a72 fded51dcc862ad02 7e166d2183d6ee8f fe25cb9e301113fe fe0465d9523c55ae 7e0d2cca6bf6b747 fe418b98ba4b485b 7e451167334e34b3 7e305ffa89532e6a fe43b457d50e3159 fe25c921db2c94e5 fe33afe37c7a4f4b 7e33a9be4b64f943 7e45257cad006604 7e1ece6d0ddb7ef5 7e34027c3bbb5c85 fe279d342b6c01d3 7df2af8f1f8c4111 fe3e2275f34b38b7\012answer sign float64 - : 3ff0000000000000\012answer logabsdet float64 - : 40aafa71ea314018\012answer exact_sign float64 - : 3ff0000000000000\012answer exact_log2 float64 - : 40b375f26c0cfc85\012answer exact_reach float64 - : 4040f7d722ddd2b5\012end\012case tiny\012in x float64 5,5 : 819975fdcee41e16 81ab59a449a252e6 0184726d76f34406 01849666c1fe9d22 81ad45fdede1cfda 018111f98465e068 81b21254544145cc 01a5ecbb0501b823 818acf15d40c1dde 018e4b1fb9cf5db8 01ac038f436f662c 81b19dd16a14b4b8 018225042c288dc6 81b508ce4d4391fc 019dcc1a84ed9e97 81b32a240c612f3f 0169b830d45c202e 81a45c15ea6f188a 819859b72bb5b6bf 81ab5d5b5d6ddbff 81ad496f697dd626 81982d76efbac7b3 81b248f093c56d32 81aa6c96d9240c89 818a48424518dea9\012answer sign float64 - : 3ff0000000000000\012answer logabsdet float64 - : c0aaf73c7a374cac\012answer exact_sign float64 - : 3ff0000000000000\012answer exact_log2 float64 - : c0b373a1e157240f\012answer exact_reach float64 - : 4023ffe41b0e949e\012end\012case random\012in x float64 12,12 : bffd41f10d7db04a bff054d3f4ef2a3c bffe6ecb3d2ec7ac bfe142995c532f2c 3ff7903df3607654 3ffa5089afcdc840 3fe8ef20e5bba6f4 bffd83adf71ec5c4 3ff3f4947f03a5bc bff5adddc14b757e bffd8839ad8e3c46 bfe0d84c65efc1fc 3fe332dab986d6f8 3fb00f9f7599d300 3ff04bf2c7ea9a52 3fcb3918224057a0 bff342026973f048 3ff5c4f100b48654 3fe4f7fcd14e2614 3fe0ba6a9744f78c 3ff6cd9ab2b46f4c bfe2b59820b0d460 bff63ad5a5cc3a78 3feceb33557b4c7c bff424b002daab08 bffc613573a65306 bff3b852814a10b6 3fd2911a72672f48 bffe76e48bee7ed0 3ff8d7ff25e7bcb6 3ffefd5933ac3b62 3f9c12a3bfd4c880 3fef0fae88a9468c bfe659b07b3345d4 bff24ebfe3d2d8f8 bfeaa98936b211a8 bfef3e89fe2c424c bfe4d067a5e929f4 3fd4fc52d6bdbcf8 3ff779401e4c5ca0 3fe157a84b4cf54c bff1ee4a3a4aecae 3ff7de53ebb89e48 bfce6407c4c12b60 3fee6694b5c4bc78 bffe6bbbeba043ea 3fec2b7da7ae898c bffe7203a1d8c1da bffdb5d0eedc5cde bff859807cef5bdc bfe2bd4e6219674c 3ff7268ed2f1cbfa 3ff9342a6d7bfe04 3ff4e8dc0d39216e 3fe2367a834ffbfc 3fe646e79e8defa0 3fef21648b1ac354 3fd740d692a3acf0 bfe5b52f7f30b5cc bffa53fad48efa36 bfff3b6bcda78920 bfe260eace99ca4c bffce3df91eb067a 3ff93403f26b291a bfe2de8b8ea2ec34 3f9f34341ae4e900 bfdec552efc1d500 bffcee107cbf0bea bff9404e6d268e3a 3ff2780e984ed642 3ff214b307a283b2 bf8cdfecfe84a200 3ffd908b7d1d0d40 3fc703c0b2965290 bff093c605b5ebf8 3fdb60cfe53ce1d0 bfabd4ecd8b94d80 3ff0550c751e85a2 3fd4f069fd496dc8 3ffb64d0d236f856 3f9b2f8f890bc800 3ff66ef7d3363742 bfeff8e7cb8bdfac 3fb82dddab0484e0 3fedb5e54176b928 bf9ba6a8baec4080 bff36e7f43ea6bd6 3ff13178b7be234a 3fee6266374bde50 3ffaf535e9727bf0 3fff312750df3b9e bfe52d998ee8d2b4 3ffba43194d7b688 3ff8beec3ead478a bfdc93951fb77200 bff8c31497b6eb9c 3fec38fc0afd4c58 bff9d86877901812 3ffce4b12c98d516 3ff0e15aa805fd8e bffa959f0b7f8fce bff0feaa7457cf44 bfd28bb70b02ff60 bff54b69e4037056 bfe86baa9ab8a288 bfde43ae3521d960 3ff5ce31aec279f8 bffa5588a628bebe 3ff4a4a29931583e bffce80f9f9e9274 bfc05bfd1e8204d0 bffc5175d5bc95b2 bfc937707b7d5860 bfe454d2063c2888 3fe8745e0b0e4cc8 3fec0c1012fd0bc0 3ff051d1aaccedb8 bfcef801641b0420 3ff46d0224e2f612 3fbbffac795aba60 bff709e67b20c4a2 3ffac0eed9c26cfe 3ff7b6aa3c185adc bfb404d7c6d37d00 3fb65d842c7d4fa0 3fb5d99142994d20 bfff6de6f637c968 bff6065879ee1326 3fc93aa35f7c90e0 bfc207a94d531bf0 3ff0904e1aa21022 bfe765ae456797c0 3ffc279f378108ce bfd117a8581439c8 bff50b4743cb9dd8 bfc432214e3bdf80 bfe476505e93e934 3ff7dd978a6595fe bfde682afa3a0200 3ff52ddb49321a14 bfe9e25c7f2a9268 3fe1e23aa7028a00 3fe736d5a8f0882c 3ffa4f6e4aea1f34\012answer sign float64 - : 3ff0000000000000\012answer logabsdet float64 - : 4027c9e9c4a2af80\012answer exact_sign float64 - : 3ff0000000000000\012answer exact_log2 float64 - : 403128f199f247b8\012answer exact_reach float64 - : 40391a7fca5e24d6\012end\012case single-precision\012in x float32 6,6 : 3f3e2929 bfd54fd7 bf8152cc 3fc707fe 3fdfa3dc bf916046 bf7bd956 3fc0ec29 3dc96bce 3e3fbe18 bfd88c71 be4dcbe9 bf3b3eb0 bf95cdb0 3fec6796 3e965cca 3fc0b7b8 3ff75be1 bf49ec68 3f14f77a bfff2e38 bdf431a0 3f49999e bf924657 3ff05a1e 3fb1c7fa bfb2db79 3fd684ee bfba9db7 be31413e bf6b3519 3fcaff60 3fbd7458 bf8490e8 3f876907 bd2b57da\012answer sign float32 - : bf800000\012answer logabsdet float32 - : 409d16b8\012answer exact_sign float64 - : bff0000000000000\012answer exact_log2 float64 - : 401c543279e6dad4\012answer exact_reach float64 - : 4020e60219b297ca\012end\012case complex\012in x complex128 5,5 : 3fd1fa483d251000 3ff146681714abb2 bfc84f28b43ae020 3ff81f192f9a48a8 3ffc3532e38a372c 3ff877ba3d87f3c2 3fd079d5b4401a58 3fe68cebc76987dc bffcf4d4b80797ce bffbcaf974e226cc bfed7bd9887da6a4 3fca582f6c5042a0 3ff6a5edbce729f0 bfe72a2ac53805bc bfdaab6d7e098e58 bffbb0b867aec4b2 3ffaf342d80f588e 3fd223a0ecf8c818 3ff78222801fc9aa bfebf754402f5cdc 3ffce79ef64f7f04 bfea1aaa4bf1661c 3ff7901bfa2aceac bff0f209e5e60c1c bfe0686623842f08 3fcbea82eb6acfb0 3ff00918851dd99e bfee373778ab4c98 bfefdac0b078ec54 3fdcbad451e50060 bffd3f45344003ba 3fee9aca548b45d0 3fe1ac31478007f4 bfbb4dfdbb6ba340 bfef86f220818d30 3ffe8ef0aa11855c 3ffa97750208baa8 3ff38ba19e510c62 bfefa14357f5fe58 3fc16eaaf92ab0f0 3fee4534102bde74 bfff94ad4bcc203e bff5b4c0bcd4e670 bfb6e25b5fd712e0 bff6642925442cf2 3fd6c080300cbd70 bffc7dbc36cc92c2 3ff2a70ff50b7d50 bff0889788b98ac0 bff942fba965aca2\012answer sign complex128 - : bfefda2dce37e253 bfb8923554be5f28\012answer logabsdet float64 - : 4012d90284ff2a8c\012answer exact_sign complex128 - : bfefda2dce37e253 bfb8923554be5f15\012answer exact_log2 float64 - : 401b31048ca5abab\012answer exact_reach float64 - : 402d43f2f3231a0e\012end\012case complex-single-precision\012in x complex64 5,5 : 3e8fd242 3f8a3341 be427946 3fc0f8c9 3fe1a997 3fc3bdd2 3e83ceae 3f34675e bfe7a6a6 bfde57cc bf6bdecc 3e52c17b 3fb52f6e bf395156 bed55b6c bfdd85c3 3fd79a17 3e911d07 3fbc1114 bf5fbaa2 3fe73cf8 bf50d552 3fbc80e0 bf87904f bf034331 3e5f5417 3f8048c4 bf71b9bc bf7ed606 3ee5d6a3 bfe9fa2a 3f74d653 3f0d618a bdda6fee bf7c3791 3ff47785 3fd4bba8 3f9c5d0d bf7d0a1b 3e0b7558 3f7229a1 bffca56a bfada606 bdb712db bfb32149 3eb60402 bfe3ede2 3f953880 bf8444bc bfca17dd\012answer sign complex64 - : bf7ed16e bdc491ae\012answer logabsdet float32 - : 4096c814\012answer exact_sign complex128 - : bfefda2dccbf4eea bfb89235cec8fffd\012answer exact_log2 float64 - : 401b310491bbfe0d\012answer exact_reach float64 - : 402d43f2e6264c64\012end\012case stack\012in x float64 3,3,3 : bfc4557e13f8ce30 3ffea0b6ec2fd35a bff9a6679a62039e 3ff32e7920f1126e 3ff0db8f0ca6146c bfd0f7213c92ecd8 bffc13e70c720956 3ff31f3da07d6a54 3fde9a20e8a23fc8 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000\012answer sign float64 3 : bff0000000000000 3ff0000000000000 3ff0000000000000\012answer logabsdet float64 3 : 3ffb8f1dbde85042 0000000000000000 0000000000000000\012answer exact_sign float64 3 : bff0000000000000 3ff0000000000000 3ff0000000000000\012answer exact_log2 float64 3 : 4003e130c8aec67e 0000000000000000 0000000000000000\012answer exact_reach float64 3 : 400a66b4e5984f0d 4008000000000000 4008000000000000\012end\012case stack-of-none\012in x float64 0,3,3 :\012answer sign float64 0 :\012answer logabsdet float64 0 :\012answer exact_sign float64 0 :\012answer exact_log2 float64 0 :\012answer exact_reach float64 0 :\012end\012case one-bad-in-a-stack\012in x float64 2,2,2 : 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012answer sign float64 2 : 3ff0000000000000 0000000000000000\012answer logabsdet float64 2 : 0000000000000000 fff0000000000000\012answer exact_sign float64 2 : 3ff0000000000000 0000000000000000\012answer exact_log2 float64 2 : 0000000000000000 fff0000000000000\012answer exact_reach float64 2 : 4000000000000000 4000000000000000\012end\012"}
;
string_0_sysvq0asl const slogdetCases_0_slo37xi8x1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I11642723603514787034_slo37xi8x1)}
;
