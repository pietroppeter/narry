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
LongString_0_sysvq0asl const strlit_0_I7200031357560603144_argvjc5qw1 = {
  .fullLen_0 = IL64(61401), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function argmin\012case bool/n1\012tol 0\012in x bool 1 : 0\012out int64 - : 0\012case bool/n2\012tol 0\012in x bool 2 : 1 1\012out int64 - : 0\012case bool/n9\012tol 0\012in x bool 9 : 0 1 0 0 0 0 0 0 1\012out int64 - : 0\012case bool/n100\012tol 0\012in x bool 100 : 0 1 1 0 1 0 0 1 0 1 0 1 1 1 0 1 0 0 0 0 0 0 0 1 0 1 1 0 1 1 0 1 1 1 0 1 1 0 1 0 1 0 1 1 1 1 0 0 0 0 1 1 0 0 0 0 0 0 0 1 1 1 1 1 0 1 1 1 1 1 1 1 1 0 1 0 0 0 1 0 0 0 1 1 1 0 0 0 1 0 1 1 0 0 0 1 0 1 0 0\012out int64 - : 0\012case bool/special\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012out int64 - : 1\012case bool/all-equal\012tol 0\012in x bool 5 : 1 1 1 1 1\012out int64 - : 0\012case bool/3x4-all\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 0 1 1 0\012arg axis none\012out int64 - : 0\012case bool/3x4-axis0\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 0 1 1 0\012arg axis int 0\012out int64 4 : 0 0 0 0\012case bool/3x4-axis1\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 0 1 1 0\012arg axis int 1\012out int64 3 : 0 1 0\012case bool/3x4-axis-1\012tol 0\012in x bool 3,4 : 0 0 0 0 1 0 0 0 0 1 1 0\012arg axis int -1\012out int64 3 : 0 1 0\012case bool/2x3x4-all\012tol 0\012in x bool 2,3,4 : 0 1 1 0 0 0 1 0 0 1 0 1 0 0 0 0 0 1 1 0 0 0 1 0\012arg axis none\012out int64 - : 0\012case bool/2x3x4-axis0\012tol 0\012in x bool 2,3,4 : 0 1 1 0 0 0 1 0 0 1 0 1 0 0 0 0 0 1 1 0 0 0 1 0\012arg axis int 0\012out int64 3,4 : 0 1 1 0 0 0 0 0 0 1 0 1\012case bool/2x3x4-axis1\012tol 0\012in x bool 2,3,4 : 0 1 1 0 0 0 1 0 0 1 0 1 0 0 0 0 0 1 1 0 0 0 1 0\012arg axis int 1\012out int64 2,4 : 0 1 2 0 0 0 0 0\012case bool/2x3x4-axis2\012tol 0\012in x bool 2,3,4 : 0 1 1 0 0 0 1 0 0 1 0 1 0 0 0 0 0 1 1 0 0 0 1 0\012arg axis int 2\012out int64 2,3 : 0 0 0 0 0 0\012case bool/3x1-all\012tol 0\012in x bool 3,1 : 1 0 0\012arg axis none\012out int64 - : 1\012case bool/3x1-axis0\012tol 0\012in x bool 3,1 : 1 0 0\012arg axis int 0\012out int64 1 : 1\012case bool/3x1-axis1\012tol 0\012in x bool 3,1 : 1 0 0\012arg axis int 1\012out int64 3 : 0 0 0\012case bool/2x0x3-axis0\012tol 0\012in x bool 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case bool/2x0x3-axis2\012tol 0\012in x bool 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case bool/scalar-all\012tol 0\012in x bool - : 0\012arg axis none\012out int64 - : 0\012case bool/2x3x4-axis1-keepdims\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 0 0 0 0 1 2 1\012case bool/2x3x4-all-keepdims\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case bool/2x3x4-whole-all\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg view str whole\012arg axis none\012out int64 - : 0\012case bool/2x3x4-whole-axis0\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 1 0 0 0 0 1 0\012case bool/2x3x4-reversed-all\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg view str reversed\012arg axis none\012out int64 - : 0\012case bool/2x3x4-reversed-axis0\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 1 1 0 0 0 0 0 0 0 0\012case bool/2x3x4-every-second-all\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg view str every-second\012arg axis none\012out int64 - : 0\012case bool/2x3x4-every-second-axis0\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case bool/2x3x4-transposed-all\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg view str transposed\012arg axis none\012out int64 - : 0\012case bool/2x3x4-transposed-axis0\012tol 0\012in x bool 2,3,4 : 0 0 0 0 0 1 1 0 1 0 1 0 0 1 1 1 0 0 1 0 1 0 0 0\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 0 0 0 1 1\012case int8/n1\012tol 0\012in x int8 1 : 127\012out int64 - : 0\012case int8/n2\012tol 0\012in x int8 2 : 127 -128\012out int64 - : 1\012case int8/n9\012tol 0\012in x int8 9 : 127 -128 -13 -1 66 -82 0 45 -57\012out int64 - : 1\012case int8/n100\012tol 0\012in x int8 100 : 127 -128 59 -94 -76 -89 7 -39 -98 -81 89 13 -19 32 -72 17 -28 95 61 -90 14 90 8 -1 80 -27 72 -52 5 -6 23 -93 75 -95 -25 -44 29 47 -40 44 -37 100 20 -68 83 59 87 -11 -34 -71 -95 53 24 2 29 95 72 -30 -57 -65 3 53 -69 60 25 10 -20 -38 -77 60 -20 -45 -28 -46 26 100 -62 -1 -14 82 -84 -29 -83 4 63 14 -97 18 30 41 72 -67 -64 -61 -81 62 21 56 -48 11\012out int64 - : 1\012case int8/special\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012out int64 - : 5\012case int8/all-equal\012tol 0\012in x int8 5 : 1 1 1 1 1\012out int64 - : 0\012case int8/3x4-all\012tol 0\012in x int8 3,4 : 127 -128 -17 68 8 15 95 16 -42 19 41 -36\012arg axis none\012out int64 - : 1\012case int8/3x4-axis0\012tol 0\012in x int8 3,4 : 127 -128 -17 68 8 15 95 16 -42 19 41 -36\012arg axis int 0\012out int64 4 : 2 0 0 2\012case int8/3x4-axis1\012tol 0\012in x int8 3,4 : 127 -128 -17 68 8 15 95 16 -42 19 41 -36\012arg axis int 1\012out int64 3 : 1 0 0\012case int8/3x4-axis-1\012tol 0\012in x int8 3,4 : 127 -128 -17 68 8 15 95 16 -42 19 41 -36\012arg axis int -1\012out int64 3 : 1 0 0\012case int8/2x3x4-all\012tol 0\012in x int8 2,3,4 : 127 -128 98 -52 -89 57 -57 -46 -13 6 -92 85 57 16 75 10 94 -60 83 58 54 -17 -72 -49\012arg axis none\012out int64 - : 1\012case int8/2x3x4-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 98 -52 -89 57 -57 -46 -13 6 -92 85 57 16 75 10 94 -60 83 58 54 -17 -72 -49\012arg axis int 0\012out int64 3,4 : 1 0 1 0 0 1 0 0 0 1 0 1\012case int8/2x3x4-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 98 -52 -89 57 -57 -46 -13 6 -92 85 57 16 75 10 94 -60 83 58 54 -17 -72 -49\012arg axis int 1\012out int64 2,4 : 1 0 2 0 2 1 2 2\012case int8/2x3x4-axis2\012tol 0\012in x int8 2,3,4 : 127 -128 98 -52 -89 57 -57 -46 -13 6 -92 85 57 16 75 10 94 -60 83 58 54 -17 -72 -49\012arg axis int 2\012out int64 2,3 : 1 0 2 3 1 2\012case int8/3x1-all\012tol 0\012in x int8 3,1 : 127 -128 46\012arg axis none\012out int64 - : 1\012case int8/3x1-axis0\012tol 0\012in x int8 3,1 : 127 -128 46\012arg axis int 0\012out int64 1 : 1\012case int8/3x1-axis1\012tol 0\012in x int8 3,1 : 127 -128 46\012arg axis int 1\012out int64 3 : 0 0 0\012case int8/2x0x3-axis0\012tol 0\012in x int8 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case int8/2x0x3-axis2\012tol 0\012in x int8 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case int8/scalar-all\012tol 0\012in x int8 - : 127\012arg axis none\012out int64 - : 0\012case int8/2x3x4-axis1-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 1 0 1 0 2 0 2 1\012case int8/2x3x4-all-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg keepdims bool 1\012out int64 1,1,1 : 1\012case int8/2x3x4-whole-all\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg view str whole\012arg axis none\012out int64 - : 1\012case int8/2x3x4-whole-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 0 0 0 0 1 0 1 1 0 1 1\012case int8/2x3x4-reversed-all\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg view str reversed\012arg axis none\012out int64 - : 13\012case int8/2x3x4-reversed-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 1 1 1 0 1 0 0 1 0 0\012case int8/2x3x4-every-second-all\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg view str every-second\012arg axis none\012out int64 - : 1\012case int8/2x3x4-every-second-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int8/2x3x4-transposed-all\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg view str transposed\012arg axis none\012out int64 - : 6\012case int8/2x3x4-transposed-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 -41 -88 12 69 -78 39 40 55 -71 30 82 -23 90 69 63 -20 -2 -85 -74 58 -91 -79\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 1 1 2 3 2 2\012case int16/n1\012tol 0\012in x int16 1 : 32767\012out int64 - : 0\012case int16/n2\012tol 0\012in x int16 2 : 32767 -32768\012out int64 - : 1\012case int16/n9\012tol 0\012in x int16 9 : 32767 -32768 -96 -43 -67 63 -53 -23 3\012out int64 - : 1\012case int16/n100\012tol 0\012in x int16 100 : 32767 -32768 -10 45 -99 19 -72 -9 25 2 -35 21 -8 84 -13 -28 -97 -28 -93 -85 62 52 -24 -16 -86 -2 -74 80 18 56 35 -3 -59 -95 -4 61 85 -12 -70 -21 94 -86 -48 -77 50 -88 -29 100 33 77 -93 96 -92 -43 67 -64 -72 40 5 99 -28 68 -86 -76 -12 19 -99 -65 49 95 48 19 60 87 -90 -31 -74 -58 -10 31 -16 16 35 -35 -63 -72 -65 61 -35 85 -83 -69 -97 14 -93 -51 50 72 -47 88\012out int64 - : 1\012case int16/special\012tol 0\012in x int16 12 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3\012out int64 - : 5\012case int16/all-equal\012tol 0\012in x int16 5 : 1 1 1 1 1\012out int64 - : 0\012case int16/3x4-all\012tol 0\012in x int16 3,4 : 32767 -32768 56 4 -15 84 36 51 -51 -40 7 2\012arg axis none\012out int64 - : 1\012case int16/3x4-axis0\012tol 0\012in x int16 3,4 : 32767 -32768 56 4 -15 84 36 51 -51 -40 7 2\012arg axis int 0\012out int64 4 : 2 0 2 2\012case int16/3x4-axis1\012tol 0\012in x int16 3,4 : 32767 -32768 56 4 -15 84 36 51 -51 -40 7 2\012arg axis int 1\012out int64 3 : 1 0 0\012case int16/3x4-axis-1\012tol 0\012in x int16 3,4 : 32767 -32768 56 4 -15 84 36 51 -51 -40 7 2\012arg axis int -1\012out int64 3 : 1 0 0\012case int16/2x3x4-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 14 49 20 -75 5 3 -52 -86 -66 69 29 -25 -77 -92 83 -89 -32 -45 -55 -50 86 2\012arg axis none\012out int64 - : 1\012case int16/2x3x4-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 14 49 20 -75 5 3 -52 -86 -66 69 29 -25 -77 -92 83 -89 -32 -45 -55 -50 86 2\012arg axis int 0\012out int64 3,4 : 1 0 1 1 0 1 1 1 1 0 0 1\012case int16/2x3x4-axis1\012tol 0\012in x int16 2,3,4 : 32767 -32768 14 49 20 -75 5 3 -52 -86 -66 69 29 -25 -77 -92 83 -89 -32 -45 -55 -50 86 2\012arg axis int 1\012out int64 2,4 : 2 0 2 1 2 1 0 0\012case int16/2x3x4-axis2\012tol 0\012in x int16 2,3,4 : 32767 -32768 14 49 20 -75 5 3 -52 -86 -66 69 29 -25 -77 -92 83 -89 -32 -45 -55 -50 86 2\012arg axis int 2\012out int64 2,3 : 1 1 1 3 1 0\012case int16/3x1-all\012tol 0\012in x int16 3,1 : 32767 -32768 19\012arg axis none\012out int64 - : 1\012case int16/3x1-axis0\012tol 0\012in x int16 3,1 : 32767 -32768 19\012arg axis int 0\012out int64 1 : 1\012case int16/3x1-axis1\012tol 0\012in x int16 3,1 : 32767 -32768 19\012arg axis int 1\012out int64 3 : 0 0 0\012case int16/2x0x3-axis0\012tol 0\012in x int16 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case int16/2x0x3-axis2\012tol 0\012in x int16 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case int16/scalar-all\012tol 0\012in x int16 - : 32767\012arg axis none\012out int64 - : 0\012case int16/2x3x4-axis1-keepdims\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 2 0 2 2 0 0 2 1\012case int16/2x3x4-all-keepdims\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg keepdims bool 1\012out int64 1,1,1 : 1\012case int16/2x3x4-whole-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg view str whole\012arg axis none\012out int64 - : 1\012case int16/2x3x4-whole-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 0 1 0 1 0 0 0 1 0 1 0\012case int16/2x3x4-reversed-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg view str reversed\012arg axis none\012out int64 - : 13\012case int16/2x3x4-reversed-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 0 1 0 1 1 1 0 1 0 1\012case int16/2x3x4-every-second-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg view str every-second\012arg axis none\012out int64 - : 1\012case int16/2x3x4-every-second-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int16/2x3x4-transposed-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg view str transposed\012arg axis none\012out int64 - : 6\012case int16/2x3x4-transposed-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 68 -45 69 -64 55 -51 -29 -64 -2 -89 -74 -99 47 -32 65 23 70 -38 -62 62 -70 43\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 1 1 1 3 3 2\012case int32/n1\012tol 0\012in x int32 1 : 2147483647\012out int64 - : 0\012case int32/n2\012tol 0\012in x int32 2 : 2147483647 -2147483648\012out int64 - : 1\012case int32/n9\012tol 0\012in x int32 9 : 2147483647 -2147483648 -78 -68 -8 -63 39 69 -94\012out int64 - : 1\012case int32/n100\012tol 0\012in x int32 100 : 2147483647 -2147483648 39 -24 5 27 8 -13 91 20 65 -51 -44 23 92 -25 15 -62 26 -4 0 -86 39 -98 -78 42 100 19 34 64 -28 -89 30 46 43 63 44 -74 21 68 -26 36 -88 26 70 -93 -99 -73 -98 -39 57 96 26 62 -15 56 -15 63 9 42 93 -99 65 8 -81 -63 -96 6 65 -13 -24 76 44 -84 -49 24 -27 -89 33 -70 -16 93 -26 -90 -24 -33 22 -20 37 -75 -62 -10 -43 76 -58 -24 -61 -4 69 82\012out int64 - : 1\012case int32/special\012tol 0\012in x int32 12 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3\012out int64 - : 5\012case int32/all-equal\012tol 0\012in x int32 5 : 1 1 1 1 1\012out int64 - : 0\012case int32/3x4-all\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 51 -13 45 -73 25 3 -17 -58 73 26\012arg axis none\012out int64 - : 1\012case int32/3x4-axis0\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 51 -13 45 -73 25 3 -17 -58 73 26\012arg axis int 0\012out int64 4 : 2 0 1 0\012case int32/3x4-axis1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 51 -13 45 -73 25 3 -17 -58 73 26\012arg axis int 1\012out int64 3 : 1 1 1\012case int32/3x4-axis-1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 51 -13 45 -73 25 3 -17 -58 73 26\012arg axis int -1\012out int64 3 : 1 1 1\012case int32/2x3x4-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 72 93 0 -74 86 82 -24 -93 78 11 36 43 -35 84 66 -99 29 75 -93 -83 -57 -84\012arg axis none\012out int64 - : 1\012case int32/2x3x4-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 72 93 0 -74 86 82 -24 -93 78 11 36 43 -35 84 66 -99 29 75 -93 -83 -57 -84\012arg axis int 0\012out int64 3,4 : 1 0 1 1 0 1 1 1 1 0 1 1\012case int32/2x3x4-axis1\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 72 93 0 -74 86 82 -24 -93 78 11 36 43 -35 84 66 -99 29 75 -93 -83 -57 -84\012arg axis int 1\012out int64 2,4 : 2 0 0 2 2 1 2 2\012case int32/2x3x4-axis2\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 72 93 0 -74 86 82 -24 -93 78 11 36 43 -35 84 66 -99 29 75 -93 -83 -57 -84\012arg axis int 2\012out int64 2,3 : 1 1 1 2 1 0\012case int32/3x1-all\012tol 0\012in x int32 3,1 : 2147483647 -2147483648 -55\012arg axis none\012out int64 - : 1\012case int32/3x1-axis0\012tol 0\012in x int32 3,1 : 2147483647 -2147483648 -55\012arg axis int 0\012out int64 1 : 1\012case int32/3x1-axis1\012tol 0\012in x int32 3,1 : 2147483647 -2147483648 -55\012arg axis int 1\012out int64 3 : 0 0 0\012case int32/2x0x3-axis0\012tol 0\012in x int32 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case int32/2x0x3-axis2\012tol 0\012in x int32 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case int32/scalar-all\012tol 0\012in x int32 - : 2147483647\012arg axis none\012out int64 - : 0\012case int32/2x3x4-axis1-keepdims\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 1 0 1 2 0 1 2 2\012case int32/2x3x4-all-keepdims\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg keepdims bool 1\012out int64 1,1,1 : 1\012case int32/2x3x4-whole-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg view str whole\012arg axis none\012out int64 - : 1\012case int32/2x3x4-whole-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 0 1 1 0 1 0 1 0 0 1 1\012case int32/2x3x4-reversed-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg view str reversed\012arg axis none\012out int64 - : 13\012case int32/2x3x4-reversed-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 0 0 1 0 1 0 1 1 0 0\012case int32/2x3x4-every-second-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg view str every-second\012arg axis none\012out int64 - : 1\012case int32/2x3x4-every-second-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int32/2x3x4-transposed-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg view str transposed\012arg axis none\012out int64 - : 6\012case int32/2x3x4-transposed-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 41 6 -6 -80 -46 65 44 -29 44 -59 -17 -88 -28 -4 49 -92 45 57 80 16 -72 -77\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 1 1 1 1 3 3\012case int64/n1\012tol 0\012in x int64 1 : 9223372036854775807\012out int64 - : 0\012case int64/n2\012tol 0\012in x int64 2 : 9223372036854775807 -9223372036854775808\012out int64 - : 1\012case int64/n9\012tol 0\012in x int64 9 : 9223372036854775807 -9223372036854775808 30 -1 -6 -9 -8 -15 36\012out int64 - : 1\012case int64/n100\012tol 0\012in x int64 100 : 9223372036854775807 -9223372036854775808 -18 -78 -35 -42 53 46 -60 -11 4 -13 73 -11 31 22 48 4 90 -75 -13 -33 -68 50 -34 64 3 89 -40 -14 -43 56 -55 -4 -55 63 51 -93 27 30 -68 -72 -30 85 -87 26 71 -8 -24 81 -62 -7 78 -22 57 -57 -66 -59 87 -62 58 -100 93 24 47 -20 -40 -89 33 -92 -62 67 -67 -90 -52 21 -36 82 98 -89 29 91 84 -29 90 2 51 -76 -1 -73 39 -47 89 0 44 70 -39 -27 99 -51\012out int64 - : 1\012case int64/special\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012out int64 - : 5\012case int64/all-equal\012tol 0\012in x int64 5 : 1 1 1 1 1\012out int64 - : 0\012case int64/3x4-all\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 68 54 56 87 -68 27 75 -2 49 -64\012arg axis none\012out int64 - : 1\012case int64/3x4-axis0\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 68 54 56 87 -68 27 75 -2 49 -64\012arg axis int 0\012out int64 4 : 1 0 1 2\012case int64/3x4-axis1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 68 54 56 87 -68 27 75 -2 49 -64\012arg axis int 1\012out int64 3 : 1 2 3\012case int64/3x4-axis-1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 68 54 56 87 -68 27 75 -2 49 -64\012arg axis int -1\012out int64 3 : 1 2 3\012case int64/2x3x4-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 70 -99 86 -9 -89 65 98 6 39 -37 75 43 19 83 8 83 3 -71 86 -6 75 44\012arg axis none\012out int64 - : 1\012case int64/2x3x4-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 70 -99 86 -9 -89 65 98 6 39 -37 75 43 19 83 8 83 3 -71 86 -6 75 44\012arg axis int 0\012out int64 3,4 : 1 0 1 0 1 0 0 1 1 1 0 0\012case int64/2x3x4-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 70 -99 86 -9 -89 65 98 6 39 -37 75 43 19 83 8 83 3 -71 86 -6 75 44\012arg axis int 1\012out int64 2,4 : 1 0 1 0 1 2 1 1\012case int64/2x3x4-axis2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 70 -99 86 -9 -89 65 98 6 39 -37 75 43 19 83 8 83 3 -71 86 -6 75 44\012arg axis int 2\012out int64 2,3 : 1 2 3 2 3 1\012case int64/3x1-all\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 3\012arg axis none\012out int64 - : 1\012case int64/3x1-axis0\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 3\012arg axis int 0\012out int64 1 : 1\012case int64/3x1-axis1\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 3\012arg axis int 1\012out int64 3 : 0 0 0\012case int64/2x0x3-axis0\012tol 0\012in x int64 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case int64/2x0x3-axis2\012tol 0\012in x int64 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case int64/scalar-all\012tol 0\012in x int64 - : 9223372036854775807\012arg axis none\012out int64 - : 0\012case int64/2x3x4-axis1-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 1 0 0 0 0 2 1 1\012case int64/2x3x4-all-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg keepdims bool 1\012out int64 1,1,1 : 1\012case int64/2x3x4-whole-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg view str whole\012arg axis none\012out int64 - : 1\012case int64/2x3x4-whole-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 0 1 0 0 0 1 1 1 1 0 0\012case int64/2x3x4-reversed-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg view str reversed\012arg axis none\012out int64 - : 13\012case int64/2x3x4-reversed-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 0 1 1 1 0 0 0 0 1 1\012case int64/2x3x4-every-second-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg view str every-second\012arg axis none\012out int64 - : 1\012case int64/2x3x4-every-second-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int64/2x3x4-transposed-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg view str transposed\012arg axis none\012out int64 - : 6\012case int64/2x3x4-transposed-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -28 -98 -28 -3 -17 62 63 -26 22 -61 15 34 -54 12 17 63 -83 -28 62 -62 46 69\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 1 2 0 2 3 1\012case uint8/n1\012tol 0\012in x uint8 1 : 255\012out int64 - : 0\012case uint8/n2\012tol 0\012in x uint8 2 : 255 0\012out int64 - : 1\012case uint8/n9\012tol 0\012in x uint8 9 : 255 0 24 12 20 24 25 2 38\012out int64 - : 1\012case uint8/n100\012tol 0\012in x uint8 100 : 255 0 18 43 44 11 45 9 54 22 5 65 27 33 63 35 32 88 65 40 66 58 14 41 45 80 59 73 78 14 6 78 21 72 59 25 61 56 20 58 83 91 80 1 46 57 36 59 28 94 75 7 85 77 79 7 11 56 17 1 86 98 17 1 35 17 65 27 76 69 44 17 91 57 31 25 52 23 48 51 0 41 10 84 47 4 87 83 1 41 1 24 42 15 94 95 20 59 51 71\012out int64 - : 1\012case uint8/special\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012out int64 - : 1\012case uint8/all-equal\012tol 0\012in x uint8 5 : 1 1 1 1 1\012out int64 - : 0\012case uint8/3x4-all\012tol 0\012in x uint8 3,4 : 255 0 29 65 4 20 96 81 17 81 36 53\012arg axis none\012out int64 - : 1\012case uint8/3x4-axis0\012tol 0\012in x uint8 3,4 : 255 0 29 65 4 20 96 81 17 81 36 53\012arg axis int 0\012out int64 4 : 1 0 0 2\012case uint8/3x4-axis1\012tol 0\012in x uint8 3,4 : 255 0 29 65 4 20 96 81 17 81 36 53\012arg axis int 1\012out int64 3 : 1 0 0\012case uint8/3x4-axis-1\012tol 0\012in x uint8 3,4 : 255 0 29 65 4 20 96 81 17 81 36 53\012arg axis int -1\012out int64 3 : 1 0 0\012case uint8/2x3x4-all\012tol 0\012in x uint8 2,3,4 : 255 0 2 56 39 35 6 55 64 28 18 75 78 53 46 87 18 14 0 36 55 71 25 65\012arg axis none\012out int64 - : 1\012case uint8/2x3x4-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 2 56 39 35 6 55 64 28 18 75 78 53 46 87 18 14 0 36 55 71 25 65\012arg axis int 0\012out int64 3,4 : 1 0 0 0 1 1 1 1 1 0 0 1\012case uint8/2x3x4-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 2 56 39 35 6 55 64 28 18 75 78 53 46 87 18 14 0 36 55 71 25 65\012arg axis int 1\012out int64 2,4 : 1 0 0 1 1 1 1 1\012case uint8/2x3x4-axis2\012tol 0\012in x uint8 2,3,4 : 255 0 2 56 39 35 6 55 64 28 18 75 78 53 46 87 18 14 0 36 55 71 25 65\012arg axis int 2\012out int64 2,3 : 1 2 2 2 2 2\012case uint8/3x1-all\012tol 0\012in x uint8 3,1 : 255 0 11\012arg axis none\012out int64 - : 1\012case uint8/3x1-axis0\012tol 0\012in x uint8 3,1 : 255 0 11\012arg axis int 0\012out int64 1 : 1\012case uint8/3x1-axis1\012tol 0\012in x uint8 3,1 : 255 0 11\012arg axis int 1\012out int64 3 : 0 0 0\012case uint8/2x0x3-axis0\012tol 0\012in x uint8 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case uint8/2x0x3-axis2\012tol 0\012in x uint8 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case uint8/scalar-all\012tol 0\012in x uint8 - : 255\012arg axis none\012out int64 - : 0\012case uint8/2x3x4-axis1-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 2 0 0 1 0 1 1 1\012case uint8/2x3x4-all-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg keepdims bool 1\012out int64 1,1,1 : 1\012case uint8/2x3x4-whole-all\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg view str whole\012arg axis none\012out int64 - : 1\012case uint8/2x3x4-whole-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 0 0 1 0 1 0 1 0 0 1 0\012case uint8/2x3x4-reversed-all\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg view str reversed\012arg axis none\012out int64 - : 13\012case uint8/2x3x4-reversed-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 1 0 1 0 1 0 1 1 0 1\012case uint8/2x3x4-every-second-all\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg view str every-second\012arg axis none\012out int64 - : 1\012case uint8/2x3x4-every-second-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint8/2x3x4-transposed-all\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg view str transposed\012arg axis none\012out int64 - : 6\012case uint8/2x3x4-transposed-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 12 63 13 54 22 31 4 7 44 51 6 85 51 30 44 47 25 27 22 79 32 80\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 1 0 0 2 0 0\012case uint16/n1\012tol 0\012in x uint16 1 : 65535\012out int64 - : 0\012case uint16/n2\012tol 0\012in x uint16 2 : 65535 0\012out int64 - : 1\012case uint16/n9\012tol 0\012in x uint16 9 : 65535 0 78 23 41 6 2 88 95\012out int64 - : 1\012case uint16/n100\012tol 0\012in x uint16 100 : 65535 0 67 91 93 94 69 53 78 3 61 57 56 67 29 34 67 52 8 94 13 62 41 90 22 10 94 17 33 52 53 81 22 12 36 15 69 100 77 68 71 39 86 49 14 99 43 71 30 77 23 64 16 4 65 22 4 88 74 93 52 9 81 99 99 88 52 56 46 88 86 26 49 11 23 79 82 19 15 4 37 57 31 88 69 4 87 82 99 88 34 76 3 41 95 14 31 28 90 24\012out int64 - : 1\012case uint16/special\012tol 0\012in x uint16 12 : 3 0 65535 1 3 0 0 2 65535 1 2 3\012out int64 - : 1\012case uint16/all-equal\012tol 0\012in x uint16 5 : 1 1 1 1 1\012out int64 - : 0\012case uint16/3x4-all\012tol 0\012in x uint16 3,4 : 65535 0 1 40 66 86 14 95 62 46 44 47\012arg axis none\012out int64 - : 1\012case uint16/3x4-axis0\012tol 0\012in x uint16 3,4 : 65535 0 1 40 66 86 14 95 62 46 44 47\012arg axis int 0\012out int64 4 : 2 0 0 0\012case uint16/3x4-axis1\012tol 0\012in x uint16 3,4 : 65535 0 1 40 66 86 14 95 62 46 44 47\012arg axis int 1\012out int64 3 : 1 2 2\012case uint16/3x4-axis-1\012tol 0\012in x uint16 3,4 : 65535 0 1 40 66 86 14 95 62 46 44 47\012arg axis int -1\012out int64 3 : 1 2 2\012case uint16/2x3x4-all\012tol 0\012in x uint16 2,3,4 : 65535 0 55 90 84 97 96 85 63 57 6 69 69 98 48 7 59 39 57 60 51 75 32 19\012arg axis none\012out int64 - : 1\012case uint16/2x3x4-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 55 90 84 97 96 85 63 57 6 69 69 98 48 7 59 39 57 60 51 75 32 19\012arg axis int 0\012out int64 3,4 : 1 0 1 1 1 1 1 1 1 0 0 1\012case uint16/2x3x4-axis1\012tol 0\012in x uint16 2,3,4 : 65535 0 55 90 84 97 96 85 63 57 6 69 69 98 48 7 59 39 57 60 51 75 32 19\012arg axis int 1\012out int64 2,4 : 2 0 2 2 2 1 2 0\012case uint16/2x3x4-axis2\012tol 0\012in x uint16 2,3,4 : 65535 0 55 90 84 97 96 85 63 57 6 69 69 98 48 7 59 39 57 60 51 75 32 19\012arg axis int 2\012out int64 2,3 : 1 0 2 3 1 3\012case uint16/3x1-all\012tol 0\012in x uint16 3,1 : 65535 0 99\012arg axis none\012out int64 - : 1\012case uint16/3x1-axis0\012tol 0\012in x uint16 3,1 : 65535 0 99\012arg axis int 0\012out int64 1 : 1\012case uint16/3x1-axis1\012tol 0\012in x uint16 3,1 : 65535 0 99\012arg axis int 1\012out int64 3 : 0 0 0\012case uint16/2x0x3-axis0\012tol 0\012in x uint16 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case uint16/2x0x3-axis2\012tol 0\012in x uint16 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case uint16/scalar-all\012tol 0\012in x uint16 - : 65535\012arg axis none\012out int64 - : 0\012case uint16/2x3x4-axis1-keepdims\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 1 0 2 1 0 2 0 1\012case uint16/2x3x4-all-keepdims\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg keepdims bool 1\012out int64 1,1,1 : 1\012case uint16/2x3x4-whole-all\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg view str whole\012arg axis none\012out int64 - : 1\012case uint16/2x3x4-whole-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 0 1 0 0 0 1 1 1 0 0 0\012case uint16/2x3x4-reversed-all\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg view str reversed\012arg axis none\012out int64 - : 0\012case uint16/2x3x4-reversed-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 0 1 1 1 0 0 0 1 1 1\012case uint16/2x3x4-every-second-all\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg view str every-second\012arg axis none\012out int64 - : 1\012case uint16/2x3x4-every-second-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint16/2x3x4-transposed-all\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg view str transposed\012arg axis none\012out int64 - : 1\012case uint16/2x3x4-transposed-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 84 19 20 12 68 16 99 15 19 49 0 60 36 80 58 63 53 15 12 38 87 53\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 1 0 1 3 1 0\012case uint32/n1\012tol 0\012in x uint32 1 : 4294967295\012out int64 - : 0\012case uint32/n2\012tol 0\012in x uint32 2 : 4294967295 0\012out int64 - : 1\012case uint32/n9\012tol 0\012in x uint32 9 : 4294967295 0 94 16 9 21 88 64 82\012out int64 - : 1\012case uint32/n100\012tol 0\012in x uint32 100 : 4294967295 0 61 54 81 53 85 72 18 24 14 50 95 72 92 35 25 8 20 36 90 73 82 42 56 82 85 72 67 24 0 87 68 48 63 26 15 5 59 88 78 39 47 76 86 24 76 18 46 66 41 37 64 35 46 95 60 56 80 66 100 79 80 45 70 38 88 1 83 57 89 41 11 88 5 93 51 68 76 3 85 77 97 85 70 18 24 2 73 65 61 96 21 64 37 85 90 30 39 47\012out int64 - : 1\012case uint32/special\012tol 0\012in x uint32 12 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3\012out int64 - : 1\012case uint32/all-equal\012tol 0\012in x uint32 5 : 1 1 1 1 1\012out int64 - : 0\012case uint32/3x4-all\012tol 0\012in x uint32 3,4 : 4294967295 0 74 86 85 12 13 29 96 3 34 80\012arg axis none\012out int64 - : 1\012case uint32/3x4-axis0\012tol 0\012in x uint32 3,4 : 4294967295 0 74 86 85 12 13 29 96 3 34 80\012arg axis int 0\012out int64 4 : 1 0 1 1\012case uint32/3x4-axis1\012tol 0\012in x uint32 3,4 : 4294967295 0 74 86 85 12 13 29 96 3 34 80\012arg axis int 1\012out int64 3 : 1 1 1\012case uint32/3x4-axis-1\012tol 0\012in x uint32 3,4 : 4294967295 0 74 86 85 12 13 29 96 3 34 80\012arg axis int -1\012out int64 3 : 1 1 1\012case uint32/2x3x4-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 27 0 80 79 83 89 96 74 19 46 28 82 80 82 19 51 67 90 6 24 84 14\012arg axis none\012out int64 - : 1\012case uint32/2x3x4-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 27 0 80 79 83 89 96 74 19 46 28 82 80 82 19 51 67 90 6 24 84 14\012arg axis int 0\012out int64 3,4 : 1 0 0 0 1 1 1 0 1 1 0 1\012case uint32/2x3x4-axis1\012tol 0\012in x uint32 2,3,4 : 4294967295 0 27 0 80 79 83 89 96 74 19 46 28 82 80 82 19 51 67 90 6 24 84 14\012arg axis int 1\012out int64 2,4 : 1 0 2 0 2 2 1 2\012case uint32/2x3x4-axis2\012tol 0\012in x uint32 2,3,4 : 4294967295 0 27 0 80 79 83 89 96 74 19 46 28 82 80 82 19 51 67 90 6 24 84 14\012arg axis int 2\012out int64 2,3 : 1 1 2 0 0 0\012case uint32/3x1-all\012tol 0\012in x uint32 3,1 : 4294967295 0 86\012arg axis none\012out int64 - : 1\012case uint32/3x1-axis0\012tol 0\012in x uint32 3,1 : 4294967295 0 86\012arg axis int 0\012out int64 1 : 1\012case uint32/3x1-axis1\012tol 0\012in x uint32 3,1 : 4294967295 0 86\012arg axis int 1\012out int64 3 : 0 0 0\012case uint32/2x0x3-axis0\012tol 0\012in x uint32 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case uint32/2x0x3-axis2\012tol 0\012in x uint32 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case uint32/scalar-all\012tol 0\012in x uint32 - : 4294967295\012arg axis none\012out int64 - : 0\012case uint32/2x3x4-axis1-keepdims\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 1 0 1 0 0 0 0 1\012case uint32/2x3x4-all-keepdims\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg keepdims bool 1\012out int64 1,1,1 : 1\012case uint32/2x3x4-whole-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg view str whole\012arg axis none\012out int64 - : 1\012case uint32/2x3x4-whole-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 0 1 0 0 0 0 1 0 1 1 0\012case uint32/2x3x4-reversed-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg view str reversed\012arg axis none\012out int64 - : 13\012case uint32/2x3x4-reversed-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 0 1 1 1 1 0 1 0 0 1\012case uint32/2x3x4-every-second-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg view str every-second\012arg axis none\012out int64 - : 1\012case uint32/2x3x4-every-second-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint32/2x3x4-transposed-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg view str transposed\012arg axis none\012out int64 - : 6\012case uint32/2x3x4-transposed-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 83 43 59 48 22 98 65 95 94 73 41 38 15 54 75 71 93 28 71 41 46 91\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 1 2 2 3 0 1\012case uint64/n1\012tol 0\012in x uint64 1 : 18446744073709551615\012out int64 - : 0\012case uint64/n2\012tol 0\012in x uint64 2 : 18446744073709551615 0\012out int64 - : 1\012case uint64/n9\012tol 0\012in x uint64 9 : 18446744073709551615 0 93 36 38 3 28 19 93\012out int64 - : 1\012case uint64/n100\012tol 0\012in x uint64 100 : 18446744073709551615 0 32 54 4 36 94 27 44 9 52 6 23 80 27 3 2 72 65 60 97 12 41 78 20 66 6 74 69 38 92 34 22 35 80 35 86 29 73 14 55 87 71 69 77 62 84 27 26 42 22 12 66 88 3 27 46 68 12 80 40 33 47 69 83 78 87 57 46 50 74 51 66 54 100 92 46 13 78 16 44 26 28 70 94 94 35 42 73 26 57 97 53 45 18 75 13 25 39 81\012out int64 - : 1\012case uint64/special\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012out int64 - : 1\012case uint64/all-equal\012tol 0\012in x uint64 5 : 1 1 1 1 1\012out int64 - : 0\012case uint64/3x4-all\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 35 45 44 77 77 32 84 64 59 34\012arg axis none\012out int64 - : 1\012case uint64/3x4-axis0\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 35 45 44 77 77 32 84 64 59 34\012arg axis int 0\012out int64 4 : 1 0 0 1\012case uint64/3x4-axis1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 35 45 44 77 77 32 84 64 59 34\012arg axis int 1\012out int64 3 : 1 3 3\012case uint64/3x4-axis-1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 35 45 44 77 77 32 84 64 59 34\012arg axis int -1\012out int64 3 : 1 3 3\012case uint64/2x3x4-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 19 53 75 33 69 73 41 73 78 9 90 56 16 54 59 72 10 77 34 58 82 2\012arg axis none\012out int64 - : 1\012case uint64/2x3x4-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 19 53 75 33 69 73 41 73 78 9 90 56 16 54 59 72 10 77 34 58 82 2\012arg axis int 0\012out int64 3,4 : 1 0 1 0 1 0 1 0 1 1 0 1\012case uint64/2x3x4-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 19 53 75 33 69 73 41 73 78 9 90 56 16 54 59 72 10 77 34 58 82 2\012arg axis int 1\012out int64 2,4 : 2 0 0 2 2 0 1 2\012case uint64/2x3x4-axis2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 19 53 75 33 69 73 41 73 78 9 90 56 16 54 59 72 10 77 34 58 82 2\012arg axis int 2\012out int64 2,3 : 1 1 3 2 2 3\012case uint64/3x1-all\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 73\012arg axis none\012out int64 - : 1\012case uint64/3x1-axis0\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 73\012arg axis int 0\012out int64 1 : 1\012case uint64/3x1-axis1\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 73\012arg axis int 1\012out int64 3 : 0 0 0\012case uint64/2x0x3-axis0\012tol 0\012in x uint64 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case uint64/2x0x3-axis2\012tol 0\012in x uint64 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case uint64/scalar-all\012tol 0\012in x uint64 - : 18446744073709551615\012arg axis none\012out int64 - : 0\012case uint64/2x3x4-axis1-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 1 0 0 0 0 0 2 0\012case uint64/2x3x4-all-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg keepdims bool 1\012out int64 1,1,1 : 1\012case uint64/2x3x4-whole-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg view str whole\012arg axis none\012out int64 - : 1\012case uint64/2x3x4-whole-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 0 0 1 0 0 1 0 0 0 1 1\012case uint64/2x3x4-reversed-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg view str reversed\012arg axis none\012out int64 - : 13\012case uint64/2x3x4-reversed-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 1 0 1 1 0 1 1 1 0 0\012case uint64/2x3x4-every-second-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg view str every-second\012arg axis none\012out int64 - : 1\012case uint64/2x3x4-every-second-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint64/2x3x4-transposed-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg view str transposed\012arg axis none\012out int64 - : 6\012case uint64/2x3x4-transposed-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 4 16 54 56 97 18 63 46 85 63 36 44 79 2 85 65 53 71 72 50 18 39\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 1 3 3 2 1 2\012case float32/n1\012tol 0\012in x float32 1 : 3fa62b5e\012out int64 - : 0\012case float32/n2\012tol 0\012in x float32 2 : 3ff3f0eb bf961c5c\012out int64 - : 1\012case float32/n9\012tol 0\012in x float32 9 : bf1e4f7f bf731c28 bfb1466e 3ebb536d bf94d05e 3d72ff7a 3f76a4a2 3ebe4723 3ee76d42\012out int64 - : 2\012case float32/n100\012tol 0\012in x float32 100 : bf38cd61 bfedefa4 3f1cb38e bef1c5db 3f1ce2b6 be82ee42 bfd2048e beb9cbd5 3fce15c3 bd8927f8 bfbc7f47 bf4c501e bfd05cb9 3fa680b0 3eb90630 bfb67f52 beb8669b bfb6786c bfd90209 3fd566fa 3f1592d6 3fe1aff7 3f1ec1d3 3f0d149c 3f3f35b7 3fafcbfe be857ae2 bedbafe0 bfcc3de5 3fd6e671 3eab530c 3fbda0ad 3f21b1c9 bf7eb65f bfae465b 3ff0934d 3e0f6e12 3eaa3582 bf1e9c1a 3de6ca2e 3fc44372 bf1663fe 3fb60cda bfa5be2b bf00cfcd bda2aa8c bf1887ef 3f8f13f3 bfd1c2d2 3f4d9cac 3f832593 bfce5a60 3f7de3f3 3fcda2e7 3ed4ead7 bfde75f7 3d96fb62 3fa76c82 3f261c45 3f949103 bfce41f8 bf0db45e 3f87365a bf30625b 3fe423e5 3fc6214b bf30d5a4 3fd30ef7 3feed49e bfb94926 3f63356d bf8d8295 bf3cd021 bee4411f bf153560 be6990fb be8eef10 3e9beaf1 bf9f5a2a 3eaac0f5 bf78dcff bf92242e 3fb82cdd bf810735 3ff450ce bf96e63f 3e516b22 bfab8923 bf021258 bfc36661 be8347ef 3eff27c0 bfdb6326 bc762bf9 3fcfb555 bfa8172e bf556e6b 3fe2e66a 3fcb774a 3ff3bc27\012out int64 - : 1\012case float32/special\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012out int64 - : 3\012case float32/all-equal\012tol 0\012in x float32 5 : 3f800000 3f800000 3f800000 3f800000 3f800000\012out int64 - : 0\012case float32/3x4-all\012tol 0\012in x float32 3,4 : bfb02867 3f9848ae bf98879b bff879c7 bf22f837 bf9a2a5f 3fabbcab bf2fa8e6 bfd7d695 bfd5a93a bd7fe895 3ff34128\012arg axis none\012out int64 - : 3\012case float32/3x4-axis0\012tol 0\012in x float32 3,4 : bfb02867 3f9848ae bf98879b bff879c7 bf22f837 bf9a2a5f 3fabbcab bf2fa8e6 bfd7d695 bfd5a93a bd7fe895 3ff34128\012arg axis int 0\012out int64 4 : 2 2 0 0\012case float32/3x4-axis1\012tol 0\012in x float32 3,4 : bfb02867 3f9848ae bf98879b bff879c7 bf22f837 bf9a2a5f 3fabbcab bf2fa8e6 bfd7d695 bfd5a93a bd7fe895 3ff34128\012arg axis int 1\012out int64 3 : 3 1 0\012case float32/3x4-axis-1\012tol 0\012in x float32 3,4 : bfb02867 3f9848ae bf98879b bff879c7 bf22f837 bf9a2a5f 3fabbcab bf2fa8e6 bfd7d695 bfd5a93a bd7fe895 3ff34128\012arg axis int -1\012out int64 3 : 3 1 0\012case float32/2x3x4-all\012tol 0\012in x float32 2,3,4 : bea01349 be2ec286 bfa5ab7b 3f62af90 3fd07a0a bf93b002 bfd8e229 be8961cc 3f34be66 bea2ab00 3fb6bf9d bf6466d3 bf1a7a6a 3def77fd bfb9b484 beadee64 bf2729db 3f9dc43c bea4970d 3fb47cb0 3fc2e78f 3d139f3d 3fbce528 bee6dea2\012arg axis none\012out int64 - : 6\012case float32/2x3x4-axis0\012tol 0\012in x float32 2,3,4 : bea01349 be2ec286 bfa5ab7b 3f62af90 3fd07a0a bf93b002 bfd8e229 be8961cc 3f34be66 bea2ab00 3fb6bf9d bf6466d3 bf1a7a6a 3def77fd bfb9b484 beadee64 bf2729db 3f9dc43c bea4970d 3fb47cb0 3fc2e78f 3d139f3d 3fbce528 bee6dea2\012arg axis int 0\012out int64 3,4 : 1 0 1 1 1 0 0 0 0 0 0 0\012case float32/2x3x4-axis1\012tol 0\012in x float32 2,3,4 : bea01349 be2ec286 bfa5ab7b 3f62af90 3fd07a0a bf93b002 bfd8e229 be8961cc 3f34be66 bea2ab00 3fb6bf9d bf6466d3 bf1a7a6a 3def77fd bfb9b484 beadee64 bf2729db 3f9dc43c bea4970d 3fb47cb0 3fc2e78f 3d139f3d 3fbce528 bee6dea2\012arg axis int 1\012out int64 2,4 : 0 1 1 2 1 2 0 2\012case float32/2x3x4-axis2\012tol 0\012in x float32 2,3,4 : bea01349 be2ec286 bfa5ab7b 3f62af90 3fd07a0a bf93b002 bfd8e229 be8961cc 3f34be66 bea2ab00 3fb6bf9d bf6466d3 bf1a7a6a 3def77fd bfb9b484 beadee64 bf2729db 3f9dc43c bea4970d 3fb47cb0 3fc2e78f 3d139f3d 3fbce528 bee6dea2\012arg axis int 2\012out int64 2,3 : 2 2 3 2 0 3\012case float32/3x1-all\012tol 0\012in x float32 3,1 : 3f08d637 3f2dfbae bf1a1b2e\012arg axis none\012out int64 - : 2\012case float32/3x1-axis0\012tol 0\012in x float32 3,1 : 3f08d637 3f2dfbae bf1a1b2e\012arg axis int 0\012out int64 1 : 2\012case float32/3x1-axis1\012tol 0\012in x float32 3,1 : 3f08d637 3f2dfbae bf1a1b2e\012arg axis int 1\012out int64 3 : 0 0 0\012case float32/2x0x3-axis0\012tol 0\012in x float32 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case float32/2x0x3-axis2\012tol 0\012in x float32 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case float32/scalar-all\012tol 0\012in x float32 - : 3f89040f\012arg axis none\012out int64 - : 0\012case float32/2x3x4-axis1-keepdims\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 1 0 0 2 1 2 0\012case float32/2x3x4-all-keepdims\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg keepdims bool 1\012out int64 1,1,1 : 22\012case float32/2x3x4-whole-all\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg view str whole\012arg axis none\012out int64 - : 22\012case float32/2x3x4-whole-axis0\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 1 0 1 1 0 0 0 1 0 1 1\012case float32/2x3x4-reversed-all\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg view str reversed\012arg axis none\012out int64 - : 10\012case float32/2x3x4-reversed-axis0\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 0 1 0 0 1 1 1 0 1 0 0\012case float32/2x3x4-every-second-all\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg view str every-second\012arg axis none\012out int64 - : 3\012case float32/2x3x4-every-second-axis0\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case float32/2x3x4-transposed-all\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg view str transposed\012arg axis none\012out int64 - : 17\012case float32/2x3x4-transposed-axis0\012tol 0\012in x float32 2,3,4 : bf3550ce 3f3b31ce bcbf817d bfc3d487 3ecf2493 bf33f6dc 3ef03f2e beba7521 bd3f8e04 bea0a908 3e85be82 3ec93392 bfbcaf28 3efdc12b 3fe98e1f bfcf7ad9 bf31214e 3df4461f 3fed8b77 3ff0b0c9 bfc511bf 3f19f0f1 bffe67ef befa79f1\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 3 3 1 0 1 2\012case float64/n1\012tol 0\012in x float64 1 : bfb84b37111b4dc0\012out int64 - : 0\012case float64/n2\012tol 0\012in x float64 2 : bfa3ebff40474b40 bfff04d8c73529c0\012out int64 - : 1\012case float64/n9\012tol 0\012in x float64 9 : 3ffd701fd59c6e28 3ff6c4f3f088458c bff4171ad70674bc bfe2ee3e008f9afc bfeafbadebfc599c 3fef7615c74f712c bff4c220853762bc bff44044b8cb3510 bff2b6e9be8504ae\012out int64 - : 6\012case float64/n100\012tol 0\012in x float64 100 : bfe22f92dfa2831c bfe3c0991f493290 bff71892491d5de0 bff2bdd721cfd248 bff8f688184ce688 bfe96502b956f90c bfbf551f0855de40 bfe16513dc437a20 3ff362d9f678436e 3fd4f5be32e84928 bfff3920ae16ffce 3ffc69c5fcb323d4 3ff44b477fecfabc 3fffa0040984b38e bff7d73b49b86b58 3ffe512c5730d33a 3fe13c648cf2b728 3ffbfa135a70c8aa bff316cef11cf10e bff444abb560dc7a bfe9d17a7bf1f050 3ffb242e0c68336c 3fdb6d6e323f9f20 3fc08942aa6f44e0 3fff87f2f4924434 bfe600d151af9544 3fcd638f4ca6a800 bfebb05b0d664e08 bfd843f3ee31dbe8 bff7a91775751d6a bfe80e12de650088 bfe9e92f627306c8 3fd4c2ea0e217b98 bfe78fc1a6805a28 bff4ae3e8a195e14 bff83e66d871162a 3ffaa4c553483640 3ff806c0a3152bfc bffbe49116cc2f54 3ffca10961f2f788 bff7daf7ae75bef2 3faea5ee089f7a00 bfe5288df0c62be4 bff579da04b20bac 3ffb8a42fd4bb558 3fff85f656d47dd4 3fe843ef31f57378 bfd30906409d8550 3ffad9c5790ff2ec bfe972f3fc6040c0 3ff65ac3eb88b550 3ff644886b91e924 bfc773161097dce0 bffda5535caeaf9c bfb12d69aa5b41e0 3ff213dc34517998 bfcbbe9423998e50 bfabc5ce928f3940 3ffb9e0ea65f2ce8 bff9b49fce6bb64e 3ff463f6017747dc 3ff273702c393286 3ff3cf251fde07fc 3fd0f9daa3f17608 3fe6e0b069e5e3a0 bff55be5357fc7ce 3fe9fa19a89bdc84 bfeb37e8bf4930dc bff96c3e5c39bda6 3fddce0dbd5d9808 bff433f6170a6864 3fc5189ba89825f0 bffd3e4b73bd4258 3ff58747e2dce63a bfd71eaae73422d0 3ff4e36e5046872c 3ff7295c80aa7a06 3fe85c1858c48c34 bfebfe492e451f14 3feea18f83489078 3fedb608314db368 3ffe26ce17509c32 3fdb722952facba0 3ffb85100c0bb364 3ff6e74de2eafa2a bfdcf4948dd2ea90 3fdf458b24284f48 3ffb3266143cca26 bffb1135535da358 3ffa70e19b52c396 bfcc9e30c9c9def0 3ff193f7bd0cb048 bff4873cc6db2824 3ffa4ea77bbe04e0 3ff9ec777a562560 3ff24efdcc000eb4 3fe576a30335c160 bfec2a87a00fd13c 3fb175f3a6964f00 3fe05254a582b970\012out int64 - : 10\012case float64/special\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012out int64 - : 3\012case float64/all-equal\012tol 0\012in x float64 5 : 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012out int64 - : 0\012case float64/3x4-all\012tol 0\012in x float64 3,4 : bfecc7452c137618 bffdd3de5e4a7e9a 3fd7e21d55e90ae8 3ffd57d066dfbb7e 3fff74217610b1c2 3fd5495a9d0cc5d0 3fbf0c0cc2fc8060 bffb14cc1e59dcd4 3fdb920f246b8f20 3fd1286f642012c8 3fe735a2a86dafb0 3fcf2f31cd8618d0\012arg axis none\012out int64 - : 1\012case float64/3x4-axis0\012tol 0\012in x float64 3,4 : bfecc7452c137618 bffdd3de5e4a7e9a 3fd7e21d55e90ae8 3ffd57d066dfbb7e 3fff74217610b1c2 3fd5495a9d0cc5d0 3fbf0c0cc2fc8060 bffb14cc1e59dcd4 3fdb920f246b8f20 3fd1286f642012c8 3fe735a2a86dafb0 3fcf2f31cd8618d0\012arg axis int 0\012out int64 4 : 0 0 1 1\012case float64/3x4-axis1\012tol 0\012in x float64 3,4 : bfecc7452c137618 bffdd3de5e4a7e9a 3fd7e21d55e90ae8 3ffd57d066dfbb7e 3fff74217610b1c2 3fd5495a9d0cc5d0 3fbf0c0cc2fc8060 bffb14cc1e59dcd4 3fdb920f246b8f20 3fd1286f642012c8 3fe735a2a86dafb0 3fcf2f31cd8618d0\012arg axis int 1\012out int64 3 : 1 3 3\012case float64/3x4-axis-1\012tol 0\012in x float64 3,4 : bfecc7452c137618 bffdd3de5e4a7e9a 3fd7e21d55e90ae8 3ffd57d066dfbb7e 3fff74217610b1c2 3fd5495a9d0cc5d0 3fbf0c0cc2fc8060 bffb14cc1e59dcd4 3fdb920f246b8f20 3fd1286f642012c8 3fe735a2a86dafb0 3fcf2f31cd8618d0\012arg axis int -1\012out int64 3 : 1 3 3\012case float64/2x3x4-all\012tol 0\012in x float64 2,3,4 : 3ffab65879e079ea bffacc30cd7cb3d6 3ff2298148aa704e 3ff4adc284ded8b2 3fec9fca9f52de9c bff2452398fdf0e2 3ff194d84579b8c6 3ff5f5280c3a0e64 3ff826f86b06357a 3fef9d56d6b38d24 3fe385b0f14dc5ec 3fdeed01d5c95610 3fdb71de1e3aa6e8 3fe636bfca60da2c bffdd8a74d997aae bfc5d3568d95d220 3ff49430e85fd660 bfe81d6e1c8c675c bfccc997cfe44c20 bffdb413564d88a2 3ff6fe7207ac848a 3fb308ec10b3dc60 3fb83795147fc460 3ffe8891eb2ed984\012arg axis none\012out int64 - : 14\012case float64/2x3x4-axis0\012tol 0\012in x float64 2,3,4 : 3ffab65879e079ea bffacc30cd7cb3d6 3ff2298148aa704e 3ff4adc284ded8b2 3fec9fca9f52de9c bff2452398fdf0e2 3ff194d84579b8c6 3ff5f5280c3a0e64 3ff826f86b06357a 3fef9d56d6b38d24 3fe385b0f14dc5ec 3fdeed01d5c95610 3fdb71de1e3aa6e8 3fe636bfca60da2c bffdd8a74d997aae bfc5d3568d95d220 3ff49430e85fd660 bfe81d6e1c8c675c bfccc997cfe44c20 bffdb413564d88a2 3ff6fe7207ac848a 3fb308ec10b3dc60 3fb83795147fc460 3ffe8891eb2ed984\012arg axis int 0\012out int64 3,4 : 1 0 1 1 0 0 1 1 1 1 1 0\012case float64/2x3x4-axis1\012tol 0\012in x float64 2,3,4 : 3ffab65879e079ea bffacc30cd7cb3d6 3ff2298148aa704e 3ff4adc284ded8b2 3fec9fca9f52de9c bff2452398fdf0e2 3ff194d84579b8c6 3ff5f5280c3a0e64 3ff826f86b06357a 3fef9d56d6b38d24 3fe385b0f14dc5ec 3fdeed01d5c95610 3fdb71de1e3aa6e8 3fe636bfca60da2c bffdd8a74d997aae bfc5d3568d95d220 3ff49430e85fd660 bfe81d6e1c8c675c bfccc997cfe44c20 bffdb413564d88a2 3ff6fe7207ac848a 3fb308ec10b3dc60 3fb83795147fc460 3ffe8891eb2ed984\012arg axis int 1\012out int64 2,4 : 1 0 2 2 0 1 0 1\012case float64/2x3x4-axis2\012tol 0\012in x float64 2,3,4 : 3ffab65879e079ea bffacc30cd7cb3d6 3ff2298148aa704e 3ff4adc284ded8b2 3fec9fca9f52de9c bff2452398fdf0e2 3ff194d84579b8c6 3ff5f5280c3a0e64 3ff826f86b06357a 3fef9d56d6b38d24 3fe385b0f14dc5ec 3fdeed01d5c95610 3fdb71de1e3aa6e8 3fe636bfca60da2c bffdd8a74d997aae bfc5d3568d95d220 3ff49430e85fd660 bfe81d6e1c8c675c bfccc997cfe44c20 bffdb413564d88a2 3ff6fe7207ac848a 3fb308ec10b3dc60 3fb83795147fc460 3ffe8891eb2ed984\012arg axis int 2\012out int64 2,3 : 1 1 3 2 3 1\012case float64/3x1-all\012tol 0\012in x float64 3,1 : bfea8c4b59bb1f34 3ff5ae4e6e1c5e36 3fe41048362af028\012arg axis none\012out int64 - : 0\012case float64/3x1-axis0\012tol 0\012in x float64 3,1 : bfea8c4b59bb1f34 3ff5ae4e6e1c5e36 3fe41048362af028\012arg axis int 0\012out int64 1 : 0\012case float64/3x1-axis1\012tol 0\012in x float64 3,1 : bfea8c4b59bb1f34 3ff5ae4e6e1c5e36 3fe41048362af028\012arg axis int 1\012out int64 3 : 0 0 0\012case float64/2x0x3-axis0\012tol 0\012in x float64 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case float64/2x0x3-axis2\012tol 0\012in x float64 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case float64/scalar-all\012tol 0\012in x float64 - : 3fe0690c53686940\012arg axis none\012out int64 - : 0\012case float64/2x3x4-axis1-keepdims\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 1 0 0 2 1 2 1\012case float64/2x3x4-all-keepdims\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg keepdims bool 1\012out int64 1,1,1 : 2\012case float64/2x3x4-whole-all\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg view str whole\012arg axis none\012out int64 - : 2\012case float64/2x3x4-whole-axis0\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 1 0 0 0\012case float64/2x3x4-reversed-all\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg view str reversed\012arg axis none\012out int64 - : 14\012case float64/2x3x4-reversed-axis0\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 1 1 1 1 1 1 1 0 1 1 1\012case float64/2x3x4-every-second-all\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg view str every-second\012arg axis none\012out int64 - : 2\012case float64/2x3x4-every-second-axis0\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case float64/2x3x4-transposed-all\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg view str transposed\012arg axis none\012out int64 - : 12\012case float64/2x3x4-transposed-axis0\012tol 0\012in x float64 2,3,4 : bffb59eaafd0e37a 3fe885762dc60874 bfff610630a85748 bffa93588be28106 3fee1a5d4e1ad298 bfe7404b47adb4d0 3ffd5df053abd4e6 3fc3d1b7bdd26780 3fde6e817ec21a38 bfd1227f1be8c588 bff435b7a500419e 3fcf1543b72baf40 3ff231cda23a343c 3ff2de34f49eb5c4 3fd3b0d7ec8bd418 3ffa7937282d9cea 3fefdfc89e3e9650 3fdbc1a3ffd12308 3fffbc114f7aa096 3ff1f7746be61668 3fd9e368dcad0540 3fe2b377209fbbe8 bfe72621e111b994 3ffa92f46952e8ec\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 2 2 1 1 2 2\012case float64/zeros-both\012tol 0\012in x float64 3 : 8000000000000000 0000000000000000 8000000000000000\012out int64 - : 0\012case float64/infinities\012tol 0\012in x float64 4 : 7ff0000000000000 fff0000000000000 7ff0000000000000 fff0000000000000\012out int64 - : 1\012case float64/two-nans\012tol 0\012in x float64 5 : 3ff0000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 7ff8000000000000\012out int64 - : 2\012case float64/nans-all\012tol 0\012in x float64 3,3 : 3ff0000000000000 7ff8000000000000 4008000000000000 7ff8000000000000 4000000000000000 4008000000000000 0000000000000000 4014000000000000 4008000000000000\012arg axis none\012out int64 - : 1\012case float64/nans-axis0\012tol 0\012in x float64 3,3 : 3ff0000000000000 7ff8000000000000 4008000000000000 7ff8000000000000 4000000000000000 4008000000000000 0000000000000000 4014000000000000 4008000000000000\012arg axis int 0\012out int64 3 : 1 0 0\012case float64/nans-axis1\012tol 0\012in x float64 3,3 : 3ff0000000000000 7ff8000000000000 4008000000000000 7ff8000000000000 4000000000000000 4008000000000000 0000000000000000 4014000000000000 4008000000000000\012arg axis int 1\012out int64 3 : 1 0 0\012case float32/zeros-both\012tol 0\012in x float32 3 : 80000000 00000000 80000000\012out int64 - : 0\012case float32/infinities\012tol 0\012in x float32 4 : 7f800000 ff800000 7f800000 ff800000\012out int64 - : 1\012case float32/two-nans\012tol 0\012in x float32 5 : 3f800000 7f800000 7fc00000 ff800000 7fc00000\012out int64 - : 2\012case float32/nans-all\012tol 0\012in x float32 3,3 : 3f800000 7fc00000 40400000 7fc00000 40000000 40400000 00000000 40a00000 40400000\012arg axis none\012out int64 - : 1\012case float32/nans-axis0\012tol 0\012in x float32 3,3 : 3f800000 7fc00000 40400000 7fc00000 40000000 40400000 00000000 40a00000 40400000\012arg axis int 0\012out int64 3 : 1 0 0\012case float32/nans-axis1\012tol 0\012in x float32 3,3 : 3f800000 7fc00000 40400000 7fc00000 40000000 40400000 00000000 40a00000 40400000\012arg axis int 1\012out int64 3 : 1 0 0\012"}
;
string_0_sysvq0asl const argminCases_0_argvjc5qw1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I7200031357560603144_argvjc5qw1)}
;
