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
LongString_0_sysvq0asl const strlit_0_I12855444102283663260_anyj5q3d = {
  .fullLen_0 = IL64(54510), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function any\012case bool/n0\012tol 0\012in x bool 0 :\012out bool - : 0\012case bool/n1\012tol 0\012in x bool 1 : 1\012out bool - : 1\012case bool/n2\012tol 0\012in x bool 2 : 1 1\012out bool - : 1\012case bool/n9\012tol 0\012in x bool 9 : 0 0 0 1 0 1 1 0 1\012out bool - : 1\012case bool/special\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012out bool - : 1\012case bool/3x4-all\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 0 0 0 1\012arg axis none\012out bool - : 1\012case bool/3x4-axis0\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 0 0 0 1\012arg axis int 0\012out bool 4 : 1 1 0 1\012case bool/3x4-axis1\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 0 0 0 1\012arg axis int 1\012out bool 3 : 1 1 1\012case bool/3x4-axis-1\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 0 0 0 1\012arg axis int -1\012out bool 3 : 1 1 1\012case bool/3x4-axis-2\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 0 0 0 1\012arg axis int -2\012out bool 4 : 1 1 0 1\012case bool/3x4-axes0+1\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 0 0 0 1\012arg axis ints 0,1\012out bool - : 1\012case bool/3x4-axes1+0\012tol 0\012in x bool 3,4 : 1 0 0 1 0 1 0 0 0 0 0 1\012arg axis ints 1,0\012out bool - : 1\012case bool/2x3x4-all\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis none\012out bool - : 1\012case bool/2x3x4-axis0\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis int 0\012out bool 3,4 : 1 1 1 0 0 1 0 1 1 1 1 0\012case bool/2x3x4-axis1\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis int 1\012out bool 2,4 : 1 1 1 0 1 1 1 1\012case bool/2x3x4-axis2\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case bool/2x3x4-axes0+2\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case bool/2x3x4-axes1+2\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis ints 1,2\012out bool 2 : 1 1\012case bool/2x3x4-axes0+1\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case bool/2x3x4-axes0+1+2\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis ints 0,1,2\012out bool - : 1\012case bool/2x3x4-axes\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis ints -\012out bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012case bool/2x3x4-axis1-keepdims\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 0 1 1 1 1\012case bool/2x3x4-all-keepdims\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case bool/2x3x4-axes-keepdims\012tol 0\012in x bool 2,3,4 : 1 1 1 0 0 1 0 0 0 0 1 0 0 1 0 0 0 0 0 1 1 1 1 0\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case bool/3x1-all\012tol 0\012in x bool 3,1 : 1 0 1\012arg axis none\012out bool - : 1\012case bool/3x1-axis0\012tol 0\012in x bool 3,1 : 1 0 1\012arg axis int 0\012out bool 1 : 1\012case bool/3x1-axis1\012tol 0\012in x bool 3,1 : 1 0 1\012arg axis int 1\012out bool 3 : 1 0 1\012case bool/2x0x3-all\012tol 0\012in x bool 2,0,3 :\012arg axis none\012out bool - : 0\012case bool/2x0x3-axis0\012tol 0\012in x bool 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case bool/2x0x3-axis1\012tol 0\012in x bool 2,0,3 :\012arg axis int 1\012out bool 2,3 : 0 0 0 0 0 0\012case bool/2x0x3-axis2\012tol 0\012in x bool 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case bool/2x0x3-axis1-keepdims\012tol 0\012in x bool 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 0 0 0 0 0 0\012case bool/2x0x3-all-keepdims\012tol 0\012in x bool 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case bool/2x0x3-axes-keepdims\012tol 0\012in x bool 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case bool/scalar-all\012tol 0\012in x bool - : 0\012arg axis none\012out bool - : 0\012case int8/n0\012tol 0\012in x int8 0 :\012out bool - : 0\012case int8/n1\012tol 0\012in x int8 1 : 127\012out bool - : 1\012case int8/n2\012tol 0\012in x int8 2 : 127 -128\012out bool - : 1\012case int8/n9\012tol 0\012in x int8 9 : 127 -128 43 -85 -48 83 -16 -47 -6\012out bool - : 1\012case int8/special\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012out bool - : 1\012case int8/3x4-all\012tol 0\012in x int8 3,4 : 127 -128 -29 100 -23 5 -21 -3 82 100 -64 71\012arg axis none\012out bool - : 1\012case int8/3x4-axis0\012tol 0\012in x int8 3,4 : 127 -128 -29 100 -23 5 -21 -3 82 100 -64 71\012arg axis int 0\012out bool 4 : 1 1 1 1\012case int8/3x4-axis1\012tol 0\012in x int8 3,4 : 127 -128 -29 100 -23 5 -21 -3 82 100 -64 71\012arg axis int 1\012out bool 3 : 1 1 1\012case int8/3x4-axis-1\012tol 0\012in x int8 3,4 : 127 -128 -29 100 -23 5 -21 -3 82 100 -64 71\012arg axis int -1\012out bool 3 : 1 1 1\012case int8/3x4-axis-2\012tol 0\012in x int8 3,4 : 127 -128 -29 100 -23 5 -21 -3 82 100 -64 71\012arg axis int -2\012out bool 4 : 1 1 1 1\012case int8/3x4-axes0+1\012tol 0\012in x int8 3,4 : 127 -128 -29 100 -23 5 -21 -3 82 100 -64 71\012arg axis ints 0,1\012out bool - : 1\012case int8/3x4-axes1+0\012tol 0\012in x int8 3,4 : 127 -128 -29 100 -23 5 -21 -3 82 100 -64 71\012arg axis ints 1,0\012out bool - : 1\012case int8/2x3x4-all\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis none\012out bool - : 1\012case int8/2x3x4-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case int8/2x3x4-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case int8/2x3x4-axis2\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case int8/2x3x4-axes0+2\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case int8/2x3x4-axes1+2\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis ints 1,2\012out bool 2 : 1 1\012case int8/2x3x4-axes0+1\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case int8/2x3x4-axes0+1+2\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis ints 0,1,2\012out bool - : 1\012case int8/2x3x4-axes\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis ints -\012out bool 2,3,4 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case int8/2x3x4-axis1-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case int8/2x3x4-all-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case int8/2x3x4-axes-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 -8 -3 -72 54 66 -62 33 -53 -74 -61 -51 100 21 -27 -44 -91 38 20 -40 -3 -90 -68\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case int8/3x1-all\012tol 0\012in x int8 3,1 : 127 -128 33\012arg axis none\012out bool - : 1\012case int8/3x1-axis0\012tol 0\012in x int8 3,1 : 127 -128 33\012arg axis int 0\012out bool 1 : 1\012case int8/3x1-axis1\012tol 0\012in x int8 3,1 : 127 -128 33\012arg axis int 1\012out bool 3 : 1 1 1\012case int8/2x0x3-all\012tol 0\012in x int8 2,0,3 :\012arg axis none\012out bool - : 0\012case int8/2x0x3-axis0\012tol 0\012in x int8 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case int8/2x0x3-axis1\012tol 0\012in x int8 2,0,3 :\012arg axis int 1\012out bool 2,3 : 0 0 0 0 0 0\012case int8/2x0x3-axis2\012tol 0\012in x int8 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case int8/2x0x3-axis1-keepdims\012tol 0\012in x int8 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 0 0 0 0 0 0\012case int8/2x0x3-all-keepdims\012tol 0\012in x int8 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case int8/2x0x3-axes-keepdims\012tol 0\012in x int8 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case int8/scalar-all\012tol 0\012in x int8 - : 127\012arg axis none\012out bool - : 1\012case int64/n0\012tol 0\012in x int64 0 :\012out bool - : 0\012case int64/n1\012tol 0\012in x int64 1 : 9223372036854775807\012out bool - : 1\012case int64/n2\012tol 0\012in x int64 2 : 9223372036854775807 -9223372036854775808\012out bool - : 1\012case int64/n9\012tol 0\012in x int64 9 : 9223372036854775807 -9223372036854775808 -50 -17 83 32 85 -39 -91\012out bool - : 1\012case int64/special\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012out bool - : 1\012case int64/3x4-all\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -65 -32 -9 66 -67 52 -9 -55 -16 -67\012arg axis none\012out bool - : 1\012case int64/3x4-axis0\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -65 -32 -9 66 -67 52 -9 -55 -16 -67\012arg axis int 0\012out bool 4 : 1 1 1 1\012case int64/3x4-axis1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -65 -32 -9 66 -67 52 -9 -55 -16 -67\012arg axis int 1\012out bool 3 : 1 1 1\012case int64/3x4-axis-1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -65 -32 -9 66 -67 52 -9 -55 -16 -67\012arg axis int -1\012out bool 3 : 1 1 1\012case int64/3x4-axis-2\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -65 -32 -9 66 -67 52 -9 -55 -16 -67\012arg axis int -2\012out bool 4 : 1 1 1 1\012case int64/3x4-axes0+1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -65 -32 -9 66 -67 52 -9 -55 -16 -67\012arg axis ints 0,1\012out bool - : 1\012case int64/3x4-axes1+0\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -65 -32 -9 66 -67 52 -9 -55 -16 -67\012arg axis ints 1,0\012out bool - : 1\012case int64/2x3x4-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis none\012out bool - : 1\012case int64/2x3x4-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case int64/2x3x4-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case int64/2x3x4-axis2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case int64/2x3x4-axes0+2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case int64/2x3x4-axes1+2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis ints 1,2\012out bool 2 : 1 1\012case int64/2x3x4-axes0+1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case int64/2x3x4-axes0+1+2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis ints 0,1,2\012out bool - : 1\012case int64/2x3x4-axes\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis ints -\012out bool 2,3,4 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case int64/2x3x4-axis1-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case int64/2x3x4-all-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case int64/2x3x4-axes-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -52 81 -24 6 38 7 -21 90 77 -58 44 81 25 53 66 53 51 -20 13 43 -3 -23\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case int64/3x1-all\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 59\012arg axis none\012out bool - : 1\012case int64/3x1-axis0\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 59\012arg axis int 0\012out bool 1 : 1\012case int64/3x1-axis1\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 59\012arg axis int 1\012out bool 3 : 1 1 1\012case int64/2x0x3-all\012tol 0\012in x int64 2,0,3 :\012arg axis none\012out bool - : 0\012case int64/2x0x3-axis0\012tol 0\012in x int64 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case int64/2x0x3-axis1\012tol 0\012in x int64 2,0,3 :\012arg axis int 1\012out bool 2,3 : 0 0 0 0 0 0\012case int64/2x0x3-axis2\012tol 0\012in x int64 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case int64/2x0x3-axis1-keepdims\012tol 0\012in x int64 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 0 0 0 0 0 0\012case int64/2x0x3-all-keepdims\012tol 0\012in x int64 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case int64/2x0x3-axes-keepdims\012tol 0\012in x int64 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case int64/scalar-all\012tol 0\012in x int64 - : 9223372036854775807\012arg axis none\012out bool - : 1\012case uint8/n0\012tol 0\012in x uint8 0 :\012out bool - : 0\012case uint8/n1\012tol 0\012in x uint8 1 : 255\012out bool - : 1\012case uint8/n2\012tol 0\012in x uint8 2 : 255 0\012out bool - : 1\012case uint8/n9\012tol 0\012in x uint8 9 : 255 0 47 11 17 82 9 41 15\012out bool - : 1\012case uint8/special\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012out bool - : 1\012case uint8/3x4-all\012tol 0\012in x uint8 3,4 : 255 0 92 25 15 81 90 56 83 57 28 18\012arg axis none\012out bool - : 1\012case uint8/3x4-axis0\012tol 0\012in x uint8 3,4 : 255 0 92 25 15 81 90 56 83 57 28 18\012arg axis int 0\012out bool 4 : 1 1 1 1\012case uint8/3x4-axis1\012tol 0\012in x uint8 3,4 : 255 0 92 25 15 81 90 56 83 57 28 18\012arg axis int 1\012out bool 3 : 1 1 1\012case uint8/3x4-axis-1\012tol 0\012in x uint8 3,4 : 255 0 92 25 15 81 90 56 83 57 28 18\012arg axis int -1\012out bool 3 : 1 1 1\012case uint8/3x4-axis-2\012tol 0\012in x uint8 3,4 : 255 0 92 25 15 81 90 56 83 57 28 18\012arg axis int -2\012out bool 4 : 1 1 1 1\012case uint8/3x4-axes0+1\012tol 0\012in x uint8 3,4 : 255 0 92 25 15 81 90 56 83 57 28 18\012arg axis ints 0,1\012out bool - : 1\012case uint8/3x4-axes1+0\012tol 0\012in x uint8 3,4 : 255 0 92 25 15 81 90 56 83 57 28 18\012arg axis ints 1,0\012out bool - : 1\012case uint8/2x3x4-all\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis none\012out bool - : 1\012case uint8/2x3x4-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case uint8/2x3x4-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case uint8/2x3x4-axis2\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case uint8/2x3x4-axes0+2\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case uint8/2x3x4-axes1+2\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis ints 1,2\012out bool 2 : 1 1\012case uint8/2x3x4-axes0+1\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case uint8/2x3x4-axes0+1+2\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis ints 0,1,2\012out bool - : 1\012case uint8/2x3x4-axes\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis ints -\012out bool 2,3,4 : 1 0 1 1 1 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case uint8/2x3x4-axis1-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case uint8/2x3x4-all-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case uint8/2x3x4-axes-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 79 22 82 0 88 72 80 5 48 27 20 54 43 10 38 44 29 11 79 48 39 14\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case uint8/3x1-all\012tol 0\012in x uint8 3,1 : 255 0 6\012arg axis none\012out bool - : 1\012case uint8/3x1-axis0\012tol 0\012in x uint8 3,1 : 255 0 6\012arg axis int 0\012out bool 1 : 1\012case uint8/3x1-axis1\012tol 0\012in x uint8 3,1 : 255 0 6\012arg axis int 1\012out bool 3 : 1 0 1\012case uint8/2x0x3-all\012tol 0\012in x uint8 2,0,3 :\012arg axis none\012out bool - : 0\012case uint8/2x0x3-axis0\012tol 0\012in x uint8 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case uint8/2x0x3-axis1\012tol 0\012in x uint8 2,0,3 :\012arg axis int 1\012out bool 2,3 : 0 0 0 0 0 0\012case uint8/2x0x3-axis2\012tol 0\012in x uint8 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case uint8/2x0x3-axis1-keepdims\012tol 0\012in x uint8 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 0 0 0 0 0 0\012case uint8/2x0x3-all-keepdims\012tol 0\012in x uint8 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case uint8/2x0x3-axes-keepdims\012tol 0\012in x uint8 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case uint8/scalar-all\012tol 0\012in x uint8 - : 255\012arg axis none\012out bool - : 1\012case uint64/n0\012tol 0\012in x uint64 0 :\012out bool - : 0\012case uint64/n1\012tol 0\012in x uint64 1 : 18446744073709551615\012out bool - : 1\012case uint64/n2\012tol 0\012in x uint64 2 : 18446744073709551615 0\012out bool - : 1\012case uint64/n9\012tol 0\012in x uint64 9 : 18446744073709551615 0 90 89 8 61 86 77 95\012out bool - : 1\012case uint64/special\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012out bool - : 1\012case uint64/3x4-all\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 53 88 88 62 82 77 20 20 97 78\012arg axis none\012out bool - : 1\012case uint64/3x4-axis0\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 53 88 88 62 82 77 20 20 97 78\012arg axis int 0\012out bool 4 : 1 1 1 1\012case uint64/3x4-axis1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 53 88 88 62 82 77 20 20 97 78\012arg axis int 1\012out bool 3 : 1 1 1\012case uint64/3x4-axis-1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 53 88 88 62 82 77 20 20 97 78\012arg axis int -1\012out bool 3 : 1 1 1\012case uint64/3x4-axis-2\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 53 88 88 62 82 77 20 20 97 78\012arg axis int -2\012out bool 4 : 1 1 1 1\012case uint64/3x4-axes0+1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 53 88 88 62 82 77 20 20 97 78\012arg axis ints 0,1\012out bool - : 1\012case uint64/3x4-axes1+0\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 53 88 88 62 82 77 20 20 97 78\012arg axis ints 1,0\012out bool - : 1\012case uint64/2x3x4-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis none\012out bool - : 1\012case uint64/2x3x4-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case uint64/2x3x4-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case uint64/2x3x4-axis2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case uint64/2x3x4-axes0+2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case uint64/2x3x4-axes1+2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis ints 1,2\012out bool 2 : 1 1\012case uint64/2x3x4-axes0+1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case uint64/2x3x4-axes0+1+2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis ints 0,1,2\012out bool - : 1\012case uint64/2x3x4-axes\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis ints -\012out bool 2,3,4 : 1 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 0 1 1\012case uint64/2x3x4-axis1-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case uint64/2x3x4-all-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case uint64/2x3x4-axes-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 72 23 99 38 1 80 96 26 61 7 22 42 70 68 34 40 44 83 29 0 72 78\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case uint64/3x1-all\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 14\012arg axis none\012out bool - : 1\012case uint64/3x1-axis0\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 14\012arg axis int 0\012out bool 1 : 1\012case uint64/3x1-axis1\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 14\012arg axis int 1\012out bool 3 : 1 0 1\012case uint64/2x0x3-all\012tol 0\012in x uint64 2,0,3 :\012arg axis none\012out bool - : 0\012case uint64/2x0x3-axis0\012tol 0\012in x uint64 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case uint64/2x0x3-axis1\012tol 0\012in x uint64 2,0,3 :\012arg axis int 1\012out bool 2,3 : 0 0 0 0 0 0\012case uint64/2x0x3-axis2\012tol 0\012in x uint64 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case uint64/2x0x3-axis1-keepdims\012tol 0\012in x uint64 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 0 0 0 0 0 0\012case uint64/2x0x3-all-keepdims\012tol 0\012in x uint64 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case uint64/2x0x3-axes-keepdims\012tol 0\012in x uint64 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case uint64/scalar-all\012tol 0\012in x uint64 - : 18446744073709551615\012arg axis none\012out bool - : 1\012case float32/n0\012tol 0\012in x float32 0 :\012out bool - : 0\012case float32/n1\012tol 0\012in x float32 1 : 3fe3ce31\012out bool - : 1\012case float32/n2\012tol 0\012in x float32 2 : 3fb4eecf be31e215\012out bool - : 1\012case float32/n9\012tol 0\012in x float32 9 : 3f98892c 3fdb01ef bfa9b8df bfce441c 3fbec534 3ec370a1 3fe2d718 bf0636ac 3fbf8fa5\012out bool - : 1\012case float32/special\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012out bool - : 1\012case float32/zeros\012tol 0\012in x float32 10 : 40200000 80000000 00000000 bfc00000 40200000 00000000 80000000 3a83126f bfc00000 40e00000\012out bool - : 1\012case float32/minus-zeros\012tol 0\012in x float32 2 : 80000000 80000000\012out bool - : 0\012case float32/zeros-both\012tol 0\012in x float32 5 : 00000000 80000000 00000000 80000000 80000000\012out bool - : 0\012case float32/3x4-all\012tol 0\012in x float32 3,4 : 3fba54d4 bfae6bf3 bfe41bf5 be08105c 3f7cfcdf 3fe46a5c 3fa47c93 3f9d8a3e bf0507b3 bea362d5 bf8a6cc8 3f7c76a9\012arg axis none\012out bool - : 1\012case float32/3x4-axis0\012tol 0\012in x float32 3,4 : 3fba54d4 bfae6bf3 bfe41bf5 be08105c 3f7cfcdf 3fe46a5c 3fa47c93 3f9d8a3e bf0507b3 bea362d5 bf8a6cc8 3f7c76a9\012arg axis int 0\012out bool 4 : 1 1 1 1\012case float32/3x4-axis1\012tol 0\012in x float32 3,4 : 3fba54d4 bfae6bf3 bfe41bf5 be08105c 3f7cfcdf 3fe46a5c 3fa47c93 3f9d8a3e bf0507b3 bea362d5 bf8a6cc8 3f7c76a9\012arg axis int 1\012out bool 3 : 1 1 1\012case float32/3x4-axis-1\012tol 0\012in x float32 3,4 : 3fba54d4 bfae6bf3 bfe41bf5 be08105c 3f7cfcdf 3fe46a5c 3fa47c93 3f9d8a3e bf0507b3 bea362d5 bf8a6cc8 3f7c76a9\012arg axis int -1\012out bool 3 : 1 1 1\012case float32/3x4-axis-2\012tol 0\012in x float32 3,4 : 3fba54d4 bfae6bf3 bfe41bf5 be08105c 3f7cfcdf 3fe46a5c 3fa47c93 3f9d8a3e bf0507b3 bea362d5 bf8a6cc8 3f7c76a9\012arg axis int -2\012out bool 4 : 1 1 1 1\012case float32/3x4-axes0+1\012tol 0\012in x float32 3,4 : 3fba54d4 bfae6bf3 bfe41bf5 be08105c 3f7cfcdf 3fe46a5c 3fa47c93 3f9d8a3e bf0507b3 bea362d5 bf8a6cc8 3f7c76a9\012arg axis ints 0,1\012out bool - : 1\012case float32/3x4-axes1+0\012tol 0\012in x float32 3,4 : 3fba54d4 bfae6bf3 bfe41bf5 be08105c 3f7cfcdf 3fe46a5c 3fa47c93 3f9d8a3e bf0507b3 bea362d5 bf8a6cc8 3f7c76a9\012arg axis ints 1,0\012out bool - : 1\012case float32/2x3x4-all\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis none\012out bool - : 1\012case float32/2x3x4-axis0\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case float32/2x3x4-axis1\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case float32/2x3x4-axis2\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case float32/2x3x4-axes0+2\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case float32/2x3x4-axes1+2\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis ints 1,2\012out bool 2 : 1 1\012case float32/2x3x4-axes0+1\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case float32/2x3x4-axes0+1+2\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis ints 0,1,2\012out bool - : 1\012case float32/2x3x4-axes\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis ints -\012out bool 2,3,4 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float32/2x3x4-axis1-keepdims\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case float32/2x3x4-all-keepdims\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case float32/2x3x4-axes-keepdims\012tol 0\012in x float32 2,3,4 : 3eda5ddc 3f708db8 bf94d98c bf2dd757 bff6048f bfbf1806 3e8b63e7 bf8e8cfa bfada00d 3fd309e3 3ff118b0 3fd0cab2 3fe70043 3fabcd13 bfc3a6a4 bf84f3ef bfdece55 bf4aafa6 be12394f bf2b6da9 be329718 bf2e6e7f 3fb1d229 bff05c5e\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case float32/3x1-all\012tol 0\012in x float32 3,1 : 3ff1d449 bf44ce91 bfb5319e\012arg axis none\012out bool - : 1\012case float32/3x1-axis0\012tol 0\012in x float32 3,1 : 3ff1d449 bf44ce91 bfb5319e\012arg axis int 0\012out bool 1 : 1\012case float32/3x1-axis1\012tol 0\012in x float32 3,1 : 3ff1d449 bf44ce91 bfb5319e\012arg axis int 1\012out bool 3 : 1 1 1\012case float32/2x0x3-all\012tol 0\012in x float32 2,0,3 :\012arg axis none\012out bool - : 0\012case float32/2x0x3-axis0\012tol 0\012in x float32 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case float32/2x0x3-axis1\012tol 0\012in x float32 2,0,3 :\012arg axis int 1\012out bool 2,3 : 0 0 0 0 0 0\012case float32/2x0x3-axis2\012tol 0\012in x float32 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case float32/2x0x3-axis1-keepdims\012tol 0\012in x float32 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 0 0 0 0 0 0\012case float32/2x0x3-all-keepdims\012tol 0\012in x float32 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case float32/2x0x3-axes-keepdims\012tol 0\012in x float32 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case float32/scalar-all\012tol 0\012in x float32 - : 3fd8232d\012arg axis none\012out bool - : 1\012case float64/n0\012tol 0\012in x float64 0 :\012out bool - : 0\012case float64/n1\012tol 0\012in x float64 1 : 3ffc1f8a50baf04e\012out bool - : 1\012case float64/n2\012tol 0\012in x float64 2 : 3ff3c31640ae2902 3fe54780535873c8\012out bool - : 1\012case float64/n9\012tol 0\012in x float64 9 : 3fa08eaaf36e2bc0 3ff68eafb09d2c88 bfd5d957eedb3cf8 3fd1808d23421140 3fbe7455db08fe00 3fdd8ab05b39cd18 bffb430e6cff47d0 3ffe48861eaca0ae bfe80faa338720a0\012out bool - : 1\012case float64/special\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012out bool - : 1\012case float64/zeros\012tol 0\012in x float64 10 : 4004000000000000 8000000000000000 0000000000000000 bff8000000000000 4004000000000000 0000000000000000 8000000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012out bool - : 1\012case float64/minus-zeros\012tol 0\012in x float64 2 : 8000000000000000 8000000000000000\012out bool - : 0\012case float64/zeros-both\012tol 0\012in x float64 5 : 0000000000000000 8000000000000000 0000000000000000 8000000000000000 8000000000000000\012out bool - : 0\012case float64/3x4-all\012tol 0\012in x float64 3,4 : 3ffce224e7a62c8a bffd0fb8e735f708 3fc294d5c1a883b0 3ff2530df68e7eba 3ffd6804fa7d222c bff11c065f9cbf36 3ffa7f6c5a2979b8 bfcc8a62df2b07b0 bfe90892aaad0084 3ffddd3039f559a0 bff59d1fc42ea4ce 3fe52aa44560d364\012arg axis none\012out bool - : 1\012case float64/3x4-axis0\012tol 0\012in x float64 3,4 : 3ffce224e7a62c8a bffd0fb8e735f708 3fc294d5c1a883b0 3ff2530df68e7eba 3ffd6804fa7d222c bff11c065f9cbf36 3ffa7f6c5a2979b8 bfcc8a62df2b07b0 bfe90892aaad0084 3ffddd3039f559a0 bff59d1fc42ea4ce 3fe52aa44560d364\012arg axis int 0\012out bool 4 : 1 1 1 1\012case float64/3x4-axis1\012tol 0\012in x float64 3,4 : 3ffce224e7a62c8a bffd0fb8e735f708 3fc294d5c1a883b0 3ff2530df68e7eba 3ffd6804fa7d222c bff11c065f9cbf36 3ffa7f6c5a2979b8 bfcc8a62df2b07b0 bfe90892aaad0084 3ffddd3039f559a0 bff59d1fc42ea4ce 3fe52aa44560d364\012arg axis int 1\012out bool 3 : 1 1 1\012case float64/3x4-axis-1\012tol 0\012in x float64 3,4 : 3ffce224e7a62c8a bffd0fb8e735f708 3fc294d5c1a883b0 3ff2530df68e7eba 3ffd6804fa7d222c bff11c065f9cbf36 3ffa7f6c5a2979b8 bfcc8a62df2b07b0 bfe90892aaad0084 3ffddd3039f559a0 bff59d1fc42ea4ce 3fe52aa44560d364\012arg axis int -1\012out bool 3 : 1 1 1\012case float64/3x4-axis-2\012tol 0\012in x float64 3,4 : 3ffce224e7a62c8a bffd0fb8e735f708 3fc294d5c1a883b0 3ff2530df68e7eba 3ffd6804fa7d222c bff11c065f9cbf36 3ffa7f6c5a2979b8 bfcc8a62df2b07b0 bfe90892aaad0084 3ffddd3039f559a0 bff59d1fc42ea4ce 3fe52aa44560d364\012arg axis int -2\012out bool 4 : 1 1 1 1\012case float64/3x4-axes0+1\012tol 0\012in x float64 3,4 : 3ffce224e7a62c8a bffd0fb8e735f708 3fc294d5c1a883b0 3ff2530df68e7eba 3ffd6804fa7d222c bff11c065f9cbf36 3ffa7f6c5a2979b8 bfcc8a62df2b07b0 bfe90892aaad0084 3ffddd3039f559a0 bff59d1fc42ea4ce 3fe52aa44560d364\012arg axis ints 0,1\012out bool - : 1\012case float64/3x4-axes1+0\012tol 0\012in x float64 3,4 : 3ffce224e7a62c8a bffd0fb8e735f708 3fc294d5c1a883b0 3ff2530df68e7eba 3ffd6804fa7d222c bff11c065f9cbf36 3ffa7f6c5a2979b8 bfcc8a62df2b07b0 bfe90892aaad0084 3ffddd3039f559a0 bff59d1fc42ea4ce 3fe52aa44560d364\012arg axis ints 1,0\012out bool - : 1\012case float64/2x3x4-all\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis none\012out bool - : 1\012case float64/2x3x4-axis0\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case float64/2x3x4-axis1\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case float64/2x3x4-axis2\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case float64/2x3x4-axes0+2\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case float64/2x3x4-axes1+2\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis ints 1,2\012out bool 2 : 1 1\012case float64/2x3x4-axes0+1\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case float64/2x3x4-axes0+1+2\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis ints 0,1,2\012out bool - : 1\012case float64/2x3x4-axes\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis ints -\012out bool 2,3,4 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float64/2x3x4-axis1-keepdims\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case float64/2x3x4-all-keepdims\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case float64/2x3x4-axes-keepdims\012tol 0\012in x float64 2,3,4 : 3fd99fcabea88868 bff8f93b44540256 bfd49541d65d7810 3ff3820fbd0d2a7e 3ff8513cf04917de bfe1c8ef960a0e04 3fec25f632c0af9c bfe28fb7b1267140 3f82a9213f309000 bfe6dc45c6ddc0f0 bfc2240f74a91140 3fcc522e1ec954b0 3fd8e44e50e87888 bff69ea62a49a2ac bff6456b6fa84296 bfeeac15d031a058 bff5a868de74d912 3ff3fdfd523eac7c bfe95bb6357450cc 3ffce4b084ebac18 bfc1c0fa60d04350 3ffb86fd02533580 3fedc2e0431b6a3c bfffe237a828dd74\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case float64/3x1-all\012tol 0\012in x float64 3,1 : 3ffc720f69b96b4e 3ffb68072283688a 3fee34609a77438c\012arg axis none\012out bool - : 1\012case float64/3x1-axis0\012tol 0\012in x float64 3,1 : 3ffc720f69b96b4e 3ffb68072283688a 3fee34609a77438c\012arg axis int 0\012out bool 1 : 1\012case float64/3x1-axis1\012tol 0\012in x float64 3,1 : 3ffc720f69b96b4e 3ffb68072283688a 3fee34609a77438c\012arg axis int 1\012out bool 3 : 1 1 1\012case float64/2x0x3-all\012tol 0\012in x float64 2,0,3 :\012arg axis none\012out bool - : 0\012case float64/2x0x3-axis0\012tol 0\012in x float64 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case float64/2x0x3-axis1\012tol 0\012in x float64 2,0,3 :\012arg axis int 1\012out bool 2,3 : 0 0 0 0 0 0\012case float64/2x0x3-axis2\012tol 0\012in x float64 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case float64/2x0x3-axis1-keepdims\012tol 0\012in x float64 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 0 0 0 0 0 0\012case float64/2x0x3-all-keepdims\012tol 0\012in x float64 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case float64/2x0x3-axes-keepdims\012tol 0\012in x float64 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case float64/scalar-all\012tol 0\012in x float64 - : bffd1d7253cb565e\012arg axis none\012out bool - : 1\012case complex128/3x4/axis-all\012tol 0\012in x complex128 3,4 : 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 8000000000000000 8000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012arg axis none\012out bool - : 1\012case complex128/3x4/axis-axis0\012tol 0\012in x complex128 3,4 : 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 8000000000000000 8000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012arg axis int 0\012out bool 4 : 1 1 1 1\012case complex128/3x4/axis-axis1\012tol 0\012in x complex128 3,4 : 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 8000000000000000 8000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012arg axis int 1\012out bool 3 : 1 1 1\012case complex128/3x4/axis-axis-1\012tol 0\012in x complex128 3,4 : 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 8000000000000000 8000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012arg axis int -1\012out bool 3 : 1 1 1\012case complex128/3x4/axis-axes0+1\012tol 0\012in x complex128 3,4 : 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 8000000000000000 8000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012arg axis ints 0,1\012out bool - : 1\012case complex128/2x3x4/axis-all\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 8000000000000000 0000000000000000 0000000000000000\012arg axis none\012out bool - : 1\012case complex128/2x3x4/axis-axis0\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 8000000000000000 0000000000000000 0000000000000000\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case complex128/2x3x4/axis-axis1\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 8000000000000000 0000000000000000 0000000000000000\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case complex128/2x3x4/axis-axis2\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 8000000000000000 0000000000000000 0000000000000000\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case complex128/2x3x4/axis-axes0+2\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 8000000000000000 0000000000000000 0000000000000000\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case complex128/2x3x4/axis-axes1+2\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 8000000000000000 0000000000000000 0000000000000000\012arg axis ints 1,2\012out bool 2 : 1 1\012case complex128/2x3x4/axis-axes0+1\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 8000000000000000 0000000000000000 0000000000000000\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case complex128/keepdims\012tol 0\012in x complex128 3,4 : 3fb3aae84b43f1c0 bff5c830b25d7f94 3fd80d2b8ee86280 bfd637264940cf08 3ffceef0539b420e 3ff9eccc3f89cbc8 bff61f93e43a22aa 3fe04542fb5450ac bfd47808553e1008 bff95a05e1e4aa60 bffaf3b468c78000 3fb532b9a4180f40 3ff381b72c21d4fa 3fe0eb510dda57c4 bff01524f969fe5a bff808f204cc5686 3fcf82dc2b577f20 bfc15a36ec08d570 bfd6837a31847d88 3fd38ff2a0e83070 bfd862b353dc2cb0 bff2e631e4a7259c bfefaeb4d3990778 3ff92d34dcc91bba\012arg axis int 0\012arg keepdims bool 1\012out bool 1,4 : 1 1 1 1\012case complex64/3x4/axis-all\012tol 0\012in x complex64 3,4 : 80000000 00000000 bf800000 bf800000 80000000 3f800000 80000000 bf800000 3f800000 00000000 00000000 bf800000 80000000 bf800000 bf800000 3f800000 00000000 80000000 00000000 80000000 00000000 bf800000 00000000 80000000\012arg axis none\012out bool - : 1\012case complex64/3x4/axis-axis0\012tol 0\012in x complex64 3,4 : 80000000 00000000 bf800000 bf800000 80000000 3f800000 80000000 bf800000 3f800000 00000000 00000000 bf800000 80000000 bf800000 bf800000 3f800000 00000000 80000000 00000000 80000000 00000000 bf800000 00000000 80000000\012arg axis int 0\012out bool 4 : 1 1 1 1\012case complex64/3x4/axis-axis1\012tol 0\012in x complex64 3,4 : 80000000 00000000 bf800000 bf800000 80000000 3f800000 80000000 bf800000 3f800000 00000000 00000000 bf800000 80000000 bf800000 bf800000 3f800000 00000000 80000000 00000000 80000000 00000000 bf800000 00000000 80000000\012arg axis int 1\012out bool 3 : 1 1 1\012case complex64/3x4/axis-axis-1\012tol 0\012in x complex64 3,4 : 80000000 00000000 bf800000 bf800000 80000000 3f800000 80000000 bf800000 3f800000 00000000 00000000 bf800000 80000000 bf800000 bf800000 3f800000 00000000 80000000 00000000 80000000 00000000 bf800000 00000000 80000000\012arg axis int -1\012out bool 3 : 1 1 1\012case complex64/3x4/axis-axes0+1\012tol 0\012in x complex64 3,4 : 80000000 00000000 bf800000 bf800000 80000000 3f800000 80000000 bf800000 3f800000 00000000 00000000 bf800000 80000000 bf800000 bf800000 3f800000 00000000 80000000 00000000 80000000 00000000 bf800000 00000000 80000000\012arg axis ints 0,1\012out bool - : 1\012case complex64/2x3x4/axis-all\012tol 0\012in x complex64 2,3,4 : 80000000 bf800000 80000000 3f800000 bf800000 80000000 bf800000 3f800000 3f800000 bf800000 00000000 80000000 00000000 80000000 3f800000 bf800000 3f800000 00000000 3f800000 3f800000 80000000 80000000 00000000 80000000 00000000 00000000 80000000 00000000 00000000 80000000 80000000 80000000 80000000 3f800000 bf800000 80000000 00000000 00000000 80000000 80000000 bf800000 bf800000 80000000 80000000 00000000 80000000 bf800000 00000000\012arg axis none\012out bool - : 1\012case complex64/2x3x4/axis-axis0\012tol 0\012in x complex64 2,3,4 : 80000000 bf800000 80000000 3f800000 bf800000 80000000 bf800000 3f800000 3f800000 bf800000 00000000 80000000 00000000 80000000 3f800000 bf800000 3f800000 00000000 3f800000 3f800000 80000000 80000000 00000000 80000000 00000000 00000000 80000000 00000000 00000000 80000000 80000000 80000000 80000000 3f800000 bf800000 80000000 00000000 00000000 80000000 80000000 bf800000 bf800000 80000000 80000000 00000000 80000000 bf800000 00000000\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 0 1 1 1 0 1\012case complex64/2x3x4/axis-axis1\012tol 0\012in x complex64 2,3,4 : 80000000 bf800000 80000000 3f800000 bf800000 80000000 bf800000 3f800000 3f800000 bf800000 00000000 80000000 00000000 80000000 3f800000 bf800000 3f800000 00000000 3f800000 3f800000 80000000 80000000 00000000 80000000 00000000 00000000 80000000 00000000 00000000 80000000 80000000 80000000 80000000 3f800000 bf800000 80000000 00000000 00000000 80000000 80000000 bf800000 bf800000 80000000 80000000 00000000 80000000 bf800000 00000000\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 0 1\012case complex64/2x3x4/axis-axis2\012tol 0\012in x complex64 2,3,4 : 80000000 bf800000 80000000 3f800000 bf800000 80000000 bf800000 3f800000 3f800000 bf800000 00000000 80000000 00000000 80000000 3f800000 bf800000 3f800000 00000000 3f800000 3f800000 80000000 80000000 00000000 80000000 00000000 00000000 80000000 00000000 00000000 80000000 80000000 80000000 80000000 3f800000 bf800000 80000000 00000000 00000000 80000000 80000000 bf800000 bf800000 80000000 80000000 00000000 80000000 bf800000 00000000\012arg axis int 2\012out bool 2,3 : 1 1 1 0 1 1\012case complex64/2x3x4/axis-axes0+2\012tol 0\012in x complex64 2,3,4 : 80000000 bf800000 80000000 3f800000 bf800000 80000000 bf800000 3f800000 3f800000 bf800000 00000000 80000000 00000000 80000000 3f800000 bf800000 3f800000 00000000 3f800000 3f800000 80000000 80000000 00000000 80000000 00000000 00000000 80000000 00000000 00000000 80000000 80000000 80000000 80000000 3f800000 bf800000 80000000 00000000 00000000 80000000 80000000 bf800000 bf800000 80000000 80000000 00000000 80000000 bf800000 00000000\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case complex64/2x3x4/axis-axes1+2\012tol 0\012in x complex64 2,3,4 : 80000000 bf800000 80000000 3f800000 bf800000 80000000 bf800000 3f800000 3f800000 bf800000 00000000 80000000 00000000 80000000 3f800000 bf800000 3f800000 00000000 3f800000 3f800000 80000000 80000000 00000000 80000000 00000000 00000000 80000000 00000000 00000000 80000000 80000000 80000000 80000000 3f800000 bf800000 80000000 00000000 00000000 80000000 80000000 bf800000 bf800000 80000000 80000000 00000000 80000000 bf800000 00000000\012arg axis ints 1,2\012out bool 2 : 1 1\012case complex64/2x3x4/axis-axes0+1\012tol 0\012in x complex64 2,3,4 : 80000000 bf800000 80000000 3f800000 bf800000 80000000 bf800000 3f800000 3f800000 bf800000 00000000 80000000 00000000 80000000 3f800000 bf800000 3f800000 00000000 3f800000 3f800000 80000000 80000000 00000000 80000000 00000000 00000000 80000000 00000000 00000000 80000000 80000000 80000000 80000000 3f800000 bf800000 80000000 00000000 00000000 80000000 80000000 bf800000 bf800000 80000000 80000000 00000000 80000000 bf800000 00000000\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case complex64/keepdims\012tol 0\012in x complex64 3,4 : bfd63bd4 bfc31d70 3f34984f be1617d4 be4efc03 bf53cec7 3dea92c7 bd5efad1 bf939535 3fe74677 bfe9920d 3fbff9b3 3f1b3dad beb63c90 bf6487b3 3f3f380d 3fc6a3a0 3f22fd23 bf400bb6 3f0961d3 3fbd09fa bfbe76a4 3f5c60de 3f865f20\012arg axis int 0\012arg keepdims bool 1\012out bool 1,4 : 1 1 1 1\012"}
;
string_0_sysvq0asl const anyCases_0_anyj5q3d = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I12855444102283663260_anyj5q3d)}
;
