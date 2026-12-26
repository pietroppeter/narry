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
LongString_0_sysvq0asl const strlit_0_I8682589851166076696_bitzl3cqt = {
  .fullLen_0 = IL64(13800), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function bitwise_left_shift\012case int8/every-distance\012tol 0\012in x1 int8 32,1 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 -84 -29 11 35 -82 9 -69 -80 113 22 106 -36 -5 106 -88 60\012in x2 int8 10 : 0 1 2 7 7 8 9 100 -1 -8\012out int8 32,10 : 0 0 0 0 0 0 0 0 0 0 1 2 4 -128 -128 0 0 0 0 0 2 4 8 0 0 0 0 0 0 0 3 6 12 -128 -128 0 0 0 0 0 7 14 28 -128 -128 0 0 0 0 0 10 20 40 0 0 0 0 0 0 0 127 -2 -4 -128 -128 0 0 0 0 0 126 -4 -8 0 0 0 0 0 0 0 63 126 -4 -128 -128 0 0 0 0 0 -1 -2 -4 -128 -128 0 0 0 0 0 -2 -4 -8 0 0 0 0 0 0 0 -3 -6 -12 -128 -128 0 0 0 0 0 -7 -14 -28 -128 -128 0 0 0 0 0 -10 -20 -40 0 0 0 0 0 0 0 -128 0 0 0 0 0 0 0 0 0 -127 2 4 -128 -128 0 0 0 0 0 -84 88 -80 0 0 0 0 0 0 0 -29 -58 -116 -128 -128 0 0 0 0 0 11 22 44 -128 -128 0 0 0 0 0 35 70 -116 -128 -128 0 0 0 0 0 -82 92 -72 0 0 0 0 0 0 0 9 18 36 -128 -128 0 0 0 0 0 -69 118 -20 -128 -128 0 0 0 0 0 -80 96 -64 0 0 0 0 0 0 0 113 -30 -60 -128 -128 0 0 0 0 0 22 44 88 0 0 0 0 0 0 0 106 -44 -88 0 0 0 0 0 0 0 -36 -72 112 0 0 0 0 0 0 0 -5 -10 -20 -128 -128 0 0 0 0 0 106 -44 -88 0 0 0 0 0 0 0 -88 80 -96 0 0 0 0 0 0 0 60 120 -16 0 0 0 0 0 0 0\012case int16/every-distance\012tol 0\012in x1 int16 32,1 : 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 95 -13 42 28 83 7 96 -18 696 -19602 16815 29460 -1581 -21668 -15596 -4920\012in x2 int16 10 : 0 1 2 7 15 16 17 100 -1 -8\012out int16 32,10 : 0 0 0 0 0 0 0 0 0 0 1 2 4 128 -32768 0 0 0 0 0 2 4 8 256 0 0 0 0 0 0 3 6 12 384 -32768 0 0 0 0 0 7 14 28 896 -32768 0 0 0 0 0 10 20 40 1280 0 0 0 0 0 0 32767 -2 -4 -128 -32768 0 0 0 0 0 32766 -4 -8 -256 0 0 0 0 0 0 16383 32766 -4 -128 -32768 0 0 0 0 0 -1 -2 -4 -128 -32768 0 0 0 0 0 -2 -4 -8 -256 0 0 0 0 0 0 -3 -6 -12 -384 -32768 0 0 0 0 0 -7 -14 -28 -896 -32768 0 0 0 0 0 -10 -20 -40 -1280 0 0 0 0 0 0 -32768 0 0 0 0 0 0 0 0 0 -32767 2 4 128 -32768 0 0 0 0 0 95 190 380 12160 -32768 0 0 0 0 0 -13 -26 -52 -1664 -32768 0 0 0 0 0 42 84 168 5376 0 0 0 0 0 0 28 56 112 3584 0 0 0 0 0 0 83 166 332 10624 -32768 0 0 0 0 0 7 14 28 896 -32768 0 0 0 0 0 96 192 384 12288 0 0 0 0 0 0 -18 -36 -72 -2304 0 0 0 0 0 0 696 1392 2784 23552 0 0 0 0 0 0 -19602 26332 -12872 -18688 0 0 0 0 0 0 16815 -31906 1724 -10368 -32768 0 0 0 0 0 29460 -6616 -13232 -30208 0 0 0 0 0 0 -1581 -3162 -6324 -5760 -32768 0 0 0 0 0 -21668 22200 -21136 -20992 0 0 0 0 0 0 -15596 -31192 3152 -30208 0 0 0 0 0 0 -4920 -9840 -19680 25600 0 0 0 0 0 0\012case int32/every-distance\012tol 0\012in x1 int32 32,1 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 27 79 -45 -72 -30 93 43 13 2077225764 -267188032 -2040726877 -832927588 -2076223692 1105315320 1402797765 940067632\012in x2 int32 10 : 0 1 2 7 31 32 33 100 -1 -8\012out int32 32,10 : 0 0 0 0 0 0 0 0 0 0 1 2 4 128 -2147483648 0 0 0 0 0 2 4 8 256 0 0 0 0 0 0 3 6 12 384 -2147483648 0 0 0 0 0 7 14 28 896 -2147483648 0 0 0 0 0 10 20 40 1280 0 0 0 0 0 0 2147483647 -2 -4 -128 -2147483648 0 0 0 0 0 2147483646 -4 -8 -256 0 0 0 0 0 0 1073741823 2147483646 -4 -128 -2147483648 0 0 0 0 0 -1 -2 -4 -128 -2147483648 0 0 0 0 0 -2 -4 -8 -256 0 0 0 0 0 0 -3 -6 -12 -384 -2147483648 0 0 0 0 0 -7 -14 -28 -896 -2147483648 0 0 0 0 0 -10 -20 -40 -1280 0 0 0 0 0 0 -2147483648 0 0 0 0 0 0 0 0 0 -2147483647 2 4 128 -2147483648 0 0 0 0 0 27 54 108 3456 -2147483648 0 0 0 0 0 79 158 316 10112 -2147483648 0 0 0 0 0 -45 -90 -180 -5760 -2147483648 0 0 0 0 0 -72 -144 -288 -9216 0 0 0 0 0 0 -30 -60 -120 -3840 0 0 0 0 0 0 93 186 372 11904 -2147483648 0 0 0 0 0 43 86 172 5504 -2147483648 0 0 0 0 0 13 26 52 1664 -2147483648 0 0 0 0 0 2077225764 -140515768 -281031536 -403074560 0 0 0 0 0 0 -267188032 -534376064 -1068752128 159670272 0 0 0 0 0 0 -2040726877 213513542 427027084 779964800 -2147483648 0 0 0 0 0 -832927588 -1665855176 963256944 759451136 0 0 0 0 0 0 -2076223692 142519912 285039824 531339776 0 0 0 0 0 0 1105315320 -2084336656 126293984 -253559808 0 0 0 0 0 0 1402797765 -1489371766 1316223764 -830512512 -2147483648 0 0 0 0 0 940067632 1880135264 -534696768 69572608 0 0 0 0 0 0\012case int64/every-distance\012tol 0\012in x1 int64 32,1 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 77 -24 60 43 -71 -94 62 -43 1375592186919864862 23690464129098702 2969234821691483433 3924717289196767102 952204423799833892 3247021597699038812 990623088980745520 4152274136511100768\012in x2 int64 10 : 0 1 2 7 63 64 65 100 -1 -8\012out int64 32,10 : 0 0 0 0 0 0 0 0 0 0 1 2 4 128 -9223372036854775808 0 0 0 0 0 2 4 8 256 0 0 0 0 0 0 3 6 12 384 -9223372036854775808 0 0 0 0 0 7 14 28 896 -9223372036854775808 0 0 0 0 0 10 20 40 1280 0 0 0 0 0 0 9223372036854775807 -2 -4 -128 -9223372036854775808 0 0 0 0 0 9223372036854775806 -4 -8 -256 0 0 0 0 0 0 4611686018427387903 9223372036854775806 -4 -128 -9223372036854775808 0 0 0 0 0 -1 -2 -4 -128 -9223372036854775808 0 0 0 0 0 -2 -4 -8 -256 0 0 0 0 0 0 -3 -6 -12 -384 -9223372036854775808 0 0 0 0 0 -7 -14 -28 -896 -9223372036854775808 0 0 0 0 0 -10 -20 -40 -1280 0 0 0 0 0 0 -9223372036854775808 0 0 0 0 0 0 0 0 0 -9223372036854775807 2 4 128 -9223372036854775808 0 0 0 0 0 77 154 308 9856 -9223372036854775808 0 0 0 0 0 -24 -48 -96 -3072 0 0 0 0 0 0 60 120 240 7680 0 0 0 0 0 0 43 86 172 5504 -9223372036854775808 0 0 0 0 0 -71 -142 -284 -9088 -9223372036854775808 0 0 0 0 0 -94 -188 -376 -12032 0 0 0 0 0 0 62 124 248 7936 0 0 0 0 0 0 -43 -86 -172 -5504 -9223372036854775808 0 0 0 0 0 1375592186919864862 2751184373839729724 5502368747679459448 -8391640811352813824 0 0 0 0 0 0 23690464129098702 47380928258197404 94761856516394808 3032379408524633856 0 0 0 0 0 0 2969234821691483433 5938469643382966866 -6569804786943617884 -7319568371390704512 -9223372036854775808 0 0 0 0 0 3924717289196767102 7849434578393534204 -2747874916922483208 4301723027028295424 0 0 0 0 0 0 952204423799833892 1904408847599667784 3808817695199335568 -7245042269588123136 0 0 0 0 0 0 3247021597699038812 6494043195398077624 -5458657682913396368 -8656349189842719232 0 0 0 0 0 0 990623088980745520 1981246177961491040 3962492355922982080 -2327453126431434752 0 0 0 0 0 0 4152274136511100768 8304548273022201536 -1837647527665148544 -3464488664156098560 0 0 0 0 0 0\012case uint8/every-distance\012tol 0\012in x1 uint8 25,1 : 0 1 2 3 7 10 255 254 127 58 17 31 83 26 24 16 7 184 223 4 21 133 168 63 97\012in x2 uint8 8 : 0 1 2 7 7 8 9 100\012out uint8 25,8 : 0 0 0 0 0 0 0 0 1 2 4 128 128 0 0 0 2 4 8 0 0 0 0 0 3 6 12 128 128 0 0 0 7 14 28 128 128 0 0 0 10 20 40 0 0 0 0 0 255 254 252 128 128 0 0 0 254 252 248 0 0 0 0 0 127 254 252 128 128 0 0 0 58 116 232 0 0 0 0 0 17 34 68 128 128 0 0 0 31 62 124 128 128 0 0 0 83 166 76 128 128 0 0 0 26 52 104 0 0 0 0 0 24 48 96 0 0 0 0 0 16 32 64 0 0 0 0 0 7 14 28 128 128 0 0 0 184 112 224 0 0 0 0 0 223 190 124 128 128 0 0 0 4 8 16 0 0 0 0 0 21 42 84 128 128 0 0 0 133 10 20 128 128 0 0 0 168 80 160 0 0 0 0 0 63 126 252 128 128 0 0 0 97 194 132 128 128 0 0 0\012case uint16/every-distance\012tol 0\012in x1 uint16 25,1 : 0 1 2 3 7 10 65535 65534 32767 67 42 8 86 96 64 97 68 1089 19672 52450 55303 37217 11864 37876 1560\012in x2 uint16 8 : 0 1 2 7 15 16 17 100\012out uint16 25,8 : 0 0 0 0 0 0 0 0 1 2 4 128 32768 0 0 0 2 4 8 256 0 0 0 0 3 6 12 384 32768 0 0 0 7 14 28 896 32768 0 0 0 10 20 40 1280 0 0 0 0 65535 65534 65532 65408 32768 0 0 0 65534 65532 65528 65280 0 0 0 0 32767 65534 65532 65408 32768 0 0 0 67 134 268 8576 32768 0 0 0 42 84 168 5376 0 0 0 0 8 16 32 1024 0 0 0 0 86 172 344 11008 0 0 0 0 96 192 384 12288 0 0 0 0 64 128 256 8192 0 0 0 0 97 194 388 12416 32768 0 0 0 68 136 272 8704 0 0 0 0 1089 2178 4356 8320 32768 0 0 0 19672 39344 13152 27648 0 0 0 0 52450 39364 13192 28928 0 0 0 0 55303 45070 24604 896 32768 0 0 0 37217 8898 17796 45184 32768 0 0 0 11864 23728 47456 11264 0 0 0 0 37876 10216 20432 64000 0 0 0 0 1560 3120 6240 3072 0 0 0 0\012case uint32/every-distance\012tol 0\012in x1 uint32 25,1 : 0 1 2 3 7 10 4294967295 4294967294 2147483647 50 59 77 22 92 18 35 59 3872603644 1828387500 2269400809 165126430 2337753222 3188606756 1075801085 171112912\012in x2 uint32 8 : 0 1 2 7 31 32 33 100\012out uint32 25,8 : 0 0 0 0 0 0 0 0 1 2 4 128 2147483648 0 0 0 2 4 8 256 0 0 0 0 3 6 12 384 2147483648 0 0 0 7 14 28 896 2147483648 0 0 0 10 20 40 1280 0 0 0 0 4294967295 4294967294 4294967292 4294967168 2147483648 0 0 0 4294967294 4294967292 4294967288 4294967040 0 0 0 0 2147483647 4294967294 4294967292 4294967168 2147483648 0 0 0 50 100 200 6400 0 0 0 0 59 118 236 7552 2147483648 0 0 0 77 154 308 9856 2147483648 0 0 0 22 44 88 2816 0 0 0 0 92 184 368 11776 0 0 0 0 18 36 72 2304 0 0 0 0 35 70 140 4480 2147483648 0 0 0 59 118 236 7552 2147483648 0 0 0 3872603644 3450239992 2605512688 1772027392 0 0 0 0 1828387500 3656775000 3018582704 2105366016 0 0 0 0 2269400809 243834322 487668644 2720494720 2147483648 0 0 0 165126430 330252860 660505720 3956313856 0 0 0 0 2337753222 380539148 761078296 2879668992 0 0 0 0 3188606756 2082246216 4164492432 119771648 0 0 0 0 1075801085 2151602170 8237044 263585408 2147483648 0 0 0 171112912 342225824 684451648 427616256 0 0 0 0\012case uint64/every-distance\012tol 0\012in x1 uint64 25,1 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 65 2 23 35 7 25 75 94 2818024760549019087 1591451137247348730 473796454270006890 6347570878210737730 779234684503397560 2264406908458089370 3170028243807291605 6977927629216905908\012in x2 uint64 8 : 0 1 2 7 63 64 65 100\012out uint64 25,8 : 0 0 0 0 0 0 0 0 1 2 4 128 9223372036854775808 0 0 0 2 4 8 256 0 0 0 0 3 6 12 384 9223372036854775808 0 0 0 7 14 28 896 9223372036854775808 0 0 0 10 20 40 1280 0 0 0 0 18446744073709551615 18446744073709551614 18446744073709551612 18446744073709551488 9223372036854775808 0 0 0 18446744073709551614 18446744073709551612 18446744073709551608 18446744073709551360 0 0 0 0 9223372036854775807 18446744073709551614 18446744073709551612 18446744073709551488 9223372036854775808 0 0 0 65 130 260 8320 9223372036854775808 0 0 0 2 4 8 256 0 0 0 0 23 46 92 2944 9223372036854775808 0 0 0 35 70 140 4480 9223372036854775808 0 0 0 7 14 28 896 9223372036854775808 0 0 0 25 50 100 3200 9223372036854775808 0 0 0 75 150 300 9600 9223372036854775808 0 0 0 94 188 376 12032 0 0 0 0 2818024760549019087 5636049521098038174 11272099042196076348 10219031949792962432 9223372036854775808 0 0 0 1591451137247348730 3182902274494697460 6365804548989394920 791560756855569664 0 0 0 0 473796454270006890 947592908540013780 1895185817080027560 5305713925432227072 0 0 0 0 6347570878210737730 12695141756421475460 6943539439133399304 832333167754158336 0 0 0 0 779234684503397560 1558469369006795120 3116938738013590240 7508319247887129600 0 0 0 0 2264406908458089370 4528813816916178740 9057627633832357480 13142923176992165120 0 0 0 0 3170028243807291605 6340056487614583210 12680112975229166420 18381989659432741504 9223372036854775808 0 0 0 6977927629216905908 13955855258433811816 9464966443158072016 7731021001705478656 0 0 0 0\012case mixed/int8+int64\012tol 0\012in x1 int8 12 : 127 -128 -1 25 63 72 27 1 54 12 50 -10\012in x2 int64 12 : 7 4 9 9 7 2 7 9 3 1 5 10\012out int64 12 : 16256 -2048 -512 12800 8064 288 3456 512 432 24 1600 -10240\012case mixed/uint8+int16\012tol 0\012in x1 uint8 12 : 255 0 84 23 78 21 26 82 13 95 55 78\012in x2 int16 12 : 7 4 2 3 0 2 9 6 10 10 8 1\012out int16 12 : 32640 0 336 184 78 84 13312 5248 13312 31744 14080 156\012case mixed/uint8+uint64\012tol 0\012in x1 uint8 12 : 255 0 31 12 15 84 93 26 75 74 3 44\012in x2 uint64 12 : 3 0 3 5 2 3 5 10 3 1 5 9\012out uint64 12 : 2040 0 248 384 60 672 2976 26624 600 148 96 22528\012case mixed/int32+uint32\012tol 0\012in x1 int32 12 : 2147483647 -2147483648 -86 59 -36 33 -5 64 -23 19 -2 -82\012in x2 uint32 12 : 3 0 11 4 5 8 5 10 3 5 3 10\012out int64 12 : 17179869176 -2147483648 -176128 944 -1152 8448 -160 65536 -184 608 -16 -83968\012case number/int8/array-3\012tol 0\012in x1 int8 2,3 : 127 -128 4 -74 -66 -77\012arg x2 int 3\012out int8 2,3 : -8 0 32 -80 -16 -104\012case number/int8/3-array\012tol 0\012arg x1 int 3\012in x2 int8 2,3 : 127 -128 4 -74 -66 -77\012out int8 2,3 : 0 0 48 0 0 0\012case number/int16/array-3\012tol 0\012in x1 int16 2,3 : 32767 -32768 91 17 -44 93\012arg x2 int 3\012out int16 2,3 : -8 0 728 136 -352 744\012case number/int16/3-array\012tol 0\012arg x1 int 3\012in x2 int16 2,3 : 32767 -32768 91 17 -44 93\012out int16 2,3 : 0 0 0 0 0 0\012case number/int32/array-3\012tol 0\012in x1 int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012arg x2 int 3\012out int32 2,3 : -8 0 192 440 176 -680\012case number/int32/3-array\012tol 0\012arg x1 int 3\012in x2 int32 2,3 : 2147483647 -2147483648 24 55 22 -85\012out int32 2,3 : 0 0 50331648 0 12582912 0\012case number/int64/array-3\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012arg x2 int 3\012out int64 2,3 : -8 0 -616 96 584 248\012case number/int64/3-array\012tol 0\012arg x1 int 3\012in x2 int64 2,3 : 9223372036854775807 -9223372036854775808 -77 12 73 31\012out int64 2,3 : 0 0 0 12288 0 6442450944\012case number/uint8/array-3\012tol 0\012in x1 uint8 2,3 : 255 0 93 45 10 28\012arg x2 int 3\012out uint8 2,3 : 248 0 232 104 80 224\012case number/uint8/3-array\012tol 0\012arg x1 int 3\012in x2 uint8 2,3 : 255 0 93 45 10 28\012out uint8 2,3 : 0 3 0 0 0 0\012case number/uint16/array-3\012tol 0\012in x1 uint16 2,3 : 65535 0 2 63 59 11\012arg x2 int 3\012out uint16 2,3 : 65528 0 16 504 472 88\012case number/uint16/3-array\012tol 0\012arg x1 int 3\012in x2 uint16 2,3 : 65535 0 2 63 59 11\012out uint16 2,3 : 0 3 12 0 0 6144\012case number/uint32/array-3\012tol 0\012in x1 uint32 2,3 : 4294967295 0 82 57 10 76\012arg x2 int 3\012out uint32 2,3 : 4294967288 0 656 456 80 608\012case number/uint32/3-array\012tol 0\012arg x1 int 3\012in x2 uint32 2,3 : 4294967295 0 82 57 10 76\012out uint32 2,3 : 0 3 0 0 3072 0\012case number/uint64/array-3\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 23 38 95 26\012arg x2 int 3\012out uint64 2,3 : 18446744073709551608 0 184 304 760 208\012case number/uint64/3-array\012tol 0\012arg x1 int 3\012in x2 uint64 2,3 : 18446744073709551615 0 23 38 95 26\012out uint64 2,3 : 0 3 25165824 824633720832 0 201326592\012"}
;
string_0_sysvq0asl const bitwiseLeftShiftCases_0_bitzl3cqt = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I8682589851166076696_bitzl3cqt)}
;
