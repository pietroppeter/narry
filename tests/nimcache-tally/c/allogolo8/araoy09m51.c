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
LongString_0_sysvq0asl const strlit_0_I10462059288443674894_araoy09m51 = {
  .fullLen_0 = IL64(9910), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function arange\012case int64/0:5:1\012tol 0\012arg start int 0\012arg stop int 5\012arg step int 1\012out int64 5 : 0 1 2 3 4\012case int8/0:5:1\012tol 0\012arg start int 0\012arg stop int 5\012arg step int 1\012arg dtype str int8\012out int8 5 : 0 1 2 3 4\012case uint8/0:5:1\012tol 0\012arg start int 0\012arg stop int 5\012arg step int 1\012arg dtype str uint8\012out uint8 5 : 0 1 2 3 4\012case float32/0:5:1\012tol 0\012arg start int 0\012arg stop int 5\012arg step int 1\012arg dtype str float32\012out float32 5 : 00000000 3f800000 40000000 40400000 40800000\012case float64/0:5:1\012tol 0\012arg start int 0\012arg stop int 5\012arg step int 1\012arg dtype str float64\012out float64 5 : 0000000000000000 3ff0000000000000 4000000000000000 4008000000000000 4010000000000000\012case int64/2:11:3\012tol 0\012arg start int 2\012arg stop int 11\012arg step int 3\012out int64 3 : 2 5 8\012case int8/2:11:3\012tol 0\012arg start int 2\012arg stop int 11\012arg step int 3\012arg dtype str int8\012out int8 3 : 2 5 8\012case uint8/2:11:3\012tol 0\012arg start int 2\012arg stop int 11\012arg step int 3\012arg dtype str uint8\012out uint8 3 : 2 5 8\012case float32/2:11:3\012tol 0\012arg start int 2\012arg stop int 11\012arg step int 3\012arg dtype str float32\012out float32 3 : 40000000 40a00000 41000000\012case float64/2:11:3\012tol 0\012arg start int 2\012arg stop int 11\012arg step int 3\012arg dtype str float64\012out float64 3 : 4000000000000000 4014000000000000 4020000000000000\012case int64/5:0:-1\012tol 0\012arg start int 5\012arg stop int 0\012arg step int -1\012out int64 5 : 5 4 3 2 1\012case int8/5:0:-1\012tol 0\012arg start int 5\012arg stop int 0\012arg step int -1\012arg dtype str int8\012out int8 5 : 5 4 3 2 1\012case uint8/5:0:-1\012tol 0\012arg start int 5\012arg stop int 0\012arg step int -1\012arg dtype str uint8\012out uint8 5 : 5 4 3 2 1\012case float32/5:0:-1\012tol 0\012arg start int 5\012arg stop int 0\012arg step int -1\012arg dtype str float32\012out float32 5 : 40a00000 40800000 40400000 40000000 3f800000\012case float64/5:0:-1\012tol 0\012arg start int 5\012arg stop int 0\012arg step int -1\012arg dtype str float64\012out float64 5 : 4014000000000000 4010000000000000 4008000000000000 4000000000000000 3ff0000000000000\012case int64/10:-10:-3\012tol 0\012arg start int 10\012arg stop int -10\012arg step int -3\012out int64 7 : 10 7 4 1 -2 -5 -8\012case int8/10:-10:-3\012tol 0\012arg start int 10\012arg stop int -10\012arg step int -3\012arg dtype str int8\012out int8 7 : 10 7 4 1 -2 -5 -8\012case float32/10:-10:-3\012tol 0\012arg start int 10\012arg stop int -10\012arg step int -3\012arg dtype str float32\012out float32 7 : 41200000 40e00000 40800000 3f800000 c0000000 c0a00000 c1000000\012case float64/10:-10:-3\012tol 0\012arg start int 10\012arg stop int -10\012arg step int -3\012arg dtype str float64\012out float64 7 : 4024000000000000 401c000000000000 4010000000000000 3ff0000000000000 c000000000000000 c014000000000000 c020000000000000\012case int64/0:0:1\012tol 0\012arg start int 0\012arg stop int 0\012arg step int 1\012out int64 0 :\012case int8/0:0:1\012tol 0\012arg start int 0\012arg stop int 0\012arg step int 1\012arg dtype str int8\012out int8 0 :\012case uint8/0:0:1\012tol 0\012arg start int 0\012arg stop int 0\012arg step int 1\012arg dtype str uint8\012out uint8 0 :\012case float32/0:0:1\012tol 0\012arg start int 0\012arg stop int 0\012arg step int 1\012arg dtype str float32\012out float32 0 :\012case float64/0:0:1\012tol 0\012arg start int 0\012arg stop int 0\012arg step int 1\012arg dtype str float64\012out float64 0 :\012case int64/3:1:1\012tol 0\012arg start int 3\012arg stop int 1\012arg step int 1\012out int64 0 :\012case int8/3:1:1\012tol 0\012arg start int 3\012arg stop int 1\012arg step int 1\012arg dtype str int8\012out int8 0 :\012case uint8/3:1:1\012tol 0\012arg start int 3\012arg stop int 1\012arg step int 1\012arg dtype str uint8\012out uint8 0 :\012case float32/3:1:1\012tol 0\012arg start int 3\012arg stop int 1\012arg step int 1\012arg dtype str float32\012out float32 0 :\012case float64/3:1:1\012tol 0\012arg start int 3\012arg stop int 1\012arg step int 1\012arg dtype str float64\012out float64 0 :\012case int64/-4:4:2\012tol 0\012arg start int -4\012arg stop int 4\012arg step int 2\012out int64 4 : -4 -2 0 2\012case int8/-4:4:2\012tol 0\012arg start int -4\012arg stop int 4\012arg step int 2\012arg dtype str int8\012out int8 4 : -4 -2 0 2\012case float32/-4:4:2\012tol 0\012arg start int -4\012arg stop int 4\012arg step int 2\012arg dtype str float32\012out float32 4 : c0800000 c0000000 00000000 40000000\012case float64/-4:4:2\012tol 0\012arg start int -4\012arg stop int 4\012arg step int 2\012arg dtype str float64\012out float64 4 : c010000000000000 c000000000000000 0000000000000000 4000000000000000\012case int64/0:100:7\012tol 0\012arg start int 0\012arg stop int 100\012arg step int 7\012out int64 15 : 0 7 14 21 28 35 42 49 56 63 70 77 84 91 98\012case int8/0:100:7\012tol 0\012arg start int 0\012arg stop int 100\012arg step int 7\012arg dtype str int8\012out int8 15 : 0 7 14 21 28 35 42 49 56 63 70 77 84 91 98\012case uint8/0:100:7\012tol 0\012arg start int 0\012arg stop int 100\012arg step int 7\012arg dtype str uint8\012out uint8 15 : 0 7 14 21 28 35 42 49 56 63 70 77 84 91 98\012case float32/0:100:7\012tol 0\012arg start int 0\012arg stop int 100\012arg step int 7\012arg dtype str float32\012out float32 15 : 00000000 40e00000 41600000 41a80000 41e00000 420c0000 42280000 42440000 42600000 427c0000 428c0000 429a0000 42a80000 42b60000 42c40000\012case float64/0:100:7\012tol 0\012arg start int 0\012arg stop int 100\012arg step int 7\012arg dtype str float64\012out float64 15 : 0000000000000000 401c000000000000 402c000000000000 4035000000000000 403c000000000000 4041800000000000 4045000000000000 4048800000000000 404c000000000000 404f800000000000 4051800000000000 4053400000000000 4055000000000000 4056c00000000000 4058800000000000\012case float64/0.0:1.0:0.1\012tol 0\012arg start float 0000000000000000\012arg stop float 3ff0000000000000\012arg step float 3fb999999999999a\012out float64 10 : 0000000000000000 3fb999999999999a 3fc999999999999a 3fd3333333333334 3fd999999999999a 3fe0000000000000 3fe3333333333334 3fe6666666666667 3fe999999999999a 3feccccccccccccd\012case float32/0.0:1.0:0.1\012tol 0\012arg start float 0000000000000000\012arg stop float 3ff0000000000000\012arg step float 3fb999999999999a\012arg dtype str float32\012out float32 10 : 00000000 3dcccccd 3e4ccccd 3e99999a 3ecccccd 3f000000 3f19999a 3f333333 3f4ccccd 3f666667\012case float64/1.0:2.0:0.1\012tol 0\012arg start float 3ff0000000000000\012arg stop float 4000000000000000\012arg step float 3fb999999999999a\012out float64 10 : 3ff0000000000000 3ff199999999999a 3ff3333333333334 3ff4ccccccccccce 3ff6666666666668 3ff8000000000002 3ff999999999999c 3ffb333333333336 3ffcccccccccccd0 3ffe66666666666a\012case float32/1.0:2.0:0.1\012tol 0\012arg start float 3ff0000000000000\012arg stop float 4000000000000000\012arg step float 3fb999999999999a\012arg dtype str float32\012out float32 10 : 3f800000 3f8ccccd 3f99999a 3fa66667 3fb33334 3fc00001 3fccccce 3fd9999b 3fe66668 3ff33335\012case float64/0.0:1.0:0.25\012tol 0\012arg start float 0000000000000000\012arg stop float 3ff0000000000000\012arg step float 3fd0000000000000\012out float64 4 : 0000000000000000 3fd0000000000000 3fe0000000000000 3fe8000000000000\012case float32/0.0:1.0:0.25\012tol 0\012arg start float 0000000000000000\012arg stop float 3ff0000000000000\012arg step float 3fd0000000000000\012arg dtype str float32\012out float32 4 : 00000000 3e800000 3f000000 3f400000\012case float64/1.0:0.0:-0.3\012tol 0\012arg start float 3ff0000000000000\012arg stop float 0000000000000000\012arg step float bfd3333333333333\012out float64 4 : 3ff0000000000000 3fe6666666666666 3fd9999999999998 3fb9999999999990\012case float32/1.0:0.0:-0.3\012tol 0\012arg start float 3ff0000000000000\012arg stop float 0000000000000000\012arg step float bfd3333333333333\012arg dtype str float32\012out float32 4 : 3f800000 3f333333 3ecccccc 3dccccc8\012case float64/0.5:10.0:1.5\012tol 0\012arg start float 3fe0000000000000\012arg stop float 4024000000000000\012arg step float 3ff8000000000000\012out float64 7 : 3fe0000000000000 4000000000000000 400c000000000000 4014000000000000 401a000000000000 4020000000000000 4023000000000000\012case float32/0.5:10.0:1.5\012tol 0\012arg start float 3fe0000000000000\012arg stop float 4024000000000000\012arg step float 3ff8000000000000\012arg dtype str float32\012out float32 7 : 3f000000 40000000 40600000 40a00000 40d00000 41000000 41180000\012case float64/-1.0:1.0:0.3333333333333333\012tol 0\012arg start float bff0000000000000\012arg stop float 3ff0000000000000\012arg step float 3fd5555555555555\012out float64 6 : bff0000000000000 bfe5555555555556 bfd5555555555558 bcb0000000000000 3fd5555555555550 3fe5555555555552\012case float32/-1.0:1.0:0.3333333333333333\012tol 0\012arg start float bff0000000000000\012arg stop float 3ff0000000000000\012arg step float 3fd5555555555555\012arg dtype str float32\012out float32 6 : bf800000 bf2aaaab beaaaaac b3800000 3eaaaaa8 3f2aaaa8\012case float64/0.0:0.0:0.5\012tol 0\012arg start float 0000000000000000\012arg stop float 0000000000000000\012arg step float 3fe0000000000000\012out float64 0 :\012case float32/0.0:0.0:0.5\012tol 0\012arg start float 0000000000000000\012arg stop float 0000000000000000\012arg step float 3fe0000000000000\012arg dtype str float32\012out float32 0 :\012case float64/1000000.0:1000001.0:0.1\012tol 0\012arg start float 412e848000000000\012arg stop float 412e848200000000\012arg step float 3fb999999999999a\012out float64 10 : 412e848000000000 412e848033333333 412e848066666666 412e848099999999 412e8480cccccccc 412e8480ffffffff 412e848133333332 412e848166666665 412e848199999998 412e8481cccccccb\012case float32/1000000.0:1000001.0:0.1\012tol 0\012arg start float 412e848000000000\012arg stop float 412e848200000000\012arg step float 3fb999999999999a\012arg dtype str float32\012out float32 10 : 49742400 49742402 49742404 49742406 49742408 4974240a 4974240c 4974240e 49742410 49742412\012case float64/0.1:0.7:0.1\012tol 0\012arg start float 3fb999999999999a\012arg stop float 3fe6666666666666\012arg step float 3fb999999999999a\012out float64 6 : 3fb999999999999a 3fc999999999999a 3fd3333333333334 3fd999999999999a 3fe0000000000000 3fe3333333333333\012case float32/0.1:0.7:0.1\012tol 0\012arg start float 3fb999999999999a\012arg stop float 3fe6666666666666\012arg step float 3fb999999999999a\012arg dtype str float32\012out float32 6 : 3dcccccd 3e4ccccd 3e99999a 3ecccccd 3f000000 3f19999a\012case float64/3.0:3.5:1.0\012tol 0\012arg start float 4008000000000000\012arg stop float 400c000000000000\012arg step float 3ff0000000000000\012out float64 1 : 4008000000000000\012case float32/3.0:3.5:1.0\012tol 0\012arg start float 4008000000000000\012arg stop float 400c000000000000\012arg step float 3ff0000000000000\012arg dtype str float32\012out float32 1 : 40400000\012"}
;
string_0_sysvq0asl const arangeCases_0_araoy09m51 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I10462059288443674894_araoy09m51)}
;
