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
LongString_0_sysvq0asl const strlit_0_I13904283606187589482_rea0p3i9v1 = {
  .fullLen_0 = IL64(6384), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function real\012case complex128/edges\012tol 0\012in x complex128 49 : 0000000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 bff8000000000000 0000000000000000 7ff0000000000000 0000000000000000 fff0000000000000 0000000000000000 7ff8000000000000 8000000000000000 0000000000000000 8000000000000000 8000000000000000 8000000000000000 3ff0000000000000 8000000000000000 bff8000000000000 8000000000000000 7ff0000000000000 8000000000000000 fff0000000000000 8000000000000000 7ff8000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 bff8000000000000 3ff0000000000000 7ff0000000000000 3ff0000000000000 fff0000000000000 3ff0000000000000 7ff8000000000000 bff8000000000000 0000000000000000 bff8000000000000 8000000000000000 bff8000000000000 3ff0000000000000 bff8000000000000 bff8000000000000 bff8000000000000 7ff0000000000000 bff8000000000000 fff0000000000000 bff8000000000000 7ff8000000000000 7ff0000000000000 0000000000000000 7ff0000000000000 8000000000000000 7ff0000000000000 3ff0000000000000 7ff0000000000000 bff8000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 fff0000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 0000000000000000 fff0000000000000 8000000000000000 fff0000000000000 3ff0000000000000 fff0000000000000 bff8000000000000 fff0000000000000 7ff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000 0000000000000000 7ff8000000000000 8000000000000000 7ff8000000000000 3ff0000000000000 7ff8000000000000 bff8000000000000 7ff8000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000\012out float64 49 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 bff8000000000000 bff8000000000000 bff8000000000000 bff8000000000000 bff8000000000000 bff8000000000000 bff8000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000 7ff8000000000000\012case complex128/2x3x4\012tol 0\012in x complex128 2,3,4 : bff72a92db9712fc bff9a66e9078799a 3ff8c62b3d002be8 bffa905efed4f77e 3ff4df1d23d0ed1a bffe1eed90c71000 3fde570b34833b80 bffc696ea72985f2 bfe06558deb2a150 3fdd2ef4781fe040 3ffa0b7116200306 bfd89470c8e50980 bfae40e62937d740 bfe45dd78f6ba7a4 3feb6003ec7b0ad4 bfce6794e105a530 bff672fdca337d28 bfdce01e88f39290 bfe3bf929905e0fc 3fea7952ba7cd6cc bfcd8b7cc54f3c10 3ff96a7297f109c4 bfa5b5101475f1c0 bff5354cbb80eefa 3ff6b85407275bb6 bfc16656a878f710 3ff5f787054e976a 3ff1fca089b9ea70 3ffa5d20b821523a bfc8acedd34b1820 bff797bdb77f4442 bff67ea709b8aa04 bffaa0a688339670 bff271c2ba0816de bfcd259215f5f820 3ffef4df844fb882 bfe5debdf34fb40c bff2bf841d0ad208 bf50d387ffd8b000 bffef294b2eefc4c 3ffb73a91379e7d6 3faa5c8a522b10c0 3fdcdfb72400dd08 3fdfcaee4561a638 bfebe2f6e7690840 bff0c85a363cc5ce 3fe3e4c36e62eef0 bfe1e636c5c54d74\012out float64 2,3,4 : bff72a92db9712fc 3ff8c62b3d002be8 3ff4df1d23d0ed1a 3fde570b34833b80 bfe06558deb2a150 3ffa0b7116200306 bfae40e62937d740 3feb6003ec7b0ad4 bff672fdca337d28 bfe3bf929905e0fc bfcd8b7cc54f3c10 bfa5b5101475f1c0 3ff6b85407275bb6 3ff5f787054e976a 3ffa5d20b821523a bff797bdb77f4442 bffaa0a688339670 bfcd259215f5f820 bfe5debdf34fb40c bf50d387ffd8b000 3ffb73a91379e7d6 3fdcdfb72400dd08 bfebe2f6e7690840 3fe3e4c36e62eef0\012case float64/real\012tol 0\012in x float64 5 : bff72a92db9712fc 3ff8c62b3d002be8 3ff4df1d23d0ed1a 3fde570b34833b80 bfe06558deb2a150\012out float64 5 : bff72a92db9712fc 3ff8c62b3d002be8 3ff4df1d23d0ed1a 3fde570b34833b80 bfe06558deb2a150\012case complex64/edges\012tol 0\012in x complex64 49 : 00000000 00000000 00000000 80000000 00000000 3f800000 00000000 bfc00000 00000000 7f800000 00000000 ff800000 00000000 7fc00000 80000000 00000000 80000000 80000000 80000000 3f800000 80000000 bfc00000 80000000 7f800000 80000000 ff800000 80000000 7fc00000 3f800000 00000000 3f800000 80000000 3f800000 3f800000 3f800000 bfc00000 3f800000 7f800000 3f800000 ff800000 3f800000 7fc00000 bfc00000 00000000 bfc00000 80000000 bfc00000 3f800000 bfc00000 bfc00000 bfc00000 7f800000 bfc00000 ff800000 bfc00000 7fc00000 7f800000 00000000 7f800000 80000000 7f800000 3f800000 7f800000 bfc00000 7f800000 7f800000 7f800000 ff800000 7f800000 7fc00000 ff800000 00000000 ff800000 80000000 ff800000 3f800000 ff800000 bfc00000 ff800000 7f800000 ff800000 ff800000 ff800000 7fc00000 7fc00000 00000000 7fc00000 80000000 7fc00000 3f800000 7fc00000 bfc00000 7fc00000 7f800000 7fc00000 ff800000 7fc00000 7fc00000\012out float32 49 : 00000000 00000000 00000000 00000000 00000000 00000000 00000000 80000000 80000000 80000000 80000000 80000000 80000000 80000000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 3f800000 bfc00000 bfc00000 bfc00000 bfc00000 bfc00000 bfc00000 bfc00000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 7f800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 ff800000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000 7fc00000\012case complex64/2x3x4\012tol 0\012in x complex64 2,3,4 : bf7cfcae 3f74f4b1 3f0ec473 bf044918 3e8bfe4f 3e8ca1ea 3f1155cd 3fb76323 3eb9e8ba 3fe7fe4a bfe72bfd bd2231ee bfd6e9ae bfcda08f bf7b03bd 3fb819db bf1507ff bef173c3 3fdcef14 bdaee9f7 beff9188 bf949173 3f0ed190 3fede8e3 bf3b2c68 3f50b214 bf6d5d55 be24071c 3f63ad75 3f228930 bee1d385 3d8c0706 bf362fc7 bebcd00c 3ff12119 bf2f4bce 3fc88b79 3daa6ea2 3ea89f97 3fcaea0f bf6aa798 bf9a66c0 be86436f bfdc253d 3f21fa75 3ec99594 bf8718ad 3f9ebc29\012out float32 2,3,4 : bf7cfcae 3f0ec473 3e8bfe4f 3f1155cd 3eb9e8ba bfe72bfd bfd6e9ae bf7b03bd bf1507ff 3fdcef14 beff9188 3f0ed190 bf3b2c68 bf6d5d55 3f63ad75 bee1d385 bf362fc7 3ff12119 3fc88b79 3ea89f97 bf6aa798 be86436f 3f21fa75 bf8718ad\012case float32/real\012tol 0\012in x float32 5 : bf7cfcae 3f0ec473 3e8bfe4f 3f1155cd 3eb9e8ba\012out float32 5 : bf7cfcae 3f0ec473 3e8bfe4f 3f1155cd 3eb9e8ba\012"}
;
string_0_sysvq0asl const realCases_0_rea0p3i9v1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I13904283606187589482_rea0p3i9v1)}
;
