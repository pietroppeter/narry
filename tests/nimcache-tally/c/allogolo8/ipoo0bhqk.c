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
LongString_0_sysvq0asl const strlit_0_I5570548763530974159_ipoo0bhqk = {
  .fullLen_0 = IL64(41564), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function ipow\012case float64/scalar/a#0/number\012tol 0\012in x float64 - : bffe8d23ae31f328\012arg index str a\012in a bool - : 1\012arg x2 int 2\012out float64 - : 400d2b11693488db\012case float64/scalar/a#1/number\012tol 0\012in x float64 - : bffe8d23ae31f328\012arg index str a\012in a bool - : 0\012arg x2 int 2\012out float64 - : bffe8d23ae31f328\012case float64/7/a#0/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str a\012in a bool 7 : 1 1 1 1 1 1 0\012arg x2 int 2\012out float64 7 : 3febf2576cfbf9dc 3fff5498d3f40333 3fdbad7c67971766 3ffa3d2f4175fb8e 400018def6169f75 3fe9ea5693b1db36 bfd2918dc176a7c8\012case float64/7/a#1/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str a\012in a bool 7 : 0 0 0 0 0 0 0\012arg x2 int 2\012out float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012case float64/7/a#2/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str a\012in a bool 7 : 1 1 1 1 1 1 1\012arg x2 int 2\012out float64 7 : 3febf2576cfbf9dc 3fff5498d3f40333 3fdbad7c67971766 3ffa3d2f4175fb8e 400018def6169f75 3fe9ea5693b1db36 3fb58cab11856b12\012case float64/7/a#3/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str a\012in a int64 4 : 2 0 0 -1\012arg x2 int 2\012out float64 7 : 3febf2576cfbf9dc bff663b2c2e6dd3e 3fdbad7c67971766 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 3fb58cab11856b12\012case float64/7/a#4/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str a\012in a int64 2,2 : 0 1 6 -7\012arg x2 int 2\012out float64 7 : 3febf2576cfbf9dc 3fff5498d3f40333 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 3fb58cab11856b12\012case float64/7/a#5/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str a\012in a uint8 2 : 6 1\012arg x2 int 2\012out float64 7 : bfede79c2de2e4a8 3fff5498d3f40333 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 3fb58cab11856b12\012case float64/7/a#6/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str a\012in a int64 0 :\012arg x2 int 2\012out float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012case float64/7/new,a#7/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str new,a\012in a int64 2 : 3 1\012arg x2 int 2\012out float64 7 : bfede79c2de2e4a8 3fff5498d3f40333 3fe50b3895b74858 3ffa3d2f4175fb8e 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012case float64/7/a,new#8/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str a,new\012in a bool 7 : 1 1 0 1 1 0 1\012arg x2 int 2\012out float64 7 : 3febf2576cfbf9dc 3fff5498d3f40333 3fe50b3895b74858 3ffa3d2f4175fb8e 400018def6169f75 bfeccc24b6895e48 3fb58cab11856b12\012case float64/7/rest,a#9/number\012tol 0\012in x float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 bfeccc24b6895e48 bfd2918dc176a7c8\012arg index str rest,a\012in a int64 2 : 5 5\012arg x2 int 2\012out float64 7 : bfede79c2de2e4a8 bff663b2c2e6dd3e 3fe50b3895b74858 bff47d56f3994950 3ff6b22db55464c8 3fe9ea5693b1db36 bfd2918dc176a7c8\012case float64/3x4/a#0/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a\012in a bool 3,4 : 1 0 1 0 0 1 1 1 1 1 1 0\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a bff319249eb3848e 400210c51824c32d 3fc69d2002ff2f80 3fb37aa61a8283a0 3ffecda811e4cbfe 3fbeeb008a2b17b9 40062bb050f19cd4 3ff3413f5d1f82d5 3ffbb29a1275aa50 40071baf6e702058 3fed71ab1984fcfc\012case float64/3x4/a#1/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a\012in a bool 3 : 1 1 1\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a 3ff6cbde7bae1c1d 400210c51824c32d 3f9ff61f0cb89ea1 3f77b6f6aac6a533 3ffecda811e4cbfe 3fbeeb008a2b17b9 40062bb050f19cd4 3ff3413f5d1f82d5 3ffbb29a1275aa50 40071baf6e702058 3feb1799e2381e95\012case float64/3x4/_,a#2/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str _,a\012in a bool 4 : 1 0 1 1\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a bff319249eb3848e 400210c51824c32d 3f9ff61f0cb89ea1 3f77b6f6aac6a533 3ff633472cb2a178 3fbeeb008a2b17b9 40062bb050f19cd4 3ff3413f5d1f82d5 3ff50d2a60710866 40071baf6e702058 3feb1799e2381e95\012case float64/3x4/1,a#3/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str 1,a\012in a bool 4 : 1 0 1 1\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3f77b6f6aac6a533 3ff633472cb2a178 3fbeeb008a2b17b9 40062bb050f19cd4 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012case float64/3x4/a,^1#4/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a,^1\012in a bool 3 : 1 1 1\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3f9ff61f0cb89ea1 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 40062bb050f19cd4 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3feb1799e2381e95\012case float64/3x4/0..1,a#5/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str 0..1,a\012in a bool 4 : 1 0 1 1\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a bff319249eb3848e 400210c51824c32d 3f9ff61f0cb89ea1 3f77b6f6aac6a533 3ff633472cb2a178 3fbeeb008a2b17b9 40062bb050f19cd4 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012case float64/3x4/a,_|2#6/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a,_|2\012in a bool 3 : 1 1 1\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a bff319249eb3848e 400210c51824c32d 3fc69d2002ff2f80 3f77b6f6aac6a533 3ff633472cb2a178 3fbeeb008a2b17b9 3ffaa2bdf20e594c 3ff3413f5d1f82d5 3ff50d2a60710866 40071baf6e702058 3fed71ab1984fcfc\012case float64/3x4/a#7/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a\012in a bool 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012case float64/3x4/a#8/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a\012in a int64 2 : 2 0\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a 3ff6cbde7bae1c1d 400210c51824c32d 3f9ff61f0cb89ea1 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff3413f5d1f82d5 3ffbb29a1275aa50 40071baf6e702058 3feb1799e2381e95\012case float64/3x4/a#9/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a\012in a int64 4 : -1 0 2 2\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a 3ff6cbde7bae1c1d 400210c51824c32d 3f9ff61f0cb89ea1 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff3413f5d1f82d5 3ffbb29a1275aa50 40071baf6e702058 3feb1799e2381e95\012case float64/3x4/_,a#10/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str _,a\012in a int64 3 : 3 -4 1\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a 3ff6cbde7bae1c1d bff80b2b76b01648 3f9ff61f0cb89ea1 3f77b6f6aac6a533 3ffecda811e4cbfe 3fd63dd7d1e150e0 40062bb050f19cd4 3ff3413f5d1f82d5 3ffbb29a1275aa50 3ffb316a25ea9b8c 3feb1799e2381e95\012case float64/3x4/_|-1,a#11/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str _|-1,a\012in a int64 2 : 0 3\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a bff319249eb3848e bff80b2b76b01648 3f9ff61f0cb89ea1 3f77b6f6aac6a533 3ff633472cb2a178 3fd63dd7d1e150e0 40062bb050f19cd4 3ff3413f5d1f82d5 3ff50d2a60710866 3ffb316a25ea9b8c 3feb1799e2381e95\012case float64/3x4/1,a#12/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str 1,a\012in a int64 3 : 3 3 0\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3f77b6f6aac6a533 3ff633472cb2a178 3fd63dd7d1e150e0 40062bb050f19cd4 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012case float64/3x4/a,2#13/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a,2\012in a int64 2 : 2 -1\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 40071baf6e702058 3fed71ab1984fcfc\012case float64/3x4/a,1..2#14/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a,1..2\012in a int64 2 : 1 0\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 3ff6cbde7bae1c1d 400210c51824c32d 3fc69d2002ff2f80 3fb37aa61a8283a0 3ffecda811e4cbfe 3fbeeb008a2b17b9 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012case float64/3x4/_,a#15/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str _,a\012in a int64 2,2 : 0 1 2 3\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a 3ff6cbde7bae1c1d 400210c51824c32d 3f9ff61f0cb89ea1 3f77b6f6aac6a533 3ffecda811e4cbfe 3fbeeb008a2b17b9 40062bb050f19cd4 3ff3413f5d1f82d5 3ffbb29a1275aa50 40071baf6e702058 3feb1799e2381e95\012case float64/3x4/a,b#16/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a,b\012in a int64 3 : 0 2 1\012in b int64 3 : 1 -1 0\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 3ff6cbde7bae1c1d bff80b2b76b01648 3fc69d2002ff2f80 3f77b6f6aac6a533 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3feb1799e2381e95\012case float64/3x4/a,b#17/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a,b\012in a int64 2,1 : 0 -1\012in b int64 2 : 1 3\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 3ff6cbde7bae1c1d bff80b2b76b01648 3f9ff61f0cb89ea1 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ffbb29a1275aa50 3ffb316a25ea9b8c 3feb1799e2381e95\012case float64/3x4/a,b#18/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a,b\012in a int64 1 : 2\012in b int64 4 : 0 1 2 3\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff3413f5d1f82d5 3ffbb29a1275aa50 40071baf6e702058 3feb1799e2381e95\012case float64/3x4/b,a#19/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str b,a\012in a int64 2 : 0 1\012in b int64 2 : 2 2\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff3413f5d1f82d5 3ffbb29a1275aa50 3ffb316a25ea9b8c 3fed71ab1984fcfc\012case float64/3x4/a,b,new#20/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a,b,new\012in a int64 2 : 0 2\012in b int64 2 : 1 3\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 3ff6cbde7bae1c1d bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3feb1799e2381e95\012case float64/3x4/rest,a#21/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str rest,a\012in a int64 2 : 1 2\012arg x2 int 2\012out float64 3,4 : 3fe8b79e88adb838 3ff6cbde7bae1c1d 400210c51824c32d 3fc69d2002ff2f80 3fb37aa61a8283a0 3ffecda811e4cbfe 3fbeeb008a2b17b9 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ffbb29a1275aa50 40071baf6e702058 3fed71ab1984fcfc\012case float64/3x4/a,rest#22/number\012tol 0\012in x float64 3,4 : 3fe8b79e88adb838 bff319249eb3848e bff80b2b76b01648 3fc69d2002ff2f80 3fb37aa61a8283a0 3ff633472cb2a178 3fd63dd7d1e150e0 3ffaa2bdf20e594c 3ff18d59b3d61c7e 3ff50d2a60710866 3ffb316a25ea9b8c 3fed71ab1984fcfc\012arg index str a,rest\012in a bool 3 : 1 1 1\012arg x2 int 2\012out float64 3,4 : 3fe3178b6d513f3a 3ff6cbde7bae1c1d 400210c51824c32d 3f9ff61f0cb89ea1 3f77b6f6aac6a533 3ffecda811e4cbfe 3fbeeb008a2b17b9 40062bb050f19cd4 3ff3413f5d1f82d5 3ffbb29a1275aa50 40071baf6e702058 3feb1799e2381e95\012case float64/2x3x4/a#0/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str a\012in a bool 2,3,4 : 1 1 0 1 1 0 0 0 0 0 1 1 1 0 0 1 1 1 1 0 0 0 0 1\012arg x2 int 2\012out float64 2,3,4 : 40043723ab677812 3ffe73c682e768de 3ff922278f8449b8 3fe5539eda86e5d7 3fd5fca33ed7e384 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 3feabd1c030238b4 3ffb41d3057fc0fc 3f8044ecb68c0333 3ff2781a2007543c 3fff3c7e54aa57e6 3fe135f40a567c3f 3ffc812a5dbd6ae9 4000a3e66ff52a7d 3fe628d0f7638863 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3f6f30694dfbd5b2\012case float64/2x3x4/a#1/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str a\012in a bool 2,3 : 1 0 0 1 0 0\012arg x2 int 2\012out float64 2,3,4 : 40043723ab677812 3ffe73c682e768de 4003bd82448094a2 3fe5539eda86e5d7 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3f8044ecb68c0333 3ff551c0501b93ce 400e7da71fba44b5 3fe135f40a567c3f bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/_,a#2/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str _,a\012in a bool 3,4 : 0 0 0 1 1 0 1 0 1 1 0 0\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 3fe5539eda86e5d7 3fd5fca33ed7e384 3ff9dc53f1ae21be 3fddb0c50e5d6717 bfff933d7d6b54a4 3fc7462df38e252a 400c2aaaf162c70d bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 3fe135f40a567c3f 3ffc812a5dbd6ae9 bff713607d62505c 3fe628d0f7638863 3fffc003e0ce64fa 3fffb29147f33455 3ff7be677fbf5b0f bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/1,a#3/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str 1,a\012in a bool 3,4 : 0 0 0 1 1 0 1 0 1 1 0 0\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 3fe135f40a567c3f 3ffc812a5dbd6ae9 bff713607d62505c 3fe628d0f7638863 3fffc003e0ce64fa 3fffb29147f33455 3ff7be677fbf5b0f bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/a,0#4/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str a,0\012in a bool 2,3 : 1 0 0 1 0 0\012arg x2 int 2\012out float64 2,3,4 : 40043723ab677812 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3f8044ecb68c0333 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/_,a#5/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str _,a\012in a bool 3 : 0 1 0\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fd5fca33ed7e384 4004e6302cb763e1 3fddb0c50e5d6717 400f27eca066662c bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c 3ffc812a5dbd6ae9 4000a3e66ff52a7d 3fe628d0f7638863 400f8087b21a08b2 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/_,a,1..2#6/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str _,a,1..2\012in a bool 3 : 0 1 0\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 4004e6302cb763e1 3fddb0c50e5d6717 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e 4000a3e66ff52a7d 3fe628d0f7638863 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/rest,a#7/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str rest,a\012in a bool 4 : 0 1 0 0\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ffe73c682e768de 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 4004e6302cb763e1 bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 400c2aaaf162c70d bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff551c0501b93ce 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e 4000a3e66ff52a7d bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff7be677fbf5b0f bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/a#8/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str a\012in a int64 3 : 1 0 1\012arg x2 int 2\012out float64 2,3,4 : 40043723ab677812 3ffe73c682e768de 4003bd82448094a2 3fe5539eda86e5d7 3fd5fca33ed7e384 4004e6302cb763e1 3fddb0c50e5d6717 400f27eca066662c 3fc7462df38e252a 400c2aaaf162c70d 3feabd1c030238b4 3ffb41d3057fc0fc 3f8044ecb68c0333 3ff551c0501b93ce 400e7da71fba44b5 3fe135f40a567c3f 3ffc812a5dbd6ae9 4000a3e66ff52a7d 3fe628d0f7638863 400f8087b21a08b2 3fffb29147f33455 3ff7be677fbf5b0f 3f89639a08b2ac63 3f6f30694dfbd5b2\012case float64/2x3x4/_,a#9/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str _,a\012in a int64 2 : 2 -3\012arg x2 int 2\012out float64 2,3,4 : 40043723ab677812 3ffe73c682e768de 4003bd82448094a2 3fe5539eda86e5d7 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 3fc7462df38e252a 400c2aaaf162c70d 3feabd1c030238b4 3ffb41d3057fc0fc 3f8044ecb68c0333 3ff551c0501b93ce 400e7da71fba44b5 3fe135f40a567c3f bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3fffb29147f33455 3ff7be677fbf5b0f 3f89639a08b2ac63 3f6f30694dfbd5b2\012case float64/2x3x4/rest,a#10/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str rest,a\012in a int64 2 : 3 0\012arg x2 int 2\012out float64 2,3,4 : 40043723ab677812 3ff612cbcafe2a2e 3ff922278f8449b8 3fe5539eda86e5d7 3fd5fca33ed7e384 3ff9dc53f1ae21be bfe5cbac561fe7a0 400f27eca066662c 3fc7462df38e252a bffe05aff6bab4a0 bfed4055567e29bc 3ffb41d3057fc0fc 3f8044ecb68c0333 3ff2781a2007543c 3fff3c7e54aa57e6 3fe135f40a567c3f 3ffc812a5dbd6ae9 bff713607d62505c bfeaa1042abe1698 400f8087b21a08b2 3fffb29147f33455 3ff37db42c0e5c30 bfbc80e62e2a1480 3f6f30694dfbd5b2\012case float64/2x3x4/a,b#11/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str a,b\012in a int64 2 : 0 1\012in b int64 2 : 2 -1\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 3fc7462df38e252a 400c2aaaf162c70d 3feabd1c030238b4 3ffb41d3057fc0fc 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3fffb29147f33455 3ff7be677fbf5b0f 3f89639a08b2ac63 3f6f30694dfbd5b2\012case float64/2x3x4/_,a,b#12/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str _,a,b\012in a int64 3 : 0 2 2\012in b int64 3 : 3 -2 0\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 3fe5539eda86e5d7 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 3fc7462df38e252a bffe05aff6bab4a0 3feabd1c030238b4 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 3fe135f40a567c3f bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3fffb29147f33455 3ff37db42c0e5c30 3f89639a08b2ac63 3faf978a27242080\012case float64/2x3x4/1,a,b#13/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str 1,a,b\012in a int64 2 : 0 2\012in b int64 2 : 3 3\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 3fe135f40a567c3f bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3f6f30694dfbd5b2\012case float64/2x3x4/_,a,^1#14/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str _,a,^1\012in a int64 2 : 2 0\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 3fe5539eda86e5d7 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ffb41d3057fc0fc 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 3fe135f40a567c3f bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3f6f30694dfbd5b2\012case float64/2x3x4/0..0,a,b#15/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str 0..0,a,b\012in a int64 2 : 1 1\012in b int64 2,1 : 0 3\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fd5fca33ed7e384 3ff9dc53f1ae21be bfe5cbac561fe7a0 400f27eca066662c bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/a,b,_|-1#16/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str a,b,_|-1\012in a int64 2 : 1 0\012in b int64 2 : 0 2\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 3fc7462df38e252a 400c2aaaf162c70d 3feabd1c030238b4 3ffb41d3057fc0fc 3f8044ecb68c0333 3ff551c0501b93ce 400e7da71fba44b5 3fe135f40a567c3f bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/rest,1,a#17/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str rest,1,a\012in a int64 2 : 0 3\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fd5fca33ed7e384 3ff9dc53f1ae21be bfe5cbac561fe7a0 400f27eca066662c bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c 3ffc812a5dbd6ae9 bff713607d62505c bfeaa1042abe1698 400f8087b21a08b2 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/rest#18/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str rest\012arg x2 int 2\012out float64 2,3,4 : 40043723ab677812 3ffe73c682e768de 4003bd82448094a2 3fe5539eda86e5d7 3fd5fca33ed7e384 4004e6302cb763e1 3fddb0c50e5d6717 400f27eca066662c 3fc7462df38e252a 400c2aaaf162c70d 3feabd1c030238b4 3ffb41d3057fc0fc 3f8044ecb68c0333 3ff551c0501b93ce 400e7da71fba44b5 3fe135f40a567c3f 3ffc812a5dbd6ae9 4000a3e66ff52a7d 3fe628d0f7638863 400f8087b21a08b2 3fffb29147f33455 3ff7be677fbf5b0f 3f89639a08b2ac63 3f6f30694dfbd5b2\012case float64/2x3x4/rest,0#19/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str rest,0\012arg x2 int 2\012out float64 2,3,4 : 40043723ab677812 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fd5fca33ed7e384 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 3fc7462df38e252a bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3f8044ecb68c0333 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c 3ffc812a5dbd6ae9 bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3fffb29147f33455 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/0,rest,^1#20/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str 0,rest,^1\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 3fe5539eda86e5d7 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 400f27eca066662c bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ffb41d3057fc0fc 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/2x3x4/rest,new#21/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str rest,new\012arg x2 int 2\012out float64 2,3,4 : 40043723ab677812 3ffe73c682e768de 4003bd82448094a2 3fe5539eda86e5d7 3fd5fca33ed7e384 4004e6302cb763e1 3fddb0c50e5d6717 400f27eca066662c 3fc7462df38e252a 400c2aaaf162c70d 3feabd1c030238b4 3ffb41d3057fc0fc 3f8044ecb68c0333 3ff551c0501b93ce 400e7da71fba44b5 3fe135f40a567c3f 3ffc812a5dbd6ae9 4000a3e66ff52a7d 3fe628d0f7638863 400f8087b21a08b2 3fffb29147f33455 3ff7be677fbf5b0f 3f89639a08b2ac63 3f6f30694dfbd5b2\012case float64/2x3x4/1,rest#22/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str 1,rest\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3f8044ecb68c0333 3ff551c0501b93ce 400e7da71fba44b5 3fe135f40a567c3f 3ffc812a5dbd6ae9 4000a3e66ff52a7d 3fe628d0f7638863 400f8087b21a08b2 3fffb29147f33455 3ff7be677fbf5b0f 3f89639a08b2ac63 3f6f30694dfbd5b2\012case float64/2x3x4/_,1,2,rest#23/number\012tol 0\012in x float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be bfe5cbac561fe7a0 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c bfeaa1042abe1698 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012arg index str _,1,2,rest\012arg x2 int 2\012out float64 2,3,4 : 3ff96f1fdb0f60b4 3ff612cbcafe2a2e 3ff922278f8449b8 bfea1fb0e75b7e38 3fe2c18d44666d3c 3ff9dc53f1ae21be 3fddb0c50e5d6717 bfff933d7d6b54a4 bfdb4a5f770fd038 bffe05aff6bab4a0 bfed4055567e29bc 3ff4e222c5f1b404 3fb6d1270bde1280 3ff2781a2007543c 3fff3c7e54aa57e6 bfe777cad979d55c bff55b19c63ecd7e bff713607d62505c 3fe628d0f7638863 3fffc003e0ce64fa 3ff6852d5ef72e08 3ff37db42c0e5c30 bfbc80e62e2a1480 3faf978a27242080\012case float64/3x4-whole-2\012tol 0\012in x1 float64 3,4 : bfccb21002dcbf90 3fefd8d54946ff80 3ffde6e5a1d8efd0 3ff9c7db332ef526 3ffc855f7f3cf63c 3fd334b8ff2432b0 3ff31481261e9d0c bff755712aec7de0 3ff899cc67b58be6 bff12709fac520f8 3ff68e630c0a87e2 bfb9e0fe47baa4a0\012arg view str whole\012arg x2 int 2\012out float64 3,4 : 3fa9bb7ad72a29ec 3fefb1da82e465aa 400bf10240bf98c4 4004c526b4237bf9 40096b930199571c 3fb70de518cb5fd1 3ff6c0cd017a788e 400103b6d07834af 4002e995cb49b57e 3ff26354758fa088 3fffcc838197d5a5 3f84edbb3fe4698e\012case float64/3x4-every-second-2\012tol 0\012in x1 float64 3,4 : bfccb21002dcbf90 3fefd8d54946ff80 3ffde6e5a1d8efd0 3ff9c7db332ef526 3ffc855f7f3cf63c 3fd334b8ff2432b0 3ff31481261e9d0c bff755712aec7de0 3ff899cc67b58be6 bff12709fac520f8 3ff68e630c0a87e2 bfb9e0fe47baa4a0\012arg view str every-second\012arg x2 int 2\012out float64 2,4 : 3fa9bb7ad72a29ec 3fefb1da82e465aa 400bf10240bf98c4 4004c526b4237bf9 4002e995cb49b57e 3ff26354758fa088 3fffcc838197d5a5 3f84edbb3fe4698e\012case float32/3x4-whole-2\012tol 0\012in x1 float32 3,4 : 3d8eec10 3e22c493 bf3045e8 bfc28629 bfefd1b4 bfe199e4 3f1b6a0a 3f51a810 3fcb751c bf22bc74 3e820269 bf49d8ec\012arg view str whole\012arg x2 int 2\012out float32 3,4 : 3b9f9577 3ccefac2 3ef2c064 4013cf9c 4060a93a 4046cfdf 3ebcb328 3f2bb3d8 4021b2f0 3ecee61b 3d840ce5 3f1f265a\012case float32/3x4-every-second-2\012tol 0\012in x1 float32 3,4 : 3d8eec10 3e22c493 bf3045e8 bfc28629 bfefd1b4 bfe199e4 3f1b6a0a 3f51a810 3fcb751c bf22bc74 3e820269 bf49d8ec\012arg view str every-second\012arg x2 int 2\012out float32 2,4 : 3b9f9577 3ccefac2 3ef2c064 4013cf9c 4021b2f0 3ecee61b 3d840ce5 3f1f265a\012case int8/3x4-whole-2\012tol 0\012in x1 int8 3,4 : 127 -128 37 65 -96 90 66 -74 -85 46 82 -32\012arg view str whole\012arg x2 int 2\012out int8 3,4 : 1 0 89 -127 0 -92 4 100 57 68 68 0\012case int8/3x4-every-second-2\012tol 0\012in x1 int8 3,4 : 127 -128 37 65 -96 90 66 -74 -85 46 82 -32\012arg view str every-second\012arg x2 int 2\012out int8 2,4 : 1 0 89 -127 57 68 68 0\012case uint64/3x4-whole-2\012tol 0\012in x1 uint64 3,4 : 18446744073709551615 0 68 13 3 41 66 69 73 30 78 76\012arg view str whole\012arg x2 int 2\012out uint64 3,4 : 1 0 4624 169 9 1681 4356 4761 5329 900 6084 5776\012case uint64/3x4-every-second-2\012tol 0\012in x1 uint64 3,4 : 18446744073709551615 0 68 13 3 41 66 69 73 30 78 76\012arg view str every-second\012arg x2 int 2\012out uint64 2,4 : 1 0 4624 169 5329 900 6084 5776\012"}
;
string_0_sysvq0asl const ipowCases_0_ipoo0bhqk = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I5570548763530974159_ipoo0bhqk)}
;
