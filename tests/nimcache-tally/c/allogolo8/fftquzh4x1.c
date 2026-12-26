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
LongString_0_sysvq0asl const strlit_0_I15105273153622791034_fftquzh4x1 = {
  .fullLen_0 = IL64(15032), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function fftfreq\012case n1-d1\012tol 0\012arg n int 1\012arg d float 3ff0000000000000\012out float64 1 : 0000000000000000\012case n1-d0.1\012tol 0\012arg n int 1\012arg d float 3fb999999999999a\012out float64 1 : 0000000000000000\012case n1-d2.27e-05\012tol 0\012arg n int 1\012arg d float 3ef7c6f8c751f177\012out float64 1 : 0000000000000000\012case n1-d3\012tol 0\012arg n int 1\012arg d float 4008000000000000\012out float64 1 : 0000000000000000\012case n1-d-2\012tol 0\012arg n int 1\012arg d float c000000000000000\012out float64 1 : 8000000000000000\012case n2-d1\012tol 0\012arg n int 2\012arg d float 3ff0000000000000\012out float64 2 : 0000000000000000 bfe0000000000000\012case n2-d0.1\012tol 0\012arg n int 2\012arg d float 3fb999999999999a\012out float64 2 : 0000000000000000 c014000000000000\012case n2-d2.27e-05\012tol 0\012arg n int 2\012arg d float 3ef7c6f8c751f177\012out float64 2 : 0000000000000000 c0d5888000000000\012case n2-d3\012tol 0\012arg n int 2\012arg d float 4008000000000000\012out float64 2 : 0000000000000000 bfc5555555555555\012case n2-d-2\012tol 0\012arg n int 2\012arg d float c000000000000000\012out float64 2 : 8000000000000000 3fd0000000000000\012case n3-d1\012tol 0\012arg n int 3\012arg d float 3ff0000000000000\012out float64 3 : 0000000000000000 3fd5555555555555 bfd5555555555555\012case n3-d0.1\012tol 0\012arg n int 3\012arg d float 3fb999999999999a\012out float64 3 : 0000000000000000 400aaaaaaaaaaaaa c00aaaaaaaaaaaaa\012case n3-d2.27e-05\012tol 0\012arg n int 3\012arg d float 3ef7c6f8c751f177\012out float64 3 : 0000000000000000 40ccb60000000000 c0ccb60000000000\012case n3-d3\012tol 0\012arg n int 3\012arg d float 4008000000000000\012out float64 3 : 0000000000000000 3fbc71c71c71c71c bfbc71c71c71c71c\012case n3-d-2\012tol 0\012arg n int 3\012arg d float c000000000000000\012out float64 3 : 8000000000000000 bfc5555555555555 3fc5555555555555\012case n4-d1\012tol 0\012arg n int 4\012arg d float 3ff0000000000000\012out float64 4 : 0000000000000000 3fd0000000000000 bfe0000000000000 bfd0000000000000\012case n4-d0.1\012tol 0\012arg n int 4\012arg d float 3fb999999999999a\012out float64 4 : 0000000000000000 4004000000000000 c014000000000000 c004000000000000\012case n4-d2.27e-05\012tol 0\012arg n int 4\012arg d float 3ef7c6f8c751f177\012out float64 4 : 0000000000000000 40c5888000000000 c0d5888000000000 c0c5888000000000\012case n4-d3\012tol 0\012arg n int 4\012arg d float 4008000000000000\012out float64 4 : 0000000000000000 3fb5555555555555 bfc5555555555555 bfb5555555555555\012case n4-d-2\012tol 0\012arg n int 4\012arg d float c000000000000000\012out float64 4 : 8000000000000000 bfc0000000000000 3fd0000000000000 3fc0000000000000\012case n7-d1\012tol 0\012arg n int 7\012arg d float 3ff0000000000000\012out float64 7 : 0000000000000000 3fc2492492492492 3fd2492492492492 3fdb6db6db6db6db bfdb6db6db6db6db bfd2492492492492 bfc2492492492492\012case n7-d0.1\012tol 0\012arg n int 7\012arg d float 3fb999999999999a\012out float64 7 : 0000000000000000 3ff6db6db6db6db6 4006db6db6db6db6 4011249249249248 c011249249249248 c006db6db6db6db6 bff6db6db6db6db6\012case n7-d2.27e-05\012tol 0\012arg n int 7\012arg d float 3ef7c6f8c751f177\012out float64 7 : 0000000000000000 40b89c0000000000 40c89c0000000000 40d2750000000000 c0d2750000000000 c0c89c0000000000 c0b89c0000000000\012case n7-d3\012tol 0\012arg n int 7\012arg d float 4008000000000000\012out float64 7 : 0000000000000000 3fa8618618618618 3fb8618618618618 3fc2492492492492 bfc2492492492492 bfb8618618618618 bfa8618618618618\012case n7-d-2\012tol 0\012arg n int 7\012arg d float c000000000000000\012out float64 7 : 8000000000000000 bfb2492492492492 bfc2492492492492 bfcb6db6db6db6db 3fcb6db6db6db6db 3fc2492492492492 3fb2492492492492\012case n8-d1\012tol 0\012arg n int 8\012arg d float 3ff0000000000000\012out float64 8 : 0000000000000000 3fc0000000000000 3fd0000000000000 3fd8000000000000 bfe0000000000000 bfd8000000000000 bfd0000000000000 bfc0000000000000\012case n8-d0.1\012tol 0\012arg n int 8\012arg d float 3fb999999999999a\012out float64 8 : 0000000000000000 3ff4000000000000 4004000000000000 400e000000000000 c014000000000000 c00e000000000000 c004000000000000 bff4000000000000\012case n8-d2.27e-05\012tol 0\012arg n int 8\012arg d float 3ef7c6f8c751f177\012out float64 8 : 0000000000000000 40b5888000000000 40c5888000000000 40d0266000000000 c0d5888000000000 c0d0266000000000 c0c5888000000000 c0b5888000000000\012case n8-d3\012tol 0\012arg n int 8\012arg d float 4008000000000000\012out float64 8 : 0000000000000000 3fa5555555555555 3fb5555555555555 3fc0000000000000 bfc5555555555555 bfc0000000000000 bfb5555555555555 bfa5555555555555\012case n8-d-2\012tol 0\012arg n int 8\012arg d float c000000000000000\012out float64 8 : 8000000000000000 bfb0000000000000 bfc0000000000000 bfc8000000000000 3fd0000000000000 3fc8000000000000 3fc0000000000000 3fb0000000000000\012case n15-d1\012tol 0\012arg n int 15\012arg d float 3ff0000000000000\012out float64 15 : 0000000000000000 3fb1111111111111 3fc1111111111111 3fc999999999999a 3fd1111111111111 3fd5555555555555 3fd999999999999a 3fddddddddddddde bfddddddddddddde bfd999999999999a bfd5555555555555 bfd1111111111111 bfc999999999999a bfc1111111111111 bfb1111111111111\012case n15-d0.1\012tol 0\012arg n int 15\012arg d float 3fb999999999999a\012out float64 15 : 0000000000000000 3fe5555555555555 3ff5555555555555 4000000000000000 4005555555555555 400aaaaaaaaaaaaa 4010000000000000 4012aaaaaaaaaaaa c012aaaaaaaaaaaa c010000000000000 c00aaaaaaaaaaaaa c005555555555555 c000000000000000 bff5555555555555 bfe5555555555555\012case n15-d2.27e-05\012tol 0\012arg n int 15\012arg d float 3ef7c6f8c751f177\012out float64 15 : 0000000000000000 40a6f7ffffffffff 40b6f7ffffffffff 40c139ffffffffff 40c6f7ffffffffff 40ccb5ffffffffff 40d139ffffffffff 40d418ffffffffff c0d418ffffffffff c0d139ffffffffff c0ccb5ffffffffff c0c6f7ffffffffff c0c139ffffffffff c0b6f7ffffffffff c0a6f7ffffffffff\012case n15-d3\012tol 0\012arg n int 15\012arg d float 4008000000000000\012out float64 15 : 0000000000000000 3f96c16c16c16c17 3fa6c16c16c16c17 3fb1111111111111 3fb6c16c16c16c17 3fbc71c71c71c71d 3fc1111111111111 3fc3e93e93e93e94 bfc3e93e93e93e94 bfc1111111111111 bfbc71c71c71c71d bfb6c16c16c16c17 bfb1111111111111 bfa6c16c16c16c17 bf96c16c16c16c17\012case n15-d-2\012tol 0\012arg n int 15\012arg d float c000000000000000\012out float64 15 : 8000000000000000 bfa1111111111111 bfb1111111111111 bfb999999999999a bfc1111111111111 bfc5555555555555 bfc999999999999a bfcdddddddddddde 3fcdddddddddddde 3fc999999999999a 3fc5555555555555 3fc1111111111111 3fb999999999999a 3fb1111111111111 3fa1111111111111\012case n100-d1\012tol 0\012arg n int 100\012arg d float 3ff0000000000000\012out float64 100 : 0000000000000000 3f847ae147ae147b 3f947ae147ae147b 3f9eb851eb851eb8 3fa47ae147ae147b 3fa999999999999a 3faeb851eb851eb8 3fb1eb851eb851ec 3fb47ae147ae147b 3fb70a3d70a3d70a 3fb999999999999a 3fbc28f5c28f5c29 3fbeb851eb851eb8 3fc0a3d70a3d70a4 3fc1eb851eb851ec 3fc3333333333333 3fc47ae147ae147b 3fc5c28f5c28f5c3 3fc70a3d70a3d70a 3fc851eb851eb852 3fc999999999999a 3fcae147ae147ae1 3fcc28f5c28f5c29 3fcd70a3d70a3d71 3fceb851eb851eb8 3fd0000000000000 3fd0a3d70a3d70a4 3fd147ae147ae148 3fd1eb851eb851ec 3fd28f5c28f5c28f 3fd3333333333333 3fd3d70a3d70a3d7 3fd47ae147ae147b 3fd51eb851eb851f 3fd5c28f5c28f5c3 3fd6666666666667 3fd70a3d70a3d70a 3fd7ae147ae147ae 3fd851eb851eb852 3fd8f5c28f5c28f6 3fd999999999999a 3fda3d70a3d70a3e 3fdae147ae147ae1 3fdb851eb851eb85 3fdc28f5c28f5c29 3fdccccccccccccd 3fdd70a3d70a3d71 3fde147ae147ae15 3fdeb851eb851eb8 3fdf5c28f5c28f5c bfe0000000000000 bfdf5c28f5c28f5c bfdeb851eb851eb8 bfde147ae147ae15 bfdd70a3d70a3d71 bfdccccccccccccd bfdc28f5c28f5c29 bfdb851eb851eb85 bfdae147ae147ae1 bfda3d70a3d70a3e bfd999999999999a bfd8f5c28f5c28f6 bfd851eb851eb852 bfd7ae147ae147ae bfd70a3d70a3d70a bfd6666666666667 bfd5c28f5c28f5c3 bfd51eb851eb851f bfd47ae147ae147b bfd3d70a3d70a3d7 bfd3333333333333 bfd28f5c28f5c28f bfd1eb851eb851ec bfd147ae147ae148 bfd0a3d70a3d70a4 bfd0000000000000 bfceb851eb851eb8 bfcd70a3d70a3d71 bfcc28f5c28f5c29 bfcae147ae147ae1 bfc999999999999a bfc851eb851eb852 bfc70a3d70a3d70a bfc5c28f5c28f5c3 bfc47ae147ae147b bfc3333333333333 bfc1eb851eb851ec bfc0a3d70a3d70a4 bfbeb851eb851eb8 bfbc28f5c28f5c29 bfb999999999999a bfb70a3d70a3d70a bfb47ae147ae147b bfb1eb851eb851ec bfaeb851eb851eb8 bfa999999999999a bfa47ae147ae147b bf9eb851eb851eb8 bf947ae147ae147b bf847ae147ae147b\012case n100-d0.1\012tol 0\012arg n int 100\012arg d float 3fb999999999999a\012out float64 100 : 0000000000000000 3fb999999999999a 3fc999999999999a 3fd3333333333334 3fd999999999999a 3fe0000000000000 3fe3333333333334 3fe6666666666667 3fe999999999999a 3feccccccccccccd 3ff0000000000000 3ff199999999999a 3ff3333333333334 3ff4cccccccccccd 3ff6666666666667 3ff8000000000000 3ff999999999999a 3ffb333333333334 3ffccccccccccccd 3ffe666666666667 4000000000000000 4000cccccccccccd 400199999999999a 4002666666666667 4003333333333334 4004000000000000 4004cccccccccccd 400599999999999a 4006666666666667 4007333333333334 4008000000000000 4008cccccccccccd 400999999999999a 400a666666666667 400b333333333334 400c000000000000 400ccccccccccccd 400d99999999999a 400e666666666667 400f333333333334 4010000000000000 4010666666666667 4010cccccccccccd 4011333333333333 401199999999999a 4012000000000000 4012666666666667 4012cccccccccccd 4013333333333334 401399999999999a c014000000000000 c01399999999999a c013333333333334 c012cccccccccccd c012666666666667 c012000000000000 c01199999999999a c011333333333333 c010cccccccccccd c010666666666667 c010000000000000 c00f333333333334 c00e666666666667 c00d99999999999a c00ccccccccccccd c00c000000000000 c00b333333333334 c00a666666666667 c00999999999999a c008cccccccccccd c008000000000000 c007333333333334 c006666666666667 c00599999999999a c004cccccccccccd c004000000000000 c003333333333334 c002666666666667 c00199999999999a c000cccccccccccd c000000000000000 bffe666666666667 bffccccccccccccd bffb333333333334 bff999999999999a bff8000000000000 bff6666666666667 bff4cccccccccccd bff3333333333334 bff199999999999a bff0000000000000 bfeccccccccccccd bfe999999999999a bfe6666666666667 bfe3333333333334 bfe0000000000000 bfd999999999999a bfd3333333333334 bfc999999999999a bfb999999999999a\012case n100-d2.27e-05\012tol 0\012arg n int 100\012arg d float 3ef7c6f8c751f177\012out float64 100 : 0000000000000000 407b900000000000 408b900000000000 4094ac0000000000 409b900000000000 40a13a0000000000 40a4ac0000000000 40a81e0000000000 40ab900000000000 40af020000000000 40b13a0000000000 40b2f30000000000 40b4ac0000000000 40b6650000000000 40b81e0000000000 40b9d70000000000 40bb900000000000 40bd490000000000 40bf020000000000 40c05d8000000000 40c13a0000000000 40c2168000000000 40c2f30000000000 40c3cf8000000000 40c4ac0000000000 40c5888000000000 40c6650000000000 40c7418000000000 40c81e0000000000 40c8fa8000000000 40c9d70000000000 40cab38000000000 40cb900000000000 40cc6c8000000000 40cd490000000000 40ce258000000000 40cf020000000000 40cfde8000000000 40d05d8000000000 40d0cbc000000000 40d13a0000000000 40d1a84000000000 40d2168000000000 40d284c000000000 40d2f30000000000 40d3614000000000 40d3cf8000000000 40d43dc000000000 40d4ac0000000000 40d51a4000000000 c0d5888000000000 c0d51a4000000000 c0d4ac0000000000 c0d43dc000000000 c0d3cf8000000000 c0d3614000000000 c0d2f30000000000 c0d284c000000000 c0d2168000000000 c0d1a84000000000 c0d13a0000000000 c0d0cbc000000000 c0d05d8000000000 c0cfde8000000000 c0cf020000000000 c0ce258000000000 c0cd490000000000 c0cc6c8000000000 c0cb900000000000 c0cab38000000000 c0c9d70000000000 c0c8fa8000000000 c0c81e0000000000 c0c7418000000000 c0c6650000000000 c0c5888000000000 c0c4ac0000000000 c0c3cf8000000000 c0c2f30000000000 c0c2168000000000 c0c13a0000000000 c0c05d8000000000 c0bf020000000000 c0bd490000000000 c0bb900000000000 c0b9d70000000000 c0b81e0000000000 c0b6650000000000 c0b4ac0000000000 c0b2f30000000000 c0b13a0000000000 c0af020000000000 c0ab900000000000 c0a81e0000000000 c0a4ac0000000000 c0a13a0000000000 c09b900000000000 c094ac0000000000 c08b900000000000 c07b900000000000\012case n100-d3\012tol 0\012arg n int 100\012arg d float 4008000000000000\012out float64 100 : 0000000000000000 3f6b4e81b4e81b4f 3f7b4e81b4e81b4f 3f847ae147ae147b 3f8b4e81b4e81b4f 3f91111111111111 3f947ae147ae147b 3f97e4b17e4b17e5 3f9b4e81b4e81b4f 3f9eb851eb851eb9 3fa1111111111111 3fa2c5f92c5f92c6 3fa47ae147ae147b 3fa62fc962fc9630 3fa7e4b17e4b17e5 3fa999999999999a 3fab4e81b4e81b4f 3fad0369d0369d04 3faeb851eb851eb9 3fb0369d0369d037 3fb1111111111111 3fb1eb851eb851ec 3fb2c5f92c5f92c6 3fb3a06d3a06d3a1 3fb47ae147ae147b 3fb5555555555556 3fb62fc962fc9630 3fb70a3d70a3d70b 3fb7e4b17e4b17e5 3fb8bf258bf258c0 3fb999999999999a 3fba740da740da75 3fbb4e81b4e81b4f 3fbc28f5c28f5c29 3fbd0369d0369d04 3fbdddddddddddde 3fbeb851eb851eb9 3fbf92c5f92c5f93 3fc0369d0369d037 3fc0a3d70a3d70a4 3fc1111111111111 3fc17e4b17e4b17f 3fc1eb851eb851ec 3fc258bf258bf259 3fc2c5f92c5f92c6 3fc3333333333334 3fc3a06d3a06d3a1 3fc40da740da740e 3fc47ae147ae147b 3fc4e81b4e81b4e8 bfc5555555555556 bfc4e81b4e81b4e8 bfc47ae147ae147b bfc40da740da740e bfc3a06d3a06d3a1 bfc3333333333334 bfc2c5f92c5f92c6 bfc258bf258bf259 bfc1eb851eb851ec bfc17e4b17e4b17f bfc1111111111111 bfc0a3d70a3d70a4 bfc0369d0369d037 bfbf92c5f92c5f93 bfbeb851eb851eb9 bfbdddddddddddde bfbd0369d0369d04 bfbc28f5c28f5c29 bfbb4e81b4e81b4f bfba740da740da75 bfb999999999999a bfb8bf258bf258c0 bfb7e4b17e4b17e5 bfb70a3d70a3d70b bfb62fc962fc9630 bfb5555555555556 bfb47ae147ae147b bfb3a06d3a06d3a1 bfb2c5f92c5f92c6 bfb1eb851eb851ec bfb1111111111111 bfb0369d0369d037 bfaeb851eb851eb9 bfad0369d0369d04 bfab4e81b4e81b4f bfa999999999999a bfa7e4b17e4b17e5 bfa62fc962fc9630 bfa47ae147ae147b bfa2c5f92c5f92c6 bfa1111111111111 bf9eb851eb851eb9 bf9b4e81b4e81b4f bf97e4b17e4b17e5 bf947ae147ae147b bf91111111111111 bf8b4e81b4e81b4f bf847ae147ae147b bf7b4e81b4e81b4f bf6b4e81b4e81b4f\012case n100-d-2\012tol 0\012arg n int 100\012arg d float c000000000000000\012out float64 100 : 8000000000000000 bf747ae147ae147b bf847ae147ae147b bf8eb851eb851eb8 bf947ae147ae147b bf9999999999999a bf9eb851eb851eb8 bfa1eb851eb851ec bfa47ae147ae147b bfa70a3d70a3d70a bfa999999999999a bfac28f5c28f5c29 bfaeb851eb851eb8 bfb0a3d70a3d70a4 bfb1eb851eb851ec bfb3333333333333 bfb47ae147ae147b bfb5c28f5c28f5c3 bfb70a3d70a3d70a bfb851eb851eb852 bfb999999999999a bfbae147ae147ae1 bfbc28f5c28f5c29 bfbd70a3d70a3d71 bfbeb851eb851eb8 bfc0000000000000 bfc0a3d70a3d70a4 bfc147ae147ae148 bfc1eb851eb851ec bfc28f5c28f5c28f bfc3333333333333 bfc3d70a3d70a3d7 bfc47ae147ae147b bfc51eb851eb851f bfc5c28f5c28f5c3 bfc6666666666667 bfc70a3d70a3d70a bfc7ae147ae147ae bfc851eb851eb852 bfc8f5c28f5c28f6 bfc999999999999a bfca3d70a3d70a3e bfcae147ae147ae1 bfcb851eb851eb85 bfcc28f5c28f5c29 bfcccccccccccccd bfcd70a3d70a3d71 bfce147ae147ae15 bfceb851eb851eb8 bfcf5c28f5c28f5c 3fd0000000000000 3fcf5c28f5c28f5c 3fceb851eb851eb8 3fce147ae147ae15 3fcd70a3d70a3d71 3fcccccccccccccd 3fcc28f5c28f5c29 3fcb851eb851eb85 3fcae147ae147ae1 3fca3d70a3d70a3e 3fc999999999999a 3fc8f5c28f5c28f6 3fc851eb851eb852 3fc7ae147ae147ae 3fc70a3d70a3d70a 3fc6666666666667 3fc5c28f5c28f5c3 3fc51eb851eb851f 3fc47ae147ae147b 3fc3d70a3d70a3d7 3fc3333333333333 3fc28f5c28f5c28f 3fc1eb851eb851ec 3fc147ae147ae148 3fc0a3d70a3d70a4 3fc0000000000000 3fbeb851eb851eb8 3fbd70a3d70a3d71 3fbc28f5c28f5c29 3fbae147ae147ae1 3fb999999999999a 3fb851eb851eb852 3fb70a3d70a3d70a 3fb5c28f5c28f5c3 3fb47ae147ae147b 3fb3333333333333 3fb1eb851eb851ec 3fb0a3d70a3d70a4 3faeb851eb851eb8 3fac28f5c28f5c29 3fa999999999999a 3fa70a3d70a3d70a 3fa47ae147ae147b 3fa1eb851eb851ec 3f9eb851eb851eb8 3f9999999999999a 3f947ae147ae147b 3f8eb851eb851eb8 3f847ae147ae147b 3f747ae147ae147b\012"}
;
string_0_sysvq0asl const fftfreqCases_0_fftquzh4x1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I15105273153622791034_fftquzh4x1)}
;
