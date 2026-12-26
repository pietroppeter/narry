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
#include <string.h>
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
typedef struct X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1{
  NF64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
extern NF64 exp_1_exphgqim9(NF64 x_1);
extern NF64 log1p_1_exphgqim9(NF64 x_9);
static inline NF64 power_1_matw3z3tk1(NF64 x_0, NF64 y_0);
extern NF64 arctan2_1_trie5hbg31(NF64 y_4, NF64 x_32);
extern NF64 hypot_1_powl74wog(NF64 x_13, NF64 y_3);
static inline NB8 hasMinus_0_matw3z3tk1(NF64 x_1);
static inline NF64 withSignOf_0_matw3z3tk1(NF64 x_2, NF64 y_1);
extern NF64 mod_1_rou5f6hwp(NF64 x_27, NF64 y_5);
static inline NF64 toSingle_0_sincritmb(NF64 x_0);
static inline NF64 floor_1_rou5f6hwp(NF64 x_15);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline NF64 ceil_1_rou5f6hwp(NF64 x_17);
static inline NF64 trunc_1_rou5f6hwp(NF64 x_19);
extern NF64 ln_1_exphgqim9(NF64 x_3);
extern NF64 sin_1_trie5hbg31(NF64 x_18);
extern NF64 cos_1_trie5hbg31(NF64 x_20);
extern NF64 tan_1_trie5hbg31(NF64 x_24);
extern NF64 arcsin_1_trie5hbg31(NF64 x_26);
extern NF64 arccos_1_trie5hbg31(NF64 x_28);
extern NF64 arctan_1_trie5hbg31(NF64 x_30);
extern NF64 sinh_1_hypdm0qpw1(NF64 x_5);
extern NF64 cosh_1_hypdm0qpw1(NF64 x_7);
extern NF64 tanh_1_hypdm0qpw1(NF64 x_9);
extern NF64 arcsinh_1_hypdm0qpw1(NF64 x_11);
extern NF64 arccosh_1_hypdm0qpw1(NF64 x_13);
extern NF64 arctanh_1_hypdm0qpw1(NF64 x_15);
extern NF64 expm1_0_hypdm0qpw1(NF64 x_0);
extern NF64 log2_1_exphgqim9(NF64 x_5);
extern NF64 log10_1_exphgqim9(NF64 x_7);
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94);
static inline NI64 nimCheckDiv(NI64 d_0);
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102);
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern Values_0_val65rcmq1 eQdupQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* src_0);
extern Values_0_val65rcmq1 emptyValues_0_val65rcmq1(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_1);
extern NI64 bits_0_dtyez3dct1(DType_0_dtyez3dct1 d_2);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern NI64 len_0_val65rcmq1(Values_0_val65rcmq1* v_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
static inline void add_0_I388oob1_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_57, NU64 elem_15);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline NU64* getQ_8_I8n4ets_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_70, NI64 i_13);
extern NF64 pow_1_powl74wog(NF64 x_11, NF64 y_1);
extern NF64 copySign_1_rou5f6hwp(NF64 x_7, NF64 y_1);
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I15124207755776150609_kerwu16of = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is not here for "}
;
LongString_0_sysvq0asl const strlit_0_I15550332963548609279_kerwu16of = {
  .fullLen_0 = IL64(40), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the loops on Values are for real numbers"}
;
NF64 logAddExp_0_kerwu16of(NF64 a_0, NF64 b_0){
  NF64 result_0;
  if  (a_0 == b_0) {
    {
      result_0 = ((NF64)(a_0 + 0.6931471805599453));}}
  else {
    {
      NF64 apart_0 = ((NF64)(a_0 - b_0));
      if  (0.0 < apart_0) {
        {
          NF64 X60Qx_0 = exp_1_exphgqim9(((NF64)- apart_0));
          NF64 X60Qx_1 = log1p_1_exphgqim9(X60Qx_0);
          result_0 = ((NF64)(a_0 + X60Qx_1));}}
      else {
        {
          if  (apart_0 <= 0.0) {
            {
              NF64 X60Qx_2 = exp_1_exphgqim9(apart_0);
              NF64 X60Qx_3 = log1p_1_exphgqim9(X60Qx_2);
              result_0 = ((NF64)(b_0 + X60Qx_3));}}
          else {
            {
              result_0 = apart_0;}}
          ;}}
      ;}}
  ;
  return result_0;}
static inline NF64 binaryFloat_0_kerwu16of(BinaryOp_0_opsouyxpu op_0, NF64 a_1, NF64 b_1){
  NF64 result_1;
  switch (op_0){
    case IL64(0):
    {
      {
        result_1 = ((NF64)(a_1 + b_1));}}
    break;
    case IL64(1):
    {
      {
        result_1 = ((NF64)(a_1 - b_1));}}
    break;
    case IL64(2):
    {
      {
        result_1 = ((NF64)(a_1 * b_1));}}
    break;
    case IL64(3):
    {
      {
        result_1 = ((NF64)(a_1 / b_1));}}
    break;
    case IL64(12):
    {
      {
        NF64 X60Qx_4;
        if  (b_1 < a_1) {
          goto XC2QXB4Qct_1;}
        ;
        XC2QXB4Qcz_4: ;
        if  (a_1 == a_1) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qct_1: ;
        {
          X60Qx_4 = a_1;}
        goto XC2QXB4Qce_2;
        XC2QXB4Qcl_3: ;
        {
          X60Qx_4 = b_1;}
        XC2QXB4Qce_2: ;
        result_1 = X60Qx_4;}}
    break;
    case IL64(13):
    {
      {
        NF64 X60Qx_5;
        if  (a_1 < b_1) {
          goto XC2QXB4Qct_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  (a_1 == a_1) {
          goto XC2QXB4Qcl_7;}
        ;
        XC2QXB4Qct_5: ;
        {
          X60Qx_5 = a_1;}
        goto XC2QXB4Qce_6;
        XC2QXB4Qcl_7: ;
        {
          X60Qx_5 = b_1;}
        XC2QXB4Qce_6: ;
        result_1 = X60Qx_5;}}
    break;
    case IL64(14):
    {
      {
        result_1 = power_1_matw3z3tk1(a_1, b_1);}}
    break;
    case IL64(15):
    {
      {
        result_1 = arctan2_1_trie5hbg31(a_1, b_1);}}
    break;
    case IL64(16):
    {
      {
        result_1 = hypot_1_powl74wog(a_1, b_1);}}
    break;
    case IL64(17):
    {
      {
        result_1 = logAddExp_0_kerwu16of(a_1, b_1);}}
    break;
    case IL64(18):
    {
      {
        NF64 X60Qx_6;
        NB8 X60Qx_7 = hasMinus_0_matw3z3tk1(b_1);
        if  (X60Qx_7) {
          {
            X60Qx_6 = -1.0;}}
        else {
          {
            X60Qx_6 = 1.0;}}
        ;
        result_1 = withSignOf_0_matw3z3tk1(a_1, X60Qx_6);}}
    break;
    default:
    {
      {
        result_1 = 0.0;}}
    break;}
  return result_1;}
NF64 floorDivideFloat_0_kerwu16of(NF64 a_2, NF64 b_2, NB8 single_0){
  NF64 result_2;
  if  (b_2 == 0.0) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(a_2 == a_2))) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  (b_2 == b_2) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_2 = ((NF64)(a_2 / b_2));
    return result_2;}
  XC2QXB4Qce_2: ;
  NF64 rest_0 = mod_1_rou5f6hwp(a_2, b_2);
  NF64 quotient_0 = ((NF64)(a_2 - rest_0));
  if  (single_0) {
    {
      quotient_0 = toSingle_0_sincritmb(quotient_0);}}
  ;
  quotient_0 = ((NF64)(quotient_0 / b_2));
  if  (single_0) {
    {
      quotient_0 = toSingle_0_sincritmb(quotient_0);}}
  ;
  if  (rest_0 == 0.0) {
    goto XC2QXB4Qce_6;}
  ;
  XC2QXB4Qcz_7: ;
  if  ((b_2 < 0.0) == (rest_0 < 0.0)) {
    goto XC2QXB4Qce_6;}
  ;
  XC2QXB4Qct_5: ;
  {
    quotient_0 = ((NF64)(quotient_0 - 1.0));}
  XC2QXB4Qce_6: ;
  if  ((!(quotient_0 == 0.0))) {
    {
      result_2 = floor_1_rou5f6hwp(quotient_0);
      if  (0.5 < ((NF64)(quotient_0 - result_2))) {
        {
          result_2 = ((NF64)(result_2 + 1.0));}}
      ;}}
  else {
    {
      result_2 = 0.0;
      NB8 X60Qx_8 = hasMinus_0_matw3z3tk1(((NF64)(a_2 / b_2)));
      if  (X60Qx_8) {
        {
          result_2 = -0.0;}}
      ;}}
  ;
  return result_2;}
NF64 remainderFloat_0_kerwu16of(NF64 a_3, NF64 b_3, NB8 single_1){
  NF64 result_3;
  result_3 = mod_1_rou5f6hwp(a_3, b_3);
  if  (b_3 == 0.0) {
    {
      return result_3;}}
  ;
  if  ((!(result_3 == 0.0))) {
    {
      if  ((!((b_3 < 0.0) == (result_3 < 0.0)))) {
        {
          result_3 = ((NF64)(result_3 + b_3));}}
      ;}}
  else {
    {
      NB8 X60Qx_9 = hasMinus_0_matw3z3tk1(b_3);
      if  (X60Qx_9) {
        {
          result_3 = -0.0;}}
      else {
        {
          result_3 = 0.0;}}
      ;}}
  ;
  if  (single_1) {
    {
      result_3 = toSingle_0_sincritmb(result_3);}}
  ;
  return result_3;}
NF64 nextAfterFloat_0_kerwu16of(NF64 a_4, NF64 b_4, NB8 single_2){
  NF64 result_4;
  if  ((!(a_4 == a_4))) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  (b_4 == b_4) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_4 = ((NF64)(a_4 + b_4));
    return result_4;}
  XC2QXB4Qce_2: ;
  if  (a_4 == b_4) {
    {
      return b_4;}}
  ;
  NF64 infinity_0 = ((NF64)(1.0 / 0.0));
  NF64 X60Qx_10;
  if  (a_4 < 0.0) {
    {
      X60Qx_10 = ((NF64)- a_4);}}
  else {
    {
      X60Qx_10 = a_4;}}
  ;
  NF64 size_0 = X60Qx_10;
  NB8 X60Qx_11;
  if  (a_4 == 0.0) {
    {
      X60Qx_11 = NIM_TRUE;}}
  else {
    {
      X60Qx_11 = ((a_4 < b_4) == (0.0 < a_4));}}
  ;
  NB8 away_0 = X60Qx_11;
  if  (size_0 == infinity_0) {
    {
      NF64 X60Qx_12;
      if  (single_2) {
        {
          X60Qx_12 = 3.4028234663852886e+38;}}
      else {
        {
          X60Qx_12 = 1.7976931348623157e+308;}}
      ;
      result_4 = X60Qx_12;}}
  else {
    {
      if  (single_2) {
        {
          if  (size_0 < 2.350988701644575e-38) {
            {
              NF64 X60Qx_13;
              if  (away_0) {
                {
                  X60Qx_13 = ((NF64)(size_0 + 1.401298464324817e-45));}}
              else {
                {
                  X60Qx_13 = ((NF64)(size_0 - 1.401298464324817e-45));}}
              ;
              result_4 = X60Qx_13;}}
          else {
            {
              NF64 step_0 = ((NF64)(size_0 * ((NF64)5.960465188081798e-8)));
              NF64 X60Qx_14;
              if  (away_0) {
                {
                  X60Qx_14 = ((NF64)(size_0 + step_0));}}
              else {
                {
                  X60Qx_14 = ((NF64)(size_0 - step_0));}}
              ;
              result_4 = toSingle_0_sincritmb(X60Qx_14);}}
          ;}}
      else {
        {
          NF64 X60Qx_15;
          if  (away_0) {
            {
              X60Qx_15 = 1.0;}}
          else {
            {
              X60Qx_15 = -1.0;}}
          ;
          NF64 up_0 = X60Qx_15;
          if  (2.004168360008973e-292 <= size_0) {
            {
              result_4 = ((NF64)(size_0 + ((NF64)(up_0 * ((NF64)(size_0 * ((NF64)1.1102230246251568e-16)))))));}}
          else {
            {
              if  (size_0 < 4.450147717014403e-308) {
                {
                  result_4 = ((NF64)(size_0 + ((NF64)(up_0 * 5e-324))));}}
              else {
                {
                  NF64 large_0 = ((NF64)(size_0 / 1.1102230246251565e-16));
                  result_4 = ((NF64)(((NF64)(large_0 + ((NF64)(up_0 * ((NF64)(large_0 * ((NF64)1.1102230246251568e-16))))))) * 1.1102230246251565e-16));}}
              ;}}
          ;}}
      ;}}
  ;
  if  (a_4 < 0.0) {
    goto XC2QXB4Qct_4;}
  ;
  XC2QXB4Qcz_6: ;
  if  ((!(a_4 == 0.0))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qcz_7: ;
  if  ((!(b_4 < 0.0))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qct_4: ;
  {
    result_4 = ((NF64)- result_4);}
  XC2QXB4Qce_5: ;
  return result_4;}
static inline NF64 roundHalfEven_0_kerwu16of(NF64 a_5){
  NF64 result_5;
  NF64 size_1 = abs_1_sysvq0asl(a_5);
  NF64 whole_0 = ((NF64)(((NF64)(size_1 + 4503599627370496.0)) - 4503599627370496.0));
  NF64 X60Qx_16;
  if  (size_1 < 4503599627370496.0) {
    {
      X60Qx_16 = whole_0;}}
  else {
    {
      X60Qx_16 = size_1;}}
  ;
  result_5 = withSignOf_0_matw3z3tk1(X60Qx_16, a_5);
  return result_5;}
static inline NF64 unaryFloat_0_kerwu16of(UnaryOp_0_opsouyxpu op_1, NF64 a_6){
  NF64 result_6;
  switch (op_1){
    case IL64(0):
    {
      {
        result_6 = ((NF64)- a_6);}}
    break;
    case IL64(32):
    {
      {
        result_6 = a_6;}}
    break;
    case IL64(1):
    {
      {
        NF64 X60Qx_17;
        if  (0.0 < a_6) {
          {
            X60Qx_17 = a_6;}}
        else {
          {
            X60Qx_17 = ((NF64)(0.0 - a_6));}}
        ;
        result_6 = X60Qx_17;}}
    break;
    case IL64(2):
    {
      {
        result_6 = __builtin_sqrt(a_6);}}
    break;
    case IL64(3):
    {
      {
        result_6 = floor_1_rou5f6hwp(a_6);}}
    break;
    case IL64(4):
    {
      {
        result_6 = ceil_1_rou5f6hwp(a_6);}}
    break;
    case IL64(5):
    {
      {
        result_6 = trunc_1_rou5f6hwp(a_6);}}
    break;
    case IL64(6):
    {
      {
        result_6 = exp_1_exphgqim9(a_6);}}
    break;
    case IL64(7):
    {
      {
        result_6 = ln_1_exphgqim9(a_6);}}
    break;
    case IL64(8):
    {
      {
        result_6 = sin_1_trie5hbg31(a_6);}}
    break;
    case IL64(9):
    {
      {
        result_6 = cos_1_trie5hbg31(a_6);}}
    break;
    case IL64(11):
    {
      {
        result_6 = roundHalfEven_0_kerwu16of(a_6);}}
    break;
    case IL64(16):
    {
      {
        NF64 X60Qx_18;
        if  (0.0 < a_6) {
          {
            X60Qx_18 = 1.0;}}
        else {
          {
            if  (a_6 < 0.0) {
              {
                X60Qx_18 = -1.0;}}
            else {
              {
                if  (a_6 == 0.0) {
                  {
                    X60Qx_18 = 0.0;}}
                else {
                  {
                    X60Qx_18 = a_6;}}
                ;}}
            ;}}
        ;
        result_6 = X60Qx_18;}}
    break;
    case IL64(17):
    {
      {
        result_6 = tan_1_trie5hbg31(a_6);}}
    break;
    case IL64(18):
    {
      {
        result_6 = arcsin_1_trie5hbg31(a_6);}}
    break;
    case IL64(19):
    {
      {
        result_6 = arccos_1_trie5hbg31(a_6);}}
    break;
    case IL64(20):
    {
      {
        result_6 = arctan_1_trie5hbg31(a_6);}}
    break;
    case IL64(21):
    {
      {
        result_6 = sinh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(22):
    {
      {
        result_6 = cosh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(23):
    {
      {
        result_6 = tanh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(24):
    {
      {
        result_6 = arcsinh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(25):
    {
      {
        NF64 X60Qx_19;
        if  (a_6 < 1.0) {
          {
            X60Qx_19 = NAN;}}
        else {
          {
            NF64 X60Qx_20 = arccosh_1_hypdm0qpw1(a_6);
            X60Qx_19 = X60Qx_20;}}
        ;
        result_6 = X60Qx_19;}}
    break;
    case IL64(26):
    {
      {
        result_6 = arctanh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(27):
    {
      {
        result_6 = expm1_0_hypdm0qpw1(a_6);}}
    break;
    case IL64(28):
    {
      {
        result_6 = log1p_1_exphgqim9(a_6);}}
    break;
    case IL64(29):
    {
      {
        result_6 = log2_1_exphgqim9(a_6);}}
    break;
    case IL64(30):
    {
      {
        result_6 = log10_1_exphgqim9(a_6);}}
    break;
    case IL64(33):
    {
      {
        result_6 = ((NF64)(1.0 / a_6));}}
    break;
    case IL64(10):
    case IL64(12):
    case IL64(13):
    case IL64(14):
    case IL64(15):
    case IL64(31):
    case IL64(34):
    case IL64(35):
    case IL64(36):
    {
      {
        result_6 = 0.0;}}
    break;}
  return result_6;}
static inline NB8 askFloat_0_kerwu16of(UnaryOp_0_opsouyxpu op_2, NF64 a_7){
  NB8 result_7;
  if  (op_2 == IL64(12)) {
    {
      result_7 = (!(a_7 == a_7));}}
  else {
    {
      if  (op_2 == IL64(14)) {
        {
          NF64 X60Qx_21 = abs_1_sysvq0asl(a_7);
          result_7 = (X60Qx_21 == INF);}}
      else {
        {
          if  (op_2 == IL64(15)) {
            {
              result_7 = hasMinus_0_matw3z3tk1(a_7);}}
          else {
            {
              result_7 = (((NF64)(a_7 - a_7)) == 0.0);}}
          ;}}
      ;}}
  ;
  return result_7;}
static inline NI64 wrapSigned_0_kerwu16of(NI64 x_0, NI64 bits_1){
  NI64 result_9;
  if  (bits_1 == IL64(64)) {
    {
      return x_0;}}
  ;
  NI64 span_0;
  {
    {
      if  (bits_1 == IL64(8)) {
        {
          span_0 = ((NI64)IL64(256));}}
      else {
        {
          if  (bits_1 == IL64(16)) {
            {
              span_0 = ((NI64)IL64(65536));}}
          else {
            {
              if  (bits_1 == IL64(32)) {
                {
                  span_0 = ((NI64)IL64(4294967296));}}
              else {
                {
                  span_0 = ((NI64)IL64(2));}}
              ;}}
          ;}}
      ;
      returnLabelX60Qh_3: ;}}
  NI64 half_0 = ((NI64)(span_0 / ((NI64)IL64(2))));
  NI64 X60Qx_22 = plusQpercentQ_3_sysvq0asl(x_0, half_0);
  NI64 X60Qxc_0 = nimCheckDiv(((NI64)span_0));
  result_9 = ((NI64)_Qlengc_smod64(X60Qx_22, ((NI64)X60Qxc_0)));
  if  (result_9 < ((NI64)IL64(0))) {
    {
      result_9 = ((NI64)(result_9 + span_0));}}
  ;
  result_9 = ((NI64)(result_9 - half_0));
  return result_9;}
NI64 powerSigned_0_kerwu16of(NI64 a_8, NI64 b_5, NI64 bits_2){
  NI64 result_10;
  result_10 = ((NI64)IL64(1));
  NI64 square_0 = a_8;
  NI64 left_0 = b_5;
  if  (((NI64)IL64(0)) < left_0) {
    while  (NIM_TRUE) {
      {
        if  (((NI64)(left_0 % ((NI64)IL64(2)))) == ((NI64)IL64(1))) {
          {
            NI64 X60Qx_23 = starQpercentQ_3_sysvq0asl(result_10, square_0);
            {
              {
                NI64 resultX60Qh_6;
                if  (bits_2 == IL64(64)) {
                  {
                    result_10 = X60Qx_23;
                    goto returnLabelX60Qh_11;}}
                ;
                NI64 spanX60Qh_7;
                {
                  {
                    if  (bits_2 == IL64(8)) {
                      {
                        spanX60Qh_7 = ((NI64)IL64(256));}}
                    else {
                      {
                        if  (bits_2 == IL64(16)) {
                          {
                            spanX60Qh_7 = ((NI64)IL64(65536));}}
                        else {
                          {
                            if  (bits_2 == IL64(32)) {
                              {
                                spanX60Qh_7 = ((NI64)IL64(4294967296));}}
                            else {
                              {
                                spanX60Qh_7 = ((NI64)IL64(2));}}
                            ;}}
                        ;}}
                    ;
                    returnLabelX60Qh_14: ;}}
                NI64 halfX60Qh_8 = ((NI64)(spanX60Qh_7 / ((NI64)IL64(2))));
                NI64 X60QxX60Qh_9 = plusQpercentQ_3_sysvq0asl(X60Qx_23, halfX60Qh_8);
                NI64 X60QxcX60Qh_10 = nimCheckDiv(((NI64)spanX60Qh_7));
                resultX60Qh_6 = ((NI64)_Qlengc_smod64(X60QxX60Qh_9, ((NI64)X60QxcX60Qh_10)));
                if  (resultX60Qh_6 < ((NI64)IL64(0))) {
                  {
                    resultX60Qh_6 = ((NI64)(resultX60Qh_6 + spanX60Qh_7));}}
                ;
                resultX60Qh_6 = ((NI64)(resultX60Qh_6 - halfX60Qh_8));
                result_10 = resultX60Qh_6;
                returnLabelX60Qh_11: ;}}}}
        ;
        left_0 = ((NI64)(left_0 / ((NI64)IL64(2))));
        if  (((NI64)IL64(0)) < left_0) {
          {
            NI64 X60Qx_24 = starQpercentQ_3_sysvq0asl(square_0, square_0);
            {
              {
                NI64 resultX60Qh_17;
                if  (bits_2 == IL64(64)) {
                  {
                    square_0 = X60Qx_24;
                    goto returnLabelX60Qh_22;}}
                ;
                NI64 spanX60Qh_18;
                {
                  {
                    if  (bits_2 == IL64(8)) {
                      {
                        spanX60Qh_18 = ((NI64)IL64(256));}}
                    else {
                      {
                        if  (bits_2 == IL64(16)) {
                          {
                            spanX60Qh_18 = ((NI64)IL64(65536));}}
                        else {
                          {
                            if  (bits_2 == IL64(32)) {
                              {
                                spanX60Qh_18 = ((NI64)IL64(4294967296));}}
                            else {
                              {
                                spanX60Qh_18 = ((NI64)IL64(2));}}
                            ;}}
                        ;}}
                    ;
                    returnLabelX60Qh_25: ;}}
                NI64 halfX60Qh_19 = ((NI64)(spanX60Qh_18 / ((NI64)IL64(2))));
                NI64 X60QxX60Qh_20 = plusQpercentQ_3_sysvq0asl(X60Qx_24, halfX60Qh_19);
                NI64 X60QxcX60Qh_21 = nimCheckDiv(((NI64)spanX60Qh_18));
                resultX60Qh_17 = ((NI64)_Qlengc_smod64(X60QxX60Qh_20, ((NI64)X60QxcX60Qh_21)));
                if  (resultX60Qh_17 < ((NI64)IL64(0))) {
                  {
                    resultX60Qh_17 = ((NI64)(resultX60Qh_17 + spanX60Qh_18));}}
                ;
                resultX60Qh_17 = ((NI64)(resultX60Qh_17 - halfX60Qh_19));
                square_0 = resultX60Qh_17;
                returnLabelX60Qh_22: ;}}}}
        ;}
      if (!(((NI64)IL64(0)) < left_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_10;}
static inline NI64 binarySigned_0_kerwu16of(BinaryOp_0_opsouyxpu op_3, NI64 a_9, NI64 b_6, NI64 bits_3){
  NI64 result_11;
  switch (op_3){
    case IL64(0):
    {
      {
        NI64 X60Qx_25 = plusQpercentQ_3_sysvq0asl(a_9, b_6);
        result_11 = wrapSigned_0_kerwu16of(X60Qx_25, bits_3);}}
    break;
    case IL64(1):
    {
      {
        NI64 X60Qx_26 = minusQpercentQ_3_sysvq0asl(a_9, b_6);
        result_11 = wrapSigned_0_kerwu16of(X60Qx_26, bits_3);}}
    break;
    case IL64(2):
    {
      {
        NI64 X60Qx_27 = starQpercentQ_3_sysvq0asl(a_9, b_6);
        result_11 = wrapSigned_0_kerwu16of(X60Qx_27, bits_3);}}
    break;
    case IL64(4):
    {
      {
        if  (b_6 == ((NI64)IL64(0))) {
          {
            result_11 = ((NI64)IL64(0));}}
        else {
          {
            if  (b_6 == ((NI64)IL64(-1))) {
              {
                NI64 X60Qx_28 = minusQpercentQ_3_sysvq0asl(((NI64)IL64(0)), a_9);
                result_11 = wrapSigned_0_kerwu16of(X60Qx_28, bits_3);}}
            else {
              {
                result_11 = ((NI64)_Qlengc_sdiv64(a_9, b_6));
                if  (((NI64)_Qlengc_smod64(a_9, b_6)) == ((NI64)IL64(0))) {
                  goto XC2QXB4Qce_2;}
                ;
                XC2QXB4Qcz_3: ;
                if  ((a_9 < ((NI64)IL64(0))) == (b_6 < ((NI64)IL64(0)))) {
                  goto XC2QXB4Qce_2;}
                ;
                XC2QXB4Qct_1: ;
                {
                  result_11 = ((NI64)(result_11 - ((NI64)IL64(1))));}
                XC2QXB4Qce_2: ;}}
            ;}}
        ;}}
    break;
    case IL64(5):
    {
      {
        if  (b_6 == ((NI64)IL64(0))) {
          goto XC2QXB4Qct_4;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!(b_6 == ((NI64)IL64(-1))))) {
          goto XC2QXB4Qcl_6;}
        ;
        XC2QXB4Qct_4: ;
        {
          result_11 = ((NI64)IL64(0));}
        goto XC2QXB4Qce_5;
        XC2QXB4Qcl_6: ;
        {
          result_11 = ((NI64)_Qlengc_smod64(a_9, b_6));
          if  (result_11 == ((NI64)IL64(0))) {
            goto XC2QXB4Qce_9;}
          ;
          XC2QXB4Qcz_10: ;
          if  ((result_11 < ((NI64)IL64(0))) == (b_6 < ((NI64)IL64(0)))) {
            goto XC2QXB4Qce_9;}
          ;
          XC2QXB4Qct_8: ;
          {
            result_11 = ((NI64)(result_11 + b_6));}
          XC2QXB4Qce_9: ;}
        XC2QXB4Qce_5: ;}}
    break;
    case IL64(12):
    {
      {
        NI64 X60Qx_29;
        if  (b_6 <= a_9) {
          {
            X60Qx_29 = a_9;}}
        else {
          {
            X60Qx_29 = b_6;}}
        ;
        result_11 = X60Qx_29;}}
    break;
    case IL64(13):
    {
      {
        NI64 X60Qx_30;
        if  (a_9 <= b_6) {
          {
            X60Qx_30 = a_9;}}
        else {
          {
            X60Qx_30 = b_6;}}
        ;
        result_11 = X60Qx_30;}}
    break;
    case IL64(14):
    {
      {
        result_11 = powerSigned_0_kerwu16of(a_9, b_6, bits_3);}}
    break;
    case IL64(20):
    {
      {
        result_11 = ((NI64)(a_9 & b_6));}}
    break;
    case IL64(21):
    {
      {
        result_11 = ((NI64)(a_9 | b_6));}}
    break;
    case IL64(22):
    {
      {
        result_11 = ((NI64)(a_9 ^ b_6));}}
    break;
    case IL64(23):
    {
      {
        if  (b_6 < ((NI64)IL64(0))) {
          goto XC2QXB4Qct_11;}
        ;
        XC2QXB4Qcz_14: ;
        if  ((!(bits_3 <= b_6))) {
          goto XC2QXB4Qcl_13;}
        ;
        XC2QXB4Qct_11: ;
        {
          result_11 = ((NI64)IL64(0));}
        goto XC2QXB4Qce_12;
        XC2QXB4Qcl_13: ;
        {
          result_11 = wrapSigned_0_kerwu16of(((NI64)(a_9 << b_6)), bits_3);}
        XC2QXB4Qce_12: ;}}
    break;
    case IL64(24):
    {
      {
        if  (b_6 < ((NI64)IL64(0))) {
          goto XC2QXB4Qct_15;}
        ;
        XC2QXB4Qcz_18: ;
        if  ((!(bits_3 <= b_6))) {
          goto XC2QXB4Qcl_17;}
        ;
        XC2QXB4Qct_15: ;
        {
          NI64 X60Qx_31;
          if  (a_9 < ((NI64)IL64(0))) {
            {
              X60Qx_31 = ((NI64)IL64(-1));}}
          else {
            {
              X60Qx_31 = ((NI64)IL64(0));}}
          ;
          result_11 = X60Qx_31;}
        goto XC2QXB4Qce_16;
        XC2QXB4Qcl_17: ;
        {
          result_11 = ((NI64)(((NI64)a_9) >> ((NU64)b_6)));}
        XC2QXB4Qce_16: ;}}
    break;
    default:
    {
      {
        result_11 = ((NI64)IL64(0));}}
    break;}
  return result_11;}
static inline NI64 unarySigned_0_kerwu16of(UnaryOp_0_opsouyxpu op_4, NI64 a_10, NI64 bits_4){
  NI64 result_12;
  switch (op_4){
    case IL64(0):
    {
      {
        NI64 X60Qx_32 = minusQpercentQ_3_sysvq0asl(((NI64)IL64(0)), a_10);
        {
          {
            NI64 resultX60Qh_28;
            if  (bits_4 == IL64(64)) {
              {
                result_12 = X60Qx_32;
                goto returnLabelX60Qh_33;}}
            ;
            NI64 spanX60Qh_29;
            {
              {
                if  (bits_4 == IL64(8)) {
                  {
                    spanX60Qh_29 = ((NI64)IL64(256));}}
                else {
                  {
                    if  (bits_4 == IL64(16)) {
                      {
                        spanX60Qh_29 = ((NI64)IL64(65536));}}
                    else {
                      {
                        if  (bits_4 == IL64(32)) {
                          {
                            spanX60Qh_29 = ((NI64)IL64(4294967296));}}
                        else {
                          {
                            spanX60Qh_29 = ((NI64)IL64(2));}}
                        ;}}
                    ;}}
                ;
                returnLabelX60Qh_36: ;}}
            NI64 halfX60Qh_30 = ((NI64)(spanX60Qh_29 / ((NI64)IL64(2))));
            NI64 X60QxX60Qh_31 = plusQpercentQ_3_sysvq0asl(X60Qx_32, halfX60Qh_30);
            NI64 X60QxcX60Qh_32 = nimCheckDiv(((NI64)spanX60Qh_29));
            resultX60Qh_28 = ((NI64)_Qlengc_smod64(X60QxX60Qh_31, ((NI64)X60QxcX60Qh_32)));
            if  (resultX60Qh_28 < ((NI64)IL64(0))) {
              {
                resultX60Qh_28 = ((NI64)(resultX60Qh_28 + spanX60Qh_29));}}
            ;
            resultX60Qh_28 = ((NI64)(resultX60Qh_28 - halfX60Qh_30));
            result_12 = resultX60Qh_28;
            returnLabelX60Qh_33: ;}}}}
    break;
    case IL64(32):
    {
      {
        result_12 = a_10;}}
    break;
    case IL64(1):
    {
      {
        NI64 X60Qx_33;
        if  (a_10 < ((NI64)IL64(0))) {
          {
            NI64 X60Qx_34 = minusQpercentQ_3_sysvq0asl(((NI64)IL64(0)), a_10);
            NI64 X60Qx_35;
            {
              {
                NI64 resultX60Qh_39;
                if  (bits_4 == IL64(64)) {
                  {
                    X60Qx_35 = X60Qx_34;
                    goto returnLabelX60Qh_44;}}
                ;
                NI64 spanX60Qh_40;
                {
                  {
                    if  (bits_4 == IL64(8)) {
                      {
                        spanX60Qh_40 = ((NI64)IL64(256));}}
                    else {
                      {
                        if  (bits_4 == IL64(16)) {
                          {
                            spanX60Qh_40 = ((NI64)IL64(65536));}}
                        else {
                          {
                            if  (bits_4 == IL64(32)) {
                              {
                                spanX60Qh_40 = ((NI64)IL64(4294967296));}}
                            else {
                              {
                                spanX60Qh_40 = ((NI64)IL64(2));}}
                            ;}}
                        ;}}
                    ;
                    returnLabelX60Qh_47: ;}}
                NI64 halfX60Qh_41 = ((NI64)(spanX60Qh_40 / ((NI64)IL64(2))));
                NI64 X60QxX60Qh_42 = plusQpercentQ_3_sysvq0asl(X60Qx_34, halfX60Qh_41);
                NI64 X60QxcX60Qh_43 = nimCheckDiv(((NI64)spanX60Qh_40));
                resultX60Qh_39 = ((NI64)_Qlengc_smod64(X60QxX60Qh_42, ((NI64)X60QxcX60Qh_43)));
                if  (resultX60Qh_39 < ((NI64)IL64(0))) {
                  {
                    resultX60Qh_39 = ((NI64)(resultX60Qh_39 + spanX60Qh_40));}}
                ;
                resultX60Qh_39 = ((NI64)(resultX60Qh_39 - halfX60Qh_41));
                X60Qx_35 = resultX60Qh_39;
                returnLabelX60Qh_44: ;}}
            X60Qx_33 = X60Qx_35;}}
        else {
          {
            X60Qx_33 = a_10;}}
        ;
        result_12 = X60Qx_33;}}
    break;
    case IL64(11):
    case IL64(3):
    case IL64(4):
    case IL64(5):
    {
      {
        result_12 = a_10;}}
    break;
    case IL64(16):
    {
      {
        NI64 X60Qx_36;
        if  (((NI64)IL64(0)) < a_10) {
          {
            X60Qx_36 = ((NI64)IL64(1));}}
        else {
          {
            if  (a_10 < ((NI64)IL64(0))) {
              {
                X60Qx_36 = ((NI64)IL64(-1));}}
            else {
              {
                X60Qx_36 = ((NI64)IL64(0));}}
            ;}}
        ;
        result_12 = X60Qx_36;}}
    break;
    case IL64(31):
    {
      {
        result_12 = ((NI64) ~ a_10);}}
    break;
    default:
    {
      {
        result_12 = ((NI64)IL64(0));}}
    break;}
  return result_12;}
static inline NU64 wrapUnsigned_0_kerwu16of(NU64 x_1, NI64 bits_5){
  NU64 result_13;
  if  (bits_5 == IL64(64)) {
    {
      result_13 = x_1;}}
  else {
    {
      NI64 X60Qx_37;
      {
        {
          if  (bits_5 == IL64(8)) {
            {
              X60Qx_37 = ((NI64)IL64(256));}}
          else {
            {
              if  (bits_5 == IL64(16)) {
                {
                  X60Qx_37 = ((NI64)IL64(65536));}}
              else {
                {
                  if  (bits_5 == IL64(32)) {
                    {
                      X60Qx_37 = ((NI64)IL64(4294967296));}}
                  else {
                    {
                      X60Qx_37 = ((NI64)IL64(2));}}
                  ;}}
              ;}}
          ;
          returnLabelX60Qh_50: ;}}
      NI64 X60Qxc_1 = nimCheckDiv(((NI64)((NU64)X60Qx_37)));
      result_13 = ((NU64)(x_1 % ((NU64)X60Qxc_1)));}}
  ;
  return result_13;}
NU64 powerUnsigned_0_kerwu16of(NU64 a_11, NU64 b_7, NI64 bits_6){
  NU64 result_14;
  result_14 = ((NU64)1ull);
  NU64 square_1 = a_11;
  NU64 left_1 = b_7;
  if  (((NU64)0ull) < left_1) {
    while  (NIM_TRUE) {
      {
        if  (((NU64)(left_1 % ((NU64)2ull))) == ((NU64)1ull)) {
          {
            {
              NU64 xX60Qh_51 = ((NU64)(result_14 * square_1));
              {
                NU64 resultX60Qh_53;
                if  (bits_6 == IL64(64)) {
                  {
                    resultX60Qh_53 = xX60Qh_51;}}
                else {
                  {
                    NI64 X60QxX60Qh_54;
                    {
                      {
                        if  (bits_6 == IL64(8)) {
                          {
                            X60QxX60Qh_54 = ((NI64)IL64(256));}}
                        else {
                          {
                            if  (bits_6 == IL64(16)) {
                              {
                                X60QxX60Qh_54 = ((NI64)IL64(65536));}}
                            else {
                              {
                                if  (bits_6 == IL64(32)) {
                                  {
                                    X60QxX60Qh_54 = ((NI64)IL64(4294967296));}}
                                else {
                                  {
                                    X60QxX60Qh_54 = ((NI64)IL64(2));}}
                                ;}}
                            ;}}
                        ;
                        returnLabelX60Qh_59: ;}}
                    NI64 X60QxcX60Qh_55 = nimCheckDiv(((NI64)((NU64)X60QxX60Qh_54)));
                    resultX60Qh_53 = ((NU64)(xX60Qh_51 % ((NU64)X60QxcX60Qh_55)));}}
                ;
                result_14 = resultX60Qh_53;
                returnLabelX60Qh_56: ;}}}}
        ;
        left_1 = ((NU64)(left_1 / ((NU64)2ull)));
        if  (((NU64)0ull) < left_1) {
          {
            {
              NU64 xX60Qh_60 = ((NU64)(square_1 * square_1));
              {
                NU64 resultX60Qh_62;
                if  (bits_6 == IL64(64)) {
                  {
                    resultX60Qh_62 = xX60Qh_60;}}
                else {
                  {
                    NI64 X60QxX60Qh_63;
                    {
                      {
                        if  (bits_6 == IL64(8)) {
                          {
                            X60QxX60Qh_63 = ((NI64)IL64(256));}}
                        else {
                          {
                            if  (bits_6 == IL64(16)) {
                              {
                                X60QxX60Qh_63 = ((NI64)IL64(65536));}}
                            else {
                              {
                                if  (bits_6 == IL64(32)) {
                                  {
                                    X60QxX60Qh_63 = ((NI64)IL64(4294967296));}}
                                else {
                                  {
                                    X60QxX60Qh_63 = ((NI64)IL64(2));}}
                                ;}}
                            ;}}
                        ;
                        returnLabelX60Qh_68: ;}}
                    NI64 X60QxcX60Qh_64 = nimCheckDiv(((NI64)((NU64)X60QxX60Qh_63)));
                    resultX60Qh_62 = ((NU64)(xX60Qh_60 % ((NU64)X60QxcX60Qh_64)));}}
                ;
                square_1 = resultX60Qh_62;
                returnLabelX60Qh_65: ;}}}}
        ;}
      if (!(((NU64)0ull) < left_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_14;}
static inline NU64 binaryUnsigned_0_kerwu16of(BinaryOp_0_opsouyxpu op_5, NU64 a_12, NU64 b_8, NI64 bits_7){
  NU64 result_15;
  switch (op_5){
    case IL64(0):
    {
      {
        result_15 = wrapUnsigned_0_kerwu16of(((NU64)(a_12 + b_8)), bits_7);}}
    break;
    case IL64(1):
    {
      {
        result_15 = wrapUnsigned_0_kerwu16of(((NU64)(a_12 - b_8)), bits_7);}}
    break;
    case IL64(2):
    {
      {
        result_15 = wrapUnsigned_0_kerwu16of(((NU64)(a_12 * b_8)), bits_7);}}
    break;
    case IL64(4):
    {
      {
        NU64 X60Qx_38;
        if  (b_8 == ((NU64)0ull)) {
          {
            X60Qx_38 = ((NU64)0ull);}}
        else {
          {
            X60Qx_38 = ((NU64)(a_12 / b_8));}}
        ;
        result_15 = X60Qx_38;}}
    break;
    case IL64(5):
    {
      {
        NU64 X60Qx_39;
        if  (b_8 == ((NU64)0ull)) {
          {
            X60Qx_39 = ((NU64)0ull);}}
        else {
          {
            X60Qx_39 = ((NU64)(a_12 % b_8));}}
        ;
        result_15 = X60Qx_39;}}
    break;
    case IL64(12):
    {
      {
        NU64 X60Qx_40;
        if  (b_8 <= a_12) {
          {
            X60Qx_40 = a_12;}}
        else {
          {
            X60Qx_40 = b_8;}}
        ;
        result_15 = X60Qx_40;}}
    break;
    case IL64(13):
    {
      {
        NU64 X60Qx_41;
        if  (a_12 <= b_8) {
          {
            X60Qx_41 = a_12;}}
        else {
          {
            X60Qx_41 = b_8;}}
        ;
        result_15 = X60Qx_41;}}
    break;
    case IL64(14):
    {
      {
        result_15 = powerUnsigned_0_kerwu16of(a_12, b_8, bits_7);}}
    break;
    case IL64(20):
    {
      {
        result_15 = ((NU64)(a_12 & b_8));}}
    break;
    case IL64(21):
    {
      {
        result_15 = ((NU64)(a_12 | b_8));}}
    break;
    case IL64(22):
    {
      {
        result_15 = ((NU64)(a_12 ^ b_8));}}
    break;
    case IL64(23):
    {
      {
        NU64 X60Qx_42;
        if  (((NU64)bits_7) <= b_8) {
          {
            X60Qx_42 = ((NU64)0ull);}}
        else {
          {
            NU64 X60Qx_43 = wrapUnsigned_0_kerwu16of(((NU64)(a_12 << b_8)), bits_7);
            X60Qx_42 = X60Qx_43;}}
        ;
        result_15 = X60Qx_42;}}
    break;
    case IL64(24):
    {
      {
        NU64 X60Qx_44;
        if  (((NU64)bits_7) <= b_8) {
          {
            X60Qx_44 = ((NU64)0ull);}}
        else {
          {
            X60Qx_44 = ((NU64)(a_12 >> b_8));}}
        ;
        result_15 = X60Qx_44;}}
    break;
    default:
    {
      {
        result_15 = ((NU64)0ull);}}
    break;}
  return result_15;}
static inline NU64 unaryUnsigned_0_kerwu16of(UnaryOp_0_opsouyxpu op_6, NU64 a_13, NI64 bits_8){
  NU64 result_16;
  switch (op_6){
    case IL64(0):
    {
      {
        {
          NU64 xX60Qh_69 = ((NU64)(((NU64)0ull) - a_13));
          {
            if  (bits_8 == IL64(64)) {
              {
                result_16 = xX60Qh_69;}}
            else {
              {
                NI64 X60QxX60Qh_72;
                {
                  {
                    if  (bits_8 == IL64(8)) {
                      {
                        X60QxX60Qh_72 = ((NI64)IL64(256));}}
                    else {
                      {
                        if  (bits_8 == IL64(16)) {
                          {
                            X60QxX60Qh_72 = ((NI64)IL64(65536));}}
                        else {
                          {
                            if  (bits_8 == IL64(32)) {
                              {
                                X60QxX60Qh_72 = ((NI64)IL64(4294967296));}}
                            else {
                              {
                                X60QxX60Qh_72 = ((NI64)IL64(2));}}
                            ;}}
                        ;}}
                    ;
                    returnLabelX60Qh_77: ;}}
                NI64 X60QxcX60Qh_73 = nimCheckDiv(((NI64)((NU64)X60QxX60Qh_72)));
                result_16 = ((NU64)(xX60Qh_69 % ((NU64)X60QxcX60Qh_73)));}}
            ;
            returnLabelX60Qh_74: ;}}}}
    break;
    case IL64(32):
    {
      {
        result_16 = a_13;}}
    break;
    case IL64(1):
    case IL64(11):
    case IL64(3):
    case IL64(4):
    case IL64(5):
    {
      {
        result_16 = a_13;}}
    break;
    case IL64(16):
    {
      {
        NU64 X60Qx_45;
        if  (((NU64)0ull) < a_13) {
          {
            X60Qx_45 = ((NU64)1ull);}}
        else {
          {
            X60Qx_45 = ((NU64)0ull);}}
        ;
        result_16 = X60Qx_45;}}
    break;
    case IL64(31):
    {
      {
        {
          NU64 xX60Qh_78 = ((NU64) ~ a_13);
          {
            if  (bits_8 == IL64(64)) {
              {
                result_16 = xX60Qh_78;}}
            else {
              {
                NI64 X60QxX60Qh_81;
                {
                  {
                    if  (bits_8 == IL64(8)) {
                      {
                        X60QxX60Qh_81 = ((NI64)IL64(256));}}
                    else {
                      {
                        if  (bits_8 == IL64(16)) {
                          {
                            X60QxX60Qh_81 = ((NI64)IL64(65536));}}
                        else {
                          {
                            if  (bits_8 == IL64(32)) {
                              {
                                X60QxX60Qh_81 = ((NI64)IL64(4294967296));}}
                            else {
                              {
                                X60QxX60Qh_81 = ((NI64)IL64(2));}}
                            ;}}
                        ;}}
                    ;
                    returnLabelX60Qh_86: ;}}
                NI64 X60QxcX60Qh_82 = nimCheckDiv(((NI64)((NU64)X60QxX60Qh_81)));
                result_16 = ((NU64)(xX60Qh_78 % ((NU64)X60QxcX60Qh_82)));}}
            ;
            returnLabelX60Qh_83: ;}}}}
    break;
    default:
    {
      {
        result_16 = ((NU64)0ull);}}
    break;}
  return result_16;}
static inline NU64 signedToUnsigned_0_kerwu16of(NI64 v_0, NI64 bits_9){
  NU64 result_18;
  if  (((NI64)IL64(0)) <= v_0) {
    {
      {
        NU64 xX60Qh_87 = ((NU64)v_0);
        {
          if  (bits_9 == IL64(64)) {
            {
              result_18 = xX60Qh_87;}}
          else {
            {
              NI64 X60QxX60Qh_90;
              {
                {
                  if  (bits_9 == IL64(8)) {
                    {
                      X60QxX60Qh_90 = ((NI64)IL64(256));}}
                  else {
                    {
                      if  (bits_9 == IL64(16)) {
                        {
                          X60QxX60Qh_90 = ((NI64)IL64(65536));}}
                      else {
                        {
                          if  (bits_9 == IL64(32)) {
                            {
                              X60QxX60Qh_90 = ((NI64)IL64(4294967296));}}
                          else {
                            {
                              X60QxX60Qh_90 = ((NI64)IL64(2));}}
                          ;}}
                      ;}}
                  ;
                  returnLabelX60Qh_95: ;}}
              NI64 X60QxcX60Qh_91 = nimCheckDiv(((NI64)((NU64)X60QxX60Qh_90)));
              result_18 = ((NU64)(xX60Qh_87 % ((NU64)X60QxcX60Qh_91)));}}
          ;
          returnLabelX60Qh_92: ;}}}}
  else {
    {
      {
        NU64 xX60Qh_96 = ((NU64)(((NU64)18446744073709551615ull) - ((NU64)((NI64)- ((NI64)(v_0 + ((NI64)IL64(1))))))));
        {
          if  (bits_9 == IL64(64)) {
            {
              result_18 = xX60Qh_96;}}
          else {
            {
              NI64 X60QxX60Qh_99;
              {
                {
                  if  (bits_9 == IL64(8)) {
                    {
                      X60QxX60Qh_99 = ((NI64)IL64(256));}}
                  else {
                    {
                      if  (bits_9 == IL64(16)) {
                        {
                          X60QxX60Qh_99 = ((NI64)IL64(65536));}}
                      else {
                        {
                          if  (bits_9 == IL64(32)) {
                            {
                              X60QxX60Qh_99 = ((NI64)IL64(4294967296));}}
                          else {
                            {
                              X60QxX60Qh_99 = ((NI64)IL64(2));}}
                          ;}}
                      ;}}
                  ;
                  returnLabelX60Qh_104: ;}}
              NI64 X60QxcX60Qh_100 = nimCheckDiv(((NI64)((NU64)X60QxX60Qh_99)));
              result_18 = ((NU64)(xX60Qh_96 % ((NU64)X60QxcX60Qh_100)));}}
          ;
          returnLabelX60Qh_101: ;}}}}
  ;
  return result_18;}
static inline NI64 unsignedToSigned_0_kerwu16of(NU64 v_1, NI64 bits_10){
  NI64 result_19;
  if  (v_1 <= ((NU64)((NI64)IL64(9223372036854775807)))) {
    {
      {
        NI64 xX60Qh_105 = ((NI64)v_1);
        {
          NI64 resultX60Qh_107;
          if  (bits_10 == IL64(64)) {
            {
              result_19 = xX60Qh_105;
              goto returnLabelX60Qh_112;}}
          ;
          NI64 spanX60Qh_108;
          {
            {
              if  (bits_10 == IL64(8)) {
                {
                  spanX60Qh_108 = ((NI64)IL64(256));}}
              else {
                {
                  if  (bits_10 == IL64(16)) {
                    {
                      spanX60Qh_108 = ((NI64)IL64(65536));}}
                  else {
                    {
                      if  (bits_10 == IL64(32)) {
                        {
                          spanX60Qh_108 = ((NI64)IL64(4294967296));}}
                      else {
                        {
                          spanX60Qh_108 = ((NI64)IL64(2));}}
                      ;}}
                  ;}}
              ;
              returnLabelX60Qh_115: ;}}
          NI64 halfX60Qh_109 = ((NI64)(spanX60Qh_108 / ((NI64)IL64(2))));
          NI64 X60QxX60Qh_110 = plusQpercentQ_3_sysvq0asl(xX60Qh_105, halfX60Qh_109);
          NI64 X60QxcX60Qh_111 = nimCheckDiv(((NI64)spanX60Qh_108));
          resultX60Qh_107 = ((NI64)_Qlengc_smod64(X60QxX60Qh_110, ((NI64)X60QxcX60Qh_111)));
          if  (resultX60Qh_107 < ((NI64)IL64(0))) {
            {
              resultX60Qh_107 = ((NI64)(resultX60Qh_107 + spanX60Qh_108));}}
          ;
          resultX60Qh_107 = ((NI64)(resultX60Qh_107 - halfX60Qh_109));
          result_19 = resultX60Qh_107;
          returnLabelX60Qh_112: ;}}}}
  else {
    {
      NI64 X60Qx_52 = plusQpercentQ_3_sysvq0asl(((NI64)((NU64)(v_1 - ((NU64)9223372036854775808ull)))), ((NI64)(IL64(-9223372036854775807) - IL64(1))));
      {
        {
          NI64 resultX60Qh_118;
          if  (bits_10 == IL64(64)) {
            {
              result_19 = X60Qx_52;
              goto returnLabelX60Qh_123;}}
          ;
          NI64 spanX60Qh_119;
          {
            {
              if  (bits_10 == IL64(8)) {
                {
                  spanX60Qh_119 = ((NI64)IL64(256));}}
              else {
                {
                  if  (bits_10 == IL64(16)) {
                    {
                      spanX60Qh_119 = ((NI64)IL64(65536));}}
                  else {
                    {
                      if  (bits_10 == IL64(32)) {
                        {
                          spanX60Qh_119 = ((NI64)IL64(4294967296));}}
                      else {
                        {
                          spanX60Qh_119 = ((NI64)IL64(2));}}
                      ;}}
                  ;}}
              ;
              returnLabelX60Qh_126: ;}}
          NI64 halfX60Qh_120 = ((NI64)(spanX60Qh_119 / ((NI64)IL64(2))));
          NI64 X60QxX60Qh_121 = plusQpercentQ_3_sysvq0asl(X60Qx_52, halfX60Qh_120);
          NI64 X60QxcX60Qh_122 = nimCheckDiv(((NI64)spanX60Qh_119));
          resultX60Qh_118 = ((NI64)_Qlengc_smod64(X60QxX60Qh_121, ((NI64)X60QxcX60Qh_122)));
          if  (resultX60Qh_118 < ((NI64)IL64(0))) {
            {
              resultX60Qh_118 = ((NI64)(resultX60Qh_118 + spanX60Qh_119));}}
          ;
          resultX60Qh_118 = ((NI64)(resultX60Qh_118 - halfX60Qh_120));
          result_19 = resultX60Qh_118;
          returnLabelX60Qh_123: ;}}}}
  ;
  return result_19;}
static inline NI64 floatToSigned_0_kerwu16of(NF64 v_2, NI64 bits_11){
  NI64 result_20;
  NF64 X60Qx_53;
  if  (bits_11 == IL64(64)) {
    {
      X60Qx_53 = 9.223372036854776e+18;}}
  else {
    {
      NI64 X60Qx_54;
      {
        {
          if  (bits_11 == IL64(8)) {
            {
              X60Qx_54 = ((NI64)IL64(256));}}
          else {
            {
              if  (bits_11 == IL64(16)) {
                {
                  X60Qx_54 = ((NI64)IL64(65536));}}
              else {
                {
                  if  (bits_11 == IL64(32)) {
                    {
                      X60Qx_54 = ((NI64)IL64(4294967296));}}
                  else {
                    {
                      X60Qx_54 = ((NI64)IL64(2));}}
                  ;}}
              ;}}
          ;
          returnLabelX60Qh_129: ;}}
      X60Qx_53 = ((NF64)((NI64)(X60Qx_54 / ((NI64)IL64(2)))));}}
  ;
  NF64 half_1 = X60Qx_53;
  if  ((!(v_2 == v_2))) {
    {
      result_20 = ((NI64)IL64(0));}}
  else {
    {
      if  (half_1 <= v_2) {
        {
          NI64 X60Qx_55;
          if  (bits_11 == IL64(64)) {
            {
              X60Qx_55 = ((NI64)IL64(9223372036854775807));}}
          else {
            {
              NI64 X60Qx_56;
              {
                {
                  if  (bits_11 == IL64(8)) {
                    {
                      X60Qx_56 = ((NI64)IL64(256));}}
                  else {
                    {
                      if  (bits_11 == IL64(16)) {
                        {
                          X60Qx_56 = ((NI64)IL64(65536));}}
                      else {
                        {
                          if  (bits_11 == IL64(32)) {
                            {
                              X60Qx_56 = ((NI64)IL64(4294967296));}}
                          else {
                            {
                              X60Qx_56 = ((NI64)IL64(2));}}
                          ;}}
                      ;}}
                  ;
                  returnLabelX60Qh_132: ;}}
              X60Qx_55 = ((NI64)(((NI64)(X60Qx_56 / ((NI64)IL64(2)))) - ((NI64)IL64(1))));}}
          ;
          result_20 = X60Qx_55;}}
      else {
        {
          if  (v_2 <= ((NF64)- half_1)) {
            {
              NI64 X60Qx_57;
              if  (bits_11 == IL64(64)) {
                {
                  X60Qx_57 = ((NI64)(IL64(-9223372036854775807) - IL64(1)));}}
              else {
                {
                  NI64 X60Qx_58;
                  {
                    {
                      if  (bits_11 == IL64(8)) {
                        {
                          X60Qx_58 = ((NI64)IL64(256));}}
                      else {
                        {
                          if  (bits_11 == IL64(16)) {
                            {
                              X60Qx_58 = ((NI64)IL64(65536));}}
                          else {
                            {
                              if  (bits_11 == IL64(32)) {
                                {
                                  X60Qx_58 = ((NI64)IL64(4294967296));}}
                              else {
                                {
                                  X60Qx_58 = ((NI64)IL64(2));}}
                              ;}}
                          ;}}
                      ;
                      returnLabelX60Qh_135: ;}}
                  X60Qx_57 = ((NI64)- ((NI64)(X60Qx_58 / ((NI64)IL64(2)))));}}
              ;
              result_20 = X60Qx_57;}}
          else {
            {
              result_20 = ((NI64)v_2);}}
          ;}}
      ;}}
  ;
  return result_20;}
static inline NU64 floatToUnsigned_0_kerwu16of(NF64 v_3, NI64 bits_12){
  NU64 result_21;
  NF64 X60Qx_59;
  if  (bits_12 == IL64(64)) {
    {
      X60Qx_59 = 1.8446744073709552e+19;}}
  else {
    {
      NI64 X60Qx_60;
      {
        {
          if  (bits_12 == IL64(8)) {
            {
              X60Qx_60 = ((NI64)IL64(256));}}
          else {
            {
              if  (bits_12 == IL64(16)) {
                {
                  X60Qx_60 = ((NI64)IL64(65536));}}
              else {
                {
                  if  (bits_12 == IL64(32)) {
                    {
                      X60Qx_60 = ((NI64)IL64(4294967296));}}
                  else {
                    {
                      X60Qx_60 = ((NI64)IL64(2));}}
                  ;}}
              ;}}
          ;
          returnLabelX60Qh_138: ;}}
      X60Qx_59 = ((NF64)X60Qx_60);}}
  ;
  NF64 span_1 = X60Qx_59;
  if  (span_1 <= v_3) {
    {
      NU64 X60Qx_61;
      if  (bits_12 == IL64(64)) {
        {
          X60Qx_61 = ((NU64)18446744073709551615ull);}}
      else {
        {
          NI64 X60Qx_62;
          {
            {
              if  (bits_12 == IL64(8)) {
                {
                  X60Qx_62 = ((NI64)IL64(256));}}
              else {
                {
                  if  (bits_12 == IL64(16)) {
                    {
                      X60Qx_62 = ((NI64)IL64(65536));}}
                  else {
                    {
                      if  (bits_12 == IL64(32)) {
                        {
                          X60Qx_62 = ((NI64)IL64(4294967296));}}
                      else {
                        {
                          X60Qx_62 = ((NI64)IL64(2));}}
                      ;}}
                  ;}}
              ;
              returnLabelX60Qh_141: ;}}
          X60Qx_61 = ((NU64)((NI64)(X60Qx_62 - ((NI64)IL64(1)))));}}
      ;
      result_21 = X60Qx_61;}}
  else {
    {
      if  (1.0 <= v_3) {
        {
          result_21 = ((NU64)v_3);}}
      else {
        {
          result_21 = ((NU64)0ull);}}
      ;}}
  ;
  return result_21;}
static inline NF64 clamped_0_kerwu16of(NF64 v_4, NF64 least_0, NF64 most_0){
  NF64 result_22;
  if  ((!(v_4 == v_4))) {
    {
      result_22 = 0.0;}}
  else {
    {
      if  (most_0 < v_4) {
        {
          result_22 = most_0;}}
      else {
        {
          if  (v_4 < least_0) {
            {
              result_22 = least_0;}}
          else {
            {
              result_22 = v_4;}}
          ;}}
      ;}}
  ;
  return result_22;}
static inline NB8 both_0_kerwu16of(NB8 a_15, NB8 b_10){
  NB8 result_23;
  NB8 X60Qx_63;
  if  (a_15) {
    {
      X60Qx_63 = b_10;}}
  else {
    {
      X60Qx_63 = NIM_FALSE;}}
  ;
  result_23 = X60Qx_63;
  return result_23;}
static inline NB8 either_0_kerwu16of(NB8 a_16, NB8 b_11){
  NB8 result_24;
  NB8 X60Qx_64;
  if  (a_16) {
    {
      X60Qx_64 = NIM_TRUE;}}
  else {
    {
      X60Qx_64 = b_11;}}
  ;
  result_24 = X60Qx_64;
  return result_24;}
NI64 truth_0_kerwu16of(NB8 b_12){
  NI64 result_25;
  NI64 X60Qx_65;
  if  (b_12) {
    {
      X60Qx_65 = ((NI64)IL64(1));}}
  else {
    {
      X60Qx_65 = ((NI64)IL64(0));}}
  ;
  result_25 = X60Qx_65;
  return result_25;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm castValues_0_kerwu16of(Values_0_val65rcmq1* x_3, DType_0_dtyez3dct1 to_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_32;
  {
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_32)).fld_1));
      returnLabelX60Qh_476: ;}}
  result_32.fld_0 = IL64(0);
  if  ((*x_3).dtype_0 == to_0) {
    {
      {
        {
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_32)).fld_1));
          returnLabelX60Qh_478: ;}}
      Values_0_val65rcmq1 X60Qxc_6 = eQdupQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*x_3)));
      result_32 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qxc_6}
      ;
      return result_32;}}
  ;
  Values_0_val65rcmq1* X60Qlhs_3 = (&result_32.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_3)));
  Values_0_val65rcmq1 X60Qxc_7 = emptyValues_0_val65rcmq1(to_0, (*x_3).shape_0);
  (*X60Qlhs_3) = X60Qxc_7;
  NI64 nbits_2 = bits_0_dtyez3dct1(to_0);
  DKind_0_dtyez3dct1 from0_0 = kind_0_dtyez3dct1((*x_3).dtype_0);
  DKind_0_dtyez3dct1 to0_0 = kind_0_dtyez3dct1(to_0);
  if  (from0_0 == IL64(4)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(to0_0 == IL64(4)))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
      .bytes_0 = 8029755547020981502ull, .more_0 = (&strlit_0_I15550332963548609279_kerwu16of)}
    );
    if  (X60QcanRaise_0) {
      result_32.fld_0 = X60QcanRaise_0;
      return result_32;}
    ;}
  XC2QXB4Qce_2: ;
  NI64 k_3 = IL64(0);
  NI64 n_1 = len_0_val65rcmq1((&(*x_3)));
  if  (k_3 < n_1) {
    while  (NIM_TRUE) {
      {
        switch (from0_0){
          case IL64(3):
          {
            {
              switch (to0_0){
                case IL64(0):
                {
                  {
                    NF64* X60Qx_179;
                    {
                      seq_0_Izimvvd1_ans73xenm* sX60Qh_479 = (&(*x_3).f_0);
                      {
                        if  ((!(k_3 < (*sX60Qh_479).len_0))) {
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
                            X60Qx_179 = (&(*(&(*sX60Qh_479))).data_0[k_3]);
                            returnLabelX60Qh_486: ;}}
                        returnLabelX60Qh_482: ;}}
                    NI64 X60Qx_180;
                    {
                      NB8 bX60Qh_487 = (!((*X60Qx_179) == 0.0));
                      {
                        if  (bX60Qh_487) {
                          {
                            X60Qx_180 = ((NI64)IL64(1));}}
                        else {
                          {
                            X60Qx_180 = ((NI64)IL64(0));}}
                        ;
                        returnLabelX60Qh_490: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a* sX60Qh_491 = (&result_32.fld_1.i_0);
                      {
                        NB8 fencedX60Qh_493;
                        {
                          {
                            fencedX60Qh_493 = NIM_FALSE;
                            returnLabelX60Qh_502: ;}}
                        NI64 LX60Qh_494 = (*sX60Qh_491).len_0;
                        {
                          NI64 X60QxX60Qh_495;
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_503 = (*sX60Qh_491);
                            {
                              if  ((!(sX60Qh_503.data_0 == NIM_NIL))) {
                                {
                                  NI64 X60QxX60Qh_506 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_503.data_0)));
                                  X60QxX60Qh_495 = X60QxX60Qh_506;}}
                              else {
                                {
                                  X60QxX60Qh_495 = IL64(0);}}
                              ;
                              returnLabelX60Qh_507: ;}}
                          if  ((!(X60QxX60Qh_495 < ((NI64)(((NI64)(LX60Qh_494 * sizeof(NI64))) + sizeof(NI64)))))) {
                            goto X60QLX60Qh_497;}
                          ;
                          {
                            NB8 X60QxX60Qh_496;
                            {
                              {
                                NI64 X60QxX60Qh_511;
                                {
                                  seq_0_Iotb7mc_alg6wab0a sX60Qh_518 = (*sX60Qh_491);
                                  {
                                    if  ((!(sX60Qh_518.data_0 == NIM_NIL))) {
                                      {
                                        NI64 X60QxX60Qh_521 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_518.data_0)));
                                        X60QxX60Qh_511 = X60QxX60Qh_521;}}
                                    else {
                                      {
                                        X60QxX60Qh_511 = IL64(0);}}
                                    ;
                                    returnLabelX60Qh_522: ;}}
                                NI64 oldCapX60Qh_512 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_511, sizeof(NI64)));
                                NI64 newCapX60Qh_513 = recalcCap_0_sysvq0asl(oldCapX60Qh_512, IL64(1));
                                NI64 memSizeX60Qh_514;
                                {
                                  {
                                    NI64 X60QconstRefTempX60Qh_525;
                                    LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_513, sizeof(NI64), &X60QconstRefTempX60Qh_525);
                                    memSizeX60Qh_514 = X60QconstRefTempX60Qh_525;
                                    if  (LENGC_OVF_) {
                                      goto XC2QXB4QctX60Qh_527;}
                                    ;
                                    XC2QXB4QczX60Qh_526: ;
                                    if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_513))) {
                                      goto XC2QXB4QceX60Qh_528;}
                                    ;
                                    XC2QXB4QctX60Qh_527: ;
                                    {
                                      memSizeX60Qh_514 = ((NI64)IL64(9223372036854775807));}
                                    XC2QXB4QceX60Qh_528: ;
                                    returnLabelX60Qh_529: ;}}
                                void* X60QxX60Qh_515 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_491).data_0)), memSizeX60Qh_514);
                                NI64* pX60Qh_516 = ((NI64*)X60QxX60Qh_515);
                                if  (pX60Qh_516 == NIM_NIL) {
                                  oomHandler_0_sysvq0asl(memSizeX60Qh_514);
                                  X60QxX60Qh_496 = NIM_FALSE;}
                                else {
                                  (*sX60Qh_491).data_0 = pX60Qh_516;
                                  X60QxX60Qh_496 = NIM_TRUE;}
                                ;
                                returnLabelX60Qh_517: ;}}
                            if  (X60QxX60Qh_496) {
                              goto X60QLX60Qh_497;}
                            ;}
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_493);}
                        goto X60QLX60Qh_499;
                        X60QLX60Qh_497: ;
                        {
                          (*sX60Qh_491).data_0[LX60Qh_494] = X60Qx_180;
                          NI64* X60QdesugarX60Qh_498 = (&(*sX60Qh_491).len_0);
                          (*X60QdesugarX60Qh_498) = ((NI64)((*X60QdesugarX60Qh_498) + IL64(1)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_493);}
                        X60QLX60Qh_499: ;
                        returnLabelX60Qh_500: ;}}}}
                break;
                case IL64(1):
                {
                  {
                    NF64* X60Qx_181;
                    {
                      seq_0_Izimvvd1_ans73xenm* sX60Qh_530 = (&(*x_3).f_0);
                      {
                        if  ((!(k_3 < (*sX60Qh_530).len_0))) {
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
                            X60Qx_181 = (&(*(&(*sX60Qh_530))).data_0[k_3]);
                            returnLabelX60Qh_537: ;}}
                        returnLabelX60Qh_533: ;}}
                    NI64 X60Qx_182;
                    {
                      NF64 vX60Qh_538 = (*X60Qx_181);
                      {
                        NF64 X60QxX60Qh_541;
                        if  (nbits_2 == IL64(64)) {
                          {
                            X60QxX60Qh_541 = 9.223372036854776e+18;}}
                        else {
                          {
                            NI64 X60QxX60Qh_542;
                            {
                              {
                                if  (nbits_2 == IL64(8)) {
                                  {
                                    X60QxX60Qh_542 = ((NI64)IL64(256));}}
                                else {
                                  {
                                    if  (nbits_2 == IL64(16)) {
                                      {
                                        X60QxX60Qh_542 = ((NI64)IL64(65536));}}
                                    else {
                                      {
                                        if  (nbits_2 == IL64(32)) {
                                          {
                                            X60QxX60Qh_542 = ((NI64)IL64(4294967296));}}
                                        else {
                                          {
                                            X60QxX60Qh_542 = ((NI64)IL64(2));}}
                                        ;}}
                                    ;}}
                                ;
                                returnLabelX60Qh_551: ;}}
                            X60QxX60Qh_541 = ((NF64)((NI64)(X60QxX60Qh_542 / ((NI64)IL64(2)))));}}
                        ;
                        NF64 halfX60Qh_543 = X60QxX60Qh_541;
                        if  ((!(vX60Qh_538 == vX60Qh_538))) {
                          {
                            X60Qx_182 = ((NI64)IL64(0));}}
                        else {
                          {
                            if  (halfX60Qh_543 <= vX60Qh_538) {
                              {
                                NI64 X60QxX60Qh_544;
                                if  (nbits_2 == IL64(64)) {
                                  {
                                    X60QxX60Qh_544 = ((NI64)IL64(9223372036854775807));}}
                                else {
                                  {
                                    NI64 X60QxX60Qh_545;
                                    {
                                      {
                                        if  (nbits_2 == IL64(8)) {
                                          {
                                            X60QxX60Qh_545 = ((NI64)IL64(256));}}
                                        else {
                                          {
                                            if  (nbits_2 == IL64(16)) {
                                              {
                                                X60QxX60Qh_545 = ((NI64)IL64(65536));}}
                                            else {
                                              {
                                                if  (nbits_2 == IL64(32)) {
                                                  {
                                                    X60QxX60Qh_545 = ((NI64)IL64(4294967296));}}
                                                else {
                                                  {
                                                    X60QxX60Qh_545 = ((NI64)IL64(2));}}
                                                ;}}
                                            ;}}
                                        ;
                                        returnLabelX60Qh_554: ;}}
                                    X60QxX60Qh_544 = ((NI64)(((NI64)(X60QxX60Qh_545 / ((NI64)IL64(2)))) - ((NI64)IL64(1))));}}
                                ;
                                X60Qx_182 = X60QxX60Qh_544;}}
                            else {
                              {
                                if  (vX60Qh_538 <= ((NF64)- halfX60Qh_543)) {
                                  {
                                    NI64 X60QxX60Qh_546;
                                    if  (nbits_2 == IL64(64)) {
                                      {
                                        X60QxX60Qh_546 = ((NI64)(IL64(-9223372036854775807) - IL64(1)));}}
                                    else {
                                      {
                                        NI64 X60QxX60Qh_547;
                                        {
                                          {
                                            if  (nbits_2 == IL64(8)) {
                                              {
                                                X60QxX60Qh_547 = ((NI64)IL64(256));}}
                                            else {
                                              {
                                                if  (nbits_2 == IL64(16)) {
                                                  {
                                                    X60QxX60Qh_547 = ((NI64)IL64(65536));}}
                                                else {
                                                  {
                                                    if  (nbits_2 == IL64(32)) {
                                                      {
                                                        X60QxX60Qh_547 = ((NI64)IL64(4294967296));}}
                                                    else {
                                                      {
                                                        X60QxX60Qh_547 = ((NI64)IL64(2));}}
                                                    ;}}
                                                ;}}
                                            ;
                                            returnLabelX60Qh_557: ;}}
                                        X60QxX60Qh_546 = ((NI64)- ((NI64)(X60QxX60Qh_547 / ((NI64)IL64(2)))));}}
                                    ;
                                    X60Qx_182 = X60QxX60Qh_546;}}
                                else {
                                  {
                                    X60Qx_182 = ((NI64)vX60Qh_538);}}
                                ;}}
                            ;}}
                        ;
                        returnLabelX60Qh_548: ;}}
                    add_0_I8fahwb_ask5c81m5((&result_32.fld_1.i_0), X60Qx_182);}}
                break;
                case IL64(2):
                {
                  {
                    NF64* X60Qx_183 = getQ_8_Icpmxdm_ans73xenm((&(*x_3).f_0), k_3);
                    NU64 X60Qx_184 = floatToUnsigned_0_kerwu16of((*X60Qx_183), nbits_2);
                    add_0_I388oob1_con0ljxz8((&result_32.fld_1.u_0), X60Qx_184);}}
                break;
                case IL64(3):
                {
                  {
                    NF64 X60Qx_185;
                    if  (to_0 == IL64(9)) {
                      {
                        NF64* X60Qx_186 = getQ_8_Icpmxdm_ans73xenm((&(*x_3).f_0), k_3);
                        NF64 X60Qx_187 = toSingle_0_sincritmb((*X60Qx_186));
                        X60Qx_185 = X60Qx_187;}}
                    else {
                      {
                        NF64* X60Qx_188 = getQ_8_Icpmxdm_ans73xenm((&(*x_3).f_0), k_3);
                        X60Qx_185 = (*X60Qx_188);}}
                    ;
                    add_0_Irfqsxp_con0ljxz8((&result_32.fld_1.f_0), X60Qx_185);}}
                break;
                case IL64(4):
                {
                  {
                    }}
                break;}}}
          break;
          case IL64(0):
          case IL64(1):
          {
            {
              NI64* X60Qx_189 = getQ_8_Ii9b88k_ans73xenm((&(*x_3).i_0), k_3);
              NI64 v_8 = (*X60Qx_189);
              switch (to0_0){
                case IL64(0):
                {
                  {
                    NI64 X60Qx_190 = truth_0_kerwu16of((!(v_8 == ((NI64)IL64(0)))));
                    add_0_I8fahwb_ask5c81m5((&result_32.fld_1.i_0), X60Qx_190);}}
                break;
                case IL64(1):
                {
                  {
                    NI64 X60Qx_191 = wrapSigned_0_kerwu16of(v_8, nbits_2);
                    add_0_I8fahwb_ask5c81m5((&result_32.fld_1.i_0), X60Qx_191);}}
                break;
                case IL64(2):
                {
                  {
                    NU64 X60Qx_192 = signedToUnsigned_0_kerwu16of(v_8, nbits_2);
                    add_0_I388oob1_con0ljxz8((&result_32.fld_1.u_0), X60Qx_192);}}
                break;
                case IL64(3):
                {
                  {
                    NF64 X60Qx_193;
                    if  (to_0 == IL64(9)) {
                      {
                        NF64 X60Qx_194 = toSingle_0_sincritmb(((NF64)v_8));
                        X60Qx_193 = X60Qx_194;}}
                    else {
                      {
                        X60Qx_193 = ((NF64)v_8);}}
                    ;
                    add_0_Irfqsxp_con0ljxz8((&result_32.fld_1.f_0), X60Qx_193);}}
                break;
                case IL64(4):
                {
                  {
                    }}
                break;}}}
          break;
          case IL64(2):
          {
            {
              NU64* X60Qx_195 = getQ_8_I8n4ets_con0ljxz8((&(*x_3).u_0), k_3);
              NU64 v_9 = (*X60Qx_195);
              switch (to0_0){
                case IL64(0):
                {
                  {
                    NI64 X60Qx_196 = truth_0_kerwu16of((!(v_9 == ((NU64)0ull))));
                    add_0_I8fahwb_ask5c81m5((&result_32.fld_1.i_0), X60Qx_196);}}
                break;
                case IL64(1):
                {
                  {
                    NI64 X60Qx_197 = unsignedToSigned_0_kerwu16of(v_9, nbits_2);
                    add_0_I8fahwb_ask5c81m5((&result_32.fld_1.i_0), X60Qx_197);}}
                break;
                case IL64(2):
                {
                  {
                    NU64 X60Qx_198 = wrapUnsigned_0_kerwu16of(v_9, nbits_2);
                    add_0_I388oob1_con0ljxz8((&result_32.fld_1.u_0), X60Qx_198);}}
                break;
                case IL64(3):
                {
                  {
                    NF64 X60Qx_199;
                    if  (to_0 == IL64(9)) {
                      {
                        NF64 X60Qx_200 = toSingle_0_sincritmb(((NF64)v_9));
                        X60Qx_199 = X60Qx_200;}}
                    else {
                      {
                        X60Qx_199 = ((NF64)v_9);}}
                    ;
                    add_0_Irfqsxp_con0ljxz8((&result_32.fld_1.f_0), X60Qx_199);}}
                break;
                case IL64(4):
                {
                  {
                    }}
                break;}}}
          break;
          case IL64(4):
          {
            {
              }}
          break;}
        k_3 = ((NI64)(k_3 + IL64(1)));}
      if (!(k_3 < n_1)) break;}}
  ;
  XC2QXB4Qlx_4: ;
  return result_32;}
static inline NF64 power_1_matw3z3tk1(NF64 x_0, NF64 y_0){
  NF64 result_0;
  result_0 = pow_1_powl74wog(x_0, y_0);
  return result_0;}
static inline NB8 hasMinus_0_matw3z3tk1(NF64 x_1){
  NB8 result_1;
  NF64 X60Qx_0 = copySign_1_rou5f6hwp(1.0, x_1);
  result_1 = (((NU8)(((NU8)(x_1 == x_1)) & ((NU8)(X60Qx_0 < 0.0)))) == ((NU8)1ull));
  return result_1;}
static inline NF64 withSignOf_0_matw3z3tk1(NF64 x_2, NF64 y_1){
  NF64 result_2;
  result_2 = copySign_1_rou5f6hwp(x_2, y_1);
  return result_2;}
static inline NF64 toSingle_0_sincritmb(NF64 x_0){
  NF64 result_0;
  result_0 = ((NF64)((NF32)x_0));
  return result_0;}
static inline NF64 floor_1_rou5f6hwp(NF64 x_15){
  NF64 result_15;
  {
    NF64 xX60Qh_97 = x_15;
    {
      NF64 resultX60Qh_98;
      NU64 X60QxcX60Qh_99;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_99), (&xX60Qh_97), sizeof(NU64));
      NU64 ixX60Qh_100 = X60QxcX60Qh_99;
      NI64 eX60Qh_101;
      {
        NF64 xX60Qh_107 = xX60Qh_97;
        {
          NU64 X60QxcX60Qh_109;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_109), (&xX60Qh_107), sizeof(NU64));
          NU64 ixX60Qh_110 = X60QxcX60Qh_109;
          eX60Qh_101 = ((NI64)(((NI64)((NU64)(((NU64)(ixX60Qh_110 & ((NU64)9218868437227405312ull))) >> ((NI64)IL64(52))))) - ((NI64)IL64(1023))));
          returnLabelX60Qh_111: ;}}
      if  (((NI64)IL64(52)) <= eX60Qh_101) {
        {
          result_15 = xX60Qh_97;
          goto returnLabelX60Qh_106;}}
      ;
      if  (IL64(0) <= eX60Qh_101) {
        {
          NU64 mX60Qh_102 = ((NU64)(((NU64)4503599627370495ull) >> ((NU32)eX60Qh_101)));
          if  (((NU64)(ixX60Qh_100 & mX60Qh_102)) == ((NU64)0ull)) {
            {
              result_15 = xX60Qh_97;
              goto returnLabelX60Qh_106;}}
          ;
          NB8 X60QxX60Qh_103;
          {
            NF64 xX60Qh_112 = xX60Qh_97;
            {
              NU64 X60QxcX60Qh_114;
              copyMem_0_sysvq0asl((&X60QxcX60Qh_114), (&xX60Qh_112), sizeof(NU64));
              X60QxX60Qh_103 = (!(((NU64)(X60QxcX60Qh_114 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
              returnLabelX60Qh_115: ;}}
          if  (X60QxX60Qh_103) {
            {
              ixX60Qh_100 = ((NU64)(ixX60Qh_100 + mX60Qh_102));}}
          ;
          ixX60Qh_100 = ((NU64)(ixX60Qh_100 & ((NU64) ~ mX60Qh_102)));
          NF64 X60QxcX60Qh_104;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_104), (&ixX60Qh_100), sizeof(NF64));
          result_15 = X60QxcX60Qh_104;
          goto returnLabelX60Qh_106;}}
      else {
        {
          if  (((NU64)(ixX60Qh_100 & ((NU64) ~ ((NU64)9223372036854775808ull)))) == ((NU64)0ull)) {
            {
              result_15 = xX60Qh_97;
              goto returnLabelX60Qh_106;}}
          ;
          NB8 X60QxX60Qh_105;
          {
            {
              NB8 X60QxX60Qh_118;
              {
                NF64 xX60Qh_120 = xX60Qh_97;
                {
                  NU64 X60QxcX60Qh_122;
                  copyMem_0_sysvq0asl((&X60QxcX60Qh_122), (&xX60Qh_120), sizeof(NU64));
                  X60QxX60Qh_118 = (!(((NU64)(X60QxcX60Qh_122 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
                  returnLabelX60Qh_123: ;}}
              X60QxX60Qh_105 = (!X60QxX60Qh_118);
              returnLabelX60Qh_119: ;}}
          if  (X60QxX60Qh_105) {
            {
              result_15 = 0.0;
              goto returnLabelX60Qh_106;}}
          else {
            {
              result_15 = -1.0;
              goto returnLabelX60Qh_106;}}
          ;}}
      ;
      result_15 = resultX60Qh_98;
      returnLabelX60Qh_106: ;}}
  return result_15;}
static inline NF64 abs_1_sysvq0asl(NF64 x_378){
  NF64 result_246;
  NU64 X60Qxc_2;
  {
    {
      memcpy((&X60Qxc_2), (&x_378), ((size_t)sizeof(NU64)));
      returnLabelX60Qh_1948: ;}}
  NU64 X60Qxc_3 = ((NU64)(X60Qxc_2 & ((NU64)9223372036854775807ull)));
  NF64 X60Qxc_4;
  {
    {
      memcpy((&X60Qxc_4), (&X60Qxc_3), ((size_t)sizeof(NF64)));
      returnLabelX60Qh_1952: ;}}
  result_246 = X60Qxc_4;
  return result_246;}
static inline NF64 ceil_1_rou5f6hwp(NF64 x_17){
  NF64 result_17;
  {
    NF64 xX60Qh_124 = x_17;
    {
      NF64 resultX60Qh_125;
      NU64 X60QxcX60Qh_126;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_126), (&xX60Qh_124), sizeof(NU64));
      NU64 ixX60Qh_127 = X60QxcX60Qh_126;
      NI64 eX60Qh_128;
      {
        NF64 xX60Qh_134 = xX60Qh_124;
        {
          NU64 X60QxcX60Qh_136;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_136), (&xX60Qh_134), sizeof(NU64));
          NU64 ixX60Qh_137 = X60QxcX60Qh_136;
          eX60Qh_128 = ((NI64)(((NI64)((NU64)(((NU64)(ixX60Qh_137 & ((NU64)9218868437227405312ull))) >> ((NI64)IL64(52))))) - ((NI64)IL64(1023))));
          returnLabelX60Qh_138: ;}}
      if  (((NI64)IL64(52)) <= eX60Qh_128) {
        {
          result_17 = xX60Qh_124;
          goto returnLabelX60Qh_133;}}
      ;
      if  (IL64(0) <= eX60Qh_128) {
        {
          NU64 mX60Qh_129 = ((NU64)(((NU64)4503599627370495ull) >> ((NU32)eX60Qh_128)));
          if  (((NU64)(ixX60Qh_127 & mX60Qh_129)) == ((NU64)0ull)) {
            {
              result_17 = xX60Qh_124;
              goto returnLabelX60Qh_133;}}
          ;
          NB8 X60QxX60Qh_130;
          {
            {
              NB8 X60QxX60Qh_141;
              {
                NF64 xX60Qh_143 = xX60Qh_124;
                {
                  NU64 X60QxcX60Qh_145;
                  copyMem_0_sysvq0asl((&X60QxcX60Qh_145), (&xX60Qh_143), sizeof(NU64));
                  X60QxX60Qh_141 = (!(((NU64)(X60QxcX60Qh_145 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
                  returnLabelX60Qh_146: ;}}
              X60QxX60Qh_130 = (!X60QxX60Qh_141);
              returnLabelX60Qh_142: ;}}
          if  (X60QxX60Qh_130) {
            {
              ixX60Qh_127 = ((NU64)(ixX60Qh_127 + mX60Qh_129));}}
          ;
          ixX60Qh_127 = ((NU64)(ixX60Qh_127 & ((NU64) ~ mX60Qh_129)));
          NF64 X60QxcX60Qh_131;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_131), (&ixX60Qh_127), sizeof(NF64));
          result_17 = X60QxcX60Qh_131;
          goto returnLabelX60Qh_133;}}
      else {
        {
          if  (((NU64)(ixX60Qh_127 & ((NU64) ~ ((NU64)9223372036854775808ull)))) == ((NU64)0ull)) {
            {
              result_17 = xX60Qh_124;
              goto returnLabelX60Qh_133;}}
          ;
          NB8 X60QxX60Qh_132;
          {
            NF64 xX60Qh_147 = xX60Qh_124;
            {
              NU64 X60QxcX60Qh_149;
              copyMem_0_sysvq0asl((&X60QxcX60Qh_149), (&xX60Qh_147), sizeof(NU64));
              X60QxX60Qh_132 = (!(((NU64)(X60QxcX60Qh_149 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
              returnLabelX60Qh_150: ;}}
          if  (X60QxX60Qh_132) {
            {
              result_17 = -0.0;
              goto returnLabelX60Qh_133;}}
          else {
            {
              if  ((!(((NU64)(ixX60Qh_127 << IL64(1))) == ((NU64)0ull)))) {
                {
                  result_17 = 1.0;
                  goto returnLabelX60Qh_133;}}
              else {
                {
                  result_17 = xX60Qh_124;
                  goto returnLabelX60Qh_133;}}
              ;}}
          ;}}
      ;
      result_17 = resultX60Qh_125;
      returnLabelX60Qh_133: ;}}
  return result_17;}
static inline NF64 trunc_1_rou5f6hwp(NF64 x_19){
  NF64 result_19;
  X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1 X60Qx_15;
  {
    NF64 xX60Qh_169 = x_19;
    {
      NU64 X60QxcX60Qh_171;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_171), (&xX60Qh_169), sizeof(NU64));
      NU64 xiX60Qh_172 = X60QxcX60Qh_171;
      NI64 eX60Qh_173;
      {
        NF64 xX60Qh_182 = xX60Qh_169;
        {
          NU64 X60QxcX60Qh_184;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_184), (&xX60Qh_182), sizeof(NU64));
          NU64 ixX60Qh_185 = X60QxcX60Qh_184;
          eX60Qh_173 = ((NI64)(((NI64)((NU64)(((NU64)(ixX60Qh_185 & ((NU64)9218868437227405312ull))) >> ((NI64)IL64(52))))) - ((NI64)IL64(1023))));
          returnLabelX60Qh_186: ;}}
      if  (((NI64)IL64(52)) <= eX60Qh_173) {
        {
          X60Qx_15 = (X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1){
            .fld_0 = xX60Qh_169, .fld_1 = IL64(0)}
          ;
          goto returnLabelX60Qh_181;}}
      ;
      NU64 X60QxX60Qh_174;
      if  (eX60Qh_173 < IL64(0)) {
        {
          X60QxX60Qh_174 = ((NU64) ~ ((NU64)9223372036854775808ull));}}
      else {
        {
          X60QxX60Qh_174 = ((NU64)(((NU64)4503599627370495ull) >> ((NU32)eX60Qh_173)));}}
      ;
      NU64 clearMaskX60Qh_175 = X60QxX60Qh_174;
      NU64 clearedX60Qh_176 = ((NU64)(xiX60Qh_172 & clearMaskX60Qh_175));
      NI64 X60QxX60Qh_177;
      if  (clearedX60Qh_176 == ((NU64)0ull)) {
        {
          X60QxX60Qh_177 = IL64(0);}}
      else {
        {
          X60QxX60Qh_177 = IL64(1);}}
      ;
      NI64 statusX60Qh_178 = X60QxX60Qh_177;
      NU64 X60QxcX60Qh_179 = ((NU64)(xiX60Qh_172 ^ clearedX60Qh_176));
      NF64 X60QxcX60Qh_180;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_180), (&X60QxcX60Qh_179), sizeof(NF64));
      X60Qx_15 = (X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1){
        .fld_0 = X60QxcX60Qh_180, .fld_1 = statusX60Qh_178}
      ;
      returnLabelX60Qh_181: ;}}
  result_19 = X60Qx_15.fld_0;
  return result_19;}
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94){
  NI64 result_5;
  result_5 = ((NI64)((NU64)(((NU64)x_137) + ((NU64)y_94))));
  return result_5;}
static inline NI64 nimCheckDiv(NI64 d_0){
  NI64 result_238;
  result_238 = d_0;
  if  (result_238 == ((NI64)IL64(0))) {
    {
      panic_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 8028074707559998718ull, .more_0 = (&strlit_0_I6183454302388661071_sysvq0asl)}
      );}}
  ;
  return result_238;}
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102){
  NI64 result_13;
  result_13 = ((NI64)((NU64)(((NU64)x_145) * ((NU64)y_102))));
  return result_13;}
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98){
  NI64 result_9;
  result_9 = ((NI64)((NU64)(((NU64)x_141) - ((NU64)y_98))));
  return result_9;}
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
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
