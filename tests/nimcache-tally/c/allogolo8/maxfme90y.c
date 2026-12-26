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
LongString_0_sysvq0asl const strlit_0_I3414472404736127158_maxfme90y = {
  .fullLen_0 = IL64(73265), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function max\012case bool/n1\012tol 0\012in x bool 1 : 0\012out bool - : 0\012case bool/n2\012tol 0\012in x bool 2 : 0 1\012out bool - : 1\012case bool/n9\012tol 0\012in x bool 9 : 1 0 0 1 0 0 0 0 0\012out bool - : 1\012case bool/special\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012out bool - : 1\012case bool/3x4-all\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 1 1 0 0\012arg axis none\012out bool - : 1\012case bool/3x4-axis0\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 1 1 0 0\012arg axis int 0\012out bool 4 : 1 1 0 0\012case bool/3x4-axis1\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 1 1 0 0\012arg axis int 1\012out bool 3 : 0 1 1\012case bool/3x4-axis-1\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 1 1 0 0\012arg axis int -1\012out bool 3 : 0 1 1\012case bool/3x4-axis-2\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 1 1 0 0\012arg axis int -2\012out bool 4 : 1 1 0 0\012case bool/3x4-axes0+1\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 1 1 0 0\012arg axis ints 0,1\012out bool - : 1\012case bool/3x4-axes1+0\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 1 1 0 0\012arg axis ints 1,0\012out bool - : 1\012case bool/2x3x4-all\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis none\012out bool - : 1\012case bool/2x3x4-axis0\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 0\012case bool/2x3x4-axis1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case bool/2x3x4-axis2\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case bool/2x3x4-axes0+2\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case bool/2x3x4-axes1+2\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis ints 1,2\012out bool 2 : 1 1\012case bool/2x3x4-axes0+1\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case bool/2x3x4-axes0+1+2\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis ints 0,1,2\012out bool - : 1\012case bool/2x3x4-axes\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis ints -\012out bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012case bool/2x3x4-axis1-keepdims\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case bool/2x3x4-all-keepdims\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case bool/2x3x4-axes-keepdims\012tol 0\012in x bool 2,3,4 : 0 1 1 1 0 1 1 1 1 1 0 0 1 0 1 1 1 1 1 0 0 1 1 0\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case bool/3x1-all\012tol 0\012in x bool 3,1 : 1 0 0\012arg axis none\012out bool - : 1\012case bool/3x1-axis0\012tol 0\012in x bool 3,1 : 1 0 0\012arg axis int 0\012out bool 1 : 1\012case bool/3x1-axis1\012tol 0\012in x bool 3,1 : 1 0 0\012arg axis int 1\012out bool 3 : 1 0 0\012case bool/2x0x3-axis0\012tol 0\012in x bool 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case bool/2x0x3-axis2\012tol 0\012in x bool 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case bool/scalar-all\012tol 0\012in x bool - : 1\012arg axis none\012out bool - : 1\012case int8/n1\012tol 0\012in x int8 1 : 127\012out int8 - : 127\012case int8/n2\012tol 0\012in x int8 2 : 127 -128\012out int8 - : 127\012case int8/n9\012tol 0\012in x int8 9 : 127 -128 49 49 8 -21 6 -43 -8\012out int8 - : 127\012case int8/special\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012out int8 - : 127\012case int8/3x4-all\012tol 0\012in x int8 3,4 : 127 -128 -58 36 -57 -11 22 42 67 -4 -11 -47\012arg axis none\012out int8 - : 127\012case int8/3x4-axis0\012tol 0\012in x int8 3,4 : 127 -128 -58 36 -57 -11 22 42 67 -4 -11 -47\012arg axis int 0\012out int8 4 : 127 -4 22 42\012case int8/3x4-axis1\012tol 0\012in x int8 3,4 : 127 -128 -58 36 -57 -11 22 42 67 -4 -11 -47\012arg axis int 1\012out int8 3 : 127 42 67\012case int8/3x4-axis-1\012tol 0\012in x int8 3,4 : 127 -128 -58 36 -57 -11 22 42 67 -4 -11 -47\012arg axis int -1\012out int8 3 : 127 42 67\012case int8/3x4-axis-2\012tol 0\012in x int8 3,4 : 127 -128 -58 36 -57 -11 22 42 67 -4 -11 -47\012arg axis int -2\012out int8 4 : 127 -4 22 42\012case int8/3x4-axes0+1\012tol 0\012in x int8 3,4 : 127 -128 -58 36 -57 -11 22 42 67 -4 -11 -47\012arg axis ints 0,1\012out int8 - : 127\012case int8/3x4-axes1+0\012tol 0\012in x int8 3,4 : 127 -128 -58 36 -57 -11 22 42 67 -4 -11 -47\012arg axis ints 1,0\012out int8 - : 127\012case int8/2x3x4-all\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis none\012out int8 - : 127\012case int8/2x3x4-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis int 0\012out int8 3,4 : 127 55 17 37 6 100 27 93 54 -14 62 75\012case int8/2x3x4-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis int 1\012out int8 2,4 : 127 100 18 93 6 55 62 84\012case int8/2x3x4-axis2\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis int 2\012out int8 2,3 : 127 100 75 55 84 62\012case int8/2x3x4-axes0+2\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis ints 0,2\012out int8 3 : 127 100 75\012case int8/2x3x4-axes1+2\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis ints 1,2\012out int8 2 : 127 84\012case int8/2x3x4-axes0+1\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis ints 0,1\012out int8 4 : 127 100 62 93\012case int8/2x3x4-axes0+1+2\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis ints 0,1,2\012out int8 - : 127\012case int8/2x3x4-axes\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis ints -\012out int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012case int8/2x3x4-axis1-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis int 1\012arg keepdims bool 1\012out int8 2,1,4 : 127 100 18 93 6 55 62 84\012case int8/2x3x4-all-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg keepdims bool 1\012out int8 1,1,1 : 127\012case int8/2x3x4-axes-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 17 37 -19 100 -89 93 54 -14 18 75 -87 55 -24 -6 6 -65 27 84 -35 -86 62 -43\012arg axis ints 0,2\012arg keepdims bool 1\012out int8 1,3,1 : 127 100 75\012case int8/3x1-all\012tol 0\012in x int8 3,1 : 127 -128 -3\012arg axis none\012out int8 - : 127\012case int8/3x1-axis0\012tol 0\012in x int8 3,1 : 127 -128 -3\012arg axis int 0\012out int8 1 : 127\012case int8/3x1-axis1\012tol 0\012in x int8 3,1 : 127 -128 -3\012arg axis int 1\012out int8 3 : 127 -128 -3\012case int8/2x0x3-axis0\012tol 0\012in x int8 2,0,3 :\012arg axis int 0\012out int8 0,3 :\012case int8/2x0x3-axis2\012tol 0\012in x int8 2,0,3 :\012arg axis int 2\012out int8 2,0 :\012case int8/scalar-all\012tol 0\012in x int8 - : 127\012arg axis none\012out int8 - : 127\012case int16/n1\012tol 0\012in x int16 1 : 32767\012out int16 - : 32767\012case int16/n2\012tol 0\012in x int16 2 : 32767 -32768\012out int16 - : 32767\012case int16/n9\012tol 0\012in x int16 9 : 32767 -32768 73 -73 -70 17 -38 18 61\012out int16 - : 32767\012case int16/special\012tol 0\012in x int16 12 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3\012out int16 - : 32767\012case int16/3x4-all\012tol 0\012in x int16 3,4 : 32767 -32768 -17 -55 9 -64 -30 -41 -5 19 27 -13\012arg axis none\012out int16 - : 32767\012case int16/3x4-axis0\012tol 0\012in x int16 3,4 : 32767 -32768 -17 -55 9 -64 -30 -41 -5 19 27 -13\012arg axis int 0\012out int16 4 : 32767 19 27 -13\012case int16/3x4-axis1\012tol 0\012in x int16 3,4 : 32767 -32768 -17 -55 9 -64 -30 -41 -5 19 27 -13\012arg axis int 1\012out int16 3 : 32767 9 27\012case int16/3x4-axis-1\012tol 0\012in x int16 3,4 : 32767 -32768 -17 -55 9 -64 -30 -41 -5 19 27 -13\012arg axis int -1\012out int16 3 : 32767 9 27\012case int16/3x4-axis-2\012tol 0\012in x int16 3,4 : 32767 -32768 -17 -55 9 -64 -30 -41 -5 19 27 -13\012arg axis int -2\012out int16 4 : 32767 19 27 -13\012case int16/3x4-axes0+1\012tol 0\012in x int16 3,4 : 32767 -32768 -17 -55 9 -64 -30 -41 -5 19 27 -13\012arg axis ints 0,1\012out int16 - : 32767\012case int16/3x4-axes1+0\012tol 0\012in x int16 3,4 : 32767 -32768 -17 -55 9 -64 -30 -41 -5 19 27 -13\012arg axis ints 1,0\012out int16 - : 32767\012case int16/2x3x4-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis none\012out int16 - : 32767\012case int16/2x3x4-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis int 0\012out int16 3,4 : 32767 82 -25 77 2 17 94 -10 82 31 83 25\012case int16/2x3x4-axis1\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis int 1\012out int16 2,4 : 32767 -22 94 77 27 82 54 -6\012case int16/2x3x4-axis2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis int 2\012out int16 2,3 : 32767 94 83 82 54 31\012case int16/2x3x4-axes0+2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis ints 0,2\012out int16 3 : 32767 94 83\012case int16/2x3x4-axes1+2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis ints 1,2\012out int16 2 : 32767 82\012case int16/2x3x4-axes0+1\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis ints 0,1\012out int16 4 : 32767 82 94 77\012case int16/2x3x4-axes0+1+2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis ints 0,1,2\012out int16 - : 32767\012case int16/2x3x4-axes\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis ints -\012out int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012case int16/2x3x4-axis1-keepdims\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis int 1\012arg keepdims bool 1\012out int16 2,1,4 : 32767 -22 94 77 27 82 54 -6\012case int16/2x3x4-all-keepdims\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg keepdims bool 1\012out int16 1,1,1 : 32767\012case int16/2x3x4-axes-keepdims\012tol 0\012in x int16 2,3,4 : 32767 -32768 -65 77 2 -97 94 -10 82 -22 83 25 27 82 -25 -6 -97 17 54 -89 -89 31 -8 -72\012arg axis ints 0,2\012arg keepdims bool 1\012out int16 1,3,1 : 32767 94 83\012case int16/3x1-all\012tol 0\012in x int16 3,1 : 32767 -32768 -74\012arg axis none\012out int16 - : 32767\012case int16/3x1-axis0\012tol 0\012in x int16 3,1 : 32767 -32768 -74\012arg axis int 0\012out int16 1 : 32767\012case int16/3x1-axis1\012tol 0\012in x int16 3,1 : 32767 -32768 -74\012arg axis int 1\012out int16 3 : 32767 -32768 -74\012case int16/2x0x3-axis0\012tol 0\012in x int16 2,0,3 :\012arg axis int 0\012out int16 0,3 :\012case int16/2x0x3-axis2\012tol 0\012in x int16 2,0,3 :\012arg axis int 2\012out int16 2,0 :\012case int16/scalar-all\012tol 0\012in x int16 - : 32767\012arg axis none\012out int16 - : 32767\012case int32/n1\012tol 0\012in x int32 1 : 2147483647\012out int32 - : 2147483647\012case int32/n2\012tol 0\012in x int32 2 : 2147483647 -2147483648\012out int32 - : 2147483647\012case int32/n9\012tol 0\012in x int32 9 : 2147483647 -2147483648 -11 -78 -13 -88 5 -6 -85\012out int32 - : 2147483647\012case int32/special\012tol 0\012in x int32 12 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3\012out int32 - : 2147483647\012case int32/3x4-all\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 67 61 -75 88 35 30 97 -86 -54 -63\012arg axis none\012out int32 - : 2147483647\012case int32/3x4-axis0\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 67 61 -75 88 35 30 97 -86 -54 -63\012arg axis int 0\012out int32 4 : 2147483647 88 67 61\012case int32/3x4-axis1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 67 61 -75 88 35 30 97 -86 -54 -63\012arg axis int 1\012out int32 3 : 2147483647 88 97\012case int32/3x4-axis-1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 67 61 -75 88 35 30 97 -86 -54 -63\012arg axis int -1\012out int32 3 : 2147483647 88 97\012case int32/3x4-axis-2\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 67 61 -75 88 35 30 97 -86 -54 -63\012arg axis int -2\012out int32 4 : 2147483647 88 67 61\012case int32/3x4-axes0+1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 67 61 -75 88 35 30 97 -86 -54 -63\012arg axis ints 0,1\012out int32 - : 2147483647\012case int32/3x4-axes1+0\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 67 61 -75 88 35 30 97 -86 -54 -63\012arg axis ints 1,0\012out int32 - : 2147483647\012case int32/2x3x4-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis none\012out int32 - : 2147483647\012case int32/2x3x4-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis int 0\012out int32 3,4 : 2147483647 49 11 99 92 87 6 -65 68 39 -43 71\012case int32/2x3x4-axis1\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis int 1\012out int32 2,4 : 2147483647 43 11 71 92 87 -43 99\012case int32/2x3x4-axis2\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis int 2\012out int32 2,3 : 2147483647 43 71 99 92 69\012case int32/2x3x4-axes0+2\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis ints 0,2\012out int32 3 : 2147483647 92 71\012case int32/2x3x4-axes1+2\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis ints 1,2\012out int32 2 : 2147483647 99\012case int32/2x3x4-axes0+1\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis ints 0,1\012out int32 4 : 2147483647 87 11 99\012case int32/2x3x4-axes0+1+2\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis ints 0,1,2\012out int32 - : 2147483647\012case int32/2x3x4-axes\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis ints -\012out int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012case int32/2x3x4-axis1-keepdims\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis int 1\012arg keepdims bool 1\012out int32 2,1,4 : 2147483647 43 11 71 92 87 -43 99\012case int32/2x3x4-all-keepdims\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg keepdims bool 1\012out int32 1,1,1 : 2147483647\012case int32/2x3x4-axes-keepdims\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 11 24 -74 43 6 -68 -70 39 -61 71 -66 49 -73 99 92 87 -67 -65 68 -41 -43 69\012arg axis ints 0,2\012arg keepdims bool 1\012out int32 1,3,1 : 2147483647 92 71\012case int32/3x1-all\012tol 0\012in x int32 3,1 : 2147483647 -2147483648 -86\012arg axis none\012out int32 - : 2147483647\012case int32/3x1-axis0\012tol 0\012in x int32 3,1 : 2147483647 -2147483648 -86\012arg axis int 0\012out int32 1 : 2147483647\012case int32/3x1-axis1\012tol 0\012in x int32 3,1 : 2147483647 -2147483648 -86\012arg axis int 1\012out int32 3 : 2147483647 -2147483648 -86\012case int32/2x0x3-axis0\012tol 0\012in x int32 2,0,3 :\012arg axis int 0\012out int32 0,3 :\012case int32/2x0x3-axis2\012tol 0\012in x int32 2,0,3 :\012arg axis int 2\012out int32 2,0 :\012case int32/scalar-all\012tol 0\012in x int32 - : 2147483647\012arg axis none\012out int32 - : 2147483647\012case int64/n1\012tol 0\012in x int64 1 : 9223372036854775807\012out int64 - : 9223372036854775807\012case int64/n2\012tol 0\012in x int64 2 : 9223372036854775807 -9223372036854775808\012out int64 - : 9223372036854775807\012case int64/n9\012tol 0\012in x int64 9 : 9223372036854775807 -9223372036854775808 84 -87 28 96 -29 75 -7\012out int64 - : 9223372036854775807\012case int64/special\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012out int64 - : 9223372036854775807\012case int64/3x4-all\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 53 78 86 -76 62 25 -39 30 -57 -40\012arg axis none\012out int64 - : 9223372036854775807\012case int64/3x4-axis0\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 53 78 86 -76 62 25 -39 30 -57 -40\012arg axis int 0\012out int64 4 : 9223372036854775807 30 62 78\012case int64/3x4-axis1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 53 78 86 -76 62 25 -39 30 -57 -40\012arg axis int 1\012out int64 3 : 9223372036854775807 86 30\012case int64/3x4-axis-1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 53 78 86 -76 62 25 -39 30 -57 -40\012arg axis int -1\012out int64 3 : 9223372036854775807 86 30\012case int64/3x4-axis-2\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 53 78 86 -76 62 25 -39 30 -57 -40\012arg axis int -2\012out int64 4 : 9223372036854775807 30 62 78\012case int64/3x4-axes0+1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 53 78 86 -76 62 25 -39 30 -57 -40\012arg axis ints 0,1\012out int64 - : 9223372036854775807\012case int64/3x4-axes1+0\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 53 78 86 -76 62 25 -39 30 -57 -40\012arg axis ints 1,0\012out int64 - : 9223372036854775807\012case int64/2x3x4-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis none\012out int64 - : 9223372036854775807\012case int64/2x3x4-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis int 0\012out int64 3,4 : 9223372036854775807 -69 48 -8 6 99 54 77 45 88 77 -61\012case int64/2x3x4-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis int 1\012out int64 2,4 : 9223372036854775807 -22 57 77 44 99 77 35\012case int64/2x3x4-axis2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis int 2\012out int64 2,3 : 9223372036854775807 77 57 48 99 88\012case int64/2x3x4-axes0+2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis ints 0,2\012out int64 3 : 9223372036854775807 99 88\012case int64/2x3x4-axes1+2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis ints 1,2\012out int64 2 : 9223372036854775807 99\012case int64/2x3x4-axes0+1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis ints 0,1\012out int64 4 : 9223372036854775807 99 77 77\012case int64/2x3x4-axes0+1+2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis ints 0,1,2\012out int64 - : 9223372036854775807\012case int64/2x3x4-axes\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis ints -\012out int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012case int64/2x3x4-axis1-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 9223372036854775807 -22 57 77 44 99 77 35\012case int64/2x3x4-all-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg keepdims bool 1\012out int64 1,1,1 : 9223372036854775807\012case int64/2x3x4-axes-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 43 -38 6 -57 54 77 45 -22 57 -61 44 -69 48 -8 -27 99 33 35 37 88 77 -97\012arg axis ints 0,2\012arg keepdims bool 1\012out int64 1,3,1 : 9223372036854775807 99 88\012case int64/3x1-all\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 -30\012arg axis none\012out int64 - : 9223372036854775807\012case int64/3x1-axis0\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 -30\012arg axis int 0\012out int64 1 : 9223372036854775807\012case int64/3x1-axis1\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 -30\012arg axis int 1\012out int64 3 : 9223372036854775807 -9223372036854775808 -30\012case int64/2x0x3-axis0\012tol 0\012in x int64 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case int64/2x0x3-axis2\012tol 0\012in x int64 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case int64/scalar-all\012tol 0\012in x int64 - : 9223372036854775807\012arg axis none\012out int64 - : 9223372036854775807\012case uint8/n1\012tol 0\012in x uint8 1 : 255\012out uint8 - : 255\012case uint8/n2\012tol 0\012in x uint8 2 : 255 0\012out uint8 - : 255\012case uint8/n9\012tol 0\012in x uint8 9 : 255 0 12 64 38 77 51 14 97\012out uint8 - : 255\012case uint8/special\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012out uint8 - : 255\012case uint8/3x4-all\012tol 0\012in x uint8 3,4 : 255 0 18 46 35 100 67 93 11 88 53 97\012arg axis none\012out uint8 - : 255\012case uint8/3x4-axis0\012tol 0\012in x uint8 3,4 : 255 0 18 46 35 100 67 93 11 88 53 97\012arg axis int 0\012out uint8 4 : 255 100 67 97\012case uint8/3x4-axis1\012tol 0\012in x uint8 3,4 : 255 0 18 46 35 100 67 93 11 88 53 97\012arg axis int 1\012out uint8 3 : 255 100 97\012case uint8/3x4-axis-1\012tol 0\012in x uint8 3,4 : 255 0 18 46 35 100 67 93 11 88 53 97\012arg axis int -1\012out uint8 3 : 255 100 97\012case uint8/3x4-axis-2\012tol 0\012in x uint8 3,4 : 255 0 18 46 35 100 67 93 11 88 53 97\012arg axis int -2\012out uint8 4 : 255 100 67 97\012case uint8/3x4-axes0+1\012tol 0\012in x uint8 3,4 : 255 0 18 46 35 100 67 93 11 88 53 97\012arg axis ints 0,1\012out uint8 - : 255\012case uint8/3x4-axes1+0\012tol 0\012in x uint8 3,4 : 255 0 18 46 35 100 67 93 11 88 53 97\012arg axis ints 1,0\012out uint8 - : 255\012case uint8/2x3x4-all\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis none\012out uint8 - : 255\012case uint8/2x3x4-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis int 0\012out uint8 3,4 : 255 45 60 9 25 67 70 85 34 97 100 61\012case uint8/2x3x4-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis int 1\012out uint8 2,4 : 255 80 42 67 40 97 100 85\012case uint8/2x3x4-axis2\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis int 2\012out uint8 2,3 : 255 67 80 60 85 100\012case uint8/2x3x4-axes0+2\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis ints 0,2\012out uint8 3 : 255 85 100\012case uint8/2x3x4-axes1+2\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis ints 1,2\012out uint8 2 : 255 100\012case uint8/2x3x4-axes0+1\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis ints 0,1\012out uint8 4 : 255 97 100 85\012case uint8/2x3x4-axes0+1+2\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis ints 0,1,2\012out uint8 - : 255\012case uint8/2x3x4-axes\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis ints -\012out uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012case uint8/2x3x4-axis1-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis int 1\012arg keepdims bool 1\012out uint8 2,1,4 : 255 80 42 67 40 97 100 85\012case uint8/2x3x4-all-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg keepdims bool 1\012out uint8 1,1,1 : 255\012case uint8/2x3x4-axes-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 4 5 25 67 12 67 5 80 42 16 40 45 60 9 4 26 70 85 34 97 100 61\012arg axis ints 0,2\012arg keepdims bool 1\012out uint8 1,3,1 : 255 85 100\012case uint8/3x1-all\012tol 0\012in x uint8 3,1 : 255 0 36\012arg axis none\012out uint8 - : 255\012case uint8/3x1-axis0\012tol 0\012in x uint8 3,1 : 255 0 36\012arg axis int 0\012out uint8 1 : 255\012case uint8/3x1-axis1\012tol 0\012in x uint8 3,1 : 255 0 36\012arg axis int 1\012out uint8 3 : 255 0 36\012case uint8/2x0x3-axis0\012tol 0\012in x uint8 2,0,3 :\012arg axis int 0\012out uint8 0,3 :\012case uint8/2x0x3-axis2\012tol 0\012in x uint8 2,0,3 :\012arg axis int 2\012out uint8 2,0 :\012case uint8/scalar-all\012tol 0\012in x uint8 - : 255\012arg axis none\012out uint8 - : 255\012case uint16/n1\012tol 0\012in x uint16 1 : 65535\012out uint16 - : 65535\012case uint16/n2\012tol 0\012in x uint16 2 : 65535 0\012out uint16 - : 65535\012case uint16/n9\012tol 0\012in x uint16 9 : 65535 0 71 22 55 71 0 30 66\012out uint16 - : 65535\012case uint16/special\012tol 0\012in x uint16 12 : 3 0 65535 1 3 0 0 2 65535 1 2 3\012out uint16 - : 65535\012case uint16/3x4-all\012tol 0\012in x uint16 3,4 : 65535 0 62 50 86 63 58 32 42 74 33 26\012arg axis none\012out uint16 - : 65535\012case uint16/3x4-axis0\012tol 0\012in x uint16 3,4 : 65535 0 62 50 86 63 58 32 42 74 33 26\012arg axis int 0\012out uint16 4 : 65535 74 62 50\012case uint16/3x4-axis1\012tol 0\012in x uint16 3,4 : 65535 0 62 50 86 63 58 32 42 74 33 26\012arg axis int 1\012out uint16 3 : 65535 86 74\012case uint16/3x4-axis-1\012tol 0\012in x uint16 3,4 : 65535 0 62 50 86 63 58 32 42 74 33 26\012arg axis int -1\012out uint16 3 : 65535 86 74\012case uint16/3x4-axis-2\012tol 0\012in x uint16 3,4 : 65535 0 62 50 86 63 58 32 42 74 33 26\012arg axis int -2\012out uint16 4 : 65535 74 62 50\012case uint16/3x4-axes0+1\012tol 0\012in x uint16 3,4 : 65535 0 62 50 86 63 58 32 42 74 33 26\012arg axis ints 0,1\012out uint16 - : 65535\012case uint16/3x4-axes1+0\012tol 0\012in x uint16 3,4 : 65535 0 62 50 86 63 58 32 42 74 33 26\012arg axis ints 1,0\012out uint16 - : 65535\012case uint16/2x3x4-all\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis none\012out uint16 - : 65535\012case uint16/2x3x4-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis int 0\012out uint16 3,4 : 65535 17 100 92 91 93 74 98 83 55 27 76\012case uint16/2x3x4-axis1\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis int 1\012out uint16 2,4 : 65535 93 100 98 89 55 94 92\012case uint16/2x3x4-axis2\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis int 2\012out uint16 2,3 : 65535 98 83 94 89 76\012case uint16/2x3x4-axes0+2\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis ints 0,2\012out uint16 3 : 65535 98 83\012case uint16/2x3x4-axes1+2\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis ints 1,2\012out uint16 2 : 65535 94\012case uint16/2x3x4-axes0+1\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis ints 0,1\012out uint16 4 : 65535 93 100 98\012case uint16/2x3x4-axes0+1+2\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis ints 0,1,2\012out uint16 - : 65535\012case uint16/2x3x4-axes\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis ints -\012out uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012case uint16/2x3x4-axis1-keepdims\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis int 1\012arg keepdims bool 1\012out uint16 2,1,4 : 65535 93 100 98 89 55 94 92\012case uint16/2x3x4-all-keepdims\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg keepdims bool 1\012out uint16 1,1,1 : 65535\012case uint16/2x3x4-axes-keepdims\012tol 0\012in x uint16 2,3,4 : 65535 0 100 87 91 93 74 98 83 17 23 6 89 17 94 92 89 8 41 17 24 55 27 76\012arg axis ints 0,2\012arg keepdims bool 1\012out uint16 1,3,1 : 65535 98 83\012case uint16/3x1-all\012tol 0\012in x uint16 3,1 : 65535 0 47\012arg axis none\012out uint16 - : 65535\012case uint16/3x1-axis0\012tol 0\012in x uint16 3,1 : 65535 0 47\012arg axis int 0\012out uint16 1 : 65535\012case uint16/3x1-axis1\012tol 0\012in x uint16 3,1 : 65535 0 47\012arg axis int 1\012out uint16 3 : 65535 0 47\012case uint16/2x0x3-axis0\012tol 0\012in x uint16 2,0,3 :\012arg axis int 0\012out uint16 0,3 :\012case uint16/2x0x3-axis2\012tol 0\012in x uint16 2,0,3 :\012arg axis int 2\012out uint16 2,0 :\012case uint16/scalar-all\012tol 0\012in x uint16 - : 65535\012arg axis none\012out uint16 - : 65535\012case uint32/n1\012tol 0\012in x uint32 1 : 4294967295\012out uint32 - : 4294967295\012case uint32/n2\012tol 0\012in x uint32 2 : 4294967295 0\012out uint32 - : 4294967295\012case uint32/n9\012tol 0\012in x uint32 9 : 4294967295 0 59 22 77 20 13 1 64\012out uint32 - : 4294967295\012case uint32/special\012tol 0\012in x uint32 12 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3\012out uint32 - : 4294967295\012case uint32/3x4-all\012tol 0\012in x uint32 3,4 : 4294967295 0 93 13 49 51 23 73 94 90 76 52\012arg axis none\012out uint32 - : 4294967295\012case uint32/3x4-axis0\012tol 0\012in x uint32 3,4 : 4294967295 0 93 13 49 51 23 73 94 90 76 52\012arg axis int 0\012out uint32 4 : 4294967295 90 93 73\012case uint32/3x4-axis1\012tol 0\012in x uint32 3,4 : 4294967295 0 93 13 49 51 23 73 94 90 76 52\012arg axis int 1\012out uint32 3 : 4294967295 73 94\012case uint32/3x4-axis-1\012tol 0\012in x uint32 3,4 : 4294967295 0 93 13 49 51 23 73 94 90 76 52\012arg axis int -1\012out uint32 3 : 4294967295 73 94\012case uint32/3x4-axis-2\012tol 0\012in x uint32 3,4 : 4294967295 0 93 13 49 51 23 73 94 90 76 52\012arg axis int -2\012out uint32 4 : 4294967295 90 93 73\012case uint32/3x4-axes0+1\012tol 0\012in x uint32 3,4 : 4294967295 0 93 13 49 51 23 73 94 90 76 52\012arg axis ints 0,1\012out uint32 - : 4294967295\012case uint32/3x4-axes1+0\012tol 0\012in x uint32 3,4 : 4294967295 0 93 13 49 51 23 73 94 90 76 52\012arg axis ints 1,0\012out uint32 - : 4294967295\012case uint32/2x3x4-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis none\012out uint32 - : 4294967295\012case uint32/2x3x4-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis int 0\012out uint32 3,4 : 4294967295 72 81 15 88 99 48 84 93 100 94 29\012case uint32/2x3x4-axis1\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis int 1\012out uint32 2,4 : 4294967295 100 94 77 71 81 81 84\012case uint32/2x3x4-axis2\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis int 2\012out uint32 2,3 : 4294967295 99 100 81 84 81\012case uint32/2x3x4-axes0+2\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis ints 0,2\012out uint32 3 : 4294967295 99 100\012case uint32/2x3x4-axes1+2\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis ints 1,2\012out uint32 2 : 4294967295 84\012case uint32/2x3x4-axes0+1\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis ints 0,1\012out uint32 4 : 4294967295 100 94 84\012case uint32/2x3x4-axes0+1+2\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis ints 0,1,2\012out uint32 - : 4294967295\012case uint32/2x3x4-axes\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis ints -\012out uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012case uint32/2x3x4-axis1-keepdims\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis int 1\012arg keepdims bool 1\012out uint32 2,1,4 : 4294967295 100 94 77 71 81 81 84\012case uint32/2x3x4-all-keepdims\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg keepdims bool 1\012out uint32 1,1,1 : 4294967295\012case uint32/2x3x4-axes-keepdims\012tol 0\012in x uint32 2,3,4 : 4294967295 0 13 15 88 99 48 77 93 100 94 8 26 72 81 11 71 16 42 84 59 81 42 29\012arg axis ints 0,2\012arg keepdims bool 1\012out uint32 1,3,1 : 4294967295 99 100\012case uint32/3x1-all\012tol 0\012in x uint32 3,1 : 4294967295 0 87\012arg axis none\012out uint32 - : 4294967295\012case uint32/3x1-axis0\012tol 0\012in x uint32 3,1 : 4294967295 0 87\012arg axis int 0\012out uint32 1 : 4294967295\012case uint32/3x1-axis1\012tol 0\012in x uint32 3,1 : 4294967295 0 87\012arg axis int 1\012out uint32 3 : 4294967295 0 87\012case uint32/2x0x3-axis0\012tol 0\012in x uint32 2,0,3 :\012arg axis int 0\012out uint32 0,3 :\012case uint32/2x0x3-axis2\012tol 0\012in x uint32 2,0,3 :\012arg axis int 2\012out uint32 2,0 :\012case uint32/scalar-all\012tol 0\012in x uint32 - : 4294967295\012arg axis none\012out uint32 - : 4294967295\012case uint64/n1\012tol 0\012in x uint64 1 : 18446744073709551615\012out uint64 - : 18446744073709551615\012case uint64/n2\012tol 0\012in x uint64 2 : 18446744073709551615 0\012out uint64 - : 18446744073709551615\012case uint64/n9\012tol 0\012in x uint64 9 : 18446744073709551615 0 48 47 48 80 28 60 75\012out uint64 - : 18446744073709551615\012case uint64/special\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012out uint64 - : 18446744073709551615\012case uint64/3x4-all\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 86 0 97 82 69 98 100 100 74 53\012arg axis none\012out uint64 - : 18446744073709551615\012case uint64/3x4-axis0\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 86 0 97 82 69 98 100 100 74 53\012arg axis int 0\012out uint64 4 : 18446744073709551615 100 86 98\012case uint64/3x4-axis1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 86 0 97 82 69 98 100 100 74 53\012arg axis int 1\012out uint64 3 : 18446744073709551615 98 100\012case uint64/3x4-axis-1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 86 0 97 82 69 98 100 100 74 53\012arg axis int -1\012out uint64 3 : 18446744073709551615 98 100\012case uint64/3x4-axis-2\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 86 0 97 82 69 98 100 100 74 53\012arg axis int -2\012out uint64 4 : 18446744073709551615 100 86 98\012case uint64/3x4-axes0+1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 86 0 97 82 69 98 100 100 74 53\012arg axis ints 0,1\012out uint64 - : 18446744073709551615\012case uint64/3x4-axes1+0\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 86 0 97 82 69 98 100 100 74 53\012arg axis ints 1,0\012out uint64 - : 18446744073709551615\012case uint64/2x3x4-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis none\012out uint64 - : 18446744073709551615\012case uint64/2x3x4-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis int 0\012out uint64 3,4 : 18446744073709551615 47 41 80 78 28 58 44 62 75 41 66\012case uint64/2x3x4-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis int 1\012out uint64 2,4 : 18446744073709551615 30 40 76 91 75 58 80\012case uint64/2x3x4-axis2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis int 2\012out uint64 2,3 : 18446744073709551615 78 41 91 68 75\012case uint64/2x3x4-axes0+2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis ints 0,2\012out uint64 3 : 18446744073709551615 78 75\012case uint64/2x3x4-axes1+2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis ints 1,2\012out uint64 2 : 18446744073709551615 91\012case uint64/2x3x4-axes0+1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis ints 0,1\012out uint64 4 : 18446744073709551615 75 58 80\012case uint64/2x3x4-axes0+1+2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis ints 0,1,2\012out uint64 - : 18446744073709551615\012case uint64/2x3x4-axes\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis ints -\012out uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012case uint64/2x3x4-axis1-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis int 1\012arg keepdims bool 1\012out uint64 2,1,4 : 18446744073709551615 30 40 76 91 75 58 80\012case uint64/2x3x4-all-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg keepdims bool 1\012out uint64 1,1,1 : 18446744073709551615\012case uint64/2x3x4-axes-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 8 76 78 7 25 19 24 30 40 41 91 47 41 80 68 28 58 44 62 75 41 66\012arg axis ints 0,2\012arg keepdims bool 1\012out uint64 1,3,1 : 18446744073709551615 78 75\012case uint64/3x1-all\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 48\012arg axis none\012out uint64 - : 18446744073709551615\012case uint64/3x1-axis0\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 48\012arg axis int 0\012out uint64 1 : 18446744073709551615\012case uint64/3x1-axis1\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 48\012arg axis int 1\012out uint64 3 : 18446744073709551615 0 48\012case uint64/2x0x3-axis0\012tol 0\012in x uint64 2,0,3 :\012arg axis int 0\012out uint64 0,3 :\012case uint64/2x0x3-axis2\012tol 0\012in x uint64 2,0,3 :\012arg axis int 2\012out uint64 2,0 :\012case uint64/scalar-all\012tol 0\012in x uint64 - : 18446744073709551615\012arg axis none\012out uint64 - : 18446744073709551615\012case float32/n1\012tol 0\012in x float32 1 : 3eb6cfb6\012out float32 - : 3eb6cfb6\012case float32/n2\012tol 0\012in x float32 2 : bede004d 3f34bf6b\012out float32 - : 3f34bf6b\012case float32/n9\012tol 0\012in x float32 9 : beb43eef 3fbff0d9 bf4999f4 3ff99bd7 3fe427ee bd762a6c 3e7d6a27 3fe78711 3f7d96cf\012out float32 - : 3ff99bd7\012case float32/special\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012out float32 - : 7fc00000\012case float32/zeros\012tol 0\012in x float32 10 : 40200000 80000000 00000000 bfc00000 40200000 00000000 80000000 3a83126f bfc00000 40e00000\012out float32 - : 40e00000\012case float32/minus-zeros\012tol 0\012in x float32 2 : 80000000 80000000\012out float32 - : 80000000\012case float32/zeros-both\012tol 0\012in x float32 5 : 00000000 80000000 00000000 80000000 80000000\012out float32 - : 80000000\012case float32/3x4-all\012tol 0\012in x float32 3,4 : bf7d79e8 3d9daaa7 bfbbd8ed 3fc60827 3f477d44 bff6b2ce be82037c bf33c516 beab2734 bf2e1b32 bfc09629 3f8f9a1b\012arg axis none\012out float32 - : 3fc60827\012case float32/3x4-axis0\012tol 0\012in x float32 3,4 : bf7d79e8 3d9daaa7 bfbbd8ed 3fc60827 3f477d44 bff6b2ce be82037c bf33c516 beab2734 bf2e1b32 bfc09629 3f8f9a1b\012arg axis int 0\012out float32 4 : 3f477d44 3d9daaa7 be82037c 3fc60827\012case float32/3x4-axis1\012tol 0\012in x float32 3,4 : bf7d79e8 3d9daaa7 bfbbd8ed 3fc60827 3f477d44 bff6b2ce be82037c bf33c516 beab2734 bf2e1b32 bfc09629 3f8f9a1b\012arg axis int 1\012out float32 3 : 3fc60827 3f477d44 3f8f9a1b\012case float32/3x4-axis-1\012tol 0\012in x float32 3,4 : bf7d79e8 3d9daaa7 bfbbd8ed 3fc60827 3f477d44 bff6b2ce be82037c bf33c516 beab2734 bf2e1b32 bfc09629 3f8f9a1b\012arg axis int -1\012out float32 3 : 3fc60827 3f477d44 3f8f9a1b\012case float32/3x4-axis-2\012tol 0\012in x float32 3,4 : bf7d79e8 3d9daaa7 bfbbd8ed 3fc60827 3f477d44 bff6b2ce be82037c bf33c516 beab2734 bf2e1b32 bfc09629 3f8f9a1b\012arg axis int -2\012out float32 4 : 3f477d44 3d9daaa7 be82037c 3fc60827\012case float32/3x4-axes0+1\012tol 0\012in x float32 3,4 : bf7d79e8 3d9daaa7 bfbbd8ed 3fc60827 3f477d44 bff6b2ce be82037c bf33c516 beab2734 bf2e1b32 bfc09629 3f8f9a1b\012arg axis ints 0,1\012out float32 - : 3fc60827\012case float32/3x4-axes1+0\012tol 0\012in x float32 3,4 : bf7d79e8 3d9daaa7 bfbbd8ed 3fc60827 3f477d44 bff6b2ce be82037c bf33c516 beab2734 bf2e1b32 bfc09629 3f8f9a1b\012arg axis ints 1,0\012out float32 - : 3fc60827\012case float32/2x3x4-all\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis none\012out float32 - : 3fec0e9b\012case float32/2x3x4-axis0\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis int 0\012out float32 3,4 : 3fb849cb 3fe45876 3fec0e9b 3f9bbfd0 3edb3d4f 3f794ea0 bfa92459 3eaa6fc2 3ef53b34 3eaf8fca 3fd5e9c5 3fc850d1\012case float32/2x3x4-axis1\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis int 1\012out float32 2,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3fb849cb 3fe45876 3fec0e9b 3fc850d1\012case float32/2x3x4-axis2\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis int 2\012out float32 2,3 : 3fb4cd19 3f794ea0 3f953392 3fec0e9b be7af245 3fd5e9c5\012case float32/2x3x4-axes0+2\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis ints 0,2\012out float32 3 : 3fec0e9b 3f794ea0 3fd5e9c5\012case float32/2x3x4-axes1+2\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis ints 1,2\012out float32 2 : 3fb4cd19 3fec0e9b\012case float32/2x3x4-axes0+1\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis ints 0,1\012out float32 4 : 3fb849cb 3fe45876 3fec0e9b 3fc850d1\012case float32/2x3x4-axes0+1+2\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis ints 0,1,2\012out float32 - : 3fec0e9b\012case float32/2x3x4-axes\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis ints -\012out float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012case float32/2x3x4-axis1-keepdims\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis int 1\012arg keepdims bool 1\012out float32 2,1,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3fb849cb 3fe45876 3fec0e9b 3fc850d1\012case float32/2x3x4-all-keepdims\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg keepdims bool 1\012out float32 1,1,1 : 3fec0e9b\012case float32/2x3x4-axes-keepdims\012tol 0\012in x float32 2,3,4 : 3fa9f242 3fb4cd19 3f953b1d 3f9bbfd0 3edb3d4f 3f794ea0 bfc89ade 3eaa6fc2 bf0f4c52 3eaf8fca bfda8e1c 3f953392 3fb849cb 3fe45876 3fec0e9b be651525 be7af245 bfedad1c bfa92459 be819d8e 3ef53b34 bfc149dd 3fd5e9c5 3fc850d1\012arg axis ints 0,2\012arg keepdims bool 1\012out float32 1,3,1 : 3fec0e9b 3f794ea0 3fd5e9c5\012case float32/3x1-all\012tol 0\012in x float32 3,1 : 3f410c4a bf8ffc4e 3f31cf7a\012arg axis none\012out float32 - : 3f410c4a\012case float32/3x1-axis0\012tol 0\012in x float32 3,1 : 3f410c4a bf8ffc4e 3f31cf7a\012arg axis int 0\012out float32 1 : 3f410c4a\012case float32/3x1-axis1\012tol 0\012in x float32 3,1 : 3f410c4a bf8ffc4e 3f31cf7a\012arg axis int 1\012out float32 3 : 3f410c4a bf8ffc4e 3f31cf7a\012case float32/2x0x3-axis0\012tol 0\012in x float32 2,0,3 :\012arg axis int 0\012out float32 0,3 :\012case float32/2x0x3-axis2\012tol 0\012in x float32 2,0,3 :\012arg axis int 2\012out float32 2,0 :\012case float32/scalar-all\012tol 0\012in x float32 - : 3ff95ee7\012arg axis none\012out float32 - : 3ff95ee7\012case float64/n1\012tol 0\012in x float64 1 : bff646bf55525ebe\012out float64 - : bff646bf55525ebe\012case float64/n2\012tol 0\012in x float64 2 : 3fe0a7fc2edf6120 bfe9a9832ef63ab8\012out float64 - : 3fe0a7fc2edf6120\012case float64/n9\012tol 0\012in x float64 9 : bfe0c368c4741bf0 bfff065e75f9e5da 3fe463ce51cd2e40 3ffdb9a2b35a5404 3fe7abbe044e4008 3fd64562c12057f8 3fd2b87050f7e530 3fd7ab89d1cab8e8 bff7d6e571089270\012out float64 - : 3ffdb9a2b35a5404\012case float64/special\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012out float64 - : 7ff8000000000000\012case float64/zeros\012tol 0\012in x float64 10 : 4004000000000000 8000000000000000 0000000000000000 bff8000000000000 4004000000000000 0000000000000000 8000000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012out float64 - : 401c000000000000\012case float64/minus-zeros\012tol 0\012in x float64 2 : 8000000000000000 8000000000000000\012out float64 - : 8000000000000000\012case float64/zeros-both\012tol 0\012in x float64 5 : 0000000000000000 8000000000000000 0000000000000000 8000000000000000 8000000000000000\012out float64 - : 8000000000000000\012case float64/3x4-all\012tol 0\012in x float64 3,4 : 3ffec2d61ac8c610 bffcd9fc77818982 3ff83c6bf7d2f654 3fea451a2489462c 3ff7c23d1eaf4880 3ff6eaa276767fd2 bffc8a57424d3e92 bff99f97c5c56470 bfe19d1bc1d9c7e4 bfd8e6f381b400c0 3fd7e98702f2b158 bff522a1ec2bd584\012arg axis none\012out float64 - : 3ffec2d61ac8c610\012case float64/3x4-axis0\012tol 0\012in x float64 3,4 : 3ffec2d61ac8c610 bffcd9fc77818982 3ff83c6bf7d2f654 3fea451a2489462c 3ff7c23d1eaf4880 3ff6eaa276767fd2 bffc8a57424d3e92 bff99f97c5c56470 bfe19d1bc1d9c7e4 bfd8e6f381b400c0 3fd7e98702f2b158 bff522a1ec2bd584\012arg axis int 0\012out float64 4 : 3ffec2d61ac8c610 3ff6eaa276767fd2 3ff83c6bf7d2f654 3fea451a2489462c\012case float64/3x4-axis1\012tol 0\012in x float64 3,4 : 3ffec2d61ac8c610 bffcd9fc77818982 3ff83c6bf7d2f654 3fea451a2489462c 3ff7c23d1eaf4880 3ff6eaa276767fd2 bffc8a57424d3e92 bff99f97c5c56470 bfe19d1bc1d9c7e4 bfd8e6f381b400c0 3fd7e98702f2b158 bff522a1ec2bd584\012arg axis int 1\012out float64 3 : 3ffec2d61ac8c610 3ff7c23d1eaf4880 3fd7e98702f2b158\012case float64/3x4-axis-1\012tol 0\012in x float64 3,4 : 3ffec2d61ac8c610 bffcd9fc77818982 3ff83c6bf7d2f654 3fea451a2489462c 3ff7c23d1eaf4880 3ff6eaa276767fd2 bffc8a57424d3e92 bff99f97c5c56470 bfe19d1bc1d9c7e4 bfd8e6f381b400c0 3fd7e98702f2b158 bff522a1ec2bd584\012arg axis int -1\012out float64 3 : 3ffec2d61ac8c610 3ff7c23d1eaf4880 3fd7e98702f2b158\012case float64/3x4-axis-2\012tol 0\012in x float64 3,4 : 3ffec2d61ac8c610 bffcd9fc77818982 3ff83c6bf7d2f654 3fea451a2489462c 3ff7c23d1eaf4880 3ff6eaa276767fd2 bffc8a57424d3e92 bff99f97c5c56470 bfe19d1bc1d9c7e4 bfd8e6f381b400c0 3fd7e98702f2b158 bff522a1ec2bd584\012arg axis int -2\012out float64 4 : 3ffec2d61ac8c610 3ff6eaa276767fd2 3ff83c6bf7d2f654 3fea451a2489462c\012case float64/3x4-axes0+1\012tol 0\012in x float64 3,4 : 3ffec2d61ac8c610 bffcd9fc77818982 3ff83c6bf7d2f654 3fea451a2489462c 3ff7c23d1eaf4880 3ff6eaa276767fd2 bffc8a57424d3e92 bff99f97c5c56470 bfe19d1bc1d9c7e4 bfd8e6f381b400c0 3fd7e98702f2b158 bff522a1ec2bd584\012arg axis ints 0,1\012out float64 - : 3ffec2d61ac8c610\012case float64/3x4-axes1+0\012tol 0\012in x float64 3,4 : 3ffec2d61ac8c610 bffcd9fc77818982 3ff83c6bf7d2f654 3fea451a2489462c 3ff7c23d1eaf4880 3ff6eaa276767fd2 bffc8a57424d3e92 bff99f97c5c56470 bfe19d1bc1d9c7e4 bfd8e6f381b400c0 3fd7e98702f2b158 bff522a1ec2bd584\012arg axis ints 1,0\012out float64 - : 3ffec2d61ac8c610\012case float64/2x3x4-all\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis none\012out float64 - : 3ffad7900c3e2b56\012case float64/2x3x4-axis0\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis int 0\012out float64 3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a 3ff831f8e61c6a02 bff642be9b67ba76 bfe356884653a290 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012case float64/2x3x4-axis1\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis int 1\012out float64 2,4 : 3fef7d68c2829ed0 3ff29de49b04e2d4 3ff01689de91161a 3ffad7900c3e2b56 bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 3ff831f8e61c6a02\012case float64/2x3x4-axis2\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis int 2\012out float64 2,3 : 3ff29de49b04e2d4 3ffad7900c3e2b56 3fef7d68c2829ed0 3ff831f8e61c6a02 bfe356884653a290 3ff077976e7c6b6c\012case float64/2x3x4-axes0+2\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis ints 0,2\012out float64 3 : 3ff831f8e61c6a02 3ffad7900c3e2b56 3ff077976e7c6b6c\012case float64/2x3x4-axes1+2\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis ints 1,2\012out float64 2 : 3ffad7900c3e2b56 3ff831f8e61c6a02\012case float64/2x3x4-axes0+1\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis ints 0,1\012out float64 4 : 3fef7d68c2829ed0 3ff29de49b04e2d4 3ff01689de91161a 3ffad7900c3e2b56\012case float64/2x3x4-axes0+1+2\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis ints 0,1,2\012out float64 - : 3ffad7900c3e2b56\012case float64/2x3x4-axes\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis ints -\012out float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012case float64/2x3x4-axis1-keepdims\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis int 1\012arg keepdims bool 1\012out float64 2,1,4 : 3fef7d68c2829ed0 3ff29de49b04e2d4 3ff01689de91161a 3ffad7900c3e2b56 bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 3ff831f8e61c6a02\012case float64/2x3x4-all-keepdims\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg keepdims bool 1\012out float64 1,1,1 : 3ffad7900c3e2b56\012case float64/2x3x4-axes-keepdims\012tol 0\012in x float64 2,3,4 : 3fe7329db242b8dc 3ff29de49b04e2d4 3ff01689de91161a bff610aefff17b16 bff642be9b67ba76 bff337b39d0ff0d4 3fdca02168465720 3ffad7900c3e2b56 3fef7d68c2829ed0 bfe15e7cd71bfd28 bfd17f20ec61bbc0 bffcf601b3519216 bffa6b65c6bd778e bfb96e4f68853c40 bffcedd7376e522e 3ff831f8e61c6a02 bff84d721ff3ece8 bfe356884653a290 bffac3cda9650790 bffaaeeba156afac bff5566338b2c610 3ff077976e7c6b6c 3fdc013d4d597130 bfec070c7ed41bd8\012arg axis ints 0,2\012arg keepdims bool 1\012out float64 1,3,1 : 3ff831f8e61c6a02 3ffad7900c3e2b56 3ff077976e7c6b6c\012case float64/3x1-all\012tol 0\012in x float64 3,1 : 3fd3d9385048d538 3fe1f8c198647548 3ffbfb9fc2a9ccb2\012arg axis none\012out float64 - : 3ffbfb9fc2a9ccb2\012case float64/3x1-axis0\012tol 0\012in x float64 3,1 : 3fd3d9385048d538 3fe1f8c198647548 3ffbfb9fc2a9ccb2\012arg axis int 0\012out float64 1 : 3ffbfb9fc2a9ccb2\012case float64/3x1-axis1\012tol 0\012in x float64 3,1 : 3fd3d9385048d538 3fe1f8c198647548 3ffbfb9fc2a9ccb2\012arg axis int 1\012out float64 3 : 3fd3d9385048d538 3fe1f8c198647548 3ffbfb9fc2a9ccb2\012case float64/2x0x3-axis0\012tol 0\012in x float64 2,0,3 :\012arg axis int 0\012out float64 0,3 :\012case float64/2x0x3-axis2\012tol 0\012in x float64 2,0,3 :\012arg axis int 2\012out float64 2,0 :\012case float64/scalar-all\012tol 0\012in x float64 - : bffada0e6bf26554\012arg axis none\012out float64 - : bffada0e6bf26554\012case float32/zeros-among-3\012tol 0\012in x float32 3 : 80000000 bf7eb531 bdd5baef\012out float32 - : 80000000\012case float32/nan-among-3\012tol 0\012in x float32 3 : 80000000 bf7eb531 7fc00000\012out float32 - : 7fc00000\012case float32/zeros-among-8\012tol 0\012in x float32 8 : 80000000 bec461ed bee85a0a bfa985d6 bff343bf 80000000 bf0411ab bd06ebc0\012out float32 - : 80000000\012case float32/nan-among-8\012tol 0\012in x float32 8 : 80000000 3ec461ed bee85a0a 3fa985d6 3ff343bf 00000000 7fc00000 3d06ebc0\012out float32 - : 7fc00000\012case float32/zeros-among-17\012tol 0\012in x float32 17 : bfcde4fe bf89533e be91e676 bf4939e7 80000000 bf9cdb21 be3c300d 80000000 bebaa178 80000000 be38bb95 80000000 bf8c57cd 80000000 80000000 bec57986 bf979b0c\012out float32 - : 80000000\012case float32/nan-among-17\012tol 0\012in x float32 17 : bfcde4fe 3f89533e 3e91e676 bf4939e7 00000000 3f9cdb21 be3c300d 80000000 bebaa178 80000000 3e38bb95 00000000 3f8c57cd 7fc00000 00000000 3ec57986 3f979b0c\012out float32 - : 7fc00000\012case float32/zeros-among-64\012tol 0\012in x float32 64 : bf765fbf 80000000 80000000 bf825c7d 80000000 bfeba74c bf52a7ec 80000000 bf5f3581 bf1d784a 80000000 bfc51fee 80000000 80000000 80000000 bf0e4b35 bced2a70 be79ebb6 bfda2fa9 beafab12 bf65d059 be4752ae bf8df382 bfa52882 bf8bdfbd bf4740f7 bfb45524 bff95605 bfb7dfc3 80000000 bff14041 80000000 bfa42957 bfe9e234 be356a2f 80000000 bfd2ebdf 80000000 bfd4fa85 bff55a60 bf4e00fd bf7e6c2c 80000000 80000000 be0f452e 80000000 80000000 bfc35d86 bf09108b bfd6466f bd8a68a6 bdc93d17 bf88ddae bf0fd352 bf9c29a2 80000000 80000000 80000000 bfd51fe6 80000000 bf1401db 80000000 80000000 beb68a50\012out float32 - : 80000000\012case float32/nan-among-64\012tol 0\012in x float32 64 : bf765fbf 80000000 00000000 bf825c7d 00000000 3feba74c bf52a7ec 00000000 bf5f3581 3f1d784a 80000000 bfc51fee 80000000 00000000 00000000 bf0e4b35 3ced2a70 3e79ebb6 bfda2fa9 3eafab12 3f65d059 3e4752ae bf8df382 3fa52882 bf8bdfbd 3f4740f7 3fb45524 bff95605 3fb7dfc3 00000000 bff14041 7fc00000 bfa42957 bfe9e234 3e356a2f 80000000 3fd2ebdf 00000000 bfd4fa85 3ff55a60 3f4e00fd bf7e6c2c 00000000 00000000 be0f452e 80000000 80000000 bfc35d86 3f09108b bfd6466f bd8a68a6 3dc93d17 bf88ddae 3f0fd352 bf9c29a2 00000000 80000000 80000000 3fd51fe6 00000000 bf1401db 00000000 00000000 3eb68a50\012out float32 - : 7fc00000\012case float32/zeros-among-200\012tol 0\012in x float32 200 : bff6c8fd bf71e51c 80000000 bf2b8e19 bfa23702 80000000 bffcffc9 80000000 bfb78073 80000000 80000000 bfc8e383 beb7167b 80000000 80000000 bf8c014d bf9cd96f 80000000 bf66263b bfdef3fb bf93691c bf0f7feb bf31d993 80000000 80000000 bfd4895a bee93ef4 bf1be441 bfea5b33 80000000 bfab81f2 80000000 80000000 bffb38ed be9fa843 80000000 bfde7f2c 80000000 bfbaa52c bfae747c bf3c07bc 80000000 80000000 bfafc880 bf05ee01 80000000 bea9d26d be1f9b27 80000000 bf940e1f be6e6423 80000000 bf33e99a bf053283 80000000 80000000 80000000 bfaf16ae bfe1349c bf35ba5c 80000000 bfdb5c9c 80000000 80000000 bf67a13d 80000000 bfc4cb60 80000000 bcb79b12 bf8fb96f 80000000 bfdb1821 be5879de bffa5e9c bfd9d4d3 bf037207 bff1170e bfe3b03d 80000000 bf0cb385 bfc2cea1 80000000 bf38f109 bf8c361a 80000000 bfba0992 80000000 bfc2c633 bf1e052d 80000000 bca6d93a bfe19c00 be501914 80000000 80000000 bfd6806b bf507652 bf3b64e5 80000000 80000000 80000000 80000000 80000000 bf80ac85 be19f5aa bd2fd067 bf856973 bf14ceaf bff0b845 bfd8eabb 80000000 80000000 80000000 bf5b2a4c beb715fb 80000000 bfe536e9 bf81d360 bfb6b73d 80000000 80000000 bf194fba 80000000 bf43aa8b bfdd4738 80000000 80000000 bffbeee1 80000000 bf26616d bf7b1507 bd5ffdb5 bff4450c bf990fcf bf6cafd3 bf952c32 bfa77208 befb18ad bf38b3a8 80000000 bf1e54db 80000000 bf03da62 bfe0b1df bdef6adf bfd98a70 80000000 be8871e7 bfd4db58 80000000 bfd701a0 bf6c95df bf270470 bece039a bfe33812 bf4e7654 bfa9d66d bf411964 bf749f2f 80000000 be4d96aa bf1bf41d bb81cfa9 bf6dcb54 bfb11510 bf8c6366 bf459b5c be52e786 80000000 bfb34316 bf3768a2 80000000 befbb897 80000000 bf9202df bf41ecae 80000000 80000000 80000000 bfdf9a38 bf8dea8f bf01ac9c bf6c5f6f bfe7589b bf9b5b31 bfa31a23 bffe0c96 80000000 bfb21a42 80000000 bfafa7df be87bff4 bfa8b21a bf73dfa5 bfb90d65 80000000 80000000 bcad01af bf5929d4 80000000\012out float32 - : 80000000\012case float32/nan-among-200\012tol 0\012in x float32 200 : bff6c8fd bf71e51c 00000000 bf2b8e19 bfa23702 00000000 bffcffc9 00000000 3fb78073 00000000 00000000 3fc8e383 beb7167b 80000000 00000000 bf8c014d 3f9cd96f 80000000 3f66263b bfdef3fb 3f93691c 3f0f7feb 3f31d993 00000000 00000000 bfd4895a bee93ef4 bf1be441 bfea5b33 00000000 3fab81f2 00000000 80000000 3ffb38ed 3e9fa843 00000000 bfde7f2c 00000000 3fbaa52c bfae747c 3f3c07bc 80000000 80000000 3fafc880 3f05ee01 00000000 3ea9d26d be1f9b27 80000000 3f940e1f be6e6423 80000000 bf33e99a bf053283 00000000 00000000 00000000 bfaf16ae 3fe1349c bf35ba5c 00000000 bfdb5c9c 80000000 00000000 bf67a13d 00000000 bfc4cb60 00000000 bcb79b12 3f8fb96f 80000000 3fdb1821 3e5879de bffa5e9c 3fd9d4d3 bf037207 bff1170e 3fe3b03d 80000000 bf0cb385 3fc2cea1 00000000 3f38f109 bf8c361a 00000000 3fba0992 00000000 3fc2c633 3f1e052d 80000000 3ca6d93a bfe19c00 3e501914 00000000 80000000 3fd6806b bf507652 3f3b64e5 00000000 00000000 00000000 00000000 00000000 bf80ac85 be19f5aa bd2fd067 bf856973 3f14ceaf 3ff0b845 bfd8eabb 00000000 00000000 00000000 3f5b2a4c beb715fb 80000000 bfe536e9 bf81d360 3fb6b73d 00000000 00000000 bf194fba 80000000 3f43aa8b 3fdd4738 80000000 00000000 3ffbeee1 00000000 bf26616d 3f7b1507 bd5ffdb5 bff4450c 3f990fcf bf6cafd3 3f952c32 3fa77208 3efb18ad bf38b3a8 80000000 3f1e54db 80000000 3f03da62 bfe0b1df 3def6adf 3fd98a70 00000000 3e8871e7 3fd4db58 00000000 bfd701a0 3f6c95df bf270470 bece039a bfe33812 bf4e7654 3fa9d66d 3f411964 bf749f2f 80000000 be4d96aa bf1bf41d bb81cfa9 3f6dcb54 3fb11510 bf8c6366 3f459b5c 3e52e786 80000000 3fb34316 bf3768a2 80000000 3efbb897 80000000 7fc00000 bf41ecae 80000000 00000000 80000000 3fdf9a38 bf8dea8f 3f01ac9c bf6c5f6f 3fe7589b 3f9b5b31 3fa31a23 bffe0c96 00000000 3fb21a42 00000000 bfafa7df be87bff4 3fa8b21a 3f73dfa5 3fb90d65 00000000 00000000 3cad01af bf5929d4 00000000\012out float32 - : 7fc00000\012case float64/zeros-among-3\012tol 0\012in x float64 3 : 8000000000000000 8000000000000000 bffc7e19f181a650\012out float64 - : 8000000000000000\012case float64/nan-among-3\012tol 0\012in x float64 3 : 7ff8000000000000 8000000000000000 3ffc7e19f181a650\012out float64 - : 7ff8000000000000\012case float64/zeros-among-8\012tol 0\012in x float64 8 : bfef62c6194286b4 bff1aece8ce0af2c bff8cc08b35c1556 8000000000000000 8000000000000000 bfda7c2669befe70 8000000000000000 bff472ead71ebd34\012out float64 - : 8000000000000000\012case float64/nan-among-8\012tol 0\012in x float64 8 : bfef62c6194286b4 bff1aece8ce0af2c 7ff8000000000000 8000000000000000 0000000000000000 3fda7c2669befe70 0000000000000000 3ff472ead71ebd34\012out float64 - : 7ff8000000000000\012case float64/zeros-among-17\012tol 0\012in x float64 17 : 8000000000000000 8000000000000000 8000000000000000 bff98c2a72748400 bfc465b7ffa4a970 8000000000000000 8000000000000000 bfe752f0bd2eddac bff6286516019570 8000000000000000 bff866b070809b2c bffc02afa35f79c6 bfdb2fa72fe7ff70 bff671e565ec6ecc bfd31f961a8c10e0 bff10cc071a7998c bff50ab8b33cb044\012out float64 - : 8000000000000000\012case float64/nan-among-17\012tol 0\012in x float64 17 : 0000000000000000 8000000000000000 8000000000000000 bff98c2a72748400 bfc465b7ffa4a970 0000000000000000 0000000000000000 3fe752f0bd2eddac bff6286516019570 0000000000000000 3ff866b070809b2c 3ffc02afa35f79c6 3fdb2fa72fe7ff70 bff671e565ec6ecc 7ff8000000000000 3ff10cc071a7998c 3ff50ab8b33cb044\012out float64 - : 7ff8000000000000\012case float64/zeros-among-64\012tol 0\012in x float64 64 : 8000000000000000 bfdf5ca21e541bd0 8000000000000000 bffbdfda6237ff74 8000000000000000 8000000000000000 bff2fb7aa2c14304 bfe0847e438fe43c 8000000000000000 8000000000000000 bfe765ad86f0eebc 8000000000000000 bff4faed15958970 bff59379060a96c4 bfefbb376b9ed694 bfe0b7540fd7ae3c 8000000000000000 bff0c38940c8c4ba 8000000000000000 bff038bf97c55e86 bfe987fe988f4394 bff8dbfce558ae92 bfee3d041fbe5d54 bff75a0a69367244 bffd987385a8dda2 8000000000000000 8000000000000000 8000000000000000 bfc92d4d271b4b30 8000000000000000 8000000000000000 bff14210dee7f1b2 bff1e3ce32fc38c6 bff4c65bbf6d6098 bfde809019f965b8 bff757ef5b66b8d4 bffeaf83c54dd312 8000000000000000 8000000000000000 bff084e5805b5384 bffcbfe3636b5a1a bfea19db865560b4 8000000000000000 bfeddad6f4b48258 bfea44c55c200830 bff0a520c71c2d44 8000000000000000 8000000000000000 bfb136f5e55e7160 bffa113ca1478040 bfff5c026dddcd86 bff07c320aeae352 bff8462a4d6c8d2a 8000000000000000 bff04fea774e05de bfc977ce5a95c6a0 bfff62e929d40362 8000000000000000 bfead5e0b99b0840 8000000000000000 bfddb61f3b7bae58 bffdfc76c023dcbe bfdcdef584ec7878 bff2d6f81ebf8124\012out float64 - : 8000000000000000\012case float64/nan-among-64\012tol 0\012in x float64 64 : 0000000000000000 bfdf5ca21e541bd0 0000000000000000 3ffbdfda6237ff74 8000000000000000 0000000000000000 bff2fb7aa2c14304 bfe0847e438fe43c 8000000000000000 0000000000000000 bfe765ad86f0eebc 0000000000000000 bff4faed15958970 bff59379060a96c4 bfefbb376b9ed694 3fe0b7540fd7ae3c 8000000000000000 3ff0c38940c8c4ba 8000000000000000 3ff038bf97c55e86 3fe987fe988f4394 3ff8dbfce558ae92 3fee3d041fbe5d54 7ff8000000000000 3ffd987385a8dda2 8000000000000000 8000000000000000 0000000000000000 3fc92d4d271b4b30 0000000000000000 0000000000000000 3ff14210dee7f1b2 3ff1e3ce32fc38c6 bff4c65bbf6d6098 3fde809019f965b8 3ff757ef5b66b8d4 3ffeaf83c54dd312 0000000000000000 0000000000000000 3ff084e5805b5384 bffcbfe3636b5a1a bfea19db865560b4 0000000000000000 3feddad6f4b48258 bfea44c55c200830 bff0a520c71c2d44 8000000000000000 0000000000000000 bfb136f5e55e7160 bffa113ca1478040 bfff5c026dddcd86 bff07c320aeae352 3ff8462a4d6c8d2a 0000000000000000 bff04fea774e05de bfc977ce5a95c6a0 3fff62e929d40362 0000000000000000 3fead5e0b99b0840 8000000000000000 3fddb61f3b7bae58 bffdfc76c023dcbe 3fdcdef584ec7878 3ff2d6f81ebf8124\012out float64 - : 7ff8000000000000\012case float64/zeros-among-200\012tol 0\012in x float64 200 : bfe61a18cc6475fc bffb7ed4319a8174 8000000000000000 8000000000000000 bff2bdaf6e7f2bf2 bff242f51f54f458 bffaac3281993d22 bfb3895387cee540 bffcdd6cf1b39f6c bfcd825095d3bdd0 8000000000000000 8000000000000000 bffc879252cf728e 8000000000000000 bff2ab48a15ae0ae bffc4ed7dd4fabc2 bfffa005258b94e4 8000000000000000 8000000000000000 bffd5568b053f9f0 bffcfd527e4e0e4e bff861d20f69a93a bfd2899f9d1c48c0 bff0d564a657696a bfe49680d84b457c bfb04b9cbd493820 bfea44efe06d8134 8000000000000000 bfe4e6db67cc570c bff3dfbeb2e1b8c0 bff988a3f1925c80 8000000000000000 bfe5c4d5908e6f80 bff4462f96009e80 bfe6c7cb22abeac8 bff022053a05855e bfec67e4dd9ccc54 bff91dd2c49225fc bfe6650f7e76e208 8000000000000000 bfe0b794d6797bc8 bfd74a77c3779960 bff75b7014ab4d5e bfb7f232edbe0180 8000000000000000 bfe6a46fc927a474 8000000000000000 8000000000000000 bfb9f5111d02a760 bffe7abd4c3a8f2a 8000000000000000 bfd4ba0e71ac27b8 bfdbb55b188e0498 bfff087530622942 8000000000000000 bfb037d81f145660 8000000000000000 8000000000000000 8000000000000000 bff4a1bc1cc48bee bff5f89e55c89984 8000000000000000 bf97f961f6c53700 bfcf78c426ab5ee0 8000000000000000 8000000000000000 bfe848afc1f62edc bfd14758992b6430 bffd729947ec72cc bfda49af600a2d90 8000000000000000 bffbbccafb6c66a8 8000000000000000 bfdd0af27a016b70 8000000000000000 8000000000000000 bfe3971e81f1267c bfdf51d3fd597020 bfea31c6b8b80664 bfc8a98110a145e0 bfbcbb45d3ea19e0 bfe5d54193d00328 bff2674d3204d73e bff7a1ca00dcd7da 8000000000000000 bffb301d80b812a8 bff1541bdbf98bb2 bff559d00ac47abc bf7a7e338c3c8000 bffb2a090b6fa6c0 bfebf14f80cb4cf0 8000000000000000 8000000000000000 8000000000000000 bffaaba632ad75a0 bfd48e7d3e9b9f28 8000000000000000 bfc1131e94f49610 bf7b7ad2c218ae00 bfe4aa1acc30760c bff64cbe12d5ab50 bfc9027d8bb747b0 bfff4e8baddba66c 8000000000000000 bff2491801427ebe bfd56d705b3cb4d8 bfe7dd10987177d0 bf99808d27b10a80 bf78179b9c580400 bff6a02a36fa8630 bfdfbf99b6c16398 bff9c51de7e8b204 8000000000000000 bffa5cd22745be4c bfda460a14ba9508 8000000000000000 bfecc3ff6d2c9ae8 bfe3a8ae53c48330 bfe6548c1eeb8290 8000000000000000 8000000000000000 8000000000000000 bfffcd5a81808ae6 8000000000000000 bff1a4814c5ca334 bfc9c64f69d89a90 bfd52fe6d344bbb8 bfe66b5a477669d0 bffafc237ef6daba 8000000000000000 bfda893673dda4f0 8000000000000000 bfe9149eef720f18 8000000000000000 bfe7cf0cf56a3ee0 bfecf9507688a6a0 bff365d2678cf56e 8000000000000000 bfff39c5ec4a8816 bfb328194255aae0 bff5b231cc1971f0 8000000000000000 8000000000000000 bff56929aaff78d0 8000000000000000 bfc6f81f3f796380 bfe4e17b29a770c8 8000000000000000 bfda57a72a85dde0 bfe085636471773c 8000000000000000 bff3b6906cb10224 bfddda9acf6290c8 bfdec050512960b0 8000000000000000 8000000000000000 bfb2a171b36431a0 bfdbd6a5f13b8a90 bff973ac8cba03a0 bfe5f128cd068ab4 8000000000000000 bfa83e01787e0f80 8000000000000000 bff3a5cb57cf4a0e 8000000000000000 bfd47ac1e67be468 bffea2508f2245c8 8000000000000000 8000000000000000 bffd9dc6606fdeda 8000000000000000 8000000000000000 bff4e726aa5e10c8 bff5e4adba257ccc bffd8dad97ebb194 8000000000000000 bff5a5f57c305e24 bfece2e5837bf9c8 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 bfd351043cb6df10 bfd502a0452cb4f0 8000000000000000 bf7e70fcdea1aa00 bffab0429511adf4 bff0b1bab46d1e40 bff3e577bc48d356 8000000000000000 bff15c60ea17243e 8000000000000000 bfebcd88b5f58d44 8000000000000000 bff06398dc8d397e 8000000000000000 bff90e592bd8041a 8000000000000000 8000000000000000\012out float64 - : 8000000000000000\012case float64/nan-among-200\012tol 0\012in x float64 200 : 3fe61a18cc6475fc 3ffb7ed4319a8174 8000000000000000 0000000000000000 bff2bdaf6e7f2bf2 bff242f51f54f458 bffaac3281993d22 bfb3895387cee540 3ffcdd6cf1b39f6c 3fcd825095d3bdd0 8000000000000000 8000000000000000 3ffc879252cf728e 0000000000000000 bff2ab48a15ae0ae 3ffc4ed7dd4fabc2 3fffa005258b94e4 8000000000000000 8000000000000000 3ffd5568b053f9f0 bffcfd527e4e0e4e 3ff861d20f69a93a bfd2899f9d1c48c0 3ff0d564a657696a 3fe49680d84b457c bfb04b9cbd493820 3fea44efe06d8134 0000000000000000 3fe4e6db67cc570c 3ff3dfbeb2e1b8c0 3ff988a3f1925c80 8000000000000000 3fe5c4d5908e6f80 3ff4462f96009e80 bfe6c7cb22abeac8 3ff022053a05855e bfec67e4dd9ccc54 bff91dd2c49225fc bfe6650f7e76e208 8000000000000000 bfe0b794d6797bc8 3fd74a77c3779960 3ff75b7014ab4d5e 3fb7f232edbe0180 0000000000000000 3fe6a46fc927a474 8000000000000000 0000000000000000 3fb9f5111d02a760 3ffe7abd4c3a8f2a 8000000000000000 3fd4ba0e71ac27b8 3fdbb55b188e0498 3fff087530622942 0000000000000000 bfb037d81f145660 8000000000000000 0000000000000000 0000000000000000 bff4a1bc1cc48bee bff5f89e55c89984 0000000000000000 3f97f961f6c53700 3fcf78c426ab5ee0 0000000000000000 0000000000000000 bfe848afc1f62edc bfd14758992b6430 bffd729947ec72cc 3fda49af600a2d90 0000000000000000 bffbbccafb6c66a8 0000000000000000 3fdd0af27a016b70 8000000000000000 8000000000000000 3fe3971e81f1267c 3fdf51d3fd597020 3fea31c6b8b80664 3fc8a98110a145e0 bfbcbb45d3ea19e0 bfe5d54193d00328 3ff2674d3204d73e bff7a1ca00dcd7da 0000000000000000 bffb301d80b812a8 3ff1541bdbf98bb2 bff559d00ac47abc 3f7a7e338c3c8000 3ffb2a090b6fa6c0 bfebf14f80cb4cf0 8000000000000000 0000000000000000 0000000000000000 3ffaaba632ad75a0 3fd48e7d3e9b9f28 8000000000000000 bfc1131e94f49610 bf7b7ad2c218ae00 bfe4aa1acc30760c bff64cbe12d5ab50 3fc9027d8bb747b0 bfff4e8baddba66c 8000000000000000 bff2491801427ebe bfd56d705b3cb4d8 bfe7dd10987177d0 3f99808d27b10a80 3f78179b9c580400 bff6a02a36fa8630 3fdfbf99b6c16398 bff9c51de7e8b204 0000000000000000 3ffa5cd22745be4c 3fda460a14ba9508 0000000000000000 bfecc3ff6d2c9ae8 3fe3a8ae53c48330 bfe6548c1eeb8290 0000000000000000 0000000000000000 0000000000000000 3fffcd5a81808ae6 0000000000000000 bff1a4814c5ca334 3fc9c64f69d89a90 3fd52fe6d344bbb8 3fe66b5a477669d0 bffafc237ef6daba 8000000000000000 bfda893673dda4f0 0000000000000000 3fe9149eef720f18 0000000000000000 3fe7cf0cf56a3ee0 3fecf9507688a6a0 3ff365d2678cf56e 0000000000000000 bfff39c5ec4a8816 bfb328194255aae0 3ff5b231cc1971f0 0000000000000000 8000000000000000 bff56929aaff78d0 0000000000000000 bfc6f81f3f796380 bfe4e17b29a770c8 0000000000000000 3fda57a72a85dde0 bfe085636471773c 7ff8000000000000 3ff3b6906cb10224 bfddda9acf6290c8 bfdec050512960b0 0000000000000000 8000000000000000 3fb2a171b36431a0 3fdbd6a5f13b8a90 bff973ac8cba03a0 3fe5f128cd068ab4 0000000000000000 3fa83e01787e0f80 0000000000000000 bff3a5cb57cf4a0e 0000000000000000 3fd47ac1e67be468 bffea2508f2245c8 0000000000000000 8000000000000000 3ffd9dc6606fdeda 0000000000000000 0000000000000000 3ff4e726aa5e10c8 bff5e4adba257ccc 3ffd8dad97ebb194 8000000000000000 3ff5a5f57c305e24 bfece2e5837bf9c8 8000000000000000 0000000000000000 8000000000000000 0000000000000000 0000000000000000 3fd351043cb6df10 bfd502a0452cb4f0 0000000000000000 bf7e70fcdea1aa00 bffab0429511adf4 3ff0b1bab46d1e40 bff3e577bc48d356 0000000000000000 3ff15c60ea17243e 0000000000000000 bfebcd88b5f58d44 0000000000000000 bff06398dc8d397e 8000000000000000 3ff90e592bd8041a 8000000000000000 0000000000000000\012out float64 - : 7ff8000000000000\012"}
;
string_0_sysvq0asl const maxCases_0_maxfme90y = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I3414472404736127158_maxfme90y)}
;
