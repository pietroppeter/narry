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
LongString_0_sysvq0asl const strlit_0_I352460049441691397_neg3ijtf = {
  .fullLen_0 = IL64(17611), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function negative\012case float64/edges-and-random\012tol 0\012in x float64 64 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 bff2c19893996fc2 3fa2c7a0e6245680 bfda0f78b6e99eb8 bff5cd12157f88ce 3ff5145405fe1d74 bfe53a6090fc3fb4 bff233e397daff42 bfe46187386be074 bff9b9bfab27152c bfe1567db63649ec bfa35fd2e1669980 3fc7f41d08d6d510 bfe232c278895a64 bff70991350f511e bff7a5d3c52dc1d0 3fdc7a3a92533a00 3fd3c0cfb061af18 3fd97d289d68d0b0 3ffa9c5c2b2034c4 3fee35dbc04e07bc 40f5c0ffed3c6216 3e1a3bbe9a82d3f7 420ceb53eeaaf6f3 423f40f363ac1153 41faad27f5268dac 3e726714bea7d02c 3f65f3c091bc24cd c1fc367974c33a88 3e846d30b1a6d590 c03784dceef4de56 c229bf7e5074ce3d 3eabcd72d1694345 409cca3c7cc15d31 c058d1eb64477675 bd52fdcf196c5cb8 bd7ea750162cc611 c02134336b81c856 bf6e9eddf4cf1fcd 3f05fc48a19a1c23 c1323423075ada31\012out float64 64 : 8000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 bfb999999999999a bfe0000000000000 bff8000000000000 c004000000000000 4004000000000000 c008000000000000 bfd5555555555555 c00921fb54442d18 c005bf0a8b145769 ffefffffffffffff 7fefffffffffffff 8010000000000000 8000000000000001 bcb0000000000000 bff0000000000001 c330000000000000 c330000000000002 fff0000000000000 7ff0000000000000 fff8000000000000 3ff2c19893996fc2 bfa2c7a0e6245680 3fda0f78b6e99eb8 3ff5cd12157f88ce bff5145405fe1d74 3fe53a6090fc3fb4 3ff233e397daff42 3fe46187386be074 3ff9b9bfab27152c 3fe1567db63649ec 3fa35fd2e1669980 bfc7f41d08d6d510 3fe232c278895a64 3ff70991350f511e 3ff7a5d3c52dc1d0 bfdc7a3a92533a00 bfd3c0cfb061af18 bfd97d289d68d0b0 bffa9c5c2b2034c4 bfee35dbc04e07bc c0f5c0ffed3c6216 be1a3bbe9a82d3f7 c20ceb53eeaaf6f3 c23f40f363ac1153 c1faad27f5268dac be726714bea7d02c bf65f3c091bc24cd 41fc367974c33a88 be846d30b1a6d590 403784dceef4de56 4229bf7e5074ce3d beabcd72d1694345 c09cca3c7cc15d31 4058d1eb64477675 3d52fdcf196c5cb8 3d7ea750162cc611 402134336b81c856 3f6e9eddf4cf1fcd bf05fc48a19a1c23 41323423075ada31\012case float32/edges-and-random\012tol 0\012in x float32 64 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 3fa7ee79 bf4d0db8 3fcdca9f 3fcf4e30 bfa2b584 3fc9ecd6 3f7cffbf 3dfe43c6 bdf32c0f 3ee97a23 bf2ad1aa bf23c931 3f1789ee bf67ca8b bd50814d bf8d9ff6 bfc85101 bff46e7f 3fe77dc8 3fbf5b98 2bc47a18 abb99e11 ce41a7c8 35898a6a 51fad032 d0a99a86 3103db73 c442e0c2 2d6b7d89 b1f49755 ce9e69b0 bc542d43 d36e13cc 392cf20c 2c202305 481c6804 c72ef575 459bbfaf 4d5f7745 d3aa0d40\012out float32 64 : 80000000 00000000 bf800000 3f800000 bdcccccd bf000000 bfc00000 c0200000 40200000 c0400000 beaaaaab c0490fdb c02df854 ff7fffff 7f7fffff 80800000 80000001 b4000000 bf800001 cb000000 cb000002 ff800000 7f800000 ffc00000 bfa7ee79 3f4d0db8 bfcdca9f bfcf4e30 3fa2b584 bfc9ecd6 bf7cffbf bdfe43c6 3df32c0f bee97a23 3f2ad1aa 3f23c931 bf1789ee 3f67ca8b 3d50814d 3f8d9ff6 3fc85101 3ff46e7f bfe77dc8 bfbf5b98 abc47a18 2bb99e11 4e41a7c8 b5898a6a d1fad032 50a99a86 b103db73 4442e0c2 ad6b7d89 31f49755 4e9e69b0 3c542d43 536e13cc b92cf20c ac202305 c81c6804 472ef575 c59bbfaf cd5f7745 53aa0d40\012case int8/edges-and-random\012tol 0\012in x int8 32 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 34 -24 -46 -76 57 59 -14 -40 126 0 42 -48 48 120 107 104\012out int8 32 : 0 -1 -2 -3 -7 -10 -127 -126 -63 1 2 3 7 10 -128 127 -34 24 46 76 -57 -59 14 40 -126 0 -42 48 -48 -120 -107 -104\012case int32/edges-and-random\012tol 0\012in x int32 32 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 74 73 22 -21 18 -18 -72 95 -1548891038 -221943552 718681184 540800078 -103836108 -1318852280 1750001318 -1446291873\012out int32 32 : 0 -1 -2 -3 -7 -10 -2147483647 -2147483646 -1073741823 1 2 3 7 10 -2147483648 2147483647 -74 -73 -22 21 -18 18 72 -95 1548891038 221943552 -718681184 -540800078 103836108 1318852280 -1750001318 1446291873\012case int64/edges-and-random\012tol 0\012in x int64 32 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 51 -26 -16 23 6 27 -59 13 19887969879875827 2414183651986728808 3818362580132269988 1448888010238961402 1182220627234504515 2777261782453025211 5420759185642807941 1995330509319863922\012out int64 32 : 0 -1 -2 -3 -7 -10 -9223372036854775807 -9223372036854775806 -4611686018427387903 1 2 3 7 10 -9223372036854775808 9223372036854775807 -51 26 16 -23 -6 -27 59 -13 -19887969879875827 -2414183651986728808 -3818362580132269988 -1448888010238961402 -1182220627234504515 -2777261782453025211 -5420759185642807941 -1995330509319863922\012case uint8/edges-and-random\012tol 0\012in x uint8 25 : 0 1 2 3 7 10 255 254 127 52 47 67 91 100 31 7 97 20 204 116 102 195 144 80 148\012out uint8 25 : 0 255 254 253 249 246 1 2 129 204 209 189 165 156 225 249 159 236 52 140 154 61 112 176 108\012case uint64/edges-and-random\012tol 0\012in x uint64 25 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 42 39 66 62 37 17 98 77 2944203998092603900 1517513418558149952 1926907740663840001 645438791820226173 2298643922218889425 57234417483069948 765381339366598597 3006056391772073719\012out uint64 25 : 0 18446744073709551615 18446744073709551614 18446744073709551613 18446744073709551609 18446744073709551606 1 2 9223372036854775809 18446744073709551574 18446744073709551577 18446744073709551550 18446744073709551554 18446744073709551579 18446744073709551599 18446744073709551518 18446744073709551539 15502540075616947716 16929230655151401664 16519836333045711615 17801305281889325443 16148100151490662191 18389509656226481668 17681362734342953019 15440687681937477897\012case complex128/random\012tol 0\012in x complex128 60 : bfeee39e21df0d3c bfdadf1cb8a48220 3ff816f977408bd8 bff38e4a966c9d28 3ff7a12a0e173692 bfc1b3b57451efb0 bfe2d739d3eec03c bfe34736327936e4 bff5508646414264 bfee1f4ac9d277bc bfe9137c4635de48 3ff3978b8b25415e bfc1aaab9fbb16e0 3fdef411f74406b8 bf99122ce9131800 bffdd530a40f121e bfff85bf10e8fe66 bff3743eaf4715b6 3ff28ad8ef2443b4 bff26fd1a616ac00 3ff8b5bcafe9ca9e 3fe57c4d9814ed74 bfce608ca274cd60 3ff048e0f91260f2 bfdce804b0532900 bffb80164f0d599c 3ffcdf90d83f390e bfd59546a4369020 bfe7cdcb07b5ba34 bfe2962722808444 3fc0dc012b2eee30 bfe65ee2b77335d4 bfdc8c7cee768e38 3fd9606880b64c90 bfed8a0e108eaf8c 3ff9054cdd851b24 bff893923b6201e6 3fdc0dee4bfa5848 bfc58d22698b8260 bff97048e9cffd00 bffe0da35e1490dc bffdb0c33e97f210 bfd1904266afd468 bffcfbf5de4f5912 bff88d06d76af124 3ff0fcd906a1abf2 bff9b644469481ae bfdabc67782aa578 bfb0e97955913380 3fde436ebce251f0 bff79c6e481a1366 3fe4b839bbd2ec74 3fef8cca5983f124 bff6137cf7b20a04 bff9c369ca2fa53a bfdce1de209f0390 3fc21928e28b6b40 bfd3c979af96e1f8 bfb89b2a7e75b460 bfed55ba03941bd8 bfe9c6b544d184b8 bff0edd767351576 bfd4baa1a2480940 bfba498c1f30e620 bfde334046ca9d00 bff42cf5169dfea0 bfde7e8bfc048940 3ff011fbf7cd3c20 3febbff1f02f4c44 3fd1df22e7326ce8 3ff04a14fc99f838 3fd35811cd3c6368 bfdc82f9d1e0fe20 bfee8a31fb58efd4 bfc40de168eb7be0 3fda05e03390a248 bff02f2cde78d02a 3ffb13fb930babba 3ff71c4e2798ec38 bfb8265023b4c240 3ff89e62d8887242 3fe1a6007af54dd4 3fcee3bb73a410d0 bff77a01a6e3f10c bffcf7ac32fb4156 bfbda9a614e486e0 3ff528b27ecb1456 bfcbcc5464794a20 3fdb4b80d168b930 3ff6d72219c9727a bfd02efce702f568 bffb093ab57fed1a 3fd921d50572af58 3ff4be2ea21cc52a 3fa1a127c2b0e240 3ff789b2618bcc7c bfb60edf1a759ea0 bffe495a2587d61e bfe39946201e0874 bff1e464651740da bfd32a6765cda990 3fe5a65b9f4702fc bfc179368c634b10 bff62c6b34ed1746 3ff59adb2ec3a49c 3ff253aae5ae2db4 bfe047f6adf8dfc8 3ffa81c0efa8daa6 bfddae04aeb87ae0 bfa08567ecb4b200 bf426e828fccc000 bfef7d7d23aeaf18 3feb61099ce730d0 3f9cffb37c2a6e80 3ff02d02040469be bff7387cecb464bc 3ff553fbdd5c257e 3ff099ad4129eca6 3ffdb047f810ddda 3ff4a905a2b9c6be\012out complex128 60 : 3feee39e21df0d3c 3fdadf1cb8a48220 bff816f977408bd8 3ff38e4a966c9d28 bff7a12a0e173692 3fc1b3b57451efb0 3fe2d739d3eec03c 3fe34736327936e4 3ff5508646414264 3fee1f4ac9d277bc 3fe9137c4635de48 bff3978b8b25415e 3fc1aaab9fbb16e0 bfdef411f74406b8 3f99122ce9131800 3ffdd530a40f121e 3fff85bf10e8fe66 3ff3743eaf4715b6 bff28ad8ef2443b4 3ff26fd1a616ac00 bff8b5bcafe9ca9e bfe57c4d9814ed74 3fce608ca274cd60 bff048e0f91260f2 3fdce804b0532900 3ffb80164f0d599c bffcdf90d83f390e 3fd59546a4369020 3fe7cdcb07b5ba34 3fe2962722808444 bfc0dc012b2eee30 3fe65ee2b77335d4 3fdc8c7cee768e38 bfd9606880b64c90 3fed8a0e108eaf8c bff9054cdd851b24 3ff893923b6201e6 bfdc0dee4bfa5848 3fc58d22698b8260 3ff97048e9cffd00 3ffe0da35e1490dc 3ffdb0c33e97f210 3fd1904266afd468 3ffcfbf5de4f5912 3ff88d06d76af124 bff0fcd906a1abf2 3ff9b644469481ae 3fdabc67782aa578 3fb0e97955913380 bfde436ebce251f0 3ff79c6e481a1366 bfe4b839bbd2ec74 bfef8cca5983f124 3ff6137cf7b20a04 3ff9c369ca2fa53a 3fdce1de209f0390 bfc21928e28b6b40 3fd3c979af96e1f8 3fb89b2a7e75b460 3fed55ba03941bd8 3fe9c6b544d184b8 3ff0edd767351576 3fd4baa1a2480940 3fba498c1f30e620 3fde334046ca9d00 3ff42cf5169dfea0 3fde7e8bfc048940 bff011fbf7cd3c20 bfebbff1f02f4c44 bfd1df22e7326ce8 bff04a14fc99f838 bfd35811cd3c6368 3fdc82f9d1e0fe20 3fee8a31fb58efd4 3fc40de168eb7be0 bfda05e03390a248 3ff02f2cde78d02a bffb13fb930babba bff71c4e2798ec38 3fb8265023b4c240 bff89e62d8887242 bfe1a6007af54dd4 bfcee3bb73a410d0 3ff77a01a6e3f10c 3ffcf7ac32fb4156 3fbda9a614e486e0 bff528b27ecb1456 3fcbcc5464794a20 bfdb4b80d168b930 bff6d72219c9727a 3fd02efce702f568 3ffb093ab57fed1a bfd921d50572af58 bff4be2ea21cc52a bfa1a127c2b0e240 bff789b2618bcc7c 3fb60edf1a759ea0 3ffe495a2587d61e 3fe39946201e0874 3ff1e464651740da 3fd32a6765cda990 bfe5a65b9f4702fc 3fc179368c634b10 3ff62c6b34ed1746 bff59adb2ec3a49c bff253aae5ae2db4 3fe047f6adf8dfc8 bffa81c0efa8daa6 3fddae04aeb87ae0 3fa08567ecb4b200 3f426e828fccc000 3fef7d7d23aeaf18 bfeb61099ce730d0 bf9cffb37c2a6e80 bff02d02040469be 3ff7387cecb464bc bff553fbdd5c257e bff099ad4129eca6 bffdb047f810ddda bff4a905a2b9c6be\012case complex128/edges\012tol 0\012in x complex128 49 : 0000000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 bff8000000000000 0000000000000000 7ff0000000000000 0000000000000000 fff0000000000000 0000000000000000 7ff8000000000000 8000000000000000 0000000000000000 8000000000000000 8000000000000000 8000000000000000 3ff0000000000000 8000000000000000 bff8000000000000 8000000000000000 7ff0000000000000 8000000000000000 fff0000000000000 8000000000000000 7ff8000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 bff8000000000000 3ff0000000000000 7ff0000000000000 3ff0000000000000 fff0000000000000 3ff0000000000000 7ff8000000000000 bff8000000000000 0000000000000000 bff8000000000000 8000000000000000 bff8000000000000 3ff0000000000000 bff8000000000000 bff8000000000000 bff8000000000000 7ff0000000000000 bff8000000000000 fff0000000000000 bff8000000000000 7ff8000000000000 7ff0000000000000 0000000000000000 7ff0000000000000 8000000000000000 7ff0000000000000 3ff0000000000000 7ff0000000000000 bff8000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 fff0000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 0000000000000000 fff0000000000000 8000000000000000 fff0000000000000 3ff0000000000000 fff0000000000000 bff8000000000000 fff0000000000000 7ff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000 0000000000000000 7ff8000000000000 8000000000000000 7ff8000000000000 3ff0000000000000 7ff8000000000000 bff8000000000000 7ff8000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000\012out complex128 49 : 8000000000000000 8000000000000000 8000000000000000 0000000000000000 8000000000000000 bff0000000000000 8000000000000000 3ff8000000000000 8000000000000000 fff0000000000000 8000000000000000 7ff0000000000000 8000000000000000 fff8000000000000 0000000000000000 8000000000000000 0000000000000000 0000000000000000 0000000000000000 bff0000000000000 0000000000000000 3ff8000000000000 0000000000000000 fff0000000000000 0000000000000000 7ff0000000000000 0000000000000000 fff8000000000000 bff0000000000000 8000000000000000 bff0000000000000 0000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff8000000000000 bff0000000000000 fff0000000000000 bff0000000000000 7ff0000000000000 bff0000000000000 fff8000000000000 3ff8000000000000 8000000000000000 3ff8000000000000 0000000000000000 3ff8000000000000 bff0000000000000 3ff8000000000000 3ff8000000000000 3ff8000000000000 fff0000000000000 3ff8000000000000 7ff0000000000000 3ff8000000000000 fff8000000000000 fff0000000000000 8000000000000000 fff0000000000000 0000000000000000 fff0000000000000 bff0000000000000 fff0000000000000 3ff8000000000000 fff0000000000000 fff0000000000000 fff0000000000000 7ff0000000000000 fff0000000000000 fff8000000000000 7ff0000000000000 8000000000000000 7ff0000000000000 0000000000000000 7ff0000000000000 bff0000000000000 7ff0000000000000 3ff8000000000000 7ff0000000000000 fff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 fff8000000000000 fff8000000000000 8000000000000000 fff8000000000000 0000000000000000 fff8000000000000 bff0000000000000 fff8000000000000 3ff8000000000000 fff8000000000000 fff0000000000000 fff8000000000000 7ff0000000000000 fff8000000000000 fff8000000000000\012case complex64/random\012tol 0\012in x complex64 60 : 3d19ac3c be75d33b 3f6c2081 3f8e7315 3ffb6cde bf949f05 bf4ada28 bfd14aa4 bfd110a1 bdd20428 3e5a6dfd 3fba1cf9 bf08a490 bf95145e 3f396b62 bfc2ed29 bf7056b8 bfa81c71 be969f3e bfe2c33c bfd23eb1 bfa924c3 3d992ba8 3ff842f9 3fb91c04 3ed209f6 3fbcd55a bf1599aa bf572f45 bfc16dd0 beabd75e bf87c7e7 bfa147ab 3eaea58d bf0cc8b9 3f809353 3fb49378 bfc0ad29 bf85b46e bf11cef4 bf90ac9b bec46618 bf8b62f4 be867fa5 3d14681a bf0c604b bfcbae76 3dbbec14 bfa540a0 3f8d3fef bf5ccf4b be95e710 bfa107a3 bf84ca09 3f245ea3 3f548289 bff7f5d9 bf961578 3fac724b 3eb2c056 be892829 3f174870 3fb52869 bfcf71fe bf83379a 3f7cbe8c 3eec9f48 3fffaf3c 3f2f3049 3fa1cc58 bf84cf67 beb44eef bfde2e3a 3fb9d66e bf98cb21 3f5344f6 3ea27cbc be8741ea bfe29fea 3ff38620 bef46220 bf81d9d0 bf9da53c 3f97bb4e bf828e39 bfdcd714 3f2acf7e bf6c23e3 bf9f5b4a bc285827 bfed4c7c bf1b72b1 bf4bfd0e be87a01c bf27d684 3df2db30 bf90f149 be37b0b5 3f9f9ee3 bf75dabc be928f90 bf30f561 3fe7b082 3fb898b9 bfdec6b8 bfaa5cf9 3fe60ac9 bfb49e50 3ff1032e 3f3955cc 3f5dcfd2 bf214e33 3facee70 3f0c0d4e 3ecbc351 3faa2138 3e7007f1 3ff5ca7c bf18d592 bfedb9e5\012out complex64 60 : bd19ac3c 3e75d33b bf6c2081 bf8e7315 bffb6cde 3f949f05 3f4ada28 3fd14aa4 3fd110a1 3dd20428 be5a6dfd bfba1cf9 3f08a490 3f95145e bf396b62 3fc2ed29 3f7056b8 3fa81c71 3e969f3e 3fe2c33c 3fd23eb1 3fa924c3 bd992ba8 bff842f9 bfb91c04 bed209f6 bfbcd55a 3f1599aa 3f572f45 3fc16dd0 3eabd75e 3f87c7e7 3fa147ab beaea58d 3f0cc8b9 bf809353 bfb49378 3fc0ad29 3f85b46e 3f11cef4 3f90ac9b 3ec46618 3f8b62f4 3e867fa5 bd14681a 3f0c604b 3fcbae76 bdbbec14 3fa540a0 bf8d3fef 3f5ccf4b 3e95e710 3fa107a3 3f84ca09 bf245ea3 bf548289 3ff7f5d9 3f961578 bfac724b beb2c056 3e892829 bf174870 bfb52869 3fcf71fe 3f83379a bf7cbe8c beec9f48 bfffaf3c bf2f3049 bfa1cc58 3f84cf67 3eb44eef 3fde2e3a bfb9d66e 3f98cb21 bf5344f6 bea27cbc 3e8741ea 3fe29fea bff38620 3ef46220 3f81d9d0 3f9da53c bf97bb4e 3f828e39 3fdcd714 bf2acf7e 3f6c23e3 3f9f5b4a 3c285827 3fed4c7c 3f1b72b1 3f4bfd0e 3e87a01c 3f27d684 bdf2db30 3f90f149 3e37b0b5 bf9f9ee3 3f75dabc 3e928f90 3f30f561 bfe7b082 bfb898b9 3fdec6b8 3faa5cf9 bfe60ac9 3fb49e50 bff1032e bf3955cc bf5dcfd2 3f214e33 bfacee70 bf0c0d4e becbc351 bfaa2138 be7007f1 bff5ca7c 3f18d592 3fedb9e5\012case complex64/edges\012tol 0\012in x complex64 49 : 00000000 00000000 00000000 80000000 00000000 3f800000 00000000 bfc00000 00000000 7f800000 00000000 ff800000 00000000 7fc00000 80000000 00000000 80000000 80000000 80000000 3f800000 80000000 bfc00000 80000000 7f800000 80000000 ff800000 80000000 7fc00000 3f800000 00000000 3f800000 80000000 3f800000 3f800000 3f800000 bfc00000 3f800000 7f800000 3f800000 ff800000 3f800000 7fc00000 bfc00000 00000000 bfc00000 80000000 bfc00000 3f800000 bfc00000 bfc00000 bfc00000 7f800000 bfc00000 ff800000 bfc00000 7fc00000 7f800000 00000000 7f800000 80000000 7f800000 3f800000 7f800000 bfc00000 7f800000 7f800000 7f800000 ff800000 7f800000 7fc00000 ff800000 00000000 ff800000 80000000 ff800000 3f800000 ff800000 bfc00000 ff800000 7f800000 ff800000 ff800000 ff800000 7fc00000 7fc00000 00000000 7fc00000 80000000 7fc00000 3f800000 7fc00000 bfc00000 7fc00000 7f800000 7fc00000 ff800000 7fc00000 7fc00000\012out complex64 49 : 80000000 80000000 80000000 00000000 80000000 bf800000 80000000 3fc00000 80000000 ff800000 80000000 7f800000 80000000 ffc00000 00000000 80000000 00000000 00000000 00000000 bf800000 00000000 3fc00000 00000000 ff800000 00000000 7f800000 00000000 ffc00000 bf800000 80000000 bf800000 00000000 bf800000 bf800000 bf800000 3fc00000 bf800000 ff800000 bf800000 7f800000 bf800000 ffc00000 3fc00000 80000000 3fc00000 00000000 3fc00000 bf800000 3fc00000 3fc00000 3fc00000 ff800000 3fc00000 7f800000 3fc00000 ffc00000 ff800000 80000000 ff800000 00000000 ff800000 bf800000 ff800000 3fc00000 ff800000 ff800000 ff800000 7f800000 ff800000 ffc00000 7f800000 80000000 7f800000 00000000 7f800000 bf800000 7f800000 3fc00000 7f800000 ff800000 7f800000 7f800000 7f800000 ffc00000 ffc00000 80000000 ffc00000 00000000 ffc00000 bf800000 ffc00000 3fc00000 ffc00000 ff800000 ffc00000 7f800000 ffc00000 ffc00000\012"}
;
string_0_sysvq0asl const negativeCases_0_neg3ijtf = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I352460049441691397_neg3ijtf)}
;
