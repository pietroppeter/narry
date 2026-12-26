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
typedef struct Complex_0_Ilfacl51_ask5c81m5 Complex_0_Ilfacl51_ask5c81m5;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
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
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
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
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct seq_0_Is8b1t31_funtz6gny{
  NI64 len_0;
  Complex_0_Ilfacl51_ask5c81m5* data_0;}
seq_0_Is8b1t31_funtz6gny;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct openArray_0_Is9op9a_funtz6gny{
  Complex_0_Ilfacl51_ask5c81m5* a_0;
  NI64 len_0;}
openArray_0_Is9op9a_funtz6gny;
typedef struct openArray_0_Ijejnmx1_funtz6gny{
  NB8* a_0;
  NI64 len_0;}
openArray_0_Ijejnmx1_funtz6gny;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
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
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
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
static inline NI64* getQ_11_I07krrj1X60Qbody_0_val65rcmq1(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_13, NI64 idxX60Qb_4);
static inline NF64* getQ_11_In0lw1jX60Qbody_0_val65rcmq1(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_14, NI64 idxX60Qb_5);
static inline NB8* getQ_11_IutxhhpX60Qbody_0_val65rcmq1(openArray_0_Ijejnmx1_funtz6gny xX60Qb_16, NI64 idxX60Qb_7);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
static inline NF64* rawData_0_Io786ja_ask8eew22(seq_0_Izimvvd1_ans73xenm s_12);
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern seq_0_Izimvvd1_ans73xenm eQdup_1_Imfj8kj_ans73xenm(seq_0_Izimvvd1_ans73xenm a_32);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline NI64* rawData_0_I9jwclu_ans73xenm(seq_0_Iotb7mc_alg6wab0a s_21);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
static inline void add_0_I388oob1_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_57, NU64 elem_15);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline NB8* rawData_0_Iepkwc91_priyr5l701(seq_0_Iflf8jf1_con0ljxz8 s_42);
static inline NI64 len_6_Ilkl1th1_funtz6gny(openArray_0_Ijejnmx1_funtz6gny a_50);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern string_0_sysvq0asl floatText_0_flom3a1441(NF64 x_0);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
static inline NU64* getQ_8_I8n4ets_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_70, NI64 i_13);
extern string_0_sysvq0asl dollarQ_7_Ix3x1fs_cpuy20tdr1(NU64 x_276);
extern Complex_0_Ilfacl51_ask5c81m5 complex_1_comvc20t91(NF64 re_0, NF64 im_0);
extern string_0_sysvq0asl dollarQ_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 z_3);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
NI64 size_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_0){
  NI64 result_0;
  result_0 = IL64(1);
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_0;
  {
    {
      NI64* X60QxX60Qh_3;
      {
        {
          X60QxX60Qh_3 = (*(&shape_0)).data_0;
          returnLabelX60Qh_7: ;}}
      X60Qx_0 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_3, .len_0 = (*(&shape_0)).len_0}
      ;
      returnLabelX60Qh_4: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = X60Qx_0.len_0;
        returnLabelX60Qh_10: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_2;
          {
            {
              X60Qii_2 = (&X60Qx_0.a_0[X60Qii_0]);
              returnLabelX60Qh_14: ;}}
          {
            result_0 = ((NI64)(result_0 * (*X60Qii_2)));}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = X60Qx_0.len_0;
            returnLabelX60Qh_17: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  return result_0;}
NI64 len_0_val65rcmq1(Values_0_val65rcmq1* v_0){
  NI64 result_2;
  {
    seq_0_Iotb7mc_alg6wab0a shapeX60Qh_18 = (*v_0).shape_0;
    {
      result_2 = IL64(1);
      openArray_0_Ij9i6zj_alg6wab0a X60QxX60Qh_20;
      {
        {
          NI64* X60QxX60Qh_29;
          {
            {
              X60QxX60Qh_29 = (*(&shapeX60Qh_18)).data_0;
              returnLabelX60Qh_33: ;}}
          X60QxX60Qh_20 = (openArray_0_Ij9i6zj_alg6wab0a){
            .a_0 = X60QxX60Qh_29, .len_0 = (*(&shapeX60Qh_18)).len_0}
          ;
          returnLabelX60Qh_30: ;}}
      {
        NI64 X60QiiX60Qh_21 = IL64(0);
        NI64 X60QiiX60Qh_22;
        {
          {
            X60QiiX60Qh_22 = X60QxX60Qh_20.len_0;
            returnLabelX60Qh_36: ;}}
        if  (X60QiiX60Qh_21 < X60QiiX60Qh_22) {
          while  (NIM_TRUE) {
            {
              NI64* X60QiiX60Qh_23;
              {
                {
                  X60QiiX60Qh_23 = (&X60QxX60Qh_20.a_0[X60QiiX60Qh_21]);
                  returnLabelX60Qh_40: ;}}
              {
                result_2 = ((NI64)(result_2 * (*X60QiiX60Qh_23)));}
              X60QiiX60Qh_21 = ((NI64)(X60QiiX60Qh_21 + IL64(1)));}
            {
              {
                X60QiiX60Qh_22 = X60QxX60Qh_20.len_0;
                returnLabelX60Qh_43: ;}}
            if (!(X60QiiX60Qh_21 < X60QiiX60Qh_22)) break;}}
        ;
        X60QiiX60Qh_24: ;}
      XC2QXB4QlxX60Qh_25: ;
      returnLabelX60Qh_26: ;}}
  return result_2;}
Values_0_val65rcmq1 emptyValues_0_val65rcmq1(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  Values_0_val65rcmq1 result_3;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_46 = (&(*(&result_3)).shape_0);
        {
          (*sX60Qh_46).len_0 = IL64(0);
          (*sX60Qh_46).data_0 = NIM_NIL;
          returnLabelX60Qh_47: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_48 = (&(*(&result_3)).f_0);
        {
          (*sX60Qh_48).len_0 = IL64(0);
          (*sX60Qh_48).data_0 = NIM_NIL;
          returnLabelX60Qh_49: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_50 = (&(*(&result_3)).i_0);
        {
          (*sX60Qh_50).len_0 = IL64(0);
          (*sX60Qh_50).data_0 = NIM_NIL;
          returnLabelX60Qh_51: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_52 = (&(*(&result_3)).u_0);
        {
          (*sX60Qh_52).len_0 = IL64(0);
          (*sX60Qh_52).data_0 = NIM_NIL;
          returnLabelX60Qh_53: ;}}
      returnLabelX60Qh_45: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qx_1;
  {
    {
      X60Qx_1 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_59: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_2;
  {
    {
      X60Qx_2 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_72: ;}}
  seq_0_Ijmiee61_con0ljxz8 X60Qx_3;
  {
    {
      X60Qx_3 = (seq_0_Ijmiee61_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_85: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qtmp_0 = X60Qx_1;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_1 = X60Qx_2;
  seq_0_Ijmiee61_con0ljxz8 X60Qtmp_2 = X60Qx_3;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_0;
  {
    {
      NI64 X60QxX60Qh_95;
      {
        {
          X60QxX60Qh_95 = shape_1.len_0;
          returnLabelX60Qh_101: ;}}
      {
        {
          if  (X60QxX60Qh_95 == IL64(0)) {
            X60Qxc_0 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_95, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_104;
            {
              {
                NI64 X60QconstRefTempX60Qh_110;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_95, sizeof(NI64), &X60QconstRefTempX60Qh_110);
                memSizeX60Qh_104 = X60QconstRefTempX60Qh_110;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_112;}
                ;
                XC2QXB4QczX60Qh_111: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_95))) {
                  goto XC2QXB4QceX60Qh_113;}
                ;
                XC2QXB4QctX60Qh_112: ;
                {
                  memSizeX60Qh_104 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_113: ;
                returnLabelX60Qh_114: ;}}
            void* X60QxX60Qh_105 = alloc_1_sysvq0asl(memSizeX60Qh_104);
            X60Qxc_0 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_95, .data_0 = ((NI64*)X60QxX60Qh_105)}
            ;
            if  ((!(X60Qxc_0.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_106 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_0.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_104);}
            ;}
          ;
          returnLabelX60Qh_107: ;}}
      NI64 iX60Qh_96 = IL64(0);
      if  (iX60Qh_96 < X60Qxc_0.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_0.data_0[iX60Qh_96] = shape_1.data_0[iX60Qh_96];
          iX60Qh_96 = ((NI64)(iX60Qh_96 + IL64(1)));
          if (!(iX60Qh_96 < X60Qxc_0.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_97: ;
      returnLabelX60Qh_98: ;}}
  result_3 = (Values_0_val65rcmq1){
    .dtype_0 = dtype_0, .shape_0 = X60Qxc_0, .f_0 = X60Qtmp_0, .i_0 = X60Qtmp_1, .u_0 = X60Qtmp_2}
  ;
  return result_3;}
NB8 sameShape_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a a_0, seq_0_Iotb7mc_alg6wab0a b_0){
  NB8 result_4;
  NI64 X60Qx_4;
  {
    {
      X60Qx_4 = a_0.len_0;
      returnLabelX60Qh_117: ;}}
  NI64 X60Qx_5;
  {
    {
      X60Qx_5 = b_0.len_0;
      returnLabelX60Qh_120: ;}}
  result_4 = (X60Qx_4 == X60Qx_5);
  if  (result_4) {
    {
      NI64 k_3 = IL64(0);
      NI64 X60Qx_6;
      {
        {
          X60Qx_6 = a_0.len_0;
          returnLabelX60Qh_123: ;}}
      if  (k_3 < X60Qx_6) {
        while  (NIM_TRUE) {
          {
            NI64* X60Qx_7;
            {
              {
                X60Qx_7 = (&(*(&a_0)).data_0[k_3]);
                returnLabelX60Qh_127: ;}}
            NI64* X60Qx_8;
            {
              {
                if  ((!(k_3 < (*(&b_0)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_3))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_8 = (&(*(&(*(&b_0)))).data_0[k_3]);
                    returnLabelX60Qh_135: ;}}
                returnLabelX60Qh_131: ;}}
            if  ((!((*X60Qx_7) == (*X60Qx_8)))) {
              {
                result_4 = NIM_FALSE;}}
            ;
            k_3 = ((NI64)(k_3 + IL64(1)));}
          {
            {
              X60Qx_6 = a_0.len_0;
              returnLabelX60Qh_138: ;}}
          if (!(k_3 < X60Qx_6)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  ;
  return result_4;}
string_0_sysvq0asl shapeText_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_2){
  string_0_sysvq0asl result_6;
  nimStrWasMoved((&result_6));
  result_6 = (string_0_sysvq0asl){
    .bytes_0 = 10241ull, .more_0 = NIM_NIL}
  ;
  NI64 k_4 = IL64(0);
  NI64 X60Qx_9;
  {
    {
      X60Qx_9 = shape_2.len_0;
      returnLabelX60Qh_141: ;}}
  if  (k_4 < X60Qx_9) {
    while  (NIM_TRUE) {
      {
        if  (IL64(0) < k_4) {
          {
            add_2_sysvq0asl((&result_6), (string_0_sysvq0asl){
              .bytes_0 = 2108418ull, .more_0 = NIM_NIL}
            );}}
        ;
        NI64* X60Qx_10;
        {
          {
            X60Qx_10 = (&(*(&shape_2)).data_0[k_4]);
            returnLabelX60Qh_145: ;}}
        string_0_sysvq0asl X60Qx_11;
        {
          NI64 xX60Qh_146 = (*X60Qx_10);
          {
            nimStrWasMoved((&X60Qx_11));
            X60Qx_11 = (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            ;
            addInt_0_sysvq0asl((&X60Qx_11), xX60Qh_146);
            returnLabelX60Qh_148: ;}}
        add_2_sysvq0asl((&result_6), X60Qx_11);
        k_4 = ((NI64)(k_4 + IL64(1)));
        nimStrDestroy(X60Qx_11);}
      {
        {
          X60Qx_9 = shape_2.len_0;
          returnLabelX60Qh_151: ;}}
      if (!(k_4 < X60Qx_9)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  add_2_sysvq0asl((&result_6), (string_0_sysvq0asl){
    .bytes_0 = 10497ull, .more_0 = NIM_NIL}
  );
  return result_6;}
Values_0_val65rcmq1 valuesOf_0_val65rcmq1(seq_0_Izimvvd1_ans73xenm x_0, DType_0_dtyez3dct1 dtype_1){
  Values_0_val65rcmq1 result_8;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_212 = (&(*(&result_8)).shape_0);
        {
          (*sX60Qh_212).len_0 = IL64(0);
          (*sX60Qh_212).data_0 = NIM_NIL;
          returnLabelX60Qh_213: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_214 = (&(*(&result_8)).f_0);
        {
          (*sX60Qh_214).len_0 = IL64(0);
          (*sX60Qh_214).data_0 = NIM_NIL;
          returnLabelX60Qh_215: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_216 = (&(*(&result_8)).i_0);
        {
          (*sX60Qh_216).len_0 = IL64(0);
          (*sX60Qh_216).data_0 = NIM_NIL;
          returnLabelX60Qh_217: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_218 = (&(*(&result_8)).u_0);
        {
          (*sX60Qh_218).len_0 = IL64(0);
          (*sX60Qh_218).data_0 = NIM_NIL;
          returnLabelX60Qh_219: ;}}
      returnLabelX60Qh_211: ;}}
  NI64 X60Qx_30;
  {
    {
      X60Qx_30 = x_0.len_0;
      returnLabelX60Qh_222: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_31 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      X60Qx_30}}
  );
  {
    {
      Values_0_val65rcmq1 resultX60Qh_225;
      {
        {
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_236 = (&(*(&resultX60Qh_225)).shape_0);
            {
              (*sX60Qh_236).len_0 = IL64(0);
              (*sX60Qh_236).data_0 = NIM_NIL;
              returnLabelX60Qh_237: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_238 = (&(*(&resultX60Qh_225)).f_0);
            {
              (*sX60Qh_238).len_0 = IL64(0);
              (*sX60Qh_238).data_0 = NIM_NIL;
              returnLabelX60Qh_239: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_240 = (&(*(&resultX60Qh_225)).i_0);
            {
              (*sX60Qh_240).len_0 = IL64(0);
              (*sX60Qh_240).data_0 = NIM_NIL;
              returnLabelX60Qh_241: ;}}
          {
            seq_0_Ijmiee61_con0ljxz8* sX60Qh_242 = (&(*(&resultX60Qh_225)).u_0);
            {
              (*sX60Qh_242).len_0 = IL64(0);
              (*sX60Qh_242).data_0 = NIM_NIL;
              returnLabelX60Qh_243: ;}}
          returnLabelX60Qh_235: ;}}
      seq_0_Izimvvd1_ans73xenm X60QxX60Qh_226;
      {
        {
          X60QxX60Qh_226 = (seq_0_Izimvvd1_ans73xenm){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_249: ;}}
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_227;
      {
        {
          X60QxX60Qh_227 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_262: ;}}
      seq_0_Ijmiee61_con0ljxz8 X60QxX60Qh_228;
      {
        {
          X60QxX60Qh_228 = (seq_0_Ijmiee61_con0ljxz8){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_275: ;}}
      seq_0_Izimvvd1_ans73xenm X60QtmpX60Qh_229 = X60QxX60Qh_226;
      seq_0_Iotb7mc_alg6wab0a X60QtmpX60Qh_230 = X60QxX60Qh_227;
      seq_0_Ijmiee61_con0ljxz8 X60QtmpX60Qh_231 = X60QxX60Qh_228;
      seq_0_Iotb7mc_alg6wab0a X60QxcX60Qh_232;
      {
        {
          NI64 X60QxX60Qh_285;
          {
            {
              X60QxX60Qh_285 = X60Qx_31.len_0;
              returnLabelX60Qh_291: ;}}
          {
            {
              if  (X60QxX60Qh_285 == IL64(0)) {
                X60QxcX60Qh_232 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_285, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_294 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(X60QxX60Qh_285);
                void* X60QxX60Qh_295 = alloc_1_sysvq0asl(memSizeX60Qh_294);
                X60QxcX60Qh_232 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_285, .data_0 = ((NI64*)X60QxX60Qh_295)}
                ;
                if  ((!(X60QxcX60Qh_232.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_296 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxcX60Qh_232.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_294);}
                ;}
              ;
              returnLabelX60Qh_297: ;}}
          NI64 iX60Qh_286 = IL64(0);
          if  (iX60Qh_286 < X60QxcX60Qh_232.len_0) {
            while  (NIM_TRUE) {
              X60QxcX60Qh_232.data_0[iX60Qh_286] = X60Qx_31.data_0[iX60Qh_286];
              iX60Qh_286 = ((NI64)(iX60Qh_286 + IL64(1)));
              if (!(iX60Qh_286 < X60QxcX60Qh_232.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_287: ;
          returnLabelX60Qh_288: ;}}
      resultX60Qh_225 = (Values_0_val65rcmq1){
        .dtype_0 = dtype_1, .shape_0 = X60QxcX60Qh_232, .f_0 = X60QtmpX60Qh_229, .i_0 = X60QtmpX60Qh_230, .u_0 = X60QtmpX60Qh_231}
      ;
      result_8 = resultX60Qh_225;
      returnLabelX60Qh_233: ;}}
  NB8 X60Qx_32 = isComplex_0_dtyez3dct1(dtype_1);
  if  (X60Qx_32) {
    {
      openArray_0_I8jqt5c1_ask5c81m5 X60Qx_33;
      {
        {
          NF64* X60QxX60Qh_300 = rawData_0_Io786ja_ask8eew22((*(&x_0)));
          X60Qx_33 = (openArray_0_I8jqt5c1_ask5c81m5){
            .a_0 = X60QxX60Qh_300, .len_0 = (*(&x_0)).len_0}
          ;
          returnLabelX60Qh_301: ;}}
      {
        NI64 X60Qii_4 = IL64(0);
        NI64 X60Qii_5 = len_6_Ikw51oq1_ask5c81m5(X60Qx_33);
        if  (X60Qii_4 < X60Qii_5) {
          while  (NIM_TRUE) {
            {
              NF64* X60Qii_6 = getQ_11_In0lw1jX60Qbody_0_val65rcmq1(X60Qx_33, X60Qii_4);
              {
                add_0_Irfqsxp_con0ljxz8((&result_8.f_0), (*X60Qii_6));
                add_0_Irfqsxp_con0ljxz8((&result_8.f_0), 0.0);}
              X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
            X60Qii_5 = len_6_Ikw51oq1_ask5c81m5(X60Qx_33);
            if (!(X60Qii_4 < X60Qii_5)) break;}}
        ;
        X60Qii_7: ;}
      XC2QXB4Qlx_1: ;}}
  else {
    {
      seq_0_Izimvvd1_ans73xenm* X60Qlhs_3 = (&result_8.f_0);
      eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_3));
      seq_0_Izimvvd1_ans73xenm X60Qxc_1 = eQdup_1_Imfj8kj_ans73xenm(x_0);
      (*X60Qlhs_3) = X60Qxc_1;}}
  ;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_31);
  return result_8;}
Values_0_val65rcmq1 valuesOf_2_val65rcmq1(seq_0_Iotb7mc_alg6wab0a x_2, DType_0_dtyez3dct1 dtype_3){
  Values_0_val65rcmq1 result_14;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_396 = (&(*(&result_14)).shape_0);
        {
          (*sX60Qh_396).len_0 = IL64(0);
          (*sX60Qh_396).data_0 = NIM_NIL;
          returnLabelX60Qh_397: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_398 = (&(*(&result_14)).f_0);
        {
          (*sX60Qh_398).len_0 = IL64(0);
          (*sX60Qh_398).data_0 = NIM_NIL;
          returnLabelX60Qh_399: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_400 = (&(*(&result_14)).i_0);
        {
          (*sX60Qh_400).len_0 = IL64(0);
          (*sX60Qh_400).data_0 = NIM_NIL;
          returnLabelX60Qh_401: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_402 = (&(*(&result_14)).u_0);
        {
          (*sX60Qh_402).len_0 = IL64(0);
          (*sX60Qh_402).data_0 = NIM_NIL;
          returnLabelX60Qh_403: ;}}
      returnLabelX60Qh_395: ;}}
  NI64 X60Qx_37;
  {
    {
      X60Qx_37 = x_2.len_0;
      returnLabelX60Qh_406: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_38 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      X60Qx_37}}
  );
  {
    {
      {
        {
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_420 = (&(*(&result_14)).shape_0);
            {
              (*sX60Qh_420).len_0 = IL64(0);
              (*sX60Qh_420).data_0 = NIM_NIL;
              returnLabelX60Qh_421: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_422 = (&(*(&result_14)).f_0);
            {
              (*sX60Qh_422).len_0 = IL64(0);
              (*sX60Qh_422).data_0 = NIM_NIL;
              returnLabelX60Qh_423: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_424 = (&(*(&result_14)).i_0);
            {
              (*sX60Qh_424).len_0 = IL64(0);
              (*sX60Qh_424).data_0 = NIM_NIL;
              returnLabelX60Qh_425: ;}}
          {
            seq_0_Ijmiee61_con0ljxz8* sX60Qh_426 = (&(*(&result_14)).u_0);
            {
              (*sX60Qh_426).len_0 = IL64(0);
              (*sX60Qh_426).data_0 = NIM_NIL;
              returnLabelX60Qh_427: ;}}
          returnLabelX60Qh_419: ;}}
      seq_0_Izimvvd1_ans73xenm X60QxX60Qh_410;
      {
        {
          X60QxX60Qh_410 = (seq_0_Izimvvd1_ans73xenm){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_433: ;}}
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_411;
      {
        {
          X60QxX60Qh_411 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_446: ;}}
      seq_0_Ijmiee61_con0ljxz8 X60QxX60Qh_412;
      {
        {
          X60QxX60Qh_412 = (seq_0_Ijmiee61_con0ljxz8){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_459: ;}}
      seq_0_Izimvvd1_ans73xenm X60QtmpX60Qh_413 = X60QxX60Qh_410;
      seq_0_Iotb7mc_alg6wab0a X60QtmpX60Qh_414 = X60QxX60Qh_411;
      seq_0_Ijmiee61_con0ljxz8 X60QtmpX60Qh_415 = X60QxX60Qh_412;
      seq_0_Iotb7mc_alg6wab0a X60QxcX60Qh_416;
      {
        {
          NI64 X60QxX60Qh_469;
          {
            {
              X60QxX60Qh_469 = X60Qx_38.len_0;
              returnLabelX60Qh_475: ;}}
          {
            {
              if  (X60QxX60Qh_469 == IL64(0)) {
                X60QxcX60Qh_416 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_469, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_478 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(X60QxX60Qh_469);
                void* X60QxX60Qh_479 = alloc_1_sysvq0asl(memSizeX60Qh_478);
                X60QxcX60Qh_416 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_469, .data_0 = ((NI64*)X60QxX60Qh_479)}
                ;
                if  ((!(X60QxcX60Qh_416.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_480 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxcX60Qh_416.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_478);}
                ;}
              ;
              returnLabelX60Qh_481: ;}}
          NI64 iX60Qh_470 = IL64(0);
          if  (iX60Qh_470 < X60QxcX60Qh_416.len_0) {
            while  (NIM_TRUE) {
              X60QxcX60Qh_416.data_0[iX60Qh_470] = X60Qx_38.data_0[iX60Qh_470];
              iX60Qh_470 = ((NI64)(iX60Qh_470 + IL64(1)));
              if (!(iX60Qh_470 < X60QxcX60Qh_416.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_471: ;
          returnLabelX60Qh_472: ;}}
      result_14 = (Values_0_val65rcmq1){
        .dtype_0 = dtype_3, .shape_0 = X60QxcX60Qh_416, .f_0 = X60QtmpX60Qh_413, .i_0 = X60QtmpX60Qh_414, .u_0 = X60QtmpX60Qh_415}
      ;
      returnLabelX60Qh_417: ;}}
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_39;
  {
    {
      NI64* X60QxX60Qh_484 = rawData_0_I9jwclu_ans73xenm((*(&x_2)));
      X60Qx_39 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_484, .len_0 = (*(&x_2)).len_0}
      ;
      returnLabelX60Qh_485: ;}}
  {
    NI64 X60Qii_12 = IL64(0);
    NI64 X60Qii_13 = len_6_I1j98r6_ans73xenm(X60Qx_39);
    if  (X60Qii_12 < X60Qii_13) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_14 = getQ_11_I07krrj1X60Qbody_0_val65rcmq1(X60Qx_39, X60Qii_12);
          {
            DKind_0_dtyez3dct1 X60Qii_16 = kind_0_dtyez3dct1(dtype_3);
            if  (X60Qii_16 == IL64(2)) {
              {
                add_0_I388oob1_con0ljxz8((&result_14.u_0), ((NU64)(*X60Qii_14)));}}
            else {
              {
                NB8 X60Qii_17 = isComplex_0_dtyez3dct1(dtype_3);
                if  (X60Qii_17) {
                  {
                    add_0_Irfqsxp_con0ljxz8((&result_14.f_0), ((NF64)(*X60Qii_14)));
                    add_0_Irfqsxp_con0ljxz8((&result_14.f_0), 0.0);}}
                else {
                  {
                    add_0_I8fahwb_ask5c81m5((&result_14.i_0), (*X60Qii_14));}}
                ;}}
            ;}
          X60Qii_12 = ((NI64)(X60Qii_12 + IL64(1)));}
        X60Qii_13 = len_6_I1j98r6_ans73xenm(X60Qx_39);
        if (!(X60Qii_12 < X60Qii_13)) break;}}
    ;
    X60Qii_15: ;}
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_38);
  return result_14;}
Values_0_val65rcmq1 valuesOf_3_val65rcmq1(seq_0_Iflf8jf1_con0ljxz8 x_3){
  Values_0_val65rcmq1 result_15;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_488 = (&(*(&result_15)).shape_0);
        {
          (*sX60Qh_488).len_0 = IL64(0);
          (*sX60Qh_488).data_0 = NIM_NIL;
          returnLabelX60Qh_489: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_490 = (&(*(&result_15)).f_0);
        {
          (*sX60Qh_490).len_0 = IL64(0);
          (*sX60Qh_490).data_0 = NIM_NIL;
          returnLabelX60Qh_491: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_492 = (&(*(&result_15)).i_0);
        {
          (*sX60Qh_492).len_0 = IL64(0);
          (*sX60Qh_492).data_0 = NIM_NIL;
          returnLabelX60Qh_493: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_494 = (&(*(&result_15)).u_0);
        {
          (*sX60Qh_494).len_0 = IL64(0);
          (*sX60Qh_494).data_0 = NIM_NIL;
          returnLabelX60Qh_495: ;}}
      returnLabelX60Qh_487: ;}}
  NI64 X60Qx_42;
  {
    {
      X60Qx_42 = x_3.len_0;
      returnLabelX60Qh_498: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_43 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      X60Qx_42}}
  );
  {
    {
      {
        {
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_512 = (&(*(&result_15)).shape_0);
            {
              (*sX60Qh_512).len_0 = IL64(0);
              (*sX60Qh_512).data_0 = NIM_NIL;
              returnLabelX60Qh_513: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_514 = (&(*(&result_15)).f_0);
            {
              (*sX60Qh_514).len_0 = IL64(0);
              (*sX60Qh_514).data_0 = NIM_NIL;
              returnLabelX60Qh_515: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_516 = (&(*(&result_15)).i_0);
            {
              (*sX60Qh_516).len_0 = IL64(0);
              (*sX60Qh_516).data_0 = NIM_NIL;
              returnLabelX60Qh_517: ;}}
          {
            seq_0_Ijmiee61_con0ljxz8* sX60Qh_518 = (&(*(&result_15)).u_0);
            {
              (*sX60Qh_518).len_0 = IL64(0);
              (*sX60Qh_518).data_0 = NIM_NIL;
              returnLabelX60Qh_519: ;}}
          returnLabelX60Qh_511: ;}}
      seq_0_Izimvvd1_ans73xenm X60QxX60Qh_502;
      {
        {
          X60QxX60Qh_502 = (seq_0_Izimvvd1_ans73xenm){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_525: ;}}
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_503;
      {
        {
          X60QxX60Qh_503 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_538: ;}}
      seq_0_Ijmiee61_con0ljxz8 X60QxX60Qh_504;
      {
        {
          X60QxX60Qh_504 = (seq_0_Ijmiee61_con0ljxz8){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_551: ;}}
      seq_0_Izimvvd1_ans73xenm X60QtmpX60Qh_505 = X60QxX60Qh_502;
      seq_0_Iotb7mc_alg6wab0a X60QtmpX60Qh_506 = X60QxX60Qh_503;
      seq_0_Ijmiee61_con0ljxz8 X60QtmpX60Qh_507 = X60QxX60Qh_504;
      seq_0_Iotb7mc_alg6wab0a X60QxcX60Qh_508;
      {
        {
          NI64 X60QxX60Qh_561;
          {
            {
              X60QxX60Qh_561 = X60Qx_43.len_0;
              returnLabelX60Qh_567: ;}}
          {
            {
              if  (X60QxX60Qh_561 == IL64(0)) {
                X60QxcX60Qh_508 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_561, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_570 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(X60QxX60Qh_561);
                void* X60QxX60Qh_571 = alloc_1_sysvq0asl(memSizeX60Qh_570);
                X60QxcX60Qh_508 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_561, .data_0 = ((NI64*)X60QxX60Qh_571)}
                ;
                if  ((!(X60QxcX60Qh_508.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_572 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxcX60Qh_508.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_570);}
                ;}
              ;
              returnLabelX60Qh_573: ;}}
          NI64 iX60Qh_562 = IL64(0);
          if  (iX60Qh_562 < X60QxcX60Qh_508.len_0) {
            while  (NIM_TRUE) {
              X60QxcX60Qh_508.data_0[iX60Qh_562] = X60Qx_43.data_0[iX60Qh_562];
              iX60Qh_562 = ((NI64)(iX60Qh_562 + IL64(1)));
              if (!(iX60Qh_562 < X60QxcX60Qh_508.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_563: ;
          returnLabelX60Qh_564: ;}}
      result_15 = (Values_0_val65rcmq1){
        .dtype_0 = IL64(0), .shape_0 = X60QxcX60Qh_508, .f_0 = X60QtmpX60Qh_505, .i_0 = X60QtmpX60Qh_506, .u_0 = X60QtmpX60Qh_507}
      ;
      returnLabelX60Qh_509: ;}}
  openArray_0_Ijejnmx1_funtz6gny X60Qx_44;
  {
    {
      NB8* X60QxX60Qh_576 = rawData_0_Iepkwc91_priyr5l701((*(&x_3)));
      X60Qx_44 = (openArray_0_Ijejnmx1_funtz6gny){
        .a_0 = X60QxX60Qh_576, .len_0 = (*(&x_3)).len_0}
      ;
      returnLabelX60Qh_577: ;}}
  {
    NI64 X60Qii_18 = IL64(0);
    NI64 X60Qii_19 = len_6_Ilkl1th1_funtz6gny(X60Qx_44);
    if  (X60Qii_18 < X60Qii_19) {
      while  (NIM_TRUE) {
        {
          NB8* X60Qii_20 = getQ_11_IutxhhpX60Qbody_0_val65rcmq1(X60Qx_44, X60Qii_18);
          {
            NI64 X60Qii_22;
            if  ((*X60Qii_20)) {
              {
                X60Qii_22 = ((NI64)IL64(1));}}
            else {
              {
                X60Qii_22 = ((NI64)IL64(0));}}
            ;
            add_0_I8fahwb_ask5c81m5((&result_15.i_0), X60Qii_22);}
          X60Qii_18 = ((NI64)(X60Qii_18 + IL64(1)));}
        X60Qii_19 = len_6_Ilkl1th1_funtz6gny(X60Qx_44);
        if (!(X60Qii_18 < X60Qii_19)) break;}}
    ;
    X60Qii_21: ;}
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_43);
  return result_15;}
string_0_sysvq0asl elementText_0_val65rcmq1(Values_0_val65rcmq1* v_3, NI64 k_2){
  string_0_sysvq0asl result_19;
  nimStrWasMoved((&result_19));
  DKind_0_dtyez3dct1 X60Qx_62 = kind_0_dtyez3dct1((*v_3).dtype_0);
  switch (X60Qx_62){
    case IL64(3):
    {
      {
        NF64* X60Qx_63 = getQ_8_Icpmxdm_ans73xenm((&(*v_3).f_0), k_2);
        result_19 = floatText_0_flom3a1441((*X60Qx_63));}}
    break;
    case IL64(0):
    {
      {
        string_0_sysvq0asl X60Qx_64;
        nimStrWasMoved((&X60Qx_64));
        NI64* X60Qx_65 = getQ_8_Ii9b88k_ans73xenm((&(*v_3).i_0), k_2);
        if  ((!((*X60Qx_65) == ((NI64)IL64(0))))) {
          {
            X60Qx_64 = (string_0_sysvq0asl){
              .bytes_0 = 435762131972ull, .more_0 = NIM_NIL}
            ;}}
        else {
          {
            X60Qx_64 = (string_0_sysvq0asl){
              .bytes_0 = 111546413966853ull, .more_0 = NIM_NIL}
            ;}}
        ;
        result_19 = X60Qx_64;}}
    break;
    case IL64(1):
    {
      {
        NI64* X60Qx_66 = getQ_8_Ii9b88k_ans73xenm((&(*v_3).i_0), k_2);
        result_19 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_66));}}
    break;
    case IL64(2):
    {
      {
        NU64* X60Qx_67 = getQ_8_I8n4ets_con0ljxz8((&(*v_3).u_0), k_2);
        result_19 = dollarQ_7_Ix3x1fs_cpuy20tdr1((*X60Qx_67));}}
    break;
    case IL64(4):
    {
      {
        NF64* X60Qx_68 = getQ_8_Icpmxdm_ans73xenm((&(*v_3).f_0), ((NI64)(IL64(2) * k_2)));
        NF64* X60Qx_69 = getQ_8_Icpmxdm_ans73xenm((&(*v_3).f_0), ((NI64)(((NI64)(IL64(2) * k_2)) + IL64(1))));
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_70 = complex_1_comvc20t91((*X60Qx_68), (*X60Qx_69));
        result_19 = dollarQ_0_comvc20t91(X60Qx_70);}}
    break;}
  return result_19;}
string_0_sysvq0asl nestedText_0_val65rcmq1(Values_0_val65rcmq1* v_4, NI64 axis_0, NI64* start_0){
  string_0_sysvq0asl result_20;
  nimStrWasMoved((&result_20));
  NI64 X60Qx_71 = len_3_I12oavy1_alg6wab0a((*v_4).shape_0);
  if  (axis_0 == X60Qx_71) {
    {
      result_20 = elementText_0_val65rcmq1((&(*v_4)), (*start_0));
      (*start_0) = ((NI64)((*start_0) + IL64(1)));}}
  else {
    {
      result_20 = (string_0_sysvq0asl){
        .bytes_0 = 23297ull, .more_0 = NIM_NIL}
      ;
      NI64 k_6 = IL64(0);
      NI64* X60Qx_72 = getQ_8_Ii9b88k_ans73xenm((&(*v_4).shape_0), axis_0);
      if  (k_6 < (*X60Qx_72)) {
        while  (NIM_TRUE) {
          {
            if  (IL64(0) < k_6) {
              {
                add_2_sysvq0asl((&result_20), (string_0_sysvq0asl){
                  .bytes_0 = 2108418ull, .more_0 = NIM_NIL}
                );}}
            ;
            string_0_sysvq0asl X60Qx_73 = nestedText_0_val65rcmq1((&(*v_4)), ((NI64)(axis_0 + IL64(1))), start_0);
            add_2_sysvq0asl((&result_20), X60Qx_73);
            k_6 = ((NI64)(k_6 + IL64(1)));
            nimStrDestroy(X60Qx_73);}
          X60Qx_72 = getQ_8_Ii9b88k_ans73xenm((&(*v_4).shape_0), axis_0);
          if (!(k_6 < (*X60Qx_72))) break;}}
      ;
      XC2QXB4Qlx_1: ;
      add_2_sysvq0asl((&result_20), (string_0_sysvq0asl){
        .bytes_0 = 23809ull, .more_0 = NIM_NIL}
      );}}
  ;
  return result_20;}
string_0_sysvq0asl dollarQ_0_val65rcmq1(Values_0_val65rcmq1* v_5){
  string_0_sysvq0asl result_21;
  nimStrWasMoved((&result_21));
  NI64 start_1 = IL64(0);
  result_21 = nestedText_0_val65rcmq1((&(*v_5)), IL64(0), (&start_1));
  return result_21;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_val65rcmq1(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_13, NI64 idxX60Qb_4){
  NI64* result_63;
  result_63 = (&xX60Qb_13.a_0[idxX60Qb_4]);
  return result_63;}
static inline NF64* getQ_11_In0lw1jX60Qbody_0_val65rcmq1(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_14, NI64 idxX60Qb_5){
  NF64* result_71;
  result_71 = (&xX60Qb_14.a_0[idxX60Qb_5]);
  return result_71;}
static inline NB8* getQ_11_IutxhhpX60Qbody_0_val65rcmq1(openArray_0_Ijejnmx1_funtz6gny xX60Qb_16, NI64 idxX60Qb_7){
  NB8* result_90;
  result_90 = (&xX60Qb_16.a_0[idxX60Qb_7]);
  return result_90;}
void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0){
  {
    seq_0_Ijmiee61_con0ljxz8 sX60Qh_1151 = (*dest_0).u_0;
    {
      if  ((!(sX60Qh_1151.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1152 = IL64(0);
          XC2QXB4QlxX60Qh_1153: ;
          NB8 fencedX60Qh_1154;
          {
            {
              fencedX60Qh_1154 = NIM_FALSE;
              returnLabelX60Qh_1157: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1151.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1154);}}
      ;
      returnLabelX60Qh_1155: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1158 = (*dest_0).i_0;
    {
      if  ((!(sX60Qh_1158.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1159 = IL64(0);
          XC2QXB4QlxX60Qh_1160: ;
          NB8 fencedX60Qh_1161;
          {
            {
              fencedX60Qh_1161 = NIM_FALSE;
              returnLabelX60Qh_1164: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1158.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1161);}}
      ;
      returnLabelX60Qh_1162: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_1165 = (*dest_0).f_0;
    {
      if  ((!(sX60Qh_1165.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1166 = IL64(0);
          XC2QXB4QlxX60Qh_1167: ;
          NB8 fencedX60Qh_1168;
          {
            {
              fencedX60Qh_1168 = NIM_FALSE;
              returnLabelX60Qh_1171: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1165.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1168);}}
      ;
      returnLabelX60Qh_1169: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1172 = (*dest_0).shape_0;
    {
      if  ((!(sX60Qh_1172.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1173 = IL64(0);
          XC2QXB4QlxX60Qh_1174: ;
          NB8 fencedX60Qh_1175;
          {
            {
              fencedX60Qh_1175 = NIM_FALSE;
              returnLabelX60Qh_1178: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1172.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1175);}}
      ;
      returnLabelX60Qh_1176: ;}}}
void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1179 = (&(*dest_0).shape_0);
    {
      (*sX60Qh_1179).len_0 = IL64(0);
      (*sX60Qh_1179).data_0 = NIM_NIL;
      returnLabelX60Qh_1180: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_1181 = (&(*dest_0).f_0);
    {
      (*sX60Qh_1181).len_0 = IL64(0);
      (*sX60Qh_1181).data_0 = NIM_NIL;
      returnLabelX60Qh_1182: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1183 = (&(*dest_0).i_0);
    {
      (*sX60Qh_1183).len_0 = IL64(0);
      (*sX60Qh_1183).data_0 = NIM_NIL;
      returnLabelX60Qh_1184: ;}}
  {
    seq_0_Ijmiee61_con0ljxz8* sX60Qh_1185 = (&(*dest_0).u_0);
    {
      (*sX60Qh_1185).len_0 = IL64(0);
      (*sX60Qh_1185).data_0 = NIM_NIL;
      returnLabelX60Qh_1186: ;}}}
Values_0_val65rcmq1 eQdupQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* src_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  Values_0_val65rcmq1 dest_0;
  dest_0.dtype_0 = (*src_0).dtype_0;
  seq_0_Iotb7mc_alg6wab0a X60Qx_149;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_1187 = (*src_0).shape_0;
    {
      NI64 X60QxX60Qh_1189;
      {
        {
          X60QxX60Qh_1189 = aX60Qh_1187.len_0;
          returnLabelX60Qh_1195: ;}}
      {
        {
          if  (X60QxX60Qh_1189 == IL64(0)) {
            X60Qx_149 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1189, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1198;
            {
              {
                NI64 X60QconstRefTempX60Qh_1204;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1189, sizeof(NI64), &X60QconstRefTempX60Qh_1204);
                memSizeX60Qh_1198 = X60QconstRefTempX60Qh_1204;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1206;}
                ;
                XC2QXB4QczX60Qh_1205: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1189))) {
                  goto XC2QXB4QceX60Qh_1207;}
                ;
                XC2QXB4QctX60Qh_1206: ;
                {
                  memSizeX60Qh_1198 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1207: ;
                returnLabelX60Qh_1208: ;}}
            void* X60QxX60Qh_1199 = alloc_1_sysvq0asl(memSizeX60Qh_1198);
            X60Qx_149 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1189, .data_0 = ((NI64*)X60QxX60Qh_1199)}
            ;
            if  ((!(X60Qx_149.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1200 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_149.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1198);}
            ;}
          ;
          returnLabelX60Qh_1201: ;}}
      NI64 iX60Qh_1190 = IL64(0);
      if  (iX60Qh_1190 < X60Qx_149.len_0) {
        while  (NIM_TRUE) {
          X60Qx_149.data_0[iX60Qh_1190] = aX60Qh_1187.data_0[iX60Qh_1190];
          iX60Qh_1190 = ((NI64)(iX60Qh_1190 + IL64(1)));
          if (!(iX60Qh_1190 < X60Qx_149.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1191: ;
      returnLabelX60Qh_1192: ;}}
  dest_0.shape_0 = X60Qx_149;
  seq_0_Izimvvd1_ans73xenm X60Qx_150;
  {
    seq_0_Izimvvd1_ans73xenm aX60Qh_1209 = (*src_0).f_0;
    {
      NI64 X60QxX60Qh_1211;
      {
        {
          X60QxX60Qh_1211 = aX60Qh_1209.len_0;
          returnLabelX60Qh_1217: ;}}
      {
        {
          if  (X60QxX60Qh_1211 == IL64(0)) {
            X60Qx_150 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_1211, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1220;
            {
              {
                NI64 X60QconstRefTempX60Qh_1226;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1211, sizeof(NF64), &X60QconstRefTempX60Qh_1226);
                memSizeX60Qh_1220 = X60QconstRefTempX60Qh_1226;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1228;}
                ;
                XC2QXB4QczX60Qh_1227: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1211))) {
                  goto XC2QXB4QceX60Qh_1229;}
                ;
                XC2QXB4QctX60Qh_1228: ;
                {
                  memSizeX60Qh_1220 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1229: ;
                returnLabelX60Qh_1230: ;}}
            void* X60QxX60Qh_1221 = alloc_1_sysvq0asl(memSizeX60Qh_1220);
            X60Qx_150 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_1211, .data_0 = ((NF64*)X60QxX60Qh_1221)}
            ;
            if  ((!(X60Qx_150.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1222 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_150.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1220);}
            ;}
          ;
          returnLabelX60Qh_1223: ;}}
      NI64 iX60Qh_1212 = IL64(0);
      if  (iX60Qh_1212 < X60Qx_150.len_0) {
        while  (NIM_TRUE) {
          X60Qx_150.data_0[iX60Qh_1212] = aX60Qh_1209.data_0[iX60Qh_1212];
          iX60Qh_1212 = ((NI64)(iX60Qh_1212 + IL64(1)));
          if (!(iX60Qh_1212 < X60Qx_150.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1213: ;
      returnLabelX60Qh_1214: ;}}
  dest_0.f_0 = X60Qx_150;
  seq_0_Iotb7mc_alg6wab0a X60Qx_151;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_1231 = (*src_0).i_0;
    {
      NI64 X60QxX60Qh_1233;
      {
        {
          X60QxX60Qh_1233 = aX60Qh_1231.len_0;
          returnLabelX60Qh_1239: ;}}
      {
        {
          if  (X60QxX60Qh_1233 == IL64(0)) {
            X60Qx_151 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1233, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1242;
            {
              {
                NI64 X60QconstRefTempX60Qh_1248;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1233, sizeof(NI64), &X60QconstRefTempX60Qh_1248);
                memSizeX60Qh_1242 = X60QconstRefTempX60Qh_1248;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1250;}
                ;
                XC2QXB4QczX60Qh_1249: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1233))) {
                  goto XC2QXB4QceX60Qh_1251;}
                ;
                XC2QXB4QctX60Qh_1250: ;
                {
                  memSizeX60Qh_1242 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1251: ;
                returnLabelX60Qh_1252: ;}}
            void* X60QxX60Qh_1243 = alloc_1_sysvq0asl(memSizeX60Qh_1242);
            X60Qx_151 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1233, .data_0 = ((NI64*)X60QxX60Qh_1243)}
            ;
            if  ((!(X60Qx_151.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1244 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_151.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1242);}
            ;}
          ;
          returnLabelX60Qh_1245: ;}}
      NI64 iX60Qh_1234 = IL64(0);
      if  (iX60Qh_1234 < X60Qx_151.len_0) {
        while  (NIM_TRUE) {
          X60Qx_151.data_0[iX60Qh_1234] = aX60Qh_1231.data_0[iX60Qh_1234];
          iX60Qh_1234 = ((NI64)(iX60Qh_1234 + IL64(1)));
          if (!(iX60Qh_1234 < X60Qx_151.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1235: ;
      returnLabelX60Qh_1236: ;}}
  dest_0.i_0 = X60Qx_151;
  seq_0_Ijmiee61_con0ljxz8 X60Qx_152;
  {
    seq_0_Ijmiee61_con0ljxz8 aX60Qh_1253 = (*src_0).u_0;
    {
      NI64 X60QxX60Qh_1255;
      {
        {
          X60QxX60Qh_1255 = aX60Qh_1253.len_0;
          returnLabelX60Qh_1261: ;}}
      {
        {
          if  (X60QxX60Qh_1255 == IL64(0)) {
            X60Qx_152 = (seq_0_Ijmiee61_con0ljxz8){
              .len_0 = X60QxX60Qh_1255, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1264;
            {
              {
                NI64 X60QconstRefTempX60Qh_1270;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1255, sizeof(NU64), &X60QconstRefTempX60Qh_1270);
                memSizeX60Qh_1264 = X60QconstRefTempX60Qh_1270;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1272;}
                ;
                XC2QXB4QczX60Qh_1271: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1255))) {
                  goto XC2QXB4QceX60Qh_1273;}
                ;
                XC2QXB4QctX60Qh_1272: ;
                {
                  memSizeX60Qh_1264 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1273: ;
                returnLabelX60Qh_1274: ;}}
            void* X60QxX60Qh_1265 = alloc_1_sysvq0asl(memSizeX60Qh_1264);
            X60Qx_152 = (seq_0_Ijmiee61_con0ljxz8){
              .len_0 = X60QxX60Qh_1255, .data_0 = ((NU64*)X60QxX60Qh_1265)}
            ;
            if  ((!(X60Qx_152.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1266 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_152.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1264);}
            ;}
          ;
          returnLabelX60Qh_1267: ;}}
      NI64 iX60Qh_1256 = IL64(0);
      if  (iX60Qh_1256 < X60Qx_152.len_0) {
        while  (NIM_TRUE) {
          X60Qx_152.data_0[iX60Qh_1256] = aX60Qh_1253.data_0[iX60Qh_1256];
          iX60Qh_1256 = ((NI64)(iX60Qh_1256 + IL64(1)));
          if (!(iX60Qh_1256 < X60Qx_152.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1257: ;
      returnLabelX60Qh_1258: ;}}
  dest_0.u_0 = X60Qx_152;
  return dest_0;}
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
static inline NF64* rawData_0_Io786ja_ask8eew22(seq_0_Izimvvd1_ans73xenm s_12){
  NF64* result_45;
  result_45 = s_12.data_0;
  return result_45;}
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16){
  NI64 result_110;
  result_110 = a_16.len_0;
  return result_110;}
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_3;
  {
    {
      fenced_3 = NIM_FALSE;
      returnLabelX60Qh_481: ;}}
  NI64 L_3 = (*s_55).len_0;
  {
    NI64 X60Qx_2195;
    {
      seq_0_Izimvvd1_ans73xenm sX60Qh_482 = (*s_55);
      {
        if  ((!(sX60Qh_482.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_485 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_482.data_0)));
            X60Qx_2195 = X60QxX60Qh_485;}}
        else {
          {
            X60Qx_2195 = IL64(0);}}
        ;
        returnLabelX60Qh_486: ;}}
    if  ((!(X60Qx_2195 < ((NI64)(((NI64)(L_3 * sizeof(NF64))) + sizeof(NF64)))))) {
      goto X60QL_2194;}
    ;
    {
      NB8 X60Qx_2196;
      {
        {
          NI64 X60QxX60Qh_490;
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_497 = (*s_55);
            {
              if  ((!(sX60Qh_497.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_500 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_497.data_0)));
                  X60QxX60Qh_490 = X60QxX60Qh_500;}}
              else {
                {
                  X60QxX60Qh_490 = IL64(0);}}
              ;
              returnLabelX60Qh_501: ;}}
          NI64 oldCapX60Qh_491 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_490, sizeof(NF64)));
          NI64 newCapX60Qh_492 = recalcCap_0_sysvq0asl(oldCapX60Qh_491, IL64(1));
          NI64 memSizeX60Qh_493;
          {
            {
              NI64 X60QconstRefTempX60Qh_504;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_492, sizeof(NF64), &X60QconstRefTempX60Qh_504);
              memSizeX60Qh_493 = X60QconstRefTempX60Qh_504;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_506;}
              ;
              XC2QXB4QczX60Qh_505: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_492))) {
                goto XC2QXB4QceX60Qh_507;}
              ;
              XC2QXB4QctX60Qh_506: ;
              {
                memSizeX60Qh_493 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_507: ;
              returnLabelX60Qh_508: ;}}
          void* X60QxX60Qh_494 = realloc_1_sysvq0asl(((void*)((void*)(*s_55).data_0)), memSizeX60Qh_493);
          NF64* pX60Qh_495 = ((NF64*)X60QxX60Qh_494);
          if  (pX60Qh_495 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_493);
            X60Qx_2196 = NIM_FALSE;}
          else {
            (*s_55).data_0 = pX60Qh_495;
            X60Qx_2196 = NIM_TRUE;}
          ;
          returnLabelX60Qh_496: ;}}
      if  (X60Qx_2196) {
        goto X60QL_2194;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_3);}
  goto X60QL_2193;
  X60QL_2194: ;
  {
    (*s_55).data_0[L_3] = elem_14;
    NI64* X60Qdesugar_3 = (&(*s_55).len_0);
    (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_3);}
  X60QL_2193: ;}
static inline NI64* rawData_0_I9jwclu_ans73xenm(seq_0_Iotb7mc_alg6wab0a s_21){
  NI64* result_77;
  result_77 = s_21.data_0;
  return result_77;}
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25){
  NI64 result_72;
  result_72 = a_25.len_0;
  return result_72;}
static inline void add_0_I388oob1_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_57, NU64 elem_15){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_4;
  {
    {
      fenced_4 = NIM_FALSE;
      returnLabelX60Qh_510: ;}}
  NI64 L_4 = (*s_57).len_0;
  {
    NI64 X60Qx_2199;
    {
      seq_0_Ijmiee61_con0ljxz8 sX60Qh_511 = (*s_57);
      {
        if  ((!(sX60Qh_511.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_514 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_511.data_0)));
            X60Qx_2199 = X60QxX60Qh_514;}}
        else {
          {
            X60Qx_2199 = IL64(0);}}
        ;
        returnLabelX60Qh_515: ;}}
    if  ((!(X60Qx_2199 < ((NI64)(((NI64)(L_4 * sizeof(NU64))) + sizeof(NU64)))))) {
      goto X60QL_2198;}
    ;
    {
      NB8 X60Qx_2200;
      {
        {
          NI64 X60QxX60Qh_519;
          {
            seq_0_Ijmiee61_con0ljxz8 sX60Qh_526 = (*s_57);
            {
              if  ((!(sX60Qh_526.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_529 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_526.data_0)));
                  X60QxX60Qh_519 = X60QxX60Qh_529;}}
              else {
                {
                  X60QxX60Qh_519 = IL64(0);}}
              ;
              returnLabelX60Qh_530: ;}}
          NI64 oldCapX60Qh_520 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_519, sizeof(NU64)));
          NI64 newCapX60Qh_521 = recalcCap_0_sysvq0asl(oldCapX60Qh_520, IL64(1));
          NI64 memSizeX60Qh_522;
          {
            {
              NI64 X60QconstRefTempX60Qh_533;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_521, sizeof(NU64), &X60QconstRefTempX60Qh_533);
              memSizeX60Qh_522 = X60QconstRefTempX60Qh_533;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_535;}
              ;
              XC2QXB4QczX60Qh_534: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_521))) {
                goto XC2QXB4QceX60Qh_536;}
              ;
              XC2QXB4QctX60Qh_535: ;
              {
                memSizeX60Qh_522 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_536: ;
              returnLabelX60Qh_537: ;}}
          void* X60QxX60Qh_523 = realloc_1_sysvq0asl(((void*)((void*)(*s_57).data_0)), memSizeX60Qh_522);
          NU64* pX60Qh_524 = ((NU64*)X60QxX60Qh_523);
          if  (pX60Qh_524 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_522);
            X60Qx_2200 = NIM_FALSE;}
          else {
            (*s_57).data_0 = pX60Qh_524;
            X60Qx_2200 = NIM_TRUE;}
          ;
          returnLabelX60Qh_525: ;}}
      if  (X60Qx_2200) {
        goto X60QL_2198;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_4);}
  goto X60QL_2197;
  X60QL_2198: ;
  {
    (*s_57).data_0[L_4] = elem_15;
    NI64* X60Qdesugar_4 = (&(*s_57).len_0);
    (*X60Qdesugar_4) = ((NI64)((*X60Qdesugar_4) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_4);}
  X60QL_2197: ;}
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
static inline NB8* rawData_0_Iepkwc91_priyr5l701(seq_0_Iflf8jf1_con0ljxz8 s_42){
  NB8* result_62;
  result_62 = s_42.data_0;
  return result_62;}
static inline NI64 len_6_Ilkl1th1_funtz6gny(openArray_0_Ijejnmx1_funtz6gny a_50){
  NI64 result_391;
  result_391 = a_50.len_0;
  return result_391;}
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3){
  if  ((!(i_3 < (*s_5).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_3))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NF64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_5))).data_0[i_3]);
      returnLabelX60Qh_1153: ;}}
  return resultX60Qwres_0;}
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
static inline NU64* getQ_8_I8n4ets_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_70, NI64 i_13){
  if  ((!(i_13 < (*s_70).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_13))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NU64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_70))).data_0[i_13]);
      returnLabelX60Qh_742: ;}}
  return resultX60Qwres_0;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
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
