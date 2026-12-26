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
LongString_0_sysvq0asl const strlit_0_I10997188733414285189_argbd2wl1 = {
  .fullLen_0 = IL64(61290), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function argmax\012case bool/n1\012tol 0\012in x bool 1 : 1\012out int64 - : 0\012case bool/n2\012tol 0\012in x bool 2 : 1 0\012out int64 - : 0\012case bool/n9\012tol 0\012in x bool 9 : 1 0 1 0 0 0 0 1 1\012out int64 - : 0\012case bool/n100\012tol 0\012in x bool 100 : 0 0 1 1 1 1 1 0 0 1 0 1 1 1 1 0 0 1 1 0 0 0 0 1 0 0 0 1 1 1 0 1 0 1 0 1 0 1 1 0 0 1 1 0 0 1 0 1 1 1 1 1 0 1 1 0 0 1 1 0 0 1 0 0 0 1 0 1 0 1 0 0 0 0 0 0 1 0 1 0 1 0 0 0 0 1 1 1 0 0 0 0 1 1 0 0 1 1 0 0\012out int64 - : 2\012case bool/special\012tol 0\012in x bool 6 : 1 0 0 1 1 0\012out int64 - : 0\012case bool/all-equal\012tol 0\012in x bool 5 : 1 1 1 1 1\012out int64 - : 0\012case bool/3x4-all\012tol 0\012in x bool 3,4 : 1 1 0 0 0 1 0 1 1 0 0 1\012arg axis none\012out int64 - : 0\012case bool/3x4-axis0\012tol 0\012in x bool 3,4 : 1 1 0 0 0 1 0 1 1 0 0 1\012arg axis int 0\012out int64 4 : 0 0 0 1\012case bool/3x4-axis1\012tol 0\012in x bool 3,4 : 1 1 0 0 0 1 0 1 1 0 0 1\012arg axis int 1\012out int64 3 : 0 1 0\012case bool/3x4-axis-1\012tol 0\012in x bool 3,4 : 1 1 0 0 0 1 0 1 1 0 0 1\012arg axis int -1\012out int64 3 : 0 1 0\012case bool/2x3x4-all\012tol 0\012in x bool 2,3,4 : 1 0 0 1 1 1 1 1 0 1 1 0 0 0 1 1 0 1 1 0 0 0 0 0\012arg axis none\012out int64 - : 0\012case bool/2x3x4-axis0\012tol 0\012in x bool 2,3,4 : 1 0 0 1 1 1 1 1 0 1 1 0 0 0 1 1 0 1 1 0 0 0 0 0\012arg axis int 0\012out int64 3,4 : 0 0 1 0 0 0 0 0 0 0 0 0\012case bool/2x3x4-axis1\012tol 0\012in x bool 2,3,4 : 1 0 0 1 1 1 1 1 0 1 1 0 0 0 1 1 0 1 1 0 0 0 0 0\012arg axis int 1\012out int64 2,4 : 0 1 1 0 0 1 0 0\012case bool/2x3x4-axis2\012tol 0\012in x bool 2,3,4 : 1 0 0 1 1 1 1 1 0 1 1 0 0 0 1 1 0 1 1 0 0 0 0 0\012arg axis int 2\012out int64 2,3 : 0 0 1 2 1 0\012case bool/3x1-all\012tol 0\012in x bool 3,1 : 1 0 0\012arg axis none\012out int64 - : 0\012case bool/3x1-axis0\012tol 0\012in x bool 3,1 : 1 0 0\012arg axis int 0\012out int64 1 : 0\012case bool/3x1-axis1\012tol 0\012in x bool 3,1 : 1 0 0\012arg axis int 1\012out int64 3 : 0 0 0\012case bool/2x0x3-axis0\012tol 0\012in x bool 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case bool/2x0x3-axis2\012tol 0\012in x bool 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case bool/scalar-all\012tol 0\012in x bool - : 1\012arg axis none\012out int64 - : 0\012case bool/2x3x4-axis1-keepdims\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 0 0 1 0 2 0 0\012case bool/2x3x4-all-keepdims\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case bool/2x3x4-whole-all\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg view str whole\012arg axis none\012out int64 - : 0\012case bool/2x3x4-whole-axis0\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 0 0 1 0 0 0 0 0 0 0 1\012case bool/2x3x4-reversed-all\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg view str reversed\012arg axis none\012out int64 - : 0\012case bool/2x3x4-reversed-axis0\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 1 0 0 1 1 1 0 1 0 1 0\012case bool/2x3x4-every-second-all\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg view str every-second\012arg axis none\012out int64 - : 0\012case bool/2x3x4-every-second-axis0\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case bool/2x3x4-transposed-all\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg view str transposed\012arg axis none\012out int64 - : 0\012case bool/2x3x4-transposed-axis0\012tol 0\012in x bool 2,3,4 : 1 1 1 0 1 1 1 1 1 1 1 0 1 0 1 1 0 0 0 1 0 1 0 1\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 0 0 3 0 1\012case int8/n1\012tol 0\012in x int8 1 : 127\012out int64 - : 0\012case int8/n2\012tol 0\012in x int8 2 : 127 -128\012out int64 - : 0\012case int8/n9\012tol 0\012in x int8 9 : 127 -128 87 56 -64 -28 -65 -57 -5\012out int64 - : 0\012case int8/n100\012tol 0\012in x int8 100 : 127 -128 68 -91 87 -18 36 2 -49 -26 24 -41 -71 -81 53 91 93 61 28 -69 51 -14 -60 -46 96 -36 30 62 29 -23 -1 -95 31 -71 23 50 -18 92 -92 91 60 73 84 -71 20 -91 -85 46 -7 -18 -4 -65 51 -30 41 -60 61 87 40 -1 47 -56 16 -15 -67 -100 13 83 -54 -17 -63 -58 -50 74 83 -29 -34 -53 -84 0 2 -45 -56 -41 -29 -95 23 97 2 -36 3 -66 100 3 38 96 -47 -25 -27 -99\012out int64 - : 0\012case int8/special\012tol 0\012in x int8 12 : 3 0 127 1 3 -128 0 2 127 1 2 3\012out int64 - : 2\012case int8/all-equal\012tol 0\012in x int8 5 : 1 1 1 1 1\012out int64 - : 0\012case int8/3x4-all\012tol 0\012in x int8 3,4 : 127 -128 75 -9 -90 55 98 87 -36 -97 65 -38\012arg axis none\012out int64 - : 0\012case int8/3x4-axis0\012tol 0\012in x int8 3,4 : 127 -128 75 -9 -90 55 98 87 -36 -97 65 -38\012arg axis int 0\012out int64 4 : 0 1 1 1\012case int8/3x4-axis1\012tol 0\012in x int8 3,4 : 127 -128 75 -9 -90 55 98 87 -36 -97 65 -38\012arg axis int 1\012out int64 3 : 0 2 2\012case int8/3x4-axis-1\012tol 0\012in x int8 3,4 : 127 -128 75 -9 -90 55 98 87 -36 -97 65 -38\012arg axis int -1\012out int64 3 : 0 2 2\012case int8/2x3x4-all\012tol 0\012in x int8 2,3,4 : 127 -128 45 -72 10 -72 -78 98 96 -34 -58 -89 41 76 79 -12 48 69 59 -63 86 -24 -1 -2\012arg axis none\012out int64 - : 0\012case int8/2x3x4-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 45 -72 10 -72 -78 98 96 -34 -58 -89 41 76 79 -12 48 69 59 -63 86 -24 -1 -2\012arg axis int 0\012out int64 3,4 : 0 1 1 1 1 1 1 0 0 1 1 1\012case int8/2x3x4-axis1\012tol 0\012in x int8 2,3,4 : 127 -128 45 -72 10 -72 -78 98 96 -34 -58 -89 41 76 79 -12 48 69 59 -63 86 -24 -1 -2\012arg axis int 1\012out int64 2,4 : 0 2 0 1 2 0 0 2\012case int8/2x3x4-axis2\012tol 0\012in x int8 2,3,4 : 127 -128 45 -72 10 -72 -78 98 96 -34 -58 -89 41 76 79 -12 48 69 59 -63 86 -24 -1 -2\012arg axis int 2\012out int64 2,3 : 0 3 0 2 1 0\012case int8/3x1-all\012tol 0\012in x int8 3,1 : 127 -128 55\012arg axis none\012out int64 - : 0\012case int8/3x1-axis0\012tol 0\012in x int8 3,1 : 127 -128 55\012arg axis int 0\012out int64 1 : 0\012case int8/3x1-axis1\012tol 0\012in x int8 3,1 : 127 -128 55\012arg axis int 1\012out int64 3 : 0 0 0\012case int8/2x0x3-axis0\012tol 0\012in x int8 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case int8/2x0x3-axis2\012tol 0\012in x int8 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case int8/scalar-all\012tol 0\012in x int8 - : 127\012arg axis none\012out int64 - : 0\012case int8/2x3x4-axis1-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 2 0 0 0 2 2 1\012case int8/2x3x4-all-keepdims\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case int8/2x3x4-whole-all\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg view str whole\012arg axis none\012out int64 - : 0\012case int8/2x3x4-whole-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 1 0 0 1 1 0 1 0 0 1 1\012case int8/2x3x4-reversed-all\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg view str reversed\012arg axis none\012out int64 - : 12\012case int8/2x3x4-reversed-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 0 1 1 0 0 1 0 1 1 0 0\012case int8/2x3x4-every-second-all\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg view str every-second\012arg axis none\012out int64 - : 0\012case int8/2x3x4-every-second-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int8/2x3x4-transposed-all\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg view str transposed\012arg axis none\012out int64 - : 0\012case int8/2x3x4-transposed-axis0\012tol 0\012in x int8 2,3,4 : 127 -128 81 26 -36 -84 66 -39 52 80 -32 -42 96 14 -97 -20 75 -81 -18 65 -16 23 -1 53\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 0 2 0 1 3\012case int16/n1\012tol 0\012in x int16 1 : 32767\012out int64 - : 0\012case int16/n2\012tol 0\012in x int16 2 : 32767 -32768\012out int64 - : 0\012case int16/n9\012tol 0\012in x int16 9 : 32767 -32768 34 -29 76 69 25 87 -99\012out int64 - : 0\012case int16/n100\012tol 0\012in x int16 100 : 32767 -32768 -17 22 89 -37 -25 -24 -18 68 -91 73 24 98 5 45 9 -28 71 15 -67 15 -59 -81 11 -50 -92 39 12 9 -39 11 -25 -9 18 22 -90 85 -33 -32 79 92 -71 97 -82 -21 9 -34 -4 20 -93 -45 50 -93 54 -24 -18 -16 41 89 16 68 -27 -82 -51 9 92 68 -39 71 65 4 -91 -38 -74 -24 -100 34 -94 14 -6 98 -91 -49 -95 15 85 59 17 36 -78 -23 9 -20 -51 -15 26 44 4 -6\012out int64 - : 0\012case int16/special\012tol 0\012in x int16 12 : 3 0 32767 1 3 -32768 0 2 32767 1 2 3\012out int64 - : 2\012case int16/all-equal\012tol 0\012in x int16 5 : 1 1 1 1 1\012out int64 - : 0\012case int16/3x4-all\012tol 0\012in x int16 3,4 : 32767 -32768 52 44 27 -12 -5 59 95 -70 -25 9\012arg axis none\012out int64 - : 0\012case int16/3x4-axis0\012tol 0\012in x int16 3,4 : 32767 -32768 52 44 27 -12 -5 59 95 -70 -25 9\012arg axis int 0\012out int64 4 : 0 1 0 1\012case int16/3x4-axis1\012tol 0\012in x int16 3,4 : 32767 -32768 52 44 27 -12 -5 59 95 -70 -25 9\012arg axis int 1\012out int64 3 : 0 3 0\012case int16/3x4-axis-1\012tol 0\012in x int16 3,4 : 32767 -32768 52 44 27 -12 -5 59 95 -70 -25 9\012arg axis int -1\012out int64 3 : 0 3 0\012case int16/2x3x4-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 24 97 28 -75 20 52 83 -19 -93 -31 28 -12 -18 -34 -6 29 -87 -21 -18 36 39 -14\012arg axis none\012out int64 - : 0\012case int16/2x3x4-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 24 97 28 -75 20 52 83 -19 -93 -31 28 -12 -18 -34 -6 29 -87 -21 -18 36 39 -14\012arg axis int 0\012out int64 3,4 : 0 1 0 0 0 1 0 0 0 1 1 1\012case int16/2x3x4-axis1\012tol 0\012in x int16 2,3,4 : 32767 -32768 24 97 28 -75 20 52 83 -19 -93 -31 28 -12 -18 -34 -6 29 -87 -21 -18 36 39 -14\012arg axis int 1\012out int64 2,4 : 0 2 0 0 0 2 2 2\012case int16/2x3x4-axis2\012tol 0\012in x int16 2,3,4 : 32767 -32768 24 97 28 -75 20 52 83 -19 -93 -31 28 -12 -18 -34 -6 29 -87 -21 -18 36 39 -14\012arg axis int 2\012out int64 2,3 : 0 3 0 0 1 2\012case int16/3x1-all\012tol 0\012in x int16 3,1 : 32767 -32768 -41\012arg axis none\012out int64 - : 0\012case int16/3x1-axis0\012tol 0\012in x int16 3,1 : 32767 -32768 -41\012arg axis int 0\012out int64 1 : 0\012case int16/3x1-axis1\012tol 0\012in x int16 3,1 : 32767 -32768 -41\012arg axis int 1\012out int64 3 : 0 0 0\012case int16/2x0x3-axis0\012tol 0\012in x int16 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case int16/2x0x3-axis2\012tol 0\012in x int16 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case int16/scalar-all\012tol 0\012in x int16 - : 32767\012arg axis none\012out int64 - : 0\012case int16/2x3x4-axis1-keepdims\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 1 2 2 0 0 1 0\012case int16/2x3x4-all-keepdims\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case int16/2x3x4-whole-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg view str whole\012arg axis none\012out int64 - : 0\012case int16/2x3x4-whole-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 1 0 1 0 1 0 0 0 1 0 0\012case int16/2x3x4-reversed-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg view str reversed\012arg axis none\012out int64 - : 12\012case int16/2x3x4-reversed-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 0 1 0 1 0 1 1 1 0 1 1\012case int16/2x3x4-every-second-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg view str every-second\012arg axis none\012out int64 - : 0\012case int16/2x3x4-every-second-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int16/2x3x4-transposed-all\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg view str transposed\012arg axis none\012out int64 - : 0\012case int16/2x3x4-transposed-axis0\012tol 0\012in x int16 2,3,4 : 32767 -32768 5 32 76 -39 34 29 35 -73 89 54 26 99 -72 91 -100 48 -47 7 -51 38 -89 24\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 1 0 1 2 1\012case int32/n1\012tol 0\012in x int32 1 : 2147483647\012out int64 - : 0\012case int32/n2\012tol 0\012in x int32 2 : 2147483647 -2147483648\012out int64 - : 0\012case int32/n9\012tol 0\012in x int32 9 : 2147483647 -2147483648 75 64 -2 -17 55 78 -50\012out int64 - : 0\012case int32/n100\012tol 0\012in x int32 100 : 2147483647 -2147483648 12 -26 72 96 -39 37 -56 18 -4 67 87 17 67 89 94 -91 70 98 -82 53 100 83 24 -90 -35 66 -59 51 -91 48 9 -85 -8 9 -83 -50 -92 3 42 32 -14 64 31 31 36 16 -10 -10 -48 -62 -21 22 53 13 83 47 -1 55 -76 -91 -62 -98 -18 -75 -7 -11 -16 -49 -79 21 -66 -9 -12 88 4 -83 -87 -46 89 58 -5 -78 -42 85 -4 -53 -79 -3 0 84 83 66 -3 -41 -70 94 -62 -100\012out int64 - : 0\012case int32/special\012tol 0\012in x int32 12 : 3 0 2147483647 1 3 -2147483648 0 2 2147483647 1 2 3\012out int64 - : 2\012case int32/all-equal\012tol 0\012in x int32 5 : 1 1 1 1 1\012out int64 - : 0\012case int32/3x4-all\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -2 89 37 90 -41 67 50 -95 -97 -8\012arg axis none\012out int64 - : 0\012case int32/3x4-axis0\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -2 89 37 90 -41 67 50 -95 -97 -8\012arg axis int 0\012out int64 4 : 0 1 0 0\012case int32/3x4-axis1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -2 89 37 90 -41 67 50 -95 -97 -8\012arg axis int 1\012out int64 3 : 0 1 0\012case int32/3x4-axis-1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -2 89 37 90 -41 67 50 -95 -97 -8\012arg axis int -1\012out int64 3 : 0 1 0\012case int32/2x3x4-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 -90 -23 91 40 -37 -42 -49 -78 -26 56 69 97 86 3 96 87 -82 96 67 19 89 -3\012arg axis none\012out int64 - : 0\012case int32/2x3x4-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 -90 -23 91 40 -37 -42 -49 -78 -26 56 69 97 86 3 96 87 -82 96 67 19 89 -3\012arg axis int 0\012out int64 3,4 : 0 1 1 1 1 1 0 1 1 1 1 0\012case int32/2x3x4-axis1\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 -90 -23 91 40 -37 -42 -49 -78 -26 56 69 97 86 3 96 87 -82 96 67 19 89 -3\012arg axis int 1\012out int64 2,4 : 0 1 2 2 1 0 2 1\012case int32/2x3x4-axis2\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 -90 -23 91 40 -37 -42 -49 -78 -26 56 69 97 86 3 96 87 -82 96 67 19 89 -3\012arg axis int 2\012out int64 2,3 : 0 0 3 1 0 2\012case int32/3x1-all\012tol 0\012in x int32 3,1 : 2147483647 -2147483648 -26\012arg axis none\012out int64 - : 0\012case int32/3x1-axis0\012tol 0\012in x int32 3,1 : 2147483647 -2147483648 -26\012arg axis int 0\012out int64 1 : 0\012case int32/3x1-axis1\012tol 0\012in x int32 3,1 : 2147483647 -2147483648 -26\012arg axis int 1\012out int64 3 : 0 0 0\012case int32/2x0x3-axis0\012tol 0\012in x int32 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case int32/2x0x3-axis2\012tol 0\012in x int32 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case int32/scalar-all\012tol 0\012in x int32 - : 2147483647\012arg axis none\012out int64 - : 0\012case int32/2x3x4-axis1-keepdims\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 1 1 2 1 2 2 2\012case int32/2x3x4-all-keepdims\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case int32/2x3x4-whole-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg view str whole\012arg axis none\012out int64 - : 0\012case int32/2x3x4-whole-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 1 0 1 1 0 0 1 0 0 1 1\012case int32/2x3x4-reversed-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg view str reversed\012arg axis none\012out int64 - : 12\012case int32/2x3x4-reversed-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 0 1 0 0 1 1 0 1 1 0 0\012case int32/2x3x4-every-second-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg view str every-second\012arg axis none\012out int64 - : 0\012case int32/2x3x4-every-second-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int32/2x3x4-transposed-all\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg view str transposed\012arg axis none\012out int64 - : 0\012case int32/2x3x4-transposed-axis0\012tol 0\012in x int32 2,3,4 : 2147483647 -2147483648 22 -97 -66 96 44 -7 56 93 -26 40 -16 -40 -54 -14 58 -65 -56 -5 -71 44 25 53\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 3 1 0 1 3\012case int64/n1\012tol 0\012in x int64 1 : 9223372036854775807\012out int64 - : 0\012case int64/n2\012tol 0\012in x int64 2 : 9223372036854775807 -9223372036854775808\012out int64 - : 0\012case int64/n9\012tol 0\012in x int64 9 : 9223372036854775807 -9223372036854775808 79 62 -10 11 59 64 54\012out int64 - : 0\012case int64/n100\012tol 0\012in x int64 100 : 9223372036854775807 -9223372036854775808 -85 74 -34 87 -98 -20 -30 -5 5 90 -42 -70 -32 -55 -90 -97 98 -52 -27 73 -83 -16 54 -7 67 -8 63 32 66 81 98 84 33 22 -68 48 -33 24 -95 -82 37 17 90 8 27 -66 -24 48 77 86 89 -46 12 12 57 17 -40 88 -82 10 -80 -25 15 63 -28 35 -4 19 44 82 -14 -26 58 -77 56 36 -84 -68 -45 65 31 -90 -65 -47 -59 71 41 -24 15 18 -19 -27 -72 -28 11 92 -29 -28\012out int64 - : 0\012case int64/special\012tol 0\012in x int64 12 : 3 0 9223372036854775807 1 3 -9223372036854775808 0 2 9223372036854775807 1 2 3\012out int64 - : 2\012case int64/all-equal\012tol 0\012in x int64 5 : 1 1 1 1 1\012out int64 - : 0\012case int64/3x4-all\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 74 76 100 10 -89 49 -12 35 0 -9\012arg axis none\012out int64 - : 0\012case int64/3x4-axis0\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 74 76 100 10 -89 49 -12 35 0 -9\012arg axis int 0\012out int64 4 : 0 2 0 0\012case int64/3x4-axis1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 74 76 100 10 -89 49 -12 35 0 -9\012arg axis int 1\012out int64 3 : 0 0 1\012case int64/3x4-axis-1\012tol 0\012in x int64 3,4 : 9223372036854775807 -9223372036854775808 74 76 100 10 -89 49 -12 35 0 -9\012arg axis int -1\012out int64 3 : 0 0 1\012case int64/2x3x4-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -18 11 2 67 11 -98 -33 2 -49 65 -19 13 66 -58 -67 25 50 35 89 59 97 -5\012arg axis none\012out int64 - : 0\012case int64/2x3x4-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -18 11 2 67 11 -98 -33 2 -49 65 -19 13 66 -58 -67 25 50 35 89 59 97 -5\012arg axis int 0\012out int64 3,4 : 0 1 1 0 0 0 1 1 1 1 1 0\012case int64/2x3x4-axis1\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -18 11 2 67 11 -98 -33 2 -49 65 -19 13 66 -58 -67 25 50 35 89 59 97 -5\012arg axis int 1\012out int64 2,4 : 0 1 1 2 2 2 2 1\012case int64/2x3x4-axis2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -18 11 2 67 11 -98 -33 2 -49 65 -19 13 66 -58 -67 25 50 35 89 59 97 -5\012arg axis int 2\012out int64 2,3 : 0 1 3 2 2 2\012case int64/3x1-all\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 98\012arg axis none\012out int64 - : 0\012case int64/3x1-axis0\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 98\012arg axis int 0\012out int64 1 : 0\012case int64/3x1-axis1\012tol 0\012in x int64 3,1 : 9223372036854775807 -9223372036854775808 98\012arg axis int 1\012out int64 3 : 0 0 0\012case int64/2x0x3-axis0\012tol 0\012in x int64 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case int64/2x0x3-axis2\012tol 0\012in x int64 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case int64/scalar-all\012tol 0\012in x int64 - : 9223372036854775807\012arg axis none\012out int64 - : 0\012case int64/2x3x4-axis1-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 1 1 2 2 2 1 0\012case int64/2x3x4-all-keepdims\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case int64/2x3x4-whole-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg view str whole\012arg axis none\012out int64 - : 0\012case int64/2x3x4-whole-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 1 0 1 0 0 0 0 1 1 0 0\012case int64/2x3x4-reversed-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg view str reversed\012arg axis none\012out int64 - : 12\012case int64/2x3x4-reversed-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 0 1 0 1 1 1 1 0 0 1 1\012case int64/2x3x4-every-second-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg view str every-second\012arg axis none\012out int64 - : 0\012case int64/2x3x4-every-second-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case int64/2x3x4-transposed-all\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg view str transposed\012arg axis none\012out int64 - : 0\012case int64/2x3x4-transposed-axis0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 -70 78 78 73 79 7 -96 -52 95 -83 87 -58 45 -33 63 69 -4 75 92 -58 -9\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 1 3 2 3 1\012case uint8/n1\012tol 0\012in x uint8 1 : 255\012out int64 - : 0\012case uint8/n2\012tol 0\012in x uint8 2 : 255 0\012out int64 - : 0\012case uint8/n9\012tol 0\012in x uint8 9 : 255 0 45 3 69 6 52 99 6\012out int64 - : 0\012case uint8/n100\012tol 0\012in x uint8 100 : 255 0 45 82 74 72 75 80 89 61 13 87 50 69 85 97 80 82 46 51 8 13 4 79 54 5 16 81 98 99 19 33 99 37 92 9 74 13 14 83 43 2 20 33 1 1 8 52 47 23 0 55 45 58 33 36 85 10 52 95 70 31 97 64 22 22 2 58 58 0 44 4 46 92 38 7 26 37 65 62 20 26 21 97 9 1 46 0 16 80 69 75 57 95 38 84 16 91 55 9\012out int64 - : 0\012case uint8/special\012tol 0\012in x uint8 12 : 3 0 255 1 3 0 0 2 255 1 2 3\012out int64 - : 2\012case uint8/all-equal\012tol 0\012in x uint8 5 : 1 1 1 1 1\012out int64 - : 0\012case uint8/3x4-all\012tol 0\012in x uint8 3,4 : 255 0 68 92 43 56 41 83 17 89 72 11\012arg axis none\012out int64 - : 0\012case uint8/3x4-axis0\012tol 0\012in x uint8 3,4 : 255 0 68 92 43 56 41 83 17 89 72 11\012arg axis int 0\012out int64 4 : 0 2 2 0\012case uint8/3x4-axis1\012tol 0\012in x uint8 3,4 : 255 0 68 92 43 56 41 83 17 89 72 11\012arg axis int 1\012out int64 3 : 0 3 1\012case uint8/3x4-axis-1\012tol 0\012in x uint8 3,4 : 255 0 68 92 43 56 41 83 17 89 72 11\012arg axis int -1\012out int64 3 : 0 3 1\012case uint8/2x3x4-all\012tol 0\012in x uint8 2,3,4 : 255 0 28 6 70 38 92 30 68 28 98 46 11 7 59 35 93 61 77 31 45 81 26 1\012arg axis none\012out int64 - : 0\012case uint8/2x3x4-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 28 6 70 38 92 30 68 28 98 46 11 7 59 35 93 61 77 31 45 81 26 1\012arg axis int 0\012out int64 3,4 : 0 1 1 1 1 1 0 1 0 1 0 0\012case uint8/2x3x4-axis1\012tol 0\012in x uint8 2,3,4 : 255 0 28 6 70 38 92 30 68 28 98 46 11 7 59 35 93 61 77 31 45 81 26 1\012arg axis int 1\012out int64 2,4 : 0 1 2 2 1 2 1 0\012case uint8/2x3x4-axis2\012tol 0\012in x uint8 2,3,4 : 255 0 28 6 70 38 92 30 68 28 98 46 11 7 59 35 93 61 77 31 45 81 26 1\012arg axis int 2\012out int64 2,3 : 0 2 2 2 0 1\012case uint8/3x1-all\012tol 0\012in x uint8 3,1 : 255 0 17\012arg axis none\012out int64 - : 0\012case uint8/3x1-axis0\012tol 0\012in x uint8 3,1 : 255 0 17\012arg axis int 0\012out int64 1 : 0\012case uint8/3x1-axis1\012tol 0\012in x uint8 3,1 : 255 0 17\012arg axis int 1\012out int64 3 : 0 0 0\012case uint8/2x0x3-axis0\012tol 0\012in x uint8 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case uint8/2x0x3-axis2\012tol 0\012in x uint8 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case uint8/scalar-all\012tol 0\012in x uint8 - : 255\012arg axis none\012out int64 - : 0\012case uint8/2x3x4-axis1-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 2 2 0 1 2 2 2\012case uint8/2x3x4-all-keepdims\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case uint8/2x3x4-whole-all\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg view str whole\012arg axis none\012out int64 - : 0\012case uint8/2x3x4-whole-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 1 1 1 0 0 0 1 0 1 0 1\012case uint8/2x3x4-reversed-all\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg view str reversed\012arg axis none\012out int64 - : 12\012case uint8/2x3x4-reversed-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 0 0 0 1 1 1 0 1 0 1 0\012case uint8/2x3x4-every-second-all\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg view str every-second\012arg axis none\012out int64 - : 0\012case uint8/2x3x4-every-second-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint8/2x3x4-transposed-all\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg view str transposed\012arg axis none\012out int64 - : 0\012case uint8/2x3x4-transposed-axis0\012tol 0\012in x uint8 2,3,4 : 255 0 39 85 60 16 76 81 40 43 92 41 1 8 48 89 16 7 20 94 3 45 60 97\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 3 3 3 2 3\012case uint16/n1\012tol 0\012in x uint16 1 : 65535\012out int64 - : 0\012case uint16/n2\012tol 0\012in x uint16 2 : 65535 0\012out int64 - : 0\012case uint16/n9\012tol 0\012in x uint16 9 : 65535 0 8 83 15 67 25 91 97\012out int64 - : 0\012case uint16/n100\012tol 0\012in x uint16 100 : 65535 0 29 62 83 93 96 51 51 40 0 21 88 81 44 83 28 100 87 82 4 95 65 4 63 7 11 45 68 8 70 7 83 29 43 24 62 86 15 15 8 100 10 55 22 3 1 61 34 65 55 33 16 45 46 63 33 64 86 38 12 81 87 11 61 62 8 38 88 18 9 55 43 47 14 48 56 16 76 25 67 50 97 52 61 95 45 48 44 11 19 84 86 28 38 38 30 83 61 5\012out int64 - : 0\012case uint16/special\012tol 0\012in x uint16 12 : 3 0 65535 1 3 0 0 2 65535 1 2 3\012out int64 - : 2\012case uint16/all-equal\012tol 0\012in x uint16 5 : 1 1 1 1 1\012out int64 - : 0\012case uint16/3x4-all\012tol 0\012in x uint16 3,4 : 65535 0 12 28 61 72 45 53 69 90 32 95\012arg axis none\012out int64 - : 0\012case uint16/3x4-axis0\012tol 0\012in x uint16 3,4 : 65535 0 12 28 61 72 45 53 69 90 32 95\012arg axis int 0\012out int64 4 : 0 2 1 2\012case uint16/3x4-axis1\012tol 0\012in x uint16 3,4 : 65535 0 12 28 61 72 45 53 69 90 32 95\012arg axis int 1\012out int64 3 : 0 1 3\012case uint16/3x4-axis-1\012tol 0\012in x uint16 3,4 : 65535 0 12 28 61 72 45 53 69 90 32 95\012arg axis int -1\012out int64 3 : 0 1 3\012case uint16/2x3x4-all\012tol 0\012in x uint16 2,3,4 : 65535 0 19 16 8 5 40 98 64 18 71 87 64 74 88 84 39 10 4 27 36 46 94 91\012arg axis none\012out int64 - : 0\012case uint16/2x3x4-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 19 16 8 5 40 98 64 18 71 87 64 74 88 84 39 10 4 27 36 46 94 91\012arg axis int 0\012out int64 3,4 : 0 1 1 1 1 1 0 0 0 1 1 1\012case uint16/2x3x4-axis1\012tol 0\012in x uint16 2,3,4 : 65535 0 19 16 8 5 40 98 64 18 71 87 64 74 88 84 39 10 4 27 36 46 94 91\012arg axis int 1\012out int64 2,4 : 0 2 2 1 0 0 2 2\012case uint16/2x3x4-axis2\012tol 0\012in x uint16 2,3,4 : 65535 0 19 16 8 5 40 98 64 18 71 87 64 74 88 84 39 10 4 27 36 46 94 91\012arg axis int 2\012out int64 2,3 : 0 3 3 2 0 2\012case uint16/3x1-all\012tol 0\012in x uint16 3,1 : 65535 0 42\012arg axis none\012out int64 - : 0\012case uint16/3x1-axis0\012tol 0\012in x uint16 3,1 : 65535 0 42\012arg axis int 0\012out int64 1 : 0\012case uint16/3x1-axis1\012tol 0\012in x uint16 3,1 : 65535 0 42\012arg axis int 1\012out int64 3 : 0 0 0\012case uint16/2x0x3-axis0\012tol 0\012in x uint16 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case uint16/2x0x3-axis2\012tol 0\012in x uint16 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case uint16/scalar-all\012tol 0\012in x uint16 - : 65535\012arg axis none\012out int64 - : 0\012case uint16/2x3x4-axis1-keepdims\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 1 0 2 2 1 2 1\012case uint16/2x3x4-all-keepdims\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case uint16/2x3x4-whole-all\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg view str whole\012arg axis none\012out int64 - : 0\012case uint16/2x3x4-whole-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 1 0 0 0 1 0 0 1 1 1 0\012case uint16/2x3x4-reversed-all\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg view str reversed\012arg axis none\012out int64 - : 12\012case uint16/2x3x4-reversed-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 0 1 1 1 0 1 1 0 0 0 1\012case uint16/2x3x4-every-second-all\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg view str every-second\012arg axis none\012out int64 - : 0\012case uint16/2x3x4-every-second-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint16/2x3x4-transposed-all\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg view str transposed\012arg axis none\012out int64 - : 0\012case uint16/2x3x4-transposed-axis0\012tol 0\012in x uint16 2,3,4 : 65535 0 79 36 96 81 54 68 83 3 7 88 52 26 49 11 23 84 53 32 85 10 77 6\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 0 0 1 3 0\012case uint32/n1\012tol 0\012in x uint32 1 : 4294967295\012out int64 - : 0\012case uint32/n2\012tol 0\012in x uint32 2 : 4294967295 0\012out int64 - : 0\012case uint32/n9\012tol 0\012in x uint32 9 : 4294967295 0 72 55 40 58 60 80 42\012out int64 - : 0\012case uint32/n100\012tol 0\012in x uint32 100 : 4294967295 0 95 30 34 18 3 58 68 63 51 96 40 6 36 94 49 68 16 36 97 58 80 24 80 96 32 18 44 21 31 53 3 65 31 32 36 31 28 46 92 12 28 37 51 23 15 45 24 35 84 62 41 87 79 67 51 56 55 30 30 83 81 88 94 30 36 53 33 18 74 79 38 11 87 27 28 80 23 68 17 41 90 68 96 83 60 21 74 16 27 27 87 26 47 21 69 77 56 35\012out int64 - : 0\012case uint32/special\012tol 0\012in x uint32 12 : 3 0 4294967295 1 3 0 0 2 4294967295 1 2 3\012out int64 - : 2\012case uint32/all-equal\012tol 0\012in x uint32 5 : 1 1 1 1 1\012out int64 - : 0\012case uint32/3x4-all\012tol 0\012in x uint32 3,4 : 4294967295 0 68 75 14 94 15 10 56 7 87 83\012arg axis none\012out int64 - : 0\012case uint32/3x4-axis0\012tol 0\012in x uint32 3,4 : 4294967295 0 68 75 14 94 15 10 56 7 87 83\012arg axis int 0\012out int64 4 : 0 1 2 2\012case uint32/3x4-axis1\012tol 0\012in x uint32 3,4 : 4294967295 0 68 75 14 94 15 10 56 7 87 83\012arg axis int 1\012out int64 3 : 0 1 2\012case uint32/3x4-axis-1\012tol 0\012in x uint32 3,4 : 4294967295 0 68 75 14 94 15 10 56 7 87 83\012arg axis int -1\012out int64 3 : 0 1 2\012case uint32/2x3x4-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 1 7 41 92 16 86 75 91 97 15 80 56 54 97 41 44 88 38 29 52 52 27\012arg axis none\012out int64 - : 0\012case uint32/2x3x4-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 1 7 41 92 16 86 75 91 97 15 80 56 54 97 41 44 88 38 29 52 52 27\012arg axis int 0\012out int64 3,4 : 0 1 1 1 0 0 1 0 0 0 0 1\012case uint32/2x3x4-axis1\012tol 0\012in x uint32 2,3,4 : 4294967295 0 1 7 41 92 16 86 75 91 97 15 80 56 54 97 41 44 88 38 29 52 52 27\012arg axis int 1\012out int64 2,4 : 0 1 2 1 0 0 1 0\012case uint32/2x3x4-axis2\012tol 0\012in x uint32 2,3,4 : 4294967295 0 1 7 41 92 16 86 75 91 97 15 80 56 54 97 41 44 88 38 29 52 52 27\012arg axis int 2\012out int64 2,3 : 0 1 2 3 2 1\012case uint32/3x1-all\012tol 0\012in x uint32 3,1 : 4294967295 0 66\012arg axis none\012out int64 - : 0\012case uint32/3x1-axis0\012tol 0\012in x uint32 3,1 : 4294967295 0 66\012arg axis int 0\012out int64 1 : 0\012case uint32/3x1-axis1\012tol 0\012in x uint32 3,1 : 4294967295 0 66\012arg axis int 1\012out int64 3 : 0 0 0\012case uint32/2x0x3-axis0\012tol 0\012in x uint32 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case uint32/2x0x3-axis2\012tol 0\012in x uint32 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case uint32/scalar-all\012tol 0\012in x uint32 - : 4294967295\012arg axis none\012out int64 - : 0\012case uint32/2x3x4-axis1-keepdims\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 1 2 1 2 1 1 1\012case uint32/2x3x4-all-keepdims\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case uint32/2x3x4-whole-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg view str whole\012arg axis none\012out int64 - : 0\012case uint32/2x3x4-whole-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 1 0 0 1 0 1 1 1 1 0 1\012case uint32/2x3x4-reversed-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg view str reversed\012arg axis none\012out int64 - : 12\012case uint32/2x3x4-reversed-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 0 1 1 0 1 0 0 0 0 1 0\012case uint32/2x3x4-every-second-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg view str every-second\012arg axis none\012out int64 - : 0\012case uint32/2x3x4-every-second-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint32/2x3x4-transposed-all\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg view str transposed\012arg axis none\012out int64 - : 0\012case uint32/2x3x4-transposed-axis0\012tol 0\012in x uint32 2,3,4 : 4294967295 0 64 29 18 95 25 77 1 38 91 37 63 32 56 18 67 69 93 96 90 63 4 47\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 0 1 3 2 0\012case uint64/n1\012tol 0\012in x uint64 1 : 18446744073709551615\012out int64 - : 0\012case uint64/n2\012tol 0\012in x uint64 2 : 18446744073709551615 0\012out int64 - : 0\012case uint64/n9\012tol 0\012in x uint64 9 : 18446744073709551615 0 34 56 1 44 3 72 67\012out int64 - : 0\012case uint64/n100\012tol 0\012in x uint64 100 : 18446744073709551615 0 20 7 33 19 26 18 95 51 93 65 85 69 27 82 11 79 20 56 29 83 42 56 13 83 31 36 2 59 80 90 74 58 21 72 66 49 73 64 68 45 12 91 69 45 39 33 26 38 78 70 62 22 91 60 20 19 79 63 71 53 94 57 37 31 98 18 100 5 52 48 12 8 72 64 13 58 60 87 56 52 62 96 50 63 28 57 77 100 13 20 39 79 95 88 68 80 22 15\012out int64 - : 0\012case uint64/special\012tol 0\012in x uint64 12 : 3 0 18446744073709551615 1 3 0 0 2 18446744073709551615 1 2 3\012out int64 - : 2\012case uint64/all-equal\012tol 0\012in x uint64 5 : 1 1 1 1 1\012out int64 - : 0\012case uint64/3x4-all\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 32 43 40 38 71 22 42 54 14 87\012arg axis none\012out int64 - : 0\012case uint64/3x4-axis0\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 32 43 40 38 71 22 42 54 14 87\012arg axis int 0\012out int64 4 : 0 2 1 2\012case uint64/3x4-axis1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 32 43 40 38 71 22 42 54 14 87\012arg axis int 1\012out int64 3 : 0 2 3\012case uint64/3x4-axis-1\012tol 0\012in x uint64 3,4 : 18446744073709551615 0 32 43 40 38 71 22 42 54 14 87\012arg axis int -1\012out int64 3 : 0 2 3\012case uint64/2x3x4-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 3 38 58 83 55 40 2 5 81 71 6 82 29 35 70 15 59 6 34 68 38 18\012arg axis none\012out int64 - : 0\012case uint64/2x3x4-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 3 38 58 83 55 40 2 5 81 71 6 82 29 35 70 15 59 6 34 68 38 18\012arg axis int 0\012out int64 3,4 : 0 1 1 0 1 0 1 0 1 1 0 0\012case uint64/2x3x4-axis1\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 3 38 58 83 55 40 2 5 81 71 6 82 29 35 70 15 59 6 34 68 38 18\012arg axis int 1\012out int64 2,4 : 0 1 2 2 1 0 1 0\012case uint64/2x3x4-axis2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 3 38 58 83 55 40 2 5 81 71 6 82 29 35 70 15 59 6 34 68 38 18\012arg axis int 2\012out int64 2,3 : 0 1 2 1 0 1\012case uint64/3x1-all\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 46\012arg axis none\012out int64 - : 0\012case uint64/3x1-axis0\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 46\012arg axis int 0\012out int64 1 : 0\012case uint64/3x1-axis1\012tol 0\012in x uint64 3,1 : 18446744073709551615 0 46\012arg axis int 1\012out int64 3 : 0 0 0\012case uint64/2x0x3-axis0\012tol 0\012in x uint64 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case uint64/2x0x3-axis2\012tol 0\012in x uint64 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case uint64/scalar-all\012tol 0\012in x uint64 - : 18446744073709551615\012arg axis none\012out int64 - : 0\012case uint64/2x3x4-axis1-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 0 2 0 1 2 1 0 1\012case uint64/2x3x4-all-keepdims\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg keepdims bool 1\012out int64 1,1,1 : 0\012case uint64/2x3x4-whole-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg view str whole\012arg axis none\012out int64 - : 0\012case uint64/2x3x4-whole-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 1 0 1 1 1 0 0 1 0 1 0\012case uint64/2x3x4-reversed-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg view str reversed\012arg axis none\012out int64 - : 12\012case uint64/2x3x4-reversed-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 0 1 0 0 0 1 1 0 1 0 1\012case uint64/2x3x4-every-second-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg view str every-second\012arg axis none\012out int64 - : 0\012case uint64/2x3x4-every-second-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case uint64/2x3x4-transposed-all\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg view str transposed\012arg axis none\012out int64 - : 0\012case uint64/2x3x4-transposed-axis0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 80 13 38 1 56 77 20 16 48 45 91 54 70 30 93 73 48 54 95 5 64 42\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 0 0 3 0 2 0\012case float32/n1\012tol 0\012in x float32 1 : bbc31212\012out int64 - : 0\012case float32/n2\012tol 0\012in x float32 2 : 3fec1a0f 3c94defb\012out int64 - : 0\012case float32/n9\012tol 0\012in x float32 9 : 3f521ed8 bfc7a7b9 3fca2def be98f6e2 bf47e790 3bf47022 3faa669a 3f6259a4 3eceb869\012out int64 - : 2\012case float32/n100\012tol 0\012in x float32 100 : 3efea83b 3f05a199 3f06539a 3e9fbfb7 bd8707b5 bc400178 bfedfbc4 be58c3c0 3f96f2d9 3ff0f70e 3efa0d40 3f24a773 bfd6b926 bf880599 bfa7cd1c 3fbc3181 bfd6772d bfab9f2f be90b09e 3ec7aece bf8b3da4 3d851660 3f95e72e 3fd4b152 bebb0588 bf91a1f3 3f7785b3 3e9212cd bf91ac67 bf093c91 3fe27b6c 3f191c23 3e8201bb bfa45eb2 bfd81af0 be747fdd bfa27b15 bf6e9d5c bf6070a3 3e80cc6d becafa76 3e2b3f04 3f895ee6 bdaa9066 bfe3b4f6 be96d5d1 bed175f4 3ffd1922 3e6cf67a 3fa50ae2 bfcbf56e bf41130f bf7af4cc bfe3827c bf9cae6d 3d91d2d1 bfb125b4 3fb2bf49 bf08f6e1 be1c7ab4 bf708323 bf598c76 bf61f867 bf6c52a4 bff81498 beee4152 bf9ede32 bfff896b 3ec555ba 3fac393b bf70c1ec 3fcf8963 3feaefdc bf7c9e94 3ff47ec6 3ff5e2a2 bf2bec45 3f2c8643 bf5a1c17 bd670ba1 bf8e5cd1 be64f6bc 3c299ceb bf3cec74 be7a3037 bf92532a beeb1093 3ffd7cda 3fe53dc6 3bed9097 bf97448f bfc72939 bfeeb0ae bc32fb52 bfafbbba 3f669457 bf8b10df bfb89825 bfcfd3b2 bfcd0e35\012out int64 - : 87\012case float32/special\012tol 0\012in x float32 14 : 40200000 80000000 00000000 7fc00000 bfc00000 7f800000 40200000 ff800000 00000000 80000000 7fc00000 3a83126f bfc00000 40e00000\012out int64 - : 3\012case float32/all-equal\012tol 0\012in x float32 5 : 3f800000 3f800000 3f800000 3f800000 3f800000\012out int64 - : 0\012case float32/3x4-all\012tol 0\012in x float32 3,4 : 3fb51ee7 bf3f0cea 3fd3f2d3 bfd5e646 3fdd949e bd8a31a8 bf8d1195 3f94cd69 3fff45e6 3d605d01 bfb0f7ac 3ef8d77b\012arg axis none\012out int64 - : 8\012case float32/3x4-axis0\012tol 0\012in x float32 3,4 : 3fb51ee7 bf3f0cea 3fd3f2d3 bfd5e646 3fdd949e bd8a31a8 bf8d1195 3f94cd69 3fff45e6 3d605d01 bfb0f7ac 3ef8d77b\012arg axis int 0\012out int64 4 : 2 2 0 1\012case float32/3x4-axis1\012tol 0\012in x float32 3,4 : 3fb51ee7 bf3f0cea 3fd3f2d3 bfd5e646 3fdd949e bd8a31a8 bf8d1195 3f94cd69 3fff45e6 3d605d01 bfb0f7ac 3ef8d77b\012arg axis int 1\012out int64 3 : 2 0 0\012case float32/3x4-axis-1\012tol 0\012in x float32 3,4 : 3fb51ee7 bf3f0cea 3fd3f2d3 bfd5e646 3fdd949e bd8a31a8 bf8d1195 3f94cd69 3fff45e6 3d605d01 bfb0f7ac 3ef8d77b\012arg axis int -1\012out int64 3 : 2 0 0\012case float32/2x3x4-all\012tol 0\012in x float32 2,3,4 : 3faced71 3f9ac4c4 bfebc37d bfefdcbf 3f428622 3f6d0c57 bf9e9580 bf9eedd1 bf70bed9 3fd9194f 3f481fb6 3f87bea2 3e80df4c 3ff9fcd9 bf852d12 bf800f9b bf962561 3f0c83c9 3fcce264 bf208671 bfb5259c bef09a01 bf05eb46 bf25c08c\012arg axis none\012out int64 - : 13\012case float32/2x3x4-axis0\012tol 0\012in x float32 2,3,4 : 3faced71 3f9ac4c4 bfebc37d bfefdcbf 3f428622 3f6d0c57 bf9e9580 bf9eedd1 bf70bed9 3fd9194f 3f481fb6 3f87bea2 3e80df4c 3ff9fcd9 bf852d12 bf800f9b bf962561 3f0c83c9 3fcce264 bf208671 bfb5259c bef09a01 bf05eb46 bf25c08c\012arg axis int 0\012out int64 3,4 : 0 1 1 1 0 0 1 1 0 0 0 0\012case float32/2x3x4-axis1\012tol 0\012in x float32 2,3,4 : 3faced71 3f9ac4c4 bfebc37d bfefdcbf 3f428622 3f6d0c57 bf9e9580 bf9eedd1 bf70bed9 3fd9194f 3f481fb6 3f87bea2 3e80df4c 3ff9fcd9 bf852d12 bf800f9b bf962561 3f0c83c9 3fcce264 bf208671 bfb5259c bef09a01 bf05eb46 bf25c08c\012arg axis int 1\012out int64 2,4 : 0 2 2 2 0 0 1 1\012case float32/2x3x4-axis2\012tol 0\012in x float32 2,3,4 : 3faced71 3f9ac4c4 bfebc37d bfefdcbf 3f428622 3f6d0c57 bf9e9580 bf9eedd1 bf70bed9 3fd9194f 3f481fb6 3f87bea2 3e80df4c 3ff9fcd9 bf852d12 bf800f9b bf962561 3f0c83c9 3fcce264 bf208671 bfb5259c bef09a01 bf05eb46 bf25c08c\012arg axis int 2\012out int64 2,3 : 0 1 1 1 2 1\012case float32/3x1-all\012tol 0\012in x float32 3,1 : 3facb55a bfa427cd 3efb1e8b\012arg axis none\012out int64 - : 0\012case float32/3x1-axis0\012tol 0\012in x float32 3,1 : 3facb55a bfa427cd 3efb1e8b\012arg axis int 0\012out int64 1 : 0\012case float32/3x1-axis1\012tol 0\012in x float32 3,1 : 3facb55a bfa427cd 3efb1e8b\012arg axis int 1\012out int64 3 : 0 0 0\012case float32/2x0x3-axis0\012tol 0\012in x float32 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case float32/2x0x3-axis2\012tol 0\012in x float32 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case float32/scalar-all\012tol 0\012in x float32 - : bf58a7a0\012arg axis none\012out int64 - : 0\012case float32/2x3x4-axis1-keepdims\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 1 2 0 1 2 2 1 0\012case float32/2x3x4-all-keepdims\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg keepdims bool 1\012out int64 1,1,1 : 21\012case float32/2x3x4-whole-all\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg view str whole\012arg axis none\012out int64 - : 21\012case float32/2x3x4-whole-axis0\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg view str whole\012arg axis int 0\012out int64 3,4 : 0 1 1 1 0 0 1 0 0 1 1 1\012case float32/2x3x4-reversed-all\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg view str reversed\012arg axis none\012out int64 - : 9\012case float32/2x3x4-reversed-axis0\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 1 0 0 0 1 1 0 1 1 0 0 0\012case float32/2x3x4-every-second-all\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg view str every-second\012arg axis none\012out int64 - : 4\012case float32/2x3x4-every-second-axis0\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case float32/2x3x4-transposed-all\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg view str transposed\012arg axis none\012out int64 - : 11\012case float32/2x3x4-transposed-axis0\012tol 0\012in x float32 2,3,4 : be849165 bf107251 3e5bd35c 3e4ef105 3f93ff65 3f808d78 bfe1dab3 3f8ef939 bf0c703f 3f85a99e bfb1f730 bf9940d3 bfefb152 3da2e957 3fa398dc 3ea84ee0 bfc5098a bfeea692 3fbd5f0e 3e39955a bf8c7be7 3fc5d057 3e9b6da9 bf82116b\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 2 2 0 2 1 1\012case float64/n1\012tol 0\012in x float64 1 : 3fed2ebd66a66ca0\012out int64 - : 0\012case float64/n2\012tol 0\012in x float64 2 : bffacfd28dbdfc2c bfe39faebf463970\012out int64 - : 1\012case float64/n9\012tol 0\012in x float64 9 : 3ffeb8dd4a241a6c 3fe3026052f623d8 3ff33ff402cef0a6 3fd5967253427f50 3ffd87295790a98c bfd4083797c0b9e8 3ff1dde4ab16390c 3ffafaed8cfef948 bff981f6ed633c9a\012out int64 - : 0\012case float64/n100\012tol 0\012in x float64 100 : 3fae2dcb4af7c940 3ff0c0de7b82d358 3ff0d5021a4d8054 3fef5439a3627064 3ff58bed3ac10398 bfee1fee1f27b074 bfb7db461debbbc0 3fe83bfcf935aba8 bff73a8120b583cc 3ffbd1fbf86529e2 bff4de8bc8c2083a bfeb4d0e12b068ac 3fe987c2213aa094 bfec47df5c1a0fe0 3ff4ca6337c49b94 bffc58e644edceb2 bfcd2b15eccd7350 bfec5d99d9356740 bff37dc8afdc08f4 3ff11813fcdd540c bfff6fbd65027d0e bff06e55c592e948 3fc1f8deefac43a0 bfe0afe63562fc78 3ff594e6056667e6 bfcf17ae4a3dfac0 3fedeb4b484408c0 3ff70034d008ca44 bfe547d6c127d4f4 bff0d80553b8f7e8 bfdcdbce73c44568 bff9386df39c26de bff292a01917f0c0 3ff74e21179f3cd2 3ff5e575c4acf89a bff47d929ced44aa 3ff0da309db7b994 bff8a3d8609c567a bfef4e0d196183d8 3fd1e648a5f73970 bf9d8f4e8168c780 3fd60ad526e8a648 3ff2be605c5b3440 bfed850fd25fd5f8 bfdab859b566ee60 bff4e1c5d864c190 bff1e413ce8a5ec0 3ff86be26e61ee4e 3fe905dee58e986c bfe590ea9ce8df88 bff59803a39ba0e8 bff9b6592716aaa6 bffdd5b2fc09509c 3ff2f5231dd4ab1a 3ff69331f93fd2c0 bff050e65f03b36a bfe9a0cdb8cd7958 3feae73070b96fe8 bfee43d4f2640424 bfd0d48dd5f8d968 bffc8dc94f4ae41a bfed6e34a25d35dc bfbd5a4304b4ac80 bfe881b6d582b3e0 3fd83de0a30aeee8 3fd5c087f99dde68 3fc3748f657c1280 bff36aa7c7e9eb14 bfebddab608c9428 3fe80429ab126db4 bfd7455e5be0db00 bffdc91c78ca73c2 bfe9241bf8d0f440 bff10811c8ed1d38 bfe7ddd2af731ca0 bff73d774cbab1ca 3fdf34c278277ea0 3fd41e912432f7f0 bff1637d31311e06 bfd80b0f56b4f968 bff35bdb86564efa bff26e86a0f86b74 bffb455100eea316 bfff13828784e6da 3ff46c8ea2ff33be bff364ed1f421e96 3fe53275cbec3fec bfd0e607c66e0928 bff69d6b706b1212 3fe07092232bf63c bff3814c98b8d960 bfd10cfd126cce20 bfbdb5d004aa33e0 3fc056700c756850 3febdf5a6ad54e48 bfe64d21fbcaf180 bfe954531d1c89b0 bfd5c86e59923a80 3fdaf6410aff1698 3ff784c0664908c6\012out int64 - : 9\012case float64/special\012tol 0\012in x float64 14 : 4004000000000000 8000000000000000 0000000000000000 7ff8000000000000 bff8000000000000 7ff0000000000000 4004000000000000 fff0000000000000 0000000000000000 8000000000000000 7ff8000000000000 3f50624dd2f1a9fc bff8000000000000 401c000000000000\012out int64 - : 3\012case float64/all-equal\012tol 0\012in x float64 5 : 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012out int64 - : 0\012case float64/3x4-all\012tol 0\012in x float64 3,4 : 3fb961a83019cba0 bfd09fc339498138 3ff5710dc5e3d9a0 bff3a06ecf8f8b34 bff1479ef148905e bfd1b80ace608e80 bffd79438098f206 bfd2d7aad9033598 bff509366cf083e0 3fd265f9049ea100 3fd8c7c53e4cbac0 3ff8b5ea6d01577a\012arg axis none\012out int64 - : 11\012case float64/3x4-axis0\012tol 0\012in x float64 3,4 : 3fb961a83019cba0 bfd09fc339498138 3ff5710dc5e3d9a0 bff3a06ecf8f8b34 bff1479ef148905e bfd1b80ace608e80 bffd79438098f206 bfd2d7aad9033598 bff509366cf083e0 3fd265f9049ea100 3fd8c7c53e4cbac0 3ff8b5ea6d01577a\012arg axis int 0\012out int64 4 : 0 2 0 2\012case float64/3x4-axis1\012tol 0\012in x float64 3,4 : 3fb961a83019cba0 bfd09fc339498138 3ff5710dc5e3d9a0 bff3a06ecf8f8b34 bff1479ef148905e bfd1b80ace608e80 bffd79438098f206 bfd2d7aad9033598 bff509366cf083e0 3fd265f9049ea100 3fd8c7c53e4cbac0 3ff8b5ea6d01577a\012arg axis int 1\012out int64 3 : 2 1 3\012case float64/3x4-axis-1\012tol 0\012in x float64 3,4 : 3fb961a83019cba0 bfd09fc339498138 3ff5710dc5e3d9a0 bff3a06ecf8f8b34 bff1479ef148905e bfd1b80ace608e80 bffd79438098f206 bfd2d7aad9033598 bff509366cf083e0 3fd265f9049ea100 3fd8c7c53e4cbac0 3ff8b5ea6d01577a\012arg axis int -1\012out int64 3 : 2 1 3\012case float64/2x3x4-all\012tol 0\012in x float64 2,3,4 : 3fc5d011d813b760 3fef81d4e64646bc bffc8f1567ca15c6 bffbf3ad636eb7a2 bffbbda55ba86c96 3ff8b4d7cceb2368 bfe833d5faf44864 3faea8190d2d7140 3ff298227543d7ac bfb7f880818621a0 bfe6c52846bdc720 3ff03eb15c2b8d40 bff8c25c2acc7990 bfdcc20a7593ce60 bffa1c926e086166 3ff3e7a1f70bbbbc bfef0be437910d08 3ff677b0e349bbae bff1ddb2e81f8498 3fff695c382dfbea 3ffb92fff307c87a 3ff9eedfd6722732 bff0f8c906a97e94 bf7342d41ceb5800\012arg axis none\012out int64 - : 19\012case float64/2x3x4-axis0\012tol 0\012in x float64 2,3,4 : 3fc5d011d813b760 3fef81d4e64646bc bffc8f1567ca15c6 bffbf3ad636eb7a2 bffbbda55ba86c96 3ff8b4d7cceb2368 bfe833d5faf44864 3faea8190d2d7140 3ff298227543d7ac bfb7f880818621a0 bfe6c52846bdc720 3ff03eb15c2b8d40 bff8c25c2acc7990 bfdcc20a7593ce60 bffa1c926e086166 3ff3e7a1f70bbbbc bfef0be437910d08 3ff677b0e349bbae bff1ddb2e81f8498 3fff695c382dfbea 3ffb92fff307c87a 3ff9eedfd6722732 bff0f8c906a97e94 bf7342d41ceb5800\012arg axis int 0\012out int64 3,4 : 0 0 1 1 1 0 0 1 1 1 0 0\012case float64/2x3x4-axis1\012tol 0\012in x float64 2,3,4 : 3fc5d011d813b760 3fef81d4e64646bc bffc8f1567ca15c6 bffbf3ad636eb7a2 bffbbda55ba86c96 3ff8b4d7cceb2368 bfe833d5faf44864 3faea8190d2d7140 3ff298227543d7ac bfb7f880818621a0 bfe6c52846bdc720 3ff03eb15c2b8d40 bff8c25c2acc7990 bfdcc20a7593ce60 bffa1c926e086166 3ff3e7a1f70bbbbc bfef0be437910d08 3ff677b0e349bbae bff1ddb2e81f8498 3fff695c382dfbea 3ffb92fff307c87a 3ff9eedfd6722732 bff0f8c906a97e94 bf7342d41ceb5800\012arg axis int 1\012out int64 2,4 : 2 1 2 2 2 2 2 1\012case float64/2x3x4-axis2\012tol 0\012in x float64 2,3,4 : 3fc5d011d813b760 3fef81d4e64646bc bffc8f1567ca15c6 bffbf3ad636eb7a2 bffbbda55ba86c96 3ff8b4d7cceb2368 bfe833d5faf44864 3faea8190d2d7140 3ff298227543d7ac bfb7f880818621a0 bfe6c52846bdc720 3ff03eb15c2b8d40 bff8c25c2acc7990 bfdcc20a7593ce60 bffa1c926e086166 3ff3e7a1f70bbbbc bfef0be437910d08 3ff677b0e349bbae bff1ddb2e81f8498 3fff695c382dfbea 3ffb92fff307c87a 3ff9eedfd6722732 bff0f8c906a97e94 bf7342d41ceb5800\012arg axis int 2\012out int64 2,3 : 1 1 0 3 3 0\012case float64/3x1-all\012tol 0\012in x float64 3,1 : bfdc290aa8cb4e80 bfe6e59b0f4e5b64 3ffb09163663c5be\012arg axis none\012out int64 - : 2\012case float64/3x1-axis0\012tol 0\012in x float64 3,1 : bfdc290aa8cb4e80 bfe6e59b0f4e5b64 3ffb09163663c5be\012arg axis int 0\012out int64 1 : 2\012case float64/3x1-axis1\012tol 0\012in x float64 3,1 : bfdc290aa8cb4e80 bfe6e59b0f4e5b64 3ffb09163663c5be\012arg axis int 1\012out int64 3 : 0 0 0\012case float64/2x0x3-axis0\012tol 0\012in x float64 2,0,3 :\012arg axis int 0\012out int64 0,3 :\012case float64/2x0x3-axis2\012tol 0\012in x float64 2,0,3 :\012arg axis int 2\012out int64 2,0 :\012case float64/scalar-all\012tol 0\012in x float64 - : bffb0b54cbf109f8\012arg axis none\012out int64 - : 0\012case float64/2x3x4-axis1-keepdims\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg axis int 1\012arg keepdims bool 1\012out int64 2,1,4 : 1 1 0 1 0 1 0 2\012case float64/2x3x4-all-keepdims\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg keepdims bool 1\012out int64 1,1,1 : 2\012case float64/2x3x4-whole-all\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg view str whole\012arg axis none\012out int64 - : 2\012case float64/2x3x4-whole-axis0\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg view str whole\012arg axis int 0\012out int64 3,4 : 1 1 0 1 0 0 0 0 0 1 0 1\012case float64/2x3x4-reversed-all\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg view str reversed\012arg axis none\012out int64 - : 14\012case float64/2x3x4-reversed-axis0\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg view str reversed\012arg axis int 0\012out int64 3,4 : 0 0 1 0 1 1 1 1 1 0 1 0\012case float64/2x3x4-every-second-all\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg view str every-second\012arg axis none\012out int64 - : 2\012case float64/2x3x4-every-second-axis0\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg view str every-second\012arg axis int 0\012out int64 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012case float64/2x3x4-transposed-all\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg view str transposed\012arg axis none\012out int64 - : 12\012case float64/2x3x4-transposed-axis0\012tol 0\012in x float64 2,3,4 : 3fd73a0d4f47bff8 bffdf722857640a0 3fffc3cc0f82a0ae bff77ca6ae818f2c 3ff30368cd9a1c32 3fed2fa29224cc8c 3fc504668ec4f9e0 3fefed58c88bd06c 3fc81d50bf371f70 bff239f653bf0048 bfd47af901f70d50 bfe4b805199e751c 3ff14ded0158132c bff05835165cb736 bfa826047f6d3180 bff53e220e46184c bffbaa6ddb191b16 3fe6074a619bb4bc bfd59b46be0f5bc0 3fd3e9606a8c6cf0 bfcfb64a2619abf0 3fbb904549618c40 bfe30c87683ea910 3ffa7b55f4494f88\012arg view str transposed\012arg axis int 0\012out int64 3,2 : 2 0 0 1 0 3\012case float64/zeros-both\012tol 0\012in x float64 3 : 8000000000000000 0000000000000000 8000000000000000\012out int64 - : 0\012case float64/infinities\012tol 0\012in x float64 4 : 7ff0000000000000 fff0000000000000 7ff0000000000000 fff0000000000000\012out int64 - : 0\012case float64/two-nans\012tol 0\012in x float64 5 : 3ff0000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 7ff8000000000000\012out int64 - : 2\012case float64/nans-all\012tol 0\012in x float64 3,3 : 3ff0000000000000 7ff8000000000000 4008000000000000 7ff8000000000000 4000000000000000 4008000000000000 0000000000000000 4014000000000000 4008000000000000\012arg axis none\012out int64 - : 1\012case float64/nans-axis0\012tol 0\012in x float64 3,3 : 3ff0000000000000 7ff8000000000000 4008000000000000 7ff8000000000000 4000000000000000 4008000000000000 0000000000000000 4014000000000000 4008000000000000\012arg axis int 0\012out int64 3 : 1 0 0\012case float64/nans-axis1\012tol 0\012in x float64 3,3 : 3ff0000000000000 7ff8000000000000 4008000000000000 7ff8000000000000 4000000000000000 4008000000000000 0000000000000000 4014000000000000 4008000000000000\012arg axis int 1\012out int64 3 : 1 0 1\012case float32/zeros-both\012tol 0\012in x float32 3 : 80000000 00000000 80000000\012out int64 - : 0\012case float32/infinities\012tol 0\012in x float32 4 : 7f800000 ff800000 7f800000 ff800000\012out int64 - : 0\012case float32/two-nans\012tol 0\012in x float32 5 : 3f800000 7f800000 7fc00000 ff800000 7fc00000\012out int64 - : 2\012case float32/nans-all\012tol 0\012in x float32 3,3 : 3f800000 7fc00000 40400000 7fc00000 40000000 40400000 00000000 40a00000 40400000\012arg axis none\012out int64 - : 1\012case float32/nans-axis0\012tol 0\012in x float32 3,3 : 3f800000 7fc00000 40400000 7fc00000 40000000 40400000 00000000 40a00000 40400000\012arg axis int 0\012out int64 3 : 1 0 0\012case float32/nans-axis1\012tol 0\012in x float32 3,3 : 3f800000 7fc00000 40400000 7fc00000 40000000 40400000 00000000 40a00000 40400000\012arg axis int 1\012out int64 3 : 1 0 1\012"}
;
string_0_sysvq0asl const argmaxCases_0_argbd2wl1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I10997188733414285189_argbd2wl1)}
;
