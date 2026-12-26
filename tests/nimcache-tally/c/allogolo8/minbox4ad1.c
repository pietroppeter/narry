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
LongString_0_sysvq0asl const strlit_0_I6433425127185998729_minbox4ad1 = {
  .fullLen_0 = IL64(75555), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function minimum\012case bool/all\012tol 0\012in x1 bool 4 : 0 0 1 1\012in x2 bool 4 : 0 1 0 1\012out bool 4 : 0 0 0 1\012case int8/edges\012tol 0\012in x1 int8 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 127 127 127 127 127 127 127 127 127 127 127 127 127 127 127 127 126 126 126 126 126 126 126 126 126 126 126 126 126 126 126 126 63 63 63 63 63 63 63 63 63 63 63 63 63 63 63 63 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127\012in x2 int8 256 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127\012out int8 256 : 0 0 0 0 0 0 0 0 0 -1 -2 -3 -7 -10 -128 -127 0 1 1 1 1 1 1 1 1 -1 -2 -3 -7 -10 -128 -127 0 1 2 2 2 2 2 2 2 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 3 3 3 3 3 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 7 7 7 7 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 10 10 10 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 126 126 63 -1 -2 -3 -7 -10 -128 -127 0 1 2 3 7 10 63 63 63 -1 -2 -3 -7 -10 -128 -127 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -3 -7 -10 -128 -127 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -7 -10 -128 -127 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -10 -128 -127 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -128 -127 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -128 -127 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -128 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -127 -128 -127\012case int8/broadcast\012tol 0\012in x1 int8 3,1 : 127 -128 5\012in x2 int8 4 : 127 -128 72 21\012out int8 3,4 : 127 -128 72 21 -128 -128 -128 -128 5 -128 5 5\012case int16/edges\012tol 0\012in x1 int16 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32767 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 32766 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 16383 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767\012in x2 int16 256 : 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767\012out int16 256 : 0 0 0 0 0 0 0 0 0 -1 -2 -3 -7 -10 -32768 -32767 0 1 1 1 1 1 1 1 1 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 2 2 2 2 2 2 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 3 3 3 3 3 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 7 7 7 7 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 10 10 10 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 32766 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 0 1 2 3 7 10 16383 16383 16383 -1 -2 -3 -7 -10 -32768 -32767 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -3 -7 -10 -32768 -32767 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -7 -10 -32768 -32767 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -10 -32768 -32767 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -32768 -32767 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -32768 -32767 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32768 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32767 -32768 -32767\012case int16/broadcast\012tol 0\012in x1 int16 3,1 : 32767 -32768 12\012in x2 int16 4 : 32767 -32768 -79 -52\012out int16 3,4 : 32767 -32768 -79 -52 -32768 -32768 -32768 -32768 12 -32768 -79 -52\012case int32/edges\012tol 0\012in x1 int32 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 2147483646 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 1073741823 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647\012in x2 int32 256 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647\012out int32 256 : 0 0 0 0 0 0 0 0 0 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 1 1 1 1 1 1 1 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 2 2 2 2 2 2 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 3 3 3 3 3 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 7 7 7 7 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 10 10 10 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 2147483646 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 0 1 2 3 7 10 1073741823 1073741823 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -3 -7 -10 -2147483648 -2147483647 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -7 -10 -2147483648 -2147483647 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -10 -2147483648 -2147483647 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -2147483648 -2147483647 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -2147483648 -2147483647 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483648 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483647 -2147483648 -2147483647\012case int32/broadcast\012tol 0\012in x1 int32 3,1 : 2147483647 -2147483648 -54\012in x2 int32 4 : 2147483647 -2147483648 -97 65\012out int32 3,4 : 2147483647 -2147483648 -97 65 -2147483648 -2147483648 -2147483648 -2147483648 -54 -2147483648 -97 -54\012case int64/edges\012tol 0\012in x1 int64 256 : 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 10 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 9223372036854775806 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 4611686018427387903 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807\012in x2 int64 256 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807\012out int64 256 : 0 0 0 0 0 0 0 0 0 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 1 1 1 1 1 1 1 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 2 2 2 2 2 2 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 3 3 3 3 3 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 7 7 7 7 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 10 10 10 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 9223372036854775806 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 0 1 2 3 7 10 4611686018427387903 4611686018427387903 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -3 -7 -10 -9223372036854775808 -9223372036854775807 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -7 -10 -9223372036854775808 -9223372036854775807 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -10 -9223372036854775808 -9223372036854775807 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775807 -9223372036854775808 -9223372036854775807\012case int64/broadcast\012tol 0\012in x1 int64 3,1 : 9223372036854775807 -9223372036854775808 -70\012in x2 int64 4 : 9223372036854775807 -9223372036854775808 64 44\012out int64 3,4 : 9223372036854775807 -9223372036854775808 64 44 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -70 -9223372036854775808 -70 -70\012case uint8/edges\012tol 0\012in x1 uint8 81 : 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 255 255 255 255 255 255 255 255 255 254 254 254 254 254 254 254 254 254 127 127 127 127 127 127 127 127 127\012in x2 uint8 81 : 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 255 254 127\012out uint8 81 : 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 0 1 2 2 2 2 2 2 2 0 1 2 3 3 3 3 3 3 0 1 2 3 7 7 7 7 7 0 1 2 3 7 10 10 10 10 0 1 2 3 7 10 255 254 127 0 1 2 3 7 10 254 254 127 0 1 2 3 7 10 127 127 127\012case uint8/broadcast\012tol 0\012in x1 uint8 3,1 : 255 0 17\012in x2 uint8 4 : 255 0 65 5\012out uint8 3,4 : 255 0 65 5 0 0 0 0 17 0 17 5\012case uint16/edges\012tol 0\012in x1 uint16 81 : 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 65535 65535 65535 65535 65535 65535 65535 65535 65535 65534 65534 65534 65534 65534 65534 65534 65534 65534 32767 32767 32767 32767 32767 32767 32767 32767 32767\012in x2 uint16 81 : 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65535 65534 32767\012out uint16 81 : 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 0 1 2 2 2 2 2 2 2 0 1 2 3 3 3 3 3 3 0 1 2 3 7 7 7 7 7 0 1 2 3 7 10 10 10 10 0 1 2 3 7 10 65535 65534 32767 0 1 2 3 7 10 65534 65534 32767 0 1 2 3 7 10 32767 32767 32767\012case uint16/broadcast\012tol 0\012in x1 uint16 3,1 : 65535 0 88\012in x2 uint16 4 : 65535 0 66 80\012out uint16 3,4 : 65535 0 66 80 0 0 0 0 88 0 66 80\012case uint32/edges\012tol 0\012in x1 uint32 81 : 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 4294967295 4294967295 4294967295 4294967295 4294967295 4294967295 4294967295 4294967295 4294967295 4294967294 4294967294 4294967294 4294967294 4294967294 4294967294 4294967294 4294967294 4294967294 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647 2147483647\012in x2 uint32 81 : 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967295 4294967294 2147483647\012out uint32 81 : 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 0 1 2 2 2 2 2 2 2 0 1 2 3 3 3 3 3 3 0 1 2 3 7 7 7 7 7 0 1 2 3 7 10 10 10 10 0 1 2 3 7 10 4294967295 4294967294 2147483647 0 1 2 3 7 10 4294967294 4294967294 2147483647 0 1 2 3 7 10 2147483647 2147483647 2147483647\012case uint32/broadcast\012tol 0\012in x1 uint32 3,1 : 4294967295 0 58\012in x2 uint32 4 : 4294967295 0 85 85\012out uint32 3,4 : 4294967295 0 85 85 0 0 0 0 58 0 58 58\012case uint64/edges\012tol 0\012in x1 uint64 81 : 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 3 3 3 3 3 3 3 3 3 7 7 7 7 7 7 7 7 7 10 10 10 10 10 10 10 10 10 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 18446744073709551614 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807\012in x2 uint64 81 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807\012out uint64 81 : 0 0 0 0 0 0 0 0 0 0 1 1 1 1 1 1 1 1 0 1 2 2 2 2 2 2 2 0 1 2 3 3 3 3 3 3 0 1 2 3 7 7 7 7 7 0 1 2 3 7 10 10 10 10 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 0 1 2 3 7 10 18446744073709551614 18446744073709551614 9223372036854775807 0 1 2 3 7 10 9223372036854775807 9223372036854775807 9223372036854775807\012case uint64/broadcast\012tol 0\012in x1 uint64 3,1 : 18446744073709551615 0 42\012in x2 uint64 4 : 18446744073709551615 0 93 37\012out uint64 3,4 : 18446744073709551615 0 93 37 0 0 0 0 42 0 42 37\012case float32/edges\012tol 0\012in x1 float32 576 : 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3f000000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 3fc00000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 40200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 40400000 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 40490fdb 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 402df854 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff 7f7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00800000 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 00000001 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 34000000 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 3f800001 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000000 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 4b000002 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000\012in x2 float32 576 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000\012out float32 576 : 00000000 80000000 00000000 bf800000 00000000 00000000 00000000 00000000 c0200000 00000000 00000000 00000000 00000000 00000000 ff7fffff 00000000 00000000 00000000 00000000 00000000 00000000 00000000 ff800000 7fc00000 00000000 80000000 80000000 bf800000 80000000 80000000 80000000 80000000 c0200000 80000000 80000000 80000000 80000000 80000000 ff7fffff 80000000 80000000 80000000 80000000 80000000 80000000 80000000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3f800000 3f800000 c0200000 3f800000 3eaaaaab 3f800000 3f800000 3f800000 ff7fffff 00800000 00000001 34000000 3f800000 3f800000 3f800000 3f800000 ff800000 7fc00000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 c0200000 bf800000 bf800000 bf800000 bf800000 bf800000 ff7fffff bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 bf800000 ff800000 7fc00000 00000000 80000000 3dcccccd bf800000 3dcccccd 3dcccccd 3dcccccd 3dcccccd c0200000 3dcccccd 3dcccccd 3dcccccd 3dcccccd 3dcccccd ff7fffff 00800000 00000001 34000000 3dcccccd 3dcccccd 3dcccccd 3dcccccd ff800000 7fc00000 00000000 80000000 3f000000 bf800000 3dcccccd 3f000000 3f000000 3f000000 c0200000 3f000000 3eaaaaab 3f000000 3f000000 3f000000 ff7fffff 00800000 00000001 34000000 3f000000 3f000000 3f000000 3f000000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 3fc00000 c0200000 3fc00000 3eaaaaab 3fc00000 3fc00000 3fc00000 ff7fffff 00800000 00000001 34000000 3f800001 3fc00000 3fc00000 3fc00000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40200000 3eaaaaab 40200000 40200000 40200000 ff7fffff 00800000 00000001 34000000 3f800001 40200000 40200000 40200000 ff800000 7fc00000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 ff7fffff c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 c0200000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40400000 402df854 40400000 ff7fffff 00800000 00000001 34000000 3f800001 40400000 40400000 40400000 ff800000 7fc00000 00000000 80000000 3eaaaaab bf800000 3dcccccd 3eaaaaab 3eaaaaab 3eaaaaab c0200000 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab ff7fffff 00800000 00000001 34000000 3eaaaaab 3eaaaaab 3eaaaaab 3eaaaaab ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 40490fdb ff7fffff 00800000 00000001 34000000 3f800001 40490fdb 40490fdb 40490fdb ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 402df854 3eaaaaab 402df854 402df854 402df854 ff7fffff 00800000 00000001 34000000 3f800001 402df854 402df854 402df854 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f7fffff ff800000 7fc00000 ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff7fffff ff800000 7fc00000 00000000 80000000 00800000 bf800000 00800000 00800000 00800000 00800000 c0200000 00800000 00800000 00800000 00800000 00800000 ff7fffff 00800000 00000001 00800000 00800000 00800000 00800000 00800000 ff800000 7fc00000 00000000 80000000 00000001 bf800000 00000001 00000001 00000001 00000001 c0200000 00000001 00000001 00000001 00000001 00000001 ff7fffff 00000001 00000001 00000001 00000001 00000001 00000001 00000001 ff800000 7fc00000 00000000 80000000 34000000 bf800000 34000000 34000000 34000000 34000000 c0200000 34000000 34000000 34000000 34000000 34000000 ff7fffff 00800000 00000001 34000000 34000000 34000000 34000000 34000000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3f800001 3f800001 c0200000 3f800001 3eaaaaab 3f800001 3f800001 3f800001 ff7fffff 00800000 00000001 34000000 3f800001 3f800001 3f800001 3f800001 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 4b000000 ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000000 4b000000 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 4b000002 ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 4b000002 ff800000 7fc00000 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000\012case float32/broadcast\012tol 0\012in x1 float32 3,1 : 3fae2d9b 3fe804f1 3fa9ceab\012in x2 float32 4 : bf8a58d0 bfbd1c8f bfbf0fbc 3d65beae\012out float32 3,4 : bf8a58d0 bfbd1c8f bfbf0fbc 3d65beae bf8a58d0 bfbd1c8f bfbf0fbc 3d65beae bf8a58d0 bfbd1c8f bfbf0fbc 3d65beae\012case float64/edges\012tol 0\012in x1 float64 576 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 4004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 4008000000000000 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 400921fb54442d18 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff 7fefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000000 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 4330000000000002 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000\012in x2 float64 576 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000\012out float64 576 : 0000000000000000 8000000000000000 0000000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 c004000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 ffefffffffffffff 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 8000000000000000 bff0000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 c004000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 ffefffffffffffff 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff0000000000000 3ff0000000000000 c004000000000000 3ff0000000000000 3fd5555555555555 3ff0000000000000 3ff0000000000000 3ff0000000000000 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 fff0000000000000 7ff8000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 c004000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 ffefffffffffffff bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3fb999999999999a bff0000000000000 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a c004000000000000 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3fb999999999999a 3fb999999999999a 3fb999999999999a 3fb999999999999a fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3fe0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3fe0000000000000 3fe0000000000000 c004000000000000 3fe0000000000000 3fd5555555555555 3fe0000000000000 3fe0000000000000 3fe0000000000000 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 3ff8000000000000 c004000000000000 3ff8000000000000 3fd5555555555555 3ff8000000000000 3ff8000000000000 3ff8000000000000 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 3ff8000000000000 3ff8000000000000 3ff8000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4004000000000000 3fd5555555555555 4004000000000000 4004000000000000 4004000000000000 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4004000000000000 4004000000000000 4004000000000000 fff0000000000000 7ff8000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 ffefffffffffffff c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 c004000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 4008000000000000 4005bf0a8b145769 4008000000000000 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4008000000000000 4008000000000000 4008000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3fd5555555555555 bff0000000000000 3fb999999999999a 3fd5555555555555 3fd5555555555555 3fd5555555555555 c004000000000000 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3fd5555555555555 3fd5555555555555 3fd5555555555555 3fd5555555555555 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 400921fb54442d18 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 400921fb54442d18 400921fb54442d18 400921fb54442d18 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4005bf0a8b145769 3fd5555555555555 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4005bf0a8b145769 4005bf0a8b145769 4005bf0a8b145769 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7fefffffffffffff fff0000000000000 7ff8000000000000 ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff ffefffffffffffff fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 0010000000000000 bff0000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 c004000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 ffefffffffffffff 0010000000000000 0000000000000001 0010000000000000 0010000000000000 0010000000000000 0010000000000000 0010000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 0000000000000001 bff0000000000000 0000000000000001 0000000000000001 0000000000000001 0000000000000001 c004000000000000 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 ffefffffffffffff 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 0000000000000001 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3cb0000000000000 bff0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 c004000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 3cb0000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff0000000000001 3ff0000000000001 c004000000000000 3ff0000000000001 3fd5555555555555 3ff0000000000001 3ff0000000000001 3ff0000000000001 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 3ff0000000000001 3ff0000000000001 3ff0000000000001 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 4330000000000000 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000000 4330000000000000 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 4330000000000002 ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 4330000000000002 fff0000000000000 7ff8000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000\012case float64/broadcast\012tol 0\012in x1 float64 3,1 : 3ff1614edca0e160 bfe708e2a9e854b8 bfd1549290e5a9e0\012in x2 float64 4 : bffd723608d19208 bfffbd1043082b96 3fffe8b6aa29250e 3ff50fe0ae442492\012out float64 3,4 : bffd723608d19208 bfffbd1043082b96 3ff1614edca0e160 3ff1614edca0e160 bffd723608d19208 bfffbd1043082b96 bfe708e2a9e854b8 bfe708e2a9e854b8 bffd723608d19208 bfffbd1043082b96 bfd1549290e5a9e0 bfd1549290e5a9e0\012case number/int8/array-3\012tol 0\012in x1 int8 2,3 : 127 -128 4 -74 -66 -77\012arg x2 int 3\012out int8 2,3 : 3 -128 3 -74 -66 -77\012case number/int8/3-array\012tol 0\012arg x1 int 3\012in x2 int8 2,3 : 127 -128 4 -74 -66 -77\012out int8 2,3 : 3 -128 3 -74 -66 -77\012case number/int8/array-0.5\012tol 0\012in x1 int8 2,3 : 127 -128 4 -74 -66 -77\012arg x2 float 3fe0000000000000\012out float64 2,3 : 3fe0000000000000 c060000000000000 3fe0000000000000 c052800000000000 c050800000000000 c053400000000000\012case number/int8/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 int8 2,3 : 127 -128 4 -74 -66 -77\012out float64 2,3 : 3fe0000000000000 c060000000000000 3fe0000000000000 c052800000000000 c050800000000000 c053400000000000\012case number/int16/array-3\012tol 0\012in x1 int16 2,3 : 32767 -32768 91 17 -44 93\012arg x2 int 3\012out int16 2,3 : 3 -32768 3 3 -44 3\012case number/int16/3-array\012tol 0\012arg x1 int 3\012in x2 int16 2,3 : 32767 -32768 91 17 -44 93\012out int16 2,3 : 3 -32768 3 3 -44 3\012case number/int16/array-0.5\012tol 0\012in x1 int16 2,3 : 32767 -32768 91 17 -44 93\012arg x2 float 3fe0000000000000\012out float64 2,3 : 3fe0000000000000 c0e0000000000000 3fe0000000000000 3fe0000000000000 c046000000000000 3fe0000000000000\012case number/int16/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 int16 2,3 : 32767 -32768 91 17 -44 93\012out float64 2,3 : 3fe0000000000000 c0e0000000000000 3fe0000000000000 3fe0000000000000 c046000000000000 3fe0000000000000\012case number/int32/array-3\012tol 0\012in x1 int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg x2 int 3\012out int32 2,3 : 3 -2147483648 3 3 3 -85\012case number/int32/3-array\012tol 0\012arg x1 int 3\012in x2 int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012out int32 2,3 : 3 -2147483648 3 3 3 -85\012case number/int32/array-0.5\012tol 0\012in x1 int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg x2 float 3fe0000000000000\012out float64 2,3 : 3fe0000000000000 c1e0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 c055400000000000\012case number/int32/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012out float64 2,3 : 3fe0000000000000 c1e0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 c055400000000000\012case number/int64/array-3\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg x2 int 3\012out int64 2,3 : 3 -9223372036854775808 -77 3 3 3\012case number/int64/3-array\012tol 0\012arg x1 int 3\012in x2 int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012out int64 2,3 : 3 -9223372036854775808 -77 3 3 3\012case number/int64/array-0.5\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg x2 float 3fe0000000000000\012out float64 2,3 : 3fe0000000000000 c3e0000000000000 c053400000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/int64/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012out float64 2,3 : 3fe0000000000000 c3e0000000000000 c053400000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/uint8/array-3\012tol 0\012in x1 uint8 2,3 : 255 0 93 45 10 28\012arg x2 int 3\012out uint8 2,3 : 3 0 3 3 3 3\012case number/uint8/3-array\012tol 0\012arg x1 int 3\012in x2 uint8 2,3 : 255 0 93 45 10 28\012out uint8 2,3 : 3 0 3 3 3 3\012case number/uint8/array-0.5\012tol 0\012in x1 uint8 2,3 : 255 0 93 45 10 28\012arg x2 float 3fe0000000000000\012out float64 2,3 : 3fe0000000000000 0000000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/uint8/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 uint8 2,3 : 255 0 93 45 10 28\012out float64 2,3 : 3fe0000000000000 0000000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/uint16/array-3\012tol 0\012in x1 uint16 2,3 : 65535 0 2 63 59 11\012arg x2 int 3\012out uint16 2,3 : 3 0 2 3 3 3\012case number/uint16/3-array\012tol 0\012arg x1 int 3\012in x2 uint16 2,3 : 65535 0 2 63 59 11\012out uint16 2,3 : 3 0 2 3 3 3\012case number/uint16/array-0.5\012tol 0\012in x1 uint16 2,3 : 65535 0 2 63 59 11\012arg x2 float 3fe0000000000000\012out float64 2,3 : 3fe0000000000000 0000000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/uint16/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 uint16 2,3 : 65535 0 2 63 59 11\012out float64 2,3 : 3fe0000000000000 0000000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/uint32/array-3\012tol 0\012in x1 uint32 2,3 : 4294967295 0 82 57 10 76\012arg x2 int 3\012out uint32 2,3 : 3 0 3 3 3 3\012case number/uint32/3-array\012tol 0\012arg x1 int 3\012in x2 uint32 2,3 : 4294967295 0 82 57 10 76\012out uint32 2,3 : 3 0 3 3 3 3\012case number/uint32/array-0.5\012tol 0\012in x1 uint32 2,3 : 4294967295 0 82 57 10 76\012arg x2 float 3fe0000000000000\012out float64 2,3 : 3fe0000000000000 0000000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/uint32/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 uint32 2,3 : 4294967295 0 82 57 10 76\012out float64 2,3 : 3fe0000000000000 0000000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/uint64/array-3\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg x2 int 3\012out uint64 2,3 : 3 0 3 3 3 3\012case number/uint64/3-array\012tol 0\012arg x1 int 3\012in x2 uint64 2,3 : 18446744073709551615 0 23 38 95 26\012out uint64 2,3 : 3 0 3 3 3 3\012case number/uint64/array-0.5\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg x2 float 3fe0000000000000\012out float64 2,3 : 3fe0000000000000 0000000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/uint64/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 uint64 2,3 : 18446744073709551615 0 23 38 95 26\012out float64 2,3 : 3fe0000000000000 0000000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000 3fe0000000000000\012case number/float32/array-3\012tol 0\012in x1 float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg x2 int 3\012out float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012case number/float32/3-array\012tol 0\012arg x1 int 3\012in x2 float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012out float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012case number/float32/array-0.5\012tol 0\012in x1 float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012arg x2 float 3fe0000000000000\012out float32 2,3 : bfb4f46f 3f000000 3f000000 bfec32f6 3f000000 bfb08955\012case number/float32/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 float32 2,3 : bfb4f46f 3fe82f73 3fa8db35 bfec32f6 3fa2c29e bfb08955\012out float32 2,3 : bfb4f46f 3f000000 3f000000 bfec32f6 3f000000 bfb08955\012case number/float64/array-3\012tol 0\012in x1 float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg x2 int 3\012out float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012case number/float64/3-array\012tol 0\012arg x1 int 3\012in x2 float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012out float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012case number/float64/array-0.5\012tol 0\012in x1 float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012arg x2 float 3fe0000000000000\012out float64 2,3 : bfe904d47ea6288c 3fe0000000000000 3fe0000000000000 bff61d2ce89884c4 3fe0000000000000 3fe0000000000000\012case number/float64/0.5-array\012tol 0\012arg x1 float 3fe0000000000000\012in x2 float64 2,3 : bfe904d47ea6288c 3ff41b4425901172 3ffda27959cdea16 bff61d2ce89884c4 3ff8c028b0103084 3ffa9bce89bc2c7c\012out float64 2,3 : bfe904d47ea6288c 3fe0000000000000 3fe0000000000000 bff61d2ce89884c4 3fe0000000000000 3fe0000000000000\012"}
;
string_0_sysvq0asl const minimumCases_0_minbox4ad1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I6433425127185998729_minbox4ad1)}
;
