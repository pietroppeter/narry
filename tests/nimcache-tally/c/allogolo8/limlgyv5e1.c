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
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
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
typedef struct FloatInfo_0_limlgyv5e1{
  DType_0_dtyez3dct1 dtype_0;
  NI64 bits_0;
  NF64 eps_0;
  NF64 max_0;
  NF64 min_0;
  NF64 smallestNormal_0;}
FloatInfo_0_limlgyv5e1;
typedef struct Scalar_0_scaaox7jj{
  DType_0_dtyez3dct1 dtype_0;
  NF64 f_0;
  NF64 im_0;
  NI64 i_0;
  NU64 u_0;}
Scalar_0_scaaox7jj;
typedef struct IntInfo_0_limlgyv5e1{
  DType_0_dtyez3dct1 dtype_0;
  NI64 bits_0;
  Scalar_0_scaaox7jj max_0;
  Scalar_0_scaaox7jj min_0;}
IntInfo_0_limlgyv5e1;
typedef struct NamespaceInfo_0_limlgyv5e1{
  }
NamespaceInfo_0_limlgyv5e1;
typedef struct NamespaceCapabilities_0_limlgyv5e1{
  NB8 booleanIndexing_0;
  NB8 dataDependentShapes_0;
  NI64 maxDimensions_0;}
NamespaceCapabilities_0_limlgyv5e1;
typedef struct DefaultDTypes_0_limlgyv5e1{
  DType_0_dtyez3dct1 realFloating_0;
  DType_0_dtyez3dct1 complexFloating_0;
  DType_0_dtyez3dct1 integral_0;
  DType_0_dtyez3dct1 indexing_0;}
DefaultDTypes_0_limlgyv5e1;
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef NU8 Backend_0_dis5o5k5u1;

#define bkCpu_0_dis5o5k5u1 ((NU8)IL64(0))
#define bkTape_0_dis5o5k5u1 ((NU8)IL64(1))
#define bkTally_0_dis5o5k5u1 ((NU8)IL64(2))
typedef struct seq_0_Iyy66dy_limlgyv5e1{
  NI64 len_0;
  Backend_0_dis5o5k5u1* data_0;}
seq_0_Iyy66dy_limlgyv5e1;
typedef struct seq_0_I0u83w21_con0ljxz8{
  NI64 len_0;
  DType_0_dtyez3dct1* data_0;}
seq_0_I0u83w21_con0ljxz8;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct openArray_0_Io5vg5v1_con0ljxz8{
  DType_0_dtyez3dct1* a_0;
  NI64 len_0;}
openArray_0_Io5vg5v1_con0ljxz8;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  FloatInfo_0_limlgyv5e1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8;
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
typedef struct TapeArray_0_tap0nnptj1{
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* place_0;}
TapeArray_0_tap0nnptj1;
typedef struct TallyArray_0_talxns6pf1{
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* inner_0;
  NI64 asked_0;}
TallyArray_0_talxns6pf1;
typedef struct Array_Obj_0_dis5o5k5u1{
  Backend_0_dis5o5k5u1 bk_0;
  union {
    struct {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* cpu_0;}
    ;
    struct {
      TapeArray_0_tap0nnptj1 tape_0;}
    ;
    struct {
      TallyArray_0_talxns6pf1 tally_0;}
    ;}
  ;}
Array_Obj_0_dis5o5k5u1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  NI r_00;
  Array_Obj_0_dis5o5k5u1 d_00;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  IntInfo_0_limlgyv5e1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1{
  ErrorCode_0_sysvq0asl fld_0;
  DType_0_dtyez3dct1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_I0u83w21_con0ljxz8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct X60Qt_0_IAarraySstringX2e0X2esysvq0aslS1_limlgyv5e1{
  string_0_sysvq0asl a[IL64(1)];}
X60Qt_0_IAarraySstringX2e0X2esysvq0aslS1_limlgyv5e1;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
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
typedef struct seq_0_Iztfini_tap0nnptj1{
  NI64 len_0;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** data_0;}
seq_0_Iztfini_tap0nnptj1;
typedef struct seq_0_I59hxbx_tap0nnptj1{
  NI64 len_0;
  Reading_0_tap0nnptj1* data_0;}
seq_0_I59hxbx_tap0nnptj1;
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
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1{
  NI r_00;
  Place_Obj_0_tap0nnptj1 d_00;}
X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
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
typedef NU8 StepKind_0_tap0nnptj1;

#define skHeld_0_tap0nnptj1 ((NU8)IL64(0))
#define skUnary_0_tap0nnptj1 ((NU8)IL64(1))
#define skBinary_0_tap0nnptj1 ((NU8)IL64(2))
#define skCast_0_tap0nnptj1 ((NU8)IL64(3))
#define skCall_0_tap0nnptj1 ((NU8)IL64(4))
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
typedef NU8 ReduceOp_0_opsouyxpu;

#define rSum_0_opsouyxpu ((NU8)IL64(0))
#define rProd_0_opsouyxpu ((NU8)IL64(1))
#define rMax_0_opsouyxpu ((NU8)IL64(2))
#define rMin_0_opsouyxpu ((NU8)IL64(3))
#define rAny_0_opsouyxpu ((NU8)IL64(4))
#define rAll_0_opsouyxpu ((NU8)IL64(5))
#define rArgmax_0_opsouyxpu ((NU8)IL64(6))
#define rArgmin_0_opsouyxpu ((NU8)IL64(7))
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
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1{
  NI r_00;
  Step_Obj_0_tap0nnptj1 d_00;}
X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1{
  Call_0_tap0nnptj1 call_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;}
Reading_0_tap0nnptj1;
static inline DType_0_dtyez3dct1* getQ_11_I6o965cX60Qbody_0_limlgyv5e1(openArray_0_Io5vg5v1_con0ljxz8 xX60Qb_9, NI64 idxX60Qb_3);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_limlgyv5e1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 dest_0);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern NB8 isInteger_0_dtyez3dct1(DType_0_dtyez3dct1 d_3);
extern NI64 bits_0_dtyez3dct1(DType_0_dtyez3dct1 d_2);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
extern NB8 canCast_0_dtyez3dct1(DType_0_dtyez3dct1 source_0, DType_0_dtyez3dct1 to_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_dtyez3dct1(DType_0_dtyez3dct1 a_1, DType_0_dtyez3dct1 b_1);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_1_dtyez3dct1(openArray_0_Io5vg5v1_con0ljxz8 dtypes_1);
extern void dealloc_1_sysvq0asl(void* p_28);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern DType_0_dtyez3dct1 complexDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_8);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
extern NB8 resize_0_Izfrwrk1_con0ljxz8(seq_0_I0u83w21_con0ljxz8* dest_12, NI64 addedElements_12);
static inline void add_0_Incitg5_con0ljxz8(seq_0_I0u83w21_con0ljxz8* s_60, DType_0_dtyez3dct1 elem_16);
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_1_I25wsd_con0ljxz8(seq_0_I0u83w21_con0ljxz8* s_62);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 isdtype_1_funtz6gny(DType_0_dtyez3dct1 dtype_37, openArray_0_Ig73pnk_alg6wab0a kinds_0);
extern void eQdestroy_1_Iiy3zyh_con0ljxz8(seq_0_I0u83w21_con0ljxz8 s_162);
static inline NI64 len_6_Ianlwwu_con0ljxz8(openArray_0_Io5vg5v1_con0ljxz8 a_67);
static inline void eQwasMoved_1_Ipo3xl6_con0ljxz8(seq_0_I0u83w21_con0ljxz8* s_163);
LongString_0_sysvq0asl const strlit_0_I14074933130471384866_limlgyv5e1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "finfo of "}
;
LongString_0_sysvq0asl const strlit_0_I5538145072186535036_limlgyv5e1 = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": it is for floats, and iinfo for integers"}
;
LongString_0_sysvq0asl const strlit_0_I12714627411875504219_limlgyv5e1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "iinfo of "}
;
LongString_0_sysvq0asl const strlit_0_I9034548903047072783_limlgyv5e1 = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": it is for integers, and finfo for floats"}
;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 finfo_0_limlgyv5e1(DType_0_dtyez3dct1 dtype_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 result_0;
  result_0.fld_0 = IL64(0);
  result_0.fld_1 = (FloatInfo_0_limlgyv5e1){
    .dtype_0 = IL64(10), .bits_0 = IL64(64), .eps_0 = 2.220446049250313e-16, .max_0 = 1.7976931348623157e+308, .min_0 = -1.7976931348623157e+308, .smallestNormal_0 = 2.2250738585072014e-308}
  ;
  if  (dtype_0 == IL64(9)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(dtype_0 == IL64(11)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_0.fld_1 = (FloatInfo_0_limlgyv5e1){
      .dtype_0 = IL64(9), .bits_0 = IL64(32), .eps_0 = 0.00000011920928955078125, .max_0 = 3.4028234663852886e+38, .min_0 = -3.4028234663852886e+38, .smallestNormal_0 = 1.1754943508222875e-38}
    ;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  (dtype_0 == IL64(10)) {
      goto XC2QXB4Qce_6;}
    ;
    XC2QXB4Qcz_7: ;
    if  (dtype_0 == IL64(12)) {
      goto XC2QXB4Qce_6;}
    ;
    XC2QXB4Qct_5: ;
    {
      string_0_sysvq0asl X60Qdc_1 = name_0_dtyez3dct1(dtype_0);
      NI64 X60Qx_0 = len_4_sysvq0asl(X60Qdc_1);
      string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_0 + IL64(51))));
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 8007522623194490622ull, .more_0 = (&strlit_0_I14074933130471384866_limlgyv5e1)}
      );
      add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 8316213871268346622ull, .more_0 = (&strlit_0_I5538145072186535036_limlgyv5e1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
      if  (X60QcanRaise_0) {
        result_0.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        exc_0_sysvq0asl = X60QexitExc_0;
        return result_0;}
      ;
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}
    XC2QXB4Qce_6: ;}
  XC2QXB4Qce_2: ;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 finfo_1_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 result_1;
  result_1.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_1 = dtype_0_bachjlq201(x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60QcanRaise_0 = finfo_0_limlgyv5e1(X60Qx_1);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    return result_1;}
  ;
  result_1.fld_1 = X60QcanRaise_0.fld_1;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 iinfo_0_limlgyv5e1(DType_0_dtyez3dct1 dtype_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 result_2;
  result_2.fld_0 = IL64(0);
  NB8 X60Qx_2 = isInteger_0_dtyez3dct1(dtype_1);
  if  ((!X60Qx_2)) {
    {
      string_0_sysvq0asl X60Qdc_3 = name_0_dtyez3dct1(dtype_1);
      NI64 X60Qx_3 = len_4_sysvq0asl(X60Qdc_3);
      string_0_sysvq0asl X60Qdc_4 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_3 + IL64(51))));
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 8007522623194491390ull, .more_0 = (&strlit_0_I12714627411875504219_limlgyv5e1)}
      );
      add_2_sysvq0asl((&X60Qdc_4), X60Qdc_3);
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 8316213871268346622ull, .more_0 = (&strlit_0_I9034548903047072783_limlgyv5e1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_4);
      if  (X60QcanRaise_0) {
        result_2.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_4);
        nimStrDestroy(X60Qdc_3);
        exc_0_sysvq0asl = X60QexitExc_1;
        return result_2;}
      ;
      nimStrDestroy(X60Qdc_4);
      nimStrDestroy(X60Qdc_3);}}
  ;
  NI64 n_0 = bits_0_dtyez3dct1(dtype_1);
  Scalar_0_scaaox7jj lo_0 = (Scalar_0_scaaox7jj){
    .dtype_0 = dtype_1, .f_0 = 0.0, .im_0 = 0.0, .i_0 = ((NI64)IL64(0)), .u_0 = ((NU64)0ull)}
  ;
  Scalar_0_scaaox7jj hi_0 = lo_0;
  DKind_0_dtyez3dct1 X60Qx_4 = kind_0_dtyez3dct1(dtype_1);
  if  (X60Qx_4 == IL64(1)) {
    {
      NI64 X60Qx_5;
      if  (n_0 == IL64(64)) {
        {
          X60Qx_5 = ((NI64)IL64(9223372036854775807));}}
      else {
        {
          X60Qx_5 = ((NI64)(((NI64)(((NI64)IL64(1)) << ((NI64)(n_0 - IL64(1))))) - ((NI64)IL64(1))));}}
      ;
      hi_0.i_0 = X60Qx_5;
      lo_0.i_0 = ((NI64)(((NI64)- hi_0.i_0) - ((NI64)IL64(1))));}}
  else {
    {
      NU64 X60Qx_6;
      if  (n_0 == IL64(64)) {
        {
          X60Qx_6 = ((NU64)18446744073709551615ull);}}
      else {
        {
          X60Qx_6 = ((NU64)(((NU64)(((NU64)1ull) << n_0)) - ((NU64)1ull)));}}
      ;
      hi_0.u_0 = X60Qx_6;}}
  ;
  result_2.fld_1 = (IntInfo_0_limlgyv5e1){
    .dtype_0 = dtype_1, .bits_0 = n_0, .max_0 = hi_0, .min_0 = lo_0}
  ;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 iinfo_1_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 result_3;
  result_3.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_7 = dtype_0_bachjlq201(x_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60QcanRaise_0 = iinfo_0_limlgyv5e1(X60Qx_7);
  if  (X60QcanRaise_0.fld_0) {
    result_3.fld_0 = X60QcanRaise_0.fld_0;
    return result_3;}
  ;
  result_3.fld_1 = X60QcanRaise_0.fld_1;
  return result_3;}
NB8 canCast_0_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* source_0, DType_0_dtyez3dct1 to_0){
  NB8 result_6;
  DType_0_dtyez3dct1 X60Qx_17 = dtype_0_bachjlq201(source_0);
  result_6 = canCast_0_dtyez3dct1(X60Qx_17, to_0);
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 result_7;
  result_7.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_18 = dtype_0_bachjlq201(a_0);
  DType_0_dtyez3dct1 X60Qx_19 = dtype_0_bachjlq201(b_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_20 = resultType_0_dtyez3dct1(X60Qx_18, X60Qx_19);
  if  (X60Qx_20.fld_0) {
    result_7.fld_0 = X60Qx_20.fld_0;
    return result_7;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_21 = backend_1_bachjlq201(a_0);
  DType_0_dtyez3dct1 X60Qxc_0 = fitted_0_defnmf4di(X60Qx_20.fld_1, X60Qx_21);
  result_7.fld_1 = X60Qxc_0;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_1_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1, DType_0_dtyez3dct1 b_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 result_8;
  result_8.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_22 = dtype_0_bachjlq201(a_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_23 = resultType_0_dtyez3dct1(X60Qx_22, b_1);
  if  (X60Qx_23.fld_0) {
    result_8.fld_0 = X60Qx_23.fld_0;
    return result_8;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_24 = backend_1_bachjlq201(a_1);
  DType_0_dtyez3dct1 X60Qxc_1 = fitted_0_defnmf4di(X60Qx_23.fld_1, X60Qx_24);
  result_8.fld_1 = X60Qxc_1;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_2_limlgyv5e1(DType_0_dtyez3dct1 a_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 result_9;
  result_9.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_25 = dtype_0_bachjlq201(b_2);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_26 = resultType_0_dtyez3dct1(a_2, X60Qx_25);
  if  (X60Qx_26.fld_0) {
    result_9.fld_0 = X60Qx_26.fld_0;
    return result_9;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_27 = backend_1_bachjlq201(b_2);
  DType_0_dtyez3dct1 X60Qxc_2 = fitted_0_defnmf4di(X60Qx_26.fld_1, X60Qx_27);
  result_9.fld_1 = X60Qxc_2;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_3_limlgyv5e1(openArray_0_Ilo3aqy1_ans73xenm arrays_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 result_10;
  result_10.fld_0 = IL64(0);
  seq_0_I0u83w21_con0ljxz8 dtypes_0;
  {
    {
      dtypes_0 = (seq_0_I0u83w21_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_12: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = arrays_0.len_0;
        returnLabelX60Qh_22: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_2;
          {
            {
              X60Qii_2 = (&arrays_0.a_0[X60Qii_0]);
              returnLabelX60Qh_26: ;}}
          {
            DType_0_dtyez3dct1 X60Qii_4 = dtype_0_bachjlq201((*X60Qii_2));
            {
              {
                NB8 fencedX60Qh_29;
                {
                  {
                    fencedX60Qh_29 = NIM_FALSE;
                    returnLabelX60Qh_38: ;}}
                NI64 LX60Qh_30 = (*(&dtypes_0)).len_0;
                {
                  NI64 X60QxX60Qh_31;
                  {
                    seq_0_I0u83w21_con0ljxz8 sX60Qh_39 = (*(&dtypes_0));
                    {
                      if  ((!(sX60Qh_39.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_42 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_39.data_0)));
                          X60QxX60Qh_31 = X60QxX60Qh_42;}}
                      else {
                        {
                          X60QxX60Qh_31 = IL64(0);}}
                      ;
                      returnLabelX60Qh_43: ;}}
                  if  ((!(X60QxX60Qh_31 < ((NI64)(((NI64)(LX60Qh_30 * sizeof(DType_0_dtyez3dct1))) + sizeof(DType_0_dtyez3dct1)))))) {
                    goto X60QLX60Qh_33;}
                  ;
                  {
                    NB8 X60QxX60Qh_32;
                    {
                      {
                        NI64 X60QxX60Qh_47;
                        {
                          seq_0_I0u83w21_con0ljxz8 sX60Qh_54 = (*(&dtypes_0));
                          {
                            if  ((!(sX60Qh_54.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_57 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_54.data_0)));
                                X60QxX60Qh_47 = X60QxX60Qh_57;}}
                            else {
                              {
                                X60QxX60Qh_47 = IL64(0);}}
                            ;
                            returnLabelX60Qh_58: ;}}
                        NI64 oldCapX60Qh_48 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_47, sizeof(DType_0_dtyez3dct1)));
                        NI64 newCapX60Qh_49 = recalcCap_0_sysvq0asl(oldCapX60Qh_48, IL64(1));
                        NI64 memSizeX60Qh_50;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_61;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_49, sizeof(DType_0_dtyez3dct1), &X60QconstRefTempX60Qh_61);
                            memSizeX60Qh_50 = X60QconstRefTempX60Qh_61;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_63;}
                            ;
                            XC2QXB4QczX60Qh_62: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_49))) {
                              goto XC2QXB4QceX60Qh_64;}
                            ;
                            XC2QXB4QctX60Qh_63: ;
                            {
                              memSizeX60Qh_50 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_64: ;
                            returnLabelX60Qh_65: ;}}
                        void* X60QxX60Qh_51 = realloc_1_sysvq0asl(((void*)((void*)(*(&dtypes_0)).data_0)), memSizeX60Qh_50);
                        DType_0_dtyez3dct1* pX60Qh_52 = ((DType_0_dtyez3dct1*)X60QxX60Qh_51);
                        if  (pX60Qh_52 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_50);
                          X60QxX60Qh_32 = NIM_FALSE;}
                        else {
                          (*(&dtypes_0)).data_0 = pX60Qh_52;
                          X60QxX60Qh_32 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_53: ;}}
                    if  (X60QxX60Qh_32) {
                      goto X60QLX60Qh_33;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_29);}
                goto X60QLX60Qh_35;
                X60QLX60Qh_33: ;
                {
                  (*(&dtypes_0)).data_0[LX60Qh_30] = X60Qii_4;
                  NI64* X60QdesugarX60Qh_34 = (&(*(&dtypes_0)).len_0);
                  (*X60QdesugarX60Qh_34) = ((NI64)((*X60QdesugarX60Qh_34) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_29);}
                X60QLX60Qh_35: ;
                returnLabelX60Qh_36: ;}}}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = arrays_0.len_0;
            returnLabelX60Qh_68: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  openArray_0_Io5vg5v1_con0ljxz8 X60Qx_29;
  {
    {
      DType_0_dtyez3dct1* X60QxX60Qh_71;
      {
        {
          X60QxX60Qh_71 = (*(&dtypes_0)).data_0;
          returnLabelX60Qh_75: ;}}
      X60Qx_29 = (openArray_0_Io5vg5v1_con0ljxz8){
        .a_0 = X60QxX60Qh_71, .len_0 = (*(&dtypes_0)).len_0}
      ;
      returnLabelX60Qh_72: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60QcanRaise_0 = resultType_1_dtyez3dct1(X60Qx_29);
  if  (X60QcanRaise_0.fld_0) {
    result_10.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  ((!(dtypes_0.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_77 = IL64(0);
            XC2QXB4QlxX60Qh_78: ;
            NB8 fencedX60Qh_79;
            {
              {
                fencedX60Qh_79 = NIM_FALSE;
                returnLabelX60Qh_82: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)dtypes_0.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_79);}}
        ;
        returnLabelX60Qh_80: ;}}
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_10;}
  ;
  result_10.fld_1 = X60QcanRaise_0.fld_1;
  NI64 X60Qx_30;
  {
    {
      X60Qx_30 = arrays_0.len_0;
      returnLabelX60Qh_85: ;}}
  if  (IL64(0) < X60Qx_30) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_31;
      {
        {
          X60Qx_31 = (&arrays_0.a_0[IL64(0)]);
          returnLabelX60Qh_89: ;}}
      Backend_0_dis5o5k5u1 X60Qx_32 = backend_1_bachjlq201((*X60Qx_31));
      DType_0_dtyez3dct1 X60Qxc_3 = fitted_0_defnmf4di(result_10.fld_1, X60Qx_32);
      result_10.fld_1 = X60Qxc_3;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      if  ((!(dtypes_0.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_91 = IL64(0);
          XC2QXB4QlxX60Qh_92: ;
          NB8 fencedX60Qh_93;
          {
            {
              fencedX60Qh_93 = NIM_FALSE;
              returnLabelX60Qh_96: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)dtypes_0.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_93);}}
      ;
      returnLabelX60Qh_94: ;}}
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_10;}
DType_0_dtyez3dct1 resultType_4_limlgyv5e1(DType_0_dtyez3dct1 a_3, NF64 number_0){
  DType_0_dtyez3dct1 result_13;
  DType_0_dtyez3dct1 X60Qx_33;
  {
    DKind_0_dtyez3dct1 X60Qx_37 = kind_0_dtyez3dct1(a_3);
    if  (X60Qx_37 == IL64(3)) {
      {
        goto X60QL_36;}}
    ;
    {
      DKind_0_dtyez3dct1 X60Qx_38 = kind_0_dtyez3dct1(a_3);
      if  ((!(X60Qx_38 == IL64(4)))) {
        {
          goto X60QL_35;}}
      ;}
    X60QL_36: ;
    X60Qx_33 = a_3;}
  goto X60QL_34;
  X60QL_35: ;
  {
    X60Qx_33 = IL64(10);}
  X60QL_34: ;
  result_13 = X60Qx_33;
  return result_13;}
DType_0_dtyez3dct1 resultType_5_limlgyv5e1(DType_0_dtyez3dct1 a_4, Complex_0_Ilfacl51_ask5c81m5 number_1){
  DType_0_dtyez3dct1 result_14;
  DType_0_dtyez3dct1 X60Qx_39;
  NB8 X60Qx_40 = isComplex_0_dtyez3dct1(a_4);
  if  (X60Qx_40) {
    {
      X60Qx_39 = a_4;}}
  else {
    {
      DType_0_dtyez3dct1 X60Qx_41 = complexDType_0_dtyez3dct1(a_4);
      X60Qx_39 = X60Qx_41;}}
  ;
  result_14 = X60Qx_39;
  return result_14;}
DType_0_dtyez3dct1 resultType_6_limlgyv5e1(DType_0_dtyez3dct1 a_5, NI64 number_2){
  DType_0_dtyez3dct1 result_15;
  DType_0_dtyez3dct1 X60Qx_42;
  if  (a_5 == IL64(0)) {
    {
      X60Qx_42 = IL64(4);}}
  else {
    {
      X60Qx_42 = a_5;}}
  ;
  result_15 = X60Qx_42;
  return result_15;}
DType_0_dtyez3dct1 resultType_7_limlgyv5e1(DType_0_dtyez3dct1 a_6, NB8 number_3){
  DType_0_dtyez3dct1 result_16;
  result_16 = a_6;
  return result_16;}
DType_0_dtyez3dct1 resultType_8_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_7, NF64 number_4){
  DType_0_dtyez3dct1 result_17;
  DType_0_dtyez3dct1 X60Qx_43 = dtype_0_bachjlq201(a_7);
  DType_0_dtyez3dct1 X60Qx_44;
  {
    {
      {
        DKind_0_dtyez3dct1 X60QxX60Qh_101 = kind_0_dtyez3dct1(X60Qx_43);
        if  (X60QxX60Qh_101 == IL64(3)) {
          {
            goto X60QLX60Qh_103;}}
        ;
        {
          DKind_0_dtyez3dct1 X60QxX60Qh_102 = kind_0_dtyez3dct1(X60Qx_43);
          if  ((!(X60QxX60Qh_102 == IL64(4)))) {
            {
              goto X60QLX60Qh_104;}}
          ;}
        X60QLX60Qh_103: ;
        X60Qx_44 = X60Qx_43;}
      goto X60QLX60Qh_105;
      X60QLX60Qh_104: ;
      {
        X60Qx_44 = IL64(10);}
      X60QLX60Qh_105: ;
      returnLabelX60Qh_106: ;}}
  Backend_0_dis5o5k5u1 X60Qx_45 = backend_1_bachjlq201(a_7);
  result_17 = fitted_0_defnmf4di(X60Qx_44, X60Qx_45);
  return result_17;}
DType_0_dtyez3dct1 resultType_9_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_8, Complex_0_Ilfacl51_ask5c81m5 number_5){
  DType_0_dtyez3dct1 result_18;
  DType_0_dtyez3dct1 X60Qx_46 = dtype_0_bachjlq201(a_8);
  DType_0_dtyez3dct1 X60Qx_47;
  {
    {
      NB8 X60QxX60Qh_111 = isComplex_0_dtyez3dct1(X60Qx_46);
      if  (X60QxX60Qh_111) {
        {
          X60Qx_47 = X60Qx_46;}}
      else {
        {
          DType_0_dtyez3dct1 X60QxX60Qh_112 = complexDType_0_dtyez3dct1(X60Qx_46);
          X60Qx_47 = X60QxX60Qh_112;}}
      ;
      returnLabelX60Qh_113: ;}}
  Backend_0_dis5o5k5u1 X60Qx_48 = backend_1_bachjlq201(a_8);
  result_18 = fitted_0_defnmf4di(X60Qx_47, X60Qx_48);
  return result_18;}
DType_0_dtyez3dct1 resultType_10_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_9, NI64 number_6){
  DType_0_dtyez3dct1 result_19;
  DType_0_dtyez3dct1 X60Qx_49 = dtype_0_bachjlq201(a_9);
  DType_0_dtyez3dct1 X60Qx_50;
  {
    {
      if  (X60Qx_49 == IL64(0)) {
        {
          X60Qx_50 = IL64(4);}}
      else {
        {
          X60Qx_50 = X60Qx_49;}}
      ;
      returnLabelX60Qh_118: ;}}
  Backend_0_dis5o5k5u1 X60Qx_51 = backend_1_bachjlq201(a_9);
  result_19 = fitted_0_defnmf4di(X60Qx_50, X60Qx_51);
  return result_19;}
DType_0_dtyez3dct1 resultType_11_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, NB8 number_7){
  DType_0_dtyez3dct1 result_20;
  result_20 = dtype_0_bachjlq201(a_10);
  return result_20;}
NamespaceInfo_0_limlgyv5e1 arrayNamespaceInfo_0_limlgyv5e1(void){
  NamespaceInfo_0_limlgyv5e1 result_21;
  result_21 = (NamespaceInfo_0_limlgyv5e1){
    }
  ;
  return result_21;}
NamespaceCapabilities_0_limlgyv5e1 capabilities_0_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_2){
  NamespaceCapabilities_0_limlgyv5e1 result_22;
  result_22 = (NamespaceCapabilities_0_limlgyv5e1){
    .booleanIndexing_0 = NIM_TRUE, .dataDependentShapes_0 = NIM_TRUE, .maxDimensions_0 = IL64(-1)}
  ;
  return result_22;}
Backend_0_dis5o5k5u1 defaultDevice_0_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_3){
  Backend_0_dis5o5k5u1 result_23;
  result_23 = IL64(0);
  return result_23;}
seq_0_Iyy66dy_limlgyv5e1 devices_0_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iyy66dy_limlgyv5e1 result_24;
  {
    {
      (*(&result_24)).len_0 = IL64(0);
      (*(&result_24)).data_0 = NIM_NIL;
      returnLabelX60Qh_120: ;}}
  {
    {
      result_24 = (seq_0_Iyy66dy_limlgyv5e1){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_126: ;}}
  {
    Backend_0_dis5o5k5u1 X60Qii_5 = IL64(0);
    {
      {
        {
          NB8 fencedX60Qh_136;
          {
            {
              fencedX60Qh_136 = NIM_FALSE;
              returnLabelX60Qh_145: ;}}
          NI64 LX60Qh_137 = (*(&result_24)).len_0;
          {
            NI64 X60QxX60Qh_138;
            {
              seq_0_Iyy66dy_limlgyv5e1 sX60Qh_146 = (*(&result_24));
              {
                if  ((!(sX60Qh_146.data_0 == NIM_NIL))) {
                  {
                    NI64 X60QxX60Qh_149 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_146.data_0)));
                    X60QxX60Qh_138 = X60QxX60Qh_149;}}
                else {
                  {
                    X60QxX60Qh_138 = IL64(0);}}
                ;
                returnLabelX60Qh_150: ;}}
            if  ((!(X60QxX60Qh_138 < ((NI64)(((NI64)(LX60Qh_137 * sizeof(Backend_0_dis5o5k5u1))) + sizeof(Backend_0_dis5o5k5u1)))))) {
              goto X60QLX60Qh_140;}
            ;
            {
              NB8 X60QxX60Qh_139;
              {
                {
                  NI64 X60QxX60Qh_154;
                  {
                    seq_0_Iyy66dy_limlgyv5e1 sX60Qh_161 = (*(&result_24));
                    {
                      if  ((!(sX60Qh_161.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_164 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_161.data_0)));
                          X60QxX60Qh_154 = X60QxX60Qh_164;}}
                      else {
                        {
                          X60QxX60Qh_154 = IL64(0);}}
                      ;
                      returnLabelX60Qh_165: ;}}
                  NI64 oldCapX60Qh_155 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_154, sizeof(Backend_0_dis5o5k5u1)));
                  NI64 newCapX60Qh_156 = recalcCap_0_sysvq0asl(oldCapX60Qh_155, IL64(1));
                  NI64 memSizeX60Qh_157;
                  {
                    {
                      NI64 X60QconstRefTempX60Qh_168;
                      LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_156, sizeof(Backend_0_dis5o5k5u1), &X60QconstRefTempX60Qh_168);
                      memSizeX60Qh_157 = X60QconstRefTempX60Qh_168;
                      if  (LENGC_OVF_) {
                        goto XC2QXB4QctX60Qh_170;}
                      ;
                      XC2QXB4QczX60Qh_169: ;
                      if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_156))) {
                        goto XC2QXB4QceX60Qh_171;}
                      ;
                      XC2QXB4QctX60Qh_170: ;
                      {
                        memSizeX60Qh_157 = ((NI64)IL64(9223372036854775807));}
                      XC2QXB4QceX60Qh_171: ;
                      returnLabelX60Qh_172: ;}}
                  void* X60QxX60Qh_158 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_24)).data_0)), memSizeX60Qh_157);
                  Backend_0_dis5o5k5u1* pX60Qh_159 = ((Backend_0_dis5o5k5u1*)X60QxX60Qh_158);
                  if  (pX60Qh_159 == NIM_NIL) {
                    oomHandler_0_sysvq0asl(memSizeX60Qh_157);
                    X60QxX60Qh_139 = NIM_FALSE;}
                  else {
                    (*(&result_24)).data_0 = pX60Qh_159;
                    X60QxX60Qh_139 = NIM_TRUE;}
                  ;
                  returnLabelX60Qh_160: ;}}
              if  (X60QxX60Qh_139) {
                goto X60QLX60Qh_140;}
              ;}
            seqFenceExit_0_sysvq0asl(fencedX60Qh_136);}
          goto X60QLX60Qh_142;
          X60QLX60Qh_140: ;
          {
            (*(&result_24)).data_0[LX60Qh_137] = X60Qii_5;
            NI64* X60QdesugarX60Qh_141 = (&(*(&result_24)).len_0);
            (*X60QdesugarX60Qh_141) = ((NI64)((*X60QdesugarX60Qh_141) + IL64(1)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_136);}
          X60QLX60Qh_142: ;
          returnLabelX60Qh_143: ;}}}
    if  (X60Qii_5 == IL64(2)) {
      {
        goto X60Qii_6;}}
    ;
    while  (NIM_TRUE) {
      X60Qii_5 = ((Backend_0_dis5o5k5u1)(X60Qii_5 + ((Backend_0_dis5o5k5u1)IL64(1))));
      {
        {
          {
            NB8 fencedX60Qh_175;
            {
              {
                fencedX60Qh_175 = NIM_FALSE;
                returnLabelX60Qh_184: ;}}
            NI64 LX60Qh_176 = (*(&result_24)).len_0;
            {
              NI64 X60QxX60Qh_177;
              {
                seq_0_Iyy66dy_limlgyv5e1 sX60Qh_185 = (*(&result_24));
                {
                  if  ((!(sX60Qh_185.data_0 == NIM_NIL))) {
                    {
                      NI64 X60QxX60Qh_188 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_185.data_0)));
                      X60QxX60Qh_177 = X60QxX60Qh_188;}}
                  else {
                    {
                      X60QxX60Qh_177 = IL64(0);}}
                  ;
                  returnLabelX60Qh_189: ;}}
              if  ((!(X60QxX60Qh_177 < ((NI64)(((NI64)(LX60Qh_176 * sizeof(Backend_0_dis5o5k5u1))) + sizeof(Backend_0_dis5o5k5u1)))))) {
                goto X60QLX60Qh_179;}
              ;
              {
                NB8 X60QxX60Qh_178;
                {
                  {
                    NI64 X60QxX60Qh_193;
                    {
                      seq_0_Iyy66dy_limlgyv5e1 sX60Qh_200 = (*(&result_24));
                      {
                        if  ((!(sX60Qh_200.data_0 == NIM_NIL))) {
                          {
                            NI64 X60QxX60Qh_203 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_200.data_0)));
                            X60QxX60Qh_193 = X60QxX60Qh_203;}}
                        else {
                          {
                            X60QxX60Qh_193 = IL64(0);}}
                        ;
                        returnLabelX60Qh_204: ;}}
                    NI64 oldCapX60Qh_194 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_193, sizeof(Backend_0_dis5o5k5u1)));
                    NI64 newCapX60Qh_195 = recalcCap_0_sysvq0asl(oldCapX60Qh_194, IL64(1));
                    NI64 memSizeX60Qh_196;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_207;
                        LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_195, sizeof(Backend_0_dis5o5k5u1), &X60QconstRefTempX60Qh_207);
                        memSizeX60Qh_196 = X60QconstRefTempX60Qh_207;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_209;}
                        ;
                        XC2QXB4QczX60Qh_208: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_195))) {
                          goto XC2QXB4QceX60Qh_210;}
                        ;
                        XC2QXB4QctX60Qh_209: ;
                        {
                          memSizeX60Qh_196 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_210: ;
                        returnLabelX60Qh_211: ;}}
                    void* X60QxX60Qh_197 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_24)).data_0)), memSizeX60Qh_196);
                    Backend_0_dis5o5k5u1* pX60Qh_198 = ((Backend_0_dis5o5k5u1*)X60QxX60Qh_197);
                    if  (pX60Qh_198 == NIM_NIL) {
                      oomHandler_0_sysvq0asl(memSizeX60Qh_196);
                      X60QxX60Qh_178 = NIM_FALSE;}
                    else {
                      (*(&result_24)).data_0 = pX60Qh_198;
                      X60QxX60Qh_178 = NIM_TRUE;}
                    ;
                    returnLabelX60Qh_199: ;}}
                if  (X60QxX60Qh_178) {
                  goto X60QLX60Qh_179;}
                ;}
              seqFenceExit_0_sysvq0asl(fencedX60Qh_175);}
            goto X60QLX60Qh_181;
            X60QLX60Qh_179: ;
            {
              (*(&result_24)).data_0[LX60Qh_176] = X60Qii_5;
              NI64* X60QdesugarX60Qh_180 = (&(*(&result_24)).len_0);
              (*X60QdesugarX60Qh_180) = ((NI64)((*X60QdesugarX60Qh_180) + IL64(1)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_175);}
            X60QLX60Qh_181: ;
            returnLabelX60Qh_182: ;}}}
      if (!((!(X60Qii_5 == IL64(2))))) break;}
    X60Qii_6: ;}
  XC2QXB4Qlx_1: ;
  return result_24;}
DefaultDTypes_0_limlgyv5e1 defaultDtypes_0_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_5, Backend_0_dis5o5k5u1 device_0){
  DefaultDTypes_0_limlgyv5e1 result_25;
  DType_0_dtyez3dct1 X60Qx_52 = fitted_0_defnmf4di(IL64(10), device_0);
  DType_0_dtyez3dct1 X60Qx_53 = fitted_0_defnmf4di(IL64(12), device_0);
  DType_0_dtyez3dct1 X60Qx_54 = fitted_0_defnmf4di(IL64(4), device_0);
  DType_0_dtyez3dct1 X60Qx_55 = fitted_0_defnmf4di(IL64(4), device_0);
  result_25 = (DefaultDTypes_0_limlgyv5e1){
    .realFloating_0 = X60Qx_52, .complexFloating_0 = X60Qx_53, .integral_0 = X60Qx_54, .indexing_0 = X60Qx_55}
  ;
  return result_25;}
seq_0_I0u83w21_con0ljxz8 dtypes_1_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_6, Backend_0_dis5o5k5u1 device_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I0u83w21_con0ljxz8 result_26;
  {
    {
      (*(&result_26)).len_0 = IL64(0);
      (*(&result_26)).data_0 = NIM_NIL;
      returnLabelX60Qh_213: ;}}
  {
    {
      result_26 = (seq_0_I0u83w21_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_219: ;}}
  {
    DType_0_dtyez3dct1 X60Qii_7 = IL64(0);
    {
      NB8 X60Qii_9 = held_0_defnmf4di(X60Qii_7, device_1);
      if  (X60Qii_9) {
        {
          {
            {
              NB8 fencedX60Qh_229;
              {
                {
                  fencedX60Qh_229 = NIM_FALSE;
                  returnLabelX60Qh_238: ;}}
              NI64 LX60Qh_230 = (*(&result_26)).len_0;
              {
                NI64 X60QxX60Qh_231;
                {
                  seq_0_I0u83w21_con0ljxz8 sX60Qh_239 = (*(&result_26));
                  {
                    if  ((!(sX60Qh_239.data_0 == NIM_NIL))) {
                      {
                        NI64 X60QxX60Qh_242 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_239.data_0)));
                        X60QxX60Qh_231 = X60QxX60Qh_242;}}
                    else {
                      {
                        X60QxX60Qh_231 = IL64(0);}}
                    ;
                    returnLabelX60Qh_243: ;}}
                if  ((!(X60QxX60Qh_231 < ((NI64)(((NI64)(LX60Qh_230 * sizeof(DType_0_dtyez3dct1))) + sizeof(DType_0_dtyez3dct1)))))) {
                  goto X60QLX60Qh_233;}
                ;
                {
                  NB8 X60QxX60Qh_232;
                  {
                    {
                      NI64 X60QxX60Qh_247;
                      {
                        seq_0_I0u83w21_con0ljxz8 sX60Qh_254 = (*(&result_26));
                        {
                          if  ((!(sX60Qh_254.data_0 == NIM_NIL))) {
                            {
                              NI64 X60QxX60Qh_257 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_254.data_0)));
                              X60QxX60Qh_247 = X60QxX60Qh_257;}}
                          else {
                            {
                              X60QxX60Qh_247 = IL64(0);}}
                          ;
                          returnLabelX60Qh_258: ;}}
                      NI64 oldCapX60Qh_248 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_247, sizeof(DType_0_dtyez3dct1)));
                      NI64 newCapX60Qh_249 = recalcCap_0_sysvq0asl(oldCapX60Qh_248, IL64(1));
                      NI64 memSizeX60Qh_250;
                      {
                        {
                          NI64 X60QconstRefTempX60Qh_261;
                          LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_249, sizeof(DType_0_dtyez3dct1), &X60QconstRefTempX60Qh_261);
                          memSizeX60Qh_250 = X60QconstRefTempX60Qh_261;
                          if  (LENGC_OVF_) {
                            goto XC2QXB4QctX60Qh_263;}
                          ;
                          XC2QXB4QczX60Qh_262: ;
                          if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_249))) {
                            goto XC2QXB4QceX60Qh_264;}
                          ;
                          XC2QXB4QctX60Qh_263: ;
                          {
                            memSizeX60Qh_250 = ((NI64)IL64(9223372036854775807));}
                          XC2QXB4QceX60Qh_264: ;
                          returnLabelX60Qh_265: ;}}
                      void* X60QxX60Qh_251 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_26)).data_0)), memSizeX60Qh_250);
                      DType_0_dtyez3dct1* pX60Qh_252 = ((DType_0_dtyez3dct1*)X60QxX60Qh_251);
                      if  (pX60Qh_252 == NIM_NIL) {
                        oomHandler_0_sysvq0asl(memSizeX60Qh_250);
                        X60QxX60Qh_232 = NIM_FALSE;}
                      else {
                        (*(&result_26)).data_0 = pX60Qh_252;
                        X60QxX60Qh_232 = NIM_TRUE;}
                      ;
                      returnLabelX60Qh_253: ;}}
                  if  (X60QxX60Qh_232) {
                    goto X60QLX60Qh_233;}
                  ;}
                seqFenceExit_0_sysvq0asl(fencedX60Qh_229);}
              goto X60QLX60Qh_235;
              X60QLX60Qh_233: ;
              {
                (*(&result_26)).data_0[LX60Qh_230] = X60Qii_7;
                NI64* X60QdesugarX60Qh_234 = (&(*(&result_26)).len_0);
                (*X60QdesugarX60Qh_234) = ((NI64)((*X60QdesugarX60Qh_234) + IL64(1)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_229);}
              X60QLX60Qh_235: ;
              returnLabelX60Qh_236: ;}}}}
      ;}
    if  (X60Qii_7 == IL64(12)) {
      {
        goto X60Qii_8;}}
    ;
    while  (NIM_TRUE) {
      X60Qii_7 = ((DType_0_dtyez3dct1)(X60Qii_7 + ((DType_0_dtyez3dct1)IL64(1))));
      {
        NB8 X60Qrot_15 = held_0_defnmf4di(X60Qii_7, device_1);
        if  (X60Qrot_15) {
          {
            {
              {
                NB8 fencedX60Qh_268;
                {
                  {
                    fencedX60Qh_268 = NIM_FALSE;
                    returnLabelX60Qh_277: ;}}
                NI64 LX60Qh_269 = (*(&result_26)).len_0;
                {
                  NI64 X60QxX60Qh_270;
                  {
                    seq_0_I0u83w21_con0ljxz8 sX60Qh_278 = (*(&result_26));
                    {
                      if  ((!(sX60Qh_278.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_281 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_278.data_0)));
                          X60QxX60Qh_270 = X60QxX60Qh_281;}}
                      else {
                        {
                          X60QxX60Qh_270 = IL64(0);}}
                      ;
                      returnLabelX60Qh_282: ;}}
                  if  ((!(X60QxX60Qh_270 < ((NI64)(((NI64)(LX60Qh_269 * sizeof(DType_0_dtyez3dct1))) + sizeof(DType_0_dtyez3dct1)))))) {
                    goto X60QLX60Qh_272;}
                  ;
                  {
                    NB8 X60QxX60Qh_271;
                    {
                      {
                        NI64 X60QxX60Qh_286;
                        {
                          seq_0_I0u83w21_con0ljxz8 sX60Qh_293 = (*(&result_26));
                          {
                            if  ((!(sX60Qh_293.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_296 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_293.data_0)));
                                X60QxX60Qh_286 = X60QxX60Qh_296;}}
                            else {
                              {
                                X60QxX60Qh_286 = IL64(0);}}
                            ;
                            returnLabelX60Qh_297: ;}}
                        NI64 oldCapX60Qh_287 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_286, sizeof(DType_0_dtyez3dct1)));
                        NI64 newCapX60Qh_288 = recalcCap_0_sysvq0asl(oldCapX60Qh_287, IL64(1));
                        NI64 memSizeX60Qh_289;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_300;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_288, sizeof(DType_0_dtyez3dct1), &X60QconstRefTempX60Qh_300);
                            memSizeX60Qh_289 = X60QconstRefTempX60Qh_300;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_302;}
                            ;
                            XC2QXB4QczX60Qh_301: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_288))) {
                              goto XC2QXB4QceX60Qh_303;}
                            ;
                            XC2QXB4QctX60Qh_302: ;
                            {
                              memSizeX60Qh_289 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_303: ;
                            returnLabelX60Qh_304: ;}}
                        void* X60QxX60Qh_290 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_26)).data_0)), memSizeX60Qh_289);
                        DType_0_dtyez3dct1* pX60Qh_291 = ((DType_0_dtyez3dct1*)X60QxX60Qh_290);
                        if  (pX60Qh_291 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_289);
                          X60QxX60Qh_271 = NIM_FALSE;}
                        else {
                          (*(&result_26)).data_0 = pX60Qh_291;
                          X60QxX60Qh_271 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_292: ;}}
                    if  (X60QxX60Qh_271) {
                      goto X60QLX60Qh_272;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_268);}
                goto X60QLX60Qh_274;
                X60QLX60Qh_272: ;
                {
                  (*(&result_26)).data_0[LX60Qh_269] = X60Qii_7;
                  NI64* X60QdesugarX60Qh_273 = (&(*(&result_26)).len_0);
                  (*X60QdesugarX60Qh_273) = ((NI64)((*X60QdesugarX60Qh_273) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_268);}
                X60QLX60Qh_274: ;
                returnLabelX60Qh_275: ;}}}}
        ;}
      if (!((!(X60Qii_7 == IL64(12))))) break;}
    X60Qii_8: ;}
  XC2QXB4Qlx_1: ;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 dtypes_3_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_8, string_0_sysvq0asl kind_0, Backend_0_dis5o5k5u1 device_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 result_28;
  {
    {
      {
        seq_0_I0u83w21_con0ljxz8* sX60Qh_411 = (&(*(&result_28)).fld_1);
        {
          (*sX60Qh_411).len_0 = IL64(0);
          (*sX60Qh_411).data_0 = NIM_NIL;
          returnLabelX60Qh_412: ;}}
      returnLabelX60Qh_410: ;}}
  result_28.fld_0 = IL64(0);
  X60Qt_0_IAarraySstringX2e0X2esysvq0aslS1_limlgyv5e1 X60QconstRefTemp_0 = (X60Qt_0_IAarraySstringX2e0X2esysvq0aslS1_limlgyv5e1){
    .a = {
      kind_0}}
  ;
  openArray_0_Ig73pnk_alg6wab0a X60Qx_60;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_60 = (openArray_0_Ig73pnk_alg6wab0a){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_60 = (openArray_0_Ig73pnk_alg6wab0a){
            .a_0 = ((string_0_sysvq0asl*)(&(*(&X60QconstRefTemp_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_415: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 X60QcanRaise_0;
  {
    {
      {
        {
          {
            seq_0_I0u83w21_con0ljxz8* sX60Qh_435 = (&(*(&X60QcanRaise_0)).fld_1);
            {
              (*sX60Qh_435).len_0 = IL64(0);
              (*sX60Qh_435).data_0 = NIM_NIL;
              returnLabelX60Qh_436: ;}}
          returnLabelX60Qh_434: ;}}
      X60QcanRaise_0.fld_0 = IL64(0);
      seq_0_I0u83w21_con0ljxz8* X60QlhsX60Qh_420 = (&X60QcanRaise_0.fld_1);
      {
        seq_0_I0u83w21_con0ljxz8 sX60Qh_437 = (*X60QlhsX60Qh_420);
        {
          if  ((!(sX60Qh_437.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_438 = IL64(0);
              XC2QXB4QlxX60Qh_439: ;
              NB8 fencedX60Qh_440;
              {
                {
                  fencedX60Qh_440 = NIM_FALSE;
                  returnLabelX60Qh_443: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_437.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_440);}}
          ;
          returnLabelX60Qh_441: ;}}
      seq_0_I0u83w21_con0ljxz8 X60QxcX60Qh_421;
      {
        {
          X60QxcX60Qh_421 = (seq_0_I0u83w21_con0ljxz8){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_449: ;}}
      (*X60QlhsX60Qh_420) = X60QxcX60Qh_421;
      seq_0_I0u83w21_con0ljxz8 X60QxX60Qh_422;
      {
        {
          {
            {
              (*(&X60QxX60Qh_422)).len_0 = IL64(0);
              (*(&X60QxX60Qh_422)).data_0 = NIM_NIL;
              returnLabelX60Qh_467: ;}}
          {
            {
              X60QxX60Qh_422 = (seq_0_I0u83w21_con0ljxz8){
                .len_0 = IL64(0), .data_0 = NIM_NIL}
              ;
              returnLabelX60Qh_473: ;}}
          {
            DType_0_dtyez3dct1 X60QiiX60Qh_460 = IL64(0);
            {
              NB8 X60QiiX60Qh_461 = held_0_defnmf4di(X60QiiX60Qh_460, device_3);
              if  (X60QiiX60Qh_461) {
                {
                  {
                    {
                      NB8 fencedX60Qh_483;
                      {
                        {
                          fencedX60Qh_483 = NIM_FALSE;
                          returnLabelX60Qh_492: ;}}
                      NI64 LX60Qh_484 = (*(&X60QxX60Qh_422)).len_0;
                      {
                        NI64 X60QxX60Qh_485;
                        {
                          seq_0_I0u83w21_con0ljxz8 sX60Qh_493 = (*(&X60QxX60Qh_422));
                          {
                            if  ((!(sX60Qh_493.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_496 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_493.data_0)));
                                X60QxX60Qh_485 = X60QxX60Qh_496;}}
                            else {
                              {
                                X60QxX60Qh_485 = IL64(0);}}
                            ;
                            returnLabelX60Qh_497: ;}}
                        if  ((!(X60QxX60Qh_485 < ((NI64)(((NI64)(LX60Qh_484 * sizeof(DType_0_dtyez3dct1))) + sizeof(DType_0_dtyez3dct1)))))) {
                          goto X60QLX60Qh_487;}
                        ;
                        {
                          NB8 X60QxX60Qh_486 = resize_0_Izfrwrk1_con0ljxz8((&X60QxX60Qh_422), IL64(1));
                          if  (X60QxX60Qh_486) {
                            goto X60QLX60Qh_487;}
                          ;}
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_483);}
                      goto X60QLX60Qh_489;
                      X60QLX60Qh_487: ;
                      {
                        (*(&X60QxX60Qh_422)).data_0[LX60Qh_484] = X60QiiX60Qh_460;
                        NI64* X60QdesugarX60Qh_488 = (&(*(&X60QxX60Qh_422)).len_0);
                        (*X60QdesugarX60Qh_488) = ((NI64)((*X60QdesugarX60Qh_488) + IL64(1)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_483);}
                      X60QLX60Qh_489: ;
                      returnLabelX60Qh_490: ;}}}}
              ;}
            if  (X60QiiX60Qh_460 == IL64(12)) {
              {
                goto X60QiiX60Qh_463;}}
            ;
            while  (NIM_TRUE) {
              X60QiiX60Qh_460 = ((DType_0_dtyez3dct1)(X60QiiX60Qh_460 + ((DType_0_dtyez3dct1)IL64(1))));
              {
                NB8 X60QrotX60Qh_462 = held_0_defnmf4di(X60QiiX60Qh_460, device_3);
                if  (X60QrotX60Qh_462) {
                  {
                    add_0_Incitg5_con0ljxz8((&X60QxX60Qh_422), X60QiiX60Qh_460);}}
                ;}
              if (!((!(X60QiiX60Qh_460 == IL64(12))))) break;}
            X60QiiX60Qh_463: ;}
          XC2QXB4QlxX60Qh_464: ;
          returnLabelX60Qh_465: ;}}
      openArray_0_Io5vg5v1_con0ljxz8 X60QxX60Qh_423 = toOpenArray_1_I25wsd_con0ljxz8((&X60QxX60Qh_422));
      {
        NI64 X60QiiX60Qh_424 = IL64(0);
        NI64 X60QiiX60Qh_425;
        {
          {
            X60QiiX60Qh_425 = X60QxX60Qh_423.len_0;
            returnLabelX60Qh_500: ;}}
        if  (X60QiiX60Qh_424 < X60QiiX60Qh_425) {
          while  (NIM_TRUE) {
            {
              DType_0_dtyez3dct1* X60QiiX60Qh_426 = getQ_11_I6o965cX60Qbody_0_limlgyv5e1(X60QxX60Qh_423, X60QiiX60Qh_424);
              {
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60QiiX60Qh_427 = isdtype_1_funtz6gny((*X60QiiX60Qh_426), X60Qx_60);
                if  (X60QiiX60Qh_427.fld_0) {
                  X60QcanRaise_0.fld_0 = X60QiiX60Qh_427.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_428 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroy_1_Iiy3zyh_con0ljxz8(X60QxX60Qh_422);
                  exc_0_sysvq0asl = X60QexitExcX60Qh_428;
                  goto returnLabelX60Qh_432;}
                ;
                if  (X60QiiX60Qh_427.fld_1) {
                  {
                    add_0_Incitg5_con0ljxz8((&X60QcanRaise_0.fld_1), (*X60QiiX60Qh_426));}}
                ;}
              X60QiiX60Qh_424 = ((NI64)(X60QiiX60Qh_424 + IL64(1)));}
            X60QiiX60Qh_425 = len_6_Ianlwwu_con0ljxz8(X60QxX60Qh_423);
            if (!(X60QiiX60Qh_424 < X60QiiX60Qh_425)) break;}}
        ;
        X60QiiX60Qh_429: ;}
      XC2QXB4QlxX60Qh_430: ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_431 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iiy3zyh_con0ljxz8(X60QxX60Qh_422);
      exc_0_sysvq0asl = X60QexitExcX60Qh_431;
      returnLabelX60Qh_432: ;}}
  if  (X60QcanRaise_0.fld_0) {
    result_28.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_limlgyv5e1(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_28;}
  ;
  seq_0_I0u83w21_con0ljxz8* X60Qlhs_1 = (&result_28.fld_1);
  eQdestroy_1_Iiy3zyh_con0ljxz8((*X60Qlhs_1));
  (*X60Qlhs_1) = X60QcanRaise_0.fld_1;
  eQwasMoved_1_Ipo3xl6_con0ljxz8((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_limlgyv5e1(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_7;
  return result_28;}
static inline DType_0_dtyez3dct1* getQ_11_I6o965cX60Qbody_0_limlgyv5e1(openArray_0_Io5vg5v1_con0ljxz8 xX60Qb_9, NI64 idxX60Qb_3){
  DType_0_dtyez3dct1* result_61;
  result_61 = (&xX60Qb_9.a_0[idxX60Qb_3]);
  return result_61;}
void eQdestroy_1_Ipz6n7o_limlgyv5e1(seq_0_Iyy66dy_limlgyv5e1 s_20){
  if  ((!(s_20.data_0 == NIM_NIL))) {
    {
      NI64 i_2 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_2;
      {
        {
          fenced_2 = NIM_FALSE;
          returnLabelX60Qh_635: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_20.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_2);}}
  ;}
static inline NI64 len_3_Ikvxtte_limlgyv5e1(seq_0_Iyy66dy_limlgyv5e1 s_27){
  NI64 result_69;
  result_69 = s_27.len_0;
  return result_69;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_limlgyv5e1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 dest_0){
  {
    seq_0_I0u83w21_con0ljxz8 sX60Qh_676 = dest_0.fld_1;
    {
      if  ((!(sX60Qh_676.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_677 = IL64(0);
          XC2QXB4QlxX60Qh_678: ;
          NB8 fencedX60Qh_679;
          {
            {
              fencedX60Qh_679 = NIM_FALSE;
              returnLabelX60Qh_682: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_676.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_679);}}
      ;
      returnLabelX60Qh_680: ;}}}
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
static inline void add_0_Incitg5_con0ljxz8(seq_0_I0u83w21_con0ljxz8* s_60, DType_0_dtyez3dct1 elem_16){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_5;
  {
    {
      fenced_5 = NIM_FALSE;
      returnLabelX60Qh_559: ;}}
  NI64 L_5 = (*s_60).len_0;
  {
    NI64 X60Qx_2205;
    {
      seq_0_I0u83w21_con0ljxz8 sX60Qh_560 = (*s_60);
      {
        if  ((!(sX60Qh_560.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_563 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_560.data_0)));
            X60Qx_2205 = X60QxX60Qh_563;}}
        else {
          {
            X60Qx_2205 = IL64(0);}}
        ;
        returnLabelX60Qh_564: ;}}
    if  ((!(X60Qx_2205 < ((NI64)(((NI64)(L_5 * sizeof(DType_0_dtyez3dct1))) + sizeof(DType_0_dtyez3dct1)))))) {
      goto X60QL_2204;}
    ;
    {
      NB8 X60Qx_2206;
      {
        {
          NI64 X60QxX60Qh_568;
          {
            seq_0_I0u83w21_con0ljxz8 sX60Qh_575 = (*s_60);
            {
              if  ((!(sX60Qh_575.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_578 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_575.data_0)));
                  X60QxX60Qh_568 = X60QxX60Qh_578;}}
              else {
                {
                  X60QxX60Qh_568 = IL64(0);}}
              ;
              returnLabelX60Qh_579: ;}}
          NI64 oldCapX60Qh_569 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_568, sizeof(DType_0_dtyez3dct1)));
          NI64 newCapX60Qh_570 = recalcCap_0_sysvq0asl(oldCapX60Qh_569, IL64(1));
          NI64 memSizeX60Qh_571;
          {
            {
              NI64 X60QconstRefTempX60Qh_582;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_570, sizeof(DType_0_dtyez3dct1), &X60QconstRefTempX60Qh_582);
              memSizeX60Qh_571 = X60QconstRefTempX60Qh_582;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_584;}
              ;
              XC2QXB4QczX60Qh_583: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_570))) {
                goto XC2QXB4QceX60Qh_585;}
              ;
              XC2QXB4QctX60Qh_584: ;
              {
                memSizeX60Qh_571 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_585: ;
              returnLabelX60Qh_586: ;}}
          void* X60QxX60Qh_572 = realloc_1_sysvq0asl(((void*)((void*)(*s_60).data_0)), memSizeX60Qh_571);
          DType_0_dtyez3dct1* pX60Qh_573 = ((DType_0_dtyez3dct1*)X60QxX60Qh_572);
          if  (pX60Qh_573 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_571);
            X60Qx_2206 = NIM_FALSE;}
          else {
            (*s_60).data_0 = pX60Qh_573;
            X60Qx_2206 = NIM_TRUE;}
          ;
          returnLabelX60Qh_574: ;}}
      if  (X60Qx_2206) {
        goto X60QL_2204;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_5);}
  goto X60QL_2203;
  X60QL_2204: ;
  {
    (*s_60).data_0[L_5] = elem_16;
    NI64* X60Qdesugar_5 = (&(*s_60).len_0);
    (*X60Qdesugar_5) = ((NI64)((*X60Qdesugar_5) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_5);}
  X60QL_2203: ;}
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_1_I25wsd_con0ljxz8(seq_0_I0u83w21_con0ljxz8* s_62){
  openArray_0_Io5vg5v1_con0ljxz8 result_97;
  DType_0_dtyez3dct1* X60Qx_2207;
  {
    {
      X60Qx_2207 = (*s_62).data_0;
      returnLabelX60Qh_589: ;}}
  result_97 = (openArray_0_Io5vg5v1_con0ljxz8){
    .a_0 = X60Qx_2207, .len_0 = (*s_62).len_0}
  ;
  return result_97;}
static inline NI64 len_6_Ianlwwu_con0ljxz8(openArray_0_Io5vg5v1_con0ljxz8 a_67){
  NI64 result_191;
  result_191 = a_67.len_0;
  return result_191;}
static inline void eQwasMoved_1_Ipo3xl6_con0ljxz8(seq_0_I0u83w21_con0ljxz8* s_163){
  (*s_163).len_0 = IL64(0);
  (*s_163).data_0 = NIM_NIL;}
