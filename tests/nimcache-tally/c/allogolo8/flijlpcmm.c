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
LongString_0_sysvq0asl const strlit_0_I16477838634030045993_flijlpcmm = {
  .fullLen_0 = IL64(24307), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function flip\012case float64/2x3x4-axis-None\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis none\012out float64 2,3,4 : 3fec87056e5cc180 3ffaf9ab55f3b9b0 3ff8461bcab6f038 bfaec0bb42eb6a00 3ff1717974ad57a0 bffabeaa8749f06c 3fef47f3eb61c6d8 bffad0fd6c2ad1c2 3fffb50eaf334fdc 3fdea5a96ee32830 bfde59f7dbc5a0a0 bff0f872639b00a4 bff2e3cab35adcf0 3fdb988dff5f3608 3fd544ad41f1c638 bfcdb5a02e652020 bfcfb7d7dd1c8cb0 3ff4ae4786d6167c bfd316e791d66508 3fd549b8354202e8 3fecd6445962a858 3ff1c87556c3451a bfff6f9d13a9a25a bfd50da51354a070\012case float64/2x3x4-axis-0\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis int 0\012out float64 2,3,4 : bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180 bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0\012case float64/2x3x4-axis-1\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis int 1\012out float64 2,3,4 : bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180 bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc\012case float64/2x3x4-axis-2\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis int 2\012out float64 2,3,4 : 3fecd6445962a858 3ff1c87556c3451a bfff6f9d13a9a25a bfd50da51354a070 bfcfb7d7dd1c8cb0 3ff4ae4786d6167c bfd316e791d66508 3fd549b8354202e8 bff2e3cab35adcf0 3fdb988dff5f3608 3fd544ad41f1c638 bfcdb5a02e652020 3fffb50eaf334fdc 3fdea5a96ee32830 bfde59f7dbc5a0a0 bff0f872639b00a4 3ff1717974ad57a0 bffabeaa8749f06c 3fef47f3eb61c6d8 bffad0fd6c2ad1c2 3fec87056e5cc180 3ffaf9ab55f3b9b0 3ff8461bcab6f038 bfaec0bb42eb6a00\012case float64/2x3x4-axis--1\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis int -1\012out float64 2,3,4 : 3fecd6445962a858 3ff1c87556c3451a bfff6f9d13a9a25a bfd50da51354a070 bfcfb7d7dd1c8cb0 3ff4ae4786d6167c bfd316e791d66508 3fd549b8354202e8 bff2e3cab35adcf0 3fdb988dff5f3608 3fd544ad41f1c638 bfcdb5a02e652020 3fffb50eaf334fdc 3fdea5a96ee32830 bfde59f7dbc5a0a0 bff0f872639b00a4 3ff1717974ad57a0 bffabeaa8749f06c 3fef47f3eb61c6d8 bffad0fd6c2ad1c2 3fec87056e5cc180 3ffaf9ab55f3b9b0 3ff8461bcab6f038 bfaec0bb42eb6a00\012case float64/2x3x4-axis-0x2\012tol 0\012in x float64 2,3,4 : bfd50da51354a070 bfff6f9d13a9a25a 3ff1c87556c3451a 3fecd6445962a858 3fd549b8354202e8 bfd316e791d66508 3ff4ae4786d6167c bfcfb7d7dd1c8cb0 bfcdb5a02e652020 3fd544ad41f1c638 3fdb988dff5f3608 bff2e3cab35adcf0 bff0f872639b00a4 bfde59f7dbc5a0a0 3fdea5a96ee32830 3fffb50eaf334fdc bffad0fd6c2ad1c2 3fef47f3eb61c6d8 bffabeaa8749f06c 3ff1717974ad57a0 bfaec0bb42eb6a00 3ff8461bcab6f038 3ffaf9ab55f3b9b0 3fec87056e5cc180\012arg axis ints 0,2\012out float64 2,3,4 : 3fffb50eaf334fdc 3fdea5a96ee32830 bfde59f7dbc5a0a0 bff0f872639b00a4 3ff1717974ad57a0 bffabeaa8749f06c 3fef47f3eb61c6d8 bffad0fd6c2ad1c2 3fec87056e5cc180 3ffaf9ab55f3b9b0 3ff8461bcab6f038 bfaec0bb42eb6a00 3fecd6445962a858 3ff1c87556c3451a bfff6f9d13a9a25a bfd50da51354a070 bfcfb7d7dd1c8cb0 3ff4ae4786d6167c bfd316e791d66508 3fd549b8354202e8 bff2e3cab35adcf0 3fdb988dff5f3608 3fd544ad41f1c638 bfcdb5a02e652020\012case int16/2x3x4-axis-None\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis none\012out int16 2,3,4 : -17 -62 -69 -8 -67 31 -37 -5 3 -97 -10 -73 76 97 -86 -7 20 92 -64 -49 -32 -98 -32768 32767\012case int16/2x3x4-axis-0\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis int 0\012out int16 2,3,4 : -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76\012case int16/2x3x4-axis-1\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis int 1\012out int16 2,3,4 : -7 -86 97 76 -49 -64 92 20 32767 -32768 -98 -32 -8 -69 -62 -17 -5 -37 31 -67 -73 -10 -97 3\012case int16/2x3x4-axis-2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis int 2\012out int16 2,3,4 : -32 -98 -32768 32767 20 92 -64 -49 76 97 -86 -7 3 -97 -10 -73 -67 31 -37 -5 -17 -62 -69 -8\012case int16/2x3x4-axis--1\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis int -1\012out int16 2,3,4 : -32 -98 -32768 32767 20 92 -64 -49 76 97 -86 -7 3 -97 -10 -73 -67 31 -37 -5 -17 -62 -69 -8\012case int16/2x3x4-axis-0x2\012tol 0\012in x int16 2,3,4 : 32767 -32768 -98 -32 -49 -64 92 20 -7 -86 97 76 -73 -10 -97 3 -5 -37 31 -67 -8 -69 -62 -17\012arg axis ints 0,2\012out int16 2,3,4 : 3 -97 -10 -73 -67 31 -37 -5 -17 -62 -69 -8 -32 -98 -32768 32767 20 92 -64 -49 76 97 -86 -7\012case bool/2x3x4-axis-None\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis none\012out bool 2,3,4 : 1 0 0 1 1 0 0 0 1 0 1 1 0 1 0 1 1 0 0 1 1 1 1 1\012case bool/2x3x4-axis-0\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis int 0\012out bool 2,3,4 : 1 1 0 1 0 0 0 1 1 0 0 1 1 1 1 1 1 0 0 1 1 0 1 0\012case bool/2x3x4-axis-1\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis int 1\012out bool 2,3,4 : 1 0 1 0 1 0 0 1 1 1 1 1 1 0 0 1 0 0 0 1 1 1 0 1\012case bool/2x3x4-axis-2\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis int 2\012out bool 2,3,4 : 1 1 1 1 1 0 0 1 0 1 0 1 1 0 1 1 1 0 0 0 1 0 0 1\012case bool/2x3x4-axis--1\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis int -1\012out bool 2,3,4 : 1 1 1 1 1 0 0 1 0 1 0 1 1 0 1 1 1 0 0 0 1 0 0 1\012case bool/2x3x4-axis-0x2\012tol 0\012in x bool 2,3,4 : 1 1 1 1 1 0 0 1 1 0 1 0 1 1 0 1 0 0 0 1 1 0 0 1\012arg axis ints 0,2\012out bool 2,3,4 : 1 0 1 1 1 0 0 0 1 0 0 1 1 1 1 1 1 0 0 1 0 1 0 1\012case bool/2x3x4-axes-scalar\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg axis ints -\012out bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012case bool/2x3x4-axes-0\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg axis ints 0\012out bool 2,3,4 : 1 1 1 1 0 0 1 0 0 1 1 1 0 1 1 1 1 1 0 1 0 0 1 0\012case bool/2x3x4-axes-1x2\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg axis ints 1,2\012out bool 2,3,4 : 0 1 0 0 1 0 1 1 1 1 1 0 1 1 1 0 0 1 0 0 1 1 1 1\012case bool/2x3x4-axes-0x1x2\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg axis ints 0,1,2\012out bool 2,3,4 : 1 1 1 0 0 1 0 0 1 1 1 1 0 1 0 0 1 0 1 1 1 1 1 0\012case bool/2x3x4-axes--1x0\012tol 0\012in x bool 2,3,4 : 0 1 1 1 1 1 0 1 0 0 1 0 1 1 1 1 0 0 1 0 0 1 1 1\012arg axis ints -1,0\012out bool 2,3,4 : 1 1 1 1 0 1 0 0 1 1 1 0 1 1 1 0 1 0 1 1 0 1 0 0\012case int8/2x3x4-axes-scalar\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg axis ints -\012out int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012case int8/2x3x4-axes-0\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg axis ints 0\012out int8 2,3,4 : 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83\012case int8/2x3x4-axes-1x2\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg axis ints 1,2\012out int8 2,3,4 : -83 -85 40 -74 67 -28 -56 -80 -17 79 -128 127 -63 -45 -82 -72 13 7 -72 22 58 -33 66 62\012case int8/2x3x4-axes-0x1x2\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg axis ints 0,1,2\012out int8 2,3,4 : -63 -45 -82 -72 13 7 -72 22 58 -33 66 62 -83 -85 40 -74 67 -28 -56 -80 -17 79 -128 127\012case int8/2x3x4-axes--1x0\012tol 0\012in x int8 2,3,4 : 127 -128 79 -17 -80 -56 -28 67 -74 40 -85 -83 62 66 -33 58 22 -72 7 13 -72 -82 -45 -63\012arg axis ints -1,0\012out int8 2,3,4 : 58 -33 66 62 13 7 -72 22 -63 -45 -82 -72 -17 79 -128 127 67 -28 -56 -80 -83 -85 40 -74\012case int64/2x3x4-axes-scalar\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg axis ints -\012out int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012case int64/2x3x4-axes-0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg axis ints 0\012out int64 2,3,4 : -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65\012case int64/2x3x4-axes-1x2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg axis ints 1,2\012out int64 2,3,4 : 65 74 -96 40 29 -35 38 -81 86 -55 -9223372036854775808 9223372036854775807 68 -13 18 -27 61 -34 -10 10 -16 -77 -7 -68\012case int64/2x3x4-axes-0x1x2\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg axis ints 0,1,2\012out int64 2,3,4 : 68 -13 18 -27 61 -34 -10 10 -16 -77 -7 -68 65 74 -96 40 29 -35 38 -81 86 -55 -9223372036854775808 9223372036854775807\012case int64/2x3x4-axes--1x0\012tol 0\012in x int64 2,3,4 : 9223372036854775807 -9223372036854775808 -55 86 -81 38 -35 29 40 -96 74 65 -68 -7 -77 -16 10 -10 -34 61 -27 18 -13 68\012arg axis ints -1,0\012out int64 2,3,4 : -16 -77 -7 -68 61 -34 -10 10 68 -13 18 -27 86 -55 -9223372036854775808 9223372036854775807 29 -35 38 -81 65 74 -96 40\012case uint8/2x3x4-axes-scalar\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg axis ints -\012out uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012case uint8/2x3x4-axes-0\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg axis ints 0\012out uint8 2,3,4 : 61 54 51 42 36 40 16 92 67 34 28 27 255 0 58 49 82 61 32 35 86 47 84 30\012case uint8/2x3x4-axes-1x2\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg axis ints 1,2\012out uint8 2,3,4 : 30 84 47 86 35 32 61 82 49 58 0 255 27 28 34 67 92 16 40 36 42 51 54 61\012case uint8/2x3x4-axes-0x1x2\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg axis ints 0,1,2\012out uint8 2,3,4 : 27 28 34 67 92 16 40 36 42 51 54 61 30 84 47 86 35 32 61 82 49 58 0 255\012case uint8/2x3x4-axes--1x0\012tol 0\012in x uint8 2,3,4 : 255 0 58 49 82 61 32 35 86 47 84 30 61 54 51 42 36 40 16 92 67 34 28 27\012arg axis ints -1,0\012out uint8 2,3,4 : 42 51 54 61 92 16 40 36 27 28 34 67 49 58 0 255 35 32 61 82 30 84 47 86\012case uint64/2x3x4-axes-scalar\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg axis ints -\012out uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012case uint64/2x3x4-axes-0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg axis ints 0\012out uint64 2,3,4 : 15 37 85 70 17 65 25 65 15 37 66 93 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74\012case uint64/2x3x4-axes-1x2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg axis ints 1,2\012out uint64 2,3,4 : 74 47 58 25 16 84 81 17 62 40 0 18446744073709551615 93 66 37 15 65 25 65 17 70 85 37 15\012case uint64/2x3x4-axes-0x1x2\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg axis ints 0,1,2\012out uint64 2,3,4 : 93 66 37 15 65 25 65 17 70 85 37 15 74 47 58 25 16 84 81 17 62 40 0 18446744073709551615\012case uint64/2x3x4-axes--1x0\012tol 0\012in x uint64 2,3,4 : 18446744073709551615 0 40 62 17 81 84 16 25 58 47 74 15 37 85 70 17 65 25 65 15 37 66 93\012arg axis ints -1,0\012out uint64 2,3,4 : 70 85 37 15 65 25 65 17 93 66 37 15 62 40 0 18446744073709551615 16 84 81 17 74 47 58 25\012case float32/2x3x4-axes-scalar\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg axis ints -\012out float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012case float32/2x3x4-axes-0\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg axis ints 0\012out float32 2,3,4 : 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922 bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9\012case float32/2x3x4-axes-1x2\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg axis ints 1,2\012out float32 2,3,4 : bfbe9ff9 3f3c6325 bf7cf8ca 3fd3af9d bf3e8369 3fa3bc0f bfc80744 3ffc2459 3f5d3abe bfabeec8 3fe16c29 bfee45f1 3e1bf922 bf177677 3f5a874d 3fbc6619 3fa67d13 3e9b78e9 bd8dd1d8 bfb2a337 3f7c1848 3e4c81ed 3ff122b8 3fcf8265\012case float32/2x3x4-axes-0x1x2\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg axis ints 0,1,2\012out float32 2,3,4 : 3e1bf922 bf177677 3f5a874d 3fbc6619 3fa67d13 3e9b78e9 bd8dd1d8 bfb2a337 3f7c1848 3e4c81ed 3ff122b8 3fcf8265 bfbe9ff9 3f3c6325 bf7cf8ca 3fd3af9d bf3e8369 3fa3bc0f bfc80744 3ffc2459 3f5d3abe bfabeec8 3fe16c29 bfee45f1\012case float32/2x3x4-axes--1x0\012tol 0\012in x float32 2,3,4 : bfee45f1 3fe16c29 bfabeec8 3f5d3abe 3ffc2459 bfc80744 3fa3bc0f bf3e8369 3fd3af9d bf7cf8ca 3f3c6325 bfbe9ff9 3fcf8265 3ff122b8 3e4c81ed 3f7c1848 bfb2a337 bd8dd1d8 3e9b78e9 3fa67d13 3fbc6619 3f5a874d bf177677 3e1bf922\012arg axis ints -1,0\012out float32 2,3,4 : 3f7c1848 3e4c81ed 3ff122b8 3fcf8265 3fa67d13 3e9b78e9 bd8dd1d8 bfb2a337 3e1bf922 bf177677 3f5a874d 3fbc6619 3f5d3abe bfabeec8 3fe16c29 bfee45f1 bf3e8369 3fa3bc0f bfc80744 3ffc2459 bfbe9ff9 3f3c6325 bf7cf8ca 3fd3af9d\012case float64/2x3x4-axes-scalar\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg axis ints -\012out float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012case float64/2x3x4-axes-0\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg axis ints 0\012out float64 2,3,4 : bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8 bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa\012case float64/2x3x4-axes-1x2\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg axis ints 1,2\012out float64 2,3,4 : bff5035259a682fa 3fdf11e575d30ef0 bfedfbf4d82d72b4 bff2b3374a67bdfa 3ff5219c29e0e986 3ff2000a1f6a3808 bfef27f8206ccdac bfee9919a836ce94 3fe1b152d219bd58 bfebeb39f254ac0c bfe5db3c48d95ab4 bfc45e2f394cb170 bfff6e1ceef152f8 3fd73773c7f91980 bfe2f81452ed0dbc bfd61e82cff66328 3fcfeb2b29344590 bff592360b11e006 bfe0ee474bb6dfc4 3ff148b5c08bb648 bfd9ada99aec2eb8 bff602b1998f6e3e bfd8759603c31b20 bff2e23c7b399302\012case float64/2x3x4-axes-0x1x2\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg axis ints 0,1,2\012out float64 2,3,4 : bfff6e1ceef152f8 3fd73773c7f91980 bfe2f81452ed0dbc bfd61e82cff66328 3fcfeb2b29344590 bff592360b11e006 bfe0ee474bb6dfc4 3ff148b5c08bb648 bfd9ada99aec2eb8 bff602b1998f6e3e bfd8759603c31b20 bff2e23c7b399302 bff5035259a682fa 3fdf11e575d30ef0 bfedfbf4d82d72b4 bff2b3374a67bdfa 3ff5219c29e0e986 3ff2000a1f6a3808 bfef27f8206ccdac bfee9919a836ce94 3fe1b152d219bd58 bfebeb39f254ac0c bfe5db3c48d95ab4 bfc45e2f394cb170\012case float64/2x3x4-axes--1x0\012tol 0\012in x float64 2,3,4 : bfc45e2f394cb170 bfe5db3c48d95ab4 bfebeb39f254ac0c 3fe1b152d219bd58 bfee9919a836ce94 bfef27f8206ccdac 3ff2000a1f6a3808 3ff5219c29e0e986 bff2b3374a67bdfa bfedfbf4d82d72b4 3fdf11e575d30ef0 bff5035259a682fa bff2e23c7b399302 bfd8759603c31b20 bff602b1998f6e3e bfd9ada99aec2eb8 3ff148b5c08bb648 bfe0ee474bb6dfc4 bff592360b11e006 3fcfeb2b29344590 bfd61e82cff66328 bfe2f81452ed0dbc 3fd73773c7f91980 bfff6e1ceef152f8\012arg axis ints -1,0\012out float64 2,3,4 : bfd9ada99aec2eb8 bff602b1998f6e3e bfd8759603c31b20 bff2e23c7b399302 3fcfeb2b29344590 bff592360b11e006 bfe0ee474bb6dfc4 3ff148b5c08bb648 bfff6e1ceef152f8 3fd73773c7f91980 bfe2f81452ed0dbc bfd61e82cff66328 3fe1b152d219bd58 bfebeb39f254ac0c bfe5db3c48d95ab4 bfc45e2f394cb170 3ff5219c29e0e986 3ff2000a1f6a3808 bfef27f8206ccdac bfee9919a836ce94 bff5035259a682fa 3fdf11e575d30ef0 bfedfbf4d82d72b4 bff2b3374a67bdfa\012case complex128/2x3x4-axis-1\012tol 0\012in x complex128 2,3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8 bff96abe317136e4 bff8a54073fcdc1a bff3079e4faa10f8 3fbdd2b8ea79dbc0 bfed998678d1166c 3fe23565561c6c0c 3fee56cd487cb914 bfe2b32c392ffe98 3ffe0b2e7a694b60 3fd67544bdf3f3c0 3ff6a50087bc40fa bff8c2f00f5181a6 bff0abd4624ee396 3fe2d3b2acd0c350 bfdd35df626c7c08 bfbd1c88919a92c0 3fc098748a77ace0 bffbc0930a1b5ad2 3fd22ea0edaab440 3fd8f26fe04700e0 3ff8c4f273f2e328 3fdaee3bc53d1c78 3ffec63444d51d3c bffbba9c126e4d68\012arg axis int 1\012out complex128 2,3,4 : bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fc098748a77ace0 bffbc0930a1b5ad2 3fd22ea0edaab440 3fd8f26fe04700e0 3ff8c4f273f2e328 3fdaee3bc53d1c78 3ffec63444d51d3c bffbba9c126e4d68 3ffe0b2e7a694b60 3fd67544bdf3f3c0 3ff6a50087bc40fa bff8c2f00f5181a6 bff0abd4624ee396 3fe2d3b2acd0c350 bfdd35df626c7c08 bfbd1c88919a92c0 bff96abe317136e4 bff8a54073fcdc1a bff3079e4faa10f8 3fbdd2b8ea79dbc0 bfed998678d1166c 3fe23565561c6c0c 3fee56cd487cb914 bfe2b32c392ffe98\012case complex64/2x3x4-axis-1\012tol 0\012in x complex64 2,3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990 3e82177b bee0f7d8 3ed10cc3 3f72a8a7 3faec34d bfc01ce6 3f25f0f1 be5c0396 3fc53f3f be183e1c bfce4adb bf84740b 3fb5634e bf1fcf80 3f303a77 3ff89788 3f1a25b3 be817555 bf8c16f9 bf5b06e9 bf516576 3f9de8fb 3f49c10d bfe44d96\012arg axis int 1\012out complex64 2,3,4 : 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3f1a25b3 be817555 bf8c16f9 bf5b06e9 bf516576 3f9de8fb 3f49c10d bfe44d96 3fc53f3f be183e1c bfce4adb bf84740b 3fb5634e bf1fcf80 3f303a77 3ff89788 3e82177b bee0f7d8 3ed10cc3 3f72a8a7 3faec34d bfc01ce6 3f25f0f1 be5c0396\012"}
;
string_0_sysvq0asl const flipCases_0_flijlpcmm = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I16477838634030045993_flijlpcmm)}
;
