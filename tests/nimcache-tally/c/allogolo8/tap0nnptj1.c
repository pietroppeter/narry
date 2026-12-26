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
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct seq_0_Iotb7mc_alg6wab0a seq_0_Iotb7mc_alg6wab0a;
typedef struct TapeArray_0_tap0nnptj1 TapeArray_0_tap0nnptj1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef NU8 StepKind_0_tap0nnptj1;

#define skHeld_0_tap0nnptj1 ((NU8)IL64(0))
#define skUnary_0_tap0nnptj1 ((NU8)IL64(1))
#define skBinary_0_tap0nnptj1 ((NU8)IL64(2))
#define skCast_0_tap0nnptj1 ((NU8)IL64(3))
#define skCall_0_tap0nnptj1 ((NU8)IL64(4))
typedef NU8 Call_0_tap0nnptj1;

#define cSelect_0_tap0nnptj1 ((NU8)IL64(0))
#define cReduce_0_tap0nnptj1 ((NU8)IL64(1))
#define cScan_0_tap0nnptj1 ((NU8)IL64(2))
#define cJoin_0_tap0nnptj1 ((NU8)IL64(3))
#define cTake_0_tap0nnptj1 ((NU8)IL64(4))
#define cSort_0_tap0nnptj1 ((NU8)IL64(5))
#define cArgsort_0_tap0nnptj1 ((NU8)IL64(6))
#define cSearch_0_tap0nnptj1 ((NU8)IL64(7))
#define cMatrixProduct_0_tap0nnptj1 ((NU8)IL64(8))
#define cReshape_0_tap0nnptj1 ((NU8)IL64(9))
#define cPermute_0_tap0nnptj1 ((NU8)IL64(10))
#define cSlice_0_tap0nnptj1 ((NU8)IL64(11))
#define cPick_0_tap0nnptj1 ((NU8)IL64(12))
#define cDiagonal_0_tap0nnptj1 ((NU8)IL64(13))
#define cBroadcast_0_tap0nnptj1 ((NU8)IL64(14))
#define cReal_0_tap0nnptj1 ((NU8)IL64(15))
#define cImag_0_tap0nnptj1 ((NU8)IL64(16))
#define cWrite_0_tap0nnptj1 ((NU8)IL64(17))
#define cWriteWhere_0_tap0nnptj1 ((NU8)IL64(18))
#define cScatter_0_tap0nnptj1 ((NU8)IL64(19))
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct Reading_0_tap0nnptj1{
  Call_0_tap0nnptj1 call_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;}
Reading_0_tap0nnptj1;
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
typedef struct seq_0_I59hxbx_tap0nnptj1{
  NI64 len_0;
  Reading_0_tap0nnptj1* data_0;}
seq_0_I59hxbx_tap0nnptj1;
typedef struct seq_0_Iyggxd91_tap0nnptj1{
  NI64 len_0;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** data_0;}
seq_0_Iyggxd91_tap0nnptj1;
typedef struct Step_Obj_0_tap0nnptj1{
  StepKind_0_tap0nnptj1 kind_0;
  DType_0_dtyez3dct1 dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* held_0;
  UnaryOp_0_opsouyxpu unaryOp_0;
  BinaryOp_0_opsouyxpu binaryOp_0;
  Call_0_tap0nnptj1 call_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;
  NB8 flag_0;
  ReduceOp_0_opsouyxpu fold_0;
  seq_0_I59hxbx_tap0nnptj1 path_0;
  seq_0_Iyggxd91_tap0nnptj1 inputs_0;
  NI64 depth_0;
  NI64 at_0;}
Step_Obj_0_tap0nnptj1;
typedef struct seq_0_Iztfini_tap0nnptj1{
  NI64 len_0;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** data_0;}
seq_0_Iztfini_tap0nnptj1;
typedef struct Place_Obj_0_tap0nnptj1{
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* step_0;
  NI64 writes_0;
  NB8 locked_0;
  seq_0_Iztfini_tap0nnptj1 whole_0;
  seq_0_I59hxbx_tap0nnptj1 path_0;
  seq_0_Iotb7mc_alg6wab0a strides_0;
  NB8 stretched_0;
  NI64 seen_0;}
Place_Obj_0_tap0nnptj1;
typedef struct TapeArray_0_tap0nnptj1{
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* place_0;}
TapeArray_0_tap0nnptj1;
typedef struct seq_0_Iysn62v1_con0ljxz8{
  NI64 len_0;
  seq_0_Iotb7mc_alg6wab0a* data_0;}
seq_0_Iysn62v1_con0ljxz8;
typedef struct Tape_0_tap0nnptj1{
  seq_0_Iyggxd91_tap0nnptj1 steps_0;
  seq_0_Iysn62v1_con0ljxz8 reads_0;
  seq_0_Iotb7mc_alg6wab0a readers_0;}
Tape_0_tap0nnptj1;
typedef struct seq_0_Ivxj9fw_bufycwoyy1{
  NI64 len_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** data_0;}
seq_0_Ivxj9fw_bufycwoyy1;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct seq_0_Ic0k024_dis5o5k5u1{
  NI64 len_0;
  TapeArray_0_tap0nnptj1* data_0;}
seq_0_Ic0k024_dis5o5k5u1;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Ie5z3t5_tap0nnptj1{
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** a_0;
  NI64 len_0;}
openArray_0_Ie5z3t5_tap0nnptj1;
typedef struct openArray_0_Iuna4th_tap0nnptj1{
  Reading_0_tap0nnptj1* a_0;
  NI64 len_0;}
openArray_0_Iuna4th_tap0nnptj1;
typedef struct openArray_0_Infd36o_bufycwoyy1{
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_0;
  NI64 len_0;}
openArray_0_Infd36o_bufycwoyy1;
typedef struct openArray_0_Is1cpu01_tap0nnptj1{
  TapeArray_0_tap0nnptj1* a_0;
  NI64 len_0;}
openArray_0_Is1cpu01_tap0nnptj1;
typedef struct CpuArray_Obj_0_bufycwoyy1{
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* buf_0;
  DType_0_dtyez3dct1 dt_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Iotb7mc_alg6wab0a strides_0;
  NI64 offset_0;
  NB8 readOnly_0;}
CpuArray_Obj_0_bufycwoyy1;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1{
  NI r_00;
  CpuArray_Obj_0_bufycwoyy1 d_00;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1{
  NI r_00;
  Step_Obj_0_tap0nnptj1 d_00;}
X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1{
  NI r_00;
  Place_Obj_0_tap0nnptj1 d_00;}
X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct RootObj_0_sysvq0asl{
  Rtti_0_sysvq0asl* vt_00;}
RootObj_0_sysvq0asl;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl msg_0;}
Exception_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm{
  NI r_00;
  Exception_0_sysvq0asl d_00;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm;
typedef struct X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1{
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* a[IL64(1)];}
X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef NU8 ErrorCode_0_sysvq0asl;

#define Success_0_sysvq0asl ((NU8)IL64(0))
#define OverflowError_0_sysvq0asl ((NU8)IL64(1))
#define Failure_0_sysvq0asl ((NU8)IL64(2))
#define BugError_0_sysvq0asl ((NU8)IL64(3))
#define IndexError_0_sysvq0asl ((NU8)IL64(4))
#define RangeError_0_sysvq0asl ((NU8)IL64(5))
#define OverlapError_0_sysvq0asl ((NU8)IL64(6))
#define SyntaxError_0_sysvq0asl ((NU8)IL64(7))
#define OutOfMemError_0_sysvq0asl ((NU8)IL64(8))
#define DiskFullError_0_sysvq0asl ((NU8)IL64(9))
#define StackOverflow_0_sysvq0asl ((NU8)IL64(10))
#define IOError_0_sysvq0asl ((NU8)IL64(11))
#define ValueError_0_sysvq0asl ((NU8)IL64(12))
#define KeyError_0_sysvq0asl ((NU8)IL64(13))
#define EndOfStreamError_0_sysvq0asl ((NU8)IL64(14))
#define SkipError_0_sysvq0asl ((NU8)IL64(15))
#define FullError_0_sysvq0asl ((NU8)IL64(16))
#define EmptyError_0_sysvq0asl ((NU8)IL64(17))
#define BusyError_0_sysvq0asl ((NU8)IL64(18))
#define DeadResource_0_sysvq0asl ((NU8)IL64(19))
#define ResourceExhaustedError_0_sysvq0asl ((NU8)IL64(20))
#define DescriptorExhaustedError_0_sysvq0asl ((NU8)IL64(21))
#define PermissionDenied_0_sysvq0asl ((NU8)IL64(22))
#define RetryError_0_sysvq0asl ((NU8)IL64(23))
#define TimeoutError_0_sysvq0asl ((NU8)IL64(24))
#define InterruptedError_0_sysvq0asl ((NU8)IL64(25))
#define DeadlockError_0_sysvq0asl ((NU8)IL64(26))
#define LockedError_0_sysvq0asl ((NU8)IL64(27))
#define FormatMismatch_0_sysvq0asl ((NU8)IL64(28))
#define AlreadyConnected_0_sysvq0asl ((NU8)IL64(29))
#define AddressNotAvailable_0_sysvq0asl ((NU8)IL64(30))
#define AddressFamilyUnsupported_0_sysvq0asl ((NU8)IL64(31))
#define BadOperation_0_sysvq0asl ((NU8)IL64(32))
#define AbortedOperation_0_sysvq0asl ((NU8)IL64(33))
#define UnimplementedOperation_0_sysvq0asl ((NU8)IL64(34))
#define AlreadyInProgress_0_sysvq0asl ((NU8)IL64(35))
#define NameTooLong_0_sysvq0asl ((NU8)IL64(36))
#define NameExists_0_sysvq0asl ((NU8)IL64(37))
#define NameNotFound_0_sysvq0asl ((NU8)IL64(38))
#define ContentTooLong_0_sysvq0asl ((NU8)IL64(39))
#define BadDescriptor_0_sysvq0asl ((NU8)IL64(40))
#define BadExecutable_0_sysvq0asl ((NU8)IL64(41))
#define BadLink_0_sysvq0asl ((NU8)IL64(42))
#define BadProtocol_0_sysvq0asl ((NU8)IL64(43))
#define ProtocolError_0_sysvq0asl ((NU8)IL64(44))
#define ReadonlyProtection_0_sysvq0asl ((NU8)IL64(45))
#define SegFault_0_sysvq0asl ((NU8)IL64(46))
#define DiskCorruption_0_sysvq0asl ((NU8)IL64(47))
#define Disconnected_0_sysvq0asl ((NU8)IL64(48))
#define RefusedConnection_0_sysvq0asl ((NU8)IL64(49))
#define UnreachableHost_0_sysvq0asl ((NU8)IL64(50))
#define UnrecoverableState_0_sysvq0asl ((NU8)IL64(51))
#define AuthenticationRequired_0_sysvq0asl ((NU8)IL64(52))
#define RedirectError_0_sysvq0asl ((NU8)IL64(53))
#define Reserved1_0_sysvq0asl ((NU8)IL64(54))
#define Reserved2_0_sysvq0asl ((NU8)IL64(55))
#define Reserved3_0_sysvq0asl ((NU8)IL64(56))
#define Reserved4_0_sysvq0asl ((NU8)IL64(57))
#define Reserved5_0_sysvq0asl ((NU8)IL64(58))
#define Reserved6_0_sysvq0asl ((NU8)IL64(59))
#define Reserved7_0_sysvq0asl ((NU8)IL64(60))
#define Reserved8_0_sysvq0asl ((NU8)IL64(61))
#define Reserved9_0_sysvq0asl ((NU8)IL64(62))
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct Scalar_0_scaaox7jj{
  DType_0_dtyez3dct1 dtype_0;
  NF64 f_0;
  NF64 im_0;
  NI64 i_0;
  NU64 u_0;}
Scalar_0_scaaox7jj;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  Scalar_0_scaaox7jj fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201;
typedef struct ArrayError_Obj_0_faignbvsy1{
  Exception_0_sysvq0asl Q;}
ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22{
  NI r_00;
  ArrayError_Obj_0_faignbvsy1 d_00;}
X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct seq_0_Ijmiee61_con0ljxz8{
  NI64 len_0;
  NU64* data_0;}
seq_0_Ijmiee61_con0ljxz8;
typedef struct Values_0_val65rcmq1{
  DType_0_dtyez3dct1 dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
Values_0_val65rcmq1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  Values_0_val65rcmq1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1{
  ErrorCode_0_sysvq0asl fld_0;
  TapeArray_0_tap0nnptj1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1;
typedef struct X60Qt_0_IAarrayArefSX50laceX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1{
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* a[IL64(1)];}
X60Qt_0_IAarrayArefSX50laceX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1;
typedef struct X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS2_tap0nnptj1{
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* a[IL64(2)];}
X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS2_tap0nnptj1;
typedef struct X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S3_tap0nnptj1{
  TapeArray_0_tap0nnptj1 a[IL64(3)];}
X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S3_tap0nnptj1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iflf8jf1_con0ljxz8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1;
typedef struct X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1{
  TapeArray_0_tap0nnptj1 a[IL64(1)];}
X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1;
typedef struct X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1{
  TapeArray_0_tap0nnptj1 a[IL64(2)];}
X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1;
typedef struct X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1{
  NI64 a[IL64(4)];}
X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(Exception_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1SEAnimcallZAfalseZAR51_ask8eew22)(ArrayError_Obj_0_faignbvsy1*);
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef NU8 Place_0_opsouyxpu;

#define onNew_0_opsouyxpu ((NU8)IL64(0))
#define onFirst_0_opsouyxpu ((NU8)IL64(1))
#define onSecond_0_opsouyxpu ((NU8)IL64(2))
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef NU8 CopyMode_0_shahzjeb5;

#define copyIfNeeded_0_shahzjeb5 ((NU8)IL64(0))
#define copyAlways_0_shahzjeb5 ((NU8)IL64(1))
#define copyNever_0_shahzjeb5 ((NU8)IL64(2))
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef N_CDECL_PTR(void,  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs)(void*);
typedef struct Numbers_0_I7ro4cf1_ariqv3zzs{
  NB8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I7ro4cf1_ariqv3zzs;
typedef struct Numbers_0_I3p523h_ariqv3zzs{
  NI8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I3p523h_ariqv3zzs;
typedef struct Numbers_0_Iwwxxzg1_ariqv3zzs{
  NI16* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Iwwxxzg1_ariqv3zzs;
typedef struct Numbers_0_Ialug1c1_ariqv3zzs{
  NI32* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Ialug1c1_ariqv3zzs;
typedef struct Numbers_0_Iupjo531_ariqv3zzs{
  NI64* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Iupjo531_ariqv3zzs;
typedef struct Numbers_0_Il34eg8_ariqv3zzs{
  NU8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Il34eg8_ariqv3zzs;
typedef struct Numbers_0_Ipwo682_ariqv3zzs{
  NU16* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Ipwo682_ariqv3zzs;
typedef struct Numbers_0_Iyonsx01_ariqv3zzs{
  NU32* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Iyonsx01_ariqv3zzs;
typedef struct Numbers_0_Ikiqn6s1_ariqv3zzs{
  NU64* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Ikiqn6s1_ariqv3zzs;
typedef struct Numbers_0_Id2xy7l_ariqv3zzs{
  NF32* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Id2xy7l_ariqv3zzs;
typedef struct Numbers_0_I7tianu1_ariqv3zzs{
  NF64* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I7tianu1_ariqv3zzs;
typedef struct Buffer_Obj_0_bufycwoyy1{
  NB8 frozen_0;
  DType_0_dtyez3dct1 dtype_0;
  union {
    struct {
      Numbers_0_I7ro4cf1_ariqv3zzs b_0;}
    ;
    struct {
      Numbers_0_I3p523h_ariqv3zzs i8_0;}
    ;
    struct {
      Numbers_0_Iwwxxzg1_ariqv3zzs i16_0;}
    ;
    struct {
      Numbers_0_Ialug1c1_ariqv3zzs i32_0;}
    ;
    struct {
      Numbers_0_Iupjo531_ariqv3zzs i64_0;}
    ;
    struct {
      Numbers_0_Il34eg8_ariqv3zzs u8_0;}
    ;
    struct {
      Numbers_0_Ipwo682_ariqv3zzs u16_0;}
    ;
    struct {
      Numbers_0_Iyonsx01_ariqv3zzs u32_0;}
    ;
    struct {
      Numbers_0_Ikiqn6s1_ariqv3zzs u64_0;}
    ;
    struct {
      Numbers_0_Id2xy7l_ariqv3zzs f32_0;}
    ;
    struct {
      Numbers_0_I7tianu1_ariqv3zzs f64_0;}
    ;
    struct {
      }
    ;}
  ;}
Buffer_Obj_0_bufycwoyy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs{
  NI r_00;
  Buffer_Obj_0_bufycwoyy1 d_00;}
X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_9);
static inline seq_0_I59hxbx_tap0nnptj1 newSeqUninit_0_Io9kpn1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_11);
static inline openArray_0_Ie5z3t5_tap0nnptj1 toOpenArray_1_Iynyn8_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* s_44);
static inline seq_0_Iyggxd91_tap0nnptj1 newSeqUninit_0_I87a9hy1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_13);
static inline seq_0_Iztfini_tap0nnptj1 newSeqUninit_0_IaysvpdX60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_15);
static inline seq_0_Iysn62v1_con0ljxz8 newSeqUninit_0_IsderpbX60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_17);
seq_0_Iyggxd91_tap0nnptj1 atQ_0_Iuf2dnu_tap0nnptj1(X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1 a_54);
static inline NI64 len_3_Ika9iop1_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1 s_46);
static inline X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** getQ_8_Izdvf97X60Qbody_0_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* sX60Qb_47, NI64 iX60Qb_14);
static inline X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** getQ_8_Izdvf97_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* s_47, NI64 i_14);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_tap0nnptj1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_49, NI64 iX60Qb_15);
static inline void add_0_Iwtsdg91_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* s_51, X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* elem_10);
static inline X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* pop_0_Isyq3vd1_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* s_57);
static inline openArray_0_Iuna4th_tap0nnptj1 toOpenArray_1_Ibk6ed71_tap0nnptj1(seq_0_I59hxbx_tap0nnptj1* s_60);
static inline seq_0_Ivxj9fw_bufycwoyy1 newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_19);
static inline seq_0_Iflf8jf1_con0ljxz8 newSeqUninit_0_I5mozxi1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_21);
static inline void putQ_8_Iui2fmm_tap0nnptj1(seq_0_Ivxj9fw_bufycwoyy1* s_75, NI64 i_25, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* elem_16);
static inline NB8 alone_0_Igz1enc1_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* x_14);
static inline NI64 len_3_I1mb3a51_tap0nnptj1(seq_0_Iztfini_tap0nnptj1 s_76);
static inline X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** getQ_8_Ie91gah_tap0nnptj1(seq_0_Iztfini_tap0nnptj1* s_77, NI64 i_26);
seq_0_Iztfini_tap0nnptj1 atQ_0_Ihs49gw_tap0nnptj1(X60Qt_0_IAarrayArefSX50laceX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1 a_62);
static inline void add_0_Iyputdf1_tap0nnptj1(seq_0_I59hxbx_tap0nnptj1* s_78, Reading_0_tap0nnptj1 elem_17);
seq_0_Iyggxd91_tap0nnptj1 atQ_0_Ii1peth1_tap0nnptj1(X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS2_tap0nnptj1 a_63);
static inline openArray_0_Is1cpu01_tap0nnptj1 toOpenArray_1_I6okucs1_tap0nnptj1(seq_0_Ic0k024_dis5o5k5u1* s_80);
seq_0_Ic0k024_dis5o5k5u1 atQ_0_Ihgzv4n_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S3_tap0nnptj1 a_66);
seq_0_Ic0k024_dis5o5k5u1 atQ_0_I8j9hpo1_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1 a_67);
static inline TapeArray_0_tap0nnptj1* getQ_8_Io7cyou_tap0nnptj1(seq_0_Ic0k024_dis5o5k5u1* s_83, NI64 i_32);
seq_0_Ic0k024_dis5o5k5u1 atQ_0_Ibxq5la_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1 a_68);
seq_0_Iflf8jf1_con0ljxz8 newSeq_1_Ioabsx91X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_24);
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_25);
seq_0_Iotb7mc_alg6wab0a atQ_0_Ivb7rdr1_tap0nnptj1(X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1 a_69);
static inline NI64 len_6_Ixx0h8g1_tap0nnptj1(openArray_0_Ie5z3t5_tap0nnptj1 a_72);
static inline X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** getQ_11_IjlgxifX60Qbody_0_tap0nnptj1(openArray_0_Ie5z3t5_tap0nnptj1 xX60Qb_17, NI64 idxX60Qb_5);
static inline NB8 seqFenceEnter_0_Ie4fc0d1_tap0nnptj1(void);
static inline NI64 len_6_Ipkqt5r1_tap0nnptj1(openArray_0_Iuna4th_tap0nnptj1 a_73);
static inline Reading_0_tap0nnptj1* getQ_11_Irl6lf5X60Qbody_0_tap0nnptj1(openArray_0_Iuna4th_tap0nnptj1 xX60Qb_18, NI64 idxX60Qb_6);
static inline X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** getQ_11_I45wk6fX60Qbody_0_tap0nnptj1(openArray_0_Infd36o_bufycwoyy1 xX60Qb_19, NI64 idxX60Qb_7);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_20, NI64 idxX60Qb_8);
static inline NB8 seqFenceEnter_0_Iejteny_tap0nnptj1(void);
static inline NI64 len_6_If4qjbm_tap0nnptj1(openArray_0_Is1cpu01_tap0nnptj1 a_75);
static inline TapeArray_0_tap0nnptj1* getQ_11_Ieuiyuc1X60Qbody_0_tap0nnptj1(openArray_0_Is1cpu01_tap0nnptj1 xX60Qb_21, NI64 idxX60Qb_9);
static inline seq_0_Ic0k024_dis5o5k5u1 newSeqUninit_0_Illrp9m1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_33);
void eQdestroy_1_I63v34k1_tap0nnptj1(seq_0_I59hxbx_tap0nnptj1 s_125);
seq_0_I59hxbx_tap0nnptj1 eQdup_1_Icaol1g_tap0nnptj1(seq_0_I59hxbx_tap0nnptj1 a_85);
void eQdestroy_1_Isq5cku_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1 s_128);
seq_0_Iyggxd91_tap0nnptj1 eQdup_1_Im3fjqc1_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1 a_86);
void eQdestroy_1_I38476m1_tap0nnptj1(seq_0_Iztfini_tap0nnptj1 s_131);
static inline NB8 seqFenceEnter_0_Iuppwxg_tap0nnptj1(void);
void eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(Reading_0_tap0nnptj1 dest_0);
Reading_0_tap0nnptj1 eQdupQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(Reading_0_tap0nnptj1 src_0);
void eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(Step_Obj_0_tap0nnptj1* dest_0);
void eQdestroyQ_SX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(Place_Obj_0_tap0nnptj1* dest_0);
void eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1 dest_0);
void eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1* dest_0);
TapeArray_0_tap0nnptj1 eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1 src_0);
void eQdestroyQ_SX54apeX2e0X2etap0nnptj1_0_tap0nnptj1(Tape_0_tap0nnptj1* dest_0);
void eQwasmovedQ_SX54apeX2e0X2etap0nnptj1_0_tap0nnptj1(Tape_0_tap0nnptj1* dest_0);
void eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* dest_0);
void eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** dest_0);
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* src_0);
void eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* dest_0);
void eQwasmovedQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** dest_0);
X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* src_0);
void eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* dest_0);
void eQwasmovedQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** dest_0);
X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* eQdupQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* src_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tap0nnptj1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tap0nnptj1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 dest_0);
void eQdestroyQ_AarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_0_tap0nnptj1(X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1 dest_0);
void eQdestroyQ_AarraySX54apeX41rrayX2e0X2etap0nnptj1S1_0_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1 dest_0);
void eQdestroyQ_AarraySX54apeX41rrayX2e0X2etap0nnptj1S2_0_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1 dest_0);
extern X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* emptyCpuArray_0_cpuy20tdr1(void);
extern void* allocFixed_0_sysvq0asl(NI64 size_35);
extern N_NOINLINE void __attribute__((noreturn)) panicOutOfMem_0_sysvq0asl(void);
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
extern DType_0_dtyez3dct1 dtype_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_1);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(CpuArray_Obj_0_bufycwoyy1* dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern ErrorCode_0_sysvq0asl load_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_2, Values_0_val65rcmq1* v_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline void add_0_Idj7cdl_con0ljxz8(seq_0_Iysn62v1_con0ljxz8* s_66, seq_0_Iotb7mc_alg6wab0a elem_17);
static inline NI64 pop_0_I2onziw1_nif0bno621(seq_0_Iotb7mc_alg6wab0a* s_65);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 reshape_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_26, seq_0_Iotb7mc_alg6wab0a shape_1, CopyMode_0_shahzjeb5 mode_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 permute_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_27, seq_0_Iotb7mc_alg6wab0a axes_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 slice_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_28, NI64 axis_0, NI64 start_0, NI64 stop_0, NI64 step_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 pick_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_29, NI64 axis_1, NI64 at_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 diagonal_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_31, NI64 offset_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 broadcastTo_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_30, seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 unary_0_cpuy20tdr1(UnaryOp_0_opsouyxpu op_1, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_7);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
static inline X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** getQ_8_I218t15_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1* s_14, NI64 i_7);
extern NB8 isFree_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 copy_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_4);
extern seq_0_Iotb7mc_alg6wab0a strides_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_19);
extern NB8 isContiguous_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_1, seq_0_Iotb7mc_alg6wab0a strides_0);
extern ErrorCode_0_sysvq0asl write_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_24, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_5);
extern ErrorCode_0_sysvq0asl writeWhere_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_34, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* mask_0, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_8);
extern ErrorCode_0_sysvq0asl scatter_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_42, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* places_1, NI64 axis_8, NI64 axes_3, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 binaryOver_0_cpuy20tdr1(BinaryOp_0_opsouyxpu op_3, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_11, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_1, NB8 first_0, NB8 second_0, Place_0_opsouyxpu* place_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 astype_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_13, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 select_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* c_5, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_33, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 reduce_0_cpuy20tdr1(ReduceOp_0_opsouyxpu op_8, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_36, seq_0_Iotb7mc_alg6wab0a axes_1, NB8 keepdims_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 scan_0_cpuy20tdr1(ReduceOp_0_opsouyxpu op_9, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_37, NI64 axis_4);
static inline openArray_0_Infd36o_bufycwoyy1 toOpenArray_1_Ifpxuyx1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1* s_15);
static inline NI64 len_6_I2koemx_bufycwoyy1(openArray_0_Infd36o_bufycwoyy1 a_13);
static inline void add_0_Ic8rmeh_dis5o5k5u1(seq_0_Ivxj9fw_bufycwoyy1* s_19, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* elem_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 join_0_cpuy20tdr1(seq_0_Ivxj9fw_bufycwoyy1 parts_0, NI64 axis_5);
extern void eQdestroy_1_I14zl9l1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1 s_35);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 take_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_39, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* indices_0, NI64 axis_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 sort_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_43, NI64 axis_9, NB8 descending_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 argsort_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_44, NI64 axis_10, NB8 descending_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 search_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_45, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* probes_0, NB8 right_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 matrixProduct_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_46, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_13);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
static inline seq_0_Iotb7mc_alg6wab0a* getQ_8_Iiqbqix1_dra68ls39(seq_0_Iysn62v1_con0ljxz8* s_55, NI64 i_25);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
extern NB8 sameShape_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a a_0, seq_0_Iotb7mc_alg6wab0a b_0);
extern NI64 size_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_0);
static inline void add_0_Irnc3p1_dectcgkg81(seq_0_Iflf8jf1_con0ljxz8* s_32, NB8 elem_8);
static inline void putQ_8_Id8qcrh_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_34, NI64 i_121, NB8 elem_4);
static inline NB8* getQ_8_Ist65uy_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_33, NI64 i_120);
extern void eQdestroy_1_I7a20g9_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8 s_168);
extern seq_0_Iotb7mc_alg6wab0a rowStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_0);
extern Scalar_0_scaaox7jj scalar_1_scaaox7jj(NI64 x_1, DType_0_dtyez3dct1 dtype_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 fit_0_scaaox7jj(Scalar_0_scaaox7jj* s_5, DType_0_dtyez3dct1 to_0);
extern ErrorCode_0_sysvq0asl fill_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_32, DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_3, Scalar_0_scaaox7jj* s_2);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
static inline void eQwasMoved_1_Iclgwvd1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1* s_36);
extern void eQdestroy_1_Il9fjhi1_con0ljxz8(seq_0_Iysn62v1_con0ljxz8 s_165);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 axisIndex_0_shahzjeb5(NI64 axis_0, NI64 ndim_0);
extern ErrorCode_0_sysvq0asl sliceRange_0_shahzjeb5(NI64 n_0, NI64 start_0, NI64 stop_0, NI64 step_0, NI64* first_0, NI64* count_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 diagonalShape_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_6, NI64 offset_0, NI64* row_0, NI64* column_0);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_3);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern NB8 supports_0_opsouyxpu(UnaryOp_0_opsouyxpu op_9, DType_0_dtyez3dct1 d_2);
extern string_0_sysvq0asl name_0_opsouyxpu(UnaryOp_0_opsouyxpu op_0);
extern string_0_sysvq0asl refusal_0_opsouyxpu(string_0_sysvq0asl what_0, DType_0_dtyez3dct1 d_5);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern DType_0_dtyez3dct1 resultDType_1_opsouyxpu(UnaryOp_0_opsouyxpu op_13, DType_0_dtyez3dct1 d_7);
extern string_0_sysvq0asl name_1_opsouyxpu(BinaryOp_0_opsouyxpu op_1);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern LongString_0_sysvq0asl const strlit_0_I2863024547475521576_cpuy20tdr1;
extern NB8 supports_1_opsouyxpu(BinaryOp_0_opsouyxpu op_10, DType_0_dtyez3dct1 d_3);
extern DType_0_dtyez3dct1 resultDType_0_opsouyxpu(BinaryOp_0_opsouyxpu op_12, DType_0_dtyez3dct1 d_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 broadcastShapes_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a a_1, seq_0_Iotb7mc_alg6wab0a b_1);
extern string_0_sysvq0asl castRefusal_0_opsouyxpu(DType_0_dtyez3dct1 source_0, DType_0_dtyez3dct1 to_0);
extern LongString_0_sysvq0asl const strlit_0_I12670558373960879505_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I9523533131219835207_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I13186562517392310779_cpuy20tdr1;
extern void eQdestroy_1_I0b3ajt_dis5o5k5u1(seq_0_Ic0k024_dis5o5k5u1 s_48);
extern NB8 supports_2_opsouyxpu(ReduceOp_0_opsouyxpu op_11, DType_0_dtyez3dct1 d_4);
extern string_0_sysvq0asl name_2_opsouyxpu(ReduceOp_0_opsouyxpu op_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 axesOf_0_shahzjeb5(openArray_0_Ij9i6zj_alg6wab0a axes_0, NI64 ndim_1);
extern seq_0_Iotb7mc_alg6wab0a reducedShape_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_4, seq_0_Iflf8jf1_con0ljxz8 reduced_0, NB8 keepdims_0);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern LongString_0_sysvq0asl const strlit_0_I5584126111883094825_cpuy20tdr1;
extern DType_0_dtyez3dct1 resultDType_2_opsouyxpu(ReduceOp_0_opsouyxpu op_14, DType_0_dtyez3dct1 d_8);
extern LongString_0_sysvq0asl const strlit_0_I15505445510345859961_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I12446272804431283836_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I8165406339032822204_cpuy20tdr1;
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I4848423354398759182_cpuy20tdr1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 concatShape_0_shahzjeb5(seq_0_Iysn62v1_con0ljxz8 shapes_1, NI64 axis_1);
extern string_0_sysvq0asl shapeText_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_2);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern LongString_0_sysvq0asl const strlit_0_I7277705501484823792_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I5333024260538514483_braz3ue8c;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 trues_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* mask_1);
extern NB8 isInteger_0_dtyez3dct1(DType_0_dtyez3dct1 d_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 takeShape_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_5, seq_0_Iotb7mc_alg6wab0a indices_0, NI64 axis_2);
extern LongString_0_sysvq0asl const strlit_0_I16504084431488352179_cpuy20tdr1;
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern LongString_0_sysvq0asl const strlit_0_I15028388454780728523_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I17023903569659181665_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I7679763591989664463_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I10695197141313253164_bachjlq201;
extern LongString_0_sysvq0asl const strlit_0_I6162943976584612282_cpuy20tdr1;
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 matmulShape_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a a_2, seq_0_Iotb7mc_alg6wab0a b_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 reshapeTarget_0_shahzjeb5(NI64 size_0, seq_0_Iotb7mc_alg6wab0a shape_3);
extern seq_0_Iotb7mc_alg6wab0a reshapedStrides_0_resxo5vsx1(seq_0_Iotb7mc_alg6wab0a shape_0, seq_0_Iotb7mc_alg6wab0a strides_0, seq_0_Iotb7mc_alg6wab0a newShape_0, NB8* ok_0);
extern LongString_0_sysvq0asl const strlit_0_I10933960429228043924_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I11836752227223714650_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I5662283399885705083_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I11959868310930745741_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I3041128716946537554_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5236863827951641799_cpuy20tdr1;
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern seq_0_Iotb7mc_alg6wab0a broadcastStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_2, seq_0_Iotb7mc_alg6wab0a strides_1, seq_0_Iotb7mc_alg6wab0a to_0, NB8* ok_1);
extern LongString_0_sysvq0asl const strlit_0_I8853427438068790155_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I11024289555222739595_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I7275570352615176861_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I15260651093204321259_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I17315126524248070429_braz3ue8c;
extern LongString_0_sysvq0asl const strlit_0_I14803565864370819106_braz3ue8c;
extern LongString_0_sysvq0asl const strlit_0_I562679482137643882_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I11139239514497188475_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I12323762797243261030_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I874712173214820637_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I15984497332292335284_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I5599442247105544704_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I1702454083252534125_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I2858626300673098256_cpuy20tdr1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_15, openArray_0_Ij9i6zj_alg6wab0a index_1);
extern LongString_0_sysvq0asl const strlit_0_I12010083968853354569_cpuy20tdr1;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern LongString_0_sysvq0asl const strlit_0_I3549552136080872769_dir38pj6l;
static inline NI64 memSizeInBytes_0_Ih4q01h_con0ljxz8(NI64 size_31);
LongString_0_sysvq0asl const strlit_0_I8100961960666020097_tap0nnptj1 = {
  .fullLen_0 = IL64(26), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "not a way to read an array"}
;
LongString_0_sysvq0asl const strlit_0_I14706395750274930661_tap0nnptj1 = {
  .fullLen_0 = IL64(49), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an index is a whole number, and this array holds "}
;
LongString_0_sysvq0asl const strlit_0_I15494108084552087322_tap0nnptj1 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " numbers for an array with "}
;
NU16 const tapeCapabilities_0_tap0nnptj1 = ((NU16)251ull);
X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* newStep_0_tap0nnptj1(StepKind_0_tap0nnptj1 kind_0, seq_0_Iyggxd91_tap0nnptj1 inputs_0, DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_0){
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* result_0;
  eQwasmovedQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&result_0));
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_0 = emptyCpuArray_0_cpuy20tdr1();
  seq_0_Iotb7mc_alg6wab0a X60Qx_1 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_I59hxbx_tap0nnptj1 X60Qx_2 = newSeqUninit_0_Io9kpn1X60Qbody_0_tap0nnptj1(IL64(0));
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_1 = X60Qx_0;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_2 = X60Qx_1;
  seq_0_I59hxbx_tap0nnptj1 X60Qtmp_3 = X60Qx_2;
  void* X60Qxc_0 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1));
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_0 = ((X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*)X60Qxc_0);
  if  (X60Qtmp_0 == NIM_NIL) {
    panicOutOfMem_0_sysvq0asl();}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_1 = eQdup_1_Is27omc_alg6wab0a(shape_0);
  seq_0_Iyggxd91_tap0nnptj1 X60Qxc_2 = eQdup_1_Im3fjqc1_tap0nnptj1(inputs_0);
  (*X60Qtmp_0) = (X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1){
    .r_00 = IL64(0), .d_00 = (Step_Obj_0_tap0nnptj1){
      .kind_0 = kind_0, .dtype_0 = dtype_0, .shape_0 = X60Qxc_1, .held_0 = X60Qtmp_1, .unaryOp_0 = IL64(0), .binaryOp_0 = IL64(0), .call_0 = IL64(0), .ints_0 = X60Qtmp_2, .flag_0 = NIM_FALSE, .fold_0 = IL64(0), .path_0 = X60Qtmp_3, .inputs_0 = X60Qxc_2, .depth_0 = IL64(0), .at_0 = IL64(-1)}}
  ;
  result_0 = X60Qtmp_0;
  openArray_0_Ie5z3t5_tap0nnptj1 X60Qx_3 = toOpenArray_1_Iynyn8_tap0nnptj1((&inputs_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ixx0h8g1_tap0nnptj1(X60Qx_3);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_2 = getQ_11_IjlgxifX60Qbody_0_tap0nnptj1(X60Qx_3, X60Qii_0);
          {
            if  ((*result_0).d_00.depth_0 <= (*(*X60Qii_2)).d_00.depth_0) {
              {
                (*result_0).d_00.depth_0 = ((NI64)((*(*X60Qii_2)).d_00.depth_0 + IL64(1)));}}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ixx0h8g1_tap0nnptj1(X60Qx_3);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  return result_0;}
X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* holding_0_tap0nnptj1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* numbers_0){
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* result_2;
  {
    {
      (*(&result_2)) = NIM_NIL;
      returnLabelX60Qh_2: ;}}
  seq_0_Iyggxd91_tap0nnptj1 X60Qx_4;
  {
    {
      X60Qx_4 = (seq_0_Iyggxd91_tap0nnptj1){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_8: ;}}
  DType_0_dtyez3dct1 X60Qx_5 = dtype_0_cpuy20tdr1(numbers_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_6 = shape_0_cpuy20tdr1(numbers_0);
  result_2 = newStep_0_tap0nnptj1(IL64(0), X60Qx_4, X60Qx_5, X60Qx_6);
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_4 = (&(*result_2).d_00.held_0);
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qlhs_5 = (*result_2).d_00.held_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_3;
  {
    {
      if  (numbers_0) {
        arcInc_0_sysvq0asl((&(*numbers_0).r_00));}
      ;
      X60Qxc_3 = numbers_0;
      returnLabelX60Qh_18: ;}}
  (*X60Qlhs_4) = X60Qxc_3;
  {
    {
      if  (X60Qlhs_5) {
        NB8 X60QxX60Qh_20 = arcDec_0_sysvq0asl((&(*X60Qlhs_5).r_00));
        if  (X60QxX60Qh_20) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60Qlhs_5).d_00));
          deallocFixed_0_sysvq0asl(X60Qlhs_5);}
        ;}
      ;
      returnLabelX60Qh_21: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_6);
  {
    {
      if  ((!(X60Qx_4.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_23 = IL64(0);
          if  (iX60Qh_23 < X60Qx_4.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_27 = X60Qx_4.data_0[iX60Qh_23];
                  {
                    if  (destX60Qh_27) {
                      NB8 X60QxX60Qh_28 = arcDec_0_sysvq0asl((&(*destX60Qh_27).r_00));
                      if  (X60QxX60Qh_28) {
                        {
                          Step_Obj_0_tap0nnptj1* destX60Qh_30 = (&(*destX60Qh_27).d_00);
                          {
                            eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_30).inputs_0);
                            {
                              seq_0_I59hxbx_tap0nnptj1 sX60Qh_32 = (*destX60Qh_30).path_0;
                              {
                                if  ((!(sX60Qh_32.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_33 = IL64(0);
                                    if  (iX60Qh_33 < sX60Qh_32.len_0) {
                                      while  (NIM_TRUE) {
                                        {
                                          eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_32.data_0[iX60Qh_33]);
                                          iX60Qh_33 = ((NI64)(iX60Qh_33 + IL64(1)));}
                                        if (!(iX60Qh_33 < sX60Qh_32.len_0)) break;}}
                                    ;
                                    XC2QXB4QlxX60Qh_34: ;
                                    NB8 fencedX60Qh_35 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_32.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_35);}}
                                ;
                                returnLabelX60Qh_36: ;}}
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_37 = (*destX60Qh_30).ints_0;
                              {
                                if  ((!(sX60Qh_37.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_38 = IL64(0);
                                    XC2QXB4QlxX60Qh_39: ;
                                    NB8 fencedX60Qh_40 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_37.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_40);}}
                                ;
                                returnLabelX60Qh_41: ;}}
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_42 = (*destX60Qh_30).held_0;
                              {
                                if  (destX60Qh_42) {
                                  NB8 X60QxX60Qh_43 = arcDec_0_sysvq0asl((&(*destX60Qh_42).r_00));
                                  if  (X60QxX60Qh_43) {
                                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_42).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_42);}
                                  ;}
                                ;
                                returnLabelX60Qh_44: ;}}
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_45 = (*destX60Qh_30).shape_0;
                              {
                                if  ((!(sX60Qh_45.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_46 = IL64(0);
                                    XC2QXB4QlxX60Qh_47: ;
                                    NB8 fencedX60Qh_48 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_45.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_48);}}
                                ;
                                returnLabelX60Qh_49: ;}}
                            returnLabelX60Qh_31: ;}}
                        deallocFixed_0_sysvq0asl(destX60Qh_27);}
                      ;}
                    ;
                    returnLabelX60Qh_29: ;}}
                iX60Qh_23 = ((NI64)(iX60Qh_23 + IL64(1)));}
              if (!(iX60Qh_23 < X60Qx_4.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_24: ;
          NB8 fencedX60Qh_25;
          {
            {
              fencedX60Qh_25 = NIM_FALSE;
              returnLabelX60Qh_51: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_4.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_25);}}
      ;
      returnLabelX60Qh_26: ;}}
  return result_2;}
X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* whole_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* step_0){
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* result_3;
  eQwasmovedQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&result_3));
  seq_0_Iztfini_tap0nnptj1 X60Qx_7 = newSeqUninit_0_IaysvpdX60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_I59hxbx_tap0nnptj1 X60Qx_8 = newSeqUninit_0_Io9kpn1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_9 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Iztfini_tap0nnptj1 X60Qtmp_7 = X60Qx_7;
  seq_0_I59hxbx_tap0nnptj1 X60Qtmp_8 = X60Qx_8;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_9 = X60Qx_9;
  void* X60Qxc_4 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1));
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_6 = ((X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*)X60Qxc_4);
  if  (X60Qtmp_6 == NIM_NIL) {
    panicOutOfMem_0_sysvq0asl();}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_5 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(step_0);
  (*X60Qtmp_6) = (X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1){
    .r_00 = IL64(0), .d_00 = (Place_Obj_0_tap0nnptj1){
      .step_0 = X60Qxc_5, .writes_0 = IL64(0), .locked_0 = NIM_FALSE, .whole_0 = X60Qtmp_7, .path_0 = X60Qtmp_8, .strides_0 = X60Qtmp_9, .stretched_0 = NIM_FALSE, .seen_0 = IL64(0)}}
  ;
  result_3 = X60Qtmp_6;
  return result_3;}
TapeArray_0_tap0nnptj1 emptyTapeArray_0_tap0nnptj1(void){
  TapeArray_0_tap0nnptj1 result_4;
  {
    {
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_54 = (&(*(&result_4)).place_0);
        {
          (*destX60Qh_54) = NIM_NIL;
          returnLabelX60Qh_55: ;}}
      returnLabelX60Qh_53: ;}}
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_10 = emptyCpuArray_0_cpuy20tdr1();
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_11;
  {
    {
      {
        {
          (*(&X60Qx_11)) = NIM_NIL;
          returnLabelX60Qh_66: ;}}
      seq_0_Iyggxd91_tap0nnptj1 X60QxX60Qh_58;
      {
        {
          X60QxX60Qh_58 = (seq_0_Iyggxd91_tap0nnptj1){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_72: ;}}
      DType_0_dtyez3dct1 X60QxX60Qh_59 = dtype_0_cpuy20tdr1(X60Qx_10);
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_60 = shape_0_cpuy20tdr1(X60Qx_10);
      X60Qx_11 = newStep_0_tap0nnptj1(IL64(0), X60QxX60Qh_58, X60QxX60Qh_59, X60QxX60Qh_60);
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_61 = (&(*X60Qx_11).d_00.held_0);
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QlhsX60Qh_62 = (*X60Qx_11).d_00.held_0;
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_63;
      {
        {
          if  (X60Qx_10) {
            arcInc_0_sysvq0asl((&(*X60Qx_10).r_00));}
          ;
          X60QxcX60Qh_63 = X60Qx_10;
          returnLabelX60Qh_82: ;}}
      (*X60QlhsX60Qh_61) = X60QxcX60Qh_63;
      {
        {
          if  (X60QlhsX60Qh_62) {
            NB8 X60QxX60Qh_84 = arcDec_0_sysvq0asl((&(*X60QlhsX60Qh_62).r_00));
            if  (X60QxX60Qh_84) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60QlhsX60Qh_62).d_00));
              deallocFixed_0_sysvq0asl(X60QlhsX60Qh_62);}
            ;}
          ;
          returnLabelX60Qh_85: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60QxX60Qh_60);
      {
        {
          if  ((!(X60QxX60Qh_58.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_87 = IL64(0);
              if  (iX60Qh_87 < X60QxX60Qh_58.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_91 = X60QxX60Qh_58.data_0[iX60Qh_87];
                      {
                        if  (destX60Qh_91) {
                          NB8 X60QxX60Qh_92 = arcDec_0_sysvq0asl((&(*destX60Qh_91).r_00));
                          if  (X60QxX60Qh_92) {
                            {
                              Step_Obj_0_tap0nnptj1* destX60Qh_94 = (&(*destX60Qh_91).d_00);
                              {
                                eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_94).inputs_0);
                                eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_94).path_0);
                                eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_94).ints_0);
                                eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_94).held_0);
                                eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_94).shape_0);
                                returnLabelX60Qh_95: ;}}
                            deallocFixed_0_sysvq0asl(destX60Qh_91);}
                          ;}
                        ;
                        returnLabelX60Qh_93: ;}}
                    iX60Qh_87 = ((NI64)(iX60Qh_87 + IL64(1)));}
                  if (!(iX60Qh_87 < X60QxX60Qh_58.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_88: ;
              NB8 fencedX60Qh_89;
              {
                {
                  fencedX60Qh_89 = NIM_FALSE;
                  returnLabelX60Qh_97: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60QxX60Qh_58.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_89);}}
          ;
          returnLabelX60Qh_90: ;}}
      returnLabelX60Qh_64: ;}}
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_12 = whole_0_tap0nnptj1(X60Qx_11);
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_10 = X60Qx_12;
  result_4 = (TapeArray_0_tap0nnptj1){
    .place_0 = X60Qtmp_10}
  ;
  {
    {
      if  (X60Qx_11) {
        NB8 X60QxX60Qh_99 = arcDec_0_sysvq0asl((&(*X60Qx_11).r_00));
        if  (X60QxX60Qh_99) {
          {
            Step_Obj_0_tap0nnptj1* destX60Qh_101 = (&(*X60Qx_11).d_00);
            {
              {
                seq_0_Iyggxd91_tap0nnptj1 sX60Qh_103 = (*destX60Qh_101).inputs_0;
                {
                  if  ((!(sX60Qh_103.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_104 = IL64(0);
                      if  (iX60Qh_104 < sX60Qh_103.len_0) {
                        while  (NIM_TRUE) {
                          {
                            eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_103.data_0[iX60Qh_104]);
                            iX60Qh_104 = ((NI64)(iX60Qh_104 + IL64(1)));}
                          if (!(iX60Qh_104 < sX60Qh_103.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_105: ;
                      NB8 fencedX60Qh_106;
                      {
                        {
                          fencedX60Qh_106 = NIM_FALSE;
                          returnLabelX60Qh_109: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_103.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_106);}}
                  ;
                  returnLabelX60Qh_107: ;}}
              {
                seq_0_I59hxbx_tap0nnptj1 sX60Qh_110 = (*destX60Qh_101).path_0;
                {
                  if  ((!(sX60Qh_110.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_111 = IL64(0);
                      if  (iX60Qh_111 < sX60Qh_110.len_0) {
                        while  (NIM_TRUE) {
                          {
                            {
                              Reading_0_tap0nnptj1 destX60Qh_115 = sX60Qh_110.data_0[iX60Qh_111];
                              {
                                eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_115.ints_0);
                                returnLabelX60Qh_116: ;}}
                            iX60Qh_111 = ((NI64)(iX60Qh_111 + IL64(1)));}
                          if (!(iX60Qh_111 < sX60Qh_110.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_112: ;
                      NB8 fencedX60Qh_113;
                      {
                        {
                          fencedX60Qh_113 = NIM_FALSE;
                          returnLabelX60Qh_118: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_110.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_113);}}
                  ;
                  returnLabelX60Qh_114: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_119 = (*destX60Qh_101).ints_0;
                {
                  if  ((!(sX60Qh_119.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_120 = IL64(0);
                      XC2QXB4QlxX60Qh_121: ;
                      NB8 fencedX60Qh_122;
                      {
                        {
                          fencedX60Qh_122 = NIM_FALSE;
                          returnLabelX60Qh_125: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_119.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_122);}}
                  ;
                  returnLabelX60Qh_123: ;}}
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_126 = (*destX60Qh_101).held_0;
                {
                  if  (destX60Qh_126) {
                    NB8 X60QxX60Qh_127 = arcDec_0_sysvq0asl((&(*destX60Qh_126).r_00));
                    if  (X60QxX60Qh_127) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_126).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_126);}
                    ;}
                  ;
                  returnLabelX60Qh_128: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_129 = (*destX60Qh_101).shape_0;
                {
                  if  ((!(sX60Qh_129.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_130 = IL64(0);
                      XC2QXB4QlxX60Qh_131: ;
                      NB8 fencedX60Qh_132;
                      {
                        {
                          fencedX60Qh_132 = NIM_FALSE;
                          returnLabelX60Qh_135: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_129.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_132);}}
                  ;
                  returnLabelX60Qh_133: ;}}
              returnLabelX60Qh_102: ;}}
          deallocFixed_0_sysvq0asl(X60Qx_11);}
        ;}
      ;
      returnLabelX60Qh_100: ;}}
  {
    {
      if  (X60Qx_10) {
        NB8 X60QxX60Qh_137 = arcDec_0_sysvq0asl((&(*X60Qx_10).r_00));
        if  (X60QxX60Qh_137) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60Qx_10).d_00));
          deallocFixed_0_sysvq0asl(X60Qx_10);}
        ;}
      ;
      returnLabelX60Qh_138: ;}}
  return result_4;}
DType_0_dtyez3dct1 dtype_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_0){
  DType_0_dtyez3dct1 result_5;
  result_5 = (*(*a_0.place_0).d_00.step_0).d_00.dtype_0;
  return result_5;}
seq_0_Iotb7mc_alg6wab0a shape_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_6;
  {
    {
      (*(&result_6)).len_0 = IL64(0);
      (*(&result_6)).data_0 = NIM_NIL;
      returnLabelX60Qh_140: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_141 = (*(*a_1.place_0).d_00.step_0).d_00.shape_0;
    {
      NI64 X60QxX60Qh_143;
      {
        {
          X60QxX60Qh_143 = aX60Qh_141.len_0;
          returnLabelX60Qh_149: ;}}
      {
        {
          if  (X60QxX60Qh_143 == IL64(0)) {
            result_6 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_143, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_152;
            {
              {
                NI64 X60QconstRefTempX60Qh_158;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_143, sizeof(NI64), &X60QconstRefTempX60Qh_158);
                memSizeX60Qh_152 = X60QconstRefTempX60Qh_158;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_160;}
                ;
                XC2QXB4QczX60Qh_159: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_143))) {
                  goto XC2QXB4QceX60Qh_161;}
                ;
                XC2QXB4QctX60Qh_160: ;
                {
                  memSizeX60Qh_152 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_161: ;
                returnLabelX60Qh_162: ;}}
            void* X60QxX60Qh_153 = alloc_1_sysvq0asl(memSizeX60Qh_152);
            result_6 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_143, .data_0 = ((NI64*)X60QxX60Qh_153)}
            ;
            if  ((!(result_6.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_154 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_6.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_152);}
            ;}
          ;
          returnLabelX60Qh_155: ;}}
      NI64 iX60Qh_144 = IL64(0);
      if  (iX60Qh_144 < result_6.len_0) {
        while  (NIM_TRUE) {
          result_6.data_0[iX60Qh_144] = aX60Qh_141.data_0[iX60Qh_144];
          iX60Qh_144 = ((NI64)(iX60Qh_144 + IL64(1)));
          if (!(iX60Qh_144 < result_6.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_145: ;
      returnLabelX60Qh_146: ;}}
  return result_6;}
ErrorCode_0_sysvq0asl load_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_2, Values_0_val65rcmq1* v_0){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* numbers_2 = emptyCpuArray_0_cpuy20tdr1();
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = load_0_cpuy20tdr1((&numbers_2), (&(*v_0)));
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  (numbers_2) {
          NB8 X60QxX60Qh_164 = arcDec_0_sysvq0asl((&(*numbers_2).r_00));
          if  (X60QxX60Qh_164) {
            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*numbers_2).d_00));
            deallocFixed_0_sysvq0asl(numbers_2);}
          ;}
        ;
        returnLabelX60Qh_165: ;}}
    exc_0_sysvq0asl = X60QexitExc_0;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_13;
  {
    {
      {
        {
          (*(&X60Qx_13)) = NIM_NIL;
          returnLabelX60Qh_176: ;}}
      seq_0_Iyggxd91_tap0nnptj1 X60QxX60Qh_168;
      {
        {
          X60QxX60Qh_168 = (seq_0_Iyggxd91_tap0nnptj1){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_182: ;}}
      DType_0_dtyez3dct1 X60QxX60Qh_169 = dtype_0_cpuy20tdr1(numbers_2);
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_170 = shape_0_cpuy20tdr1(numbers_2);
      X60Qx_13 = newStep_0_tap0nnptj1(IL64(0), X60QxX60Qh_168, X60QxX60Qh_169, X60QxX60Qh_170);
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_171 = (&(*X60Qx_13).d_00.held_0);
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QlhsX60Qh_172 = (*X60Qx_13).d_00.held_0;
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_173;
      {
        {
          if  (numbers_2) {
            arcInc_0_sysvq0asl((&(*numbers_2).r_00));}
          ;
          X60QxcX60Qh_173 = numbers_2;
          returnLabelX60Qh_192: ;}}
      (*X60QlhsX60Qh_171) = X60QxcX60Qh_173;
      {
        {
          if  (X60QlhsX60Qh_172) {
            NB8 X60QxX60Qh_194 = arcDec_0_sysvq0asl((&(*X60QlhsX60Qh_172).r_00));
            if  (X60QxX60Qh_194) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60QlhsX60Qh_172).d_00));
              deallocFixed_0_sysvq0asl(X60QlhsX60Qh_172);}
            ;}
          ;
          returnLabelX60Qh_195: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60QxX60Qh_170);
      {
        {
          if  ((!(X60QxX60Qh_168.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_197 = IL64(0);
              if  (iX60Qh_197 < X60QxX60Qh_168.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_201 = X60QxX60Qh_168.data_0[iX60Qh_197];
                      {
                        if  (destX60Qh_201) {
                          NB8 X60QxX60Qh_202 = arcDec_0_sysvq0asl((&(*destX60Qh_201).r_00));
                          if  (X60QxX60Qh_202) {
                            {
                              Step_Obj_0_tap0nnptj1* destX60Qh_204 = (&(*destX60Qh_201).d_00);
                              {
                                eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_204).inputs_0);
                                eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_204).path_0);
                                eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_204).ints_0);
                                eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_204).held_0);
                                eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_204).shape_0);
                                returnLabelX60Qh_205: ;}}
                            deallocFixed_0_sysvq0asl(destX60Qh_201);}
                          ;}
                        ;
                        returnLabelX60Qh_203: ;}}
                    iX60Qh_197 = ((NI64)(iX60Qh_197 + IL64(1)));}
                  if (!(iX60Qh_197 < X60QxX60Qh_168.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_198: ;
              NB8 fencedX60Qh_199;
              {
                {
                  fencedX60Qh_199 = NIM_FALSE;
                  returnLabelX60Qh_207: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60QxX60Qh_168.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_199);}}
          ;
          returnLabelX60Qh_200: ;}}
      returnLabelX60Qh_174: ;}}
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_14 = whole_0_tap0nnptj1(X60Qx_13);
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qlhs_11 = (&(*a_2).place_0);
  {
    X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_208 = (*X60Qlhs_11);
    {
      if  (destX60Qh_208) {
        NB8 X60QxX60Qh_209 = arcDec_0_sysvq0asl((&(*destX60Qh_208).r_00));
        if  (X60QxX60Qh_209) {
          {
            Place_Obj_0_tap0nnptj1* destX60Qh_211 = (&(*destX60Qh_208).d_00);
            {
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_213 = (*destX60Qh_211).strides_0;
                {
                  if  ((!(sX60Qh_213.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_214 = IL64(0);
                      XC2QXB4QlxX60Qh_215: ;
                      NB8 fencedX60Qh_216;
                      {
                        {
                          fencedX60Qh_216 = NIM_FALSE;
                          returnLabelX60Qh_219: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_213.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_216);}}
                  ;
                  returnLabelX60Qh_217: ;}}
              {
                seq_0_I59hxbx_tap0nnptj1 sX60Qh_220 = (*destX60Qh_211).path_0;
                {
                  if  ((!(sX60Qh_220.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_221 = IL64(0);
                      if  (iX60Qh_221 < sX60Qh_220.len_0) {
                        while  (NIM_TRUE) {
                          {
                            {
                              Reading_0_tap0nnptj1 destX60Qh_225 = sX60Qh_220.data_0[iX60Qh_221];
                              {
                                eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_225.ints_0);
                                returnLabelX60Qh_226: ;}}
                            iX60Qh_221 = ((NI64)(iX60Qh_221 + IL64(1)));}
                          if (!(iX60Qh_221 < sX60Qh_220.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_222: ;
                      NB8 fencedX60Qh_223;
                      {
                        {
                          fencedX60Qh_223 = NIM_FALSE;
                          returnLabelX60Qh_228: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_220.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_223);}}
                  ;
                  returnLabelX60Qh_224: ;}}
              {
                seq_0_Iztfini_tap0nnptj1 sX60Qh_229 = (*destX60Qh_211).whole_0;
                {
                  if  ((!(sX60Qh_229.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_230 = IL64(0);
                      if  (iX60Qh_230 < sX60Qh_229.len_0) {
                        while  (NIM_TRUE) {
                          {
                            eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_229.data_0[iX60Qh_230]);
                            iX60Qh_230 = ((NI64)(iX60Qh_230 + IL64(1)));}
                          if (!(iX60Qh_230 < sX60Qh_229.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_231: ;
                      NB8 fencedX60Qh_232;
                      {
                        {
                          fencedX60Qh_232 = NIM_FALSE;
                          returnLabelX60Qh_235: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_229.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_232);}}
                  ;
                  returnLabelX60Qh_233: ;}}
              {
                X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_236 = (*destX60Qh_211).step_0;
                {
                  if  (destX60Qh_236) {
                    NB8 X60QxX60Qh_237 = arcDec_0_sysvq0asl((&(*destX60Qh_236).r_00));
                    if  (X60QxX60Qh_237) {
                      {
                        Step_Obj_0_tap0nnptj1* destX60Qh_239 = (&(*destX60Qh_236).d_00);
                        {
                          eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_239).inputs_0);
                          eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_239).path_0);
                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_239).ints_0);
                          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_239).held_0);
                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_239).shape_0);
                          returnLabelX60Qh_240: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_236);}
                    ;}
                  ;
                  returnLabelX60Qh_238: ;}}
              returnLabelX60Qh_212: ;}}
          deallocFixed_0_sysvq0asl(destX60Qh_208);}
        ;}
      ;
      returnLabelX60Qh_210: ;}}
  (*X60Qlhs_11) = X60Qx_14;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      if  (X60Qx_13) {
        NB8 X60QxX60Qh_242 = arcDec_0_sysvq0asl((&(*X60Qx_13).r_00));
        if  (X60QxX60Qh_242) {
          {
            Step_Obj_0_tap0nnptj1* destX60Qh_244 = (&(*X60Qx_13).d_00);
            {
              eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_244).inputs_0);
              eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_244).path_0);
              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_244).ints_0);
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_246 = (*destX60Qh_244).held_0;
                {
                  if  (destX60Qh_246) {
                    NB8 X60QxX60Qh_247 = arcDec_0_sysvq0asl((&(*destX60Qh_246).r_00));
                    if  (X60QxX60Qh_247) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_246).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_246);}
                    ;}
                  ;
                  returnLabelX60Qh_248: ;}}
              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_244).shape_0);
              returnLabelX60Qh_245: ;}}
          deallocFixed_0_sysvq0asl(X60Qx_13);}
        ;}
      ;
      returnLabelX60Qh_243: ;}}
  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(numbers_2);
  exc_0_sysvq0asl = X60QexitExc_1;
  return IL64(0);}
Tape_0_tap0nnptj1 tapeOf_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* last_0){
  Tape_0_tap0nnptj1 result_7;
  eQwasmovedQ_SX54apeX2e0X2etap0nnptj1_0_tap0nnptj1((&result_7));
  seq_0_Iyggxd91_tap0nnptj1 X60Qx_15 = newSeqUninit_0_I87a9hy1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Iysn62v1_con0ljxz8 X60Qx_16 = newSeqUninit_0_IsderpbX60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_17 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Iyggxd91_tap0nnptj1 X60Qtmp_12 = X60Qx_15;
  seq_0_Iysn62v1_con0ljxz8 X60Qtmp_13 = X60Qx_16;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_14 = X60Qx_17;
  result_7 = (Tape_0_tap0nnptj1){
    .steps_0 = X60Qtmp_12, .reads_0 = X60Qtmp_13, .readers_0 = X60Qtmp_14}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_6 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_0);
  seq_0_Iyggxd91_tap0nnptj1 path_0 = atQ_0_Iuf2dnu_tap0nnptj1((X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1){
    .a = {
      X60Qxc_6}}
  );
  seq_0_Iotb7mc_alg6wab0a next_0 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(0)}}
  );
  NI64 X60Qx_18 = len_3_Ika9iop1_tap0nnptj1(path_0);
  if  (IL64(0) < X60Qx_18) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_19 = len_3_Ika9iop1_tap0nnptj1(path_0);
        X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_20 = getQ_8_Izdvf97X60Qbody_0_tap0nnptj1((&path_0), ((NI64)(X60Qx_19 - IL64(1))));
        X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_9 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qx_20));
        NI64 X60Qx_21 = len_3_I12oavy1_alg6wab0a(next_0);
        NI64* X60Qx_22 = getQ_8_Ii9b88k_ans73xenm((&next_0), ((NI64)(X60Qx_21 - IL64(1))));
        NI64 k_0 = (*X60Qx_22);
        NI64 X60Qx_23 = len_3_Ika9iop1_tap0nnptj1((*s_9).d_00.inputs_0);
        if  (k_0 < X60Qx_23) {
          {
            NI64 X60Qx_24 = len_3_I12oavy1_alg6wab0a(next_0);
            putQ_8_Ijgx1q61_bufycwoyy1((&next_0), ((NI64)(X60Qx_24 - IL64(1))), ((NI64)(k_0 + IL64(1))));
            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_25 = getQ_8_Izdvf97_tap0nnptj1((&(*s_9).d_00.inputs_0), k_0);
            if  ((*(*X60Qx_25)).d_00.at_0 == IL64(-1)) {
              {
                X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_26 = getQ_8_Izdvf97_tap0nnptj1((&(*s_9).d_00.inputs_0), k_0);
                X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_7 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qx_26));
                add_0_Iwtsdg91_tap0nnptj1((&path_0), X60Qxc_7);
                add_0_I8fahwb_ask5c81m5((&next_0), IL64(0));}}
            ;}}
        else {
          {
            if  ((*s_9).d_00.at_0 == IL64(-1)) {
              {
                NI64 X60Qx_27 = len_3_Ika9iop1_tap0nnptj1(result_7.steps_0);
                (*s_9).d_00.at_0 = X60Qx_27;
                X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_8 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_9);
                add_0_Iwtsdg91_tap0nnptj1((&result_7.steps_0), X60Qxc_8);
                seq_0_Iotb7mc_alg6wab0a places_1 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
                NI64 X60Qx_28 = len_3_Ika9iop1_tap0nnptj1((*s_9).d_00.inputs_0);
                {
                  NI64 X60Qlf_3 = IL64(0);
                  NI64 X60Qii_4 = X60Qlf_3;
                  if  (X60Qii_4 < X60Qx_28) {
                    while  (NIM_TRUE) {
                      {
                        {
                          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_6 = getQ_8_Izdvf97_tap0nnptj1((&(*s_9).d_00.inputs_0), X60Qii_4);
                          NI64 X60Qii_7 = (*(*X60Qii_6)).d_00.at_0;
                          add_0_I8fahwb_ask5c81m5((&places_1), X60Qii_7);
                          NI64* X60Qii_8 = getQ_8_Ii9b88k_ans73xenm((&result_7.readers_0), X60Qii_7);
                          putQ_8_Ijgx1q61_bufycwoyy1((&result_7.readers_0), X60Qii_7, ((NI64)((*X60Qii_8) + IL64(1))));}
                        X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
                      if (!(X60Qii_4 < X60Qx_28)) break;}}
                  ;
                  X60Qii_5: ;}
                XC2QXB4Qlx_3: ;
                seq_0_Iotb7mc_alg6wab0a X60Qtmp_15 = places_1;
                add_0_Idj7cdl_con0ljxz8((&result_7.reads_0), X60Qtmp_15);
                add_0_I8fahwb_ask5c81m5((&result_7.readers_0), IL64(0));}}
            ;
            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_31 = pop_0_Isyq3vd1_tap0nnptj1((&path_0));
            NI64 X60Qx_32 = pop_0_I2onziw1_nif0bno621((&next_0));
            eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_31);}}
        ;
        eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_9);}
      X60Qx_18 = len_3_Ika9iop1_tap0nnptj1(path_0);
      if (!(IL64(0) < X60Qx_18)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  openArray_0_Ie5z3t5_tap0nnptj1 X60Qx_33 = toOpenArray_1_Iynyn8_tap0nnptj1((&result_7.steps_0));
  {
    NI64 X60Qii_9 = IL64(0);
    NI64 X60Qii_10 = len_6_Ixx0h8g1_tap0nnptj1(X60Qx_33);
    if  (X60Qii_9 < X60Qii_10) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_11 = getQ_11_IjlgxifX60Qbody_0_tap0nnptj1(X60Qx_33, X60Qii_9);
          {
            (*(*X60Qii_11)).d_00.at_0 = IL64(-1);}
          X60Qii_9 = ((NI64)(X60Qii_9 + IL64(1)));}
        X60Qii_10 = len_6_Ixx0h8g1_tap0nnptj1(X60Qx_33);
        if (!(X60Qii_9 < X60Qii_10)) break;}}
    ;
    X60Qii_12: ;}
  XC2QXB4Qlx_5: ;
  eQdestroy_1_Iez2nr5_alg6wab0a(next_0);
  eQdestroy_1_Isq5cku_tap0nnptj1(path_0);
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 read_0_tap0nnptj1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_3, Call_0_tap0nnptj1 call_0, seq_0_Iotb7mc_alg6wab0a ints_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 result_13;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&result_13));
  result_13.fld_0 = IL64(0);
  switch (call_0){
    case IL64(9):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_0 = reshape_0_cpuy20tdr1(a_3, ints_0, IL64(0));
        if  (X60QcanRaise_0.fld_0) {
          result_13.fld_0 = X60QcanRaise_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_0);
          exc_0_sysvq0asl = X60QexitExc_2;
          return result_13;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_16 = (&result_13.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_16));
        (*X60Qlhs_16) = X60QcanRaise_0.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_0.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_0);}}
    break;
    case IL64(10):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_1 = permute_0_cpuy20tdr1(a_3, ints_0);
        if  (X60QcanRaise_1.fld_0) {
          result_13.fld_0 = X60QcanRaise_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_1);
          exc_0_sysvq0asl = X60QexitExc_3;
          return result_13;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_17 = (&result_13.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_17));
        (*X60Qlhs_17) = X60QcanRaise_1.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_1);}}
    break;
    case IL64(11):
    {
      {
        NI64* X60Qx_34 = getQ_8_Ii9b88k_ans73xenm((&ints_0), IL64(0));
        NI64* X60Qx_35 = getQ_8_Ii9b88k_ans73xenm((&ints_0), IL64(1));
        NI64* X60Qx_36 = getQ_8_Ii9b88k_ans73xenm((&ints_0), IL64(2));
        NI64* X60Qx_37 = getQ_8_Ii9b88k_ans73xenm((&ints_0), IL64(3));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_2 = slice_0_cpuy20tdr1(a_3, (*X60Qx_34), (*X60Qx_35), (*X60Qx_36), (*X60Qx_37));
        if  (X60QcanRaise_2.fld_0) {
          result_13.fld_0 = X60QcanRaise_2.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_2);
          exc_0_sysvq0asl = X60QexitExc_4;
          return result_13;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_18 = (&result_13.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_18));
        (*X60Qlhs_18) = X60QcanRaise_2.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_2.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_2);}}
    break;
    case IL64(12):
    {
      {
        NI64* X60Qx_38 = getQ_8_Ii9b88k_ans73xenm((&ints_0), IL64(0));
        NI64* X60Qx_39 = getQ_8_Ii9b88k_ans73xenm((&ints_0), IL64(1));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_3 = pick_0_cpuy20tdr1(a_3, (*X60Qx_38), (*X60Qx_39));
        if  (X60QcanRaise_3.fld_0) {
          result_13.fld_0 = X60QcanRaise_3.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_3);
          exc_0_sysvq0asl = X60QexitExc_5;
          return result_13;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_19 = (&result_13.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_19));
        (*X60Qlhs_19) = X60QcanRaise_3.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_3.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_3);}}
    break;
    case IL64(13):
    {
      {
        NI64* X60Qx_40 = getQ_8_Ii9b88k_ans73xenm((&ints_0), IL64(0));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_4 = diagonal_0_cpuy20tdr1(a_3, (*X60Qx_40));
        if  (X60QcanRaise_4.fld_0) {
          result_13.fld_0 = X60QcanRaise_4.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_4);
          exc_0_sysvq0asl = X60QexitExc_6;
          return result_13;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_20 = (&result_13.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_20));
        (*X60Qlhs_20) = X60QcanRaise_4.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_4.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_4);}}
    break;
    case IL64(14):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_5 = broadcastTo_0_cpuy20tdr1(a_3, ints_0);
        if  (X60QcanRaise_5.fld_0) {
          result_13.fld_0 = X60QcanRaise_5.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_5);
          exc_0_sysvq0asl = X60QexitExc_7;
          return result_13;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_21 = (&result_13.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_21));
        (*X60Qlhs_21) = X60QcanRaise_5.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_5.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_5);}}
    break;
    case IL64(15):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_6 = unary_0_cpuy20tdr1(IL64(35), a_3);
        if  (X60QcanRaise_6.fld_0) {
          result_13.fld_0 = X60QcanRaise_6.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_6);
          exc_0_sysvq0asl = X60QexitExc_8;
          return result_13;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_22 = (&result_13.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_22));
        (*X60Qlhs_22) = X60QcanRaise_6.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_6.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_6);}}
    break;
    case IL64(16):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_7 = unary_0_cpuy20tdr1(IL64(36), a_3);
        if  (X60QcanRaise_7.fld_0) {
          result_13.fld_0 = X60QcanRaise_7.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_7);
          exc_0_sysvq0asl = X60QexitExc_9;
          return result_13;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_23 = (&result_13.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_23));
        (*X60Qlhs_23) = X60QcanRaise_7.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_7.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_7);}}
    break;
    default:
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_8 = fail_0_faignbvsy1((string_0_sysvq0asl){
          .bytes_0 = 8583967681788473086ull, .more_0 = (&strlit_0_I8100961960666020097_tap0nnptj1)}
        );
        if  (X60QcanRaise_8) {
          result_13.fld_0 = X60QcanRaise_8;
          return result_13;}
        ;}}
    break;}
  return result_13;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 written_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_0, seq_0_Ivxj9fw_bufycwoyy1 x_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 result_14;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&result_14));
  result_14.fld_0 = IL64(0);
  seq_0_I59hxbx_tap0nnptj1 path_1 = eQdup_1_Icaol1g_tap0nnptj1((*s_0).d_00.path_0);
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_41;
  eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60Qx_41));
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_42 = getQ_8_I218t15_bufycwoyy1((&x_0), IL64(0));
  NB8 X60Qx_43 = isFree_0_cpuy20tdr1((*X60Qx_42));
  if  (X60Qx_43) {
    {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_44 = getQ_8_I218t15_bufycwoyy1((&x_0), IL64(0));
      X60Qx_41 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qx_44));}}
  else {
    {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_45 = getQ_8_I218t15_bufycwoyy1((&x_0), IL64(0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_46 = copy_0_cpuy20tdr1((*X60Qx_45));
      if  (X60Qx_46.fld_0) {
        result_14.fld_0 = X60Qx_46.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_46);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_41);
        eQdestroy_1_I63v34k1_tap0nnptj1(path_1);
        exc_0_sysvq0asl = X60QexitExc_10;
        return result_14;}
      ;
      X60Qx_41 = X60Qx_46.fld_1;
      eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60Qx_46.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_46);}}
  ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_24 = (&result_14.fld_1);
  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_24));
  (*X60Qlhs_24) = X60Qx_41;
  eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60Qx_41));
  openArray_0_Iuna4th_tap0nnptj1 X60Qx_47 = toOpenArray_1_Ibk6ed71_tap0nnptj1((&path_1));
  {
    NI64 X60Qii_13 = IL64(0);
    NI64 X60Qii_14 = len_6_Ipkqt5r1_tap0nnptj1(X60Qx_47);
    if  (X60Qii_13 < X60Qii_14) {
      while  (NIM_TRUE) {
        {
          Reading_0_tap0nnptj1* X60Qii_15 = getQ_11_Irl6lf5X60Qbody_0_tap0nnptj1(X60Qx_47, X60Qii_13);
          {
            {
              if  ((!((*X60Qii_15).call_0 == IL64(9)))) {
                {
                  goto X60Qii_21;}}
              ;
              {
                seq_0_Iotb7mc_alg6wab0a X60Qii_17 = shape_0_cpuy20tdr1(result_14.fld_1);
                seq_0_Iotb7mc_alg6wab0a X60Qii_18 = strides_0_cpuy20tdr1(result_14.fld_1);
                NB8 X60Qii_19 = isContiguous_0_shahzjeb5(X60Qii_17, X60Qii_18);
                if  (X60Qii_19) {
                  {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_18);
                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_17);
                    exc_0_sysvq0asl = X60QexitExc_11;
                    goto X60Qii_21;}}
                ;
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_18);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_17);}
              seq_0_Iotb7mc_alg6wab0a X60Qii_20 = shape_0_cpuy20tdr1(result_14.fld_1);
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_0 = reshape_0_cpuy20tdr1(result_14.fld_1, X60Qii_20, IL64(1));
              if  (X60QcanRaise_0.fld_0) {
                result_14.fld_0 = X60QcanRaise_0.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_0);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_20);
                eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_41);
                eQdestroy_1_I63v34k1_tap0nnptj1(path_1);
                exc_0_sysvq0asl = X60QexitExc_12;
                return result_14;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_25 = (&result_14.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_25));
              (*X60Qlhs_25) = X60QcanRaise_0.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_0.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_0);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_20);}
            X60Qii_21: ;}
          X60Qii_13 = ((NI64)(X60Qii_13 + IL64(1)));}
        X60Qii_14 = len_6_Ipkqt5r1_tap0nnptj1(X60Qx_47);
        if (!(X60Qii_13 < X60Qii_14)) break;}}
    ;
    X60Qii_16: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* part_0 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(result_14.fld_1);
  openArray_0_Iuna4th_tap0nnptj1 X60Qx_53 = toOpenArray_1_Ibk6ed71_tap0nnptj1((&path_1));
  {
    NI64 X60Qii_22 = IL64(0);
    NI64 X60Qii_23 = len_6_Ipkqt5r1_tap0nnptj1(X60Qx_53);
    if  (X60Qii_22 < X60Qii_23) {
      while  (NIM_TRUE) {
        {
          Reading_0_tap0nnptj1* X60Qii_24 = getQ_11_Irl6lf5X60Qbody_0_tap0nnptj1(X60Qx_53, X60Qii_22);
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_1 = read_0_tap0nnptj1(part_0, (*X60Qii_24).call_0, (*X60Qii_24).ints_0);
            if  (X60QcanRaise_1.fld_0) {
              result_14.fld_0 = X60QcanRaise_1.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(part_0);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_41);
              eQdestroy_1_I63v34k1_tap0nnptj1(path_1);
              exc_0_sysvq0asl = X60QexitExc_13;
              return result_14;}
            ;
            eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(part_0);
            part_0 = X60QcanRaise_1.fld_1;
            eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_1);}
          X60Qii_22 = ((NI64)(X60Qii_22 + IL64(1)));}
        X60Qii_23 = len_6_Ipkqt5r1_tap0nnptj1(X60Qx_53);
        if (!(X60Qii_22 < X60Qii_23)) break;}}
    ;
    X60Qii_25: ;}
  XC2QXB4Qlx_3: ;
  switch ((*s_0).d_00.call_0){
    case IL64(17):
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_54 = getQ_8_I218t15_bufycwoyy1((&x_0), IL64(1));
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = write_0_cpuy20tdr1((&part_0), (*X60Qx_54));
        if  (X60QcanRaise_2) {
          result_14.fld_0 = X60QcanRaise_2;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(part_0);
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_41);
          eQdestroy_1_I63v34k1_tap0nnptj1(path_1);
          exc_0_sysvq0asl = X60QexitExc_14;
          return result_14;}
        ;}}
    break;
    case IL64(18):
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_55 = getQ_8_I218t15_bufycwoyy1((&x_0), IL64(1));
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_56 = getQ_8_I218t15_bufycwoyy1((&x_0), IL64(2));
        ErrorCode_0_sysvq0asl X60QcanRaise_3 = writeWhere_0_cpuy20tdr1((&part_0), (*X60Qx_55), (*X60Qx_56));
        if  (X60QcanRaise_3) {
          result_14.fld_0 = X60QcanRaise_3;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(part_0);
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_41);
          eQdestroy_1_I63v34k1_tap0nnptj1(path_1);
          exc_0_sysvq0asl = X60QexitExc_15;
          return result_14;}
        ;}}
    break;
    default:
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_57 = getQ_8_I218t15_bufycwoyy1((&x_0), IL64(1));
        NI64* X60Qx_58 = getQ_8_Ii9b88k_ans73xenm((&(*s_0).d_00.ints_0), IL64(0));
        NI64* X60Qx_59 = getQ_8_Ii9b88k_ans73xenm((&(*s_0).d_00.ints_0), IL64(1));
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_60 = getQ_8_I218t15_bufycwoyy1((&x_0), IL64(2));
        ErrorCode_0_sysvq0asl X60QcanRaise_4 = scatter_0_cpuy20tdr1((&part_0), (*X60Qx_57), (*X60Qx_58), (*X60Qx_59), (*X60Qx_60));
        if  (X60QcanRaise_4) {
          result_14.fld_0 = X60QcanRaise_4;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(part_0);
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_41);
          eQdestroy_1_I63v34k1_tap0nnptj1(path_1);
          exc_0_sysvq0asl = X60QexitExc_16;
          return result_14;}
        ;}}
    break;}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(part_0);
  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_41);
  eQdestroy_1_I63v34k1_tap0nnptj1(path_1);
  exc_0_sysvq0asl = X60QexitExc_17;
  return result_14;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 compute_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_1, seq_0_Ivxj9fw_bufycwoyy1 x_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 result_16;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&result_16));
  result_16.fld_0 = IL64(0);
  switch ((*s_1).d_00.kind_0){
    case IL64(0):
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_26 = (&result_16.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_26));
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_9 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*s_1).d_00.held_0);
        (*X60Qlhs_26) = X60Qxc_9;}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_61 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_0 = unary_0_cpuy20tdr1((*s_1).d_00.unaryOp_0, (*X60Qx_61));
        if  (X60QcanRaise_0.fld_0) {
          result_16.fld_0 = X60QcanRaise_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_0);
          exc_0_sysvq0asl = X60QexitExc_18;
          return result_16;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_27 = (&result_16.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_27));
        (*X60Qlhs_27) = X60QcanRaise_0.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_0.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_0);}}
    break;
    case IL64(2):
    {
      {
        Place_0_opsouyxpu place_0 = IL64(0);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_62 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_63 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(1));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_1 = binaryOver_0_cpuy20tdr1((*s_1).d_00.binaryOp_0, (*X60Qx_62), (*X60Qx_63), NIM_TRUE, NIM_TRUE, (&place_0));
        if  (X60QcanRaise_1.fld_0) {
          result_16.fld_0 = X60QcanRaise_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_1);
          exc_0_sysvq0asl = X60QexitExc_19;
          return result_16;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_28 = (&result_16.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_28));
        (*X60Qlhs_28) = X60QcanRaise_1.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_1);}}
    break;
    case IL64(3):
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_64 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_2 = astype_0_cpuy20tdr1((*X60Qx_64), (*s_1).d_00.dtype_0, NIM_FALSE);
        if  (X60QcanRaise_2.fld_0) {
          result_16.fld_0 = X60QcanRaise_2.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_2);
          exc_0_sysvq0asl = X60QexitExc_20;
          return result_16;}
        ;
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_29 = (&result_16.fld_1);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_29));
        (*X60Qlhs_29) = X60QcanRaise_2.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_2.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_2);}}
    break;
    case IL64(4):
    {
      {
        switch ((*s_1).d_00.call_0){
          case IL64(0):
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_65 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_66 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(1));
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_67 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(2));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_3 = select_0_cpuy20tdr1((*X60Qx_65), (*X60Qx_66), (*X60Qx_67));
              if  (X60QcanRaise_3.fld_0) {
                result_16.fld_0 = X60QcanRaise_3.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_3);
                exc_0_sysvq0asl = X60QexitExc_21;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_30 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_30));
              (*X60Qlhs_30) = X60QcanRaise_3.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_3.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_3);}}
          break;
          case IL64(1):
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_68 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_4 = reduce_0_cpuy20tdr1((*s_1).d_00.fold_0, (*X60Qx_68), (*s_1).d_00.ints_0, (*s_1).d_00.flag_0);
              if  (X60QcanRaise_4.fld_0) {
                result_16.fld_0 = X60QcanRaise_4.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_4);
                exc_0_sysvq0asl = X60QexitExc_22;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_31 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_31));
              (*X60Qlhs_31) = X60QcanRaise_4.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_4.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_4);}}
          break;
          case IL64(2):
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_69 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
              NI64* X60Qx_70 = getQ_8_Ii9b88k_ans73xenm((&(*s_1).d_00.ints_0), IL64(0));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_5 = scan_0_cpuy20tdr1((*s_1).d_00.fold_0, (*X60Qx_69), (*X60Qx_70));
              if  (X60QcanRaise_5.fld_0) {
                result_16.fld_0 = X60QcanRaise_5.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_5);
                exc_0_sysvq0asl = X60QexitExc_23;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_32 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_32));
              (*X60Qlhs_32) = X60QcanRaise_5.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_5.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_5);}}
          break;
          case IL64(3):
          {
            {
              seq_0_Ivxj9fw_bufycwoyy1 parts_1 = newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(IL64(0));
              openArray_0_Infd36o_bufycwoyy1 X60Qx_71 = toOpenArray_1_Ifpxuyx1_bufycwoyy1((&x_1));
              {
                NI64 X60Qii_26 = IL64(0);
                NI64 X60Qii_27 = len_6_I2koemx_bufycwoyy1(X60Qx_71);
                if  (X60Qii_26 < X60Qii_27) {
                  while  (NIM_TRUE) {
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_28 = getQ_11_I45wk6fX60Qbody_0_tap0nnptj1(X60Qx_71, X60Qii_26);
                      {
                        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_10 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qii_28));
                        add_0_Ic8rmeh_dis5o5k5u1((&parts_1), X60Qxc_10);}
                      X60Qii_26 = ((NI64)(X60Qii_26 + IL64(1)));}
                    X60Qii_27 = len_6_I2koemx_bufycwoyy1(X60Qx_71);
                    if (!(X60Qii_26 < X60Qii_27)) break;}}
                ;
                X60Qii_29: ;}
              XC2QXB4Qlx_1: ;
              NI64* X60Qx_72 = getQ_8_Ii9b88k_ans73xenm((&(*s_1).d_00.ints_0), IL64(0));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_6 = join_0_cpuy20tdr1(parts_1, (*X60Qx_72));
              if  (X60QcanRaise_6.fld_0) {
                result_16.fld_0 = X60QcanRaise_6.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_6);
                eQdestroy_1_I14zl9l1_bufycwoyy1(parts_1);
                exc_0_sysvq0asl = X60QexitExc_24;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_33 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_33));
              (*X60Qlhs_33) = X60QcanRaise_6.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_6.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_6);
              eQdestroy_1_I14zl9l1_bufycwoyy1(parts_1);}}
          break;
          case IL64(4):
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_73 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_74 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(1));
              NI64* X60Qx_75 = getQ_8_Ii9b88k_ans73xenm((&(*s_1).d_00.ints_0), IL64(0));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_7 = take_0_cpuy20tdr1((*X60Qx_73), (*X60Qx_74), (*X60Qx_75));
              if  (X60QcanRaise_7.fld_0) {
                result_16.fld_0 = X60QcanRaise_7.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_7);
                exc_0_sysvq0asl = X60QexitExc_25;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_34 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_34));
              (*X60Qlhs_34) = X60QcanRaise_7.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_7.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_7);}}
          break;
          case IL64(5):
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_76 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
              NI64* X60Qx_77 = getQ_8_Ii9b88k_ans73xenm((&(*s_1).d_00.ints_0), IL64(0));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_8 = sort_0_cpuy20tdr1((*X60Qx_76), (*X60Qx_77), (*s_1).d_00.flag_0);
              if  (X60QcanRaise_8.fld_0) {
                result_16.fld_0 = X60QcanRaise_8.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_8);
                exc_0_sysvq0asl = X60QexitExc_26;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_35 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_35));
              (*X60Qlhs_35) = X60QcanRaise_8.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_8.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_8);}}
          break;
          case IL64(6):
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_78 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
              NI64* X60Qx_79 = getQ_8_Ii9b88k_ans73xenm((&(*s_1).d_00.ints_0), IL64(0));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_9 = argsort_0_cpuy20tdr1((*X60Qx_78), (*X60Qx_79), (*s_1).d_00.flag_0);
              if  (X60QcanRaise_9.fld_0) {
                result_16.fld_0 = X60QcanRaise_9.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_9);
                exc_0_sysvq0asl = X60QexitExc_27;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_36 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_36));
              (*X60Qlhs_36) = X60QcanRaise_9.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_9.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_9);}}
          break;
          case IL64(7):
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_80 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_81 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(1));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_10 = search_0_cpuy20tdr1((*X60Qx_80), (*X60Qx_81), (*s_1).d_00.flag_0);
              if  (X60QcanRaise_10.fld_0) {
                result_16.fld_0 = X60QcanRaise_10.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_10);
                exc_0_sysvq0asl = X60QexitExc_28;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_37 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_37));
              (*X60Qlhs_37) = X60QcanRaise_10.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_10.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_10);}}
          break;
          case IL64(8):
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_82 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_83 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(1));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_11 = matrixProduct_0_cpuy20tdr1((*X60Qx_82), (*X60Qx_83));
              if  (X60QcanRaise_11.fld_0) {
                result_16.fld_0 = X60QcanRaise_11.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_11);
                exc_0_sysvq0asl = X60QexitExc_29;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_38 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_38));
              (*X60Qlhs_38) = X60QcanRaise_11.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_11.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_11);}}
          break;
          case IL64(9):
          case IL64(10):
          case IL64(11):
          case IL64(12):
          case IL64(13):
          case IL64(14):
          case IL64(15):
          case IL64(16):
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_84 = getQ_8_I218t15_bufycwoyy1((&x_1), IL64(0));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_12 = read_0_tap0nnptj1((*X60Qx_84), (*s_1).d_00.call_0, (*s_1).d_00.ints_0);
              if  (X60QcanRaise_12.fld_0) {
                result_16.fld_0 = X60QcanRaise_12.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_12);
                exc_0_sysvq0asl = X60QexitExc_30;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_39 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_39));
              (*X60Qlhs_39) = X60QcanRaise_12.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_12.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_12);}}
          break;
          case IL64(17):
          case IL64(18):
          case IL64(19):
          {
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_13 = written_0_tap0nnptj1(s_1, x_1);
              if  (X60QcanRaise_13.fld_0) {
                result_16.fld_0 = X60QcanRaise_13.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_13);
                exc_0_sysvq0asl = X60QexitExc_31;
                return result_16;}
              ;
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_40 = (&result_16.fld_1);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qlhs_40));
              (*X60Qlhs_40) = X60QcanRaise_13.fld_1;
              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60QcanRaise_13.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60QcanRaise_13);}}
          break;}}}
    break;}
  return result_16;}
NB8 isItemByItem_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_2){
  NB8 result_18;
  NB8 X60Qx_85;
  if  ((*s_2).d_00.kind_0 == IL64(1)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_5: ;
  if  ((*s_2).d_00.kind_0 == IL64(2)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!((*s_2).d_00.kind_0 == IL64(3)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_85 = NIM_TRUE;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    NB8 X60Qx_86;
    if  ((*s_2).d_00.kind_0 == IL64(4)) {
      {
        X60Qx_86 = ((*s_2).d_00.call_0 == IL64(0));}}
    else {
      {
        X60Qx_86 = NIM_FALSE;}}
    ;
    X60Qx_85 = X60Qx_86;}
  XC2QXB4Qce_2: ;
  result_18 = X60Qx_85;
  return result_18;}
seq_0_Iotb7mc_alg6wab0a lastsOf_0_tap0nnptj1(Tape_0_tap0nnptj1* t_0){
  seq_0_Iotb7mc_alg6wab0a result_19;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_19));
  result_19 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  openArray_0_Ie5z3t5_tap0nnptj1 X60Qx_87 = toOpenArray_1_Iynyn8_tap0nnptj1((&(*t_0).steps_0));
  {
    NI64 X60Qii_30 = IL64(0);
    NI64 X60Qii_31 = len_6_Ixx0h8g1_tap0nnptj1(X60Qx_87);
    if  (X60Qii_30 < X60Qii_31) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_32 = getQ_11_IjlgxifX60Qbody_0_tap0nnptj1(X60Qx_87, X60Qii_30);
          {
            add_0_I8fahwb_ask5c81m5((&result_19), ((NI64)IL64(-1)));}
          X60Qii_30 = ((NI64)(X60Qii_30 + IL64(1)));}
        X60Qii_31 = len_6_Ixx0h8g1_tap0nnptj1(X60Qx_87);
        if (!(X60Qii_30 < X60Qii_31)) break;}}
    ;
    X60Qii_33: ;}
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_88 = len_3_Ika9iop1_tap0nnptj1((*t_0).steps_0);
  NI64 p_1 = ((NI64)(X60Qx_88 - IL64(1)));
  if  (IL64(0) <= p_1) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_89 = getQ_8_Izdvf97X60Qbody_0_tap0nnptj1((&(*t_0).steps_0), p_1);
        NB8 together_0 = isItemByItem_0_tap0nnptj1((*X60Qx_89));
        {
          NI64* X60Qx_92 = getQ_8_Ii9b88k_ans73xenm((&result_19), p_1);
          if  ((*X60Qx_92) == ((NI64)IL64(-1))) {
            {
              goto X60QL_91;}}
          ;
          if  (together_0) {
            {
              goto X60QL_90;}}
          ;
          X60QL_91: ;
          putQ_8_Ijgx1q61_bufycwoyy1((&result_19), p_1, p_1);}
        X60QL_90: ;
        NI64* X60Qx_93 = getQ_8_Ii9b88k_ans73xenm((&result_19), p_1);
        NI64 last_2 = (*X60Qx_93);
        seq_0_Iotb7mc_alg6wab0a* X60Qx_94 = getQ_8_Iiqbqix1_dra68ls39((&(*t_0).reads_0), p_1);
        openArray_0_Ij9i6zj_alg6wab0a X60Qx_95 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qx_94)));
        {
          NI64 X60Qii_34 = IL64(0);
          NI64 X60Qii_35 = len_6_I1j98r6_ans73xenm(X60Qx_95);
          if  (X60Qii_34 < X60Qii_35) {
            while  (NIM_TRUE) {
              {
                NI64* X60Qii_36 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_95, X60Qii_34);
                {
                  {
                    if  ((!together_0)) {
                      {
                        goto X60Qii_44;}}
                    ;
                    {
                      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_38 = getQ_8_Izdvf97_tap0nnptj1((&(*t_0).steps_0), (*X60Qii_36));
                      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_39 = getQ_8_Izdvf97_tap0nnptj1((&(*t_0).steps_0), last_2);
                      NB8 X60Qii_40 = sameShape_0_val65rcmq1((*(*X60Qii_38)).d_00.shape_0, (*(*X60Qii_39)).d_00.shape_0);
                      if  ((!X60Qii_40)) {
                        {
                          goto X60Qii_44;}}
                      ;}
                    {
                      NI64* X60Qii_41 = getQ_8_Ii9b88k_ans73xenm((&result_19), (*X60Qii_36));
                      if  ((*X60Qii_41) == ((NI64)IL64(-1))) {
                        {
                          goto X60Qii_43;}}
                      ;}
                    {
                      NI64* X60Qii_42 = getQ_8_Ii9b88k_ans73xenm((&result_19), (*X60Qii_36));
                      if  ((!((*X60Qii_42) == last_2))) {
                        {
                          goto X60Qii_44;}}
                      ;}
                    X60Qii_43: ;
                    putQ_8_Ijgx1q61_bufycwoyy1((&result_19), (*X60Qii_36), last_2);}
                  goto X60Qii_45;
                  X60Qii_44: ;
                  {
                    putQ_8_Ijgx1q61_bufycwoyy1((&result_19), (*X60Qii_36), (*X60Qii_36));}
                  X60Qii_45: ;}
                X60Qii_34 = ((NI64)(X60Qii_34 + IL64(1)));}
              X60Qii_35 = len_6_I1j98r6_ans73xenm(X60Qx_95);
              if (!(X60Qii_34 < X60Qii_35)) break;}}
          ;
          X60Qii_37: ;}
        XC2QXB4Qlx_5: ;
        p_1 = ((NI64)(p_1 - IL64(1)));}
      if (!(IL64(0) <= p_1)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 runInBlocks_0_tap0nnptj1(Tape_0_tap0nnptj1* t_1, seq_0_Iotb7mc_alg6wab0a group_0, seq_0_Ivxj9fw_bufycwoyy1 done_0, seq_0_Iflf8jf1_con0ljxz8 wanted_0, seq_0_Ivxj9fw_bufycwoyy1* answers_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_21;
  result_21.fld_0 = IL64(0);
  NI64 X60Qx_104 = len_3_I12oavy1_alg6wab0a(group_0);
  NI64* X60Qx_105 = getQ_8_Ii9b88k_ans73xenm((&group_0), ((NI64)(X60Qx_104 - IL64(1))));
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_106 = getQ_8_Izdvf97_tap0nnptj1((&(*t_1).steps_0), (*X60Qx_105));
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* last_3 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qx_106));
  NI64 n_0 = size_0_val65rcmq1((*last_3).d_00.shape_0);
  {
    if  ((!NIM_TRUE)) {
      {
        goto X60QL_108;}}
    ;
    {
      NI64 X60Qx_109 = len_3_I12oavy1_alg6wab0a(group_0);
      if  (X60Qx_109 < IL64(2)) {
        {
          goto X60QL_108;}}
      ;}
    if  ((!(n_0 <= ((NI64)IL64(8192))))) {
      {
        goto X60QL_107;}}
    ;
    X60QL_108: ;
    result_21 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22){
      .fld_0 = IL64(0), .fld_1 = NIM_FALSE}
    ;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
    exc_0_sysvq0asl = X60QexitExc_32;
    return result_21;}
  X60QL_107: ;
  seq_0_Iflf8jf1_con0ljxz8 inGroup_0 = newSeqUninit_0_I5mozxi1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Ivxj9fw_bufycwoyy1 given_0 = newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(IL64(0));
  openArray_0_Infd36o_bufycwoyy1 X60Qx_110 = toOpenArray_1_Ifpxuyx1_bufycwoyy1((&done_0));
  {
    NI64 X60Qii_46 = IL64(0);
    NI64 X60Qii_47 = len_6_I2koemx_bufycwoyy1(X60Qx_110);
    if  (X60Qii_46 < X60Qii_47) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_48 = getQ_11_I45wk6fX60Qbody_0_tap0nnptj1(X60Qx_110, X60Qii_46);
          {
            add_0_Irnc3p1_dectcgkg81((&inGroup_0), NIM_FALSE);
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_11 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qii_48));
            add_0_Ic8rmeh_dis5o5k5u1((&given_0), X60Qxc_11);}
          X60Qii_46 = ((NI64)(X60Qii_46 + IL64(1)));}
        X60Qii_47 = len_6_I2koemx_bufycwoyy1(X60Qx_110);
        if (!(X60Qii_46 < X60Qii_47)) break;}}
    ;
    X60Qii_49: ;}
  XC2QXB4Qlx_1: ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_111 = toOpenArray_1_I0f1kd4_ans73xenm((&group_0));
  {
    NI64 X60Qii_50 = IL64(0);
    NI64 X60Qii_51 = len_6_I1j98r6_ans73xenm(X60Qx_111);
    if  (X60Qii_50 < X60Qii_51) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_52 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_111, X60Qii_50);
          {
            putQ_8_Id8qcrh_cpuy20tdr1((&inGroup_0), (*X60Qii_52), NIM_TRUE);}
          X60Qii_50 = ((NI64)(X60Qii_50 + IL64(1)));}
        X60Qii_51 = len_6_I1j98r6_ans73xenm(X60Qx_111);
        if (!(X60Qii_50 < X60Qii_51)) break;}}
    ;
    X60Qii_53: ;}
  XC2QXB4Qlx_3: ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_112 = toOpenArray_1_I0f1kd4_ans73xenm((&group_0));
  {
    NI64 X60Qii_54 = IL64(0);
    NI64 X60Qii_55 = len_6_I1j98r6_ans73xenm(X60Qx_112);
    if  (X60Qii_54 < X60Qii_55) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_56 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_112, X60Qii_54);
          {
            seq_0_Iotb7mc_alg6wab0a* X60Qii_58 = getQ_8_Iiqbqix1_dra68ls39((&(*t_1).reads_0), (*X60Qii_56));
            openArray_0_Ij9i6zj_alg6wab0a X60Qii_59 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qii_58)));
            {
              NI64 X60Qii_79 = IL64(0);
              NI64 X60Qii_80 = len_6_I1j98r6_ans73xenm(X60Qii_59);
              if  (X60Qii_79 < X60Qii_80) {
                while  (NIM_TRUE) {
                  {
                    NI64* X60Qii_81 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qii_59, X60Qii_79);
                    {
                      NB8* X60Qii_83 = getQ_8_Ist65uy_cpuy20tdr1((&inGroup_0), (*X60Qii_81));
                      if  ((!(*X60Qii_83))) {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_84 = getQ_8_I218t15_bufycwoyy1((&done_0), (*X60Qii_81));
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qii_85 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qii_84));
                          {
                            seq_0_Iotb7mc_alg6wab0a X60Qii_86 = shape_0_cpuy20tdr1(X60Qii_85);
                            NI64 X60Qii_87 = size_0_val65rcmq1(X60Qii_86);
                            if  ((!(X60Qii_87 == IL64(1)))) {
                              {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_86);
                                exc_0_sysvq0asl = X60QexitExc_33;
                                goto X60Qii_90;}}
                            ;
                            seq_0_Iotb7mc_alg6wab0a X60Qii_88 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qii_89 = reshape_0_cpuy20tdr1(X60Qii_85, X60Qii_88, IL64(0));
                            if  (X60Qii_89.fld_0) {
                              result_21.fld_0 = X60Qii_89.fld_0;
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_89);
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_88);
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_86);
                              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_85);
                              eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                              eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                              eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                              exc_0_sysvq0asl = X60QexitExc_34;
                              return result_21;}
                            ;
                            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_41 = X60Qii_89.fld_1;
                            eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60Qii_89.fld_1));
                            putQ_8_Iui2fmm_tap0nnptj1((&given_0), (*X60Qii_81), X60Qtmp_41);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_89);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_88);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_86);}
                          goto X60Qii_99;
                          X60Qii_90: ;
                          {
                            seq_0_Iotb7mc_alg6wab0a X60Qii_91 = shape_0_cpuy20tdr1(X60Qii_85);
                            NB8 X60Qii_92 = sameShape_0_val65rcmq1(X60Qii_91, (*last_3).d_00.shape_0);
                            if  ((!X60Qii_92)) {
                              {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_91);
                                exc_0_sysvq0asl = X60QexitExc_35;
                                goto X60Qii_98;}}
                            ;
                            {
                              seq_0_Iotb7mc_alg6wab0a X60Qii_93 = strides_0_cpuy20tdr1(X60Qii_85);
                              seq_0_Iotb7mc_alg6wab0a X60Qii_94 = rowStrides_0_shahzjeb5((*last_3).d_00.shape_0);
                              NB8 X60Qii_95 = sameShape_0_val65rcmq1(X60Qii_93, X60Qii_94);
                              if  ((!X60Qii_95)) {
                                {
                                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
                                  exc_0_sysvq0asl = NIM_NIL;
                                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_94);
                                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_93);
                                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_91);
                                  exc_0_sysvq0asl = X60QexitExc_36;
                                  goto X60Qii_98;}}
                              ;
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_94);
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_93);}
                            seq_0_Iotb7mc_alg6wab0a X60Qii_96 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                              .a = {
                                n_0}}
                            );
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qii_97 = reshape_0_cpuy20tdr1(X60Qii_85, X60Qii_96, IL64(0));
                            if  (X60Qii_97.fld_0) {
                              result_21.fld_0 = X60Qii_97.fld_0;
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_97);
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_96);
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_91);
                              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_85);
                              eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                              eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                              eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                              exc_0_sysvq0asl = X60QexitExc_37;
                              return result_21;}
                            ;
                            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_42 = X60Qii_97.fld_1;
                            eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60Qii_97.fld_1));
                            putQ_8_Iui2fmm_tap0nnptj1((&given_0), (*X60Qii_81), X60Qtmp_42);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_97);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_96);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_91);}
                          goto X60Qii_99;
                          X60Qii_98: ;
                          {
                            result_21 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22){
                              .fld_0 = IL64(0), .fld_1 = NIM_FALSE}
                            ;
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_85);
                            eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                            eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                            eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                            exc_0_sysvq0asl = X60QexitExc_38;
                            return result_21;}
                          X60Qii_99: ;
                          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_85);}}
                      ;}
                    X60Qii_79 = ((NI64)(X60Qii_79 + IL64(1)));}
                  X60Qii_80 = len_6_I1j98r6_ans73xenm(X60Qii_59);
                  if (!(X60Qii_79 < X60Qii_80)) break;}}
              ;
              X60Qii_82: ;}
            X60Qii_78: ;}
          X60Qii_54 = ((NI64)(X60Qii_54 + IL64(1)));}
        X60Qii_55 = len_6_I1j98r6_ans73xenm(X60Qx_112);
        if (!(X60Qii_54 < X60Qii_55)) break;}}
    ;
    X60Qii_57: ;}
  XC2QXB4Qlx_5: ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* none_0 = emptyCpuArray_0_cpuy20tdr1();
  seq_0_Ivxj9fw_bufycwoyy1 rows_0 = newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(IL64(0));
  NI64 X60Qx_131 = len_3_I12oavy1_alg6wab0a(group_0);
  {
    NI64 X60Qlf_35 = IL64(0);
    NI64 X60Qii_100 = X60Qlf_35;
    if  (X60Qii_100 < X60Qx_131) {
      while  (NIM_TRUE) {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qii_102 = emptyCpuArray_0_cpuy20tdr1();
            NI64* X60Qii_103 = getQ_8_Ii9b88kX60Qbody_0_tap0nnptj1((&group_0), X60Qii_100);
            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_104 = getQ_8_Izdvf97_tap0nnptj1((&(*t_1).steps_0), (*X60Qii_103));
            DType_0_dtyez3dct1 X60Qii_105 = (*(*X60Qii_104)).d_00.dtype_0;
            NB8* X60Qii_106 = getQ_8_Ist65uy_cpuy20tdr1((&wanted_0), X60Qii_100);
            if  ((*X60Qii_106)) {
              {
                seq_0_Iotb7mc_alg6wab0a X60Qii_107 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                  .a = {
                    n_0}}
                );
                Scalar_0_scaaox7jj X60Qii_108 = scalar_1_scaaox7jj(IL64(0), IL64(4));
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qii_109 = fit_0_scaaox7jj((&X60Qii_108), X60Qii_105);
                if  (X60Qii_109.fld_0) {
                  result_21.fld_0 = X60Qii_109.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_107);
                  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_102);
                  eQdestroy_1_I14zl9l1_bufycwoyy1(rows_0);
                  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
                  eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                  eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                  exc_0_sysvq0asl = X60QexitExc_39;
                  return result_21;}
                ;
                ErrorCode_0_sysvq0asl X60QcanRaise_0 = fill_0_cpuy20tdr1((&X60Qii_102), X60Qii_105, X60Qii_107, (&X60Qii_109.fld_1));
                if  (X60QcanRaise_0) {
                  result_21.fld_0 = X60QcanRaise_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_107);
                  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_102);
                  eQdestroy_1_I14zl9l1_bufycwoyy1(rows_0);
                  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
                  eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                  eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                  exc_0_sysvq0asl = X60QexitExc_40;
                  return result_21;}
                ;
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_107);}}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_43 = X60Qii_102;
            add_0_Ic8rmeh_dis5o5k5u1((&rows_0), X60Qtmp_43);}
          X60Qii_100 = ((NI64)(X60Qii_100 + IL64(1)));}
        if (!(X60Qii_100 < X60Qx_131)) break;}}
    ;
    X60Qii_101: ;}
  XC2QXB4Qlx_9: ;
  NI64 start_1 = IL64(0);
  if  (start_1 < n_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_1 = min_3_sysvq0asl(((NI64)(start_1 + ((NI64)IL64(8192)))), n_0);
        NI64 X60Qx_138 = len_3_I12oavy1_alg6wab0a(group_0);
        {
          NI64 X60Qlf_37 = IL64(0);
          NI64 X60Qii_110 = X60Qlf_37;
          if  (X60Qii_110 < X60Qx_138) {
            while  (NIM_TRUE) {
              {
                {
                  NI64* X60Qii_112 = getQ_8_Ii9b88kX60Qbody_0_tap0nnptj1((&group_0), X60Qii_110);
                  NI64 X60Qii_113 = (*X60Qii_112);
                  seq_0_Ivxj9fw_bufycwoyy1 X60Qii_114 = newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(IL64(0));
                  seq_0_Iotb7mc_alg6wab0a* X60Qii_115 = getQ_8_Iiqbqix1_dra68ls39((&(*t_1).reads_0), X60Qii_113);
                  openArray_0_Ij9i6zj_alg6wab0a X60Qii_116 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qii_115)));
                  {
                    NI64 X60Qii_137 = IL64(0);
                    NI64 X60Qii_138 = len_6_I1j98r6_ans73xenm(X60Qii_116);
                    if  (X60Qii_137 < X60Qii_138) {
                      while  (NIM_TRUE) {
                        {
                          NI64* X60Qii_139 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qii_116, X60Qii_137);
                          {
                            {
                              NB8* X60Qii_141 = getQ_8_Ist65uy_cpuy20tdr1((&inGroup_0), (*X60Qii_139));
                              if  ((*X60Qii_141)) {
                                {
                                  goto X60Qii_147;}}
                              ;
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_142 = getQ_8_I218t15_bufycwoyy1((&given_0), (*X60Qii_139));
                                seq_0_Iotb7mc_alg6wab0a X60Qii_143 = shape_0_cpuy20tdr1((*X60Qii_142));
                                NI64 X60Qii_144 = len_3_I12oavy1_alg6wab0a(X60Qii_143);
                                if  ((!(IL64(0) < X60Qii_144))) {
                                  {
                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
                                    exc_0_sysvq0asl = NIM_NIL;
                                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_143);
                                    exc_0_sysvq0asl = X60QexitExc_41;
                                    goto X60Qii_147;}}
                                ;
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_143);}
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_145 = getQ_8_I218t15_bufycwoyy1((&given_0), (*X60Qii_139));
                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qii_146 = slice_0_cpuy20tdr1((*X60Qii_145), IL64(0), start_1, stop_1, IL64(1));
                              if  (X60Qii_146.fld_0) {
                                result_21.fld_0 = X60Qii_146.fld_0;
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_146);
                                eQdestroy_1_I14zl9l1_bufycwoyy1(X60Qii_114);
                                eQdestroy_1_I14zl9l1_bufycwoyy1(rows_0);
                                eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
                                eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                                eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                                eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                                exc_0_sysvq0asl = X60QexitExc_42;
                                return result_21;}
                              ;
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_44 = X60Qii_146.fld_1;
                              eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60Qii_146.fld_1));
                              add_0_Ic8rmeh_dis5o5k5u1((&X60Qii_114), X60Qtmp_44);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_146);}
                            goto X60Qii_152;
                            X60Qii_147: ;
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_148 = getQ_8_I218t15_bufycwoyy1((&given_0), (*X60Qii_139));
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_12 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qii_148));
                              add_0_Ic8rmeh_dis5o5k5u1((&X60Qii_114), X60Qxc_12);
                              {
                                NB8* X60Qii_149 = getQ_8_Ist65uy_cpuy20tdr1((&inGroup_0), (*X60Qii_139));
                                if  ((!(*X60Qii_149))) {
                                  {
                                    goto X60Qii_151;}}
                                ;
                                {
                                  NI64* X60Qii_150 = getQ_8_Ii9b88k_ans73xenm((&(*t_1).readers_0), (*X60Qii_139));
                                  if  ((!((*X60Qii_150) == IL64(1)))) {
                                    {
                                      goto X60Qii_151;}}
                                  ;}
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_13 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
                                putQ_8_Iui2fmm_tap0nnptj1((&given_0), (*X60Qii_139), X60Qxc_13);}
                              X60Qii_151: ;}
                            X60Qii_152: ;}
                          X60Qii_137 = ((NI64)(X60Qii_137 + IL64(1)));}
                        X60Qii_138 = len_6_I1j98r6_ans73xenm(X60Qii_116);
                        if (!(X60Qii_137 < X60Qii_138)) break;}}
                    ;
                    X60Qii_140: ;}
                  X60Qii_130: ;
                  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_131 = getQ_8_Izdvf97_tap0nnptj1((&(*t_1).steps_0), X60Qii_113);
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qii_132 = compute_0_tap0nnptj1((*X60Qii_131), X60Qii_114);
                  if  (X60Qii_132.fld_0) {
                    result_21.fld_0 = X60Qii_132.fld_0;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_132);
                    eQdestroy_1_I14zl9l1_bufycwoyy1(X60Qii_114);
                    eQdestroy_1_I14zl9l1_bufycwoyy1(rows_0);
                    eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
                    eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                    eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                    exc_0_sysvq0asl = X60QexitExc_43;
                    return result_21;}
                  ;
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_45 = X60Qii_132.fld_1;
                  eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60Qii_132.fld_1));
                  putQ_8_Iui2fmm_tap0nnptj1((&given_0), X60Qii_113, X60Qtmp_45);
                  NB8* X60Qii_133 = getQ_8_Ist65uy_cpuy20tdr1((&wanted_0), X60Qii_110);
                  if  ((*X60Qii_133)) {
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_134 = getQ_8_I218t15_bufycwoyy1((&rows_0), X60Qii_110);
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qii_135 = slice_0_cpuy20tdr1((*X60Qii_134), IL64(0), start_1, stop_1, IL64(1));
                      if  (X60Qii_135.fld_0) {
                        result_21.fld_0 = X60Qii_135.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_135);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_132);
                        eQdestroy_1_I14zl9l1_bufycwoyy1(X60Qii_114);
                        eQdestroy_1_I14zl9l1_bufycwoyy1(rows_0);
                        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
                        eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                        eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                        eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                        exc_0_sysvq0asl = X60QexitExc_44;
                        return result_21;}
                      ;
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_136 = getQ_8_I218t15_bufycwoyy1((&given_0), X60Qii_113);
                      ErrorCode_0_sysvq0asl X60QcanRaise_1 = write_0_cpuy20tdr1((&X60Qii_135.fld_1), (*X60Qii_136));
                      if  (X60QcanRaise_1) {
                        result_21.fld_0 = X60QcanRaise_1;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_135);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_132);
                        eQdestroy_1_I14zl9l1_bufycwoyy1(X60Qii_114);
                        eQdestroy_1_I14zl9l1_bufycwoyy1(rows_0);
                        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
                        eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                        eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                        eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                        exc_0_sysvq0asl = X60QexitExc_45;
                        return result_21;}
                      ;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_135);}}
                  ;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_132);
                  eQdestroy_1_I14zl9l1_bufycwoyy1(X60Qii_114);}
                X60Qii_110 = ((NI64)(X60Qii_110 + IL64(1)));}
              if (!(X60Qii_110 < X60Qx_138)) break;}}
          ;
          X60Qii_111: ;}
        XC2QXB4Qlx_13: ;
        start_1 = stop_1;}
      if (!(start_1 < n_0)) break;}}
  ;
  XC2QXB4Qlx_11: ;
  seq_0_Ivxj9fw_bufycwoyy1 X60Qx_159 = newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(IL64(0));
  eQdestroy_1_I14zl9l1_bufycwoyy1((*answers_0));
  (*answers_0) = X60Qx_159;
  eQwasMoved_1_Iclgwvd1_bufycwoyy1((&X60Qx_159));
  NI64 X60Qx_160 = len_3_I12oavy1_alg6wab0a(group_0);
  {
    NI64 X60Qlf_42 = IL64(0);
    NI64 X60Qii_153 = X60Qlf_42;
    if  (X60Qii_153 < X60Qx_160) {
      while  (NIM_TRUE) {
        {
          {
            NB8* X60Qii_155 = getQ_8_Ist65uy_cpuy20tdr1((&wanted_0), X60Qii_153);
            if  ((*X60Qii_155)) {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_156 = getQ_8_I218t15_bufycwoyy1((&rows_0), X60Qii_153);
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qii_157 = reshape_0_cpuy20tdr1((*X60Qii_156), (*last_3).d_00.shape_0, IL64(0));
                if  (X60Qii_157.fld_0) {
                  result_21.fld_0 = X60Qii_157.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_157);
                  eQdestroy_1_I14zl9l1_bufycwoyy1(X60Qx_159);
                  eQdestroy_1_I14zl9l1_bufycwoyy1(rows_0);
                  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
                  eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
                  eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
                  exc_0_sysvq0asl = X60QexitExc_46;
                  return result_21;}
                ;
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_46 = X60Qii_157.fld_1;
                eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60Qii_157.fld_1));
                add_0_Ic8rmeh_dis5o5k5u1(answers_0, X60Qtmp_46);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_157);}}
            else {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_14 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
                add_0_Ic8rmeh_dis5o5k5u1(answers_0, X60Qxc_14);}}
            ;}
          X60Qii_153 = ((NI64)(X60Qii_153 + IL64(1)));}
        if (!(X60Qii_153 < X60Qx_160)) break;}}
    ;
    X60Qii_154: ;}
  XC2QXB4Qlx_17: ;
  result_21.fld_1 = NIM_TRUE;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_I14zl9l1_bufycwoyy1(X60Qx_159);
  eQdestroy_1_I14zl9l1_bufycwoyy1(rows_0);
  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_0);
  eQdestroy_1_I14zl9l1_bufycwoyy1(given_0);
  eQdestroy_1_I7a20g9_con0ljxz8(inGroup_0);
  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(last_3);
  exc_0_sysvq0asl = X60QexitExc_47;
  return result_21;}
void keep_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_3, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* numbers_1){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_47 = (&(*s_3).d_00.held_0);
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qlhs_48 = (*s_3).d_00.held_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_15 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(numbers_1);
  (*X60Qlhs_47) = X60Qxc_15;
  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qlhs_48);
  (*s_3).d_00.kind_0 = IL64(0);
  seq_0_Iyggxd91_tap0nnptj1 X60Qx_164 = newSeqUninit_0_I87a9hy1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Iyggxd91_tap0nnptj1* X60Qlhs_49 = (&(*s_3).d_00.inputs_0);
  seq_0_Iyggxd91_tap0nnptj1 X60Qlhs_50 = X60Qx_164;
  eQdestroy_1_Isq5cku_tap0nnptj1((*X60Qlhs_49));
  (*X60Qlhs_49) = X60Qlhs_50;
  seq_0_I59hxbx_tap0nnptj1 X60Qx_165 = newSeqUninit_0_Io9kpn1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_I59hxbx_tap0nnptj1* X60Qlhs_51 = (&(*s_3).d_00.path_0);
  seq_0_I59hxbx_tap0nnptj1 X60Qlhs_52 = X60Qx_165;
  eQdestroy_1_I63v34k1_tap0nnptj1((*X60Qlhs_51));
  (*X60Qlhs_51) = X60Qlhs_52;
  (*s_3).d_00.depth_0 = IL64(0);}
ErrorCode_0_sysvq0asl runAll_0_tap0nnptj1(Tape_0_tap0nnptj1* t_2){
  seq_0_Iotb7mc_alg6wab0a lasts_0 = lastsOf_0_tap0nnptj1((&(*t_2)));
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* none_1 = emptyCpuArray_0_cpuy20tdr1();
  NI64 X60Qx_166 = len_3_Ika9iop1_tap0nnptj1((*t_2).steps_0);
  NI64 final_0 = ((NI64)(X60Qx_166 - IL64(1)));
  seq_0_Iysn62v1_con0ljxz8 groups_0 = newSeqUninit_0_IsderpbX60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Ivxj9fw_bufycwoyy1 done_1 = newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a left_0 = eQdup_1_Is27omc_alg6wab0a((*t_2).readers_0);
  openArray_0_Ie5z3t5_tap0nnptj1 X60Qx_167 = toOpenArray_1_Iynyn8_tap0nnptj1((&(*t_2).steps_0));
  {
    NI64 X60Qii_158 = IL64(0);
    NI64 X60Qii_159 = len_6_Ixx0h8g1_tap0nnptj1(X60Qx_167);
    if  (X60Qii_158 < X60Qii_159) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_160 = getQ_11_IjlgxifX60Qbody_0_tap0nnptj1(X60Qx_167, X60Qii_158);
          {
            seq_0_Iotb7mc_alg6wab0a X60Qii_162 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
            seq_0_Iotb7mc_alg6wab0a X60Qtmp_53 = X60Qii_162;
            add_0_Idj7cdl_con0ljxz8((&groups_0), X60Qtmp_53);
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_16 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_1);
            add_0_Ic8rmeh_dis5o5k5u1((&done_1), X60Qxc_16);}
          X60Qii_158 = ((NI64)(X60Qii_158 + IL64(1)));}
        X60Qii_159 = len_6_Ixx0h8g1_tap0nnptj1(X60Qx_167);
        if (!(X60Qii_158 < X60Qii_159)) break;}}
    ;
    X60Qii_161: ;}
  XC2QXB4Qlx_1: ;
  NI64 p_5 = IL64(0);
  if  (p_5 <= final_0) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_169 = getQ_8_Ii9b88k_ans73xenm((&lasts_0), p_5);
        seq_0_Iotb7mc_alg6wab0a* X60Qx_170 = getQ_8_Iiqbqix1_dra68ls39((&groups_0), (*X60Qx_169));
        add_0_I8fahwb_ask5c81m5(X60Qx_170, p_5);
        NI64* X60Qx_171 = getQ_8_Ii9b88k_ans73xenm((&lasts_0), p_5);
        if  ((*X60Qx_171) == p_5) {
          {
            seq_0_Iflf8jf1_con0ljxz8 wanted_1 = newSeqUninit_0_I5mozxi1X60Qbody_0_tap0nnptj1(IL64(0));
            seq_0_Iotb7mc_alg6wab0a* X60Qx_172 = getQ_8_Iiqbqix1_dra68ls39((&groups_0), p_5);
            openArray_0_Ij9i6zj_alg6wab0a X60Qx_173 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qx_172)));
            {
              NI64 X60Qii_163 = IL64(0);
              NI64 X60Qii_164 = len_6_I1j98r6_ans73xenm(X60Qx_173);
              if  (X60Qii_163 < X60Qii_164) {
                while  (NIM_TRUE) {
                  {
                    NI64* X60Qii_165 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_173, X60Qii_163);
                    {
                      add_0_Irnc3p1_dectcgkg81((&wanted_1), ((*X60Qii_165) == p_5));}
                    X60Qii_163 = ((NI64)(X60Qii_163 + IL64(1)));}
                  X60Qii_164 = len_6_I1j98r6_ans73xenm(X60Qx_173);
                  if (!(X60Qii_163 < X60Qii_164)) break;}}
              ;
              X60Qii_166: ;}
            XC2QXB4Qlx_5: ;
            seq_0_Iotb7mc_alg6wab0a* X60Qx_174 = getQ_8_Iiqbqix1_dra68ls39((&groups_0), p_5);
            NI64 X60Qx_175 = len_3_I12oavy1_alg6wab0a((*X60Qx_174));
            NI64 k_4 = ((NI64)(X60Qx_175 - IL64(1)));
            if  (IL64(0) <= k_4) {
              while  (NIM_TRUE) {
                {
                  seq_0_Iotb7mc_alg6wab0a* X60Qx_176 = getQ_8_Iiqbqix1_dra68ls39((&groups_0), p_5);
                  NI64* X60Qx_177 = getQ_8_Ii9b88k_ans73xenm((&(*X60Qx_176)), k_4);
                  NI64 q_5 = (*X60Qx_177);
                  if  ((!(q_5 == p_5))) {
                    {
                      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_178 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), q_5);
                      NB8 X60Qx_179 = alone_0_Igz1enc1_tap0nnptj1((*X60Qx_178));
                      putQ_8_Id8qcrh_cpuy20tdr1((&wanted_1), k_4, (!X60Qx_179));}}
                  ;
                  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_180 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), q_5);
                  seq_0_Iyggxd91_tap0nnptj1 X60Qx_181 = newSeqUninit_0_I87a9hy1X60Qbody_0_tap0nnptj1(IL64(0));
                  seq_0_Iyggxd91_tap0nnptj1* X60Qlhs_54 = (&(*(*X60Qx_180)).d_00.inputs_0);
                  seq_0_Iyggxd91_tap0nnptj1 X60Qlhs_55 = X60Qx_181;
                  eQdestroy_1_Isq5cku_tap0nnptj1((*X60Qlhs_54));
                  (*X60Qlhs_54) = X60Qlhs_55;
                  k_4 = ((NI64)(k_4 - IL64(1)));}
                if (!(IL64(0) <= k_4)) break;}}
            ;
            XC2QXB4Qlx_7: ;
            seq_0_Ivxj9fw_bufycwoyy1 answers_1 = newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(IL64(0));
            seq_0_Iotb7mc_alg6wab0a* X60Qx_182 = getQ_8_Iiqbqix1_dra68ls39((&groups_0), p_5);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_183 = runInBlocks_0_tap0nnptj1((&(*t_2)), (*X60Qx_182), done_1, wanted_1, (&answers_1));
            if  (X60Qx_183.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_I14zl9l1_bufycwoyy1(answers_1);
              eQdestroy_1_I7a20g9_con0ljxz8(wanted_1);
              eQdestroy_1_Iez2nr5_alg6wab0a(left_0);
              eQdestroy_1_I14zl9l1_bufycwoyy1(done_1);
              eQdestroy_1_Il9fjhi1_con0ljxz8(groups_0);
              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_1);
              eQdestroy_1_Iez2nr5_alg6wab0a(lasts_0);
              exc_0_sysvq0asl = X60QexitExc_48;
              return X60Qx_183.fld_0;}
            ;
            if  (X60Qx_183.fld_1) {
              {
                seq_0_Iotb7mc_alg6wab0a* X60Qx_184 = getQ_8_Iiqbqix1_dra68ls39((&groups_0), p_5);
                NI64 X60Qx_185 = len_3_I12oavy1_alg6wab0a((*X60Qx_184));
                {
                  NI64 X60Qlf_50 = IL64(0);
                  NI64 X60Qii_167 = X60Qlf_50;
                  if  (X60Qii_167 < X60Qx_185) {
                    while  (NIM_TRUE) {
                      {
                        {
                          seq_0_Iotb7mc_alg6wab0a* X60Qii_169 = getQ_8_Iiqbqix1_dra68ls39((&groups_0), p_5);
                          NI64* X60Qii_170 = getQ_8_Ii9b88k_ans73xenm((&(*X60Qii_169)), X60Qii_167);
                          NI64 X60Qii_171 = (*X60Qii_170);
                          if  (X60Qii_171 == p_5) {
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_172 = getQ_8_I218t15_bufycwoyy1((&answers_1), X60Qii_167);
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_17 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qii_172));
                              putQ_8_Iui2fmm_tap0nnptj1((&done_1), p_5, X60Qxc_17);}}
                          else {
                            {
                              NB8* X60Qii_173 = getQ_8_Ist65uy_cpuy20tdr1((&wanted_1), X60Qii_167);
                              if  ((*X60Qii_173)) {
                                {
                                  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_174 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), X60Qii_171);
                                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_175 = getQ_8_I218t15_bufycwoyy1((&answers_1), X60Qii_167);
                                  keep_0_tap0nnptj1((*X60Qii_174), (*X60Qii_175));}}
                              ;}}
                          ;}
                        X60Qii_167 = ((NI64)(X60Qii_167 + IL64(1)));}
                      if (!(X60Qii_167 < X60Qx_185)) break;}}
                  ;
                  X60Qii_168: ;}
                XC2QXB4Qlx_9: ;
                seq_0_Iotb7mc_alg6wab0a* X60Qx_192 = getQ_8_Iiqbqix1_dra68ls39((&groups_0), p_5);
                openArray_0_Ij9i6zj_alg6wab0a X60Qx_193 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qx_192)));
                {
                  NI64 X60Qii_176 = IL64(0);
                  NI64 X60Qii_177 = len_6_I1j98r6_ans73xenm(X60Qx_193);
                  if  (X60Qii_176 < X60Qii_177) {
                    while  (NIM_TRUE) {
                      {
                        NI64* X60Qii_178 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_193, X60Qii_176);
                        {
                          seq_0_Iotb7mc_alg6wab0a* X60Qii_180 = getQ_8_Iiqbqix1_dra68ls39((&(*t_2).reads_0), (*X60Qii_178));
                          openArray_0_Ij9i6zj_alg6wab0a X60Qii_181 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qii_180)));
                          {
                            NI64 X60Qii_195 = IL64(0);
                            NI64 X60Qii_196 = len_6_I1j98r6_ans73xenm(X60Qii_181);
                            if  (X60Qii_195 < X60Qii_196) {
                              while  (NIM_TRUE) {
                                {
                                  NI64* X60Qii_197 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qii_181, X60Qii_195);
                                  {
                                    {
                                      NI64* X60Qii_199 = getQ_8_Ii9b88k_ans73xenm((&lasts_0), (*X60Qii_197));
                                      if  ((!((*X60Qii_199) == p_5))) {
                                        {
                                          goto X60Qii_200;}}
                                      ;
                                      if  ((!((*X60Qii_197) == p_5))) {
                                        {
                                          goto X60Qii_209;}}
                                      ;
                                      X60Qii_200: ;
                                      NI64* X60Qii_201 = getQ_8_Ii9b88k_ans73xenm((&left_0), (*X60Qii_197));
                                      putQ_8_Ijgx1q61_bufycwoyy1((&left_0), (*X60Qii_197), ((NI64)((*X60Qii_201) - IL64(1))));
                                      NI64* X60Qii_202 = getQ_8_Ii9b88k_ans73xenm((&left_0), (*X60Qii_197));
                                      if  ((*X60Qii_202) == IL64(0)) {
                                        {
                                          {
                                            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_203 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), (*X60Qii_197));
                                            if  ((*(*X60Qii_203)).d_00.kind_0 == IL64(0)) {
                                              {
                                                goto X60Qii_208;}}
                                            ;
                                            {
                                              X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_204 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), (*X60Qii_197));
                                              NB8 X60Qii_205 = alone_0_Igz1enc1_tap0nnptj1((*X60Qii_204));
                                              if  (X60Qii_205) {
                                                {
                                                  goto X60Qii_208;}}
                                              ;}
                                            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_206 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), (*X60Qii_197));
                                            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_207 = getQ_8_I218t15_bufycwoyy1((&done_1), (*X60Qii_197));
                                            keep_0_tap0nnptj1((*X60Qii_206), (*X60Qii_207));}
                                          X60Qii_208: ;
                                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_18 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_1);
                                          putQ_8_Iui2fmm_tap0nnptj1((&done_1), (*X60Qii_197), X60Qxc_18);}}
                                      ;}
                                    X60Qii_209: ;}
                                  X60Qii_195 = ((NI64)(X60Qii_195 + IL64(1)));}
                                X60Qii_196 = len_6_I1j98r6_ans73xenm(X60Qii_181);
                                if (!(X60Qii_195 < X60Qii_196)) break;}}
                            ;
                            X60Qii_198: ;}
                          X60Qii_194: ;}
                        X60Qii_176 = ((NI64)(X60Qii_176 + IL64(1)));}
                      X60Qii_177 = len_6_I1j98r6_ans73xenm(X60Qx_193);
                      if (!(X60Qii_176 < X60Qii_177)) break;}}
                  ;
                  X60Qii_179: ;}
                XC2QXB4Qlx_11: ;}}
            else {
              {
                seq_0_Iotb7mc_alg6wab0a* X60Qx_207 = getQ_8_Iiqbqix1_dra68ls39((&groups_0), p_5);
                openArray_0_Ij9i6zj_alg6wab0a X60Qx_208 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qx_207)));
                {
                  NI64 X60Qii_210 = IL64(0);
                  NI64 X60Qii_211 = len_6_I1j98r6_ans73xenm(X60Qx_208);
                  if  (X60Qii_210 < X60Qii_211) {
                    while  (NIM_TRUE) {
                      {
                        NI64* X60Qii_212 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_208, X60Qii_210);
                        {
                          seq_0_Ivxj9fw_bufycwoyy1 X60Qii_214 = newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(IL64(0));
                          seq_0_Iotb7mc_alg6wab0a* X60Qii_215 = getQ_8_Iiqbqix1_dra68ls39((&(*t_2).reads_0), (*X60Qii_212));
                          openArray_0_Ij9i6zj_alg6wab0a X60Qii_216 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qii_215)));
                          {
                            NI64 X60Qii_230 = IL64(0);
                            NI64 X60Qii_231 = len_6_I1j98r6_ans73xenm(X60Qii_216);
                            if  (X60Qii_230 < X60Qii_231) {
                              while  (NIM_TRUE) {
                                {
                                  NI64* X60Qii_232 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qii_216, X60Qii_230);
                                  {
                                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_234 = getQ_8_I218t15_bufycwoyy1((&done_1), (*X60Qii_232));
                                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_19 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*X60Qii_234));
                                    add_0_Ic8rmeh_dis5o5k5u1((&X60Qii_214), X60Qxc_19);
                                    NI64* X60Qii_235 = getQ_8_Ii9b88k_ans73xenm((&left_0), (*X60Qii_232));
                                    putQ_8_Ijgx1q61_bufycwoyy1((&left_0), (*X60Qii_232), ((NI64)((*X60Qii_235) - IL64(1))));
                                    NI64* X60Qii_236 = getQ_8_Ii9b88k_ans73xenm((&left_0), (*X60Qii_232));
                                    if  ((*X60Qii_236) == IL64(0)) {
                                      {
                                        {
                                          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_237 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), (*X60Qii_232));
                                          if  ((*(*X60Qii_237)).d_00.kind_0 == IL64(0)) {
                                            {
                                              goto X60Qii_242;}}
                                          ;
                                          {
                                            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_238 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), (*X60Qii_232));
                                            NB8 X60Qii_239 = alone_0_Igz1enc1_tap0nnptj1((*X60Qii_238));
                                            if  (X60Qii_239) {
                                              {
                                                goto X60Qii_242;}}
                                            ;}
                                          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_240 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), (*X60Qii_232));
                                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_241 = getQ_8_I218t15_bufycwoyy1((&done_1), (*X60Qii_232));
                                          keep_0_tap0nnptj1((*X60Qii_240), (*X60Qii_241));}
                                        X60Qii_242: ;
                                        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_20 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_1);
                                        putQ_8_Iui2fmm_tap0nnptj1((&done_1), (*X60Qii_232), X60Qxc_20);}}
                                    ;}
                                  X60Qii_230 = ((NI64)(X60Qii_230 + IL64(1)));}
                                X60Qii_231 = len_6_I1j98r6_ans73xenm(X60Qii_216);
                                if (!(X60Qii_230 < X60Qii_231)) break;}}
                            ;
                            X60Qii_233: ;}
                          X60Qii_227: ;
                          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_228 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), (*X60Qii_212));
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qii_229 = compute_0_tap0nnptj1((*X60Qii_228), X60Qii_214);
                          if  (X60Qii_229.fld_0) {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_229);
                            eQdestroy_1_I14zl9l1_bufycwoyy1(X60Qii_214);
                            eQdestroy_1_I14zl9l1_bufycwoyy1(answers_1);
                            eQdestroy_1_I7a20g9_con0ljxz8(wanted_1);
                            eQdestroy_1_Iez2nr5_alg6wab0a(left_0);
                            eQdestroy_1_I14zl9l1_bufycwoyy1(done_1);
                            eQdestroy_1_Il9fjhi1_con0ljxz8(groups_0);
                            eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_1);
                            eQdestroy_1_Iez2nr5_alg6wab0a(lasts_0);
                            exc_0_sysvq0asl = X60QexitExc_49;
                            return X60Qii_229.fld_0;}
                          ;
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_56 = X60Qii_229.fld_1;
                          eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((&X60Qii_229.fld_1));
                          putQ_8_Iui2fmm_tap0nnptj1((&done_1), (*X60Qii_212), X60Qtmp_56);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qii_229);
                          eQdestroy_1_I14zl9l1_bufycwoyy1(X60Qii_214);}
                        X60Qii_210 = ((NI64)(X60Qii_210 + IL64(1)));}
                      X60Qii_211 = len_6_I1j98r6_ans73xenm(X60Qx_208);
                      if (!(X60Qii_210 < X60Qii_211)) break;}}
                  ;
                  X60Qii_213: ;}
                XC2QXB4Qlx_15: ;}}
            ;
            eQdestroy_1_I14zl9l1_bufycwoyy1(answers_1);
            eQdestroy_1_I7a20g9_con0ljxz8(wanted_1);}}
        ;
        p_5 = ((NI64)(p_5 + IL64(1)));}
      if (!(p_5 <= final_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_222 = getQ_8_Izdvf97_tap0nnptj1((&(*t_2).steps_0), final_0);
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_223 = getQ_8_I218t15_bufycwoyy1((&done_1), final_0);
  keep_0_tap0nnptj1((*X60Qx_222), (*X60Qx_223));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(left_0);
  eQdestroy_1_I14zl9l1_bufycwoyy1(done_1);
  eQdestroy_1_Il9fjhi1_con0ljxz8(groups_0);
  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(none_1);
  eQdestroy_1_Iez2nr5_alg6wab0a(lasts_0);
  exc_0_sysvq0asl = X60QexitExc_50;
  return IL64(0);}
void giveBack_0_tap0nnptj1(Tape_0_tap0nnptj1* t_3){
  NI64 p_6 = IL64(0);
  NI64 X60Qx_224 = len_3_Ika9iop1_tap0nnptj1((*t_3).steps_0);
  if  (p_6 < X60Qx_224) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_225 = getQ_8_Izdvf97X60Qbody_0_tap0nnptj1((&(*t_3).steps_0), p_6);
        if  ((!((*(*X60Qx_225)).d_00.kind_0 == IL64(0)))) {
          {
            seq_0_Iyggxd91_tap0nnptj1 inputs_3 = newSeqUninit_0_I87a9hy1X60Qbody_0_tap0nnptj1(IL64(0));
            seq_0_Iotb7mc_alg6wab0a* X60Qx_226 = getQ_8_Iiqbqix1_dra68ls39((&(*t_3).reads_0), p_6);
            openArray_0_Ij9i6zj_alg6wab0a X60Qx_227 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qx_226)));
            {
              NI64 X60Qii_243 = IL64(0);
              NI64 X60Qii_244 = len_6_I1j98r6_ans73xenm(X60Qx_227);
              if  (X60Qii_243 < X60Qii_244) {
                while  (NIM_TRUE) {
                  {
                    NI64* X60Qii_245 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_227, X60Qii_243);
                    {
                      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qii_247 = getQ_8_Izdvf97_tap0nnptj1((&(*t_3).steps_0), (*X60Qii_245));
                      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_21 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qii_247));
                      add_0_Iwtsdg91_tap0nnptj1((&inputs_3), X60Qxc_21);}
                    X60Qii_243 = ((NI64)(X60Qii_243 + IL64(1)));}
                  X60Qii_244 = len_6_I1j98r6_ans73xenm(X60Qx_227);
                  if (!(X60Qii_243 < X60Qii_244)) break;}}
              ;
              X60Qii_246: ;}
            XC2QXB4Qlx_3: ;
            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_229 = getQ_8_Izdvf97X60Qbody_0_tap0nnptj1((&(*t_3).steps_0), p_6);
            seq_0_Iyggxd91_tap0nnptj1* X60Qlhs_57 = (&(*(*X60Qx_229)).d_00.inputs_0);
            seq_0_Iyggxd91_tap0nnptj1 X60Qlhs_58 = inputs_3;
            eQdestroy_1_Isq5cku_tap0nnptj1((*X60Qlhs_57));
            (*X60Qlhs_57) = X60Qlhs_58;}}
        ;
        p_6 = ((NI64)(p_6 + IL64(1)));}
      X60Qx_224 = len_3_Ika9iop1_tap0nnptj1((*t_3).steps_0);
      if (!(p_6 < X60Qx_224)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
ErrorCode_0_sysvq0asl run_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* last_1){
  if  ((*last_1).d_00.kind_0 == IL64(0)) {
    {
      return IL64(0);}}
  ;
  Tape_0_tap0nnptj1 t_4 = tapeOf_0_tap0nnptj1(last_1);
  ErrorCode_0_sysvq0asl X60Qcode_1;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = runAll_0_tap0nnptj1((&t_4));
      if  (X60QcanRaise_2) {
        X60Qcode_1 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_1 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tap0nnptj1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tap0nnptj1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_1 != NIM_NIL))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      NB8 X60Qxc_22;
      Rtti_0_sysvq0asl* X60QvtableTemp_0;
      if  (((void*)X60Qerr_1) == NIM_NIL) {
        X60Qxc_22 = NIM_TRUE;}
      else {
        X60QvtableTemp_0 = (*X60Qerr_1).d_00.Q.vt_00;
        NB8 X60Qxc_23;
        if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
          X60Qxc_23 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_23 = NIM_FALSE;}
        ;
        X60Qxc_22 = X60Qxc_23;}
      ;
      if  ((!X60Qxc_22)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_1);
        giveBack_0_tap0nnptj1((&t_4));
        ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1((*e_0).d_00.Q.msg_0);
        if  (X60QcanRaise_3) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tap0nnptj1(X60Qerr_1);
          eQdestroyQ_SX54apeX2e0X2etap0nnptj1_0_tap0nnptj1((&t_4));
          exc_0_sysvq0asl = X60QexitExc_51;
          return X60QcanRaise_3;}
        ;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tap0nnptj1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_SX54apeX2e0X2etap0nnptj1_0_tap0nnptj1((&t_4));
        exc_0_sysvq0asl = X60QexitExc_52;
        return X60Qcode_1;}
      XC2QXB4Qce_2: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tap0nnptj1(X60Qerr_1);}}
  X60Qexend_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX54apeX2e0X2etap0nnptj1_0_tap0nnptj1((&t_4));
  exc_0_sysvq0asl = X60QexitExc_53;
  return IL64(0);}
X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* newRead_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* from0_0, Reading_0_tap0nnptj1 way_0, DType_0_dtyez3dct1 dtype_1, seq_0_Iotb7mc_alg6wab0a shape_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* result_22;
  {
    {
      (*(&result_22)) = NIM_NIL;
      returnLabelX60Qh_250: ;}}
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_24;
  {
    {
      if  (from0_0) {
        arcInc_0_sysvq0asl((&(*from0_0).r_00));}
      ;
      X60Qxc_24 = from0_0;
      returnLabelX60Qh_253: ;}}
  seq_0_Iyggxd91_tap0nnptj1 X60Qx_230 = atQ_0_Iuf2dnu_tap0nnptj1((X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1){
    .a = {
      X60Qxc_24}}
  );
  result_22 = newStep_0_tap0nnptj1(IL64(4), X60Qx_230, dtype_1, shape_1);
  (*result_22).d_00.call_0 = way_0.call_0;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_59 = (&(*result_22).d_00.ints_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_60 = (*result_22).d_00.ints_0;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_25;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_254 = way_0.ints_0;
    {
      NI64 X60QxX60Qh_256;
      {
        {
          X60QxX60Qh_256 = aX60Qh_254.len_0;
          returnLabelX60Qh_262: ;}}
      {
        {
          if  (X60QxX60Qh_256 == IL64(0)) {
            X60Qxc_25 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_256, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_265;
            {
              {
                NI64 X60QconstRefTempX60Qh_271;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_256, sizeof(NI64), &X60QconstRefTempX60Qh_271);
                memSizeX60Qh_265 = X60QconstRefTempX60Qh_271;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_273;}
                ;
                XC2QXB4QczX60Qh_272: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_256))) {
                  goto XC2QXB4QceX60Qh_274;}
                ;
                XC2QXB4QctX60Qh_273: ;
                {
                  memSizeX60Qh_265 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_274: ;
                returnLabelX60Qh_275: ;}}
            void* X60QxX60Qh_266 = alloc_1_sysvq0asl(memSizeX60Qh_265);
            X60Qxc_25 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_256, .data_0 = ((NI64*)X60QxX60Qh_266)}
            ;
            if  ((!(X60Qxc_25.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_267 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_25.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_265);}
            ;}
          ;
          returnLabelX60Qh_268: ;}}
      NI64 iX60Qh_257 = IL64(0);
      if  (iX60Qh_257 < X60Qxc_25.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_25.data_0[iX60Qh_257] = aX60Qh_254.data_0[iX60Qh_257];
          iX60Qh_257 = ((NI64)(iX60Qh_257 + IL64(1)));
          if (!(iX60Qh_257 < X60Qxc_25.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_258: ;
      returnLabelX60Qh_259: ;}}
  (*X60Qlhs_59) = X60Qxc_25;
  {
    {
      if  ((!(X60Qlhs_60.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_277 = IL64(0);
          XC2QXB4QlxX60Qh_278: ;
          NB8 fencedX60Qh_279;
          {
            {
              fencedX60Qh_279 = NIM_FALSE;
              returnLabelX60Qh_282: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qlhs_60.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_279);}}
      ;
      returnLabelX60Qh_280: ;}}
  {
    {
      if  ((!(X60Qx_230.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_284 = IL64(0);
          if  (iX60Qh_284 < X60Qx_230.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_288 = X60Qx_230.data_0[iX60Qh_284];
                  {
                    if  (destX60Qh_288) {
                      NB8 X60QxX60Qh_289 = arcDec_0_sysvq0asl((&(*destX60Qh_288).r_00));
                      if  (X60QxX60Qh_289) {
                        {
                          Step_Obj_0_tap0nnptj1* destX60Qh_291 = (&(*destX60Qh_288).d_00);
                          {
                            eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_291).inputs_0);
                            {
                              seq_0_I59hxbx_tap0nnptj1 sX60Qh_293 = (*destX60Qh_291).path_0;
                              {
                                if  ((!(sX60Qh_293.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_294 = IL64(0);
                                    if  (iX60Qh_294 < sX60Qh_293.len_0) {
                                      while  (NIM_TRUE) {
                                        {
                                          eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_293.data_0[iX60Qh_294]);
                                          iX60Qh_294 = ((NI64)(iX60Qh_294 + IL64(1)));}
                                        if (!(iX60Qh_294 < sX60Qh_293.len_0)) break;}}
                                    ;
                                    XC2QXB4QlxX60Qh_295: ;
                                    NB8 fencedX60Qh_296 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_293.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_296);}}
                                ;
                                returnLabelX60Qh_297: ;}}
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_298 = (*destX60Qh_291).ints_0;
                              {
                                if  ((!(sX60Qh_298.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_299 = IL64(0);
                                    XC2QXB4QlxX60Qh_300: ;
                                    NB8 fencedX60Qh_301 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_298.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_301);}}
                                ;
                                returnLabelX60Qh_302: ;}}
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_303 = (*destX60Qh_291).held_0;
                              {
                                if  (destX60Qh_303) {
                                  NB8 X60QxX60Qh_304 = arcDec_0_sysvq0asl((&(*destX60Qh_303).r_00));
                                  if  (X60QxX60Qh_304) {
                                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_303).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_303);}
                                  ;}
                                ;
                                returnLabelX60Qh_305: ;}}
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_306 = (*destX60Qh_291).shape_0;
                              {
                                if  ((!(sX60Qh_306.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_307 = IL64(0);
                                    XC2QXB4QlxX60Qh_308: ;
                                    NB8 fencedX60Qh_309 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_306.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_309);}}
                                ;
                                returnLabelX60Qh_310: ;}}
                            returnLabelX60Qh_292: ;}}
                        deallocFixed_0_sysvq0asl(destX60Qh_288);}
                      ;}
                    ;
                    returnLabelX60Qh_290: ;}}
                iX60Qh_284 = ((NI64)(iX60Qh_284 + IL64(1)));}
              if (!(iX60Qh_284 < X60Qx_230.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_285: ;
          NB8 fencedX60Qh_286;
          {
            {
              fencedX60Qh_286 = NIM_FALSE;
              returnLabelX60Qh_312: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_230.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_286);}}
      ;
      returnLabelX60Qh_287: ;}}
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 shapeRead_0_tap0nnptj1(Reading_0_tap0nnptj1 way_1, seq_0_Iotb7mc_alg6wab0a shape_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_23;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1((&result_23));
  result_23.fld_0 = IL64(0);
  switch (way_1.call_0){
    case IL64(9):
    case IL64(14):
    {
      {
        seq_0_Iotb7mc_alg6wab0a* X60Qlhs_61 = (&result_23.fld_1);
        eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_61));
        seq_0_Iotb7mc_alg6wab0a X60Qxc_26 = eQdup_1_Is27omc_alg6wab0a(way_1.ints_0);
        (*X60Qlhs_61) = X60Qxc_26;}}
    break;
    case IL64(10):
    {
      {
        seq_0_Iotb7mc_alg6wab0a* X60Qlhs_62 = (&result_23.fld_1);
        eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_62));
        seq_0_Iotb7mc_alg6wab0a X60Qxc_27 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
        (*X60Qlhs_62) = X60Qxc_27;
        openArray_0_Ij9i6zj_alg6wab0a X60Qx_231 = toOpenArray_1_I0f1kd4_ans73xenm((&way_1.ints_0));
        {
          NI64 X60Qii_248 = IL64(0);
          NI64 X60Qii_249 = len_6_I1j98r6_ans73xenm(X60Qx_231);
          if  (X60Qii_248 < X60Qii_249) {
            while  (NIM_TRUE) {
              {
                NI64* X60Qii_250 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_231, X60Qii_248);
                {
                  NI64 X60Qii_252 = len_3_I12oavy1_alg6wab0a(shape_2);
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_253 = axisIndex_0_shahzjeb5((*X60Qii_250), X60Qii_252);
                  if  (X60Qii_253.fld_0) {
                    result_23.fld_0 = X60Qii_253.fld_0;
                    return result_23;}
                  ;
                  NI64* X60Qii_254 = getQ_8_Ii9b88k_ans73xenm((&shape_2), X60Qii_253.fld_1);
                  add_0_I8fahwb_ask5c81m5((&result_23.fld_1), (*X60Qii_254));}
                X60Qii_248 = ((NI64)(X60Qii_248 + IL64(1)));}
              X60Qii_249 = len_6_I1j98r6_ans73xenm(X60Qx_231);
              if (!(X60Qii_248 < X60Qii_249)) break;}}
          ;
          X60Qii_251: ;}
        XC2QXB4Qlx_1: ;}}
    break;
    case IL64(11):
    {
      {
        NI64* X60Qx_235 = getQ_8_Ii9b88k_ans73xenm((&way_1.ints_0), IL64(0));
        NI64 X60Qx_236 = len_3_I12oavy1_alg6wab0a(shape_2);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 ax_0 = axisIndex_0_shahzjeb5((*X60Qx_235), X60Qx_236);
        if  (ax_0.fld_0) {
          result_23.fld_0 = ax_0.fld_0;
          return result_23;}
        ;
        NI64 first_0 = IL64(0);
        NI64 count_0 = IL64(0);
        NI64* X60Qx_237 = getQ_8_Ii9b88k_ans73xenm((&shape_2), ax_0.fld_1);
        NI64* X60Qx_238 = getQ_8_Ii9b88k_ans73xenm((&way_1.ints_0), IL64(1));
        NI64* X60Qx_239 = getQ_8_Ii9b88k_ans73xenm((&way_1.ints_0), IL64(2));
        NI64* X60Qx_240 = getQ_8_Ii9b88k_ans73xenm((&way_1.ints_0), IL64(3));
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = sliceRange_0_shahzjeb5((*X60Qx_237), (*X60Qx_238), (*X60Qx_239), (*X60Qx_240), (&first_0), (&count_0));
        if  (X60QcanRaise_0) {
          result_23.fld_0 = X60QcanRaise_0;
          return result_23;}
        ;
        seq_0_Iotb7mc_alg6wab0a* X60Qlhs_63 = (&result_23.fld_1);
        eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_63));
        seq_0_Iotb7mc_alg6wab0a X60Qxc_28 = eQdup_1_Is27omc_alg6wab0a(shape_2);
        (*X60Qlhs_63) = X60Qxc_28;
        putQ_8_Ijgx1q61_bufycwoyy1((&result_23.fld_1), ax_0.fld_1, count_0);}}
    break;
    case IL64(12):
    {
      {
        seq_0_Iotb7mc_alg6wab0a* X60Qlhs_64 = (&result_23.fld_1);
        eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_64));
        seq_0_Iotb7mc_alg6wab0a X60Qxc_29 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
        (*X60Qlhs_64) = X60Qxc_29;
        NI64 k_6 = IL64(0);
        openArray_0_Ij9i6zj_alg6wab0a X60Qx_241 = toOpenArray_1_I0f1kd4_ans73xenm((&shape_2));
        {
          NI64 X60Qii_255 = IL64(0);
          NI64 X60Qii_256 = len_6_I1j98r6_ans73xenm(X60Qx_241);
          if  (X60Qii_255 < X60Qii_256) {
            while  (NIM_TRUE) {
              {
                NI64* X60Qii_257 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_241, X60Qii_255);
                {
                  NI64* X60Qii_259 = getQ_8_Ii9b88k_ans73xenm((&way_1.ints_0), IL64(0));
                  if  ((!(k_6 == (*X60Qii_259)))) {
                    {
                      add_0_I8fahwb_ask5c81m5((&result_23.fld_1), (*X60Qii_257));}}
                  ;
                  k_6 = ((NI64)(k_6 + IL64(1)));}
                X60Qii_255 = ((NI64)(X60Qii_255 + IL64(1)));}
              X60Qii_256 = len_6_I1j98r6_ans73xenm(X60Qx_241);
              if (!(X60Qii_255 < X60Qii_256)) break;}}
          ;
          X60Qii_258: ;}
        XC2QXB4Qlx_3: ;}}
    break;
    case IL64(13):
    {
      {
        NI64 row_1 = IL64(0);
        NI64 column_0 = IL64(0);
        NI64* X60Qx_243 = getQ_8_Ii9b88k_ans73xenm((&way_1.ints_0), IL64(0));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60QcanRaise_1 = diagonalShape_0_shahzjeb5(shape_2, (*X60Qx_243), (&row_1), (&column_0));
        if  (X60QcanRaise_1.fld_0) {
          result_23.fld_0 = X60QcanRaise_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60QcanRaise_1);
          exc_0_sysvq0asl = X60QexitExc_54;
          return result_23;}
        ;
        seq_0_Iotb7mc_alg6wab0a* X60Qlhs_65 = (&result_23.fld_1);
        eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_65));
        (*X60Qlhs_65) = X60QcanRaise_1.fld_1;
        eQwasMoved_1_Ia0kll01_alg6wab0a((&X60QcanRaise_1.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60QcanRaise_1);}}
    break;
    default:
    {
      {
        seq_0_Iotb7mc_alg6wab0a* X60Qlhs_66 = (&result_23.fld_1);
        eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_66));
        seq_0_Iotb7mc_alg6wab0a X60Qxc_30 = eQdup_1_Is27omc_alg6wab0a(shape_2);
        (*X60Qlhs_66) = X60Qxc_30;}}
    break;}
  return result_23;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 now_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 result_24;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&result_24));
  result_24.fld_0 = IL64(0);
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* p_7 = eQdupQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(a_4.place_0);
  {
    NI64 X60Qx_245 = len_3_I1mb3a51_tap0nnptj1((*p_7).d_00.whole_0);
    if  ((!(IL64(0) < X60Qx_245))) {
      {
        goto X60QL_244;}}
    ;
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_246 = getQ_8_Ie91gah_tap0nnptj1((&(*p_7).d_00.whole_0), IL64(0));
      if  ((*p_7).d_00.seen_0 == (*(*X60Qx_246)).d_00.writes_0) {
        {
          goto X60QL_244;}}
      ;}
    DType_0_dtyez3dct1 dtype_6 = (*(*p_7).d_00.step_0).d_00.dtype_0;
    X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_247 = getQ_8_Ie91gah_tap0nnptj1((&(*p_7).d_00.whole_0), IL64(0));
    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_34 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*(*X60Qx_247)).d_00.step_0);
    seq_0_I59hxbx_tap0nnptj1 path_2 = eQdup_1_Icaol1g_tap0nnptj1((*p_7).d_00.path_0);
    openArray_0_Iuna4th_tap0nnptj1 X60Qx_248 = toOpenArray_1_Ibk6ed71_tap0nnptj1((&path_2));
    {
      NI64 X60Qii_260 = IL64(0);
      NI64 X60Qii_261 = len_6_Ipkqt5r1_tap0nnptj1(X60Qx_248);
      if  (X60Qii_260 < X60Qii_261) {
        while  (NIM_TRUE) {
          {
            Reading_0_tap0nnptj1* X60Qii_262 = getQ_11_Irl6lf5X60Qbody_0_tap0nnptj1(X60Qx_248, X60Qii_260);
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qii_264 = shapeRead_0_tap0nnptj1((*X60Qii_262), (*s_34).d_00.shape_0);
              if  (X60Qii_264.fld_0) {
                result_24.fld_0 = X60Qii_264.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qii_264);
                eQdestroy_1_I63v34k1_tap0nnptj1(path_2);
                eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_34);
                eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(p_7);
                exc_0_sysvq0asl = X60QexitExc_55;
                return result_24;}
              ;
              DType_0_dtyez3dct1 X60Qii_265;
              if  ((*X60Qii_262).call_0 == IL64(15)) {
                goto X60Qii_267;}
              ;
              X60Qii_266: ;
              if  ((!((*X60Qii_262).call_0 == IL64(16)))) {
                goto X60Qii_268;}
              ;
              X60Qii_267: ;
              {
                X60Qii_265 = dtype_6;}
              goto X60Qii_269;
              X60Qii_268: ;
              {
                X60Qii_265 = (*s_34).d_00.dtype_0;}
              X60Qii_269: ;
              X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qlhs_67 = newRead_0_tap0nnptj1(s_34, (*X60Qii_262), X60Qii_265, X60Qii_264.fld_1);
              eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_34);
              s_34 = X60Qlhs_67;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qii_264);}
            X60Qii_260 = ((NI64)(X60Qii_260 + IL64(1)));}
          X60Qii_261 = len_6_Ipkqt5r1_tap0nnptj1(X60Qx_248);
          if (!(X60Qii_260 < X60Qii_261)) break;}}
      ;
      X60Qii_263: ;}
    XC2QXB4Qlx_1: ;
    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qlhs_68 = (&(*p_7).d_00.step_0);
    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qlhs_69 = s_34;
    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_68));
    (*X60Qlhs_68) = X60Qlhs_69;
    X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_250 = getQ_8_Ie91gah_tap0nnptj1((&(*p_7).d_00.whole_0), IL64(0));
    (*p_7).d_00.seen_0 = (*(*X60Qx_250)).d_00.writes_0;
    eQdestroy_1_I63v34k1_tap0nnptj1(path_2);}
  X60QL_244: ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qlhs_70 = (&result_24.fld_1);
  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_70));
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_31 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*p_7).d_00.step_0);
  (*X60Qlhs_70) = X60Qxc_31;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(p_7);
  exc_0_sysvq0asl = X60QexitExc_56;
  return result_24;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_tap0nnptj1(TapeArray_0_tap0nnptj1 a_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_26;
  {
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_26)).fld_1));
      returnLabelX60Qh_314: ;}}
  result_26.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 s_35 = now_0_tap0nnptj1(a_5);
  if  (s_35.fld_0) {
    result_26.fld_0 = s_35.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_317 = s_35.fld_1;
          {
            if  (destX60Qh_317) {
              NB8 X60QxX60Qh_318 = arcDec_0_sysvq0asl((&(*destX60Qh_317).r_00));
              if  (X60QxX60Qh_318) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_320 = (&(*destX60Qh_317).d_00);
                  {
                    {
                      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_322 = (*destX60Qh_320).inputs_0;
                      {
                        if  ((!(sX60Qh_322.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_323 = IL64(0);
                            if  (iX60Qh_323 < sX60Qh_322.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_322.data_0[iX60Qh_323]);
                                  iX60Qh_323 = ((NI64)(iX60Qh_323 + IL64(1)));}
                                if (!(iX60Qh_323 < sX60Qh_322.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_324: ;
                            NB8 fencedX60Qh_325 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_322.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_325);}}
                        ;
                        returnLabelX60Qh_326: ;}}
                    {
                      seq_0_I59hxbx_tap0nnptj1 sX60Qh_327 = (*destX60Qh_320).path_0;
                      {
                        if  ((!(sX60Qh_327.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_328 = IL64(0);
                            if  (iX60Qh_328 < sX60Qh_327.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_327.data_0[iX60Qh_328]);
                                  iX60Qh_328 = ((NI64)(iX60Qh_328 + IL64(1)));}
                                if (!(iX60Qh_328 < sX60Qh_327.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_329: ;
                            NB8 fencedX60Qh_330 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_327.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_330);}}
                        ;
                        returnLabelX60Qh_331: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_332 = (*destX60Qh_320).ints_0;
                      {
                        if  ((!(sX60Qh_332.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_333 = IL64(0);
                            XC2QXB4QlxX60Qh_334: ;
                            NB8 fencedX60Qh_335 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_332.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_335);}}
                        ;
                        returnLabelX60Qh_336: ;}}
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_337 = (*destX60Qh_320).held_0;
                      {
                        if  (destX60Qh_337) {
                          NB8 X60QxX60Qh_338 = arcDec_0_sysvq0asl((&(*destX60Qh_337).r_00));
                          if  (X60QxX60Qh_338) {
                            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_337).d_00));
                            deallocFixed_0_sysvq0asl(destX60Qh_337);}
                          ;}
                        ;
                        returnLabelX60Qh_339: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_340 = (*destX60Qh_320).shape_0;
                      {
                        if  ((!(sX60Qh_340.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_341 = IL64(0);
                            XC2QXB4QlxX60Qh_342: ;
                            NB8 fencedX60Qh_343 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_340.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_343);}}
                        ;
                        returnLabelX60Qh_344: ;}}
                    returnLabelX60Qh_321: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_317);}
              ;}
            ;
            returnLabelX60Qh_319: ;}}
        returnLabelX60Qh_316: ;}}
    exc_0_sysvq0asl = X60QexitExc_57;
    return result_26;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = run_0_tap0nnptj1(s_35.fld_1);
  if  (X60QcanRaise_0) {
    result_26.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_347 = s_35.fld_1;
          {
            if  (destX60Qh_347) {
              NB8 X60QxX60Qh_348 = arcDec_0_sysvq0asl((&(*destX60Qh_347).r_00));
              if  (X60QxX60Qh_348) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_350 = (&(*destX60Qh_347).d_00);
                  {
                    {
                      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_352 = (*destX60Qh_350).inputs_0;
                      {
                        if  ((!(sX60Qh_352.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_353 = IL64(0);
                            if  (iX60Qh_353 < sX60Qh_352.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_352.data_0[iX60Qh_353]);
                                  iX60Qh_353 = ((NI64)(iX60Qh_353 + IL64(1)));}
                                if (!(iX60Qh_353 < sX60Qh_352.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_354: ;
                            NB8 fencedX60Qh_355 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_352.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_355);}}
                        ;
                        returnLabelX60Qh_356: ;}}
                    {
                      seq_0_I59hxbx_tap0nnptj1 sX60Qh_357 = (*destX60Qh_350).path_0;
                      {
                        if  ((!(sX60Qh_357.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_358 = IL64(0);
                            if  (iX60Qh_358 < sX60Qh_357.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_357.data_0[iX60Qh_358]);
                                  iX60Qh_358 = ((NI64)(iX60Qh_358 + IL64(1)));}
                                if (!(iX60Qh_358 < sX60Qh_357.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_359: ;
                            NB8 fencedX60Qh_360 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_357.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_360);}}
                        ;
                        returnLabelX60Qh_361: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_362 = (*destX60Qh_350).ints_0;
                      {
                        if  ((!(sX60Qh_362.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_363 = IL64(0);
                            XC2QXB4QlxX60Qh_364: ;
                            NB8 fencedX60Qh_365 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_362.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_365);}}
                        ;
                        returnLabelX60Qh_366: ;}}
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_367 = (*destX60Qh_350).held_0;
                      {
                        if  (destX60Qh_367) {
                          NB8 X60QxX60Qh_368 = arcDec_0_sysvq0asl((&(*destX60Qh_367).r_00));
                          if  (X60QxX60Qh_368) {
                            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_367).d_00));
                            deallocFixed_0_sysvq0asl(destX60Qh_367);}
                          ;}
                        ;
                        returnLabelX60Qh_369: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_370 = (*destX60Qh_350).shape_0;
                      {
                        if  ((!(sX60Qh_370.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_371 = IL64(0);
                            XC2QXB4QlxX60Qh_372: ;
                            NB8 fencedX60Qh_373 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_370.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_373);}}
                        ;
                        returnLabelX60Qh_374: ;}}
                    returnLabelX60Qh_351: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_347);}
              ;}
            ;
            returnLabelX60Qh_349: ;}}
        returnLabelX60Qh_346: ;}}
    exc_0_sysvq0asl = X60QexitExc_58;
    return result_26;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_1 = values_1_cpuy20tdr1((*s_35.fld_1).d_00.held_0);
  if  (X60QcanRaise_1.fld_0) {
    result_26.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_1)).fld_1));
        returnLabelX60Qh_376: ;}}
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_379 = s_35.fld_1;
          {
            if  (destX60Qh_379) {
              NB8 X60QxX60Qh_380 = arcDec_0_sysvq0asl((&(*destX60Qh_379).r_00));
              if  (X60QxX60Qh_380) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_382 = (&(*destX60Qh_379).d_00);
                  {
                    {
                      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_384 = (*destX60Qh_382).inputs_0;
                      {
                        if  ((!(sX60Qh_384.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_385 = IL64(0);
                            if  (iX60Qh_385 < sX60Qh_384.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_384.data_0[iX60Qh_385]);
                                  iX60Qh_385 = ((NI64)(iX60Qh_385 + IL64(1)));}
                                if (!(iX60Qh_385 < sX60Qh_384.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_386: ;
                            NB8 fencedX60Qh_387 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_384.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_387);}}
                        ;
                        returnLabelX60Qh_388: ;}}
                    {
                      seq_0_I59hxbx_tap0nnptj1 sX60Qh_389 = (*destX60Qh_382).path_0;
                      {
                        if  ((!(sX60Qh_389.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_390 = IL64(0);
                            if  (iX60Qh_390 < sX60Qh_389.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_389.data_0[iX60Qh_390]);
                                  iX60Qh_390 = ((NI64)(iX60Qh_390 + IL64(1)));}
                                if (!(iX60Qh_390 < sX60Qh_389.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_391: ;
                            NB8 fencedX60Qh_392 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_389.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_392);}}
                        ;
                        returnLabelX60Qh_393: ;}}
                    eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_382).ints_0);
                    eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_382).held_0);
                    eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_382).shape_0);
                    returnLabelX60Qh_383: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_379);}
              ;}
            ;
            returnLabelX60Qh_381: ;}}
        returnLabelX60Qh_378: ;}}
    exc_0_sysvq0asl = X60QexitExc_59;
    return result_26;}
  ;
  Values_0_val65rcmq1* X60Qlhs_71 = (&result_26.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_71)));
  (*X60Qlhs_71) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_1)).fld_1));
      returnLabelX60Qh_395: ;}}
  {
    {
      eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_35.fld_1);
      returnLabelX60Qh_397: ;}}
  exc_0_sysvq0asl = X60QexitExc_60;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 recorded_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* step_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_27;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&result_27));
  result_27.fld_0 = IL64(0);
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_251 = whole_0_tap0nnptj1(step_1);
  TapeArray_0_tap0nnptj1* X60Qlhs_72 = (&result_27.fld_1);
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_73 = X60Qx_251;
  eQwasmovedQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_251));
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_72));
  (*X60Qlhs_72) = (TapeArray_0_tap0nnptj1){
    .place_0 = X60Qtmp_73}
  ;
  if  (((NI64)IL64(1000)) <= (*step_1).d_00.depth_0) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = run_0_tap0nnptj1(step_1);
      if  (X60QcanRaise_0) {
        result_27.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_251);
        exc_0_sysvq0asl = X60QexitExc_61;
        return result_27;}
      ;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_251);
  exc_0_sysvq0asl = X60QexitExc_62;
  return result_27;}
seq_0_Iotb7mc_alg6wab0a stridesOf_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_28;
  {
    {
      (*(&result_28)).len_0 = IL64(0);
      (*(&result_28)).data_0 = NIM_NIL;
      returnLabelX60Qh_399: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_252;
  {
    {
      (*(&X60Qx_252)).len_0 = IL64(0);
      (*(&X60Qx_252)).data_0 = NIM_NIL;
      returnLabelX60Qh_401: ;}}
  NI64 X60Qx_253;
  {
    {
      X60Qx_253 = (*a_6.place_0).d_00.whole_0.len_0;
      returnLabelX60Qh_404: ;}}
  if  (IL64(0) < X60Qx_253) {
    {
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_405 = (*a_6.place_0).d_00.strides_0;
        {
          NI64 X60QxX60Qh_407;
          {
            {
              X60QxX60Qh_407 = aX60Qh_405.len_0;
              returnLabelX60Qh_413: ;}}
          {
            {
              if  (X60QxX60Qh_407 == IL64(0)) {
                X60Qx_252 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_407, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_416;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_422;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_407, sizeof(NI64), &X60QconstRefTempX60Qh_422);
                    memSizeX60Qh_416 = X60QconstRefTempX60Qh_422;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_424;}
                    ;
                    XC2QXB4QczX60Qh_423: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_407))) {
                      goto XC2QXB4QceX60Qh_425;}
                    ;
                    XC2QXB4QctX60Qh_424: ;
                    {
                      memSizeX60Qh_416 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_425: ;
                    returnLabelX60Qh_426: ;}}
                void* X60QxX60Qh_417 = alloc_1_sysvq0asl(memSizeX60Qh_416);
                X60Qx_252 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_407, .data_0 = ((NI64*)X60QxX60Qh_417)}
                ;
                if  ((!(X60Qx_252.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_418 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_252.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_416);}
                ;}
              ;
              returnLabelX60Qh_419: ;}}
          NI64 iX60Qh_408 = IL64(0);
          if  (iX60Qh_408 < X60Qx_252.len_0) {
            while  (NIM_TRUE) {
              X60Qx_252.data_0[iX60Qh_408] = aX60Qh_405.data_0[iX60Qh_408];
              iX60Qh_408 = ((NI64)(iX60Qh_408 + IL64(1)));
              if (!(iX60Qh_408 < X60Qx_252.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_409: ;
          returnLabelX60Qh_410: ;}}}}
  else {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_254;
      {
        {
          {
            {
              (*(&X60Qx_254)).len_0 = IL64(0);
              (*(&X60Qx_254)).data_0 = NIM_NIL;
              returnLabelX60Qh_431: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_432 = (*(*a_6.place_0).d_00.step_0).d_00.shape_0;
            {
              NI64 X60QxX60Qh_434;
              {
                {
                  X60QxX60Qh_434 = aX60Qh_432.len_0;
                  returnLabelX60Qh_440: ;}}
              {
                {
                  if  (X60QxX60Qh_434 == IL64(0)) {
                    X60Qx_254 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_434, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_443;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_449;
                        LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_434, sizeof(NI64), &X60QconstRefTempX60Qh_449);
                        memSizeX60Qh_443 = X60QconstRefTempX60Qh_449;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_451;}
                        ;
                        XC2QXB4QczX60Qh_450: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_434))) {
                          goto XC2QXB4QceX60Qh_452;}
                        ;
                        XC2QXB4QctX60Qh_451: ;
                        {
                          memSizeX60Qh_443 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_452: ;
                        returnLabelX60Qh_453: ;}}
                    void* X60QxX60Qh_444 = alloc_1_sysvq0asl(memSizeX60Qh_443);
                    X60Qx_254 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_434, .data_0 = ((NI64*)X60QxX60Qh_444)}
                    ;
                    if  ((!(X60Qx_254.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_445 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60Qx_254.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_443);}
                    ;}
                  ;
                  returnLabelX60Qh_446: ;}}
              NI64 iX60Qh_435 = IL64(0);
              if  (iX60Qh_435 < X60Qx_254.len_0) {
                while  (NIM_TRUE) {
                  X60Qx_254.data_0[iX60Qh_435] = aX60Qh_432.data_0[iX60Qh_435];
                  iX60Qh_435 = ((NI64)(iX60Qh_435 + IL64(1)));
                  if (!(iX60Qh_435 < X60Qx_254.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_436: ;
              returnLabelX60Qh_437: ;}}
          returnLabelX60Qh_429: ;}}
      seq_0_Iotb7mc_alg6wab0a X60Qx_255 = rowStrides_0_shahzjeb5(X60Qx_254);
      X60Qx_252 = X60Qx_255;
      {
        {
          if  ((!(X60Qx_254.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_455 = IL64(0);
              XC2QXB4QlxX60Qh_456: ;
              NB8 fencedX60Qh_457;
              {
                {
                  fencedX60Qh_457 = NIM_FALSE;
                  returnLabelX60Qh_460: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_254.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_457);}}
          ;
          returnLabelX60Qh_458: ;}}}}
  ;
  result_28 = X60Qx_252;
  return result_28;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 partOf_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_7, Reading_0_tap0nnptj1 way_2, DType_0_dtyez3dct1 dtype_2, seq_0_Iotb7mc_alg6wab0a shape_3, seq_0_Iotb7mc_alg6wab0a strides_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_29;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&result_29));
  result_29.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qx_256 = now_0_tap0nnptj1(a_7);
  if  (X60Qx_256.fld_0) {
    result_29.fld_0 = X60Qx_256.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_256);
    exc_0_sysvq0asl = X60QexitExc_63;
    return result_29;}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_257 = newRead_0_tap0nnptj1(X60Qx_256.fld_1, way_2, dtype_2, shape_3);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_0 = recorded_0_tap0nnptj1(X60Qx_257);
  if  (X60QcanRaise_0.fld_0) {
    result_29.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_0);
    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_257);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_256);
    exc_0_sysvq0asl = X60QexitExc_64;
    return result_29;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_74 = (&result_29.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_74));
  (*X60Qlhs_74) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_258;
  eQwasmovedQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_258));
  NI64 X60Qx_259 = len_3_I1mb3a51_tap0nnptj1((*a_7.place_0).d_00.whole_0);
  if  (IL64(0) < X60Qx_259) {
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_260 = getQ_8_Ie91gah_tap0nnptj1((&(*a_7.place_0).d_00.whole_0), IL64(0));
      X60Qx_258 = eQdupQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qx_260));}}
  else {
    {
      X60Qx_258 = eQdupQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(a_7.place_0);}}
  ;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* whole_1 = X60Qx_258;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_32 = eQdupQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(whole_1);
  seq_0_Iztfini_tap0nnptj1 X60Qx_261 = atQ_0_Ihs49gw_tap0nnptj1((X60Qt_0_IAarrayArefSX50laceX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1){
    .a = {
      X60Qxc_32}}
  );
  seq_0_Iztfini_tap0nnptj1* X60Qlhs_75 = (&(*result_29.fld_1.place_0).d_00.whole_0);
  seq_0_Iztfini_tap0nnptj1 X60Qlhs_76 = X60Qx_261;
  eQdestroy_1_I38476m1_tap0nnptj1((*X60Qlhs_75));
  (*X60Qlhs_75) = X60Qlhs_76;
  seq_0_I59hxbx_tap0nnptj1* X60Qlhs_77 = (&(*result_29.fld_1.place_0).d_00.path_0);
  seq_0_I59hxbx_tap0nnptj1 X60Qlhs_78 = (*result_29.fld_1.place_0).d_00.path_0;
  seq_0_I59hxbx_tap0nnptj1 X60Qxc_33 = eQdup_1_Icaol1g_tap0nnptj1((*a_7.place_0).d_00.path_0);
  (*X60Qlhs_77) = X60Qxc_33;
  eQdestroy_1_I63v34k1_tap0nnptj1(X60Qlhs_78);
  Reading_0_tap0nnptj1 X60Qxc_34 = eQdupQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(way_2);
  add_0_Iyputdf1_tap0nnptj1((&(*result_29.fld_1.place_0).d_00.path_0), X60Qxc_34);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_79 = (&(*result_29.fld_1.place_0).d_00.strides_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_80 = (*result_29.fld_1.place_0).d_00.strides_0;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_35 = eQdup_1_Is27omc_alg6wab0a(strides_0);
  (*X60Qlhs_79) = X60Qxc_35;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qlhs_80);
  NB8 X60Qx_262;
  if  ((*a_7.place_0).d_00.stretched_0) {
    {
      X60Qx_262 = NIM_TRUE;}}
  else {
    {
      X60Qx_262 = (way_2.call_0 == IL64(14));}}
  ;
  (*result_29.fld_1.place_0).d_00.stretched_0 = X60Qx_262;
  (*result_29.fld_1.place_0).d_00.seen_0 = (*whole_1).d_00.writes_0;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(whole_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_0);
  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_257);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_256);
  exc_0_sysvq0asl = X60QexitExc_65;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 unary_0_tap0nnptj1(UnaryOp_0_opsouyxpu op_0, TapeArray_0_tap0nnptj1 a_8){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_30;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_463 = (&(*(&result_30)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_465 = (&(*destX60Qh_463).place_0);
            {
              (*destX60Qh_465) = NIM_NIL;
              returnLabelX60Qh_466: ;}}
          returnLabelX60Qh_464: ;}}
      returnLabelX60Qh_462: ;}}
  result_30.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_263;
  {
    {
      X60Qx_263 = (*(*a_8.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_469: ;}}
  NB8 X60Qx_264 = supports_0_opsouyxpu(op_0, X60Qx_263);
  if  ((!X60Qx_264)) {
    {
      string_0_sysvq0asl X60Qx_265 = name_0_opsouyxpu(op_0);
      DType_0_dtyez3dct1 X60Qx_266;
      {
        {
          X60Qx_266 = (*(*a_8.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_472: ;}}
      string_0_sysvq0asl X60Qx_267 = refusal_0_opsouyxpu(X60Qx_265, X60Qx_266);
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_267);
      if  (X60QcanRaise_0) {
        result_30.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_267);
        nimStrDestroy(X60Qx_265);
        exc_0_sysvq0asl = X60QexitExc_66;
        return result_30;}
      ;
      nimStrDestroy(X60Qx_267);
      nimStrDestroy(X60Qx_265);}}
  ;
  if  (op_0 == IL64(35)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(op_0 == IL64(36)))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    Call_0_tap0nnptj1 X60Qx_268;
    if  (op_0 == IL64(35)) {
      {
        X60Qx_268 = IL64(15);}}
    else {
      {
        X60Qx_268 = IL64(16);}}
    ;
    seq_0_Iotb7mc_alg6wab0a X60Qx_269;
    {
      {
        X60Qx_269 = (seq_0_Iotb7mc_alg6wab0a){
          .len_0 = IL64(0), .data_0 = NIM_NIL}
        ;
        returnLabelX60Qh_478: ;}}
    seq_0_Iotb7mc_alg6wab0a X60Qtmp_81 = X60Qx_269;
    {
      {
        (*(&X60Qx_269)).len_0 = IL64(0);
        (*(&X60Qx_269)).data_0 = NIM_NIL;
        returnLabelX60Qh_487: ;}}
    Reading_0_tap0nnptj1 way_6 = (Reading_0_tap0nnptj1){
      .call_0 = X60Qx_268, .ints_0 = X60Qtmp_81}
    ;
    DType_0_dtyez3dct1 X60Qx_270;
    {
      {
        X60Qx_270 = (*(*a_8.place_0).d_00.step_0).d_00.dtype_0;
        returnLabelX60Qh_490: ;}}
    DType_0_dtyez3dct1 X60Qx_271 = resultDType_1_opsouyxpu(op_0, X60Qx_270);
    seq_0_Iotb7mc_alg6wab0a X60Qx_272;
    {
      {
        {
          {
            (*(&X60Qx_272)).len_0 = IL64(0);
            (*(&X60Qx_272)).data_0 = NIM_NIL;
            returnLabelX60Qh_495: ;}}
        {
          seq_0_Iotb7mc_alg6wab0a aX60Qh_496 = (*(*a_8.place_0).d_00.step_0).d_00.shape_0;
          {
            NI64 X60QxX60Qh_498;
            {
              {
                X60QxX60Qh_498 = aX60Qh_496.len_0;
                returnLabelX60Qh_504: ;}}
            {
              {
                if  (X60QxX60Qh_498 == IL64(0)) {
                  X60Qx_272 = (seq_0_Iotb7mc_alg6wab0a){
                    .len_0 = X60QxX60Qh_498, .data_0 = NIM_NIL}
                  ;}
                else {
                  NI64 memSizeX60Qh_507;
                  {
                    {
                      NI64 X60QconstRefTempX60Qh_513;
                      LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_498, sizeof(NI64), &X60QconstRefTempX60Qh_513);
                      memSizeX60Qh_507 = X60QconstRefTempX60Qh_513;
                      if  (LENGC_OVF_) {
                        goto XC2QXB4QctX60Qh_515;}
                      ;
                      XC2QXB4QczX60Qh_514: ;
                      if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_498))) {
                        goto XC2QXB4QceX60Qh_516;}
                      ;
                      XC2QXB4QctX60Qh_515: ;
                      {
                        memSizeX60Qh_507 = ((NI64)IL64(9223372036854775807));}
                      XC2QXB4QceX60Qh_516: ;
                      returnLabelX60Qh_517: ;}}
                  void* X60QxX60Qh_508 = alloc_1_sysvq0asl(memSizeX60Qh_507);
                  X60Qx_272 = (seq_0_Iotb7mc_alg6wab0a){
                    .len_0 = X60QxX60Qh_498, .data_0 = ((NI64*)X60QxX60Qh_508)}
                  ;
                  if  ((!(X60Qx_272.data_0 == NIM_NIL))) {
                    string_0_sysvq0asl X60QxX60Qh_509 = (string_0_sysvq0asl){
                      .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                    ;}
                  else {
                    X60Qx_272.len_0 = IL64(0);
                    oomHandler_0_sysvq0asl(memSizeX60Qh_507);}
                  ;}
                ;
                returnLabelX60Qh_510: ;}}
            NI64 iX60Qh_499 = IL64(0);
            if  (iX60Qh_499 < X60Qx_272.len_0) {
              while  (NIM_TRUE) {
                X60Qx_272.data_0[iX60Qh_499] = aX60Qh_496.data_0[iX60Qh_499];
                iX60Qh_499 = ((NI64)(iX60Qh_499 + IL64(1)));
                if (!(iX60Qh_499 < X60Qx_272.len_0)) break;}}
            ;
            XC2QXB4QlxX60Qh_500: ;
            returnLabelX60Qh_501: ;}}
        returnLabelX60Qh_493: ;}}
    seq_0_Iotb7mc_alg6wab0a X60Qx_273;
    {
      {
        {
          {
            (*(&X60Qx_273)).len_0 = IL64(0);
            (*(&X60Qx_273)).data_0 = NIM_NIL;
            returnLabelX60Qh_526: ;}}
        seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_520;
        {
          {
            (*(&X60QxX60Qh_520)).len_0 = IL64(0);
            (*(&X60QxX60Qh_520)).data_0 = NIM_NIL;
            returnLabelX60Qh_528: ;}}
        NI64 X60QxX60Qh_521;
        {
          {
            X60QxX60Qh_521 = (*a_8.place_0).d_00.whole_0.len_0;
            returnLabelX60Qh_531: ;}}
        if  (IL64(0) < X60QxX60Qh_521) {
          {
            {
              seq_0_Iotb7mc_alg6wab0a aX60Qh_532 = (*a_8.place_0).d_00.strides_0;
              {
                NI64 X60QxX60Qh_534;
                {
                  {
                    X60QxX60Qh_534 = aX60Qh_532.len_0;
                    returnLabelX60Qh_540: ;}}
                {
                  {
                    if  (X60QxX60Qh_534 == IL64(0)) {
                      X60QxX60Qh_520 = (seq_0_Iotb7mc_alg6wab0a){
                        .len_0 = X60QxX60Qh_534, .data_0 = NIM_NIL}
                      ;}
                    else {
                      NI64 memSizeX60Qh_543;
                      {
                        {
                          NI64 X60QconstRefTempX60Qh_549;
                          LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_534, sizeof(NI64), &X60QconstRefTempX60Qh_549);
                          memSizeX60Qh_543 = X60QconstRefTempX60Qh_549;
                          if  (LENGC_OVF_) {
                            goto XC2QXB4QctX60Qh_551;}
                          ;
                          XC2QXB4QczX60Qh_550: ;
                          if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_534))) {
                            goto XC2QXB4QceX60Qh_552;}
                          ;
                          XC2QXB4QctX60Qh_551: ;
                          {
                            memSizeX60Qh_543 = ((NI64)IL64(9223372036854775807));}
                          XC2QXB4QceX60Qh_552: ;
                          returnLabelX60Qh_553: ;}}
                      void* X60QxX60Qh_544 = alloc_1_sysvq0asl(memSizeX60Qh_543);
                      X60QxX60Qh_520 = (seq_0_Iotb7mc_alg6wab0a){
                        .len_0 = X60QxX60Qh_534, .data_0 = ((NI64*)X60QxX60Qh_544)}
                      ;
                      if  ((!(X60QxX60Qh_520.data_0 == NIM_NIL))) {
                        string_0_sysvq0asl X60QxX60Qh_545 = (string_0_sysvq0asl){
                          .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                        ;}
                      else {
                        X60QxX60Qh_520.len_0 = IL64(0);
                        oomHandler_0_sysvq0asl(memSizeX60Qh_543);}
                      ;}
                    ;
                    returnLabelX60Qh_546: ;}}
                NI64 iX60Qh_535 = IL64(0);
                if  (iX60Qh_535 < X60QxX60Qh_520.len_0) {
                  while  (NIM_TRUE) {
                    X60QxX60Qh_520.data_0[iX60Qh_535] = aX60Qh_532.data_0[iX60Qh_535];
                    iX60Qh_535 = ((NI64)(iX60Qh_535 + IL64(1)));
                    if (!(iX60Qh_535 < X60QxX60Qh_520.len_0)) break;}}
                ;
                XC2QXB4QlxX60Qh_536: ;
                returnLabelX60Qh_537: ;}}}}
        else {
          {
            seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_522;
            {
              {
                eQwasMoved_1_Ia0kll01_alg6wab0a((&X60QxX60Qh_522));
                X60QxX60Qh_522 = eQdup_1_Is27omc_alg6wab0a((*(*a_8.place_0).d_00.step_0).d_00.shape_0);
                returnLabelX60Qh_556: ;}}
            seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_523 = rowStrides_0_shahzjeb5(X60QxX60Qh_522);
            X60QxX60Qh_520 = X60QxX60Qh_523;
            eQdestroy_1_Iez2nr5_alg6wab0a(X60QxX60Qh_522);}}
        ;
        X60Qx_273 = X60QxX60Qh_520;
        returnLabelX60Qh_524: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60Qx_274 = partOf_0_tap0nnptj1(a_8, way_6, X60Qx_271, X60Qx_272, X60Qx_273);
    if  (X60Qx_274.fld_0) {
      result_30.fld_0 = X60Qx_274.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_274);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_273);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_272);
      eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(way_6);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_269);
      exc_0_sysvq0asl = X60QexitExc_67;
      return result_30;}
    ;
    TapeArray_0_tap0nnptj1 X60Qtmp_82 = X60Qx_274.fld_1;
    eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_274.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(result_30);
    result_30 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1){
      .fld_0 = IL64(0), .fld_1 = X60Qtmp_82}
    ;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_274);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_273);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_272);
    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(way_6);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_269);
    exc_0_sysvq0asl = X60QexitExc_68;
    return result_30;}
  XC2QXB4Qce_2: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qx_275 = now_0_tap0nnptj1(a_8);
  if  (X60Qx_275.fld_0) {
    result_30.fld_0 = X60Qx_275.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_275);
    exc_0_sysvq0asl = X60QexitExc_69;
    return result_30;}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_83 = X60Qx_275.fld_1;
  eQwasmovedQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_275.fld_1));
  seq_0_Iyggxd91_tap0nnptj1 X60Qx_276 = atQ_0_Iuf2dnu_tap0nnptj1((X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1){
    .a = {
      X60Qtmp_83}}
  );
  DType_0_dtyez3dct1 X60Qx_277 = dtype_0_tap0nnptj1(a_8);
  DType_0_dtyez3dct1 X60Qx_278 = resultDType_1_opsouyxpu(op_0, X60Qx_277);
  seq_0_Iotb7mc_alg6wab0a X60Qx_279 = shape_0_tap0nnptj1(a_8);
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_37 = newStep_0_tap0nnptj1(IL64(1), X60Qx_276, X60Qx_278, X60Qx_279);
  (*s_37).d_00.unaryOp_0 = op_0;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_1 = recorded_0_tap0nnptj1(s_37);
  if  (X60QcanRaise_1.fld_0) {
    result_30.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_37);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_279);
    eQdestroy_1_Isq5cku_tap0nnptj1(X60Qx_276);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_275);
    exc_0_sysvq0asl = X60QexitExc_70;
    return result_30;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_84 = (&result_30.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_84));
  (*X60Qlhs_84) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_37);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_279);
  eQdestroy_1_Isq5cku_tap0nnptj1(X60Qx_276);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_275);
  exc_0_sysvq0asl = X60QexitExc_71;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 binary_0_tap0nnptj1(BinaryOp_0_opsouyxpu op_1, TapeArray_0_tap0nnptj1 a_9, TapeArray_0_tap0nnptj1 b_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_31;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_559 = (&(*(&result_31)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_561 = (&(*destX60Qh_559).place_0);
            {
              (*destX60Qh_561) = NIM_NIL;
              returnLabelX60Qh_562: ;}}
          returnLabelX60Qh_560: ;}}
      returnLabelX60Qh_558: ;}}
  result_31.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_280;
  {
    {
      X60Qx_280 = (*(*a_9.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_565: ;}}
  DType_0_dtyez3dct1 X60Qx_281;
  {
    {
      X60Qx_281 = (*(*b_0.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_568: ;}}
  if  ((!(X60Qx_280 == X60Qx_281))) {
    {
      string_0_sysvq0asl X60Qdc_2 = name_1_opsouyxpu(op_1);
      DType_0_dtyez3dct1 X60Qx_282;
      {
        {
          X60Qx_282 = (*(*a_9.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_571: ;}}
      string_0_sysvq0asl X60Qdc_3 = name_0_dtyez3dct1(X60Qx_282);
      DType_0_dtyez3dct1 X60Qx_283;
      {
        {
          X60Qx_283 = (*(*b_0.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_574: ;}}
      string_0_sysvq0asl X60Qdc_4 = name_0_dtyez3dct1(X60Qx_283);
      NI64 X60Qx_284 = len_4_sysvq0asl(X60Qdc_2);
      NI64 X60Qx_285 = len_4_sysvq0asl(X60Qdc_3);
      NI64 X60Qx_286 = len_4_sysvq0asl(X60Qdc_4);
      string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_284 + X60Qx_285)) + X60Qx_286)) + IL64(27))));
      add_2_sysvq0asl((&X60Qdc_5), X60Qdc_2);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_5), X60Qdc_3);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 8462097074047361278ull, .more_0 = (&strlit_0_I2863024547475521576_cpuy20tdr1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_5);
      if  (X60QcanRaise_0) {
        result_31.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_5);
        nimStrDestroy(X60Qdc_4);
        nimStrDestroy(X60Qdc_3);
        nimStrDestroy(X60Qdc_2);
        exc_0_sysvq0asl = X60QexitExc_72;
        return result_31;}
      ;
      nimStrDestroy(X60Qdc_5);
      nimStrDestroy(X60Qdc_4);
      nimStrDestroy(X60Qdc_3);
      nimStrDestroy(X60Qdc_2);}}
  ;
  DType_0_dtyez3dct1 X60Qx_287;
  {
    {
      X60Qx_287 = (*(*a_9.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_577: ;}}
  NB8 X60Qx_288 = supports_1_opsouyxpu(op_1, X60Qx_287);
  if  ((!X60Qx_288)) {
    {
      string_0_sysvq0asl X60Qx_289 = name_1_opsouyxpu(op_1);
      DType_0_dtyez3dct1 X60Qx_290;
      {
        {
          X60Qx_290 = (*(*a_9.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_580: ;}}
      string_0_sysvq0asl X60Qx_291 = refusal_0_opsouyxpu(X60Qx_289, X60Qx_290);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_291);
      if  (X60QcanRaise_1) {
        result_31.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_291);
        nimStrDestroy(X60Qx_289);
        exc_0_sysvq0asl = X60QexitExc_73;
        return result_31;}
      ;
      nimStrDestroy(X60Qx_291);
      nimStrDestroy(X60Qx_289);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qx_292 = now_0_tap0nnptj1(a_9);
  if  (X60Qx_292.fld_0) {
    result_31.fld_0 = X60Qx_292.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_583 = X60Qx_292.fld_1;
          {
            if  (destX60Qh_583) {
              NB8 X60QxX60Qh_584 = arcDec_0_sysvq0asl((&(*destX60Qh_583).r_00));
              if  (X60QxX60Qh_584) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_586 = (&(*destX60Qh_583).d_00);
                  {
                    {
                      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_588 = (*destX60Qh_586).inputs_0;
                      {
                        if  ((!(sX60Qh_588.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_589 = IL64(0);
                            if  (iX60Qh_589 < sX60Qh_588.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_588.data_0[iX60Qh_589]);
                                  iX60Qh_589 = ((NI64)(iX60Qh_589 + IL64(1)));}
                                if (!(iX60Qh_589 < sX60Qh_588.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_590: ;
                            NB8 fencedX60Qh_591 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_588.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_591);}}
                        ;
                        returnLabelX60Qh_592: ;}}
                    {
                      seq_0_I59hxbx_tap0nnptj1 sX60Qh_593 = (*destX60Qh_586).path_0;
                      {
                        if  ((!(sX60Qh_593.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_594 = IL64(0);
                            if  (iX60Qh_594 < sX60Qh_593.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_593.data_0[iX60Qh_594]);
                                  iX60Qh_594 = ((NI64)(iX60Qh_594 + IL64(1)));}
                                if (!(iX60Qh_594 < sX60Qh_593.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_595: ;
                            NB8 fencedX60Qh_596 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_593.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_596);}}
                        ;
                        returnLabelX60Qh_597: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_598 = (*destX60Qh_586).ints_0;
                      {
                        if  ((!(sX60Qh_598.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_599 = IL64(0);
                            XC2QXB4QlxX60Qh_600: ;
                            NB8 fencedX60Qh_601 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_598.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_601);}}
                        ;
                        returnLabelX60Qh_602: ;}}
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_603 = (*destX60Qh_586).held_0;
                      {
                        if  (destX60Qh_603) {
                          NB8 X60QxX60Qh_604 = arcDec_0_sysvq0asl((&(*destX60Qh_603).r_00));
                          if  (X60QxX60Qh_604) {
                            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_603).d_00));
                            deallocFixed_0_sysvq0asl(destX60Qh_603);}
                          ;}
                        ;
                        returnLabelX60Qh_605: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_606 = (*destX60Qh_586).shape_0;
                      {
                        if  ((!(sX60Qh_606.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_607 = IL64(0);
                            XC2QXB4QlxX60Qh_608: ;
                            NB8 fencedX60Qh_609 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_606.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_609);}}
                        ;
                        returnLabelX60Qh_610: ;}}
                    returnLabelX60Qh_587: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_583);}
              ;}
            ;
            returnLabelX60Qh_585: ;}}
        returnLabelX60Qh_582: ;}}
    exc_0_sysvq0asl = X60QexitExc_74;
    return result_31;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qx_293 = now_0_tap0nnptj1(b_0);
  if  (X60Qx_293.fld_0) {
    result_31.fld_0 = X60Qx_293.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_613 = X60Qx_293.fld_1;
          {
            if  (destX60Qh_613) {
              NB8 X60QxX60Qh_614 = arcDec_0_sysvq0asl((&(*destX60Qh_613).r_00));
              if  (X60QxX60Qh_614) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_616 = (&(*destX60Qh_613).d_00);
                  {
                    {
                      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_618 = (*destX60Qh_616).inputs_0;
                      {
                        if  ((!(sX60Qh_618.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_619 = IL64(0);
                            if  (iX60Qh_619 < sX60Qh_618.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_618.data_0[iX60Qh_619]);
                                  iX60Qh_619 = ((NI64)(iX60Qh_619 + IL64(1)));}
                                if (!(iX60Qh_619 < sX60Qh_618.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_620: ;
                            NB8 fencedX60Qh_621 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_618.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_621);}}
                        ;
                        returnLabelX60Qh_622: ;}}
                    {
                      seq_0_I59hxbx_tap0nnptj1 sX60Qh_623 = (*destX60Qh_616).path_0;
                      {
                        if  ((!(sX60Qh_623.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_624 = IL64(0);
                            if  (iX60Qh_624 < sX60Qh_623.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_623.data_0[iX60Qh_624]);
                                  iX60Qh_624 = ((NI64)(iX60Qh_624 + IL64(1)));}
                                if (!(iX60Qh_624 < sX60Qh_623.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_625: ;
                            NB8 fencedX60Qh_626 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_623.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_626);}}
                        ;
                        returnLabelX60Qh_627: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_628 = (*destX60Qh_616).ints_0;
                      {
                        if  ((!(sX60Qh_628.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_629 = IL64(0);
                            XC2QXB4QlxX60Qh_630: ;
                            NB8 fencedX60Qh_631 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_628.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_631);}}
                        ;
                        returnLabelX60Qh_632: ;}}
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_633 = (*destX60Qh_616).held_0;
                      {
                        if  (destX60Qh_633) {
                          NB8 X60QxX60Qh_634 = arcDec_0_sysvq0asl((&(*destX60Qh_633).r_00));
                          if  (X60QxX60Qh_634) {
                            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_633).d_00));
                            deallocFixed_0_sysvq0asl(destX60Qh_633);}
                          ;}
                        ;
                        returnLabelX60Qh_635: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_636 = (*destX60Qh_616).shape_0;
                      {
                        if  ((!(sX60Qh_636.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_637 = IL64(0);
                            XC2QXB4QlxX60Qh_638: ;
                            NB8 fencedX60Qh_639 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_636.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_639);}}
                        ;
                        returnLabelX60Qh_640: ;}}
                    returnLabelX60Qh_617: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_613);}
              ;}
            ;
            returnLabelX60Qh_615: ;}}
        returnLabelX60Qh_612: ;}}
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_643 = X60Qx_292.fld_1;
          {
            if  (destX60Qh_643) {
              NB8 X60QxX60Qh_644 = arcDec_0_sysvq0asl((&(*destX60Qh_643).r_00));
              if  (X60QxX60Qh_644) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_646 = (&(*destX60Qh_643).d_00);
                  {
                    eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_646).inputs_0);
                    eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_646).path_0);
                    eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_646).ints_0);
                    eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_646).held_0);
                    eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_646).shape_0);
                    returnLabelX60Qh_647: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_643);}
              ;}
            ;
            returnLabelX60Qh_645: ;}}
        returnLabelX60Qh_642: ;}}
    exc_0_sysvq0asl = X60QexitExc_75;
    return result_31;}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_85 = X60Qx_292.fld_1;
  {
    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_648 = (&X60Qx_292.fld_1);
    {
      (*destX60Qh_648) = NIM_NIL;
      returnLabelX60Qh_649: ;}}
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_86 = X60Qx_293.fld_1;
  {
    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_650 = (&X60Qx_293.fld_1);
    {
      (*destX60Qh_650) = NIM_NIL;
      returnLabelX60Qh_651: ;}}
  seq_0_Iyggxd91_tap0nnptj1 X60Qx_294 = atQ_0_Ii1peth1_tap0nnptj1((X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS2_tap0nnptj1){
    .a = {
      X60Qtmp_85, X60Qtmp_86}}
  );
  DType_0_dtyez3dct1 X60Qx_295 = dtype_0_tap0nnptj1(a_9);
  DType_0_dtyez3dct1 X60Qx_296 = resultDType_0_opsouyxpu(op_1, X60Qx_295);
  seq_0_Iotb7mc_alg6wab0a X60Qx_297 = shape_0_tap0nnptj1(a_9);
  seq_0_Iotb7mc_alg6wab0a X60Qx_298 = shape_0_tap0nnptj1(b_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_299 = broadcastShapes_0_shahzjeb5(X60Qx_297, X60Qx_298);
  if  (X60Qx_299.fld_0) {
    result_31.fld_0 = X60Qx_299.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_299);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_298);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_297);
    eQdestroy_1_Isq5cku_tap0nnptj1(X60Qx_294);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_293);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_292);
    exc_0_sysvq0asl = X60QexitExc_76;
    return result_31;}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_38 = newStep_0_tap0nnptj1(IL64(2), X60Qx_294, X60Qx_296, X60Qx_299.fld_1);
  (*s_38).d_00.binaryOp_0 = op_1;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_2 = recorded_0_tap0nnptj1(s_38);
  if  (X60QcanRaise_2.fld_0) {
    result_31.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_299);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_298);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_297);
    eQdestroy_1_Isq5cku_tap0nnptj1(X60Qx_294);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_293);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_292);
    exc_0_sysvq0asl = X60QexitExc_77;
    return result_31;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_87 = (&result_31.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_87));
  (*X60Qlhs_87) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_38);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_299);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_298);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_297);
  eQdestroy_1_Isq5cku_tap0nnptj1(X60Qx_294);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_293);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_292);
  exc_0_sysvq0asl = X60QexitExc_78;
  return result_31;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 copy_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_10){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_32;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_654 = (&(*(&result_32)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_656 = (&(*destX60Qh_654).place_0);
            {
              (*destX60Qh_656) = NIM_NIL;
              returnLabelX60Qh_657: ;}}
          returnLabelX60Qh_655: ;}}
      returnLabelX60Qh_653: ;}}
  result_32.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qx_300 = now_0_tap0nnptj1(a_10);
  if  (X60Qx_300.fld_0) {
    result_32.fld_0 = X60Qx_300.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_660 = X60Qx_300.fld_1;
          {
            if  (destX60Qh_660) {
              NB8 X60QxX60Qh_661 = arcDec_0_sysvq0asl((&(*destX60Qh_660).r_00));
              if  (X60QxX60Qh_661) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_663 = (&(*destX60Qh_660).d_00);
                  {
                    {
                      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_665 = (*destX60Qh_663).inputs_0;
                      {
                        if  ((!(sX60Qh_665.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_666 = IL64(0);
                            if  (iX60Qh_666 < sX60Qh_665.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_665.data_0[iX60Qh_666]);
                                  iX60Qh_666 = ((NI64)(iX60Qh_666 + IL64(1)));}
                                if (!(iX60Qh_666 < sX60Qh_665.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_667: ;
                            NB8 fencedX60Qh_668 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_665.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_668);}}
                        ;
                        returnLabelX60Qh_669: ;}}
                    {
                      seq_0_I59hxbx_tap0nnptj1 sX60Qh_670 = (*destX60Qh_663).path_0;
                      {
                        if  ((!(sX60Qh_670.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_671 = IL64(0);
                            if  (iX60Qh_671 < sX60Qh_670.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_670.data_0[iX60Qh_671]);
                                  iX60Qh_671 = ((NI64)(iX60Qh_671 + IL64(1)));}
                                if (!(iX60Qh_671 < sX60Qh_670.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_672: ;
                            NB8 fencedX60Qh_673 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_670.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_673);}}
                        ;
                        returnLabelX60Qh_674: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_675 = (*destX60Qh_663).ints_0;
                      {
                        if  ((!(sX60Qh_675.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_676 = IL64(0);
                            XC2QXB4QlxX60Qh_677: ;
                            NB8 fencedX60Qh_678 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_675.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_678);}}
                        ;
                        returnLabelX60Qh_679: ;}}
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_680 = (*destX60Qh_663).held_0;
                      {
                        if  (destX60Qh_680) {
                          NB8 X60QxX60Qh_681 = arcDec_0_sysvq0asl((&(*destX60Qh_680).r_00));
                          if  (X60QxX60Qh_681) {
                            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_680).d_00));
                            deallocFixed_0_sysvq0asl(destX60Qh_680);}
                          ;}
                        ;
                        returnLabelX60Qh_682: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_683 = (*destX60Qh_663).shape_0;
                      {
                        if  ((!(sX60Qh_683.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_684 = IL64(0);
                            XC2QXB4QlxX60Qh_685: ;
                            NB8 fencedX60Qh_686 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_683.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_686);}}
                        ;
                        returnLabelX60Qh_687: ;}}
                    returnLabelX60Qh_664: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_660);}
              ;}
            ;
            returnLabelX60Qh_662: ;}}
        returnLabelX60Qh_659: ;}}
    exc_0_sysvq0asl = X60QexitExc_79;
    return result_32;}
  ;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_301 = whole_0_tap0nnptj1(X60Qx_300.fld_1);
  TapeArray_0_tap0nnptj1* X60Qlhs_88 = (&result_32.fld_1);
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_89 = X60Qx_301;
  {
    TapeArray_0_tap0nnptj1 destX60Qh_688 = (*X60Qlhs_88);
    {
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_690 = destX60Qh_688.place_0;
        {
          if  (destX60Qh_690) {
            NB8 X60QxX60Qh_691 = arcDec_0_sysvq0asl((&(*destX60Qh_690).r_00));
            if  (X60QxX60Qh_691) {
              {
                Place_Obj_0_tap0nnptj1* destX60Qh_693 = (&(*destX60Qh_690).d_00);
                {
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_695 = (*destX60Qh_693).strides_0;
                    {
                      if  ((!(sX60Qh_695.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_696 = IL64(0);
                          XC2QXB4QlxX60Qh_697: ;
                          NB8 fencedX60Qh_698 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_695.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_698);}}
                      ;
                      returnLabelX60Qh_699: ;}}
                  {
                    seq_0_I59hxbx_tap0nnptj1 sX60Qh_700 = (*destX60Qh_693).path_0;
                    {
                      if  ((!(sX60Qh_700.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_701 = IL64(0);
                          if  (iX60Qh_701 < sX60Qh_700.len_0) {
                            while  (NIM_TRUE) {
                              {
                                eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_700.data_0[iX60Qh_701]);
                                iX60Qh_701 = ((NI64)(iX60Qh_701 + IL64(1)));}
                              if (!(iX60Qh_701 < sX60Qh_700.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_702: ;
                          NB8 fencedX60Qh_703 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_700.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_703);}}
                      ;
                      returnLabelX60Qh_704: ;}}
                  {
                    seq_0_Iztfini_tap0nnptj1 sX60Qh_705 = (*destX60Qh_693).whole_0;
                    {
                      if  ((!(sX60Qh_705.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_706 = IL64(0);
                          if  (iX60Qh_706 < sX60Qh_705.len_0) {
                            while  (NIM_TRUE) {
                              {
                                eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_705.data_0[iX60Qh_706]);
                                iX60Qh_706 = ((NI64)(iX60Qh_706 + IL64(1)));}
                              if (!(iX60Qh_706 < sX60Qh_705.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_707: ;
                          NB8 fencedX60Qh_708 = seqFenceEnter_0_Iuppwxg_tap0nnptj1();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_705.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_708);}}
                      ;
                      returnLabelX60Qh_709: ;}}
                  {
                    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_710 = (*destX60Qh_693).step_0;
                    {
                      if  (destX60Qh_710) {
                        NB8 X60QxX60Qh_711 = arcDec_0_sysvq0asl((&(*destX60Qh_710).r_00));
                        if  (X60QxX60Qh_711) {
                          eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_710).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_710);}
                        ;}
                      ;
                      returnLabelX60Qh_712: ;}}
                  returnLabelX60Qh_694: ;}}
              deallocFixed_0_sysvq0asl(destX60Qh_690);}
            ;}
          ;
          returnLabelX60Qh_692: ;}}
      returnLabelX60Qh_689: ;}}
  (*X60Qlhs_88) = (TapeArray_0_tap0nnptj1){
    .place_0 = X60Qtmp_89}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_715 = X60Qx_300.fld_1;
        {
          if  (destX60Qh_715) {
            NB8 X60QxX60Qh_716 = arcDec_0_sysvq0asl((&(*destX60Qh_715).r_00));
            if  (X60QxX60Qh_716) {
              {
                Step_Obj_0_tap0nnptj1* destX60Qh_718 = (&(*destX60Qh_715).d_00);
                {
                  {
                    seq_0_Iyggxd91_tap0nnptj1 sX60Qh_720 = (*destX60Qh_718).inputs_0;
                    {
                      if  ((!(sX60Qh_720.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_721 = IL64(0);
                          if  (iX60Qh_721 < sX60Qh_720.len_0) {
                            while  (NIM_TRUE) {
                              {
                                eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_720.data_0[iX60Qh_721]);
                                iX60Qh_721 = ((NI64)(iX60Qh_721 + IL64(1)));}
                              if (!(iX60Qh_721 < sX60Qh_720.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_722: ;
                          NB8 fencedX60Qh_723 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_720.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_723);}}
                      ;
                      returnLabelX60Qh_724: ;}}
                  {
                    seq_0_I59hxbx_tap0nnptj1 sX60Qh_725 = (*destX60Qh_718).path_0;
                    {
                      if  ((!(sX60Qh_725.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_726 = IL64(0);
                          if  (iX60Qh_726 < sX60Qh_725.len_0) {
                            while  (NIM_TRUE) {
                              {
                                eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_725.data_0[iX60Qh_726]);
                                iX60Qh_726 = ((NI64)(iX60Qh_726 + IL64(1)));}
                              if (!(iX60Qh_726 < sX60Qh_725.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_727: ;
                          NB8 fencedX60Qh_728 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_725.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_728);}}
                      ;
                      returnLabelX60Qh_729: ;}}
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_730 = (*destX60Qh_718).ints_0;
                    {
                      if  ((!(sX60Qh_730.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_731 = IL64(0);
                          XC2QXB4QlxX60Qh_732: ;
                          NB8 fencedX60Qh_733 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_730.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_733);}}
                      ;
                      returnLabelX60Qh_734: ;}}
                  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_718).held_0);
                  eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_718).shape_0);
                  returnLabelX60Qh_719: ;}}
              deallocFixed_0_sysvq0asl(destX60Qh_715);}
            ;}
          ;
          returnLabelX60Qh_717: ;}}
      returnLabelX60Qh_714: ;}}
  exc_0_sysvq0asl = X60QexitExc_80;
  return result_32;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 astype_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_11, DType_0_dtyez3dct1 to_0, NB8 copy_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_33;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_737 = (&(*(&result_33)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_739 = (&(*destX60Qh_737).place_0);
            {
              (*destX60Qh_739) = NIM_NIL;
              returnLabelX60Qh_740: ;}}
          returnLabelX60Qh_738: ;}}
      returnLabelX60Qh_736: ;}}
  result_33.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_302;
  {
    {
      X60Qx_302 = (*(*a_11.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_743: ;}}
  if  (X60Qx_302 == to_0) {
    {
      TapeArray_0_tap0nnptj1 X60Qx_303;
      {
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_746 = (&(*(&X60Qx_303)).place_0);
            {
              (*destX60Qh_746) = NIM_NIL;
              returnLabelX60Qh_747: ;}}
          returnLabelX60Qh_745: ;}}
      if  (copy_0) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60Qx_304;
          {
            {
              {
                {
                  {
                    TapeArray_0_tap0nnptj1* destX60Qh_759 = (&(*(&X60Qx_304)).fld_1);
                    {
                      {
                        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_761 = (&(*destX60Qh_759).place_0);
                        {
                          (*destX60Qh_761) = NIM_NIL;
                          returnLabelX60Qh_762: ;}}
                      returnLabelX60Qh_760: ;}}
                  returnLabelX60Qh_758: ;}}
              X60Qx_304.fld_0 = IL64(0);
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60QxX60Qh_750 = now_0_tap0nnptj1(a_11);
              if  (X60QxX60Qh_750.fld_0) {
                X60Qx_304.fld_0 = X60QxX60Qh_750.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_751 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                {
                  {
                    {
                      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_765 = X60QxX60Qh_750.fld_1;
                      {
                        if  (destX60Qh_765) {
                          NB8 X60QxX60Qh_766 = arcDec_0_sysvq0asl((&(*destX60Qh_765).r_00));
                          if  (X60QxX60Qh_766) {
                            {
                              Step_Obj_0_tap0nnptj1* destX60Qh_768 = (&(*destX60Qh_765).d_00);
                              {
                                eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_768).inputs_0);
                                eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_768).path_0);
                                eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_768).ints_0);
                                eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_768).held_0);
                                eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_768).shape_0);
                                returnLabelX60Qh_769: ;}}
                            deallocFixed_0_sysvq0asl(destX60Qh_765);}
                          ;}
                        ;
                        returnLabelX60Qh_767: ;}}
                    returnLabelX60Qh_764: ;}}
                exc_0_sysvq0asl = X60QexitExcX60Qh_751;
                goto returnLabelX60Qh_756;}
              ;
              X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QxX60Qh_752 = whole_0_tap0nnptj1(X60QxX60Qh_750.fld_1);
              TapeArray_0_tap0nnptj1* X60QlhsX60Qh_753 = (&X60Qx_304.fld_1);
              X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QtmpX60Qh_754 = X60QxX60Qh_752;
              {
                TapeArray_0_tap0nnptj1 destX60Qh_770 = (*X60QlhsX60Qh_753);
                {
                  {
                    X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_772 = destX60Qh_770.place_0;
                    {
                      if  (destX60Qh_772) {
                        NB8 X60QxX60Qh_773 = arcDec_0_sysvq0asl((&(*destX60Qh_772).r_00));
                        if  (X60QxX60Qh_773) {
                          {
                            Place_Obj_0_tap0nnptj1* destX60Qh_775 = (&(*destX60Qh_772).d_00);
                            {
                              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_775).strides_0);
                              eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_775).path_0);
                              eQdestroy_1_I38476m1_tap0nnptj1((*destX60Qh_775).whole_0);
                              eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*destX60Qh_775).step_0);
                              returnLabelX60Qh_776: ;}}
                          deallocFixed_0_sysvq0asl(destX60Qh_772);}
                        ;}
                      ;
                      returnLabelX60Qh_774: ;}}
                  returnLabelX60Qh_771: ;}}
              (*X60QlhsX60Qh_753) = (TapeArray_0_tap0nnptj1){
                .place_0 = X60QtmpX60Qh_754}
              ;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_755 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_779 = X60QxX60Qh_750.fld_1;
                    {
                      if  (destX60Qh_779) {
                        NB8 X60QxX60Qh_780 = arcDec_0_sysvq0asl((&(*destX60Qh_779).r_00));
                        if  (X60QxX60Qh_780) {
                          {
                            Step_Obj_0_tap0nnptj1* destX60Qh_782 = (&(*destX60Qh_779).d_00);
                            {
                              eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_782).inputs_0);
                              eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_782).path_0);
                              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_782).ints_0);
                              eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_782).held_0);
                              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_782).shape_0);
                              returnLabelX60Qh_783: ;}}
                          deallocFixed_0_sysvq0asl(destX60Qh_779);}
                        ;}
                      ;
                      returnLabelX60Qh_781: ;}}
                  returnLabelX60Qh_778: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_755;
              returnLabelX60Qh_756: ;}}
          if  (X60Qx_304.fld_0) {
            result_33.fld_0 = X60Qx_304.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  TapeArray_0_tap0nnptj1 destX60Qh_786 = X60Qx_304.fld_1;
                  {
                    {
                      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_788 = destX60Qh_786.place_0;
                      {
                        if  (destX60Qh_788) {
                          NB8 X60QxX60Qh_789 = arcDec_0_sysvq0asl((&(*destX60Qh_788).r_00));
                          if  (X60QxX60Qh_789) {
                            {
                              Place_Obj_0_tap0nnptj1* destX60Qh_791 = (&(*destX60Qh_788).d_00);
                              {
                                eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_791).strides_0);
                                eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_791).path_0);
                                eQdestroy_1_I38476m1_tap0nnptj1((*destX60Qh_791).whole_0);
                                eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*destX60Qh_791).step_0);
                                returnLabelX60Qh_792: ;}}
                            deallocFixed_0_sysvq0asl(destX60Qh_788);}
                          ;}
                        ;
                        returnLabelX60Qh_790: ;}}
                    returnLabelX60Qh_787: ;}}
                returnLabelX60Qh_785: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_795 = X60Qx_303.place_0;
                  {
                    if  (destX60Qh_795) {
                      NB8 X60QxX60Qh_796 = arcDec_0_sysvq0asl((&(*destX60Qh_795).r_00));
                      if  (X60QxX60Qh_796) {
                        {
                          Place_Obj_0_tap0nnptj1* destX60Qh_798 = (&(*destX60Qh_795).d_00);
                          {
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_800 = (*destX60Qh_798).strides_0;
                              {
                                if  ((!(sX60Qh_800.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_801 = IL64(0);
                                    XC2QXB4QlxX60Qh_802: ;
                                    NB8 fencedX60Qh_803 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_800.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_803);}}
                                ;
                                returnLabelX60Qh_804: ;}}
                            {
                              seq_0_I59hxbx_tap0nnptj1 sX60Qh_805 = (*destX60Qh_798).path_0;
                              {
                                if  ((!(sX60Qh_805.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_806 = IL64(0);
                                    if  (iX60Qh_806 < sX60Qh_805.len_0) {
                                      while  (NIM_TRUE) {
                                        {
                                          eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_805.data_0[iX60Qh_806]);
                                          iX60Qh_806 = ((NI64)(iX60Qh_806 + IL64(1)));}
                                        if (!(iX60Qh_806 < sX60Qh_805.len_0)) break;}}
                                    ;
                                    XC2QXB4QlxX60Qh_807: ;
                                    NB8 fencedX60Qh_808 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_805.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_808);}}
                                ;
                                returnLabelX60Qh_809: ;}}
                            {
                              seq_0_Iztfini_tap0nnptj1 sX60Qh_810 = (*destX60Qh_798).whole_0;
                              {
                                if  ((!(sX60Qh_810.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_811 = IL64(0);
                                    if  (iX60Qh_811 < sX60Qh_810.len_0) {
                                      while  (NIM_TRUE) {
                                        {
                                          eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_810.data_0[iX60Qh_811]);
                                          iX60Qh_811 = ((NI64)(iX60Qh_811 + IL64(1)));}
                                        if (!(iX60Qh_811 < sX60Qh_810.len_0)) break;}}
                                    ;
                                    XC2QXB4QlxX60Qh_812: ;
                                    NB8 fencedX60Qh_813 = seqFenceEnter_0_Iuppwxg_tap0nnptj1();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_810.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_813);}}
                                ;
                                returnLabelX60Qh_814: ;}}
                            {
                              X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_815 = (*destX60Qh_798).step_0;
                              {
                                if  (destX60Qh_815) {
                                  NB8 X60QxX60Qh_816 = arcDec_0_sysvq0asl((&(*destX60Qh_815).r_00));
                                  if  (X60QxX60Qh_816) {
                                    eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_815).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_815);}
                                  ;}
                                ;
                                returnLabelX60Qh_817: ;}}
                            returnLabelX60Qh_799: ;}}
                        deallocFixed_0_sysvq0asl(destX60Qh_795);}
                      ;}
                    ;
                    returnLabelX60Qh_797: ;}}
                returnLabelX60Qh_794: ;}}
            exc_0_sysvq0asl = X60QexitExc_81;
            return result_33;}
          ;
          X60Qx_303 = X60Qx_304.fld_1;
          {
            TapeArray_0_tap0nnptj1* destX60Qh_818 = (&X60Qx_304.fld_1);
            {
              {
                X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_820 = (&(*destX60Qh_818).place_0);
                {
                  (*destX60Qh_820) = NIM_NIL;
                  returnLabelX60Qh_821: ;}}
              returnLabelX60Qh_819: ;}}
          {
            {
              {
                TapeArray_0_tap0nnptj1 destX60Qh_824 = X60Qx_304.fld_1;
                {
                  {
                    X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_826 = destX60Qh_824.place_0;
                    {
                      if  (destX60Qh_826) {
                        NB8 X60QxX60Qh_827 = arcDec_0_sysvq0asl((&(*destX60Qh_826).r_00));
                        if  (X60QxX60Qh_827) {
                          {
                            Place_Obj_0_tap0nnptj1* destX60Qh_829 = (&(*destX60Qh_826).d_00);
                            {
                              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_829).strides_0);
                              eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_829).path_0);
                              eQdestroy_1_I38476m1_tap0nnptj1((*destX60Qh_829).whole_0);
                              eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*destX60Qh_829).step_0);
                              returnLabelX60Qh_830: ;}}
                          deallocFixed_0_sysvq0asl(destX60Qh_826);}
                        ;}
                      ;
                      returnLabelX60Qh_828: ;}}
                  returnLabelX60Qh_825: ;}}
              returnLabelX60Qh_823: ;}}}}
      else {
        {
          {
            {
              X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QxX60Qh_833;
              {
                X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_835 = a_11.place_0;
                {
                  if  (srcX60Qh_835) {
                    arcInc_0_sysvq0asl((&(*srcX60Qh_835).r_00));}
                  ;
                  X60QxX60Qh_833 = srcX60Qh_835;
                  returnLabelX60Qh_837: ;}}
              X60Qx_303.place_0 = X60QxX60Qh_833;
              returnLabelX60Qh_834: ;}}}}
      ;
      TapeArray_0_tap0nnptj1 X60Qtmp_90 = X60Qx_303;
      {
        {
          {
            TapeArray_0_tap0nnptj1 destX60Qh_840 = result_33.fld_1;
            {
              {
                X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_842 = destX60Qh_840.place_0;
                {
                  if  (destX60Qh_842) {
                    NB8 X60QxX60Qh_843 = arcDec_0_sysvq0asl((&(*destX60Qh_842).r_00));
                    if  (X60QxX60Qh_843) {
                      eQdestroyQ_SX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_842).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_842);}
                    ;}
                  ;
                  returnLabelX60Qh_844: ;}}
              returnLabelX60Qh_841: ;}}
          returnLabelX60Qh_839: ;}}
      result_33 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_90}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      exc_0_sysvq0asl = X60QexitExc_82;
      return result_33;}}
  ;
  DType_0_dtyez3dct1 X60Qx_305 = dtype_0_tap0nnptj1(a_11);
  string_0_sysvq0asl refused_0 = castRefusal_0_opsouyxpu(X60Qx_305, to_0);
  NI64 X60Qx_306 = len_4_sysvq0asl(refused_0);
  if  (IL64(0) < X60Qx_306) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(refused_0);
      if  (X60QcanRaise_0) {
        result_33.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(refused_0);
        exc_0_sysvq0asl = X60QexitExc_83;
        return result_33;}
      ;}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qx_307 = now_0_tap0nnptj1(a_11);
  if  (X60Qx_307.fld_0) {
    result_33.fld_0 = X60Qx_307.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_307);
    nimStrDestroy(refused_0);
    exc_0_sysvq0asl = X60QexitExc_84;
    return result_33;}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_91 = X60Qx_307.fld_1;
  eQwasmovedQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_307.fld_1));
  seq_0_Iyggxd91_tap0nnptj1 X60Qx_308 = atQ_0_Iuf2dnu_tap0nnptj1((X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1){
    .a = {
      X60Qtmp_91}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_309 = shape_0_tap0nnptj1(a_11);
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_310 = newStep_0_tap0nnptj1(IL64(3), X60Qx_308, to_0, X60Qx_309);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_1 = recorded_0_tap0nnptj1(X60Qx_310);
  if  (X60QcanRaise_1.fld_0) {
    result_33.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_310);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_309);
    eQdestroy_1_Isq5cku_tap0nnptj1(X60Qx_308);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_307);
    nimStrDestroy(refused_0);
    exc_0_sysvq0asl = X60QexitExc_85;
    return result_33;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_92 = (&result_33.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_92));
  (*X60Qlhs_92) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_310);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_309);
  eQdestroy_1_Isq5cku_tap0nnptj1(X60Qx_308);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_307);
  nimStrDestroy(refused_0);
  exc_0_sysvq0asl = X60QexitExc_86;
  return result_33;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 record_0_tap0nnptj1(Call_0_tap0nnptj1 call_1, seq_0_Ic0k024_dis5o5k5u1 inputs_1, seq_0_Iotb7mc_alg6wab0a ints_1, NB8 flag_0, ReduceOp_0_opsouyxpu fold_0, DType_0_dtyez3dct1 dtype_3, seq_0_Iotb7mc_alg6wab0a shape_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_34;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&result_34));
  result_34.fld_0 = IL64(0);
  seq_0_Iyggxd91_tap0nnptj1 read_0 = newSeqUninit_0_I87a9hy1X60Qbody_0_tap0nnptj1(IL64(0));
  openArray_0_Is1cpu01_tap0nnptj1 X60Qx_311 = toOpenArray_1_I6okucs1_tap0nnptj1((&inputs_1));
  {
    NI64 X60Qii_270 = IL64(0);
    NI64 X60Qii_271 = len_6_If4qjbm_tap0nnptj1(X60Qx_311);
    if  (X60Qii_270 < X60Qii_271) {
      while  (NIM_TRUE) {
        {
          TapeArray_0_tap0nnptj1* X60Qii_272 = getQ_11_Ieuiyuc1X60Qbody_0_tap0nnptj1(X60Qx_311, X60Qii_270);
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qii_274 = now_0_tap0nnptj1((*X60Qii_272));
            if  (X60Qii_274.fld_0) {
              result_34.fld_0 = X60Qii_274.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qii_274);
              eQdestroy_1_Isq5cku_tap0nnptj1(read_0);
              exc_0_sysvq0asl = X60QexitExc_87;
              return result_34;}
            ;
            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_93 = X60Qii_274.fld_1;
            eQwasmovedQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qii_274.fld_1));
            add_0_Iwtsdg91_tap0nnptj1((&read_0), X60Qtmp_93);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qii_274);}
          X60Qii_270 = ((NI64)(X60Qii_270 + IL64(1)));}
        X60Qii_271 = len_6_If4qjbm_tap0nnptj1(X60Qx_311);
        if (!(X60Qii_270 < X60Qii_271)) break;}}
    ;
    X60Qii_273: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_40 = newStep_0_tap0nnptj1(IL64(4), read_0, dtype_3, shape_4);
  (*s_40).d_00.call_0 = call_1;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_94 = (&(*s_40).d_00.ints_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_95 = (*s_40).d_00.ints_0;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_36 = eQdup_1_Is27omc_alg6wab0a(ints_1);
  (*X60Qlhs_94) = X60Qxc_36;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qlhs_95);
  (*s_40).d_00.flag_0 = flag_0;
  (*s_40).d_00.fold_0 = fold_0;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_0 = recorded_0_tap0nnptj1(s_40);
  if  (X60QcanRaise_0.fld_0) {
    result_34.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_0);
    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_40);
    eQdestroy_1_Isq5cku_tap0nnptj1(read_0);
    exc_0_sysvq0asl = X60QexitExc_88;
    return result_34;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_96 = (&result_34.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_96));
  (*X60Qlhs_96) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_0);
  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_40);
  eQdestroy_1_Isq5cku_tap0nnptj1(read_0);
  exc_0_sysvq0asl = X60QexitExc_89;
  return result_34;}
ErrorCode_0_sysvq0asl fill_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_12, DType_0_dtyez3dct1 dtype_4, seq_0_Iotb7mc_alg6wab0a shape_5, Scalar_0_scaaox7jj* s_4){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* c_1 = emptyCpuArray_0_cpuy20tdr1();
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = fill_0_cpuy20tdr1((&c_1), dtype_4, shape_5, (&(*s_4)));
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  (c_1) {
          NB8 X60QxX60Qh_846 = arcDec_0_sysvq0asl((&(*c_1).r_00));
          if  (X60QxX60Qh_846) {
            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*c_1).d_00));
            deallocFixed_0_sysvq0asl(c_1);}
          ;}
        ;
        returnLabelX60Qh_847: ;}}
    exc_0_sysvq0asl = X60QexitExc_90;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_313;
  {
    {
      {
        {
          (*(&X60Qx_313)) = NIM_NIL;
          returnLabelX60Qh_858: ;}}
      seq_0_Iyggxd91_tap0nnptj1 X60QxX60Qh_850;
      {
        {
          X60QxX60Qh_850 = (seq_0_Iyggxd91_tap0nnptj1){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_864: ;}}
      DType_0_dtyez3dct1 X60QxX60Qh_851 = dtype_0_cpuy20tdr1(c_1);
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_852 = shape_0_cpuy20tdr1(c_1);
      X60Qx_313 = newStep_0_tap0nnptj1(IL64(0), X60QxX60Qh_850, X60QxX60Qh_851, X60QxX60Qh_852);
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_853 = (&(*X60Qx_313).d_00.held_0);
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QlhsX60Qh_854 = (*X60Qx_313).d_00.held_0;
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_855;
      {
        {
          if  (c_1) {
            arcInc_0_sysvq0asl((&(*c_1).r_00));}
          ;
          X60QxcX60Qh_855 = c_1;
          returnLabelX60Qh_874: ;}}
      (*X60QlhsX60Qh_853) = X60QxcX60Qh_855;
      {
        {
          if  (X60QlhsX60Qh_854) {
            NB8 X60QxX60Qh_876 = arcDec_0_sysvq0asl((&(*X60QlhsX60Qh_854).r_00));
            if  (X60QxX60Qh_876) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60QlhsX60Qh_854).d_00));
              deallocFixed_0_sysvq0asl(X60QlhsX60Qh_854);}
            ;}
          ;
          returnLabelX60Qh_877: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60QxX60Qh_852);
      {
        {
          if  ((!(X60QxX60Qh_850.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_879 = IL64(0);
              if  (iX60Qh_879 < X60QxX60Qh_850.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_883 = X60QxX60Qh_850.data_0[iX60Qh_879];
                      {
                        if  (destX60Qh_883) {
                          NB8 X60QxX60Qh_884 = arcDec_0_sysvq0asl((&(*destX60Qh_883).r_00));
                          if  (X60QxX60Qh_884) {
                            {
                              Step_Obj_0_tap0nnptj1* destX60Qh_886 = (&(*destX60Qh_883).d_00);
                              {
                                eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_886).inputs_0);
                                eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_886).path_0);
                                eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_886).ints_0);
                                eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_886).held_0);
                                eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_886).shape_0);
                                returnLabelX60Qh_887: ;}}
                            deallocFixed_0_sysvq0asl(destX60Qh_883);}
                          ;}
                        ;
                        returnLabelX60Qh_885: ;}}
                    iX60Qh_879 = ((NI64)(iX60Qh_879 + IL64(1)));}
                  if (!(iX60Qh_879 < X60QxX60Qh_850.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_880: ;
              NB8 fencedX60Qh_881;
              {
                {
                  fencedX60Qh_881 = NIM_FALSE;
                  returnLabelX60Qh_889: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60QxX60Qh_850.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_881);}}
          ;
          returnLabelX60Qh_882: ;}}
      returnLabelX60Qh_856: ;}}
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_314 = whole_0_tap0nnptj1(X60Qx_313);
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qlhs_97 = (&(*a_12).place_0);
  {
    X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_890 = (*X60Qlhs_97);
    {
      if  (destX60Qh_890) {
        NB8 X60QxX60Qh_891 = arcDec_0_sysvq0asl((&(*destX60Qh_890).r_00));
        if  (X60QxX60Qh_891) {
          {
            Place_Obj_0_tap0nnptj1* destX60Qh_893 = (&(*destX60Qh_890).d_00);
            {
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_895 = (*destX60Qh_893).strides_0;
                {
                  if  ((!(sX60Qh_895.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_896 = IL64(0);
                      XC2QXB4QlxX60Qh_897: ;
                      NB8 fencedX60Qh_898;
                      {
                        {
                          fencedX60Qh_898 = NIM_FALSE;
                          returnLabelX60Qh_901: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_895.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_898);}}
                  ;
                  returnLabelX60Qh_899: ;}}
              {
                seq_0_I59hxbx_tap0nnptj1 sX60Qh_902 = (*destX60Qh_893).path_0;
                {
                  if  ((!(sX60Qh_902.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_903 = IL64(0);
                      if  (iX60Qh_903 < sX60Qh_902.len_0) {
                        while  (NIM_TRUE) {
                          {
                            {
                              Reading_0_tap0nnptj1 destX60Qh_907 = sX60Qh_902.data_0[iX60Qh_903];
                              {
                                eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_907.ints_0);
                                returnLabelX60Qh_908: ;}}
                            iX60Qh_903 = ((NI64)(iX60Qh_903 + IL64(1)));}
                          if (!(iX60Qh_903 < sX60Qh_902.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_904: ;
                      NB8 fencedX60Qh_905;
                      {
                        {
                          fencedX60Qh_905 = NIM_FALSE;
                          returnLabelX60Qh_910: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_902.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_905);}}
                  ;
                  returnLabelX60Qh_906: ;}}
              {
                seq_0_Iztfini_tap0nnptj1 sX60Qh_911 = (*destX60Qh_893).whole_0;
                {
                  if  ((!(sX60Qh_911.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_912 = IL64(0);
                      if  (iX60Qh_912 < sX60Qh_911.len_0) {
                        while  (NIM_TRUE) {
                          {
                            eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_911.data_0[iX60Qh_912]);
                            iX60Qh_912 = ((NI64)(iX60Qh_912 + IL64(1)));}
                          if (!(iX60Qh_912 < sX60Qh_911.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_913: ;
                      NB8 fencedX60Qh_914;
                      {
                        {
                          fencedX60Qh_914 = NIM_FALSE;
                          returnLabelX60Qh_917: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_911.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_914);}}
                  ;
                  returnLabelX60Qh_915: ;}}
              {
                X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_918 = (*destX60Qh_893).step_0;
                {
                  if  (destX60Qh_918) {
                    NB8 X60QxX60Qh_919 = arcDec_0_sysvq0asl((&(*destX60Qh_918).r_00));
                    if  (X60QxX60Qh_919) {
                      {
                        Step_Obj_0_tap0nnptj1* destX60Qh_921 = (&(*destX60Qh_918).d_00);
                        {
                          eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_921).inputs_0);
                          eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_921).path_0);
                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_921).ints_0);
                          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_921).held_0);
                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_921).shape_0);
                          returnLabelX60Qh_922: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_918);}
                    ;}
                  ;
                  returnLabelX60Qh_920: ;}}
              returnLabelX60Qh_894: ;}}
          deallocFixed_0_sysvq0asl(destX60Qh_890);}
        ;}
      ;
      returnLabelX60Qh_892: ;}}
  (*X60Qlhs_97) = X60Qx_314;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      if  (X60Qx_313) {
        NB8 X60QxX60Qh_924 = arcDec_0_sysvq0asl((&(*X60Qx_313).r_00));
        if  (X60QxX60Qh_924) {
          {
            Step_Obj_0_tap0nnptj1* destX60Qh_926 = (&(*X60Qx_313).d_00);
            {
              eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_926).inputs_0);
              eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_926).path_0);
              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_926).ints_0);
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_928 = (*destX60Qh_926).held_0;
                {
                  if  (destX60Qh_928) {
                    NB8 X60QxX60Qh_929 = arcDec_0_sysvq0asl((&(*destX60Qh_928).r_00));
                    if  (X60QxX60Qh_929) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_928).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_928);}
                    ;}
                  ;
                  returnLabelX60Qh_930: ;}}
              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_926).shape_0);
              returnLabelX60Qh_927: ;}}
          deallocFixed_0_sysvq0asl(X60Qx_313);}
        ;}
      ;
      returnLabelX60Qh_925: ;}}
  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(c_1);
  exc_0_sysvq0asl = X60QexitExc_91;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 select_0_tap0nnptj1(TapeArray_0_tap0nnptj1 c_0, TapeArray_0_tap0nnptj1 a_13, TapeArray_0_tap0nnptj1 b_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_36;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&result_36));
  result_36.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_315 = dtype_0_tap0nnptj1(c_0);
  if  ((!(X60Qx_315 == IL64(0)))) {
    {
      DType_0_dtyez3dct1 X60Qx_316 = dtype_0_tap0nnptj1(c_0);
      string_0_sysvq0asl X60Qdc_6 = name_0_dtyez3dct1(X60Qx_316);
      NI64 X60Qx_317 = len_4_sysvq0asl(X60Qdc_6);
      string_0_sysvq0asl X60Qdc_7 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_317 + IL64(40))));
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 7957688057378403582ull, .more_0 = (&strlit_0_I12670558373960879505_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_7), X60Qdc_6);
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 7070779436909473022ull, .more_0 = (&strlit_0_I9523533131219835207_cpuy20tdr1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_7);
      if  (X60QcanRaise_0) {
        result_36.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_7);
        nimStrDestroy(X60Qdc_6);
        exc_0_sysvq0asl = X60QexitExc_92;
        return result_36;}
      ;
      nimStrDestroy(X60Qdc_7);
      nimStrDestroy(X60Qdc_6);}}
  ;
  DType_0_dtyez3dct1 X60Qx_318 = dtype_0_tap0nnptj1(a_13);
  DType_0_dtyez3dct1 X60Qx_319 = dtype_0_tap0nnptj1(b_1);
  if  ((!(X60Qx_318 == X60Qx_319))) {
    {
      DType_0_dtyez3dct1 X60Qx_320 = dtype_0_tap0nnptj1(a_13);
      string_0_sysvq0asl X60Qdc_8 = name_0_dtyez3dct1(X60Qx_320);
      DType_0_dtyez3dct1 X60Qx_321 = dtype_0_tap0nnptj1(b_1);
      string_0_sysvq0asl X60Qdc_9 = name_0_dtyez3dct1(X60Qx_321);
      NI64 X60Qx_322 = len_4_sysvq0asl(X60Qdc_8);
      NI64 X60Qx_323 = len_4_sysvq0asl(X60Qdc_9);
      string_0_sysvq0asl X60Qdc_10 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_322 + X60Qx_323)) + IL64(32))));
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 8007511679466764286ull, .more_0 = (&strlit_0_I13186562517392310779_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_10), X60Qdc_8);
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_10), X60Qdc_9);
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 8462097074047361278ull, .more_0 = (&strlit_0_I2863024547475521576_cpuy20tdr1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_10);
      if  (X60QcanRaise_1) {
        result_36.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_10);
        nimStrDestroy(X60Qdc_9);
        nimStrDestroy(X60Qdc_8);
        exc_0_sysvq0asl = X60QexitExc_93;
        return result_36;}
      ;
      nimStrDestroy(X60Qdc_10);
      nimStrDestroy(X60Qdc_9);
      nimStrDestroy(X60Qdc_8);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_324 = shape_0_tap0nnptj1(c_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_325 = shape_0_tap0nnptj1(a_13);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_326 = broadcastShapes_0_shahzjeb5(X60Qx_324, X60Qx_325);
  if  (X60Qx_326.fld_0) {
    result_36.fld_0 = X60Qx_326.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_326);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_325);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_324);
    exc_0_sysvq0asl = X60QexitExc_94;
    return result_36;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_327 = shape_0_tap0nnptj1(b_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 shape_9 = broadcastShapes_0_shahzjeb5(X60Qx_326.fld_1, X60Qx_327);
  if  (shape_9.fld_0) {
    result_36.fld_0 = shape_9.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(shape_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_327);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_326);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_325);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_324);
    exc_0_sysvq0asl = X60QexitExc_95;
    return result_36;}
  ;
  TapeArray_0_tap0nnptj1 X60Qxc_37 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(c_0);
  TapeArray_0_tap0nnptj1 X60Qxc_38 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(a_13);
  TapeArray_0_tap0nnptj1 X60Qxc_39 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(b_1);
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_328 = atQ_0_Ihgzv4n_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S3_tap0nnptj1){
    .a = {
      X60Qxc_37, X60Qxc_38, X60Qxc_39}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_329 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  DType_0_dtyez3dct1 X60Qx_330 = dtype_0_tap0nnptj1(a_13);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_2 = record_0_tap0nnptj1(IL64(0), X60Qx_328, X60Qx_329, NIM_FALSE, IL64(0), X60Qx_330, shape_9.fld_1);
  if  (X60QcanRaise_2.fld_0) {
    result_36.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_329);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_328);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(shape_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_327);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_326);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_325);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_324);
    exc_0_sysvq0asl = X60QexitExc_96;
    return result_36;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_98 = (&result_36.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_98));
  (*X60Qlhs_98) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_329);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_328);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(shape_9);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_327);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_326);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_325);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_324);
  exc_0_sysvq0asl = X60QexitExc_97;
  return result_36;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 reduce_0_tap0nnptj1(ReduceOp_0_opsouyxpu op_2, TapeArray_0_tap0nnptj1 a_14, seq_0_Iotb7mc_alg6wab0a axes_0, NB8 keepdims_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_37;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_933 = (&(*(&result_37)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_935 = (&(*destX60Qh_933).place_0);
            {
              (*destX60Qh_935) = NIM_NIL;
              returnLabelX60Qh_936: ;}}
          returnLabelX60Qh_934: ;}}
      returnLabelX60Qh_932: ;}}
  result_37.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_331;
  {
    {
      X60Qx_331 = (*(*a_14.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_939: ;}}
  NB8 X60Qx_332 = supports_2_opsouyxpu(op_2, X60Qx_331);
  if  ((!X60Qx_332)) {
    {
      string_0_sysvq0asl X60Qx_333 = name_2_opsouyxpu(op_2);
      DType_0_dtyez3dct1 X60Qx_334;
      {
        {
          X60Qx_334 = (*(*a_14.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_942: ;}}
      string_0_sysvq0asl X60Qx_335 = refusal_0_opsouyxpu(X60Qx_333, X60Qx_334);
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_335);
      if  (X60QcanRaise_0) {
        result_37.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_335);
        nimStrDestroy(X60Qx_333);
        exc_0_sysvq0asl = X60QexitExc_98;
        return result_37;}
      ;
      nimStrDestroy(X60Qx_335);
      nimStrDestroy(X60Qx_333);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_336;
  {
    {
      {
        {
          (*(&X60Qx_336)).len_0 = IL64(0);
          (*(&X60Qx_336)).data_0 = NIM_NIL;
          returnLabelX60Qh_947: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_948 = (*(*a_14.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_950;
          {
            {
              X60QxX60Qh_950 = aX60Qh_948.len_0;
              returnLabelX60Qh_956: ;}}
          {
            {
              if  (X60QxX60Qh_950 == IL64(0)) {
                X60Qx_336 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_950, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_959;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_965;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_950, sizeof(NI64), &X60QconstRefTempX60Qh_965);
                    memSizeX60Qh_959 = X60QconstRefTempX60Qh_965;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_967;}
                    ;
                    XC2QXB4QczX60Qh_966: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_950))) {
                      goto XC2QXB4QceX60Qh_968;}
                    ;
                    XC2QXB4QctX60Qh_967: ;
                    {
                      memSizeX60Qh_959 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_968: ;
                    returnLabelX60Qh_969: ;}}
                void* X60QxX60Qh_960 = alloc_1_sysvq0asl(memSizeX60Qh_959);
                X60Qx_336 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_950, .data_0 = ((NI64*)X60QxX60Qh_960)}
                ;
                if  ((!(X60Qx_336.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_961 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_336.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_959);}
                ;}
              ;
              returnLabelX60Qh_962: ;}}
          NI64 iX60Qh_951 = IL64(0);
          if  (iX60Qh_951 < X60Qx_336.len_0) {
            while  (NIM_TRUE) {
              X60Qx_336.data_0[iX60Qh_951] = aX60Qh_948.data_0[iX60Qh_951];
              iX60Qh_951 = ((NI64)(iX60Qh_951 + IL64(1)));
              if (!(iX60Qh_951 < X60Qx_336.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_952: ;
          returnLabelX60Qh_953: ;}}
      returnLabelX60Qh_945: ;}}
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_337;
  {
    {
      NI64* X60QxX60Qh_972;
      {
        {
          X60QxX60Qh_972 = (*(&axes_0)).data_0;
          returnLabelX60Qh_976: ;}}
      X60Qx_337 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_972, .len_0 = (*(&axes_0)).len_0}
      ;
      returnLabelX60Qh_973: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_338;
  {
    {
      {
        {
          (*(&X60Qx_338)).len_0 = IL64(0);
          (*(&X60Qx_338)).data_0 = NIM_NIL;
          returnLabelX60Qh_981: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_982 = (*(*a_14.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_984;
          {
            {
              X60QxX60Qh_984 = aX60Qh_982.len_0;
              returnLabelX60Qh_990: ;}}
          {
            {
              if  (X60QxX60Qh_984 == IL64(0)) {
                X60Qx_338 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_984, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_993;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_999;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_984, sizeof(NI64), &X60QconstRefTempX60Qh_999);
                    memSizeX60Qh_993 = X60QconstRefTempX60Qh_999;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1001;}
                    ;
                    XC2QXB4QczX60Qh_1000: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_984))) {
                      goto XC2QXB4QceX60Qh_1002;}
                    ;
                    XC2QXB4QctX60Qh_1001: ;
                    {
                      memSizeX60Qh_993 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1002: ;
                    returnLabelX60Qh_1003: ;}}
                void* X60QxX60Qh_994 = alloc_1_sysvq0asl(memSizeX60Qh_993);
                X60Qx_338 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_984, .data_0 = ((NI64*)X60QxX60Qh_994)}
                ;
                if  ((!(X60Qx_338.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_995 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_338.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_993);}
                ;}
              ;
              returnLabelX60Qh_996: ;}}
          NI64 iX60Qh_985 = IL64(0);
          if  (iX60Qh_985 < X60Qx_338.len_0) {
            while  (NIM_TRUE) {
              X60Qx_338.data_0[iX60Qh_985] = aX60Qh_982.data_0[iX60Qh_985];
              iX60Qh_985 = ((NI64)(iX60Qh_985 + IL64(1)));
              if (!(iX60Qh_985 < X60Qx_338.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_986: ;
          returnLabelX60Qh_987: ;}}
      returnLabelX60Qh_979: ;}}
  NI64 X60Qx_339;
  {
    {
      X60Qx_339 = X60Qx_338.len_0;
      returnLabelX60Qh_1006: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 X60Qx_340 = axesOf_0_shahzjeb5(X60Qx_337, X60Qx_339);
  if  (X60Qx_340.fld_0) {
    result_37.fld_0 = X60Qx_340.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_340.fld_1);
        returnLabelX60Qh_1008: ;}}
    {
      {
        if  ((!(X60Qx_338.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1010 = IL64(0);
            XC2QXB4QlxX60Qh_1011: ;
            NB8 fencedX60Qh_1012;
            {
              {
                fencedX60Qh_1012 = NIM_FALSE;
                returnLabelX60Qh_1015: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_338.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1012);}}
        ;
        returnLabelX60Qh_1013: ;}}
    {
      {
        if  ((!(X60Qx_336.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1017 = IL64(0);
            XC2QXB4QlxX60Qh_1018: ;
            NB8 fencedX60Qh_1019;
            {
              {
                fencedX60Qh_1019 = NIM_FALSE;
                returnLabelX60Qh_1022: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_336.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1019);}}
        ;
        returnLabelX60Qh_1020: ;}}
    exc_0_sysvq0asl = X60QexitExc_99;
    return result_37;}
  ;
  seq_0_Iotb7mc_alg6wab0a shape_10 = reducedShape_0_shahzjeb5(X60Qx_336, X60Qx_340.fld_1, keepdims_0);
  {
    if  (op_2 == IL64(2)) {
      {
        goto X60QL_342;}}
    ;
    if  ((!(op_2 == IL64(3)))) {
      {
        goto X60QL_341;}}
    ;
    X60QL_342: ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_343;
      {
        {
          {
            {
              (*(&X60Qx_343)).len_0 = IL64(0);
              (*(&X60Qx_343)).data_0 = NIM_NIL;
              returnLabelX60Qh_1027: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_1028 = (*(*a_14.place_0).d_00.step_0).d_00.shape_0;
            {
              NI64 X60QxX60Qh_1030;
              {
                {
                  X60QxX60Qh_1030 = aX60Qh_1028.len_0;
                  returnLabelX60Qh_1036: ;}}
              X60Qx_343 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(X60QxX60Qh_1030);
              NI64 iX60Qh_1031 = IL64(0);
              if  (iX60Qh_1031 < X60Qx_343.len_0) {
                while  (NIM_TRUE) {
                  X60Qx_343.data_0[iX60Qh_1031] = aX60Qh_1028.data_0[iX60Qh_1031];
                  iX60Qh_1031 = ((NI64)(iX60Qh_1031 + IL64(1)));
                  if (!(iX60Qh_1031 < X60Qx_343.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_1032: ;
              returnLabelX60Qh_1033: ;}}
          returnLabelX60Qh_1025: ;}}
      NI64 X60Qx_344 = size_0_val65rcmq1(X60Qx_343);
      if  ((!(X60Qx_344 == IL64(0)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_343);
          exc_0_sysvq0asl = X60QexitExc_100;
          goto X60QL_341;}}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_343);}
    {
      NI64 X60Qx_345 = size_0_val65rcmq1(shape_10);
      if  ((!(IL64(0) < X60Qx_345))) {
        {
          goto X60QL_341;}}
      ;}
    string_0_sysvq0asl X60Qx_346 = name_2_opsouyxpu(op_2);
    string_0_sysvq0asl X60Qx_347 = ampQ_3_sysvq0asl(X60Qx_346, (string_0_sysvq0asl){
      .bytes_0 = 2337207817065144574ull, .more_0 = (&strlit_0_I5584126111883094825_cpuy20tdr1)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_347);
    if  (X60QcanRaise_1) {
      result_37.fld_0 = X60QcanRaise_1;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qx_347);
      nimStrDestroy(X60Qx_346);
      eQdestroy_1_Iez2nr5_alg6wab0a(shape_10);
      {
        {
          eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_340.fld_1);
          returnLabelX60Qh_1038: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_338);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_336);
      exc_0_sysvq0asl = X60QexitExc_101;
      return result_37;}
    ;
    nimStrDestroy(X60Qx_347);
    nimStrDestroy(X60Qx_346);}
  X60QL_341: ;
  TapeArray_0_tap0nnptj1 X60Qxc_40 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(a_14);
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_348 = atQ_0_I8j9hpo1_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1){
    .a = {
      X60Qxc_40}}
  );
  DType_0_dtyez3dct1 X60Qx_349 = dtype_0_tap0nnptj1(a_14);
  DType_0_dtyez3dct1 X60Qx_350 = resultDType_2_opsouyxpu(op_2, X60Qx_349);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_2 = record_0_tap0nnptj1(IL64(1), X60Qx_348, axes_0, keepdims_0, op_2, X60Qx_350, shape_10);
  if  (X60QcanRaise_2.fld_0) {
    result_37.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_348);
    eQdestroy_1_Iez2nr5_alg6wab0a(shape_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_tap0nnptj1(X60Qx_340);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_338);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_336);
    exc_0_sysvq0asl = X60QexitExc_102;
    return result_37;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_99 = (&result_37.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_99));
  (*X60Qlhs_99) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_348);
  eQdestroy_1_Iez2nr5_alg6wab0a(shape_10);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_tap0nnptj1(X60Qx_340);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_338);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_336);
  exc_0_sysvq0asl = X60QexitExc_103;
  return result_37;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 scan_0_tap0nnptj1(ReduceOp_0_opsouyxpu op_3, TapeArray_0_tap0nnptj1 a_15, NI64 axis_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_38;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_1041 = (&(*(&result_38)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_1043 = (&(*destX60Qh_1041).place_0);
            {
              (*destX60Qh_1043) = NIM_NIL;
              returnLabelX60Qh_1044: ;}}
          returnLabelX60Qh_1042: ;}}
      returnLabelX60Qh_1040: ;}}
  result_38.fld_0 = IL64(0);
  if  (op_3 == IL64(0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  (op_3 == IL64(1)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qdc_11 = name_2_opsouyxpu(op_3);
    NI64 X60Qx_351 = len_4_sysvq0asl(X60Qdc_11);
    string_0_sysvq0asl X60Qdc_12 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_351 + IL64(22))));
    add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
      .bytes_0 = 7597131072125559294ull, .more_0 = (&strlit_0_I15505445510345859961_cpuy20tdr1)}
    );
    add_2_sysvq0asl((&X60Qdc_12), X60Qdc_11);
    add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
      .bytes_0 = 8390045716468801790ull, .more_0 = (&strlit_0_I12446272804431283836_cpuy20tdr1)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_12);
    if  (X60QcanRaise_0) {
      result_38.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_12);
      nimStrDestroy(X60Qdc_11);
      exc_0_sysvq0asl = X60QexitExc_104;
      return result_38;}
    ;
    nimStrDestroy(X60Qdc_12);
    nimStrDestroy(X60Qdc_11);}
  XC2QXB4Qce_2: ;
  DType_0_dtyez3dct1 X60Qx_352;
  {
    {
      X60Qx_352 = (*(*a_15.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_1047: ;}}
  NB8 X60Qx_353 = supports_2_opsouyxpu(op_3, X60Qx_352);
  if  ((!X60Qx_353)) {
    {
      string_0_sysvq0asl X60Qx_354 = name_2_opsouyxpu(op_3);
      DType_0_dtyez3dct1 X60Qx_355;
      {
        {
          X60Qx_355 = (*(*a_15.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_1050: ;}}
      string_0_sysvq0asl X60Qx_356 = refusal_0_opsouyxpu(X60Qx_354, X60Qx_355);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_356);
      if  (X60QcanRaise_1) {
        result_38.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_356);
        nimStrDestroy(X60Qx_354);
        exc_0_sysvq0asl = X60QexitExc_105;
        return result_38;}
      ;
      nimStrDestroy(X60Qx_356);
      nimStrDestroy(X60Qx_354);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_357;
  {
    {
      {
        {
          (*(&X60Qx_357)).len_0 = IL64(0);
          (*(&X60Qx_357)).data_0 = NIM_NIL;
          returnLabelX60Qh_1055: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1056 = (*(*a_15.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1058;
          {
            {
              X60QxX60Qh_1058 = aX60Qh_1056.len_0;
              returnLabelX60Qh_1064: ;}}
          {
            {
              if  (X60QxX60Qh_1058 == IL64(0)) {
                X60Qx_357 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1058, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1067;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1073;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1058, sizeof(NI64), &X60QconstRefTempX60Qh_1073);
                    memSizeX60Qh_1067 = X60QconstRefTempX60Qh_1073;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1075;}
                    ;
                    XC2QXB4QczX60Qh_1074: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1058))) {
                      goto XC2QXB4QceX60Qh_1076;}
                    ;
                    XC2QXB4QctX60Qh_1075: ;
                    {
                      memSizeX60Qh_1067 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1076: ;
                    returnLabelX60Qh_1077: ;}}
                void* X60QxX60Qh_1068 = alloc_1_sysvq0asl(memSizeX60Qh_1067);
                X60Qx_357 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1058, .data_0 = ((NI64*)X60QxX60Qh_1068)}
                ;
                if  ((!(X60Qx_357.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1069 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_357.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1067);}
                ;}
              ;
              returnLabelX60Qh_1070: ;}}
          NI64 iX60Qh_1059 = IL64(0);
          if  (iX60Qh_1059 < X60Qx_357.len_0) {
            while  (NIM_TRUE) {
              X60Qx_357.data_0[iX60Qh_1059] = aX60Qh_1056.data_0[iX60Qh_1059];
              iX60Qh_1059 = ((NI64)(iX60Qh_1059 + IL64(1)));
              if (!(iX60Qh_1059 < X60Qx_357.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1060: ;
          returnLabelX60Qh_1061: ;}}
      returnLabelX60Qh_1053: ;}}
  NI64 X60Qx_358;
  {
    {
      X60Qx_358 = X60Qx_357.len_0;
      returnLabelX60Qh_1080: ;}}
  if  (X60Qx_358 == IL64(0)) {
    {
      string_0_sysvq0asl X60Qdc_13 = name_2_opsouyxpu(op_3);
      NI64 X60Qx_359 = len_4_sysvq0asl(X60Qdc_13);
      string_0_sysvq0asl X60Qdc_14 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_359 + IL64(35))));
      add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
        .bytes_0 = 7597131072125559294ull, .more_0 = (&strlit_0_I15505445510345859961_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_14), X60Qdc_13);
      add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
        .bytes_0 = 2336912048437272830ull, .more_0 = (&strlit_0_I8165406339032822204_cpuy20tdr1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_14);
      if  (X60QcanRaise_2) {
        result_38.fld_0 = X60QcanRaise_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_14);
        nimStrDestroy(X60Qdc_13);
        {
          {
            if  ((!(X60Qx_357.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1082 = IL64(0);
                XC2QXB4QlxX60Qh_1083: ;
                NB8 fencedX60Qh_1084;
                {
                  {
                    fencedX60Qh_1084 = NIM_FALSE;
                    returnLabelX60Qh_1087: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_357.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1084);}}
            ;
            returnLabelX60Qh_1085: ;}}
        exc_0_sysvq0asl = X60QexitExc_106;
        return result_38;}
      ;
      nimStrDestroy(X60Qdc_14);
      nimStrDestroy(X60Qdc_13);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_360;
  {
    {
      {
        {
          (*(&X60Qx_360)).len_0 = IL64(0);
          (*(&X60Qx_360)).data_0 = NIM_NIL;
          returnLabelX60Qh_1092: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1093 = (*(*a_15.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1095;
          {
            {
              X60QxX60Qh_1095 = aX60Qh_1093.len_0;
              returnLabelX60Qh_1101: ;}}
          {
            {
              if  (X60QxX60Qh_1095 == IL64(0)) {
                X60Qx_360 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1095, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1104;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1110;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1095, sizeof(NI64), &X60QconstRefTempX60Qh_1110);
                    memSizeX60Qh_1104 = X60QconstRefTempX60Qh_1110;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1112;}
                    ;
                    XC2QXB4QczX60Qh_1111: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1095))) {
                      goto XC2QXB4QceX60Qh_1113;}
                    ;
                    XC2QXB4QctX60Qh_1112: ;
                    {
                      memSizeX60Qh_1104 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1113: ;
                    returnLabelX60Qh_1114: ;}}
                void* X60QxX60Qh_1105 = alloc_1_sysvq0asl(memSizeX60Qh_1104);
                X60Qx_360 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1095, .data_0 = ((NI64*)X60QxX60Qh_1105)}
                ;
                if  ((!(X60Qx_360.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1106 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_360.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1104);}
                ;}
              ;
              returnLabelX60Qh_1107: ;}}
          NI64 iX60Qh_1096 = IL64(0);
          if  (iX60Qh_1096 < X60Qx_360.len_0) {
            while  (NIM_TRUE) {
              X60Qx_360.data_0[iX60Qh_1096] = aX60Qh_1093.data_0[iX60Qh_1096];
              iX60Qh_1096 = ((NI64)(iX60Qh_1096 + IL64(1)));
              if (!(iX60Qh_1096 < X60Qx_360.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1097: ;
          returnLabelX60Qh_1098: ;}}
      returnLabelX60Qh_1090: ;}}
  NI64 X60Qx_361;
  {
    {
      X60Qx_361 = X60Qx_360.len_0;
      returnLabelX60Qh_1117: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_362 = axisIndex_0_shahzjeb5(axis_0, X60Qx_361);
  if  (X60Qx_362.fld_0) {
    result_38.fld_0 = X60Qx_362.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  ((!(X60Qx_360.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1119 = IL64(0);
            XC2QXB4QlxX60Qh_1120: ;
            NB8 fencedX60Qh_1121;
            {
              {
                fencedX60Qh_1121 = NIM_FALSE;
                returnLabelX60Qh_1124: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_360.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1121);}}
        ;
        returnLabelX60Qh_1122: ;}}
    {
      {
        if  ((!(X60Qx_357.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1126 = IL64(0);
            XC2QXB4QlxX60Qh_1127: ;
            NB8 fencedX60Qh_1128;
            {
              {
                fencedX60Qh_1128 = NIM_FALSE;
                returnLabelX60Qh_1131: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_357.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1128);}}
        ;
        returnLabelX60Qh_1129: ;}}
    exc_0_sysvq0asl = X60QexitExc_107;
    return result_38;}
  ;
  TapeArray_0_tap0nnptj1 X60Qxc_41;
  {
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QxX60Qh_1134;
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_1136 = a_15.place_0;
        {
          if  (srcX60Qh_1136) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_1136).r_00));}
          ;
          X60QxX60Qh_1134 = srcX60Qh_1136;
          returnLabelX60Qh_1138: ;}}
      X60Qxc_41.place_0 = X60QxX60Qh_1134;
      returnLabelX60Qh_1135: ;}}
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_363 = atQ_0_I8j9hpo1_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1){
    .a = {
      X60Qxc_41}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_364 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      axis_0}}
  );
  DType_0_dtyez3dct1 X60Qx_365;
  {
    {
      X60Qx_365 = (*(*a_15.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_1141: ;}}
  DType_0_dtyez3dct1 X60Qx_366 = resultDType_2_opsouyxpu(op_3, X60Qx_365);
  seq_0_Iotb7mc_alg6wab0a X60Qx_367;
  {
    {
      {
        {
          (*(&X60Qx_367)).len_0 = IL64(0);
          (*(&X60Qx_367)).data_0 = NIM_NIL;
          returnLabelX60Qh_1146: ;}}
      X60Qx_367 = eQdup_1_Is27omc_alg6wab0a((*(*a_15.place_0).d_00.step_0).d_00.shape_0);
      returnLabelX60Qh_1144: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_3 = record_0_tap0nnptj1(IL64(2), X60Qx_363, X60Qx_364, NIM_FALSE, op_3, X60Qx_366, X60Qx_367);
  if  (X60QcanRaise_3.fld_0) {
    result_38.fld_0 = X60QcanRaise_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_367);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_364);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_363);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_360);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_357);
    exc_0_sysvq0asl = X60QexitExc_108;
    return result_38;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_100 = (&result_38.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_100));
  (*X60Qlhs_100) = X60QcanRaise_3.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_3.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_3);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_367);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_364);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_363);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_360);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_357);
  exc_0_sysvq0asl = X60QexitExc_109;
  return result_38;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 join_0_tap0nnptj1(seq_0_Ic0k024_dis5o5k5u1 parts_0, NI64 axis_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_39;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_1149 = (&(*(&result_39)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_1151 = (&(*destX60Qh_1149).place_0);
            {
              (*destX60Qh_1151) = NIM_NIL;
              returnLabelX60Qh_1152: ;}}
          returnLabelX60Qh_1150: ;}}
      returnLabelX60Qh_1148: ;}}
  result_39.fld_0 = IL64(0);
  seq_0_Iysn62v1_con0ljxz8 shapes_0;
  {
    {
      shapes_0 = (seq_0_Iysn62v1_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1158: ;}}
  openArray_0_Is1cpu01_tap0nnptj1 X60Qx_368;
  {
    {
      TapeArray_0_tap0nnptj1* X60QxX60Qh_1168;
      {
        {
          X60QxX60Qh_1168 = (*(&parts_0)).data_0;
          returnLabelX60Qh_1172: ;}}
      X60Qx_368 = (openArray_0_Is1cpu01_tap0nnptj1){
        .a_0 = X60QxX60Qh_1168, .len_0 = (*(&parts_0)).len_0}
      ;
      returnLabelX60Qh_1169: ;}}
  {
    NI64 X60Qii_275 = IL64(0);
    NI64 X60Qii_276;
    {
      {
        X60Qii_276 = X60Qx_368.len_0;
        returnLabelX60Qh_1175: ;}}
    if  (X60Qii_275 < X60Qii_276) {
      while  (NIM_TRUE) {
        {
          TapeArray_0_tap0nnptj1* X60Qii_277;
          {
            {
              X60Qii_277 = (&X60Qx_368.a_0[X60Qii_275]);
              returnLabelX60Qh_1179: ;}}
          {
            DType_0_dtyez3dct1 X60Qii_279;
            {
              {
                X60Qii_279 = (*(*(*X60Qii_277).place_0).d_00.step_0).d_00.dtype_0;
                returnLabelX60Qh_1182: ;}}
            TapeArray_0_tap0nnptj1* X60Qii_280;
            {
              {
                if  ((!(IL64(0) < (*(&parts_0)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= IL64(0)))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qii_280 = (&(*(&(*(&parts_0)))).data_0[IL64(0)]);
                    returnLabelX60Qh_1190: ;}}
                returnLabelX60Qh_1186: ;}}
            DType_0_dtyez3dct1 X60Qii_281;
            {
              {
                X60Qii_281 = (*(*(*X60Qii_280).place_0).d_00.step_0).d_00.dtype_0;
                returnLabelX60Qh_1193: ;}}
            if  ((!(X60Qii_279 == X60Qii_281))) {
              {
                TapeArray_0_tap0nnptj1* X60Qii_282;
                {
                  {
                    if  ((!(IL64(0) < (*(&parts_0)).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= IL64(0)))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    {
                      {
                        X60Qii_282 = (&(*(&(*(&parts_0)))).data_0[IL64(0)]);
                        returnLabelX60Qh_1201: ;}}
                    returnLabelX60Qh_1197: ;}}
                DType_0_dtyez3dct1 X60Qii_283;
                {
                  {
                    X60Qii_283 = (*(*(*X60Qii_282).place_0).d_00.step_0).d_00.dtype_0;
                    returnLabelX60Qh_1204: ;}}
                string_0_sysvq0asl X60Qii_284 = name_0_dtyez3dct1(X60Qii_283);
                DType_0_dtyez3dct1 X60Qii_285;
                {
                  {
                    X60Qii_285 = (*(*(*X60Qii_277).place_0).d_00.step_0).d_00.dtype_0;
                    returnLabelX60Qh_1207: ;}}
                string_0_sysvq0asl X60Qii_286 = name_0_dtyez3dct1(X60Qii_285);
                NI64 X60Qii_287 = len_4_sysvq0asl(X60Qii_284);
                NI64 X60Qii_288 = len_4_sysvq0asl(X60Qii_286);
                string_0_sysvq0asl X60Qii_289 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_287 + X60Qii_288)) + IL64(33))));
                add_2_sysvq0asl((&X60Qii_289), (string_0_sysvq0asl){
                  .bytes_0 = 2338601186194580478ull, .more_0 = (&strlit_0_I4848423354398759182_cpuy20tdr1)}
                );
                add_2_sysvq0asl((&X60Qii_289), X60Qii_284);
                add_2_sysvq0asl((&X60Qii_289), (string_0_sysvq0asl){
                  .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_289), X60Qii_286);
                add_2_sysvq0asl((&X60Qii_289), (string_0_sysvq0asl){
                  .bytes_0 = 8462097074047361278ull, .more_0 = (&strlit_0_I2863024547475521576_cpuy20tdr1)}
                );
                ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qii_289);
                if  (X60QcanRaise_0) {
                  result_39.fld_0 = X60QcanRaise_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  nimStrDestroy(X60Qii_289);
                  nimStrDestroy(X60Qii_286);
                  nimStrDestroy(X60Qii_284);
                  {
                    {
                      if  ((!(shapes_0.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_1209 = IL64(0);
                          if  (iX60Qh_1209 < shapes_0.len_0) {
                            while  (NIM_TRUE) {
                              {
                                {
                                  seq_0_Iotb7mc_alg6wab0a sX60Qh_1213 = shapes_0.data_0[iX60Qh_1209];
                                  {
                                    if  ((!(sX60Qh_1213.data_0 == NIM_NIL))) {
                                      {
                                        NI64 iX60Qh_1214 = IL64(0);
                                        XC2QXB4QlxX60Qh_1215: ;
                                        NB8 fencedX60Qh_1216;
                                        {
                                          {
                                            fencedX60Qh_1216 = NIM_FALSE;
                                            returnLabelX60Qh_1219: ;}}
                                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1213.data_0)));
                                        seqFenceExit_0_sysvq0asl(fencedX60Qh_1216);}}
                                    ;
                                    returnLabelX60Qh_1217: ;}}
                                iX60Qh_1209 = ((NI64)(iX60Qh_1209 + IL64(1)));}
                              if (!(iX60Qh_1209 < shapes_0.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_1210: ;
                          NB8 fencedX60Qh_1211;
                          {
                            {
                              fencedX60Qh_1211 = NIM_FALSE;
                              returnLabelX60Qh_1221: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)shapes_0.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_1211);}}
                      ;
                      returnLabelX60Qh_1212: ;}}
                  exc_0_sysvq0asl = X60QexitExc_110;
                  return result_39;}
                ;
                nimStrDestroy(X60Qii_289);
                nimStrDestroy(X60Qii_286);
                nimStrDestroy(X60Qii_284);}}
            ;
            seq_0_Iotb7mc_alg6wab0a X60Qii_290;
            {
              TapeArray_0_tap0nnptj1 aX60Qh_1222 = (*X60Qii_277);
              {
                {
                  {
                    (*(&X60Qii_290)).len_0 = IL64(0);
                    (*(&X60Qii_290)).data_0 = NIM_NIL;
                    returnLabelX60Qh_1226: ;}}
                {
                  seq_0_Iotb7mc_alg6wab0a aX60Qh_1227 = (*(*aX60Qh_1222.place_0).d_00.step_0).d_00.shape_0;
                  {
                    NI64 X60QxX60Qh_1229;
                    {
                      {
                        X60QxX60Qh_1229 = aX60Qh_1227.len_0;
                        returnLabelX60Qh_1235: ;}}
                    {
                      {
                        if  (X60QxX60Qh_1229 == IL64(0)) {
                          X60Qii_290 = (seq_0_Iotb7mc_alg6wab0a){
                            .len_0 = X60QxX60Qh_1229, .data_0 = NIM_NIL}
                          ;}
                        else {
                          NI64 memSizeX60Qh_1238;
                          {
                            {
                              NI64 X60QconstRefTempX60Qh_1244;
                              LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1229, sizeof(NI64), &X60QconstRefTempX60Qh_1244);
                              memSizeX60Qh_1238 = X60QconstRefTempX60Qh_1244;
                              if  (LENGC_OVF_) {
                                goto XC2QXB4QctX60Qh_1246;}
                              ;
                              XC2QXB4QczX60Qh_1245: ;
                              if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1229))) {
                                goto XC2QXB4QceX60Qh_1247;}
                              ;
                              XC2QXB4QctX60Qh_1246: ;
                              {
                                memSizeX60Qh_1238 = ((NI64)IL64(9223372036854775807));}
                              XC2QXB4QceX60Qh_1247: ;
                              returnLabelX60Qh_1248: ;}}
                          void* X60QxX60Qh_1239 = alloc_1_sysvq0asl(memSizeX60Qh_1238);
                          X60Qii_290 = (seq_0_Iotb7mc_alg6wab0a){
                            .len_0 = X60QxX60Qh_1229, .data_0 = ((NI64*)X60QxX60Qh_1239)}
                          ;
                          if  ((!(X60Qii_290.data_0 == NIM_NIL))) {
                            string_0_sysvq0asl X60QxX60Qh_1240 = (string_0_sysvq0asl){
                              .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                            ;}
                          else {
                            X60Qii_290.len_0 = IL64(0);
                            oomHandler_0_sysvq0asl(memSizeX60Qh_1238);}
                          ;}
                        ;
                        returnLabelX60Qh_1241: ;}}
                    NI64 iX60Qh_1230 = IL64(0);
                    if  (iX60Qh_1230 < X60Qii_290.len_0) {
                      while  (NIM_TRUE) {
                        X60Qii_290.data_0[iX60Qh_1230] = aX60Qh_1227.data_0[iX60Qh_1230];
                        iX60Qh_1230 = ((NI64)(iX60Qh_1230 + IL64(1)));
                        if (!(iX60Qh_1230 < X60Qii_290.len_0)) break;}}
                    ;
                    XC2QXB4QlxX60Qh_1231: ;
                    returnLabelX60Qh_1232: ;}}
                returnLabelX60Qh_1224: ;}}
            seq_0_Iotb7mc_alg6wab0a X60Qtmp_101 = X60Qii_290;
            add_0_Idj7cdl_con0ljxz8((&shapes_0), X60Qtmp_101);}
          X60Qii_275 = ((NI64)(X60Qii_275 + IL64(1)));}
        {
          {
            X60Qii_276 = X60Qx_368.len_0;
            returnLabelX60Qh_1251: ;}}
        if (!(X60Qii_275 < X60Qii_276)) break;}}
    ;
    X60Qii_278: ;}
  XC2QXB4Qlx_1: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_378 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      axis_1}}
  );
  TapeArray_0_tap0nnptj1* X60Qx_379 = getQ_8_Io7cyou_tap0nnptj1((&parts_0), IL64(0));
  DType_0_dtyez3dct1 X60Qx_380 = dtype_0_tap0nnptj1((*X60Qx_379));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_381 = concatShape_0_shahzjeb5(shapes_0, axis_1);
  if  (X60Qx_381.fld_0) {
    result_39.fld_0 = X60Qx_381.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_381.fld_1);
        returnLabelX60Qh_1253: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_378);
    eQdestroy_1_Il9fjhi1_con0ljxz8(shapes_0);
    exc_0_sysvq0asl = X60QexitExc_111;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_1 = record_0_tap0nnptj1(IL64(3), parts_0, X60Qx_378, NIM_FALSE, IL64(0), X60Qx_380, X60Qx_381.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_39.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1.fld_1);
        returnLabelX60Qh_1255: ;}}
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_381);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_378);
    eQdestroy_1_Il9fjhi1_con0ljxz8(shapes_0);
    exc_0_sysvq0asl = X60QexitExc_112;
    return result_39;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_102 = (&result_39.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_102));
  (*X60Qlhs_102) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_381);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_378);
  eQdestroy_1_Il9fjhi1_con0ljxz8(shapes_0);
  exc_0_sysvq0asl = X60QexitExc_113;
  return result_39;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 take_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_16, TapeArray_0_tap0nnptj1 indices_0, NI64 axis_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_40;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&result_40));
  result_40.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_382 = dtype_0_tap0nnptj1(indices_0);
  if  (X60Qx_382 == IL64(0)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 step_4 = now_0_tap0nnptj1(indices_0);
      if  (step_4.fld_0) {
        result_40.fld_0 = step_4.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(step_4);
        exc_0_sysvq0asl = X60QexitExc_114;
        return result_40;}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = run_0_tap0nnptj1(step_4.fld_1);
      if  (X60QcanRaise_0) {
        result_40.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(step_4);
        exc_0_sysvq0asl = X60QexitExc_115;
        return result_40;}
      ;
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* mask_1 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*step_4.fld_1).d_00.held_0);
      seq_0_Iotb7mc_alg6wab0a X60Qx_383 = shape_0_cpuy20tdr1(mask_1);
      NI64 n_2 = size_0_val65rcmq1(X60Qx_383);
      {
        seq_0_Iotb7mc_alg6wab0a X60Qx_386 = shape_0_cpuy20tdr1(mask_1);
        NI64 X60Qx_387 = len_3_I12oavy1_alg6wab0a(X60Qx_386);
        if  ((!(X60Qx_387 == IL64(1)))) {
          {
            goto X60QL_385;}}
        ;
        {
          seq_0_Iotb7mc_alg6wab0a X60Qx_388 = shape_0_tap0nnptj1(a_16);
          seq_0_Iotb7mc_alg6wab0a X60Qx_389 = shape_0_tap0nnptj1(a_16);
          NI64 X60Qx_390 = len_3_I12oavy1_alg6wab0a(X60Qx_389);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_391 = axisIndex_0_shahzjeb5(axis_2, X60Qx_390);
          if  (X60Qx_391.fld_0) {
            result_40.fld_0 = X60Qx_391.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_389);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_388);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_386);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_383);
            eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(mask_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(step_4);
            exc_0_sysvq0asl = X60QexitExc_116;
            return result_40;}
          ;
          NI64* X60Qx_392 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_388), X60Qx_391.fld_1);
          if  (n_2 == (*X60Qx_392)) {
            {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_389);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_388);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_386);
              exc_0_sysvq0asl = X60QexitExc_117;
              goto X60QL_384;}}
          ;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_389);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_388);}
        X60QL_385: ;
        seq_0_Iotb7mc_alg6wab0a X60Qx_393 = shape_0_cpuy20tdr1(mask_1);
        string_0_sysvq0asl X60Qdc_18 = shapeText_0_val65rcmq1(X60Qx_393);
        seq_0_Iotb7mc_alg6wab0a X60Qx_394 = shape_0_tap0nnptj1(a_16);
        seq_0_Iotb7mc_alg6wab0a X60Qx_395 = shape_0_tap0nnptj1(a_16);
        NI64 X60Qx_396 = len_3_I12oavy1_alg6wab0a(X60Qx_395);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_397 = axisIndex_0_shahzjeb5(axis_2, X60Qx_396);
        if  (X60Qx_397.fld_0) {
          result_40.fld_0 = X60Qx_397.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_395);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_394);
          nimStrDestroy(X60Qdc_18);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_393);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_386);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_383);
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(mask_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(step_4);
          exc_0_sysvq0asl = X60QexitExc_118;
          return result_40;}
        ;
        NI64* X60Qx_398 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_394), X60Qx_397.fld_1);
        string_0_sysvq0asl X60Qdc_19 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_398));
        NI64 X60Qx_399 = len_4_sysvq0asl(X60Qdc_18);
        NI64 X60Qx_400 = len_4_sysvq0asl(X60Qdc_19);
        string_0_sysvq0asl X60Qdc_20 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_399 + X60Qx_400)) + IL64(38))));
        add_2_sysvq0asl((&X60Qdc_20), (string_0_sysvq0asl){
          .bytes_0 = 2336087694001594878ull, .more_0 = (&strlit_0_I7277705501484823792_cpuy20tdr1)}
        );
        add_2_sysvq0asl((&X60Qdc_20), X60Qdc_18);
        add_2_sysvq0asl((&X60Qdc_20), (string_0_sysvq0asl){
          .bytes_0 = 2336912048571490558ull, .more_0 = (&strlit_0_I5333024260538514483_braz3ue8c)}
        );
        add_2_sysvq0asl((&X60Qdc_20), X60Qdc_19);
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_20);
        if  (X60QcanRaise_1) {
          result_40.fld_0 = X60QcanRaise_1;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qdc_20);
          nimStrDestroy(X60Qdc_19);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_395);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_394);
          nimStrDestroy(X60Qdc_18);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_393);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_386);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_383);
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(mask_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(step_4);
          exc_0_sysvq0asl = X60QexitExc_119;
          return result_40;}
        ;
        nimStrDestroy(X60Qdc_20);
        nimStrDestroy(X60Qdc_19);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_395);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_394);
        nimStrDestroy(X60Qdc_18);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_393);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_386);}
      X60QL_384: ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_401 = trues_0_cpuy20tdr1(mask_1);
      if  (X60Qx_401.fld_0) {
        result_40.fld_0 = X60Qx_401.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_401);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_383);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(mask_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(step_4);
        exc_0_sysvq0asl = X60QexitExc_120;
        return result_40;}
      ;
      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_402 = holding_0_tap0nnptj1(X60Qx_401.fld_1);
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_403 = whole_0_tap0nnptj1(X60Qx_402);
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_104 = X60Qx_403;
      eQwasmovedQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_403));
      TapeArray_0_tap0nnptj1 X60Qtmp_103 = (TapeArray_0_tap0nnptj1){
        .place_0 = X60Qtmp_104}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60Qx_404 = take_0_tap0nnptj1(a_16, X60Qtmp_103, axis_2);
      if  (X60Qx_404.fld_0) {
        result_40.fld_0 = X60Qx_404.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_404);
        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_103);
        eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_403);
        eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_402);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_401);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_383);
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(mask_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(step_4);
        exc_0_sysvq0asl = X60QexitExc_121;
        return result_40;}
      ;
      TapeArray_0_tap0nnptj1 X60Qtmp_105 = X60Qx_404.fld_1;
      eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_404.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(result_40);
      result_40 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_105}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_404);
      eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_103);
      eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_403);
      eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_402);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qx_401);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_383);
      eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(mask_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(step_4);
      exc_0_sysvq0asl = X60QexitExc_122;
      return result_40;}}
  ;
  DType_0_dtyez3dct1 X60Qx_405 = dtype_0_tap0nnptj1(indices_0);
  NB8 X60Qx_406 = isInteger_0_dtyez3dct1(X60Qx_405);
  if  ((!X60Qx_406)) {
    {
      DType_0_dtyez3dct1 X60Qx_407 = dtype_0_tap0nnptj1(indices_0);
      string_0_sysvq0asl X60Qx_408 = name_0_dtyez3dct1(X60Qx_407);
      string_0_sysvq0asl X60Qx_409 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 7306085893296513534ull, .more_0 = (&strlit_0_I14706395750274930661_tap0nnptj1)}
      , X60Qx_408);
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qx_409);
      if  (X60QcanRaise_2) {
        result_40.fld_0 = X60QcanRaise_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_409);
        nimStrDestroy(X60Qx_408);
        exc_0_sysvq0asl = X60QexitExc_123;
        return result_40;}
      ;
      nimStrDestroy(X60Qx_409);
      nimStrDestroy(X60Qx_408);}}
  ;
  TapeArray_0_tap0nnptj1 X60Qxc_42 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(a_16);
  TapeArray_0_tap0nnptj1 X60Qxc_43 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(indices_0);
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_410 = atQ_0_Ibxq5la_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1){
    .a = {
      X60Qxc_42, X60Qxc_43}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_411 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      axis_2}}
  );
  DType_0_dtyez3dct1 X60Qx_412 = dtype_0_tap0nnptj1(a_16);
  seq_0_Iotb7mc_alg6wab0a X60Qx_413 = shape_0_tap0nnptj1(a_16);
  seq_0_Iotb7mc_alg6wab0a X60Qx_414 = shape_0_tap0nnptj1(indices_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_415 = takeShape_0_shahzjeb5(X60Qx_413, X60Qx_414, axis_2);
  if  (X60Qx_415.fld_0) {
    result_40.fld_0 = X60Qx_415.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_415);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_414);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_413);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_411);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_410);
    exc_0_sysvq0asl = X60QexitExc_124;
    return result_40;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_3 = record_0_tap0nnptj1(IL64(4), X60Qx_410, X60Qx_411, NIM_FALSE, IL64(0), X60Qx_412, X60Qx_415.fld_1);
  if  (X60QcanRaise_3.fld_0) {
    result_40.fld_0 = X60QcanRaise_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_415);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_414);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_413);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_411);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_410);
    exc_0_sysvq0asl = X60QexitExc_125;
    return result_40;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_106 = (&result_40.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_106));
  (*X60Qlhs_106) = X60QcanRaise_3.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_3.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_3);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_415);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_414);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_413);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_411);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_410);
  exc_0_sysvq0asl = X60QexitExc_126;
  return result_40;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 sort_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_17, NI64 axis_3, NB8 descending_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_41;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_1258 = (&(*(&result_41)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_1260 = (&(*destX60Qh_1258).place_0);
            {
              (*destX60Qh_1260) = NIM_NIL;
              returnLabelX60Qh_1261: ;}}
          returnLabelX60Qh_1259: ;}}
      returnLabelX60Qh_1257: ;}}
  result_41.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_416;
  {
    {
      {
        {
          (*(&X60Qx_416)).len_0 = IL64(0);
          (*(&X60Qx_416)).data_0 = NIM_NIL;
          returnLabelX60Qh_1266: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1267 = (*(*a_17.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1269;
          {
            {
              X60QxX60Qh_1269 = aX60Qh_1267.len_0;
              returnLabelX60Qh_1275: ;}}
          {
            {
              if  (X60QxX60Qh_1269 == IL64(0)) {
                X60Qx_416 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1269, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1278;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1284;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1269, sizeof(NI64), &X60QconstRefTempX60Qh_1284);
                    memSizeX60Qh_1278 = X60QconstRefTempX60Qh_1284;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1286;}
                    ;
                    XC2QXB4QczX60Qh_1285: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1269))) {
                      goto XC2QXB4QceX60Qh_1287;}
                    ;
                    XC2QXB4QctX60Qh_1286: ;
                    {
                      memSizeX60Qh_1278 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1287: ;
                    returnLabelX60Qh_1288: ;}}
                void* X60QxX60Qh_1279 = alloc_1_sysvq0asl(memSizeX60Qh_1278);
                X60Qx_416 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1269, .data_0 = ((NI64*)X60QxX60Qh_1279)}
                ;
                if  ((!(X60Qx_416.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1280 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_416.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1278);}
                ;}
              ;
              returnLabelX60Qh_1281: ;}}
          NI64 iX60Qh_1270 = IL64(0);
          if  (iX60Qh_1270 < X60Qx_416.len_0) {
            while  (NIM_TRUE) {
              X60Qx_416.data_0[iX60Qh_1270] = aX60Qh_1267.data_0[iX60Qh_1270];
              iX60Qh_1270 = ((NI64)(iX60Qh_1270 + IL64(1)));
              if (!(iX60Qh_1270 < X60Qx_416.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1271: ;
          returnLabelX60Qh_1272: ;}}
      returnLabelX60Qh_1264: ;}}
  NI64 X60Qx_417;
  {
    {
      X60Qx_417 = X60Qx_416.len_0;
      returnLabelX60Qh_1291: ;}}
  if  (X60Qx_417 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 2338619929510568446ull, .more_0 = (&strlit_0_I16504084431488352179_cpuy20tdr1)}
      );
      if  (X60QcanRaise_0) {
        result_41.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            if  ((!(X60Qx_416.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1293 = IL64(0);
                XC2QXB4QlxX60Qh_1294: ;
                NB8 fencedX60Qh_1295;
                {
                  {
                    fencedX60Qh_1295 = NIM_FALSE;
                    returnLabelX60Qh_1298: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_416.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1295);}}
            ;
            returnLabelX60Qh_1296: ;}}
        exc_0_sysvq0asl = X60QexitExc_127;
        return result_41;}
      ;}}
  ;
  DType_0_dtyez3dct1 X60Qx_418;
  {
    {
      X60Qx_418 = (*(*a_17.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_1301: ;}}
  NB8 X60Qx_419 = isComplex_0_dtyez3dct1(X60Qx_418);
  if  (X60Qx_419) {
    {
      DType_0_dtyez3dct1 X60Qx_420;
      {
        {
          X60Qx_420 = (*(*a_17.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_1304: ;}}
      string_0_sysvq0asl X60Qx_421 = refusal_0_opsouyxpu((string_0_sysvq0asl){
        .bytes_0 = 500136112900ull, .more_0 = NIM_NIL}
      , X60Qx_420);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_421);
      if  (X60QcanRaise_1) {
        result_41.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_421);
        {
          {
            if  ((!(X60Qx_416.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1306 = IL64(0);
                XC2QXB4QlxX60Qh_1307: ;
                NB8 fencedX60Qh_1308;
                {
                  {
                    fencedX60Qh_1308 = NIM_FALSE;
                    returnLabelX60Qh_1311: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_416.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1308);}}
            ;
            returnLabelX60Qh_1309: ;}}
        exc_0_sysvq0asl = X60QexitExc_128;
        return result_41;}
      ;
      nimStrDestroy(X60Qx_421);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_422;
  {
    {
      {
        {
          (*(&X60Qx_422)).len_0 = IL64(0);
          (*(&X60Qx_422)).data_0 = NIM_NIL;
          returnLabelX60Qh_1316: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1317 = (*(*a_17.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1319;
          {
            {
              X60QxX60Qh_1319 = aX60Qh_1317.len_0;
              returnLabelX60Qh_1325: ;}}
          {
            {
              if  (X60QxX60Qh_1319 == IL64(0)) {
                X60Qx_422 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1319, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1328;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1334;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1319, sizeof(NI64), &X60QconstRefTempX60Qh_1334);
                    memSizeX60Qh_1328 = X60QconstRefTempX60Qh_1334;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1336;}
                    ;
                    XC2QXB4QczX60Qh_1335: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1319))) {
                      goto XC2QXB4QceX60Qh_1337;}
                    ;
                    XC2QXB4QctX60Qh_1336: ;
                    {
                      memSizeX60Qh_1328 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1337: ;
                    returnLabelX60Qh_1338: ;}}
                void* X60QxX60Qh_1329 = alloc_1_sysvq0asl(memSizeX60Qh_1328);
                X60Qx_422 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1319, .data_0 = ((NI64*)X60QxX60Qh_1329)}
                ;
                if  ((!(X60Qx_422.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1330 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_422.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1328);}
                ;}
              ;
              returnLabelX60Qh_1331: ;}}
          NI64 iX60Qh_1320 = IL64(0);
          if  (iX60Qh_1320 < X60Qx_422.len_0) {
            while  (NIM_TRUE) {
              X60Qx_422.data_0[iX60Qh_1320] = aX60Qh_1317.data_0[iX60Qh_1320];
              iX60Qh_1320 = ((NI64)(iX60Qh_1320 + IL64(1)));
              if (!(iX60Qh_1320 < X60Qx_422.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1321: ;
          returnLabelX60Qh_1322: ;}}
      returnLabelX60Qh_1314: ;}}
  NI64 X60Qx_423;
  {
    {
      X60Qx_423 = X60Qx_422.len_0;
      returnLabelX60Qh_1341: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_424 = axisIndex_0_shahzjeb5(axis_3, X60Qx_423);
  if  (X60Qx_424.fld_0) {
    result_41.fld_0 = X60Qx_424.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  ((!(X60Qx_422.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1343 = IL64(0);
            XC2QXB4QlxX60Qh_1344: ;
            NB8 fencedX60Qh_1345;
            {
              {
                fencedX60Qh_1345 = NIM_FALSE;
                returnLabelX60Qh_1348: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_422.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1345);}}
        ;
        returnLabelX60Qh_1346: ;}}
    {
      {
        if  ((!(X60Qx_416.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1350 = IL64(0);
            XC2QXB4QlxX60Qh_1351: ;
            NB8 fencedX60Qh_1352;
            {
              {
                fencedX60Qh_1352 = NIM_FALSE;
                returnLabelX60Qh_1355: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_416.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1352);}}
        ;
        returnLabelX60Qh_1353: ;}}
    exc_0_sysvq0asl = X60QexitExc_129;
    return result_41;}
  ;
  TapeArray_0_tap0nnptj1 X60Qxc_44;
  {
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QxX60Qh_1358;
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_1360 = a_17.place_0;
        {
          if  (srcX60Qh_1360) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_1360).r_00));}
          ;
          X60QxX60Qh_1358 = srcX60Qh_1360;
          returnLabelX60Qh_1362: ;}}
      X60Qxc_44.place_0 = X60QxX60Qh_1358;
      returnLabelX60Qh_1359: ;}}
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_425 = atQ_0_I8j9hpo1_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1){
    .a = {
      X60Qxc_44}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_426 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      axis_3}}
  );
  DType_0_dtyez3dct1 X60Qx_427 = dtype_0_tap0nnptj1(a_17);
  seq_0_Iotb7mc_alg6wab0a X60Qx_428 = shape_0_tap0nnptj1(a_17);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_2 = record_0_tap0nnptj1(IL64(5), X60Qx_425, X60Qx_426, descending_0, IL64(0), X60Qx_427, X60Qx_428);
  if  (X60QcanRaise_2.fld_0) {
    result_41.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          TapeArray_0_tap0nnptj1 destX60Qh_1365 = X60QcanRaise_2.fld_1;
          {
            eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1365.place_0);
            returnLabelX60Qh_1366: ;}}
        returnLabelX60Qh_1364: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_428);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_426);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_425);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_422);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_416);
    exc_0_sysvq0asl = X60QexitExc_130;
    return result_41;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_107 = (&result_41.fld_1);
  {
    TapeArray_0_tap0nnptj1 destX60Qh_1367 = (*X60Qlhs_107);
    {
      eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1367.place_0);
      returnLabelX60Qh_1368: ;}}
  (*X60Qlhs_107) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_428);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_426);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_425);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_422);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_416);
  exc_0_sysvq0asl = X60QexitExc_131;
  return result_41;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 argsort_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_18, NI64 axis_4, NB8 descending_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_42;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_1371 = (&(*(&result_42)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_1373 = (&(*destX60Qh_1371).place_0);
            {
              (*destX60Qh_1373) = NIM_NIL;
              returnLabelX60Qh_1374: ;}}
          returnLabelX60Qh_1372: ;}}
      returnLabelX60Qh_1370: ;}}
  result_42.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_429;
  {
    {
      {
        {
          (*(&X60Qx_429)).len_0 = IL64(0);
          (*(&X60Qx_429)).data_0 = NIM_NIL;
          returnLabelX60Qh_1379: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1380 = (*(*a_18.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1382;
          {
            {
              X60QxX60Qh_1382 = aX60Qh_1380.len_0;
              returnLabelX60Qh_1388: ;}}
          {
            {
              if  (X60QxX60Qh_1382 == IL64(0)) {
                X60Qx_429 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1382, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1391;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1397;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1382, sizeof(NI64), &X60QconstRefTempX60Qh_1397);
                    memSizeX60Qh_1391 = X60QconstRefTempX60Qh_1397;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1399;}
                    ;
                    XC2QXB4QczX60Qh_1398: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1382))) {
                      goto XC2QXB4QceX60Qh_1400;}
                    ;
                    XC2QXB4QctX60Qh_1399: ;
                    {
                      memSizeX60Qh_1391 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1400: ;
                    returnLabelX60Qh_1401: ;}}
                void* X60QxX60Qh_1392 = alloc_1_sysvq0asl(memSizeX60Qh_1391);
                X60Qx_429 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1382, .data_0 = ((NI64*)X60QxX60Qh_1392)}
                ;
                if  ((!(X60Qx_429.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1393 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_429.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1391);}
                ;}
              ;
              returnLabelX60Qh_1394: ;}}
          NI64 iX60Qh_1383 = IL64(0);
          if  (iX60Qh_1383 < X60Qx_429.len_0) {
            while  (NIM_TRUE) {
              X60Qx_429.data_0[iX60Qh_1383] = aX60Qh_1380.data_0[iX60Qh_1383];
              iX60Qh_1383 = ((NI64)(iX60Qh_1383 + IL64(1)));
              if (!(iX60Qh_1383 < X60Qx_429.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1384: ;
          returnLabelX60Qh_1385: ;}}
      returnLabelX60Qh_1377: ;}}
  NI64 X60Qx_430;
  {
    {
      X60Qx_430 = X60Qx_429.len_0;
      returnLabelX60Qh_1404: ;}}
  if  (X60Qx_430 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 2338619929510568446ull, .more_0 = (&strlit_0_I16504084431488352179_cpuy20tdr1)}
      );
      if  (X60QcanRaise_0) {
        result_42.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            if  ((!(X60Qx_429.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1406 = IL64(0);
                XC2QXB4QlxX60Qh_1407: ;
                NB8 fencedX60Qh_1408;
                {
                  {
                    fencedX60Qh_1408 = NIM_FALSE;
                    returnLabelX60Qh_1411: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_429.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1408);}}
            ;
            returnLabelX60Qh_1409: ;}}
        exc_0_sysvq0asl = X60QexitExc_132;
        return result_42;}
      ;}}
  ;
  DType_0_dtyez3dct1 X60Qx_431;
  {
    {
      X60Qx_431 = (*(*a_18.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_1414: ;}}
  NB8 X60Qx_432 = isComplex_0_dtyez3dct1(X60Qx_431);
  if  (X60Qx_432) {
    {
      DType_0_dtyez3dct1 X60Qx_433;
      {
        {
          X60Qx_433 = (*(*a_18.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_1417: ;}}
      string_0_sysvq0asl X60Qx_434 = refusal_0_opsouyxpu((string_0_sysvq0asl){
        .bytes_0 = 8390891597192126727ull, .more_0 = NIM_NIL}
      , X60Qx_433);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_434);
      if  (X60QcanRaise_1) {
        result_42.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_434);
        {
          {
            if  ((!(X60Qx_429.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1419 = IL64(0);
                XC2QXB4QlxX60Qh_1420: ;
                NB8 fencedX60Qh_1421;
                {
                  {
                    fencedX60Qh_1421 = NIM_FALSE;
                    returnLabelX60Qh_1424: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_429.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1421);}}
            ;
            returnLabelX60Qh_1422: ;}}
        exc_0_sysvq0asl = X60QexitExc_133;
        return result_42;}
      ;
      nimStrDestroy(X60Qx_434);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_435;
  {
    {
      {
        {
          (*(&X60Qx_435)).len_0 = IL64(0);
          (*(&X60Qx_435)).data_0 = NIM_NIL;
          returnLabelX60Qh_1429: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1430 = (*(*a_18.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1432;
          {
            {
              X60QxX60Qh_1432 = aX60Qh_1430.len_0;
              returnLabelX60Qh_1438: ;}}
          {
            {
              if  (X60QxX60Qh_1432 == IL64(0)) {
                X60Qx_435 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1432, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1441;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1447;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1432, sizeof(NI64), &X60QconstRefTempX60Qh_1447);
                    memSizeX60Qh_1441 = X60QconstRefTempX60Qh_1447;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1449;}
                    ;
                    XC2QXB4QczX60Qh_1448: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1432))) {
                      goto XC2QXB4QceX60Qh_1450;}
                    ;
                    XC2QXB4QctX60Qh_1449: ;
                    {
                      memSizeX60Qh_1441 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1450: ;
                    returnLabelX60Qh_1451: ;}}
                void* X60QxX60Qh_1442 = alloc_1_sysvq0asl(memSizeX60Qh_1441);
                X60Qx_435 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1432, .data_0 = ((NI64*)X60QxX60Qh_1442)}
                ;
                if  ((!(X60Qx_435.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1443 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_435.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1441);}
                ;}
              ;
              returnLabelX60Qh_1444: ;}}
          NI64 iX60Qh_1433 = IL64(0);
          if  (iX60Qh_1433 < X60Qx_435.len_0) {
            while  (NIM_TRUE) {
              X60Qx_435.data_0[iX60Qh_1433] = aX60Qh_1430.data_0[iX60Qh_1433];
              iX60Qh_1433 = ((NI64)(iX60Qh_1433 + IL64(1)));
              if (!(iX60Qh_1433 < X60Qx_435.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1434: ;
          returnLabelX60Qh_1435: ;}}
      returnLabelX60Qh_1427: ;}}
  NI64 X60Qx_436;
  {
    {
      X60Qx_436 = X60Qx_435.len_0;
      returnLabelX60Qh_1454: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_437 = axisIndex_0_shahzjeb5(axis_4, X60Qx_436);
  if  (X60Qx_437.fld_0) {
    result_42.fld_0 = X60Qx_437.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_134 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  ((!(X60Qx_435.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1456 = IL64(0);
            XC2QXB4QlxX60Qh_1457: ;
            NB8 fencedX60Qh_1458;
            {
              {
                fencedX60Qh_1458 = NIM_FALSE;
                returnLabelX60Qh_1461: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_435.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1458);}}
        ;
        returnLabelX60Qh_1459: ;}}
    {
      {
        if  ((!(X60Qx_429.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1463 = IL64(0);
            XC2QXB4QlxX60Qh_1464: ;
            NB8 fencedX60Qh_1465;
            {
              {
                fencedX60Qh_1465 = NIM_FALSE;
                returnLabelX60Qh_1468: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_429.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1465);}}
        ;
        returnLabelX60Qh_1466: ;}}
    exc_0_sysvq0asl = X60QexitExc_134;
    return result_42;}
  ;
  TapeArray_0_tap0nnptj1 X60Qxc_45;
  {
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QxX60Qh_1471;
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_1473 = a_18.place_0;
        {
          if  (srcX60Qh_1473) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_1473).r_00));}
          ;
          X60QxX60Qh_1471 = srcX60Qh_1473;
          returnLabelX60Qh_1475: ;}}
      X60Qxc_45.place_0 = X60QxX60Qh_1471;
      returnLabelX60Qh_1472: ;}}
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_438 = atQ_0_I8j9hpo1_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1){
    .a = {
      X60Qxc_45}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_439 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      axis_4}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_440 = shape_0_tap0nnptj1(a_18);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_2 = record_0_tap0nnptj1(IL64(6), X60Qx_438, X60Qx_439, descending_1, IL64(0), IL64(4), X60Qx_440);
  if  (X60QcanRaise_2.fld_0) {
    result_42.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_135 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          TapeArray_0_tap0nnptj1 destX60Qh_1478 = X60QcanRaise_2.fld_1;
          {
            eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1478.place_0);
            returnLabelX60Qh_1479: ;}}
        returnLabelX60Qh_1477: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_440);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_439);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_438);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_435);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_429);
    exc_0_sysvq0asl = X60QexitExc_135;
    return result_42;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_108 = (&result_42.fld_1);
  {
    TapeArray_0_tap0nnptj1 destX60Qh_1480 = (*X60Qlhs_108);
    {
      eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1480.place_0);
      returnLabelX60Qh_1481: ;}}
  (*X60Qlhs_108) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_136 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_440);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_439);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_438);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_435);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_429);
  exc_0_sysvq0asl = X60QexitExc_136;
  return result_42;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 search_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_19, TapeArray_0_tap0nnptj1 probes_0, NB8 right_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_43;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_1484 = (&(*(&result_43)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_1486 = (&(*destX60Qh_1484).place_0);
            {
              (*destX60Qh_1486) = NIM_NIL;
              returnLabelX60Qh_1487: ;}}
          returnLabelX60Qh_1485: ;}}
      returnLabelX60Qh_1483: ;}}
  result_43.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_441;
  {
    {
      {
        {
          (*(&X60Qx_441)).len_0 = IL64(0);
          (*(&X60Qx_441)).data_0 = NIM_NIL;
          returnLabelX60Qh_1492: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1493 = (*(*a_19.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1495;
          {
            {
              X60QxX60Qh_1495 = aX60Qh_1493.len_0;
              returnLabelX60Qh_1501: ;}}
          {
            {
              if  (X60QxX60Qh_1495 == IL64(0)) {
                X60Qx_441 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1495, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1504;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1510;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1495, sizeof(NI64), &X60QconstRefTempX60Qh_1510);
                    memSizeX60Qh_1504 = X60QconstRefTempX60Qh_1510;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1512;}
                    ;
                    XC2QXB4QczX60Qh_1511: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1495))) {
                      goto XC2QXB4QceX60Qh_1513;}
                    ;
                    XC2QXB4QctX60Qh_1512: ;
                    {
                      memSizeX60Qh_1504 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1513: ;
                    returnLabelX60Qh_1514: ;}}
                void* X60QxX60Qh_1505 = alloc_1_sysvq0asl(memSizeX60Qh_1504);
                X60Qx_441 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1495, .data_0 = ((NI64*)X60QxX60Qh_1505)}
                ;
                if  ((!(X60Qx_441.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1506 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_441.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1504);}
                ;}
              ;
              returnLabelX60Qh_1507: ;}}
          NI64 iX60Qh_1496 = IL64(0);
          if  (iX60Qh_1496 < X60Qx_441.len_0) {
            while  (NIM_TRUE) {
              X60Qx_441.data_0[iX60Qh_1496] = aX60Qh_1493.data_0[iX60Qh_1496];
              iX60Qh_1496 = ((NI64)(iX60Qh_1496 + IL64(1)));
              if (!(iX60Qh_1496 < X60Qx_441.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1497: ;
          returnLabelX60Qh_1498: ;}}
      returnLabelX60Qh_1490: ;}}
  NI64 X60Qx_442;
  {
    {
      X60Qx_442 = X60Qx_441.len_0;
      returnLabelX60Qh_1517: ;}}
  if  ((!(X60Qx_442 == IL64(1)))) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_443;
      {
        {
          {
            {
              (*(&X60Qx_443)).len_0 = IL64(0);
              (*(&X60Qx_443)).data_0 = NIM_NIL;
              returnLabelX60Qh_1522: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_1523 = (*(*a_19.place_0).d_00.step_0).d_00.shape_0;
            {
              NI64 X60QxX60Qh_1525;
              {
                {
                  X60QxX60Qh_1525 = aX60Qh_1523.len_0;
                  returnLabelX60Qh_1531: ;}}
              {
                {
                  if  (X60QxX60Qh_1525 == IL64(0)) {
                    X60Qx_443 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_1525, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_1534;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_1540;
                        LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1525, sizeof(NI64), &X60QconstRefTempX60Qh_1540);
                        memSizeX60Qh_1534 = X60QconstRefTempX60Qh_1540;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_1542;}
                        ;
                        XC2QXB4QczX60Qh_1541: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1525))) {
                          goto XC2QXB4QceX60Qh_1543;}
                        ;
                        XC2QXB4QctX60Qh_1542: ;
                        {
                          memSizeX60Qh_1534 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_1543: ;
                        returnLabelX60Qh_1544: ;}}
                    void* X60QxX60Qh_1535 = alloc_1_sysvq0asl(memSizeX60Qh_1534);
                    X60Qx_443 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_1525, .data_0 = ((NI64*)X60QxX60Qh_1535)}
                    ;
                    if  ((!(X60Qx_443.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_1536 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60Qx_443.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_1534);}
                    ;}
                  ;
                  returnLabelX60Qh_1537: ;}}
              NI64 iX60Qh_1526 = IL64(0);
              if  (iX60Qh_1526 < X60Qx_443.len_0) {
                while  (NIM_TRUE) {
                  X60Qx_443.data_0[iX60Qh_1526] = aX60Qh_1523.data_0[iX60Qh_1526];
                  iX60Qh_1526 = ((NI64)(iX60Qh_1526 + IL64(1)));
                  if (!(iX60Qh_1526 < X60Qx_443.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_1527: ;
              returnLabelX60Qh_1528: ;}}
          returnLabelX60Qh_1520: ;}}
      NI64 X60Qx_444;
      {
        {
          X60Qx_444 = X60Qx_443.len_0;
          returnLabelX60Qh_1547: ;}}
      string_0_sysvq0asl X60Qdc_21;
      {
        {
          nimStrWasMoved((&X60Qdc_21));
          X60Qdc_21 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_21), X60Qx_444);
          returnLabelX60Qh_1550: ;}}
      NI64 X60Qx_445 = len_4_sysvq0asl(X60Qdc_21);
      string_0_sysvq0asl X60Qdc_22 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_445 + IL64(49))));
      add_2_sysvq0asl((&X60Qdc_22), (string_0_sysvq0asl){
        .bytes_0 = 8316006054851081214ull, .more_0 = (&strlit_0_I15028388454780728523_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_22), X60Qdc_21);
      add_2_sysvq0asl((&X60Qdc_22), (string_0_sysvq0asl){
        .bytes_0 = 2322295437511434494ull, .more_0 = (&strlit_0_I17023903569659181665_cpuy20tdr1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_22);
      if  (X60QcanRaise_0) {
        result_43.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_137 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_22);
        nimStrDestroy(X60Qdc_21);
        {
          {
            if  ((!(X60Qx_443.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1552 = IL64(0);
                XC2QXB4QlxX60Qh_1553: ;
                NB8 fencedX60Qh_1554;
                {
                  {
                    fencedX60Qh_1554 = NIM_FALSE;
                    returnLabelX60Qh_1557: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_443.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1554);}}
            ;
            returnLabelX60Qh_1555: ;}}
        {
          {
            if  ((!(X60Qx_441.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1559 = IL64(0);
                XC2QXB4QlxX60Qh_1560: ;
                NB8 fencedX60Qh_1561;
                {
                  {
                    fencedX60Qh_1561 = NIM_FALSE;
                    returnLabelX60Qh_1564: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_441.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1561);}}
            ;
            returnLabelX60Qh_1562: ;}}
        exc_0_sysvq0asl = X60QexitExc_137;
        return result_43;}
      ;
      nimStrDestroy(X60Qdc_22);
      nimStrDestroy(X60Qdc_21);
      {
        {
          if  ((!(X60Qx_443.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1566 = IL64(0);
              XC2QXB4QlxX60Qh_1567: ;
              NB8 fencedX60Qh_1568;
              {
                {
                  fencedX60Qh_1568 = NIM_FALSE;
                  returnLabelX60Qh_1571: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_443.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1568);}}
          ;
          returnLabelX60Qh_1569: ;}}}}
  ;
  DType_0_dtyez3dct1 X60Qx_446;
  {
    {
      X60Qx_446 = (*(*a_19.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_1574: ;}}
  DType_0_dtyez3dct1 X60Qx_447;
  {
    {
      X60Qx_447 = (*(*probes_0.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_1577: ;}}
  if  ((!(X60Qx_446 == X60Qx_447))) {
    {
      DType_0_dtyez3dct1 X60Qx_448;
      {
        {
          X60Qx_448 = (*(*a_19.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_1580: ;}}
      string_0_sysvq0asl X60Qdc_23 = name_0_dtyez3dct1(X60Qx_448);
      DType_0_dtyez3dct1 X60Qx_449;
      {
        {
          X60Qx_449 = (*(*probes_0.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_1583: ;}}
      string_0_sysvq0asl X60Qdc_24 = name_0_dtyez3dct1(X60Qx_449);
      NI64 X60Qx_450 = len_4_sysvq0asl(X60Qdc_23);
      NI64 X60Qx_451 = len_4_sysvq0asl(X60Qdc_24);
      string_0_sysvq0asl X60Qdc_25 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_450 + X60Qx_451)) + IL64(39))));
      add_2_sysvq0asl((&X60Qdc_25), (string_0_sysvq0asl){
        .bytes_0 = 8316006054851081214ull, .more_0 = (&strlit_0_I7679763591989664463_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_25), X60Qdc_23);
      add_2_sysvq0asl((&X60Qdc_25), (string_0_sysvq0asl){
        .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_25), X60Qdc_24);
      add_2_sysvq0asl((&X60Qdc_25), (string_0_sysvq0asl){
        .bytes_0 = 8462097074047361278ull, .more_0 = (&strlit_0_I2863024547475521576_cpuy20tdr1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_25);
      if  (X60QcanRaise_1) {
        result_43.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_138 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_25);
        nimStrDestroy(X60Qdc_24);
        nimStrDestroy(X60Qdc_23);
        {
          {
            if  ((!(X60Qx_441.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1585 = IL64(0);
                XC2QXB4QlxX60Qh_1586: ;
                NB8 fencedX60Qh_1587 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_441.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1587);}}
            ;
            returnLabelX60Qh_1588: ;}}
        exc_0_sysvq0asl = X60QexitExc_138;
        return result_43;}
      ;
      nimStrDestroy(X60Qdc_25);
      nimStrDestroy(X60Qdc_24);
      nimStrDestroy(X60Qdc_23);}}
  ;
  DType_0_dtyez3dct1 X60Qx_452 = dtype_0_tap0nnptj1(a_19);
  NB8 X60Qx_453 = isComplex_0_dtyez3dct1(X60Qx_452);
  if  (X60Qx_453) {
    {
      DType_0_dtyez3dct1 X60Qx_454 = dtype_0_tap0nnptj1(a_19);
      string_0_sysvq0asl X60Qx_455 = refusal_0_opsouyxpu((string_0_sysvq0asl){
        .bytes_0 = 8316006054851081214ull, .more_0 = (&strlit_0_I10695197141313253164_bachjlq201)}
      , X60Qx_454);
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qx_455);
      if  (X60QcanRaise_2) {
        result_43.fld_0 = X60QcanRaise_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_139 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_455);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_441);
        exc_0_sysvq0asl = X60QexitExc_139;
        return result_43;}
      ;
      nimStrDestroy(X60Qx_455);}}
  ;
  TapeArray_0_tap0nnptj1 X60Qxc_46 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(a_19);
  TapeArray_0_tap0nnptj1 X60Qxc_47 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(probes_0);
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_456 = atQ_0_Ibxq5la_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1){
    .a = {
      X60Qxc_46, X60Qxc_47}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_457 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_458 = shape_0_tap0nnptj1(probes_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_3 = record_0_tap0nnptj1(IL64(7), X60Qx_456, X60Qx_457, right_0, IL64(0), IL64(4), X60Qx_458);
  if  (X60QcanRaise_3.fld_0) {
    result_43.fld_0 = X60QcanRaise_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_140 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_458);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_457);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_456);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_441);
    exc_0_sysvq0asl = X60QexitExc_140;
    return result_43;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_109 = (&result_43.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_109));
  (*X60Qlhs_109) = X60QcanRaise_3.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_3.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_141 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_3);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_458);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_457);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_456);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_441);
  exc_0_sysvq0asl = X60QexitExc_141;
  return result_43;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 matrixProduct_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_20, TapeArray_0_tap0nnptj1 b_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_44;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_1591 = (&(*(&result_44)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_1593 = (&(*destX60Qh_1591).place_0);
            {
              (*destX60Qh_1593) = NIM_NIL;
              returnLabelX60Qh_1594: ;}}
          returnLabelX60Qh_1592: ;}}
      returnLabelX60Qh_1590: ;}}
  result_44.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_459;
  {
    {
      X60Qx_459 = (*(*a_20.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_1597: ;}}
  DType_0_dtyez3dct1 X60Qx_460;
  {
    {
      X60Qx_460 = (*(*b_2.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_1600: ;}}
  if  ((!(X60Qx_459 == X60Qx_460))) {
    {
      DType_0_dtyez3dct1 X60Qx_461;
      {
        {
          X60Qx_461 = (*(*a_20.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_1603: ;}}
      string_0_sysvq0asl X60Qdc_26 = name_0_dtyez3dct1(X60Qx_461);
      DType_0_dtyez3dct1 X60Qx_462;
      {
        {
          X60Qx_462 = (*(*b_2.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_1606: ;}}
      string_0_sysvq0asl X60Qdc_27 = name_0_dtyez3dct1(X60Qx_462);
      NI64 X60Qx_463 = len_4_sysvq0asl(X60Qdc_26);
      NI64 X60Qx_464 = len_4_sysvq0asl(X60Qdc_27);
      string_0_sysvq0asl X60Qdc_28 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_463 + X60Qx_464)) + IL64(33))));
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 2336371419662872062ull, .more_0 = (&strlit_0_I6162943976584612282_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_28), X60Qdc_26);
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_28), X60Qdc_27);
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 8462097074047361278ull, .more_0 = (&strlit_0_I2863024547475521576_cpuy20tdr1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_28);
      if  (X60QcanRaise_0) {
        result_44.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_142 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_28);
        nimStrDestroy(X60Qdc_27);
        nimStrDestroy(X60Qdc_26);
        exc_0_sysvq0asl = X60QexitExc_142;
        return result_44;}
      ;
      nimStrDestroy(X60Qdc_28);
      nimStrDestroy(X60Qdc_27);
      nimStrDestroy(X60Qdc_26);}}
  ;
  TapeArray_0_tap0nnptj1 X60Qxc_48;
  {
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QxX60Qh_1609;
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_1611 = a_20.place_0;
        {
          if  (srcX60Qh_1611) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_1611).r_00));}
          ;
          X60QxX60Qh_1609 = srcX60Qh_1611;
          returnLabelX60Qh_1613: ;}}
      X60Qxc_48.place_0 = X60QxX60Qh_1609;
      returnLabelX60Qh_1610: ;}}
  TapeArray_0_tap0nnptj1 X60Qxc_49;
  {
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QxX60Qh_1616;
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_1618 = b_2.place_0;
        {
          if  (srcX60Qh_1618) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_1618).r_00));}
          ;
          X60QxX60Qh_1616 = srcX60Qh_1618;
          returnLabelX60Qh_1620: ;}}
      X60Qxc_49.place_0 = X60QxX60Qh_1616;
      returnLabelX60Qh_1617: ;}}
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_465 = atQ_0_Ibxq5la_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1){
    .a = {
      X60Qxc_48, X60Qxc_49}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_466;
  {
    {
      X60Qx_466 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1626: ;}}
  DType_0_dtyez3dct1 X60Qx_467;
  {
    {
      X60Qx_467 = (*(*a_20.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_1636: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_468;
  {
    {
      {
        {
          (*(&X60Qx_468)).len_0 = IL64(0);
          (*(&X60Qx_468)).data_0 = NIM_NIL;
          returnLabelX60Qh_1641: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1642 = (*(*a_20.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1644;
          {
            {
              X60QxX60Qh_1644 = aX60Qh_1642.len_0;
              returnLabelX60Qh_1650: ;}}
          {
            {
              if  (X60QxX60Qh_1644 == IL64(0)) {
                X60Qx_468 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1644, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1653;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1659;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1644, sizeof(NI64), &X60QconstRefTempX60Qh_1659);
                    memSizeX60Qh_1653 = X60QconstRefTempX60Qh_1659;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1661;}
                    ;
                    XC2QXB4QczX60Qh_1660: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1644))) {
                      goto XC2QXB4QceX60Qh_1662;}
                    ;
                    XC2QXB4QctX60Qh_1661: ;
                    {
                      memSizeX60Qh_1653 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1662: ;
                    returnLabelX60Qh_1663: ;}}
                void* X60QxX60Qh_1654 = alloc_1_sysvq0asl(memSizeX60Qh_1653);
                X60Qx_468 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1644, .data_0 = ((NI64*)X60QxX60Qh_1654)}
                ;
                if  ((!(X60Qx_468.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1655 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_468.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1653);}
                ;}
              ;
              returnLabelX60Qh_1656: ;}}
          NI64 iX60Qh_1645 = IL64(0);
          if  (iX60Qh_1645 < X60Qx_468.len_0) {
            while  (NIM_TRUE) {
              X60Qx_468.data_0[iX60Qh_1645] = aX60Qh_1642.data_0[iX60Qh_1645];
              iX60Qh_1645 = ((NI64)(iX60Qh_1645 + IL64(1)));
              if (!(iX60Qh_1645 < X60Qx_468.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1646: ;
          returnLabelX60Qh_1647: ;}}
      returnLabelX60Qh_1639: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_469;
  {
    {
      {
        {
          (*(&X60Qx_469)).len_0 = IL64(0);
          (*(&X60Qx_469)).data_0 = NIM_NIL;
          returnLabelX60Qh_1668: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1669 = (*(*b_2.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1671;
          {
            {
              X60QxX60Qh_1671 = aX60Qh_1669.len_0;
              returnLabelX60Qh_1677: ;}}
          {
            {
              if  (X60QxX60Qh_1671 == IL64(0)) {
                X60Qx_469 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1671, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1680 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(X60QxX60Qh_1671);
                void* X60QxX60Qh_1681 = alloc_1_sysvq0asl(memSizeX60Qh_1680);
                X60Qx_469 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1671, .data_0 = ((NI64*)X60QxX60Qh_1681)}
                ;
                if  ((!(X60Qx_469.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1682 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_469.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1680);}
                ;}
              ;
              returnLabelX60Qh_1683: ;}}
          NI64 iX60Qh_1672 = IL64(0);
          if  (iX60Qh_1672 < X60Qx_469.len_0) {
            while  (NIM_TRUE) {
              X60Qx_469.data_0[iX60Qh_1672] = aX60Qh_1669.data_0[iX60Qh_1672];
              iX60Qh_1672 = ((NI64)(iX60Qh_1672 + IL64(1)));
              if (!(iX60Qh_1672 < X60Qx_469.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1673: ;
          returnLabelX60Qh_1674: ;}}
      returnLabelX60Qh_1666: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_470 = matmulShape_0_shahzjeb5(X60Qx_468, X60Qx_469);
  if  (X60Qx_470.fld_0) {
    result_44.fld_0 = X60Qx_470.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_143 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_470.fld_1);
        returnLabelX60Qh_1685: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_469);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_468);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_466);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_465);
    exc_0_sysvq0asl = X60QexitExc_143;
    return result_44;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_1 = record_0_tap0nnptj1(IL64(8), X60Qx_465, X60Qx_466, NIM_FALSE, IL64(0), X60Qx_467, X60Qx_470.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_44.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_144 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          TapeArray_0_tap0nnptj1 destX60Qh_1688 = X60QcanRaise_1.fld_1;
          {
            eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1688.place_0);
            returnLabelX60Qh_1689: ;}}
        returnLabelX60Qh_1687: ;}}
    {
      {
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_470.fld_1);
        returnLabelX60Qh_1691: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_469);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_468);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_466);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_465);
    exc_0_sysvq0asl = X60QexitExc_144;
    return result_44;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_110 = (&result_44.fld_1);
  {
    TapeArray_0_tap0nnptj1 destX60Qh_1692 = (*X60Qlhs_110);
    {
      eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1692.place_0);
      returnLabelX60Qh_1693: ;}}
  (*X60Qlhs_110) = X60QcanRaise_1.fld_1;
  {
    TapeArray_0_tap0nnptj1* destX60Qh_1694 = (&X60QcanRaise_1.fld_1);
    {
      eQwasmovedQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_1694).place_0));
      returnLabelX60Qh_1695: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_145 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qx_470);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_469);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_468);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_466);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_465);
  exc_0_sysvq0asl = X60QexitExc_145;
  return result_44;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 reshape_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_21, seq_0_Iotb7mc_alg6wab0a shape_6, CopyMode_0_shahzjeb5 mode_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_45;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_1698 = (&(*(&result_45)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_1700 = (&(*destX60Qh_1698).place_0);
            {
              (*destX60Qh_1700) = NIM_NIL;
              returnLabelX60Qh_1701: ;}}
          returnLabelX60Qh_1699: ;}}
      returnLabelX60Qh_1697: ;}}
  result_45.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_471;
  {
    {
      {
        {
          (*(&X60Qx_471)).len_0 = IL64(0);
          (*(&X60Qx_471)).data_0 = NIM_NIL;
          returnLabelX60Qh_1706: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1707 = (*(*a_21.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1709;
          {
            {
              X60QxX60Qh_1709 = aX60Qh_1707.len_0;
              returnLabelX60Qh_1715: ;}}
          {
            {
              if  (X60QxX60Qh_1709 == IL64(0)) {
                X60Qx_471 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1709, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1718;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1724;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1709, sizeof(NI64), &X60QconstRefTempX60Qh_1724);
                    memSizeX60Qh_1718 = X60QconstRefTempX60Qh_1724;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1726;}
                    ;
                    XC2QXB4QczX60Qh_1725: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1709))) {
                      goto XC2QXB4QceX60Qh_1727;}
                    ;
                    XC2QXB4QctX60Qh_1726: ;
                    {
                      memSizeX60Qh_1718 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1727: ;
                    returnLabelX60Qh_1728: ;}}
                void* X60QxX60Qh_1719 = alloc_1_sysvq0asl(memSizeX60Qh_1718);
                X60Qx_471 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1709, .data_0 = ((NI64*)X60QxX60Qh_1719)}
                ;
                if  ((!(X60Qx_471.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1720 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_471.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1718);}
                ;}
              ;
              returnLabelX60Qh_1721: ;}}
          NI64 iX60Qh_1710 = IL64(0);
          if  (iX60Qh_1710 < X60Qx_471.len_0) {
            while  (NIM_TRUE) {
              X60Qx_471.data_0[iX60Qh_1710] = aX60Qh_1707.data_0[iX60Qh_1710];
              iX60Qh_1710 = ((NI64)(iX60Qh_1710 + IL64(1)));
              if (!(iX60Qh_1710 < X60Qx_471.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1711: ;
          returnLabelX60Qh_1712: ;}}
      returnLabelX60Qh_1704: ;}}
  NI64 X60Qx_472 = size_0_val65rcmq1(X60Qx_471);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 target_0 = reshapeTarget_0_shahzjeb5(X60Qx_472, shape_6);
  if  (target_0.fld_0) {
    result_45.fld_0 = target_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_146 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroy_1_Iez2nr5_alg6wab0a(target_0.fld_1);
        returnLabelX60Qh_1730: ;}}
    {
      {
        if  ((!(X60Qx_471.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1732 = IL64(0);
            XC2QXB4QlxX60Qh_1733: ;
            NB8 fencedX60Qh_1734;
            {
              {
                fencedX60Qh_1734 = NIM_FALSE;
                returnLabelX60Qh_1737: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_471.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1734);}}
        ;
        returnLabelX60Qh_1735: ;}}
    exc_0_sysvq0asl = X60QexitExc_146;
    return result_45;}
  ;
  NB8 ok_0 = NIM_TRUE;
  seq_0_Iotb7mc_alg6wab0a strides_1 = rowStrides_0_shahzjeb5(target_0.fld_1);
  NI64 X60Qx_473 = size_0_val65rcmq1(target_0.fld_1);
  if  (IL64(0) < X60Qx_473) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_474;
      {
        {
          {
            {
              (*(&X60Qx_474)).len_0 = IL64(0);
              (*(&X60Qx_474)).data_0 = NIM_NIL;
              returnLabelX60Qh_1742: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_1743 = (*(*a_21.place_0).d_00.step_0).d_00.shape_0;
            {
              NI64 X60QxX60Qh_1745;
              {
                {
                  X60QxX60Qh_1745 = aX60Qh_1743.len_0;
                  returnLabelX60Qh_1751: ;}}
              {
                {
                  if  (X60QxX60Qh_1745 == IL64(0)) {
                    X60Qx_474 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_1745, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_1754;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_1760;
                        LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1745, sizeof(NI64), &X60QconstRefTempX60Qh_1760);
                        memSizeX60Qh_1754 = X60QconstRefTempX60Qh_1760;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_1762;}
                        ;
                        XC2QXB4QczX60Qh_1761: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1745))) {
                          goto XC2QXB4QceX60Qh_1763;}
                        ;
                        XC2QXB4QctX60Qh_1762: ;
                        {
                          memSizeX60Qh_1754 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_1763: ;
                        returnLabelX60Qh_1764: ;}}
                    void* X60QxX60Qh_1755 = alloc_1_sysvq0asl(memSizeX60Qh_1754);
                    X60Qx_474 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_1745, .data_0 = ((NI64*)X60QxX60Qh_1755)}
                    ;
                    if  ((!(X60Qx_474.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_1756 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60Qx_474.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_1754);}
                    ;}
                  ;
                  returnLabelX60Qh_1757: ;}}
              NI64 iX60Qh_1746 = IL64(0);
              if  (iX60Qh_1746 < X60Qx_474.len_0) {
                while  (NIM_TRUE) {
                  X60Qx_474.data_0[iX60Qh_1746] = aX60Qh_1743.data_0[iX60Qh_1746];
                  iX60Qh_1746 = ((NI64)(iX60Qh_1746 + IL64(1)));
                  if (!(iX60Qh_1746 < X60Qx_474.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_1747: ;
              returnLabelX60Qh_1748: ;}}
          returnLabelX60Qh_1740: ;}}
      seq_0_Iotb7mc_alg6wab0a X60Qx_475;
      {
        {
          {
            {
              (*(&X60Qx_475)).len_0 = IL64(0);
              (*(&X60Qx_475)).data_0 = NIM_NIL;
              returnLabelX60Qh_1773: ;}}
          seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_1767;
          {
            {
              (*(&X60QxX60Qh_1767)).len_0 = IL64(0);
              (*(&X60QxX60Qh_1767)).data_0 = NIM_NIL;
              returnLabelX60Qh_1775: ;}}
          NI64 X60QxX60Qh_1768;
          {
            {
              X60QxX60Qh_1768 = (*a_21.place_0).d_00.whole_0.len_0;
              returnLabelX60Qh_1778: ;}}
          if  (IL64(0) < X60QxX60Qh_1768) {
            {
              {
                seq_0_Iotb7mc_alg6wab0a aX60Qh_1779 = (*a_21.place_0).d_00.strides_0;
                {
                  NI64 X60QxX60Qh_1781;
                  {
                    {
                      X60QxX60Qh_1781 = aX60Qh_1779.len_0;
                      returnLabelX60Qh_1787: ;}}
                  {
                    {
                      if  (X60QxX60Qh_1781 == IL64(0)) {
                        X60QxX60Qh_1767 = (seq_0_Iotb7mc_alg6wab0a){
                          .len_0 = X60QxX60Qh_1781, .data_0 = NIM_NIL}
                        ;}
                      else {
                        NI64 memSizeX60Qh_1790 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(X60QxX60Qh_1781);
                        void* X60QxX60Qh_1791 = alloc_1_sysvq0asl(memSizeX60Qh_1790);
                        X60QxX60Qh_1767 = (seq_0_Iotb7mc_alg6wab0a){
                          .len_0 = X60QxX60Qh_1781, .data_0 = ((NI64*)X60QxX60Qh_1791)}
                        ;
                        if  ((!(X60QxX60Qh_1767.data_0 == NIM_NIL))) {
                          string_0_sysvq0asl X60QxX60Qh_1792 = (string_0_sysvq0asl){
                            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                          ;}
                        else {
                          X60QxX60Qh_1767.len_0 = IL64(0);
                          oomHandler_0_sysvq0asl(memSizeX60Qh_1790);}
                        ;}
                      ;
                      returnLabelX60Qh_1793: ;}}
                  NI64 iX60Qh_1782 = IL64(0);
                  if  (iX60Qh_1782 < X60QxX60Qh_1767.len_0) {
                    while  (NIM_TRUE) {
                      X60QxX60Qh_1767.data_0[iX60Qh_1782] = aX60Qh_1779.data_0[iX60Qh_1782];
                      iX60Qh_1782 = ((NI64)(iX60Qh_1782 + IL64(1)));
                      if (!(iX60Qh_1782 < X60QxX60Qh_1767.len_0)) break;}}
                  ;
                  XC2QXB4QlxX60Qh_1783: ;
                  returnLabelX60Qh_1784: ;}}}}
          else {
            {
              seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_1769 = shape_0_tap0nnptj1(a_21);
              seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_1770 = rowStrides_0_shahzjeb5(X60QxX60Qh_1769);
              X60QxX60Qh_1767 = X60QxX60Qh_1770;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60QxX60Qh_1769);}}
          ;
          X60Qx_475 = X60QxX60Qh_1767;
          returnLabelX60Qh_1771: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(strides_1);
      strides_1 = reshapedStrides_0_resxo5vsx1(X60Qx_474, X60Qx_475, target_0.fld_1, (&ok_0));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_475);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_474);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_50 = eQdup_1_Is27omc_alg6wab0a(target_0.fld_1);
  Reading_0_tap0nnptj1 way_7 = (Reading_0_tap0nnptj1){
    .call_0 = IL64(9), .ints_0 = X60Qxc_50}
  ;
  if  ((!ok_0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  (mode_0 == IL64(1)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    DType_0_dtyez3dct1 X60Qx_476 = dtype_0_tap0nnptj1(a_21);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60Qx_477 = partOf_0_tap0nnptj1(a_21, way_7, X60Qx_476, target_0.fld_1, strides_1);
    if  (X60Qx_477.fld_0) {
      result_45.fld_0 = X60Qx_477.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_147 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_477);
      eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(way_7);
      eQdestroy_1_Iez2nr5_alg6wab0a(strides_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(target_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_471);
      exc_0_sysvq0asl = X60QexitExc_147;
      return result_45;}
    ;
    TapeArray_0_tap0nnptj1 X60Qtmp_111 = X60Qx_477.fld_1;
    eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_477.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(result_45);
    result_45 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1){
      .fld_0 = IL64(0), .fld_1 = X60Qtmp_111}
    ;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_148 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_477);
    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(way_7);
    eQdestroy_1_Iez2nr5_alg6wab0a(strides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(target_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_471);
    exc_0_sysvq0asl = X60QexitExc_148;
    return result_45;}
  XC2QXB4Qce_2: ;
  if  (mode_0 == IL64(2)) {
    {
      string_0_sysvq0asl X60Qdc_29 = shapeText_0_val65rcmq1(target_0.fld_1);
      NI64 X60Qx_478 = len_4_sysvq0asl(X60Qdc_29);
      string_0_sysvq0asl X60Qdc_30 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_478 + IL64(58))));
      add_2_sysvq0asl((&X60Qdc_30), (string_0_sysvq0asl){
        .bytes_0 = 7309940825237517566ull, .more_0 = (&strlit_0_I10933960429228043924_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_30), X60Qdc_29);
      add_2_sysvq0asl((&X60Qdc_30), (string_0_sysvq0asl){
        .bytes_0 = 2338323018191610110ull, .more_0 = (&strlit_0_I11836752227223714650_cpuy20tdr1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_30);
      if  (X60QcanRaise_0) {
        result_45.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_149 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_30);
        nimStrDestroy(X60Qdc_29);
        eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(way_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(strides_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(target_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_471);
        exc_0_sysvq0asl = X60QexitExc_149;
        return result_45;}
      ;
      nimStrDestroy(X60Qdc_30);
      nimStrDestroy(X60Qdc_29);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qx_479 = now_0_tap0nnptj1(a_21);
  if  (X60Qx_479.fld_0) {
    result_45.fld_0 = X60Qx_479.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_150 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_479);
    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(way_7);
    eQdestroy_1_Iez2nr5_alg6wab0a(strides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(target_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_471);
    exc_0_sysvq0asl = X60QexitExc_150;
    return result_45;}
  ;
  DType_0_dtyez3dct1 X60Qx_480 = dtype_0_tap0nnptj1(a_21);
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_481 = newRead_0_tap0nnptj1(X60Qx_479.fld_1, way_7, X60Qx_480, target_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_1 = recorded_0_tap0nnptj1(X60Qx_481);
  if  (X60QcanRaise_1.fld_0) {
    result_45.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_151 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_481);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_479);
    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(way_7);
    eQdestroy_1_Iez2nr5_alg6wab0a(strides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(target_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_471);
    exc_0_sysvq0asl = X60QexitExc_151;
    return result_45;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_112 = (&result_45.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_112));
  (*X60Qlhs_112) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_152 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_481);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_479);
  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(way_7);
  eQdestroy_1_Iez2nr5_alg6wab0a(strides_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(target_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_471);
  exc_0_sysvq0asl = X60QexitExc_152;
  return result_45;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 permute_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_22, seq_0_Iotb7mc_alg6wab0a axes_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_46;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_1796 = (&(*(&result_46)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_1798 = (&(*destX60Qh_1796).place_0);
            {
              (*destX60Qh_1798) = NIM_NIL;
              returnLabelX60Qh_1799: ;}}
          returnLabelX60Qh_1797: ;}}
      returnLabelX60Qh_1795: ;}}
  result_46.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_482;
  {
    {
      {
        {
          (*(&X60Qx_482)).len_0 = IL64(0);
          (*(&X60Qx_482)).data_0 = NIM_NIL;
          returnLabelX60Qh_1804: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1805 = (*(*a_22.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1807;
          {
            {
              X60QxX60Qh_1807 = aX60Qh_1805.len_0;
              returnLabelX60Qh_1813: ;}}
          {
            {
              if  (X60QxX60Qh_1807 == IL64(0)) {
                X60Qx_482 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1807, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1816;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1822;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1807, sizeof(NI64), &X60QconstRefTempX60Qh_1822);
                    memSizeX60Qh_1816 = X60QconstRefTempX60Qh_1822;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1824;}
                    ;
                    XC2QXB4QczX60Qh_1823: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1807))) {
                      goto XC2QXB4QceX60Qh_1825;}
                    ;
                    XC2QXB4QctX60Qh_1824: ;
                    {
                      memSizeX60Qh_1816 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1825: ;
                    returnLabelX60Qh_1826: ;}}
                void* X60QxX60Qh_1817 = alloc_1_sysvq0asl(memSizeX60Qh_1816);
                X60Qx_482 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1807, .data_0 = ((NI64*)X60QxX60Qh_1817)}
                ;
                if  ((!(X60Qx_482.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1818 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_482.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1816);}
                ;}
              ;
              returnLabelX60Qh_1819: ;}}
          NI64 iX60Qh_1808 = IL64(0);
          if  (iX60Qh_1808 < X60Qx_482.len_0) {
            while  (NIM_TRUE) {
              X60Qx_482.data_0[iX60Qh_1808] = aX60Qh_1805.data_0[iX60Qh_1808];
              iX60Qh_1808 = ((NI64)(iX60Qh_1808 + IL64(1)));
              if (!(iX60Qh_1808 < X60Qx_482.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1809: ;
          returnLabelX60Qh_1810: ;}}
      returnLabelX60Qh_1802: ;}}
  NI64 n_3;
  {
    {
      n_3 = X60Qx_482.len_0;
      returnLabelX60Qh_1829: ;}}
  NI64 X60Qx_483;
  {
    {
      X60Qx_483 = axes_1.len_0;
      returnLabelX60Qh_1832: ;}}
  if  ((!(X60Qx_483 == n_3))) {
    {
      NI64 X60Qx_484;
      {
        {
          X60Qx_484 = axes_1.len_0;
          returnLabelX60Qh_1835: ;}}
      string_0_sysvq0asl X60Qdc_31;
      {
        {
          nimStrWasMoved((&X60Qdc_31));
          X60Qdc_31 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_31), X60Qx_484);
          returnLabelX60Qh_1838: ;}}
      string_0_sysvq0asl X60Qdc_32;
      {
        {
          nimStrWasMoved((&X60Qdc_32));
          X60Qdc_32 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_32), n_3);
          returnLabelX60Qh_1841: ;}}
      NI64 X60Qx_485 = len_4_sysvq0asl(X60Qdc_31);
      NI64 X60Qx_486 = len_4_sysvq0asl(X60Qdc_32);
      string_0_sysvq0asl X60Qdc_33 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_485 + X60Qx_486)) + IL64(41))));
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 8461545054897463806ull, .more_0 = (&strlit_0_I5662283399885705083_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_33), X60Qdc_31);
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 7359008670771912958ull, .more_0 = (&strlit_0_I11959868310930745741_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_33), X60Qdc_32);
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_33);
      if  (X60QcanRaise_0) {
        result_46.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_153 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_33);
        nimStrDestroy(X60Qdc_32);
        nimStrDestroy(X60Qdc_31);
        {
          {
            if  ((!(X60Qx_482.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1843 = IL64(0);
                XC2QXB4QlxX60Qh_1844: ;
                NB8 fencedX60Qh_1845;
                {
                  {
                    fencedX60Qh_1845 = NIM_FALSE;
                    returnLabelX60Qh_1848: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_482.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1845);}}
            ;
            returnLabelX60Qh_1846: ;}}
        exc_0_sysvq0asl = X60QexitExc_153;
        return result_46;}
      ;
      nimStrDestroy(X60Qdc_33);
      nimStrDestroy(X60Qdc_32);
      nimStrDestroy(X60Qdc_31);}}
  ;
  seq_0_Iflf8jf1_con0ljxz8 seen_0 = newSeq_1_Ioabsx91X60Qbody_0_tap0nnptj1(n_3);
  seq_0_Iotb7mc_alg6wab0a from0_1;
  {
    {
      {
        {
          (*(&from0_1)).len_0 = IL64(0);
          (*(&from0_1)).data_0 = NIM_NIL;
          returnLabelX60Qh_1857: ;}}
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_1851;
      {
        {
          (*(&X60QxX60Qh_1851)).len_0 = IL64(0);
          (*(&X60QxX60Qh_1851)).data_0 = NIM_NIL;
          returnLabelX60Qh_1859: ;}}
      NI64 X60QxX60Qh_1852;
      {
        {
          X60QxX60Qh_1852 = (*a_22.place_0).d_00.whole_0.len_0;
          returnLabelX60Qh_1862: ;}}
      if  (IL64(0) < X60QxX60Qh_1852) {
        {
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_1863 = (*a_22.place_0).d_00.strides_0;
            {
              NI64 X60QxX60Qh_1865;
              {
                {
                  X60QxX60Qh_1865 = aX60Qh_1863.len_0;
                  returnLabelX60Qh_1871: ;}}
              {
                {
                  if  (X60QxX60Qh_1865 == IL64(0)) {
                    X60QxX60Qh_1851 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_1865, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_1874;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_1880;
                        LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1865, sizeof(NI64), &X60QconstRefTempX60Qh_1880);
                        memSizeX60Qh_1874 = X60QconstRefTempX60Qh_1880;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_1882;}
                        ;
                        XC2QXB4QczX60Qh_1881: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1865))) {
                          goto XC2QXB4QceX60Qh_1883;}
                        ;
                        XC2QXB4QctX60Qh_1882: ;
                        {
                          memSizeX60Qh_1874 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_1883: ;
                        returnLabelX60Qh_1884: ;}}
                    void* X60QxX60Qh_1875 = alloc_1_sysvq0asl(memSizeX60Qh_1874);
                    X60QxX60Qh_1851 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_1865, .data_0 = ((NI64*)X60QxX60Qh_1875)}
                    ;
                    if  ((!(X60QxX60Qh_1851.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_1876 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60QxX60Qh_1851.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_1874);}
                    ;}
                  ;
                  returnLabelX60Qh_1877: ;}}
              NI64 iX60Qh_1866 = IL64(0);
              if  (iX60Qh_1866 < X60QxX60Qh_1851.len_0) {
                while  (NIM_TRUE) {
                  X60QxX60Qh_1851.data_0[iX60Qh_1866] = aX60Qh_1863.data_0[iX60Qh_1866];
                  iX60Qh_1866 = ((NI64)(iX60Qh_1866 + IL64(1)));
                  if (!(iX60Qh_1866 < X60QxX60Qh_1851.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_1867: ;
              returnLabelX60Qh_1868: ;}}}}
      else {
        {
          seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_1853;
          {
            {
              {
                {
                  (*(&X60QxX60Qh_1853)).len_0 = IL64(0);
                  (*(&X60QxX60Qh_1853)).data_0 = NIM_NIL;
                  returnLabelX60Qh_1889: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a aX60Qh_1890 = (*(*a_22.place_0).d_00.step_0).d_00.shape_0;
                {
                  NI64 X60QxX60Qh_1892;
                  {
                    {
                      X60QxX60Qh_1892 = aX60Qh_1890.len_0;
                      returnLabelX60Qh_1898: ;}}
                  X60QxX60Qh_1853 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(X60QxX60Qh_1892);
                  NI64 iX60Qh_1893 = IL64(0);
                  if  (iX60Qh_1893 < X60QxX60Qh_1853.len_0) {
                    while  (NIM_TRUE) {
                      X60QxX60Qh_1853.data_0[iX60Qh_1893] = aX60Qh_1890.data_0[iX60Qh_1893];
                      iX60Qh_1893 = ((NI64)(iX60Qh_1893 + IL64(1)));
                      if (!(iX60Qh_1893 < X60QxX60Qh_1853.len_0)) break;}}
                  ;
                  XC2QXB4QlxX60Qh_1894: ;
                  returnLabelX60Qh_1895: ;}}
              returnLabelX60Qh_1887: ;}}
          seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_1854 = rowStrides_0_shahzjeb5(X60QxX60Qh_1853);
          X60QxX60Qh_1851 = X60QxX60Qh_1854;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60QxX60Qh_1853);}}
      ;
      from0_1 = X60QxX60Qh_1851;
      returnLabelX60Qh_1855: ;}}
  seq_0_Iotb7mc_alg6wab0a shape_11 = newSeq_1_Ifq0odo1X60Qbody_0_tap0nnptj1(n_3);
  seq_0_Iotb7mc_alg6wab0a strides_2 = newSeq_1_Ifq0odo1X60Qbody_0_tap0nnptj1(n_3);
  NI64 k_7 = IL64(0);
  if  (k_7 < n_3) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_487 = getQ_8_Ii9b88kX60Qbody_0_tap0nnptj1((&axes_1), k_7);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 axis_9 = axisIndex_0_shahzjeb5((*X60Qx_487), n_3);
        if  (axis_9.fld_0) {
          result_46.fld_0 = axis_9.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_154 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(strides_2);
          eQdestroy_1_Iez2nr5_alg6wab0a(shape_11);
          eQdestroy_1_Iez2nr5_alg6wab0a(from0_1);
          eQdestroy_1_I7a20g9_con0ljxz8(seen_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_482);
          exc_0_sysvq0asl = X60QexitExc_154;
          return result_46;}
        ;
        NB8* X60Qx_488 = getQ_8_Ist65uy_cpuy20tdr1((&seen_0), axis_9.fld_1);
        if  ((*X60Qx_488)) {
          {
            NI64* X60Qx_489 = getQ_8_Ii9b88kX60Qbody_0_tap0nnptj1((&axes_1), k_7);
            string_0_sysvq0asl X60Qdc_34 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_489));
            NI64 X60Qx_490 = len_4_sysvq0asl(X60Qdc_34);
            string_0_sysvq0asl X60Qdc_35 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_490 + IL64(37))));
            add_2_sysvq0asl((&X60Qdc_35), (string_0_sysvq0asl){
              .bytes_0 = 35680062824709ull, .more_0 = NIM_NIL}
            );
            add_2_sysvq0asl((&X60Qdc_35), X60Qdc_34);
            add_2_sysvq0asl((&X60Qdc_35), (string_0_sysvq0asl){
              .bytes_0 = 7881701908529357054ull, .more_0 = (&strlit_0_I3041128716946537554_cpuy20tdr1)}
            );
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_35);
            if  (X60QcanRaise_1) {
              result_46.fld_0 = X60QcanRaise_1;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_155 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              nimStrDestroy(X60Qdc_35);
              nimStrDestroy(X60Qdc_34);
              eQdestroy_1_Iez2nr5_alg6wab0a(strides_2);
              eQdestroy_1_Iez2nr5_alg6wab0a(shape_11);
              eQdestroy_1_Iez2nr5_alg6wab0a(from0_1);
              eQdestroy_1_I7a20g9_con0ljxz8(seen_0);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_482);
              exc_0_sysvq0asl = X60QexitExc_155;
              return result_46;}
            ;
            nimStrDestroy(X60Qdc_35);
            nimStrDestroy(X60Qdc_34);}}
        ;
        putQ_8_Id8qcrh_cpuy20tdr1((&seen_0), axis_9.fld_1, NIM_TRUE);
        seq_0_Iotb7mc_alg6wab0a X60Qx_491 = shape_0_tap0nnptj1(a_22);
        NI64* X60Qx_492 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_491), axis_9.fld_1);
        putQ_8_Ijgx1q61_bufycwoyy1((&shape_11), k_7, (*X60Qx_492));
        NI64* X60Qx_493 = getQ_8_Ii9b88k_ans73xenm((&from0_1), axis_9.fld_1);
        putQ_8_Ijgx1q61_bufycwoyy1((&strides_2), k_7, (*X60Qx_493));
        k_7 = ((NI64)(k_7 + IL64(1)));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_491);}
      if (!(k_7 < n_3)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  DType_0_dtyez3dct1 X60Qx_494 = dtype_0_tap0nnptj1(a_22);
  seq_0_Iotb7mc_alg6wab0a X60Qxc_51 = eQdup_1_Is27omc_alg6wab0a(axes_1);
  Reading_0_tap0nnptj1 X60Qtmp_113 = (Reading_0_tap0nnptj1){
    .call_0 = IL64(10), .ints_0 = X60Qxc_51}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_2 = partOf_0_tap0nnptj1(a_22, X60Qtmp_113, X60Qx_494, shape_11, strides_2);
  if  (X60QcanRaise_2.fld_0) {
    result_46.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_156 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2.fld_1);
        returnLabelX60Qh_1900: ;}}
    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(strides_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(shape_11);
    eQdestroy_1_Iez2nr5_alg6wab0a(from0_1);
    eQdestroy_1_I7a20g9_con0ljxz8(seen_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_482);
    exc_0_sysvq0asl = X60QexitExc_156;
    return result_46;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_114 = (&result_46.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_114));
  (*X60Qlhs_114) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_157 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_113);
  eQdestroy_1_Iez2nr5_alg6wab0a(strides_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(shape_11);
  eQdestroy_1_Iez2nr5_alg6wab0a(from0_1);
  eQdestroy_1_I7a20g9_con0ljxz8(seen_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_482);
  exc_0_sysvq0asl = X60QexitExc_157;
  return result_46;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 slice_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_23, NI64 axis_5, NI64 start_0, NI64 stop_0, NI64 step_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_47;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_1903 = (&(*(&result_47)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_1905 = (&(*destX60Qh_1903).place_0);
            {
              (*destX60Qh_1905) = NIM_NIL;
              returnLabelX60Qh_1906: ;}}
          returnLabelX60Qh_1904: ;}}
      returnLabelX60Qh_1902: ;}}
  result_47.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_495;
  {
    {
      {
        {
          (*(&X60Qx_495)).len_0 = IL64(0);
          (*(&X60Qx_495)).data_0 = NIM_NIL;
          returnLabelX60Qh_1911: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1912 = (*(*a_23.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1914;
          {
            {
              X60QxX60Qh_1914 = aX60Qh_1912.len_0;
              returnLabelX60Qh_1920: ;}}
          {
            {
              if  (X60QxX60Qh_1914 == IL64(0)) {
                X60Qx_495 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1914, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1923;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1929;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1914, sizeof(NI64), &X60QconstRefTempX60Qh_1929);
                    memSizeX60Qh_1923 = X60QconstRefTempX60Qh_1929;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1931;}
                    ;
                    XC2QXB4QczX60Qh_1930: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1914))) {
                      goto XC2QXB4QceX60Qh_1932;}
                    ;
                    XC2QXB4QctX60Qh_1931: ;
                    {
                      memSizeX60Qh_1923 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1932: ;
                    returnLabelX60Qh_1933: ;}}
                void* X60QxX60Qh_1924 = alloc_1_sysvq0asl(memSizeX60Qh_1923);
                X60Qx_495 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1914, .data_0 = ((NI64*)X60QxX60Qh_1924)}
                ;
                if  ((!(X60Qx_495.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1925 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_495.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1923);}
                ;}
              ;
              returnLabelX60Qh_1926: ;}}
          NI64 iX60Qh_1915 = IL64(0);
          if  (iX60Qh_1915 < X60Qx_495.len_0) {
            while  (NIM_TRUE) {
              X60Qx_495.data_0[iX60Qh_1915] = aX60Qh_1912.data_0[iX60Qh_1915];
              iX60Qh_1915 = ((NI64)(iX60Qh_1915 + IL64(1)));
              if (!(iX60Qh_1915 < X60Qx_495.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1916: ;
          returnLabelX60Qh_1917: ;}}
      returnLabelX60Qh_1909: ;}}
  NI64 X60Qx_496;
  {
    {
      X60Qx_496 = X60Qx_495.len_0;
      returnLabelX60Qh_1936: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 ax_1 = axisIndex_0_shahzjeb5(axis_5, X60Qx_496);
  if  (ax_1.fld_0) {
    result_47.fld_0 = ax_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_158 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  ((!(X60Qx_495.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1938 = IL64(0);
            XC2QXB4QlxX60Qh_1939: ;
            NB8 fencedX60Qh_1940;
            {
              {
                fencedX60Qh_1940 = NIM_FALSE;
                returnLabelX60Qh_1943: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_495.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1940);}}
        ;
        returnLabelX60Qh_1941: ;}}
    exc_0_sysvq0asl = X60QexitExc_158;
    return result_47;}
  ;
  NI64 first_1 = IL64(0);
  NI64 count_1 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_497;
  {
    {
      {
        {
          (*(&X60Qx_497)).len_0 = IL64(0);
          (*(&X60Qx_497)).data_0 = NIM_NIL;
          returnLabelX60Qh_1948: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_1949 = (*(*a_23.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_1951;
          {
            {
              X60QxX60Qh_1951 = aX60Qh_1949.len_0;
              returnLabelX60Qh_1957: ;}}
          {
            {
              if  (X60QxX60Qh_1951 == IL64(0)) {
                X60Qx_497 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1951, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1960;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1966;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1951, sizeof(NI64), &X60QconstRefTempX60Qh_1966);
                    memSizeX60Qh_1960 = X60QconstRefTempX60Qh_1966;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1968;}
                    ;
                    XC2QXB4QczX60Qh_1967: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1951))) {
                      goto XC2QXB4QceX60Qh_1969;}
                    ;
                    XC2QXB4QctX60Qh_1968: ;
                    {
                      memSizeX60Qh_1960 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1969: ;
                    returnLabelX60Qh_1970: ;}}
                void* X60QxX60Qh_1961 = alloc_1_sysvq0asl(memSizeX60Qh_1960);
                X60Qx_497 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_1951, .data_0 = ((NI64*)X60QxX60Qh_1961)}
                ;
                if  ((!(X60Qx_497.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1962 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_497.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1960);}
                ;}
              ;
              returnLabelX60Qh_1963: ;}}
          NI64 iX60Qh_1952 = IL64(0);
          if  (iX60Qh_1952 < X60Qx_497.len_0) {
            while  (NIM_TRUE) {
              X60Qx_497.data_0[iX60Qh_1952] = aX60Qh_1949.data_0[iX60Qh_1952];
              iX60Qh_1952 = ((NI64)(iX60Qh_1952 + IL64(1)));
              if (!(iX60Qh_1952 < X60Qx_497.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1953: ;
          returnLabelX60Qh_1954: ;}}
      returnLabelX60Qh_1946: ;}}
  NI64* X60Qx_498;
  {
    NI64 iX60Qh_1972 = ax_1.fld_1;
    {
      if  ((!(iX60Qh_1972 < (*(&X60Qx_497)).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= iX60Qh_1972))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_498 = (&(*(&(*(&X60Qx_497)))).data_0[iX60Qh_1972]);
          returnLabelX60Qh_1978: ;}}
      returnLabelX60Qh_1974: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sliceRange_0_shahzjeb5((*X60Qx_498), start_0, stop_0, step_2, (&first_1), (&count_1));
  if  (X60QcanRaise_0) {
    result_47.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_159 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  ((!(X60Qx_497.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1980 = IL64(0);
            XC2QXB4QlxX60Qh_1981: ;
            NB8 fencedX60Qh_1982;
            {
              {
                fencedX60Qh_1982 = NIM_FALSE;
                returnLabelX60Qh_1985: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_497.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1982);}}
        ;
        returnLabelX60Qh_1983: ;}}
    {
      {
        if  ((!(X60Qx_495.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1987 = IL64(0);
            XC2QXB4QlxX60Qh_1988: ;
            NB8 fencedX60Qh_1989;
            {
              {
                fencedX60Qh_1989 = NIM_FALSE;
                returnLabelX60Qh_1992: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_495.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1989);}}
        ;
        returnLabelX60Qh_1990: ;}}
    exc_0_sysvq0asl = X60QexitExc_159;
    return result_47;}
  ;
  seq_0_Iotb7mc_alg6wab0a shape_12;
  {
    {
      {
        {
          (*(&shape_12)).len_0 = IL64(0);
          (*(&shape_12)).data_0 = NIM_NIL;
          returnLabelX60Qh_1997: ;}}
      shape_12 = eQdup_1_Is27omc_alg6wab0a((*(*a_23.place_0).d_00.step_0).d_00.shape_0);
      returnLabelX60Qh_1995: ;}}
  seq_0_Iotb7mc_alg6wab0a strides_3 = stridesOf_0_tap0nnptj1(a_23);
  {
    NI64 iX60Qh_1999 = ax_1.fld_1;
    {
      if  ((!(iX60Qh_1999 < (*(&shape_12)).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= iX60Qh_1999))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*(&shape_12)).data_0[iX60Qh_1999] = count_1;
          returnLabelX60Qh_2005: ;}}
      returnLabelX60Qh_2001: ;}}
  NI64* X60Qx_499 = getQ_8_Ii9b88k_ans73xenm((&strides_3), ax_1.fld_1);
  NI64 X60Qx_500;
  if  (step_2 == ((NI64)(IL64(-9223372036854775807) - IL64(1)))) {
    {
      X60Qx_500 = IL64(1);}}
  else {
    {
      X60Qx_500 = step_2;}}
  ;
  putQ_8_Ijgx1q61_bufycwoyy1((&strides_3), ax_1.fld_1, ((NI64)((*X60Qx_499) * X60Qx_500)));
  seq_0_Iotb7mc_alg6wab0a X60Qx_501 = atQ_0_Ivb7rdr1_tap0nnptj1((X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1){
    .a = {
      ax_1.fld_1, start_0, stop_0, step_2}}
  );
  DType_0_dtyez3dct1 X60Qx_502 = dtype_0_tap0nnptj1(a_23);
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_116 = X60Qx_501;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_501));
  Reading_0_tap0nnptj1 X60Qtmp_115 = (Reading_0_tap0nnptj1){
    .call_0 = IL64(11), .ints_0 = X60Qtmp_116}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_1 = partOf_0_tap0nnptj1(a_23, X60Qtmp_115, X60Qx_502, shape_12, strides_3);
  if  (X60QcanRaise_1.fld_0) {
    result_47.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_160 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1.fld_1);
        returnLabelX60Qh_2007: ;}}
    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_115);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_501);
    eQdestroy_1_Iez2nr5_alg6wab0a(strides_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(shape_12);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_497);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_495);
    exc_0_sysvq0asl = X60QexitExc_160;
    return result_47;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_117 = (&result_47.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_117));
  (*X60Qlhs_117) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_161 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_115);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_501);
  eQdestroy_1_Iez2nr5_alg6wab0a(strides_3);
  eQdestroy_1_Iez2nr5_alg6wab0a(shape_12);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_497);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_495);
  exc_0_sysvq0asl = X60QexitExc_161;
  return result_47;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 pick_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_24, NI64 axis_6, NI64 at_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_48;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&result_48));
  result_48.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_503 = shape_0_tap0nnptj1(a_24);
  NI64 X60Qx_504 = len_3_I12oavy1_alg6wab0a(X60Qx_503);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 ax_2 = axisIndex_0_shahzjeb5(axis_6, X60Qx_504);
  if  (ax_2.fld_0) {
    result_48.fld_0 = ax_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_162 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_503);
    exc_0_sysvq0asl = X60QexitExc_162;
    return result_48;}
  ;
  {
    if  (at_0 < IL64(0)) {
      {
        goto X60QL_506;}}
    ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_507 = shape_0_tap0nnptj1(a_24);
      NI64* X60Qx_508 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_507), ax_2.fld_1);
      if  ((!((*X60Qx_508) <= at_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_163 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_507);
          exc_0_sysvq0asl = X60QexitExc_163;
          goto X60QL_505;}}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_507);}
    X60QL_506: ;
    string_0_sysvq0asl X60Qdc_36 = dollarQ_6_Iubkifn_braz3ue8c(at_0);
    seq_0_Iotb7mc_alg6wab0a X60Qx_509 = shape_0_tap0nnptj1(a_24);
    NI64* X60Qx_510 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_509), ax_2.fld_1);
    string_0_sysvq0asl X60Qdc_37 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_510));
    NI64 X60Qx_511 = len_4_sysvq0asl(X60Qdc_36);
    NI64 X60Qx_512 = len_4_sysvq0asl(X60Qdc_37);
    string_0_sysvq0asl X60Qdc_38 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_511 + X60Qx_512)) + IL64(44))));
    add_2_sysvq0asl((&X60Qdc_38), (string_0_sysvq0asl){
      .bytes_0 = 9139576126728454ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_38), X60Qdc_36);
    add_2_sysvq0asl((&X60Qdc_38), (string_0_sysvq0asl){
      .bytes_0 = 8391735665840693502ull, .more_0 = (&strlit_0_I5236863827951641799_cpuy20tdr1)}
    );
    add_2_sysvq0asl((&X60Qdc_38), X60Qdc_37);
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_38);
    if  (X60QcanRaise_0) {
      result_48.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_164 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_38);
      nimStrDestroy(X60Qdc_37);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_509);
      nimStrDestroy(X60Qdc_36);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_503);
      exc_0_sysvq0asl = X60QexitExc_164;
      return result_48;}
    ;
    nimStrDestroy(X60Qdc_38);
    nimStrDestroy(X60Qdc_37);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_509);
    nimStrDestroy(X60Qdc_36);}
  X60QL_505: ;
  seq_0_Iotb7mc_alg6wab0a from0_2 = stridesOf_0_tap0nnptj1(a_24);
  seq_0_Iotb7mc_alg6wab0a left_1 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a strides_4 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  NI64 k_8 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_513 = shape_0_tap0nnptj1(a_24);
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_514 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_513));
  {
    NI64 X60Qii_291 = IL64(0);
    NI64 X60Qii_292 = len_6_I1j98r6_ans73xenm(X60Qx_514);
    if  (X60Qii_291 < X60Qii_292) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_293 = getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(X60Qx_514, X60Qii_291);
          {
            if  ((!(k_8 == ax_2.fld_1))) {
              {
                add_0_I8fahwb_ask5c81m5((&left_1), (*X60Qii_293));
                NI64* X60Qii_295 = getQ_8_Ii9b88k_ans73xenm((&from0_2), k_8);
                add_0_I8fahwb_ask5c81m5((&strides_4), (*X60Qii_295));}}
            ;
            k_8 = ((NI64)(k_8 + IL64(1)));}
          X60Qii_291 = ((NI64)(X60Qii_291 + IL64(1)));}
        X60Qii_292 = len_6_I1j98r6_ans73xenm(X60Qx_514);
        if (!(X60Qii_291 < X60Qii_292)) break;}}
    ;
    X60Qii_294: ;}
  XC2QXB4Qlx_1: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_516 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      ax_2.fld_1, at_0}}
  );
  DType_0_dtyez3dct1 X60Qx_517 = dtype_0_tap0nnptj1(a_24);
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_119 = X60Qx_516;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_516));
  Reading_0_tap0nnptj1 X60Qtmp_118 = (Reading_0_tap0nnptj1){
    .call_0 = IL64(12), .ints_0 = X60Qtmp_119}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_1 = partOf_0_tap0nnptj1(a_24, X60Qtmp_118, X60Qx_517, left_1, strides_4);
  if  (X60QcanRaise_1.fld_0) {
    result_48.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_165 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_118);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_516);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_513);
    eQdestroy_1_Iez2nr5_alg6wab0a(strides_4);
    eQdestroy_1_Iez2nr5_alg6wab0a(left_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(from0_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_503);
    exc_0_sysvq0asl = X60QexitExc_165;
    return result_48;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_120 = (&result_48.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_120));
  (*X60Qlhs_120) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_166 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_118);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_516);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_513);
  eQdestroy_1_Iez2nr5_alg6wab0a(strides_4);
  eQdestroy_1_Iez2nr5_alg6wab0a(left_1);
  eQdestroy_1_Iez2nr5_alg6wab0a(from0_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_503);
  exc_0_sysvq0asl = X60QexitExc_166;
  return result_48;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 diagonal_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_25, NI64 offset_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_49;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_2010 = (&(*(&result_49)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_2012 = (&(*destX60Qh_2010).place_0);
            {
              (*destX60Qh_2012) = NIM_NIL;
              returnLabelX60Qh_2013: ;}}
          returnLabelX60Qh_2011: ;}}
      returnLabelX60Qh_2009: ;}}
  result_49.fld_0 = IL64(0);
  NI64 row_2 = IL64(0);
  NI64 column_1 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_518;
  {
    {
      {
        {
          (*(&X60Qx_518)).len_0 = IL64(0);
          (*(&X60Qx_518)).data_0 = NIM_NIL;
          returnLabelX60Qh_2018: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_2019 = (*(*a_25.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_2021;
          {
            {
              X60QxX60Qh_2021 = aX60Qh_2019.len_0;
              returnLabelX60Qh_2027: ;}}
          {
            {
              if  (X60QxX60Qh_2021 == IL64(0)) {
                X60Qx_518 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2021, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_2030;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_2036;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2021, sizeof(NI64), &X60QconstRefTempX60Qh_2036);
                    memSizeX60Qh_2030 = X60QconstRefTempX60Qh_2036;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_2038;}
                    ;
                    XC2QXB4QczX60Qh_2037: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2021))) {
                      goto XC2QXB4QceX60Qh_2039;}
                    ;
                    XC2QXB4QctX60Qh_2038: ;
                    {
                      memSizeX60Qh_2030 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_2039: ;
                    returnLabelX60Qh_2040: ;}}
                void* X60QxX60Qh_2031 = alloc_1_sysvq0asl(memSizeX60Qh_2030);
                X60Qx_518 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2021, .data_0 = ((NI64*)X60QxX60Qh_2031)}
                ;
                if  ((!(X60Qx_518.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_2032 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_518.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_2030);}
                ;}
              ;
              returnLabelX60Qh_2033: ;}}
          NI64 iX60Qh_2022 = IL64(0);
          if  (iX60Qh_2022 < X60Qx_518.len_0) {
            while  (NIM_TRUE) {
              X60Qx_518.data_0[iX60Qh_2022] = aX60Qh_2019.data_0[iX60Qh_2022];
              iX60Qh_2022 = ((NI64)(iX60Qh_2022 + IL64(1)));
              if (!(iX60Qh_2022 < X60Qx_518.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2023: ;
          returnLabelX60Qh_2024: ;}}
      returnLabelX60Qh_2016: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 answer_0 = diagonalShape_0_shahzjeb5(X60Qx_518, offset_0, (&row_2), (&column_1));
  if  (answer_0.fld_0) {
    result_49.fld_0 = answer_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_167 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroy_1_Iez2nr5_alg6wab0a(answer_0.fld_1);
        returnLabelX60Qh_2042: ;}}
    {
      {
        if  ((!(X60Qx_518.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_2044 = IL64(0);
            XC2QXB4QlxX60Qh_2045: ;
            NB8 fencedX60Qh_2046;
            {
              {
                fencedX60Qh_2046 = NIM_FALSE;
                returnLabelX60Qh_2049: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_518.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_2046);}}
        ;
        returnLabelX60Qh_2047: ;}}
    exc_0_sysvq0asl = X60QexitExc_167;
    return result_49;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_519;
  {
    {
      {
        {
          (*(&X60Qx_519)).len_0 = IL64(0);
          (*(&X60Qx_519)).data_0 = NIM_NIL;
          returnLabelX60Qh_2054: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_2055 = (*(*a_25.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_2057;
          {
            {
              X60QxX60Qh_2057 = aX60Qh_2055.len_0;
              returnLabelX60Qh_2063: ;}}
          {
            {
              if  (X60QxX60Qh_2057 == IL64(0)) {
                X60Qx_519 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2057, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_2066;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_2072;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2057, sizeof(NI64), &X60QconstRefTempX60Qh_2072);
                    memSizeX60Qh_2066 = X60QconstRefTempX60Qh_2072;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_2074;}
                    ;
                    XC2QXB4QczX60Qh_2073: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2057))) {
                      goto XC2QXB4QceX60Qh_2075;}
                    ;
                    XC2QXB4QctX60Qh_2074: ;
                    {
                      memSizeX60Qh_2066 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_2075: ;
                    returnLabelX60Qh_2076: ;}}
                void* X60QxX60Qh_2067 = alloc_1_sysvq0asl(memSizeX60Qh_2066);
                X60Qx_519 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2057, .data_0 = ((NI64*)X60QxX60Qh_2067)}
                ;
                if  ((!(X60Qx_519.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_2068 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_519.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_2066);}
                ;}
              ;
              returnLabelX60Qh_2069: ;}}
          NI64 iX60Qh_2058 = IL64(0);
          if  (iX60Qh_2058 < X60Qx_519.len_0) {
            while  (NIM_TRUE) {
              X60Qx_519.data_0[iX60Qh_2058] = aX60Qh_2055.data_0[iX60Qh_2058];
              iX60Qh_2058 = ((NI64)(iX60Qh_2058 + IL64(1)));
              if (!(iX60Qh_2058 < X60Qx_519.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2059: ;
          returnLabelX60Qh_2060: ;}}
      returnLabelX60Qh_2052: ;}}
  NI64 n_5;
  {
    {
      n_5 = X60Qx_519.len_0;
      returnLabelX60Qh_2079: ;}}
  seq_0_Iotb7mc_alg6wab0a from0_3;
  {
    {
      {
        {
          (*(&from0_3)).len_0 = IL64(0);
          (*(&from0_3)).data_0 = NIM_NIL;
          returnLabelX60Qh_2088: ;}}
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_2082;
      {
        {
          (*(&X60QxX60Qh_2082)).len_0 = IL64(0);
          (*(&X60QxX60Qh_2082)).data_0 = NIM_NIL;
          returnLabelX60Qh_2090: ;}}
      NI64 X60QxX60Qh_2083;
      {
        {
          X60QxX60Qh_2083 = (*a_25.place_0).d_00.whole_0.len_0;
          returnLabelX60Qh_2093: ;}}
      if  (IL64(0) < X60QxX60Qh_2083) {
        {
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_2094 = (*a_25.place_0).d_00.strides_0;
            {
              NI64 X60QxX60Qh_2096;
              {
                {
                  X60QxX60Qh_2096 = aX60Qh_2094.len_0;
                  returnLabelX60Qh_2102: ;}}
              X60QxX60Qh_2082 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(X60QxX60Qh_2096);
              NI64 iX60Qh_2097 = IL64(0);
              if  (iX60Qh_2097 < X60QxX60Qh_2082.len_0) {
                while  (NIM_TRUE) {
                  X60QxX60Qh_2082.data_0[iX60Qh_2097] = aX60Qh_2094.data_0[iX60Qh_2097];
                  iX60Qh_2097 = ((NI64)(iX60Qh_2097 + IL64(1)));
                  if (!(iX60Qh_2097 < X60QxX60Qh_2082.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_2098: ;
              returnLabelX60Qh_2099: ;}}}}
      else {
        {
          seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_2084;
          {
            {
              {
                {
                  (*(&X60QxX60Qh_2084)).len_0 = IL64(0);
                  (*(&X60QxX60Qh_2084)).data_0 = NIM_NIL;
                  returnLabelX60Qh_2107: ;}}
              X60QxX60Qh_2084 = eQdup_1_Is27omc_alg6wab0a((*(*a_25.place_0).d_00.step_0).d_00.shape_0);
              returnLabelX60Qh_2105: ;}}
          seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_2085 = rowStrides_0_shahzjeb5(X60QxX60Qh_2084);
          X60QxX60Qh_2082 = X60QxX60Qh_2085;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60QxX60Qh_2084);}}
      ;
      from0_3 = X60QxX60Qh_2082;
      returnLabelX60Qh_2086: ;}}
  seq_0_Iotb7mc_alg6wab0a strides_5 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  NI64 k_9 = IL64(0);
  if  (k_9 < ((NI64)(n_5 - IL64(2)))) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_520 = getQ_8_Ii9b88k_ans73xenm((&from0_3), k_9);
        add_0_I8fahwb_ask5c81m5((&strides_5), (*X60Qx_520));
        k_9 = ((NI64)(k_9 + IL64(1)));}
      if (!(k_9 < ((NI64)(n_5 - IL64(2))))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64* X60Qx_521 = getQ_8_Ii9b88k_ans73xenm((&from0_3), ((NI64)(n_5 - IL64(2))));
  NI64* X60Qx_522 = getQ_8_Ii9b88k_ans73xenm((&from0_3), ((NI64)(n_5 - IL64(1))));
  add_0_I8fahwb_ask5c81m5((&strides_5), ((NI64)((*X60Qx_521) + (*X60Qx_522))));
  seq_0_Iotb7mc_alg6wab0a X60Qx_523 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      offset_0}}
  );
  DType_0_dtyez3dct1 X60Qx_524;
  {
    {
      X60Qx_524 = (*(*a_25.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_2110: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_122 = X60Qx_523;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_523));
  Reading_0_tap0nnptj1 X60Qtmp_121 = (Reading_0_tap0nnptj1){
    .call_0 = IL64(13), .ints_0 = X60Qtmp_122}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_0 = partOf_0_tap0nnptj1(a_25, X60Qtmp_121, X60Qx_524, answer_0.fld_1, strides_5);
  if  (X60QcanRaise_0.fld_0) {
    result_49.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_168 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_0);
    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_121);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_523);
    eQdestroy_1_Iez2nr5_alg6wab0a(strides_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(from0_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_519);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(answer_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_518);
    exc_0_sysvq0asl = X60QexitExc_168;
    return result_49;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_123 = (&result_49.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_123));
  (*X60Qlhs_123) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_169 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_0);
  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_121);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_523);
  eQdestroy_1_Iez2nr5_alg6wab0a(strides_5);
  eQdestroy_1_Iez2nr5_alg6wab0a(from0_3);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_519);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(answer_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_518);
  exc_0_sysvq0asl = X60QexitExc_169;
  return result_49;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 broadcastTo_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_26, seq_0_Iotb7mc_alg6wab0a shape_7){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_50;
  {
    {
      {
        TapeArray_0_tap0nnptj1* destX60Qh_2113 = (&(*(&result_50)).fld_1);
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_2115 = (&(*destX60Qh_2113).place_0);
            {
              (*destX60Qh_2115) = NIM_NIL;
              returnLabelX60Qh_2116: ;}}
          returnLabelX60Qh_2114: ;}}
      returnLabelX60Qh_2112: ;}}
  result_50.fld_0 = IL64(0);
  NB8 ok_1 = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a X60Qx_525;
  {
    {
      {
        {
          (*(&X60Qx_525)).len_0 = IL64(0);
          (*(&X60Qx_525)).data_0 = NIM_NIL;
          returnLabelX60Qh_2121: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_2122 = (*(*a_26.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_2124;
          {
            {
              X60QxX60Qh_2124 = aX60Qh_2122.len_0;
              returnLabelX60Qh_2130: ;}}
          {
            {
              if  (X60QxX60Qh_2124 == IL64(0)) {
                X60Qx_525 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2124, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_2133;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_2139;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2124, sizeof(NI64), &X60QconstRefTempX60Qh_2139);
                    memSizeX60Qh_2133 = X60QconstRefTempX60Qh_2139;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_2141;}
                    ;
                    XC2QXB4QczX60Qh_2140: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2124))) {
                      goto XC2QXB4QceX60Qh_2142;}
                    ;
                    XC2QXB4QctX60Qh_2141: ;
                    {
                      memSizeX60Qh_2133 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_2142: ;
                    returnLabelX60Qh_2143: ;}}
                void* X60QxX60Qh_2134 = alloc_1_sysvq0asl(memSizeX60Qh_2133);
                X60Qx_525 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2124, .data_0 = ((NI64*)X60QxX60Qh_2134)}
                ;
                if  ((!(X60Qx_525.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_2135 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_525.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_2133);}
                ;}
              ;
              returnLabelX60Qh_2136: ;}}
          NI64 iX60Qh_2125 = IL64(0);
          if  (iX60Qh_2125 < X60Qx_525.len_0) {
            while  (NIM_TRUE) {
              X60Qx_525.data_0[iX60Qh_2125] = aX60Qh_2122.data_0[iX60Qh_2125];
              iX60Qh_2125 = ((NI64)(iX60Qh_2125 + IL64(1)));
              if (!(iX60Qh_2125 < X60Qx_525.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2126: ;
          returnLabelX60Qh_2127: ;}}
      returnLabelX60Qh_2119: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_526;
  {
    {
      {
        {
          (*(&X60Qx_526)).len_0 = IL64(0);
          (*(&X60Qx_526)).data_0 = NIM_NIL;
          returnLabelX60Qh_2152: ;}}
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_2146;
      {
        {
          (*(&X60QxX60Qh_2146)).len_0 = IL64(0);
          (*(&X60QxX60Qh_2146)).data_0 = NIM_NIL;
          returnLabelX60Qh_2154: ;}}
      NI64 X60QxX60Qh_2147;
      {
        {
          X60QxX60Qh_2147 = (*a_26.place_0).d_00.whole_0.len_0;
          returnLabelX60Qh_2157: ;}}
      if  (IL64(0) < X60QxX60Qh_2147) {
        {
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_2158 = (*a_26.place_0).d_00.strides_0;
            {
              NI64 X60QxX60Qh_2160;
              {
                {
                  X60QxX60Qh_2160 = aX60Qh_2158.len_0;
                  returnLabelX60Qh_2166: ;}}
              {
                {
                  if  (X60QxX60Qh_2160 == IL64(0)) {
                    X60QxX60Qh_2146 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_2160, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_2169;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_2175;
                        LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2160, sizeof(NI64), &X60QconstRefTempX60Qh_2175);
                        memSizeX60Qh_2169 = X60QconstRefTempX60Qh_2175;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_2177;}
                        ;
                        XC2QXB4QczX60Qh_2176: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2160))) {
                          goto XC2QXB4QceX60Qh_2178;}
                        ;
                        XC2QXB4QctX60Qh_2177: ;
                        {
                          memSizeX60Qh_2169 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_2178: ;
                        returnLabelX60Qh_2179: ;}}
                    void* X60QxX60Qh_2170 = alloc_1_sysvq0asl(memSizeX60Qh_2169);
                    X60QxX60Qh_2146 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_2160, .data_0 = ((NI64*)X60QxX60Qh_2170)}
                    ;
                    if  ((!(X60QxX60Qh_2146.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_2171 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60QxX60Qh_2146.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_2169);}
                    ;}
                  ;
                  returnLabelX60Qh_2172: ;}}
              NI64 iX60Qh_2161 = IL64(0);
              if  (iX60Qh_2161 < X60QxX60Qh_2146.len_0) {
                while  (NIM_TRUE) {
                  X60QxX60Qh_2146.data_0[iX60Qh_2161] = aX60Qh_2158.data_0[iX60Qh_2161];
                  iX60Qh_2161 = ((NI64)(iX60Qh_2161 + IL64(1)));
                  if (!(iX60Qh_2161 < X60QxX60Qh_2146.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_2162: ;
              returnLabelX60Qh_2163: ;}}}}
      else {
        {
          seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_2148;
          {
            {
              {
                {
                  (*(&X60QxX60Qh_2148)).len_0 = IL64(0);
                  (*(&X60QxX60Qh_2148)).data_0 = NIM_NIL;
                  returnLabelX60Qh_2184: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a aX60Qh_2185 = (*(*a_26.place_0).d_00.step_0).d_00.shape_0;
                {
                  NI64 X60QxX60Qh_2187;
                  {
                    {
                      X60QxX60Qh_2187 = aX60Qh_2185.len_0;
                      returnLabelX60Qh_2193: ;}}
                  {
                    {
                      if  (X60QxX60Qh_2187 == IL64(0)) {
                        X60QxX60Qh_2148 = (seq_0_Iotb7mc_alg6wab0a){
                          .len_0 = X60QxX60Qh_2187, .data_0 = NIM_NIL}
                        ;}
                      else {
                        NI64 memSizeX60Qh_2196 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(X60QxX60Qh_2187);
                        void* X60QxX60Qh_2197 = alloc_1_sysvq0asl(memSizeX60Qh_2196);
                        X60QxX60Qh_2148 = (seq_0_Iotb7mc_alg6wab0a){
                          .len_0 = X60QxX60Qh_2187, .data_0 = ((NI64*)X60QxX60Qh_2197)}
                        ;
                        if  ((!(X60QxX60Qh_2148.data_0 == NIM_NIL))) {
                          string_0_sysvq0asl X60QxX60Qh_2198 = (string_0_sysvq0asl){
                            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                          ;}
                        else {
                          X60QxX60Qh_2148.len_0 = IL64(0);
                          oomHandler_0_sysvq0asl(memSizeX60Qh_2196);}
                        ;}
                      ;
                      returnLabelX60Qh_2199: ;}}
                  NI64 iX60Qh_2188 = IL64(0);
                  if  (iX60Qh_2188 < X60QxX60Qh_2148.len_0) {
                    while  (NIM_TRUE) {
                      X60QxX60Qh_2148.data_0[iX60Qh_2188] = aX60Qh_2185.data_0[iX60Qh_2188];
                      iX60Qh_2188 = ((NI64)(iX60Qh_2188 + IL64(1)));
                      if (!(iX60Qh_2188 < X60QxX60Qh_2148.len_0)) break;}}
                  ;
                  XC2QXB4QlxX60Qh_2189: ;
                  returnLabelX60Qh_2190: ;}}
              returnLabelX60Qh_2182: ;}}
          seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_2149 = rowStrides_0_shahzjeb5(X60QxX60Qh_2148);
          X60QxX60Qh_2146 = X60QxX60Qh_2149;
          {
            {
              if  ((!(X60QxX60Qh_2148.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_2201 = IL64(0);
                  XC2QXB4QlxX60Qh_2202: ;
                  NB8 fencedX60Qh_2203;
                  {
                    {
                      fencedX60Qh_2203 = NIM_FALSE;
                      returnLabelX60Qh_2206: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60QxX60Qh_2148.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_2203);}}
              ;
              returnLabelX60Qh_2204: ;}}}}
      ;
      X60Qx_526 = X60QxX60Qh_2146;
      returnLabelX60Qh_2150: ;}}
  seq_0_Iotb7mc_alg6wab0a strides_6 = broadcastStrides_0_shahzjeb5(X60Qx_525, X60Qx_526, shape_7, (&ok_1));
  if  ((!ok_1)) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_527 = shape_0_tap0nnptj1(a_26);
      string_0_sysvq0asl X60Qdc_39 = shapeText_0_val65rcmq1(X60Qx_527);
      string_0_sysvq0asl X60Qdc_40 = shapeText_0_val65rcmq1(shape_7);
      NI64 X60Qx_528 = len_4_sysvq0asl(X60Qdc_39);
      NI64 X60Qx_529 = len_4_sysvq0asl(X60Qdc_40);
      string_0_sysvq0asl X60Qdc_41 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_528 + X60Qx_529)) + IL64(33))));
      add_2_sysvq0asl((&X60Qdc_41), (string_0_sysvq0asl){
        .bytes_0 = 7018986602234410238ull, .more_0 = (&strlit_0_I8853427438068790155_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_41), X60Qdc_39);
      add_2_sysvq0asl((&X60Qdc_41), (string_0_sysvq0asl){
        .bytes_0 = 7935469422924538110ull, .more_0 = (&strlit_0_I11024289555222739595_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_41), X60Qdc_40);
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_41);
      if  (X60QcanRaise_0) {
        result_50.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_170 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_41);
        nimStrDestroy(X60Qdc_40);
        nimStrDestroy(X60Qdc_39);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_527);
        eQdestroy_1_Iez2nr5_alg6wab0a(strides_6);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_526);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_525);
        exc_0_sysvq0asl = X60QexitExc_170;
        return result_50;}
      ;
      nimStrDestroy(X60Qdc_41);
      nimStrDestroy(X60Qdc_40);
      nimStrDestroy(X60Qdc_39);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_527);}}
  ;
  DType_0_dtyez3dct1 X60Qx_530 = dtype_0_tap0nnptj1(a_26);
  seq_0_Iotb7mc_alg6wab0a X60Qxc_52 = eQdup_1_Is27omc_alg6wab0a(shape_7);
  Reading_0_tap0nnptj1 X60Qtmp_124 = (Reading_0_tap0nnptj1){
    .call_0 = IL64(14), .ints_0 = X60Qxc_52}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_1 = partOf_0_tap0nnptj1(a_26, X60Qtmp_124, X60Qx_530, shape_7, strides_6);
  if  (X60QcanRaise_1.fld_0) {
    result_50.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_171 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1.fld_1);
        returnLabelX60Qh_2208: ;}}
    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(strides_6);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_526);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_525);
    exc_0_sysvq0asl = X60QexitExc_171;
    return result_50;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_125 = (&result_50.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_125));
  (*X60Qlhs_125) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_172 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_1);
  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qtmp_124);
  eQdestroy_1_Iez2nr5_alg6wab0a(strides_6);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_526);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_525);
  exc_0_sysvq0asl = X60QexitExc_172;
  return result_50;}
NB8 writeable_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_27){
  NB8 result_51;
  NB8 X60Qx_531;
  if  ((!(*a_27.place_0).d_00.locked_0)) {
    {
      X60Qx_531 = (!(*a_27.place_0).d_00.stretched_0);}}
  else {
    {
      X60Qx_531 = NIM_FALSE;}}
  ;
  result_51 = X60Qx_531;
  {
    NI64 X60Qx_533;
    {
      {
        X60Qx_533 = (*a_27.place_0).d_00.whole_0.len_0;
        returnLabelX60Qh_2211: ;}}
    if  ((!(IL64(0) < X60Qx_533))) {
      {
        goto X60QL_532;}}
    ;
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_534;
      {
        seq_0_Iztfini_tap0nnptj1* sX60Qh_2212 = (&(*a_27.place_0).d_00.whole_0);
        {
          if  ((!(IL64(0) < (*sX60Qh_2212).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(0)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_534 = (&(*(&(*sX60Qh_2212))).data_0[IL64(0)]);
              returnLabelX60Qh_2219: ;}}
          returnLabelX60Qh_2215: ;}}
      if  ((!(*(*X60Qx_534)).d_00.locked_0)) {
        {
          goto X60QL_532;}}
      ;}
    result_51 = NIM_FALSE;}
  X60QL_532: ;
  return result_51;}
void lock_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_28){
  NI64 X60Qx_535;
  {
    {
      X60Qx_535 = (*(*a_28).place_0).d_00.whole_0.len_0;
      returnLabelX60Qh_2222: ;}}
  if  (IL64(0) < X60Qx_535) {
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_536;
      {
        seq_0_Iztfini_tap0nnptj1* sX60Qh_2223 = (&(*(*a_28).place_0).d_00.whole_0);
        {
          if  ((!(IL64(0) < (*sX60Qh_2223).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(0)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_536 = (&(*(&(*sX60Qh_2223))).data_0[IL64(0)]);
              returnLabelX60Qh_2230: ;}}
          returnLabelX60Qh_2226: ;}}
      (*(*X60Qx_536)).d_00.locked_0 = NIM_TRUE;}}
  else {
    {
      (*(*a_28).place_0).d_00.locked_0 = NIM_TRUE;}}
  ;}
ErrorCode_0_sysvq0asl refuseWrite_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_29, TapeArray_0_tap0nnptj1 b_3){
  NB8 X60Qx_537 = writeable_0_tap0nnptj1(a_29);
  if  ((!X60Qx_537)) {
    {
      if  ((*a_29.place_0).d_00.stretched_0) {
        {
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
            .bytes_0 = 8241904473126499582ull, .more_0 = (&strlit_0_I7275570352615176861_cpuy20tdr1)}
          );
          if  (X60QcanRaise_0) {
            return X60QcanRaise_0;}
          ;}}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 8241904473126499582ull, .more_0 = (&strlit_0_I15260651093204321259_cpuy20tdr1)}
      );
      if  (X60QcanRaise_1) {
        return X60QcanRaise_1;}
      ;}}
  ;
  DType_0_dtyez3dct1 X60Qx_538 = dtype_0_tap0nnptj1(a_29);
  DType_0_dtyez3dct1 X60Qx_539 = dtype_0_tap0nnptj1(b_3);
  if  ((!(X60Qx_538 == X60Qx_539))) {
    {
      DType_0_dtyez3dct1 X60Qx_540 = dtype_0_tap0nnptj1(b_3);
      string_0_sysvq0asl X60Qdc_42 = name_0_dtyez3dct1(X60Qx_540);
      DType_0_dtyez3dct1 X60Qx_541 = dtype_0_tap0nnptj1(a_29);
      string_0_sysvq0asl X60Qdc_43 = name_0_dtyez3dct1(X60Qx_541);
      NI64 X60Qx_542 = len_4_sysvq0asl(X60Qdc_42);
      NI64 X60Qx_543 = len_4_sysvq0asl(X60Qdc_43);
      string_0_sysvq0asl X60Qdc_44 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_542 + X60Qx_543)) + IL64(47))));
      add_2_sysvq0asl((&X60Qdc_44), (string_0_sysvq0asl){
        .bytes_0 = 7453010382050981886ull, .more_0 = (&strlit_0_I17315126524248070429_braz3ue8c)}
      );
      add_2_sysvq0asl((&X60Qdc_44), X60Qdc_42);
      add_2_sysvq0asl((&X60Qdc_44), (string_0_sysvq0asl){
        .bytes_0 = 6998716366793023742ull, .more_0 = (&strlit_0_I14803565864370819106_braz3ue8c)}
      );
      add_2_sysvq0asl((&X60Qdc_44), X60Qdc_43);
      add_2_sysvq0asl((&X60Qdc_44), (string_0_sysvq0asl){
        .bytes_0 = 8462097074047361278ull, .more_0 = (&strlit_0_I562679482137643882_cpuy20tdr1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_44);
      if  (X60QcanRaise_2) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_173 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_44);
        nimStrDestroy(X60Qdc_43);
        nimStrDestroy(X60Qdc_42);
        exc_0_sysvq0asl = X60QexitExc_173;
        return X60QcanRaise_2;}
      ;
      nimStrDestroy(X60Qdc_44);
      nimStrDestroy(X60Qdc_43);
      nimStrDestroy(X60Qdc_42);}}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl becomes_0_tap0nnptj1(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* whole_0, X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* step_3){
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qlhs_126 = (&(*whole_0).d_00.step_0);
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qlhs_127 = (*whole_0).d_00.step_0;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_53;
  {
    {
      if  (step_3) {
        arcInc_0_sysvq0asl((&(*step_3).r_00));}
      ;
      X60Qxc_53 = step_3;
      returnLabelX60Qh_2233: ;}}
  (*X60Qlhs_126) = X60Qxc_53;
  {
    {
      if  (X60Qlhs_127) {
        NB8 X60QxX60Qh_2235 = arcDec_0_sysvq0asl((&(*X60Qlhs_127).r_00));
        if  (X60QxX60Qh_2235) {
          {
            Step_Obj_0_tap0nnptj1* destX60Qh_2237 = (&(*X60Qlhs_127).d_00);
            {
              {
                seq_0_Iyggxd91_tap0nnptj1 sX60Qh_2239 = (*destX60Qh_2237).inputs_0;
                {
                  if  ((!(sX60Qh_2239.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_2240 = IL64(0);
                      if  (iX60Qh_2240 < sX60Qh_2239.len_0) {
                        while  (NIM_TRUE) {
                          {
                            eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_2239.data_0[iX60Qh_2240]);
                            iX60Qh_2240 = ((NI64)(iX60Qh_2240 + IL64(1)));}
                          if (!(iX60Qh_2240 < sX60Qh_2239.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_2241: ;
                      NB8 fencedX60Qh_2242;
                      {
                        {
                          fencedX60Qh_2242 = NIM_FALSE;
                          returnLabelX60Qh_2245: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2239.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_2242);}}
                  ;
                  returnLabelX60Qh_2243: ;}}
              {
                seq_0_I59hxbx_tap0nnptj1 sX60Qh_2246 = (*destX60Qh_2237).path_0;
                {
                  if  ((!(sX60Qh_2246.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_2247 = IL64(0);
                      if  (iX60Qh_2247 < sX60Qh_2246.len_0) {
                        while  (NIM_TRUE) {
                          {
                            {
                              Reading_0_tap0nnptj1 destX60Qh_2251 = sX60Qh_2246.data_0[iX60Qh_2247];
                              {
                                eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_2251.ints_0);
                                returnLabelX60Qh_2252: ;}}
                            iX60Qh_2247 = ((NI64)(iX60Qh_2247 + IL64(1)));}
                          if (!(iX60Qh_2247 < sX60Qh_2246.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_2248: ;
                      NB8 fencedX60Qh_2249;
                      {
                        {
                          fencedX60Qh_2249 = NIM_FALSE;
                          returnLabelX60Qh_2254: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2246.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_2249);}}
                  ;
                  returnLabelX60Qh_2250: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_2255 = (*destX60Qh_2237).ints_0;
                {
                  if  ((!(sX60Qh_2255.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_2256 = IL64(0);
                      XC2QXB4QlxX60Qh_2257: ;
                      NB8 fencedX60Qh_2258;
                      {
                        {
                          fencedX60Qh_2258 = NIM_FALSE;
                          returnLabelX60Qh_2261: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2255.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_2258);}}
                  ;
                  returnLabelX60Qh_2259: ;}}
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2262 = (*destX60Qh_2237).held_0;
                {
                  if  (destX60Qh_2262) {
                    NB8 X60QxX60Qh_2263 = arcDec_0_sysvq0asl((&(*destX60Qh_2262).r_00));
                    if  (X60QxX60Qh_2263) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2262).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2262);}
                    ;}
                  ;
                  returnLabelX60Qh_2264: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_2265 = (*destX60Qh_2237).shape_0;
                {
                  if  ((!(sX60Qh_2265.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_2266 = IL64(0);
                      XC2QXB4QlxX60Qh_2267: ;
                      NB8 fencedX60Qh_2268;
                      {
                        {
                          fencedX60Qh_2268 = NIM_FALSE;
                          returnLabelX60Qh_2271: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2265.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_2268);}}
                  ;
                  returnLabelX60Qh_2269: ;}}
              returnLabelX60Qh_2238: ;}}
          deallocFixed_0_sysvq0asl(X60Qlhs_127);}
        ;}
      ;
      returnLabelX60Qh_2236: ;}}
  (*whole_0).d_00.writes_0 = ((NI64)((*whole_0).d_00.writes_0 + IL64(1)));
  if  (((NI64)IL64(1000)) <= (*step_3).d_00.depth_0) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = run_0_tap0nnptj1(step_3);
      if  (X60QcanRaise_0) {
        return X60QcanRaise_0;}
      ;}}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl recordWrite_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_30, Call_0_tap0nnptj1 call_2, seq_0_Ic0k024_dis5o5k5u1 inputs_2, seq_0_Iotb7mc_alg6wab0a ints_2){
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_544;
  eQwasmovedQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_544));
  NI64 X60Qx_545 = len_3_I1mb3a51_tap0nnptj1((*a_30.place_0).d_00.whole_0);
  if  (IL64(0) < X60Qx_545) {
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_546 = getQ_8_Ie91gah_tap0nnptj1((&(*a_30.place_0).d_00.whole_0), IL64(0));
      X60Qx_544 = eQdupQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qx_546));}}
  else {
    {
      X60Qx_544 = eQdupQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(a_30.place_0);}}
  ;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* whole_2 = X60Qx_544;
  eQwasmovedQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_544));
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_54 = eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*whole_2).d_00.step_0);
  seq_0_Iyggxd91_tap0nnptj1 read_1 = atQ_0_Iuf2dnu_tap0nnptj1((X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1){
    .a = {
      X60Qxc_54}}
  );
  openArray_0_Is1cpu01_tap0nnptj1 X60Qx_547 = toOpenArray_1_I6okucs1_tap0nnptj1((&inputs_2));
  {
    NI64 X60Qii_296 = IL64(0);
    NI64 X60Qii_297 = len_6_If4qjbm_tap0nnptj1(X60Qx_547);
    if  (X60Qii_296 < X60Qii_297) {
      while  (NIM_TRUE) {
        {
          TapeArray_0_tap0nnptj1* X60Qii_298 = getQ_11_Ieuiyuc1X60Qbody_0_tap0nnptj1(X60Qx_547, X60Qii_296);
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qii_300 = now_0_tap0nnptj1((*X60Qii_298));
            if  (X60Qii_300.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_174 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qii_300);
              eQdestroy_1_Isq5cku_tap0nnptj1(read_1);
              eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(whole_2);
              eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_544);
              exc_0_sysvq0asl = X60QexitExc_174;
              return X60Qii_300.fld_0;}
            ;
            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qtmp_128 = X60Qii_300.fld_1;
            eQwasmovedQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qii_300.fld_1));
            add_0_Iwtsdg91_tap0nnptj1((&read_1), X60Qtmp_128);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qii_300);}
          X60Qii_296 = ((NI64)(X60Qii_296 + IL64(1)));}
        X60Qii_297 = len_6_If4qjbm_tap0nnptj1(X60Qx_547);
        if (!(X60Qii_296 < X60Qii_297)) break;}}
    ;
    X60Qii_299: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* s_42 = newStep_0_tap0nnptj1(IL64(4), read_1, (*(*whole_2).d_00.step_0).d_00.dtype_0, (*(*whole_2).d_00.step_0).d_00.shape_0);
  (*s_42).d_00.call_0 = call_2;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_129 = (&(*s_42).d_00.ints_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_130 = (*s_42).d_00.ints_0;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_55 = eQdup_1_Is27omc_alg6wab0a(ints_2);
  (*X60Qlhs_129) = X60Qxc_55;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qlhs_130);
  seq_0_I59hxbx_tap0nnptj1* X60Qlhs_131 = (&(*s_42).d_00.path_0);
  seq_0_I59hxbx_tap0nnptj1 X60Qlhs_132 = (*s_42).d_00.path_0;
  seq_0_I59hxbx_tap0nnptj1 X60Qxc_56 = eQdup_1_Icaol1g_tap0nnptj1((*a_30.place_0).d_00.path_0);
  (*X60Qlhs_131) = X60Qxc_56;
  eQdestroy_1_I63v34k1_tap0nnptj1(X60Qlhs_132);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = becomes_0_tap0nnptj1(whole_2, s_42);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_175 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_42);
    eQdestroy_1_Isq5cku_tap0nnptj1(read_1);
    eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(whole_2);
    eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_544);
    exc_0_sysvq0asl = X60QexitExc_175;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_176 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_42);
  eQdestroy_1_Isq5cku_tap0nnptj1(read_1);
  eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(whole_2);
  eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_544);
  exc_0_sysvq0asl = X60QexitExc_176;
  return IL64(0);}
ErrorCode_0_sysvq0asl write_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_31, TapeArray_0_tap0nnptj1 b_4){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = refuseWrite_0_tap0nnptj1((*a_31), b_4);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  {
    NI64 X60Qx_550 = len_3_I1mb3a51_tap0nnptj1((*(*a_31).place_0).d_00.whole_0);
    if  ((!(X60Qx_550 == IL64(0)))) {
      {
        goto X60QL_549;}}
    ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_551 = shape_0_tap0nnptj1((*a_31));
      seq_0_Iotb7mc_alg6wab0a X60Qx_552 = shape_0_tap0nnptj1(b_4);
      NB8 X60Qx_553 = sameShape_0_val65rcmq1(X60Qx_551, X60Qx_552);
      if  ((!X60Qx_553)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_177 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_552);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_551);
          exc_0_sysvq0asl = X60QexitExc_177;
          goto X60QL_549;}}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_552);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_551);}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qx_554 = now_0_tap0nnptj1(b_4);
    if  (X60Qx_554.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_178 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_554);
      exc_0_sysvq0asl = X60QexitExc_178;
      return X60Qx_554.fld_0;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_1 = becomes_0_tap0nnptj1((*a_31).place_0, X60Qx_554.fld_1);
    if  (X60QcanRaise_1) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_179 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_554);
      exc_0_sysvq0asl = X60QexitExc_179;
      return X60QcanRaise_1;}
    ;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_180 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_554);
    exc_0_sysvq0asl = X60QexitExc_180;
    return IL64(0);}
  X60QL_549: ;
  NB8 ok_2 = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a X60Qx_555 = shape_0_tap0nnptj1(b_4);
  seq_0_Iotb7mc_alg6wab0a X60Qx_556 = shape_0_tap0nnptj1(b_4);
  seq_0_Iotb7mc_alg6wab0a X60Qx_557 = rowStrides_0_shahzjeb5(X60Qx_556);
  seq_0_Iotb7mc_alg6wab0a X60Qx_558 = shape_0_tap0nnptj1((*a_31));
  seq_0_Iotb7mc_alg6wab0a X60Qx_559 = broadcastStrides_0_shahzjeb5(X60Qx_555, X60Qx_557, X60Qx_558, (&ok_2));
  if  ((!ok_2)) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_560 = shape_0_tap0nnptj1(b_4);
      string_0_sysvq0asl X60Qdc_45 = shapeText_0_val65rcmq1(X60Qx_560);
      seq_0_Iotb7mc_alg6wab0a X60Qx_561 = shape_0_tap0nnptj1((*a_31));
      string_0_sysvq0asl X60Qdc_46 = shapeText_0_val65rcmq1(X60Qx_561);
      NI64 X60Qx_562 = len_4_sysvq0asl(X60Qdc_45);
      NI64 X60Qx_563 = len_4_sysvq0asl(X60Qdc_46);
      string_0_sysvq0asl X60Qdc_47 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_562 + X60Qx_563)) + IL64(40))));
      add_2_sysvq0asl((&X60Qdc_47), (string_0_sysvq0asl){
        .bytes_0 = 7309449296458310142ull, .more_0 = (&strlit_0_I11139239514497188475_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_47), X60Qdc_45);
      add_2_sysvq0asl((&X60Qdc_47), (string_0_sysvq0asl){
        .bytes_0 = 8390046051173867774ull, .more_0 = (&strlit_0_I12323762797243261030_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_47), X60Qdc_46);
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_47);
      if  (X60QcanRaise_2) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_181 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_47);
        nimStrDestroy(X60Qdc_46);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_561);
        nimStrDestroy(X60Qdc_45);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_560);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_559);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_558);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_557);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_556);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_555);
        exc_0_sysvq0asl = X60QexitExc_181;
        return X60QcanRaise_2;}
      ;
      nimStrDestroy(X60Qdc_47);
      nimStrDestroy(X60Qdc_46);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_561);
      nimStrDestroy(X60Qdc_45);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_560);}}
  ;
  TapeArray_0_tap0nnptj1 X60Qxc_57 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(b_4);
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_564 = atQ_0_I8j9hpo1_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1){
    .a = {
      X60Qxc_57}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_565 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  ErrorCode_0_sysvq0asl X60QcanRaise_3 = recordWrite_0_tap0nnptj1((*a_31), IL64(17), X60Qx_564, X60Qx_565);
  if  (X60QcanRaise_3) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_182 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_565);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_564);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_559);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_558);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_557);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_556);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_555);
    exc_0_sysvq0asl = X60QexitExc_182;
    return X60QcanRaise_3;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_183 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_565);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_564);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_559);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_558);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_557);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_556);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_555);
  exc_0_sysvq0asl = X60QexitExc_183;
  return IL64(0);}
ErrorCode_0_sysvq0asl writeWhere_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_32, TapeArray_0_tap0nnptj1 mask_0, TapeArray_0_tap0nnptj1 b_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = refuseWrite_0_tap0nnptj1((*a_32), b_5);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_566;
  {
    {
      X60Qx_566 = (*(*mask_0.place_0).d_00.step_0).d_00.dtype_0;
      returnLabelX60Qh_2274: ;}}
  if  ((!(X60Qx_566 == IL64(0)))) {
    {
      DType_0_dtyez3dct1 X60Qx_567;
      {
        {
          X60Qx_567 = (*(*mask_0.place_0).d_00.step_0).d_00.dtype_0;
          returnLabelX60Qh_2277: ;}}
      string_0_sysvq0asl X60Qx_568 = name_0_dtyez3dct1(X60Qx_567);
      string_0_sysvq0asl X60Qx_569 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 2336087694001594878ull, .more_0 = (&strlit_0_I874712173214820637_cpuy20tdr1)}
      , X60Qx_568);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_569);
      if  (X60QcanRaise_1) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_184 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_569);
        nimStrDestroy(X60Qx_568);
        exc_0_sysvq0asl = X60QexitExc_184;
        return X60QcanRaise_1;}
      ;
      nimStrDestroy(X60Qx_569);
      nimStrDestroy(X60Qx_568);}}
  ;
  NB8 fits_0 = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a X60Qx_570;
  {
    {
      {
        {
          (*(&X60Qx_570)).len_0 = IL64(0);
          (*(&X60Qx_570)).data_0 = NIM_NIL;
          returnLabelX60Qh_2282: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_2283 = (*(*mask_0.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_2285;
          {
            {
              X60QxX60Qh_2285 = aX60Qh_2283.len_0;
              returnLabelX60Qh_2291: ;}}
          {
            {
              if  (X60QxX60Qh_2285 == IL64(0)) {
                X60Qx_570 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2285, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_2294;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_2300;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2285, sizeof(NI64), &X60QconstRefTempX60Qh_2300);
                    memSizeX60Qh_2294 = X60QconstRefTempX60Qh_2300;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_2302;}
                    ;
                    XC2QXB4QczX60Qh_2301: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2285))) {
                      goto XC2QXB4QceX60Qh_2303;}
                    ;
                    XC2QXB4QctX60Qh_2302: ;
                    {
                      memSizeX60Qh_2294 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_2303: ;
                    returnLabelX60Qh_2304: ;}}
                void* X60QxX60Qh_2295 = alloc_1_sysvq0asl(memSizeX60Qh_2294);
                X60Qx_570 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2285, .data_0 = ((NI64*)X60QxX60Qh_2295)}
                ;
                if  ((!(X60Qx_570.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_2296 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_570.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_2294);}
                ;}
              ;
              returnLabelX60Qh_2297: ;}}
          NI64 iX60Qh_2286 = IL64(0);
          if  (iX60Qh_2286 < X60Qx_570.len_0) {
            while  (NIM_TRUE) {
              X60Qx_570.data_0[iX60Qh_2286] = aX60Qh_2283.data_0[iX60Qh_2286];
              iX60Qh_2286 = ((NI64)(iX60Qh_2286 + IL64(1)));
              if (!(iX60Qh_2286 < X60Qx_570.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2287: ;
          returnLabelX60Qh_2288: ;}}
      returnLabelX60Qh_2280: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_571;
  {
    {
      {
        {
          (*(&X60Qx_571)).len_0 = IL64(0);
          (*(&X60Qx_571)).data_0 = NIM_NIL;
          returnLabelX60Qh_2309: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_2310 = (*(*mask_0.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_2312;
          {
            {
              X60QxX60Qh_2312 = aX60Qh_2310.len_0;
              returnLabelX60Qh_2318: ;}}
          {
            {
              if  (X60QxX60Qh_2312 == IL64(0)) {
                X60Qx_571 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2312, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_2321;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_2327;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2312, sizeof(NI64), &X60QconstRefTempX60Qh_2327);
                    memSizeX60Qh_2321 = X60QconstRefTempX60Qh_2327;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_2329;}
                    ;
                    XC2QXB4QczX60Qh_2328: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2312))) {
                      goto XC2QXB4QceX60Qh_2330;}
                    ;
                    XC2QXB4QctX60Qh_2329: ;
                    {
                      memSizeX60Qh_2321 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_2330: ;
                    returnLabelX60Qh_2331: ;}}
                void* X60QxX60Qh_2322 = alloc_1_sysvq0asl(memSizeX60Qh_2321);
                X60Qx_571 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2312, .data_0 = ((NI64*)X60QxX60Qh_2322)}
                ;
                if  ((!(X60Qx_571.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_2323 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_571.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_2321);}
                ;}
              ;
              returnLabelX60Qh_2324: ;}}
          NI64 iX60Qh_2313 = IL64(0);
          if  (iX60Qh_2313 < X60Qx_571.len_0) {
            while  (NIM_TRUE) {
              X60Qx_571.data_0[iX60Qh_2313] = aX60Qh_2310.data_0[iX60Qh_2313];
              iX60Qh_2313 = ((NI64)(iX60Qh_2313 + IL64(1)));
              if (!(iX60Qh_2313 < X60Qx_571.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2314: ;
          returnLabelX60Qh_2315: ;}}
      returnLabelX60Qh_2307: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_572 = rowStrides_0_shahzjeb5(X60Qx_571);
  seq_0_Iotb7mc_alg6wab0a X60Qx_573;
  {
    TapeArray_0_tap0nnptj1 aX60Qh_2332 = (*a_32);
    {
      {
        {
          (*(&X60Qx_573)).len_0 = IL64(0);
          (*(&X60Qx_573)).data_0 = NIM_NIL;
          returnLabelX60Qh_2336: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_2337 = (*(*aX60Qh_2332.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_2339;
          {
            {
              X60QxX60Qh_2339 = aX60Qh_2337.len_0;
              returnLabelX60Qh_2345: ;}}
          {
            {
              if  (X60QxX60Qh_2339 == IL64(0)) {
                X60Qx_573 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2339, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_2348;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_2354;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2339, sizeof(NI64), &X60QconstRefTempX60Qh_2354);
                    memSizeX60Qh_2348 = X60QconstRefTempX60Qh_2354;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_2356;}
                    ;
                    XC2QXB4QczX60Qh_2355: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2339))) {
                      goto XC2QXB4QceX60Qh_2357;}
                    ;
                    XC2QXB4QctX60Qh_2356: ;
                    {
                      memSizeX60Qh_2348 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_2357: ;
                    returnLabelX60Qh_2358: ;}}
                void* X60QxX60Qh_2349 = alloc_1_sysvq0asl(memSizeX60Qh_2348);
                X60Qx_573 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2339, .data_0 = ((NI64*)X60QxX60Qh_2349)}
                ;
                if  ((!(X60Qx_573.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_2350 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_573.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_2348);}
                ;}
              ;
              returnLabelX60Qh_2351: ;}}
          NI64 iX60Qh_2340 = IL64(0);
          if  (iX60Qh_2340 < X60Qx_573.len_0) {
            while  (NIM_TRUE) {
              X60Qx_573.data_0[iX60Qh_2340] = aX60Qh_2337.data_0[iX60Qh_2340];
              iX60Qh_2340 = ((NI64)(iX60Qh_2340 + IL64(1)));
              if (!(iX60Qh_2340 < X60Qx_573.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2341: ;
          returnLabelX60Qh_2342: ;}}
      returnLabelX60Qh_2334: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_574 = broadcastStrides_0_shahzjeb5(X60Qx_570, X60Qx_572, X60Qx_573, (&fits_0));
  if  ((!fits_0)) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_575;
      {
        {
          {
            {
              (*(&X60Qx_575)).len_0 = IL64(0);
              (*(&X60Qx_575)).data_0 = NIM_NIL;
              returnLabelX60Qh_2363: ;}}
          X60Qx_575 = eQdup_1_Is27omc_alg6wab0a((*(*mask_0.place_0).d_00.step_0).d_00.shape_0);
          returnLabelX60Qh_2361: ;}}
      string_0_sysvq0asl X60Qdc_48 = shapeText_0_val65rcmq1(X60Qx_575);
      seq_0_Iotb7mc_alg6wab0a X60Qx_576 = shape_0_tap0nnptj1((*a_32));
      string_0_sysvq0asl X60Qdc_49 = shapeText_0_val65rcmq1(X60Qx_576);
      NI64 X60Qx_577 = len_4_sysvq0asl(X60Qdc_48);
      NI64 X60Qx_578 = len_4_sysvq0asl(X60Qdc_49);
      string_0_sysvq0asl X60Qdc_50 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_577 + X60Qx_578)) + IL64(38))));
      add_2_sysvq0asl((&X60Qdc_50), (string_0_sysvq0asl){
        .bytes_0 = 2336087694001594878ull, .more_0 = (&strlit_0_I7277705501484823792_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_50), X60Qdc_48);
      add_2_sysvq0asl((&X60Qdc_50), (string_0_sysvq0asl){
        .bytes_0 = 2336912048571490558ull, .more_0 = (&strlit_0_I15984497332292335284_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_50), X60Qdc_49);
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_50);
      if  (X60QcanRaise_2) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_185 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_50);
        nimStrDestroy(X60Qdc_49);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_576);
        nimStrDestroy(X60Qdc_48);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_575);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_574);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_573);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_572);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_571);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_570);
        exc_0_sysvq0asl = X60QexitExc_185;
        return X60QcanRaise_2;}
      ;
      nimStrDestroy(X60Qdc_50);
      nimStrDestroy(X60Qdc_49);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_576);
      nimStrDestroy(X60Qdc_48);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_575);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_579 = shape_0_tap0nnptj1(b_5);
  seq_0_Iotb7mc_alg6wab0a X60Qx_580 = shape_0_tap0nnptj1(b_5);
  seq_0_Iotb7mc_alg6wab0a X60Qx_581 = rowStrides_0_shahzjeb5(X60Qx_580);
  seq_0_Iotb7mc_alg6wab0a X60Qx_582 = shape_0_tap0nnptj1((*a_32));
  seq_0_Iotb7mc_alg6wab0a X60Qx_583 = broadcastStrides_0_shahzjeb5(X60Qx_579, X60Qx_581, X60Qx_582, (&fits_0));
  if  ((!fits_0)) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_584 = shape_0_tap0nnptj1(b_5);
      string_0_sysvq0asl X60Qdc_51 = shapeText_0_val65rcmq1(X60Qx_584);
      seq_0_Iotb7mc_alg6wab0a X60Qx_585 = shape_0_tap0nnptj1((*a_32));
      string_0_sysvq0asl X60Qdc_52 = shapeText_0_val65rcmq1(X60Qx_585);
      NI64 X60Qx_586 = len_4_sysvq0asl(X60Qdc_51);
      NI64 X60Qx_587 = len_4_sysvq0asl(X60Qdc_52);
      string_0_sysvq0asl X60Qdc_53 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_586 + X60Qx_587)) + IL64(40))));
      add_2_sysvq0asl((&X60Qdc_53), (string_0_sysvq0asl){
        .bytes_0 = 7309449296458310142ull, .more_0 = (&strlit_0_I11139239514497188475_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_53), X60Qdc_51);
      add_2_sysvq0asl((&X60Qdc_53), (string_0_sysvq0asl){
        .bytes_0 = 8390046051173867774ull, .more_0 = (&strlit_0_I12323762797243261030_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_53), X60Qdc_52);
      ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1(X60Qdc_53);
      if  (X60QcanRaise_3) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_186 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_53);
        nimStrDestroy(X60Qdc_52);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_585);
        nimStrDestroy(X60Qdc_51);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_584);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_583);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_582);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_581);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_580);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_579);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_574);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_573);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_572);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_571);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_570);
        exc_0_sysvq0asl = X60QexitExc_186;
        return X60QcanRaise_3;}
      ;
      nimStrDestroy(X60Qdc_53);
      nimStrDestroy(X60Qdc_52);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_585);
      nimStrDestroy(X60Qdc_51);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_584);}}
  ;
  NI64 X60Qx_588 = len_3_I1mb3a51_tap0nnptj1((*(*a_32).place_0).d_00.whole_0);
  if  (X60Qx_588 == IL64(0)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60Qx_589 = select_0_tap0nnptj1(mask_0, b_5, (*a_32));
      if  (X60Qx_589.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_187 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_589.fld_1);
            returnLabelX60Qh_2365: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_583);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_582);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_581);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_580);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_579);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_574);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_573);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_572);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_571);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_570);
        exc_0_sysvq0asl = X60QexitExc_187;
        return X60Qx_589.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qx_590 = now_0_tap0nnptj1(X60Qx_589.fld_1);
      if  (X60Qx_590.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_188 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_590);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_589);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_583);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_582);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_581);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_580);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_579);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_574);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_573);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_572);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_571);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_570);
        exc_0_sysvq0asl = X60QexitExc_188;
        return X60Qx_590.fld_0;}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_4 = becomes_0_tap0nnptj1((*a_32).place_0, X60Qx_590.fld_1);
      if  (X60QcanRaise_4) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_189 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_590);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_589);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_583);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_582);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_581);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_580);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_579);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_574);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_573);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_572);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_571);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_570);
        exc_0_sysvq0asl = X60QexitExc_189;
        return X60QcanRaise_4;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_590);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_589);}}
  else {
    {
      TapeArray_0_tap0nnptj1 X60Qxc_58 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(mask_0);
      TapeArray_0_tap0nnptj1 X60Qxc_59 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(b_5);
      seq_0_Ic0k024_dis5o5k5u1 X60Qx_591 = atQ_0_Ibxq5la_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1){
        .a = {
          X60Qxc_58, X60Qxc_59}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qx_592 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
      ErrorCode_0_sysvq0asl X60QcanRaise_5 = recordWrite_0_tap0nnptj1((*a_32), IL64(18), X60Qx_591, X60Qx_592);
      if  (X60QcanRaise_5) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_190 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_592);
        eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_591);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_583);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_582);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_581);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_580);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_579);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_574);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_573);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_572);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_571);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_570);
        exc_0_sysvq0asl = X60QexitExc_190;
        return X60QcanRaise_5;}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_592);
      eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_591);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_191 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_583);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_582);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_581);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_580);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_579);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_574);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_573);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_572);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_571);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_570);
  exc_0_sysvq0asl = X60QexitExc_191;
  return IL64(0);}
ErrorCode_0_sysvq0asl scatter_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_33, TapeArray_0_tap0nnptj1 places_0, NI64 axis_7, NI64 axes_2, TapeArray_0_tap0nnptj1 b_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = refuseWrite_0_tap0nnptj1((*a_33), b_6);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  {
    if  (axes_2 < IL64(0)) {
      {
        goto X60QL_594;}}
    ;
    if  (axis_7 < IL64(0)) {
      {
        goto X60QL_594;}}
    ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_595;
      {
        TapeArray_0_tap0nnptj1 aX60Qh_2366 = (*a_33);
        {
          {
            {
              (*(&X60Qx_595)).len_0 = IL64(0);
              (*(&X60Qx_595)).data_0 = NIM_NIL;
              returnLabelX60Qh_2370: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_2371 = (*(*aX60Qh_2366.place_0).d_00.step_0).d_00.shape_0;
            {
              NI64 X60QxX60Qh_2373;
              {
                {
                  X60QxX60Qh_2373 = aX60Qh_2371.len_0;
                  returnLabelX60Qh_2379: ;}}
              {
                {
                  if  (X60QxX60Qh_2373 == IL64(0)) {
                    X60Qx_595 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_2373, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_2382;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_2388;
                        LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2373, sizeof(NI64), &X60QconstRefTempX60Qh_2388);
                        memSizeX60Qh_2382 = X60QconstRefTempX60Qh_2388;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_2390;}
                        ;
                        XC2QXB4QczX60Qh_2389: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2373))) {
                          goto XC2QXB4QceX60Qh_2391;}
                        ;
                        XC2QXB4QctX60Qh_2390: ;
                        {
                          memSizeX60Qh_2382 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_2391: ;
                        returnLabelX60Qh_2392: ;}}
                    void* X60QxX60Qh_2383 = alloc_1_sysvq0asl(memSizeX60Qh_2382);
                    X60Qx_595 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_2373, .data_0 = ((NI64*)X60QxX60Qh_2383)}
                    ;
                    if  ((!(X60Qx_595.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_2384 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60Qx_595.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_2382);}
                    ;}
                  ;
                  returnLabelX60Qh_2385: ;}}
              NI64 iX60Qh_2374 = IL64(0);
              if  (iX60Qh_2374 < X60Qx_595.len_0) {
                while  (NIM_TRUE) {
                  X60Qx_595.data_0[iX60Qh_2374] = aX60Qh_2371.data_0[iX60Qh_2374];
                  iX60Qh_2374 = ((NI64)(iX60Qh_2374 + IL64(1)));
                  if (!(iX60Qh_2374 < X60Qx_595.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_2375: ;
              returnLabelX60Qh_2376: ;}}
          returnLabelX60Qh_2368: ;}}
      NI64 X60Qx_596;
      {
        {
          X60Qx_596 = X60Qx_595.len_0;
          returnLabelX60Qh_2395: ;}}
      if  ((!(X60Qx_596 < ((NI64)(axis_7 + axes_2))))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_192 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              if  ((!(X60Qx_595.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_2397 = IL64(0);
                  XC2QXB4QlxX60Qh_2398: ;
                  NB8 fencedX60Qh_2399;
                  {
                    {
                      fencedX60Qh_2399 = NIM_FALSE;
                      returnLabelX60Qh_2402: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_595.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_2399);}}
              ;
              returnLabelX60Qh_2400: ;}}
          exc_0_sysvq0asl = X60QexitExc_192;
          goto X60QL_593;}}
      ;
      {
        {
          if  ((!(X60Qx_595.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2404 = IL64(0);
              XC2QXB4QlxX60Qh_2405: ;
              NB8 fencedX60Qh_2406;
              {
                {
                  fencedX60Qh_2406 = NIM_FALSE;
                  returnLabelX60Qh_2409: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_595.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2406);}}
          ;
          returnLabelX60Qh_2407: ;}}}
    X60QL_594: ;
    string_0_sysvq0asl X60Qdc_54;
    {
      {
        nimStrWasMoved((&X60Qdc_54));
        X60Qdc_54 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_54), axes_2);
        returnLabelX60Qh_2412: ;}}
    string_0_sysvq0asl X60Qdc_55;
    {
      {
        nimStrWasMoved((&X60Qdc_55));
        X60Qdc_55 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_55), axis_7);
        returnLabelX60Qh_2415: ;}}
    seq_0_Iotb7mc_alg6wab0a X60Qx_597;
    {
      TapeArray_0_tap0nnptj1 aX60Qh_2416 = (*a_33);
      {
        {
          {
            (*(&X60Qx_597)).len_0 = IL64(0);
            (*(&X60Qx_597)).data_0 = NIM_NIL;
            returnLabelX60Qh_2420: ;}}
        {
          seq_0_Iotb7mc_alg6wab0a aX60Qh_2421 = (*(*aX60Qh_2416.place_0).d_00.step_0).d_00.shape_0;
          {
            NI64 X60QxX60Qh_2423;
            {
              {
                X60QxX60Qh_2423 = aX60Qh_2421.len_0;
                returnLabelX60Qh_2429: ;}}
            {
              {
                if  (X60QxX60Qh_2423 == IL64(0)) {
                  X60Qx_597 = (seq_0_Iotb7mc_alg6wab0a){
                    .len_0 = X60QxX60Qh_2423, .data_0 = NIM_NIL}
                  ;}
                else {
                  NI64 memSizeX60Qh_2432;
                  {
                    {
                      NI64 X60QconstRefTempX60Qh_2438;
                      LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2423, sizeof(NI64), &X60QconstRefTempX60Qh_2438);
                      memSizeX60Qh_2432 = X60QconstRefTempX60Qh_2438;
                      if  (LENGC_OVF_) {
                        goto XC2QXB4QctX60Qh_2440;}
                      ;
                      XC2QXB4QczX60Qh_2439: ;
                      if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2423))) {
                        goto XC2QXB4QceX60Qh_2441;}
                      ;
                      XC2QXB4QctX60Qh_2440: ;
                      {
                        memSizeX60Qh_2432 = ((NI64)IL64(9223372036854775807));}
                      XC2QXB4QceX60Qh_2441: ;
                      returnLabelX60Qh_2442: ;}}
                  void* X60QxX60Qh_2433 = alloc_1_sysvq0asl(memSizeX60Qh_2432);
                  X60Qx_597 = (seq_0_Iotb7mc_alg6wab0a){
                    .len_0 = X60QxX60Qh_2423, .data_0 = ((NI64*)X60QxX60Qh_2433)}
                  ;
                  if  ((!(X60Qx_597.data_0 == NIM_NIL))) {
                    string_0_sysvq0asl X60QxX60Qh_2434 = (string_0_sysvq0asl){
                      .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                    ;}
                  else {
                    X60Qx_597.len_0 = IL64(0);
                    oomHandler_0_sysvq0asl(memSizeX60Qh_2432);}
                  ;}
                ;
                returnLabelX60Qh_2435: ;}}
            NI64 iX60Qh_2424 = IL64(0);
            if  (iX60Qh_2424 < X60Qx_597.len_0) {
              while  (NIM_TRUE) {
                X60Qx_597.data_0[iX60Qh_2424] = aX60Qh_2421.data_0[iX60Qh_2424];
                iX60Qh_2424 = ((NI64)(iX60Qh_2424 + IL64(1)));
                if (!(iX60Qh_2424 < X60Qx_597.len_0)) break;}}
            ;
            XC2QXB4QlxX60Qh_2425: ;
            returnLabelX60Qh_2426: ;}}
        returnLabelX60Qh_2418: ;}}
    NI64 X60Qx_598;
    {
      {
        X60Qx_598 = X60Qx_597.len_0;
        returnLabelX60Qh_2445: ;}}
    string_0_sysvq0asl X60Qdc_56;
    {
      {
        nimStrWasMoved((&X60Qdc_56));
        X60Qdc_56 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_56), X60Qx_598);
        returnLabelX60Qh_2448: ;}}
    NI64 X60Qx_599 = len_4_sysvq0asl(X60Qdc_54);
    NI64 X60Qx_600 = len_4_sysvq0asl(X60Qdc_55);
    NI64 X60Qx_601 = len_4_sysvq0asl(X60Qdc_56);
    string_0_sysvq0asl X60Qdc_57 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_599 + X60Qx_600)) + X60Qx_601)) + IL64(49))));
    add_2_sysvq0asl((&X60Qdc_57), (string_0_sysvq0asl){
      .bytes_0 = 8243122736170497022ull, .more_0 = (&strlit_0_I5599442247105544704_cpuy20tdr1)}
    );
    add_2_sysvq0asl((&X60Qdc_57), X60Qdc_54);
    add_2_sysvq0asl((&X60Qdc_57), (string_0_sysvq0asl){
      .bytes_0 = 7359008670771912958ull, .more_0 = (&strlit_0_I1702454083252534125_cpuy20tdr1)}
    );
    add_2_sysvq0asl((&X60Qdc_57), X60Qdc_55);
    add_2_sysvq0asl((&X60Qdc_57), (string_0_sysvq0asl){
      .bytes_0 = 7953674075495214334ull, .more_0 = (&strlit_0_I2858626300673098256_cpuy20tdr1)}
    );
    add_2_sysvq0asl((&X60Qdc_57), X60Qdc_56);
    ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_57);
    if  (X60QcanRaise_1) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_193 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_57);
      nimStrDestroy(X60Qdc_56);
      {
        {
          if  ((!(X60Qx_597.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2450 = IL64(0);
              XC2QXB4QlxX60Qh_2451: ;
              NB8 fencedX60Qh_2452;
              {
                {
                  fencedX60Qh_2452 = NIM_FALSE;
                  returnLabelX60Qh_2455: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_597.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2452);}}
          ;
          returnLabelX60Qh_2453: ;}}
      nimStrDestroy(X60Qdc_55);
      nimStrDestroy(X60Qdc_54);
      exc_0_sysvq0asl = X60QexitExc_193;
      return X60QcanRaise_1;}
    ;
    nimStrDestroy(X60Qdc_57);
    nimStrDestroy(X60Qdc_56);
    {
      {
        if  ((!(X60Qx_597.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_2457 = IL64(0);
            XC2QXB4QlxX60Qh_2458: ;
            NB8 fencedX60Qh_2459;
            {
              {
                fencedX60Qh_2459 = NIM_FALSE;
                returnLabelX60Qh_2462: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_597.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_2459);}}
        ;
        returnLabelX60Qh_2460: ;}}
    nimStrDestroy(X60Qdc_55);
    nimStrDestroy(X60Qdc_54);}
  X60QL_593: ;
  TapeArray_0_tap0nnptj1 X60Qxc_60;
  {
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QxX60Qh_2465;
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_2467 = places_0.place_0;
        {
          if  (srcX60Qh_2467) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_2467).r_00));}
          ;
          X60QxX60Qh_2465 = srcX60Qh_2467;
          returnLabelX60Qh_2469: ;}}
      X60Qxc_60.place_0 = X60QxX60Qh_2465;
      returnLabelX60Qh_2466: ;}}
  TapeArray_0_tap0nnptj1 X60Qxc_61 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(b_6);
  seq_0_Ic0k024_dis5o5k5u1 X60Qx_602 = atQ_0_Ibxq5la_tap0nnptj1((X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1){
    .a = {
      X60Qxc_60, X60Qxc_61}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_603 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      axis_7, axes_2}}
  );
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = recordWrite_0_tap0nnptj1((*a_33), IL64(19), X60Qx_602, X60Qx_603);
  if  (X60QcanRaise_2) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_194 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_603);
    eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_602);
    exc_0_sysvq0asl = X60QexitExc_194;
    return X60QcanRaise_2;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_195 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_603);
  eQdestroy_1_I0b3ajt_dis5o5k5u1(X60Qx_602);
  exc_0_sysvq0asl = X60QexitExc_195;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_34, openArray_0_Ij9i6zj_alg6wab0a index_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 result_52;
  result_52.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 s_43 = now_0_tap0nnptj1(a_34);
  if  (s_43.fld_0) {
    result_52.fld_0 = s_43.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_196 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_2472 = s_43.fld_1;
          {
            if  (destX60Qh_2472) {
              NB8 X60QxX60Qh_2473 = arcDec_0_sysvq0asl((&(*destX60Qh_2472).r_00));
              if  (X60QxX60Qh_2473) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_2475 = (&(*destX60Qh_2472).d_00);
                  {
                    {
                      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_2477 = (*destX60Qh_2475).inputs_0;
                      {
                        if  ((!(sX60Qh_2477.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2478 = IL64(0);
                            if  (iX60Qh_2478 < sX60Qh_2477.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_2477.data_0[iX60Qh_2478]);
                                  iX60Qh_2478 = ((NI64)(iX60Qh_2478 + IL64(1)));}
                                if (!(iX60Qh_2478 < sX60Qh_2477.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_2479: ;
                            NB8 fencedX60Qh_2480 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2477.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2480);}}
                        ;
                        returnLabelX60Qh_2481: ;}}
                    {
                      seq_0_I59hxbx_tap0nnptj1 sX60Qh_2482 = (*destX60Qh_2475).path_0;
                      {
                        if  ((!(sX60Qh_2482.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2483 = IL64(0);
                            if  (iX60Qh_2483 < sX60Qh_2482.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_2482.data_0[iX60Qh_2483]);
                                  iX60Qh_2483 = ((NI64)(iX60Qh_2483 + IL64(1)));}
                                if (!(iX60Qh_2483 < sX60Qh_2482.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_2484: ;
                            NB8 fencedX60Qh_2485 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2482.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2485);}}
                        ;
                        returnLabelX60Qh_2486: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_2487 = (*destX60Qh_2475).ints_0;
                      {
                        if  ((!(sX60Qh_2487.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2488 = IL64(0);
                            XC2QXB4QlxX60Qh_2489: ;
                            NB8 fencedX60Qh_2490 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2487.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2490);}}
                        ;
                        returnLabelX60Qh_2491: ;}}
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2492 = (*destX60Qh_2475).held_0;
                      {
                        if  (destX60Qh_2492) {
                          NB8 X60QxX60Qh_2493 = arcDec_0_sysvq0asl((&(*destX60Qh_2492).r_00));
                          if  (X60QxX60Qh_2493) {
                            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2492).d_00));
                            deallocFixed_0_sysvq0asl(destX60Qh_2492);}
                          ;}
                        ;
                        returnLabelX60Qh_2494: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_2495 = (*destX60Qh_2475).shape_0;
                      {
                        if  ((!(sX60Qh_2495.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2496 = IL64(0);
                            XC2QXB4QlxX60Qh_2497: ;
                            NB8 fencedX60Qh_2498 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2495.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2498);}}
                        ;
                        returnLabelX60Qh_2499: ;}}
                    returnLabelX60Qh_2476: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2472);}
              ;}
            ;
            returnLabelX60Qh_2474: ;}}
        returnLabelX60Qh_2471: ;}}
    exc_0_sysvq0asl = X60QexitExc_196;
    return result_52;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = run_0_tap0nnptj1(s_43.fld_1);
  if  (X60QcanRaise_0) {
    result_52.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_197 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_2502 = s_43.fld_1;
          {
            if  (destX60Qh_2502) {
              NB8 X60QxX60Qh_2503 = arcDec_0_sysvq0asl((&(*destX60Qh_2502).r_00));
              if  (X60QxX60Qh_2503) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_2505 = (&(*destX60Qh_2502).d_00);
                  {
                    {
                      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_2507 = (*destX60Qh_2505).inputs_0;
                      {
                        if  ((!(sX60Qh_2507.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2508 = IL64(0);
                            if  (iX60Qh_2508 < sX60Qh_2507.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_2507.data_0[iX60Qh_2508]);
                                  iX60Qh_2508 = ((NI64)(iX60Qh_2508 + IL64(1)));}
                                if (!(iX60Qh_2508 < sX60Qh_2507.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_2509: ;
                            NB8 fencedX60Qh_2510 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2507.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2510);}}
                        ;
                        returnLabelX60Qh_2511: ;}}
                    {
                      seq_0_I59hxbx_tap0nnptj1 sX60Qh_2512 = (*destX60Qh_2505).path_0;
                      {
                        if  ((!(sX60Qh_2512.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2513 = IL64(0);
                            if  (iX60Qh_2513 < sX60Qh_2512.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_2512.data_0[iX60Qh_2513]);
                                  iX60Qh_2513 = ((NI64)(iX60Qh_2513 + IL64(1)));}
                                if (!(iX60Qh_2513 < sX60Qh_2512.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_2514: ;
                            NB8 fencedX60Qh_2515 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2512.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2515);}}
                        ;
                        returnLabelX60Qh_2516: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_2517 = (*destX60Qh_2505).ints_0;
                      {
                        if  ((!(sX60Qh_2517.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2518 = IL64(0);
                            XC2QXB4QlxX60Qh_2519: ;
                            NB8 fencedX60Qh_2520 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2517.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2520);}}
                        ;
                        returnLabelX60Qh_2521: ;}}
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2522 = (*destX60Qh_2505).held_0;
                      {
                        if  (destX60Qh_2522) {
                          NB8 X60QxX60Qh_2523 = arcDec_0_sysvq0asl((&(*destX60Qh_2522).r_00));
                          if  (X60QxX60Qh_2523) {
                            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2522).d_00));
                            deallocFixed_0_sysvq0asl(destX60Qh_2522);}
                          ;}
                        ;
                        returnLabelX60Qh_2524: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_2525 = (*destX60Qh_2505).shape_0;
                      {
                        if  ((!(sX60Qh_2525.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2526 = IL64(0);
                            XC2QXB4QlxX60Qh_2527: ;
                            NB8 fencedX60Qh_2528 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2525.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2528);}}
                        ;
                        returnLabelX60Qh_2529: ;}}
                    returnLabelX60Qh_2506: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2502);}
              ;}
            ;
            returnLabelX60Qh_2504: ;}}
        returnLabelX60Qh_2501: ;}}
    exc_0_sysvq0asl = X60QexitExc_197;
    return result_52;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60QcanRaise_1 = item_0_cpuy20tdr1((*s_43.fld_1).d_00.held_0, index_0);
  if  (X60QcanRaise_1.fld_0) {
    result_52.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_198 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_2532 = s_43.fld_1;
          {
            if  (destX60Qh_2532) {
              NB8 X60QxX60Qh_2533 = arcDec_0_sysvq0asl((&(*destX60Qh_2532).r_00));
              if  (X60QxX60Qh_2533) {
                {
                  Step_Obj_0_tap0nnptj1* destX60Qh_2535 = (&(*destX60Qh_2532).d_00);
                  {
                    {
                      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_2537 = (*destX60Qh_2535).inputs_0;
                      {
                        if  ((!(sX60Qh_2537.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2538 = IL64(0);
                            if  (iX60Qh_2538 < sX60Qh_2537.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_2537.data_0[iX60Qh_2538]);
                                  iX60Qh_2538 = ((NI64)(iX60Qh_2538 + IL64(1)));}
                                if (!(iX60Qh_2538 < sX60Qh_2537.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_2539: ;
                            NB8 fencedX60Qh_2540 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2537.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2540);}}
                        ;
                        returnLabelX60Qh_2541: ;}}
                    {
                      seq_0_I59hxbx_tap0nnptj1 sX60Qh_2542 = (*destX60Qh_2535).path_0;
                      {
                        if  ((!(sX60Qh_2542.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2543 = IL64(0);
                            if  (iX60Qh_2543 < sX60Qh_2542.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_2542.data_0[iX60Qh_2543]);
                                  iX60Qh_2543 = ((NI64)(iX60Qh_2543 + IL64(1)));}
                                if (!(iX60Qh_2543 < sX60Qh_2542.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_2544: ;
                            NB8 fencedX60Qh_2545 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2542.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2545);}}
                        ;
                        returnLabelX60Qh_2546: ;}}
                    eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_2535).ints_0);
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2547 = (*destX60Qh_2535).held_0;
                      {
                        if  (destX60Qh_2547) {
                          NB8 X60QxX60Qh_2548 = arcDec_0_sysvq0asl((&(*destX60Qh_2547).r_00));
                          if  (X60QxX60Qh_2548) {
                            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2547).d_00));
                            deallocFixed_0_sysvq0asl(destX60Qh_2547);}
                          ;}
                        ;
                        returnLabelX60Qh_2549: ;}}
                    eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_2535).shape_0);
                    returnLabelX60Qh_2536: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2532);}
              ;}
            ;
            returnLabelX60Qh_2534: ;}}
        returnLabelX60Qh_2531: ;}}
    exc_0_sysvq0asl = X60QexitExc_198;
    return result_52;}
  ;
  result_52.fld_1 = X60QcanRaise_1.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_199 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(s_43.fld_1);
      returnLabelX60Qh_2551: ;}}
  exc_0_sysvq0asl = X60QexitExc_199;
  return result_52;}
ErrorCode_0_sysvq0asl setItem_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_35, openArray_0_Ij9i6zj_alg6wab0a index_1, Scalar_0_scaaox7jj* s_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 X60Qx_604;
  {
    {
      X60Qx_604 = index_1.len_0;
      returnLabelX60Qh_2554: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_605;
  {
    TapeArray_0_tap0nnptj1 aX60Qh_2555 = (*a_35);
    {
      {
        {
          (*(&X60Qx_605)).len_0 = IL64(0);
          (*(&X60Qx_605)).data_0 = NIM_NIL;
          returnLabelX60Qh_2559: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_2560 = (*(*aX60Qh_2555.place_0).d_00.step_0).d_00.shape_0;
        {
          NI64 X60QxX60Qh_2562;
          {
            {
              X60QxX60Qh_2562 = aX60Qh_2560.len_0;
              returnLabelX60Qh_2568: ;}}
          {
            {
              if  (X60QxX60Qh_2562 == IL64(0)) {
                X60Qx_605 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2562, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_2571;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_2577;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2562, sizeof(NI64), &X60QconstRefTempX60Qh_2577);
                    memSizeX60Qh_2571 = X60QconstRefTempX60Qh_2577;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_2579;}
                    ;
                    XC2QXB4QczX60Qh_2578: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2562))) {
                      goto XC2QXB4QceX60Qh_2580;}
                    ;
                    XC2QXB4QctX60Qh_2579: ;
                    {
                      memSizeX60Qh_2571 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_2580: ;
                    returnLabelX60Qh_2581: ;}}
                void* X60QxX60Qh_2572 = alloc_1_sysvq0asl(memSizeX60Qh_2571);
                X60Qx_605 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_2562, .data_0 = ((NI64*)X60QxX60Qh_2572)}
                ;
                if  ((!(X60Qx_605.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_2573 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_605.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_2571);}
                ;}
              ;
              returnLabelX60Qh_2574: ;}}
          NI64 iX60Qh_2563 = IL64(0);
          if  (iX60Qh_2563 < X60Qx_605.len_0) {
            while  (NIM_TRUE) {
              X60Qx_605.data_0[iX60Qh_2563] = aX60Qh_2560.data_0[iX60Qh_2563];
              iX60Qh_2563 = ((NI64)(iX60Qh_2563 + IL64(1)));
              if (!(iX60Qh_2563 < X60Qx_605.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2564: ;
          returnLabelX60Qh_2565: ;}}
      returnLabelX60Qh_2557: ;}}
  NI64 X60Qx_606;
  {
    {
      X60Qx_606 = X60Qx_605.len_0;
      returnLabelX60Qh_2584: ;}}
  if  ((!(X60Qx_604 == X60Qx_606))) {
    {
      NI64 X60Qx_607;
      {
        {
          X60Qx_607 = index_1.len_0;
          returnLabelX60Qh_2587: ;}}
      string_0_sysvq0asl X60Qdc_58;
      {
        {
          nimStrWasMoved((&X60Qdc_58));
          X60Qdc_58 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_58), X60Qx_607);
          returnLabelX60Qh_2590: ;}}
      seq_0_Iotb7mc_alg6wab0a X60Qx_608;
      {
        TapeArray_0_tap0nnptj1 aX60Qh_2591 = (*a_35);
        {
          {
            {
              (*(&X60Qx_608)).len_0 = IL64(0);
              (*(&X60Qx_608)).data_0 = NIM_NIL;
              returnLabelX60Qh_2595: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_2596 = (*(*aX60Qh_2591.place_0).d_00.step_0).d_00.shape_0;
            {
              NI64 X60QxX60Qh_2598;
              {
                {
                  X60QxX60Qh_2598 = aX60Qh_2596.len_0;
                  returnLabelX60Qh_2604: ;}}
              {
                {
                  if  (X60QxX60Qh_2598 == IL64(0)) {
                    X60Qx_608 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_2598, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_2607;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_2613;
                        LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2598, sizeof(NI64), &X60QconstRefTempX60Qh_2613);
                        memSizeX60Qh_2607 = X60QconstRefTempX60Qh_2613;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_2615;}
                        ;
                        XC2QXB4QczX60Qh_2614: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2598))) {
                          goto XC2QXB4QceX60Qh_2616;}
                        ;
                        XC2QXB4QctX60Qh_2615: ;
                        {
                          memSizeX60Qh_2607 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_2616: ;
                        returnLabelX60Qh_2617: ;}}
                    void* X60QxX60Qh_2608 = alloc_1_sysvq0asl(memSizeX60Qh_2607);
                    X60Qx_608 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_2598, .data_0 = ((NI64*)X60QxX60Qh_2608)}
                    ;
                    if  ((!(X60Qx_608.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_2609 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60Qx_608.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_2607);}
                    ;}
                  ;
                  returnLabelX60Qh_2610: ;}}
              NI64 iX60Qh_2599 = IL64(0);
              if  (iX60Qh_2599 < X60Qx_608.len_0) {
                while  (NIM_TRUE) {
                  X60Qx_608.data_0[iX60Qh_2599] = aX60Qh_2596.data_0[iX60Qh_2599];
                  iX60Qh_2599 = ((NI64)(iX60Qh_2599 + IL64(1)));
                  if (!(iX60Qh_2599 < X60Qx_608.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_2600: ;
              returnLabelX60Qh_2601: ;}}
          returnLabelX60Qh_2593: ;}}
      NI64 X60Qx_609;
      {
        {
          X60Qx_609 = X60Qx_608.len_0;
          returnLabelX60Qh_2620: ;}}
      string_0_sysvq0asl X60Qdc_59;
      {
        {
          nimStrWasMoved((&X60Qdc_59));
          X60Qdc_59 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_59), X60Qx_609);
          returnLabelX60Qh_2623: ;}}
      NI64 X60Qx_610 = len_4_sysvq0asl(X60Qdc_58);
      NI64 X60Qx_611 = len_4_sysvq0asl(X60Qdc_59);
      string_0_sysvq0asl X60Qdc_60 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_610 + X60Qx_611)) + IL64(44))));
      add_2_sysvq0asl((&X60Qdc_60), (string_0_sysvq0asl){
        .bytes_0 = 7306085893296513534ull, .more_0 = (&strlit_0_I12010083968853354569_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_60), X60Qdc_58);
      add_2_sysvq0asl((&X60Qdc_60), (string_0_sysvq0asl){
        .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I15494108084552087322_tap0nnptj1)}
      );
      add_2_sysvq0asl((&X60Qdc_60), X60Qdc_59);
      add_2_sysvq0asl((&X60Qdc_60), (string_0_sysvq0asl){
        .bytes_0 = 126879648522245ull, .more_0 = NIM_NIL}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_60);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_200 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_60);
        nimStrDestroy(X60Qdc_59);
        {
          {
            if  ((!(X60Qx_608.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_2625 = IL64(0);
                XC2QXB4QlxX60Qh_2626: ;
                NB8 fencedX60Qh_2627;
                {
                  {
                    fencedX60Qh_2627 = NIM_FALSE;
                    returnLabelX60Qh_2630: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_608.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_2627);}}
            ;
            returnLabelX60Qh_2628: ;}}
        nimStrDestroy(X60Qdc_58);
        {
          {
            if  ((!(X60Qx_605.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_2632 = IL64(0);
                XC2QXB4QlxX60Qh_2633: ;
                NB8 fencedX60Qh_2634;
                {
                  {
                    fencedX60Qh_2634 = NIM_FALSE;
                    returnLabelX60Qh_2637: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_605.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_2634);}}
            ;
            returnLabelX60Qh_2635: ;}}
        exc_0_sysvq0asl = X60QexitExc_200;
        return X60QcanRaise_0;}
      ;
      nimStrDestroy(X60Qdc_60);
      nimStrDestroy(X60Qdc_59);
      {
        {
          if  ((!(X60Qx_608.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2639 = IL64(0);
              XC2QXB4QlxX60Qh_2640: ;
              NB8 fencedX60Qh_2641;
              {
                {
                  fencedX60Qh_2641 = NIM_FALSE;
                  returnLabelX60Qh_2644: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_608.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2641);}}
          ;
          returnLabelX60Qh_2642: ;}}
      nimStrDestroy(X60Qdc_58);}}
  ;
  TapeArray_0_tap0nnptj1 place_2;
  {
    TapeArray_0_tap0nnptj1 srcX60Qh_2645 = (*a_35);
    {
      X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60QxX60Qh_2647;
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_2649 = srcX60Qh_2645.place_0;
        {
          if  (srcX60Qh_2649) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_2649).r_00));}
          ;
          X60QxX60Qh_2647 = srcX60Qh_2649;
          returnLabelX60Qh_2651: ;}}
      place_2.place_0 = X60QxX60Qh_2647;
      returnLabelX60Qh_2648: ;}}
  {
    NI64 X60Qii_301 = IL64(0);
    NI64 X60Qii_302;
    {
      {
        X60Qii_302 = index_1.len_0;
        returnLabelX60Qh_2654: ;}}
    if  (X60Qii_301 < X60Qii_302) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_303;
          {
            {
              X60Qii_303 = (&index_1.a_0[X60Qii_301]);
              returnLabelX60Qh_2658: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a X60Qii_305;
            {
              {
                eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qii_305));
                X60Qii_305 = eQdup_1_Is27omc_alg6wab0a((*(*place_2.place_0).d_00.step_0).d_00.shape_0);
                returnLabelX60Qh_2661: ;}}
            NI64* X60Qii_306 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_305), IL64(0));
            NI64 X60Qii_307 = (*X60Qii_306);
            if  ((*X60Qii_303) < ((NI64)- X60Qii_307)) {
              goto X60Qii_309;}
            ;
            X60Qii_308: ;
            if  ((!(X60Qii_307 <= (*X60Qii_303)))) {
              goto X60Qii_315;}
            ;
            X60Qii_309: ;
            {
              string_0_sysvq0asl X60Qii_310 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_303));
              string_0_sysvq0asl X60Qii_311 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_307);
              NI64 X60Qii_312 = len_4_sysvq0asl(X60Qii_310);
              NI64 X60Qii_313 = len_4_sysvq0asl(X60Qii_311);
              string_0_sysvq0asl X60Qii_314 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_312 + X60Qii_313)) + IL64(44))));
              add_2_sysvq0asl((&X60Qii_314), (string_0_sysvq0asl){
                .bytes_0 = 9139576126728454ull, .more_0 = NIM_NIL}
              );
              add_2_sysvq0asl((&X60Qii_314), X60Qii_310);
              add_2_sysvq0asl((&X60Qii_314), (string_0_sysvq0asl){
                .bytes_0 = 8391735665840693502ull, .more_0 = (&strlit_0_I5236863827951641799_cpuy20tdr1)}
              );
              add_2_sysvq0asl((&X60Qii_314), X60Qii_311);
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qii_314);
              if  (X60QcanRaise_1) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_201 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                nimStrDestroy(X60Qii_314);
                nimStrDestroy(X60Qii_311);
                nimStrDestroy(X60Qii_310);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_305);
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(place_2);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_605);
                exc_0_sysvq0asl = X60QexitExc_201;
                return X60QcanRaise_1;}
              ;
              nimStrDestroy(X60Qii_314);
              nimStrDestroy(X60Qii_311);
              nimStrDestroy(X60Qii_310);}
            X60Qii_315: ;
            NI64 X60Qii_316;
            if  ((*X60Qii_303) < IL64(0)) {
              {
                X60Qii_316 = ((NI64)((*X60Qii_303) + X60Qii_307));}}
            else {
              {
                X60Qii_316 = (*X60Qii_303);}}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_2 = pick_0_tap0nnptj1(place_2, IL64(0), X60Qii_316);
            if  (X60QcanRaise_2.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_202 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_305);
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(place_2);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_605);
              exc_0_sysvq0asl = X60QexitExc_202;
              return X60QcanRaise_2.fld_0;}
            ;
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(place_2);
            place_2 = X60QcanRaise_2.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_2.fld_1));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_2);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_305);}
          X60Qii_301 = ((NI64)(X60Qii_301 + IL64(1)));}
        X60Qii_302 = len_6_I1j98r6_ans73xenm(index_1);
        if (!(X60Qii_301 < X60Qii_302)) break;}}
    ;
    X60Qii_304: ;}
  XC2QXB4Qlx_1: ;
  TapeArray_0_tap0nnptj1 number_0 = emptyTapeArray_0_tap0nnptj1();
  DType_0_dtyez3dct1 X60Qx_617 = dtype_0_tap0nnptj1((*a_35));
  seq_0_Iotb7mc_alg6wab0a X60Qx_618 = newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(IL64(0));
  DType_0_dtyez3dct1 X60Qx_619 = dtype_0_tap0nnptj1((*a_35));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_620 = fit_0_scaaox7jj((&(*s_5)), X60Qx_619);
  if  (X60Qx_620.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_203 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_618);
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(number_0);
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(place_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_605);
    exc_0_sysvq0asl = X60QexitExc_203;
    return X60Qx_620.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_3 = fill_0_tap0nnptj1((&number_0), X60Qx_617, X60Qx_618, (&X60Qx_620.fld_1));
  if  (X60QcanRaise_3) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_204 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_618);
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(number_0);
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(place_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_605);
    exc_0_sysvq0asl = X60QexitExc_204;
    return X60QcanRaise_3;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_4 = write_0_tap0nnptj1((&place_2), number_0);
  if  (X60QcanRaise_4) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_205 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_618);
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(number_0);
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(place_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_605);
    exc_0_sysvq0asl = X60QexitExc_205;
    return X60QcanRaise_4;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_206 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_618);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(number_0);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(place_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_605);
  exc_0_sysvq0asl = X60QexitExc_206;
  return IL64(0);}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_9){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_54;
  if  (sizeX60Qb_9 == IL64(0)) {
    result_54 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_9, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_2664;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_9, sizeof(NI64), &X60QconstRefTempX60Qh_2664);
        memSize_0 = X60QconstRefTempX60Qh_2664;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_2666;}
        ;
        XC2QXB4QczX60Qh_2665: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_9))) {
          goto XC2QXB4QceX60Qh_2667;}
        ;
        XC2QXB4QctX60Qh_2666: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_2667: ;
        returnLabelX60Qh_2668: ;}}
    void* X60Qx_621 = alloc_1_sysvq0asl(memSize_0);
    result_54 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_9, .data_0 = ((NI64*)X60Qx_621)}
    ;
    if  ((!(result_54.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_622 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_54.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_54;}
static inline seq_0_I59hxbx_tap0nnptj1 newSeqUninit_0_Io9kpn1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_11){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I59hxbx_tap0nnptj1 result_55;
  if  (sizeX60Qb_11 == IL64(0)) {
    result_55 = (seq_0_I59hxbx_tap0nnptj1){
      .len_0 = sizeX60Qb_11, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_2684;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_11, sizeof(Reading_0_tap0nnptj1), &X60QconstRefTempX60Qh_2684);
        memSize_1 = X60QconstRefTempX60Qh_2684;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_2686;}
        ;
        XC2QXB4QczX60Qh_2685: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_11))) {
          goto XC2QXB4QceX60Qh_2687;}
        ;
        XC2QXB4QctX60Qh_2686: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_2687: ;
        returnLabelX60Qh_2688: ;}}
    void* X60Qx_623 = alloc_1_sysvq0asl(memSize_1);
    result_55 = (seq_0_I59hxbx_tap0nnptj1){
      .len_0 = sizeX60Qb_11, .data_0 = ((Reading_0_tap0nnptj1*)X60Qx_623)}
    ;
    if  ((!(result_55.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_624 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_55.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_55;}
static inline openArray_0_Ie5z3t5_tap0nnptj1 toOpenArray_1_Iynyn8_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* s_44){
  openArray_0_Ie5z3t5_tap0nnptj1 result_57;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60Qx_625;
  {
    {
      X60Qx_625 = (*s_44).data_0;
      returnLabelX60Qh_2704: ;}}
  result_57 = (openArray_0_Ie5z3t5_tap0nnptj1){
    .a_0 = X60Qx_625, .len_0 = (*s_44).len_0}
  ;
  return result_57;}
static inline seq_0_Iyggxd91_tap0nnptj1 newSeqUninit_0_I87a9hy1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_13){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iyggxd91_tap0nnptj1 result_60;
  if  (sizeX60Qb_13 == IL64(0)) {
    result_60 = (seq_0_Iyggxd91_tap0nnptj1){
      .len_0 = sizeX60Qb_13, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_2707;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_13, sizeof(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*), &X60QconstRefTempX60Qh_2707);
        memSize_2 = X60QconstRefTempX60Qh_2707;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_2709;}
        ;
        XC2QXB4QczX60Qh_2708: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_13))) {
          goto XC2QXB4QceX60Qh_2710;}
        ;
        XC2QXB4QctX60Qh_2709: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_2710: ;
        returnLabelX60Qh_2711: ;}}
    void* X60Qx_628 = alloc_1_sysvq0asl(memSize_2);
    result_60 = (seq_0_Iyggxd91_tap0nnptj1){
      .len_0 = sizeX60Qb_13, .data_0 = ((X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1**)X60Qx_628)}
    ;
    if  ((!(result_60.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_629 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_60.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_60;}
static inline seq_0_Iztfini_tap0nnptj1 newSeqUninit_0_IaysvpdX60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_15){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iztfini_tap0nnptj1 result_61;
  if  (sizeX60Qb_15 == IL64(0)) {
    result_61 = (seq_0_Iztfini_tap0nnptj1){
      .len_0 = sizeX60Qb_15, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_3;
    {
      {
        NI64 X60QconstRefTempX60Qh_2727;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_15, sizeof(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*), &X60QconstRefTempX60Qh_2727);
        memSize_3 = X60QconstRefTempX60Qh_2727;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_2729;}
        ;
        XC2QXB4QczX60Qh_2728: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_15))) {
          goto XC2QXB4QceX60Qh_2730;}
        ;
        XC2QXB4QctX60Qh_2729: ;
        {
          memSize_3 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_2730: ;
        returnLabelX60Qh_2731: ;}}
    void* X60Qx_630 = alloc_1_sysvq0asl(memSize_3);
    result_61 = (seq_0_Iztfini_tap0nnptj1){
      .len_0 = sizeX60Qb_15, .data_0 = ((X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1**)X60Qx_630)}
    ;
    if  ((!(result_61.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_631 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_61.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_3);}
    ;}
  ;
  return result_61;}
static inline seq_0_Iysn62v1_con0ljxz8 newSeqUninit_0_IsderpbX60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_17){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iysn62v1_con0ljxz8 result_62;
  if  (sizeX60Qb_17 == IL64(0)) {
    result_62 = (seq_0_Iysn62v1_con0ljxz8){
      .len_0 = sizeX60Qb_17, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_4;
    {
      {
        NI64 X60QconstRefTempX60Qh_2747;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_17, sizeof(seq_0_Iotb7mc_alg6wab0a), &X60QconstRefTempX60Qh_2747);
        memSize_4 = X60QconstRefTempX60Qh_2747;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_2749;}
        ;
        XC2QXB4QczX60Qh_2748: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_17))) {
          goto XC2QXB4QceX60Qh_2750;}
        ;
        XC2QXB4QctX60Qh_2749: ;
        {
          memSize_4 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_2750: ;
        returnLabelX60Qh_2751: ;}}
    void* X60Qx_632 = alloc_1_sysvq0asl(memSize_4);
    result_62 = (seq_0_Iysn62v1_con0ljxz8){
      .len_0 = sizeX60Qb_17, .data_0 = ((seq_0_Iotb7mc_alg6wab0a*)X60Qx_632)}
    ;
    if  ((!(result_62.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_633 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_62.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_4);}
    ;}
  ;
  return result_62;}
seq_0_Iyggxd91_tap0nnptj1 atQ_0_Iuf2dnu_tap0nnptj1(X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1 a_54){
  seq_0_Iyggxd91_tap0nnptj1 result_63;
  result_63 = newSeqUninit_0_I87a9hy1X60Qbody_0_tap0nnptj1(((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_63.data_0 == NIM_NIL))) {
    NI64 i_12 = IL64(0);
    if  (i_12 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_63.data_0[i_12] = a_54.a[((NI)((NI64)(i_12 + ((NI64)((NI64)IL64(0))))))];
        i_12 = ((NI64)(i_12 + IL64(1)));
        if (!(i_12 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    eQdestroyQ_AarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_0_tap0nnptj1(a_54);}
  ;
  return result_63;}
static inline NI64 len_3_Ika9iop1_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1 s_46){
  NI64 result_66;
  result_66 = s_46.len_0;
  return result_66;}
static inline X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** getQ_8_Izdvf97X60Qbody_0_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* sX60Qb_47, NI64 iX60Qb_14){
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** result_68;
  result_68 = (&(*sX60Qb_47).data_0[iX60Qb_14]);
  return result_68;}
static inline X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** getQ_8_Izdvf97_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* s_47, NI64 i_14){
  if  ((!(i_14 < (*s_47).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_14))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_47))).data_0[i_14]);
      returnLabelX60Qh_2768: ;}}
  return resultX60Qwres_0;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_tap0nnptj1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_49, NI64 iX60Qb_15){
  NI64* result_72;
  result_72 = (&(*sX60Qb_49).data_0[iX60Qb_15]);
  return result_72;}
static inline void add_0_Iwtsdg91_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* s_51, X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* elem_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_2778: ;}}
  NI64 L_0 = (*s_51).len_0;
  {
    NI64 X60Qx_636;
    {
      seq_0_Iyggxd91_tap0nnptj1 sX60Qh_2779 = (*s_51);
      {
        if  ((!(sX60Qh_2779.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_2782 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_2779.data_0)));
            X60Qx_636 = X60QxX60Qh_2782;}}
        else {
          {
            X60Qx_636 = IL64(0);}}
        ;
        returnLabelX60Qh_2783: ;}}
    if  ((!(X60Qx_636 < ((NI64)(((NI64)(L_0 * sizeof(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*))) + sizeof(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*)))))) {
      goto X60QL_635;}
    ;
    {
      NB8 X60Qx_637;
      {
        {
          NI64 X60QxX60Qh_2787;
          {
            seq_0_Iyggxd91_tap0nnptj1 sX60Qh_2794 = (*s_51);
            {
              if  ((!(sX60Qh_2794.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_2797 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_2794.data_0)));
                  X60QxX60Qh_2787 = X60QxX60Qh_2797;}}
              else {
                {
                  X60QxX60Qh_2787 = IL64(0);}}
              ;
              returnLabelX60Qh_2798: ;}}
          NI64 oldCapX60Qh_2788 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_2787, sizeof(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*)));
          NI64 newCapX60Qh_2789 = recalcCap_0_sysvq0asl(oldCapX60Qh_2788, IL64(1));
          NI64 memSizeX60Qh_2790;
          {
            {
              NI64 X60QconstRefTempX60Qh_2801;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_2789, sizeof(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*), &X60QconstRefTempX60Qh_2801);
              memSizeX60Qh_2790 = X60QconstRefTempX60Qh_2801;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_2803;}
              ;
              XC2QXB4QczX60Qh_2802: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_2789))) {
                goto XC2QXB4QceX60Qh_2804;}
              ;
              XC2QXB4QctX60Qh_2803: ;
              {
                memSizeX60Qh_2790 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_2804: ;
              returnLabelX60Qh_2805: ;}}
          void* X60QxX60Qh_2791 = realloc_1_sysvq0asl(((void*)((void*)(*s_51).data_0)), memSizeX60Qh_2790);
          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** pX60Qh_2792 = ((X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1**)X60QxX60Qh_2791);
          if  (pX60Qh_2792 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_2790);
            X60Qx_637 = NIM_FALSE;}
          else {
            (*s_51).data_0 = pX60Qh_2792;
            X60Qx_637 = NIM_TRUE;}
          ;
          returnLabelX60Qh_2793: ;}}
      if  (X60Qx_637) {
        goto X60QL_635;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    {
      {
        if  (elem_10) {
          NB8 X60QxX60Qh_2807 = arcDec_0_sysvq0asl((&(*elem_10).r_00));
          if  (X60QxX60Qh_2807) {
            {
              Step_Obj_0_tap0nnptj1* destX60Qh_2809 = (&(*elem_10).d_00);
              {
                {
                  seq_0_Iyggxd91_tap0nnptj1 sX60Qh_2811 = (*destX60Qh_2809).inputs_0;
                  {
                    if  ((!(sX60Qh_2811.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_2812 = IL64(0);
                        if  (iX60Qh_2812 < sX60Qh_2811.len_0) {
                          while  (NIM_TRUE) {
                            {
                              eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_2811.data_0[iX60Qh_2812]);
                              iX60Qh_2812 = ((NI64)(iX60Qh_2812 + IL64(1)));}
                            if (!(iX60Qh_2812 < sX60Qh_2811.len_0)) break;}}
                        ;
                        XC2QXB4QlxX60Qh_2813: ;
                        NB8 fencedX60Qh_2814;
                        {
                          {
                            fencedX60Qh_2814 = NIM_FALSE;
                            returnLabelX60Qh_2817: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2811.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_2814);}}
                    ;
                    returnLabelX60Qh_2815: ;}}
                {
                  seq_0_I59hxbx_tap0nnptj1 sX60Qh_2818 = (*destX60Qh_2809).path_0;
                  {
                    if  ((!(sX60Qh_2818.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_2819 = IL64(0);
                        if  (iX60Qh_2819 < sX60Qh_2818.len_0) {
                          while  (NIM_TRUE) {
                            {
                              {
                                Reading_0_tap0nnptj1 destX60Qh_2823 = sX60Qh_2818.data_0[iX60Qh_2819];
                                {
                                  eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_2823.ints_0);
                                  returnLabelX60Qh_2824: ;}}
                              iX60Qh_2819 = ((NI64)(iX60Qh_2819 + IL64(1)));}
                            if (!(iX60Qh_2819 < sX60Qh_2818.len_0)) break;}}
                        ;
                        XC2QXB4QlxX60Qh_2820: ;
                        NB8 fencedX60Qh_2821;
                        {
                          {
                            fencedX60Qh_2821 = NIM_FALSE;
                            returnLabelX60Qh_2826: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2818.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_2821);}}
                    ;
                    returnLabelX60Qh_2822: ;}}
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_2827 = (*destX60Qh_2809).ints_0;
                  {
                    if  ((!(sX60Qh_2827.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_2828 = IL64(0);
                        XC2QXB4QlxX60Qh_2829: ;
                        NB8 fencedX60Qh_2830;
                        {
                          {
                            fencedX60Qh_2830 = NIM_FALSE;
                            returnLabelX60Qh_2833: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2827.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_2830);}}
                    ;
                    returnLabelX60Qh_2831: ;}}
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2834 = (*destX60Qh_2809).held_0;
                  {
                    if  (destX60Qh_2834) {
                      NB8 X60QxX60Qh_2835 = arcDec_0_sysvq0asl((&(*destX60Qh_2834).r_00));
                      if  (X60QxX60Qh_2835) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2834).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_2834);}
                      ;}
                    ;
                    returnLabelX60Qh_2836: ;}}
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_2837 = (*destX60Qh_2809).shape_0;
                  {
                    if  ((!(sX60Qh_2837.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_2838 = IL64(0);
                        XC2QXB4QlxX60Qh_2839: ;
                        NB8 fencedX60Qh_2840;
                        {
                          {
                            fencedX60Qh_2840 = NIM_FALSE;
                            returnLabelX60Qh_2843: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2837.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_2840);}}
                    ;
                    returnLabelX60Qh_2841: ;}}
                returnLabelX60Qh_2810: ;}}
            deallocFixed_0_sysvq0asl(elem_10);}
          ;}
        ;
        returnLabelX60Qh_2808: ;}}}
  goto X60QL_634;
  X60QL_635: ;
  {
    (*s_51).data_0[L_0] = elem_10;
    NI64* X60Qdesugar_0 = (&(*s_51).len_0);
    (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_634: ;}
static inline X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* pop_0_Isyq3vd1_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1* s_57){
  if  ((!(IL64(0) < (*s_57).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I3549552136080872769_dir38pj6l)}
    );}
  ;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* resultX60Qwres_0;
  {
    {
      NI64 LX60Qh_2915 = ((NI64)((*s_57).len_0 - IL64(1)));
      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** X60QxX60Qh_2916;
      {
        {
          X60QxX60Qh_2916 = (&(*(&(*s_57))).data_0[LX60Qh_2915]);
          returnLabelX60Qh_2921: ;}}
      resultX60Qwres_0 = (*X60QxX60Qh_2916);
      (*s_57).len_0 = LX60Qh_2915;
      returnLabelX60Qh_2917: ;}}
  return resultX60Qwres_0;}
static inline openArray_0_Iuna4th_tap0nnptj1 toOpenArray_1_Ibk6ed71_tap0nnptj1(seq_0_I59hxbx_tap0nnptj1* s_60){
  openArray_0_Iuna4th_tap0nnptj1 result_83;
  Reading_0_tap0nnptj1* X60Qx_648;
  {
    {
      X60Qx_648 = (*s_60).data_0;
      returnLabelX60Qh_2941: ;}}
  result_83 = (openArray_0_Iuna4th_tap0nnptj1){
    .a_0 = X60Qx_648, .len_0 = (*s_60).len_0}
  ;
  return result_83;}
static inline seq_0_Ivxj9fw_bufycwoyy1 newSeqUninit_0_I552fh61X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_19){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ivxj9fw_bufycwoyy1 result_87;
  if  (sizeX60Qb_19 == IL64(0)) {
    result_87 = (seq_0_Ivxj9fw_bufycwoyy1){
      .len_0 = sizeX60Qb_19, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_5;
    {
      {
        NI64 X60QconstRefTempX60Qh_2944;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_19, sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*), &X60QconstRefTempX60Qh_2944);
        memSize_5 = X60QconstRefTempX60Qh_2944;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_2946;}
        ;
        XC2QXB4QczX60Qh_2945: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_19))) {
          goto XC2QXB4QceX60Qh_2947;}
        ;
        XC2QXB4QctX60Qh_2946: ;
        {
          memSize_5 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_2947: ;
        returnLabelX60Qh_2948: ;}}
    void* X60Qx_651 = alloc_1_sysvq0asl(memSize_5);
    result_87 = (seq_0_Ivxj9fw_bufycwoyy1){
      .len_0 = sizeX60Qb_19, .data_0 = ((X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1**)X60Qx_651)}
    ;
    if  ((!(result_87.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_652 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_87.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_5);}
    ;}
  ;
  return result_87;}
static inline seq_0_Iflf8jf1_con0ljxz8 newSeqUninit_0_I5mozxi1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_21){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iflf8jf1_con0ljxz8 result_97;
  if  (sizeX60Qb_21 == IL64(0)) {
    result_97 = (seq_0_Iflf8jf1_con0ljxz8){
      .len_0 = sizeX60Qb_21, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_6;
    {
      {
        NI64 X60QconstRefTempX60Qh_3006;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_21, sizeof(NB8), &X60QconstRefTempX60Qh_3006);
        memSize_6 = X60QconstRefTempX60Qh_3006;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_3008;}
        ;
        XC2QXB4QczX60Qh_3007: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_21))) {
          goto XC2QXB4QceX60Qh_3009;}
        ;
        XC2QXB4QctX60Qh_3008: ;
        {
          memSize_6 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_3009: ;
        returnLabelX60Qh_3010: ;}}
    void* X60Qx_663 = alloc_1_sysvq0asl(memSize_6);
    result_97 = (seq_0_Iflf8jf1_con0ljxz8){
      .len_0 = sizeX60Qb_21, .data_0 = ((NB8*)X60Qx_663)}
    ;
    if  ((!(result_97.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_664 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_97.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_6);}
    ;}
  ;
  return result_97;}
static inline void putQ_8_Iui2fmm_tap0nnptj1(seq_0_Ivxj9fw_bufycwoyy1* s_75, NI64 i_25, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* elem_16){
  if  ((!(i_25 < (*s_75).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_25))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_135 = elem_16;
  {
    {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_3067 = (&(*s_75).data_0[i_25]);
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QlhsX60Qh_3068 = X60Qtmp_135;
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_3070 = (*X60QlhsX60Qh_3067);
        {
          if  (destX60Qh_3070) {
            NB8 X60QxX60Qh_3071 = arcDec_0_sysvq0asl((&(*destX60Qh_3070).r_00));
            if  (X60QxX60Qh_3071) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_3070).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_3070);}
            ;}
          ;
          returnLabelX60Qh_3072: ;}}
      (*X60QlhsX60Qh_3067) = X60QlhsX60Qh_3068;
      returnLabelX60Qh_3069: ;}}}
static inline NB8 alone_0_Igz1enc1_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* x_14){
  NB8 result_99;
  result_99 = ((*((NI64*)x_14)) == IL64(0));
  return result_99;}
static inline NI64 len_3_I1mb3a51_tap0nnptj1(seq_0_Iztfini_tap0nnptj1 s_76){
  NI64 result_101;
  result_101 = s_76.len_0;
  return result_101;}
static inline X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** getQ_8_Ie91gah_tap0nnptj1(seq_0_Iztfini_tap0nnptj1* s_77, NI64 i_26){
  if  ((!(i_26 < (*s_77).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_26))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_77))).data_0[i_26]);
      returnLabelX60Qh_3076: ;}}
  return resultX60Qwres_0;}
seq_0_Iztfini_tap0nnptj1 atQ_0_Ihs49gw_tap0nnptj1(X60Qt_0_IAarrayArefSX50laceX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1 a_62){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iztfini_tap0nnptj1 result_104;
  {
    NI64 sizeX60QbX60Qh_3077 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_3077 == IL64(0)) {
        result_104 = (seq_0_Iztfini_tap0nnptj1){
          .len_0 = sizeX60QbX60Qh_3077, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_3079;
        {
          {
            NI64 X60QconstRefTempX60Qh_3085;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_3077, sizeof(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*), &X60QconstRefTempX60Qh_3085);
            memSizeX60Qh_3079 = X60QconstRefTempX60Qh_3085;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_3087;}
            ;
            XC2QXB4QczX60Qh_3086: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_3077))) {
              goto XC2QXB4QceX60Qh_3088;}
            ;
            XC2QXB4QctX60Qh_3087: ;
            {
              memSizeX60Qh_3079 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_3088: ;
            returnLabelX60Qh_3089: ;}}
        void* X60QxX60Qh_3080 = alloc_1_sysvq0asl(memSizeX60Qh_3079);
        result_104 = (seq_0_Iztfini_tap0nnptj1){
          .len_0 = sizeX60QbX60Qh_3077, .data_0 = ((X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1**)X60QxX60Qh_3080)}
        ;
        if  ((!(result_104.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_3081 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_104.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_3079);}
        ;}
      ;
      returnLabelX60Qh_3082: ;}}
  if  ((!(result_104.data_0 == NIM_NIL))) {
    NI64 i_27 = IL64(0);
    if  (i_27 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_104.data_0[i_27] = a_62.a[((NI)((NI64)(i_27 + ((NI64)((NI64)IL64(0))))))];
        i_27 = ((NI64)(i_27 + IL64(1)));
        if (!(i_27 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    {
      {
        NI idxX60Qh_3091 = IL64(0);
        if  (idxX60Qh_3091 < IL64(1)) {
          while  (NIM_TRUE) {
            {
              X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_3094 = a_62.a[idxX60Qh_3091];
              {
                if  (destX60Qh_3094) {
                  NB8 X60QxX60Qh_3095 = arcDec_0_sysvq0asl((&(*destX60Qh_3094).r_00));
                  if  (X60QxX60Qh_3095) {
                    {
                      Place_Obj_0_tap0nnptj1* destX60Qh_3097 = (&(*destX60Qh_3094).d_00);
                      {
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_3099 = (*destX60Qh_3097).strides_0;
                          {
                            if  ((!(sX60Qh_3099.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3100 = IL64(0);
                                XC2QXB4QlxX60Qh_3101: ;
                                NB8 fencedX60Qh_3102 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3099.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3102);}}
                            ;
                            returnLabelX60Qh_3103: ;}}
                        {
                          seq_0_I59hxbx_tap0nnptj1 sX60Qh_3104 = (*destX60Qh_3097).path_0;
                          {
                            if  ((!(sX60Qh_3104.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3105 = IL64(0);
                                if  (iX60Qh_3105 < sX60Qh_3104.len_0) {
                                  while  (NIM_TRUE) {
                                    {
                                      eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_3104.data_0[iX60Qh_3105]);
                                      iX60Qh_3105 = ((NI64)(iX60Qh_3105 + IL64(1)));}
                                    if (!(iX60Qh_3105 < sX60Qh_3104.len_0)) break;}}
                                ;
                                XC2QXB4QlxX60Qh_3106: ;
                                NB8 fencedX60Qh_3107 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3104.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3107);}}
                            ;
                            returnLabelX60Qh_3108: ;}}
                        {
                          seq_0_Iztfini_tap0nnptj1 sX60Qh_3109 = (*destX60Qh_3097).whole_0;
                          {
                            if  ((!(sX60Qh_3109.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3110 = IL64(0);
                                if  (iX60Qh_3110 < sX60Qh_3109.len_0) {
                                  while  (NIM_TRUE) {
                                    {
                                      eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_3109.data_0[iX60Qh_3110]);
                                      iX60Qh_3110 = ((NI64)(iX60Qh_3110 + IL64(1)));}
                                    if (!(iX60Qh_3110 < sX60Qh_3109.len_0)) break;}}
                                ;
                                XC2QXB4QlxX60Qh_3111: ;
                                NB8 fencedX60Qh_3112 = seqFenceEnter_0_Iuppwxg_tap0nnptj1();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3109.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3112);}}
                            ;
                            returnLabelX60Qh_3113: ;}}
                        {
                          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_3114 = (*destX60Qh_3097).step_0;
                          {
                            if  (destX60Qh_3114) {
                              NB8 X60QxX60Qh_3115 = arcDec_0_sysvq0asl((&(*destX60Qh_3114).r_00));
                              if  (X60QxX60Qh_3115) {
                                eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_3114).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_3114);}
                              ;}
                            ;
                            returnLabelX60Qh_3116: ;}}
                        returnLabelX60Qh_3098: ;}}
                    deallocFixed_0_sysvq0asl(destX60Qh_3094);}
                  ;}
                ;
                returnLabelX60Qh_3096: ;}}
            idxX60Qh_3091 = ((NI)(idxX60Qh_3091 + IL64(1)));
            if (!(idxX60Qh_3091 < IL64(1))) break;}}
        ;
        XC2QXB4QlxX60Qh_3092: ;
        returnLabelX60Qh_3093: ;}}}
  ;
  return result_104;}
static inline void add_0_Iyputdf1_tap0nnptj1(seq_0_I59hxbx_tap0nnptj1* s_78, Reading_0_tap0nnptj1 elem_17){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_5;
  {
    {
      fenced_5 = NIM_FALSE;
      returnLabelX60Qh_3118: ;}}
  NI64 L_7 = (*s_78).len_0;
  {
    NI64 X60Qx_671;
    {
      seq_0_I59hxbx_tap0nnptj1 sX60Qh_3119 = (*s_78);
      {
        if  ((!(sX60Qh_3119.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_3122 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3119.data_0)));
            X60Qx_671 = X60QxX60Qh_3122;}}
        else {
          {
            X60Qx_671 = IL64(0);}}
        ;
        returnLabelX60Qh_3123: ;}}
    if  ((!(X60Qx_671 < ((NI64)(((NI64)(L_7 * sizeof(Reading_0_tap0nnptj1))) + sizeof(Reading_0_tap0nnptj1)))))) {
      goto X60QL_670;}
    ;
    {
      NB8 X60Qx_672;
      {
        {
          NI64 X60QxX60Qh_3127;
          {
            seq_0_I59hxbx_tap0nnptj1 sX60Qh_3134 = (*s_78);
            {
              if  ((!(sX60Qh_3134.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_3137 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3134.data_0)));
                  X60QxX60Qh_3127 = X60QxX60Qh_3137;}}
              else {
                {
                  X60QxX60Qh_3127 = IL64(0);}}
              ;
              returnLabelX60Qh_3138: ;}}
          NI64 oldCapX60Qh_3128 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_3127, sizeof(Reading_0_tap0nnptj1)));
          NI64 newCapX60Qh_3129 = recalcCap_0_sysvq0asl(oldCapX60Qh_3128, IL64(1));
          NI64 memSizeX60Qh_3130;
          {
            {
              NI64 X60QconstRefTempX60Qh_3141;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_3129, sizeof(Reading_0_tap0nnptj1), &X60QconstRefTempX60Qh_3141);
              memSizeX60Qh_3130 = X60QconstRefTempX60Qh_3141;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_3143;}
              ;
              XC2QXB4QczX60Qh_3142: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_3129))) {
                goto XC2QXB4QceX60Qh_3144;}
              ;
              XC2QXB4QctX60Qh_3143: ;
              {
                memSizeX60Qh_3130 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_3144: ;
              returnLabelX60Qh_3145: ;}}
          void* X60QxX60Qh_3131 = realloc_1_sysvq0asl(((void*)((void*)(*s_78).data_0)), memSizeX60Qh_3130);
          Reading_0_tap0nnptj1* pX60Qh_3132 = ((Reading_0_tap0nnptj1*)X60QxX60Qh_3131);
          if  (pX60Qh_3132 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_3130);
            X60Qx_672 = NIM_FALSE;}
          else {
            (*s_78).data_0 = pX60Qh_3132;
            X60Qx_672 = NIM_TRUE;}
          ;
          returnLabelX60Qh_3133: ;}}
      if  (X60Qx_672) {
        goto X60QL_670;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_5);
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_3148 = elem_17.ints_0;
          {
            if  ((!(sX60Qh_3148.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_3149 = IL64(0);
                XC2QXB4QlxX60Qh_3150: ;
                NB8 fencedX60Qh_3151;
                {
                  {
                    fencedX60Qh_3151 = NIM_FALSE;
                    returnLabelX60Qh_3154: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3148.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_3151);}}
            ;
            returnLabelX60Qh_3152: ;}}
        returnLabelX60Qh_3147: ;}}}
  goto X60QL_669;
  X60QL_670: ;
  {
    (*s_78).data_0[L_7] = elem_17;
    NI64* X60Qdesugar_5 = (&(*s_78).len_0);
    (*X60Qdesugar_5) = ((NI64)((*X60Qdesugar_5) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_5);}
  X60QL_669: ;}
seq_0_Iyggxd91_tap0nnptj1 atQ_0_Ii1peth1_tap0nnptj1(X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS2_tap0nnptj1 a_63){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iyggxd91_tap0nnptj1 result_105;
  {
    NI64 sizeX60QbX60Qh_3155 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_3155 == IL64(0)) {
        result_105 = (seq_0_Iyggxd91_tap0nnptj1){
          .len_0 = sizeX60QbX60Qh_3155, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_3157;
        {
          {
            NI64 X60QconstRefTempX60Qh_3163;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_3155, sizeof(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*), &X60QconstRefTempX60Qh_3163);
            memSizeX60Qh_3157 = X60QconstRefTempX60Qh_3163;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_3165;}
            ;
            XC2QXB4QczX60Qh_3164: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_3155))) {
              goto XC2QXB4QceX60Qh_3166;}
            ;
            XC2QXB4QctX60Qh_3165: ;
            {
              memSizeX60Qh_3157 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_3166: ;
            returnLabelX60Qh_3167: ;}}
        void* X60QxX60Qh_3158 = alloc_1_sysvq0asl(memSizeX60Qh_3157);
        result_105 = (seq_0_Iyggxd91_tap0nnptj1){
          .len_0 = sizeX60QbX60Qh_3155, .data_0 = ((X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1**)X60QxX60Qh_3158)}
        ;
        if  ((!(result_105.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_3159 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_105.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_3157);}
        ;}
      ;
      returnLabelX60Qh_3160: ;}}
  if  ((!(result_105.data_0 == NIM_NIL))) {
    NI64 i_28 = IL64(0);
    if  (i_28 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_105.data_0[i_28] = a_63.a[((NI)((NI64)(i_28 + ((NI64)((NI64)IL64(0))))))];
        i_28 = ((NI64)(i_28 + IL64(1)));
        if (!(i_28 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    {
      {
        NI idxX60Qh_3169 = IL64(0);
        if  (idxX60Qh_3169 < IL64(2)) {
          while  (NIM_TRUE) {
            {
              X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_3172 = a_63.a[idxX60Qh_3169];
              {
                if  (destX60Qh_3172) {
                  NB8 X60QxX60Qh_3173 = arcDec_0_sysvq0asl((&(*destX60Qh_3172).r_00));
                  if  (X60QxX60Qh_3173) {
                    {
                      Step_Obj_0_tap0nnptj1* destX60Qh_3175 = (&(*destX60Qh_3172).d_00);
                      {
                        {
                          seq_0_Iyggxd91_tap0nnptj1 sX60Qh_3177 = (*destX60Qh_3175).inputs_0;
                          {
                            if  ((!(sX60Qh_3177.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3178 = IL64(0);
                                if  (iX60Qh_3178 < sX60Qh_3177.len_0) {
                                  while  (NIM_TRUE) {
                                    {
                                      eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_3177.data_0[iX60Qh_3178]);
                                      iX60Qh_3178 = ((NI64)(iX60Qh_3178 + IL64(1)));}
                                    if (!(iX60Qh_3178 < sX60Qh_3177.len_0)) break;}}
                                ;
                                XC2QXB4QlxX60Qh_3179: ;
                                NB8 fencedX60Qh_3180 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3177.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3180);}}
                            ;
                            returnLabelX60Qh_3181: ;}}
                        {
                          seq_0_I59hxbx_tap0nnptj1 sX60Qh_3182 = (*destX60Qh_3175).path_0;
                          {
                            if  ((!(sX60Qh_3182.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3183 = IL64(0);
                                if  (iX60Qh_3183 < sX60Qh_3182.len_0) {
                                  while  (NIM_TRUE) {
                                    {
                                      eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_3182.data_0[iX60Qh_3183]);
                                      iX60Qh_3183 = ((NI64)(iX60Qh_3183 + IL64(1)));}
                                    if (!(iX60Qh_3183 < sX60Qh_3182.len_0)) break;}}
                                ;
                                XC2QXB4QlxX60Qh_3184: ;
                                NB8 fencedX60Qh_3185 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3182.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3185);}}
                            ;
                            returnLabelX60Qh_3186: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_3187 = (*destX60Qh_3175).ints_0;
                          {
                            if  ((!(sX60Qh_3187.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3188 = IL64(0);
                                XC2QXB4QlxX60Qh_3189: ;
                                NB8 fencedX60Qh_3190 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3187.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3190);}}
                            ;
                            returnLabelX60Qh_3191: ;}}
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_3192 = (*destX60Qh_3175).held_0;
                          {
                            if  (destX60Qh_3192) {
                              NB8 X60QxX60Qh_3193 = arcDec_0_sysvq0asl((&(*destX60Qh_3192).r_00));
                              if  (X60QxX60Qh_3193) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_3192).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_3192);}
                              ;}
                            ;
                            returnLabelX60Qh_3194: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_3195 = (*destX60Qh_3175).shape_0;
                          {
                            if  ((!(sX60Qh_3195.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3196 = IL64(0);
                                XC2QXB4QlxX60Qh_3197: ;
                                NB8 fencedX60Qh_3198 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3195.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3198);}}
                            ;
                            returnLabelX60Qh_3199: ;}}
                        returnLabelX60Qh_3176: ;}}
                    deallocFixed_0_sysvq0asl(destX60Qh_3172);}
                  ;}
                ;
                returnLabelX60Qh_3174: ;}}
            idxX60Qh_3169 = ((NI)(idxX60Qh_3169 + IL64(1)));
            if (!(idxX60Qh_3169 < IL64(2))) break;}}
        ;
        XC2QXB4QlxX60Qh_3170: ;
        returnLabelX60Qh_3171: ;}}}
  ;
  return result_105;}
static inline openArray_0_Is1cpu01_tap0nnptj1 toOpenArray_1_I6okucs1_tap0nnptj1(seq_0_Ic0k024_dis5o5k5u1* s_80){
  openArray_0_Is1cpu01_tap0nnptj1 result_107;
  TapeArray_0_tap0nnptj1* X60Qx_673;
  {
    {
      X60Qx_673 = (*s_80).data_0;
      returnLabelX60Qh_3202: ;}}
  result_107 = (openArray_0_Is1cpu01_tap0nnptj1){
    .a_0 = X60Qx_673, .len_0 = (*s_80).len_0}
  ;
  return result_107;}
seq_0_Ic0k024_dis5o5k5u1 atQ_0_Ihgzv4n_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S3_tap0nnptj1 a_66){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ic0k024_dis5o5k5u1 result_111;
  {
    NI64 sizeX60QbX60Qh_3203 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_3203 == IL64(0)) {
        result_111 = (seq_0_Ic0k024_dis5o5k5u1){
          .len_0 = sizeX60QbX60Qh_3203, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_3205;
        {
          {
            NI64 X60QconstRefTempX60Qh_3211;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_3203, sizeof(TapeArray_0_tap0nnptj1), &X60QconstRefTempX60Qh_3211);
            memSizeX60Qh_3205 = X60QconstRefTempX60Qh_3211;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_3213;}
            ;
            XC2QXB4QczX60Qh_3212: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_3203))) {
              goto XC2QXB4QceX60Qh_3214;}
            ;
            XC2QXB4QctX60Qh_3213: ;
            {
              memSizeX60Qh_3205 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_3214: ;
            returnLabelX60Qh_3215: ;}}
        void* X60QxX60Qh_3206 = alloc_1_sysvq0asl(memSizeX60Qh_3205);
        result_111 = (seq_0_Ic0k024_dis5o5k5u1){
          .len_0 = sizeX60QbX60Qh_3203, .data_0 = ((TapeArray_0_tap0nnptj1*)X60QxX60Qh_3206)}
        ;
        if  ((!(result_111.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_3207 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_111.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_3205);}
        ;}
      ;
      returnLabelX60Qh_3208: ;}}
  if  ((!(result_111.data_0 == NIM_NIL))) {
    NI64 i_30 = IL64(0);
    if  (i_30 < ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_111.data_0[i_30] = a_66.a[((NI)((NI64)(i_30 + ((NI64)((NI64)IL64(0))))))];
        i_30 = ((NI64)(i_30 + IL64(1)));
        if (!(i_30 < ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    {
      {
        NI idxX60Qh_3217 = IL64(0);
        if  (idxX60Qh_3217 < IL64(3)) {
          while  (NIM_TRUE) {
            {
              TapeArray_0_tap0nnptj1 destX60Qh_3220 = a_66.a[idxX60Qh_3217];
              {
                {
                  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_3222 = destX60Qh_3220.place_0;
                  {
                    if  (destX60Qh_3222) {
                      NB8 X60QxX60Qh_3223 = arcDec_0_sysvq0asl((&(*destX60Qh_3222).r_00));
                      if  (X60QxX60Qh_3223) {
                        {
                          Place_Obj_0_tap0nnptj1* destX60Qh_3225 = (&(*destX60Qh_3222).d_00);
                          {
                            eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_3225).strides_0);
                            eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_3225).path_0);
                            eQdestroy_1_I38476m1_tap0nnptj1((*destX60Qh_3225).whole_0);
                            eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((*destX60Qh_3225).step_0);
                            returnLabelX60Qh_3226: ;}}
                        deallocFixed_0_sysvq0asl(destX60Qh_3222);}
                      ;}
                    ;
                    returnLabelX60Qh_3224: ;}}
                returnLabelX60Qh_3221: ;}}
            idxX60Qh_3217 = ((NI)(idxX60Qh_3217 + IL64(1)));
            if (!(idxX60Qh_3217 < IL64(3))) break;}}
        ;
        XC2QXB4QlxX60Qh_3218: ;
        returnLabelX60Qh_3219: ;}}}
  ;
  return result_111;}
seq_0_Ic0k024_dis5o5k5u1 atQ_0_I8j9hpo1_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1 a_67){
  seq_0_Ic0k024_dis5o5k5u1 result_112;
  result_112 = newSeqUninit_0_Illrp9m1X60Qbody_0_tap0nnptj1(((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_112.data_0 == NIM_NIL))) {
    NI64 i_31 = IL64(0);
    if  (i_31 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_112.data_0[i_31] = a_67.a[((NI)((NI64)(i_31 + ((NI64)((NI64)IL64(0))))))];
        i_31 = ((NI64)(i_31 + IL64(1)));
        if (!(i_31 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    eQdestroyQ_AarraySX54apeX41rrayX2e0X2etap0nnptj1S1_0_tap0nnptj1(a_67);}
  ;
  return result_112;}
static inline TapeArray_0_tap0nnptj1* getQ_8_Io7cyou_tap0nnptj1(seq_0_Ic0k024_dis5o5k5u1* s_83, NI64 i_32){
  if  ((!(i_32 < (*s_83).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_32))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  TapeArray_0_tap0nnptj1* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_83))).data_0[i_32]);
      returnLabelX60Qh_3230: ;}}
  return resultX60Qwres_0;}
seq_0_Ic0k024_dis5o5k5u1 atQ_0_Ibxq5la_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1 a_68){
  seq_0_Ic0k024_dis5o5k5u1 result_115;
  result_115 = newSeqUninit_0_Illrp9m1X60Qbody_0_tap0nnptj1(((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_115.data_0 == NIM_NIL))) {
    NI64 i_33 = IL64(0);
    if  (i_33 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_115.data_0[i_33] = a_68.a[((NI)((NI64)(i_33 + ((NI64)((NI64)IL64(0))))))];
        i_33 = ((NI64)(i_33 + IL64(1)));
        if (!(i_33 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    eQdestroyQ_AarraySX54apeX41rrayX2e0X2etap0nnptj1S2_0_tap0nnptj1(a_68);}
  ;
  return result_115;}
seq_0_Iflf8jf1_con0ljxz8 newSeq_1_Ioabsx91X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_24){
  seq_0_Iflf8jf1_con0ljxz8 result_116;
  if  (sizeX60Qb_24 == IL64(0)) {
    result_116 = (seq_0_Iflf8jf1_con0ljxz8){
      .len_0 = sizeX60Qb_24, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_7 = memSizeInBytes_0_Ih4q01h_con0ljxz8(sizeX60Qb_24);
    void* X60Qx_676 = alloc_1_sysvq0asl(memSize_7);
    result_116 = (seq_0_Iflf8jf1_con0ljxz8){
      .len_0 = sizeX60Qb_24, .data_0 = ((NB8*)X60Qx_676)}
    ;
    if  ((!(result_116.data_0 == NIM_NIL))) {
      NI64 i_34 = IL64(0);
      if  (i_34 < sizeX60Qb_24) {
        while  (NIM_TRUE) {
          result_116.data_0[i_34] = NIM_FALSE;
          i_34 = ((NI64)(i_34 + IL64(1)));
          if (!(i_34 < sizeX60Qb_24)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_116.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_7);}
    ;}
  ;
  return result_116;}
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_25){
  seq_0_Iotb7mc_alg6wab0a result_117;
  if  (sizeX60Qb_25 == IL64(0)) {
    result_117 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_25, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_8 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(sizeX60Qb_25);
    void* X60Qx_677 = alloc_1_sysvq0asl(memSize_8);
    result_117 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_25, .data_0 = ((NI64*)X60Qx_677)}
    ;
    if  ((!(result_117.data_0 == NIM_NIL))) {
      NI64 i_35 = IL64(0);
      if  (i_35 < sizeX60Qb_25) {
        while  (NIM_TRUE) {
          result_117.data_0[i_35] = ((NI64)IL64(0));
          i_35 = ((NI64)(i_35 + IL64(1)));
          if (!(i_35 < sizeX60Qb_25)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_117.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_8);}
    ;}
  ;
  return result_117;}
seq_0_Iotb7mc_alg6wab0a atQ_0_Ivb7rdr1_tap0nnptj1(X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1 a_69){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_118;
  {
    NI64 sizeX60QbX60Qh_3231 = ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_3231 == IL64(0)) {
        result_118 = (seq_0_Iotb7mc_alg6wab0a){
          .len_0 = sizeX60QbX60Qh_3231, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_3233;
        {
          {
            NI64 X60QconstRefTempX60Qh_3239;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_3231, sizeof(NI64), &X60QconstRefTempX60Qh_3239);
            memSizeX60Qh_3233 = X60QconstRefTempX60Qh_3239;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_3241;}
            ;
            XC2QXB4QczX60Qh_3240: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_3231))) {
              goto XC2QXB4QceX60Qh_3242;}
            ;
            XC2QXB4QctX60Qh_3241: ;
            {
              memSizeX60Qh_3233 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_3242: ;
            returnLabelX60Qh_3243: ;}}
        void* X60QxX60Qh_3234 = alloc_1_sysvq0asl(memSizeX60Qh_3233);
        result_118 = (seq_0_Iotb7mc_alg6wab0a){
          .len_0 = sizeX60QbX60Qh_3231, .data_0 = ((NI64*)X60QxX60Qh_3234)}
        ;
        if  ((!(result_118.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_3235 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_118.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_3233);}
        ;}
      ;
      returnLabelX60Qh_3236: ;}}
  if  ((!(result_118.data_0 == NIM_NIL))) {
    NI64 i_36 = IL64(0);
    if  (i_36 < ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_118.data_0[i_36] = a_69.a[((NI)((NI64)(i_36 + ((NI64)((NI64)IL64(0))))))];
        i_36 = ((NI64)(i_36 + IL64(1)));
        if (!(i_36 < ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_118;}
static inline NI64 len_6_Ixx0h8g1_tap0nnptj1(openArray_0_Ie5z3t5_tap0nnptj1 a_72){
  NI64 result_126;
  result_126 = a_72.len_0;
  return result_126;}
static inline X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** getQ_11_IjlgxifX60Qbody_0_tap0nnptj1(openArray_0_Ie5z3t5_tap0nnptj1 xX60Qb_17, NI64 idxX60Qb_5){
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** result_129;
  result_129 = (&xX60Qb_17.a_0[idxX60Qb_5]);
  return result_129;}
static inline NB8 seqFenceEnter_0_Ie4fc0d1_tap0nnptj1(void){
  NB8 result_133;
  result_133 = NIM_FALSE;
  return result_133;}
static inline NI64 len_6_Ipkqt5r1_tap0nnptj1(openArray_0_Iuna4th_tap0nnptj1 a_73){
  NI64 result_143;
  result_143 = a_73.len_0;
  return result_143;}
static inline Reading_0_tap0nnptj1* getQ_11_Irl6lf5X60Qbody_0_tap0nnptj1(openArray_0_Iuna4th_tap0nnptj1 xX60Qb_18, NI64 idxX60Qb_6){
  Reading_0_tap0nnptj1* result_149;
  result_149 = (&xX60Qb_18.a_0[idxX60Qb_6]);
  return result_149;}
static inline X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** getQ_11_I45wk6fX60Qbody_0_tap0nnptj1(openArray_0_Infd36o_bufycwoyy1 xX60Qb_19, NI64 idxX60Qb_7){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** result_158;
  result_158 = (&xX60Qb_19.a_0[idxX60Qb_7]);
  return result_158;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_tap0nnptj1(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_20, NI64 idxX60Qb_8){
  NI64* result_163;
  result_163 = (&xX60Qb_20.a_0[idxX60Qb_8]);
  return result_163;}
static inline NB8 seqFenceEnter_0_Iejteny_tap0nnptj1(void){
  NB8 result_168;
  result_168 = NIM_FALSE;
  return result_168;}
static inline NI64 len_6_If4qjbm_tap0nnptj1(openArray_0_Is1cpu01_tap0nnptj1 a_75){
  NI64 result_172;
  result_172 = a_75.len_0;
  return result_172;}
static inline TapeArray_0_tap0nnptj1* getQ_11_Ieuiyuc1X60Qbody_0_tap0nnptj1(openArray_0_Is1cpu01_tap0nnptj1 xX60Qb_21, NI64 idxX60Qb_9){
  TapeArray_0_tap0nnptj1* result_178;
  result_178 = (&xX60Qb_21.a_0[idxX60Qb_9]);
  return result_178;}
static inline seq_0_Ic0k024_dis5o5k5u1 newSeqUninit_0_Illrp9m1X60Qbody_0_tap0nnptj1(NI64 sizeX60Qb_33){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ic0k024_dis5o5k5u1 result_179;
  if  (sizeX60Qb_33 == IL64(0)) {
    result_179 = (seq_0_Ic0k024_dis5o5k5u1){
      .len_0 = sizeX60Qb_33, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_15;
    {
      {
        NI64 X60QconstRefTempX60Qh_3338;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_33, sizeof(TapeArray_0_tap0nnptj1), &X60QconstRefTempX60Qh_3338);
        memSize_15 = X60QconstRefTempX60Qh_3338;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_3340;}
        ;
        XC2QXB4QczX60Qh_3339: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_33))) {
          goto XC2QXB4QceX60Qh_3341;}
        ;
        XC2QXB4QctX60Qh_3340: ;
        {
          memSize_15 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_3341: ;
        returnLabelX60Qh_3342: ;}}
    void* X60Qx_702 = alloc_1_sysvq0asl(memSize_15);
    result_179 = (seq_0_Ic0k024_dis5o5k5u1){
      .len_0 = sizeX60Qb_33, .data_0 = ((TapeArray_0_tap0nnptj1*)X60Qx_702)}
    ;
    if  ((!(result_179.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_703 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_179.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_15);}
    ;}
  ;
  return result_179;}
void eQdestroy_1_I63v34k1_tap0nnptj1(seq_0_I59hxbx_tap0nnptj1 s_125){
  if  ((!(s_125.data_0 == NIM_NIL))) {
    {
      NI64 i_41 = IL64(0);
      if  (i_41 < s_125.len_0) {
        while  (NIM_TRUE) {
          {
            {
              Reading_0_tap0nnptj1 destX60Qh_3376 = s_125.data_0[i_41];
              {
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_3378 = destX60Qh_3376.ints_0;
                  {
                    if  ((!(sX60Qh_3378.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_3379 = IL64(0);
                        XC2QXB4QlxX60Qh_3380: ;
                        NB8 fencedX60Qh_3381;
                        {
                          {
                            fencedX60Qh_3381 = NIM_FALSE;
                            returnLabelX60Qh_3384: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3378.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_3381);}}
                    ;
                    returnLabelX60Qh_3382: ;}}
                returnLabelX60Qh_3377: ;}}
            i_41 = ((NI64)(i_41 + IL64(1)));}
          if (!(i_41 < s_125.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_8;
      {
        {
          fenced_8 = NIM_FALSE;
          returnLabelX60Qh_3386: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_125.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_8);}}
  ;}
seq_0_I59hxbx_tap0nnptj1 eQdup_1_Icaol1g_tap0nnptj1(seq_0_I59hxbx_tap0nnptj1 a_85){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I59hxbx_tap0nnptj1 result_182;
  NI64 X60Qx_705;
  {
    {
      X60Qx_705 = a_85.len_0;
      returnLabelX60Qh_3389: ;}}
  {
    {
      if  (X60Qx_705 == IL64(0)) {
        result_182 = (seq_0_I59hxbx_tap0nnptj1){
          .len_0 = X60Qx_705, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_3392;
        {
          {
            NI64 X60QconstRefTempX60Qh_3398;
            LENGC_OVF_ = __builtin_mul_overflow(X60Qx_705, sizeof(Reading_0_tap0nnptj1), &X60QconstRefTempX60Qh_3398);
            memSizeX60Qh_3392 = X60QconstRefTempX60Qh_3398;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_3400;}
            ;
            XC2QXB4QczX60Qh_3399: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < X60Qx_705))) {
              goto XC2QXB4QceX60Qh_3401;}
            ;
            XC2QXB4QctX60Qh_3400: ;
            {
              memSizeX60Qh_3392 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_3401: ;
            returnLabelX60Qh_3402: ;}}
        void* X60QxX60Qh_3393 = alloc_1_sysvq0asl(memSizeX60Qh_3392);
        result_182 = (seq_0_I59hxbx_tap0nnptj1){
          .len_0 = X60Qx_705, .data_0 = ((Reading_0_tap0nnptj1*)X60QxX60Qh_3393)}
        ;
        if  ((!(result_182.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_3394 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_182.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_3392);}
        ;}
      ;
      returnLabelX60Qh_3395: ;}}
  NI64 i_42 = IL64(0);
  if  (i_42 < result_182.len_0) {
    while  (NIM_TRUE) {
      Reading_0_tap0nnptj1 X60Qxc_62;
      {
        Reading_0_tap0nnptj1 srcX60Qh_3403 = a_85.data_0[i_42];
        {
          X60Qxc_62.call_0 = srcX60Qh_3403.call_0;
          seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_3405;
          {
            seq_0_Iotb7mc_alg6wab0a aX60Qh_3407 = srcX60Qh_3403.ints_0;
            {
              NI64 X60QxX60Qh_3409;
              {
                {
                  X60QxX60Qh_3409 = aX60Qh_3407.len_0;
                  returnLabelX60Qh_3415: ;}}
              {
                {
                  if  (X60QxX60Qh_3409 == IL64(0)) {
                    X60QxX60Qh_3405 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_3409, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_3418;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_3424;
                        LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_3409, sizeof(NI64), &X60QconstRefTempX60Qh_3424);
                        memSizeX60Qh_3418 = X60QconstRefTempX60Qh_3424;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_3426;}
                        ;
                        XC2QXB4QczX60Qh_3425: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_3409))) {
                          goto XC2QXB4QceX60Qh_3427;}
                        ;
                        XC2QXB4QctX60Qh_3426: ;
                        {
                          memSizeX60Qh_3418 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_3427: ;
                        returnLabelX60Qh_3428: ;}}
                    void* X60QxX60Qh_3419 = alloc_1_sysvq0asl(memSizeX60Qh_3418);
                    X60QxX60Qh_3405 = (seq_0_Iotb7mc_alg6wab0a){
                      .len_0 = X60QxX60Qh_3409, .data_0 = ((NI64*)X60QxX60Qh_3419)}
                    ;
                    if  ((!(X60QxX60Qh_3405.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_3420 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60QxX60Qh_3405.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_3418);}
                    ;}
                  ;
                  returnLabelX60Qh_3421: ;}}
              NI64 iX60Qh_3410 = IL64(0);
              if  (iX60Qh_3410 < X60QxX60Qh_3405.len_0) {
                while  (NIM_TRUE) {
                  X60QxX60Qh_3405.data_0[iX60Qh_3410] = aX60Qh_3407.data_0[iX60Qh_3410];
                  iX60Qh_3410 = ((NI64)(iX60Qh_3410 + IL64(1)));
                  if (!(iX60Qh_3410 < X60QxX60Qh_3405.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_3411: ;
              returnLabelX60Qh_3412: ;}}
          X60Qxc_62.ints_0 = X60QxX60Qh_3405;
          returnLabelX60Qh_3406: ;}}
      result_182.data_0[i_42] = X60Qxc_62;
      i_42 = ((NI64)(i_42 + IL64(1)));
      if (!(i_42 < result_182.len_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_182;}
void eQdestroy_1_Isq5cku_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1 s_128){
  if  ((!(s_128.data_0 == NIM_NIL))) {
    {
      NI64 i_44 = IL64(0);
      if  (i_44 < s_128.len_0) {
        while  (NIM_TRUE) {
          {
            {
              X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_3431 = s_128.data_0[i_44];
              {
                if  (destX60Qh_3431) {
                  NB8 X60QxX60Qh_3432 = arcDec_0_sysvq0asl((&(*destX60Qh_3431).r_00));
                  if  (X60QxX60Qh_3432) {
                    {
                      Step_Obj_0_tap0nnptj1* destX60Qh_3434 = (&(*destX60Qh_3431).d_00);
                      {
                        {
                          seq_0_Iyggxd91_tap0nnptj1 sX60Qh_3436 = (*destX60Qh_3434).inputs_0;
                          {
                            if  ((!(sX60Qh_3436.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3437 = IL64(0);
                                if  (iX60Qh_3437 < sX60Qh_3436.len_0) {
                                  while  (NIM_TRUE) {
                                    {
                                      eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_3436.data_0[iX60Qh_3437]);
                                      iX60Qh_3437 = ((NI64)(iX60Qh_3437 + IL64(1)));}
                                    if (!(iX60Qh_3437 < sX60Qh_3436.len_0)) break;}}
                                ;
                                XC2QXB4QlxX60Qh_3438: ;
                                NB8 fencedX60Qh_3439;
                                {
                                  {
                                    fencedX60Qh_3439 = NIM_FALSE;
                                    returnLabelX60Qh_3442: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3436.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3439);}}
                            ;
                            returnLabelX60Qh_3440: ;}}
                        {
                          seq_0_I59hxbx_tap0nnptj1 sX60Qh_3443 = (*destX60Qh_3434).path_0;
                          {
                            if  ((!(sX60Qh_3443.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3444 = IL64(0);
                                if  (iX60Qh_3444 < sX60Qh_3443.len_0) {
                                  while  (NIM_TRUE) {
                                    {
                                      {
                                        Reading_0_tap0nnptj1 destX60Qh_3448 = sX60Qh_3443.data_0[iX60Qh_3444];
                                        {
                                          eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_3448.ints_0);
                                          returnLabelX60Qh_3449: ;}}
                                      iX60Qh_3444 = ((NI64)(iX60Qh_3444 + IL64(1)));}
                                    if (!(iX60Qh_3444 < sX60Qh_3443.len_0)) break;}}
                                ;
                                XC2QXB4QlxX60Qh_3445: ;
                                NB8 fencedX60Qh_3446;
                                {
                                  {
                                    fencedX60Qh_3446 = NIM_FALSE;
                                    returnLabelX60Qh_3451: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3443.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3446);}}
                            ;
                            returnLabelX60Qh_3447: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_3452 = (*destX60Qh_3434).ints_0;
                          {
                            if  ((!(sX60Qh_3452.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3453 = IL64(0);
                                XC2QXB4QlxX60Qh_3454: ;
                                NB8 fencedX60Qh_3455;
                                {
                                  {
                                    fencedX60Qh_3455 = NIM_FALSE;
                                    returnLabelX60Qh_3458: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3452.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3455);}}
                            ;
                            returnLabelX60Qh_3456: ;}}
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_3459 = (*destX60Qh_3434).held_0;
                          {
                            if  (destX60Qh_3459) {
                              NB8 X60QxX60Qh_3460 = arcDec_0_sysvq0asl((&(*destX60Qh_3459).r_00));
                              if  (X60QxX60Qh_3460) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_3459).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_3459);}
                              ;}
                            ;
                            returnLabelX60Qh_3461: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_3462 = (*destX60Qh_3434).shape_0;
                          {
                            if  ((!(sX60Qh_3462.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3463 = IL64(0);
                                XC2QXB4QlxX60Qh_3464: ;
                                NB8 fencedX60Qh_3465;
                                {
                                  {
                                    fencedX60Qh_3465 = NIM_FALSE;
                                    returnLabelX60Qh_3468: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3462.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3465);}}
                            ;
                            returnLabelX60Qh_3466: ;}}
                        returnLabelX60Qh_3435: ;}}
                    deallocFixed_0_sysvq0asl(destX60Qh_3431);}
                  ;}
                ;
                returnLabelX60Qh_3433: ;}}
            i_44 = ((NI64)(i_44 + IL64(1)));}
          if (!(i_44 < s_128.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_10;
      {
        {
          fenced_10 = NIM_FALSE;
          returnLabelX60Qh_3470: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_128.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_10);}}
  ;}
seq_0_Iyggxd91_tap0nnptj1 eQdup_1_Im3fjqc1_tap0nnptj1(seq_0_Iyggxd91_tap0nnptj1 a_86){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iyggxd91_tap0nnptj1 result_183;
  NI64 X60Qx_706;
  {
    {
      X60Qx_706 = a_86.len_0;
      returnLabelX60Qh_3473: ;}}
  {
    {
      if  (X60Qx_706 == IL64(0)) {
        result_183 = (seq_0_Iyggxd91_tap0nnptj1){
          .len_0 = X60Qx_706, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_3476;
        {
          {
            NI64 X60QconstRefTempX60Qh_3482;
            LENGC_OVF_ = __builtin_mul_overflow(X60Qx_706, sizeof(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1*), &X60QconstRefTempX60Qh_3482);
            memSizeX60Qh_3476 = X60QconstRefTempX60Qh_3482;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_3484;}
            ;
            XC2QXB4QczX60Qh_3483: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < X60Qx_706))) {
              goto XC2QXB4QceX60Qh_3485;}
            ;
            XC2QXB4QctX60Qh_3484: ;
            {
              memSizeX60Qh_3476 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_3485: ;
            returnLabelX60Qh_3486: ;}}
        void* X60QxX60Qh_3477 = alloc_1_sysvq0asl(memSizeX60Qh_3476);
        result_183 = (seq_0_Iyggxd91_tap0nnptj1){
          .len_0 = X60Qx_706, .data_0 = ((X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1**)X60QxX60Qh_3477)}
        ;
        if  ((!(result_183.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_3478 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_183.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_3476);}
        ;}
      ;
      returnLabelX60Qh_3479: ;}}
  NI64 i_45 = IL64(0);
  if  (i_45 < result_183.len_0) {
    while  (NIM_TRUE) {
      X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qxc_63;
      {
        X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_3487 = a_86.data_0[i_45];
        {
          if  (srcX60Qh_3487) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_3487).r_00));}
          ;
          X60Qxc_63 = srcX60Qh_3487;
          returnLabelX60Qh_3489: ;}}
      result_183.data_0[i_45] = X60Qxc_63;
      i_45 = ((NI64)(i_45 + IL64(1)));
      if (!(i_45 < result_183.len_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_183;}
void eQdestroy_1_I38476m1_tap0nnptj1(seq_0_Iztfini_tap0nnptj1 s_131){
  if  ((!(s_131.data_0 == NIM_NIL))) {
    {
      NI64 i_47 = IL64(0);
      if  (i_47 < s_131.len_0) {
        while  (NIM_TRUE) {
          {
            {
              X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_3492 = s_131.data_0[i_47];
              {
                if  (destX60Qh_3492) {
                  NB8 X60QxX60Qh_3493 = arcDec_0_sysvq0asl((&(*destX60Qh_3492).r_00));
                  if  (X60QxX60Qh_3493) {
                    {
                      Place_Obj_0_tap0nnptj1* destX60Qh_3495 = (&(*destX60Qh_3492).d_00);
                      {
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_3497 = (*destX60Qh_3495).strides_0;
                          {
                            if  ((!(sX60Qh_3497.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3498 = IL64(0);
                                XC2QXB4QlxX60Qh_3499: ;
                                NB8 fencedX60Qh_3500;
                                {
                                  {
                                    fencedX60Qh_3500 = NIM_FALSE;
                                    returnLabelX60Qh_3503: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3497.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3500);}}
                            ;
                            returnLabelX60Qh_3501: ;}}
                        {
                          seq_0_I59hxbx_tap0nnptj1 sX60Qh_3504 = (*destX60Qh_3495).path_0;
                          {
                            if  ((!(sX60Qh_3504.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3505 = IL64(0);
                                if  (iX60Qh_3505 < sX60Qh_3504.len_0) {
                                  while  (NIM_TRUE) {
                                    {
                                      {
                                        Reading_0_tap0nnptj1 destX60Qh_3509 = sX60Qh_3504.data_0[iX60Qh_3505];
                                        {
                                          eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_3509.ints_0);
                                          returnLabelX60Qh_3510: ;}}
                                      iX60Qh_3505 = ((NI64)(iX60Qh_3505 + IL64(1)));}
                                    if (!(iX60Qh_3505 < sX60Qh_3504.len_0)) break;}}
                                ;
                                XC2QXB4QlxX60Qh_3506: ;
                                NB8 fencedX60Qh_3507;
                                {
                                  {
                                    fencedX60Qh_3507 = NIM_FALSE;
                                    returnLabelX60Qh_3512: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3504.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3507);}}
                            ;
                            returnLabelX60Qh_3508: ;}}
                        {
                          seq_0_Iztfini_tap0nnptj1 sX60Qh_3513 = (*destX60Qh_3495).whole_0;
                          {
                            if  ((!(sX60Qh_3513.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_3514 = IL64(0);
                                if  (iX60Qh_3514 < sX60Qh_3513.len_0) {
                                  while  (NIM_TRUE) {
                                    {
                                      eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_3513.data_0[iX60Qh_3514]);
                                      iX60Qh_3514 = ((NI64)(iX60Qh_3514 + IL64(1)));}
                                    if (!(iX60Qh_3514 < sX60Qh_3513.len_0)) break;}}
                                ;
                                XC2QXB4QlxX60Qh_3515: ;
                                NB8 fencedX60Qh_3516;
                                {
                                  {
                                    fencedX60Qh_3516 = NIM_FALSE;
                                    returnLabelX60Qh_3519: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3513.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_3516);}}
                            ;
                            returnLabelX60Qh_3517: ;}}
                        {
                          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_3520 = (*destX60Qh_3495).step_0;
                          {
                            if  (destX60Qh_3520) {
                              NB8 X60QxX60Qh_3521 = arcDec_0_sysvq0asl((&(*destX60Qh_3520).r_00));
                              if  (X60QxX60Qh_3521) {
                                {
                                  Step_Obj_0_tap0nnptj1* destX60Qh_3523 = (&(*destX60Qh_3520).d_00);
                                  {
                                    eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_3523).inputs_0);
                                    eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_3523).path_0);
                                    eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_3523).ints_0);
                                    eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_3523).held_0);
                                    eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_3523).shape_0);
                                    returnLabelX60Qh_3524: ;}}
                                deallocFixed_0_sysvq0asl(destX60Qh_3520);}
                              ;}
                            ;
                            returnLabelX60Qh_3522: ;}}
                        returnLabelX60Qh_3496: ;}}
                    deallocFixed_0_sysvq0asl(destX60Qh_3492);}
                  ;}
                ;
                returnLabelX60Qh_3494: ;}}
            i_47 = ((NI64)(i_47 + IL64(1)));}
          if (!(i_47 < s_131.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_12;
      {
        {
          fenced_12 = NIM_FALSE;
          returnLabelX60Qh_3526: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_131.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_12);}}
  ;}
static inline NB8 seqFenceEnter_0_Iuppwxg_tap0nnptj1(void){
  NB8 result_191;
  result_191 = NIM_FALSE;
  return result_191;}
void eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(Reading_0_tap0nnptj1 dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_3695 = dest_0.ints_0;
    {
      if  ((!(sX60Qh_3695.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_3696 = IL64(0);
          XC2QXB4QlxX60Qh_3697: ;
          NB8 fencedX60Qh_3698;
          {
            {
              fencedX60Qh_3698 = NIM_FALSE;
              returnLabelX60Qh_3701: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3695.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_3698);}}
      ;
      returnLabelX60Qh_3699: ;}}}
Reading_0_tap0nnptj1 eQdupQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(Reading_0_tap0nnptj1 src_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  Reading_0_tap0nnptj1 dest_0;
  dest_0.call_0 = src_0.call_0;
  seq_0_Iotb7mc_alg6wab0a X60Qx_748;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_3704 = src_0.ints_0;
    {
      NI64 X60QxX60Qh_3706;
      {
        {
          X60QxX60Qh_3706 = aX60Qh_3704.len_0;
          returnLabelX60Qh_3712: ;}}
      {
        {
          if  (X60QxX60Qh_3706 == IL64(0)) {
            X60Qx_748 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_3706, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_3715;
            {
              {
                NI64 X60QconstRefTempX60Qh_3721;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_3706, sizeof(NI64), &X60QconstRefTempX60Qh_3721);
                memSizeX60Qh_3715 = X60QconstRefTempX60Qh_3721;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_3723;}
                ;
                XC2QXB4QczX60Qh_3722: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_3706))) {
                  goto XC2QXB4QceX60Qh_3724;}
                ;
                XC2QXB4QctX60Qh_3723: ;
                {
                  memSizeX60Qh_3715 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_3724: ;
                returnLabelX60Qh_3725: ;}}
            void* X60QxX60Qh_3716 = alloc_1_sysvq0asl(memSizeX60Qh_3715);
            X60Qx_748 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_3706, .data_0 = ((NI64*)X60QxX60Qh_3716)}
            ;
            if  ((!(X60Qx_748.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_3717 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_748.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_3715);}
            ;}
          ;
          returnLabelX60Qh_3718: ;}}
      NI64 iX60Qh_3707 = IL64(0);
      if  (iX60Qh_3707 < X60Qx_748.len_0) {
        while  (NIM_TRUE) {
          X60Qx_748.data_0[iX60Qh_3707] = aX60Qh_3704.data_0[iX60Qh_3707];
          iX60Qh_3707 = ((NI64)(iX60Qh_3707 + IL64(1)));
          if (!(iX60Qh_3707 < X60Qx_748.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_3708: ;
      returnLabelX60Qh_3709: ;}}
  dest_0.ints_0 = X60Qx_748;
  return dest_0;}
void eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(Step_Obj_0_tap0nnptj1* dest_0){
  {
    seq_0_Iyggxd91_tap0nnptj1 sX60Qh_3743 = (*dest_0).inputs_0;
    {
      if  ((!(sX60Qh_3743.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_3744 = IL64(0);
          if  (iX60Qh_3744 < sX60Qh_3743.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_3748 = sX60Qh_3743.data_0[iX60Qh_3744];
                  {
                    if  (destX60Qh_3748) {
                      NB8 X60QxX60Qh_3749 = arcDec_0_sysvq0asl((&(*destX60Qh_3748).r_00));
                      if  (X60QxX60Qh_3749) {
                        {
                          Step_Obj_0_tap0nnptj1* destX60Qh_3751 = (&(*destX60Qh_3748).d_00);
                          {
                            eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_3751).inputs_0);
                            {
                              seq_0_I59hxbx_tap0nnptj1 sX60Qh_3753 = (*destX60Qh_3751).path_0;
                              {
                                if  ((!(sX60Qh_3753.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_3754 = IL64(0);
                                    if  (iX60Qh_3754 < sX60Qh_3753.len_0) {
                                      while  (NIM_TRUE) {
                                        {
                                          eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_3753.data_0[iX60Qh_3754]);
                                          iX60Qh_3754 = ((NI64)(iX60Qh_3754 + IL64(1)));}
                                        if (!(iX60Qh_3754 < sX60Qh_3753.len_0)) break;}}
                                    ;
                                    XC2QXB4QlxX60Qh_3755: ;
                                    NB8 fencedX60Qh_3756 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3753.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_3756);}}
                                ;
                                returnLabelX60Qh_3757: ;}}
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_3758 = (*destX60Qh_3751).ints_0;
                              {
                                if  ((!(sX60Qh_3758.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_3759 = IL64(0);
                                    XC2QXB4QlxX60Qh_3760: ;
                                    NB8 fencedX60Qh_3761 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3758.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_3761);}}
                                ;
                                returnLabelX60Qh_3762: ;}}
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_3763 = (*destX60Qh_3751).held_0;
                              {
                                if  (destX60Qh_3763) {
                                  NB8 X60QxX60Qh_3764 = arcDec_0_sysvq0asl((&(*destX60Qh_3763).r_00));
                                  if  (X60QxX60Qh_3764) {
                                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_3763).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_3763);}
                                  ;}
                                ;
                                returnLabelX60Qh_3765: ;}}
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_3766 = (*destX60Qh_3751).shape_0;
                              {
                                if  ((!(sX60Qh_3766.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_3767 = IL64(0);
                                    XC2QXB4QlxX60Qh_3768: ;
                                    NB8 fencedX60Qh_3769 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3766.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_3769);}}
                                ;
                                returnLabelX60Qh_3770: ;}}
                            returnLabelX60Qh_3752: ;}}
                        deallocFixed_0_sysvq0asl(destX60Qh_3748);}
                      ;}
                    ;
                    returnLabelX60Qh_3750: ;}}
                iX60Qh_3744 = ((NI64)(iX60Qh_3744 + IL64(1)));}
              if (!(iX60Qh_3744 < sX60Qh_3743.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_3745: ;
          NB8 fencedX60Qh_3746;
          {
            {
              fencedX60Qh_3746 = NIM_FALSE;
              returnLabelX60Qh_3772: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3743.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_3746);}}
      ;
      returnLabelX60Qh_3747: ;}}
  {
    seq_0_I59hxbx_tap0nnptj1 sX60Qh_3773 = (*dest_0).path_0;
    {
      if  ((!(sX60Qh_3773.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_3774 = IL64(0);
          if  (iX60Qh_3774 < sX60Qh_3773.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  Reading_0_tap0nnptj1 destX60Qh_3778 = sX60Qh_3773.data_0[iX60Qh_3774];
                  {
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_3780 = destX60Qh_3778.ints_0;
                      {
                        if  ((!(sX60Qh_3780.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_3781 = IL64(0);
                            XC2QXB4QlxX60Qh_3782: ;
                            NB8 fencedX60Qh_3783;
                            {
                              {
                                fencedX60Qh_3783 = NIM_FALSE;
                                returnLabelX60Qh_3786: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3780.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_3783);}}
                        ;
                        returnLabelX60Qh_3784: ;}}
                    returnLabelX60Qh_3779: ;}}
                iX60Qh_3774 = ((NI64)(iX60Qh_3774 + IL64(1)));}
              if (!(iX60Qh_3774 < sX60Qh_3773.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_3775: ;
          NB8 fencedX60Qh_3776;
          {
            {
              fencedX60Qh_3776 = NIM_FALSE;
              returnLabelX60Qh_3788: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3773.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_3776);}}
      ;
      returnLabelX60Qh_3777: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_3789 = (*dest_0).ints_0;
    {
      if  ((!(sX60Qh_3789.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_3790 = IL64(0);
          XC2QXB4QlxX60Qh_3791: ;
          NB8 fencedX60Qh_3792;
          {
            {
              fencedX60Qh_3792 = NIM_FALSE;
              returnLabelX60Qh_3795: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3789.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_3792);}}
      ;
      returnLabelX60Qh_3793: ;}}
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_3796 = (*dest_0).held_0;
    {
      if  (destX60Qh_3796) {
        NB8 X60QxX60Qh_3797 = arcDec_0_sysvq0asl((&(*destX60Qh_3796).r_00));
        if  (X60QxX60Qh_3797) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_3796).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_3796);}
        ;}
      ;
      returnLabelX60Qh_3798: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_3799 = (*dest_0).shape_0;
    {
      if  ((!(sX60Qh_3799.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_3800 = IL64(0);
          XC2QXB4QlxX60Qh_3801: ;
          NB8 fencedX60Qh_3802;
          {
            {
              fencedX60Qh_3802 = NIM_FALSE;
              returnLabelX60Qh_3805: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_3799.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_3802);}}
      ;
      returnLabelX60Qh_3803: ;}}}
void eQdestroyQ_SX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(Place_Obj_0_tap0nnptj1* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_4116 = (*dest_0).strides_0;
    {
      if  ((!(sX60Qh_4116.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_4117 = IL64(0);
          XC2QXB4QlxX60Qh_4118: ;
          NB8 fencedX60Qh_4119;
          {
            {
              fencedX60Qh_4119 = NIM_FALSE;
              returnLabelX60Qh_4122: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4116.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_4119);}}
      ;
      returnLabelX60Qh_4120: ;}}
  {
    seq_0_I59hxbx_tap0nnptj1 sX60Qh_4123 = (*dest_0).path_0;
    {
      if  ((!(sX60Qh_4123.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_4124 = IL64(0);
          if  (iX60Qh_4124 < sX60Qh_4123.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  Reading_0_tap0nnptj1 destX60Qh_4128 = sX60Qh_4123.data_0[iX60Qh_4124];
                  {
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_4130 = destX60Qh_4128.ints_0;
                      {
                        if  ((!(sX60Qh_4130.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_4131 = IL64(0);
                            XC2QXB4QlxX60Qh_4132: ;
                            NB8 fencedX60Qh_4133;
                            {
                              {
                                fencedX60Qh_4133 = NIM_FALSE;
                                returnLabelX60Qh_4136: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4130.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_4133);}}
                        ;
                        returnLabelX60Qh_4134: ;}}
                    returnLabelX60Qh_4129: ;}}
                iX60Qh_4124 = ((NI64)(iX60Qh_4124 + IL64(1)));}
              if (!(iX60Qh_4124 < sX60Qh_4123.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_4125: ;
          NB8 fencedX60Qh_4126;
          {
            {
              fencedX60Qh_4126 = NIM_FALSE;
              returnLabelX60Qh_4138: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4123.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_4126);}}
      ;
      returnLabelX60Qh_4127: ;}}
  {
    seq_0_Iztfini_tap0nnptj1 sX60Qh_4139 = (*dest_0).whole_0;
    {
      if  ((!(sX60Qh_4139.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_4140 = IL64(0);
          if  (iX60Qh_4140 < sX60Qh_4139.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_4144 = sX60Qh_4139.data_0[iX60Qh_4140];
                  {
                    if  (destX60Qh_4144) {
                      NB8 X60QxX60Qh_4145 = arcDec_0_sysvq0asl((&(*destX60Qh_4144).r_00));
                      if  (X60QxX60Qh_4145) {
                        {
                          Place_Obj_0_tap0nnptj1* destX60Qh_4147 = (&(*destX60Qh_4144).d_00);
                          {
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_4149 = (*destX60Qh_4147).strides_0;
                              {
                                if  ((!(sX60Qh_4149.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_4150 = IL64(0);
                                    XC2QXB4QlxX60Qh_4151: ;
                                    NB8 fencedX60Qh_4152 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4149.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_4152);}}
                                ;
                                returnLabelX60Qh_4153: ;}}
                            {
                              seq_0_I59hxbx_tap0nnptj1 sX60Qh_4154 = (*destX60Qh_4147).path_0;
                              {
                                if  ((!(sX60Qh_4154.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_4155 = IL64(0);
                                    if  (iX60Qh_4155 < sX60Qh_4154.len_0) {
                                      while  (NIM_TRUE) {
                                        {
                                          eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_4154.data_0[iX60Qh_4155]);
                                          iX60Qh_4155 = ((NI64)(iX60Qh_4155 + IL64(1)));}
                                        if (!(iX60Qh_4155 < sX60Qh_4154.len_0)) break;}}
                                    ;
                                    XC2QXB4QlxX60Qh_4156: ;
                                    NB8 fencedX60Qh_4157 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4154.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_4157);}}
                                ;
                                returnLabelX60Qh_4158: ;}}
                            eQdestroy_1_I38476m1_tap0nnptj1((*destX60Qh_4147).whole_0);
                            {
                              X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_4159 = (*destX60Qh_4147).step_0;
                              {
                                if  (destX60Qh_4159) {
                                  NB8 X60QxX60Qh_4160 = arcDec_0_sysvq0asl((&(*destX60Qh_4159).r_00));
                                  if  (X60QxX60Qh_4160) {
                                    eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_4159).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_4159);}
                                  ;}
                                ;
                                returnLabelX60Qh_4161: ;}}
                            returnLabelX60Qh_4148: ;}}
                        deallocFixed_0_sysvq0asl(destX60Qh_4144);}
                      ;}
                    ;
                    returnLabelX60Qh_4146: ;}}
                iX60Qh_4140 = ((NI64)(iX60Qh_4140 + IL64(1)));}
              if (!(iX60Qh_4140 < sX60Qh_4139.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_4141: ;
          NB8 fencedX60Qh_4142;
          {
            {
              fencedX60Qh_4142 = NIM_FALSE;
              returnLabelX60Qh_4163: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4139.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_4142);}}
      ;
      returnLabelX60Qh_4143: ;}}
  {
    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_4164 = (*dest_0).step_0;
    {
      if  (destX60Qh_4164) {
        NB8 X60QxX60Qh_4165 = arcDec_0_sysvq0asl((&(*destX60Qh_4164).r_00));
        if  (X60QxX60Qh_4165) {
          {
            Step_Obj_0_tap0nnptj1* destX60Qh_4167 = (&(*destX60Qh_4164).d_00);
            {
              {
                seq_0_Iyggxd91_tap0nnptj1 sX60Qh_4169 = (*destX60Qh_4167).inputs_0;
                {
                  if  ((!(sX60Qh_4169.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_4170 = IL64(0);
                      if  (iX60Qh_4170 < sX60Qh_4169.len_0) {
                        while  (NIM_TRUE) {
                          {
                            eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_4169.data_0[iX60Qh_4170]);
                            iX60Qh_4170 = ((NI64)(iX60Qh_4170 + IL64(1)));}
                          if (!(iX60Qh_4170 < sX60Qh_4169.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_4171: ;
                      NB8 fencedX60Qh_4172;
                      {
                        {
                          fencedX60Qh_4172 = NIM_FALSE;
                          returnLabelX60Qh_4175: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4169.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_4172);}}
                  ;
                  returnLabelX60Qh_4173: ;}}
              {
                seq_0_I59hxbx_tap0nnptj1 sX60Qh_4176 = (*destX60Qh_4167).path_0;
                {
                  if  ((!(sX60Qh_4176.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_4177 = IL64(0);
                      if  (iX60Qh_4177 < sX60Qh_4176.len_0) {
                        while  (NIM_TRUE) {
                          {
                            {
                              Reading_0_tap0nnptj1 destX60Qh_4181 = sX60Qh_4176.data_0[iX60Qh_4177];
                              {
                                eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_4181.ints_0);
                                returnLabelX60Qh_4182: ;}}
                            iX60Qh_4177 = ((NI64)(iX60Qh_4177 + IL64(1)));}
                          if (!(iX60Qh_4177 < sX60Qh_4176.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_4178: ;
                      NB8 fencedX60Qh_4179;
                      {
                        {
                          fencedX60Qh_4179 = NIM_FALSE;
                          returnLabelX60Qh_4184: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4176.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_4179);}}
                  ;
                  returnLabelX60Qh_4180: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_4185 = (*destX60Qh_4167).ints_0;
                {
                  if  ((!(sX60Qh_4185.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_4186 = IL64(0);
                      XC2QXB4QlxX60Qh_4187: ;
                      NB8 fencedX60Qh_4188;
                      {
                        {
                          fencedX60Qh_4188 = NIM_FALSE;
                          returnLabelX60Qh_4191: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4185.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_4188);}}
                  ;
                  returnLabelX60Qh_4189: ;}}
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_4192 = (*destX60Qh_4167).held_0;
                {
                  if  (destX60Qh_4192) {
                    NB8 X60QxX60Qh_4193 = arcDec_0_sysvq0asl((&(*destX60Qh_4192).r_00));
                    if  (X60QxX60Qh_4193) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_4192).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_4192);}
                    ;}
                  ;
                  returnLabelX60Qh_4194: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_4195 = (*destX60Qh_4167).shape_0;
                {
                  if  ((!(sX60Qh_4195.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_4196 = IL64(0);
                      XC2QXB4QlxX60Qh_4197: ;
                      NB8 fencedX60Qh_4198;
                      {
                        {
                          fencedX60Qh_4198 = NIM_FALSE;
                          returnLabelX60Qh_4201: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4195.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_4198);}}
                  ;
                  returnLabelX60Qh_4199: ;}}
              returnLabelX60Qh_4168: ;}}
          deallocFixed_0_sysvq0asl(destX60Qh_4164);}
        ;}
      ;
      returnLabelX60Qh_4166: ;}}}
void eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1 dest_0){
  {
    X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_4548 = dest_0.place_0;
    {
      if  (destX60Qh_4548) {
        NB8 X60QxX60Qh_4549 = arcDec_0_sysvq0asl((&(*destX60Qh_4548).r_00));
        if  (X60QxX60Qh_4549) {
          {
            Place_Obj_0_tap0nnptj1* destX60Qh_4551 = (&(*destX60Qh_4548).d_00);
            {
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_4553 = (*destX60Qh_4551).strides_0;
                {
                  if  ((!(sX60Qh_4553.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_4554 = IL64(0);
                      XC2QXB4QlxX60Qh_4555: ;
                      NB8 fencedX60Qh_4556;
                      {
                        {
                          fencedX60Qh_4556 = NIM_FALSE;
                          returnLabelX60Qh_4559: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4553.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_4556);}}
                  ;
                  returnLabelX60Qh_4557: ;}}
              {
                seq_0_I59hxbx_tap0nnptj1 sX60Qh_4560 = (*destX60Qh_4551).path_0;
                {
                  if  ((!(sX60Qh_4560.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_4561 = IL64(0);
                      if  (iX60Qh_4561 < sX60Qh_4560.len_0) {
                        while  (NIM_TRUE) {
                          {
                            {
                              Reading_0_tap0nnptj1 destX60Qh_4565 = sX60Qh_4560.data_0[iX60Qh_4561];
                              {
                                eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_4565.ints_0);
                                returnLabelX60Qh_4566: ;}}
                            iX60Qh_4561 = ((NI64)(iX60Qh_4561 + IL64(1)));}
                          if (!(iX60Qh_4561 < sX60Qh_4560.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_4562: ;
                      NB8 fencedX60Qh_4563;
                      {
                        {
                          fencedX60Qh_4563 = NIM_FALSE;
                          returnLabelX60Qh_4568: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4560.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_4563);}}
                  ;
                  returnLabelX60Qh_4564: ;}}
              {
                seq_0_Iztfini_tap0nnptj1 sX60Qh_4569 = (*destX60Qh_4551).whole_0;
                {
                  if  ((!(sX60Qh_4569.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_4570 = IL64(0);
                      if  (iX60Qh_4570 < sX60Qh_4569.len_0) {
                        while  (NIM_TRUE) {
                          {
                            eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_4569.data_0[iX60Qh_4570]);
                            iX60Qh_4570 = ((NI64)(iX60Qh_4570 + IL64(1)));}
                          if (!(iX60Qh_4570 < sX60Qh_4569.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_4571: ;
                      NB8 fencedX60Qh_4572;
                      {
                        {
                          fencedX60Qh_4572 = NIM_FALSE;
                          returnLabelX60Qh_4575: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4569.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_4572);}}
                  ;
                  returnLabelX60Qh_4573: ;}}
              {
                X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_4576 = (*destX60Qh_4551).step_0;
                {
                  if  (destX60Qh_4576) {
                    NB8 X60QxX60Qh_4577 = arcDec_0_sysvq0asl((&(*destX60Qh_4576).r_00));
                    if  (X60QxX60Qh_4577) {
                      {
                        Step_Obj_0_tap0nnptj1* destX60Qh_4579 = (&(*destX60Qh_4576).d_00);
                        {
                          eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_4579).inputs_0);
                          eQdestroy_1_I63v34k1_tap0nnptj1((*destX60Qh_4579).path_0);
                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_4579).ints_0);
                          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1((*destX60Qh_4579).held_0);
                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_4579).shape_0);
                          returnLabelX60Qh_4580: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_4576);}
                    ;}
                  ;
                  returnLabelX60Qh_4578: ;}}
              returnLabelX60Qh_4552: ;}}
          deallocFixed_0_sysvq0asl(destX60Qh_4548);}
        ;}
      ;
      returnLabelX60Qh_4550: ;}}}
void eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1* dest_0){
  {
    X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_4581 = (&(*dest_0).place_0);
    {
      (*destX60Qh_4581) = NIM_NIL;
      returnLabelX60Qh_4582: ;}}}
TapeArray_0_tap0nnptj1 eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1 src_0){
  TapeArray_0_tap0nnptj1 dest_0;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* X60Qx_760;
  {
    X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* srcX60Qh_4583 = src_0.place_0;
    {
      if  (srcX60Qh_4583) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_4583).r_00));}
      ;
      X60Qx_760 = srcX60Qh_4583;
      returnLabelX60Qh_4585: ;}}
  dest_0.place_0 = X60Qx_760;
  return dest_0;}
void eQdestroyQ_SX54apeX2e0X2etap0nnptj1_0_tap0nnptj1(Tape_0_tap0nnptj1* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_4638 = (*dest_0).readers_0;
    {
      if  ((!(sX60Qh_4638.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_4639 = IL64(0);
          XC2QXB4QlxX60Qh_4640: ;
          NB8 fencedX60Qh_4641;
          {
            {
              fencedX60Qh_4641 = NIM_FALSE;
              returnLabelX60Qh_4644: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4638.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_4641);}}
      ;
      returnLabelX60Qh_4642: ;}}
  {
    seq_0_Iysn62v1_con0ljxz8 sX60Qh_4645 = (*dest_0).reads_0;
    {
      if  ((!(sX60Qh_4645.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_4646 = IL64(0);
          if  (iX60Qh_4646 < sX60Qh_4645.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_4650 = sX60Qh_4645.data_0[iX60Qh_4646];
                  {
                    if  ((!(sX60Qh_4650.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_4651 = IL64(0);
                        XC2QXB4QlxX60Qh_4652: ;
                        NB8 fencedX60Qh_4653;
                        {
                          {
                            fencedX60Qh_4653 = NIM_FALSE;
                            returnLabelX60Qh_4656: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4650.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_4653);}}
                    ;
                    returnLabelX60Qh_4654: ;}}
                iX60Qh_4646 = ((NI64)(iX60Qh_4646 + IL64(1)));}
              if (!(iX60Qh_4646 < sX60Qh_4645.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_4647: ;
          NB8 fencedX60Qh_4648;
          {
            {
              fencedX60Qh_4648 = NIM_FALSE;
              returnLabelX60Qh_4658: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4645.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_4648);}}
      ;
      returnLabelX60Qh_4649: ;}}
  {
    seq_0_Iyggxd91_tap0nnptj1 sX60Qh_4659 = (*dest_0).steps_0;
    {
      if  ((!(sX60Qh_4659.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_4660 = IL64(0);
          if  (iX60Qh_4660 < sX60Qh_4659.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_4664 = sX60Qh_4659.data_0[iX60Qh_4660];
                  {
                    if  (destX60Qh_4664) {
                      NB8 X60QxX60Qh_4665 = arcDec_0_sysvq0asl((&(*destX60Qh_4664).r_00));
                      if  (X60QxX60Qh_4665) {
                        {
                          Step_Obj_0_tap0nnptj1* destX60Qh_4667 = (&(*destX60Qh_4664).d_00);
                          {
                            eQdestroy_1_Isq5cku_tap0nnptj1((*destX60Qh_4667).inputs_0);
                            {
                              seq_0_I59hxbx_tap0nnptj1 sX60Qh_4669 = (*destX60Qh_4667).path_0;
                              {
                                if  ((!(sX60Qh_4669.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_4670 = IL64(0);
                                    if  (iX60Qh_4670 < sX60Qh_4669.len_0) {
                                      while  (NIM_TRUE) {
                                        {
                                          eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_4669.data_0[iX60Qh_4670]);
                                          iX60Qh_4670 = ((NI64)(iX60Qh_4670 + IL64(1)));}
                                        if (!(iX60Qh_4670 < sX60Qh_4669.len_0)) break;}}
                                    ;
                                    XC2QXB4QlxX60Qh_4671: ;
                                    NB8 fencedX60Qh_4672 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4669.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_4672);}}
                                ;
                                returnLabelX60Qh_4673: ;}}
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_4674 = (*destX60Qh_4667).ints_0;
                              {
                                if  ((!(sX60Qh_4674.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_4675 = IL64(0);
                                    XC2QXB4QlxX60Qh_4676: ;
                                    NB8 fencedX60Qh_4677 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4674.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_4677);}}
                                ;
                                returnLabelX60Qh_4678: ;}}
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_4679 = (*destX60Qh_4667).held_0;
                              {
                                if  (destX60Qh_4679) {
                                  NB8 X60QxX60Qh_4680 = arcDec_0_sysvq0asl((&(*destX60Qh_4679).r_00));
                                  if  (X60QxX60Qh_4680) {
                                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_4679).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_4679);}
                                  ;}
                                ;
                                returnLabelX60Qh_4681: ;}}
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_4682 = (*destX60Qh_4667).shape_0;
                              {
                                if  ((!(sX60Qh_4682.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_4683 = IL64(0);
                                    XC2QXB4QlxX60Qh_4684: ;
                                    NB8 fencedX60Qh_4685 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4682.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_4685);}}
                                ;
                                returnLabelX60Qh_4686: ;}}
                            returnLabelX60Qh_4668: ;}}
                        deallocFixed_0_sysvq0asl(destX60Qh_4664);}
                      ;}
                    ;
                    returnLabelX60Qh_4666: ;}}
                iX60Qh_4660 = ((NI64)(iX60Qh_4660 + IL64(1)));}
              if (!(iX60Qh_4660 < sX60Qh_4659.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_4661: ;
          NB8 fencedX60Qh_4662;
          {
            {
              fencedX60Qh_4662 = NIM_FALSE;
              returnLabelX60Qh_4688: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4659.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_4662);}}
      ;
      returnLabelX60Qh_4663: ;}}}
void eQwasmovedQ_SX54apeX2e0X2etap0nnptj1_0_tap0nnptj1(Tape_0_tap0nnptj1* dest_0){
  {
    seq_0_Iyggxd91_tap0nnptj1* sX60Qh_4689 = (&(*dest_0).steps_0);
    {
      (*sX60Qh_4689).len_0 = IL64(0);
      (*sX60Qh_4689).data_0 = NIM_NIL;
      returnLabelX60Qh_4690: ;}}
  {
    seq_0_Iysn62v1_con0ljxz8* sX60Qh_4691 = (&(*dest_0).reads_0);
    {
      (*sX60Qh_4691).len_0 = IL64(0);
      (*sX60Qh_4691).data_0 = NIM_NIL;
      returnLabelX60Qh_4692: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_4693 = (&(*dest_0).readers_0);
    {
      (*sX60Qh_4693).len_0 = IL64(0);
      (*sX60Qh_4693).data_0 = NIM_NIL;
      returnLabelX60Qh_4694: ;}}}
void eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* dest_0){
  if  (dest_0) {
    NB8 X60Qx_764 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_764) {
      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*dest_0).d_00));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* src_0){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* dest_0){
  if  (dest_0) {
    NB8 X60Qx_765 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_765) {
      {
        Step_Obj_0_tap0nnptj1* destX60Qh_4903 = (&(*dest_0).d_00);
        {
          {
            seq_0_Iyggxd91_tap0nnptj1 sX60Qh_4905 = (*destX60Qh_4903).inputs_0;
            {
              if  ((!(sX60Qh_4905.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_4906 = IL64(0);
                  if  (iX60Qh_4906 < sX60Qh_4905.len_0) {
                    while  (NIM_TRUE) {
                      {
                        {
                          X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_4910 = sX60Qh_4905.data_0[iX60Qh_4906];
                          {
                            if  (destX60Qh_4910) {
                              NB8 X60QxX60Qh_4911 = arcDec_0_sysvq0asl((&(*destX60Qh_4910).r_00));
                              if  (X60QxX60Qh_4911) {
                                eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_4910).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_4910);}
                              ;}
                            ;
                            returnLabelX60Qh_4912: ;}}
                        iX60Qh_4906 = ((NI64)(iX60Qh_4906 + IL64(1)));}
                      if (!(iX60Qh_4906 < sX60Qh_4905.len_0)) break;}}
                  ;
                  XC2QXB4QlxX60Qh_4907: ;
                  NB8 fencedX60Qh_4908;
                  {
                    {
                      fencedX60Qh_4908 = NIM_FALSE;
                      returnLabelX60Qh_4914: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4905.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_4908);}}
              ;
              returnLabelX60Qh_4909: ;}}
          {
            seq_0_I59hxbx_tap0nnptj1 sX60Qh_4915 = (*destX60Qh_4903).path_0;
            {
              if  ((!(sX60Qh_4915.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_4916 = IL64(0);
                  if  (iX60Qh_4916 < sX60Qh_4915.len_0) {
                    while  (NIM_TRUE) {
                      {
                        {
                          Reading_0_tap0nnptj1 destX60Qh_4920 = sX60Qh_4915.data_0[iX60Qh_4916];
                          {
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_4922 = destX60Qh_4920.ints_0;
                              {
                                if  ((!(sX60Qh_4922.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_4923 = IL64(0);
                                    XC2QXB4QlxX60Qh_4924: ;
                                    NB8 fencedX60Qh_4925 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4922.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_4925);}}
                                ;
                                returnLabelX60Qh_4926: ;}}
                            returnLabelX60Qh_4921: ;}}
                        iX60Qh_4916 = ((NI64)(iX60Qh_4916 + IL64(1)));}
                      if (!(iX60Qh_4916 < sX60Qh_4915.len_0)) break;}}
                  ;
                  XC2QXB4QlxX60Qh_4917: ;
                  NB8 fencedX60Qh_4918;
                  {
                    {
                      fencedX60Qh_4918 = NIM_FALSE;
                      returnLabelX60Qh_4928: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4915.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_4918);}}
              ;
              returnLabelX60Qh_4919: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_4929 = (*destX60Qh_4903).ints_0;
            {
              if  ((!(sX60Qh_4929.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_4930 = IL64(0);
                  XC2QXB4QlxX60Qh_4931: ;
                  NB8 fencedX60Qh_4932;
                  {
                    {
                      fencedX60Qh_4932 = NIM_FALSE;
                      returnLabelX60Qh_4935: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4929.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_4932);}}
              ;
              returnLabelX60Qh_4933: ;}}
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_4936 = (*destX60Qh_4903).held_0;
            {
              if  (destX60Qh_4936) {
                NB8 X60QxX60Qh_4937 = arcDec_0_sysvq0asl((&(*destX60Qh_4936).r_00));
                if  (X60QxX60Qh_4937) {
                  eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_4936).d_00));
                  deallocFixed_0_sysvq0asl(destX60Qh_4936);}
                ;}
              ;
              returnLabelX60Qh_4938: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_4939 = (*destX60Qh_4903).shape_0;
            {
              if  ((!(sX60Qh_4939.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_4940 = IL64(0);
                  XC2QXB4QlxX60Qh_4941: ;
                  NB8 fencedX60Qh_4942;
                  {
                    {
                      fencedX60Qh_4942 = NIM_FALSE;
                      returnLabelX60Qh_4945: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4939.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_4942);}}
              ;
              returnLabelX60Qh_4943: ;}}
          returnLabelX60Qh_4904: ;}}
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* eQdupQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* src_0){
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* dest_0){
  if  (dest_0) {
    NB8 X60Qx_766 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_766) {
      {
        Place_Obj_0_tap0nnptj1* destX60Qh_5047 = (&(*dest_0).d_00);
        {
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_5049 = (*destX60Qh_5047).strides_0;
            {
              if  ((!(sX60Qh_5049.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_5050 = IL64(0);
                  XC2QXB4QlxX60Qh_5051: ;
                  NB8 fencedX60Qh_5052;
                  {
                    {
                      fencedX60Qh_5052 = NIM_FALSE;
                      returnLabelX60Qh_5055: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5049.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_5052);}}
              ;
              returnLabelX60Qh_5053: ;}}
          {
            seq_0_I59hxbx_tap0nnptj1 sX60Qh_5056 = (*destX60Qh_5047).path_0;
            {
              if  ((!(sX60Qh_5056.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_5057 = IL64(0);
                  if  (iX60Qh_5057 < sX60Qh_5056.len_0) {
                    while  (NIM_TRUE) {
                      {
                        {
                          Reading_0_tap0nnptj1 destX60Qh_5061 = sX60Qh_5056.data_0[iX60Qh_5057];
                          {
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_5063 = destX60Qh_5061.ints_0;
                              {
                                if  ((!(sX60Qh_5063.data_0 == NIM_NIL))) {
                                  {
                                    NI64 iX60Qh_5064 = IL64(0);
                                    XC2QXB4QlxX60Qh_5065: ;
                                    NB8 fencedX60Qh_5066 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5063.data_0)));
                                    seqFenceExit_0_sysvq0asl(fencedX60Qh_5066);}}
                                ;
                                returnLabelX60Qh_5067: ;}}
                            returnLabelX60Qh_5062: ;}}
                        iX60Qh_5057 = ((NI64)(iX60Qh_5057 + IL64(1)));}
                      if (!(iX60Qh_5057 < sX60Qh_5056.len_0)) break;}}
                  ;
                  XC2QXB4QlxX60Qh_5058: ;
                  NB8 fencedX60Qh_5059;
                  {
                    {
                      fencedX60Qh_5059 = NIM_FALSE;
                      returnLabelX60Qh_5069: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5056.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_5059);}}
              ;
              returnLabelX60Qh_5060: ;}}
          {
            seq_0_Iztfini_tap0nnptj1 sX60Qh_5070 = (*destX60Qh_5047).whole_0;
            {
              if  ((!(sX60Qh_5070.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_5071 = IL64(0);
                  if  (iX60Qh_5071 < sX60Qh_5070.len_0) {
                    while  (NIM_TRUE) {
                      {
                        {
                          X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5075 = sX60Qh_5070.data_0[iX60Qh_5071];
                          {
                            if  (destX60Qh_5075) {
                              NB8 X60QxX60Qh_5076 = arcDec_0_sysvq0asl((&(*destX60Qh_5075).r_00));
                              if  (X60QxX60Qh_5076) {
                                eQdestroyQ_SX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_5075).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_5075);}
                              ;}
                            ;
                            returnLabelX60Qh_5077: ;}}
                        iX60Qh_5071 = ((NI64)(iX60Qh_5071 + IL64(1)));}
                      if (!(iX60Qh_5071 < sX60Qh_5070.len_0)) break;}}
                  ;
                  XC2QXB4QlxX60Qh_5072: ;
                  NB8 fencedX60Qh_5073;
                  {
                    {
                      fencedX60Qh_5073 = NIM_FALSE;
                      returnLabelX60Qh_5079: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5070.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_5073);}}
              ;
              returnLabelX60Qh_5074: ;}}
          {
            X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5080 = (*destX60Qh_5047).step_0;
            {
              if  (destX60Qh_5080) {
                NB8 X60QxX60Qh_5081 = arcDec_0_sysvq0asl((&(*destX60Qh_5080).r_00));
                if  (X60QxX60Qh_5081) {
                  {
                    Step_Obj_0_tap0nnptj1* destX60Qh_5083 = (&(*destX60Qh_5080).d_00);
                    {
                      {
                        seq_0_Iyggxd91_tap0nnptj1 sX60Qh_5085 = (*destX60Qh_5083).inputs_0;
                        {
                          if  ((!(sX60Qh_5085.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5086 = IL64(0);
                              if  (iX60Qh_5086 < sX60Qh_5085.len_0) {
                                while  (NIM_TRUE) {
                                  {
                                    eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5085.data_0[iX60Qh_5086]);
                                    iX60Qh_5086 = ((NI64)(iX60Qh_5086 + IL64(1)));}
                                  if (!(iX60Qh_5086 < sX60Qh_5085.len_0)) break;}}
                              ;
                              XC2QXB4QlxX60Qh_5087: ;
                              NB8 fencedX60Qh_5088 = seqFenceEnter_0_Ie4fc0d1_tap0nnptj1();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5085.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5088);}}
                          ;
                          returnLabelX60Qh_5089: ;}}
                      {
                        seq_0_I59hxbx_tap0nnptj1 sX60Qh_5090 = (*destX60Qh_5083).path_0;
                        {
                          if  ((!(sX60Qh_5090.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5091 = IL64(0);
                              if  (iX60Qh_5091 < sX60Qh_5090.len_0) {
                                while  (NIM_TRUE) {
                                  {
                                    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5090.data_0[iX60Qh_5091]);
                                    iX60Qh_5091 = ((NI64)(iX60Qh_5091 + IL64(1)));}
                                  if (!(iX60Qh_5091 < sX60Qh_5090.len_0)) break;}}
                              ;
                              XC2QXB4QlxX60Qh_5092: ;
                              NB8 fencedX60Qh_5093 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5090.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5093);}}
                          ;
                          returnLabelX60Qh_5094: ;}}
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_5095 = (*destX60Qh_5083).ints_0;
                        {
                          if  ((!(sX60Qh_5095.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5096 = IL64(0);
                              XC2QXB4QlxX60Qh_5097: ;
                              NB8 fencedX60Qh_5098 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5095.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5098);}}
                          ;
                          returnLabelX60Qh_5099: ;}}
                      {
                        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_5100 = (*destX60Qh_5083).held_0;
                        {
                          if  (destX60Qh_5100) {
                            NB8 X60QxX60Qh_5101 = arcDec_0_sysvq0asl((&(*destX60Qh_5100).r_00));
                            if  (X60QxX60Qh_5101) {
                              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_5100).d_00));
                              deallocFixed_0_sysvq0asl(destX60Qh_5100);}
                            ;}
                          ;
                          returnLabelX60Qh_5102: ;}}
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_5103 = (*destX60Qh_5083).shape_0;
                        {
                          if  ((!(sX60Qh_5103.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5104 = IL64(0);
                              XC2QXB4QlxX60Qh_5105: ;
                              NB8 fencedX60Qh_5106 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5103.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5106);}}
                          ;
                          returnLabelX60Qh_5107: ;}}
                      returnLabelX60Qh_5084: ;}}
                  deallocFixed_0_sysvq0asl(destX60Qh_5080);}
                ;}
              ;
              returnLabelX60Qh_5082: ;}}
          returnLabelX60Qh_5048: ;}}
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* eQdupQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* src_0){
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1* dest_0){
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_5188 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_5188) = NIM_NIL;
      returnLabelX60Qh_5189: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 dest_0){
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_5190 = dest_0.fld_1;
    {
      if  (destX60Qh_5190) {
        NB8 X60QxX60Qh_5191 = arcDec_0_sysvq0asl((&(*destX60Qh_5190).r_00));
        if  (X60QxX60Qh_5191) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_5190).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_5190);}
        ;}
      ;
      returnLabelX60Qh_5192: ;}}}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tap0nnptj1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      Exception_0_sysvq0asl* X60QvtableTemp_1 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_1).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_1)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tap0nnptj1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_5193 = (&(*dest_0).fld_1);
    {
      (*sX60Qh_5193).len_0 = IL64(0);
      (*sX60Qh_5193).data_0 = NIM_NIL;
      returnLabelX60Qh_5194: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0){
  eQdestroy_1_Iez2nr5_alg6wab0a(dest_0.fld_1);}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* dest_0){
  {
    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_5195 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_5195) = NIM_NIL;
      returnLabelX60Qh_5196: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 dest_0){
  {
    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5197 = dest_0.fld_1;
    {
      if  (destX60Qh_5197) {
        NB8 X60QxX60Qh_5198 = arcDec_0_sysvq0asl((&(*destX60Qh_5197).r_00));
        if  (X60QxX60Qh_5198) {
          {
            Step_Obj_0_tap0nnptj1* destX60Qh_5200 = (&(*destX60Qh_5197).d_00);
            {
              {
                seq_0_Iyggxd91_tap0nnptj1 sX60Qh_5202 = (*destX60Qh_5200).inputs_0;
                {
                  if  ((!(sX60Qh_5202.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_5203 = IL64(0);
                      if  (iX60Qh_5203 < sX60Qh_5202.len_0) {
                        while  (NIM_TRUE) {
                          {
                            eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5202.data_0[iX60Qh_5203]);
                            iX60Qh_5203 = ((NI64)(iX60Qh_5203 + IL64(1)));}
                          if (!(iX60Qh_5203 < sX60Qh_5202.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_5204: ;
                      NB8 fencedX60Qh_5205;
                      {
                        {
                          fencedX60Qh_5205 = NIM_FALSE;
                          returnLabelX60Qh_5208: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5202.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_5205);}}
                  ;
                  returnLabelX60Qh_5206: ;}}
              {
                seq_0_I59hxbx_tap0nnptj1 sX60Qh_5209 = (*destX60Qh_5200).path_0;
                {
                  if  ((!(sX60Qh_5209.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_5210 = IL64(0);
                      if  (iX60Qh_5210 < sX60Qh_5209.len_0) {
                        while  (NIM_TRUE) {
                          {
                            {
                              Reading_0_tap0nnptj1 destX60Qh_5214 = sX60Qh_5209.data_0[iX60Qh_5210];
                              {
                                eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_5214.ints_0);
                                returnLabelX60Qh_5215: ;}}
                            iX60Qh_5210 = ((NI64)(iX60Qh_5210 + IL64(1)));}
                          if (!(iX60Qh_5210 < sX60Qh_5209.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_5211: ;
                      NB8 fencedX60Qh_5212;
                      {
                        {
                          fencedX60Qh_5212 = NIM_FALSE;
                          returnLabelX60Qh_5217: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5209.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_5212);}}
                  ;
                  returnLabelX60Qh_5213: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_5218 = (*destX60Qh_5200).ints_0;
                {
                  if  ((!(sX60Qh_5218.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_5219 = IL64(0);
                      XC2QXB4QlxX60Qh_5220: ;
                      NB8 fencedX60Qh_5221;
                      {
                        {
                          fencedX60Qh_5221 = NIM_FALSE;
                          returnLabelX60Qh_5224: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5218.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_5221);}}
                  ;
                  returnLabelX60Qh_5222: ;}}
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_5225 = (*destX60Qh_5200).held_0;
                {
                  if  (destX60Qh_5225) {
                    NB8 X60QxX60Qh_5226 = arcDec_0_sysvq0asl((&(*destX60Qh_5225).r_00));
                    if  (X60QxX60Qh_5226) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_5225).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_5225);}
                    ;}
                  ;
                  returnLabelX60Qh_5227: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_5228 = (*destX60Qh_5200).shape_0;
                {
                  if  ((!(sX60Qh_5228.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_5229 = IL64(0);
                      XC2QXB4QlxX60Qh_5230: ;
                      NB8 fencedX60Qh_5231;
                      {
                        {
                          fencedX60Qh_5231 = NIM_FALSE;
                          returnLabelX60Qh_5234: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5228.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_5231);}}
                  ;
                  returnLabelX60Qh_5232: ;}}
              returnLabelX60Qh_5201: ;}}
          deallocFixed_0_sysvq0asl(destX60Qh_5197);}
        ;}
      ;
      returnLabelX60Qh_5199: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1* dest_0){
  {
    TapeArray_0_tap0nnptj1* destX60Qh_5235 = (&(*dest_0).fld_1);
    {
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** destX60Qh_5237 = (&(*destX60Qh_5235).place_0);
        {
          (*destX60Qh_5237) = NIM_NIL;
          returnLabelX60Qh_5238: ;}}
      returnLabelX60Qh_5236: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 dest_0){
  {
    TapeArray_0_tap0nnptj1 destX60Qh_5239 = dest_0.fld_1;
    {
      {
        X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5241 = destX60Qh_5239.place_0;
        {
          if  (destX60Qh_5241) {
            NB8 X60QxX60Qh_5242 = arcDec_0_sysvq0asl((&(*destX60Qh_5241).r_00));
            if  (X60QxX60Qh_5242) {
              {
                Place_Obj_0_tap0nnptj1* destX60Qh_5244 = (&(*destX60Qh_5241).d_00);
                {
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_5246 = (*destX60Qh_5244).strides_0;
                    {
                      if  ((!(sX60Qh_5246.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_5247 = IL64(0);
                          XC2QXB4QlxX60Qh_5248: ;
                          NB8 fencedX60Qh_5249 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5246.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_5249);}}
                      ;
                      returnLabelX60Qh_5250: ;}}
                  {
                    seq_0_I59hxbx_tap0nnptj1 sX60Qh_5251 = (*destX60Qh_5244).path_0;
                    {
                      if  ((!(sX60Qh_5251.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_5252 = IL64(0);
                          if  (iX60Qh_5252 < sX60Qh_5251.len_0) {
                            while  (NIM_TRUE) {
                              {
                                eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5251.data_0[iX60Qh_5252]);
                                iX60Qh_5252 = ((NI64)(iX60Qh_5252 + IL64(1)));}
                              if (!(iX60Qh_5252 < sX60Qh_5251.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_5253: ;
                          NB8 fencedX60Qh_5254 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5251.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_5254);}}
                      ;
                      returnLabelX60Qh_5255: ;}}
                  {
                    seq_0_Iztfini_tap0nnptj1 sX60Qh_5256 = (*destX60Qh_5244).whole_0;
                    {
                      if  ((!(sX60Qh_5256.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_5257 = IL64(0);
                          if  (iX60Qh_5257 < sX60Qh_5256.len_0) {
                            while  (NIM_TRUE) {
                              {
                                eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5256.data_0[iX60Qh_5257]);
                                iX60Qh_5257 = ((NI64)(iX60Qh_5257 + IL64(1)));}
                              if (!(iX60Qh_5257 < sX60Qh_5256.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_5258: ;
                          NB8 fencedX60Qh_5259 = seqFenceEnter_0_Iuppwxg_tap0nnptj1();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5256.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_5259);}}
                      ;
                      returnLabelX60Qh_5260: ;}}
                  {
                    X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5261 = (*destX60Qh_5244).step_0;
                    {
                      if  (destX60Qh_5261) {
                        NB8 X60QxX60Qh_5262 = arcDec_0_sysvq0asl((&(*destX60Qh_5261).r_00));
                        if  (X60QxX60Qh_5262) {
                          eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_5261).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_5261);}
                        ;}
                      ;
                      returnLabelX60Qh_5263: ;}}
                  returnLabelX60Qh_5245: ;}}
              deallocFixed_0_sysvq0asl(destX60Qh_5241);}
            ;}
          ;
          returnLabelX60Qh_5243: ;}}
      returnLabelX60Qh_5240: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_tap0nnptj1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 dest_0){
  eQdestroy_1_I7a20g9_con0ljxz8(dest_0.fld_1);}
void eQdestroyQ_AarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_0_tap0nnptj1(X60Qt_0_IAarrayArefSX53tepX2eX4fbjX2e0X2etap0nnptj1ZS1_tap0nnptj1 dest_0){
  NI idx_0 = IL64(0);
  if  (idx_0 < IL64(1)) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5264 = dest_0.a[idx_0];
        {
          if  (destX60Qh_5264) {
            NB8 X60QxX60Qh_5265 = arcDec_0_sysvq0asl((&(*destX60Qh_5264).r_00));
            if  (X60QxX60Qh_5265) {
              {
                Step_Obj_0_tap0nnptj1* destX60Qh_5267 = (&(*destX60Qh_5264).d_00);
                {
                  {
                    seq_0_Iyggxd91_tap0nnptj1 sX60Qh_5269 = (*destX60Qh_5267).inputs_0;
                    {
                      if  ((!(sX60Qh_5269.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_5270 = IL64(0);
                          if  (iX60Qh_5270 < sX60Qh_5269.len_0) {
                            while  (NIM_TRUE) {
                              {
                                eQdestroyQ_ArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5269.data_0[iX60Qh_5270]);
                                iX60Qh_5270 = ((NI64)(iX60Qh_5270 + IL64(1)));}
                              if (!(iX60Qh_5270 < sX60Qh_5269.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_5271: ;
                          NB8 fencedX60Qh_5272;
                          {
                            {
                              fencedX60Qh_5272 = NIM_FALSE;
                              returnLabelX60Qh_5275: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5269.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_5272);}}
                      ;
                      returnLabelX60Qh_5273: ;}}
                  {
                    seq_0_I59hxbx_tap0nnptj1 sX60Qh_5276 = (*destX60Qh_5267).path_0;
                    {
                      if  ((!(sX60Qh_5276.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_5277 = IL64(0);
                          if  (iX60Qh_5277 < sX60Qh_5276.len_0) {
                            while  (NIM_TRUE) {
                              {
                                {
                                  Reading_0_tap0nnptj1 destX60Qh_5281 = sX60Qh_5276.data_0[iX60Qh_5277];
                                  {
                                    eQdestroy_1_Iez2nr5_alg6wab0a(destX60Qh_5281.ints_0);
                                    returnLabelX60Qh_5282: ;}}
                                iX60Qh_5277 = ((NI64)(iX60Qh_5277 + IL64(1)));}
                              if (!(iX60Qh_5277 < sX60Qh_5276.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_5278: ;
                          NB8 fencedX60Qh_5279;
                          {
                            {
                              fencedX60Qh_5279 = NIM_FALSE;
                              returnLabelX60Qh_5284: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5276.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_5279);}}
                      ;
                      returnLabelX60Qh_5280: ;}}
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_5285 = (*destX60Qh_5267).ints_0;
                    {
                      if  ((!(sX60Qh_5285.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_5286 = IL64(0);
                          XC2QXB4QlxX60Qh_5287: ;
                          NB8 fencedX60Qh_5288;
                          {
                            {
                              fencedX60Qh_5288 = NIM_FALSE;
                              returnLabelX60Qh_5291: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5285.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_5288);}}
                      ;
                      returnLabelX60Qh_5289: ;}}
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_5292 = (*destX60Qh_5267).held_0;
                    {
                      if  (destX60Qh_5292) {
                        NB8 X60QxX60Qh_5293 = arcDec_0_sysvq0asl((&(*destX60Qh_5292).r_00));
                        if  (X60QxX60Qh_5293) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_5292).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_5292);}
                        ;}
                      ;
                      returnLabelX60Qh_5294: ;}}
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_5295 = (*destX60Qh_5267).shape_0;
                    {
                      if  ((!(sX60Qh_5295.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_5296 = IL64(0);
                          XC2QXB4QlxX60Qh_5297: ;
                          NB8 fencedX60Qh_5298;
                          {
                            {
                              fencedX60Qh_5298 = NIM_FALSE;
                              returnLabelX60Qh_5301: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5295.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_5298);}}
                      ;
                      returnLabelX60Qh_5299: ;}}
                  returnLabelX60Qh_5268: ;}}
              deallocFixed_0_sysvq0asl(destX60Qh_5264);}
            ;}
          ;
          returnLabelX60Qh_5266: ;}}
      idx_0 = ((NI)(idx_0 + IL64(1)));
      if (!(idx_0 < IL64(1))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void eQdestroyQ_AarraySX54apeX41rrayX2e0X2etap0nnptj1S1_0_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S1_tap0nnptj1 dest_0){
  NI idx_0 = IL64(0);
  if  (idx_0 < IL64(1)) {
    while  (NIM_TRUE) {
      {
        TapeArray_0_tap0nnptj1 destX60Qh_5398 = dest_0.a[idx_0];
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5400 = destX60Qh_5398.place_0;
            {
              if  (destX60Qh_5400) {
                NB8 X60QxX60Qh_5401 = arcDec_0_sysvq0asl((&(*destX60Qh_5400).r_00));
                if  (X60QxX60Qh_5401) {
                  {
                    Place_Obj_0_tap0nnptj1* destX60Qh_5403 = (&(*destX60Qh_5400).d_00);
                    {
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_5405 = (*destX60Qh_5403).strides_0;
                        {
                          if  ((!(sX60Qh_5405.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5406 = IL64(0);
                              XC2QXB4QlxX60Qh_5407: ;
                              NB8 fencedX60Qh_5408 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5405.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5408);}}
                          ;
                          returnLabelX60Qh_5409: ;}}
                      {
                        seq_0_I59hxbx_tap0nnptj1 sX60Qh_5410 = (*destX60Qh_5403).path_0;
                        {
                          if  ((!(sX60Qh_5410.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5411 = IL64(0);
                              if  (iX60Qh_5411 < sX60Qh_5410.len_0) {
                                while  (NIM_TRUE) {
                                  {
                                    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5410.data_0[iX60Qh_5411]);
                                    iX60Qh_5411 = ((NI64)(iX60Qh_5411 + IL64(1)));}
                                  if (!(iX60Qh_5411 < sX60Qh_5410.len_0)) break;}}
                              ;
                              XC2QXB4QlxX60Qh_5412: ;
                              NB8 fencedX60Qh_5413 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5410.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5413);}}
                          ;
                          returnLabelX60Qh_5414: ;}}
                      {
                        seq_0_Iztfini_tap0nnptj1 sX60Qh_5415 = (*destX60Qh_5403).whole_0;
                        {
                          if  ((!(sX60Qh_5415.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5416 = IL64(0);
                              if  (iX60Qh_5416 < sX60Qh_5415.len_0) {
                                while  (NIM_TRUE) {
                                  {
                                    eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5415.data_0[iX60Qh_5416]);
                                    iX60Qh_5416 = ((NI64)(iX60Qh_5416 + IL64(1)));}
                                  if (!(iX60Qh_5416 < sX60Qh_5415.len_0)) break;}}
                              ;
                              XC2QXB4QlxX60Qh_5417: ;
                              NB8 fencedX60Qh_5418 = seqFenceEnter_0_Iuppwxg_tap0nnptj1();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5415.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5418);}}
                          ;
                          returnLabelX60Qh_5419: ;}}
                      {
                        X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5420 = (*destX60Qh_5403).step_0;
                        {
                          if  (destX60Qh_5420) {
                            NB8 X60QxX60Qh_5421 = arcDec_0_sysvq0asl((&(*destX60Qh_5420).r_00));
                            if  (X60QxX60Qh_5421) {
                              eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_5420).d_00));
                              deallocFixed_0_sysvq0asl(destX60Qh_5420);}
                            ;}
                          ;
                          returnLabelX60Qh_5422: ;}}
                      returnLabelX60Qh_5404: ;}}
                  deallocFixed_0_sysvq0asl(destX60Qh_5400);}
                ;}
              ;
              returnLabelX60Qh_5402: ;}}
          returnLabelX60Qh_5399: ;}}
      idx_0 = ((NI)(idx_0 + IL64(1)));
      if (!(idx_0 < IL64(1))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void eQdestroyQ_AarraySX54apeX41rrayX2e0X2etap0nnptj1S2_0_tap0nnptj1(X60Qt_0_IAarraySX54apeX41rrayX2e0X2etap0nnptj1S2_tap0nnptj1 dest_0){
  NI idx_0 = IL64(0);
  if  (idx_0 < IL64(2)) {
    while  (NIM_TRUE) {
      {
        TapeArray_0_tap0nnptj1 destX60Qh_5423 = dest_0.a[idx_0];
        {
          {
            X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5425 = destX60Qh_5423.place_0;
            {
              if  (destX60Qh_5425) {
                NB8 X60QxX60Qh_5426 = arcDec_0_sysvq0asl((&(*destX60Qh_5425).r_00));
                if  (X60QxX60Qh_5426) {
                  {
                    Place_Obj_0_tap0nnptj1* destX60Qh_5428 = (&(*destX60Qh_5425).d_00);
                    {
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_5430 = (*destX60Qh_5428).strides_0;
                        {
                          if  ((!(sX60Qh_5430.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5431 = IL64(0);
                              XC2QXB4QlxX60Qh_5432: ;
                              NB8 fencedX60Qh_5433 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5430.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5433);}}
                          ;
                          returnLabelX60Qh_5434: ;}}
                      {
                        seq_0_I59hxbx_tap0nnptj1 sX60Qh_5435 = (*destX60Qh_5428).path_0;
                        {
                          if  ((!(sX60Qh_5435.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5436 = IL64(0);
                              if  (iX60Qh_5436 < sX60Qh_5435.len_0) {
                                while  (NIM_TRUE) {
                                  {
                                    eQdestroyQ_SX52eadingX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5435.data_0[iX60Qh_5436]);
                                    iX60Qh_5436 = ((NI64)(iX60Qh_5436 + IL64(1)));}
                                  if (!(iX60Qh_5436 < sX60Qh_5435.len_0)) break;}}
                              ;
                              XC2QXB4QlxX60Qh_5437: ;
                              NB8 fencedX60Qh_5438 = seqFenceEnter_0_Iejteny_tap0nnptj1();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5435.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5438);}}
                          ;
                          returnLabelX60Qh_5439: ;}}
                      {
                        seq_0_Iztfini_tap0nnptj1 sX60Qh_5440 = (*destX60Qh_5428).whole_0;
                        {
                          if  ((!(sX60Qh_5440.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_5441 = IL64(0);
                              if  (iX60Qh_5441 < sX60Qh_5440.len_0) {
                                while  (NIM_TRUE) {
                                  {
                                    eQdestroyQ_ArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1(sX60Qh_5440.data_0[iX60Qh_5441]);
                                    iX60Qh_5441 = ((NI64)(iX60Qh_5441 + IL64(1)));}
                                  if (!(iX60Qh_5441 < sX60Qh_5440.len_0)) break;}}
                              ;
                              XC2QXB4QlxX60Qh_5442: ;
                              NB8 fencedX60Qh_5443 = seqFenceEnter_0_Iuppwxg_tap0nnptj1();
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_5440.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_5443);}}
                          ;
                          returnLabelX60Qh_5444: ;}}
                      {
                        X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* destX60Qh_5445 = (*destX60Qh_5428).step_0;
                        {
                          if  (destX60Qh_5445) {
                            NB8 X60QxX60Qh_5446 = arcDec_0_sysvq0asl((&(*destX60Qh_5445).r_00));
                            if  (X60QxX60Qh_5446) {
                              eQdestroyQ_SX53tepX2eX4fbjX2e0X2etap0nnptj1_0_tap0nnptj1((&(*destX60Qh_5445).d_00));
                              deallocFixed_0_sysvq0asl(destX60Qh_5445);}
                            ;}
                          ;
                          returnLabelX60Qh_5447: ;}}
                      returnLabelX60Qh_5429: ;}}
                  deallocFixed_0_sysvq0asl(destX60Qh_5425);}
                ;}
              ;
              returnLabelX60Qh_5427: ;}}
          returnLabelX60Qh_5424: ;}}
      idx_0 = ((NI)(idx_0 + IL64(1)));
      if (!(idx_0 < IL64(2))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1){
  NB8 result_232;
  NI64 X60Qx_238 = __atomic_load_n((&(*memLoc_1)), __ATOMIC_ACQUIRE);
  if  (X60Qx_238 == IL64(0)) {
    {
      result_232 = NIM_TRUE;}}
  else {
    {
      NI64 X60Qx_239 = __atomic_sub_fetch((&(*memLoc_1)), IL64(1), __ATOMIC_SEQ_CST);
      result_232 = (X60Qx_239 < IL64(0));}}
  ;
  return result_232;}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void){
  NB8 result_11;
  result_11 = NIM_FALSE;
  return result_11;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5){
  if  ((!(i_5 < (*s_9).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_5))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NI64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_9))).data_0[i_5]);
      returnLabelX60Qh_1160: ;}}
  return resultX60Qwres_0;}
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2){
  if  ((!(i_6 < (*s_11).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_6))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_11).data_0[i_6] = elem_2;
      returnLabelX60Qh_1131: ;}}}
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_1180: ;}}
  NI64 L_0 = (*s_18).len_0;
  {
    NI64 X60Qx_654;
    {
      seq_0_Iotb7mc_alg6wab0a sX60Qh_1181 = (*s_18);
      {
        if  ((!(sX60Qh_1181.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_1184 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1181.data_0)));
            X60Qx_654 = X60QxX60Qh_1184;}}
        else {
          {
            X60Qx_654 = IL64(0);}}
        ;
        returnLabelX60Qh_1185: ;}}
    if  ((!(X60Qx_654 < ((NI64)(((NI64)(L_0 * sizeof(NI64))) + sizeof(NI64)))))) {
      goto X60QL_653;}
    ;
    {
      NB8 X60Qx_655;
      {
        {
          NI64 X60QxX60Qh_1189;
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_1196 = (*s_18);
            {
              if  ((!(sX60Qh_1196.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_1199 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1196.data_0)));
                  X60QxX60Qh_1189 = X60QxX60Qh_1199;}}
              else {
                {
                  X60QxX60Qh_1189 = IL64(0);}}
              ;
              returnLabelX60Qh_1200: ;}}
          NI64 oldCapX60Qh_1190 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1189, sizeof(NI64)));
          NI64 newCapX60Qh_1191 = recalcCap_0_sysvq0asl(oldCapX60Qh_1190, IL64(1));
          NI64 memSizeX60Qh_1192;
          {
            {
              NI64 X60QconstRefTempX60Qh_1203;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1191, sizeof(NI64), &X60QconstRefTempX60Qh_1203);
              memSizeX60Qh_1192 = X60QconstRefTempX60Qh_1203;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_1205;}
              ;
              XC2QXB4QczX60Qh_1204: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1191))) {
                goto XC2QXB4QceX60Qh_1206;}
              ;
              XC2QXB4QctX60Qh_1205: ;
              {
                memSizeX60Qh_1192 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1206: ;
              returnLabelX60Qh_1207: ;}}
          void* X60QxX60Qh_1193 = realloc_1_sysvq0asl(((void*)((void*)(*s_18).data_0)), memSizeX60Qh_1192);
          NI64* pX60Qh_1194 = ((NI64*)X60QxX60Qh_1193);
          if  (pX60Qh_1194 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_1192);
            X60Qx_655 = NIM_FALSE;}
          else {
            (*s_18).data_0 = pX60Qh_1194;
            X60Qx_655 = NIM_TRUE;}
          ;
          returnLabelX60Qh_1195: ;}}
      if  (X60Qx_655) {
        goto X60QL_653;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);}
  goto X60QL_652;
  X60QL_653: ;
  {
    (*s_18).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_0 = (&(*s_18).len_0);
    (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_652: ;}
static inline void add_0_Idj7cdl_con0ljxz8(seq_0_Iysn62v1_con0ljxz8* s_66, seq_0_Iotb7mc_alg6wab0a elem_17){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_6;
  {
    {
      fenced_6 = NIM_FALSE;
      returnLabelX60Qh_611: ;}}
  NI64 L_6 = (*s_66).len_0;
  {
    NI64 X60Qx_2214;
    {
      seq_0_Iysn62v1_con0ljxz8 sX60Qh_612 = (*s_66);
      {
        if  ((!(sX60Qh_612.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_615 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_612.data_0)));
            X60Qx_2214 = X60QxX60Qh_615;}}
        else {
          {
            X60Qx_2214 = IL64(0);}}
        ;
        returnLabelX60Qh_616: ;}}
    if  ((!(X60Qx_2214 < ((NI64)(((NI64)(L_6 * sizeof(seq_0_Iotb7mc_alg6wab0a))) + sizeof(seq_0_Iotb7mc_alg6wab0a)))))) {
      goto X60QL_2213;}
    ;
    {
      NB8 X60Qx_2215;
      {
        {
          NI64 X60QxX60Qh_620;
          {
            seq_0_Iysn62v1_con0ljxz8 sX60Qh_627 = (*s_66);
            {
              if  ((!(sX60Qh_627.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_630 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_627.data_0)));
                  X60QxX60Qh_620 = X60QxX60Qh_630;}}
              else {
                {
                  X60QxX60Qh_620 = IL64(0);}}
              ;
              returnLabelX60Qh_631: ;}}
          NI64 oldCapX60Qh_621 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_620, sizeof(seq_0_Iotb7mc_alg6wab0a)));
          NI64 newCapX60Qh_622 = recalcCap_0_sysvq0asl(oldCapX60Qh_621, IL64(1));
          NI64 memSizeX60Qh_623;
          {
            {
              NI64 X60QconstRefTempX60Qh_634;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_622, sizeof(seq_0_Iotb7mc_alg6wab0a), &X60QconstRefTempX60Qh_634);
              memSizeX60Qh_623 = X60QconstRefTempX60Qh_634;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_636;}
              ;
              XC2QXB4QczX60Qh_635: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_622))) {
                goto XC2QXB4QceX60Qh_637;}
              ;
              XC2QXB4QctX60Qh_636: ;
              {
                memSizeX60Qh_623 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_637: ;
              returnLabelX60Qh_638: ;}}
          void* X60QxX60Qh_624 = realloc_1_sysvq0asl(((void*)((void*)(*s_66).data_0)), memSizeX60Qh_623);
          seq_0_Iotb7mc_alg6wab0a* pX60Qh_625 = ((seq_0_Iotb7mc_alg6wab0a*)X60QxX60Qh_624);
          if  (pX60Qh_625 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_623);
            X60Qx_2215 = NIM_FALSE;}
          else {
            (*s_66).data_0 = pX60Qh_625;
            X60Qx_2215 = NIM_TRUE;}
          ;
          returnLabelX60Qh_626: ;}}
      if  (X60Qx_2215) {
        goto X60QL_2213;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_6);
    {
      {
        if  ((!(elem_17.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_640 = IL64(0);
            XC2QXB4QlxX60Qh_641: ;
            NB8 fencedX60Qh_642;
            {
              {
                fencedX60Qh_642 = NIM_FALSE;
                returnLabelX60Qh_645: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)elem_17.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_642);}}
        ;
        returnLabelX60Qh_643: ;}}}
  goto X60QL_2212;
  X60QL_2213: ;
  {
    (*s_66).data_0[L_6] = elem_17;
    NI64* X60Qdesugar_6 = (&(*s_66).len_0);
    (*X60Qdesugar_6) = ((NI64)((*X60Qdesugar_6) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_6);}
  X60QL_2212: ;}
static inline NI64 pop_0_I2onziw1_nif0bno621(seq_0_Iotb7mc_alg6wab0a* s_65){
  if  ((!(IL64(0) < (*s_65).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I3549552136080872769_dir38pj6l)}
    );}
  ;
  NI64 resultX60Qwres_0;
  {
    {
      NI64 LX60Qh_3183 = ((NI64)((*s_65).len_0 - IL64(1)));
      NI64* X60QxX60Qh_3184;
      {
        {
          X60QxX60Qh_3184 = (&(*(&(*s_65))).data_0[LX60Qh_3183]);
          returnLabelX60Qh_3189: ;}}
      resultX60Qwres_0 = (*X60QxX60Qh_3184);
      (*s_65).len_0 = LX60Qh_3183;
      returnLabelX60Qh_3185: ;}}
  return resultX60Qwres_0;}
static inline X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** getQ_8_I218t15_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1* s_14, NI64 i_7){
  if  ((!(i_7 < (*s_14).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_7))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_14))).data_0[i_7]);
      returnLabelX60Qh_1142: ;}}
  return resultX60Qwres_0;}
static inline openArray_0_Infd36o_bufycwoyy1 toOpenArray_1_Ifpxuyx1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1* s_15){
  openArray_0_Infd36o_bufycwoyy1 result_57;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_187;
  {
    {
      X60Qx_187 = (*s_15).data_0;
      returnLabelX60Qh_1145: ;}}
  result_57 = (openArray_0_Infd36o_bufycwoyy1){
    .a_0 = X60Qx_187, .len_0 = (*s_15).len_0}
  ;
  return result_57;}
static inline NI64 len_6_I2koemx_bufycwoyy1(openArray_0_Infd36o_bufycwoyy1 a_13){
  NI64 result_78;
  result_78 = a_13.len_0;
  return result_78;}
static inline void add_0_Ic8rmeh_dis5o5k5u1(seq_0_Ivxj9fw_bufycwoyy1* s_19, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* elem_3){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_3198: ;}}
  NI64 L_0 = (*s_19).len_0;
  {
    NI64 X60Qx_32;
    {
      seq_0_Ivxj9fw_bufycwoyy1 sX60Qh_3199 = (*s_19);
      {
        if  ((!(sX60Qh_3199.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_3202 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3199.data_0)));
            X60Qx_32 = X60QxX60Qh_3202;}}
        else {
          {
            X60Qx_32 = IL64(0);}}
        ;
        returnLabelX60Qh_3203: ;}}
    if  ((!(X60Qx_32 < ((NI64)(((NI64)(L_0 * sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*))) + sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)))))) {
      goto X60QL_31;}
    ;
    {
      NB8 X60Qx_33;
      {
        {
          NI64 X60QxX60Qh_3207;
          {
            seq_0_Ivxj9fw_bufycwoyy1 sX60Qh_3214 = (*s_19);
            {
              if  ((!(sX60Qh_3214.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_3217 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3214.data_0)));
                  X60QxX60Qh_3207 = X60QxX60Qh_3217;}}
              else {
                {
                  X60QxX60Qh_3207 = IL64(0);}}
              ;
              returnLabelX60Qh_3218: ;}}
          NI64 oldCapX60Qh_3208 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_3207, sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)));
          NI64 newCapX60Qh_3209 = recalcCap_0_sysvq0asl(oldCapX60Qh_3208, IL64(1));
          NI64 memSizeX60Qh_3210;
          {
            {
              NI64 X60QconstRefTempX60Qh_3221;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_3209, sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*), &X60QconstRefTempX60Qh_3221);
              memSizeX60Qh_3210 = X60QconstRefTempX60Qh_3221;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_3223;}
              ;
              XC2QXB4QczX60Qh_3222: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_3209))) {
                goto XC2QXB4QceX60Qh_3224;}
              ;
              XC2QXB4QctX60Qh_3223: ;
              {
                memSizeX60Qh_3210 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_3224: ;
              returnLabelX60Qh_3225: ;}}
          void* X60QxX60Qh_3211 = realloc_1_sysvq0asl(((void*)((void*)(*s_19).data_0)), memSizeX60Qh_3210);
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** pX60Qh_3212 = ((X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1**)X60QxX60Qh_3211);
          if  (pX60Qh_3212 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_3210);
            X60Qx_33 = NIM_FALSE;}
          else {
            (*s_19).data_0 = pX60Qh_3212;
            X60Qx_33 = NIM_TRUE;}
          ;
          returnLabelX60Qh_3213: ;}}
      if  (X60Qx_33) {
        goto X60QL_31;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    {
      {
        if  (elem_3) {
          NB8 X60QxX60Qh_3227 = arcDec_0_sysvq0asl((&(*elem_3).r_00));
          if  (X60QxX60Qh_3227) {
            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*elem_3).d_00));
            deallocFixed_0_sysvq0asl(elem_3);}
          ;}
        ;
        returnLabelX60Qh_3228: ;}}}
  goto X60QL_30;
  X60QL_31: ;
  {
    (*s_19).data_0[L_0] = elem_3;
    NI64* X60Qdesugar_3 = (&(*s_19).len_0);
    (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_30: ;}
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline seq_0_Iotb7mc_alg6wab0a* getQ_8_Iiqbqix1_dra68ls39(seq_0_Iysn62v1_con0ljxz8* s_55, NI64 i_25){
  if  ((!(i_25 < (*s_55).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_25))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  seq_0_Iotb7mc_alg6wab0a* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_55))).data_0[i_25]);
      returnLabelX60Qh_572: ;}}
  return resultX60Qwres_0;}
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13){
  openArray_0_Ij9i6zj_alg6wab0a result_42;
  NI64* X60Qx_193;
  {
    {
      X60Qx_193 = (*s_13).data_0;
      returnLabelX60Qh_1166: ;}}
  result_42 = (openArray_0_Ij9i6zj_alg6wab0a){
    .a_0 = X60Qx_193, .len_0 = (*s_13).len_0}
  ;
  return result_42;}
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25){
  NI64 result_72;
  result_72 = a_25.len_0;
  return result_72;}
static inline void add_0_Irnc3p1_dectcgkg81(seq_0_Iflf8jf1_con0ljxz8* s_32, NB8 elem_8){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_2;
  {
    {
      fenced_2 = NIM_FALSE;
      returnLabelX60Qh_757: ;}}
  NI64 L_2 = (*s_32).len_0;
  {
    NI64 X60Qx_411;
    {
      seq_0_Iflf8jf1_con0ljxz8 sX60Qh_758 = (*s_32);
      {
        if  ((!(sX60Qh_758.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_761 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_758.data_0)));
            X60Qx_411 = X60QxX60Qh_761;}}
        else {
          {
            X60Qx_411 = IL64(0);}}
        ;
        returnLabelX60Qh_762: ;}}
    if  ((!(X60Qx_411 < ((NI64)(((NI64)(L_2 * sizeof(NB8))) + sizeof(NB8)))))) {
      goto X60QL_410;}
    ;
    {
      NB8 X60Qx_412;
      {
        {
          NI64 X60QxX60Qh_766;
          {
            seq_0_Iflf8jf1_con0ljxz8 sX60Qh_773 = (*s_32);
            {
              if  ((!(sX60Qh_773.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_776 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_773.data_0)));
                  X60QxX60Qh_766 = X60QxX60Qh_776;}}
              else {
                {
                  X60QxX60Qh_766 = IL64(0);}}
              ;
              returnLabelX60Qh_777: ;}}
          NI64 oldCapX60Qh_767 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_766, sizeof(NB8)));
          NI64 newCapX60Qh_768 = recalcCap_0_sysvq0asl(oldCapX60Qh_767, IL64(1));
          NI64 memSizeX60Qh_769;
          {
            {
              NI64 X60QconstRefTempX60Qh_780;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_768, sizeof(NB8), &X60QconstRefTempX60Qh_780);
              memSizeX60Qh_769 = X60QconstRefTempX60Qh_780;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_782;}
              ;
              XC2QXB4QczX60Qh_781: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_768))) {
                goto XC2QXB4QceX60Qh_783;}
              ;
              XC2QXB4QctX60Qh_782: ;
              {
                memSizeX60Qh_769 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_783: ;
              returnLabelX60Qh_784: ;}}
          void* X60QxX60Qh_770 = realloc_1_sysvq0asl(((void*)((void*)(*s_32).data_0)), memSizeX60Qh_769);
          NB8* pX60Qh_771 = ((NB8*)X60QxX60Qh_770);
          if  (pX60Qh_771 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_769);
            X60Qx_412 = NIM_FALSE;}
          else {
            (*s_32).data_0 = pX60Qh_771;
            X60Qx_412 = NIM_TRUE;}
          ;
          returnLabelX60Qh_772: ;}}
      if  (X60Qx_412) {
        goto X60QL_410;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_2);}
  goto X60QL_409;
  X60QL_410: ;
  {
    (*s_32).data_0[L_2] = elem_8;
    NI64* X60Qdesugar_2 = (&(*s_32).len_0);
    (*X60Qdesugar_2) = ((NI64)((*X60Qdesugar_2) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_2);}
  X60QL_409: ;}
static inline void putQ_8_Id8qcrh_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_34, NI64 i_121, NB8 elem_4){
  if  ((!(i_121 < (*s_34).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_121))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_34).data_0[i_121] = elem_4;
      returnLabelX60Qh_1530: ;}}}
static inline NB8* getQ_8_Ist65uy_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_33, NI64 i_120){
  if  ((!(i_120 < (*s_33).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_120))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NB8* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_33))).data_0[i_120]);
      returnLabelX60Qh_1526: ;}}
  return resultX60Qwres_0;}
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183){
  NI64 result_21;
  NI64 X60Qx_3;
  if  (x_230 <= y_183) {
    {
      X60Qx_3 = x_230;}}
  else {
    {
      X60Qx_3 = y_183;}}
  ;
  result_21 = X60Qx_3;
  return result_21;}
static inline void eQwasMoved_1_Iclgwvd1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1* s_36){
  (*s_36).len_0 = IL64(0);
  (*s_36).data_0 = NIM_NIL;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_21;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_6, sizeof(NI64), &X60QconstRefTemp_0);
  result_21 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_6))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_21 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_21;}
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_138;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_add_overflow(oldCap_0, addedElements_0, &X60QconstRefTemp_0);
  NI64 requiredLen_0 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    {
      result_138 = ((NI64)IL64(9223372036854775807));}}
  else {
    {
      NI64 X60QconstRefTemp_1;
      LENGC_OVF_ = __builtin_add_overflow(oldCap_0, ((NI64)(((NI64)oldCap_0) >> ((NU64)IL64(1)))), &X60QconstRefTemp_1);
      result_138 = X60QconstRefTemp_1;
      if  (LENGC_OVF_) {
        {
          result_138 = requiredLen_0;}}
      else {
        {
          {
            {
              NI64 resultX60Qh_1046;
              NI64 X60QxX60Qh_1047;
              if  (requiredLen_0 <= result_138) {
                {
                  X60QxX60Qh_1047 = result_138;}}
              else {
                {
                  X60QxX60Qh_1047 = requiredLen_0;}}
              ;
              resultX60Qh_1046 = X60QxX60Qh_1047;
              result_138 = resultX60Qh_1046;
              returnLabelX60Qh_1048: ;}}}}
      ;
      if  ((!(((NI64)IL64(4611686018427387903)) < result_138))) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qcz_3: ;
      if  ((!(requiredLen_0 <= ((NI64)IL64(4611686018427387903))))) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qct_1: ;
      {
        result_138 = ((NI64)IL64(4611686018427387903));}
      XC2QXB4Qce_2: ;}}
  ;
  return result_138;}
static inline NI64 memSizeInBytes_0_Ih4q01h_con0ljxz8(NI64 size_31){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_241;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_31, sizeof(NB8), &X60QconstRefTemp_0);
  result_241 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_31))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_241 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_241;}
