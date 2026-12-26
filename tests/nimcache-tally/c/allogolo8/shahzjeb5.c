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
typedef struct seq_0_Iotb7mc_alg6wab0a seq_0_Iotb7mc_alg6wab0a;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef NU8 CopyMode_0_shahzjeb5;

#define copyIfNeeded_0_shahzjeb5 ((NU8)IL64(0))
#define copyAlways_0_shahzjeb5 ((NU8)IL64(1))
#define copyNever_0_shahzjeb5 ((NU8)IL64(2))
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Iley2vg1_bufycwoyy1{
  seq_0_Iotb7mc_alg6wab0a* a_0;
  NI64 len_0;}
openArray_0_Iley2vg1_bufycwoyy1;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct seq_0_Iysn62v1_con0ljxz8{
  NI64 len_0;
  seq_0_Iotb7mc_alg6wab0a* data_0;}
seq_0_Iysn62v1_con0ljxz8;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iflf8jf1_con0ljxz8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1;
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
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a* sX60Qb_15, NI64 iX60Qb_6);
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_shahzjeb5(NI64 sizeX60Qb_4);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_shahzjeb5(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_shahzjeb5(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern NI64 size_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_0);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern string_0_sysvq0asl shapeText_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_2);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern LongString_0_sysvq0asl const strlit_0_I1606281226894052416_funtz6gny;
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
static inline NI64 nimCheckDiv(NI64 d_0);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern LongString_0_sysvq0asl const strlit_0_I10512468462690947708_bufycwoyy1;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
static inline NI64 capInBytes_0_Ilkynur1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_19);
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6);
extern LongString_0_sysvq0asl const strlit_0_I17883574211965450980_bachjlq201;
extern NB8 resize_0_Itn1ieo1_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* dest_1, NI64 addedElements_1);
extern LongString_0_sysvq0asl const strlit_0_I12642983709332171261_funtz6gny;
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I10342528795848174154_shahzjeb5 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the shapes "}
;
LongString_0_sysvq0asl const strlit_0_I12253607334751369706_shahzjeb5 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " do not broadcast: "}
;
LongString_0_sysvq0asl const strlit_0_I4396052491803815581_shahzjeb5 = {
  .fullLen_0 = IL64(69), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "lined up at the last axis, two lengths must be equal or one of them 1"}
;
LongString_0_sysvq0asl const strlit_0_I11698479332041636990_shahzjeb5 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a slice with a step of 0"}
;
LongString_0_sysvq0asl const strlit_0_I16538555316757959360_shahzjeb5 = {
  .fullLen_0 = IL64(31), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a reshape with more than one -1"}
;
LongString_0_sysvq0asl const strlit_0_I5213690060238044833_shahzjeb5 = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a reshape to a negative length"}
;
LongString_0_sysvq0asl const strlit_0_I12195646399930008020_shahzjeb5 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "cannot reshape "}
;
LongString_0_sysvq0asl const strlit_0_I2261323142777132443_shahzjeb5 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " items into "}
;
LongString_0_sysvq0asl const strlit_0_I9476016889186736342_shahzjeb5 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is named twice"}
;
LongString_0_sysvq0asl const strlit_0_I15396552492480711752_shahzjeb5 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "concat of an array with "}
;
LongString_0_sysvq0asl const strlit_0_I4415112508091948799_shahzjeb5 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " axes and one with "}
;
LongString_0_sysvq0asl const strlit_0_I1879199875820089823_shahzjeb5 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "concat along axis "}
;
LongString_0_sysvq0asl const strlit_0_I5548895073097659051_shahzjeb5 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " of the shapes "}
;
LongString_0_sysvq0asl const strlit_0_I15944257909021227534_shahzjeb5 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": only that axis may differ"}
;
LongString_0_sysvq0asl const strlit_0_I4680013847870506783_shahzjeb5 = {
  .fullLen_0 = IL64(26), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "diagonal of an array with "}
;
LongString_0_sysvq0asl const strlit_0_I360255946634904951_shahzjeb5 = {
  .fullLen_0 = IL64(45), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "matmul of an array with no axis: use multiply"}
;
LongString_0_sysvq0asl const strlit_0_I11479716909269908175_shahzjeb5 = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "matmul of the shapes "}
;
LongString_0_sysvq0asl const strlit_0_I7690397142481208035_shahzjeb5 = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " columns do not meet "}
;
seq_0_Iotb7mc_alg6wab0a rowStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_0){
  seq_0_Iotb7mc_alg6wab0a result_0;
  {
    {
      (*(&result_0)).len_0 = IL64(0);
      (*(&result_0)).data_0 = NIM_NIL;
      returnLabelX60Qh_2: ;}}
  NI64 X60Qx_0;
  {
    {
      X60Qx_0 = shape_0.len_0;
      returnLabelX60Qh_5: ;}}
  {
    {
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_8 = newSeq_1_Ifq0odo1X60Qbody_0_shahzjeb5(X60Qx_0);
      (*(&result_0)) = X60QxX60Qh_8;
      returnLabelX60Qh_9: ;}}
  NI64 step_1 = IL64(1);
  NI64 X60Qx_1;
  {
    {
      X60Qx_1 = shape_0.len_0;
      returnLabelX60Qh_12: ;}}
  NI64 k_0 = ((NI64)(X60Qx_1 - IL64(1)));
  if  (IL64(0) <= k_0) {
    while  (NIM_TRUE) {
      {
        {
          {
            if  ((!(k_0 < (*(&result_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= k_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*(&result_0)).data_0[k_0] = step_1;
                returnLabelX60Qh_20: ;}}
            returnLabelX60Qh_16: ;}}
        NI64* X60Qx_2;
        {
          {
            X60Qx_2 = (&(*(&shape_0)).data_0[k_0]);
            returnLabelX60Qh_24: ;}}
        if  (IL64(0) < (*X60Qx_2)) {
          {
            NI64* X60Qx_3;
            {
              {
                X60Qx_3 = (&(*(&shape_0)).data_0[k_0]);
                returnLabelX60Qh_28: ;}}
            step_1 = ((NI64)(step_1 * (*X60Qx_3)));}}
        ;
        k_0 = ((NI64)(k_0 - IL64(1)));}
      if (!(IL64(0) <= k_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_0;}
NB8 isContiguous_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_1, seq_0_Iotb7mc_alg6wab0a strides_0){
  NB8 result_2;
  result_2 = NIM_TRUE;
  NI64 X60Qx_4 = size_0_val65rcmq1(shape_1);
  if  (X60Qx_4 == IL64(0)) {
    {
      return result_2;}}
  ;
  NI64 step_2 = IL64(1);
  NI64 X60Qx_5;
  {
    {
      X60Qx_5 = shape_1.len_0;
      returnLabelX60Qh_31: ;}}
  NI64 k_1 = ((NI64)(X60Qx_5 - IL64(1)));
  if  (IL64(0) <= k_1) {
    while  (NIM_TRUE) {
      {
        {
          NI64* X60Qx_7;
          {
            {
              X60Qx_7 = (&(*(&shape_1)).data_0[k_1]);
              returnLabelX60Qh_35: ;}}
          if  ((*X60Qx_7) == IL64(1)) {
            {
              goto X60QL_6;}}
          ;
          {
            NI64* X60Qx_8;
            {
              {
                if  ((!(k_1 < (*(&strides_0)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_1))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_8 = (&(*(&(*(&strides_0)))).data_0[k_1]);
                    returnLabelX60Qh_43: ;}}
                returnLabelX60Qh_39: ;}}
            if  ((*X60Qx_8) == step_2) {
              {
                goto X60QL_6;}}
            ;}
          result_2 = NIM_FALSE;}
        X60QL_6: ;
        NI64* X60Qx_9;
        {
          {
            X60Qx_9 = (&(*(&shape_1)).data_0[k_1]);
            returnLabelX60Qh_47: ;}}
        step_2 = ((NI64)(step_2 * (*X60Qx_9)));
        k_1 = ((NI64)(k_1 - IL64(1)));}
      if (!(IL64(0) <= k_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_2;}
seq_0_Iotb7mc_alg6wab0a broadcast_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a a_0, seq_0_Iotb7mc_alg6wab0a b_0, NB8* ok_0){
  seq_0_Iotb7mc_alg6wab0a result_3;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_3));
  (*ok_0) = NIM_TRUE;
  NI64 X60Qx_10 = len_3_I12oavy1_alg6wab0a(a_0);
  NI64 X60Qx_11 = len_3_I12oavy1_alg6wab0a(b_0);
  NI64 n_1 = max_3_sysvq0asl(X60Qx_10, X60Qx_11);
  result_3 = newSeq_1_Ifq0odo1X60Qbody_0_shahzjeb5(n_1);
  NI64 k_2 = IL64(0);
  if  (k_2 < n_1) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_12;
        NI64 X60Qx_13 = len_3_I12oavy1_alg6wab0a(a_0);
        if  (k_2 < X60Qx_13) {
          {
            NI64 X60Qx_14 = len_3_I12oavy1_alg6wab0a(a_0);
            NI64* X60Qx_15 = getQ_8_Ii9b88k_ans73xenm((&a_0), ((NI64)(((NI64)(X60Qx_14 - IL64(1))) - k_2)));
            X60Qx_12 = (*X60Qx_15);}}
        else {
          {
            X60Qx_12 = IL64(1);}}
        ;
        NI64 la_0 = X60Qx_12;
        NI64 X60Qx_16;
        NI64 X60Qx_17 = len_3_I12oavy1_alg6wab0a(b_0);
        if  (k_2 < X60Qx_17) {
          {
            NI64 X60Qx_18 = len_3_I12oavy1_alg6wab0a(b_0);
            NI64* X60Qx_19 = getQ_8_Ii9b88k_ans73xenm((&b_0), ((NI64)(((NI64)(X60Qx_18 - IL64(1))) - k_2)));
            X60Qx_16 = (*X60Qx_19);}}
        else {
          {
            X60Qx_16 = IL64(1);}}
        ;
        NI64 lb_0 = X60Qx_16;
        if  (la_0 == lb_0) {
          goto XC2QXB4Qct_3;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(lb_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          putQ_8_Ijgx1q61_bufycwoyy1((&result_3), ((NI64)(((NI64)(n_1 - IL64(1))) - k_2)), la_0);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (la_0 == IL64(1)) {
            {
              putQ_8_Ijgx1q61_bufycwoyy1((&result_3), ((NI64)(((NI64)(n_1 - IL64(1))) - k_2)), lb_0);}}
          else {
            {
              (*ok_0) = NIM_FALSE;}}
          ;}
        XC2QXB4Qce_4: ;
        k_2 = ((NI64)(k_2 + IL64(1)));}
      if (!(k_2 < n_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 broadcastShapes_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a a_1, seq_0_Iotb7mc_alg6wab0a b_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_4;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_shahzjeb5((&result_4));
  result_4.fld_0 = IL64(0);
  NB8 ok_2 = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_0 = (&result_4.fld_1);
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_0));
  seq_0_Iotb7mc_alg6wab0a X60Qxc_0 = broadcast_0_shahzjeb5(a_1, b_1, (&ok_2));
  (*X60Qlhs_0) = X60Qxc_0;
  if  ((!ok_2)) {
    {
      string_0_sysvq0asl X60Qdc_1 = shapeText_0_val65rcmq1(a_1);
      string_0_sysvq0asl X60Qdc_2 = shapeText_0_val65rcmq1(b_1);
      NI64 X60Qx_20 = len_4_sysvq0asl(X60Qdc_1);
      NI64 X60Qx_21 = len_4_sysvq0asl(X60Qdc_2);
      string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_20 + X60Qx_21)) + IL64(104))));
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 7018986602234410238ull, .more_0 = (&strlit_0_I10342528795848174154_shahzjeb5)}
      );
      add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 8390045716401365246ull, .more_0 = (&strlit_0_I12253607334751369706_shahzjeb5)}
      );
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 8439856088499186942ull, .more_0 = (&strlit_0_I4396052491803815581_shahzjeb5)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_3);
      if  (X60QcanRaise_0) {
        result_4.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_3);
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        exc_0_sysvq0asl = X60QexitExc_0;
        return result_4;}
      ;
      nimStrDestroy(X60Qdc_3);
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}}
  ;
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 broadcastShapes_1_shahzjeb5(openArray_0_Iley2vg1_bufycwoyy1 shapes_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_5;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_50 = (&(*(&result_5)).fld_1);
        {
          (*sX60Qh_50).len_0 = IL64(0);
          (*sX60Qh_50).data_0 = NIM_NIL;
          returnLabelX60Qh_51: ;}}
      returnLabelX60Qh_49: ;}}
  result_5.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_1 = (&result_5.fld_1);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_52 = (*X60Qlhs_1);
    {
      if  ((!(sX60Qh_52.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_53 = IL64(0);
          XC2QXB4QlxX60Qh_54: ;
          NB8 fencedX60Qh_55;
          {
            {
              fencedX60Qh_55 = NIM_FALSE;
              returnLabelX60Qh_58: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_52.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_55);}}
      ;
      returnLabelX60Qh_56: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qxc_1;
  {
    {
      X60Qxc_1 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_64: ;}}
  (*X60Qlhs_1) = X60Qxc_1;
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = shapes_0.len_0;
        returnLabelX60Qh_74: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          seq_0_Iotb7mc_alg6wab0a* X60Qii_2;
          {
            {
              X60Qii_2 = (&shapes_0.a_0[X60Qii_0]);
              returnLabelX60Qh_78: ;}}
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60QcanRaise_0 = broadcastShapes_0_shahzjeb5(result_5.fld_1, (*X60Qii_2));
            if  (X60QcanRaise_0.fld_0) {
              result_5.fld_0 = X60QcanRaise_0.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_81 = X60QcanRaise_0.fld_1;
                    {
                      if  ((!(sX60Qh_81.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_82 = IL64(0);
                          XC2QXB4QlxX60Qh_83: ;
                          NB8 fencedX60Qh_84;
                          {
                            {
                              fencedX60Qh_84 = NIM_FALSE;
                              returnLabelX60Qh_87: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_81.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_84);}}
                      ;
                      returnLabelX60Qh_85: ;}}
                  returnLabelX60Qh_80: ;}}
              exc_0_sysvq0asl = X60QexitExc_1;
              return result_5;}
            ;
            seq_0_Iotb7mc_alg6wab0a* X60Qlhs_2 = (&result_5.fld_1);
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_88 = (*X60Qlhs_2);
              {
                if  ((!(sX60Qh_88.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_89 = IL64(0);
                    XC2QXB4QlxX60Qh_90: ;
                    NB8 fencedX60Qh_91;
                    {
                      {
                        fencedX60Qh_91 = NIM_FALSE;
                        returnLabelX60Qh_94: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_88.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_91);}}
                ;
                returnLabelX60Qh_92: ;}}
            (*X60Qlhs_2) = X60QcanRaise_0.fld_1;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_95 = (&X60QcanRaise_0.fld_1);
              {
                (*sX60Qh_95).len_0 = IL64(0);
                (*sX60Qh_95).data_0 = NIM_NIL;
                returnLabelX60Qh_96: ;}}
            {
              {
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_99 = X60QcanRaise_0.fld_1;
                  {
                    if  ((!(sX60Qh_99.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_100 = IL64(0);
                        XC2QXB4QlxX60Qh_101: ;
                        NB8 fencedX60Qh_102;
                        {
                          {
                            fencedX60Qh_102 = NIM_FALSE;
                            returnLabelX60Qh_105: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_99.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_102);}}
                    ;
                    returnLabelX60Qh_103: ;}}
                returnLabelX60Qh_98: ;}}}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = shapes_0.len_0;
            returnLabelX60Qh_108: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  return result_5;}
seq_0_Iotb7mc_alg6wab0a broadcastStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_2, seq_0_Iotb7mc_alg6wab0a strides_1, seq_0_Iotb7mc_alg6wab0a to_0, NB8* ok_1){
  seq_0_Iotb7mc_alg6wab0a result_6;
  {
    {
      (*(&result_6)).len_0 = IL64(0);
      (*(&result_6)).data_0 = NIM_NIL;
      returnLabelX60Qh_110: ;}}
  NI64 X60Qx_22;
  {
    {
      X60Qx_22 = shape_2.len_0;
      returnLabelX60Qh_113: ;}}
  NI64 X60Qx_23;
  {
    {
      X60Qx_23 = to_0.len_0;
      returnLabelX60Qh_116: ;}}
  (*ok_1) = (X60Qx_22 <= X60Qx_23);
  NI64 X60Qx_24;
  {
    {
      X60Qx_24 = to_0.len_0;
      returnLabelX60Qh_119: ;}}
  result_6 = newSeq_1_Ifq0odo1X60Qbody_0_shahzjeb5(X60Qx_24);
  if  ((!(*ok_1))) {
    {
      return result_6;}}
  ;
  NI64 X60Qx_25;
  {
    {
      X60Qx_25 = to_0.len_0;
      returnLabelX60Qh_122: ;}}
  NI64 X60Qx_26;
  {
    {
      X60Qx_26 = shape_2.len_0;
      returnLabelX60Qh_125: ;}}
  NI64 extra_0 = ((NI64)(X60Qx_25 - X60Qx_26));
  NI64 k_3 = IL64(0);
  NI64 X60Qx_27;
  {
    {
      X60Qx_27 = shape_2.len_0;
      returnLabelX60Qh_128: ;}}
  if  (k_3 < X60Qx_27) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_28;
        {
          {
            X60Qx_28 = (&(*(&shape_2)).data_0[k_3]);
            returnLabelX60Qh_132: ;}}
        NI64* X60Qx_29;
        {
          NI64 iX60Qh_134 = ((NI64)(k_3 + extra_0));
          {
            if  ((!(iX60Qh_134 < (*(&to_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= iX60Qh_134))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_29 = (&(*(&(*(&to_0)))).data_0[iX60Qh_134]);
                returnLabelX60Qh_140: ;}}
            returnLabelX60Qh_136: ;}}
        if  ((*X60Qx_28) == (*X60Qx_29)) {
          {
            NI64* X60Qx_30;
            {
              {
                if  ((!(k_3 < (*(&strides_1)).len_0))) {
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
                    X60Qx_30 = (&(*(&(*(&strides_1)))).data_0[k_3]);
                    returnLabelX60Qh_148: ;}}
                returnLabelX60Qh_144: ;}}
            {
              NI64 iX60Qh_150 = ((NI64)(k_3 + extra_0));
              NI64 elemX60Qh_151 = (*X60Qx_30);
              {
                if  ((!(iX60Qh_150 < (*(&result_6)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_150))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*(&result_6)).data_0[iX60Qh_150] = elemX60Qh_151;
                    returnLabelX60Qh_156: ;}}
                returnLabelX60Qh_152: ;}}}}
        else {
          {
            NI64* X60Qx_31;
            {
              {
                X60Qx_31 = (&(*(&shape_2)).data_0[k_3]);
                returnLabelX60Qh_160: ;}}
            if  ((*X60Qx_31) == IL64(1)) {
              {
                {
                  NI64 iX60Qh_162 = ((NI64)(k_3 + extra_0));
                  {
                    if  ((!(iX60Qh_162 < (*(&result_6)).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                      );}
                    ;
                    if  ((!(IL64(0) <= iX60Qh_162))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                      );}
                    ;
                    {
                      {
                        (*(&result_6)).data_0[iX60Qh_162] = IL64(0);
                        returnLabelX60Qh_168: ;}}
                    returnLabelX60Qh_164: ;}}}}
            else {
              {
                (*ok_1) = NIM_FALSE;}}
            ;}}
        ;
        k_3 = ((NI64)(k_3 + IL64(1)));}
      {
        {
          X60Qx_27 = shape_2.len_0;
          returnLabelX60Qh_171: ;}}
      if (!(k_3 < X60Qx_27)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 axisIndex_0_shahzjeb5(NI64 axis_0, NI64 ndim_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_7;
  result_7.fld_0 = IL64(0);
  result_7.fld_1 = axis_0;
  if  (axis_0 < IL64(0)) {
    {
      result_7.fld_1 = ((NI64)(axis_0 + ndim_0));}}
  ;
  if  (result_7.fld_1 < IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(ndim_0 <= result_7.fld_1))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qdc_4 = dollarQ_6_Iubkifn_braz3ue8c(axis_0);
    string_0_sysvq0asl X60Qdc_5 = dollarQ_6_Iubkifn_braz3ue8c(ndim_0);
    NI64 X60Qx_32 = len_4_sysvq0asl(X60Qdc_4);
    NI64 X60Qx_33 = len_4_sysvq0asl(X60Qdc_5);
    string_0_sysvq0asl X60Qdc_6 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_32 + X60Qx_33)) + IL64(28))));
    add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
      .bytes_0 = 35680062824709ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_6), X60Qdc_4);
    add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
      .bytes_0 = 2336912048437272830ull, .more_0 = (&strlit_0_I1606281226894052416_funtz6gny)}
    );
    add_2_sysvq0asl((&X60Qdc_6), X60Qdc_5);
    add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
      .bytes_0 = 126879648522245ull, .more_0 = NIM_NIL}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_6);
    if  (X60QcanRaise_0) {
      result_7.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_6);
      nimStrDestroy(X60Qdc_5);
      nimStrDestroy(X60Qdc_4);
      exc_0_sysvq0asl = X60QexitExc_2;
      return result_7;}
    ;
    nimStrDestroy(X60Qdc_6);
    nimStrDestroy(X60Qdc_5);
    nimStrDestroy(X60Qdc_4);}
  XC2QXB4Qce_2: ;
  return result_7;}
ErrorCode_0_sysvq0asl sliceRange_0_shahzjeb5(NI64 n_0, NI64 start_0, NI64 stop_0, NI64 step_0, NI64* first_0, NI64* count_0){
  if  (step_0 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 7305798935033963006ull, .more_0 = (&strlit_0_I11698479332041636990_shahzjeb5)}
      );
      if  (X60QcanRaise_0) {
        return X60QcanRaise_0;}
      ;}}
  ;
  NI64 s_5 = step_0;
  if  (step_0 == ((NI64)(IL64(-9223372036854775807) - IL64(1)))) {
    {
      s_5 = IL64(1);}}
  ;
  NI64 a_4 = start_0;
  NI64 b_3 = stop_0;
  if  (IL64(0) < s_5) {
    {
      if  (a_4 == ((NI64)(IL64(-9223372036854775807) - IL64(1)))) {
        {
          a_4 = IL64(0);}}
      else {
        {
          if  (a_4 < IL64(0)) {
            {
              a_4 = max_3_sysvq0asl(((NI64)(a_4 + n_0)), IL64(0));}}
          else {
            {
              a_4 = min_3_sysvq0asl(a_4, n_0);}}
          ;}}
      ;
      if  (b_3 == ((NI64)(IL64(-9223372036854775807) - IL64(1)))) {
        {
          b_3 = n_0;}}
      else {
        {
          if  (b_3 < IL64(0)) {
            {
              b_3 = max_3_sysvq0asl(((NI64)(b_3 + n_0)), IL64(0));}}
          else {
            {
              b_3 = min_3_sysvq0asl(b_3, n_0);}}
          ;}}
      ;}}
  else {
    {
      if  (a_4 == ((NI64)(IL64(-9223372036854775807) - IL64(1)))) {
        {
          a_4 = ((NI64)(n_0 - IL64(1)));}}
      else {
        {
          if  (a_4 < IL64(0)) {
            {
              a_4 = max_3_sysvq0asl(((NI64)(a_4 + n_0)), IL64(-1));}}
          else {
            {
              a_4 = min_3_sysvq0asl(a_4, ((NI64)(n_0 - IL64(1))));}}
          ;}}
      ;
      if  (b_3 == ((NI64)(IL64(-9223372036854775807) - IL64(1)))) {
        {
          b_3 = IL64(-1);}}
      else {
        {
          if  (b_3 < IL64(0)) {
            {
              b_3 = max_3_sysvq0asl(((NI64)(b_3 + n_0)), IL64(-1));}}
          else {
            {
              b_3 = min_3_sysvq0asl(b_3, ((NI64)(n_0 - IL64(1))));}}
          ;}}
      ;}}
  ;
  (*count_0) = IL64(0);
  if  ((!(IL64(0) < s_5))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(a_4 < b_3))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    (*count_0) = ((NI64)_Qlengc_sdiv64(((NI64)(((NI64)(((NI64)(b_3 - a_4)) + s_5)) - IL64(1))), s_5));}
  XC2QXB4Qce_2: ;
  if  ((!(s_5 < IL64(0)))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qcz_6: ;
  if  ((!(b_3 < a_4))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qct_4: ;
  {
    NI64 X60Qxc_2 = nimCheckDiv(((NI64)((NI64)- s_5)));
    (*count_0) = ((NI64)_Qlengc_sdiv64(((NI64)(((NI64)(((NI64)(a_4 - b_3)) - s_5)) - IL64(1))), ((NI64)X60Qxc_2)));}
  XC2QXB4Qce_5: ;
  (*first_0) = a_4;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 reshapeTarget_0_shahzjeb5(NI64 size_0, seq_0_Iotb7mc_alg6wab0a shape_3){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_8;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_174 = (&(*(&result_8)).fld_1);
        {
          (*sX60Qh_174).len_0 = IL64(0);
          (*sX60Qh_174).data_0 = NIM_NIL;
          returnLabelX60Qh_175: ;}}
      returnLabelX60Qh_173: ;}}
  result_8.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_3 = (&result_8.fld_1);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_176 = (*X60Qlhs_3);
    {
      if  ((!(sX60Qh_176.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_177 = IL64(0);
          XC2QXB4QlxX60Qh_178: ;
          NB8 fencedX60Qh_179;
          {
            {
              fencedX60Qh_179 = NIM_FALSE;
              returnLabelX60Qh_182: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_176.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_179);}}
      ;
      returnLabelX60Qh_180: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qxc_3;
  {
    {
      NI64 X60QxX60Qh_185;
      {
        {
          X60QxX60Qh_185 = shape_3.len_0;
          returnLabelX60Qh_191: ;}}
      {
        {
          if  (X60QxX60Qh_185 == IL64(0)) {
            X60Qxc_3 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_185, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_194;
            {
              {
                NI64 X60QconstRefTempX60Qh_200;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_185, sizeof(NI64), &X60QconstRefTempX60Qh_200);
                memSizeX60Qh_194 = X60QconstRefTempX60Qh_200;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_202;}
                ;
                XC2QXB4QczX60Qh_201: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_185))) {
                  goto XC2QXB4QceX60Qh_203;}
                ;
                XC2QXB4QctX60Qh_202: ;
                {
                  memSizeX60Qh_194 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_203: ;
                returnLabelX60Qh_204: ;}}
            void* X60QxX60Qh_195 = alloc_1_sysvq0asl(memSizeX60Qh_194);
            X60Qxc_3 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_185, .data_0 = ((NI64*)X60QxX60Qh_195)}
            ;
            if  ((!(X60Qxc_3.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_196 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_3.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_194);}
            ;}
          ;
          returnLabelX60Qh_197: ;}}
      NI64 iX60Qh_186 = IL64(0);
      if  (iX60Qh_186 < X60Qxc_3.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_3.data_0[iX60Qh_186] = shape_3.data_0[iX60Qh_186];
          iX60Qh_186 = ((NI64)(iX60Qh_186 + IL64(1)));
          if (!(iX60Qh_186 < X60Qxc_3.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_187: ;
      returnLabelX60Qh_188: ;}}
  (*X60Qlhs_3) = X60Qxc_3;
  NI64 unknown_0 = IL64(-1);
  NI64 known_0 = IL64(1);
  NI64 k_4 = IL64(0);
  NI64 X60Qx_34;
  {
    {
      X60Qx_34 = shape_3.len_0;
      returnLabelX60Qh_207: ;}}
  if  (k_4 < X60Qx_34) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_35;
        {
          {
            X60Qx_35 = (&(*(&shape_3)).data_0[k_4]);
            returnLabelX60Qh_211: ;}}
        if  ((*X60Qx_35) == IL64(-1)) {
          {
            if  (IL64(0) <= unknown_0) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
                  .bytes_0 = 7018986898800534014ull, .more_0 = (&strlit_0_I16538555316757959360_shahzjeb5)}
                );
                if  (X60QcanRaise_0) {
                  result_8.fld_0 = X60QcanRaise_0;
                  return result_8;}
                ;}}
            ;
            unknown_0 = k_4;}}
        else {
          {
            NI64* X60Qx_36;
            {
              {
                X60Qx_36 = (&(*(&shape_3)).data_0[k_4]);
                returnLabelX60Qh_215: ;}}
            if  ((*X60Qx_36) < IL64(0)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1((string_0_sysvq0asl){
                  .bytes_0 = 7018986898800534014ull, .more_0 = (&strlit_0_I5213690060238044833_shahzjeb5)}
                );
                if  (X60QcanRaise_1) {
                  result_8.fld_0 = X60QcanRaise_1;
                  return result_8;}
                ;}}
            else {
              {
                NI64* X60Qx_37;
                {
                  {
                    X60Qx_37 = (&(*(&shape_3)).data_0[k_4]);
                    returnLabelX60Qh_219: ;}}
                known_0 = ((NI64)(known_0 * (*X60Qx_37)));}}
            ;}}
        ;
        k_4 = ((NI64)(k_4 + IL64(1)));}
      {
        {
          X60Qx_34 = shape_3.len_0;
          returnLabelX60Qh_222: ;}}
      if (!(k_4 < X60Qx_34)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (IL64(0) <= unknown_0) {
    {
      if  (known_0 == IL64(0)) {
        goto XC2QXB4Qct_3;}
      ;
      XC2QXB4Qcz_5: ;
      if  (((NI64)_Qlengc_smod64(size_0, known_0)) == IL64(0)) {
        goto XC2QXB4Qce_4;}
      ;
      XC2QXB4Qct_3: ;
      {
        string_0_sysvq0asl X60Qdc_7;
        {
          {
            nimStrWasMoved((&X60Qdc_7));
            X60Qdc_7 = (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            ;
            addInt_0_sysvq0asl((&X60Qdc_7), size_0);
            returnLabelX60Qh_225: ;}}
        string_0_sysvq0asl X60Qdc_8 = shapeText_0_val65rcmq1(shape_3);
        NI64 X60Qx_38 = len_4_sysvq0asl(X60Qdc_7);
        NI64 X60Qx_39 = len_4_sysvq0asl(X60Qdc_8);
        string_0_sysvq0asl X60Qdc_9 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_38 + X60Qx_39)) + IL64(27))));
        add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
          .bytes_0 = 2338616626601092094ull, .more_0 = (&strlit_0_I12195646399930008020_shahzjeb5)}
        );
        add_2_sysvq0asl((&X60Qdc_9), X60Qdc_7);
        add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
          .bytes_0 = 2338332914047590654ull, .more_0 = (&strlit_0_I2261323142777132443_shahzjeb5)}
        );
        add_2_sysvq0asl((&X60Qdc_9), X60Qdc_8);
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_9);
        if  (X60QcanRaise_2) {
          result_8.fld_0 = X60QcanRaise_2;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qdc_9);
          nimStrDestroy(X60Qdc_8);
          nimStrDestroy(X60Qdc_7);
          exc_0_sysvq0asl = X60QexitExc_3;
          return result_8;}
        ;
        nimStrDestroy(X60Qdc_9);
        nimStrDestroy(X60Qdc_8);
        nimStrDestroy(X60Qdc_7);}
      XC2QXB4Qce_4: ;
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_226 = (&result_8.fld_1);
        NI64 elemX60Qh_228 = ((NI64)_Qlengc_sdiv64(size_0, known_0));
        {
          if  ((!(unknown_0 < (*sX60Qh_226).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
            );}
          ;
          if  ((!(IL64(0) <= unknown_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
            );}
          ;
          {
            {
              (*sX60Qh_226).data_0[unknown_0] = elemX60Qh_228;
              returnLabelX60Qh_233: ;}}
          returnLabelX60Qh_229: ;}}}}
  else {
    {
      if  ((!(known_0 == size_0))) {
        {
          string_0_sysvq0asl X60Qdc_10;
          {
            {
              nimStrWasMoved((&X60Qdc_10));
              X60Qdc_10 = (string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              ;
              addInt_0_sysvq0asl((&X60Qdc_10), size_0);
              returnLabelX60Qh_236: ;}}
          string_0_sysvq0asl X60Qdc_11 = shapeText_0_val65rcmq1(shape_3);
          NI64 X60Qx_40 = len_4_sysvq0asl(X60Qdc_10);
          NI64 X60Qx_41 = len_4_sysvq0asl(X60Qdc_11);
          string_0_sysvq0asl X60Qdc_12 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_40 + X60Qx_41)) + IL64(27))));
          add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
            .bytes_0 = 2338616626601092094ull, .more_0 = (&strlit_0_I12195646399930008020_shahzjeb5)}
          );
          add_2_sysvq0asl((&X60Qdc_12), X60Qdc_10);
          add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
            .bytes_0 = 2338332914047590654ull, .more_0 = (&strlit_0_I2261323142777132443_shahzjeb5)}
          );
          add_2_sysvq0asl((&X60Qdc_12), X60Qdc_11);
          ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1(X60Qdc_12);
          if  (X60QcanRaise_3) {
            result_8.fld_0 = X60QcanRaise_3;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_12);
            nimStrDestroy(X60Qdc_11);
            nimStrDestroy(X60Qdc_10);
            exc_0_sysvq0asl = X60QexitExc_4;
            return result_8;}
          ;
          nimStrDestroy(X60Qdc_12);
          nimStrDestroy(X60Qdc_11);
          nimStrDestroy(X60Qdc_10);}}
      ;}}
  ;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 axesOf_0_shahzjeb5(openArray_0_Ij9i6zj_alg6wab0a axes_0, NI64 ndim_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 result_9;
  {
    {
      {
        seq_0_Iflf8jf1_con0ljxz8* sX60Qh_239 = (&(*(&result_9)).fld_1);
        {
          (*sX60Qh_239).len_0 = IL64(0);
          (*sX60Qh_239).data_0 = NIM_NIL;
          returnLabelX60Qh_240: ;}}
      returnLabelX60Qh_238: ;}}
  result_9.fld_0 = IL64(0);
  seq_0_Iflf8jf1_con0ljxz8* X60Qlhs_4 = (&result_9.fld_1);
  {
    seq_0_Iflf8jf1_con0ljxz8 sX60Qh_241 = (*X60Qlhs_4);
    {
      if  ((!(sX60Qh_241.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_242 = IL64(0);
          XC2QXB4QlxX60Qh_243: ;
          NB8 fencedX60Qh_244;
          {
            {
              fencedX60Qh_244 = NIM_FALSE;
              returnLabelX60Qh_247: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_241.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_244);}}
      ;
      returnLabelX60Qh_245: ;}}
  seq_0_Iflf8jf1_con0ljxz8 X60Qxc_4;
  {
    {
      if  ((!(IL64(0) <= ndim_1))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I10512468462690947708_bufycwoyy1)}
        );}
      ;
      {
        {
          if  (ndim_1 == IL64(0)) {
            X60Qxc_4 = (seq_0_Iflf8jf1_con0ljxz8){
              .len_0 = ndim_1, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_253;
            {
              {
                NI64 X60QconstRefTempX60Qh_260;
                LENGC_OVF_ = __builtin_mul_overflow(ndim_1, sizeof(NB8), &X60QconstRefTempX60Qh_260);
                memSizeX60Qh_253 = X60QconstRefTempX60Qh_260;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_262;}
                ;
                XC2QXB4QczX60Qh_261: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < ndim_1))) {
                  goto XC2QXB4QceX60Qh_263;}
                ;
                XC2QXB4QctX60Qh_262: ;
                {
                  memSizeX60Qh_253 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_263: ;
                returnLabelX60Qh_264: ;}}
            void* X60QxX60Qh_254 = alloc_1_sysvq0asl(memSizeX60Qh_253);
            X60Qxc_4 = (seq_0_Iflf8jf1_con0ljxz8){
              .len_0 = ndim_1, .data_0 = ((NB8*)X60QxX60Qh_254)}
            ;
            if  ((!(X60Qxc_4.data_0 == NIM_NIL))) {
              NI64 iX60Qh_255 = IL64(0);
              if  (iX60Qh_255 < ndim_1) {
                while  (NIM_TRUE) {
                  X60Qxc_4.data_0[iX60Qh_255] = NIM_FALSE;
                  iX60Qh_255 = ((NI64)(iX60Qh_255 + IL64(1)));
                  if (!(iX60Qh_255 < ndim_1)) break;}}
              ;
              XC2QXB4QlxX60Qh_256: ;}
            else {
              X60Qxc_4.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_253);}
            ;}
          ;
          returnLabelX60Qh_257: ;}}
      returnLabelX60Qh_250: ;}}
  (*X60Qlhs_4) = X60Qxc_4;
  {
    NI64 X60Qii_4 = IL64(0);
    NI64 X60Qii_5;
    {
      {
        X60Qii_5 = axes_0.len_0;
        returnLabelX60Qh_267: ;}}
    if  (X60Qii_4 < X60Qii_5) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_6;
          {
            {
              X60Qii_6 = (&axes_0.a_0[X60Qii_4]);
              returnLabelX60Qh_271: ;}}
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_8 = axisIndex_0_shahzjeb5((*X60Qii_6), ndim_1);
            if  (X60Qii_8.fld_0) {
              result_9.fld_0 = X60Qii_8.fld_0;
              return result_9;}
            ;
            NB8* X60Qii_9;
            {
              seq_0_Iflf8jf1_con0ljxz8* sX60Qh_272 = (&result_9.fld_1);
              NI64 iX60Qh_273 = X60Qii_8.fld_1;
              {
                if  ((!(iX60Qh_273 < (*sX60Qh_272).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_273))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qii_9 = (&(*(&(*sX60Qh_272))).data_0[iX60Qh_273]);
                    returnLabelX60Qh_279: ;}}
                returnLabelX60Qh_275: ;}}
            if  ((*X60Qii_9)) {
              {
                string_0_sysvq0asl X60Qii_10;
                {
                  NI64 xX60Qh_280 = (*X60Qii_6);
                  {
                    nimStrWasMoved((&X60Qii_10));
                    X60Qii_10 = (string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    ;
                    addInt_0_sysvq0asl((&X60Qii_10), xX60Qh_280);
                    returnLabelX60Qh_282: ;}}
                NI64 X60Qii_11 = len_4_sysvq0asl(X60Qii_10);
                string_0_sysvq0asl X60Qii_12 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qii_11 + IL64(20))));
                add_2_sysvq0asl((&X60Qii_12), (string_0_sysvq0asl){
                  .bytes_0 = 35680062824709ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_12), X60Qii_10);
                add_2_sysvq0asl((&X60Qii_12), (string_0_sysvq0asl){
                  .bytes_0 = 7881701908529357054ull, .more_0 = (&strlit_0_I9476016889186736342_shahzjeb5)}
                );
                ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qii_12);
                if  (X60QcanRaise_0) {
                  result_9.fld_0 = X60QcanRaise_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  nimStrDestroy(X60Qii_12);
                  nimStrDestroy(X60Qii_10);
                  exc_0_sysvq0asl = X60QexitExc_5;
                  return result_9;}
                ;
                nimStrDestroy(X60Qii_12);
                nimStrDestroy(X60Qii_10);}}
            ;
            {
              seq_0_Iflf8jf1_con0ljxz8* sX60Qh_283 = (&result_9.fld_1);
              NI64 iX60Qh_284 = X60Qii_8.fld_1;
              {
                if  ((!(iX60Qh_284 < (*sX60Qh_283).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_284))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*sX60Qh_283).data_0[iX60Qh_284] = NIM_TRUE;
                    returnLabelX60Qh_290: ;}}
                returnLabelX60Qh_286: ;}}}
          X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
        {
          {
            X60Qii_5 = axes_0.len_0;
            returnLabelX60Qh_293: ;}}
        if (!(X60Qii_4 < X60Qii_5)) break;}}
    ;
    X60Qii_7: ;}
  XC2QXB4Qlx_1: ;
  return result_9;}
seq_0_Iotb7mc_alg6wab0a reducedShape_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_4, seq_0_Iflf8jf1_con0ljxz8 reduced_0, NB8 keepdims_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_10;
  {
    {
      (*(&result_10)).len_0 = IL64(0);
      (*(&result_10)).data_0 = NIM_NIL;
      returnLabelX60Qh_295: ;}}
  {
    {
      result_10 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_301: ;}}
  NI64 k_6 = IL64(0);
  NI64 X60Qx_44;
  {
    {
      X60Qx_44 = shape_4.len_0;
      returnLabelX60Qh_311: ;}}
  if  (k_6 < X60Qx_44) {
    while  (NIM_TRUE) {
      {
        NB8* X60Qx_45;
        {
          {
            if  ((!(k_6 < (*(&reduced_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= k_6))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_45 = (&(*(&(*(&reduced_0)))).data_0[k_6]);
                returnLabelX60Qh_319: ;}}
            returnLabelX60Qh_315: ;}}
        if  ((!(*X60Qx_45))) {
          {
            NI64* X60Qx_46;
            {
              {
                X60Qx_46 = (&(*(&shape_4)).data_0[k_6]);
                returnLabelX60Qh_323: ;}}
            {
              NI64 elemX60Qh_325 = (*X60Qx_46);
              {
                NB8 fencedX60Qh_326;
                {
                  {
                    fencedX60Qh_326 = NIM_FALSE;
                    returnLabelX60Qh_335: ;}}
                NI64 LX60Qh_327 = (*(&result_10)).len_0;
                {
                  NI64 X60QxX60Qh_328;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_336 = (*(&result_10));
                    {
                      if  ((!(sX60Qh_336.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_339 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_336.data_0)));
                          X60QxX60Qh_328 = X60QxX60Qh_339;}}
                      else {
                        {
                          X60QxX60Qh_328 = IL64(0);}}
                      ;
                      returnLabelX60Qh_340: ;}}
                  if  ((!(X60QxX60Qh_328 < ((NI64)(((NI64)(LX60Qh_327 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_330;}
                  ;
                  {
                    NB8 X60QxX60Qh_329;
                    {
                      {
                        NI64 X60QxX60Qh_344;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_351 = (*(&result_10));
                          {
                            if  ((!(sX60Qh_351.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_354 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_351.data_0)));
                                X60QxX60Qh_344 = X60QxX60Qh_354;}}
                            else {
                              {
                                X60QxX60Qh_344 = IL64(0);}}
                            ;
                            returnLabelX60Qh_355: ;}}
                        NI64 oldCapX60Qh_345 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_344, sizeof(NI64)));
                        NI64 newCapX60Qh_346 = recalcCap_0_sysvq0asl(oldCapX60Qh_345, IL64(1));
                        NI64 memSizeX60Qh_347;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_358;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_346, sizeof(NI64), &X60QconstRefTempX60Qh_358);
                            memSizeX60Qh_347 = X60QconstRefTempX60Qh_358;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_360;}
                            ;
                            XC2QXB4QczX60Qh_359: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_346))) {
                              goto XC2QXB4QceX60Qh_361;}
                            ;
                            XC2QXB4QctX60Qh_360: ;
                            {
                              memSizeX60Qh_347 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_361: ;
                            returnLabelX60Qh_362: ;}}
                        void* X60QxX60Qh_348 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_10)).data_0)), memSizeX60Qh_347);
                        NI64* pX60Qh_349 = ((NI64*)X60QxX60Qh_348);
                        if  (pX60Qh_349 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_347);
                          X60QxX60Qh_329 = NIM_FALSE;}
                        else {
                          (*(&result_10)).data_0 = pX60Qh_349;
                          X60QxX60Qh_329 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_350: ;}}
                    if  (X60QxX60Qh_329) {
                      goto X60QLX60Qh_330;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_326);}
                goto X60QLX60Qh_332;
                X60QLX60Qh_330: ;
                {
                  (*(&result_10)).data_0[LX60Qh_327] = elemX60Qh_325;
                  NI64* X60QdesugarX60Qh_331 = (&(*(&result_10)).len_0);
                  (*X60QdesugarX60Qh_331) = ((NI64)((*X60QdesugarX60Qh_331) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_326);}
                X60QLX60Qh_332: ;
                returnLabelX60Qh_333: ;}}}}
        else {
          {
            if  (keepdims_0) {
              {
                {
                  {
                    NB8 fencedX60Qh_365;
                    {
                      {
                        fencedX60Qh_365 = NIM_FALSE;
                        returnLabelX60Qh_374: ;}}
                    NI64 LX60Qh_366 = (*(&result_10)).len_0;
                    {
                      NI64 X60QxX60Qh_367;
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_375 = (*(&result_10));
                        {
                          if  ((!(sX60Qh_375.data_0 == NIM_NIL))) {
                            {
                              NI64 X60QxX60Qh_378 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_375.data_0)));
                              X60QxX60Qh_367 = X60QxX60Qh_378;}}
                          else {
                            {
                              X60QxX60Qh_367 = IL64(0);}}
                          ;
                          returnLabelX60Qh_379: ;}}
                      if  ((!(X60QxX60Qh_367 < ((NI64)(((NI64)(LX60Qh_366 * sizeof(NI64))) + sizeof(NI64)))))) {
                        goto X60QLX60Qh_369;}
                      ;
                      {
                        NB8 X60QxX60Qh_368;
                        {
                          {
                            NI64 X60QxX60Qh_383 = capInBytes_0_Ilkynur1_alg6wab0a((*(&result_10)));
                            NI64 oldCapX60Qh_384 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_383, sizeof(NI64)));
                            NI64 newCapX60Qh_385 = recalcCap_0_sysvq0asl(oldCapX60Qh_384, IL64(1));
                            NI64 memSizeX60Qh_386 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(newCapX60Qh_385);
                            void* X60QxX60Qh_387 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_10)).data_0)), memSizeX60Qh_386);
                            NI64* pX60Qh_388 = ((NI64*)X60QxX60Qh_387);
                            if  (pX60Qh_388 == NIM_NIL) {
                              oomHandler_0_sysvq0asl(memSizeX60Qh_386);
                              X60QxX60Qh_368 = NIM_FALSE;}
                            else {
                              (*(&result_10)).data_0 = pX60Qh_388;
                              X60QxX60Qh_368 = NIM_TRUE;}
                            ;
                            returnLabelX60Qh_389: ;}}
                        if  (X60QxX60Qh_368) {
                          goto X60QLX60Qh_369;}
                        ;}
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_365);}
                    goto X60QLX60Qh_371;
                    X60QLX60Qh_369: ;
                    {
                      (*(&result_10)).data_0[LX60Qh_366] = IL64(1);
                      NI64* X60QdesugarX60Qh_370 = (&(*(&result_10)).len_0);
                      (*X60QdesugarX60Qh_370) = ((NI64)((*X60QdesugarX60Qh_370) + IL64(1)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_365);}
                    X60QLX60Qh_371: ;
                    returnLabelX60Qh_372: ;}}}}
            ;}}
        ;
        k_6 = ((NI64)(k_6 + IL64(1)));}
      {
        {
          X60Qx_44 = shape_4.len_0;
          returnLabelX60Qh_392: ;}}
      if (!(k_6 < X60Qx_44)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 concatShape_0_shahzjeb5(seq_0_Iysn62v1_con0ljxz8 shapes_1, NI64 axis_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_11;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_395 = (&(*(&result_11)).fld_1);
        {
          (*sX60Qh_395).len_0 = IL64(0);
          (*sX60Qh_395).data_0 = NIM_NIL;
          returnLabelX60Qh_396: ;}}
      returnLabelX60Qh_394: ;}}
  result_11.fld_0 = IL64(0);
  NI64 X60Qx_47;
  {
    {
      X60Qx_47 = shapes_1.len_0;
      returnLabelX60Qh_399: ;}}
  if  (X60Qx_47 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 2338601186194580478ull, .more_0 = (&strlit_0_I17883574211965450980_bachjlq201)}
      );
      if  (X60QcanRaise_0) {
        result_11.fld_0 = X60QcanRaise_0;
        return result_11;}
      ;}}
  ;
  seq_0_Iotb7mc_alg6wab0a* X60Qx_48;
  {
    {
      X60Qx_48 = (&(*(&shapes_1)).data_0[IL64(0)]);
      returnLabelX60Qh_403: ;}}
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_5 = (&result_11.fld_1);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_404 = (*X60Qlhs_5);
    {
      if  ((!(sX60Qh_404.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_405 = IL64(0);
          XC2QXB4QlxX60Qh_406: ;
          NB8 fencedX60Qh_407;
          {
            {
              fencedX60Qh_407 = NIM_FALSE;
              returnLabelX60Qh_410: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_404.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_407);}}
      ;
      returnLabelX60Qh_408: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qxc_5;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_411 = (*X60Qx_48);
    {
      NI64 X60QxX60Qh_413;
      {
        {
          X60QxX60Qh_413 = aX60Qh_411.len_0;
          returnLabelX60Qh_419: ;}}
      {
        {
          if  (X60QxX60Qh_413 == IL64(0)) {
            X60Qxc_5 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_413, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_422;
            {
              {
                NI64 X60QconstRefTempX60Qh_428;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_413, sizeof(NI64), &X60QconstRefTempX60Qh_428);
                memSizeX60Qh_422 = X60QconstRefTempX60Qh_428;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_430;}
                ;
                XC2QXB4QczX60Qh_429: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_413))) {
                  goto XC2QXB4QceX60Qh_431;}
                ;
                XC2QXB4QctX60Qh_430: ;
                {
                  memSizeX60Qh_422 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_431: ;
                returnLabelX60Qh_432: ;}}
            void* X60QxX60Qh_423 = alloc_1_sysvq0asl(memSizeX60Qh_422);
            X60Qxc_5 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_413, .data_0 = ((NI64*)X60QxX60Qh_423)}
            ;
            if  ((!(X60Qxc_5.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_424 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_5.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_422);}
            ;}
          ;
          returnLabelX60Qh_425: ;}}
      NI64 iX60Qh_414 = IL64(0);
      if  (iX60Qh_414 < X60Qxc_5.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_5.data_0[iX60Qh_414] = aX60Qh_411.data_0[iX60Qh_414];
          iX60Qh_414 = ((NI64)(iX60Qh_414 + IL64(1)));
          if (!(iX60Qh_414 < X60Qxc_5.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_415: ;
      returnLabelX60Qh_416: ;}}
  (*X60Qlhs_5) = X60Qxc_5;
  NI64 X60Qx_49;
  {
    {
      X60Qx_49 = result_11.fld_1.len_0;
      returnLabelX60Qh_435: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 ax_0 = axisIndex_0_shahzjeb5(axis_1, X60Qx_49);
  if  (ax_0.fld_0) {
    result_11.fld_0 = ax_0.fld_0;
    return result_11;}
  ;
  NI64 p_0 = IL64(1);
  NI64 X60Qx_50;
  {
    {
      X60Qx_50 = shapes_1.len_0;
      returnLabelX60Qh_438: ;}}
  if  (p_0 < X60Qx_50) {
    while  (NIM_TRUE) {
      {
        seq_0_Iotb7mc_alg6wab0a* X60Qx_51;
        {
          {
            X60Qx_51 = (&(*(&shapes_1)).data_0[p_0]);
            returnLabelX60Qh_442: ;}}
        NI64 X60Qx_52;
        {
          {
            X60Qx_52 = (*X60Qx_51).len_0;
            returnLabelX60Qh_445: ;}}
        NI64 X60Qx_53;
        {
          {
            X60Qx_53 = result_11.fld_1.len_0;
            returnLabelX60Qh_448: ;}}
        if  ((!(X60Qx_52 == X60Qx_53))) {
          {
            seq_0_Iotb7mc_alg6wab0a* X60Qx_54;
            {
              {
                X60Qx_54 = (&(*(&shapes_1)).data_0[p_0]);
                returnLabelX60Qh_452: ;}}
            NI64 X60Qx_55;
            {
              {
                X60Qx_55 = (*X60Qx_54).len_0;
                returnLabelX60Qh_455: ;}}
            string_0_sysvq0asl X60Qdc_15;
            {
              {
                nimStrWasMoved((&X60Qdc_15));
                X60Qdc_15 = (string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                ;
                addInt_0_sysvq0asl((&X60Qdc_15), X60Qx_55);
                returnLabelX60Qh_458: ;}}
            NI64 X60Qx_56;
            {
              {
                X60Qx_56 = result_11.fld_1.len_0;
                returnLabelX60Qh_461: ;}}
            string_0_sysvq0asl X60Qdc_16;
            {
              {
                nimStrWasMoved((&X60Qdc_16));
                X60Qdc_16 = (string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                ;
                addInt_0_sysvq0asl((&X60Qdc_16), X60Qx_56);
                returnLabelX60Qh_464: ;}}
            NI64 X60Qx_57 = len_4_sysvq0asl(X60Qdc_15);
            NI64 X60Qx_58 = len_4_sysvq0asl(X60Qdc_16);
            string_0_sysvq0asl X60Qdc_17 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_57 + X60Qx_58)) + IL64(43))));
            add_2_sysvq0asl((&X60Qdc_17), (string_0_sysvq0asl){
              .bytes_0 = 2338601186194580478ull, .more_0 = (&strlit_0_I15396552492480711752_shahzjeb5)}
            );
            add_2_sysvq0asl((&X60Qdc_17), X60Qdc_15);
            add_2_sysvq0asl((&X60Qdc_17), (string_0_sysvq0asl){
              .bytes_0 = 6998720700582273278ull, .more_0 = (&strlit_0_I4415112508091948799_shahzjeb5)}
            );
            add_2_sysvq0asl((&X60Qdc_17), X60Qdc_16);
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_17);
            if  (X60QcanRaise_1) {
              result_11.fld_0 = X60QcanRaise_1;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              nimStrDestroy(X60Qdc_17);
              nimStrDestroy(X60Qdc_16);
              nimStrDestroy(X60Qdc_15);
              exc_0_sysvq0asl = X60QexitExc_6;
              return result_11;}
            ;
            nimStrDestroy(X60Qdc_17);
            nimStrDestroy(X60Qdc_16);
            nimStrDestroy(X60Qdc_15);}}
        ;
        NI64 k_7 = IL64(0);
        NI64 X60Qx_59;
        {
          {
            X60Qx_59 = result_11.fld_1.len_0;
            returnLabelX60Qh_467: ;}}
        if  (k_7 < X60Qx_59) {
          while  (NIM_TRUE) {
            {
              if  (k_7 == ax_0.fld_1) {
                {
                  NI64* X60Qx_60;
                  {
                    {
                      X60Qx_60 = (&(*(&result_11.fld_1)).data_0[k_7]);
                      returnLabelX60Qh_471: ;}}
                  seq_0_Iotb7mc_alg6wab0a* X60Qx_61;
                  {
                    {
                      X60Qx_61 = (&(*(&shapes_1)).data_0[p_0]);
                      returnLabelX60Qh_475: ;}}
                  NI64* X60Qx_62;
                  {
                    seq_0_Iotb7mc_alg6wab0a* sX60Qh_476 = (&(*X60Qx_61));
                    {
                      if  ((!(k_7 < (*sX60Qh_476).len_0))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                        );}
                      ;
                      if  ((!(IL64(0) <= k_7))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                        );}
                      ;
                      {
                        {
                          X60Qx_62 = (&(*(&(*sX60Qh_476))).data_0[k_7]);
                          returnLabelX60Qh_483: ;}}
                      returnLabelX60Qh_479: ;}}
                  {
                    seq_0_Iotb7mc_alg6wab0a* sX60QbX60Qh_484 = (&result_11.fld_1);
                    NI64 elemX60QbX60Qh_486 = ((NI64)((*X60Qx_60) + (*X60Qx_62)));
                    {
                      (*sX60QbX60Qh_484).data_0[k_7] = elemX60QbX60Qh_486;
                      returnLabelX60Qh_487: ;}}}}
              else {
                {
                  seq_0_Iotb7mc_alg6wab0a* X60Qx_63;
                  {
                    {
                      X60Qx_63 = (&(*(&shapes_1)).data_0[p_0]);
                      returnLabelX60Qh_491: ;}}
                  NI64* X60Qx_64;
                  {
                    seq_0_Iotb7mc_alg6wab0a* sX60Qh_492 = (&(*X60Qx_63));
                    {
                      if  ((!(k_7 < (*sX60Qh_492).len_0))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                        );}
                      ;
                      if  ((!(IL64(0) <= k_7))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                        );}
                      ;
                      {
                        {
                          X60Qx_64 = (&(*(&(*sX60Qh_492))).data_0[k_7]);
                          returnLabelX60Qh_499: ;}}
                      returnLabelX60Qh_495: ;}}
                  NI64* X60Qx_65;
                  {
                    {
                      X60Qx_65 = (&(*(&result_11.fld_1)).data_0[k_7]);
                      returnLabelX60Qh_503: ;}}
                  if  ((!((*X60Qx_64) == (*X60Qx_65)))) {
                    {
                      string_0_sysvq0asl X60Qdc_18;
                      {
                        {
                          nimStrWasMoved((&X60Qdc_18));
                          X60Qdc_18 = (string_0_sysvq0asl){
                            .bytes_0 = 0ull, .more_0 = NIM_NIL}
                          ;
                          addInt_0_sysvq0asl((&X60Qdc_18), axis_1);
                          returnLabelX60Qh_506: ;}}
                      seq_0_Iotb7mc_alg6wab0a* X60Qx_66;
                      {
                        {
                          X60Qx_66 = (&(*(&shapes_1)).data_0[IL64(0)]);
                          returnLabelX60Qh_510: ;}}
                      string_0_sysvq0asl X60Qdc_19 = shapeText_0_val65rcmq1((*X60Qx_66));
                      seq_0_Iotb7mc_alg6wab0a* X60Qx_67;
                      {
                        {
                          X60Qx_67 = (&(*(&shapes_1)).data_0[p_0]);
                          returnLabelX60Qh_514: ;}}
                      string_0_sysvq0asl X60Qdc_20 = shapeText_0_val65rcmq1((*X60Qx_67));
                      NI64 X60Qx_68 = len_4_sysvq0asl(X60Qdc_18);
                      NI64 X60Qx_69 = len_4_sysvq0asl(X60Qdc_19);
                      NI64 X60Qx_70 = len_4_sysvq0asl(X60Qdc_20);
                      string_0_sysvq0asl X60Qdc_21 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_68 + X60Qx_69)) + X60Qx_70)) + IL64(65))));
                      add_2_sysvq0asl((&X60Qdc_21), (string_0_sysvq0asl){
                        .bytes_0 = 2338601186194580478ull, .more_0 = (&strlit_0_I1879199875820089823_shahzjeb5)}
                      );
                      add_2_sysvq0asl((&X60Qdc_21), X60Qdc_18);
                      add_2_sysvq0asl((&X60Qdc_21), (string_0_sysvq0asl){
                        .bytes_0 = 7307218077914964222ull, .more_0 = (&strlit_0_I5548895073097659051_shahzjeb5)}
                      );
                      add_2_sysvq0asl((&X60Qdc_21), X60Qdc_19);
                      add_2_sysvq0asl((&X60Qdc_21), (string_0_sysvq0asl){
                        .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
                      );
                      add_2_sysvq0asl((&X60Qdc_21), X60Qdc_20);
                      add_2_sysvq0asl((&X60Qdc_21), (string_0_sysvq0asl){
                        .bytes_0 = 2340020702962268926ull, .more_0 = (&strlit_0_I15944257909021227534_shahzjeb5)}
                      );
                      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_21);
                      if  (X60QcanRaise_2) {
                        result_11.fld_0 = X60QcanRaise_2;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        nimStrDestroy(X60Qdc_21);
                        nimStrDestroy(X60Qdc_20);
                        nimStrDestroy(X60Qdc_19);
                        nimStrDestroy(X60Qdc_18);
                        exc_0_sysvq0asl = X60QexitExc_7;
                        return result_11;}
                      ;
                      nimStrDestroy(X60Qdc_21);
                      nimStrDestroy(X60Qdc_20);
                      nimStrDestroy(X60Qdc_19);
                      nimStrDestroy(X60Qdc_18);}}
                  ;}}
              ;
              k_7 = ((NI64)(k_7 + IL64(1)));}
            {
              {
                X60Qx_59 = result_11.fld_1.len_0;
                returnLabelX60Qh_517: ;}}
            if (!(k_7 < X60Qx_59)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        p_0 = ((NI64)(p_0 + IL64(1)));}
      {
        {
          X60Qx_50 = shapes_1.len_0;
          returnLabelX60Qh_520: ;}}
      if (!(p_0 < X60Qx_50)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_11;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 takeShape_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_5, seq_0_Iotb7mc_alg6wab0a indices_0, NI64 axis_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_13;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_523 = (&(*(&result_13)).fld_1);
        {
          (*sX60Qh_523).len_0 = IL64(0);
          (*sX60Qh_523).data_0 = NIM_NIL;
          returnLabelX60Qh_524: ;}}
      returnLabelX60Qh_522: ;}}
  result_13.fld_0 = IL64(0);
  NI64 X60Qx_71;
  {
    {
      X60Qx_71 = shape_5.len_0;
      returnLabelX60Qh_527: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 ax_1 = axisIndex_0_shahzjeb5(axis_2, X60Qx_71);
  if  (ax_1.fld_0) {
    result_13.fld_0 = ax_1.fld_0;
    return result_13;}
  ;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_6 = (&result_13.fld_1);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_528 = (*X60Qlhs_6);
    {
      if  ((!(sX60Qh_528.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_529 = IL64(0);
          XC2QXB4QlxX60Qh_530: ;
          NB8 fencedX60Qh_531;
          {
            {
              fencedX60Qh_531 = NIM_FALSE;
              returnLabelX60Qh_534: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_528.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_531);}}
      ;
      returnLabelX60Qh_532: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qxc_6;
  {
    {
      X60Qxc_6 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_540: ;}}
  (*X60Qlhs_6) = X60Qxc_6;
  NI64 k_8 = IL64(0);
  NI64 X60Qx_72;
  {
    {
      X60Qx_72 = shape_5.len_0;
      returnLabelX60Qh_550: ;}}
  if  (k_8 < X60Qx_72) {
    while  (NIM_TRUE) {
      {
        if  (k_8 == ax_1.fld_1) {
          {
            openArray_0_Ij9i6zj_alg6wab0a X60Qx_73;
            {
              {
                NI64* X60QxX60Qh_553;
                {
                  {
                    X60QxX60Qh_553 = (*(&indices_0)).data_0;
                    returnLabelX60Qh_557: ;}}
                X60Qx_73 = (openArray_0_Ij9i6zj_alg6wab0a){
                  .a_0 = X60QxX60Qh_553, .len_0 = (*(&indices_0)).len_0}
                ;
                returnLabelX60Qh_554: ;}}
            {
              NI64 X60Qii_13 = IL64(0);
              NI64 X60Qii_14;
              {
                {
                  X60Qii_14 = X60Qx_73.len_0;
                  returnLabelX60Qh_560: ;}}
              if  (X60Qii_13 < X60Qii_14) {
                while  (NIM_TRUE) {
                  {
                    NI64* X60Qii_15;
                    {
                      {
                        X60Qii_15 = (&X60Qx_73.a_0[X60Qii_13]);
                        returnLabelX60Qh_564: ;}}
                    {
                      {
                        seq_0_Iotb7mc_alg6wab0a* sX60Qh_565 = (&result_13.fld_1);
                        NI64 elemX60Qh_566 = (*X60Qii_15);
                        {
                          NB8 fencedX60Qh_567;
                          {
                            {
                              fencedX60Qh_567 = NIM_FALSE;
                              returnLabelX60Qh_576: ;}}
                          NI64 LX60Qh_568 = (*sX60Qh_565).len_0;
                          {
                            NI64 X60QxX60Qh_569;
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_577 = (*sX60Qh_565);
                              {
                                if  ((!(sX60Qh_577.data_0 == NIM_NIL))) {
                                  {
                                    NI64 X60QxX60Qh_580 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_577.data_0)));
                                    X60QxX60Qh_569 = X60QxX60Qh_580;}}
                                else {
                                  {
                                    X60QxX60Qh_569 = IL64(0);}}
                                ;
                                returnLabelX60Qh_581: ;}}
                            if  ((!(X60QxX60Qh_569 < ((NI64)(((NI64)(LX60Qh_568 * sizeof(NI64))) + sizeof(NI64)))))) {
                              goto X60QLX60Qh_571;}
                            ;
                            {
                              NB8 X60QxX60Qh_570;
                              {
                                {
                                  NI64 X60QxX60Qh_585;
                                  {
                                    seq_0_Iotb7mc_alg6wab0a sX60Qh_592 = (*sX60Qh_565);
                                    {
                                      if  ((!(sX60Qh_592.data_0 == NIM_NIL))) {
                                        {
                                          NI64 X60QxX60Qh_595 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_592.data_0)));
                                          X60QxX60Qh_585 = X60QxX60Qh_595;}}
                                      else {
                                        {
                                          X60QxX60Qh_585 = IL64(0);}}
                                      ;
                                      returnLabelX60Qh_596: ;}}
                                  NI64 oldCapX60Qh_586 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_585, sizeof(NI64)));
                                  NI64 newCapX60Qh_587 = recalcCap_0_sysvq0asl(oldCapX60Qh_586, IL64(1));
                                  NI64 memSizeX60Qh_588;
                                  {
                                    {
                                      NI64 X60QconstRefTempX60Qh_599;
                                      LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_587, sizeof(NI64), &X60QconstRefTempX60Qh_599);
                                      memSizeX60Qh_588 = X60QconstRefTempX60Qh_599;
                                      if  (LENGC_OVF_) {
                                        goto XC2QXB4QctX60Qh_601;}
                                      ;
                                      XC2QXB4QczX60Qh_600: ;
                                      if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_587))) {
                                        goto XC2QXB4QceX60Qh_602;}
                                      ;
                                      XC2QXB4QctX60Qh_601: ;
                                      {
                                        memSizeX60Qh_588 = ((NI64)IL64(9223372036854775807));}
                                      XC2QXB4QceX60Qh_602: ;
                                      returnLabelX60Qh_603: ;}}
                                  void* X60QxX60Qh_589 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_565).data_0)), memSizeX60Qh_588);
                                  NI64* pX60Qh_590 = ((NI64*)X60QxX60Qh_589);
                                  if  (pX60Qh_590 == NIM_NIL) {
                                    oomHandler_0_sysvq0asl(memSizeX60Qh_588);
                                    X60QxX60Qh_570 = NIM_FALSE;}
                                  else {
                                    (*sX60Qh_565).data_0 = pX60Qh_590;
                                    X60QxX60Qh_570 = NIM_TRUE;}
                                  ;
                                  returnLabelX60Qh_591: ;}}
                              if  (X60QxX60Qh_570) {
                                goto X60QLX60Qh_571;}
                              ;}
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_567);}
                          goto X60QLX60Qh_573;
                          X60QLX60Qh_571: ;
                          {
                            (*sX60Qh_565).data_0[LX60Qh_568] = elemX60Qh_566;
                            NI64* X60QdesugarX60Qh_572 = (&(*sX60Qh_565).len_0);
                            (*X60QdesugarX60Qh_572) = ((NI64)((*X60QdesugarX60Qh_572) + IL64(1)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_567);}
                          X60QLX60Qh_573: ;
                          returnLabelX60Qh_574: ;}}}
                    X60Qii_13 = ((NI64)(X60Qii_13 + IL64(1)));}
                  {
                    {
                      X60Qii_14 = X60Qx_73.len_0;
                      returnLabelX60Qh_606: ;}}
                  if (!(X60Qii_13 < X60Qii_14)) break;}}
              ;
              X60Qii_16: ;}
            XC2QXB4Qlx_3: ;}}
        else {
          {
            NI64* X60Qx_74;
            {
              {
                X60Qx_74 = (&(*(&shape_5)).data_0[k_8]);
                returnLabelX60Qh_610: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_611 = (&result_13.fld_1);
              NI64 elemX60Qh_612 = (*X60Qx_74);
              {
                NB8 fencedX60Qh_613;
                {
                  {
                    fencedX60Qh_613 = NIM_FALSE;
                    returnLabelX60Qh_622: ;}}
                NI64 LX60Qh_614 = (*sX60Qh_611).len_0;
                {
                  NI64 X60QxX60Qh_615;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_623 = (*sX60Qh_611);
                    {
                      if  ((!(sX60Qh_623.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_626 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_623.data_0)));
                          X60QxX60Qh_615 = X60QxX60Qh_626;}}
                      else {
                        {
                          X60QxX60Qh_615 = IL64(0);}}
                      ;
                      returnLabelX60Qh_627: ;}}
                  if  ((!(X60QxX60Qh_615 < ((NI64)(((NI64)(LX60Qh_614 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_617;}
                  ;
                  {
                    NB8 X60QxX60Qh_616 = resize_0_Itn1ieo1_ask5c81m5(sX60Qh_611, IL64(1));
                    if  (X60QxX60Qh_616) {
                      goto X60QLX60Qh_617;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_613);}
                goto X60QLX60Qh_619;
                X60QLX60Qh_617: ;
                {
                  (*sX60Qh_611).data_0[LX60Qh_614] = elemX60Qh_612;
                  NI64* X60QdesugarX60Qh_618 = (&(*sX60Qh_611).len_0);
                  (*X60QdesugarX60Qh_618) = ((NI64)((*X60QdesugarX60Qh_618) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_613);}
                X60QLX60Qh_619: ;
                returnLabelX60Qh_620: ;}}}}
        ;
        k_8 = ((NI64)(k_8 + IL64(1)));}
      {
        {
          X60Qx_72 = shape_5.len_0;
          returnLabelX60Qh_630: ;}}
      if (!(k_8 < X60Qx_72)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_13;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 diagonalShape_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_6, NI64 offset_0, NI64* row_0, NI64* column_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_15;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_633 = (&(*(&result_15)).fld_1);
        {
          (*sX60Qh_633).len_0 = IL64(0);
          (*sX60Qh_633).data_0 = NIM_NIL;
          returnLabelX60Qh_634: ;}}
      returnLabelX60Qh_632: ;}}
  result_15.fld_0 = IL64(0);
  NI64 n_3;
  {
    {
      n_3 = shape_6.len_0;
      returnLabelX60Qh_637: ;}}
  if  (n_3 < IL64(2)) {
    {
      string_0_sysvq0asl X60Qdc_22;
      {
        {
          nimStrWasMoved((&X60Qdc_22));
          X60Qdc_22 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_22), n_3);
          returnLabelX60Qh_640: ;}}
      NI64 X60Qx_75 = len_4_sysvq0asl(X60Qdc_22);
      string_0_sysvq0asl X60Qdc_23 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_75 + IL64(54))));
      add_2_sysvq0asl((&X60Qdc_23), (string_0_sysvq0asl){
        .bytes_0 = 7020671358923793662ull, .more_0 = (&strlit_0_I4680013847870506783_shahzjeb5)}
      );
      add_2_sysvq0asl((&X60Qdc_23), X60Qdc_22);
      add_2_sysvq0asl((&X60Qdc_23), (string_0_sysvq0asl){
        .bytes_0 = 2322295437511434494ull, .more_0 = (&strlit_0_I12642983709332171261_funtz6gny)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_23);
      if  (X60QcanRaise_0) {
        result_15.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_23);
        nimStrDestroy(X60Qdc_22);
        exc_0_sysvq0asl = X60QexitExc_8;
        return result_15;}
      ;
      nimStrDestroy(X60Qdc_23);
      nimStrDestroy(X60Qdc_22);}}
  ;
  NI64 X60Qx_76 = max_3_sysvq0asl(((NI64)- offset_0), IL64(0));
  (*row_0) = X60Qx_76;
  NI64 X60Qx_77 = max_3_sysvq0asl(offset_0, IL64(0));
  (*column_0) = X60Qx_77;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_7 = (&result_15.fld_1);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_641 = (*X60Qlhs_7);
    {
      if  ((!(sX60Qh_641.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_642 = IL64(0);
          XC2QXB4QlxX60Qh_643: ;
          NB8 fencedX60Qh_644;
          {
            {
              fencedX60Qh_644 = NIM_FALSE;
              returnLabelX60Qh_647: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_641.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_644);}}
      ;
      returnLabelX60Qh_645: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qxc_7;
  {
    {
      X60Qxc_7 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_653: ;}}
  (*X60Qlhs_7) = X60Qxc_7;
  NI64 k_9 = IL64(0);
  if  (k_9 < ((NI64)(n_3 - IL64(2)))) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_78;
        {
          {
            X60Qx_78 = (&(*(&shape_6)).data_0[k_9]);
            returnLabelX60Qh_664: ;}}
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_665 = (&result_15.fld_1);
          NI64 elemX60Qh_666 = (*X60Qx_78);
          {
            NB8 fencedX60Qh_667;
            {
              {
                fencedX60Qh_667 = NIM_FALSE;
                returnLabelX60Qh_676: ;}}
            NI64 LX60Qh_668 = (*sX60Qh_665).len_0;
            {
              NI64 X60QxX60Qh_669;
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_677 = (*sX60Qh_665);
                {
                  if  ((!(sX60Qh_677.data_0 == NIM_NIL))) {
                    {
                      NI64 X60QxX60Qh_680 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_677.data_0)));
                      X60QxX60Qh_669 = X60QxX60Qh_680;}}
                  else {
                    {
                      X60QxX60Qh_669 = IL64(0);}}
                  ;
                  returnLabelX60Qh_681: ;}}
              if  ((!(X60QxX60Qh_669 < ((NI64)(((NI64)(LX60Qh_668 * sizeof(NI64))) + sizeof(NI64)))))) {
                goto X60QLX60Qh_671;}
              ;
              {
                NB8 X60QxX60Qh_670;
                {
                  {
                    NI64 X60QxX60Qh_685;
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_692 = (*sX60Qh_665);
                      {
                        if  ((!(sX60Qh_692.data_0 == NIM_NIL))) {
                          {
                            NI64 X60QxX60Qh_695 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_692.data_0)));
                            X60QxX60Qh_685 = X60QxX60Qh_695;}}
                        else {
                          {
                            X60QxX60Qh_685 = IL64(0);}}
                        ;
                        returnLabelX60Qh_696: ;}}
                    NI64 oldCapX60Qh_686 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_685, sizeof(NI64)));
                    NI64 newCapX60Qh_687 = recalcCap_0_sysvq0asl(oldCapX60Qh_686, IL64(1));
                    NI64 memSizeX60Qh_688;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_699;
                        LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_687, sizeof(NI64), &X60QconstRefTempX60Qh_699);
                        memSizeX60Qh_688 = X60QconstRefTempX60Qh_699;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_701;}
                        ;
                        XC2QXB4QczX60Qh_700: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_687))) {
                          goto XC2QXB4QceX60Qh_702;}
                        ;
                        XC2QXB4QctX60Qh_701: ;
                        {
                          memSizeX60Qh_688 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_702: ;
                        returnLabelX60Qh_703: ;}}
                    void* X60QxX60Qh_689 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_665).data_0)), memSizeX60Qh_688);
                    NI64* pX60Qh_690 = ((NI64*)X60QxX60Qh_689);
                    if  (pX60Qh_690 == NIM_NIL) {
                      oomHandler_0_sysvq0asl(memSizeX60Qh_688);
                      X60QxX60Qh_670 = NIM_FALSE;}
                    else {
                      (*sX60Qh_665).data_0 = pX60Qh_690;
                      X60QxX60Qh_670 = NIM_TRUE;}
                    ;
                    returnLabelX60Qh_691: ;}}
                if  (X60QxX60Qh_670) {
                  goto X60QLX60Qh_671;}
                ;}
              seqFenceExit_0_sysvq0asl(fencedX60Qh_667);}
            goto X60QLX60Qh_673;
            X60QLX60Qh_671: ;
            {
              (*sX60Qh_665).data_0[LX60Qh_668] = elemX60Qh_666;
              NI64* X60QdesugarX60Qh_672 = (&(*sX60Qh_665).len_0);
              (*X60QdesugarX60Qh_672) = ((NI64)((*X60QdesugarX60Qh_672) + IL64(1)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_667);}
            X60QLX60Qh_673: ;
            returnLabelX60Qh_674: ;}}
        k_9 = ((NI64)(k_9 + IL64(1)));}
      if (!(k_9 < ((NI64)(n_3 - IL64(2))))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64* X60Qx_79;
  {
    {
      X60Qx_79 = (&(*(&shape_6)).data_0[((NI64)(n_3 - IL64(2)))]);
      returnLabelX60Qh_707: ;}}
  NI64* X60Qx_80;
  {
    {
      X60Qx_80 = (&(*(&shape_6)).data_0[((NI64)(n_3 - IL64(1)))]);
      returnLabelX60Qh_711: ;}}
  NI64 X60Qx_81 = min_3_sysvq0asl(((NI64)((*X60Qx_79) - (*row_0))), ((NI64)((*X60Qx_80) - (*column_0))));
  NI64 X60Qx_82 = max_3_sysvq0asl(X60Qx_81, IL64(0));
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_712 = (&result_15.fld_1);
    {
      NB8 fencedX60Qh_714;
      {
        {
          fencedX60Qh_714 = NIM_FALSE;
          returnLabelX60Qh_723: ;}}
      NI64 LX60Qh_715 = (*sX60Qh_712).len_0;
      {
        NI64 X60QxX60Qh_716;
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_724 = (*sX60Qh_712);
          {
            if  ((!(sX60Qh_724.data_0 == NIM_NIL))) {
              {
                NI64 X60QxX60Qh_727 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_724.data_0)));
                X60QxX60Qh_716 = X60QxX60Qh_727;}}
            else {
              {
                X60QxX60Qh_716 = IL64(0);}}
            ;
            returnLabelX60Qh_728: ;}}
        if  ((!(X60QxX60Qh_716 < ((NI64)(((NI64)(LX60Qh_715 * sizeof(NI64))) + sizeof(NI64)))))) {
          goto X60QLX60Qh_718;}
        ;
        {
          NB8 X60QxX60Qh_717 = resize_0_Itn1ieo1_ask5c81m5(sX60Qh_712, IL64(1));
          if  (X60QxX60Qh_717) {
            goto X60QLX60Qh_718;}
          ;}
        seqFenceExit_0_sysvq0asl(fencedX60Qh_714);}
      goto X60QLX60Qh_720;
      X60QLX60Qh_718: ;
      {
        (*sX60Qh_712).data_0[LX60Qh_715] = X60Qx_82;
        NI64* X60QdesugarX60Qh_719 = (&(*sX60Qh_712).len_0);
        (*X60QdesugarX60Qh_719) = ((NI64)((*X60QdesugarX60Qh_719) + IL64(1)));
        seqFenceExit_0_sysvq0asl(fencedX60Qh_714);}
      X60QLX60Qh_720: ;
      returnLabelX60Qh_721: ;}}
  return result_15;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 matmulShape_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a a_2, seq_0_Iotb7mc_alg6wab0a b_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_16;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_731 = (&(*(&result_16)).fld_1);
        {
          (*sX60Qh_731).len_0 = IL64(0);
          (*sX60Qh_731).data_0 = NIM_NIL;
          returnLabelX60Qh_732: ;}}
      returnLabelX60Qh_730: ;}}
  result_16.fld_0 = IL64(0);
  {
    NI64 X60Qx_85;
    {
      {
        X60Qx_85 = a_2.len_0;
        returnLabelX60Qh_735: ;}}
    if  (X60Qx_85 == IL64(0)) {
      {
        goto X60QL_84;}}
    ;
    {
      NI64 X60Qx_86;
      {
        {
          X60Qx_86 = b_2.len_0;
          returnLabelX60Qh_738: ;}}
      if  ((!(X60Qx_86 == IL64(0)))) {
        {
          goto X60QL_83;}}
      ;}
    X60QL_84: ;
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
      .bytes_0 = 2336371419662872062ull, .more_0 = (&strlit_0_I360255946634904951_shahzjeb5)}
    );
    if  (X60QcanRaise_0) {
      result_16.fld_0 = X60QcanRaise_0;
      return result_16;}
    ;}
  X60QL_83: ;
  NI64 X60Qx_87;
  {
    {
      X60Qx_87 = a_2.len_0;
      returnLabelX60Qh_741: ;}}
  NI64* X60Qx_88;
  {
    {
      X60Qx_88 = (&(*(&a_2)).data_0[((NI64)(X60Qx_87 - IL64(1)))]);
      returnLabelX60Qh_745: ;}}
  NI64 ka_0 = (*X60Qx_88);
  NI64 X60Qx_89;
  NI64 X60Qx_90;
  {
    {
      X60Qx_90 = b_2.len_0;
      returnLabelX60Qh_748: ;}}
  if  (X60Qx_90 == IL64(1)) {
    {
      NI64* X60Qx_91;
      {
        {
          X60Qx_91 = (&(*(&b_2)).data_0[IL64(0)]);
          returnLabelX60Qh_752: ;}}
      X60Qx_89 = (*X60Qx_91);}}
  else {
    {
      NI64 X60Qx_92;
      {
        {
          X60Qx_92 = b_2.len_0;
          returnLabelX60Qh_755: ;}}
      NI64* X60Qx_93;
      {
        {
          X60Qx_93 = (&(*(&b_2)).data_0[((NI64)(X60Qx_92 - IL64(2)))]);
          returnLabelX60Qh_759: ;}}
      X60Qx_89 = (*X60Qx_93);}}
  ;
  NI64 kb_0 = X60Qx_89;
  if  ((!(ka_0 == kb_0))) {
    {
      string_0_sysvq0asl X60Qdc_24 = shapeText_0_val65rcmq1(a_2);
      string_0_sysvq0asl X60Qdc_25 = shapeText_0_val65rcmq1(b_2);
      string_0_sysvq0asl X60Qdc_26;
      {
        {
          nimStrWasMoved((&X60Qdc_26));
          X60Qdc_26 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_26), ka_0);
          returnLabelX60Qh_762: ;}}
      string_0_sysvq0asl X60Qdc_27;
      {
        {
          nimStrWasMoved((&X60Qdc_27));
          X60Qdc_27 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_27), kb_0);
          returnLabelX60Qh_765: ;}}
      NI64 X60Qx_94 = len_4_sysvq0asl(X60Qdc_24);
      NI64 X60Qx_95 = len_4_sysvq0asl(X60Qdc_25);
      NI64 X60Qx_96 = len_4_sysvq0asl(X60Qdc_26);
      NI64 X60Qx_97 = len_4_sysvq0asl(X60Qdc_27);
      string_0_sysvq0asl X60Qdc_28 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_94 + X60Qx_95)) + X60Qx_96)) + X60Qx_97)) + IL64(54))));
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 2336371419662872062ull, .more_0 = (&strlit_0_I11479716909269908175_shahzjeb5)}
      );
      add_2_sysvq0asl((&X60Qdc_28), X60Qdc_24);
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_28), X60Qdc_25);
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_28), X60Qdc_26);
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 7957145225219219710ull, .more_0 = (&strlit_0_I7690397142481208035_shahzjeb5)}
      );
      add_2_sysvq0asl((&X60Qdc_28), X60Qdc_27);
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 126956808052741ull, .more_0 = NIM_NIL}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_28);
      if  (X60QcanRaise_1) {
        result_16.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_28);
        nimStrDestroy(X60Qdc_27);
        nimStrDestroy(X60Qdc_26);
        nimStrDestroy(X60Qdc_25);
        nimStrDestroy(X60Qdc_24);
        exc_0_sysvq0asl = X60QexitExc_9;
        return result_16;}
      ;
      nimStrDestroy(X60Qdc_28);
      nimStrDestroy(X60Qdc_27);
      nimStrDestroy(X60Qdc_26);
      nimStrDestroy(X60Qdc_25);
      nimStrDestroy(X60Qdc_24);}}
  ;
  seq_0_Iotb7mc_alg6wab0a batchA_0;
  {
    {
      batchA_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_771: ;}}
  seq_0_Iotb7mc_alg6wab0a batchB_0;
  {
    {
      batchB_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_784: ;}}
  NI64 k_10 = IL64(0);
  NI64 X60Qx_98;
  {
    {
      X60Qx_98 = a_2.len_0;
      returnLabelX60Qh_794: ;}}
  if  (k_10 < ((NI64)(X60Qx_98 - IL64(2)))) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_99;
        {
          {
            X60Qx_99 = (&(*(&a_2)).data_0[k_10]);
            returnLabelX60Qh_798: ;}}
        {
          NI64 elemX60Qh_800 = (*X60Qx_99);
          {
            NB8 fencedX60Qh_801;
            {
              {
                fencedX60Qh_801 = NIM_FALSE;
                returnLabelX60Qh_810: ;}}
            NI64 LX60Qh_802 = (*(&batchA_0)).len_0;
            {
              NI64 X60QxX60Qh_803;
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_811 = (*(&batchA_0));
                {
                  if  ((!(sX60Qh_811.data_0 == NIM_NIL))) {
                    {
                      NI64 X60QxX60Qh_814 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_811.data_0)));
                      X60QxX60Qh_803 = X60QxX60Qh_814;}}
                  else {
                    {
                      X60QxX60Qh_803 = IL64(0);}}
                  ;
                  returnLabelX60Qh_815: ;}}
              if  ((!(X60QxX60Qh_803 < ((NI64)(((NI64)(LX60Qh_802 * sizeof(NI64))) + sizeof(NI64)))))) {
                goto X60QLX60Qh_805;}
              ;
              {
                NB8 X60QxX60Qh_804;
                {
                  {
                    NI64 X60QxX60Qh_819;
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_826 = (*(&batchA_0));
                      {
                        if  ((!(sX60Qh_826.data_0 == NIM_NIL))) {
                          {
                            NI64 X60QxX60Qh_829 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_826.data_0)));
                            X60QxX60Qh_819 = X60QxX60Qh_829;}}
                        else {
                          {
                            X60QxX60Qh_819 = IL64(0);}}
                        ;
                        returnLabelX60Qh_830: ;}}
                    NI64 oldCapX60Qh_820 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_819, sizeof(NI64)));
                    NI64 newCapX60Qh_821 = recalcCap_0_sysvq0asl(oldCapX60Qh_820, IL64(1));
                    NI64 memSizeX60Qh_822;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_833;
                        LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_821, sizeof(NI64), &X60QconstRefTempX60Qh_833);
                        memSizeX60Qh_822 = X60QconstRefTempX60Qh_833;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_835;}
                        ;
                        XC2QXB4QczX60Qh_834: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_821))) {
                          goto XC2QXB4QceX60Qh_836;}
                        ;
                        XC2QXB4QctX60Qh_835: ;
                        {
                          memSizeX60Qh_822 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_836: ;
                        returnLabelX60Qh_837: ;}}
                    void* X60QxX60Qh_823 = realloc_1_sysvq0asl(((void*)((void*)(*(&batchA_0)).data_0)), memSizeX60Qh_822);
                    NI64* pX60Qh_824 = ((NI64*)X60QxX60Qh_823);
                    if  (pX60Qh_824 == NIM_NIL) {
                      oomHandler_0_sysvq0asl(memSizeX60Qh_822);
                      X60QxX60Qh_804 = NIM_FALSE;}
                    else {
                      (*(&batchA_0)).data_0 = pX60Qh_824;
                      X60QxX60Qh_804 = NIM_TRUE;}
                    ;
                    returnLabelX60Qh_825: ;}}
                if  (X60QxX60Qh_804) {
                  goto X60QLX60Qh_805;}
                ;}
              seqFenceExit_0_sysvq0asl(fencedX60Qh_801);}
            goto X60QLX60Qh_807;
            X60QLX60Qh_805: ;
            {
              (*(&batchA_0)).data_0[LX60Qh_802] = elemX60Qh_800;
              NI64* X60QdesugarX60Qh_806 = (&(*(&batchA_0)).len_0);
              (*X60QdesugarX60Qh_806) = ((NI64)((*X60QdesugarX60Qh_806) + IL64(1)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_801);}
            X60QLX60Qh_807: ;
            returnLabelX60Qh_808: ;}}
        k_10 = ((NI64)(k_10 + IL64(1)));}
      {
        {
          X60Qx_98 = a_2.len_0;
          returnLabelX60Qh_840: ;}}
      if (!(k_10 < ((NI64)(X60Qx_98 - IL64(2))))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  k_10 = IL64(0);
  NI64 X60Qx_100 = len_3_I12oavy1_alg6wab0a(b_2);
  if  (k_10 < ((NI64)(X60Qx_100 - IL64(2)))) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_101 = getQ_8_Ii9b88kX60Qbody_0_shahzjeb5((&b_2), k_10);
        add_0_I8fahwb_ask5c81m5((&batchB_0), (*X60Qx_101));
        k_10 = ((NI64)(k_10 + IL64(1)));}
      X60Qx_100 = len_3_I12oavy1_alg6wab0a(b_2);
      if (!(k_10 < ((NI64)(X60Qx_100 - IL64(2))))) break;}}
  ;
  XC2QXB4Qlx_3: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60QcanRaise_2 = broadcastShapes_0_shahzjeb5(batchA_0, batchB_0);
  if  (X60QcanRaise_2.fld_0) {
    result_16.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroy_1_Iez2nr5_alg6wab0a(X60QcanRaise_2.fld_1);
        returnLabelX60Qh_842: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(batchB_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(batchA_0);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_16;}
  ;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_8 = (&result_16.fld_1);
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_8));
  (*X60Qlhs_8) = X60QcanRaise_2.fld_1;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60QcanRaise_2.fld_1));
  NI64 X60Qx_102 = len_3_I12oavy1_alg6wab0a(a_2);
  if  (IL64(2) <= X60Qx_102) {
    {
      NI64 X60Qx_103 = len_3_I12oavy1_alg6wab0a(a_2);
      NI64* X60Qx_104 = getQ_8_Ii9b88kX60Qbody_0_shahzjeb5((&a_2), ((NI64)(X60Qx_103 - IL64(2))));
      add_0_I8fahwb_ask5c81m5((&result_16.fld_1), (*X60Qx_104));}}
  ;
  NI64 X60Qx_105 = len_3_I12oavy1_alg6wab0a(b_2);
  if  (IL64(2) <= X60Qx_105) {
    {
      NI64 X60Qx_106 = len_3_I12oavy1_alg6wab0a(b_2);
      NI64* X60Qx_107 = getQ_8_Ii9b88kX60Qbody_0_shahzjeb5((&b_2), ((NI64)(X60Qx_106 - IL64(1))));
      add_0_I8fahwb_ask5c81m5((&result_16.fld_1), (*X60Qx_107));}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_shahzjeb5(X60QcanRaise_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(batchB_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(batchA_0);
  exc_0_sysvq0asl = X60QexitExc_11;
  return result_16;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a* sX60Qb_15, NI64 iX60Qb_6){
  NI64* result_20;
  result_20 = (&(*sX60Qb_15).data_0[iX60Qb_6]);
  return result_20;}
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_shahzjeb5(NI64 sizeX60Qb_4){
  seq_0_Iotb7mc_alg6wab0a result_21;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_21 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(sizeX60Qb_4);
    void* X60Qx_109 = alloc_1_sysvq0asl(memSize_0);
    result_21 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = ((NI64*)X60Qx_109)}
    ;
    if  ((!(result_21.data_0 == NIM_NIL))) {
      NI64 i_7 = IL64(0);
      if  (i_7 < sizeX60Qb_4) {
        while  (NIM_TRUE) {
          result_21.data_0[i_7] = ((NI64)IL64(0));
          i_7 = ((NI64)(i_7 + IL64(1)));
          if (!(i_7 < sizeX60Qb_4)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_21.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_21;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_shahzjeb5(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1089 = (&(*dest_0).fld_1);
    {
      (*sX60Qh_1089).len_0 = IL64(0);
      (*sX60Qh_1089).data_0 = NIM_NIL;
      returnLabelX60Qh_1090: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_shahzjeb5(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1091 = dest_0.fld_1;
    {
      if  ((!(sX60Qh_1091.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1092 = IL64(0);
          XC2QXB4QlxX60Qh_1093: ;
          NB8 fencedX60Qh_1094;
          {
            {
              fencedX60Qh_1094 = NIM_FALSE;
              returnLabelX60Qh_1097: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1091.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1094);}}
      ;
      returnLabelX60Qh_1095: ;}}}
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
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
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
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
static inline NI64 capInBytes_0_Ilkynur1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_19){
  NI64 result_22;
  NI64 X60Qx_15;
  if  ((!(s_19.data_0 == NIM_NIL))) {
    {
      NI64 X60Qx_16 = allocatedSize_0_sysvq0asl(((void*)((void*)s_19.data_0)));
      X60Qx_15 = X60Qx_16;}}
  else {
    {
      X60Qx_15 = IL64(0);}}
  ;
  result_22 = X60Qx_15;
  return result_22;}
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
