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
LongString_0_sysvq0asl const strlit_0_I6352453029987153203_optim0j43 = {
  .fullLen_0 = IL64(18056), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012scipy 1.18.1\012scikit-learn 1.10.0\012function lbfgsb\012case bowl\012in start float64 4 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000\012answer x float64 4 : 3feffffffdbd7f50 3ffffffff35a4b7c 4007ffffffda6e2c 400fffffffef3f24\012answer value float64 - : 3d196a3e7c45e7c7\012answer steps int64 - : 16\012answer evaluations int64 - : 18\012answer stop str slope\012answer heights float64 16 : 40c35cafb9a607a2 4083a6b15df94b58 408010deaecd0ef2 403c2738c9eb979f 4036fbdca20239c2 3fe89cc8b76aa711 3fe3cb5e6500af3b 3fc6f145fd1464fb 3fa6d0138fd79197 3f594f45d575002d 3f0104b47fd8ab90 3e792666d9e97152 3e623b0e287a5094 3e3707222b2e984e 3d97504485935bda 3d196a3e7c45e7c7\012answer lowest float64 4 : 3ff0000000000000 4000000000000000 4008000000000000 4010000000000000\012end\012case rosenbrock\012in start float64 2 : bff3333333333333 3ff0000000000000\012answer x float64 2 : 3feffffdc9c9e89e 3feffffbd97b5abb\012answer value float64 - : 3d88b243f5184b77\012answer steps int64 - : 36\012answer evaluations int64 - : 44\012answer stop str loss\012answer heights float64 36 : 4010e69d3cbdb120 4010825483d37e0b 40107b68d5799f06 40107659388d568c 401059a5669735a6 401020c6661de696 400f57bd448a0c2f 400e3513fa481dde 400bc52503be8dca 40076c9b273d2563 4003bc18696e596c 3fffe058e35aec62 3ffb61407f51ee4e 3ff21df80cd107bc 3ff1848a544ccc90 3ff0cc64978c0d97 3fecaa6391844974 3fe772fca4dd7372 3fe1bb36fb129fd9 3fd987f42bc2530d 3fd5463fb84208dd 3fd1240de2819b22 3fc5de927b8501b1 3fc063b7627cd04b 3fb6b42a6ef98b89 3faab0ea80b50aba 3fa2e58108e17446 3f90fa015f82dcf5 3f7f3b47483fe9c2 3f6bda57f64e3e06 3f583415e57b3a7c 3f28ca0979eb2e77 3ef0b1770b8a128a 3ea169be60439f14 3e0234a9c4298aa5 3d88b243f5184b77\012answer lowest float64 2 : 3ff0000000000000 3ff0000000000000\012end\012case rosenbrock-ten\012in start float64 10 : bff3333333333333 3ff0000000000000 bff3333333333333 3ff0000000000000 bff3333333333333 3ff0000000000000 bff3333333333333 3ff0000000000000 bff3333333333333 3ff0000000000000\012answer x float64 10 : 3ff000001fe82145 3ff0000023557bb5 3ff000000d8deecf 3feffffff7a42ba3 3fefffffd8616343 3fefffffd12cc466 3fefffffd7429f35 3fefffffcbb4e865 3fefffffa81c24f5 3fefffff0ffad237\012answer value float64 - : 3da6f66d8413ddab\012answer steps int64 - : 71\012answer evaluations int64 - : 88\012answer stop str loss\012answer heights float64 71 : 40861af738d02210 40727545359e05d1 405db7a842db97be 4043b9246cfc896e 403093989de5a818 402491551028ebb6 4023370944a87950 40231ce421d77ed7 4023180c80bbffee 402316e0fd922c3d 40231210abf6a4d0 4023069f0cf6095d 4022fa23002bd907 4022f00deeabfc65 4022d8cd8fb07b8c 4022aa5d7f99b6df 40223626befa7901 4021e4c208c1f0b3 40216f6352a7746a 4020e1b6773b48f8 401f7b1bbaf6a100 401ef64ce9d55d10 401d6282b5faf88e 401c61c2e0bf1f98 401b0dd53b6b365a 401a843589742d1e 401863eb091b2bea 4017adc4e2dd98fb 4016d1d0e6930f7f 4015e7573bc8f75e 401469d29bda344f 40134da1affcbfa6 40126c20d846eae5 401205d31d219535 40109bc67f7af3a2 400e14b805294d96 400bf7ee334bb787 400ad216670363b8 4007cf63909b5944 40061e87a3f156e1 4004d43b6c941d76 4003e6f1d6fc0cf7 4000b9bb34996d95 3fff07212e6ca578 3ffb05e3a543f616 3ff58656d057bc28 3ff372a0ffb6a5f0 3fee6d4206daf37f 3fe5f988a5a7a8d0 3fe187c43161413d 3fdac5aa1aa8763f 3fd395e5f4f4551f 3fcb886e521e249a 3fc68e90db18b619 3fb915d7cd89149c 3fb226e3d4e14e9e 3fa3c16ea03f64de 3f9a71b34247e153 3f8c2d95d7c3c238 3f83dd95ce95e3c1 3f684d6c6435eea0 3f5698b4b112d2b6 3f2d8af97d62e57a 3f0caf559b4d8eeb 3ee17ceeb2b5b30d 3ec3f9d3d98f239f 3e9fca6db9e06ac3 3e7623b00e1049c4 3e2b18fb3620033f 3df090d1dbd2876e 3da6f66d8413ddab\012answer lowest float64 10 : 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012end\012case quartic\012in start float64 2 : 3ff0000000000000 4000000000000000\012answer x float64 2 : 3f8680dba1e85884 3f88b01dd6cfc4b4\012answer value float64 - : 3e6329ac3a43470f\012answer steps int64 - : 17\012answer evaluations int64 - : 18\012answer stop str slope\012answer heights float64 17 : 3ff9eb9ac86ba9b0 3fec3394322ec764 3fcdd35a1a70d204 3fb4ecf8a337f40c 3f9a60360f3efc68 3f8153e3895ea458 3f6668272c9f3ba0 3f4d273f3fb16960 3f32ebb83b45454c 3f1894f5e0b7f223 3effecf45d70c56a 3ee4bc023de1033c 3ecaee52e4f78188 3eb17d723fc00ed3 3e96b79dcfb67872 3e7d81bf1f484dd2 3e6329ac3a43470f\012answer lowest float64 2 : 0000000000000000 0000000000000000\012end\012case exponentials\012in start float64 2 : c034000000000000 4020000000000000\012answer x float64 2 : 3ff193ea8872c25d 3ff193ea74e567f5\012answer value float64 - : bfe2eefdc01c2458\012answer steps int64 - : 22\012answer evaluations int64 - : 31\012answer stop str slope\012answer heights float64 22 : 4091be85d3e7d055 408473fb8bd725bc 4075179c5c5a20ee 406870d545abd7e0 405ea436c3571016 4055e03e957cc3a2 4051a3112604f1ca 404f395cce3dce0c 404d17c6c74d75e9 404b69fc9908481d 4048b8ad66071516 4040aba9a4a5d846 402f1ee0e71d6692 402bae8e3c306002 402480d1d7863ffc bfda7a06a3c87ff0 bfe12ce599ce64fc bfe2db176cf83b04 bfe2eee82d6d3ec4 bfe2eefdac6d25c4 bfe2eefdc011bdf0 bfe2eefdc01c2458\012answer lowest float64 2 : 3ff193ea7aad030b 3ff193ea7aad030b\012end\012case waves\012in start float64 4 : 3ff0000000000000 4000000000000000 c022000000000000 4034000000000000\012answer x float64 4 : bff82a5f88f2b5ee 40121ee64ddea0f4 c01e307084e42325 40308e14de04a3f5\012answer value float64 - : 400b239c0ca7afb1\012answer steps int64 - : 10\012answer evaluations int64 - : 14\012answer stop str slope\012answer heights float64 10 : 40179c561205bab2 40137ab434e4be22 40109d5d5a39da88 400df93c2dc64851 400c4d6629ba3bf4 400b321c4f147bfb 400b23bedb5798f8 400b239c69d8ca68 400b239c0cc3c27a 400b239c0ca7afb1\012answer lowest float64 4 : bff82a603dab14be 40121ee6487ede78 c01e3070ab9c20db 40308e1504d42f69\012end\012case at-the-bottom\012in start float64 2 : 3ff0000000000000 4000000000000000\012answer x float64 2 : 3ff0000000000000 4000000000000000\012answer value float64 - : 0000000000000000\012answer steps int64 - : 0\012answer evaluations int64 - : 1\012answer stop str slope\012answer heights float64 0 :\012answer lowest float64 2 : 3ff0000000000000 4000000000000000\012end\012case five-steps\012in start float64 2 : bff3333333333333 3ff0000000000000\012arg maxiter int 5\012answer x float64 2 : bff05797f72f6e64 3ff0a0f326ff4d8c\012answer value float64 - : 401059a5669735a6\012answer steps int64 - : 5\012answer evaluations int64 - : 7\012answer stop str steps\012answer heights float64 5 : 4010e69d3cbdb120 4010825483d37e0b 40107b68d5799f06 40107659388d568c 401059a5669735a6\012answer lowest float64 2 : 3ff0000000000000 3ff0000000000000\012end\012case ten-looks\012in start float64 2 : bff3333333333333 3ff0000000000000\012arg maxfun int 10\012answer x float64 2 : bfe9313a3a676318 3fe226169db3d7d3\012answer value float64 - : 400bc52503be8dca\012answer steps int64 - : 9\012answer evaluations int64 - : 11\012answer stop str looks\012answer heights float64 9 : 4010e69d3cbdb120 4010825483d37e0b 40107b68d5799f06 40107659388d568c 401059a5669735a6 401020c6661de696 400f57bd448a0c2f 400e3513fa481dde 400bc52503be8dca\012answer lowest float64 2 : 3ff0000000000000 3ff0000000000000\012end\012case two-tries\012in start float64 2 : bff3333333333333 3ff0000000000000\012arg maxls int 2\012answer x float64 2 : 3ff0000002c79e34 3ff0000005780286\012answer value float64 - : 3ca119b2b09c7440\012answer steps int64 - : 38\012answer evaluations int64 - : 45\012answer stop str slope\012answer heights float64 38 : 4010e69d3cbdb120 4010825483d37e0b 40107b68d5799f06 40107659388d568c 401059a5669735a6 401020c6661de696 400f57bd448a0c2f 400e3513fa481dde 400bc52503be8dca 40076c9b273d2563 4003bc18696e596c 3fffe058e35aec62 3ffb61407f51ee4e 3ff89ba5a6cab04a 3ff8315c77882790 3ff6a63fb8be87d9 3ff567ae35cca780 3ff331ad2cfd52c5 3fed3720b2d663a8 3fe73f41e59d1f14 3fdfe8a99d72b825 3fd846135873c169 3fd583605784c7b6 3fc95369a4411d17 3fc3eb759063fa3e 3fb12dfe5a9db92a 3fac1f2f54f96c17 3fa275a1a78d20a8 3f8f92f5f96b8e30 3f85b66b59187370 3f70210c85519a2f 3f5712f73befbf40 3f368f02af7c0237 3f01e82e1a229c89 3eb6f10b9b754c51 3e33bd5b8776fccb 3d87e7d1ebda54b0 3ca119b2b09c7440\012answer lowest float64 2 : 3ff0000000000000 3ff0000000000000\012end\012case one-try\012in start float64 2 : bff3333333333333 3ff0000000000000\012arg maxls int 1\012answer x float64 2 : bff3333333333333 3ff0000000000000\012answer value float64 - : 4038333333333332\012answer steps int64 - : 0\012answer evaluations int64 - : 2\012answer stop str stuck\012answer heights float64 0 :\012answer lowest float64 2 : 3ff0000000000000 3ff0000000000000\012end\012case barrier\012in start float64 1 : 4024000000000000\012answer x float64 1 : 4014000000000000\012answer value float64 - : 400b1fdf04093966\012answer steps int64 - : 2\012answer evaluations int64 - : 5\012answer stop str loss\012answer heights float64 2 : 400b1fdf04093966 400b1fdf04093966\012answer lowest float64 1 : 3ff0000000000000\012end\012function search\012case slow-return-0.001\012arg scale float 3f50624dd2f1a9fc\012answer looks float64 6 : 0000000000000000 3ff0000000000000 4014000000000000 4035000000000000 4055400000000000 4075500000000000\012answer steps int64 - : 1\012answer x float64 1 : 4075500000000000\012end\012case slow-return-0.1\012arg scale float 3fb999999999999a\012answer looks float64 3 : 0000000000000000 3ff0000000000000 4014000000000000\012answer steps int64 - : 1\012answer x float64 1 : 4014000000000000\012end\012case slow-return-10\012arg scale float 4024000000000000\012answer looks float64 2 : 0000000000000000 3ff0000000000000\012answer steps int64 - : 1\012answer x float64 1 : 3ff0000000000000\012end\012case slow-return-1000\012arg scale float 408f400000000000\012answer looks float64 5 : 0000000000000000 3ff0000000000000 3fd54d2cba4ad65f 3fbc5c5434acbc19 3fa2e2eeb3136cac\012answer steps int64 - : 1\012answer x float64 1 : 3fa2e2eeb3136cac\012end\012case flat-start-0.001\012arg scale float 3f50624dd2f1a9fc\012answer looks float64 4 : 0000000000000000 3ff0000000000000 4014000000000001 40146dc5d638865a\012answer steps int64 - : 1\012answer x float64 1 : 40146dc5d638865a\012end\012case flat-start-0.1\012arg scale float 3fb999999999999a\012answer looks float64 8 : 0000000000000000 3fefffffffffffff 4014000000000000 4035000000000000 4026a50e5c506fbe 4030062a73b9214f 402fb1dc29b0d21c 4030062a73b9214f\012answer steps int64 - : 1\012answer x float64 1 : 4030062a73b9214f\012end\012case flat-start-10\012arg scale float 4024000000000000\012answer looks float64 6 : 0000000000000000 3ff0000000000000 3fcd878b711959c3 3fb19833c37099ce 3fc40bee96bc2d54 3fc4a36d2e458a2e\012answer steps int64 - : 1\012answer x float64 1 : 3fc4a36d2e458a2e\012end\012case flat-start-1000\012arg scale float 408f400000000000\012answer looks float64 10 : 0000000000000000 3ff0000000000000 3fcc742f1bcd9838 3fa9548041bc1b0c 3f86ab874b98adff 3f64d5d498a267ec 3f4798c3ebb13196 3f5ab340c6f93811 3f562370a07fb168 3f5a221574912477\012answer steps int64 - : 1\012answer x float64 1 : 3f5a221574912477\012end\012case bumpy-0.001\012arg scale float 3f50624dd2f1a9fc\012answer looks float64 11 : 0000000000000000 3ff0000000000000 4014000000000000 4035000000000000 4055400000000000 407054042ff74913 408e320a77ea36af 40ad948afde91fd1 409911b438dec702 4090f18f01158e95 408f260430082b0f\012answer steps int64 - : 1\012answer x float64 1 : 408f260430082b0f\012end\012case bumpy-0.1\012arg scale float 3fb999999999999a\012answer looks float64 9 : 0000000000000000 3ff0000000000000 4014000000000000 4035000000000000 401a132c06f1d8e6 4022f7a7cbfcadb2 402e7bd3e5fe56d9 40255af4982ad55b 4023b78fd6d3d7c4\012answer steps int64 - : 1\012answer x float64 1 : 4023b78fd6d3d7c4\012end\012case bumpy-10\012arg scale float 4024000000000000\012answer looks float64 7 : 0000000000000000 3ff0000000000000 3f6107f6e86b9065 3fbabac6ebdcad67 3fa28751a687bd06 3fb6978c2d5c9f4f 3fb91e1b74d86046\012answer steps int64 - : 1\012answer x float64 1 : 3fb91e1b74d86046\012end\012case bumpy-1000\012arg scale float 408f400000000000\012answer looks float64 11 : 0000000000000000 3ff0000000000000 3f74009608caa4c3 3ef0b7768736559c 3f40a2ef9b31ecb4 3f6614f3fc30e25a 3f42c81aca4fa4ad 3f5194dbd3625dcb 3f511b2d9e6e70c5 3f4e686048d1b838 3f5093c43166b2ae\012answer steps int64 - : 1\012answer x float64 1 : 3f5093c43166b2ae\012end\012case two-hills-0.001\012arg scale float 3f50624dd2f1a9fc\012answer looks float64 2 : 0000000000000000 3ff0000000000000\012answer steps int64 - : 1\012answer x float64 1 : 3ff0000000000000\012end\012case two-hills-0.1\012arg scale float 3fb999999999999a\012answer looks float64 2 : 0000000000000000 3ff0000000000000\012answer steps int64 - : 1\012answer x float64 1 : 3ff0000000000000\012end\012case two-hills-10\012arg scale float 4024000000000000\012answer looks float64 4 : 0000000000000000 3ff0000000000000 3fb98bcc1fb12cd6 3fa1dfc8b6143541\012answer steps int64 - : 1\012answer x float64 1 : 3fa1dfc8b6143541\012end\012case two-hills-1000\012arg scale float 408f400000000000\012answer looks float64 5 : 0000000000000000 3fefffffffffffff 3fb6e39a1ef69991 3f808cb5394cac2e 3f4b2d859b7a74ac\012answer steps int64 - : 1\012answer x float64 1 : 3f4b2d859b7a74ac\012end\012case hill-on-the-right-0.001\012arg scale float 3f50624dd2f1a9fc\012answer looks float64 2 : 0000000000000000 3ff0000000000000\012answer steps int64 - : 1\012answer x float64 1 : 3ff0000000000000\012end\012case hill-on-the-right-0.1\012arg scale float 3fb999999999999a\012answer looks float64 2 : 0000000000000000 3ff0000000000000\012answer steps int64 - : 1\012answer x float64 1 : 3ff0000000000000\012end\012case hill-on-the-right-10\012arg scale float 4024000000000000\012answer looks float64 4 : 0000000000000000 3ff0000000000000 3fb977a8fc2739fe 3fa137a894695c2c\012answer steps int64 - : 1\012answer x float64 1 : 3fa137a894695c2c\012end\012case hill-on-the-right-1000\012arg scale float 408f400000000000\012answer looks float64 5 : 0000000000000000 3ff0000000000000 3fb6d0a605e97dab 3f807191713ea8c0 3f4af294bb70280b\012answer steps int64 - : 1\012answer x float64 1 : 3f4af294bb70280b\012end\012case hill-on-the-left-0.001\012arg scale float 3f50624dd2f1a9fc\012answer looks float64 2 : 0000000000000000 3ff0000000000000\012answer steps int64 - : 1\012answer x float64 1 : 3ff0000000000000\012end\012case hill-on-the-left-0.1\012arg scale float 3fb999999999999a\012answer looks float64 2 : 0000000000000000 3ff0000000000000\012answer steps int64 - : 1\012answer x float64 1 : 3ff0000000000000\012end\012case hill-on-the-left-10\012arg scale float 4024000000000000\012answer looks float64 4 : 0000000000000000 3ff0000000000000 3fb9a321ec978901 3fa9fe769f468c2d\012answer steps int64 - : 1\012answer x float64 1 : 3fa9fe769f468c2d\012end\012case hill-on-the-left-1000\012arg scale float 408f400000000000\012answer looks float64 5 : 0000000000000000 3ff0000000000000 3fb6f653decbc0bb 3f80a7d0f0aeded9 3f4b6d136e0c1c7f\012answer steps int64 - : 1\012answer x float64 1 : 3f4b6d136e0c1c7f\012end\012case forever-down-0.001\012arg scale float 3f50624dd2f1a9fc\012answer looks float64 14 : 0000000000000000 3ff0000000000000 4014000000000000 4035000000000000 4055400000000000 4075500000000000 4095540000000000 40b5550000000000 40d5554000000000 40f5555000000000 4115555400000000 4135555500000000 4155555540000000 416312d000000000\012answer steps int64 - : 1\012answer x float64 1 : 416312d000000000\012end\012case forever-down-0.1\012arg scale float 3fb999999999999a\012answer looks float64 17 : 0000000000000000 3ff0000000000000 4014000000000000 4035000000000000 4055400000000000 4075500000000000 4095540000000000 40b5550000000000 40d5554000000000 40f5555000000000 4115555400000000 4135555500000000 4155555540000000 4175555550000000 4195555554000000 41b5555555000000 41cdcd6500000000\012answer steps int64 - : 1\012answer x float64 1 : 41cdcd6500000000\012end\012case forever-down-10\012arg scale float 4024000000000000\012answer looks float64 21 : 0000000000000000 3ff0000000000000 4014000000000000 4035000000000000 4055400000000000 4075500000000000 4095540000000000 40b5550000000000 40d5554000000000 40f5555000000000 4115555400000000 4135555500000000 4155555540000000 4175555550000000 4195555554000000 41b5555555000000 41d5555555400000 41f5555555500000 4215555555540000 4235555555550000 42374876e8000000\012answer steps int64 - : 1\012answer x float64 1 : 42374876e8000000\012end\012case forever-down-1000\012arg scale float 408f400000000000\012answer looks float64 21 : 0000000000000000 3ff0000000000000 4014000000000000 4035000000000000 4055400000000000 4075500000000000 4095540000000000 40b5550000000000 40d5554000000000 40f5555000000000 4115555400000000 4135555500000000 4155555540000001 4175555550000000 4195555554000000 41b5555555000000 41d5555555400001 41f5555555500001 4215555555540000 4235555555550000 4255555555554000\012answer steps int64 - : 0\012answer x float64 1 : 0000000000000000\012end\012case wrong-slope-0.001\012arg scale float 3f50624dd2f1a9fc\012answer looks float64 21 : 0000000000000000 3ff0000000000000 3fb7779566f7e699 3f8139480b0c7aeb 3f4948e572f10df1 3f128f30e9e0cb53 3edb3ee0c474908e 3ea3ffa7e332f6b0 3e6d5bcb757eb03e 3e358cb2366bec4f 3dffa2a92c6446be 3dc738871ea77d26 3d910b5d5dd01219 3d590589eb5bf4f0 3d225dc0c78991f3 3ceaf64d54c43fff 3cb3ca6255bbeb30 3c7d0d9728e6b314 3c45534b0a0bcbed 3c0f4e6441ca9dfd 3bd6faac4dd71b61\012answer steps int64 - : 0\012answer x float64 1 : 0000000000000000\012end\012case wrong-slope-0.1\012arg scale float 3fb999999999999a\012answer looks float64 21 : 0000000000000000 3ff0000000000000 3fb587f2f293cd14 3f7f5e58027c917d 3f470248f8d54c21 3f10e34629144722 3ed8caa5bee7f350 3ea232860585910b 3e6ab6d6f10e1955 3e339bcd41cb5790 3dfcc934d186e02c 3dc52119252f1234 3d8f04b442d981ac 3d56c495df83f9a0 3d20b642eced5336 3ce8889ad40029ca 3cb2020cc0c881fd 3c7a6fade1dbb780 3c436791b12da6cc 3c0c7c86ff081c98 3bd4e8d09659f19a\012answer steps int64 - : 0\012answer x float64 1 : 0000000000000000\012end\012case wrong-slope-10\012arg scale float 4024000000000000\012answer looks float64 21 : 0000000000000000 3ff0000000000000 3f827b7796e56cef 3f4913500de50436 3f124756870d7338 3edad10c6b312301 3ea3aebf34a98cfe 3e6ce4fa968620a0 3e35357b224949ce 3dff22a051d9fb58 3dc6da8c7468771c 3d90c661fa14d0dc 3d58a04573cfbc5e 3d22136bddba3a2e 3cea892e5daa01de 3cb37a49b0388a58 3c7c9801c71def1b 3c44fcfc3694606a 3c0ecfb072b165a5 3bd69dabfa0728d1 3ba099b2c1dc7dce\012answer steps int64 - : 0\012answer x float64 1 : 0000000000000000\012end\012case wrong-slope-1000\012arg scale float 408f400000000000\012answer looks float64 21 : 0000000000000000 3ff0000000000000 3f1a2fa57a501e3a 3ee19eec5213738e 3ea9ac004a005ea8 3e72d496c447aa32 3e3ba44e3919c86e 3e044a131f4f6e4e 3dcdc90a259baf94 3d95dce212d615d5 3d600c30500b69e9 3d278eeef3f5f464 3cf14ac9a0639f36 3cb962a5317868f1 3c82a218324a0cb7 3c4b5aa114f21fbb 3c1414068f25d205 3bdd79b2bd9bceeb 3ba5a2a54b4b0c88 3b6fc2e223882954 3b37502df920c4fe\012answer steps int64 - : 0\012answer x float64 1 : 0000000000000000\012end\012"}
;
string_0_sysvq0asl const optimizeCases_0_optim0j43 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I6352453029987153203_optim0j43)}
;
