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
typedef NU8 UnaryOp_0_opsouyxpu;

#define uNegative_0_opsouyxpu ((NU8)IL64(0))
#define uAbs_0_opsouyxpu ((NU8)IL64(1))
#define uSqrt_0_opsouyxpu ((NU8)IL64(2))
#define uFloor_0_opsouyxpu ((NU8)IL64(3))
#define uCeil_0_opsouyxpu ((NU8)IL64(4))
#define uTrunc_0_opsouyxpu ((NU8)IL64(5))
#define uExp_0_opsouyxpu ((NU8)IL64(6))
#define uLog_0_opsouyxpu ((NU8)IL64(7))
#define uSin_0_opsouyxpu ((NU8)IL64(8))
#define uCos_0_opsouyxpu ((NU8)IL64(9))
#define uLogicalNot_0_opsouyxpu ((NU8)IL64(10))
#define uRound_0_opsouyxpu ((NU8)IL64(11))
#define uIsnan_0_opsouyxpu ((NU8)IL64(12))
#define uIsfinite_0_opsouyxpu ((NU8)IL64(13))
#define uIsinf_0_opsouyxpu ((NU8)IL64(14))
#define uSignbit_0_opsouyxpu ((NU8)IL64(15))
#define uSign_0_opsouyxpu ((NU8)IL64(16))
#define uTan_0_opsouyxpu ((NU8)IL64(17))
#define uAsin_0_opsouyxpu ((NU8)IL64(18))
#define uAcos_0_opsouyxpu ((NU8)IL64(19))
#define uAtan_0_opsouyxpu ((NU8)IL64(20))
#define uSinh_0_opsouyxpu ((NU8)IL64(21))
#define uCosh_0_opsouyxpu ((NU8)IL64(22))
#define uTanh_0_opsouyxpu ((NU8)IL64(23))
#define uAsinh_0_opsouyxpu ((NU8)IL64(24))
#define uAcosh_0_opsouyxpu ((NU8)IL64(25))
#define uAtanh_0_opsouyxpu ((NU8)IL64(26))
#define uExpm1_0_opsouyxpu ((NU8)IL64(27))
#define uLog1p_0_opsouyxpu ((NU8)IL64(28))
#define uLog2_0_opsouyxpu ((NU8)IL64(29))
#define uLog10_0_opsouyxpu ((NU8)IL64(30))
#define uBitwiseInvert_0_opsouyxpu ((NU8)IL64(31))
#define uPositive_0_opsouyxpu ((NU8)IL64(32))
#define uReciprocal_0_opsouyxpu ((NU8)IL64(33))
#define uConj_0_opsouyxpu ((NU8)IL64(34))
#define uReal_0_opsouyxpu ((NU8)IL64(35))
#define uImag_0_opsouyxpu ((NU8)IL64(36))
typedef NU8 BinaryOp_0_opsouyxpu;

#define bAdd_0_opsouyxpu ((NU8)IL64(0))
#define bSubtract_0_opsouyxpu ((NU8)IL64(1))
#define bMultiply_0_opsouyxpu ((NU8)IL64(2))
#define bDivide_0_opsouyxpu ((NU8)IL64(3))
#define bFloorDivide_0_opsouyxpu ((NU8)IL64(4))
#define bRemainder_0_opsouyxpu ((NU8)IL64(5))
#define bEqual_0_opsouyxpu ((NU8)IL64(6))
#define bLess_0_opsouyxpu ((NU8)IL64(7))
#define bLessEqual_0_opsouyxpu ((NU8)IL64(8))
#define bLogicalAnd_0_opsouyxpu ((NU8)IL64(9))
#define bLogicalOr_0_opsouyxpu ((NU8)IL64(10))
#define bLogicalXor_0_opsouyxpu ((NU8)IL64(11))
#define bMaximum_0_opsouyxpu ((NU8)IL64(12))
#define bMinimum_0_opsouyxpu ((NU8)IL64(13))
#define bPow_0_opsouyxpu ((NU8)IL64(14))
#define bAtan2_0_opsouyxpu ((NU8)IL64(15))
#define bHypot_0_opsouyxpu ((NU8)IL64(16))
#define bLogaddexp_0_opsouyxpu ((NU8)IL64(17))
#define bCopysign_0_opsouyxpu ((NU8)IL64(18))
#define bNextafter_0_opsouyxpu ((NU8)IL64(19))
#define bBitwiseAnd_0_opsouyxpu ((NU8)IL64(20))
#define bBitwiseOr_0_opsouyxpu ((NU8)IL64(21))
#define bBitwiseXor_0_opsouyxpu ((NU8)IL64(22))
#define bBitwiseLeftShift_0_opsouyxpu ((NU8)IL64(23))
#define bBitwiseRightShift_0_opsouyxpu ((NU8)IL64(24))
#define bComplex_0_opsouyxpu ((NU8)IL64(25))
typedef NU8 ReduceOp_0_opsouyxpu;

#define rSum_0_opsouyxpu ((NU8)IL64(0))
#define rProd_0_opsouyxpu ((NU8)IL64(1))
#define rMax_0_opsouyxpu ((NU8)IL64(2))
#define rMin_0_opsouyxpu ((NU8)IL64(3))
#define rAny_0_opsouyxpu ((NU8)IL64(4))
#define rAll_0_opsouyxpu ((NU8)IL64(5))
#define rArgmax_0_opsouyxpu ((NU8)IL64(6))
#define rArgmin_0_opsouyxpu ((NU8)IL64(7))
typedef NU8 Place_0_opsouyxpu;

#define onNew_0_opsouyxpu ((NU8)IL64(0))
#define onFirst_0_opsouyxpu ((NU8)IL64(1))
#define onSecond_0_opsouyxpu ((NU8)IL64(2))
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
typedef NU8 DType_0_dtyez3dct1;

#define dtBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dtInt8_0_dtyez3dct1 ((NU8)IL64(1))
#define dtInt16_0_dtyez3dct1 ((NU8)IL64(2))
#define dtInt32_0_dtyez3dct1 ((NU8)IL64(3))
#define dtInt64_0_dtyez3dct1 ((NU8)IL64(4))
#define dtUint8_0_dtyez3dct1 ((NU8)IL64(5))
#define dtUint16_0_dtyez3dct1 ((NU8)IL64(6))
#define dtUint32_0_dtyez3dct1 ((NU8)IL64(7))
#define dtUint64_0_dtyez3dct1 ((NU8)IL64(8))
#define dtFloat32_0_dtyez3dct1 ((NU8)IL64(9))
#define dtFloat64_0_dtyez3dct1 ((NU8)IL64(10))
#define dtComplex64_0_dtyez3dct1 ((NU8)IL64(11))
#define dtComplex128_0_dtyez3dct1 ((NU8)IL64(12))
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern LongString_0_sysvq0asl const strlit_0_I12682538616232704602_ind32misp;
extern LongString_0_sysvq0asl const strlit_0_I1028601411511119286_ind32misp;
extern LongString_0_sysvq0asl const strlit_0_I2341588790204213142_ind32misp;
extern LongString_0_sysvq0asl const strlit_0_I11400470495009812857_ind32misp;
extern LongString_0_sysvq0asl const strlit_0_I5554175458581045338_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I981337687132313845_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I5817958895473892673_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I5360832793319323877_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I2857351376841608691_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I6898050188594125656_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I8583157010961675311_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I10136772116335698714_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I8725008727322942328_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I5686321780947998618_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I6923819069177257623_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I9496862717352779781_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I1466219301333552946_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I5581861321464330334_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I12825798535974961900_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I9469113211277095334_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I454239955807904967_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I3485312364919679526_con0ljxz8;
extern NB8 isInteger_0_dtyez3dct1(DType_0_dtyez3dct1 d_3);
extern NB8 isRealFloat_0_dtyez3dct1(DType_0_dtyez3dct1 d_5);
extern NB8 isNumeric_0_dtyez3dct1(DType_0_dtyez3dct1 d_4);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern LongString_0_sysvq0asl const strlit_0_I10695197141313253164_bachjlq201;
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern LongString_0_sysvq0asl const strlit_0_I15124207755776150609_kerwu16of;
extern DType_0_dtyez3dct1 complexDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_8);
extern DType_0_dtyez3dct1 realDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_7);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
LongString_0_sysvq0asl const strlit_0_I18409404035724375780_opsouyxpu = {
  .fullLen_0 = IL64(73), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an integer to a negative power is not an integer: write a float, x ^ -1.0"}
;
LongString_0_sysvq0asl const strlit_0_I3804437613353933523_opsouyxpu = {
  .fullLen_0 = IL64(77), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": complex numbers have no order. Say which number is meant: abs(z) or real(z)"}
;
LongString_0_sysvq0asl const strlit_0_I17130869019662192518_opsouyxpu = {
  .fullLen_0 = IL64(85), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " would drop the imaginary part: say which number is meant, real(z), imag(z) or abs(z)"}
;
string_0_sysvq0asl const negativePower_0_opsouyxpu = {
  .bytes_0 = 7310589492923884030ull, .more_0 = (&strlit_0_I18409404035724375780_opsouyxpu)}
;
string_0_sysvq0asl name_0_opsouyxpu(UnaryOp_0_opsouyxpu op_0){
  string_0_sysvq0asl result_0;
  nimStrWasMoved((&result_0));
  switch (op_0){
    case IL64(0):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 8532478930725465854ull, .more_0 = (&strlit_0_I12682538616232704602_ind32misp)}
        ;}}
    break;
    case IL64(1):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 1935827203ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(2):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 500136243972ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(3):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 125822936311301ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(4):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 465624720132ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(5):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 109326067987461ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(6):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 1886938371ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(7):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 1735355395ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(8):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 1852404483ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(9):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 1936679683ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(10):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 7809632533195222270ull, .more_0 = (&strlit_0_I1028601411511119286_ind32misp)}
        ;}}
    break;
    case IL64(11):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 110425579418117ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(12):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 121364743940357ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(13):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 8388357179923720702ull, .more_0 = (&strlit_0_I2341588790204213142_ind32misp)}
        ;}}
    break;
    case IL64(14):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 112624401606917ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(15):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 8388344007275148039ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(16):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 474181366532ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(17):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 1851880451ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(18):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 474215571716ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(19):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 495790022916ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(20):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 474081419524ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(21):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 448529003268ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(22):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 448613278468ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(23):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 448528479236ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(24):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 114823424860421ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(25):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 114844999311621ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(26):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 114823290708229ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(27):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 54346108134661ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(28):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 123357491063813ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(29):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 216483720196ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(30):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 52988746886149ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(31):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I11400470495009812857_ind32misp)}
        ;}}
    break;
    case IL64(32):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 8532478965287186686ull, .more_0 = (&strlit_0_I5554175458581045338_con0ljxz8)}
        ;}}
    break;
    case IL64(33):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 8030604683496485630ull, .more_0 = (&strlit_0_I981337687132313845_con0ljxz8)}
        ;}}
    break;
    case IL64(34):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 457119326980ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(35):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 465490506244ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(36):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 444016191748ull, .more_0 = NIM_NIL}
        ;}}
    break;}
  return result_0;}
string_0_sysvq0asl name_1_opsouyxpu(BinaryOp_0_opsouyxpu op_1){
  string_0_sysvq0asl result_1;
  nimStrWasMoved((&result_1));
  switch (op_1){
    case IL64(0):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 1684300035ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(1):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7161130726689436670ull, .more_0 = (&strlit_0_I5817958895473892673_con0ljxz8)}
        ;}}
    break;
    case IL64(2):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7813861302244568574ull, .more_0 = (&strlit_0_I5360832793319323877_con0ljxz8)}
        ;}}
    break;
    case IL64(3):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 28539376768738310ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(4):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7232625349516617470ull, .more_0 = (&strlit_0_I2857351376841608691_con0ljxz8)}
        ;}}
    break;
    case IL64(5):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7236837518399075070ull, .more_0 = (&strlit_0_I6898050188594125656_con0ljxz8)}
        ;}}
    break;
    case IL64(6):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 119165837993221ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(7):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 495857265668ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(8):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 8171042048395537662ull, .more_0 = (&strlit_0_I8583157010961675311_con0ljxz8)}
        ;}}
    break;
    case IL64(9):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7809632533195222270ull, .more_0 = (&strlit_0_I10136772116335698714_con0ljxz8)}
        ;}}
    break;
    case IL64(10):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7809632533195222270ull, .more_0 = (&strlit_0_I8725008727322942328_con0ljxz8)}
        ;}}
    break;
    case IL64(11):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7809632533195222270ull, .more_0 = (&strlit_0_I5686321780947998618_con0ljxz8)}
        ;}}
    break;
    case IL64(12):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7887330622167936263ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(13):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7887330622000688391ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(14):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 2003791875ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(15):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 55449662808325ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(16):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 128021977196549ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(17):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7306074865011748094ull, .more_0 = (&strlit_0_I6923819069177257623_con0ljxz8)}
        ;}}
    break;
    case IL64(18):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7451614023875781630ull, .more_0 = (&strlit_0_I9496862717352779781_con0ljxz8)}
        ;}}
    break;
    case IL64(19):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 8387498508888141566ull, .more_0 = (&strlit_0_I1466219301333552946_con0ljxz8)}
        ;}}
    break;
    case IL64(20):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I5581861321464330334_con0ljxz8)}
        ;}}
    break;
    case IL64(21):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I12825798535974961900_con0ljxz8)}
        ;}}
    break;
    case IL64(22):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I9469113211277095334_con0ljxz8)}
        ;}}
    break;
    case IL64(23):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I454239955807904967_con0ljxz8)}
        ;}}
    break;
    case IL64(24):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I3485312364919679526_con0ljxz8)}
        ;}}
    break;
    case IL64(25):
    {
      {
        result_1 = (string_0_sysvq0asl){
          .bytes_0 = 8675459487327281927ull, .more_0 = NIM_NIL}
        ;}}
    break;}
  return result_1;}
string_0_sysvq0asl name_2_opsouyxpu(ReduceOp_0_opsouyxpu op_2){
  string_0_sysvq0asl result_2;
  nimStrWasMoved((&result_2));
  switch (op_2){
    case IL64(0):
    {
      {
        result_2 = (string_0_sysvq0asl){
          .bytes_0 = 1836413699ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(1):
    {
      {
        result_2 = (string_0_sysvq0asl){
          .bytes_0 = 431366500356ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(2):
    {
      {
        result_2 = (string_0_sysvq0asl){
          .bytes_0 = 2019650819ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(3):
    {
      {
        result_2 = (string_0_sysvq0asl){
          .bytes_0 = 1852402947ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(4):
    {
      {
        result_2 = (string_0_sysvq0asl){
          .bytes_0 = 2037276931ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(5):
    {
      {
        result_2 = (string_0_sysvq0asl){
          .bytes_0 = 1819042051ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(6):
    {
      {
        result_2 = (string_0_sysvq0asl){
          .bytes_0 = 33884119720157446ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(7):
    {
      {
        result_2 = (string_0_sysvq0asl){
          .bytes_0 = 31078166046073094ull, .more_0 = NIM_NIL}
        ;}}
    break;}
  return result_2;}
NB8 isComparison_0_opsouyxpu(BinaryOp_0_opsouyxpu op_3){
  NB8 result_3;
  NB8 X60Qx_0;
  if  (op_3 == IL64(6)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(op_3 == IL64(7)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_0 = NIM_TRUE;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_0 = (op_3 == IL64(8));}
  XC2QXB4Qce_2: ;
  result_3 = X60Qx_0;
  return result_3;}
NB8 isQQuestion_0_opsouyxpu(UnaryOp_0_opsouyxpu op_5){
  NB8 result_5;
  NB8 X60Qx_2;
  if  (op_5 == IL64(12)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_5: ;
  if  (op_5 == IL64(13)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(op_5 == IL64(14)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_2 = NIM_TRUE;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_2 = (op_5 == IL64(15));}
  XC2QXB4Qce_2: ;
  result_5 = X60Qx_2;
  return result_5;}
NB8 isBitwise_0_opsouyxpu(BinaryOp_0_opsouyxpu op_6){
  NB8 result_6;
  NB8 X60Qx_3;
  if  (op_6 == IL64(20)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_6: ;
  if  (op_6 == IL64(21)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_5: ;
  if  (op_6 == IL64(22)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(op_6 == IL64(23)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_3 = NIM_TRUE;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_3 = (op_6 == IL64(24));}
  XC2QXB4Qce_2: ;
  result_6 = X60Qx_3;
  return result_6;}
NB8 isPlain_0_opsouyxpu(BinaryOp_0_opsouyxpu op_7, DType_0_dtyez3dct1 d_0){
  NB8 result_7;
  switch (op_7){
    case IL64(0):
    case IL64(1):
    case IL64(2):
    case IL64(12):
    case IL64(13):
    {
      {
        NB8 X60Qx_4;
        NB8 X60Qx_5 = isInteger_0_dtyez3dct1(d_0);
        if  (X60Qx_5) {
          {
            X60Qx_4 = NIM_TRUE;}}
        else {
          {
            NB8 X60Qx_6 = isRealFloat_0_dtyez3dct1(d_0);
            X60Qx_4 = X60Qx_6;}}
        ;
        result_7 = X60Qx_4;}}
    break;
    case IL64(3):
    {
      {
        result_7 = isRealFloat_0_dtyez3dct1(d_0);}}
    break;
    default:
    {
      {
        result_7 = NIM_FALSE;}}
    break;}
  return result_7;}
DType_0_dtyez3dct1 operandDType_0_opsouyxpu(BinaryOp_0_opsouyxpu op_8, DType_0_dtyez3dct1 d_1){
  DType_0_dtyez3dct1 result_8;
  {
    if  (op_8 == IL64(3)) {
      {
        goto X60QL_9;}}
    ;
    if  ((!(op_8 == IL64(25)))) {
      {
        goto X60QL_8;}}
    ;
    X60QL_9: ;
    if  (d_1 == IL64(0)) {
      {
        goto X60QL_10;}}
    ;
    {
      NB8 X60Qx_11 = isInteger_0_dtyez3dct1(d_1);
      if  ((!X60Qx_11)) {
        {
          goto X60QL_8;}}
      ;}
    X60QL_10: ;
    result_8 = IL64(10);}
  goto X60QL_7;
  X60QL_8: ;
  {
    result_8 = d_1;}
  X60QL_7: ;
  return result_8;}
NB8 supports_0_opsouyxpu(UnaryOp_0_opsouyxpu op_9, DType_0_dtyez3dct1 d_2){
  NB8 result_9;
  switch (op_9){
    case IL64(0):
    case IL64(32):
    case IL64(1):
    case IL64(11):
    case IL64(16):
    {
      {
        result_9 = isNumeric_0_dtyez3dct1(d_2);}}
    break;
    case IL64(2):
    case IL64(6):
    case IL64(7):
    case IL64(8):
    case IL64(9):
    case IL64(17):
    case IL64(18):
    case IL64(19):
    case IL64(20):
    case IL64(21):
    case IL64(22):
    case IL64(23):
    case IL64(24):
    case IL64(25):
    case IL64(26):
    case IL64(27):
    case IL64(28):
    case IL64(29):
    case IL64(30):
    case IL64(33):
    {
      {
        NB8 X60Qx_12;
        NB8 X60Qx_13 = isRealFloat_0_dtyez3dct1(d_2);
        if  (X60Qx_13) {
          {
            X60Qx_12 = NIM_TRUE;}}
        else {
          {
            NB8 X60Qx_14 = isComplex_0_dtyez3dct1(d_2);
            X60Qx_12 = X60Qx_14;}}
        ;
        result_9 = X60Qx_12;}}
    break;
    case IL64(15):
    {
      {
        result_9 = isRealFloat_0_dtyez3dct1(d_2);}}
    break;
    case IL64(3):
    case IL64(4):
    case IL64(5):
    {
      {
        NB8 X60Qx_15;
        NB8 X60Qx_16 = isInteger_0_dtyez3dct1(d_2);
        if  (X60Qx_16) {
          {
            X60Qx_15 = NIM_TRUE;}}
        else {
          {
            NB8 X60Qx_17 = isRealFloat_0_dtyez3dct1(d_2);
            X60Qx_15 = X60Qx_17;}}
        ;
        result_9 = X60Qx_15;}}
    break;
    case IL64(31):
    {
      {
        NB8 X60Qx_18;
        if  (d_2 == IL64(0)) {
          {
            X60Qx_18 = NIM_TRUE;}}
        else {
          {
            NB8 X60Qx_19 = isInteger_0_dtyez3dct1(d_2);
            X60Qx_18 = X60Qx_19;}}
        ;
        result_9 = X60Qx_18;}}
    break;
    case IL64(10):
    {
      {
        result_9 = (d_2 == IL64(0));}}
    break;
    case IL64(12):
    case IL64(13):
    case IL64(14):
    {
      {
        result_9 = NIM_TRUE;}}
    break;
    case IL64(34):
    case IL64(35):
    case IL64(36):
    {
      {
        result_9 = isComplex_0_dtyez3dct1(d_2);}}
    break;}
  return result_9;}
NB8 supports_1_opsouyxpu(BinaryOp_0_opsouyxpu op_10, DType_0_dtyez3dct1 d_3){
  NB8 result_10;
  switch (op_10){
    case IL64(0):
    case IL64(1):
    case IL64(2):
    case IL64(14):
    {
      {
        result_10 = isNumeric_0_dtyez3dct1(d_3);}}
    break;
    case IL64(4):
    case IL64(5):
    {
      {
        NB8 X60Qx_20;
        NB8 X60Qx_21 = isInteger_0_dtyez3dct1(d_3);
        if  (X60Qx_21) {
          {
            X60Qx_20 = NIM_TRUE;}}
        else {
          {
            NB8 X60Qx_22 = isRealFloat_0_dtyez3dct1(d_3);
            X60Qx_20 = X60Qx_22;}}
        ;
        result_10 = X60Qx_20;}}
    break;
    case IL64(6):
    {
      {
        result_10 = NIM_TRUE;}}
    break;
    case IL64(7):
    case IL64(8):
    {
      {
        NB8 X60Qx_23 = isComplex_0_dtyez3dct1(d_3);
        result_10 = (!X60Qx_23);}}
    break;
    case IL64(3):
    {
      {
        NB8 X60Qx_24;
        NB8 X60Qx_25 = isRealFloat_0_dtyez3dct1(d_3);
        if  (X60Qx_25) {
          {
            X60Qx_24 = NIM_TRUE;}}
        else {
          {
            NB8 X60Qx_26 = isComplex_0_dtyez3dct1(d_3);
            X60Qx_24 = X60Qx_26;}}
        ;
        result_10 = X60Qx_24;}}
    break;
    case IL64(15):
    case IL64(16):
    case IL64(17):
    case IL64(18):
    case IL64(19):
    case IL64(25):
    {
      {
        result_10 = isRealFloat_0_dtyez3dct1(d_3);}}
    break;
    case IL64(20):
    case IL64(21):
    case IL64(22):
    {
      {
        NB8 X60Qx_27;
        if  (d_3 == IL64(0)) {
          {
            X60Qx_27 = NIM_TRUE;}}
        else {
          {
            NB8 X60Qx_28 = isInteger_0_dtyez3dct1(d_3);
            X60Qx_27 = X60Qx_28;}}
        ;
        result_10 = X60Qx_27;}}
    break;
    case IL64(23):
    case IL64(24):
    {
      {
        result_10 = isInteger_0_dtyez3dct1(d_3);}}
    break;
    case IL64(9):
    case IL64(10):
    case IL64(11):
    {
      {
        result_10 = (d_3 == IL64(0));}}
    break;
    case IL64(12):
    case IL64(13):
    {
      {
        NB8 X60Qx_29 = isComplex_0_dtyez3dct1(d_3);
        result_10 = (!X60Qx_29);}}
    break;}
  return result_10;}
NB8 supports_2_opsouyxpu(ReduceOp_0_opsouyxpu op_11, DType_0_dtyez3dct1 d_4){
  NB8 result_11;
  NB8 X60Qx_30;
  NB8 X60Qx_31 = isComplex_0_dtyez3dct1(d_4);
  if  ((!X60Qx_31)) {
    {
      X60Qx_30 = NIM_TRUE;}}
  else {
    {
      NB8 X60Qx_32;
      if  (op_11 == IL64(2)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_5: ;
      if  (op_11 == IL64(3)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      if  (op_11 == IL64(6)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        X60Qx_32 = (!(op_11 == IL64(7)));}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        X60Qx_32 = NIM_FALSE;}
      XC2QXB4Qce_2: ;
      X60Qx_30 = X60Qx_32;}}
  ;
  result_11 = X60Qx_30;
  return result_11;}
string_0_sysvq0asl refusal_0_opsouyxpu(string_0_sysvq0asl what_0, DType_0_dtyez3dct1 d_5){
  string_0_sysvq0asl result_12;
  nimStrWasMoved((&result_12));
  {
    NB8 X60Qx_35 = isComplex_0_dtyez3dct1(d_5);
    if  ((!X60Qx_35)) {
      {
        goto X60QL_34;}}
    ;
    {
      NB8 X60Qx_37 = eqQ_21_sysvq0asl(what_0, (string_0_sysvq0asl){
        .bytes_0 = 495857265668ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_37) {
        {
          goto X60QL_36;}}
      ;}
    {
      NB8 X60Qx_38 = eqQ_21_sysvq0asl(what_0, (string_0_sysvq0asl){
        .bytes_0 = 8171042048395537662ull, .more_0 = (&strlit_0_I8583157010961675311_con0ljxz8)}
      );
      if  (X60Qx_38) {
        {
          goto X60QL_36;}}
      ;}
    {
      NB8 X60Qx_39 = eqQ_21_sysvq0asl(what_0, (string_0_sysvq0asl){
        .bytes_0 = 7887330622167936263ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_39) {
        {
          goto X60QL_36;}}
      ;}
    {
      NB8 X60Qx_40 = eqQ_21_sysvq0asl(what_0, (string_0_sysvq0asl){
        .bytes_0 = 7887330622000688391ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_40) {
        {
          goto X60QL_36;}}
      ;}
    {
      NB8 X60Qx_41 = eqQ_21_sysvq0asl(what_0, (string_0_sysvq0asl){
        .bytes_0 = 2019650819ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_41) {
        {
          goto X60QL_36;}}
      ;}
    {
      NB8 X60Qx_42 = eqQ_21_sysvq0asl(what_0, (string_0_sysvq0asl){
        .bytes_0 = 1852402947ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_42) {
        {
          goto X60QL_36;}}
      ;}
    {
      NB8 X60Qx_43 = eqQ_21_sysvq0asl(what_0, (string_0_sysvq0asl){
        .bytes_0 = 500136112900ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_43) {
        {
          goto X60QL_36;}}
      ;}
    {
      NB8 X60Qx_44 = eqQ_21_sysvq0asl(what_0, (string_0_sysvq0asl){
        .bytes_0 = 8390891597192126727ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_44) {
        {
          goto X60QL_36;}}
      ;}
    {
      NB8 X60Qx_45 = eqQ_21_sysvq0asl(what_0, (string_0_sysvq0asl){
        .bytes_0 = 8316006054851081214ull, .more_0 = (&strlit_0_I10695197141313253164_bachjlq201)}
      );
      if  ((!X60Qx_45)) {
        {
          goto X60QL_34;}}
      ;}
    X60QL_36: ;
    string_0_sysvq0asl X60Qdc_1 = name_0_dtyez3dct1(d_5);
    NI64 X60Qx_46 = len_4_sysvq0asl(what_0);
    NI64 X60Qx_47 = len_4_sysvq0asl(X60Qdc_1);
    string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_46 + X60Qx_47)) + IL64(4))));
    add_2_sysvq0asl((&X60Qdc_2), what_0);
    add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
      .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
    result_12 = ampQ_3_sysvq0asl(X60Qdc_2, (string_0_sysvq0asl){
      .bytes_0 = 7813865678659664638ull, .more_0 = (&strlit_0_I3804437613353933523_opsouyxpu)}
    );
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);}
  goto X60QL_33;
  X60QL_34: ;
  {
    string_0_sysvq0asl X60Qx_48 = ampQ_3_sysvq0asl(what_0, (string_0_sysvq0asl){
      .bytes_0 = 8390045716468801790ull, .more_0 = (&strlit_0_I15124207755776150609_kerwu16of)}
    );
    string_0_sysvq0asl X60Qx_49 = name_0_dtyez3dct1(d_5);
    nimStrDestroy(result_12);
    result_12 = ampQ_3_sysvq0asl(X60Qx_48, X60Qx_49);
    nimStrDestroy(X60Qx_49);
    nimStrDestroy(X60Qx_48);}
  X60QL_33: ;
  return result_12;}
string_0_sysvq0asl castRefusal_0_opsouyxpu(DType_0_dtyez3dct1 source_0, DType_0_dtyez3dct1 to_0){
  string_0_sysvq0asl result_13;
  nimStrWasMoved((&result_13));
  result_13 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  {
    NB8 X60Qx_51 = isComplex_0_dtyez3dct1(source_0);
    if  ((!X60Qx_51)) {
      {
        goto X60QL_50;}}
    ;
    {
      NB8 X60Qx_52 = isComplex_0_dtyez3dct1(to_0);
      if  (X60Qx_52) {
        {
          goto X60QL_50;}}
      ;}
    if  (to_0 == IL64(0)) {
      {
        goto X60QL_50;}}
    ;
    string_0_sysvq0asl X60Qdc_3 = name_0_dtyez3dct1(source_0);
    string_0_sysvq0asl X60Qdc_4 = name_0_dtyez3dct1(to_0);
    NI64 X60Qx_53 = len_4_sysvq0asl(X60Qdc_3);
    NI64 X60Qx_54 = len_4_sysvq0asl(X60Qdc_4);
    string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_53 + X60Qx_54)) + IL64(4))));
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_3);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 139308834820ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
    nimStrDestroy(result_13);
    result_13 = ampQ_3_sysvq0asl(X60Qdc_5, (string_0_sysvq0asl){
      .bytes_0 = 2334109758521811198ull, .more_0 = (&strlit_0_I17130869019662192518_opsouyxpu)}
    );
    nimStrDestroy(X60Qdc_5);
    nimStrDestroy(X60Qdc_4);
    nimStrDestroy(X60Qdc_3);}
  X60QL_50: ;
  return result_13;}
DType_0_dtyez3dct1 resultDType_0_opsouyxpu(BinaryOp_0_opsouyxpu op_12, DType_0_dtyez3dct1 d_6){
  DType_0_dtyez3dct1 result_14;
  NB8 X60Qx_55;
  {
    {
      if  (op_12 == IL64(6)) {
        goto XC2QXB4QctX60Qh_5;}
      ;
      XC2QXB4QczX60Qh_4: ;
      if  ((!(op_12 == IL64(7)))) {
        goto XC2QXB4QclX60Qh_6;}
      ;
      XC2QXB4QctX60Qh_5: ;
      {
        X60Qx_55 = NIM_TRUE;}
      goto XC2QXB4QceX60Qh_7;
      XC2QXB4QclX60Qh_6: ;
      {
        X60Qx_55 = (op_12 == IL64(8));}
      XC2QXB4QceX60Qh_7: ;
      returnLabelX60Qh_8: ;}}
  if  (X60Qx_55) {
    {
      result_14 = IL64(0);}}
  else {
    {
      if  (op_12 == IL64(25)) {
        {
          result_14 = complexDType_0_dtyez3dct1(d_6);}}
      else {
        {
          result_14 = d_6;}}
      ;}}
  ;
  return result_14;}
DType_0_dtyez3dct1 resultDType_1_opsouyxpu(UnaryOp_0_opsouyxpu op_13, DType_0_dtyez3dct1 d_7){
  DType_0_dtyez3dct1 result_15;
  NB8 X60Qx_56;
  {
    {
      if  (op_13 == IL64(12)) {
        goto XC2QXB4QctX60Qh_14;}
      ;
      XC2QXB4QczX60Qh_12: ;
      if  (op_13 == IL64(13)) {
        goto XC2QXB4QctX60Qh_14;}
      ;
      XC2QXB4QczX60Qh_13: ;
      if  ((!(op_13 == IL64(14)))) {
        goto XC2QXB4QclX60Qh_15;}
      ;
      XC2QXB4QctX60Qh_14: ;
      {
        X60Qx_56 = NIM_TRUE;}
      goto XC2QXB4QceX60Qh_16;
      XC2QXB4QclX60Qh_15: ;
      {
        X60Qx_56 = (op_13 == IL64(15));}
      XC2QXB4QceX60Qh_16: ;
      returnLabelX60Qh_17: ;}}
  if  (X60Qx_56) {
    {
      result_15 = IL64(0);}}
  else {
    {
      if  (op_13 == IL64(1)) {
        goto XC2QXB4Qct_1;}
      ;
      XC2QXB4Qcz_5: ;
      if  (op_13 == IL64(35)) {
        goto XC2QXB4Qct_1;}
      ;
      XC2QXB4Qcz_4: ;
      if  ((!(op_13 == IL64(36)))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        result_15 = realDType_0_dtyez3dct1(d_7);}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        result_15 = d_7;}
      XC2QXB4Qce_2: ;}}
  ;
  return result_15;}
DType_0_dtyez3dct1 resultDType_2_opsouyxpu(ReduceOp_0_opsouyxpu op_14, DType_0_dtyez3dct1 d_8){
  DType_0_dtyez3dct1 result_16;
  switch (op_14){
    case IL64(0):
    case IL64(1):
    {
      {
        DKind_0_dtyez3dct1 X60Qx_57 = kind_0_dtyez3dct1(d_8);
        switch (X60Qx_57){
          case IL64(0):
          case IL64(1):
          {
            {
              result_16 = IL64(4);}}
          break;
          case IL64(2):
          {
            {
              result_16 = IL64(8);}}
          break;
          case IL64(3):
          case IL64(4):
          {
            {
              result_16 = d_8;}}
          break;}}}
    break;
    case IL64(2):
    case IL64(3):
    {
      {
        result_16 = d_8;}}
    break;
    case IL64(4):
    case IL64(5):
    {
      {
        result_16 = IL64(0);}}
    break;
    case IL64(6):
    case IL64(7):
    {
      {
        result_16 = IL64(4);}}
    break;}
  return result_16;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
