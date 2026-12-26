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
typedef NU8 Way_0_wavrzxa1x;

#define wForward_0_wavrzxa1x ((NU8)IL64(0))
#define wBack_0_wavrzxa1x ((NU8)IL64(1))
#define wReal_0_wavrzxa1x ((NU8)IL64(2))
#define wRealWhole_0_wavrzxa1x ((NU8)IL64(3))
#define wToReal_0_wavrzxa1x ((NU8)IL64(4))
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct Passes_0_wavrzxa1x{
  NI64 n_0;
  seq_0_Iotb7mc_alg6wab0a factors_0;
  seq_0_Izimvvd1_ans73xenm re_0;
  seq_0_Izimvvd1_ans73xenm im_0;}
Passes_0_wavrzxa1x;
typedef struct Around_0_wavrzxa1x{
  NI64 n_0;
  Passes_0_wavrzxa1x passes_0;
  seq_0_Izimvvd1_ans73xenm re_0;
  seq_0_Izimvvd1_ans73xenm im_0;
  seq_0_Izimvvd1_ans73xenm wre_0;
  seq_0_Izimvvd1_ans73xenm wim_0;}
Around_0_wavrzxa1x;
typedef struct Plan_0_wavrzxa1x{
  NI64 n_0;
  NB8 inPasses_0;
  Passes_0_wavrzxa1x passes_0;
  Around_0_wavrzxa1x around_0;}
Plan_0_wavrzxa1x;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x{
  ErrorCode_0_sysvq0asl fld_0;
  Passes_0_wavrzxa1x fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x;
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
typedef struct X60Qt_0_IAarrayAiS64ZS3_ask8eew22{
  NI64 a[IL64(3)];}
X60Qt_0_IAarrayAiS64ZS3_ask8eew22;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_wavrzxa1x{
  ErrorCode_0_sysvq0asl fld_0;
  Around_0_wavrzxa1x fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_wavrzxa1x;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_wavrzxa1x{
  ErrorCode_0_sysvq0asl fld_0;
  Plan_0_wavrzxa1x fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_wavrzxa1x;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Izimvvd1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_wavrzxa1x(NI64 sizeX60Qb_2);
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(NI64 sizeX60Qb_4);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_wavrzxa1x(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_13, NI64 idxX60Qb_1);
void eQdestroyQ_SX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x(Passes_0_wavrzxa1x* dest_0);
void eQwasmovedQ_SX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x(Passes_0_wavrzxa1x* dest_0);
void eQdestroyQ_SX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x(Around_0_wavrzxa1x* dest_0);
void eQwasmovedQ_SX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x(Around_0_wavrzxa1x* dest_0);
void eQdestroyQ_SX50lanX2e0X2ewavrzxa1x_0_wavrzxa1x(Plan_0_wavrzxa1x* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_wavrzxa1x* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_wavrzxa1x* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_wavrzxa1x* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_wavrzxa1x* dest_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I18379272799612419387_alg6wab0a;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9);
static inline NI64 nimCheckDiv(NI64 d_0);
extern NF64 cos_1_trie5hbg31(NF64 x_20);
extern NF64 sin_1_trie5hbg31(NF64 x_18);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline NF64* rowOf_0_Iorj5i8_deceqey121(seq_0_Izimvvd1_ans73xenm s_43);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iio9mtp_dir38pj6l(X60Qt_0_IAarrayAiS64ZS3_ask8eew22* x_10);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern LongString_0_sysvq0asl const strlit_0_I10520234568956092726_fou1hvkhq;
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline NI64 memSizeInBytes_0_I9xmoo4_ans73xenm(NI64 size_14);
static inline NB8 seqFenceEnter_0_Itfcbe51_ans73xenm(void);
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
LongString_0_sysvq0asl const strlit_0_I17408584197547565967_wavrzxa1x = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a Fourier transform of "}
;
LongString_0_sysvq0asl const strlit_0_I17638451047908075467_wavrzxa1x = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " numbers in passes"}
;
LongString_0_sysvq0asl const strlit_0_I2428078395158467342_wavrzxa1x = {
  .fullLen_0 = IL64(47), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a Fourier transform of an array of another size"}
;
seq_0_Izimvvd1_ans73xenm floats_0_wavrzxa1x(NI64 n_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_0;
  {
    {
      (*(&result_0)).len_0 = IL64(0);
      (*(&result_0)).data_0 = NIM_NIL;
      returnLabelX60Qh_2: ;}}
  {
    {
      {
        {
          (*(&result_0)).len_0 = IL64(0);
          (*(&result_0)).data_0 = NIM_NIL;
          returnLabelX60Qh_12: ;}}
      {
        {
          if  ((!(IL64(0) <= n_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (n_0 == IL64(0)) {
                result_0 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = n_0, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_18;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_24;
                    LENGC_OVF_ = __builtin_mul_overflow(n_0, sizeof(NF64), &X60QconstRefTempX60Qh_24);
                    memSizeX60Qh_18 = X60QconstRefTempX60Qh_24;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_26;}
                    ;
                    XC2QXB4QczX60Qh_25: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < n_0))) {
                      goto XC2QXB4QceX60Qh_27;}
                    ;
                    XC2QXB4QctX60Qh_26: ;
                    {
                      memSizeX60Qh_18 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_27: ;
                    returnLabelX60Qh_28: ;}}
                void* X60QxX60Qh_19 = alloc_1_sysvq0asl(memSizeX60Qh_18);
                result_0 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = n_0, .data_0 = ((NF64*)X60QxX60Qh_19)}
                ;
                if  ((!(result_0.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_20 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  result_0.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_18);}
                ;}
              ;
              returnLabelX60Qh_21: ;}}
          returnLabelX60Qh_15: ;}}
      goto XC2QXB4QceX60Qh_9;
      XC2QXB4QczX60Qh_6: ;
      if  ((!(IL64(0) < n_0))) {
        goto XC2QXB4QceX60Qh_9;}
      ;
      XC2QXB4QctX60Qh_7: ;
      {
        NF64* X60QxX60Qh_8;
        {
          {
            if  ((!(IL64(0) < (*(&result_0)).len_0))) {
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
                X60QxX60Qh_8 = (&(*(&(*(&result_0)))).data_0[IL64(0)]);
                returnLabelX60Qh_36: ;}}
            returnLabelX60Qh_32: ;}}
        zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_8)))), ((NI64)(n_0 * sizeof(NF64))));}
      XC2QXB4QceX60Qh_9: ;
      returnLabelX60Qh_10: ;}}
  return result_0;}
void pointAt_0_wavrzxa1x(NI64 k_0, NI64 n_1, NF64* re_0, NF64* im_0){
  NI64 eighths_0 = ((NI64)(IL64(8) * k_0));
  NI64 X60Qxc_0 = nimCheckDiv(((NI64)n_1));
  NI64 eighth_0 = ((NI64)_Qlengc_sdiv64(eighths_0, ((NI64)X60Qxc_0)));
  NI64 over_0 = ((NI64)(eighths_0 - ((NI64)(eighth_0 * n_1))));
  NI64 X60Qx_0;
  if  (((NI64)(eighth_0 % IL64(2))) == IL64(0)) {
    {
      X60Qx_0 = over_0;}}
  else {
    {
      X60Qx_0 = ((NI64)(n_1 - over_0));}}
  ;
  NF64 t_0 = ((NF64)(((NF64)(((NF64)X60Qx_0) * 3.141592653589793)) / ((NF64)((NI64)(IL64(4) * n_1)))));
  NF64 c_1 = cos_1_trie5hbg31(t_0);
  NF64 s_17 = sin_1_trie5hbg31(t_0);
  switch (eighth_0){
    case IL64(0):
    {
      {
        (*re_0) = c_1;
        (*im_0) = ((NF64)(0.0 - s_17));}}
    break;
    case IL64(1):
    {
      {
        (*re_0) = s_17;
        (*im_0) = ((NF64)- c_1);}}
    break;
    case IL64(2):
    {
      {
        (*re_0) = ((NF64)- s_17);
        (*im_0) = ((NF64)- c_1);}}
    break;
    case IL64(3):
    {
      {
        (*re_0) = ((NF64)- c_1);
        (*im_0) = ((NF64)- s_17);}}
    break;
    case IL64(4):
    {
      {
        (*re_0) = ((NF64)- c_1);
        (*im_0) = s_17;}}
    break;
    case IL64(5):
    {
      {
        (*re_0) = ((NF64)- s_17);
        (*im_0) = c_1;}}
    break;
    case IL64(6):
    {
      {
        (*re_0) = s_17;
        (*im_0) = c_1;}}
    break;
    default:
    {
      {
        (*re_0) = c_1;
        (*im_0) = s_17;}}
    break;}}
void circle_0_wavrzxa1x(NI64 n_2, seq_0_Izimvvd1_ans73xenm* re_1, seq_0_Izimvvd1_ans73xenm* im_1){
  seq_0_Izimvvd1_ans73xenm X60Qx_1 = floats_0_wavrzxa1x(n_2);
  eQdestroy_1_Ittbaxj1_ans73xenm((*re_1));
  (*re_1) = X60Qx_1;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_1));
  seq_0_Izimvvd1_ans73xenm X60Qx_2 = floats_0_wavrzxa1x(n_2);
  eQdestroy_1_Ittbaxj1_ans73xenm((*im_1));
  (*im_1) = X60Qx_2;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_2));
  NF64* x_6 = rowToWrite_0_I89wz3t_cpuy20tdr1(re_1);
  NF64* y_5 = rowToWrite_0_I89wz3t_cpuy20tdr1(im_1);
  NF64 a_12 = 0.0;
  NF64 b_11 = 0.0;
  NI64 eighth_1 = ((NI64)(n_2 / IL64(8)));
  NI64 quarter_0 = ((NI64)(n_2 / IL64(4)));
  NI64 half_0 = ((NI64)(n_2 / IL64(2)));
  NI64 X60Qx_3;
  if  (((NI64)(n_2 % IL64(8))) == IL64(0)) {
    {
      X60Qx_3 = eighth_1;}}
  else {
    {
      X60Qx_3 = half_0;}}
  ;
  NI64 computed_0 = X60Qx_3;
  NI64 k_1 = IL64(0);
  while  (NIM_TRUE) {
    if  ((!(k_1 <= computed_0))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_6: ;
    if  ((!(k_1 < n_2))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qct_3: ;
    {
      pointAt_0_wavrzxa1x(k_1, n_2, (&a_12), (&b_11));
      x_6[k_1] = a_12;
      y_5[k_1] = b_11;
      k_1 = ((NI64)(k_1 + IL64(1)));}
    goto XC2QXB4Qce_4;
    XC2QXB4Qcl_5: ;
    {
      goto XC2QXB4Qlx_1;}
    XC2QXB4Qce_4: ;}
  XC2QXB4Qlx_1: ;
  if  (((NI64)(n_2 % IL64(8))) == IL64(0)) {
    {
      if  (k_1 <= quarter_0) {
        while  (NIM_TRUE) {
          {
            x_6[k_1] = ((NF64)- y_5[((NI64)(quarter_0 - k_1))]);
            y_5[k_1] = ((NF64)- x_6[((NI64)(quarter_0 - k_1))]);
            k_1 = ((NI64)(k_1 + IL64(1)));}
          if (!(k_1 <= quarter_0)) break;}}
      ;
      XC2QXB4Qlx_7: ;
      if  (k_1 <= half_0) {
        while  (NIM_TRUE) {
          {
            x_6[k_1] = ((NF64)- x_6[((NI64)(half_0 - k_1))]);
            y_5[k_1] = y_5[((NI64)(half_0 - k_1))];
            k_1 = ((NI64)(k_1 + IL64(1)));}
          if (!(k_1 <= half_0)) break;}}
      ;
      XC2QXB4Qlx_9: ;}}
  ;
  if  (k_1 < n_2) {
    while  (NIM_TRUE) {
      {
        x_6[k_1] = x_6[((NI64)(n_2 - k_1))];
        y_5[k_1] = ((NF64)- y_5[((NI64)(n_2 - k_1))]);
        k_1 = ((NI64)(k_1 + IL64(1)));}
      if (!(k_1 < n_2)) break;}}
  ;
  XC2QXB4Qlx_11: ;
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_2);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_1);}
void two_0_wavrzxa1x(NF64* xr_0, NF64* xi_0, NF64* yr_0, NF64* yi_0, NI64 a_0, NI64 step_0, NI64 b_0, NI64 s_0, NF64 wr_0, NF64 wi_0){
  NI64 a1_1 = ((NI64)(a_0 + step_0));
  NI64 b1_0 = ((NI64)(b_0 + s_0));
  NI64 q_0 = IL64(0);
  if  (q_0 < s_0) {
    while  (NIM_TRUE) {
      {
        NF64 r_1 = ((NF64)(xr_0[((NI64)(a_0 + q_0))] - xr_0[((NI64)(a1_1 + q_0))]));
        NF64 i_0 = ((NF64)(xi_0[((NI64)(a_0 + q_0))] - xi_0[((NI64)(a1_1 + q_0))]));
        yr_0[((NI64)(b_0 + q_0))] = ((NF64)(xr_0[((NI64)(a_0 + q_0))] + xr_0[((NI64)(a1_1 + q_0))]));
        yi_0[((NI64)(b_0 + q_0))] = ((NF64)(xi_0[((NI64)(a_0 + q_0))] + xi_0[((NI64)(a1_1 + q_0))]));
        yr_0[((NI64)(b1_0 + q_0))] = ((NF64)(((NF64)(r_1 * wr_0)) - ((NF64)(i_0 * wi_0))));
        yi_0[((NI64)(b1_0 + q_0))] = ((NF64)(((NF64)(r_1 * wi_0)) + ((NF64)(i_0 * wr_0))));
        q_0 = ((NI64)(q_0 + IL64(1)));}
      if (!(q_0 < s_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void three_0_wavrzxa1x(NF64* xr_1, NF64* xi_1, NF64* yr_1, NF64* yi_1, NI64 a_1, NI64 step_1, NI64 b_1, NI64 s_1, NF64 w1r_0, NF64 w1i_0, NF64 w2r_0, NF64 w2i_0){
  NI64 a1_2 = ((NI64)(a_1 + step_1));
  NI64 a2_1 = ((NI64)(a1_2 + step_1));
  NI64 b1_1 = ((NI64)(b_1 + s_1));
  NI64 b2_0 = ((NI64)(b1_1 + s_1));
  NI64 q_1 = IL64(0);
  if  (q_1 < s_1) {
    while  (NIM_TRUE) {
      {
        NF64 tr_0 = ((NF64)(xr_1[((NI64)(a1_2 + q_1))] + xr_1[((NI64)(a2_1 + q_1))]));
        NF64 ti_0 = ((NF64)(xi_1[((NI64)(a1_2 + q_1))] + xi_1[((NI64)(a2_1 + q_1))]));
        NF64 dr_0 = ((NF64)(0.8660254037844386 * ((NF64)(xr_1[((NI64)(a1_2 + q_1))] - xr_1[((NI64)(a2_1 + q_1))]))));
        NF64 di_0 = ((NF64)(0.8660254037844386 * ((NF64)(xi_1[((NI64)(a1_2 + q_1))] - xi_1[((NI64)(a2_1 + q_1))]))));
        NF64 mr_0 = ((NF64)(xr_1[((NI64)(a_1 + q_1))] - ((NF64)(0.5 * tr_0))));
        NF64 mi_0 = ((NF64)(xi_1[((NI64)(a_1 + q_1))] - ((NF64)(0.5 * ti_0))));
        yr_1[((NI64)(b_1 + q_1))] = ((NF64)(xr_1[((NI64)(a_1 + q_1))] + tr_0));
        yi_1[((NI64)(b_1 + q_1))] = ((NF64)(xi_1[((NI64)(a_1 + q_1))] + ti_0));
        NF64 r1_0 = ((NF64)(mr_0 + di_0));
        NF64 i1_0 = ((NF64)(mi_0 - dr_0));
        NF64 r2_0 = ((NF64)(mr_0 - di_0));
        NF64 i2_0 = ((NF64)(mi_0 + dr_0));
        yr_1[((NI64)(b1_1 + q_1))] = ((NF64)(((NF64)(r1_0 * w1r_0)) - ((NF64)(i1_0 * w1i_0))));
        yi_1[((NI64)(b1_1 + q_1))] = ((NF64)(((NF64)(r1_0 * w1i_0)) + ((NF64)(i1_0 * w1r_0))));
        yr_1[((NI64)(b2_0 + q_1))] = ((NF64)(((NF64)(r2_0 * w2r_0)) - ((NF64)(i2_0 * w2i_0))));
        yi_1[((NI64)(b2_0 + q_1))] = ((NF64)(((NF64)(r2_0 * w2i_0)) + ((NF64)(i2_0 * w2r_0))));
        q_1 = ((NI64)(q_1 + IL64(1)));}
      if (!(q_1 < s_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void four_0_wavrzxa1x(NF64* xr_2, NF64* xi_2, NF64* yr_2, NF64* yi_2, NI64 a_2, NI64 step_2, NI64 b_2, NI64 s_2, NF64 w1r_1, NF64 w1i_1, NF64 w2r_1, NF64 w2i_1, NF64 w3r_0, NF64 w3i_0){
  NI64 a1_3 = ((NI64)(a_2 + step_2));
  NI64 a2_2 = ((NI64)(a1_3 + step_2));
  NI64 a3_0 = ((NI64)(a2_2 + step_2));
  NI64 b1_2 = ((NI64)(b_2 + s_2));
  NI64 b2_1 = ((NI64)(b1_2 + s_2));
  NI64 b3_0 = ((NI64)(b2_1 + s_2));
  NI64 q_2 = IL64(0);
  if  (q_2 < s_2) {
    while  (NIM_TRUE) {
      {
        NF64 pr_0 = ((NF64)(xr_2[((NI64)(a_2 + q_2))] + xr_2[((NI64)(a2_2 + q_2))]));
        NF64 pi_0 = ((NF64)(xi_2[((NI64)(a_2 + q_2))] + xi_2[((NI64)(a2_2 + q_2))]));
        NF64 mr_1 = ((NF64)(xr_2[((NI64)(a_2 + q_2))] - xr_2[((NI64)(a2_2 + q_2))]));
        NF64 mi_1 = ((NF64)(xi_2[((NI64)(a_2 + q_2))] - xi_2[((NI64)(a2_2 + q_2))]));
        NF64 tr_1 = ((NF64)(xr_2[((NI64)(a1_3 + q_2))] + xr_2[((NI64)(a3_0 + q_2))]));
        NF64 ti_1 = ((NF64)(xi_2[((NI64)(a1_3 + q_2))] + xi_2[((NI64)(a3_0 + q_2))]));
        NF64 dr_1 = ((NF64)(xr_2[((NI64)(a1_3 + q_2))] - xr_2[((NI64)(a3_0 + q_2))]));
        NF64 di_1 = ((NF64)(xi_2[((NI64)(a1_3 + q_2))] - xi_2[((NI64)(a3_0 + q_2))]));
        yr_2[((NI64)(b_2 + q_2))] = ((NF64)(pr_0 + tr_1));
        yi_2[((NI64)(b_2 + q_2))] = ((NF64)(pi_0 + ti_1));
        NF64 r1_1 = ((NF64)(mr_1 + di_1));
        NF64 i1_1 = ((NF64)(mi_1 - dr_1));
        NF64 r2_1 = ((NF64)(pr_0 - tr_1));
        NF64 i2_1 = ((NF64)(pi_0 - ti_1));
        NF64 r3_0 = ((NF64)(mr_1 - di_1));
        NF64 i3_0 = ((NF64)(mi_1 + dr_1));
        yr_2[((NI64)(b1_2 + q_2))] = ((NF64)(((NF64)(r1_1 * w1r_1)) - ((NF64)(i1_1 * w1i_1))));
        yi_2[((NI64)(b1_2 + q_2))] = ((NF64)(((NF64)(r1_1 * w1i_1)) + ((NF64)(i1_1 * w1r_1))));
        yr_2[((NI64)(b2_1 + q_2))] = ((NF64)(((NF64)(r2_1 * w2r_1)) - ((NF64)(i2_1 * w2i_1))));
        yi_2[((NI64)(b2_1 + q_2))] = ((NF64)(((NF64)(r2_1 * w2i_1)) + ((NF64)(i2_1 * w2r_1))));
        yr_2[((NI64)(b3_0 + q_2))] = ((NF64)(((NF64)(r3_0 * w3r_0)) - ((NF64)(i3_0 * w3i_0))));
        yi_2[((NI64)(b3_0 + q_2))] = ((NF64)(((NF64)(r3_0 * w3i_0)) + ((NF64)(i3_0 * w3r_0))));
        q_2 = ((NI64)(q_2 + IL64(1)));}
      if (!(q_2 < s_2)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void five_0_wavrzxa1x(NF64* xr_3, NF64* xi_3, NF64* yr_3, NF64* yi_3, NI64 a_3, NI64 step_3, NI64 b_3, NI64 s_3, NF64 w1r_2, NF64 w1i_2, NF64 w2r_2, NF64 w2i_2, NF64 w3r_1, NF64 w3i_1, NF64 w4r_0, NF64 w4i_0){
  NI64 a1_4 = ((NI64)(a_3 + step_3));
  NI64 a2_3 = ((NI64)(a1_4 + step_3));
  NI64 a3_1 = ((NI64)(a2_3 + step_3));
  NI64 a4_0 = ((NI64)(a3_1 + step_3));
  NI64 b1_3 = ((NI64)(b_3 + s_3));
  NI64 b2_2 = ((NI64)(b1_3 + s_3));
  NI64 b3_1 = ((NI64)(b2_2 + s_3));
  NI64 b4_0 = ((NI64)(b3_1 + s_3));
  NI64 q_3 = IL64(0);
  if  (q_3 < s_3) {
    while  (NIM_TRUE) {
      {
        NF64 tr_2 = ((NF64)(xr_3[((NI64)(a1_4 + q_3))] + xr_3[((NI64)(a4_0 + q_3))]));
        NF64 ti_2 = ((NF64)(xi_3[((NI64)(a1_4 + q_3))] + xi_3[((NI64)(a4_0 + q_3))]));
        NF64 dr_2 = ((NF64)(xr_3[((NI64)(a1_4 + q_3))] - xr_3[((NI64)(a4_0 + q_3))]));
        NF64 di_2 = ((NF64)(xi_3[((NI64)(a1_4 + q_3))] - xi_3[((NI64)(a4_0 + q_3))]));
        NF64 ur_1 = ((NF64)(xr_3[((NI64)(a2_3 + q_3))] + xr_3[((NI64)(a3_1 + q_3))]));
        NF64 ui_1 = ((NF64)(xi_3[((NI64)(a2_3 + q_3))] + xi_3[((NI64)(a3_1 + q_3))]));
        NF64 er_0 = ((NF64)(xr_3[((NI64)(a2_3 + q_3))] - xr_3[((NI64)(a3_1 + q_3))]));
        NF64 ei_0 = ((NF64)(xi_3[((NI64)(a2_3 + q_3))] - xi_3[((NI64)(a3_1 + q_3))]));
        NF64 mr_2 = ((NF64)(((NF64)(xr_3[((NI64)(a_3 + q_3))] + ((NF64)(0.30901699437494745 * tr_2)))) + ((NF64)(-0.8090169943749475 * ur_1))));
        NF64 mi_2 = ((NF64)(((NF64)(xi_3[((NI64)(a_3 + q_3))] + ((NF64)(0.30901699437494745 * ti_2)))) + ((NF64)(-0.8090169943749475 * ui_1))));
        NF64 nr_0 = ((NF64)(((NF64)(xr_3[((NI64)(a_3 + q_3))] + ((NF64)(-0.8090169943749475 * tr_2)))) + ((NF64)(0.30901699437494745 * ur_1))));
        NF64 ni_0 = ((NF64)(((NF64)(xi_3[((NI64)(a_3 + q_3))] + ((NF64)(-0.8090169943749475 * ti_2)))) + ((NF64)(0.30901699437494745 * ui_1))));
        NF64 gr_0 = ((NF64)(((NF64)(0.9510565162951535 * dr_2)) + ((NF64)(0.5877852522924731 * er_0))));
        NF64 gi_0 = ((NF64)(((NF64)(0.9510565162951535 * di_2)) + ((NF64)(0.5877852522924731 * ei_0))));
        NF64 hr_0 = ((NF64)(((NF64)(0.5877852522924731 * dr_2)) - ((NF64)(0.9510565162951535 * er_0))));
        NF64 hi_0 = ((NF64)(((NF64)(0.5877852522924731 * di_2)) - ((NF64)(0.9510565162951535 * ei_0))));
        yr_3[((NI64)(b_3 + q_3))] = ((NF64)(((NF64)(xr_3[((NI64)(a_3 + q_3))] + tr_2)) + ur_1));
        yi_3[((NI64)(b_3 + q_3))] = ((NF64)(((NF64)(xi_3[((NI64)(a_3 + q_3))] + ti_2)) + ui_1));
        NF64 r1_2 = ((NF64)(mr_2 + gi_0));
        NF64 i1_2 = ((NF64)(mi_2 - gr_0));
        NF64 r2_2 = ((NF64)(nr_0 + hi_0));
        NF64 i2_2 = ((NF64)(ni_0 - hr_0));
        NF64 r3_1 = ((NF64)(nr_0 - hi_0));
        NF64 i3_1 = ((NF64)(ni_0 + hr_0));
        NF64 r4_0 = ((NF64)(mr_2 - gi_0));
        NF64 i4_0 = ((NF64)(mi_2 + gr_0));
        yr_3[((NI64)(b1_3 + q_3))] = ((NF64)(((NF64)(r1_2 * w1r_2)) - ((NF64)(i1_2 * w1i_2))));
        yi_3[((NI64)(b1_3 + q_3))] = ((NF64)(((NF64)(r1_2 * w1i_2)) + ((NF64)(i1_2 * w1r_2))));
        yr_3[((NI64)(b2_2 + q_3))] = ((NF64)(((NF64)(r2_2 * w2r_2)) - ((NF64)(i2_2 * w2i_2))));
        yi_3[((NI64)(b2_2 + q_3))] = ((NF64)(((NF64)(r2_2 * w2i_2)) + ((NF64)(i2_2 * w2r_2))));
        yr_3[((NI64)(b3_1 + q_3))] = ((NF64)(((NF64)(r3_1 * w3r_1)) - ((NF64)(i3_1 * w3i_1))));
        yi_3[((NI64)(b3_1 + q_3))] = ((NF64)(((NF64)(r3_1 * w3i_1)) + ((NF64)(i3_1 * w3r_1))));
        yr_3[((NI64)(b4_0 + q_3))] = ((NF64)(((NF64)(r4_0 * w4r_0)) - ((NF64)(i4_0 * w4i_0))));
        yi_3[((NI64)(b4_0 + q_3))] = ((NF64)(((NF64)(r4_0 * w4i_0)) + ((NF64)(i4_0 * w4r_0))));
        q_3 = ((NI64)(q_3 + IL64(1)));}
      if (!(q_3 < s_3)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void pairInto_0_wavrzxa1x(NF64* y_0, NF64* x_0, NI64 b_4, NI64 a1_0, NI64 a2_0, NI64 s_4, NF64 by_0, NF64 sign_0, NB8 first_0){
  NI64 q_4 = IL64(0);
  if  (first_0) {
    {
      if  (q_4 < s_4) {
        while  (NIM_TRUE) {
          {
            y_0[((NI64)(b_4 + q_4))] = ((NF64)(by_0 * ((NF64)(x_0[((NI64)(a1_0 + q_4))] + ((NF64)(sign_0 * x_0[((NI64)(a2_0 + q_4))]))))));
            q_4 = ((NI64)(q_4 + IL64(1)));}
          if (!(q_4 < s_4)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  else {
    {
      if  (q_4 < s_4) {
        while  (NIM_TRUE) {
          {
            y_0[((NI64)(b_4 + q_4))] = ((NF64)(y_0[((NI64)(b_4 + q_4))] + ((NF64)(by_0 * ((NF64)(x_0[((NI64)(a1_0 + q_4))] + ((NF64)(sign_0 * x_0[((NI64)(a2_0 + q_4))]))))))));
            q_4 = ((NI64)(q_4 + IL64(1)));}
          if (!(q_4 < s_4)) break;}}
      ;
      XC2QXB4Qlx_3: ;}}
  ;}
void copyRow_0_wavrzxa1x(NF64* y_1, NF64* x_1, NI64 b_5, NI64 a_4, NI64 s_5){
  NI64 q_5 = IL64(0);
  if  (q_5 < s_5) {
    while  (NIM_TRUE) {
      {
        y_1[((NI64)(b_5 + q_5))] = x_1[((NI64)(a_4 + q_5))];
        q_5 = ((NI64)(q_5 + IL64(1)));}
      if (!(q_5 < s_5)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void addRow_0_wavrzxa1x(NF64* y_2, NF64* x_2, NI64 b_6, NI64 a_5, NI64 s_6){
  NI64 q_6 = IL64(0);
  if  (q_6 < s_6) {
    while  (NIM_TRUE) {
      {
        y_2[((NI64)(b_6 + q_6))] = ((NF64)(y_2[((NI64)(b_6 + q_6))] + x_2[((NI64)(a_5 + q_6))]));
        q_6 = ((NI64)(q_6 + IL64(1)));}
      if (!(q_6 < s_6)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void crossed_0_wavrzxa1x(NF64* yr_4, NF64* yi_4, NI64 b_7, NI64 c_0, NI64 s_7, NF64 ur_0, NF64 ui_0, NF64 vr_0, NF64 vi_0){
  NI64 q_7 = IL64(0);
  if  (q_7 < s_7) {
    while  (NIM_TRUE) {
      {
        NF64 r1_3 = ((NF64)(yr_4[((NI64)(b_7 + q_7))] + yi_4[((NI64)(c_0 + q_7))]));
        NF64 i1_3 = ((NF64)(yi_4[((NI64)(b_7 + q_7))] - yr_4[((NI64)(c_0 + q_7))]));
        NF64 r2_3 = ((NF64)(yr_4[((NI64)(b_7 + q_7))] - yi_4[((NI64)(c_0 + q_7))]));
        NF64 i2_3 = ((NF64)(yi_4[((NI64)(b_7 + q_7))] + yr_4[((NI64)(c_0 + q_7))]));
        yr_4[((NI64)(b_7 + q_7))] = ((NF64)(((NF64)(r1_3 * ur_0)) - ((NF64)(i1_3 * ui_0))));
        yi_4[((NI64)(b_7 + q_7))] = ((NF64)(((NF64)(r1_3 * ui_0)) + ((NF64)(i1_3 * ur_0))));
        yr_4[((NI64)(c_0 + q_7))] = ((NF64)(((NF64)(r2_3 * vr_0)) - ((NF64)(i2_3 * vi_0))));
        yi_4[((NI64)(c_0 + q_7))] = ((NF64)(((NF64)(r2_3 * vi_0)) + ((NF64)(i2_3 * vr_0))));
        q_7 = ((NI64)(q_7 + IL64(1)));}
      if (!(q_7 < s_7)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void odd_0_wavrzxa1x(NF64* xr_4, NF64* xi_4, NF64* yr_5, NF64* yi_5, NF64* cr_0, NF64* ci_0, NI64 r_0, NI64 a_6, NI64 step_4, NI64 b_8, NI64 s_8, NI64 circle_0, NI64 turn_0){
  NI64 half_1 = ((NI64)(((NI64)(r_0 - IL64(1))) / IL64(2)));
  NI64 k_2 = IL64(1);
  copyRow_0_wavrzxa1x(yr_5, xr_4, b_8, a_6, s_8);
  copyRow_0_wavrzxa1x(yi_5, xi_4, b_8, a_6, s_8);
  if  (k_2 < r_0) {
    while  (NIM_TRUE) {
      {
        addRow_0_wavrzxa1x(yr_5, xr_4, b_8, ((NI64)(a_6 + ((NI64)(k_2 * step_4)))), s_8);
        addRow_0_wavrzxa1x(yi_5, xi_4, b_8, ((NI64)(a_6 + ((NI64)(k_2 * step_4)))), s_8);
        k_2 = ((NI64)(k_2 + IL64(1)));}
      if (!(k_2 < r_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  k_2 = IL64(1);
  if  (k_2 <= half_1) {
    while  (NIM_TRUE) {
      {
        NI64 low_0 = ((NI64)(b_8 + ((NI64)(k_2 * s_8))));
        NI64 high_0 = ((NI64)(b_8 + ((NI64)(((NI64)(r_0 - k_2)) * s_8))));
        NI64 j_0 = IL64(1);
        NI64 at_1 = IL64(0);
        if  (j_0 <= half_1) {
          while  (NIM_TRUE) {
            {
              NI64 X60Qxc_1 = nimCheckDiv(((NI64)r_0));
              at_1 = ((NI64)_Qlengc_smod64(((NI64)(at_1 + k_2)), ((NI64)X60Qxc_1)));
              NF64 c_2 = cr_0[((NI64)(at_1 * circle_0))];
              NF64 d_0 = ((NF64)- ci_0[((NI64)(at_1 * circle_0))]);
              pairInto_0_wavrzxa1x(yr_5, xr_4, low_0, ((NI64)(a_6 + ((NI64)(j_0 * step_4)))), ((NI64)(a_6 + ((NI64)(((NI64)(r_0 - j_0)) * step_4)))), s_8, c_2, 1.0, (j_0 == IL64(1)));
              pairInto_0_wavrzxa1x(yi_5, xi_4, low_0, ((NI64)(a_6 + ((NI64)(j_0 * step_4)))), ((NI64)(a_6 + ((NI64)(((NI64)(r_0 - j_0)) * step_4)))), s_8, c_2, 1.0, (j_0 == IL64(1)));
              pairInto_0_wavrzxa1x(yr_5, xr_4, high_0, ((NI64)(a_6 + ((NI64)(j_0 * step_4)))), ((NI64)(a_6 + ((NI64)(((NI64)(r_0 - j_0)) * step_4)))), s_8, d_0, -1.0, (j_0 == IL64(1)));
              pairInto_0_wavrzxa1x(yi_5, xi_4, high_0, ((NI64)(a_6 + ((NI64)(j_0 * step_4)))), ((NI64)(a_6 + ((NI64)(((NI64)(r_0 - j_0)) * step_4)))), s_8, d_0, -1.0, (j_0 == IL64(1)));
              j_0 = ((NI64)(j_0 + IL64(1)));}
            if (!(j_0 <= half_1)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        addRow_0_wavrzxa1x(yr_5, xr_4, low_0, a_6, s_8);
        addRow_0_wavrzxa1x(yi_5, xi_4, low_0, a_6, s_8);
        crossed_0_wavrzxa1x(yr_5, yi_5, low_0, high_0, s_8, cr_0[((NI64)(k_2 * turn_0))], ci_0[((NI64)(k_2 * turn_0))], cr_0[((NI64)(((NI64)(r_0 - k_2)) * turn_0))], ci_0[((NI64)(((NI64)(r_0 - k_2)) * turn_0))]);
        k_2 = ((NI64)(k_2 + IL64(1)));}
      if (!(k_2 <= half_1)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
NB8 factored_0_wavrzxa1x(NI64 n_3, seq_0_Iotb7mc_alg6wab0a* factors_0){
  NB8 result_1;
  NI64 left_0 = n_3;
  if  (((NI64)(left_0 % IL64(4))) == IL64(0)) {
    while  (NIM_TRUE) {
      {
        add_0_I8fahwb_ask5c81m5(factors_0, IL64(4));
        left_0 = ((NI64)(left_0 / IL64(4)));}
      if (!(((NI64)(left_0 % IL64(4))) == IL64(0))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 f_0 = IL64(2);
  while  (NIM_TRUE) {
    if  ((!(IL64(1) < left_0))) {
      goto XC2QXB4Qcl_7;}
    ;
    XC2QXB4Qcz_8: ;
    if  ((!(f_0 <= ((NI64)IL64(50))))) {
      goto XC2QXB4Qcl_7;}
    ;
    XC2QXB4Qct_5: ;
    {
      if  (((NI64)_Qlengc_smod64(left_0, f_0)) == IL64(0)) {
        while  (NIM_TRUE) {
          {
            add_0_I8fahwb_ask5c81m5(factors_0, f_0);
            left_0 = ((NI64)_Qlengc_sdiv64(left_0, f_0));}
          if (!(((NI64)_Qlengc_smod64(left_0, f_0)) == IL64(0))) break;}}
      ;
      XC2QXB4Qlx_9: ;
      f_0 = ((NI64)(f_0 + IL64(1)));}
    goto XC2QXB4Qce_6;
    XC2QXB4Qcl_7: ;
    {
      goto XC2QXB4Qlx_3;}
    XC2QXB4Qce_6: ;}
  XC2QXB4Qlx_3: ;
  result_1 = (left_0 == IL64(1));
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x passesFor_0_wavrzxa1x(NI64 n_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&result_2));
  result_2.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_4 = newSeqUninit_0_I7whkjh1X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_5 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_6 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  Passes_0_wavrzxa1x* X60Qlhs_0 = (&result_2.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_1 = X60Qx_4;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_4));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_2 = X60Qx_5;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_5));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_3 = X60Qx_6;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_6));
  eQdestroyQ_SX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&(*X60Qlhs_0)));
  (*X60Qlhs_0) = (Passes_0_wavrzxa1x){
    .n_0 = n_4, .factors_0 = X60Qtmp_1, .re_0 = X60Qtmp_2, .im_0 = X60Qtmp_3}
  ;
  NB8 X60Qx_7 = factored_0_wavrzxa1x(n_4, (&result_2.fld_1.factors_0));
  if  ((!X60Qx_7)) {
    {
      string_0_sysvq0asl X60Qdc_1 = dollarQ_6_Iubkifn_braz3ue8c(n_4);
      NI64 X60Qx_8 = len_4_sysvq0asl(X60Qdc_1);
      string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_8 + IL64(41))));
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 7598264642105795070ull, .more_0 = (&strlit_0_I17408584197547565967_wavrzxa1x)}
      );
      add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I17638451047908075467_wavrzxa1x)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
      if  (X60QcanRaise_0) {
        result_2.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_6);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_4);
        exc_0_sysvq0asl = X60QexitExc_0;
        return result_2;}
      ;
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}}
  ;
  circle_0_wavrzxa1x(n_4, (&result_2.fld_1.re_0), (&result_2.fld_1.im_0));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_6);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_5);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_4);
  exc_0_sysvq0asl = X60QexitExc_1;
  return result_2;}
NB8 run_0_wavrzxa1x(Passes_0_wavrzxa1x* p_0, NI64 together_0, seq_0_Izimvvd1_ans73xenm* ar_0, seq_0_Izimvvd1_ans73xenm* ai_0, seq_0_Izimvvd1_ans73xenm* br_0, seq_0_Izimvvd1_ans73xenm* bi_0, NB8 swapped_0){
  NB8 result_3;
  NF64* X60Qx_9;
  if  (swapped_0) {
    {
      NF64* X60Qx_10 = rowToWrite_0_I89wz3t_cpuy20tdr1(ai_0);
      X60Qx_9 = X60Qx_10;}}
  else {
    {
      NF64* X60Qx_11 = rowToWrite_0_I89wz3t_cpuy20tdr1(ar_0);
      X60Qx_9 = X60Qx_11;}}
  ;
  NF64* xr_7 = X60Qx_9;
  NF64* X60Qx_12;
  if  (swapped_0) {
    {
      NF64* X60Qx_13 = rowToWrite_0_I89wz3t_cpuy20tdr1(ar_0);
      X60Qx_12 = X60Qx_13;}}
  else {
    {
      NF64* X60Qx_14 = rowToWrite_0_I89wz3t_cpuy20tdr1(ai_0);
      X60Qx_12 = X60Qx_14;}}
  ;
  NF64* xi_7 = X60Qx_12;
  NF64* X60Qx_15;
  if  (swapped_0) {
    {
      NF64* X60Qx_16 = rowToWrite_0_I89wz3t_cpuy20tdr1(bi_0);
      X60Qx_15 = X60Qx_16;}}
  else {
    {
      NF64* X60Qx_17 = rowToWrite_0_I89wz3t_cpuy20tdr1(br_0);
      X60Qx_15 = X60Qx_17;}}
  ;
  NF64* yr_7 = X60Qx_15;
  NF64* X60Qx_18;
  if  (swapped_0) {
    {
      NF64* X60Qx_19 = rowToWrite_0_I89wz3t_cpuy20tdr1(br_0);
      X60Qx_18 = X60Qx_19;}}
  else {
    {
      NF64* X60Qx_20 = rowToWrite_0_I89wz3t_cpuy20tdr1(bi_0);
      X60Qx_18 = X60Qx_20;}}
  ;
  NF64* yi_7 = X60Qx_18;
  NF64* cr_3 = rowOf_0_Iorj5i8_deceqey121((*p_0).re_0);
  NF64* ci_3 = rowOf_0_Iorj5i8_deceqey121((*p_0).im_0);
  NI64 s_21 = together_0;
  NI64 stride_0 = IL64(1);
  NI64 length_0 = (*p_0).n_0;
  result_3 = NIM_FALSE;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_21 = toOpenArray_1_I0f1kd4_ans73xenm((&(*p_0).factors_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_I1j98r6_ans73xenm(X60Qx_21);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_2 = getQ_11_I07krrj1X60Qbody_0_wavrzxa1x(X60Qx_21, X60Qii_0);
          {
            NI64 X60Qxc_2 = nimCheckDiv(((NI64)(*X60Qii_2)));
            NI64 X60Qii_4 = ((NI64)_Qlengc_sdiv64(length_0, ((NI64)X60Qxc_2)));
            NI64 X60Qii_5 = ((NI64)(s_21 * X60Qii_4));
            NI64 X60Qii_6 = IL64(0);
            if  (X60Qii_6 < X60Qii_4) {
              while  (NIM_TRUE) {
                {
                  NI64 X60Qii_7 = ((NI64)(s_21 * X60Qii_6));
                  NI64 X60Qii_8 = ((NI64)(((NI64)(s_21 * (*X60Qii_2))) * X60Qii_6));
                  NI64 X60Qii_9 = ((NI64)(X60Qii_6 * stride_0));
                  if  ((*X60Qii_2) == IL64(4)) {
                    {
                      four_0_wavrzxa1x(xr_7, xi_7, yr_7, yi_7, X60Qii_7, X60Qii_5, X60Qii_8, s_21, cr_3[X60Qii_9], ci_3[X60Qii_9], cr_3[((NI64)(IL64(2) * X60Qii_9))], ci_3[((NI64)(IL64(2) * X60Qii_9))], cr_3[((NI64)(IL64(3) * X60Qii_9))], ci_3[((NI64)(IL64(3) * X60Qii_9))]);}}
                  else {
                    {
                      if  ((*X60Qii_2) == IL64(2)) {
                        {
                          two_0_wavrzxa1x(xr_7, xi_7, yr_7, yi_7, X60Qii_7, X60Qii_5, X60Qii_8, s_21, cr_3[X60Qii_9], ci_3[X60Qii_9]);}}
                      else {
                        {
                          if  ((*X60Qii_2) == IL64(3)) {
                            {
                              three_0_wavrzxa1x(xr_7, xi_7, yr_7, yi_7, X60Qii_7, X60Qii_5, X60Qii_8, s_21, cr_3[X60Qii_9], ci_3[X60Qii_9], cr_3[((NI64)(IL64(2) * X60Qii_9))], ci_3[((NI64)(IL64(2) * X60Qii_9))]);}}
                          else {
                            {
                              if  ((*X60Qii_2) == IL64(5)) {
                                {
                                  five_0_wavrzxa1x(xr_7, xi_7, yr_7, yi_7, X60Qii_7, X60Qii_5, X60Qii_8, s_21, cr_3[X60Qii_9], ci_3[X60Qii_9], cr_3[((NI64)(IL64(2) * X60Qii_9))], ci_3[((NI64)(IL64(2) * X60Qii_9))], cr_3[((NI64)(IL64(3) * X60Qii_9))], ci_3[((NI64)(IL64(3) * X60Qii_9))], cr_3[((NI64)(IL64(4) * X60Qii_9))], ci_3[((NI64)(IL64(4) * X60Qii_9))]);}}
                              else {
                                {
                                  NI64 X60Qxc_3 = nimCheckDiv(((NI64)(*X60Qii_2)));
                                  odd_0_wavrzxa1x(xr_7, xi_7, yr_7, yi_7, cr_3, ci_3, (*X60Qii_2), X60Qii_7, X60Qii_5, X60Qii_8, s_21, ((NI64)_Qlengc_sdiv64((*p_0).n_0, ((NI64)X60Qxc_3))), X60Qii_9);}}
                              ;}}
                          ;}}
                      ;}}
                  ;
                  X60Qii_6 = ((NI64)(X60Qii_6 + IL64(1)));}
                if (!(X60Qii_6 < X60Qii_4)) break;}}
            ;
            X60Qii_10: ;
            s_21 = ((NI64)(s_21 * (*X60Qii_2)));
            stride_0 = ((NI64)(stride_0 * (*X60Qii_2)));
            length_0 = X60Qii_4;
            NF64* X60Qii_11 = xr_7;
            NF64* X60Qii_12 = xi_7;
            xr_7 = yr_7;
            xi_7 = yi_7;
            yr_7 = X60Qii_11;
            yi_7 = X60Qii_12;
            result_3 = (!result_3);}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_I1j98r6_ans73xenm(X60Qx_21);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  return result_3;}
NB8 smooth_0_wavrzxa1x(NI64 n_5){
  NB8 result_5;
  NI64 left_1 = n_5;
  X60Qt_0_IAarrayAiS64ZS3_ask8eew22 X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(2), IL64(3), IL64(5)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_22 = toOpenArray_0_Iio9mtp_dir38pj6l((&X60QconstRefTemp_0));
  {
    NI64 X60Qii_13 = IL64(0);
    NI64 X60Qii_14 = len_6_I1j98r6_ans73xenm(X60Qx_22);
    if  (X60Qii_13 < X60Qii_14) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_15 = getQ_11_I07krrj1X60Qbody_0_wavrzxa1x(X60Qx_22, X60Qii_13);
          {
            NI64 X60Qxc_4 = nimCheckDiv(((NI64)(*X60Qii_15)));
            if  (((NI64)_Qlengc_smod64(left_1, ((NI64)X60Qxc_4))) == IL64(0)) {
              while  (NIM_TRUE) {
                {
                  NI64 X60Qxc_5 = nimCheckDiv(((NI64)(*X60Qii_15)));
                  left_1 = ((NI64)_Qlengc_sdiv64(left_1, ((NI64)X60Qxc_5)));}
                X60Qxc_4 = nimCheckDiv(((NI64)(*X60Qii_15)));
                if (!(((NI64)_Qlengc_smod64(left_1, ((NI64)X60Qxc_4))) == IL64(0))) break;}}
            ;
            X60Qii_17: ;}
          X60Qii_13 = ((NI64)(X60Qii_13 + IL64(1)));}
        X60Qii_14 = len_6_I1j98r6_ans73xenm(X60Qx_22);
        if (!(X60Qii_13 < X60Qii_14)) break;}}
    ;
    X60Qii_16: ;}
  XC2QXB4Qlx_1: ;
  result_5 = (left_1 == IL64(1));
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_wavrzxa1x aroundFor_0_wavrzxa1x(NI64 n_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_wavrzxa1x result_7;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x((&result_7));
  result_7.fld_0 = IL64(0);
  NI64 long_0 = ((NI64)(((NI64)(IL64(2) * n_6)) - IL64(1)));
  NB8 X60Qx_23 = smooth_0_wavrzxa1x(long_0);
  if  ((!X60Qx_23)) {
    while  (NIM_TRUE) {
      {
        long_0 = ((NI64)(long_0 + IL64(1)));}
      X60Qx_23 = smooth_0_wavrzxa1x(long_0);
      if (!((!X60Qx_23))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_24 = newSeqUninit_0_I7whkjh1X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_25 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_26 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_27 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_28 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_29 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_30 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  Around_0_wavrzxa1x* X60Qlhs_4 = (&result_7.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_5 = X60Qx_24;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_24));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_6 = X60Qx_25;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_25));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_7 = X60Qx_26;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_26));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_8 = X60Qx_27;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_27));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_9 = X60Qx_28;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_28));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_10 = X60Qx_29;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_29));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_11 = X60Qx_30;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_30));
  eQdestroyQ_SX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x((&(*X60Qlhs_4)));
  (*X60Qlhs_4) = (Around_0_wavrzxa1x){
    .n_0 = n_6, .passes_0 = (Passes_0_wavrzxa1x){
      .n_0 = IL64(0), .factors_0 = X60Qtmp_5, .re_0 = X60Qtmp_6, .im_0 = X60Qtmp_7}
    , .re_0 = X60Qtmp_8, .im_0 = X60Qtmp_9, .wre_0 = X60Qtmp_10, .wim_0 = X60Qtmp_11}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x X60Qx_31 = passesFor_0_wavrzxa1x(long_0);
  if  (X60Qx_31.fld_0) {
    result_7.fld_0 = X60Qx_31.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&X60Qx_31));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_30);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_29);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_28);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_27);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_24);
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_7;}
  ;
  Passes_0_wavrzxa1x* X60Qlhs_12 = (&result_7.fld_1.passes_0);
  eQdestroyQ_SX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&(*X60Qlhs_12)));
  (*X60Qlhs_12) = X60Qx_31.fld_1;
  eQwasmovedQ_SX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&X60Qx_31.fld_1));
  seq_0_Izimvvd1_ans73xenm X60Qx_32 = floats_0_wavrzxa1x(n_6);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_13 = (&result_7.fld_1.re_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_13));
  (*X60Qlhs_13) = X60Qx_32;
  seq_0_Izimvvd1_ans73xenm X60Qx_33 = floats_0_wavrzxa1x(n_6);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_14 = (&result_7.fld_1.im_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_14));
  (*X60Qlhs_14) = X60Qx_33;
  seq_0_Izimvvd1_ans73xenm X60Qx_34 = floats_0_wavrzxa1x(long_0);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_15 = (&result_7.fld_1.wre_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_15));
  (*X60Qlhs_15) = X60Qx_34;
  seq_0_Izimvvd1_ans73xenm X60Qx_35 = floats_0_wavrzxa1x(long_0);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_16 = (&result_7.fld_1.wim_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_16));
  (*X60Qlhs_16) = X60Qx_35;
  NF64* x_9 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_7.fld_1.re_0));
  NF64* y_6 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_7.fld_1.im_0));
  NF64* u_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_7.fld_1.wre_0));
  NF64* v_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_7.fld_1.wim_0));
  NI64 k_3 = IL64(0);
  if  (k_3 < long_0) {
    while  (NIM_TRUE) {
      {
        u_0[k_3] = 0.0;
        v_0[k_3] = 0.0;
        k_3 = ((NI64)(k_3 + IL64(1)));}
      if (!(k_3 < long_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  k_3 = IL64(0);
  NF64 a_15 = 0.0;
  NF64 b_13 = 0.0;
  NI64 square_0 = IL64(0);
  if  (k_3 < n_6) {
    while  (NIM_TRUE) {
      {
        pointAt_0_wavrzxa1x(square_0, ((NI64)(IL64(2) * n_6)), (&a_15), (&b_13));
        x_9[k_3] = a_15;
        y_6[k_3] = b_13;
        u_0[k_3] = a_15;
        v_0[k_3] = ((NF64)- b_13);
        if  (IL64(0) < k_3) {
          {
            u_0[((NI64)(long_0 - k_3))] = a_15;
            v_0[((NI64)(long_0 - k_3))] = ((NF64)- b_13);}}
        ;
        NI64 X60Qxc_6 = nimCheckDiv(((NI64)((NI64)(IL64(2) * n_6))));
        square_0 = ((NI64)_Qlengc_smod64(((NI64)(((NI64)(square_0 + ((NI64)(IL64(2) * k_3)))) + IL64(1))), ((NI64)X60Qxc_6)));
        k_3 = ((NI64)(k_3 + IL64(1)));}
      if (!(k_3 < n_6)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  seq_0_Izimvvd1_ans73xenm wr_2 = floats_0_wavrzxa1x(long_0);
  seq_0_Izimvvd1_ans73xenm wi_2 = floats_0_wavrzxa1x(long_0);
  NB8 X60Qx_36 = run_0_wavrzxa1x((&result_7.fld_1.passes_0), IL64(1), (&result_7.fld_1.wre_0), (&result_7.fld_1.wim_0), (&wr_2), (&wi_2), NIM_FALSE);
  if  (X60Qx_36) {
    {
      seq_0_Izimvvd1_ans73xenm* X60Qlhs_17 = (&result_7.fld_1.wre_0);
      eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_17));
      (*X60Qlhs_17) = wr_2;
      eQwasMoved_1_Iu8y1ro1_ans73xenm((&wr_2));
      seq_0_Izimvvd1_ans73xenm* X60Qlhs_18 = (&result_7.fld_1.wim_0);
      eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_18));
      (*X60Qlhs_18) = wi_2;
      eQwasMoved_1_Iu8y1ro1_ans73xenm((&wi_2));}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Ittbaxj1_ans73xenm(wi_2);
  eQdestroy_1_Ittbaxj1_ans73xenm(wr_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&X60Qx_31));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_30);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_29);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_28);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_27);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_25);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_24);
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_7;}
void turned_0_wavrzxa1x(NF64* xr_5, NF64* xi_5, NI64 at_0, NI64 s_9, NF64 wr_1, NF64 wi_1){
  NI64 q_8 = at_0;
  if  (q_8 < ((NI64)(at_0 + s_9))) {
    while  (NIM_TRUE) {
      {
        NF64 r_3 = xr_5[q_8];
        NF64 i_1 = xi_5[q_8];
        xr_5[q_8] = ((NF64)(((NF64)(r_3 * wr_1)) - ((NF64)(i_1 * wi_1))));
        xi_5[q_8] = ((NF64)(((NF64)(r_3 * wi_1)) + ((NF64)(i_1 * wr_1))));
        q_8 = ((NI64)(q_8 + IL64(1)));}
      if (!(q_8 < ((NI64)(at_0 + s_9)))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void timesRow_0_wavrzxa1x(Around_0_wavrzxa1x* p_1, NI64 together_1, seq_0_Izimvvd1_ans73xenm* ar_1, seq_0_Izimvvd1_ans73xenm* ai_1, NB8 swapped_1, NB8 chirp_0){
  NF64* X60Qx_37;
  if  (swapped_1) {
    {
      NF64* X60Qx_38 = rowToWrite_0_I89wz3t_cpuy20tdr1(ai_1);
      X60Qx_37 = X60Qx_38;}}
  else {
    {
      NF64* X60Qx_39 = rowToWrite_0_I89wz3t_cpuy20tdr1(ar_1);
      X60Qx_37 = X60Qx_39;}}
  ;
  NF64* xr_8 = X60Qx_37;
  NF64* X60Qx_40;
  if  (swapped_1) {
    {
      NF64* X60Qx_41 = rowToWrite_0_I89wz3t_cpuy20tdr1(ar_1);
      X60Qx_40 = X60Qx_41;}}
  else {
    {
      NF64* X60Qx_42 = rowToWrite_0_I89wz3t_cpuy20tdr1(ai_1);
      X60Qx_40 = X60Qx_42;}}
  ;
  NF64* xi_8 = X60Qx_40;
  NF64 by_1 = ((NF64)(1.0 / ((NF64)(*p_1).passes_0.n_0)));
  NI64 k_4 = IL64(0);
  if  (chirp_0) {
    {
      if  (k_4 < (*p_1).n_0) {
        while  (NIM_TRUE) {
          {
            NF64* X60Qx_43 = getQ_8_Icpmxdm_ans73xenm((&(*p_1).re_0), k_4);
            NF64* X60Qx_44 = getQ_8_Icpmxdm_ans73xenm((&(*p_1).im_0), k_4);
            turned_0_wavrzxa1x(xr_8, xi_8, ((NI64)(k_4 * together_1)), together_1, ((NF64)((*X60Qx_43) * by_1)), ((NF64)((*X60Qx_44) * by_1)));
            k_4 = ((NI64)(k_4 + IL64(1)));}
          if (!(k_4 < (*p_1).n_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      k_4 = ((NI64)(k_4 * together_1));
      if  (k_4 < ((NI64)((*p_1).passes_0.n_0 * together_1))) {
        while  (NIM_TRUE) {
          {
            xr_8[k_4] = 0.0;
            xi_8[k_4] = 0.0;
            k_4 = ((NI64)(k_4 + IL64(1)));}
          if (!(k_4 < ((NI64)((*p_1).passes_0.n_0 * together_1)))) break;}}
      ;
      XC2QXB4Qlx_3: ;}}
  else {
    {
      if  (k_4 < (*p_1).passes_0.n_0) {
        while  (NIM_TRUE) {
          {
            NF64* X60Qx_45 = getQ_8_Icpmxdm_ans73xenm((&(*p_1).wre_0), k_4);
            NF64* X60Qx_46 = getQ_8_Icpmxdm_ans73xenm((&(*p_1).wim_0), k_4);
            turned_0_wavrzxa1x(xr_8, xi_8, ((NI64)(k_4 * together_1)), together_1, (*X60Qx_45), (*X60Qx_46));
            k_4 = ((NI64)(k_4 + IL64(1)));}
          if (!(k_4 < (*p_1).passes_0.n_0)) break;}}
      ;
      XC2QXB4Qlx_5: ;}}
  ;}
NB8 run_1_wavrzxa1x(Around_0_wavrzxa1x* p_2, NI64 together_2, seq_0_Izimvvd1_ans73xenm* ar_2, seq_0_Izimvvd1_ans73xenm* ai_2, seq_0_Izimvvd1_ans73xenm* br_1, seq_0_Izimvvd1_ans73xenm* bi_1, NB8 swapped_2){
  NB8 result_8;
  timesRow_0_wavrzxa1x((&(*p_2)), together_2, ar_2, ai_2, swapped_2, NIM_TRUE);
  result_8 = run_0_wavrzxa1x((&(*p_2).passes_0), together_2, ar_2, ai_2, br_1, bi_1, swapped_2);
  if  (result_8) {
    {
      timesRow_0_wavrzxa1x((&(*p_2)), together_2, br_1, bi_1, swapped_2, NIM_FALSE);
      NB8 X60Qx_47 = run_0_wavrzxa1x((&(*p_2).passes_0), together_2, br_1, bi_1, ar_2, ai_2, (!swapped_2));
      result_8 = (!X60Qx_47);}}
  else {
    {
      timesRow_0_wavrzxa1x((&(*p_2)), together_2, ar_2, ai_2, swapped_2, NIM_FALSE);
      result_8 = run_0_wavrzxa1x((&(*p_2).passes_0), together_2, ar_2, ai_2, br_1, bi_1, (!swapped_2));}}
  ;
  NF64* xr_9 = rowToWrite_0_I89wz3t_cpuy20tdr1(ar_2);
  NF64* xi_9 = rowToWrite_0_I89wz3t_cpuy20tdr1(ai_2);
  if  (result_8) {
    {
      xr_9 = rowToWrite_0_I89wz3t_cpuy20tdr1(br_1);
      xi_9 = rowToWrite_0_I89wz3t_cpuy20tdr1(bi_1);}}
  ;
  if  (swapped_2) {
    {
      NF64* t_2 = xr_9;
      xr_9 = xi_9;
      xi_9 = t_2;}}
  ;
  NI64 k_5 = IL64(0);
  if  (k_5 < (*p_2).n_0) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_48 = getQ_8_Icpmxdm_ans73xenm((&(*p_2).re_0), k_5);
        NF64* X60Qx_49 = getQ_8_Icpmxdm_ans73xenm((&(*p_2).im_0), k_5);
        turned_0_wavrzxa1x(xr_9, xi_9, ((NI64)(k_5 * together_2)), together_2, (*X60Qx_48), (*X60Qx_49));
        k_5 = ((NI64)(k_5 + IL64(1)));}
      if (!(k_5 < (*p_2).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_wavrzxa1x planFor_0_wavrzxa1x(NI64 n_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_wavrzxa1x result_9;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_0_wavrzxa1x((&result_9));
  result_9.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_50 = newSeqUninit_0_I7whkjh1X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_51 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_52 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_53 = newSeqUninit_0_I7whkjh1X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_54 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_55 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_56 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_57 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_58 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_59 = newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(IL64(0));
  Plan_0_wavrzxa1x* X60Qlhs_19 = (&result_9.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_20 = X60Qx_50;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_50));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_21 = X60Qx_51;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_51));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_22 = X60Qx_52;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_52));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_23 = X60Qx_53;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_53));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_24 = X60Qx_54;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_54));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_25 = X60Qx_55;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_55));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_26 = X60Qx_56;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_56));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_27 = X60Qx_57;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_57));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_28 = X60Qx_58;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_58));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_29 = X60Qx_59;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_59));
  eQdestroyQ_SX50lanX2e0X2ewavrzxa1x_0_wavrzxa1x((&(*X60Qlhs_19)));
  (*X60Qlhs_19) = (Plan_0_wavrzxa1x){
    .n_0 = n_7, .inPasses_0 = NIM_FALSE, .passes_0 = (Passes_0_wavrzxa1x){
      .n_0 = IL64(0), .factors_0 = X60Qtmp_20, .re_0 = X60Qtmp_21, .im_0 = X60Qtmp_22}
    , .around_0 = (Around_0_wavrzxa1x){
      .n_0 = IL64(0), .passes_0 = (Passes_0_wavrzxa1x){
        .n_0 = IL64(0), .factors_0 = X60Qtmp_23, .re_0 = X60Qtmp_24, .im_0 = X60Qtmp_25}
      , .re_0 = X60Qtmp_26, .im_0 = X60Qtmp_27, .wre_0 = X60Qtmp_28, .wim_0 = X60Qtmp_29}}
  ;
  seq_0_Iotb7mc_alg6wab0a factors_1 = newSeqUninit_0_I7whkjh1X60Qbody_0_wavrzxa1x(IL64(0));
  NB8 X60Qx_60 = factored_0_wavrzxa1x(n_7, (&factors_1));
  result_9.fld_1.inPasses_0 = X60Qx_60;
  if  (result_9.fld_1.inPasses_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x X60Qx_61 = passesFor_0_wavrzxa1x(n_7);
      if  (X60Qx_61.fld_0) {
        result_9.fld_0 = X60Qx_61.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&X60Qx_61));
        eQdestroy_1_Iez2nr5_alg6wab0a(factors_1);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_59);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_58);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_57);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_56);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_55);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_54);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_52);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_51);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_50);
        exc_0_sysvq0asl = X60QexitExc_4;
        return result_9;}
      ;
      Passes_0_wavrzxa1x* X60Qlhs_30 = (&result_9.fld_1.passes_0);
      eQdestroyQ_SX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&(*X60Qlhs_30)));
      (*X60Qlhs_30) = X60Qx_61.fld_1;
      eQwasmovedQ_SX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&X60Qx_61.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x((&X60Qx_61));}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_wavrzxa1x X60Qx_62 = aroundFor_0_wavrzxa1x(n_7);
      if  (X60Qx_62.fld_0) {
        result_9.fld_0 = X60Qx_62.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x((&X60Qx_62));
        eQdestroy_1_Iez2nr5_alg6wab0a(factors_1);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_59);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_58);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_57);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_56);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_55);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_54);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_52);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_51);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_50);
        exc_0_sysvq0asl = X60QexitExc_5;
        return result_9;}
      ;
      Around_0_wavrzxa1x* X60Qlhs_31 = (&result_9.fld_1.around_0);
      eQdestroyQ_SX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x((&(*X60Qlhs_31)));
      (*X60Qlhs_31) = X60Qx_62.fld_1;
      eQwasmovedQ_SX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x((&X60Qx_62.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x((&X60Qx_62));}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(factors_1);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_59);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_58);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_57);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_56);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_55);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_54);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_52);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_51);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_50);
  exc_0_sysvq0asl = X60QexitExc_6;
  return result_9;}
NB8 run_2_wavrzxa1x(Plan_0_wavrzxa1x* p_3, NI64 together_3, seq_0_Izimvvd1_ans73xenm* ar_3, seq_0_Izimvvd1_ans73xenm* ai_3, seq_0_Izimvvd1_ans73xenm* br_2, seq_0_Izimvvd1_ans73xenm* bi_2, NB8 swapped_3){
  NB8 result_10;
  if  ((*p_3).inPasses_0) {
    {
      result_10 = run_0_wavrzxa1x((&(*p_3).passes_0), together_3, ar_3, ai_3, br_2, bi_2, swapped_3);}}
  else {
    {
      result_10 = run_1_wavrzxa1x((&(*p_3).around_0), together_3, ar_3, ai_3, br_2, bi_2, swapped_3);}}
  ;
  return result_10;}
void gather_0_wavrzxa1x(NF64* x_3, NF64* a_7, NI64 first_1, NI64 step_5, NI64 gap_1, NI64 count_0, NI64 had_0, NI64 s_11){
  NI64 there_0 = min_3_sysvq0asl(count_0, had_0);
  NI64 X60Qx_63;
  if  (gap_1 == IL64(1)) {
    {
      X60Qx_63 = s_11;}}
  else {
    {
      X60Qx_63 = IL64(4);}}
  ;
  NI64 few_1 = X60Qx_63;
  NI64 q0_1 = IL64(0);
  if  (q0_1 < s_11) {
    while  (NIM_TRUE) {
      {
        NI64 q1_1 = min_3_sysvq0asl(((NI64)(q0_1 + few_1)), s_11);
        NI64 i_4 = IL64(0);
        if  (i_4 < there_0) {
          while  (NIM_TRUE) {
            {
              NI64 at_3 = ((NI64)(first_1 + ((NI64)(i_4 * step_5))));
              NI64 q_10 = q0_1;
              if  (q_10 < q1_1) {
                while  (NIM_TRUE) {
                  {
                    a_7[((NI64)(((NI64)(i_4 * s_11)) + q_10))] = x_3[((NI64)(at_3 + ((NI64)(q_10 * gap_1))))];
                    q_10 = ((NI64)(q_10 + IL64(1)));}
                  if (!(q_10 < q1_1)) break;}}
              ;
              XC2QXB4Qlx_5: ;
              i_4 = ((NI64)(i_4 + IL64(1)));}
            if (!(i_4 < there_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        q0_1 = q1_1;}
      if (!(q0_1 < s_11)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 k_6 = ((NI64)(there_0 * s_11));
  if  (k_6 < ((NI64)(count_0 * s_11))) {
    while  (NIM_TRUE) {
      {
        a_7[k_6] = 0.0;
        k_6 = ((NI64)(k_6 + IL64(1)));}
      if (!(k_6 < ((NI64)(count_0 * s_11)))) break;}}
  ;
  XC2QXB4Qlx_7: ;}
void gather_1_wavrzxa1x(NF64* x_4, NF64* a_8, NF64* b_9, NI64 first_2, NI64 step_6, NI64 gap_2, NI64 count_1, NI64 had_1, NI64 s_12){
  NI64 there_1 = min_3_sysvq0asl(count_1, had_1);
  NI64 X60Qx_64;
  if  (gap_2 == IL64(1)) {
    {
      X60Qx_64 = s_12;}}
  else {
    {
      X60Qx_64 = IL64(4);}}
  ;
  NI64 few_2 = X60Qx_64;
  NI64 q0_2 = IL64(0);
  if  (q0_2 < s_12) {
    while  (NIM_TRUE) {
      {
        NI64 q1_2 = min_3_sysvq0asl(((NI64)(q0_2 + few_2)), s_12);
        NI64 i_6 = IL64(0);
        if  (i_6 < there_1) {
          while  (NIM_TRUE) {
            {
              NI64 at_5 = ((NI64)(IL64(2) * ((NI64)(first_2 + ((NI64)(i_6 * step_6))))));
              NI64 q_12 = q0_2;
              if  (q_12 < q1_2) {
                while  (NIM_TRUE) {
                  {
                    a_8[((NI64)(((NI64)(i_6 * s_12)) + q_12))] = x_4[((NI64)(at_5 + ((NI64)(((NI64)(IL64(2) * q_12)) * gap_2))))];
                    b_9[((NI64)(((NI64)(i_6 * s_12)) + q_12))] = x_4[((NI64)(((NI64)(at_5 + ((NI64)(((NI64)(IL64(2) * q_12)) * gap_2)))) + IL64(1)))];
                    q_12 = ((NI64)(q_12 + IL64(1)));}
                  if (!(q_12 < q1_2)) break;}}
              ;
              XC2QXB4Qlx_5: ;
              i_6 = ((NI64)(i_6 + IL64(1)));}
            if (!(i_6 < there_1)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        q0_2 = q1_2;}
      if (!(q0_2 < s_12)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 k_7 = ((NI64)(there_1 * s_12));
  if  (k_7 < ((NI64)(count_1 * s_12))) {
    while  (NIM_TRUE) {
      {
        a_8[k_7] = 0.0;
        b_9[k_7] = 0.0;
        k_7 = ((NI64)(k_7 + IL64(1)));}
      if (!(k_7 < ((NI64)(count_1 * s_12)))) break;}}
  ;
  XC2QXB4Qlx_7: ;}
void spread_0_wavrzxa1x(NF64* y_3, NF64* a_9, NI64 first_3, NI64 step_7, NI64 gap_3, NI64 count_2, NI64 s_13, NF64 scale_0){
  NI64 X60Qx_65;
  if  (gap_3 == IL64(1)) {
    {
      X60Qx_65 = s_13;}}
  else {
    {
      X60Qx_65 = IL64(4);}}
  ;
  NI64 few_3 = X60Qx_65;
  NI64 q0_3 = IL64(0);
  if  (q0_3 < s_13) {
    while  (NIM_TRUE) {
      {
        NI64 q1_3 = min_3_sysvq0asl(((NI64)(q0_3 + few_3)), s_13);
        NI64 i_8 = IL64(0);
        if  (i_8 < count_2) {
          while  (NIM_TRUE) {
            {
              NI64 at_7 = ((NI64)(first_3 + ((NI64)(i_8 * step_7))));
              NI64 q_14 = q0_3;
              if  (q_14 < q1_3) {
                while  (NIM_TRUE) {
                  {
                    y_3[((NI64)(at_7 + ((NI64)(q_14 * gap_3))))] = ((NF64)(((NF64)(a_9[((NI64)(((NI64)(i_8 * s_13)) + q_14))] * scale_0)) + 0.0));
                    q_14 = ((NI64)(q_14 + IL64(1)));}
                  if (!(q_14 < q1_3)) break;}}
              ;
              XC2QXB4Qlx_5: ;
              i_8 = ((NI64)(i_8 + IL64(1)));}
            if (!(i_8 < count_2)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        q0_3 = q1_3;}
      if (!(q0_3 < s_13)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void spread_1_wavrzxa1x(NF64* y_4, NF64* a_10, NF64* b_10, NI64 first_4, NI64 step_8, NI64 gap_4, NI64 start_0, NI64 count_3, NI64 s_14, NF64 scale_1, NF64 mirror_0){
  NI64 X60Qx_66;
  if  (gap_4 == IL64(1)) {
    {
      X60Qx_66 = s_14;}}
  else {
    {
      X60Qx_66 = IL64(4);}}
  ;
  NI64 few_4 = X60Qx_66;
  NI64 q0_4 = IL64(0);
  if  (q0_4 < s_14) {
    while  (NIM_TRUE) {
      {
        NI64 q1_4 = min_3_sysvq0asl(((NI64)(q0_4 + few_4)), s_14);
        NI64 i_10 = start_0;
        if  (i_10 < count_3) {
          while  (NIM_TRUE) {
            {
              NI64 at_9 = ((NI64)(IL64(2) * ((NI64)(first_4 + ((NI64)(i_10 * step_8))))));
              NI64 q_16 = q0_4;
              if  (q_16 < q1_4) {
                while  (NIM_TRUE) {
                  {
                    y_4[((NI64)(at_9 + ((NI64)(((NI64)(IL64(2) * q_16)) * gap_4))))] = ((NF64)(((NF64)(a_10[((NI64)(((NI64)(i_10 * s_14)) + q_16))] * scale_1)) + 0.0));
                    y_4[((NI64)(((NI64)(at_9 + ((NI64)(((NI64)(IL64(2) * q_16)) * gap_4)))) + IL64(1)))] = ((NF64)(((NF64)(((NF64)(b_10[((NI64)(((NI64)(i_10 * s_14)) + q_16))] * scale_1)) * mirror_0)) + 0.0));
                    q_16 = ((NI64)(q_16 + IL64(1)));}
                  if (!(q_16 < q1_4)) break;}}
              ;
              XC2QXB4Qlx_5: ;
              i_10 = ((NI64)(i_10 + IL64(1)));}
            if (!(i_10 < count_3)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        q0_4 = q1_4;}
      if (!(q0_4 < s_14)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void unfold_0_wavrzxa1x(NF64* zr_0, NF64* zi_0, NF64* yr_6, NF64* yi_6, NF64* cr_1, NF64* ci_1, NI64 m_0, NI64 s_15){
  NI64 k_8 = IL64(0);
  if  (k_8 <= m_0) {
    while  (NIM_TRUE) {
      {
        NI64 to_0 = ((NI64)(k_8 * s_15));
        NI64 X60Qx_67;
        if  (k_8 == m_0) {
          {
            X60Qx_67 = IL64(0);}}
        else {
          {
            X60Qx_67 = to_0;}}
        ;
        NI64 at_10 = X60Qx_67;
        NI64 X60Qx_68;
        if  (k_8 == IL64(0)) {
          {
            X60Qx_68 = IL64(0);}}
        else {
          {
            X60Qx_68 = ((NI64)(m_0 - k_8));}}
        ;
        NI64 across_0 = ((NI64)(X60Qx_68 * s_15));
        NF64 c_3 = ((NF64)(0.5 * cr_1[k_8]));
        NF64 d_1 = ((NF64)(0.5 * ci_1[k_8]));
        NI64 q_17 = IL64(0);
        if  (q_17 < s_15) {
          while  (NIM_TRUE) {
            {
              NF64 dr_3 = ((NF64)(zr_0[((NI64)(at_10 + q_17))] - zr_0[((NI64)(across_0 + q_17))]));
              NF64 di_3 = ((NF64)(zi_0[((NI64)(at_10 + q_17))] + zi_0[((NI64)(across_0 + q_17))]));
              yr_6[((NI64)(to_0 + q_17))] = ((NF64)(((NF64)(0.5 * ((NF64)(zr_0[((NI64)(at_10 + q_17))] + zr_0[((NI64)(across_0 + q_17))])))) + ((NF64)(((NF64)(di_3 * c_3)) + ((NF64)(dr_3 * d_1))))));
              yi_6[((NI64)(to_0 + q_17))] = ((NF64)(((NF64)(0.5 * ((NF64)(zi_0[((NI64)(at_10 + q_17))] - zi_0[((NI64)(across_0 + q_17))])))) + ((NF64)(((NF64)(di_3 * d_1)) - ((NF64)(dr_3 * c_3))))));
              q_17 = ((NI64)(q_17 + IL64(1)));}
            if (!(q_17 < s_15)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        k_8 = ((NI64)(k_8 + IL64(1)));}
      if (!(k_8 <= m_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void fold_0_wavrzxa1x(NF64* xr_6, NF64* xi_6, NF64* zr_1, NF64* zi_1, NF64* cr_2, NF64* ci_2, NI64 m_1, NI64 s_16){
  NI64 k_9 = IL64(0);
  if  (k_9 < m_1) {
    while  (NIM_TRUE) {
      {
        NF64 c_4 = cr_2[k_9];
        NF64 d_2 = ci_2[k_9];
        NI64 at_11 = ((NI64)(k_9 * s_16));
        NI64 across_1 = ((NI64)(((NI64)(m_1 - k_9)) * s_16));
        NI64 q_18 = IL64(0);
        if  (q_18 < s_16) {
          while  (NIM_TRUE) {
            {
              NF64 dr_4 = ((NF64)(xr_6[((NI64)(at_11 + q_18))] - xr_6[((NI64)(across_1 + q_18))]));
              NF64 di_4 = ((NF64)(xi_6[((NI64)(at_11 + q_18))] + xi_6[((NI64)(across_1 + q_18))]));
              zr_1[((NI64)(at_11 + q_18))] = ((NF64)(((NF64)(xr_6[((NI64)(at_11 + q_18))] + xr_6[((NI64)(across_1 + q_18))])) - ((NF64)(((NF64)(di_4 * c_4)) - ((NF64)(dr_4 * d_2))))));
              zi_1[((NI64)(at_11 + q_18))] = ((NF64)(((NF64)(xi_6[((NI64)(at_11 + q_18))] - xi_6[((NI64)(across_1 + q_18))])) + ((NF64)(((NF64)(dr_4 * c_4)) + ((NF64)(di_4 * d_2))))));
              q_18 = ((NI64)(q_18 + IL64(1)));}
            if (!(q_18 < s_16)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        k_9 = ((NI64)(k_9 + IL64(1)));}
      if (!(k_9 < m_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void clear_0_wavrzxa1x(NF64* a_11, NI64 first_5, NI64 n_8){
  NI64 k_10 = first_5;
  if  (k_10 < ((NI64)(first_5 + n_8))) {
    while  (NIM_TRUE) {
      {
        a_11[k_10] = 0.0;
        k_10 = ((NI64)(k_10 + IL64(1)));}
      if (!(k_10 < ((NI64)(first_5 + n_8)))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq transformed_0_wavrzxa1x(seq_0_Izimvvd1_ans73xenm x_5, NI64 outer_0, NI64 had_2, NI64 inner_0, NI64 n_10, Way_0_wavrzxa1x way_0, NF64 scale_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq result_12;
  {
    {
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_39 = (&(*(&result_12)).fld_1);
        {
          (*sX60Qh_39).len_0 = IL64(0);
          (*sX60Qh_39).data_0 = NIM_NIL;
          returnLabelX60Qh_40: ;}}
      returnLabelX60Qh_38: ;}}
  result_12.fld_0 = IL64(0);
  NB8 X60Qx_69;
  if  (way_0 == IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(way_0 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_69 = NIM_TRUE;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_69 = (way_0 == IL64(4));}
  XC2QXB4Qce_2: ;
  NB8 wide_0 = X60Qx_69;
  NI64 X60Qx_70;
  if  (wide_0) {
    {
      X60Qx_70 = IL64(2);}}
  else {
    {
      X60Qx_70 = IL64(1);}}
  ;
  NI64 w_1 = X60Qx_70;
  NI64 half_2 = ((NI64)(n_10 / IL64(2)));
  NB8 X60Qx_71;
  if  (way_0 == IL64(0)) {
    goto XC2QXB4Qcl_7;}
  ;
  XC2QXB4Qcz_8: ;
  if  (way_0 == IL64(1)) {
    goto XC2QXB4Qcl_7;}
  ;
  XC2QXB4Qct_5: ;
  {
    X60Qx_71 = (((NI64)(n_10 % IL64(2))) == IL64(0));}
  goto XC2QXB4Qce_6;
  XC2QXB4Qcl_7: ;
  {
    X60Qx_71 = NIM_FALSE;}
  XC2QXB4Qce_6: ;
  NB8 folded_0 = X60Qx_71;
  NI64 X60Qx_72;
  if  (folded_0) {
    {
      X60Qx_72 = half_2;}}
  else {
    {
      X60Qx_72 = n_10;}}
  ;
  NI64 m_3 = X60Qx_72;
  NI64 X60Qx_73;
  if  (way_0 == IL64(2)) {
    {
      X60Qx_73 = ((NI64)(half_2 + IL64(1)));}}
  else {
    {
      X60Qx_73 = n_10;}}
  ;
  NI64 made_0 = X60Qx_73;
  NI64 X60Qx_74;
  if  (way_0 == IL64(4)) {
    {
      X60Qx_74 = IL64(1);}}
  else {
    {
      X60Qx_74 = IL64(2);}}
  ;
  NI64 v_1 = X60Qx_74;
  if  (n_10 < IL64(1)) {
    {
      string_0_sysvq0asl X60Qdc_3;
      {
        {
          nimStrWasMoved((&X60Qdc_3));
          X60Qdc_3 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_3), n_10);
          returnLabelX60Qh_43: ;}}
      NI64 X60Qx_75 = len_4_sysvq0asl(X60Qdc_3);
      string_0_sysvq0asl X60Qdc_4 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_75 + IL64(53))));
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 7598264642105795070ull, .more_0 = (&strlit_0_I17408584197547565967_wavrzxa1x)}
      );
      add_2_sysvq0asl((&X60Qdc_4), X60Qdc_3);
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I10520234568956092726_fou1hvkhq)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_4);
      if  (X60QcanRaise_0) {
        result_12.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_4);
        nimStrDestroy(X60Qdc_3);
        exc_0_sysvq0asl = X60QexitExc_7;
        return result_12;}
      ;
      nimStrDestroy(X60Qdc_4);
      nimStrDestroy(X60Qdc_3);}}
  ;
  NI64 X60Qx_76;
  {
    {
      X60Qx_76 = x_5.len_0;
      returnLabelX60Qh_46: ;}}
  if  ((!(X60Qx_76 == ((NI64)(((NI64)(((NI64)(outer_0 * had_2)) * inner_0)) * w_1))))) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 7598264642105795070ull, .more_0 = (&strlit_0_I2428078395158467342_wavrzxa1x)}
      );
      if  (X60QcanRaise_1) {
        result_12.fld_0 = X60QcanRaise_1;
        return result_12;}
      ;}}
  ;
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_32 = (&result_12.fld_1);
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_47 = (*X60Qlhs_32);
    {
      if  ((!(sX60Qh_47.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_48 = IL64(0);
          XC2QXB4QlxX60Qh_49: ;
          NB8 fencedX60Qh_50;
          {
            {
              fencedX60Qh_50 = NIM_FALSE;
              returnLabelX60Qh_53: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_47.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_50);}}
      ;
      returnLabelX60Qh_51: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qxc_7;
  {
    NI64 nX60Qh_54 = ((NI64)(((NI64)(((NI64)(outer_0 * made_0)) * inner_0)) * v_1));
    {
      {
        {
          (*(&X60Qxc_7)).len_0 = IL64(0);
          (*(&X60Qxc_7)).data_0 = NIM_NIL;
          returnLabelX60Qh_58: ;}}
      {
        {
          {
            {
              (*(&X60Qxc_7)).len_0 = IL64(0);
              (*(&X60Qxc_7)).data_0 = NIM_NIL;
              returnLabelX60Qh_68: ;}}
          {
            {
              if  ((!(IL64(0) <= nX60Qh_54))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
                );}
              ;
              {
                {
                  if  (nX60Qh_54 == IL64(0)) {
                    X60Qxc_7 = (seq_0_Izimvvd1_ans73xenm){
                      .len_0 = nX60Qh_54, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_74 = memSizeInBytes_0_I9xmoo4_ans73xenm(nX60Qh_54);
                    void* X60QxX60Qh_75 = alloc_1_sysvq0asl(memSizeX60Qh_74);
                    X60Qxc_7 = (seq_0_Izimvvd1_ans73xenm){
                      .len_0 = nX60Qh_54, .data_0 = ((NF64*)X60QxX60Qh_75)}
                    ;
                    if  ((!(X60Qxc_7.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_76 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60Qxc_7.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_74);}
                    ;}
                  ;
                  returnLabelX60Qh_77: ;}}
              returnLabelX60Qh_71: ;}}
          goto XC2QXB4QceX60Qh_65;
          XC2QXB4QczX60Qh_62: ;
          if  ((!(IL64(0) < nX60Qh_54))) {
            goto XC2QXB4QceX60Qh_65;}
          ;
          XC2QXB4QctX60Qh_63: ;
          {
            NF64* X60QxX60Qh_64;
            {
              {
                if  ((!(IL64(0) < (*(&X60Qxc_7)).len_0))) {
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
                    X60QxX60Qh_64 = (&(*(&(*(&X60Qxc_7)))).data_0[IL64(0)]);
                    returnLabelX60Qh_85: ;}}
                returnLabelX60Qh_81: ;}}
            zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_64)))), ((NI64)(nX60Qh_54 * sizeof(NF64))));}
          XC2QXB4QceX60Qh_65: ;
          returnLabelX60Qh_66: ;}}
      returnLabelX60Qh_56: ;}}
  (*X60Qlhs_32) = X60Qxc_7;
  NI64 signals_0 = ((NI64)(outer_0 * inner_0));
  if  (signals_0 == IL64(0)) {
    {
      return result_12;}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_wavrzxa1x plan_0 = planFor_0_wavrzxa1x(m_3);
  if  (plan_0.fld_0) {
    result_12.fld_0 = plan_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Plan_0_wavrzxa1x* destX60Qh_88 = (&(*(&plan_0)).fld_1);
          {
            {
              Around_0_wavrzxa1x* destX60Qh_90 = (&(*destX60Qh_88).around_0);
              {
                {
                  seq_0_Izimvvd1_ans73xenm sX60Qh_92 = (*destX60Qh_90).wim_0;
                  {
                    if  ((!(sX60Qh_92.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_93 = IL64(0);
                        XC2QXB4QlxX60Qh_94: ;
                        NB8 fencedX60Qh_95 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_92.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_95);}}
                    ;
                    returnLabelX60Qh_96: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm sX60Qh_97 = (*destX60Qh_90).wre_0;
                  {
                    if  ((!(sX60Qh_97.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_98 = IL64(0);
                        XC2QXB4QlxX60Qh_99: ;
                        NB8 fencedX60Qh_100 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_97.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_100);}}
                    ;
                    returnLabelX60Qh_101: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm sX60Qh_102 = (*destX60Qh_90).im_0;
                  {
                    if  ((!(sX60Qh_102.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_103 = IL64(0);
                        XC2QXB4QlxX60Qh_104: ;
                        NB8 fencedX60Qh_105 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_102.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_105);}}
                    ;
                    returnLabelX60Qh_106: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm sX60Qh_107 = (*destX60Qh_90).re_0;
                  {
                    if  ((!(sX60Qh_107.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_108 = IL64(0);
                        XC2QXB4QlxX60Qh_109: ;
                        NB8 fencedX60Qh_110 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_107.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_110);}}
                    ;
                    returnLabelX60Qh_111: ;}}
                {
                  Passes_0_wavrzxa1x* destX60Qh_112 = (&(*destX60Qh_90).passes_0);
                  {
                    eQdestroy_1_Ittbaxj1_ans73xenm((*destX60Qh_112).im_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm((*destX60Qh_112).re_0);
                    eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_112).factors_0);
                    returnLabelX60Qh_113: ;}}
                returnLabelX60Qh_91: ;}}
            {
              Passes_0_wavrzxa1x* destX60Qh_114 = (&(*destX60Qh_88).passes_0);
              {
                {
                  seq_0_Izimvvd1_ans73xenm sX60Qh_116 = (*destX60Qh_114).im_0;
                  {
                    if  ((!(sX60Qh_116.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_117 = IL64(0);
                        XC2QXB4QlxX60Qh_118: ;
                        NB8 fencedX60Qh_119 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_116.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_119);}}
                    ;
                    returnLabelX60Qh_120: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm sX60Qh_121 = (*destX60Qh_114).re_0;
                  {
                    if  ((!(sX60Qh_121.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_122 = IL64(0);
                        XC2QXB4QlxX60Qh_123: ;
                        NB8 fencedX60Qh_124 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_121.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_124);}}
                    ;
                    returnLabelX60Qh_125: ;}}
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_126 = (*destX60Qh_114).factors_0;
                  {
                    if  ((!(sX60Qh_126.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_127 = IL64(0);
                        XC2QXB4QlxX60Qh_128: ;
                        NB8 fencedX60Qh_129 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_126.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_129);}}
                    ;
                    returnLabelX60Qh_130: ;}}
                returnLabelX60Qh_115: ;}}
            returnLabelX60Qh_89: ;}}
        returnLabelX60Qh_87: ;}}
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_12;}
  ;
  NI64 X60Qx_77;
  if  (plan_0.fld_1.inPasses_0) {
    {
      X60Qx_77 = m_3;}}
  else {
    {
      X60Qx_77 = plan_0.fld_1.around_0.passes_0.n_0;}}
  ;
  NI64 long_1 = X60Qx_77;
  NI64 X60Qx_78;
  {
    {
      X60Qx_78 = IL64(16);
      while  (NIM_TRUE) {
        if  ((!(IL64(4) < X60Qx_78))) {
          goto XC2QXB4QclX60Qh_135;}
        ;
        XC2QXB4QczX60Qh_133: ;
        if  ((!(IL64(16384) < ((NI64)(X60Qx_78 * long_1))))) {
          goto XC2QXB4QclX60Qh_135;}
        ;
        XC2QXB4QctX60Qh_134: ;
        {
          X60Qx_78 = ((NI64)(X60Qx_78 / IL64(2)));}
        goto XC2QXB4QceX60Qh_136;
        XC2QXB4QclX60Qh_135: ;
        {
          goto XC2QXB4QlxX60Qh_137;}
        XC2QXB4QceX60Qh_136: ;}
      XC2QXB4QlxX60Qh_137: ;
      returnLabelX60Qh_138: ;}}
  NI64 X60Qx_79;
  if  (inner_0 == IL64(1)) {
    {
      X60Qx_79 = outer_0;}}
  else {
    {
      X60Qx_79 = inner_0;}}
  ;
  NI64 most_0 = min_3_sysvq0asl(X60Qx_78, X60Qx_79);
  seq_0_Izimvvd1_ans73xenm cre_0;
  {
    {
      cre_0 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_144: ;}}
  seq_0_Izimvvd1_ans73xenm cim_0;
  {
    {
      cim_0 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_157: ;}}
  if  (folded_0) {
    {
      circle_0_wavrzxa1x(n_10, (&cre_0), (&cim_0));}}
  ;
  NI64 room_0 = ((NI64)(((NI64)(long_1 + IL64(1))) * most_0));
  seq_0_Izimvvd1_ans73xenm ar_4;
  {
    {
      {
        {
          (*(&ar_4)).len_0 = IL64(0);
          (*(&ar_4)).data_0 = NIM_NIL;
          returnLabelX60Qh_169: ;}}
      {
        {
          {
            {
              (*(&ar_4)).len_0 = IL64(0);
              (*(&ar_4)).data_0 = NIM_NIL;
              returnLabelX60Qh_179: ;}}
          {
            {
              if  ((!(IL64(0) <= room_0))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
                );}
              ;
              {
                {
                  if  (room_0 == IL64(0)) {
                    ar_4 = (seq_0_Izimvvd1_ans73xenm){
                      .len_0 = room_0, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_185 = memSizeInBytes_0_I9xmoo4_ans73xenm(room_0);
                    void* X60QxX60Qh_186 = alloc_1_sysvq0asl(memSizeX60Qh_185);
                    ar_4 = (seq_0_Izimvvd1_ans73xenm){
                      .len_0 = room_0, .data_0 = ((NF64*)X60QxX60Qh_186)}
                    ;
                    if  ((!(ar_4.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_187 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      ar_4.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_185);}
                    ;}
                  ;
                  returnLabelX60Qh_188: ;}}
              returnLabelX60Qh_182: ;}}
          goto XC2QXB4QceX60Qh_176;
          XC2QXB4QczX60Qh_173: ;
          if  ((!(IL64(0) < room_0))) {
            goto XC2QXB4QceX60Qh_176;}
          ;
          XC2QXB4QctX60Qh_174: ;
          {
            NF64* X60QxX60Qh_175;
            {
              {
                if  ((!(IL64(0) < (*(&ar_4)).len_0))) {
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
                    X60QxX60Qh_175 = (&(*(&(*(&ar_4)))).data_0[IL64(0)]);
                    returnLabelX60Qh_196: ;}}
                returnLabelX60Qh_192: ;}}
            zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_175)))), ((NI64)(room_0 * sizeof(NF64))));}
          XC2QXB4QceX60Qh_176: ;
          returnLabelX60Qh_177: ;}}
      returnLabelX60Qh_167: ;}}
  seq_0_Izimvvd1_ans73xenm ai_4 = floats_0_wavrzxa1x(room_0);
  seq_0_Izimvvd1_ans73xenm br_3 = floats_0_wavrzxa1x(room_0);
  seq_0_Izimvvd1_ans73xenm bi_3 = floats_0_wavrzxa1x(room_0);
  NF64* xs_0 = rowOf_0_Iorj5i8_deceqey121(x_5);
  NF64* ys_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_12.fld_1));
  NI64 done_0 = IL64(0);
  if  (done_0 < signals_0) {
    while  (NIM_TRUE) {
      {
        NI64 s_25 = IL64(0);
        NI64 first_6 = IL64(0);
        NI64 gap_5 = IL64(1);
        NI64 to_1 = IL64(0);
        NI64 toGap_0 = IL64(1);
        if  (inner_0 == IL64(1)) {
          {
            s_25 = min_3_sysvq0asl(most_0, ((NI64)(outer_0 - done_0)));
            first_6 = ((NI64)(done_0 * had_2));
            gap_5 = had_2;
            to_1 = ((NI64)(done_0 * made_0));
            toGap_0 = made_0;}}
        else {
          {
            NI64 X60Qxc_8 = nimCheckDiv(((NI64)inner_0));
            NI64 across_2 = ((NI64)_Qlengc_smod64(done_0, ((NI64)X60Qxc_8)));
            s_25 = min_3_sysvq0asl(most_0, ((NI64)(inner_0 - across_2)));
            NI64 X60Qxc_9 = nimCheckDiv(((NI64)inner_0));
            first_6 = ((NI64)(((NI64)(((NI64)(((NI64)_Qlengc_sdiv64(done_0, ((NI64)X60Qxc_9))) * had_2)) * inner_0)) + across_2));
            NI64 X60Qxc_10 = nimCheckDiv(((NI64)inner_0));
            to_1 = ((NI64)(((NI64)(((NI64)(((NI64)_Qlengc_sdiv64(done_0, ((NI64)X60Qxc_10))) * made_0)) * inner_0)) + across_2));}}
        ;
        done_0 = ((NI64)(done_0 + s_25));
        NF64* pr_1 = rowToWrite_0_I89wz3t_cpuy20tdr1((&ar_4));
        NF64* pi_1 = rowToWrite_0_I89wz3t_cpuy20tdr1((&ai_4));
        NI64 step_10 = inner_0;
        if  (way_0 == IL64(0)) {
          goto XC2QXB4Qct_11;}
        ;
        XC2QXB4Qcz_14: ;
        if  ((!(way_0 == IL64(1)))) {
          goto XC2QXB4Qcl_13;}
        ;
        XC2QXB4Qct_11: ;
        {
          gather_1_wavrzxa1x(xs_0, pr_1, pi_1, first_6, step_10, gap_5, n_10, had_2, s_25);}
        goto XC2QXB4Qce_12;
        XC2QXB4Qcl_13: ;
        {
          if  ((!(way_0 == IL64(4)))) {
            {
              if  (folded_0) {
                {
                  gather_0_wavrzxa1x(xs_0, pr_1, first_6, ((NI64)(IL64(2) * step_10)), gap_5, m_3, ((NI64)(((NI64)(had_2 + IL64(1))) / IL64(2))), s_25);
                  gather_0_wavrzxa1x(xs_0, pi_1, ((NI64)(first_6 + step_10)), ((NI64)(IL64(2) * step_10)), gap_5, m_3, ((NI64)(had_2 / IL64(2))), s_25);}}
              else {
                {
                  gather_0_wavrzxa1x(xs_0, pr_1, first_6, step_10, gap_5, n_10, had_2, s_25);
                  clear_0_wavrzxa1x(pi_1, IL64(0), ((NI64)(n_10 * s_25)));}}
              ;}}
          else {
            {
              if  (folded_0) {
                {
                  NF64* hr_1 = rowToWrite_0_I89wz3t_cpuy20tdr1((&br_3));
                  NF64* hi_1 = rowToWrite_0_I89wz3t_cpuy20tdr1((&bi_3));
                  gather_1_wavrzxa1x(xs_0, hr_1, hi_1, first_6, step_10, gap_5, ((NI64)(m_3 + IL64(1))), had_2, s_25);
                  clear_0_wavrzxa1x(hi_1, IL64(0), s_25);
                  clear_0_wavrzxa1x(hi_1, ((NI64)(m_3 * s_25)), s_25);
                  NF64* X60Qx_80 = rowOf_0_Iorj5i8_deceqey121(cre_0);
                  NF64* X60Qx_81 = rowOf_0_Iorj5i8_deceqey121(cim_0);
                  fold_0_wavrzxa1x(hr_1, hi_1, pr_1, pi_1, X60Qx_80, X60Qx_81, m_3, s_25);}}
              else {
                {
                  gather_1_wavrzxa1x(xs_0, pr_1, pi_1, first_6, step_10, gap_5, ((NI64)(half_2 + IL64(1))), had_2, s_25);
                  clear_0_wavrzxa1x(pi_1, IL64(0), s_25);
                  NI64 k_11 = IL64(1);
                  if  (k_11 <= half_2) {
                    while  (NIM_TRUE) {
                      {
                        NI64 q_19 = IL64(0);
                        if  (q_19 < s_25) {
                          while  (NIM_TRUE) {
                            {
                              pr_1[((NI64)(((NI64)(((NI64)(n_10 - k_11)) * s_25)) + q_19))] = pr_1[((NI64)(((NI64)(k_11 * s_25)) + q_19))];
                              pi_1[((NI64)(((NI64)(((NI64)(n_10 - k_11)) * s_25)) + q_19))] = ((NF64)- pi_1[((NI64)(((NI64)(k_11 * s_25)) + q_19))]);
                              q_19 = ((NI64)(q_19 + IL64(1)));}
                            if (!(q_19 < s_25)) break;}}
                        ;
                        XC2QXB4Qlx_17: ;
                        k_11 = ((NI64)(k_11 + IL64(1)));}
                      if (!(k_11 <= half_2)) break;}}
                  ;
                  XC2QXB4Qlx_15: ;}}
              ;}}
          ;}
        XC2QXB4Qce_12: ;
        NF64* zr_2 = pr_1;
        NF64* zi_2 = pi_1;
        NF64* fr_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&br_3));
        NF64* fi_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&bi_3));
        NB8 X60Qx_82;
        if  (way_0 == IL64(1)) {
          {
            X60Qx_82 = NIM_TRUE;}}
        else {
          {
            X60Qx_82 = (way_0 == IL64(4));}}
        ;
        NB8 X60Qx_83 = run_2_wavrzxa1x((&plan_0.fld_1), s_25, (&ar_4), (&ai_4), (&br_3), (&bi_3), X60Qx_82);
        if  (X60Qx_83) {
          {
            zr_2 = fr_0;
            zi_2 = fi_0;
            fr_0 = pr_1;
            fi_0 = pi_1;}}
        ;
        if  (way_0 == IL64(0)) {
          goto XC2QXB4Qct_19;}
        ;
        XC2QXB4Qcz_22: ;
        if  ((!(way_0 == IL64(1)))) {
          goto XC2QXB4Qcl_21;}
        ;
        XC2QXB4Qct_19: ;
        {
          spread_1_wavrzxa1x(ys_0, zr_2, zi_2, to_1, step_10, toGap_0, IL64(0), n_10, s_25, scale_2, 1.0);}
        goto XC2QXB4Qce_20;
        XC2QXB4Qcl_21: ;
        {
          if  (way_0 == IL64(4)) {
            {
              if  (folded_0) {
                {
                  spread_0_wavrzxa1x(ys_0, zr_2, to_1, ((NI64)(IL64(2) * step_10)), toGap_0, m_3, s_25, scale_2);
                  spread_0_wavrzxa1x(ys_0, zi_2, ((NI64)(to_1 + step_10)), ((NI64)(IL64(2) * step_10)), toGap_0, m_3, s_25, scale_2);}}
              else {
                {
                  spread_0_wavrzxa1x(ys_0, zr_2, to_1, step_10, toGap_0, n_10, s_25, scale_2);}}
              ;}}
          else {
            {
              if  (folded_0) {
                {
                  NF64* X60Qx_84 = rowOf_0_Iorj5i8_deceqey121(cre_0);
                  NF64* X60Qx_85 = rowOf_0_Iorj5i8_deceqey121(cim_0);
                  unfold_0_wavrzxa1x(zr_2, zi_2, fr_0, fi_0, X60Qx_84, X60Qx_85, m_3, s_25);
                  zr_2 = fr_0;
                  zi_2 = fi_0;}}
              else {
                {
                  clear_0_wavrzxa1x(zi_2, IL64(0), s_25);}}
              ;
              spread_1_wavrzxa1x(ys_0, zr_2, zi_2, to_1, step_10, toGap_0, IL64(0), ((NI64)(half_2 + IL64(1))), s_25, scale_2, 1.0);
              if  (way_0 == IL64(3)) {
                {
                  spread_1_wavrzxa1x(ys_0, zr_2, zi_2, ((NI64)(to_1 + ((NI64)(n_10 * step_10)))), ((NI64)- step_10), toGap_0, IL64(1), ((NI64)(((NI64)(n_10 + IL64(1))) / IL64(2))), s_25, scale_2, -1.0);}}
              ;}}
          ;}
        XC2QXB4Qce_20: ;}
      if (!(done_0 < signals_0)) break;}}
  ;
  XC2QXB4Qlx_9: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Ittbaxj1_ans73xenm(bi_3);
  eQdestroy_1_Ittbaxj1_ans73xenm(br_3);
  eQdestroy_1_Ittbaxj1_ans73xenm(ai_4);
  eQdestroy_1_Ittbaxj1_ans73xenm(ar_4);
  eQdestroy_1_Ittbaxj1_ans73xenm(cim_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(cre_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_0_wavrzxa1x((&plan_0));
  exc_0_sysvq0asl = X60QexitExc_9;
  return result_12;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_wavrzxa1x(NI64 sizeX60Qb_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_16;
  if  (sizeX60Qb_2 == IL64(0)) {
    result_16 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_261;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_2, sizeof(NI64), &X60QconstRefTempX60Qh_261);
        memSize_0 = X60QconstRefTempX60Qh_261;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_263;}
        ;
        XC2QXB4QczX60Qh_262: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_2))) {
          goto XC2QXB4QceX60Qh_264;}
        ;
        XC2QXB4QctX60Qh_263: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_264: ;
        returnLabelX60Qh_265: ;}}
    void* X60Qx_94 = alloc_1_sysvq0asl(memSize_0);
    result_16 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = ((NI64*)X60Qx_94)}
    ;
    if  ((!(result_16.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_95 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_16.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_16;}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_wavrzxa1x(NI64 sizeX60Qb_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_17;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_17 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_281;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_4, sizeof(NF64), &X60QconstRefTempX60Qh_281);
        memSize_1 = X60QconstRefTempX60Qh_281;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_283;}
        ;
        XC2QXB4QczX60Qh_282: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_4))) {
          goto XC2QXB4QceX60Qh_284;}
        ;
        XC2QXB4QctX60Qh_283: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_284: ;
        returnLabelX60Qh_285: ;}}
    void* X60Qx_96 = alloc_1_sysvq0asl(memSize_1);
    result_17 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_4, .data_0 = ((NF64*)X60Qx_96)}
    ;
    if  ((!(result_17.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_97 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_17.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_17;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_wavrzxa1x(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_13, NI64 idxX60Qb_1){
  NI64* result_44;
  result_44 = (&xX60Qb_13.a_0[idxX60Qb_1]);
  return result_44;}
void eQdestroyQ_SX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x(Passes_0_wavrzxa1x* dest_0){
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_369 = (*dest_0).im_0;
    {
      if  ((!(sX60Qh_369.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_370 = IL64(0);
          XC2QXB4QlxX60Qh_371: ;
          NB8 fencedX60Qh_372;
          {
            {
              fencedX60Qh_372 = NIM_FALSE;
              returnLabelX60Qh_375: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_369.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_372);}}
      ;
      returnLabelX60Qh_373: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_376 = (*dest_0).re_0;
    {
      if  ((!(sX60Qh_376.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_377 = IL64(0);
          XC2QXB4QlxX60Qh_378: ;
          NB8 fencedX60Qh_379;
          {
            {
              fencedX60Qh_379 = NIM_FALSE;
              returnLabelX60Qh_382: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_376.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_379);}}
      ;
      returnLabelX60Qh_380: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_383 = (*dest_0).factors_0;
    {
      if  ((!(sX60Qh_383.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_384 = IL64(0);
          XC2QXB4QlxX60Qh_385: ;
          NB8 fencedX60Qh_386;
          {
            {
              fencedX60Qh_386 = NIM_FALSE;
              returnLabelX60Qh_389: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_383.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_386);}}
      ;
      returnLabelX60Qh_387: ;}}}
void eQwasmovedQ_SX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x(Passes_0_wavrzxa1x* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_390 = (&(*dest_0).factors_0);
    {
      (*sX60Qh_390).len_0 = IL64(0);
      (*sX60Qh_390).data_0 = NIM_NIL;
      returnLabelX60Qh_391: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_392 = (&(*dest_0).re_0);
    {
      (*sX60Qh_392).len_0 = IL64(0);
      (*sX60Qh_392).data_0 = NIM_NIL;
      returnLabelX60Qh_393: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_394 = (&(*dest_0).im_0);
    {
      (*sX60Qh_394).len_0 = IL64(0);
      (*sX60Qh_394).data_0 = NIM_NIL;
      returnLabelX60Qh_395: ;}}}
void eQdestroyQ_SX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x(Around_0_wavrzxa1x* dest_0){
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_513 = (*dest_0).wim_0;
    {
      if  ((!(sX60Qh_513.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_514 = IL64(0);
          XC2QXB4QlxX60Qh_515: ;
          NB8 fencedX60Qh_516;
          {
            {
              fencedX60Qh_516 = NIM_FALSE;
              returnLabelX60Qh_519: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_513.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_516);}}
      ;
      returnLabelX60Qh_517: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_520 = (*dest_0).wre_0;
    {
      if  ((!(sX60Qh_520.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_521 = IL64(0);
          XC2QXB4QlxX60Qh_522: ;
          NB8 fencedX60Qh_523;
          {
            {
              fencedX60Qh_523 = NIM_FALSE;
              returnLabelX60Qh_526: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_520.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_523);}}
      ;
      returnLabelX60Qh_524: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_527 = (*dest_0).im_0;
    {
      if  ((!(sX60Qh_527.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_528 = IL64(0);
          XC2QXB4QlxX60Qh_529: ;
          NB8 fencedX60Qh_530;
          {
            {
              fencedX60Qh_530 = NIM_FALSE;
              returnLabelX60Qh_533: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_527.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_530);}}
      ;
      returnLabelX60Qh_531: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_534 = (*dest_0).re_0;
    {
      if  ((!(sX60Qh_534.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_535 = IL64(0);
          XC2QXB4QlxX60Qh_536: ;
          NB8 fencedX60Qh_537;
          {
            {
              fencedX60Qh_537 = NIM_FALSE;
              returnLabelX60Qh_540: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_534.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_537);}}
      ;
      returnLabelX60Qh_538: ;}}
  {
    Passes_0_wavrzxa1x* destX60Qh_541 = (&(*dest_0).passes_0);
    {
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_543 = (*destX60Qh_541).im_0;
        {
          if  ((!(sX60Qh_543.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_544 = IL64(0);
              XC2QXB4QlxX60Qh_545: ;
              NB8 fencedX60Qh_546;
              {
                {
                  fencedX60Qh_546 = NIM_FALSE;
                  returnLabelX60Qh_549: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_543.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_546);}}
          ;
          returnLabelX60Qh_547: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_550 = (*destX60Qh_541).re_0;
        {
          if  ((!(sX60Qh_550.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_551 = IL64(0);
              XC2QXB4QlxX60Qh_552: ;
              NB8 fencedX60Qh_553;
              {
                {
                  fencedX60Qh_553 = NIM_FALSE;
                  returnLabelX60Qh_556: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_550.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_553);}}
          ;
          returnLabelX60Qh_554: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_557 = (*destX60Qh_541).factors_0;
        {
          if  ((!(sX60Qh_557.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_558 = IL64(0);
              XC2QXB4QlxX60Qh_559: ;
              NB8 fencedX60Qh_560;
              {
                {
                  fencedX60Qh_560 = NIM_FALSE;
                  returnLabelX60Qh_563: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_557.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_560);}}
          ;
          returnLabelX60Qh_561: ;}}
      returnLabelX60Qh_542: ;}}}
void eQwasmovedQ_SX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x(Around_0_wavrzxa1x* dest_0){
  {
    Passes_0_wavrzxa1x* destX60Qh_564 = (&(*dest_0).passes_0);
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_566 = (&(*destX60Qh_564).factors_0);
        {
          (*sX60Qh_566).len_0 = IL64(0);
          (*sX60Qh_566).data_0 = NIM_NIL;
          returnLabelX60Qh_567: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_568 = (&(*destX60Qh_564).re_0);
        {
          (*sX60Qh_568).len_0 = IL64(0);
          (*sX60Qh_568).data_0 = NIM_NIL;
          returnLabelX60Qh_569: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_570 = (&(*destX60Qh_564).im_0);
        {
          (*sX60Qh_570).len_0 = IL64(0);
          (*sX60Qh_570).data_0 = NIM_NIL;
          returnLabelX60Qh_571: ;}}
      returnLabelX60Qh_565: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_572 = (&(*dest_0).re_0);
    {
      (*sX60Qh_572).len_0 = IL64(0);
      (*sX60Qh_572).data_0 = NIM_NIL;
      returnLabelX60Qh_573: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_574 = (&(*dest_0).im_0);
    {
      (*sX60Qh_574).len_0 = IL64(0);
      (*sX60Qh_574).data_0 = NIM_NIL;
      returnLabelX60Qh_575: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_576 = (&(*dest_0).wre_0);
    {
      (*sX60Qh_576).len_0 = IL64(0);
      (*sX60Qh_576).data_0 = NIM_NIL;
      returnLabelX60Qh_577: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_578 = (&(*dest_0).wim_0);
    {
      (*sX60Qh_578).len_0 = IL64(0);
      (*sX60Qh_578).data_0 = NIM_NIL;
      returnLabelX60Qh_579: ;}}}
void eQdestroyQ_SX50lanX2e0X2ewavrzxa1x_0_wavrzxa1x(Plan_0_wavrzxa1x* dest_0){
  {
    Around_0_wavrzxa1x* destX60Qh_792 = (&(*dest_0).around_0);
    {
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_794 = (*destX60Qh_792).wim_0;
        {
          if  ((!(sX60Qh_794.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_795 = IL64(0);
              XC2QXB4QlxX60Qh_796: ;
              NB8 fencedX60Qh_797;
              {
                {
                  fencedX60Qh_797 = NIM_FALSE;
                  returnLabelX60Qh_800: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_794.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_797);}}
          ;
          returnLabelX60Qh_798: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_801 = (*destX60Qh_792).wre_0;
        {
          if  ((!(sX60Qh_801.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_802 = IL64(0);
              XC2QXB4QlxX60Qh_803: ;
              NB8 fencedX60Qh_804;
              {
                {
                  fencedX60Qh_804 = NIM_FALSE;
                  returnLabelX60Qh_807: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_801.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_804);}}
          ;
          returnLabelX60Qh_805: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_808 = (*destX60Qh_792).im_0;
        {
          if  ((!(sX60Qh_808.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_809 = IL64(0);
              XC2QXB4QlxX60Qh_810: ;
              NB8 fencedX60Qh_811;
              {
                {
                  fencedX60Qh_811 = NIM_FALSE;
                  returnLabelX60Qh_814: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_808.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_811);}}
          ;
          returnLabelX60Qh_812: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_815 = (*destX60Qh_792).re_0;
        {
          if  ((!(sX60Qh_815.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_816 = IL64(0);
              XC2QXB4QlxX60Qh_817: ;
              NB8 fencedX60Qh_818;
              {
                {
                  fencedX60Qh_818 = NIM_FALSE;
                  returnLabelX60Qh_821: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_815.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_818);}}
          ;
          returnLabelX60Qh_819: ;}}
      {
        Passes_0_wavrzxa1x* destX60Qh_822 = (&(*destX60Qh_792).passes_0);
        {
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_824 = (*destX60Qh_822).im_0;
            {
              if  ((!(sX60Qh_824.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_825 = IL64(0);
                  XC2QXB4QlxX60Qh_826: ;
                  NB8 fencedX60Qh_827;
                  {
                    {
                      fencedX60Qh_827 = NIM_FALSE;
                      returnLabelX60Qh_830: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_824.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_827);}}
              ;
              returnLabelX60Qh_828: ;}}
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_831 = (*destX60Qh_822).re_0;
            {
              if  ((!(sX60Qh_831.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_832 = IL64(0);
                  XC2QXB4QlxX60Qh_833: ;
                  NB8 fencedX60Qh_834;
                  {
                    {
                      fencedX60Qh_834 = NIM_FALSE;
                      returnLabelX60Qh_837: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_831.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_834);}}
              ;
              returnLabelX60Qh_835: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_838 = (*destX60Qh_822).factors_0;
            {
              if  ((!(sX60Qh_838.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_839 = IL64(0);
                  XC2QXB4QlxX60Qh_840: ;
                  NB8 fencedX60Qh_841;
                  {
                    {
                      fencedX60Qh_841 = NIM_FALSE;
                      returnLabelX60Qh_844: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_838.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_841);}}
              ;
              returnLabelX60Qh_842: ;}}
          returnLabelX60Qh_823: ;}}
      returnLabelX60Qh_793: ;}}
  {
    Passes_0_wavrzxa1x* destX60Qh_845 = (&(*dest_0).passes_0);
    {
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_847 = (*destX60Qh_845).im_0;
        {
          if  ((!(sX60Qh_847.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_848 = IL64(0);
              XC2QXB4QlxX60Qh_849: ;
              NB8 fencedX60Qh_850;
              {
                {
                  fencedX60Qh_850 = NIM_FALSE;
                  returnLabelX60Qh_853: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_847.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_850);}}
          ;
          returnLabelX60Qh_851: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_854 = (*destX60Qh_845).re_0;
        {
          if  ((!(sX60Qh_854.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_855 = IL64(0);
              XC2QXB4QlxX60Qh_856: ;
              NB8 fencedX60Qh_857;
              {
                {
                  fencedX60Qh_857 = NIM_FALSE;
                  returnLabelX60Qh_860: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_854.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_857);}}
          ;
          returnLabelX60Qh_858: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_861 = (*destX60Qh_845).factors_0;
        {
          if  ((!(sX60Qh_861.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_862 = IL64(0);
              XC2QXB4QlxX60Qh_863: ;
              NB8 fencedX60Qh_864;
              {
                {
                  fencedX60Qh_864 = NIM_FALSE;
                  returnLabelX60Qh_867: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_861.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_864);}}
          ;
          returnLabelX60Qh_865: ;}}
      returnLabelX60Qh_846: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x* dest_0){
  {
    Passes_0_wavrzxa1x* destX60Qh_1176 = (&(*dest_0).fld_1);
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_1178 = (&(*destX60Qh_1176).factors_0);
        {
          (*sX60Qh_1178).len_0 = IL64(0);
          (*sX60Qh_1178).data_0 = NIM_NIL;
          returnLabelX60Qh_1179: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_1180 = (&(*destX60Qh_1176).re_0);
        {
          (*sX60Qh_1180).len_0 = IL64(0);
          (*sX60Qh_1180).data_0 = NIM_NIL;
          returnLabelX60Qh_1181: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_1182 = (&(*destX60Qh_1176).im_0);
        {
          (*sX60Qh_1182).len_0 = IL64(0);
          (*sX60Qh_1182).data_0 = NIM_NIL;
          returnLabelX60Qh_1183: ;}}
      returnLabelX60Qh_1177: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_wavrzxa1x* dest_0){
  {
    Around_0_wavrzxa1x* destX60Qh_1184 = (&(*dest_0).fld_1);
    {
      {
        Passes_0_wavrzxa1x* destX60Qh_1186 = (&(*destX60Qh_1184).passes_0);
        {
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_1188 = (&(*destX60Qh_1186).factors_0);
            {
              (*sX60Qh_1188).len_0 = IL64(0);
              (*sX60Qh_1188).data_0 = NIM_NIL;
              returnLabelX60Qh_1189: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_1190 = (&(*destX60Qh_1186).re_0);
            {
              (*sX60Qh_1190).len_0 = IL64(0);
              (*sX60Qh_1190).data_0 = NIM_NIL;
              returnLabelX60Qh_1191: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_1192 = (&(*destX60Qh_1186).im_0);
            {
              (*sX60Qh_1192).len_0 = IL64(0);
              (*sX60Qh_1192).data_0 = NIM_NIL;
              returnLabelX60Qh_1193: ;}}
          returnLabelX60Qh_1187: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_1194 = (&(*destX60Qh_1184).re_0);
        {
          (*sX60Qh_1194).len_0 = IL64(0);
          (*sX60Qh_1194).data_0 = NIM_NIL;
          returnLabelX60Qh_1195: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_1196 = (&(*destX60Qh_1184).im_0);
        {
          (*sX60Qh_1196).len_0 = IL64(0);
          (*sX60Qh_1196).data_0 = NIM_NIL;
          returnLabelX60Qh_1197: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_1198 = (&(*destX60Qh_1184).wre_0);
        {
          (*sX60Qh_1198).len_0 = IL64(0);
          (*sX60Qh_1198).data_0 = NIM_NIL;
          returnLabelX60Qh_1199: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_1200 = (&(*destX60Qh_1184).wim_0);
        {
          (*sX60Qh_1200).len_0 = IL64(0);
          (*sX60Qh_1200).data_0 = NIM_NIL;
          returnLabelX60Qh_1201: ;}}
      returnLabelX60Qh_1185: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50assesX2e0X2ewavrzxa1x_wavrzxa1x* dest_0){
  {
    Passes_0_wavrzxa1x* destX60Qh_1202 = (&(*dest_0).fld_1);
    {
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_1204 = (*destX60Qh_1202).im_0;
        {
          if  ((!(sX60Qh_1204.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1205 = IL64(0);
              XC2QXB4QlxX60Qh_1206: ;
              NB8 fencedX60Qh_1207;
              {
                {
                  fencedX60Qh_1207 = NIM_FALSE;
                  returnLabelX60Qh_1210: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1204.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1207);}}
          ;
          returnLabelX60Qh_1208: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_1211 = (*destX60Qh_1202).re_0;
        {
          if  ((!(sX60Qh_1211.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1212 = IL64(0);
              XC2QXB4QlxX60Qh_1213: ;
              NB8 fencedX60Qh_1214;
              {
                {
                  fencedX60Qh_1214 = NIM_FALSE;
                  returnLabelX60Qh_1217: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1211.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1214);}}
          ;
          returnLabelX60Qh_1215: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_1218 = (*destX60Qh_1202).factors_0;
        {
          if  ((!(sX60Qh_1218.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1219 = IL64(0);
              XC2QXB4QlxX60Qh_1220: ;
              NB8 fencedX60Qh_1221;
              {
                {
                  fencedX60Qh_1221 = NIM_FALSE;
                  returnLabelX60Qh_1224: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1218.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1221);}}
          ;
          returnLabelX60Qh_1222: ;}}
      returnLabelX60Qh_1203: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_wavrzxa1x* dest_0){
  {
    Plan_0_wavrzxa1x* destX60Qh_1225 = (&(*dest_0).fld_1);
    {
      {
        Passes_0_wavrzxa1x* destX60Qh_1227 = (&(*destX60Qh_1225).passes_0);
        {
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_1229 = (&(*destX60Qh_1227).factors_0);
            {
              (*sX60Qh_1229).len_0 = IL64(0);
              (*sX60Qh_1229).data_0 = NIM_NIL;
              returnLabelX60Qh_1230: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_1231 = (&(*destX60Qh_1227).re_0);
            {
              (*sX60Qh_1231).len_0 = IL64(0);
              (*sX60Qh_1231).data_0 = NIM_NIL;
              returnLabelX60Qh_1232: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_1233 = (&(*destX60Qh_1227).im_0);
            {
              (*sX60Qh_1233).len_0 = IL64(0);
              (*sX60Qh_1233).data_0 = NIM_NIL;
              returnLabelX60Qh_1234: ;}}
          returnLabelX60Qh_1228: ;}}
      {
        Around_0_wavrzxa1x* destX60Qh_1235 = (&(*destX60Qh_1225).around_0);
        {
          {
            Passes_0_wavrzxa1x* destX60Qh_1237 = (&(*destX60Qh_1235).passes_0);
            {
              {
                seq_0_Iotb7mc_alg6wab0a* sX60Qh_1239 = (&(*destX60Qh_1237).factors_0);
                {
                  (*sX60Qh_1239).len_0 = IL64(0);
                  (*sX60Qh_1239).data_0 = NIM_NIL;
                  returnLabelX60Qh_1240: ;}}
              {
                seq_0_Izimvvd1_ans73xenm* sX60Qh_1241 = (&(*destX60Qh_1237).re_0);
                {
                  (*sX60Qh_1241).len_0 = IL64(0);
                  (*sX60Qh_1241).data_0 = NIM_NIL;
                  returnLabelX60Qh_1242: ;}}
              {
                seq_0_Izimvvd1_ans73xenm* sX60Qh_1243 = (&(*destX60Qh_1237).im_0);
                {
                  (*sX60Qh_1243).len_0 = IL64(0);
                  (*sX60Qh_1243).data_0 = NIM_NIL;
                  returnLabelX60Qh_1244: ;}}
              returnLabelX60Qh_1238: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_1245 = (&(*destX60Qh_1235).re_0);
            {
              (*sX60Qh_1245).len_0 = IL64(0);
              (*sX60Qh_1245).data_0 = NIM_NIL;
              returnLabelX60Qh_1246: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_1247 = (&(*destX60Qh_1235).im_0);
            {
              (*sX60Qh_1247).len_0 = IL64(0);
              (*sX60Qh_1247).data_0 = NIM_NIL;
              returnLabelX60Qh_1248: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_1249 = (&(*destX60Qh_1235).wre_0);
            {
              (*sX60Qh_1249).len_0 = IL64(0);
              (*sX60Qh_1249).data_0 = NIM_NIL;
              returnLabelX60Qh_1250: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_1251 = (&(*destX60Qh_1235).wim_0);
            {
              (*sX60Qh_1251).len_0 = IL64(0);
              (*sX60Qh_1251).data_0 = NIM_NIL;
              returnLabelX60Qh_1252: ;}}
          returnLabelX60Qh_1236: ;}}
      returnLabelX60Qh_1226: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX41roundX2e0X2ewavrzxa1x_wavrzxa1x* dest_0){
  {
    Around_0_wavrzxa1x* destX60Qh_1253 = (&(*dest_0).fld_1);
    {
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_1255 = (*destX60Qh_1253).wim_0;
        {
          if  ((!(sX60Qh_1255.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1256 = IL64(0);
              XC2QXB4QlxX60Qh_1257: ;
              NB8 fencedX60Qh_1258;
              {
                {
                  fencedX60Qh_1258 = NIM_FALSE;
                  returnLabelX60Qh_1261: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1255.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1258);}}
          ;
          returnLabelX60Qh_1259: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_1262 = (*destX60Qh_1253).wre_0;
        {
          if  ((!(sX60Qh_1262.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1263 = IL64(0);
              XC2QXB4QlxX60Qh_1264: ;
              NB8 fencedX60Qh_1265;
              {
                {
                  fencedX60Qh_1265 = NIM_FALSE;
                  returnLabelX60Qh_1268: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1262.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1265);}}
          ;
          returnLabelX60Qh_1266: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_1269 = (*destX60Qh_1253).im_0;
        {
          if  ((!(sX60Qh_1269.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1270 = IL64(0);
              XC2QXB4QlxX60Qh_1271: ;
              NB8 fencedX60Qh_1272;
              {
                {
                  fencedX60Qh_1272 = NIM_FALSE;
                  returnLabelX60Qh_1275: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1269.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1272);}}
          ;
          returnLabelX60Qh_1273: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_1276 = (*destX60Qh_1253).re_0;
        {
          if  ((!(sX60Qh_1276.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1277 = IL64(0);
              XC2QXB4QlxX60Qh_1278: ;
              NB8 fencedX60Qh_1279;
              {
                {
                  fencedX60Qh_1279 = NIM_FALSE;
                  returnLabelX60Qh_1282: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1276.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1279);}}
          ;
          returnLabelX60Qh_1280: ;}}
      {
        Passes_0_wavrzxa1x* destX60Qh_1283 = (&(*destX60Qh_1253).passes_0);
        {
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_1285 = (*destX60Qh_1283).im_0;
            {
              if  ((!(sX60Qh_1285.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1286 = IL64(0);
                  XC2QXB4QlxX60Qh_1287: ;
                  NB8 fencedX60Qh_1288;
                  {
                    {
                      fencedX60Qh_1288 = NIM_FALSE;
                      returnLabelX60Qh_1291: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1285.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1288);}}
              ;
              returnLabelX60Qh_1289: ;}}
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_1292 = (*destX60Qh_1283).re_0;
            {
              if  ((!(sX60Qh_1292.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1293 = IL64(0);
                  XC2QXB4QlxX60Qh_1294: ;
                  NB8 fencedX60Qh_1295;
                  {
                    {
                      fencedX60Qh_1295 = NIM_FALSE;
                      returnLabelX60Qh_1298: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1292.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1295);}}
              ;
              returnLabelX60Qh_1296: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_1299 = (*destX60Qh_1283).factors_0;
            {
              if  ((!(sX60Qh_1299.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1300 = IL64(0);
                  XC2QXB4QlxX60Qh_1301: ;
                  NB8 fencedX60Qh_1302;
                  {
                    {
                      fencedX60Qh_1302 = NIM_FALSE;
                      returnLabelX60Qh_1305: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1299.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1302);}}
              ;
              returnLabelX60Qh_1303: ;}}
          returnLabelX60Qh_1284: ;}}
      returnLabelX60Qh_1254: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_0_wavrzxa1x(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50lanX2e0X2ewavrzxa1x_wavrzxa1x* dest_0){
  {
    Plan_0_wavrzxa1x* destX60Qh_1308 = (&(*dest_0).fld_1);
    {
      {
        Around_0_wavrzxa1x* destX60Qh_1310 = (&(*destX60Qh_1308).around_0);
        {
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_1312 = (*destX60Qh_1310).wim_0;
            {
              if  ((!(sX60Qh_1312.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1313 = IL64(0);
                  XC2QXB4QlxX60Qh_1314: ;
                  NB8 fencedX60Qh_1315;
                  {
                    {
                      fencedX60Qh_1315 = NIM_FALSE;
                      returnLabelX60Qh_1318: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1312.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1315);}}
              ;
              returnLabelX60Qh_1316: ;}}
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_1319 = (*destX60Qh_1310).wre_0;
            {
              if  ((!(sX60Qh_1319.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1320 = IL64(0);
                  XC2QXB4QlxX60Qh_1321: ;
                  NB8 fencedX60Qh_1322;
                  {
                    {
                      fencedX60Qh_1322 = NIM_FALSE;
                      returnLabelX60Qh_1325: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1319.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1322);}}
              ;
              returnLabelX60Qh_1323: ;}}
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_1326 = (*destX60Qh_1310).im_0;
            {
              if  ((!(sX60Qh_1326.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1327 = IL64(0);
                  XC2QXB4QlxX60Qh_1328: ;
                  NB8 fencedX60Qh_1329;
                  {
                    {
                      fencedX60Qh_1329 = NIM_FALSE;
                      returnLabelX60Qh_1332: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1326.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1329);}}
              ;
              returnLabelX60Qh_1330: ;}}
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_1333 = (*destX60Qh_1310).re_0;
            {
              if  ((!(sX60Qh_1333.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1334 = IL64(0);
                  XC2QXB4QlxX60Qh_1335: ;
                  NB8 fencedX60Qh_1336;
                  {
                    {
                      fencedX60Qh_1336 = NIM_FALSE;
                      returnLabelX60Qh_1339: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1333.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1336);}}
              ;
              returnLabelX60Qh_1337: ;}}
          {
            Passes_0_wavrzxa1x* destX60Qh_1340 = (&(*destX60Qh_1310).passes_0);
            {
              {
                seq_0_Izimvvd1_ans73xenm sX60Qh_1342 = (*destX60Qh_1340).im_0;
                {
                  if  ((!(sX60Qh_1342.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_1343 = IL64(0);
                      XC2QXB4QlxX60Qh_1344: ;
                      NB8 fencedX60Qh_1345 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1342.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_1345);}}
                  ;
                  returnLabelX60Qh_1346: ;}}
              {
                seq_0_Izimvvd1_ans73xenm sX60Qh_1347 = (*destX60Qh_1340).re_0;
                {
                  if  ((!(sX60Qh_1347.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_1348 = IL64(0);
                      XC2QXB4QlxX60Qh_1349: ;
                      NB8 fencedX60Qh_1350 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1347.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_1350);}}
                  ;
                  returnLabelX60Qh_1351: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_1352 = (*destX60Qh_1340).factors_0;
                {
                  if  ((!(sX60Qh_1352.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_1353 = IL64(0);
                      XC2QXB4QlxX60Qh_1354: ;
                      NB8 fencedX60Qh_1355 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1352.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_1355);}}
                  ;
                  returnLabelX60Qh_1356: ;}}
              returnLabelX60Qh_1341: ;}}
          returnLabelX60Qh_1311: ;}}
      {
        Passes_0_wavrzxa1x* destX60Qh_1357 = (&(*destX60Qh_1308).passes_0);
        {
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_1359 = (*destX60Qh_1357).im_0;
            {
              if  ((!(sX60Qh_1359.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1360 = IL64(0);
                  XC2QXB4QlxX60Qh_1361: ;
                  NB8 fencedX60Qh_1362;
                  {
                    {
                      fencedX60Qh_1362 = NIM_FALSE;
                      returnLabelX60Qh_1365: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1359.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1362);}}
              ;
              returnLabelX60Qh_1363: ;}}
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_1366 = (*destX60Qh_1357).re_0;
            {
              if  ((!(sX60Qh_1366.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1367 = IL64(0);
                  XC2QXB4QlxX60Qh_1368: ;
                  NB8 fencedX60Qh_1369;
                  {
                    {
                      fencedX60Qh_1369 = NIM_FALSE;
                      returnLabelX60Qh_1372: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1366.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1369);}}
              ;
              returnLabelX60Qh_1370: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_1373 = (*destX60Qh_1357).factors_0;
            {
              if  ((!(sX60Qh_1373.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1374 = IL64(0);
                  XC2QXB4QlxX60Qh_1375: ;
                  NB8 fencedX60Qh_1376;
                  {
                    {
                      fencedX60Qh_1376 = NIM_FALSE;
                      returnLabelX60Qh_1379: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1373.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1376);}}
              ;
              returnLabelX60Qh_1377: ;}}
          returnLabelX60Qh_1358: ;}}
      returnLabelX60Qh_1309: ;}}}
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9){
  memset(dest_10, ((int)IL64(0)), ((size_t)size_9));}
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
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30){
  NF64* result_104;
  NF64* X60Qx_753;
  NI64 X60Qx_754;
  {
    {
      X60Qx_754 = (*s_30).len_0;
      returnLabelX60Qh_1296: ;}}
  if  (X60Qx_754 == IL64(0)) {
    {
      X60Qx_753 = ((NF64*)((NI64)IL64(8)));}}
  else {
    {
      NF64* X60Qx_755;
      {
        {
          X60Qx_755 = (&(*(&(*s_30))).data_0[IL64(0)]);
          returnLabelX60Qh_1300: ;}}
      X60Qx_753 = ((NF64*)(&(*X60Qx_755)));}}
  ;
  result_104 = X60Qx_753;
  return result_104;}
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
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline NF64* rowOf_0_Iorj5i8_deceqey121(seq_0_Izimvvd1_ans73xenm s_43){
  NF64* result_59;
  NF64* X60Qx_242;
  NI64 X60Qx_243;
  {
    {
      X60Qx_243 = s_43.len_0;
      returnLabelX60Qh_1540: ;}}
  if  (X60Qx_243 == IL64(0)) {
    {
      X60Qx_242 = ((NF64*)((NI64)IL64(8)));}}
  else {
    {
      NF64* X60Qx_244;
      {
        {
          X60Qx_244 = (&(*(&s_43)).data_0[IL64(0)]);
          returnLabelX60Qh_1544: ;}}
      X60Qx_242 = ((NF64*)(&(*X60Qx_244)));}}
  ;
  result_59 = X60Qx_242;
  return result_59;}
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
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iio9mtp_dir38pj6l(X60Qt_0_IAarrayAiS64ZS3_ask8eew22* x_10){
  openArray_0_Ij9i6zj_alg6wab0a result_27;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_27 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_27 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_10))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_27;}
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
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
static inline NI64 memSizeInBytes_0_I9xmoo4_ans73xenm(NI64 size_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_96;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_14, sizeof(NF64), &X60QconstRefTemp_0);
  result_96 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_14))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_96 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_96;}
static inline NB8 seqFenceEnter_0_Itfcbe51_ans73xenm(void){
  NB8 result_87;
  result_87 = NIM_FALSE;
  return result_87;}
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void){
  NB8 result_11;
  result_11 = NIM_FALSE;
  return result_11;}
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
