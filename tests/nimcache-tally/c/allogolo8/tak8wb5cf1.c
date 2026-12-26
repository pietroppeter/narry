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
LongString_0_sysvq0asl const strlit_0_I12079629678876268111_tak8wb5cf1 = {
  .fullLen_0 = IL64(48337), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function take\012case bool/3x4x5-axis0\012tol 0\012in x bool 3,4,5 : 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0 0 0 0 1 1 1 1 1 1 1 1 1 0 1 1 1 1 1 0 0 0 0 0 1 1 1 0 0 0 1 1 0 1 0 0 0 1 1 0 1\012in indices int64 7 : 2 2 1 0 2 2 1\012arg axis int 0\012out bool 7,4,5 : 0 0 0 1 1 1 0 0 0 1 1 0 1 0 0 0 1 1 0 1 0 0 0 1 1 1 0 0 0 1 1 0 1 0 0 0 1 1 0 1 0 0 0 1 1 1 1 1 1 1 1 1 0 1 1 1 1 1 0 0 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0 0 0 0 1 1 1 0 0 0 1 1 0 1 0 0 0 1 1 0 1 0 0 0 1 1 1 0 0 0 1 1 0 1 0 0 0 1 1 0 1 0 0 0 1 1 1 1 1 1 1 1 1 0 1 1 1 1 1 0 0\012case bool/3x4x5-axis1\012tol 0\012in x bool 3,4,5 : 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0 0 0 0 1 1 1 1 1 1 1 1 1 0 1 1 1 1 1 0 0 0 0 0 1 1 1 0 0 0 1 1 0 1 0 0 0 1 1 0 1\012in indices int64 7 : 1 3 2 3 0 1 1\012arg axis int 1\012out bool 3,7,5 : 1 1 0 0 0 1 0 1 1 0 1 0 0 1 0 1 0 1 1 0 0 0 0 1 1 1 1 0 0 0 1 1 0 0 0 1 1 1 1 1 1 1 1 0 0 1 1 0 1 1 1 1 1 0 0 0 0 0 1 1 1 1 1 1 1 1 1 1 1 1 1 0 0 0 1 0 1 1 0 1 1 0 1 0 0 0 1 1 0 1 0 0 0 1 1 1 0 0 0 1 1 0 0 0 1\012case bool/3x4x5-axis2\012tol 0\012in x bool 3,4,5 : 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0 0 0 0 1 1 1 1 1 1 1 1 1 0 1 1 1 1 1 0 0 0 0 0 1 1 1 0 0 0 1 1 0 1 0 0 0 1 1 0 1\012in indices int64 7 : 4 2 0 0 1 0 0\012arg axis int 2\012out bool 3,4,7 : 1 0 0 0 0 0 0 0 0 1 1 1 1 1 0 0 1 1 0 1 1 0 1 1 1 0 1 1 1 0 0 0 0 0 0 1 1 1 1 1 1 1 1 0 1 1 1 1 1 0 1 1 1 1 1 1 1 0 0 0 0 0 0 1 0 1 1 0 1 1 0 1 1 1 0 1 1 1 1 0 0 1 0 0\012case bool/3x4x5-axis-1\012tol 0\012in x bool 3,4,5 : 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0 0 0 0 1 1 1 1 1 1 1 1 1 0 1 1 1 1 1 0 0 0 0 0 1 1 1 0 0 0 1 1 0 1 0 0 0 1 1 0 1\012in indices int64 7 : 0 4 0 4 2 0 2\012arg axis int -1\012out bool 3,4,7 : 0 1 0 1 0 0 0 1 0 1 0 0 1 0 1 0 1 0 0 1 0 1 0 1 0 1 1 1 0 1 0 1 0 0 0 1 1 1 1 1 1 1 1 1 1 1 0 1 0 1 0 1 0 1 1 1 0 1 0 1 0 0 0 1 1 1 1 0 1 0 1 0 1 0 1 1 1 0 1 0 1 1 0 1\012case bool/negative\012tol 0\012in x bool 5 : 0 0 0 1 1\012in indices int64 6 : -1 0 -5 4 2 2\012out bool 6 : 1 0 0 1 0 0\012case bool/none\012tol 0\012in x bool 4,5 : 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0\012in indices int64 0 :\012arg axis int 1\012out bool 4,0 :\012case bool/int32-indices\012tol 0\012in x bool 4,5 : 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0\012in indices int32 3 : 1 0 3\012arg axis int 1\012out bool 4,3 : 0 0 1 1 1 0 0 1 1 0 1 1\012case bool/uint8-indices\012tol 0\012in x bool 4,5 : 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0\012in indices uint8 3 : 1 0 3\012arg axis int -1\012out bool 4,3 : 0 0 1 1 1 0 0 1 1 0 1 1\012case bool/2d-indices\012tol 0\012in x bool 4,5 : 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0\012in indices int64 2,2 : 1 0 3 3\012arg axis int 0\012out bool 2,2,5 : 1 1 0 0 0 0 0 0 1 1 1 0 1 1 0 1 0 1 1 0\012case bool/transposed\012tol 0\012in x bool 5,4,3 : 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0 1 1 0 0 1 0 0 1 1 0 0 0 0 1 0 0 0 1 1 1 1 1 1 1 0 1 0 1 1 0 1 0 0 1 1 1 0 1 1 0 1 0 0 0 1\012in indices int64 4 : 4 0 0 2\012arg axis int 0\012out bool 4,4,3 : 1 1 1 0 1 1 0 1 0 0 0 1 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0 0 1 0 0 0 1 1 1 1\012case bool/flattened\012tol 0\012in x bool 4,5 : 0 0 0 1 1 1 1 0 0 0 1 0 0 1 0 1 0 1 1 0\012in indices int64 4 : 19 0 7 -1\012out bool 4 : 0 0 0 0\012case int8/3x4x5-axis0\012tol 0\012in x int8 3,4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71 -56 91 42 -57 -32 81 -91 -16 -20 63 -15 -88 54 -82 22 33 -61 -33 42 -13 -30 91 -44 68 -53 -74 1 -88 29 -54 -59 43 26 72 -56 59 64 24 60 42\012in indices int64 7 : 0 0 1 0 2 2 1\012arg axis int 0\012out int8 7,4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71 -56 91 42 -57 -32 81 -91 -16 -20 63 -15 -88 54 -82 22 33 -61 -33 42 -13 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71 -30 91 -44 68 -53 -74 1 -88 29 -54 -59 43 26 72 -56 59 64 24 60 42 -30 91 -44 68 -53 -74 1 -88 29 -54 -59 43 26 72 -56 59 64 24 60 42 -56 91 42 -57 -32 81 -91 -16 -20 63 -15 -88 54 -82 22 33 -61 -33 42 -13\012case int8/3x4x5-axis1\012tol 0\012in x int8 3,4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71 -56 91 42 -57 -32 81 -91 -16 -20 63 -15 -88 54 -82 22 33 -61 -33 42 -13 -30 91 -44 68 -53 -74 1 -88 29 -54 -59 43 26 72 -56 59 64 24 60 42\012in indices int64 7 : 0 1 1 3 1 3 3\012arg axis int 1\012out int8 3,7,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 35 -38 27 84 -17 70 -72 37 -8 71 35 -38 27 84 -17 70 -72 37 -8 71 70 -72 37 -8 71 -56 91 42 -57 -32 81 -91 -16 -20 63 81 -91 -16 -20 63 33 -61 -33 42 -13 81 -91 -16 -20 63 33 -61 -33 42 -13 33 -61 -33 42 -13 -30 91 -44 68 -53 -74 1 -88 29 -54 -74 1 -88 29 -54 59 64 24 60 42 -74 1 -88 29 -54 59 64 24 60 42 59 64 24 60 42\012case int8/3x4x5-axis2\012tol 0\012in x int8 3,4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71 -56 91 42 -57 -32 81 -91 -16 -20 63 -15 -88 54 -82 22 33 -61 -33 42 -13 -30 91 -44 68 -53 -74 1 -88 29 -54 -59 43 26 72 -56 59 64 24 60 42\012in indices int64 7 : 4 2 1 4 0 1 3\012arg axis int 2\012out int8 3,4,7 : -68 -70 -128 -68 127 -128 -37 -17 27 -38 -17 35 -38 84 -8 -61 8 -8 -30 8 -48 71 37 -72 71 70 -72 -8 -32 42 91 -32 -56 91 -57 63 -16 -91 63 81 -91 -20 22 54 -88 22 -15 -88 -82 -13 -33 -61 -13 33 -61 42 -53 -44 91 -53 -30 91 68 -54 -88 1 -54 -74 1 29 -56 26 43 -56 -59 43 72 42 24 64 42 59 64 60\012case int8/3x4x5-axis-1\012tol 0\012in x int8 3,4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71 -56 91 42 -57 -32 81 -91 -16 -20 63 -15 -88 54 -82 22 33 -61 -33 42 -13 -30 91 -44 68 -53 -74 1 -88 29 -54 -59 43 26 72 -56 59 64 24 60 42\012in indices int64 7 : 1 4 1 1 1 3 0\012arg axis int -1\012out int8 3,4,7 : -128 -68 -128 -128 -128 -37 127 -38 -17 -38 -38 -38 84 35 8 -8 8 8 8 -48 -30 -72 71 -72 -72 -72 -8 70 91 -32 91 91 91 -57 -56 -91 63 -91 -91 -91 -20 81 -88 22 -88 -88 -88 -82 -15 -61 -13 -61 -61 -61 42 33 91 -53 91 91 91 68 -30 1 -54 1 1 1 29 -74 43 -56 43 43 43 72 -59 64 42 64 64 64 60 59\012case int8/negative\012tol 0\012in x int8 5 : 127 -128 -70 -37 -68\012in indices int64 6 : -1 0 -5 4 2 2\012out int8 6 : -68 127 127 -68 -70 -70\012case int8/none\012tol 0\012in x int8 4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71\012in indices int64 0 :\012arg axis int 1\012out int8 4,0 :\012case int8/int32-indices\012tol 0\012in x int8 4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71\012in indices int32 3 : 1 0 3\012arg axis int 1\012out int8 4,3 : -128 127 -37 -38 35 84 8 -30 -48 -72 70 -8\012case int8/uint8-indices\012tol 0\012in x int8 4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71\012in indices uint8 3 : 1 0 3\012arg axis int -1\012out int8 4,3 : -128 127 -37 -38 35 84 8 -30 -48 -72 70 -8\012case int8/2d-indices\012tol 0\012in x int8 4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71\012in indices int64 2,2 : 1 0 3 3\012arg axis int 0\012out int8 2,2,5 : 35 -38 27 84 -17 127 -128 -70 -37 -68 70 -72 37 -8 71 70 -72 37 -8 71\012case int8/transposed\012tol 0\012in x int8 5,4,3 : 127 -56 -30 35 81 -74 -30 -15 -59 70 33 59 -128 91 91 -38 -91 1 8 -88 43 -72 -61 64 -70 42 -44 27 -16 -88 -61 54 26 37 -33 24 -37 -57 68 84 -20 29 -48 -82 72 -8 42 60 -68 -32 -53 -17 63 -54 -8 22 -56 71 -13 42\012in indices int64 4 : 4 0 0 2\012arg axis int 0\012out int8 4,4,3 : -68 -32 -53 -17 63 -54 -8 22 -56 71 -13 42 127 -56 -30 35 81 -74 -30 -15 -59 70 33 59 127 -56 -30 35 81 -74 -30 -15 -59 70 33 59 -70 42 -44 27 -16 -88 -61 54 26 37 -33 24\012case int8/flattened\012tol 0\012in x int8 4,5 : 127 -128 -70 -37 -68 35 -38 27 84 -17 -30 8 -61 -48 -8 70 -72 37 -8 71\012in indices int64 4 : 19 0 7 -1\012out int8 4 : 71 127 27 71\012case int64/3x4x5-axis0\012tol 0\012in x int64 3,4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49 -7 91 77 -76 29 38 -9 -68 18 -99 76 -86 96 54 90 61 54 -20 68 34 81 4 -18 80 -77 60 -68 -74 56 7 -91 -37 37 -18 -13 -16 47 72 69 64\012in indices int64 7 : 0 0 0 1 0 2 2\012arg axis int 0\012out int64 7,4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49 -7 91 77 -76 29 38 -9 -68 18 -99 76 -86 96 54 90 61 54 -20 68 34 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49 81 4 -18 80 -77 60 -68 -74 56 7 -91 -37 37 -18 -13 -16 47 72 69 64 81 4 -18 80 -77 60 -68 -74 56 7 -91 -37 37 -18 -13 -16 47 72 69 64\012case int64/3x4x5-axis1\012tol 0\012in x int64 3,4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49 -7 91 77 -76 29 38 -9 -68 18 -99 76 -86 96 54 90 61 54 -20 68 34 81 4 -18 80 -77 60 -68 -74 56 7 -91 -37 37 -18 -13 -16 47 72 69 64\012in indices int64 7 : 2 0 3 0 3 3 0\012arg axis int 1\012out int64 3,7,5 : 62 -3 15 17 100 9223372036854775807 -9223372036854775808 -9 -11 54 81 -69 0 2 49 9223372036854775807 -9223372036854775808 -9 -11 54 81 -69 0 2 49 81 -69 0 2 49 9223372036854775807 -9223372036854775808 -9 -11 54 76 -86 96 54 90 -7 91 77 -76 29 61 54 -20 68 34 -7 91 77 -76 29 61 54 -20 68 34 61 54 -20 68 34 -7 91 77 -76 29 -91 -37 37 -18 -13 81 4 -18 80 -77 -16 47 72 69 64 81 4 -18 80 -77 -16 47 72 69 64 -16 47 72 69 64 81 4 -18 80 -77\012case int64/3x4x5-axis2\012tol 0\012in x int64 3,4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49 -7 91 77 -76 29 38 -9 -68 18 -99 76 -86 96 54 90 61 54 -20 68 34 81 4 -18 80 -77 60 -68 -74 56 7 -91 -37 37 -18 -13 -16 47 72 69 64\012in indices int64 7 : 4 2 0 0 4 4 4\012arg axis int 2\012out int64 3,4,7 : 54 -9 9223372036854775807 9223372036854775807 54 54 54 -48 40 -35 -35 -48 -48 -48 100 15 62 62 100 100 100 49 0 81 81 49 49 49 29 77 -7 -7 29 29 29 -99 -68 38 38 -99 -99 -99 90 96 76 76 90 90 90 34 -20 61 61 34 34 34 -77 -18 81 81 -77 -77 -77 7 -74 60 60 7 7 7 -13 37 -91 -91 -13 -13 -13 64 72 -16 -16 64 64 64\012case int64/3x4x5-axis-1\012tol 0\012in x int64 3,4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49 -7 91 77 -76 29 38 -9 -68 18 -99 76 -86 96 54 90 61 54 -20 68 34 81 4 -18 80 -77 60 -68 -74 56 7 -91 -37 37 -18 -13 -16 47 72 69 64\012in indices int64 7 : 3 4 4 0 0 0 1\012arg axis int -1\012out int64 3,4,7 : -11 54 54 9223372036854775807 9223372036854775807 9223372036854775807 -9223372036854775808 -62 -48 -48 -35 -35 -35 98 17 100 100 62 62 62 -3 2 49 49 81 81 81 -69 -76 29 29 -7 -7 -7 91 18 -99 -99 38 38 38 -9 54 90 90 76 76 76 -86 68 34 34 61 61 61 54 80 -77 -77 81 81 81 4 56 7 7 60 60 60 -68 -18 -13 -13 -91 -91 -91 -37 69 64 64 -16 -16 -16 47\012case int64/negative\012tol 0\012in x int64 5 : 9223372036854775807 -9223372036854775808 -9 -11 54\012in indices int64 6 : -1 0 -5 4 2 2\012out int64 6 : 54 9223372036854775807 9223372036854775807 54 -9 -9\012case int64/none\012tol 0\012in x int64 4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49\012in indices int64 0 :\012arg axis int 1\012out int64 4,0 :\012case int64/int32-indices\012tol 0\012in x int64 4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49\012in indices int32 3 : 1 0 3\012arg axis int 1\012out int64 4,3 : -9223372036854775808 9223372036854775807 -11 98 -35 -62 -3 62 17 -69 81 2\012case int64/uint8-indices\012tol 0\012in x int64 4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49\012in indices uint8 3 : 1 0 3\012arg axis int -1\012out int64 4,3 : -9223372036854775808 9223372036854775807 -11 98 -35 -62 -3 62 17 -69 81 2\012case int64/2d-indices\012tol 0\012in x int64 4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49\012in indices int64 2,2 : 1 0 3 3\012arg axis int 0\012out int64 2,2,5 : -35 98 40 -62 -48 9223372036854775807 -9223372036854775808 -9 -11 54 81 -69 0 2 49 81 -69 0 2 49\012case int64/transposed\012tol 0\012in x int64 5,4,3 : 9223372036854775807 -7 81 -35 38 60 62 76 -91 81 61 -16 -9223372036854775808 91 4 98 -9 -68 -3 -86 -37 -69 54 47 -9 77 -18 40 -68 -74 15 96 37 0 -20 72 -11 -76 80 -62 18 56 17 54 -18 2 68 69 54 29 -77 -48 -99 7 100 90 -13 49 34 64\012in indices int64 4 : 4 0 0 2\012arg axis int 0\012out int64 4,4,3 : 54 29 -77 -48 -99 7 100 90 -13 49 34 64 9223372036854775807 -7 81 -35 38 60 62 76 -91 81 61 -16 9223372036854775807 -7 81 -35 38 60 62 76 -91 81 61 -16 -9 77 -18 40 -68 -74 15 96 37 0 -20 72\012case int64/flattened\012tol 0\012in x int64 4,5 : 9223372036854775807 -9223372036854775808 -9 -11 54 -35 98 40 -62 -48 62 -3 15 17 100 81 -69 0 2 49\012in indices int64 4 : 19 0 7 -1\012out int64 4 : 49 9223372036854775807 40 49\012case uint8/3x4x5-axis0\012tol 0\012in x uint8 3,4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46 39 25 13 64 92 64 17 35 9 62 74 12 71 9 76 62 18 47 88 52 14 4 11 54 89 66 27 3 29 26 30 3 1 46 86 10 33 44 8 92\012in indices int64 7 : 0 1 2 0 0 1 1\012arg axis int 0\012out uint8 7,4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46 39 25 13 64 92 64 17 35 9 62 74 12 71 9 76 62 18 47 88 52 14 4 11 54 89 66 27 3 29 26 30 3 1 46 86 10 33 44 8 92 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46 39 25 13 64 92 64 17 35 9 62 74 12 71 9 76 62 18 47 88 52 39 25 13 64 92 64 17 35 9 62 74 12 71 9 76 62 18 47 88 52\012case uint8/3x4x5-axis1\012tol 0\012in x uint8 3,4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46 39 25 13 64 92 64 17 35 9 62 74 12 71 9 76 62 18 47 88 52 14 4 11 54 89 66 27 3 29 26 30 3 1 46 86 10 33 44 8 92\012in indices int64 7 : 3 3 1 2 3 2 1\012arg axis int 1\012out uint8 3,7,5 : 9 32 80 72 46 9 32 80 72 46 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46 11 7 18 73 6 44 74 34 56 58 62 18 47 88 52 62 18 47 88 52 64 17 35 9 62 74 12 71 9 76 62 18 47 88 52 74 12 71 9 76 64 17 35 9 62 10 33 44 8 92 10 33 44 8 92 66 27 3 29 26 30 3 1 46 86 10 33 44 8 92 30 3 1 46 86 66 27 3 29 26\012case uint8/3x4x5-axis2\012tol 0\012in x uint8 3,4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46 39 25 13 64 92 64 17 35 9 62 74 12 71 9 76 62 18 47 88 52 14 4 11 54 89 66 27 3 29 26 30 3 1 46 86 10 33 44 8 92\012in indices int64 7 : 3 4 3 4 0 1 4\012arg axis int 2\012out uint8 3,4,7 : 18 12 18 12 255 0 12 56 58 56 58 44 74 58 73 6 73 6 11 7 6 72 46 72 46 9 32 46 64 92 64 92 39 25 92 9 62 9 62 64 17 62 9 76 9 76 74 12 76 88 52 88 52 62 18 52 54 89 54 89 14 4 89 29 26 29 26 66 27 26 46 86 46 86 30 3 86 8 92 8 92 10 33 92\012case uint8/3x4x5-axis-1\012tol 0\012in x uint8 3,4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46 39 25 13 64 92 64 17 35 9 62 74 12 71 9 76 62 18 47 88 52 14 4 11 54 89 66 27 3 29 26 30 3 1 46 86 10 33 44 8 92\012in indices int64 7 : 3 1 2 4 1 3 2\012arg axis int -1\012out uint8 3,4,7 : 18 0 13 12 0 18 13 56 74 34 58 74 56 34 73 7 18 6 7 73 18 72 32 80 46 32 72 80 64 25 13 92 25 64 13 9 17 35 62 17 9 35 9 12 71 76 12 9 71 88 18 47 52 18 88 47 54 4 11 89 4 54 11 29 27 3 26 27 29 3 46 3 1 86 3 46 1 8 33 44 92 33 8 44\012case uint8/negative\012tol 0\012in x uint8 5 : 255 0 13 18 12\012in indices int64 6 : -1 0 -5 4 2 2\012out uint8 6 : 12 255 255 12 13 13\012case uint8/none\012tol 0\012in x uint8 4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46\012in indices int64 0 :\012arg axis int 1\012out uint8 4,0 :\012case uint8/int32-indices\012tol 0\012in x uint8 4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46\012in indices int32 3 : 1 0 3\012arg axis int 1\012out uint8 4,3 : 0 255 18 74 44 56 7 11 73 32 9 72\012case uint8/uint8-indices\012tol 0\012in x uint8 4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46\012in indices uint8 3 : 1 0 3\012arg axis int -1\012out uint8 4,3 : 0 255 18 74 44 56 7 11 73 32 9 72\012case uint8/2d-indices\012tol 0\012in x uint8 4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46\012in indices int64 2,2 : 1 0 3 3\012arg axis int 0\012out uint8 2,2,5 : 44 74 34 56 58 255 0 13 18 12 9 32 80 72 46 9 32 80 72 46\012case uint8/transposed\012tol 0\012in x uint8 5,4,3 : 255 39 14 44 64 66 11 74 30 9 62 10 0 25 4 74 17 27 7 12 3 32 18 33 13 13 11 34 35 3 18 71 1 80 47 44 18 64 54 56 9 29 73 9 46 72 88 8 12 92 89 58 62 26 6 76 86 46 52 92\012in indices int64 4 : 4 0 0 2\012arg axis int 0\012out uint8 4,4,3 : 12 92 89 58 62 26 6 76 86 46 52 92 255 39 14 44 64 66 11 74 30 9 62 10 255 39 14 44 64 66 11 74 30 9 62 10 13 13 11 34 35 3 18 71 1 80 47 44\012case uint8/flattened\012tol 0\012in x uint8 4,5 : 255 0 13 18 12 44 74 34 56 58 11 7 18 73 6 9 32 80 72 46\012in indices int64 4 : 19 0 7 -1\012out uint8 4 : 46 255 34 46\012case uint64/3x4x5-axis0\012tol 0\012in x uint64 3,4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12 28 44 89 46 42 26 12 18 28 20 78 65 29 86 46 40 74 54 1 55 80 4 93 56 43 96 79 25 2 100 32 17 6 23 58 74 63 44 60 41\012in indices int64 7 : 0 1 0 0 0 2 2\012arg axis int 0\012out uint64 7,4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12 28 44 89 46 42 26 12 18 28 20 78 65 29 86 46 40 74 54 1 55 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12 80 4 93 56 43 96 79 25 2 100 32 17 6 23 58 74 63 44 60 41 80 4 93 56 43 96 79 25 2 100 32 17 6 23 58 74 63 44 60 41\012case uint64/3x4x5-axis1\012tol 0\012in x uint64 3,4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12 28 44 89 46 42 26 12 18 28 20 78 65 29 86 46 40 74 54 1 55 80 4 93 56 43 96 79 25 2 100 32 17 6 23 58 74 63 44 60 41\012in indices int64 7 : 0 1 3 0 3 2 2\012arg axis int 1\012out uint64 3,7,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 93 88 7 28 12 18446744073709551615 0 83 90 94 93 88 7 28 12 26 92 31 85 69 26 92 31 85 69 28 44 89 46 42 26 12 18 28 20 40 74 54 1 55 28 44 89 46 42 40 74 54 1 55 78 65 29 86 46 78 65 29 86 46 80 4 93 56 43 96 79 25 2 100 74 63 44 60 41 80 4 93 56 43 74 63 44 60 41 32 17 6 23 58 32 17 6 23 58\012case uint64/3x4x5-axis2\012tol 0\012in x uint64 3,4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12 28 44 89 46 42 26 12 18 28 20 78 65 29 86 46 40 74 54 1 55 80 4 93 56 43 96 79 25 2 100 32 17 6 23 58 74 63 44 60 41\012in indices int64 7 : 3 3 4 2 0 1 4\012arg axis int 2\012out uint64 3,4,7 : 90 90 94 83 18446744073709551615 0 94 44 44 82 62 46 22 82 85 85 69 31 26 92 69 28 28 12 7 93 88 12 46 46 42 89 28 44 42 28 28 20 18 26 12 20 86 86 46 29 78 65 46 1 1 55 54 40 74 55 56 56 43 93 80 4 43 2 2 100 25 96 79 100 23 23 58 6 32 17 58 60 60 41 44 74 63 41\012case uint64/3x4x5-axis-1\012tol 0\012in x uint64 3,4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12 28 44 89 46 42 26 12 18 28 20 78 65 29 86 46 40 74 54 1 55 80 4 93 56 43 96 79 25 2 100 32 17 6 23 58 74 63 44 60 41\012in indices int64 7 : 3 3 0 4 0 1 4\012arg axis int -1\012out uint64 3,4,7 : 90 90 18446744073709551615 94 18446744073709551615 0 94 44 44 46 82 46 22 82 85 85 26 69 26 92 69 28 28 93 12 93 88 12 46 46 28 42 28 44 42 28 28 26 20 26 12 20 86 86 78 46 78 65 46 1 1 40 55 40 74 55 56 56 80 43 80 4 43 2 2 96 100 96 79 100 23 23 32 58 32 17 58 60 60 74 41 74 63 41\012case uint64/negative\012tol 0\012in x uint64 5 : 18446744073709551615 0 83 90 94\012in indices int64 6 : -1 0 -5 4 2 2\012out uint64 6 : 94 18446744073709551615 18446744073709551615 94 83 83\012case uint64/none\012tol 0\012in x uint64 4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12\012in indices int64 0 :\012arg axis int 1\012out uint64 4,0 :\012case uint64/int32-indices\012tol 0\012in x uint64 4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12\012in indices int32 3 : 1 0 3\012arg axis int 1\012out uint64 4,3 : 0 18446744073709551615 90 22 46 44 92 26 85 88 93 28\012case uint64/uint8-indices\012tol 0\012in x uint64 4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12\012in indices uint8 3 : 1 0 3\012arg axis int -1\012out uint64 4,3 : 0 18446744073709551615 90 22 46 44 92 26 85 88 93 28\012case uint64/2d-indices\012tol 0\012in x uint64 4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12\012in indices int64 2,2 : 1 0 3 3\012arg axis int 0\012out uint64 2,2,5 : 46 22 62 44 82 18446744073709551615 0 83 90 94 93 88 7 28 12 93 88 7 28 12\012case uint64/transposed\012tol 0\012in x uint64 5,4,3 : 18446744073709551615 28 80 46 26 96 26 78 32 93 40 74 0 44 4 22 12 79 92 65 17 88 74 63 83 89 93 62 18 25 31 29 6 7 54 44 90 46 56 44 28 2 85 86 23 28 1 60 94 42 43 82 20 100 69 46 58 12 55 41\012in indices int64 4 : 4 0 0 2\012arg axis int 0\012out uint64 4,4,3 : 94 42 43 82 20 100 69 46 58 12 55 41 18446744073709551615 28 80 46 26 96 26 78 32 93 40 74 18446744073709551615 28 80 46 26 96 26 78 32 93 40 74 83 89 93 62 18 25 31 29 6 7 54 44\012case uint64/flattened\012tol 0\012in x uint64 4,5 : 18446744073709551615 0 83 90 94 46 22 62 44 82 26 92 31 85 69 93 88 7 28 12\012in indices int64 4 : 19 0 7 -1\012out uint64 4 : 12 18446744073709551615 62 12\012case float32/3x4x5-axis0\012tol 0\012in x float32 3,4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21 3f9de929 bfa35cd3 bdc280a8 bf478e17 bf70f198 bf337a11 3f81afe5 bda7fa4f bd8b27f0 bfa27c3e 3f651f5f 3f48709c bfcb4338 3fa811d1 3f0c61cb 3fff180b 3f913ab6 bfd909d8 beb90e80 bf605809 3f1e9ac9 bfbb59bc be029b57 3f372820 bd6137fb 3fb4d837 3fc3edd3 be1ae4d1 3feeb9a8 3f6e68c5 3f878fee 3fbc8167 3f20ee6a 3f42ab4a 3fc60f0f 3fbba640 be354155 bfaa9bc4 3e93f911 be71b7bc\012in indices int64 7 : 0 2 1 1 2 0 0\012arg axis int 0\012out float32 7,4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21 3f1e9ac9 bfbb59bc be029b57 3f372820 bd6137fb 3fb4d837 3fc3edd3 be1ae4d1 3feeb9a8 3f6e68c5 3f878fee 3fbc8167 3f20ee6a 3f42ab4a 3fc60f0f 3fbba640 be354155 bfaa9bc4 3e93f911 be71b7bc 3f9de929 bfa35cd3 bdc280a8 bf478e17 bf70f198 bf337a11 3f81afe5 bda7fa4f bd8b27f0 bfa27c3e 3f651f5f 3f48709c bfcb4338 3fa811d1 3f0c61cb 3fff180b 3f913ab6 bfd909d8 beb90e80 bf605809 3f9de929 bfa35cd3 bdc280a8 bf478e17 bf70f198 bf337a11 3f81afe5 bda7fa4f bd8b27f0 bfa27c3e 3f651f5f 3f48709c bfcb4338 3fa811d1 3f0c61cb 3fff180b 3f913ab6 bfd909d8 beb90e80 bf605809 3f1e9ac9 bfbb59bc be029b57 3f372820 bd6137fb 3fb4d837 3fc3edd3 be1ae4d1 3feeb9a8 3f6e68c5 3f878fee 3fbc8167 3f20ee6a 3f42ab4a 3fc60f0f 3fbba640 be354155 bfaa9bc4 3e93f911 be71b7bc 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21\012case float32/3x4x5-axis1\012tol 0\012in x float32 3,4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21 3f9de929 bfa35cd3 bdc280a8 bf478e17 bf70f198 bf337a11 3f81afe5 bda7fa4f bd8b27f0 bfa27c3e 3f651f5f 3f48709c bfcb4338 3fa811d1 3f0c61cb 3fff180b 3f913ab6 bfd909d8 beb90e80 bf605809 3f1e9ac9 bfbb59bc be029b57 3f372820 bd6137fb 3fb4d837 3fc3edd3 be1ae4d1 3feeb9a8 3f6e68c5 3f878fee 3fbc8167 3f20ee6a 3f42ab4a 3fc60f0f 3fbba640 be354155 bfaa9bc4 3e93f911 be71b7bc\012in indices int64 7 : 0 1 3 1 0 3 2\012arg axis int 1\012out float32 3,7,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21 bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3f9de929 bfa35cd3 bdc280a8 bf478e17 bf70f198 bf337a11 3f81afe5 bda7fa4f bd8b27f0 bfa27c3e 3fff180b 3f913ab6 bfd909d8 beb90e80 bf605809 bf337a11 3f81afe5 bda7fa4f bd8b27f0 bfa27c3e 3f9de929 bfa35cd3 bdc280a8 bf478e17 bf70f198 3fff180b 3f913ab6 bfd909d8 beb90e80 bf605809 3f651f5f 3f48709c bfcb4338 3fa811d1 3f0c61cb 3f1e9ac9 bfbb59bc be029b57 3f372820 bd6137fb 3fb4d837 3fc3edd3 be1ae4d1 3feeb9a8 3f6e68c5 3fbba640 be354155 bfaa9bc4 3e93f911 be71b7bc 3fb4d837 3fc3edd3 be1ae4d1 3feeb9a8 3f6e68c5 3f1e9ac9 bfbb59bc be029b57 3f372820 bd6137fb 3fbba640 be354155 bfaa9bc4 3e93f911 be71b7bc 3f878fee 3fbc8167 3f20ee6a 3f42ab4a 3fc60f0f\012case float32/3x4x5-axis2\012tol 0\012in x float32 3,4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21 3f9de929 bfa35cd3 bdc280a8 bf478e17 bf70f198 bf337a11 3f81afe5 bda7fa4f bd8b27f0 bfa27c3e 3f651f5f 3f48709c bfcb4338 3fa811d1 3f0c61cb 3fff180b 3f913ab6 bfd909d8 beb90e80 bf605809 3f1e9ac9 bfbb59bc be029b57 3f372820 bd6137fb 3fb4d837 3fc3edd3 be1ae4d1 3feeb9a8 3f6e68c5 3f878fee 3fbc8167 3f20ee6a 3f42ab4a 3fc60f0f 3fbba640 be354155 bfaa9bc4 3e93f911 be71b7bc\012in indices int64 7 : 1 2 2 4 0 1 0\012arg axis int 2\012out float32 3,4,7 : bf1b5801 3fad4836 3fad4836 3f2fcdbf 3fb437c3 bf1b5801 3fb437c3 3ea8742a 3fafd415 3fafd415 3ff22716 bfd5480d 3ea8742a bfd5480d bf6110a5 bfcb3cd6 bfcb3cd6 3fbe0e66 bfaf6e7b bf6110a5 bfaf6e7b 3f869d93 bf86306f bf86306f 3f84bf21 3faf12ec 3f869d93 3faf12ec bfa35cd3 bdc280a8 bdc280a8 bf70f198 3f9de929 bfa35cd3 3f9de929 3f81afe5 bda7fa4f bda7fa4f bfa27c3e bf337a11 3f81afe5 bf337a11 3f48709c bfcb4338 bfcb4338 3f0c61cb 3f651f5f 3f48709c 3f651f5f 3f913ab6 bfd909d8 bfd909d8 bf605809 3fff180b 3f913ab6 3fff180b bfbb59bc be029b57 be029b57 bd6137fb 3f1e9ac9 bfbb59bc 3f1e9ac9 3fc3edd3 be1ae4d1 be1ae4d1 3f6e68c5 3fb4d837 3fc3edd3 3fb4d837 3fbc8167 3f20ee6a 3f20ee6a 3fc60f0f 3f878fee 3fbc8167 3f878fee be354155 bfaa9bc4 bfaa9bc4 be71b7bc 3fbba640 be354155 3fbba640\012case float32/3x4x5-axis-1\012tol 0\012in x float32 3,4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21 3f9de929 bfa35cd3 bdc280a8 bf478e17 bf70f198 bf337a11 3f81afe5 bda7fa4f bd8b27f0 bfa27c3e 3f651f5f 3f48709c bfcb4338 3fa811d1 3f0c61cb 3fff180b 3f913ab6 bfd909d8 beb90e80 bf605809 3f1e9ac9 bfbb59bc be029b57 3f372820 bd6137fb 3fb4d837 3fc3edd3 be1ae4d1 3feeb9a8 3f6e68c5 3f878fee 3fbc8167 3f20ee6a 3f42ab4a 3fc60f0f 3fbba640 be354155 bfaa9bc4 3e93f911 be71b7bc\012in indices int64 7 : 3 2 3 3 1 4 3\012arg axis int -1\012out float32 3,4,7 : beac9a7c 3fad4836 beac9a7c beac9a7c bf1b5801 3f2fcdbf beac9a7c bde5dc55 3fafd415 bde5dc55 bde5dc55 3ea8742a 3ff22716 bde5dc55 bec0e900 bfcb3cd6 bec0e900 bec0e900 bf6110a5 3fbe0e66 bec0e900 3f428550 bf86306f 3f428550 3f428550 3f869d93 3f84bf21 3f428550 bf478e17 bdc280a8 bf478e17 bf478e17 bfa35cd3 bf70f198 bf478e17 bd8b27f0 bda7fa4f bd8b27f0 bd8b27f0 3f81afe5 bfa27c3e bd8b27f0 3fa811d1 bfcb4338 3fa811d1 3fa811d1 3f48709c 3f0c61cb 3fa811d1 beb90e80 bfd909d8 beb90e80 beb90e80 3f913ab6 bf605809 beb90e80 3f372820 be029b57 3f372820 3f372820 bfbb59bc bd6137fb 3f372820 3feeb9a8 be1ae4d1 3feeb9a8 3feeb9a8 3fc3edd3 3f6e68c5 3feeb9a8 3f42ab4a 3f20ee6a 3f42ab4a 3f42ab4a 3fbc8167 3fc60f0f 3f42ab4a 3e93f911 bfaa9bc4 3e93f911 3e93f911 be354155 be71b7bc 3e93f911\012case float32/negative\012tol 0\012in x float32 5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf\012in indices int64 6 : -1 0 -5 4 2 2\012out float32 6 : 3f2fcdbf 3fb437c3 3fb437c3 3f2fcdbf 3fad4836 3fad4836\012case float32/none\012tol 0\012in x float32 4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21\012in indices int64 0 :\012arg axis int 1\012out float32 4,0 :\012case float32/int32-indices\012tol 0\012in x float32 4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21\012in indices int32 3 : 1 0 3\012arg axis int 1\012out float32 4,3 : bf1b5801 3fb437c3 beac9a7c 3ea8742a bfd5480d bde5dc55 bf6110a5 bfaf6e7b bec0e900 3f869d93 3faf12ec 3f428550\012case float32/uint8-indices\012tol 0\012in x float32 4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21\012in indices uint8 3 : 1 0 3\012arg axis int -1\012out float32 4,3 : bf1b5801 3fb437c3 beac9a7c 3ea8742a bfd5480d bde5dc55 bf6110a5 bfaf6e7b bec0e900 3f869d93 3faf12ec 3f428550\012case float32/2d-indices\012tol 0\012in x float32 4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21\012in indices int64 2,2 : 1 0 3 3\012arg axis int 0\012out float32 2,2,5 : bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21\012case float32/transposed\012tol 0\012in x float32 5,4,3 : 3fb437c3 3f9de929 3f1e9ac9 bfd5480d bf337a11 3fb4d837 bfaf6e7b 3f651f5f 3f878fee 3faf12ec 3fff180b 3fbba640 bf1b5801 bfa35cd3 bfbb59bc 3ea8742a 3f81afe5 3fc3edd3 bf6110a5 3f48709c 3fbc8167 3f869d93 3f913ab6 be354155 3fad4836 bdc280a8 be029b57 3fafd415 bda7fa4f be1ae4d1 bfcb3cd6 bfcb4338 3f20ee6a bf86306f bfd909d8 bfaa9bc4 beac9a7c bf478e17 3f372820 bde5dc55 bd8b27f0 3feeb9a8 bec0e900 3fa811d1 3f42ab4a 3f428550 beb90e80 3e93f911 3f2fcdbf bf70f198 bd6137fb 3ff22716 bfa27c3e 3f6e68c5 3fbe0e66 3f0c61cb 3fc60f0f 3f84bf21 bf605809 be71b7bc\012in indices int64 4 : 4 0 0 2\012arg axis int 0\012out float32 4,4,3 : 3f2fcdbf bf70f198 bd6137fb 3ff22716 bfa27c3e 3f6e68c5 3fbe0e66 3f0c61cb 3fc60f0f 3f84bf21 bf605809 be71b7bc 3fb437c3 3f9de929 3f1e9ac9 bfd5480d bf337a11 3fb4d837 bfaf6e7b 3f651f5f 3f878fee 3faf12ec 3fff180b 3fbba640 3fb437c3 3f9de929 3f1e9ac9 bfd5480d bf337a11 3fb4d837 bfaf6e7b 3f651f5f 3f878fee 3faf12ec 3fff180b 3fbba640 3fad4836 bdc280a8 be029b57 3fafd415 bda7fa4f be1ae4d1 bfcb3cd6 bfcb4338 3f20ee6a bf86306f bfd909d8 bfaa9bc4\012case float32/flattened\012tol 0\012in x float32 4,5 : 3fb437c3 bf1b5801 3fad4836 beac9a7c 3f2fcdbf bfd5480d 3ea8742a 3fafd415 bde5dc55 3ff22716 bfaf6e7b bf6110a5 bfcb3cd6 bec0e900 3fbe0e66 3faf12ec 3f869d93 bf86306f 3f428550 3f84bf21\012in indices int64 4 : 19 0 7 -1\012out float32 4 : 3f84bf21 3fb437c3 3fafd415 3f84bf21\012case float64/3x4x5-axis0\012tol 0\012in x float64 3,4,5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052 bff12c3f74f3a70a bffd50dea8813a0a bfe101278921c904 3ff248e0477d8662 bffa4a42b8359d72 bfc22e2f6f5c51b0 3ffa104c77af1b3a bfd5870d59918ec0 bfe3c00392aed92c 3fe34e1d825f2958 3fd4a03696138820 3fec5fe83df38840 bfff90ad63cb012a 3fc6ca46b3ec8e50 bff8d627b32a88a6 3fe88bf25caf0470 bffdfeb40846ceae bfcb44728c4c6940 bffc5b3785bba41e 3fd3b8a208e1d198 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff457a99cb06ce0 3fe0b6f11a97674c 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680\012in indices int64 7 : 1 2 2 0 2 1 2\012arg axis int 0\012out float64 7,4,5 : bff12c3f74f3a70a bffd50dea8813a0a bfe101278921c904 3ff248e0477d8662 bffa4a42b8359d72 bfc22e2f6f5c51b0 3ffa104c77af1b3a bfd5870d59918ec0 bfe3c00392aed92c 3fe34e1d825f2958 3fd4a03696138820 3fec5fe83df38840 bfff90ad63cb012a 3fc6ca46b3ec8e50 bff8d627b32a88a6 3fe88bf25caf0470 bffdfeb40846ceae bfcb44728c4c6940 bffc5b3785bba41e 3fd3b8a208e1d198 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff457a99cb06ce0 3fe0b6f11a97674c 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff457a99cb06ce0 3fe0b6f11a97674c 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff457a99cb06ce0 3fe0b6f11a97674c 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680 bff12c3f74f3a70a bffd50dea8813a0a bfe101278921c904 3ff248e0477d8662 bffa4a42b8359d72 bfc22e2f6f5c51b0 3ffa104c77af1b3a bfd5870d59918ec0 bfe3c00392aed92c 3fe34e1d825f2958 3fd4a03696138820 3fec5fe83df38840 bfff90ad63cb012a 3fc6ca46b3ec8e50 bff8d627b32a88a6 3fe88bf25caf0470 bffdfeb40846ceae bfcb44728c4c6940 bffc5b3785bba41e 3fd3b8a208e1d198 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff457a99cb06ce0 3fe0b6f11a97674c 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680\012case float64/3x4x5-axis1\012tol 0\012in x float64 3,4,5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052 bff12c3f74f3a70a bffd50dea8813a0a bfe101278921c904 3ff248e0477d8662 bffa4a42b8359d72 bfc22e2f6f5c51b0 3ffa104c77af1b3a bfd5870d59918ec0 bfe3c00392aed92c 3fe34e1d825f2958 3fd4a03696138820 3fec5fe83df38840 bfff90ad63cb012a 3fc6ca46b3ec8e50 bff8d627b32a88a6 3fe88bf25caf0470 bffdfeb40846ceae bfcb44728c4c6940 bffc5b3785bba41e 3fd3b8a208e1d198 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff457a99cb06ce0 3fe0b6f11a97674c 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680\012in indices int64 7 : 3 3 2 0 0 1 2\012arg axis int 1\012out float64 3,7,5 : bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 3fe88bf25caf0470 bffdfeb40846ceae bfcb44728c4c6940 bffc5b3785bba41e 3fd3b8a208e1d198 3fe88bf25caf0470 bffdfeb40846ceae bfcb44728c4c6940 bffc5b3785bba41e 3fd3b8a208e1d198 3fd4a03696138820 3fec5fe83df38840 bfff90ad63cb012a 3fc6ca46b3ec8e50 bff8d627b32a88a6 bff12c3f74f3a70a bffd50dea8813a0a bfe101278921c904 3ff248e0477d8662 bffa4a42b8359d72 bff12c3f74f3a70a bffd50dea8813a0a bfe101278921c904 3ff248e0477d8662 bffa4a42b8359d72 bfc22e2f6f5c51b0 3ffa104c77af1b3a bfd5870d59918ec0 bfe3c00392aed92c 3fe34e1d825f2958 3fd4a03696138820 3fec5fe83df38840 bfff90ad63cb012a 3fc6ca46b3ec8e50 bff8d627b32a88a6 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff457a99cb06ce0 3fe0b6f11a97674c 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98\012case float64/3x4x5-axis2\012tol 0\012in x float64 3,4,5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052 bff12c3f74f3a70a bffd50dea8813a0a bfe101278921c904 3ff248e0477d8662 bffa4a42b8359d72 bfc22e2f6f5c51b0 3ffa104c77af1b3a bfd5870d59918ec0 bfe3c00392aed92c 3fe34e1d825f2958 3fd4a03696138820 3fec5fe83df38840 bfff90ad63cb012a 3fc6ca46b3ec8e50 bff8d627b32a88a6 3fe88bf25caf0470 bffdfeb40846ceae bfcb44728c4c6940 bffc5b3785bba41e 3fd3b8a208e1d198 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff457a99cb06ce0 3fe0b6f11a97674c 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680\012in indices int64 7 : 0 4 4 1 2 2 4\012arg axis int 2\012out float64 3,4,7 : 3fea3acf5bc5d53c bff573d7193d450c bff573d7193d450c bfca713914fc3c60 bfc58a3b90e558f0 bfc58a3b90e558f0 bff573d7193d450c 3fed7e1aab7501d8 bff170bc6a71d73c bff170bc6a71d73c bfd557d74f5fdf88 bfe107394c901f50 bfe107394c901f50 bff170bc6a71d73c 3ff519f63b14c762 bfdd8bcae258f8f8 bfdd8bcae258f8f8 3ff38a115e8a38fa 3ff185e58f0fb5e0 3ff185e58f0fb5e0 bfdd8bcae258f8f8 bfe6243158f128dc bff598225d244052 bff598225d244052 3ff2bb7381fb9338 bff19c85beb08806 bff19c85beb08806 bff598225d244052 bff12c3f74f3a70a bffa4a42b8359d72 bffa4a42b8359d72 bffd50dea8813a0a bfe101278921c904 bfe101278921c904 bffa4a42b8359d72 bfc22e2f6f5c51b0 3fe34e1d825f2958 3fe34e1d825f2958 3ffa104c77af1b3a bfd5870d59918ec0 bfd5870d59918ec0 3fe34e1d825f2958 3fd4a03696138820 bff8d627b32a88a6 bff8d627b32a88a6 3fec5fe83df38840 bfff90ad63cb012a bfff90ad63cb012a bff8d627b32a88a6 3fe88bf25caf0470 3fd3b8a208e1d198 3fd3b8a208e1d198 bffdfeb40846ceae bfcb44728c4c6940 bfcb44728c4c6940 3fd3b8a208e1d198 3ff2844b0da8ec96 bfe8e40d839c8714 bfe8e40d839c8714 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 3fe0e2afd3c9ff64 bfe8e40d839c8714 3ff457a99cb06ce0 bfe92cf43a8bddd8 bfe92cf43a8bddd8 3fe0b6f11a97674c 3fcdc2f0a6485b10 3fcdc2f0a6485b10 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3ff2a8f0e3049b98 3ff2a8f0e3049b98 3fb5df716be6d0a0 3ff593202c3fbc68 3ff593202c3fbc68 3ff2a8f0e3049b98 3fdf87847cf98c10 3fd4e0282f7eb680 3fd4e0282f7eb680 bfe18060344bc81c bff74e0dc26b7870 bff74e0dc26b7870 3fd4e0282f7eb680\012case float64/3x4x5-axis-1\012tol 0\012in x float64 3,4,5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052 bff12c3f74f3a70a bffd50dea8813a0a bfe101278921c904 3ff248e0477d8662 bffa4a42b8359d72 bfc22e2f6f5c51b0 3ffa104c77af1b3a bfd5870d59918ec0 bfe3c00392aed92c 3fe34e1d825f2958 3fd4a03696138820 3fec5fe83df38840 bfff90ad63cb012a 3fc6ca46b3ec8e50 bff8d627b32a88a6 3fe88bf25caf0470 bffdfeb40846ceae bfcb44728c4c6940 bffc5b3785bba41e 3fd3b8a208e1d198 3ff2844b0da8ec96 3ffcd4c1b30e62e6 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe8e40d839c8714 3ff457a99cb06ce0 3fe0b6f11a97674c 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe92cf43a8bddd8 bfe7aa3a3528eb58 3fb5df716be6d0a0 3ff593202c3fbc68 3ffd0d78601f3bf4 3ff2a8f0e3049b98 3fdf87847cf98c10 bfe18060344bc81c bff74e0dc26b7870 bfd2b7ae35b70308 3fd4e0282f7eb680\012in indices int64 7 : 3 2 3 3 3 2 3\012arg axis int -1\012out float64 3,4,7 : bffc8d9e088ebf84 bfc58a3b90e558f0 bffc8d9e088ebf84 bffc8d9e088ebf84 bffc8d9e088ebf84 bfc58a3b90e558f0 bffc8d9e088ebf84 bfdd6bb19e096f38 bfe107394c901f50 bfdd6bb19e096f38 bfdd6bb19e096f38 bfdd6bb19e096f38 bfe107394c901f50 bfdd6bb19e096f38 bff8bf859192f61c 3ff185e58f0fb5e0 bff8bf859192f61c bff8bf859192f61c bff8bf859192f61c 3ff185e58f0fb5e0 bff8bf859192f61c 3ffa7802ac2de0a2 bff19c85beb08806 3ffa7802ac2de0a2 3ffa7802ac2de0a2 3ffa7802ac2de0a2 bff19c85beb08806 3ffa7802ac2de0a2 3ff248e0477d8662 bfe101278921c904 3ff248e0477d8662 3ff248e0477d8662 3ff248e0477d8662 bfe101278921c904 3ff248e0477d8662 bfe3c00392aed92c bfd5870d59918ec0 bfe3c00392aed92c bfe3c00392aed92c bfe3c00392aed92c bfd5870d59918ec0 bfe3c00392aed92c 3fc6ca46b3ec8e50 bfff90ad63cb012a 3fc6ca46b3ec8e50 3fc6ca46b3ec8e50 3fc6ca46b3ec8e50 bfff90ad63cb012a 3fc6ca46b3ec8e50 bffc5b3785bba41e bfcb44728c4c6940 bffc5b3785bba41e bffc5b3785bba41e bffc5b3785bba41e bfcb44728c4c6940 bffc5b3785bba41e bff822e7c02a9078 3fe0e2afd3c9ff64 bff822e7c02a9078 bff822e7c02a9078 bff822e7c02a9078 3fe0e2afd3c9ff64 bff822e7c02a9078 bfe1986aec0e4578 3fcdc2f0a6485b10 bfe1986aec0e4578 bfe1986aec0e4578 bfe1986aec0e4578 3fcdc2f0a6485b10 bfe1986aec0e4578 3ffd0d78601f3bf4 3ff593202c3fbc68 3ffd0d78601f3bf4 3ffd0d78601f3bf4 3ffd0d78601f3bf4 3ff593202c3fbc68 3ffd0d78601f3bf4 bfd2b7ae35b70308 bff74e0dc26b7870 bfd2b7ae35b70308 bfd2b7ae35b70308 bfd2b7ae35b70308 bff74e0dc26b7870 bfd2b7ae35b70308\012case float64/negative\012tol 0\012in x float64 5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c\012in indices int64 6 : -1 0 -5 4 2 2\012out float64 6 : bff573d7193d450c 3fea3acf5bc5d53c 3fea3acf5bc5d53c bff573d7193d450c bfc58a3b90e558f0 bfc58a3b90e558f0\012case float64/none\012tol 0\012in x float64 4,5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052\012in indices int64 0 :\012arg axis int 1\012out float64 4,0 :\012case float64/int32-indices\012tol 0\012in x float64 4,5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052\012in indices int32 3 : 1 0 3\012arg axis int 1\012out float64 4,3 : bfca713914fc3c60 3fea3acf5bc5d53c bffc8d9e088ebf84 bfd557d74f5fdf88 3fed7e1aab7501d8 bfdd6bb19e096f38 3ff38a115e8a38fa 3ff519f63b14c762 bff8bf859192f61c 3ff2bb7381fb9338 bfe6243158f128dc 3ffa7802ac2de0a2\012case float64/uint8-indices\012tol 0\012in x float64 4,5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052\012in indices uint8 3 : 1 0 3\012arg axis int -1\012out float64 4,3 : bfca713914fc3c60 3fea3acf5bc5d53c bffc8d9e088ebf84 bfd557d74f5fdf88 3fed7e1aab7501d8 bfdd6bb19e096f38 3ff38a115e8a38fa 3ff519f63b14c762 bff8bf859192f61c 3ff2bb7381fb9338 bfe6243158f128dc 3ffa7802ac2de0a2\012case float64/2d-indices\012tol 0\012in x float64 4,5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052\012in indices int64 2,2 : 1 0 3 3\012arg axis int 0\012out float64 2,2,5 : 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052\012case float64/transposed\012tol 0\012in x float64 5,4,3 : 3fea3acf5bc5d53c bff12c3f74f3a70a 3ff2844b0da8ec96 3fed7e1aab7501d8 bfc22e2f6f5c51b0 3ff457a99cb06ce0 3ff519f63b14c762 3fd4a03696138820 bfe7aa3a3528eb58 bfe6243158f128dc 3fe88bf25caf0470 3fdf87847cf98c10 bfca713914fc3c60 bffd50dea8813a0a 3ffcd4c1b30e62e6 bfd557d74f5fdf88 3ffa104c77af1b3a 3fe0b6f11a97674c 3ff38a115e8a38fa 3fec5fe83df38840 3fb5df716be6d0a0 3ff2bb7381fb9338 bffdfeb40846ceae bfe18060344bc81c bfc58a3b90e558f0 bfe101278921c904 3fe0e2afd3c9ff64 bfe107394c901f50 bfd5870d59918ec0 3fcdc2f0a6485b10 3ff185e58f0fb5e0 bfff90ad63cb012a 3ff593202c3fbc68 bff19c85beb08806 bfcb44728c4c6940 bff74e0dc26b7870 bffc8d9e088ebf84 3ff248e0477d8662 bff822e7c02a9078 bfdd6bb19e096f38 bfe3c00392aed92c bfe1986aec0e4578 bff8bf859192f61c 3fc6ca46b3ec8e50 3ffd0d78601f3bf4 3ffa7802ac2de0a2 bffc5b3785bba41e bfd2b7ae35b70308 bff573d7193d450c bffa4a42b8359d72 bfe8e40d839c8714 bff170bc6a71d73c 3fe34e1d825f2958 bfe92cf43a8bddd8 bfdd8bcae258f8f8 bff8d627b32a88a6 3ff2a8f0e3049b98 bff598225d244052 3fd3b8a208e1d198 3fd4e0282f7eb680\012in indices int64 4 : 4 0 0 2\012arg axis int 0\012out float64 4,4,3 : bff573d7193d450c bffa4a42b8359d72 bfe8e40d839c8714 bff170bc6a71d73c 3fe34e1d825f2958 bfe92cf43a8bddd8 bfdd8bcae258f8f8 bff8d627b32a88a6 3ff2a8f0e3049b98 bff598225d244052 3fd3b8a208e1d198 3fd4e0282f7eb680 3fea3acf5bc5d53c bff12c3f74f3a70a 3ff2844b0da8ec96 3fed7e1aab7501d8 bfc22e2f6f5c51b0 3ff457a99cb06ce0 3ff519f63b14c762 3fd4a03696138820 bfe7aa3a3528eb58 bfe6243158f128dc 3fe88bf25caf0470 3fdf87847cf98c10 3fea3acf5bc5d53c bff12c3f74f3a70a 3ff2844b0da8ec96 3fed7e1aab7501d8 bfc22e2f6f5c51b0 3ff457a99cb06ce0 3ff519f63b14c762 3fd4a03696138820 bfe7aa3a3528eb58 bfe6243158f128dc 3fe88bf25caf0470 3fdf87847cf98c10 bfc58a3b90e558f0 bfe101278921c904 3fe0e2afd3c9ff64 bfe107394c901f50 bfd5870d59918ec0 3fcdc2f0a6485b10 3ff185e58f0fb5e0 bfff90ad63cb012a 3ff593202c3fbc68 bff19c85beb08806 bfcb44728c4c6940 bff74e0dc26b7870\012case float64/flattened\012tol 0\012in x float64 4,5 : 3fea3acf5bc5d53c bfca713914fc3c60 bfc58a3b90e558f0 bffc8d9e088ebf84 bff573d7193d450c 3fed7e1aab7501d8 bfd557d74f5fdf88 bfe107394c901f50 bfdd6bb19e096f38 bff170bc6a71d73c 3ff519f63b14c762 3ff38a115e8a38fa 3ff185e58f0fb5e0 bff8bf859192f61c bfdd8bcae258f8f8 bfe6243158f128dc 3ff2bb7381fb9338 bff19c85beb08806 3ffa7802ac2de0a2 bff598225d244052\012in indices int64 4 : 19 0 7 -1\012out float64 4 : bff598225d244052 3fea3acf5bc5d53c bfe107394c901f50 bff598225d244052\012case complex128/3x4-axis-1\012tol 0\012in x complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012in indices int64 3 : 2 0 -1\012arg axis int 1\012out complex128 3,3 : 3fe5b803f8d8817c bffa80de59fcb540 bff439a4e199abe6 bfceecfc02d08ee0 bffec34a412bab28 bfe2c67cc57f5e20 3fd36238b7a70a50 bfea7bff18446804 3fff0380d523151a bfe8fcddeab5069c 3ff7e137e58624d4 3fff4fec2a19619c bfee4bceb7a2aa0c bfccf34b8bc0cb30 bfff971de15a2810 bff1ac7825631ea0 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012case complex64/3x4-axis-1\012tol 0\012in x complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012in indices int64 3 : 2 0 -1\012arg axis int 1\012out complex64 3,3 : 3f13ea0a 3f4effdd bd6fe614 bfe8fa4f bffe0346 bf459c5a bfdc2314 bfc148e0 3ff3f099 bcc0bb5e bf619fc7 3ea32246 3efeba2a 3e5bba0c 3eb4b6ca bee408f0 bec92707 bd5d5990\012"}
;
string_0_sysvq0asl const takeCases_0_tak8wb5cf1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I12079629678876268111_tak8wb5cf1)}
;
