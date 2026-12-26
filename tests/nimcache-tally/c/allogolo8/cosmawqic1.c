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
LongString_0_sysvq0asl const strlit_0_I15336026616536371609_cosmawqic1 = {
  .fullLen_0 = IL64(10467), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function cos\012case float64/edges-and-random\012tol 2\012in x float64 64 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 bff2c19893996fc2 3fa2c7a0e6245680 bfda0f78b6e99eb8 bff5cd12157f88ce 3ff5145405fe1d74 bfe53a6090fc3fb4 bff233e397daff42 bfe46187386be074 bff9b9bfab27152c bfe1567db63649ec bfa35fd2e1669980 3fc7f41d08d6d510 bfe232c278895a64 bff70991350f511e bff7a5d3c52dc1d0 3fdc7a3a92533a00 3fd3c0cfb061af18 3fd97d289d68d0b0 3ffa9c5c2b2034c4 3fee35dbc04e07bc 40f5c0ffed3c6216 3e1a3bbe9a82d3f7 420ceb53eeaaf6f3 423f40f363ac1153 41faad27f5268dac 3e726714bea7d02c 3f65f3c091bc24cd c1fc367974c33a88 3e846d30b1a6d590 c03784dceef4de56 c229bf7e5074ce3d 3eabcd72d1694345 409cca3c7cc15d31 c058d1eb64477675 bd52fdcf196c5cb8 bd7ea750162cc611 c02134336b81c856 bf6e9eddf4cf1fcd 3f05fc48a19a1c23 c1323423075ada31\012out float64 64 : 3ff0000000000000 3ff0000000000000 3fe14a280fb5068c 3fe14a280fb5068c 3fefd712f9a817c1 3fec1528065b7d50 3fb21bd54fc5f9a7 bfe9a2f7ef858b7d bfe9a2f7ef858b7d bfefae04be85e5d2 3fee3d165991982d bff0000000000000 bfed2cec9a554007 bfefffe62ecfab75 bfefffe62ecfab75 3ff0000000000000 3ff0000000000000 3ff0000000000000 3fe14a280fb5068a bfdf1300d681503f bfe2f8c9f86fc08a fff8000000000000 fff8000000000000 7ff8000000000000 3fd8d610b72b35d6 3feffa7d6f4d397b 3fed622f98d4742b 3fca761614bd7b55 3fd00a5c34d62f0c 3fe9369f56158f62 3fdadc902264e2e1 3fe9b9e07ee65c47 bfa2f76e66b3f7a5 3feb6ab91f93a7e2 3feffa22b92e5997 3fef70f98aeb3975 3feaf69c4218f23c 3fc0b70f71c4d1df 3fb7b9be6ee8b9ed 3fece253a42198fd 3fee7ce663621e0b 3fed7edbab4fe3ee bfb79d7215f9b885 3fe2c48c688970e4 bfe15eb6df003647 3ff0000000000000 bfeb694a7b774233 bfcf17805d9990f3 bfea57adc0c8498f 3fefffffffffffeb 3feffff878698f5f 3fc54dd6574b7f71 3fefffffffffff98 bfa5fba5149ade5f bfeffcb5be5953b5 3feffffffffff3ec bf8eaca95d9a25d6 3fd41f1d602e5b35 3ff0000000000000 3ff0000000000000 bfe5c3d30ee69126 3feffff15986adc0 3fefffffff8728de 3fee0bc41bf6bf01\012case float32/edges-and-random\012tol 2\012in x float32 64 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 3fa7ee79 bf4d0db8 3fcdca9f 3fcf4e30 bfa2b584 3fc9ecd6 3f7cffbf 3dfe43c6 bdf32c0f 3ee97a23 bf2ad1aa bf23c931 3f1789ee bf67ca8b bd50814d bf8d9ff6 bfc85101 bff46e7f 3fe77dc8 3fbf5b98 2bc47a18 abb99e11 ce41a7c8 35898a6a 51fad032 d0a99a86 3103db73 c442e0c2 2d6b7d89 b1f49755 ce9e69b0 bc542d43 d36e13cc 392cf20c 2c202305 481c6804 c72ef575 459bbfaf 4d5f7745 d3aa0d40\012out float32 64 : 3f800000 3f800000 3f0a5140 3f0a5140 3f7eb898 3f60a940 3d90deaa bf4d17bf bf4d17bf bf7d7026 3f71e8b3 bf800000 bf696764 3f5a5f96 3f5a5f96 3f800000 3f800000 3f800000 3f0a513f bf66d965 bc91a6fe ffc00000 ffc00000 7fc00000 3e830bff 3f322cc7 bd174fbb bd47b665 3e972055 bbdcfaf0 3f0cd544 3f7e0791 3f7e3292 3f65d751 3f4917c9 3f4d5e6b 3f547162 3f1e0a41 3f7fab1c 3ee54bc5 3bbed95b beaa2db0 be712613 3d9b1e19 3f800000 3f800000 3f2896ac 3f800000 3f66e211 3f7ce2e0 3f800000 3f6c1a6c 3f800000 3f800000 3f6a6272 3f7ffa81 bef41c00 3f800000 3f800000 bdc8d6b9 bf794ab1 3e3397d6 bf4e9e3c be5701be\012case complex128/hard\012tol 0\012whole 4\012in x complex128 4 : 3ff0000000000000 4086300000000000 3ff0000000000000 c086300000000000 7ff0000000000000 0000000000000000 0000000000000000 7ff0000000000000\012out complex128 4 : 7fd57c636cf4f5f8 ffe0bb2c7615833c 7fd57c636cf4f5f8 7fe0bb2c7615833c fff8000000000000 0000000000000000 7ff0000000000000 8000000000000000\012case complex128/random\012tol 0\012whole 4\012in x complex128 60 : bfeee39e21df0d3c bfdadf1cb8a48220 3ff816f977408bd8 bff38e4a966c9d28 3ff7a12a0e173692 bfc1b3b57451efb0 bfe2d739d3eec03c bfe34736327936e4 bff5508646414264 bfee1f4ac9d277bc bfe9137c4635de48 3ff3978b8b25415e bfc1aaab9fbb16e0 3fdef411f74406b8 bf99122ce9131800 bffdd530a40f121e bfff85bf10e8fe66 bff3743eaf4715b6 3ff28ad8ef2443b4 bff26fd1a616ac00 3ff8b5bcafe9ca9e 3fe57c4d9814ed74 bfce608ca274cd60 3ff048e0f91260f2 bfdce804b0532900 bffb80164f0d599c 3ffcdf90d83f390e bfd59546a4369020 bfe7cdcb07b5ba34 bfe2962722808444 3fc0dc012b2eee30 bfe65ee2b77335d4 bfdc8c7cee768e38 3fd9606880b64c90 bfed8a0e108eaf8c 3ff9054cdd851b24 bff893923b6201e6 3fdc0dee4bfa5848 bfc58d22698b8260 bff97048e9cffd00 bffe0da35e1490dc bffdb0c33e97f210 bfd1904266afd468 bffcfbf5de4f5912 bff88d06d76af124 3ff0fcd906a1abf2 bff9b644469481ae bfdabc67782aa578 bfb0e97955913380 3fde436ebce251f0 bff79c6e481a1366 3fe4b839bbd2ec74 3fef8cca5983f124 bff6137cf7b20a04 bff9c369ca2fa53a bfdce1de209f0390 3fc21928e28b6b40 bfd3c979af96e1f8 bfb89b2a7e75b460 bfed55ba03941bd8 bfe9c6b544d184b8 bff0edd767351576 bfd4baa1a2480940 bfba498c1f30e620 bfde334046ca9d00 bff42cf5169dfea0 bfde7e8bfc048940 3ff011fbf7cd3c20 3febbff1f02f4c44 3fd1df22e7326ce8 3ff04a14fc99f838 3fd35811cd3c6368 bfdc82f9d1e0fe20 bfee8a31fb58efd4 bfc40de168eb7be0 3fda05e03390a248 bff02f2cde78d02a 3ffb13fb930babba 3ff71c4e2798ec38 bfb8265023b4c240 3ff89e62d8887242 3fe1a6007af54dd4 3fcee3bb73a410d0 bff77a01a6e3f10c bffcf7ac32fb4156 bfbda9a614e486e0 3ff528b27ecb1456 bfcbcc5464794a20 3fdb4b80d168b930 3ff6d72219c9727a bfd02efce702f568 bffb093ab57fed1a 3fd921d50572af58 3ff4be2ea21cc52a 3fa1a127c2b0e240 3ff789b2618bcc7c bfb60edf1a759ea0 bffe495a2587d61e bfe39946201e0874 bff1e464651740da bfd32a6765cda990 3fe5a65b9f4702fc bfc179368c634b10 bff62c6b34ed1746 3ff59adb2ec3a49c 3ff253aae5ae2db4 bfe047f6adf8dfc8 3ffa81c0efa8daa6 bfddae04aeb87ae0 bfa08567ecb4b200 bf426e828fccc000 bfef7d7d23aeaf18 3feb61099ce730d0 3f9cffb37c2a6e80 3ff02d02040469be bff7387cecb464bc 3ff553fbdd5c257e 3ff099ad4129eca6 3ffdb047f810ddda 3ff4a905a2b9c6be\012out complex128 60 : 3fe3d7cf2b83fb57 bfd6bfbd4908fa25 3fbec3164664c040 3ff8bfbef843d34b 3fb83ee9d233a60a 3fc1ae1e993faa10 3fef96c8d6cec3cc bfd6bb169c7f71a2 3fd65725763d2728 bff0e4af277c73bb 3ff4f25ed9fba218 3ff18db18153d597 3ff1bcded76d2472 3fb1b4e2b434aa56 400a6c8cf1cc3dc1 bfb3bc3f5ddf8160 bfe6d47d9076c87a bff6ad786c96ebd3 3fe64cdcfce76b5d 3ff4e3c9de519cf1 3fa0b1df6ca24124 bfe720ea770d6a48 3ff85386df15a991 3fd21935ab0c1b7e 4004b7faf4ddd484 bff2d976a812a5f6 bfcf5ad89f754ddd 3fd5656e4c0b2740 3feba1d812dfb53e bfda9c5e6b23a65e 3ff3e5d13dd959e0 3fb977470ab8c027 3fef2b005ab3e5b4 3fc679803d1633ca 3ff8114ddc6cde67 3ffd23e89d91470c 3fa38903b10c61d8 3fdcf1ac2692ea66 400423e345904af4 bfd9333279ea21cb bfefbc14c2289115 c007c984e8ce115e 40083125d85380f3 bfe9d38ac234a499 3fae2184d3f9e9ca 3ff459c396480f76 bfa42c17b1ca3ffd bfdb809b56aa99bb 3ff1c894d38bd456 3fa095bc58aaf58d 3fbd963360f4f8a8 3fe619045c40ade2 3ff2a9b710d8c1dc 3ff8d433970c765f bfa6435a082ad5fc bfddd977e4e3e520 3ff09a7b9899a953 3fa6aa1dc6d8f117 3ff7199a00b64250 bfb9cfcfc6be762a 3ff1e3989af45d67 bfed3c5bd411fde4 3fee7f07a704dd24 bfa0c2fe0748f52c 3ffb2a3d3f7f09e0 bfe79ab2c39edc2c 3ff6034e77ab0939 3fe15905c49cea60 3fe58409cba82ae8 bfcb9c2fde1cd000 3fe192b66777f992 bfd0b7329bdd5b20 3ff5873a6da54086 bfde8033eef3da6a 3ff120ea19d0b396 3fb0b16c56df47be 3ff7d6f451392a6b 4001cb6e45a78fa1 3fc034c977494d5d 3fb7fe1a537a915c 3fa3030e49c52c5f bfe28c18e589eced 4001be15d07df4e2 3fdf687d7ed4245f bfce96d4bc9a571e bfbce11c5ad43cf9 3fd01ac8873d822c 3fcb285412b920c6 40000db819b6b080 bfea00605e9340bb 4005b2b9ad475597 bfe4f31454fc2032 3ffd0b7e4040d3a1 bfe4b632ab1efc3c 400252fe985f6a85 bfb22ca0a82d60a4 400b0e6e73e76517 bfd1ddf54e0c52c9 3ff62ab51f3bf8a8 bfe922aeed3849d4 3ff2ec1c126ddf8c 3fcb8a9fc94ad194 4000d5cd0f58bc62 bfd0527e33d4708e 3fd83a7706e79ea6 bff60eebb200d7cc 4002fa65569deeb7 3ff3af0b8d9b10ba 3feca299d40f9015 bf8d9098d15fb8c1 3ff8649156da81c6 bf4535e620b6fd81 3fe4fe37036c576e bf95e55b90075795 3ff3210e422f84b1 3ffb592aa9a0714e 3fd7f1bb8060d13e bff32ffaee76d066 bfe19583821cad02 bff9d10ab50b178f\012case complex64/hard\012tol 0\012whole 4\012in x complex64 4 : 3f800000 42b20000 3f800000 c2b20000 7f800000 00000000 00000000 7f800000\012out complex64 4 : 7eb67e35 ff0e1ba6 7eb67e35 7f0e1ba6 ffc00000 00000000 7f800000 80000000\012case complex64/random\012tol 0\012whole 4\012in x complex64 60 : 3d19ac3c be75d33b 3f6c2081 3f8e7315 3ffb6cde bf949f05 bf4ada28 bfd14aa4 bfd110a1 bdd20428 3e5a6dfd 3fba1cf9 bf08a490 bf95145e 3f396b62 bfc2ed29 bf7056b8 bfa81c71 be969f3e bfe2c33c bfd23eb1 bfa924c3 3d992ba8 3ff842f9 3fb91c04 3ed209f6 3fbcd55a bf1599aa bf572f45 bfc16dd0 beabd75e bf87c7e7 bfa147ab 3eaea58d bf0cc8b9 3f809353 3fb49378 bfc0ad29 bf85b46e bf11cef4 bf90ac9b bec46618 bf8b62f4 be867fa5 3d14681a bf0c604b bfcbae76 3dbbec14 bfa540a0 3f8d3fef bf5ccf4b be95e710 bfa107a3 bf84ca09 3f245ea3 3f548289 bff7f5d9 bf961578 3fac724b 3eb2c056 be892829 3f174870 3fb52869 bfcf71fe bf83379a 3f7cbe8c 3eec9f48 3fffaf3c 3f2f3049 3fa1cc58 bf84cf67 beb44eef bfde2e3a 3fb9d66e bf98cb21 3f5344f6 3ea27cbc be8741ea bfe29fea 3ff38620 bef46220 bf81d9d0 bf9da53c 3f97bb4e bf828e39 bfdcd714 3f2acf7e bf6c23e3 bf9f5b4a bc285827 bfed4c7c bf1b72b1 bf4bfd0e be87a01c bf27d684 3df2db30 bf90f149 be37b0b5 3f9f9ee3 bf75dabc be928f90 bf30f561 3fe7b082 3fb898b9 bfdec6b8 bfaa5cf9 3fe60ac9 bfb49e50 3ff1032e 3f3955cc 3f5dcfd2 bf214e33 3facee70 3f0c0d4e 3ecbc351 3faa2138 3e7007f1 3ff5ca7c bf18d592 bfedb9e5\012out complex64 60 : 3f839d09 3c14f395 3f8252c6 bf8a77f4 bf2c1506 3faa4105 3fef48d0 bfe0e369 bd80a370 bdd1f932 400d2b90 bedb4d87 3fc1c63e bf3c64e5 3fe63f1c 3fb93385 3f96c27d bfb224ae 40394a1a bf53edab be135f36 bfde4707 40628b45 be824caa 3e0a26d7 bed64e05 3de5ad17 3f1d8a2f 3fcae4e2 bfcd9218 3fc37a46 bed65f33 3ea5c6bf 3ea985d3 3fa8f874 3f1e2a45 3ec0dd17 400751d2 3f160233 bf050291 3eea961d beb60961 3ef57fdb be711f12 3f93a23a 3caaff8c bca858a5 3dbc2588 3eec8e04 3fa509cd 3f2db83a be66f7c5 3efa2e5d bf96431f 3f8be79c bf0e63e6 bf225194 bfae8297 3e70ff90 beb1dd95 3f919f47 3e29a90d 3ed051af 40199a26 3f4b0b61 3f7ce3b4 4057028b bfce76cd 3fbd8b4c bf83c7b1 3f0a477f be9e81bf bebd6c8e 3ffeda65 3f003aca 3f5b7e4d 3f7bc0a3 3daacd94 bf2dfe99 404d8c63 3fb163a3 bf0cd8f6 3f185de3 3fb30823 3fc207a2 c0143a2b 3f927240 3f27bf86 3ea3e4db bc1f7d7b beaa34a8 bf1e9a6f 3f3940bc be44428d 3f4c5a37 3d946776 3edcdc7f be2735bc 3ef3f3eb 3f874caf 3f995081 be5829ed bf077d0e bff84bef beaeff0c bfde1340 bef9a653 3ff0847b bec840bf bf403290 3f47c778 3f0337a9 3e80be23 bf0f9ab1 3fee8006 bf2e45b5 4058ea37 bf467a48 402da9fa bfe0dd68\012"}
;
string_0_sysvq0asl const cosCases_0_cosmawqic1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I15336026616536371609_cosmawqic1)}
;
