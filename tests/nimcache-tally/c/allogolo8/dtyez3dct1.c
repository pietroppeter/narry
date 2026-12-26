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
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
typedef struct openArray_0_Io5vg5v1_con0ljxz8{
  DType_0_dtyez3dct1* a_0;
  NI64 len_0;}
openArray_0_Io5vg5v1_con0ljxz8;
typedef struct X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1{
  DType_0_dtyez3dct1 a[IL64(2)];}
X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1{
  ErrorCode_0_sysvq0asl fld_0;
  DType_0_dtyez3dct1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1;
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
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
static inline DType_0_dtyez3dct1* getQ_11_I6o965cX60Qbody_0_dtyez3dct1(openArray_0_Io5vg5v1_con0ljxz8 xX60Qb_3, NI64 idxX60Qb_1);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern LongString_0_sysvq0asl const strlit_0_I7312419464253483109_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I1605344753774012712_con0ljxz8;
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
static inline NI64 len_6_Ianlwwu_con0ljxz8(openArray_0_Io5vg5v1_con0ljxz8 a_67);
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I3306075527237291037_dtyez3dct1 = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "no dtype holds both "}
;
LongString_0_sysvq0asl const strlit_0_I16354812337345655622_dtyez3dct1 = {
  .fullLen_0 = IL64(62), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": convert one of them with astype (NumPy would answer float64)"}
;
LongString_0_sysvq0asl const strlit_0_I17944441222078532960_dtyez3dct1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "resultType of no dtype"}
;
LongString_0_sysvq0asl const strlit_0_I6730945175603623908_dtyez3dct1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "no dtype holds all of "}
;
string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0){
  string_0_sysvq0asl result_0;
  nimStrWasMoved((&result_0));
  switch (d_0){
    case IL64(0):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 465726038532ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(1):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 242471561476ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(2):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 59586034690309ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(3):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 55196578113797ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(4):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 57408486271237ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(5):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 62072719766789ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(6):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 15254024880747782ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(7):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 14130323997160710ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(8):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 14696572485465350ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(9):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 3617362887538664967ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(10):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(11):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I7312419464253483109_con0ljxz8)}
        ;}}
    break;
    case IL64(12):
    {
      {
        result_0 = (string_0_sysvq0asl){
          .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I1605344753774012712_con0ljxz8)}
        ;}}
    break;}
  return result_0;}
DType_0_dtyez3dct1 dtypeNamed_0_dtyez3dct1(string_0_sysvq0asl s_0, NB8* ok_0){
  DType_0_dtyez3dct1 result_1;
  result_1 = IL64(0);
  (*ok_0) = NIM_FALSE;
  {
    DType_0_dtyez3dct1 X60Qii_0 = IL64(0);
    {
      string_0_sysvq0asl X60Qii_2 = name_0_dtyez3dct1(X60Qii_0);
      NB8 X60Qii_3 = eqQ_21_sysvq0asl(X60Qii_2, s_0);
      if  (X60Qii_3) {
        {
          result_1 = X60Qii_0;
          (*ok_0) = NIM_TRUE;}}
      ;
      nimStrDestroy(X60Qii_2);}
    if  (X60Qii_0 == IL64(12)) {
      {
        goto X60Qii_1;}}
    ;
    while  (NIM_TRUE) {
      X60Qii_0 = ((DType_0_dtyez3dct1)(X60Qii_0 + ((DType_0_dtyez3dct1)IL64(1))));
      {
        string_0_sysvq0asl X60Qrot_18 = name_0_dtyez3dct1(X60Qii_0);
        NB8 X60Qrot_19 = eqQ_21_sysvq0asl(X60Qrot_18, s_0);
        if  (X60Qrot_19) {
          {
            result_1 = X60Qii_0;
            (*ok_0) = NIM_TRUE;}}
        ;
        nimStrDestroy(X60Qrot_18);}
      if (!((!(X60Qii_0 == IL64(12))))) break;}
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  return result_1;}
DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1){
  DKind_0_dtyez3dct1 result_2;
  switch (d_1){
    case IL64(0):
    {
      {
        result_2 = IL64(0);}}
    break;
    case IL64(1):
    case IL64(2):
    case IL64(3):
    case IL64(4):
    {
      {
        result_2 = IL64(1);}}
    break;
    case IL64(5):
    case IL64(6):
    case IL64(7):
    case IL64(8):
    {
      {
        result_2 = IL64(2);}}
    break;
    case IL64(9):
    case IL64(10):
    {
      {
        result_2 = IL64(3);}}
    break;
    case IL64(11):
    case IL64(12):
    {
      {
        result_2 = IL64(4);}}
    break;}
  return result_2;}
NI64 bits_0_dtyez3dct1(DType_0_dtyez3dct1 d_2){
  NI64 result_3;
  switch (d_2){
    case IL64(0):
    case IL64(1):
    case IL64(5):
    {
      {
        result_3 = IL64(8);}}
    break;
    case IL64(2):
    case IL64(6):
    {
      {
        result_3 = IL64(16);}}
    break;
    case IL64(3):
    case IL64(7):
    case IL64(9):
    {
      {
        result_3 = IL64(32);}}
    break;
    case IL64(4):
    case IL64(8):
    case IL64(10):
    case IL64(11):
    {
      {
        result_3 = IL64(64);}}
    break;
    case IL64(12):
    {
      {
        result_3 = IL64(128);}}
    break;}
  return result_3;}
NB8 isInteger_0_dtyez3dct1(DType_0_dtyez3dct1 d_3){
  NB8 result_4;
  NB8 X60Qx_2;
  DKind_0_dtyez3dct1 X60Qx_3;
  {
    {
      switch (d_3){
        case IL64(0):
        {
          {
            X60Qx_3 = IL64(0);}}
        break;
        case IL64(1):
        case IL64(2):
        case IL64(3):
        case IL64(4):
        {
          {
            X60Qx_3 = IL64(1);}}
        break;
        case IL64(5):
        case IL64(6):
        case IL64(7):
        case IL64(8):
        {
          {
            X60Qx_3 = IL64(2);}}
        break;
        case IL64(9):
        case IL64(10):
        {
          {
            X60Qx_3 = IL64(3);}}
        break;
        case IL64(11):
        case IL64(12):
        {
          {
            X60Qx_3 = IL64(4);}}
        break;}
      returnLabelX60Qh_3: ;}}
  if  (X60Qx_3 == IL64(1)) {
    {
      X60Qx_2 = NIM_TRUE;}}
  else {
    {
      DKind_0_dtyez3dct1 X60Qx_4;
      {
        {
          switch (d_3){
            case IL64(0):
            {
              {
                X60Qx_4 = IL64(0);}}
            break;
            case IL64(1):
            case IL64(2):
            case IL64(3):
            case IL64(4):
            {
              {
                X60Qx_4 = IL64(1);}}
            break;
            case IL64(5):
            case IL64(6):
            case IL64(7):
            case IL64(8):
            {
              {
                X60Qx_4 = IL64(2);}}
            break;
            case IL64(9):
            case IL64(10):
            {
              {
                X60Qx_4 = IL64(3);}}
            break;
            case IL64(11):
            case IL64(12):
            {
              {
                X60Qx_4 = IL64(4);}}
            break;}
          returnLabelX60Qh_6: ;}}
      X60Qx_2 = (X60Qx_4 == IL64(2));}}
  ;
  result_4 = X60Qx_2;
  return result_4;}
NB8 isNumeric_0_dtyez3dct1(DType_0_dtyez3dct1 d_4){
  NB8 result_5;
  DKind_0_dtyez3dct1 X60Qx_5;
  {
    {
      switch (d_4){
        case IL64(0):
        {
          {
            X60Qx_5 = IL64(0);}}
        break;
        case IL64(1):
        case IL64(2):
        case IL64(3):
        case IL64(4):
        {
          {
            X60Qx_5 = IL64(1);}}
        break;
        case IL64(5):
        case IL64(6):
        case IL64(7):
        case IL64(8):
        {
          {
            X60Qx_5 = IL64(2);}}
        break;
        case IL64(9):
        case IL64(10):
        {
          {
            X60Qx_5 = IL64(3);}}
        break;
        case IL64(11):
        case IL64(12):
        {
          {
            X60Qx_5 = IL64(4);}}
        break;}
      returnLabelX60Qh_9: ;}}
  result_5 = (!(X60Qx_5 == IL64(0)));
  return result_5;}
NB8 isRealFloat_0_dtyez3dct1(DType_0_dtyez3dct1 d_5){
  NB8 result_6;
  DKind_0_dtyez3dct1 X60Qx_6;
  {
    {
      switch (d_5){
        case IL64(0):
        {
          {
            X60Qx_6 = IL64(0);}}
        break;
        case IL64(1):
        case IL64(2):
        case IL64(3):
        case IL64(4):
        {
          {
            X60Qx_6 = IL64(1);}}
        break;
        case IL64(5):
        case IL64(6):
        case IL64(7):
        case IL64(8):
        {
          {
            X60Qx_6 = IL64(2);}}
        break;
        case IL64(9):
        case IL64(10):
        {
          {
            X60Qx_6 = IL64(3);}}
        break;
        case IL64(11):
        case IL64(12):
        {
          {
            X60Qx_6 = IL64(4);}}
        break;}
      returnLabelX60Qh_12: ;}}
  result_6 = (X60Qx_6 == IL64(3));
  return result_6;}
NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6){
  NB8 result_7;
  DKind_0_dtyez3dct1 X60Qx_7;
  {
    {
      switch (d_6){
        case IL64(0):
        {
          {
            X60Qx_7 = IL64(0);}}
        break;
        case IL64(1):
        case IL64(2):
        case IL64(3):
        case IL64(4):
        {
          {
            X60Qx_7 = IL64(1);}}
        break;
        case IL64(5):
        case IL64(6):
        case IL64(7):
        case IL64(8):
        {
          {
            X60Qx_7 = IL64(2);}}
        break;
        case IL64(9):
        case IL64(10):
        {
          {
            X60Qx_7 = IL64(3);}}
        break;
        case IL64(11):
        case IL64(12):
        {
          {
            X60Qx_7 = IL64(4);}}
        break;}
      returnLabelX60Qh_15: ;}}
  result_7 = (X60Qx_7 == IL64(4));
  return result_7;}
DType_0_dtyez3dct1 realDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_7){
  DType_0_dtyez3dct1 result_8;
  if  (d_7 == IL64(11)) {
    {
      result_8 = IL64(9);}}
  else {
    {
      if  (d_7 == IL64(12)) {
        {
          result_8 = IL64(10);}}
      else {
        {
          result_8 = d_7;}}
      ;}}
  ;
  return result_8;}
DType_0_dtyez3dct1 complexDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_8){
  DType_0_dtyez3dct1 result_9;
  if  (d_8 == IL64(9)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(d_8 == IL64(11)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_9 = IL64(11);}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    result_9 = IL64(12);}
  XC2QXB4Qce_2: ;
  return result_9;}
DType_0_dtyez3dct1 signedOf_0_dtyez3dct1(NI64 bits_0){
  DType_0_dtyez3dct1 result_10;
  if  (bits_0 <= IL64(8)) {
    {
      result_10 = IL64(1);}}
  else {
    {
      if  (bits_0 <= IL64(16)) {
        {
          result_10 = IL64(2);}}
      else {
        {
          if  (bits_0 <= IL64(32)) {
            {
              result_10 = IL64(3);}}
          else {
            {
              result_10 = IL64(4);}}
          ;}}
      ;}}
  ;
  return result_10;}
DType_0_dtyez3dct1 unsignedOf_0_dtyez3dct1(NI64 bits_1){
  DType_0_dtyez3dct1 result_11;
  if  (bits_1 <= IL64(8)) {
    {
      result_11 = IL64(5);}}
  else {
    {
      if  (bits_1 <= IL64(16)) {
        {
          result_11 = IL64(6);}}
      else {
        {
          if  (bits_1 <= IL64(32)) {
            {
              result_11 = IL64(7);}}
          else {
            {
              result_11 = IL64(8);}}
          ;}}
      ;}}
  ;
  return result_11;}
NI64 floatBitsFor_0_dtyez3dct1(DType_0_dtyez3dct1 d_9){
  NI64 result_12;
  DKind_0_dtyez3dct1 X60Qx_8;
  {
    {
      switch (d_9){
        case IL64(0):
        {
          {
            X60Qx_8 = IL64(0);}}
        break;
        case IL64(1):
        case IL64(2):
        case IL64(3):
        case IL64(4):
        {
          {
            X60Qx_8 = IL64(1);}}
        break;
        case IL64(5):
        case IL64(6):
        case IL64(7):
        case IL64(8):
        {
          {
            X60Qx_8 = IL64(2);}}
        break;
        case IL64(9):
        case IL64(10):
        {
          {
            X60Qx_8 = IL64(3);}}
        break;
        case IL64(11):
        case IL64(12):
        {
          {
            X60Qx_8 = IL64(4);}}
        break;}
      returnLabelX60Qh_18: ;}}
  switch (X60Qx_8){
    case IL64(0):
    {
      {
        result_12 = IL64(32);}}
    break;
    case IL64(1):
    case IL64(2):
    {
      {
        NI64 X60Qx_9;
        NI64 X60Qx_10;
        {
          {
            switch (d_9){
              case IL64(0):
              case IL64(1):
              case IL64(5):
              {
                {
                  X60Qx_10 = IL64(8);}}
              break;
              case IL64(2):
              case IL64(6):
              {
                {
                  X60Qx_10 = IL64(16);}}
              break;
              case IL64(3):
              case IL64(7):
              case IL64(9):
              {
                {
                  X60Qx_10 = IL64(32);}}
              break;
              case IL64(4):
              case IL64(8):
              case IL64(10):
              case IL64(11):
              {
                {
                  X60Qx_10 = IL64(64);}}
              break;
              case IL64(12):
              {
                {
                  X60Qx_10 = IL64(128);}}
              break;}
            returnLabelX60Qh_21: ;}}
        if  (X60Qx_10 <= IL64(16)) {
          {
            X60Qx_9 = IL64(32);}}
        else {
          {
            X60Qx_9 = IL64(64);}}
        ;
        result_12 = X60Qx_9;}}
    break;
    case IL64(3):
    {
      {
        {
          {
            switch (d_9){
              case IL64(0):
              case IL64(1):
              case IL64(5):
              {
                {
                  result_12 = IL64(8);}}
              break;
              case IL64(2):
              case IL64(6):
              {
                {
                  result_12 = IL64(16);}}
              break;
              case IL64(3):
              case IL64(7):
              case IL64(9):
              {
                {
                  result_12 = IL64(32);}}
              break;
              case IL64(4):
              case IL64(8):
              case IL64(10):
              case IL64(11):
              {
                {
                  result_12 = IL64(64);}}
              break;
              case IL64(12):
              {
                {
                  result_12 = IL64(128);}}
              break;}
            returnLabelX60Qh_24: ;}}}}
    break;
    case IL64(4):
    {
      {
        NI64 X60Qx_11;
        {
          {
            switch (d_9){
              case IL64(0):
              case IL64(1):
              case IL64(5):
              {
                {
                  X60Qx_11 = IL64(8);}}
              break;
              case IL64(2):
              case IL64(6):
              {
                {
                  X60Qx_11 = IL64(16);}}
              break;
              case IL64(3):
              case IL64(7):
              case IL64(9):
              {
                {
                  X60Qx_11 = IL64(32);}}
              break;
              case IL64(4):
              case IL64(8):
              case IL64(10):
              case IL64(11):
              {
                {
                  X60Qx_11 = IL64(64);}}
              break;
              case IL64(12):
              {
                {
                  X60Qx_11 = IL64(128);}}
              break;}
            returnLabelX60Qh_27: ;}}
        result_12 = ((NI64)(X60Qx_11 / IL64(2)));}}
    break;}
  return result_12;}
DType_0_dtyez3dct1 promote_0_dtyez3dct1(openArray_0_Io5vg5v1_con0ljxz8 dtypes_0, NB8* ok_1){
  DType_0_dtyez3dct1 result_13;
  NB8 complex_0 = NIM_FALSE;
  NB8 inexact_0 = NIM_FALSE;
  NI64 width_0 = IL64(32);
  NI64 signed_0 = IL64(0);
  NI64 unsigned_0 = IL64(0);
  {
    NI64 X60Qii_4 = IL64(0);
    NI64 X60Qii_5 = len_6_Ianlwwu_con0ljxz8(dtypes_0);
    if  (X60Qii_4 < X60Qii_5) {
      while  (NIM_TRUE) {
        {
          DType_0_dtyez3dct1* X60Qii_6 = getQ_11_I6o965cX60Qbody_0_dtyez3dct1(dtypes_0, X60Qii_4);
          {
            NI64 X60Qii_8 = floatBitsFor_0_dtyez3dct1((*X60Qii_6));
            width_0 = max_3_sysvq0asl(width_0, X60Qii_8);
            DKind_0_dtyez3dct1 X60Qii_9 = kind_0_dtyez3dct1((*X60Qii_6));
            switch (X60Qii_9){
              case IL64(0):
              {
                {
                  }}
              break;
              case IL64(1):
              {
                {
                  NI64 X60Qii_10 = bits_0_dtyez3dct1((*X60Qii_6));
                  signed_0 = max_3_sysvq0asl(signed_0, X60Qii_10);}}
              break;
              case IL64(2):
              {
                {
                  NI64 X60Qii_11 = bits_0_dtyez3dct1((*X60Qii_6));
                  unsigned_0 = max_3_sysvq0asl(unsigned_0, X60Qii_11);}}
              break;
              case IL64(3):
              {
                {
                  inexact_0 = NIM_TRUE;}}
              break;
              case IL64(4):
              {
                {
                  complex_0 = NIM_TRUE;}}
              break;}}
          X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
        X60Qii_5 = len_6_Ianlwwu_con0ljxz8(dtypes_0);
        if (!(X60Qii_4 < X60Qii_5)) break;}}
    ;
    X60Qii_7: ;}
  XC2QXB4Qlx_1: ;
  (*ok_1) = NIM_TRUE;
  if  (complex_0) {
    {
      DType_0_dtyez3dct1 X60Qx_16;
      if  (width_0 == IL64(32)) {
        {
          X60Qx_16 = IL64(11);}}
      else {
        {
          X60Qx_16 = IL64(12);}}
      ;
      result_13 = X60Qx_16;}}
  else {
    {
      if  (inexact_0) {
        {
          DType_0_dtyez3dct1 X60Qx_17;
          if  (width_0 == IL64(32)) {
            {
              X60Qx_17 = IL64(9);}}
          else {
            {
              X60Qx_17 = IL64(10);}}
          ;
          result_13 = X60Qx_17;}}
      else {
        {
          if  ((!(IL64(0) < signed_0))) {
            goto XC2QXB4Qcl_5;}
          ;
          XC2QXB4Qcz_6: ;
          if  ((!(IL64(0) < unsigned_0))) {
            goto XC2QXB4Qcl_5;}
          ;
          XC2QXB4Qct_3: ;
          {
            if  (unsigned_0 == IL64(64)) {
              {
                (*ok_1) = NIM_FALSE;
                result_13 = IL64(8);}}
            else {
              {
                NI64 X60Qx_18 = max_3_sysvq0asl(signed_0, ((NI64)(IL64(2) * unsigned_0)));
                result_13 = signedOf_0_dtyez3dct1(X60Qx_18);}}
            ;}
          goto XC2QXB4Qce_4;
          XC2QXB4Qcl_5: ;
          {
            if  (IL64(0) < signed_0) {
              {
                result_13 = signedOf_0_dtyez3dct1(signed_0);}}
            else {
              {
                if  (IL64(0) < unsigned_0) {
                  {
                    result_13 = unsignedOf_0_dtyez3dct1(unsigned_0);}}
                else {
                  {
                    result_13 = IL64(0);}}
                ;}}
            ;}
          XC2QXB4Qce_4: ;}}
      ;}}
  ;
  return result_13;}
DType_0_dtyez3dct1 promote_1_dtyez3dct1(DType_0_dtyez3dct1 a_0, DType_0_dtyez3dct1 b_0, NB8* ok_2){
  DType_0_dtyez3dct1 result_14;
  X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1 X60QconstRefTemp_0 = (X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1){
    .a = {
      a_0, b_0}}
  ;
  openArray_0_Io5vg5v1_con0ljxz8 X60Qx_19;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_19 = (openArray_0_Io5vg5v1_con0ljxz8){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_19 = (openArray_0_Io5vg5v1_con0ljxz8){
            .a_0 = ((DType_0_dtyez3dct1*)(&(*(&X60QconstRefTemp_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_30: ;}}
  result_14 = promote_0_dtyez3dct1(X60Qx_19, ok_2);
  return result_14;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_dtyez3dct1(DType_0_dtyez3dct1 a_1, DType_0_dtyez3dct1 b_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 result_16;
  result_16.fld_0 = IL64(0);
  NB8 ok_3 = NIM_FALSE;
  DType_0_dtyez3dct1 X60Qxc_0;
  {
    {
      X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1 X60QconstRefTempX60Qh_35 = (X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1){
        .a = {
          a_1, b_1}}
      ;
      openArray_0_Io5vg5v1_con0ljxz8 X60QxX60Qh_36;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60QxX60Qh_36 = (openArray_0_Io5vg5v1_con0ljxz8){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60QxX60Qh_36 = (openArray_0_Io5vg5v1_con0ljxz8){
                .a_0 = ((DType_0_dtyez3dct1*)(&(*(&X60QconstRefTempX60Qh_35)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_40: ;}}
      X60Qxc_0 = promote_0_dtyez3dct1(X60QxX60Qh_36, (&ok_3));
      returnLabelX60Qh_37: ;}}
  result_16.fld_1 = X60Qxc_0;
  if  ((!ok_3)) {
    {
      string_0_sysvq0asl X60Qdc_1 = name_0_dtyez3dct1(a_1);
      string_0_sysvq0asl X60Qdc_2 = name_0_dtyez3dct1(b_1);
      NI64 X60Qx_20 = len_4_sysvq0asl(X60Qdc_1);
      NI64 X60Qx_21 = len_4_sysvq0asl(X60Qdc_2);
      string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_20 + X60Qx_21)) + IL64(87))));
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 8104636977819643646ull, .more_0 = (&strlit_0_I3306075527237291037_dtyez3dct1)}
      );
      add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 7311152469766060798ull, .more_0 = (&strlit_0_I16354812337345655622_dtyez3dct1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_3);
      if  (X60QcanRaise_0) {
        result_16.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_3);
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        exc_0_sysvq0asl = X60QexitExc_0;
        return result_16;}
      ;
      nimStrDestroy(X60Qdc_3);
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}}
  ;
  return result_16;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_1_dtyez3dct1(openArray_0_Io5vg5v1_con0ljxz8 dtypes_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 result_17;
  result_17.fld_0 = IL64(0);
  NI64 X60Qx_22;
  {
    {
      X60Qx_22 = dtypes_1.len_0;
      returnLabelX60Qh_43: ;}}
  if  (X60Qx_22 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 6085608248187384574ull, .more_0 = (&strlit_0_I17944441222078532960_dtyez3dct1)}
      );
      if  (X60QcanRaise_0) {
        result_17.fld_0 = X60QcanRaise_0;
        return result_17;}
      ;}}
  ;
  NB8 ok_4 = NIM_FALSE;
  DType_0_dtyez3dct1 X60Qxc_1 = promote_0_dtyez3dct1(dtypes_1, (&ok_4));
  result_17.fld_1 = X60Qxc_1;
  if  ((!ok_4)) {
    {
      string_0_sysvq0asl list_0 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      ;
      {
        NI64 X60Qii_12 = IL64(0);
        NI64 X60Qii_13;
        {
          {
            X60Qii_13 = dtypes_1.len_0;
            returnLabelX60Qh_46: ;}}
        if  (X60Qii_12 < X60Qii_13) {
          while  (NIM_TRUE) {
            {
              DType_0_dtyez3dct1* X60Qii_14;
              {
                {
                  X60Qii_14 = (&dtypes_1.a_0[X60Qii_12]);
                  returnLabelX60Qh_50: ;}}
              {
                NI64 X60Qii_16 = len_4_sysvq0asl(list_0);
                if  (IL64(0) < X60Qii_16) {
                  {
                    add_2_sysvq0asl((&list_0), (string_0_sysvq0asl){
                      .bytes_0 = 2108418ull, .more_0 = NIM_NIL}
                    );}}
                ;
                string_0_sysvq0asl X60Qii_17 = name_0_dtyez3dct1((*X60Qii_14));
                add_2_sysvq0asl((&list_0), X60Qii_17);
                nimStrDestroy(X60Qii_17);}
              X60Qii_12 = ((NI64)(X60Qii_12 + IL64(1)));}
            {
              {
                X60Qii_13 = dtypes_1.len_0;
                returnLabelX60Qh_53: ;}}
            if (!(X60Qii_12 < X60Qii_13)) break;}}
        ;
        X60Qii_15: ;}
      XC2QXB4Qlx_1: ;
      NI64 X60Qx_25 = len_4_sysvq0asl(list_0);
      string_0_sysvq0asl X60Qdc_4 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_25 + IL64(84))));
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 8104636977819643646ull, .more_0 = (&strlit_0_I6730945175603623908_dtyez3dct1)}
      );
      add_2_sysvq0asl((&X60Qdc_4), list_0);
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 7311152469766060798ull, .more_0 = (&strlit_0_I16354812337345655622_dtyez3dct1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_4);
      if  (X60QcanRaise_1) {
        result_17.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_4);
        nimStrDestroy(list_0);
        exc_0_sysvq0asl = X60QexitExc_1;
        return result_17;}
      ;
      nimStrDestroy(X60Qdc_4);
      nimStrDestroy(list_0);}}
  ;
  return result_17;}
NB8 canCast_0_dtyez3dct1(DType_0_dtyez3dct1 source_0, DType_0_dtyez3dct1 to_0){
  NB8 result_19;
  NB8 ok_5 = NIM_FALSE;
  DType_0_dtyez3dct1 both_0;
  {
    {
      X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1 X60QconstRefTempX60Qh_58 = (X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1){
        .a = {
          source_0, to_0}}
      ;
      openArray_0_Io5vg5v1_con0ljxz8 X60QxX60Qh_59;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60QxX60Qh_59 = (openArray_0_Io5vg5v1_con0ljxz8){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60QxX60Qh_59 = (openArray_0_Io5vg5v1_con0ljxz8){
                .a_0 = ((DType_0_dtyez3dct1*)(&(*(&X60QconstRefTempX60Qh_58)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_63: ;}}
      both_0 = promote_0_dtyez3dct1(X60QxX60Qh_59, (&ok_5));
      returnLabelX60Qh_60: ;}}
  NB8 X60Qx_26;
  if  (ok_5) {
    {
      X60Qx_26 = (both_0 == to_0);}}
  else {
    {
      X60Qx_26 = NIM_FALSE;}}
  ;
  result_19 = X60Qx_26;
  return result_19;}
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_0_Iqbmvbh1_dtyez3dct1(X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1* x_2){
  openArray_0_Io5vg5v1_con0ljxz8 result_21;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_21 = (openArray_0_Io5vg5v1_con0ljxz8){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_21 = (openArray_0_Io5vg5v1_con0ljxz8){
        .a_0 = ((DType_0_dtyez3dct1*)(&(*x_2))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_21;}
static inline DType_0_dtyez3dct1* getQ_11_I6o965cX60Qbody_0_dtyez3dct1(openArray_0_Io5vg5v1_con0ljxz8 xX60Qb_3, NI64 idxX60Qb_1){
  DType_0_dtyez3dct1* result_26;
  result_26 = (&xX60Qb_3.a_0[idxX60Qb_1]);
  return result_26;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline NI64 len_6_Ianlwwu_con0ljxz8(openArray_0_Io5vg5v1_con0ljxz8 a_67){
  NI64 result_191;
  result_191 = a_67.len_0;
  return result_191;}
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190){
  NI64 result_32;
  NI64 X60Qx_9;
  if  (y_190 <= x_237) {
    {
      X60Qx_9 = x_237;}}
  else {
    {
      X60Qx_9 = y_190;}}
  ;
  result_32 = X60Qx_9;
  return result_32;}
