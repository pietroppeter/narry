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
LongString_0_sysvq0asl const strlit_0_I8741170718891885314_all4iqzt11 = {
  .fullLen_0 = IL64(54343), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function all\012case bool/n0\012tol 0\012in x bool 0 :\012out bool - : 1\012case bool/n1\012tol 0\012in x bool 1 : 0\012out bool - : 0\012case bool/n2\012tol 0\012in x bool 2 : 1 0\012out bool - : 0\012case bool/n9\012tol 0\012in x bool 9 : 0 1 1 1 0 1 0 1 1\012out bool - : 0\012case bool/special\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012out bool - : 0\012case bool/3x4-all\012tol 0\012in x bool 3,4 : 1 1 0 1 0 1 1 1 0 1 1 1\012arg axis none\012out bool - : 0\012case bool/3x4-axis0\012tol 0\012in x bool 3,4 : 1 1 0 1 0 1 1 1 0 1 1 1\012arg axis int 0\012out bool 4 : 0 1 0 1\012case bool/3x4-axis1\012tol 0\012in x bool 3,4 : 1 1 0 1 0 1 1 1 0 1 1 1\012arg axis int 1\012out bool 3 : 0 0 0\012case bool/3x4-axis-1\012tol 0\012in x bool 3,4 : 1 1 0 1 0 1 1 1 0 1 1 1\012arg axis int -1\012out bool 3 : 0 0 0\012case bool/3x4-axis-2\012tol 0\012in x bool 3,4 : 1 1 0 1 0 1 1 1 0 1 1 1\012arg axis int -2\012out bool 4 : 0 1 0 1\012case bool/3x4-axes0+1\012tol 0\012in x bool 3,4 : 1 1 0 1 0 1 1 1 0 1 1 1\012arg axis ints 0,1\012out bool - : 0\012case bool/3x4-axes1+0\012tol 0\012in x bool 3,4 : 1 1 0 1 0 1 1 1 0 1 1 1\012arg axis ints 1,0\012out bool - : 0\012case bool/2x3x4-all\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis none\012out bool - : 0\012case bool/2x3x4-axis0\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis int 0\012out bool 3,4 : 0 1 0 0 1 0 0 0 0 1 0 0\012case bool/2x3x4-axis1\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis int 1\012out bool 2,4 : 0 0 0 0 0 0 0 0\012case bool/2x3x4-axis2\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis int 2\012out bool 2,3 : 0 0 0 0 0 0\012case bool/2x3x4-axes0+2\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis ints 0,2\012out bool 3 : 0 0 0\012case bool/2x3x4-axes1+2\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis ints 1,2\012out bool 2 : 0 0\012case bool/2x3x4-axes0+1\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis ints 0,1\012out bool 4 : 0 0 0 0\012case bool/2x3x4-axes0+1+2\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis ints 0,1,2\012out bool - : 0\012case bool/2x3x4-axes\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis ints -\012out bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012case bool/2x3x4-axis1-keepdims\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 0 0 0 0 0 0 0 0\012case bool/2x3x4-all-keepdims\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case bool/2x3x4-axes-keepdims\012tol 0\012in x bool 2,3,4 : 0 1 0 0 1 0 1 0 0 1 1 1 0 1 0 1 1 0 0 1 0 1 0 0\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 0 0 0\012case bool/3x1-all\012tol 0\012in x bool 3,1 : 0 1 0\012arg axis none\012out bool - : 0\012case bool/3x1-axis0\012tol 0\012in x bool 3,1 : 0 1 0\012arg axis int 0\012out bool 1 : 0\012case bool/3x1-axis1\012tol 0\012in x bool 3,1 : 0 1 0\012arg axis int 1\012out bool 3 : 0 1 0\012case bool/2x0x3-all\012tol 0\012in x bool 2,0,3 :\012arg axis none\012out bool - : 1\012case bool/2x0x3-axis0\012tol 0\012in x bool 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case bool/2x0x3-axis1\012tol 0\012in x bool 2,0,3 :\012arg axis int 1\012out bool 2,3 : 1 1 1 1 1 1\012case bool/2x0x3-axis2\012tol 0\012in x bool 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case bool/2x0x3-axis1-keepdims\012tol 0\012in x bool 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 1 1 1 1 1 1\012case bool/2x0x3-all-keepdims\012tol 0\012in x bool 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case bool/2x0x3-axes-keepdims\012tol 0\012in x bool 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case bool/scalar-all\012tol 0\012in x bool - : 1\012arg axis none\012out bool - : 1\012case int8/n0\012tol 0\012in x int8 0 :\012out bool - : 1\012case int8/n1\012tol 0\012in x int8 1 : 127\012out bool - : 1\012case int8/n2\012tol 0\012in x int8 2 : 127 -128\012out bool - : 1\012case int8/n9\012tol 0\012in x int8 9 : 127 -128 -21 -68 86 -40 -45 99 19\012out bool - : 1\012case int8/special\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012out bool - : 0\012case int8/3x4-all\012tol 0\012in x int8 3,4 : 127 -128 -98 -98 -24 87 95 16 31 2 -22 10\012arg axis none\012out bool - : 1\012case int8/3x4-axis0\012tol 0\012in x int8 3,4 : 127 -128 -98 -98 -24 87 95 16 31 2 -22 10\012arg axis int 0\012out bool 4 : 1 1 1 1\012case int8/3x4-axis1\012tol 0\012in x int8 3,4 : 127 -128 -98 -98 -24 87 95 16 31 2 -22 10\012arg axis int 1\012out bool 3 : 1 1 1\012case int8/3x4-axis-1\012tol 0\012in x int8 3,4 : 127 -128 -98 -98 -24 87 95 16 31 2 -22 10\012arg axis int -1\012out bool 3 : 1 1 1\012case int8/3x4-axis-2\012tol 0\012in x int8 3,4 : 127 -128 -98 -98 -24 87 95 16 31 2 -22 10\012arg axis int -2\012out bool 4 : 1 1 1 1\012case int8/3x4-axes0+1\012tol 0\012in x int8 3,4 : 127 -128 -98 -98 -24 87 95 16 31 2 -22 10\012arg axis ints 0,1\012out bool - : 1\012case int8/3x4-axes1+0\012tol 0\012in x int8 3,4 : 127 -128 -98 -98 -24 87 95 16 31 2 -22 10\012arg axis ints 1,0\012out bool - : 1\012case int8/2x3x4-all\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis none\012out bool - : 1\012case int8/2x3x4-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case int8/2x3x4-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case int8/2x3x4-axis2\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case int8/2x3x4-axes0+2\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case int8/2x3x4-axes1+2\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis ints 1,2\012out bool 2 : 1 1\012case int8/2x3x4-axes0+1\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case int8/2x3x4-axes0+1+2\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis ints 0,1,2\012out bool - : 1\012case int8/2x3x4-axes\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis ints -\012out bool 2,3,4 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case int8/2x3x4-axis1-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case int8/2x3x4-all-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case int8/2x3x4-axes-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 88 77 88 96 18 -95 -89 8 -55 52 59 -54 42 78 24 -5 18 32 -88 74 -25 27\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case int8/3x1-all\012tol 0\012in x int8 3,1 : 127 -128 81\012arg axis none\012out bool - : 1\012case int8/3x1-axis0\012tol 0\012in x int8 3,1 : 127 -128 81\012arg axis int 0\012out bool 1 : 1\012case int8/3x1-axis1\012tol 0\012in x int8 3,1 : 127 -128 81\012arg axis int 1\012out bool 3 : 1 1 1\012case int8/2x0x3-all\012tol 0\012in x int8 2,0,3 :\012arg axis none\012out bool - : 1\012case int8/2x0x3-axis0\012tol 0\012in x int8 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case int8/2x0x3-axis1\012tol 0\012in x int8 2,0,3 :\012arg axis int 1\012out bool 2,3 : 1 1 1 1 1 1\012case int8/2x0x3-axis2\012tol 0\012in x int8 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case int8/2x0x3-axis1-keepdims\012tol 0\012in x int8 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 1 1 1 1 1 1\012case int8/2x0x3-all-keepdims\012tol 0\012in x int8 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case int8/2x0x3-axes-keepdims\012tol 0\012in x int8 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case int8/scalar-all\012tol 0\012in x int8 - : 127\012arg axis none\012out bool - : 1\012case int64/n0\012tol 0\012in x int64 0 :\012out bool - : 1\012case int64/n1\012tol 0\012in x int64 1 : 9223372036854775807\012out bool - : 1\012case int64/n2\012tol 0\012in x int64 2 : 9223372036854775807 -9223372036854775808\012out bool - : 1\012case int64/n9\012tol 0\012in x int64 9 : 9223372036854775807 -9223372036854775808 -38 -54 67 -92 89 66 72\012out bool - : 1\012case int64/special\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012out bool - : 0\012case int64/3x4-all\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -75 -40 59 -91 42 92 -95 43 55 -78\012arg axis none\012out bool - : 1\012case int64/3x4-axis0\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -75 -40 59 -91 42 92 -95 43 55 -78\012arg axis int 0\012out bool 4 : 1 1 1 1\012case int64/3x4-axis1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -75 -40 59 -91 42 92 -95 43 55 -78\012arg axis int 1\012out bool 3 : 1 1 1\012case int64/3x4-axis-1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -75 -40 59 -91 42 92 -95 43 55 -78\012arg axis int -1\012out bool 3 : 1 1 1\012case int64/3x4-axis-2\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -75 -40 59 -91 42 92 -95 43 55 -78\012arg axis int -2\012out bool 4 : 1 1 1 1\012case int64/3x4-axes0+1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -75 -40 59 -91 42 92 -95 43 55 -78\012arg axis ints 0,1\012out bool - : 1\012case int64/3x4-axes1+0\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 -75 -40 59 -91 42 92 -95 43 55 -78\012arg axis ints 1,0\012out bool - : 1\012case int64/2x3x4-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis none\012out bool - : 1\012case int64/2x3x4-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case int64/2x3x4-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case int64/2x3x4-axis2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case int64/2x3x4-axes0+2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case int64/2x3x4-axes1+2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis ints 1,2\012out bool 2 : 1 1\012case int64/2x3x4-axes0+1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case int64/2x3x4-axes0+1+2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis ints 0,1,2\012out bool - : 1\012case int64/2x3x4-axes\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis ints -\012out bool 2,3,4 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case int64/2x3x4-axis1-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case int64/2x3x4-all-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case int64/2x3x4-axes-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 7 -95 -87 -48 -48 90 55 45 99 94 41 10 -45 -8 85 -87 -40 85 91 44 27 -34\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case int64/3x1-all\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 -85\012arg axis none\012out bool - : 1\012case int64/3x1-axis0\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 -85\012arg axis int 0\012out bool 1 : 1\012case int64/3x1-axis1\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 -85\012arg axis int 1\012out bool 3 : 1 1 1\012case int64/2x0x3-all\012tol 0\012in x int64 2,0,3 :\012arg axis none\012out bool - : 1\012case int64/2x0x3-axis0\012tol 0\012in x int64 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case int64/2x0x3-axis1\012tol 0\012in x int64 2,0,3 :\012arg axis int 1\012out bool 2,3 : 1 1 1 1 1 1\012case int64/2x0x3-axis2\012tol 0\012in x int64 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case int64/2x0x3-axis1-keepdims\012tol 0\012in x int64 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 1 1 1 1 1 1\012case int64/2x0x3-all-keepdims\012tol 0\012in x int64 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case int64/2x0x3-axes-keepdims\012tol 0\012in x int64 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case int64/scalar-all\012tol 0\012in x int64 - : 9223372036854775807\012arg axis none\012out bool - : 1\012case uint8/n0\012tol 0\012in x uint8 0 :\012out bool - : 1\012case uint8/n1\012tol 0\012in x uint8 1 : 255\012out bool - : 1\012case uint8/n2\012tol 0\012in x uint8 2 : 255 0\012out bool - : 0\012case uint8/n9\012tol 0\012in x uint8 9 : 255 0 45 48 93 46 66 39 78\012out bool - : 0\012case uint8/special\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012out bool - : 0\012case uint8/3x4-all\012tol 0\012in x uint8 3,4 : 255 0 7 38 56 73 25 90 19 8 87 52\012arg axis none\012out bool - : 0\012case uint8/3x4-axis0\012tol 0\012in x uint8 3,4 : 255 0 7 38 56 73 25 90 19 8 87 52\012arg axis int 0\012out bool 4 : 1 0 1 1\012case uint8/3x4-axis1\012tol 0\012in x uint8 3,4 : 255 0 7 38 56 73 25 90 19 8 87 52\012arg axis int 1\012out bool 3 : 0 1 1\012case uint8/3x4-axis-1\012tol 0\012in x uint8 3,4 : 255 0 7 38 56 73 25 90 19 8 87 52\012arg axis int -1\012out bool 3 : 0 1 1\012case uint8/3x4-axis-2\012tol 0\012in x uint8 3,4 : 255 0 7 38 56 73 25 90 19 8 87 52\012arg axis int -2\012out bool 4 : 1 0 1 1\012case uint8/3x4-axes0+1\012tol 0\012in x uint8 3,4 : 255 0 7 38 56 73 25 90 19 8 87 52\012arg axis ints 0,1\012out bool - : 0\012case uint8/3x4-axes1+0\012tol 0\012in x uint8 3,4 : 255 0 7 38 56 73 25 90 19 8 87 52\012arg axis ints 1,0\012out bool - : 0\012case uint8/2x3x4-all\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis none\012out bool - : 0\012case uint8/2x3x4-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis int 0\012out bool 3,4 : 1 0 1 1 1 1 1 0 1 1 1 1\012case uint8/2x3x4-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis int 1\012out bool 2,4 : 1 0 1 1 1 1 1 0\012case uint8/2x3x4-axis2\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis int 2\012out bool 2,3 : 0 1 1 1 0 1\012case uint8/2x3x4-axes0+2\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis ints 0,2\012out bool 3 : 0 0 1\012case uint8/2x3x4-axes1+2\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis ints 1,2\012out bool 2 : 0 0\012case uint8/2x3x4-axes0+1\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis ints 0,1\012out bool 4 : 1 0 1 0\012case uint8/2x3x4-axes0+1+2\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis ints 0,1,2\012out bool - : 0\012case uint8/2x3x4-axes\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis ints -\012out bool 2,3,4 : 1 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 0 1 1 1 1\012case uint8/2x3x4-axis1-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 0 1 1 1 1 1 0\012case uint8/2x3x4-all-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case uint8/2x3x4-axes-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 91 19 69 11 8 86 11 76 10 25 46 69 4 4 90 91 36 0 33 59 60 75\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 0 0 1\012case uint8/3x1-all\012tol 0\012in x uint8 3,1 : 255 0 0\012arg axis none\012out bool - : 0\012case uint8/3x1-axis0\012tol 0\012in x uint8 3,1 : 255 0 0\012arg axis int 0\012out bool 1 : 0\012case uint8/3x1-axis1\012tol 0\012in x uint8 3,1 : 255 0 0\012arg axis int 1\012out bool 3 : 1 0 0\012case uint8/2x0x3-all\012tol 0\012in x uint8 2,0,3 :\012arg axis none\012out bool - : 1\012case uint8/2x0x3-axis0\012tol 0\012in x uint8 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case uint8/2x0x3-axis1\012tol 0\012in x uint8 2,0,3 :\012arg axis int 1\012out bool 2,3 : 1 1 1 1 1 1\012case uint8/2x0x3-axis2\012tol 0\012in x uint8 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case uint8/2x0x3-axis1-keepdims\012tol 0\012in x uint8 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 1 1 1 1 1 1\012case uint8/2x0x3-all-keepdims\012tol 0\012in x uint8 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case uint8/2x0x3-axes-keepdims\012tol 0\012in x uint8 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case uint8/scalar-all\012tol 0\012in x uint8 - : 255\012arg axis none\012out bool - : 1\012case uint64/n0\012tol 0\012in x uint64 0 :\012out bool - : 1\012case uint64/n1\012tol 0\012in x uint64 1 : 18446744073709551615\012out bool - : 1\012case uint64/n2\012tol 0\012in x uint64 2 : 18446744073709551615 0\012out bool - : 0\012case uint64/n9\012tol 0\012in x uint64 9 : 18446744073709551615 0 77 58 29 98 79 11 43\012out bool - : 0\012case uint64/special\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012out bool - : 0\012case uint64/3x4-all\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 4 9 3 24 1 87 6 25 100 78\012arg axis none\012out bool - : 0\012case uint64/3x4-axis0\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 4 9 3 24 1 87 6 25 100 78\012arg axis int 0\012out bool 4 : 1 0 1 1\012case uint64/3x4-axis1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 4 9 3 24 1 87 6 25 100 78\012arg axis int 1\012out bool 3 : 0 1 1\012case uint64/3x4-axis-1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 4 9 3 24 1 87 6 25 100 78\012arg axis int -1\012out bool 3 : 0 1 1\012case uint64/3x4-axis-2\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 4 9 3 24 1 87 6 25 100 78\012arg axis int -2\012out bool 4 : 1 0 1 1\012case uint64/3x4-axes0+1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 4 9 3 24 1 87 6 25 100 78\012arg axis ints 0,1\012out bool - : 0\012case uint64/3x4-axes1+0\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 4 9 3 24 1 87 6 25 100 78\012arg axis ints 1,0\012out bool - : 0\012case uint64/2x3x4-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis none\012out bool - : 0\012case uint64/2x3x4-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis int 0\012out bool 3,4 : 1 0 1 1 1 1 1 1 1 1 1 1\012case uint64/2x3x4-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis int 1\012out bool 2,4 : 1 0 1 1 1 1 1 1\012case uint64/2x3x4-axis2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis int 2\012out bool 2,3 : 0 1 1 1 1 1\012case uint64/2x3x4-axes0+2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis ints 0,2\012out bool 3 : 0 1 1\012case uint64/2x3x4-axes1+2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis ints 1,2\012out bool 2 : 0 1\012case uint64/2x3x4-axes0+1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis ints 0,1\012out bool 4 : 1 0 1 1\012case uint64/2x3x4-axes0+1+2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis ints 0,1,2\012out bool - : 0\012case uint64/2x3x4-axes\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis ints -\012out bool 2,3,4 : 1 0 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case uint64/2x3x4-axis1-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 0 1 1 1 1 1 1\012case uint64/2x3x4-all-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg keepdims bool 1\012out bool 1,1,1 : 0\012case uint64/2x3x4-axes-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 83 2 2 9 50 62 39 77 20 11 41 77 49 35 47 64 9 4 17 28 83 75\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 0 1 1\012case uint64/3x1-all\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 62\012arg axis none\012out bool - : 0\012case uint64/3x1-axis0\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 62\012arg axis int 0\012out bool 1 : 0\012case uint64/3x1-axis1\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 62\012arg axis int 1\012out bool 3 : 1 0 1\012case uint64/2x0x3-all\012tol 0\012in x uint64 2,0,3 :\012arg axis none\012out bool - : 1\012case uint64/2x0x3-axis0\012tol 0\012in x uint64 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case uint64/2x0x3-axis1\012tol 0\012in x uint64 2,0,3 :\012arg axis int 1\012out bool 2,3 : 1 1 1 1 1 1\012case uint64/2x0x3-axis2\012tol 0\012in x uint64 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case uint64/2x0x3-axis1-keepdims\012tol 0\012in x uint64 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 1 1 1 1 1 1\012case uint64/2x0x3-all-keepdims\012tol 0\012in x uint64 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case uint64/2x0x3-axes-keepdims\012tol 0\012in x uint64 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case uint64/scalar-all\012tol 0\012in x uint64 - : 18446744073709551615\012arg axis none\012out bool - : 1\012case float32/n0\012tol 0\012in x float32 0 :\012out bool - : 1\012case float32/n1\012tol 0\012in x float32 1 : bf8518c6\012out bool - : 1\012case float32/n2\012tol 0\012in x float32 2 : 3d9a8194 3fec34fd\012out bool - : 1\012case float32/n9\012tol 0\012in x float32 9 : bfcc52bf 3f5881b4 bf50c7be 3ff8deb2 bfd8570e bf3e9f1b 3f39c71d 3f854eee 3f955bd4\012out bool - : 1\012case float32/special\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012out bool - : 0\012case float32/zeros\012tol 0\012in x float32 10 : 40200000 80000000 00000000 bfc00000 40200000 00000000 80000000 3a83126f bfc00000 40e00000\012out bool - : 0\012case float32/minus-zeros\012tol 0\012in x float32 2 : 80000000 80000000\012out bool - : 0\012case float32/zeros-both\012tol 0\012in x float32 5 : 00000000 80000000 00000000 80000000 80000000\012out bool - : 0\012case float32/3x4-all\012tol 0\012in x float32 3,4 : bf372509 bfeac873 bf57d2ea 3d1f0b17 3e8a03dc bf285f21 bf1e9df3 bf9d0501 3f3d322f bea0c9d5 3fbd3d2a 3e844913\012arg axis none\012out bool - : 1\012case float32/3x4-axis0\012tol 0\012in x float32 3,4 : bf372509 bfeac873 bf57d2ea 3d1f0b17 3e8a03dc bf285f21 bf1e9df3 bf9d0501 3f3d322f bea0c9d5 3fbd3d2a 3e844913\012arg axis int 0\012out bool 4 : 1 1 1 1\012case float32/3x4-axis1\012tol 0\012in x float32 3,4 : bf372509 bfeac873 bf57d2ea 3d1f0b17 3e8a03dc bf285f21 bf1e9df3 bf9d0501 3f3d322f bea0c9d5 3fbd3d2a 3e844913\012arg axis int 1\012out bool 3 : 1 1 1\012case float32/3x4-axis-1\012tol 0\012in x float32 3,4 : bf372509 bfeac873 bf57d2ea 3d1f0b17 3e8a03dc bf285f21 bf1e9df3 bf9d0501 3f3d322f bea0c9d5 3fbd3d2a 3e844913\012arg axis int -1\012out bool 3 : 1 1 1\012case float32/3x4-axis-2\012tol 0\012in x float32 3,4 : bf372509 bfeac873 bf57d2ea 3d1f0b17 3e8a03dc bf285f21 bf1e9df3 bf9d0501 3f3d322f bea0c9d5 3fbd3d2a 3e844913\012arg axis int -2\012out bool 4 : 1 1 1 1\012case float32/3x4-axes0+1\012tol 0\012in x float32 3,4 : bf372509 bfeac873 bf57d2ea 3d1f0b17 3e8a03dc bf285f21 bf1e9df3 bf9d0501 3f3d322f bea0c9d5 3fbd3d2a 3e844913\012arg axis ints 0,1\012out bool - : 1\012case float32/3x4-axes1+0\012tol 0\012in x float32 3,4 : bf372509 bfeac873 bf57d2ea 3d1f0b17 3e8a03dc bf285f21 bf1e9df3 bf9d0501 3f3d322f bea0c9d5 3fbd3d2a 3e844913\012arg axis ints 1,0\012out bool - : 1\012case float32/2x3x4-all\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis none\012out bool - : 1\012case float32/2x3x4-axis0\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case float32/2x3x4-axis1\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case float32/2x3x4-axis2\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case float32/2x3x4-axes0+2\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case float32/2x3x4-axes1+2\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis ints 1,2\012out bool 2 : 1 1\012case float32/2x3x4-axes0+1\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case float32/2x3x4-axes0+1+2\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis ints 0,1,2\012out bool - : 1\012case float32/2x3x4-axes\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis ints -\012out bool 2,3,4 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float32/2x3x4-axis1-keepdims\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case float32/2x3x4-all-keepdims\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case float32/2x3x4-axes-keepdims\012tol 0\012in x float32 2,3,4 : 3fbe6934 bf9a51dc 3f88f515 3fff8270 3f8c3b9c 3ff77427 bf547984 3e0ae221 3fbf0e74 bf36f98f 3fe91c31 bfefa183 3f3db533 3f266743 bf84743c beedb04b 3fc3f1b8 3ff0d393 bfa36d1f bf1ea832 bffe2fa8 3f7abbc4 3ef855e0 3fcdd25e\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case float32/3x1-all\012tol 0\012in x float32 3,1 : bf726c50 bfd94abd bff7e573\012arg axis none\012out bool - : 1\012case float32/3x1-axis0\012tol 0\012in x float32 3,1 : bf726c50 bfd94abd bff7e573\012arg axis int 0\012out bool 1 : 1\012case float32/3x1-axis1\012tol 0\012in x float32 3,1 : bf726c50 bfd94abd bff7e573\012arg axis int 1\012out bool 3 : 1 1 1\012case float32/2x0x3-all\012tol 0\012in x float32 2,0,3 :\012arg axis none\012out bool - : 1\012case float32/2x0x3-axis0\012tol 0\012in x float32 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case float32/2x0x3-axis1\012tol 0\012in x float32 2,0,3 :\012arg axis int 1\012out bool 2,3 : 1 1 1 1 1 1\012case float32/2x0x3-axis2\012tol 0\012in x float32 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case float32/2x0x3-axis1-keepdims\012tol 0\012in x float32 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 1 1 1 1 1 1\012case float32/2x0x3-all-keepdims\012tol 0\012in x float32 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case float32/2x0x3-axes-keepdims\012tol 0\012in x float32 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case float32/scalar-all\012tol 0\012in x float32 - : 3fa063d8\012arg axis none\012out bool - : 1\012case float64/n0\012tol 0\012in x float64 0 :\012out bool - : 1\012case float64/n1\012tol 0\012in x float64 1 : 3fff01aa0058b0a0\012out bool - : 1\012case float64/n2\012tol 0\012in x float64 2 : bfcf7b2ceee3b2d0 bff571925f2571cc\012out bool - : 1\012case float64/n9\012tol 0\012in x float64 9 : 3fe551267ac2e020 3fecaa096a5d79d8 3ff252e899fa11ac bfd9d3a7c98c2c38 bfc02abc0351b9d0 3fd5bc21f9874d58 bffc08b2c9d4da58 bff7ab7fdad7fbd6 3fe0f0d673ad1204\012out bool - : 1\012case float64/special\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012out bool - : 0\012case float64/zeros\012tol 0\012in x float64 10 : 4004000000000000 8000000000000000 0000000000000000 bff8000000000000 4004000000000000 0000000000000000 8000000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012out bool - : 0\012case float64/minus-zeros\012tol 0\012in x float64 2 : 8000000000000000 8000000000000000\012out bool - : 0\012case float64/zeros-both\012tol 0\012in x float64 5 : 0000000000000000 8000000000000000 0000000000000000 8000000000000000 8000000000000000\012out bool - : 0\012case float64/3x4-all\012tol 0\012in x float64 3,4 : 3fe8bf271fd7f94c bff6f1b58c3f9326 bffcf2010d7f4074 3ffcb760e717f89c 3ff6e2bd876e0c70 3fd1ccfd6c0f53f8 3ffc710c0778a402 3fe477bd4995d664 bff572b815decb0c bfe48b4ddd232c9c 3ffef320d02a0aee 3f90d867c5f34e80\012arg axis none\012out bool - : 1\012case float64/3x4-axis0\012tol 0\012in x float64 3,4 : 3fe8bf271fd7f94c bff6f1b58c3f9326 bffcf2010d7f4074 3ffcb760e717f89c 3ff6e2bd876e0c70 3fd1ccfd6c0f53f8 3ffc710c0778a402 3fe477bd4995d664 bff572b815decb0c bfe48b4ddd232c9c 3ffef320d02a0aee 3f90d867c5f34e80\012arg axis int 0\012out bool 4 : 1 1 1 1\012case float64/3x4-axis1\012tol 0\012in x float64 3,4 : 3fe8bf271fd7f94c bff6f1b58c3f9326 bffcf2010d7f4074 3ffcb760e717f89c 3ff6e2bd876e0c70 3fd1ccfd6c0f53f8 3ffc710c0778a402 3fe477bd4995d664 bff572b815decb0c bfe48b4ddd232c9c 3ffef320d02a0aee 3f90d867c5f34e80\012arg axis int 1\012out bool 3 : 1 1 1\012case float64/3x4-axis-1\012tol 0\012in x float64 3,4 : 3fe8bf271fd7f94c bff6f1b58c3f9326 bffcf2010d7f4074 3ffcb760e717f89c 3ff6e2bd876e0c70 3fd1ccfd6c0f53f8 3ffc710c0778a402 3fe477bd4995d664 bff572b815decb0c bfe48b4ddd232c9c 3ffef320d02a0aee 3f90d867c5f34e80\012arg axis int -1\012out bool 3 : 1 1 1\012case float64/3x4-axis-2\012tol 0\012in x float64 3,4 : 3fe8bf271fd7f94c bff6f1b58c3f9326 bffcf2010d7f4074 3ffcb760e717f89c 3ff6e2bd876e0c70 3fd1ccfd6c0f53f8 3ffc710c0778a402 3fe477bd4995d664 bff572b815decb0c bfe48b4ddd232c9c 3ffef320d02a0aee 3f90d867c5f34e80\012arg axis int -2\012out bool 4 : 1 1 1 1\012case float64/3x4-axes0+1\012tol 0\012in x float64 3,4 : 3fe8bf271fd7f94c bff6f1b58c3f9326 bffcf2010d7f4074 3ffcb760e717f89c 3ff6e2bd876e0c70 3fd1ccfd6c0f53f8 3ffc710c0778a402 3fe477bd4995d664 bff572b815decb0c bfe48b4ddd232c9c 3ffef320d02a0aee 3f90d867c5f34e80\012arg axis ints 0,1\012out bool - : 1\012case float64/3x4-axes1+0\012tol 0\012in x float64 3,4 : 3fe8bf271fd7f94c bff6f1b58c3f9326 bffcf2010d7f4074 3ffcb760e717f89c 3ff6e2bd876e0c70 3fd1ccfd6c0f53f8 3ffc710c0778a402 3fe477bd4995d664 bff572b815decb0c bfe48b4ddd232c9c 3ffef320d02a0aee 3f90d867c5f34e80\012arg axis ints 1,0\012out bool - : 1\012case float64/2x3x4-all\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis none\012out bool - : 1\012case float64/2x3x4-axis0\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis int 0\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 1 1\012case float64/2x3x4-axis1\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis int 1\012out bool 2,4 : 1 1 1 1 1 1 1 1\012case float64/2x3x4-axis2\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis int 2\012out bool 2,3 : 1 1 1 1 1 1\012case float64/2x3x4-axes0+2\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis ints 0,2\012out bool 3 : 1 1 1\012case float64/2x3x4-axes1+2\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis ints 1,2\012out bool 2 : 1 1\012case float64/2x3x4-axes0+1\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis ints 0,1\012out bool 4 : 1 1 1 1\012case float64/2x3x4-axes0+1+2\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis ints 0,1,2\012out bool - : 1\012case float64/2x3x4-axes\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis ints -\012out bool 2,3,4 : 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1\012case float64/2x3x4-axis1-keepdims\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,4 : 1 1 1 1 1 1 1 1\012case float64/2x3x4-all-keepdims\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case float64/2x3x4-axes-keepdims\012tol 0\012in x float64 2,3,4 : bffaf69f9a558f02 3fe4165952e1ac7c 3fec73c20d55fd6c 3fda3639b876d9a0 3fb0125f2848fc60 3fe2efce93ea0ca4 3ffa7a9fe7e16c5c 3fd1bb11dd77ff70 bfaed195d9477a40 bfe58b6ff907f848 3ff81c97a22b9612 3fe53b014c323d00 bff8e5bffee3ee52 bff4d28dfd512a76 3fedc8991b0e77f4 3fefd1d003a7e8d8 bffc4697239277f2 3fd4e30b228ac0f0 3ffaa4112f919b92 bfe6202a0bf809d4 3ff6e657d7c106c4 3ff857f293acdfbc 3fe27c85912bdd48 bfff5e0ad76ffc3e\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,3,1 : 1 1 1\012case float64/3x1-all\012tol 0\012in x float64 3,1 : bfdda1a5f0b80008 3ffa444e476241de bffbdc447d569edc\012arg axis none\012out bool - : 1\012case float64/3x1-axis0\012tol 0\012in x float64 3,1 : bfdda1a5f0b80008 3ffa444e476241de bffbdc447d569edc\012arg axis int 0\012out bool 1 : 1\012case float64/3x1-axis1\012tol 0\012in x float64 3,1 : bfdda1a5f0b80008 3ffa444e476241de bffbdc447d569edc\012arg axis int 1\012out bool 3 : 1 1 1\012case float64/2x0x3-all\012tol 0\012in x float64 2,0,3 :\012arg axis none\012out bool - : 1\012case float64/2x0x3-axis0\012tol 0\012in x float64 2,0,3 :\012arg axis int 0\012out bool 0,3 :\012case float64/2x0x3-axis1\012tol 0\012in x float64 2,0,3 :\012arg axis int 1\012out bool 2,3 : 1 1 1 1 1 1\012case float64/2x0x3-axis2\012tol 0\012in x float64 2,0,3 :\012arg axis int 2\012out bool 2,0 :\012case float64/2x0x3-axis1-keepdims\012tol 0\012in x float64 2,0,3 :\012arg axis int 1\012arg keepdims bool 1\012out bool 2,1,3 : 1 1 1 1 1 1\012case float64/2x0x3-all-keepdims\012tol 0\012in x float64 2,0,3 :\012arg keepdims bool 1\012out bool 1,1,1 : 1\012case float64/2x0x3-axes-keepdims\012tol 0\012in x float64 2,0,3 :\012arg axis ints 0,2\012arg keepdims bool 1\012out bool 1,0,1 :\012case float64/scalar-all\012tol 0\012in x float64 - : bff056342e7c9954\012arg axis none\012out bool - : 1\012case complex128/3x4/axis-all\012tol 0\012in x complex128 3,4 : 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 8000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000\012arg axis none\012out bool - : 0\012case complex128/3x4/axis-axis0\012tol 0\012in x complex128 3,4 : 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 8000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000\012arg axis int 0\012out bool 4 : 0 0 1 0\012case complex128/3x4/axis-axis1\012tol 0\012in x complex128 3,4 : 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 8000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000\012arg axis int 1\012out bool 3 : 1 0 0\012case complex128/3x4/axis-axis-1\012tol 0\012in x complex128 3,4 : 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 8000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000\012arg axis int -1\012out bool 3 : 1 0 0\012case complex128/3x4/axis-axes0+1\012tol 0\012in x complex128 3,4 : 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 8000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000\012arg axis ints 0,1\012out bool - : 0\012case complex128/2x3x4/axis-all\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 8000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000\012arg axis none\012out bool - : 0\012case complex128/2x3x4/axis-axis0\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 8000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000\012arg axis int 0\012out bool 3,4 : 0 1 0 0 1 1 1 1 0 0 0 1\012case complex128/2x3x4/axis-axis1\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 8000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000\012arg axis int 1\012out bool 2,4 : 0 0 0 0 0 0 0 0\012case complex128/2x3x4/axis-axis2\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 8000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000\012arg axis int 2\012out bool 2,3 : 0 1 0 0 1 0\012case complex128/2x3x4/axis-axes0+2\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 8000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000\012arg axis ints 0,2\012out bool 3 : 0 1 0\012case complex128/2x3x4/axis-axes1+2\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 8000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000\012arg axis ints 1,2\012out bool 2 : 0 0\012case complex128/2x3x4/axis-axes0+1\012tol 0\012in x complex128 2,3,4 : 0000000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 8000000000000000 8000000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 bff0000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 0000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 8000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 bff0000000000000\012arg axis ints 0,1\012out bool 4 : 0 0 0 0\012case complex128/keepdims\012tol 0\012in x complex128 3,4 : bff7b17025bddcee bffe25d812503624 bffc98fefbda0cc0 3fff6ff8ba27a712 bff7f2f36fc20440 bffae05ea9b78eba bfd0f12aba160f68 bff90aa7ef16ac6a bfaf72a574ea4e40 3ff3d624ba3b84c8 bff0b7dd7af59c5e bfaf1dfd9df38340 3feed1c904e9c8a0 3feec73e97824e88 3ff22ca990758404 bff51ed5bb098570 3fd5fd9cf2943508 3ffcb2fa276e4d66 3fbf8fe5e9deccc0 bffe09db4ca3e4da bff2c54032d2b47e 3ff1aa569fb85cbe 3fe9c6e0da7a5aac 3ff5bb95139cc8e0\012arg axis int 0\012arg keepdims bool 1\012out bool 1,4 : 1 1 1 1\012case complex64/3x4/axis-all\012tol 0\012in x complex64 3,4 : bf800000 bf800000 00000000 3f800000 00000000 00000000 bf800000 00000000 80000000 80000000 00000000 3f800000 bf800000 00000000 3f800000 00000000 3f800000 3f800000 00000000 bf800000 80000000 bf800000 00000000 3f800000\012arg axis none\012out bool - : 0\012case complex64/3x4/axis-axis0\012tol 0\012in x complex64 3,4 : bf800000 bf800000 00000000 3f800000 00000000 00000000 bf800000 00000000 80000000 80000000 00000000 3f800000 bf800000 00000000 3f800000 00000000 3f800000 3f800000 00000000 bf800000 80000000 bf800000 00000000 3f800000\012arg axis int 0\012out bool 4 : 0 1 0 1\012case complex64/3x4/axis-axis1\012tol 0\012in x complex64 3,4 : bf800000 bf800000 00000000 3f800000 00000000 00000000 bf800000 00000000 80000000 80000000 00000000 3f800000 bf800000 00000000 3f800000 00000000 3f800000 3f800000 00000000 bf800000 80000000 bf800000 00000000 3f800000\012arg axis int 1\012out bool 3 : 0 0 1\012case complex64/3x4/axis-axis-1\012tol 0\012in x complex64 3,4 : bf800000 bf800000 00000000 3f800000 00000000 00000000 bf800000 00000000 80000000 80000000 00000000 3f800000 bf800000 00000000 3f800000 00000000 3f800000 3f800000 00000000 bf800000 80000000 bf800000 00000000 3f800000\012arg axis int -1\012out bool 3 : 0 0 1\012case complex64/3x4/axis-axes0+1\012tol 0\012in x complex64 3,4 : bf800000 bf800000 00000000 3f800000 00000000 00000000 bf800000 00000000 80000000 80000000 00000000 3f800000 bf800000 00000000 3f800000 00000000 3f800000 3f800000 00000000 bf800000 80000000 bf800000 00000000 3f800000\012arg axis ints 0,1\012out bool - : 0\012case complex64/2x3x4/axis-all\012tol 0\012in x complex64 2,3,4 : 00000000 80000000 00000000 3f800000 3f800000 bf800000 bf800000 80000000 80000000 3f800000 bf800000 80000000 80000000 80000000 bf800000 80000000 bf800000 00000000 00000000 80000000 00000000 80000000 00000000 bf800000 3f800000 00000000 00000000 80000000 00000000 bf800000 80000000 3f800000 bf800000 80000000 00000000 bf800000 3f800000 00000000 00000000 3f800000 80000000 3f800000 00000000 00000000 80000000 00000000 3f800000 80000000\012arg axis none\012out bool - : 0\012case complex64/2x3x4/axis-axis0\012tol 0\012in x complex64 2,3,4 : 00000000 80000000 00000000 3f800000 3f800000 bf800000 bf800000 80000000 80000000 3f800000 bf800000 80000000 80000000 80000000 bf800000 80000000 bf800000 00000000 00000000 80000000 00000000 80000000 00000000 bf800000 3f800000 00000000 00000000 80000000 00000000 bf800000 80000000 3f800000 bf800000 80000000 00000000 bf800000 3f800000 00000000 00000000 3f800000 80000000 3f800000 00000000 00000000 80000000 00000000 3f800000 80000000\012arg axis int 0\012out bool 3,4 : 0 0 1 1 1 1 0 1 1 0 0 1\012case complex64/2x3x4/axis-axis1\012tol 0\012in x complex64 2,3,4 : 00000000 80000000 00000000 3f800000 3f800000 bf800000 bf800000 80000000 80000000 3f800000 bf800000 80000000 80000000 80000000 bf800000 80000000 bf800000 00000000 00000000 80000000 00000000 80000000 00000000 bf800000 3f800000 00000000 00000000 80000000 00000000 bf800000 80000000 3f800000 bf800000 80000000 00000000 bf800000 3f800000 00000000 00000000 3f800000 80000000 3f800000 00000000 00000000 80000000 00000000 3f800000 80000000\012arg axis int 1\012out bool 2,4 : 0 0 0 1 1 0 0 1\012case complex64/2x3x4/axis-axis2\012tol 0\012in x complex64 2,3,4 : 00000000 80000000 00000000 3f800000 3f800000 bf800000 bf800000 80000000 80000000 3f800000 bf800000 80000000 80000000 80000000 bf800000 80000000 bf800000 00000000 00000000 80000000 00000000 80000000 00000000 bf800000 3f800000 00000000 00000000 80000000 00000000 bf800000 80000000 3f800000 bf800000 80000000 00000000 bf800000 3f800000 00000000 00000000 3f800000 80000000 3f800000 00000000 00000000 80000000 00000000 3f800000 80000000\012arg axis int 2\012out bool 2,3 : 0 0 0 0 1 0\012case complex64/2x3x4/axis-axes0+2\012tol 0\012in x complex64 2,3,4 : 00000000 80000000 00000000 3f800000 3f800000 bf800000 bf800000 80000000 80000000 3f800000 bf800000 80000000 80000000 80000000 bf800000 80000000 bf800000 00000000 00000000 80000000 00000000 80000000 00000000 bf800000 3f800000 00000000 00000000 80000000 00000000 bf800000 80000000 3f800000 bf800000 80000000 00000000 bf800000 3f800000 00000000 00000000 3f800000 80000000 3f800000 00000000 00000000 80000000 00000000 3f800000 80000000\012arg axis ints 0,2\012out bool 3 : 0 0 0\012case complex64/2x3x4/axis-axes1+2\012tol 0\012in x complex64 2,3,4 : 00000000 80000000 00000000 3f800000 3f800000 bf800000 bf800000 80000000 80000000 3f800000 bf800000 80000000 80000000 80000000 bf800000 80000000 bf800000 00000000 00000000 80000000 00000000 80000000 00000000 bf800000 3f800000 00000000 00000000 80000000 00000000 bf800000 80000000 3f800000 bf800000 80000000 00000000 bf800000 3f800000 00000000 00000000 3f800000 80000000 3f800000 00000000 00000000 80000000 00000000 3f800000 80000000\012arg axis ints 1,2\012out bool 2 : 0 0\012case complex64/2x3x4/axis-axes0+1\012tol 0\012in x complex64 2,3,4 : 00000000 80000000 00000000 3f800000 3f800000 bf800000 bf800000 80000000 80000000 3f800000 bf800000 80000000 80000000 80000000 bf800000 80000000 bf800000 00000000 00000000 80000000 00000000 80000000 00000000 bf800000 3f800000 00000000 00000000 80000000 00000000 bf800000 80000000 3f800000 bf800000 80000000 00000000 bf800000 3f800000 00000000 00000000 3f800000 80000000 3f800000 00000000 00000000 80000000 00000000 3f800000 80000000\012arg axis ints 0,1\012out bool 4 : 0 0 0 1\012case complex64/keepdims\012tol 0\012in x complex64 3,4 : 3f8720a8 3f0b6d07 3f3b0a7d 3faade9a 3febabb1 bfdca202 bfb4fb75 3fcbfef2 3fa98139 3f50e9ae be2b6d53 bf9c7fee bf5eab83 bfe77f08 bf9fea47 3e873597 3f207157 bf50530c 3ff19112 bf46f515 3ffb1644 bfaac437 3f505b92 3faffd43\012arg axis int 0\012arg keepdims bool 1\012out bool 1,4 : 1 1 1 1\012"}
;
string_0_sysvq0asl const allCases_0_all4iqzt11 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I8741170718891885314_all4iqzt11)}
;
