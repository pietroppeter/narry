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
LongString_0_sysvq0asl const strlit_0_I13823010404721077297_matxttnsx = {
  .fullLen_0 = IL64(33793), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function matrix_power\012case bool/3x3/0\012tol 0\012in x bool 3,3 : 0 0 1 0 0 1 0 0 1\012arg n int 0\012out bool 3,3 : 1 0 0 0 1 0 0 0 1\012case bool/3x3/1\012tol 0\012in x bool 3,3 : 0 0 1 0 0 1 0 0 1\012arg n int 1\012out bool 3,3 : 0 0 1 0 0 1 0 0 1\012case bool/3x3/2\012tol 0\012in x bool 3,3 : 0 0 1 0 0 1 0 0 1\012arg n int 2\012out bool 3,3 : 0 0 1 0 0 1 0 0 1\012case bool/3x3/3\012tol 0\012in x bool 3,3 : 0 0 1 0 0 1 0 0 1\012arg n int 3\012out bool 3,3 : 0 0 1 0 0 1 0 0 1\012case bool/3x3/4\012tol 0\012in x bool 3,3 : 0 0 1 0 0 1 0 0 1\012arg n int 4\012out bool 3,3 : 0 0 1 0 0 1 0 0 1\012case bool/3x3/5\012tol 0\012in x bool 3,3 : 0 0 1 0 0 1 0 0 1\012arg n int 5\012out bool 3,3 : 0 0 1 0 0 1 0 0 1\012case bool/3x3/7\012tol 0\012in x bool 3,3 : 0 0 1 0 0 1 0 0 1\012arg n int 7\012out bool 3,3 : 0 0 1 0 0 1 0 0 1\012case bool/2x2x2/0\012tol 0\012in x bool 2,2,2 : 0 1 1 1 0 0 1 0\012arg n int 0\012out bool 2,2,2 : 1 0 0 1 1 0 0 1\012case bool/2x2x2/1\012tol 0\012in x bool 2,2,2 : 0 1 1 1 0 0 1 0\012arg n int 1\012out bool 2,2,2 : 0 1 1 1 0 0 1 0\012case bool/2x2x2/2\012tol 0\012in x bool 2,2,2 : 0 1 1 1 0 0 1 0\012arg n int 2\012out bool 2,2,2 : 1 1 1 1 0 0 0 0\012case bool/2x2x2/3\012tol 0\012in x bool 2,2,2 : 0 1 1 1 0 0 1 0\012arg n int 3\012out bool 2,2,2 : 1 1 1 1 0 0 0 0\012case bool/2x2x2/4\012tol 0\012in x bool 2,2,2 : 0 1 1 1 0 0 1 0\012arg n int 4\012out bool 2,2,2 : 1 1 1 1 0 0 0 0\012case bool/2x2x2/5\012tol 0\012in x bool 2,2,2 : 0 1 1 1 0 0 1 0\012arg n int 5\012out bool 2,2,2 : 1 1 1 1 0 0 0 0\012case bool/2x2x2/7\012tol 0\012in x bool 2,2,2 : 0 1 1 1 0 0 1 0\012arg n int 7\012out bool 2,2,2 : 1 1 1 1 0 0 0 0\012case bool/1x1/0\012tol 0\012in x bool 1,1 : 0\012arg n int 0\012out bool 1,1 : 1\012case bool/1x1/1\012tol 0\012in x bool 1,1 : 0\012arg n int 1\012out bool 1,1 : 0\012case bool/1x1/2\012tol 0\012in x bool 1,1 : 0\012arg n int 2\012out bool 1,1 : 0\012case bool/1x1/3\012tol 0\012in x bool 1,1 : 0\012arg n int 3\012out bool 1,1 : 0\012case bool/1x1/4\012tol 0\012in x bool 1,1 : 0\012arg n int 4\012out bool 1,1 : 0\012case bool/1x1/5\012tol 0\012in x bool 1,1 : 0\012arg n int 5\012out bool 1,1 : 0\012case bool/1x1/7\012tol 0\012in x bool 1,1 : 0\012arg n int 7\012out bool 1,1 : 0\012case bool/0x0/0\012tol 0\012in x bool 0,0 :\012arg n int 0\012out bool 0,0 :\012case bool/0x0/1\012tol 0\012in x bool 0,0 :\012arg n int 1\012out bool 0,0 :\012case bool/0x0/2\012tol 0\012in x bool 0,0 :\012arg n int 2\012out bool 0,0 :\012case bool/0x0/3\012tol 0\012in x bool 0,0 :\012arg n int 3\012out bool 0,0 :\012case bool/0x0/4\012tol 0\012in x bool 0,0 :\012arg n int 4\012out bool 0,0 :\012case bool/0x0/5\012tol 0\012in x bool 0,0 :\012arg n int 5\012out bool 0,0 :\012case bool/0x0/7\012tol 0\012in x bool 0,0 :\012arg n int 7\012out bool 0,0 :\012case bool/0x2x2/0\012tol 0\012in x bool 0,2,2 :\012arg n int 0\012out bool 0,2,2 :\012case bool/0x2x2/1\012tol 0\012in x bool 0,2,2 :\012arg n int 1\012out bool 0,2,2 :\012case bool/0x2x2/2\012tol 0\012in x bool 0,2,2 :\012arg n int 2\012out bool 0,2,2 :\012case bool/0x2x2/3\012tol 0\012in x bool 0,2,2 :\012arg n int 3\012out bool 0,2,2 :\012case bool/0x2x2/4\012tol 0\012in x bool 0,2,2 :\012arg n int 4\012out bool 0,2,2 :\012case bool/0x2x2/5\012tol 0\012in x bool 0,2,2 :\012arg n int 5\012out bool 0,2,2 :\012case bool/0x2x2/7\012tol 0\012in x bool 0,2,2 :\012arg n int 7\012out bool 0,2,2 :\012case int8/3x3/0\012tol 0\012in x int8 3,3 : 127 -128 49 78 -97 -44 -3 -41 -74\012arg n int 0\012out int8 3,3 : 1 0 0 0 1 0 0 0 1\012case int8/3x3/1\012tol 0\012in x int8 3,3 : 127 -128 49 78 -97 -44 -3 -41 -74\012arg n int 1\012out int8 3,3 : 127 -128 49 78 -97 -44 -3 -41 -74\012case int8/3x3/2\012tol 0\012in x int8 3,3 : 127 -128 49 78 -97 -44 -3 -41 -74\012arg n int 2\012out int8 3,3 : 110 39 37 -88 -51 82 -29 -29 -35\012case int8/3x3/3\012tol 0\012in x int8 3,3 : 127 -128 49 78 -97 -44 -3 -41 -74\012arg n int 3\012out int8 3,3 : 5 76 -88 -40 49 56 48 24 -115\012case int8/3x3/4\012tol 0\012in x int8 3,3 : 127 -128 49 78 -97 -44 -3 -41 -74\012arg n int 4\012out int8 3,3 : -85 -52 85 110 119 -68 121 83 78\012case int8/3x3/5\012tol 0\012in x int8 3,3 : 127 -128 49 78 -97 -44 -3 -41 -74\012arg n int 5\012out int8 3,3 : -2 -105 25 -96 -51 66 103 -113 89\012case int8/3x3/7\012tol 0\012in x int8 3,3 : 127 -128 49 78 -97 -44 -3 -41 -74\012arg n int 7\012out int8 3,3 : 103 -56 -87 -50 15 -60 5 31 -122\012case int8/2x2x2/0\012tol 0\012in x int8 2,2,2 : 127 -128 8 -71 12 17 -43 39\012arg n int 0\012out int8 2,2,2 : 1 0 0 1 1 0 0 1\012case int8/2x2x2/1\012tol 0\012in x int8 2,2,2 : 127 -128 8 -71 12 17 -43 39\012arg n int 1\012out int8 2,2,2 : 127 -128 8 -71 12 17 -43 39\012case int8/2x2x2/2\012tol 0\012in x int8 2,2,2 : 127 -128 8 -71 12 17 -43 39\012arg n int 2\012out int8 2,2,2 : 1 0 -64 -79 -75 99 111 22\012case int8/2x2x2/3\012tol 0\012in x int8 2,2,2 : 127 -128 8 -71 12 17 -43 39\012arg n int 3\012out int8 2,2,2 : 127 -128 -56 -23 -37 26 -126 -71\012case int8/2x2x2/4\012tol 0\012in x int8 2,2,2 : 127 -128 8 -71 12 17 -43 39\012arg n int 4\012out int8 2,2,2 : 1 0 -128 97 -26 -127 5 -47\012case int8/2x2x2/5\012tol 0\012in x int8 2,2,2 : 127 -128 8 -71 12 17 -43 39\012arg n int 5\012out int8 2,2,2 : 127 -128 -120 25 29 -19 33 44\012case int8/2x2x2/7\012tol 0\012in x int8 2,2,2 : 127 -128 8 -71 12 17 -43 39\012arg n int 7\012out int8 2,2,2 : 127 -128 72 73 68 -107 105 -117\012case int8/1x1/0\012tol 0\012in x int8 1,1 : 127\012arg n int 0\012out int8 1,1 : 1\012case int8/1x1/1\012tol 0\012in x int8 1,1 : 127\012arg n int 1\012out int8 1,1 : 127\012case int8/1x1/2\012tol 0\012in x int8 1,1 : 127\012arg n int 2\012out int8 1,1 : 1\012case int8/1x1/3\012tol 0\012in x int8 1,1 : 127\012arg n int 3\012out int8 1,1 : 127\012case int8/1x1/4\012tol 0\012in x int8 1,1 : 127\012arg n int 4\012out int8 1,1 : 1\012case int8/1x1/5\012tol 0\012in x int8 1,1 : 127\012arg n int 5\012out int8 1,1 : 127\012case int8/1x1/7\012tol 0\012in x int8 1,1 : 127\012arg n int 7\012out int8 1,1 : 127\012case int8/0x0/0\012tol 0\012in x int8 0,0 :\012arg n int 0\012out int8 0,0 :\012case int8/0x0/1\012tol 0\012in x int8 0,0 :\012arg n int 1\012out int8 0,0 :\012case int8/0x0/2\012tol 0\012in x int8 0,0 :\012arg n int 2\012out int8 0,0 :\012case int8/0x0/3\012tol 0\012in x int8 0,0 :\012arg n int 3\012out int8 0,0 :\012case int8/0x0/4\012tol 0\012in x int8 0,0 :\012arg n int 4\012out int8 0,0 :\012case int8/0x0/5\012tol 0\012in x int8 0,0 :\012arg n int 5\012out int8 0,0 :\012case int8/0x0/7\012tol 0\012in x int8 0,0 :\012arg n int 7\012out int8 0,0 :\012case int8/0x2x2/0\012tol 0\012in x int8 0,2,2 :\012arg n int 0\012out int8 0,2,2 :\012case int8/0x2x2/1\012tol 0\012in x int8 0,2,2 :\012arg n int 1\012out int8 0,2,2 :\012case int8/0x2x2/2\012tol 0\012in x int8 0,2,2 :\012arg n int 2\012out int8 0,2,2 :\012case int8/0x2x2/3\012tol 0\012in x int8 0,2,2 :\012arg n int 3\012out int8 0,2,2 :\012case int8/0x2x2/4\012tol 0\012in x int8 0,2,2 :\012arg n int 4\012out int8 0,2,2 :\012case int8/0x2x2/5\012tol 0\012in x int8 0,2,2 :\012arg n int 5\012out int8 0,2,2 :\012case int8/0x2x2/7\012tol 0\012in x int8 0,2,2 :\012arg n int 7\012out int8 0,2,2 :\012case int64/3x3/0\012tol 0\012in x int64 3,3 : 9223372036854775807 -9223372036854775808 76 56 -14 -27 39 -40 -8\012arg n int 0\012out int64 3,3 : 1 0 0 0 1 0 0 0 1\012case int64/3x3/1\012tol 0\012in x int64 3,3 : 9223372036854775807 -9223372036854775808 76 56 -14 -27 39 -40 -8\012arg n int 1\012out int64 3,3 : 9223372036854775807 -9223372036854775808 76 56 -14 -27 39 -40 -8\012case int64/3x3/2\012tol 0\012in x int64 3,3 : 9223372036854775807 -9223372036854775808 76 56 -14 -27 39 -40 -8\012arg n int 2\012out int64 3,3 : 2965 9223372036854772768 9223372036854775124 -1893 1276 4850 9223372036854773217 -9223372036854774928 4108\012case int64/3x3/3\012tol 0\012in x int64 3,3 : 9223372036854775807 -9223372036854775808 76 56 -14 -27 39 -40 -8\012arg n int 3\012out int64 3,3 : -199881 -9223372036854705888 -9223372036854462916 -9223372036854513309 9223372036854563944 -217120 212083 9223372036854599168 9223372036854522268\012case int64/3x3/4\012tol 0\012in x int64 3,3 : 9223372036854775807 -9223372036854775808 76 56 -14 -27 39 -40 -8\012arg n int 4\012out int64 3,3 : 16318189 9223372036841281248 9223372036835193876 -20594563 -9223372036843124912 -9223372036827368596 -19991983 -9223372036842161248 -9223372036831859900\012case int64/3x3/5\012tol 0\012in x int64 3,3 : 9223372036854775807 -9223372036854775808 76 56 -14 -27 39 -40 -8\012arg n int 5\012out int64 3,3 : -1535708897 -9223372035882574688 -9223372035093584868 1741926007 9223372035595374784 9223372034755757132 1620127755 9223372035761535648 9223372034811464716\012case int64/3x3/7\012tol 0\012in x int64 3,3 : 9223372036854775807 -9223372036854775808 76 56 -14 -27 39 -40 -8\012arg n int 7\012out int64 3,3 : -10956999325305 -9223364577923072608 -9223359036282076740 12987414138703 9223363287267573024 9223356114513699612 12167401455827 9223363918578195488 9223357232550649452\012case int64/2x2x2/0\012tol 0\012in x int64 2,2,2 : 9223372036854775807 -9223372036854775808 73 -71 55 -76 -84 -100\012arg n int 0\012out int64 2,2,2 : 1 0 0 1 1 0 0 1\012case int64/2x2x2/1\012tol 0\012in x int64 2,2,2 : 9223372036854775807 -9223372036854775808 73 -71 55 -76 -84 -100\012arg n int 1\012out int64 2,2,2 : 9223372036854775807 -9223372036854775808 73 -71 55 -76 -84 -100\012case int64/2x2x2/2\012tol 0\012in x int64 2,2,2 : 9223372036854775807 -9223372036854775808 73 -71 55 -76 -84 -100\012arg n int 2\012out int64 2,2,2 : -9223372036854775807 0 9223372036854770552 -9223372036854770767 9409 3420 3780 16384\012case int64/2x2x2/3\012tol 0\012in x int64 2,2,2 : 9223372036854775807 -9223372036854775808 73 -71 55 -76 -84 -100\012arg n int 3\012out int64 2,2,2 : -1 -9223372036854775808 373249 9223372036854417897 230215 -1057084 -1168356 -1925680\012case int64/2x2x2/4\012tol 0\012in x int64 2,2,2 : 9223372036854775807 -9223372036854775808 73 -71 55 -76 -84 -100\012arg n int 4\012out int64 2,2,2 : 1 0 -26500752 25411681 101456881 88212060 97497540 281363056\012case int64/2x2x2/5\012tol 0\012in x int64 2,2,2 : 9223372036854775807 -9223372036854775808 73 -71 55 -76 -84 -100\012arg n int 5\012out int64 2,2,2 : 9223372036854775807 -9223372036854775808 1881553465 -1804229351 -1829684585 -16531928956 -18272132004 -35546118640\012case int64/2x2x2/7\012tol 0\012in x int64 2,2,2 : 9223372036854775807 -9223372036854775808 73 -71 55 -76 -84 -100\012arg n int 7\012out int64 2,2,2 : -1 -9223372036854775808 9484911022321 9223362941734617417 -79706193713945 -277116645295804 -306286818484836 -644878299251440\012case int64/1x1/0\012tol 0\012in x int64 1,1 : 9223372036854775807\012arg n int 0\012out int64 1,1 : 1\012case int64/1x1/1\012tol 0\012in x int64 1,1 : 9223372036854775807\012arg n int 1\012out int64 1,1 : 9223372036854775807\012case int64/1x1/2\012tol 0\012in x int64 1,1 : 9223372036854775807\012arg n int 2\012out int64 1,1 : 1\012case int64/1x1/3\012tol 0\012in x int64 1,1 : 9223372036854775807\012arg n int 3\012out int64 1,1 : 9223372036854775807\012case int64/1x1/4\012tol 0\012in x int64 1,1 : 9223372036854775807\012arg n int 4\012out int64 1,1 : 1\012case int64/1x1/5\012tol 0\012in x int64 1,1 : 9223372036854775807\012arg n int 5\012out int64 1,1 : 9223372036854775807\012case int64/1x1/7\012tol 0\012in x int64 1,1 : 9223372036854775807\012arg n int 7\012out int64 1,1 : 9223372036854775807\012case int64/0x0/0\012tol 0\012in x int64 0,0 :\012arg n int 0\012out int64 0,0 :\012case int64/0x0/1\012tol 0\012in x int64 0,0 :\012arg n int 1\012out int64 0,0 :\012case int64/0x0/2\012tol 0\012in x int64 0,0 :\012arg n int 2\012out int64 0,0 :\012case int64/0x0/3\012tol 0\012in x int64 0,0 :\012arg n int 3\012out int64 0,0 :\012case int64/0x0/4\012tol 0\012in x int64 0,0 :\012arg n int 4\012out int64 0,0 :\012case int64/0x0/5\012tol 0\012in x int64 0,0 :\012arg n int 5\012out int64 0,0 :\012case int64/0x0/7\012tol 0\012in x int64 0,0 :\012arg n int 7\012out int64 0,0 :\012case int64/0x2x2/0\012tol 0\012in x int64 0,2,2 :\012arg n int 0\012out int64 0,2,2 :\012case int64/0x2x2/1\012tol 0\012in x int64 0,2,2 :\012arg n int 1\012out int64 0,2,2 :\012case int64/0x2x2/2\012tol 0\012in x int64 0,2,2 :\012arg n int 2\012out int64 0,2,2 :\012case int64/0x2x2/3\012tol 0\012in x int64 0,2,2 :\012arg n int 3\012out int64 0,2,2 :\012case int64/0x2x2/4\012tol 0\012in x int64 0,2,2 :\012arg n int 4\012out int64 0,2,2 :\012case int64/0x2x2/5\012tol 0\012in x int64 0,2,2 :\012arg n int 5\012out int64 0,2,2 :\012case int64/0x2x2/7\012tol 0\012in x int64 0,2,2 :\012arg n int 7\012out int64 0,2,2 :\012case uint8/3x3/0\012tol 0\012in x uint8 3,3 : 255 0 0 76 26 93 80 38 24\012arg n int 0\012out uint8 3,3 : 1 0 0 0 1 0 0 0 1\012case uint8/3x3/1\012tol 0\012in x uint8 3,3 : 255 0 0 76 26 93 80 38 24\012arg n int 1\012out uint8 3,3 : 255 0 0 76 26 93 80 38 24\012case uint8/3x3/2\012tol 0\012in x uint8 3,3 : 255 0 0 76 26 93 80 38 24\012arg n int 2\012out uint8 3,3 : 1 0 0 124 114 42 120 108 14\012case uint8/3x3/3\012tol 0\012in x uint8 3,3 : 255 0 0 76 26 93 80 38 24\012arg n int 3\012out uint8 3,3 : 255 0 0 124 208 90 248 12 140\012case uint8/3x3/4\012tol 0\012in x uint8 3,3 : 255 0 0 76 26 93 80 38 24\012arg n int 4\012out uint8 3,3 : 1 0 0 100 124 0 88 0 124\012case uint8/3x3/5\012tol 0\012in x uint8 3,3 : 255 0 0 76 26 93 80 38 24\012arg n int 5\012out uint8 3,3 : 255 0 0 108 152 12 104 104 160\012case uint8/3x3/7\012tol 0\012in x uint8 3,3 : 255 0 0 76 26 93 80 38 24\012arg n int 7\012out uint8 3,3 : 255 0 0 172 192 152 200 208 208\012case uint8/2x2x2/0\012tol 0\012in x uint8 2,2,2 : 255 0 27 55 55 43 82 34\012arg n int 0\012out uint8 2,2,2 : 1 0 0 1 1 0 0 1\012case uint8/2x2x2/1\012tol 0\012in x uint8 2,2,2 : 255 0 27 55 55 43 82 34\012arg n int 1\012out uint8 2,2,2 : 255 0 27 55 55 43 82 34\012case uint8/2x2x2/2\012tol 0\012in x uint8 2,2,2 : 255 0 27 55 55 43 82 34\012arg n int 2\012out uint8 2,2,2 : 1 0 178 209 151 243 130 74\012case uint8/2x2x2/3\012tol 0\012in x uint8 2,2,2 : 255 0 27 55 55 43 82 34\012arg n int 3\012out uint8 2,2,2 : 255 0 89 231 71 163 162 170\012case uint8/2x2x2/4\012tol 0\012in x uint8 2,2,2 : 255 0 27 55 55 43 82 34\012arg n int 4\012out uint8 2,2,2 : 1 0 4 161 119 147 66 202\012case uint8/2x2x2/5\012tol 0\012in x uint8 2,2,2 : 255 0 27 55 55 43 82 34\012arg n int 5\012out uint8 2,2,2 : 255 0 247 151 167 131 226 234\012case uint8/2x2x2/7\012tol 0\012in x uint8 2,2,2 : 255 0 27 55 55 43 82 34\012arg n int 7\012out uint8 2,2,2 : 255 0 245 71 7 99 34 42\012case uint8/1x1/0\012tol 0\012in x uint8 1,1 : 255\012arg n int 0\012out uint8 1,1 : 1\012case uint8/1x1/1\012tol 0\012in x uint8 1,1 : 255\012arg n int 1\012out uint8 1,1 : 255\012case uint8/1x1/2\012tol 0\012in x uint8 1,1 : 255\012arg n int 2\012out uint8 1,1 : 1\012case uint8/1x1/3\012tol 0\012in x uint8 1,1 : 255\012arg n int 3\012out uint8 1,1 : 255\012case uint8/1x1/4\012tol 0\012in x uint8 1,1 : 255\012arg n int 4\012out uint8 1,1 : 1\012case uint8/1x1/5\012tol 0\012in x uint8 1,1 : 255\012arg n int 5\012out uint8 1,1 : 255\012case uint8/1x1/7\012tol 0\012in x uint8 1,1 : 255\012arg n int 7\012out uint8 1,1 : 255\012case uint8/0x0/0\012tol 0\012in x uint8 0,0 :\012arg n int 0\012out uint8 0,0 :\012case uint8/0x0/1\012tol 0\012in x uint8 0,0 :\012arg n int 1\012out uint8 0,0 :\012case uint8/0x0/2\012tol 0\012in x uint8 0,0 :\012arg n int 2\012out uint8 0,0 :\012case uint8/0x0/3\012tol 0\012in x uint8 0,0 :\012arg n int 3\012out uint8 0,0 :\012case uint8/0x0/4\012tol 0\012in x uint8 0,0 :\012arg n int 4\012out uint8 0,0 :\012case uint8/0x0/5\012tol 0\012in x uint8 0,0 :\012arg n int 5\012out uint8 0,0 :\012case uint8/0x0/7\012tol 0\012in x uint8 0,0 :\012arg n int 7\012out uint8 0,0 :\012case uint8/0x2x2/0\012tol 0\012in x uint8 0,2,2 :\012arg n int 0\012out uint8 0,2,2 :\012case uint8/0x2x2/1\012tol 0\012in x uint8 0,2,2 :\012arg n int 1\012out uint8 0,2,2 :\012case uint8/0x2x2/2\012tol 0\012in x uint8 0,2,2 :\012arg n int 2\012out uint8 0,2,2 :\012case uint8/0x2x2/3\012tol 0\012in x uint8 0,2,2 :\012arg n int 3\012out uint8 0,2,2 :\012case uint8/0x2x2/4\012tol 0\012in x uint8 0,2,2 :\012arg n int 4\012out uint8 0,2,2 :\012case uint8/0x2x2/5\012tol 0\012in x uint8 0,2,2 :\012arg n int 5\012out uint8 0,2,2 :\012case uint8/0x2x2/7\012tol 0\012in x uint8 0,2,2 :\012arg n int 7\012out uint8 0,2,2 :\012case float32/3x3/0\012tol 0\012in x float32 3,3 : 40000000 40000000 40800000 40400000 40400000 40000000 40400000 40000000 40800000\012arg n int 0\012out float32 3,3 : 3f800000 00000000 00000000 00000000 3f800000 00000000 00000000 00000000 3f800000\012case float32/3x3/1\012tol 0\012in x float32 3,3 : 40000000 40000000 40800000 40400000 40400000 40000000 40400000 40000000 40800000\012arg n int 1\012out float32 3,3 : 40000000 40000000 40800000 40400000 40400000 40000000 40400000 40000000 40800000\012case float32/3x3/2\012tol 0\012in x float32 3,3 : 40000000 40000000 40800000 40400000 40400000 40000000 40400000 40000000 40800000\012arg n int 2\012out float32 3,3 : 41b00000 41900000 41e00000 41a80000 41980000 41d00000 41c00000 41a00000 42000000\012case float32/3x3/3\012tol 0\012in x float32 3,3 : 40000000 40000000 40800000 40400000 40400000 40000000 40400000 40000000 40800000\012arg n int 3\012out float32 3,3 : 43360000 431a0000 436c0000 43310000 43170000 43620000 434c0000 432c0000 43840000\012case float32/3x3/4\012tol 0\012in x float32 3,3 : 40000000 40000000 40800000 40400000 40400000 40000000 40400000 40000000 40800000\012arg n int 4\012out float32 3,3 : 44bfc000 44a24000 44f78000 44b9a000 449d6000 44ef4000 44d68000 44b58000 450a8000\012case float32/3x3/5\012tol 0\012in x float32 3,3 : 40000000 40000000 40800000 40400000 40400000 40000000 40400000 40000000 40800000\012arg n int 5\012out float32 3,3 : 46499800 462aa800 46821800 46432400 46253c00 467bc800 46619000 463ef000 46919000\012case float32/3x3/7\012tol 0\012in x float32 3,3 : 40000000 40000000 40800000 40400000 40400000 40000000 40400000 40000000 40800000\012arg n int 7\012out float32 3,3 : 495edd60 493caba0 498fcf60 4957b710 49369e70 498b3210 49795c40 495319c0 49a0e840\012case float32/2x2x2/0\012tol 0\012in x float32 2,2,2 : 40000000 40000000 3f800000 3f800000 3f800000 3f800000 40400000 40400000\012arg n int 0\012out float32 2,2,2 : 3f800000 00000000 00000000 3f800000 3f800000 00000000 00000000 3f800000\012case float32/2x2x2/1\012tol 0\012in x float32 2,2,2 : 40000000 40000000 3f800000 3f800000 3f800000 3f800000 40400000 40400000\012arg n int 1\012out float32 2,2,2 : 40000000 40000000 3f800000 3f800000 3f800000 3f800000 40400000 40400000\012case float32/2x2x2/2\012tol 0\012in x float32 2,2,2 : 40000000 40000000 3f800000 3f800000 3f800000 3f800000 40400000 40400000\012arg n int 2\012out float32 2,2,2 : 40c00000 40c00000 40400000 40400000 40800000 40800000 41400000 41400000\012case float32/2x2x2/3\012tol 0\012in x float32 2,2,2 : 40000000 40000000 3f800000 3f800000 3f800000 3f800000 40400000 40400000\012arg n int 3\012out float32 2,2,2 : 41900000 41900000 41100000 41100000 41800000 41800000 42400000 42400000\012case float32/2x2x2/4\012tol 0\012in x float32 2,2,2 : 40000000 40000000 3f800000 3f800000 3f800000 3f800000 40400000 40400000\012arg n int 4\012out float32 2,2,2 : 42580000 42580000 41d80000 41d80000 42800000 42800000 43400000 43400000\012case float32/2x2x2/5\012tol 0\012in x float32 2,2,2 : 40000000 40000000 3f800000 3f800000 3f800000 3f800000 40400000 40400000\012arg n int 5\012out float32 2,2,2 : 43220000 43220000 42a20000 42a20000 43800000 43800000 44400000 44400000\012case float32/2x2x2/7\012tol 0\012in x float32 2,2,2 : 40000000 40000000 3f800000 3f800000 3f800000 3f800000 40400000 40400000\012arg n int 7\012out float32 2,2,2 : 44b64000 44b64000 44364000 44364000 45800000 45800000 46400000 46400000\012case float32/1x1/0\012tol 0\012in x float32 1,1 : 40000000\012arg n int 0\012out float32 1,1 : 3f800000\012case float32/1x1/1\012tol 0\012in x float32 1,1 : 40000000\012arg n int 1\012out float32 1,1 : 40000000\012case float32/1x1/2\012tol 0\012in x float32 1,1 : 40000000\012arg n int 2\012out float32 1,1 : 40800000\012case float32/1x1/3\012tol 0\012in x float32 1,1 : 40000000\012arg n int 3\012out float32 1,1 : 41000000\012case float32/1x1/4\012tol 0\012in x float32 1,1 : 40000000\012arg n int 4\012out float32 1,1 : 41800000\012case float32/1x1/5\012tol 0\012in x float32 1,1 : 40000000\012arg n int 5\012out float32 1,1 : 42000000\012case float32/1x1/7\012tol 0\012in x float32 1,1 : 40000000\012arg n int 7\012out float32 1,1 : 43000000\012case float32/0x0/0\012tol 0\012in x float32 0,0 :\012arg n int 0\012out float32 0,0 :\012case float32/0x0/1\012tol 0\012in x float32 0,0 :\012arg n int 1\012out float32 0,0 :\012case float32/0x0/2\012tol 0\012in x float32 0,0 :\012arg n int 2\012out float32 0,0 :\012case float32/0x0/3\012tol 0\012in x float32 0,0 :\012arg n int 3\012out float32 0,0 :\012case float32/0x0/4\012tol 0\012in x float32 0,0 :\012arg n int 4\012out float32 0,0 :\012case float32/0x0/5\012tol 0\012in x float32 0,0 :\012arg n int 5\012out float32 0,0 :\012case float32/0x0/7\012tol 0\012in x float32 0,0 :\012arg n int 7\012out float32 0,0 :\012case float32/0x2x2/0\012tol 0\012in x float32 0,2,2 :\012arg n int 0\012out float32 0,2,2 :\012case float32/0x2x2/1\012tol 0\012in x float32 0,2,2 :\012arg n int 1\012out float32 0,2,2 :\012case float32/0x2x2/2\012tol 0\012in x float32 0,2,2 :\012arg n int 2\012out float32 0,2,2 :\012case float32/0x2x2/3\012tol 0\012in x float32 0,2,2 :\012arg n int 3\012out float32 0,2,2 :\012case float32/0x2x2/4\012tol 0\012in x float32 0,2,2 :\012arg n int 4\012out float32 0,2,2 :\012case float32/0x2x2/5\012tol 0\012in x float32 0,2,2 :\012arg n int 5\012out float32 0,2,2 :\012case float32/0x2x2/7\012tol 0\012in x float32 0,2,2 :\012arg n int 7\012out float32 0,2,2 :\012case float32/positive/2\012tol 8\012in x float32 3,3 : 3f6fe569 3f9257ce 3faf58de 3f1491e1 3f1dd0dd 3f9cbd32 3f9aea34 3f2e0bd8 3f0ea695\012arg n int 2\012out float32 3,3 : 404cc67e 402d4870 405c9ce8 40188d35 3ff022ec 400edd12 400cff9a 400ba07a 4033431b\012case float32/positive/3\012tol 8\012in x float32 3,3 : 3f6fe569 3f9257ce 3faf58de 3f1491e1 3f1dd0dd 3f9cbd32 3f9aea34 3f2e0bd8 3f0ea695\012arg n int 3\012out float32 3,3 : 410bdd78 40f57744 4119e923 40c0c536 40acc7a0 40d9cea7 40d70f07 40b893c1 40e80297\012case float32/positive/6\012tol 8\012in x float32 3,3 : 3f6fe569 3f9257ce 3faf58de 3f1491e1 3f1dd0dd 3f9cbd32 3f9aea34 3f2e0bd8 3f0ea695\012arg n int 6\012out float32 3,3 : 433b45ce 4323f524 434e0b37 4302edf7 42e53ed3 43100c41 430e38ce 42f90846 431c79a6\012case float32/positive/10\012tol 8\012in x float32 3,3 : 3f6fe569 3f9257ce 3faf58de 3f1491e1 3f1dd0dd 3f9cbd32 3f9aea34 3f2e0bd8 3f0ea695\012arg n int 10\012out float32 3,3 : 462df55b 46184c90 463f6471 45f33c53 45d4f35f 4605ce65 46041c2f 45e7528b 4611599a\012case float64/3x3/0\012tol 0\012in x float64 3,3 : 4000000000000000 4000000000000000 4008000000000000 0000000000000000 4000000000000000 3ff0000000000000 3ff0000000000000 4008000000000000 3ff0000000000000\012arg n int 0\012out float64 3,3 : 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000\012case float64/3x3/1\012tol 0\012in x float64 3,3 : 4000000000000000 4000000000000000 4008000000000000 0000000000000000 4000000000000000 3ff0000000000000 3ff0000000000000 4008000000000000 3ff0000000000000\012arg n int 1\012out float64 3,3 : 4000000000000000 4000000000000000 4008000000000000 0000000000000000 4000000000000000 3ff0000000000000 3ff0000000000000 4008000000000000 3ff0000000000000\012case float64/3x3/2\012tol 0\012in x float64 3,3 : 4000000000000000 4000000000000000 4008000000000000 0000000000000000 4000000000000000 3ff0000000000000 3ff0000000000000 4008000000000000 3ff0000000000000\012arg n int 2\012out float64 3,3 : 401c000000000000 4031000000000000 4026000000000000 3ff0000000000000 401c000000000000 4008000000000000 4008000000000000 4026000000000000 401c000000000000\012case float64/3x3/3\012tol 0\012in x float64 3,3 : 4000000000000000 4000000000000000 4008000000000000 0000000000000000 4000000000000000 3ff0000000000000 3ff0000000000000 4008000000000000 3ff0000000000000\012arg n int 3\012out float64 3,3 : 4039000000000000 4054400000000000 4048800000000000 4014000000000000 4039000000000000 402a000000000000 402a000000000000 4048800000000000 403b000000000000\012case float64/3x3/4\012tol 0\012in x float64 3,3 : 4000000000000000 4000000000000000 4008000000000000 0000000000000000 4000000000000000 3ff0000000000000 3ff0000000000000 4008000000000000 3ff0000000000000\012arg n int 4\012out float64 3,3 : 4058c00000000000 4076700000000000 4069a00000000000 4037000000000000 4058c00000000000 404a800000000000 404a800000000000 4069a00000000000 405cc00000000000\012case float64/3x3/5\012tol 0\012in x float64 3,3 : 4000000000000000 4000000000000000 4008000000000000 0000000000000000 4000000000000000 3ff0000000000000 3ff0000000000000 4008000000000000 3ff0000000000000\012arg n int 5\012out float64 3,3 : 4079300000000000 4097ec0000000000 408ae80000000000 4058c00000000000 4079300000000000 406ba00000000000 406ba00000000000 408ae80000000000 407df00000000000\012case float64/3x3/7\012tol 0\012in x float64 3,3 : 4000000000000000 4000000000000000 4008000000000000 0000000000000000 4000000000000000 3ff0000000000000 3ff0000000000000 4008000000000000 3ff0000000000000\012arg n int 7\012out float64 3,3 : 40bb170000000000 40da67c000000000 40cd668000000000 409b7c0000000000 40bb170000000000 40ae0a0000000000 40ae0a0000000000 40cd668000000000 40c0578000000000\012case float64/2x2x2/0\012tol 0\012in x float64 2,2,2 : 4000000000000000 4000000000000000 3ff0000000000000 0000000000000000 4008000000000000 4010000000000000 3ff0000000000000 4010000000000000\012arg n int 0\012out float64 2,2,2 : 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000\012case float64/2x2x2/1\012tol 0\012in x float64 2,2,2 : 4000000000000000 4000000000000000 3ff0000000000000 0000000000000000 4008000000000000 4010000000000000 3ff0000000000000 4010000000000000\012arg n int 1\012out float64 2,2,2 : 4000000000000000 4000000000000000 3ff0000000000000 0000000000000000 4008000000000000 4010000000000000 3ff0000000000000 4010000000000000\012case float64/2x2x2/2\012tol 0\012in x float64 2,2,2 : 4000000000000000 4000000000000000 3ff0000000000000 0000000000000000 4008000000000000 4010000000000000 3ff0000000000000 4010000000000000\012arg n int 2\012out float64 2,2,2 : 4018000000000000 4010000000000000 4000000000000000 4000000000000000 402a000000000000 403c000000000000 401c000000000000 4034000000000000\012case float64/2x2x2/3\012tol 0\012in x float64 2,2,2 : 4000000000000000 4000000000000000 3ff0000000000000 0000000000000000 4008000000000000 4010000000000000 3ff0000000000000 4010000000000000\012arg n int 3\012out float64 2,2,2 : 4030000000000000 4028000000000000 4018000000000000 4010000000000000 4050c00000000000 4064800000000000 4044800000000000 405b000000000000\012case float64/2x2x2/4\012tol 0\012in x float64 2,2,2 : 4000000000000000 4000000000000000 3ff0000000000000 0000000000000000 4008000000000000 4010000000000000 3ff0000000000000 4010000000000000\012arg n int 4\012out float64 2,2,2 : 4046000000000000 4040000000000000 4030000000000000 4028000000000000 4076d00000000000 408ce00000000000 406ce00000000000 4082a00000000000\012case float64/2x2x2/5\012tol 0\012in x float64 2,2,2 : 4000000000000000 4000000000000000 3ff0000000000000 0000000000000000 4008000000000000 4010000000000000 3ff0000000000000 4010000000000000\012arg n int 5\012out float64 2,2,2 : 405e000000000000 4056000000000000 4046000000000000 4040000000000000 409f8c0000000000 40b4240000000000 4094240000000000 40a9d80000000000\012case float64/2x2x2/7\012tol 0\012in x float64 2,2,2 : 4000000000000000 4000000000000000 3ff0000000000000 0000000000000000 4008000000000000 4010000000000000 3ff0000000000000 4010000000000000\012arg n int 7\012out float64 2,2,2 : 408c000000000000 4084800000000000 4074800000000000 406e000000000000 40ee706000000000 41037d2000000000 40e37d2000000000 40f8f6c000000000\012case float64/1x1/0\012tol 0\012in x float64 1,1 : 4000000000000000\012arg n int 0\012out float64 1,1 : 3ff0000000000000\012case float64/1x1/1\012tol 0\012in x float64 1,1 : 4000000000000000\012arg n int 1\012out float64 1,1 : 4000000000000000\012case float64/1x1/2\012tol 0\012in x float64 1,1 : 4000000000000000\012arg n int 2\012out float64 1,1 : 4010000000000000\012case float64/1x1/3\012tol 0\012in x float64 1,1 : 4000000000000000\012arg n int 3\012out float64 1,1 : 4020000000000000\012case float64/1x1/4\012tol 0\012in x float64 1,1 : 4000000000000000\012arg n int 4\012out float64 1,1 : 4030000000000000\012case float64/1x1/5\012tol 0\012in x float64 1,1 : 4000000000000000\012arg n int 5\012out float64 1,1 : 4040000000000000\012case float64/1x1/7\012tol 0\012in x float64 1,1 : 4000000000000000\012arg n int 7\012out float64 1,1 : 4060000000000000\012case float64/0x0/0\012tol 0\012in x float64 0,0 :\012arg n int 0\012out float64 0,0 :\012case float64/0x0/1\012tol 0\012in x float64 0,0 :\012arg n int 1\012out float64 0,0 :\012case float64/0x0/2\012tol 0\012in x float64 0,0 :\012arg n int 2\012out float64 0,0 :\012case float64/0x0/3\012tol 0\012in x float64 0,0 :\012arg n int 3\012out float64 0,0 :\012case float64/0x0/4\012tol 0\012in x float64 0,0 :\012arg n int 4\012out float64 0,0 :\012case float64/0x0/5\012tol 0\012in x float64 0,0 :\012arg n int 5\012out float64 0,0 :\012case float64/0x0/7\012tol 0\012in x float64 0,0 :\012arg n int 7\012out float64 0,0 :\012case float64/0x2x2/0\012tol 0\012in x float64 0,2,2 :\012arg n int 0\012out float64 0,2,2 :\012case float64/0x2x2/1\012tol 0\012in x float64 0,2,2 :\012arg n int 1\012out float64 0,2,2 :\012case float64/0x2x2/2\012tol 0\012in x float64 0,2,2 :\012arg n int 2\012out float64 0,2,2 :\012case float64/0x2x2/3\012tol 0\012in x float64 0,2,2 :\012arg n int 3\012out float64 0,2,2 :\012case float64/0x2x2/4\012tol 0\012in x float64 0,2,2 :\012arg n int 4\012out float64 0,2,2 :\012case float64/0x2x2/5\012tol 0\012in x float64 0,2,2 :\012arg n int 5\012out float64 0,2,2 :\012case float64/0x2x2/7\012tol 0\012in x float64 0,2,2 :\012arg n int 7\012out float64 0,2,2 :\012case float64/positive/2\012tol 8\012in x float64 3,3 : 3ff7a2310becb557 3fe81bee893d469d 3fef95ec5e163ba9 3ff51ec9524f6d7e 3ff437ea533f5772 3ff7ec6b3e908a58 3ff587ebbecb87e7 3fee4c4b33ef56dc 3ff02e4251c6b03e\012arg n int 2\012out float64 3,3 : 401204b2f5dd5735 4007fee4b169b204 400ca955585ad96b 4016850b2b9e0a26 40100730787d0e21 4012d15f66e90870 401264c215a0c91a 400957a70645b6fb 400e222278400880\012case float64/positive/3\012tol 8\012in x float64 3,3 : 3ff7a2310becb557 3fe81bee893d469d 3fef95ec5e163ba9 3ff51ec9524f6d7e 3ff437ea533f5772 3ff7ec6b3e908a58 3ff587ebbecb87e7 3fee4c4b33ef56dc 3ff02e4251c6b03e\012arg n int 3\012out float64 3,3 : 402ede50cda4928f 40252704012e558c 40291bc73ae5e049 4033ef9dff5a04f4 402b84cbbb28157b 40304e55c966b7e4 40300ae5d966bcd2 4026114e33f1a166 402a2b529aee9bd3\012case float64/positive/6\012tol 8\012in x float64 3,3 : 3ff7a2310becb557 3fe81bee893d469d 3fef95ec5e163ba9 3ff51ec9524f6d7e 3ff437ea533f5772 3ff7ec6b3e908a58 3ff587ebbecb87e7 3fee4c4b33ef56dc 3ff02e4251c6b03e\012arg n int 6\012out float64 3,3 : 408453b76ed4b448 407bf473f4f286c1 408093e7a1ae7ae1 408a5cbf3a22684b 408220ad0c8dbaa5 40857fff0f2918de 40852be185df9dc8 407d1dc4f09f5cb3 40814436c3e9b7df\012case float64/positive/10\012tol 8\012in x float64 3,3 : 3ff7a2310becb557 3fe81bee893d469d 3fef95ec5e163ba9 3ff51ec9524f6d7e 3ff437ea533f5772 3ff7ec6b3e908a58 3ff587ebbecb87e7 3fee4c4b33ef56dc 3ff02e4251c6b03e\012arg n int 10\012out float64 3,3 : 40f759e68504dd24 40f00e9881d12eed 40f30b4f0ee622b6 40fe48d5121985b5 40f4d3187f395257 40f8b2dd3055b3a3 40f8523db16cafe4 40f0b95cd5100e49 40f3d5d822039911\012case complex128/whole/0\012tol 0\012in x complex128 2,2,2 : bff0000000000000 c000000000000000 0000000000000000 bff0000000000000 bff0000000000000 c000000000000000 4000000000000000 4000000000000000 4000000000000000 bff0000000000000 c000000000000000 c000000000000000 bff0000000000000 3ff0000000000000 c000000000000000 0000000000000000\012arg n int 0\012out complex128 2,2,2 : 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000\012case complex128/whole/1\012tol 0\012in x complex128 2,2,2 : bff0000000000000 c000000000000000 0000000000000000 bff0000000000000 bff0000000000000 c000000000000000 4000000000000000 4000000000000000 4000000000000000 bff0000000000000 c000000000000000 c000000000000000 bff0000000000000 3ff0000000000000 c000000000000000 0000000000000000\012arg n int 1\012out complex128 2,2,2 : bff0000000000000 c000000000000000 0000000000000000 bff0000000000000 bff0000000000000 c000000000000000 4000000000000000 4000000000000000 4000000000000000 bff0000000000000 c000000000000000 c000000000000000 bff0000000000000 3ff0000000000000 c000000000000000 0000000000000000\012case complex128/whole/2\012tol 0\012in x complex128 2,2,2 : bff0000000000000 c000000000000000 0000000000000000 bff0000000000000 bff0000000000000 c000000000000000 4000000000000000 4000000000000000 4000000000000000 bff0000000000000 c000000000000000 c000000000000000 bff0000000000000 3ff0000000000000 c000000000000000 0000000000000000\012arg n int 2\012out complex128 2,2,2 : c014000000000000 4014000000000000 0000000000000000 bff0000000000000 bff0000000000000 c000000000000000 c000000000000000 4022000000000000 401c000000000000 c010000000000000 c000000000000000 4000000000000000 3ff0000000000000 3ff0000000000000 4020000000000000 0000000000000000\012case complex128/whole/3\012tol 0\012in x complex128 2,2,2 : bff0000000000000 c000000000000000 0000000000000000 bff0000000000000 bff0000000000000 c000000000000000 4000000000000000 4000000000000000 4000000000000000 bff0000000000000 c000000000000000 c000000000000000 bff0000000000000 3ff0000000000000 c000000000000000 0000000000000000\012arg n int 3\012out complex128 2,2,2 : 402a000000000000 4018000000000000 401c000000000000 4008000000000000 4031000000000000 bff0000000000000 c038000000000000 402e000000000000 4024000000000000 c033000000000000 c032000000000000 c024000000000000 c014000000000000 4022000000000000 c030000000000000 c010000000000000\012case complex128/whole/6\012tol 0\012in x complex128 2,2,2 : bff0000000000000 c000000000000000 0000000000000000 bff0000000000000 bff0000000000000 c000000000000000 4000000000000000 4000000000000000 4000000000000000 bff0000000000000 c000000000000000 c000000000000000 bff0000000000000 3ff0000000000000 c000000000000000 0000000000000000\012arg n int 6\012out complex128 2,2,2 : 406fe00000000000 4069000000000000 c061800000000000 405c800000000000 c064c00000000000 4077000000000000 407d900000000000 c085200000000000 c054400000000000 c07ec00000000000 c05e800000000000 407da00000000000 406da00000000000 404e800000000000 407a400000000000 4030000000000000\012case complex64/whole/0\012tol 0\012in x complex64 2,2,2 : 3f800000 3f800000 3f800000 bf800000 bf800000 bf800000 00000000 00000000 c0000000 3f800000 3f800000 00000000 c0000000 80000000 bf800000 bf800000\012arg n int 0\012out complex64 2,2,2 : 3f800000 00000000 00000000 00000000 00000000 00000000 3f800000 00000000 3f800000 00000000 00000000 00000000 00000000 00000000 3f800000 00000000\012case complex64/whole/1\012tol 0\012in x complex64 2,2,2 : 3f800000 3f800000 3f800000 bf800000 bf800000 bf800000 00000000 00000000 c0000000 3f800000 3f800000 00000000 c0000000 80000000 bf800000 bf800000\012arg n int 1\012out complex64 2,2,2 : 3f800000 3f800000 3f800000 bf800000 bf800000 bf800000 00000000 00000000 c0000000 3f800000 3f800000 00000000 c0000000 80000000 bf800000 bf800000\012case complex64/whole/2\012tol 0\012in x complex64 2,2,2 : 3f800000 3f800000 3f800000 bf800000 bf800000 bf800000 00000000 00000000 c0000000 3f800000 3f800000 00000000 c0000000 80000000 bf800000 bf800000\012arg n int 2\012out complex64 2,2,2 : c0000000 40000000 40000000 00000000 00000000 c0000000 c0000000 00000000 3f800000 c0800000 c0400000 00000000 40c00000 00000000 c0000000 40000000\012case complex64/whole/3\012tol 0\012in x complex64 2,2,2 : 3f800000 3f800000 3f800000 bf800000 bf800000 bf800000 00000000 00000000 c0000000 3f800000 3f800000 00000000 c0000000 80000000 bf800000 bf800000\012arg n int 3\012out complex64 2,2,2 : c0c00000 c0000000 00000000 40800000 40800000 00000000 c0000000 c0000000 41000000 41100000 40800000 bf800000 c1000000 40000000 41200000 00000000\012case complex64/whole/6\012tol 0\012in x complex64 2,2,2 : 3f800000 3f800000 3f800000 bf800000 bf800000 bf800000 00000000 00000000 c0000000 3f800000 3f800000 00000000 c0000000 80000000 bf800000 bf800000\012arg n int 6\012out complex64 2,2,2 : 42000000 42200000 41800000 c2000000 c2000000 c1800000 00000000 41c00000 c23c0000 43200000 42a20000 41900000 c3220000 c2100000 428c0000 41800000\012"}
;
string_0_sysvq0asl const matrixPowerCases_0_matxttnsx = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I13823010404721077297_matxttnsx)}
;
