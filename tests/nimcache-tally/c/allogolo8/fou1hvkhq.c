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
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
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
typedef NU8 Backend_0_dis5o5k5u1;

#define bkCpu_0_dis5o5k5u1 ((NU8)IL64(0))
#define bkTape_0_dis5o5k5u1 ((NU8)IL64(1))
#define bkTally_0_dis5o5k5u1 ((NU8)IL64(2))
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1{
  ErrorCode_0_sysvq0asl fld_0;
  DType_0_dtyez3dct1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Izimvvd1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iflf8jf1_con0ljxz8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef NU8 Way_0_wavrzxa1x;

#define wForward_0_wavrzxa1x ((NU8)IL64(0))
#define wBack_0_wavrzxa1x ((NU8)IL64(1))
#define wReal_0_wavrzxa1x ((NU8)IL64(2))
#define wRealWhole_0_wavrzxa1x ((NU8)IL64(3))
#define wToReal_0_wavrzxa1x ((NU8)IL64(4))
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
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_fou1hvkhq(seq_0_Iotb7mc_alg6wab0a* sX60Qb_16, NI64 iX60Qb_4);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_fou1hvkhq(NI64 sizeX60Qb_1);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_fou1hvkhq(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_34, NI64 idxX60Qb_2);
static inline NF64* getQ_11_In0lw1jX60Qbody_0_fou1hvkhq(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_35, NI64 idxX60Qb_3);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 dest_0);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern LongString_0_sysvq0asl const strlit_0_I2479296857741040516_con0ljxz8;
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern NB8 isRealFloat_0_dtyez3dct1(DType_0_dtyez3dct1 d_5);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_dtyez3dct1(DType_0_dtyez3dct1 a_1, DType_0_dtyez3dct1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 axisIndex_0_shahzjeb5(NI64 axis_0, NI64 ndim_0);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq transformed_0_wavrzxa1x(seq_0_Izimvvd1_ans73xenm x_5, NI64 outer_0, NI64 had_2, NI64 inner_0, NI64 n_10, Way_0_wavrzxa1x way_0, NF64 scale_2);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
extern DType_0_dtyez3dct1 realDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_7);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 axesOf_0_shahzjeb5(openArray_0_Ij9i6zj_alg6wab0a axes_0, NI64 ndim_1);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copy_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern void dealloc_1_sysvq0asl(void* p_28);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I18379272799612419387_alg6wab0a;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern Values_0_val65rcmq1 emptyValues_0_val65rcmq1(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_1);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roll_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_105, openArray_0_Ij9i6zj_alg6wab0a shift_2, openArray_0_Ij9i6zj_alg6wab0a axis_6);
extern void eQdestroy_1_I7a20g9_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8 s_168);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
LongString_0_sysvq0asl const strlit_0_I13959102198235570438_fou1hvkhq = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "norm = \""}
;
LongString_0_sysvq0asl const strlit_0_I8029741694567564143_fou1hvkhq = {
  .fullLen_0 = IL64(64), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" in a Fourier transform: it is \"backward\", \"ortho\" or \"forward\""}
;
LongString_0_sysvq0asl const strlit_0_I3797407990525684572_fou1hvkhq = {
  .fullLen_0 = IL64(35), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " numbers: a signal has at least one"}
;
LongString_0_sysvq0asl const strlit_0_I16176359541819970244_fou1hvkhq = {
  .fullLen_0 = IL64(48), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": it takes real numbers (fft takes complex ones)"}
;
LongString_0_sysvq0asl const strlit_0_I4977869253402468681_fou1hvkhq = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " lengths for "}
;
LongString_0_sysvq0asl const strlit_0_I11944518693805513371_fou1hvkhq = {
  .fullLen_0 = IL64(50), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " along no axis: it halves the last one it is given"}
;
LongString_0_sysvq0asl const strlit_0_I5344049636081725843_fou1hvkhq = {
  .fullLen_0 = IL64(34), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the frequencies of a transform of "}
;
LongString_0_sysvq0asl const strlit_0_I10520234568956092726_fou1hvkhq = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " numbers: it takes one or more"}
;
LongString_0_sysvq0asl const strlit_0_I3193112845085814852_fou1hvkhq = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "frequencies in "}
;
LongString_0_sysvq0asl const strlit_0_I7766896908555421502_fou1hvkhq = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": they are floats"}
;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm scaleOf_0_fou1hvkhq(string_0_sysvq0asl norm_0, NI64 n_0, NB8 back_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_0;
  result_0.fld_0 = IL64(0);
  {
    NB8 X60Qx_2 = eqQ_21_sysvq0asl(norm_0, (string_0_sysvq0asl){
      .bytes_0 = 122494420938501ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_2)) {
      {
        goto X60QL_1;}}
    ;
    NF64 X60Qx_3 = __builtin_sqrt(((NF64)n_0));
    result_0.fld_1 = ((NF64)(1.0 / X60Qx_3));}
  goto X60QL_0;
  X60QL_1: ;
  {
    NB8 X60Qx_5 = eqQ_21_sysvq0asl(norm_0, (string_0_sysvq0asl){
      .bytes_0 = 8242000096177251070ull, .more_0 = (&strlit_0_I2479296857741040516_con0ljxz8)}
    );
    if  (X60Qx_5) {
      {
        goto X60QL_4;}}
    ;
    {
      NB8 X60Qx_6 = eqQ_21_sysvq0asl(norm_0, (string_0_sysvq0asl){
        .bytes_0 = 7237954716786714119ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_6) {
        {
          goto X60QL_4;}}
      ;}
    NI64 X60Qx_7 = len_4_sysvq0asl(norm_0);
    string_0_sysvq0asl X60Qdc_1 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_7 + IL64(72))));
    add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
      .bytes_0 = 2323048637236473598ull, .more_0 = (&strlit_0_I13959102198235570438_fou1hvkhq)}
    );
    add_2_sysvq0asl((&X60Qdc_1), norm_0);
    add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
      .bytes_0 = 2333181740536832766ull, .more_0 = (&strlit_0_I8029741694567564143_fou1hvkhq)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_1);
    if  (X60QcanRaise_0) {
      result_0.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_1);
      exc_0_sysvq0asl = X60QexitExc_0;
      return result_0;}
    ;
    nimStrDestroy(X60Qdc_1);}
  goto X60QL_0;
  X60QL_4: ;
  {
    NB8 X60Qx_9 = eqQ_21_sysvq0asl(norm_0, (string_0_sysvq0asl){
      .bytes_0 = 8242000096177251070ull, .more_0 = (&strlit_0_I2479296857741040516_con0ljxz8)}
    );
    if  ((!(X60Qx_9 == back_0))) {
      {
        goto X60QL_8;}}
    ;
    result_0.fld_1 = ((NF64)(1.0 / ((NF64)n_0)));}
  goto X60QL_0;
  X60QL_8: ;
  {
    result_0.fld_1 = 1.0;}
  X60QL_0: ;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm given_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, NB8 complexNumbers_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_1;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&result_1));
  result_1.fld_0 = IL64(0);
  DType_0_dtyez3dct1 d_9 = dtype_0_bachjlq201(x_0);
  {
    NB8 X60Qx_11 = isRealFloat_0_dtyez3dct1(d_9);
    if  (X60Qx_11) {
      {
        goto X60QL_10;}}
    ;
    {
      NB8 X60Qx_12 = isComplex_0_dtyez3dct1(d_9);
      if  (X60Qx_12) {
        {
          goto X60QL_10;}}
      ;}
    Backend_0_dis5o5k5u1 X60Qx_13 = backend_1_bachjlq201(x_0);
    d_9 = fitted_0_defnmf4di(IL64(10), X60Qx_13);}
  X60QL_10: ;
  {
    if  ((!complexNumbers_0)) {
      {
        goto X60QL_14;}}
    ;
    {
      NB8 X60Qx_15 = isComplex_0_dtyez3dct1(d_9);
      if  (X60Qx_15) {
        {
          goto X60QL_14;}}
      ;}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60QcanRaise_0 = resultType_0_dtyez3dct1(d_9, IL64(11));
    if  (X60QcanRaise_0.fld_0) {
      result_1.fld_0 = X60QcanRaise_0.fld_0;
      return result_1;}
    ;
    d_9 = X60QcanRaise_0.fld_1;}
  X60QL_14: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_16 = astype_0_bachjlq201(x_0, d_9, NIM_FALSE);
  if  (X60Qx_16.fld_0) {
    result_1.fld_0 = X60Qx_16.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qx_16);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_1 = values_1_bachjlq201(X60Qx_16.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_1.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&X60QcanRaise_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qx_16);
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_1;}
  ;
  Values_0_val65rcmq1* X60Qlhs_0 = (&result_1.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_0)));
  (*X60Qlhs_0) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&X60QcanRaise_1));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qx_16);
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_1;}
ErrorCode_0_sysvq0asl turn_0_fou1hvkhq(Values_0_val65rcmq1* v_0, NI64 n_1, NI64 axis_0, Way_0_wavrzxa1x way_0, string_0_sysvq0asl norm_1, string_0_sysvq0asl name_0){
  NI64 X60Qx_17 = len_3_I12oavy1_alg6wab0a((*v_0).shape_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 k_0 = axisIndex_0_shahzjeb5(axis_0, X60Qx_17);
  if  (k_0.fld_0) {
    return k_0.fld_0;}
  ;
  NI64* X60Qx_18 = getQ_8_Ii9b88k_ans73xenm((&(*v_0).shape_0), k_0.fld_1);
  NI64 had_0 = (*X60Qx_18);
  NB8 toReal_0 = (way_0 == IL64(4));
  NI64 long_0 = n_1;
  if  (n_1 == ((NI64)(IL64(-9223372036854775807) - IL64(1)))) {
    {
      NI64 X60Qx_19;
      if  (toReal_0) {
        {
          X60Qx_19 = ((NI64)(IL64(2) * ((NI64)(had_0 - IL64(1)))));}}
      else {
        {
          X60Qx_19 = had_0;}}
      ;
      long_0 = X60Qx_19;}}
  ;
  if  (long_0 < IL64(1)) {
    {
      string_0_sysvq0asl X60Qdc_2 = dollarQ_6_Iubkifn_braz3ue8c(long_0);
      NI64 X60Qx_20 = len_4_sysvq0asl(name_0);
      NI64 X60Qx_21 = len_4_sysvq0asl(X60Qdc_2);
      string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_20 + X60Qx_21)) + IL64(39))));
      add_2_sysvq0asl((&X60Qdc_3), name_0);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I3797407990525684572_fou1hvkhq)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_3);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_3);
        nimStrDestroy(X60Qdc_2);
        exc_0_sysvq0asl = X60QexitExc_4;
        return X60QcanRaise_0;}
      ;
      nimStrDestroy(X60Qdc_3);
      nimStrDestroy(X60Qdc_2);}}
  ;
  NI64 outer_0 = IL64(1);
  NI64 inner_0 = IL64(1);
  NI64 j_0 = IL64(0);
  NI64 X60Qx_22 = len_3_I12oavy1_alg6wab0a((*v_0).shape_0);
  if  (j_0 < X60Qx_22) {
    while  (NIM_TRUE) {
      {
        if  (j_0 < k_0.fld_1) {
          {
            NI64* X60Qx_23 = getQ_8_Ii9b88kX60Qbody_0_fou1hvkhq((&(*v_0).shape_0), j_0);
            outer_0 = ((NI64)(outer_0 * (*X60Qx_23)));}}
        ;
        if  (k_0.fld_1 < j_0) {
          {
            NI64* X60Qx_24 = getQ_8_Ii9b88kX60Qbody_0_fou1hvkhq((&(*v_0).shape_0), j_0);
            inner_0 = ((NI64)(inner_0 * (*X60Qx_24)));}}
        ;
        j_0 = ((NI64)(j_0 + IL64(1)));}
      X60Qx_22 = len_3_I12oavy1_alg6wab0a((*v_0).shape_0);
      if (!(j_0 < X60Qx_22)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NB8 X60Qx_25;
  if  (way_0 == IL64(1)) {
    {
      X60Qx_25 = NIM_TRUE;}}
  else {
    {
      X60Qx_25 = toReal_0;}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_26 = scaleOf_0_fou1hvkhq(norm_1, long_0, X60Qx_25);
  if  (X60Qx_26.fld_0) {
    return X60Qx_26.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq X60Qx_27 = transformed_0_wavrzxa1x((*v_0).f_0, outer_0, had_0, inner_0, long_0, way_0, X60Qx_26.fld_1);
  if  (X60Qx_27.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_fou1hvkhq(X60Qx_27);
    exc_0_sysvq0asl = X60QexitExc_5;
    return X60Qx_27.fld_0;}
  ;
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_1 = (&(*v_0).f_0);
  seq_0_Izimvvd1_ans73xenm X60Qlhs_2 = X60Qx_27.fld_1;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_27.fld_1));
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_1));
  (*X60Qlhs_1) = X60Qlhs_2;
  NI64 X60Qx_28;
  if  (way_0 == IL64(2)) {
    {
      X60Qx_28 = ((NI64)(((NI64)(long_0 / IL64(2))) + IL64(1)));}}
  else {
    {
      X60Qx_28 = long_0;}}
  ;
  putQ_8_Ijgx1q61_bufycwoyy1((&(*v_0).shape_0), k_0.fld_1, X60Qx_28);
  if  (toReal_0) {
    {
      DType_0_dtyez3dct1 X60Qx_29 = realDType_0_dtyez3dct1((*v_0).dtype_0);
      (*v_0).dtype_0 = X60Qx_29;}}
  else {
    {
      NB8 X60Qx_30 = isComplex_0_dtyez3dct1((*v_0).dtype_0);
      if  ((!X60Qx_30)) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_31 = resultType_0_dtyez3dct1((*v_0).dtype_0, IL64(11));
          if  (X60Qx_31.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_fou1hvkhq(X60Qx_27);
            exc_0_sysvq0asl = X60QexitExc_6;
            return X60Qx_31.fld_0;}
          ;
          (*v_0).dtype_0 = X60Qx_31.fld_1;}}
      ;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_fou1hvkhq(X60Qx_27);
  exc_0_sysvq0asl = X60QexitExc_7;
  return IL64(0);}
ErrorCode_0_sysvq0asl realOnly_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, string_0_sysvq0asl name_1){
  DType_0_dtyez3dct1 X60Qx_32 = dtype_0_bachjlq201(x_1);
  NB8 X60Qx_33 = isComplex_0_dtyez3dct1(X60Qx_32);
  if  (X60Qx_33) {
    {
      DType_0_dtyez3dct1 X60Qx_34 = dtype_0_bachjlq201(x_1);
      string_0_sysvq0asl X60Qdc_4 = name_0_dtyez3dct1(X60Qx_34);
      NI64 X60Qx_35 = len_4_sysvq0asl(name_1);
      NI64 X60Qx_36 = len_4_sysvq0asl(X60Qdc_4);
      string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_35 + X60Qx_36)) + IL64(52))));
      add_2_sysvq0asl((&X60Qdc_5), name_1);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 7022273403329460990ull, .more_0 = (&strlit_0_I16176359541819970244_fou1hvkhq)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_5);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_5);
        nimStrDestroy(X60Qdc_4);
        exc_0_sysvq0asl = X60QexitExc_8;
        return X60QcanRaise_0;}
      ;
      nimStrDestroy(X60Qdc_5);
      nimStrDestroy(X60Qdc_4);}}
  ;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fft_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, NI64 n_2, NI64 axis_1, string_0_sysvq0asl norm_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3 = (&(*(&result_3)).fld_1);
        {
          (*destX60Qh_3) = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_3.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_2 = given_0_fou1hvkhq(x_2, NIM_FALSE);
  if  (v_2.fld_0) {
    result_3.fld_0 = v_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_2)).fld_1));
        returnLabelX60Qh_6: ;}}
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_3;}
  ;
  Way_0_wavrzxa1x X60Qx_37;
  NB8 X60Qx_38 = isComplex_0_dtyez3dct1(v_2.fld_1.dtype_0);
  if  (X60Qx_38) {
    {
      X60Qx_37 = IL64(0);}}
  else {
    {
      X60Qx_37 = IL64(3);}}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = turn_0_fou1hvkhq((&v_2.fld_1), n_2, axis_1, X60Qx_37, norm_2, (string_0_sysvq0asl){
    .bytes_0 = 1952867843ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_3.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_2)).fld_1));
        returnLabelX60Qh_8: ;}}
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_3;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_39 = backend_1_bachjlq201(x_2);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_2.fld_1), X60Qx_39);
  if  (X60QcanRaise_1.fld_0) {
    result_3.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_11 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_11) {
              NB8 X60QxX60Qh_12 = arcDec_0_sysvq0asl((&(*destX60Qh_11).r_00));
              if  (X60QxX60Qh_12) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_11).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_11);}
              ;}
            ;
            returnLabelX60Qh_13: ;}}
        returnLabelX60Qh_10: ;}}
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_2)).fld_1));
        returnLabelX60Qh_15: ;}}
    exc_0_sysvq0asl = X60QexitExc_11;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_3 = (&result_3.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_16 = (*X60Qlhs_3);
    {
      if  (destX60Qh_16) {
        NB8 X60QxX60Qh_17 = arcDec_0_sysvq0asl((&(*destX60Qh_16).r_00));
        if  (X60QxX60Qh_17) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_16).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_16);}
        ;}
      ;
      returnLabelX60Qh_18: ;}}
  (*X60Qlhs_3) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_19 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_19) = NIM_NIL;
      returnLabelX60Qh_20: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_23 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_23) {
            NB8 X60QxX60Qh_24 = arcDec_0_sysvq0asl((&(*destX60Qh_23).r_00));
            if  (X60QxX60Qh_24) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_23).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_23);}
            ;}
          ;
          returnLabelX60Qh_25: ;}}
      returnLabelX60Qh_22: ;}}
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_2)).fld_1));
      returnLabelX60Qh_27: ;}}
  exc_0_sysvq0asl = X60QexitExc_12;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ifft_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, NI64 n_3, NI64 axis_2, string_0_sysvq0asl norm_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_4;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_30 = (&(*(&result_4)).fld_1);
        {
          (*destX60Qh_30) = NIM_NIL;
          returnLabelX60Qh_31: ;}}
      returnLabelX60Qh_29: ;}}
  result_4.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_3 = given_0_fou1hvkhq(x_3, NIM_TRUE);
  if  (v_3.fld_0) {
    result_4.fld_0 = v_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_3)).fld_1));
        returnLabelX60Qh_33: ;}}
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_4;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = turn_0_fou1hvkhq((&v_3.fld_1), n_3, axis_2, IL64(1), norm_3, (string_0_sysvq0asl){
    .bytes_0 = 499934193924ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_4.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_3)).fld_1));
        returnLabelX60Qh_35: ;}}
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_4;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_40 = backend_1_bachjlq201(x_3);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_3.fld_1), X60Qx_40);
  if  (X60QcanRaise_1.fld_0) {
    result_4.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_38 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_38) {
              NB8 X60QxX60Qh_39 = arcDec_0_sysvq0asl((&(*destX60Qh_38).r_00));
              if  (X60QxX60Qh_39) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_38).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_38);}
              ;}
            ;
            returnLabelX60Qh_40: ;}}
        returnLabelX60Qh_37: ;}}
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_3)).fld_1));
        returnLabelX60Qh_42: ;}}
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_4.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_43 = (*X60Qlhs_4);
    {
      if  (destX60Qh_43) {
        NB8 X60QxX60Qh_44 = arcDec_0_sysvq0asl((&(*destX60Qh_43).r_00));
        if  (X60QxX60Qh_44) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_43).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_43);}
        ;}
      ;
      returnLabelX60Qh_45: ;}}
  (*X60Qlhs_4) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_46 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_46) = NIM_NIL;
      returnLabelX60Qh_47: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_50 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_50) {
            NB8 X60QxX60Qh_51 = arcDec_0_sysvq0asl((&(*destX60Qh_50).r_00));
            if  (X60QxX60Qh_51) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_50).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_50);}
            ;}
          ;
          returnLabelX60Qh_52: ;}}
      returnLabelX60Qh_49: ;}}
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_3)).fld_1));
      returnLabelX60Qh_54: ;}}
  exc_0_sysvq0asl = X60QexitExc_16;
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rfft_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, NI64 n_4, NI64 axis_3, string_0_sysvq0asl norm_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_57 = (&(*(&result_5)).fld_1);
        {
          (*destX60Qh_57) = NIM_NIL;
          returnLabelX60Qh_58: ;}}
      returnLabelX60Qh_56: ;}}
  result_5.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = realOnly_0_fou1hvkhq(x_4, (string_0_sysvq0asl){
    .bytes_0 = 499934196228ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_5.fld_0 = X60QcanRaise_0;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_4 = given_0_fou1hvkhq(x_4, NIM_FALSE);
  if  (v_4.fld_0) {
    result_5.fld_0 = v_4.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_4)).fld_1));
        returnLabelX60Qh_60: ;}}
    exc_0_sysvq0asl = X60QexitExc_17;
    return result_5;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = turn_0_fou1hvkhq((&v_4.fld_1), n_4, axis_3, IL64(2), norm_4, (string_0_sysvq0asl){
    .bytes_0 = 499934196228ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_1) {
    result_5.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_4)).fld_1));
        returnLabelX60Qh_62: ;}}
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_5;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_41 = backend_1_bachjlq201(x_4);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = asarray_0_bachjlq201((&v_4.fld_1), X60Qx_41);
  if  (X60QcanRaise_2.fld_0) {
    result_5.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_65 = X60QcanRaise_2.fld_1;
          {
            if  (destX60Qh_65) {
              NB8 X60QxX60Qh_66 = arcDec_0_sysvq0asl((&(*destX60Qh_65).r_00));
              if  (X60QxX60Qh_66) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_65).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_65);}
              ;}
            ;
            returnLabelX60Qh_67: ;}}
        returnLabelX60Qh_64: ;}}
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_4)).fld_1));
        returnLabelX60Qh_69: ;}}
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_5 = (&result_5.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_70 = (*X60Qlhs_5);
    {
      if  (destX60Qh_70) {
        NB8 X60QxX60Qh_71 = arcDec_0_sysvq0asl((&(*destX60Qh_70).r_00));
        if  (X60QxX60Qh_71) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_70).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_70);}
        ;}
      ;
      returnLabelX60Qh_72: ;}}
  (*X60Qlhs_5) = X60QcanRaise_2.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_73 = (&X60QcanRaise_2.fld_1);
    {
      (*destX60Qh_73) = NIM_NIL;
      returnLabelX60Qh_74: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_77 = X60QcanRaise_2.fld_1;
        {
          if  (destX60Qh_77) {
            NB8 X60QxX60Qh_78 = arcDec_0_sysvq0asl((&(*destX60Qh_77).r_00));
            if  (X60QxX60Qh_78) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_77).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_77);}
            ;}
          ;
          returnLabelX60Qh_79: ;}}
      returnLabelX60Qh_76: ;}}
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_4)).fld_1));
      returnLabelX60Qh_81: ;}}
  exc_0_sysvq0asl = X60QexitExc_20;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm irfft_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, NI64 n_5, NI64 axis_4, string_0_sysvq0asl norm_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_6;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_84 = (&(*(&result_6)).fld_1);
        {
          (*destX60Qh_84) = NIM_NIL;
          returnLabelX60Qh_85: ;}}
      returnLabelX60Qh_83: ;}}
  result_6.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_5 = given_0_fou1hvkhq(x_5, NIM_TRUE);
  if  (v_5.fld_0) {
    result_6.fld_0 = v_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_5)).fld_1));
        returnLabelX60Qh_87: ;}}
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_6;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = turn_0_fou1hvkhq((&v_5.fld_1), n_5, axis_4, IL64(4), norm_5, (string_0_sysvq0asl){
    .bytes_0 = 127983154260229ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_6.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_5)).fld_1));
        returnLabelX60Qh_89: ;}}
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_6;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_42 = backend_1_bachjlq201(x_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_5.fld_1), X60Qx_42);
  if  (X60QcanRaise_1.fld_0) {
    result_6.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_92 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_92) {
              NB8 X60QxX60Qh_93 = arcDec_0_sysvq0asl((&(*destX60Qh_92).r_00));
              if  (X60QxX60Qh_93) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_92).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_92);}
              ;}
            ;
            returnLabelX60Qh_94: ;}}
        returnLabelX60Qh_91: ;}}
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_5)).fld_1));
        returnLabelX60Qh_96: ;}}
    exc_0_sysvq0asl = X60QexitExc_23;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_6 = (&result_6.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_97 = (*X60Qlhs_6);
    {
      if  (destX60Qh_97) {
        NB8 X60QxX60Qh_98 = arcDec_0_sysvq0asl((&(*destX60Qh_97).r_00));
        if  (X60QxX60Qh_98) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_97).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_97);}
        ;}
      ;
      returnLabelX60Qh_99: ;}}
  (*X60Qlhs_6) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_100 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_100) = NIM_NIL;
      returnLabelX60Qh_101: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_104 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_104) {
            NB8 X60QxX60Qh_105 = arcDec_0_sysvq0asl((&(*destX60Qh_104).r_00));
            if  (X60QxX60Qh_105) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_104).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_104);}
            ;}
          ;
          returnLabelX60Qh_106: ;}}
      returnLabelX60Qh_103: ;}}
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_5)).fld_1));
      returnLabelX60Qh_108: ;}}
  exc_0_sysvq0asl = X60QexitExc_24;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm hfft_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NI64 n_6, NI64 axis_5, string_0_sysvq0asl norm_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_9;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_125 = (&(*(&result_9)).fld_1);
        {
          (*destX60Qh_125) = NIM_NIL;
          returnLabelX60Qh_126: ;}}
      returnLabelX60Qh_124: ;}}
  result_9.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_6 = given_0_fou1hvkhq(x_6, NIM_TRUE);
  if  (v_6.fld_0) {
    result_9.fld_0 = v_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_6)).fld_1));
        returnLabelX60Qh_128: ;}}
    exc_0_sysvq0asl = X60QexitExc_25;
    return result_9;}
  ;
  {
    Values_0_val65rcmq1* vX60Qh_129 = (&v_6.fld_1);
    {
      NB8 X60QxX60Qh_130 = isComplex_0_dtyez3dct1((*vX60Qh_129).dtype_0);
      if  (X60QxX60Qh_130) {
        {
          NI64 kX60Qh_131 = IL64(1);
          NI64 X60QxX60Qh_132;
          {
            {
              X60QxX60Qh_132 = (*vX60Qh_129).f_0.len_0;
              returnLabelX60Qh_138: ;}}
          if  (kX60Qh_131 < X60QxX60Qh_132) {
            while  (NIM_TRUE) {
              {
                NF64* X60QxX60Qh_133;
                {
                  {
                    X60QxX60Qh_133 = (&(*(&(*vX60Qh_129).f_0)).data_0[kX60Qh_131]);
                    returnLabelX60Qh_142: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm* sX60QbX60Qh_143 = (&(*vX60Qh_129).f_0);
                  NF64 elemX60QbX60Qh_145 = ((NF64)- (*X60QxX60Qh_133));
                  {
                    (*sX60QbX60Qh_143).data_0[kX60Qh_131] = elemX60QbX60Qh_145;
                    returnLabelX60Qh_146: ;}}
                kX60Qh_131 = ((NI64)(kX60Qh_131 + IL64(2)));}
              {
                {
                  X60QxX60Qh_132 = (*vX60Qh_129).f_0.len_0;
                  returnLabelX60Qh_149: ;}}
              if (!(kX60Qh_131 < X60QxX60Qh_132)) break;}}
          ;
          XC2QXB4QlxX60Qh_134: ;}}
      ;
      returnLabelX60Qh_135: ;}}
  string_0_sysvq0asl X60Qx_48;
  {
    {
      nimStrWasMoved((&X60Qx_48));
      NB8 X60QxX60Qh_152 = eqQ_21_sysvq0asl(norm_7, (string_0_sysvq0asl){
        .bytes_0 = 8242000096177251070ull, .more_0 = (&strlit_0_I2479296857741040516_con0ljxz8)}
      );
      if  (X60QxX60Qh_152) {
        {
          X60Qx_48 = (string_0_sysvq0asl){
            .bytes_0 = 7237954716786714119ull, .more_0 = NIM_NIL}
          ;}}
      else {
        {
          NB8 X60QxX60Qh_153 = eqQ_21_sysvq0asl(norm_7, (string_0_sysvq0asl){
            .bytes_0 = 7237954716786714119ull, .more_0 = NIM_NIL}
          );
          if  (X60QxX60Qh_153) {
            {
              X60Qx_48 = (string_0_sysvq0asl){
                .bytes_0 = 8242000096177251070ull, .more_0 = (&strlit_0_I2479296857741040516_con0ljxz8)}
              ;}}
          else {
            {
              X60Qx_48 = nimStrDup(norm_7);}}
          ;}}
      ;
      returnLabelX60Qh_154: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = turn_0_fou1hvkhq((&v_6.fld_1), n_6, axis_5, IL64(4), X60Qx_48, (string_0_sysvq0asl){
    .bytes_0 = 499934193668ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_9.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qx_48);
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_6)).fld_1));
        returnLabelX60Qh_156: ;}}
    exc_0_sysvq0asl = X60QexitExc_26;
    return result_9;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_49 = backend_1_bachjlq201(x_6);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_6.fld_1), X60Qx_49);
  if  (X60QcanRaise_1.fld_0) {
    result_9.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_159 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_159) {
              NB8 X60QxX60Qh_160 = arcDec_0_sysvq0asl((&(*destX60Qh_159).r_00));
              if  (X60QxX60Qh_160) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_159).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_159);}
              ;}
            ;
            returnLabelX60Qh_161: ;}}
        returnLabelX60Qh_158: ;}}
    nimStrDestroy(X60Qx_48);
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_6)).fld_1));
        returnLabelX60Qh_163: ;}}
    exc_0_sysvq0asl = X60QexitExc_27;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&result_9.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_164 = (*X60Qlhs_7);
    {
      if  (destX60Qh_164) {
        NB8 X60QxX60Qh_165 = arcDec_0_sysvq0asl((&(*destX60Qh_164).r_00));
        if  (X60QxX60Qh_165) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_164).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_164);}
        ;}
      ;
      returnLabelX60Qh_166: ;}}
  (*X60Qlhs_7) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_167 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_167) = NIM_NIL;
      returnLabelX60Qh_168: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_171 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_171) {
            NB8 X60QxX60Qh_172 = arcDec_0_sysvq0asl((&(*destX60Qh_171).r_00));
            if  (X60QxX60Qh_172) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_171).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_171);}
            ;}
          ;
          returnLabelX60Qh_173: ;}}
      returnLabelX60Qh_170: ;}}
  nimStrDestroy(X60Qx_48);
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_6)).fld_1));
      returnLabelX60Qh_175: ;}}
  exc_0_sysvq0asl = X60QexitExc_28;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ihfft_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7, NI64 n_7, NI64 axis_6, string_0_sysvq0asl norm_8){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_10;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_178 = (&(*(&result_10)).fld_1);
        {
          (*destX60Qh_178) = NIM_NIL;
          returnLabelX60Qh_179: ;}}
      returnLabelX60Qh_177: ;}}
  result_10.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = realOnly_0_fou1hvkhq(x_7, (string_0_sysvq0asl){
    .bytes_0 = 127983153604869ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_10.fld_0 = X60QcanRaise_0;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_7 = given_0_fou1hvkhq(x_7, NIM_FALSE);
  if  (v_7.fld_0) {
    result_10.fld_0 = v_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_7)).fld_1));
        returnLabelX60Qh_181: ;}}
    exc_0_sysvq0asl = X60QexitExc_29;
    return result_10;}
  ;
  string_0_sysvq0asl X60Qx_50;
  {
    {
      nimStrWasMoved((&X60Qx_50));
      NB8 X60QxX60Qh_184 = eqQ_21_sysvq0asl(norm_8, (string_0_sysvq0asl){
        .bytes_0 = 8242000096177251070ull, .more_0 = (&strlit_0_I2479296857741040516_con0ljxz8)}
      );
      if  (X60QxX60Qh_184) {
        {
          X60Qx_50 = (string_0_sysvq0asl){
            .bytes_0 = 7237954716786714119ull, .more_0 = NIM_NIL}
          ;}}
      else {
        {
          NB8 X60QxX60Qh_185 = eqQ_21_sysvq0asl(norm_8, (string_0_sysvq0asl){
            .bytes_0 = 7237954716786714119ull, .more_0 = NIM_NIL}
          );
          if  (X60QxX60Qh_185) {
            {
              X60Qx_50 = (string_0_sysvq0asl){
                .bytes_0 = 8242000096177251070ull, .more_0 = (&strlit_0_I2479296857741040516_con0ljxz8)}
              ;}}
          else {
            {
              X60Qx_50 = nimStrDup(norm_8);}}
          ;}}
      ;
      returnLabelX60Qh_186: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = turn_0_fou1hvkhq((&v_7.fld_1), n_7, axis_6, IL64(2), X60Qx_50, (string_0_sysvq0asl){
    .bytes_0 = 127983153604869ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_1) {
    result_10.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qx_50);
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_7)).fld_1));
        returnLabelX60Qh_188: ;}}
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_10;}
  ;
  {
    Values_0_val65rcmq1* vX60Qh_189 = (&v_7.fld_1);
    {
      NB8 X60QxX60Qh_190 = isComplex_0_dtyez3dct1((*vX60Qh_189).dtype_0);
      if  (X60QxX60Qh_190) {
        {
          NI64 kX60Qh_191 = IL64(1);
          NI64 X60QxX60Qh_192;
          {
            {
              X60QxX60Qh_192 = (*vX60Qh_189).f_0.len_0;
              returnLabelX60Qh_198: ;}}
          if  (kX60Qh_191 < X60QxX60Qh_192) {
            while  (NIM_TRUE) {
              {
                NF64* X60QxX60Qh_193;
                {
                  {
                    X60QxX60Qh_193 = (&(*(&(*vX60Qh_189).f_0)).data_0[kX60Qh_191]);
                    returnLabelX60Qh_202: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm* sX60QbX60Qh_203 = (&(*vX60Qh_189).f_0);
                  NF64 elemX60QbX60Qh_205 = ((NF64)- (*X60QxX60Qh_193));
                  {
                    (*sX60QbX60Qh_203).data_0[kX60Qh_191] = elemX60QbX60Qh_205;
                    returnLabelX60Qh_206: ;}}
                kX60Qh_191 = ((NI64)(kX60Qh_191 + IL64(2)));}
              {
                {
                  X60QxX60Qh_192 = (*vX60Qh_189).f_0.len_0;
                  returnLabelX60Qh_209: ;}}
              if (!(kX60Qh_191 < X60QxX60Qh_192)) break;}}
          ;
          XC2QXB4QlxX60Qh_194: ;}}
      ;
      returnLabelX60Qh_195: ;}}
  Backend_0_dis5o5k5u1 X60Qx_51 = backend_1_bachjlq201(x_7);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = asarray_0_bachjlq201((&v_7.fld_1), X60Qx_51);
  if  (X60QcanRaise_2.fld_0) {
    result_10.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_212 = X60QcanRaise_2.fld_1;
          {
            if  (destX60Qh_212) {
              NB8 X60QxX60Qh_213 = arcDec_0_sysvq0asl((&(*destX60Qh_212).r_00));
              if  (X60QxX60Qh_213) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_212).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_212);}
              ;}
            ;
            returnLabelX60Qh_214: ;}}
        returnLabelX60Qh_211: ;}}
    nimStrDestroy(X60Qx_50);
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_7)).fld_1));
        returnLabelX60Qh_216: ;}}
    exc_0_sysvq0asl = X60QexitExc_31;
    return result_10;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&result_10.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_217 = (*X60Qlhs_8);
    {
      if  (destX60Qh_217) {
        NB8 X60QxX60Qh_218 = arcDec_0_sysvq0asl((&(*destX60Qh_217).r_00));
        if  (X60QxX60Qh_218) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_217).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_217);}
        ;}
      ;
      returnLabelX60Qh_219: ;}}
  (*X60Qlhs_8) = X60QcanRaise_2.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_220 = (&X60QcanRaise_2.fld_1);
    {
      (*destX60Qh_220) = NIM_NIL;
      returnLabelX60Qh_221: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_224 = X60QcanRaise_2.fld_1;
        {
          if  (destX60Qh_224) {
            NB8 X60QxX60Qh_225 = arcDec_0_sysvq0asl((&(*destX60Qh_224).r_00));
            if  (X60QxX60Qh_225) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_224).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_224);}
            ;}
          ;
          returnLabelX60Qh_226: ;}}
      returnLabelX60Qh_223: ;}}
  nimStrDestroy(X60Qx_50);
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_7)).fld_1));
      returnLabelX60Qh_228: ;}}
  exc_0_sysvq0asl = X60QexitExc_32;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm overAxes_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_9, seq_0_Iotb7mc_alg6wab0a s_0, seq_0_Iotb7mc_alg6wab0a axes_0, NB8 back_1, NB8 halved_0, string_0_sysvq0asl norm_9, string_0_sysvq0asl name_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_12;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((&result_12));
  result_12.fld_0 = IL64(0);
  {
    NI64 X60Qx_56 = len_3_I12oavy1_alg6wab0a(s_0);
    if  ((!(IL64(0) < X60Qx_56))) {
      {
        goto X60QL_55;}}
    ;
    {
      NI64 X60Qx_57 = len_3_I12oavy1_alg6wab0a(s_0);
      NI64 X60Qx_58 = len_3_I12oavy1_alg6wab0a(axes_0);
      if  (X60Qx_57 == X60Qx_58) {
        {
          goto X60QL_55;}}
      ;}
    NI64 X60Qx_59 = len_3_I12oavy1_alg6wab0a(s_0);
    string_0_sysvq0asl X60Qdc_6 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_59);
    NI64 X60Qx_60 = len_3_I12oavy1_alg6wab0a(axes_0);
    string_0_sysvq0asl X60Qdc_7 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_60);
    NI64 X60Qx_61 = len_4_sysvq0asl(name_2);
    NI64 X60Qx_62 = len_4_sysvq0asl(X60Qdc_6);
    NI64 X60Qx_63 = len_4_sysvq0asl(X60Qdc_7);
    string_0_sysvq0asl X60Qdc_8 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_61 + X60Qx_62)) + X60Qx_63)) + IL64(24))));
    add_2_sysvq0asl((&X60Qdc_8), name_2);
    add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
      .bytes_0 = 9122048449650694ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_8), X60Qdc_6);
    add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
      .bytes_0 = 7526754601088590078ull, .more_0 = (&strlit_0_I4977869253402468681_fou1hvkhq)}
    );
    add_2_sysvq0asl((&X60Qdc_8), X60Qdc_7);
    add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
      .bytes_0 = 126879648522245ull, .more_0 = NIM_NIL}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_8);
    if  (X60QcanRaise_0) {
      result_12.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_8);
      nimStrDestroy(X60Qdc_7);
      nimStrDestroy(X60Qdc_6);
      exc_0_sysvq0asl = X60QexitExc_33;
      return result_12;}
    ;
    nimStrDestroy(X60Qdc_8);
    nimStrDestroy(X60Qdc_7);
    nimStrDestroy(X60Qdc_6);}
  X60QL_55: ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_64 = toOpenArray_1_I0f1kd4_ans73xenm((&axes_0));
  NI64 X60Qx_65 = ndim_0_funtz6gny(x_9);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 X60Qx_66 = axesOf_0_shahzjeb5(X60Qx_64, X60Qx_65);
  if  (X60Qx_66.fld_0) {
    result_12.fld_0 = X60Qx_66.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
    exc_0_sysvq0asl = X60QexitExc_34;
    return result_12;}
  ;
  NI64 X60Qx_67 = len_3_I12oavy1_alg6wab0a(axes_0);
  if  (X60Qx_67 == IL64(0)) {
    {
      if  (halved_0) {
        {
          string_0_sysvq0asl X60Qx_68 = ampQ_3_sysvq0asl(name_2, (string_0_sysvq0asl){
            .bytes_0 = 2334956356653621502ull, .more_0 = (&strlit_0_I11944518693805513371_fou1hvkhq)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_68);
          if  (X60QcanRaise_1) {
            result_12.fld_0 = X60QcanRaise_1;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qx_68);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
            exc_0_sysvq0asl = X60QexitExc_35;
            return result_12;}
          ;
          nimStrDestroy(X60Qx_68);}}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_69 = copy_0_bachjlq201(x_9);
      if  (X60Qx_69.fld_0) {
        result_12.fld_0 = X60Qx_69.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
        exc_0_sysvq0asl = X60QexitExc_36;
        return result_12;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_69.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((&X60Qx_69.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(result_12);
      result_12 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_9}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qx_69);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
      exc_0_sysvq0asl = X60QexitExc_37;
      return result_12;}}
  ;
  NB8 X60Qx_70;
  if  (back_1) {
    {
      X60Qx_70 = NIM_TRUE;}}
  else {
    {
      X60Qx_70 = (!halved_0);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_8 = given_0_fou1hvkhq(x_9, X60Qx_70);
  if  (v_8.fld_0) {
    result_12.fld_0 = v_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_8));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_12;}
  ;
  NI64 X60Qx_71 = len_3_I12oavy1_alg6wab0a(axes_0);
  NI64 last_1 = ((NI64)(X60Qx_71 - IL64(1)));
  if  ((!halved_0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  (back_1) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NI64 X60Qx_72;
    NI64 X60Qx_73 = len_3_I12oavy1_alg6wab0a(s_0);
    if  (IL64(0) < X60Qx_73) {
      {
        NI64* X60Qx_74 = getQ_8_Ii9b88k_ans73xenm((&s_0), last_1);
        X60Qx_72 = (*X60Qx_74);}}
    else {
      {
        X60Qx_72 = ((NI64)(IL64(-9223372036854775807) - IL64(1)));}}
    ;
    NI64* X60Qx_75 = getQ_8_Ii9b88kX60Qbody_0_fou1hvkhq((&axes_0), last_1);
    ErrorCode_0_sysvq0asl X60QcanRaise_2 = turn_0_fou1hvkhq((&v_8.fld_1), X60Qx_72, (*X60Qx_75), IL64(2), norm_9, name_2);
    if  (X60QcanRaise_2) {
      result_12.fld_0 = X60QcanRaise_2;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_8));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
      exc_0_sysvq0asl = X60QexitExc_39;
      return result_12;}
    ;}
  XC2QXB4Qce_2: ;
  NI64 X60Qx_76;
  if  (halved_0) {
    {
      X60Qx_76 = ((NI64)(last_1 - IL64(1)));}}
  else {
    {
      X60Qx_76 = last_1;}}
  ;
  NI64 k_3 = X60Qx_76;
  if  (IL64(0) <= k_3) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_77;
        NI64 X60Qx_78 = len_3_I12oavy1_alg6wab0a(s_0);
        if  (IL64(0) < X60Qx_78) {
          {
            NI64* X60Qx_79 = getQ_8_Ii9b88k_ans73xenm((&s_0), k_3);
            X60Qx_77 = (*X60Qx_79);}}
        else {
          {
            X60Qx_77 = ((NI64)(IL64(-9223372036854775807) - IL64(1)));}}
        ;
        NI64* X60Qx_80 = getQ_8_Ii9b88kX60Qbody_0_fou1hvkhq((&axes_0), k_3);
        Way_0_wavrzxa1x X60Qx_81;
        if  (back_1) {
          {
            X60Qx_81 = IL64(1);}}
        else {
          {
            X60Qx_81 = IL64(0);}}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_3 = turn_0_fou1hvkhq((&v_8.fld_1), X60Qx_77, (*X60Qx_80), X60Qx_81, norm_9, name_2);
        if  (X60QcanRaise_3) {
          result_12.fld_0 = X60QcanRaise_3;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_8));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
          exc_0_sysvq0asl = X60QexitExc_40;
          return result_12;}
        ;
        k_3 = ((NI64)(k_3 - IL64(1)));}
      if (!(IL64(0) <= k_3)) break;}}
  ;
  XC2QXB4Qlx_4: ;
  if  ((!halved_0)) {
    goto XC2QXB4Qce_7;}
  ;
  XC2QXB4Qcz_8: ;
  if  ((!back_1)) {
    goto XC2QXB4Qce_7;}
  ;
  XC2QXB4Qct_6: ;
  {
    NI64 X60Qx_82;
    NI64 X60Qx_83 = len_3_I12oavy1_alg6wab0a(s_0);
    if  (IL64(0) < X60Qx_83) {
      {
        NI64* X60Qx_84 = getQ_8_Ii9b88k_ans73xenm((&s_0), last_1);
        X60Qx_82 = (*X60Qx_84);}}
    else {
      {
        X60Qx_82 = ((NI64)(IL64(-9223372036854775807) - IL64(1)));}}
    ;
    NI64* X60Qx_85 = getQ_8_Ii9b88kX60Qbody_0_fou1hvkhq((&axes_0), last_1);
    ErrorCode_0_sysvq0asl X60QcanRaise_4 = turn_0_fou1hvkhq((&v_8.fld_1), X60Qx_82, (*X60Qx_85), IL64(4), norm_9, name_2);
    if  (X60QcanRaise_4) {
      result_12.fld_0 = X60QcanRaise_4;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_8));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
      exc_0_sysvq0asl = X60QexitExc_41;
      return result_12;}
    ;}
  XC2QXB4Qce_7: ;
  Backend_0_dis5o5k5u1 X60Qx_86 = backend_1_bachjlq201(x_9);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_5 = asarray_0_bachjlq201((&v_8.fld_1), X60Qx_86);
  if  (X60QcanRaise_5.fld_0) {
    result_12.fld_0 = X60QcanRaise_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_8));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
    exc_0_sysvq0asl = X60QexitExc_42;
    return result_12;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&result_12.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((*X60Qlhs_10));
  (*X60Qlhs_10) = X60QcanRaise_5.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((&X60QcanRaise_5.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_8));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qx_66);
  exc_0_sysvq0asl = X60QexitExc_43;
  return result_12;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fftn_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_10, string_0_sysvq0asl norm_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_14;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_294 = (&(*(&result_14)).fld_1);
        {
          (*destX60Qh_294) = NIM_NIL;
          returnLabelX60Qh_295: ;}}
      returnLabelX60Qh_293: ;}}
  result_14.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_87;
  {
    {
      X60Qx_87 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_301: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_88;
  {
    {
      {
        {
          (*(&X60Qx_88)).len_0 = IL64(0);
          (*(&X60Qx_88)).data_0 = NIM_NIL;
          returnLabelX60Qh_317: ;}}
      {
        {
          X60Qx_88 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_323: ;}}
      NI64 X60QxX60Qh_311;
      {
        {
          X60QxX60Qh_311 = X60Qx_88.len_0;
          returnLabelX60Qh_333: ;}}
      NI64 X60QxX60Qh_312 = ndim_0_funtz6gny(x_10);
      if  (X60QxX60Qh_311 < X60QxX60Qh_312) {
        while  (NIM_TRUE) {
          {
            NI64 X60QxX60Qh_313;
            {
              {
                X60QxX60Qh_313 = X60Qx_88.len_0;
                returnLabelX60Qh_336: ;}}
            {
              {
                NB8 fencedX60Qh_339;
                {
                  {
                    fencedX60Qh_339 = NIM_FALSE;
                    returnLabelX60Qh_348: ;}}
                NI64 LX60Qh_340 = (*(&X60Qx_88)).len_0;
                {
                  NI64 X60QxX60Qh_341;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_349 = (*(&X60Qx_88));
                    {
                      if  ((!(sX60Qh_349.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_352 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_349.data_0)));
                          X60QxX60Qh_341 = X60QxX60Qh_352;}}
                      else {
                        {
                          X60QxX60Qh_341 = IL64(0);}}
                      ;
                      returnLabelX60Qh_353: ;}}
                  if  ((!(X60QxX60Qh_341 < ((NI64)(((NI64)(LX60Qh_340 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_343;}
                  ;
                  {
                    NB8 X60QxX60Qh_342;
                    {
                      {
                        NI64 X60QxX60Qh_357;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_364 = (*(&X60Qx_88));
                          {
                            if  ((!(sX60Qh_364.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_367 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_364.data_0)));
                                X60QxX60Qh_357 = X60QxX60Qh_367;}}
                            else {
                              {
                                X60QxX60Qh_357 = IL64(0);}}
                            ;
                            returnLabelX60Qh_368: ;}}
                        NI64 oldCapX60Qh_358 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_357, sizeof(NI64)));
                        NI64 newCapX60Qh_359 = recalcCap_0_sysvq0asl(oldCapX60Qh_358, IL64(1));
                        NI64 memSizeX60Qh_360;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_371;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_359, sizeof(NI64), &X60QconstRefTempX60Qh_371);
                            memSizeX60Qh_360 = X60QconstRefTempX60Qh_371;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_373;}
                            ;
                            XC2QXB4QczX60Qh_372: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_359))) {
                              goto XC2QXB4QceX60Qh_374;}
                            ;
                            XC2QXB4QctX60Qh_373: ;
                            {
                              memSizeX60Qh_360 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_374: ;
                            returnLabelX60Qh_375: ;}}
                        void* X60QxX60Qh_361 = realloc_1_sysvq0asl(((void*)((void*)(*(&X60Qx_88)).data_0)), memSizeX60Qh_360);
                        NI64* pX60Qh_362 = ((NI64*)X60QxX60Qh_361);
                        if  (pX60Qh_362 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_360);
                          X60QxX60Qh_342 = NIM_FALSE;}
                        else {
                          (*(&X60Qx_88)).data_0 = pX60Qh_362;
                          X60QxX60Qh_342 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_363: ;}}
                    if  (X60QxX60Qh_342) {
                      goto X60QLX60Qh_343;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_339);}
                goto X60QLX60Qh_345;
                X60QLX60Qh_343: ;
                {
                  (*(&X60Qx_88)).data_0[LX60Qh_340] = X60QxX60Qh_313;
                  NI64* X60QdesugarX60Qh_344 = (&(*(&X60Qx_88)).len_0);
                  (*X60QdesugarX60Qh_344) = ((NI64)((*X60QdesugarX60Qh_344) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_339);}
                X60QLX60Qh_345: ;
                returnLabelX60Qh_346: ;}}}
          {
            {
              X60QxX60Qh_311 = X60Qx_88.len_0;
              returnLabelX60Qh_378: ;}}
          X60QxX60Qh_312 = ndim_0_funtz6gny(x_10);
          if (!(X60QxX60Qh_311 < X60QxX60Qh_312)) break;}}
      ;
      XC2QXB4QlxX60Qh_314: ;
      returnLabelX60Qh_315: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = overAxes_0_fou1hvkhq(x_10, X60Qx_87, X60Qx_88, NIM_FALSE, NIM_FALSE, norm_10, (string_0_sysvq0asl){
    .bytes_0 = 474399270404ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0.fld_0) {
    result_14.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_381 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_381) {
              NB8 X60QxX60Qh_382 = arcDec_0_sysvq0asl((&(*destX60Qh_381).r_00));
              if  (X60QxX60Qh_382) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_381).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_381);}
              ;}
            ;
            returnLabelX60Qh_383: ;}}
        returnLabelX60Qh_380: ;}}
    {
      {
        if  ((!(X60Qx_88.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_385 = IL64(0);
            XC2QXB4QlxX60Qh_386: ;
            NB8 fencedX60Qh_387;
            {
              {
                fencedX60Qh_387 = NIM_FALSE;
                returnLabelX60Qh_390: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_88.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_387);}}
        ;
        returnLabelX60Qh_388: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
    exc_0_sysvq0asl = X60QexitExc_44;
    return result_14;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_14.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((*X60Qlhs_11));
  (*X60Qlhs_11) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_391 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_391) = NIM_NIL;
      returnLabelX60Qh_392: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_0.fld_1);
      returnLabelX60Qh_394: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_88);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
  exc_0_sysvq0asl = X60QexitExc_45;
  return result_14;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fftn_1_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_11, openArray_0_Ij9i6zj_alg6wab0a axes_1, string_0_sysvq0asl norm_11){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_15;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_397 = (&(*(&result_15)).fld_1);
        {
          (*destX60Qh_397) = NIM_NIL;
          returnLabelX60Qh_398: ;}}
      returnLabelX60Qh_396: ;}}
  result_15.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_89;
  {
    {
      X60Qx_89 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_404: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_90;
  {
    {
      {
        NI64 sizeX60Qh_421 = axes_1.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_421))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_421 == IL64(0)) {
                X60Qx_90 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_421, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_426;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_432;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_421, sizeof(NI64), &X60QconstRefTempX60Qh_432);
                    memSizeX60Qh_426 = X60QconstRefTempX60Qh_432;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_434;}
                    ;
                    XC2QXB4QczX60Qh_433: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_421))) {
                      goto XC2QXB4QceX60Qh_435;}
                    ;
                    XC2QXB4QctX60Qh_434: ;
                    {
                      memSizeX60Qh_426 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_435: ;
                    returnLabelX60Qh_436: ;}}
                void* X60QxX60Qh_427 = alloc_1_sysvq0asl(memSizeX60Qh_426);
                X60Qx_90 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_421, .data_0 = ((NI64*)X60QxX60Qh_427)}
                ;
                if  ((!(X60Qx_90.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_428 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_90.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_426);}
                ;}
              ;
              returnLabelX60Qh_429: ;}}
          returnLabelX60Qh_423: ;}}
      if  ((!(X60Qx_90.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_414;
        {
          {
            NI64 X60QxX60Qh_439;
            {
              {
                X60QxX60Qh_439 = axes_1.len_0;
                returnLabelX60Qh_443: ;}}
            X60QxX60Qh_414 = ((NI64)(X60QxX60Qh_439 - IL64(1)));
            returnLabelX60Qh_440: ;}}
        {
          NI64 X60QlfX60Qh_415 = IL64(0);
          NI64 X60QiiX60Qh_416 = X60QlfX60Qh_415;
          if  (X60QiiX60Qh_416 <= X60QxX60Qh_414) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_417;
                {
                  {
                    X60QiiX60Qh_417 = (&axes_1.a_0[X60QiiX60Qh_416]);
                    returnLabelX60Qh_447: ;}}
                X60Qx_90.data_0[X60QiiX60Qh_416] = (*X60QiiX60Qh_417);}
              X60QiiX60Qh_416 = ((NI64)(X60QiiX60Qh_416 + IL64(1)));
              if (!(X60QiiX60Qh_416 <= X60QxX60Qh_414)) break;}}
          ;
          X60QiiX60Qh_418: ;}
        XC2QXB4QlxX60Qh_419: ;}
      ;
      returnLabelX60Qh_420: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = overAxes_0_fou1hvkhq(x_11, X60Qx_89, X60Qx_90, NIM_FALSE, NIM_FALSE, norm_11, (string_0_sysvq0asl){
    .bytes_0 = 474399270404ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0.fld_0) {
    result_15.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_450 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_450) {
              NB8 X60QxX60Qh_451 = arcDec_0_sysvq0asl((&(*destX60Qh_450).r_00));
              if  (X60QxX60Qh_451) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_450).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_450);}
              ;}
            ;
            returnLabelX60Qh_452: ;}}
        returnLabelX60Qh_449: ;}}
    {
      {
        if  ((!(X60Qx_90.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_454 = IL64(0);
            XC2QXB4QlxX60Qh_455: ;
            NB8 fencedX60Qh_456;
            {
              {
                fencedX60Qh_456 = NIM_FALSE;
                returnLabelX60Qh_459: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_90.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_456);}}
        ;
        returnLabelX60Qh_457: ;}}
    {
      {
        if  ((!(X60Qx_89.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_461 = IL64(0);
            XC2QXB4QlxX60Qh_462: ;
            NB8 fencedX60Qh_463;
            {
              {
                fencedX60Qh_463 = NIM_FALSE;
                returnLabelX60Qh_466: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_89.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_463);}}
        ;
        returnLabelX60Qh_464: ;}}
    exc_0_sysvq0asl = X60QexitExc_46;
    return result_15;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_15.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_467 = (*X60Qlhs_12);
    {
      if  (destX60Qh_467) {
        NB8 X60QxX60Qh_468 = arcDec_0_sysvq0asl((&(*destX60Qh_467).r_00));
        if  (X60QxX60Qh_468) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_467).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_467);}
        ;}
      ;
      returnLabelX60Qh_469: ;}}
  (*X60Qlhs_12) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_470 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_470) = NIM_NIL;
      returnLabelX60Qh_471: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_474 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_474) {
            NB8 X60QxX60Qh_475 = arcDec_0_sysvq0asl((&(*destX60Qh_474).r_00));
            if  (X60QxX60Qh_475) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_474).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_474);}
            ;}
          ;
          returnLabelX60Qh_476: ;}}
      returnLabelX60Qh_473: ;}}
  {
    {
      if  ((!(X60Qx_90.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_478 = IL64(0);
          XC2QXB4QlxX60Qh_479: ;
          NB8 fencedX60Qh_480;
          {
            {
              fencedX60Qh_480 = NIM_FALSE;
              returnLabelX60Qh_483: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_90.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_480);}}
      ;
      returnLabelX60Qh_481: ;}}
  {
    {
      if  ((!(X60Qx_89.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_485 = IL64(0);
          XC2QXB4QlxX60Qh_486: ;
          NB8 fencedX60Qh_487;
          {
            {
              fencedX60Qh_487 = NIM_FALSE;
              returnLabelX60Qh_490: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_89.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_487);}}
      ;
      returnLabelX60Qh_488: ;}}
  exc_0_sysvq0asl = X60QexitExc_47;
  return result_15;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fftn_2_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_12, openArray_0_Ij9i6zj_alg6wab0a axes_2, openArray_0_Ij9i6zj_alg6wab0a s_1, string_0_sysvq0asl norm_12){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_16;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_493 = (&(*(&result_16)).fld_1);
        {
          (*destX60Qh_493) = NIM_NIL;
          returnLabelX60Qh_494: ;}}
      returnLabelX60Qh_492: ;}}
  result_16.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_91;
  {
    {
      {
        NI64 sizeX60Qh_504 = s_1.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_504))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_504 == IL64(0)) {
                X60Qx_91 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_504, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_509;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_515;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_504, sizeof(NI64), &X60QconstRefTempX60Qh_515);
                    memSizeX60Qh_509 = X60QconstRefTempX60Qh_515;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_517;}
                    ;
                    XC2QXB4QczX60Qh_516: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_504))) {
                      goto XC2QXB4QceX60Qh_518;}
                    ;
                    XC2QXB4QctX60Qh_517: ;
                    {
                      memSizeX60Qh_509 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_518: ;
                    returnLabelX60Qh_519: ;}}
                void* X60QxX60Qh_510 = alloc_1_sysvq0asl(memSizeX60Qh_509);
                X60Qx_91 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_504, .data_0 = ((NI64*)X60QxX60Qh_510)}
                ;
                if  ((!(X60Qx_91.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_511 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_91.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_509);}
                ;}
              ;
              returnLabelX60Qh_512: ;}}
          returnLabelX60Qh_506: ;}}
      if  ((!(X60Qx_91.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_497;
        {
          {
            NI64 X60QxX60Qh_522;
            {
              {
                X60QxX60Qh_522 = s_1.len_0;
                returnLabelX60Qh_526: ;}}
            X60QxX60Qh_497 = ((NI64)(X60QxX60Qh_522 - IL64(1)));
            returnLabelX60Qh_523: ;}}
        {
          NI64 X60QlfX60Qh_498 = IL64(0);
          NI64 X60QiiX60Qh_499 = X60QlfX60Qh_498;
          if  (X60QiiX60Qh_499 <= X60QxX60Qh_497) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_500;
                {
                  {
                    X60QiiX60Qh_500 = (&s_1.a_0[X60QiiX60Qh_499]);
                    returnLabelX60Qh_530: ;}}
                X60Qx_91.data_0[X60QiiX60Qh_499] = (*X60QiiX60Qh_500);}
              X60QiiX60Qh_499 = ((NI64)(X60QiiX60Qh_499 + IL64(1)));
              if (!(X60QiiX60Qh_499 <= X60QxX60Qh_497)) break;}}
          ;
          X60QiiX60Qh_501: ;}
        XC2QXB4QlxX60Qh_502: ;}
      ;
      returnLabelX60Qh_503: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_92;
  {
    {
      {
        NI64 sizeX60Qh_540 = axes_2.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_540))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_540 == IL64(0)) {
                X60Qx_92 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_540, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_545;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_551;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_540, sizeof(NI64), &X60QconstRefTempX60Qh_551);
                    memSizeX60Qh_545 = X60QconstRefTempX60Qh_551;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_553;}
                    ;
                    XC2QXB4QczX60Qh_552: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_540))) {
                      goto XC2QXB4QceX60Qh_554;}
                    ;
                    XC2QXB4QctX60Qh_553: ;
                    {
                      memSizeX60Qh_545 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_554: ;
                    returnLabelX60Qh_555: ;}}
                void* X60QxX60Qh_546 = alloc_1_sysvq0asl(memSizeX60Qh_545);
                X60Qx_92 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_540, .data_0 = ((NI64*)X60QxX60Qh_546)}
                ;
                if  ((!(X60Qx_92.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_547 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_92.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_545);}
                ;}
              ;
              returnLabelX60Qh_548: ;}}
          returnLabelX60Qh_542: ;}}
      if  ((!(X60Qx_92.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_533;
        {
          {
            NI64 X60QxX60Qh_558;
            {
              {
                X60QxX60Qh_558 = axes_2.len_0;
                returnLabelX60Qh_562: ;}}
            X60QxX60Qh_533 = ((NI64)(X60QxX60Qh_558 - IL64(1)));
            returnLabelX60Qh_559: ;}}
        {
          NI64 X60QlfX60Qh_534 = IL64(0);
          NI64 X60QiiX60Qh_535 = X60QlfX60Qh_534;
          if  (X60QiiX60Qh_535 <= X60QxX60Qh_533) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_536;
                {
                  {
                    X60QiiX60Qh_536 = (&axes_2.a_0[X60QiiX60Qh_535]);
                    returnLabelX60Qh_566: ;}}
                X60Qx_92.data_0[X60QiiX60Qh_535] = (*X60QiiX60Qh_536);}
              X60QiiX60Qh_535 = ((NI64)(X60QiiX60Qh_535 + IL64(1)));
              if (!(X60QiiX60Qh_535 <= X60QxX60Qh_533)) break;}}
          ;
          X60QiiX60Qh_537: ;}
        XC2QXB4QlxX60Qh_538: ;}
      ;
      returnLabelX60Qh_539: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = overAxes_0_fou1hvkhq(x_12, X60Qx_91, X60Qx_92, NIM_FALSE, NIM_FALSE, norm_12, (string_0_sysvq0asl){
    .bytes_0 = 474399270404ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0.fld_0) {
    result_16.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_569 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_569) {
              NB8 X60QxX60Qh_570 = arcDec_0_sysvq0asl((&(*destX60Qh_569).r_00));
              if  (X60QxX60Qh_570) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_569).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_569);}
              ;}
            ;
            returnLabelX60Qh_571: ;}}
        returnLabelX60Qh_568: ;}}
    {
      {
        if  ((!(X60Qx_92.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_573 = IL64(0);
            XC2QXB4QlxX60Qh_574: ;
            NB8 fencedX60Qh_575;
            {
              {
                fencedX60Qh_575 = NIM_FALSE;
                returnLabelX60Qh_578: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_92.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_575);}}
        ;
        returnLabelX60Qh_576: ;}}
    {
      {
        if  ((!(X60Qx_91.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_580 = IL64(0);
            XC2QXB4QlxX60Qh_581: ;
            NB8 fencedX60Qh_582;
            {
              {
                fencedX60Qh_582 = NIM_FALSE;
                returnLabelX60Qh_585: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_91.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_582);}}
        ;
        returnLabelX60Qh_583: ;}}
    exc_0_sysvq0asl = X60QexitExc_48;
    return result_16;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_13 = (&result_16.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_586 = (*X60Qlhs_13);
    {
      if  (destX60Qh_586) {
        NB8 X60QxX60Qh_587 = arcDec_0_sysvq0asl((&(*destX60Qh_586).r_00));
        if  (X60QxX60Qh_587) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_586).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_586);}
        ;}
      ;
      returnLabelX60Qh_588: ;}}
  (*X60Qlhs_13) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_589 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_589) = NIM_NIL;
      returnLabelX60Qh_590: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_593 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_593) {
            NB8 X60QxX60Qh_594 = arcDec_0_sysvq0asl((&(*destX60Qh_593).r_00));
            if  (X60QxX60Qh_594) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_593).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_593);}
            ;}
          ;
          returnLabelX60Qh_595: ;}}
      returnLabelX60Qh_592: ;}}
  {
    {
      if  ((!(X60Qx_92.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_597 = IL64(0);
          XC2QXB4QlxX60Qh_598: ;
          NB8 fencedX60Qh_599;
          {
            {
              fencedX60Qh_599 = NIM_FALSE;
              returnLabelX60Qh_602: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_92.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_599);}}
      ;
      returnLabelX60Qh_600: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_91);
  exc_0_sysvq0asl = X60QexitExc_49;
  return result_16;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ifftn_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_13, string_0_sysvq0asl norm_13){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_17;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_605 = (&(*(&result_17)).fld_1);
        {
          (*destX60Qh_605) = NIM_NIL;
          returnLabelX60Qh_606: ;}}
      returnLabelX60Qh_604: ;}}
  result_17.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_93;
  {
    {
      X60Qx_93 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_612: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_94;
  {
    {
      {
        {
          (*(&X60Qx_94)).len_0 = IL64(0);
          (*(&X60Qx_94)).data_0 = NIM_NIL;
          returnLabelX60Qh_628: ;}}
      {
        {
          X60Qx_94 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_634: ;}}
      NI64 X60QxX60Qh_622;
      {
        {
          X60QxX60Qh_622 = X60Qx_94.len_0;
          returnLabelX60Qh_644: ;}}
      NI64 X60QxX60Qh_623 = ndim_0_funtz6gny(x_13);
      if  (X60QxX60Qh_622 < X60QxX60Qh_623) {
        while  (NIM_TRUE) {
          {
            NI64 X60QxX60Qh_624;
            {
              {
                X60QxX60Qh_624 = X60Qx_94.len_0;
                returnLabelX60Qh_647: ;}}
            {
              {
                NB8 fencedX60Qh_650;
                {
                  {
                    fencedX60Qh_650 = NIM_FALSE;
                    returnLabelX60Qh_659: ;}}
                NI64 LX60Qh_651 = (*(&X60Qx_94)).len_0;
                {
                  NI64 X60QxX60Qh_652;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_660 = (*(&X60Qx_94));
                    {
                      if  ((!(sX60Qh_660.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_663 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_660.data_0)));
                          X60QxX60Qh_652 = X60QxX60Qh_663;}}
                      else {
                        {
                          X60QxX60Qh_652 = IL64(0);}}
                      ;
                      returnLabelX60Qh_664: ;}}
                  if  ((!(X60QxX60Qh_652 < ((NI64)(((NI64)(LX60Qh_651 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_654;}
                  ;
                  {
                    NB8 X60QxX60Qh_653;
                    {
                      {
                        NI64 X60QxX60Qh_668;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_675 = (*(&X60Qx_94));
                          {
                            if  ((!(sX60Qh_675.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_678 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_675.data_0)));
                                X60QxX60Qh_668 = X60QxX60Qh_678;}}
                            else {
                              {
                                X60QxX60Qh_668 = IL64(0);}}
                            ;
                            returnLabelX60Qh_679: ;}}
                        NI64 oldCapX60Qh_669 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_668, sizeof(NI64)));
                        NI64 newCapX60Qh_670 = recalcCap_0_sysvq0asl(oldCapX60Qh_669, IL64(1));
                        NI64 memSizeX60Qh_671;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_682;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_670, sizeof(NI64), &X60QconstRefTempX60Qh_682);
                            memSizeX60Qh_671 = X60QconstRefTempX60Qh_682;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_684;}
                            ;
                            XC2QXB4QczX60Qh_683: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_670))) {
                              goto XC2QXB4QceX60Qh_685;}
                            ;
                            XC2QXB4QctX60Qh_684: ;
                            {
                              memSizeX60Qh_671 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_685: ;
                            returnLabelX60Qh_686: ;}}
                        void* X60QxX60Qh_672 = realloc_1_sysvq0asl(((void*)((void*)(*(&X60Qx_94)).data_0)), memSizeX60Qh_671);
                        NI64* pX60Qh_673 = ((NI64*)X60QxX60Qh_672);
                        if  (pX60Qh_673 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_671);
                          X60QxX60Qh_653 = NIM_FALSE;}
                        else {
                          (*(&X60Qx_94)).data_0 = pX60Qh_673;
                          X60QxX60Qh_653 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_674: ;}}
                    if  (X60QxX60Qh_653) {
                      goto X60QLX60Qh_654;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_650);}
                goto X60QLX60Qh_656;
                X60QLX60Qh_654: ;
                {
                  (*(&X60Qx_94)).data_0[LX60Qh_651] = X60QxX60Qh_624;
                  NI64* X60QdesugarX60Qh_655 = (&(*(&X60Qx_94)).len_0);
                  (*X60QdesugarX60Qh_655) = ((NI64)((*X60QdesugarX60Qh_655) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_650);}
                X60QLX60Qh_656: ;
                returnLabelX60Qh_657: ;}}}
          {
            {
              X60QxX60Qh_622 = X60Qx_94.len_0;
              returnLabelX60Qh_689: ;}}
          X60QxX60Qh_623 = ndim_0_funtz6gny(x_13);
          if (!(X60QxX60Qh_622 < X60QxX60Qh_623)) break;}}
      ;
      XC2QXB4QlxX60Qh_625: ;
      returnLabelX60Qh_626: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = overAxes_0_fou1hvkhq(x_13, X60Qx_93, X60Qx_94, NIM_TRUE, NIM_FALSE, norm_13, (string_0_sysvq0asl){
    .bytes_0 = 121446213249285ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0.fld_0) {
    result_17.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_692 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_692) {
              NB8 X60QxX60Qh_693 = arcDec_0_sysvq0asl((&(*destX60Qh_692).r_00));
              if  (X60QxX60Qh_693) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_692).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_692);}
              ;}
            ;
            returnLabelX60Qh_694: ;}}
        returnLabelX60Qh_691: ;}}
    {
      {
        if  ((!(X60Qx_94.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_696 = IL64(0);
            XC2QXB4QlxX60Qh_697: ;
            NB8 fencedX60Qh_698;
            {
              {
                fencedX60Qh_698 = NIM_FALSE;
                returnLabelX60Qh_701: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_94.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_698);}}
        ;
        returnLabelX60Qh_699: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
    exc_0_sysvq0asl = X60QexitExc_50;
    return result_17;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_14 = (&result_17.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((*X60Qlhs_14));
  (*X60Qlhs_14) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_702 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_702) = NIM_NIL;
      returnLabelX60Qh_703: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_0.fld_1);
      returnLabelX60Qh_705: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_94);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
  exc_0_sysvq0asl = X60QexitExc_51;
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ifftn_1_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_14, openArray_0_Ij9i6zj_alg6wab0a axes_3, string_0_sysvq0asl norm_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_18;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_708 = (&(*(&result_18)).fld_1);
        {
          (*destX60Qh_708) = NIM_NIL;
          returnLabelX60Qh_709: ;}}
      returnLabelX60Qh_707: ;}}
  result_18.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_95;
  {
    {
      X60Qx_95 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_715: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_96;
  {
    {
      {
        NI64 sizeX60Qh_732 = axes_3.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_732))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_732 == IL64(0)) {
                X60Qx_96 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_732, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_737;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_743;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_732, sizeof(NI64), &X60QconstRefTempX60Qh_743);
                    memSizeX60Qh_737 = X60QconstRefTempX60Qh_743;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_745;}
                    ;
                    XC2QXB4QczX60Qh_744: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_732))) {
                      goto XC2QXB4QceX60Qh_746;}
                    ;
                    XC2QXB4QctX60Qh_745: ;
                    {
                      memSizeX60Qh_737 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_746: ;
                    returnLabelX60Qh_747: ;}}
                void* X60QxX60Qh_738 = alloc_1_sysvq0asl(memSizeX60Qh_737);
                X60Qx_96 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_732, .data_0 = ((NI64*)X60QxX60Qh_738)}
                ;
                if  ((!(X60Qx_96.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_739 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_96.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_737);}
                ;}
              ;
              returnLabelX60Qh_740: ;}}
          returnLabelX60Qh_734: ;}}
      if  ((!(X60Qx_96.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_725;
        {
          {
            NI64 X60QxX60Qh_750;
            {
              {
                X60QxX60Qh_750 = axes_3.len_0;
                returnLabelX60Qh_754: ;}}
            X60QxX60Qh_725 = ((NI64)(X60QxX60Qh_750 - IL64(1)));
            returnLabelX60Qh_751: ;}}
        {
          NI64 X60QlfX60Qh_726 = IL64(0);
          NI64 X60QiiX60Qh_727 = X60QlfX60Qh_726;
          if  (X60QiiX60Qh_727 <= X60QxX60Qh_725) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_728;
                {
                  {
                    X60QiiX60Qh_728 = (&axes_3.a_0[X60QiiX60Qh_727]);
                    returnLabelX60Qh_758: ;}}
                X60Qx_96.data_0[X60QiiX60Qh_727] = (*X60QiiX60Qh_728);}
              X60QiiX60Qh_727 = ((NI64)(X60QiiX60Qh_727 + IL64(1)));
              if (!(X60QiiX60Qh_727 <= X60QxX60Qh_725)) break;}}
          ;
          X60QiiX60Qh_729: ;}
        XC2QXB4QlxX60Qh_730: ;}
      ;
      returnLabelX60Qh_731: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = overAxes_0_fou1hvkhq(x_14, X60Qx_95, X60Qx_96, NIM_TRUE, NIM_FALSE, norm_14, (string_0_sysvq0asl){
    .bytes_0 = 121446213249285ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0.fld_0) {
    result_18.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_761 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_761) {
              NB8 X60QxX60Qh_762 = arcDec_0_sysvq0asl((&(*destX60Qh_761).r_00));
              if  (X60QxX60Qh_762) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_761).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_761);}
              ;}
            ;
            returnLabelX60Qh_763: ;}}
        returnLabelX60Qh_760: ;}}
    {
      {
        if  ((!(X60Qx_96.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_765 = IL64(0);
            XC2QXB4QlxX60Qh_766: ;
            NB8 fencedX60Qh_767;
            {
              {
                fencedX60Qh_767 = NIM_FALSE;
                returnLabelX60Qh_770: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_96.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_767);}}
        ;
        returnLabelX60Qh_768: ;}}
    {
      {
        if  ((!(X60Qx_95.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_772 = IL64(0);
            XC2QXB4QlxX60Qh_773: ;
            NB8 fencedX60Qh_774;
            {
              {
                fencedX60Qh_774 = NIM_FALSE;
                returnLabelX60Qh_777: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_95.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_774);}}
        ;
        returnLabelX60Qh_775: ;}}
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_18;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&result_18.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_778 = (*X60Qlhs_15);
    {
      if  (destX60Qh_778) {
        NB8 X60QxX60Qh_779 = arcDec_0_sysvq0asl((&(*destX60Qh_778).r_00));
        if  (X60QxX60Qh_779) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_778).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_778);}
        ;}
      ;
      returnLabelX60Qh_780: ;}}
  (*X60Qlhs_15) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_781 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_781) = NIM_NIL;
      returnLabelX60Qh_782: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_785 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_785) {
            NB8 X60QxX60Qh_786 = arcDec_0_sysvq0asl((&(*destX60Qh_785).r_00));
            if  (X60QxX60Qh_786) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_785).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_785);}
            ;}
          ;
          returnLabelX60Qh_787: ;}}
      returnLabelX60Qh_784: ;}}
  {
    {
      if  ((!(X60Qx_96.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_789 = IL64(0);
          XC2QXB4QlxX60Qh_790: ;
          NB8 fencedX60Qh_791;
          {
            {
              fencedX60Qh_791 = NIM_FALSE;
              returnLabelX60Qh_794: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_96.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_791);}}
      ;
      returnLabelX60Qh_792: ;}}
  {
    {
      if  ((!(X60Qx_95.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_796 = IL64(0);
          XC2QXB4QlxX60Qh_797: ;
          NB8 fencedX60Qh_798;
          {
            {
              fencedX60Qh_798 = NIM_FALSE;
              returnLabelX60Qh_801: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_95.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_798);}}
      ;
      returnLabelX60Qh_799: ;}}
  exc_0_sysvq0asl = X60QexitExc_53;
  return result_18;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ifftn_2_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_15, openArray_0_Ij9i6zj_alg6wab0a axes_4, openArray_0_Ij9i6zj_alg6wab0a s_2, string_0_sysvq0asl norm_15){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_19;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_804 = (&(*(&result_19)).fld_1);
        {
          (*destX60Qh_804) = NIM_NIL;
          returnLabelX60Qh_805: ;}}
      returnLabelX60Qh_803: ;}}
  result_19.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_97;
  {
    {
      {
        NI64 sizeX60Qh_815 = s_2.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_815))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_815 == IL64(0)) {
                X60Qx_97 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_815, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_820;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_826;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_815, sizeof(NI64), &X60QconstRefTempX60Qh_826);
                    memSizeX60Qh_820 = X60QconstRefTempX60Qh_826;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_828;}
                    ;
                    XC2QXB4QczX60Qh_827: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_815))) {
                      goto XC2QXB4QceX60Qh_829;}
                    ;
                    XC2QXB4QctX60Qh_828: ;
                    {
                      memSizeX60Qh_820 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_829: ;
                    returnLabelX60Qh_830: ;}}
                void* X60QxX60Qh_821 = alloc_1_sysvq0asl(memSizeX60Qh_820);
                X60Qx_97 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_815, .data_0 = ((NI64*)X60QxX60Qh_821)}
                ;
                if  ((!(X60Qx_97.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_822 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_97.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_820);}
                ;}
              ;
              returnLabelX60Qh_823: ;}}
          returnLabelX60Qh_817: ;}}
      if  ((!(X60Qx_97.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_808;
        {
          {
            NI64 X60QxX60Qh_833;
            {
              {
                X60QxX60Qh_833 = s_2.len_0;
                returnLabelX60Qh_837: ;}}
            X60QxX60Qh_808 = ((NI64)(X60QxX60Qh_833 - IL64(1)));
            returnLabelX60Qh_834: ;}}
        {
          NI64 X60QlfX60Qh_809 = IL64(0);
          NI64 X60QiiX60Qh_810 = X60QlfX60Qh_809;
          if  (X60QiiX60Qh_810 <= X60QxX60Qh_808) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_811;
                {
                  {
                    X60QiiX60Qh_811 = (&s_2.a_0[X60QiiX60Qh_810]);
                    returnLabelX60Qh_841: ;}}
                X60Qx_97.data_0[X60QiiX60Qh_810] = (*X60QiiX60Qh_811);}
              X60QiiX60Qh_810 = ((NI64)(X60QiiX60Qh_810 + IL64(1)));
              if (!(X60QiiX60Qh_810 <= X60QxX60Qh_808)) break;}}
          ;
          X60QiiX60Qh_812: ;}
        XC2QXB4QlxX60Qh_813: ;}
      ;
      returnLabelX60Qh_814: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_98;
  {
    {
      {
        NI64 sizeX60Qh_851 = axes_4.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_851))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_851 == IL64(0)) {
                X60Qx_98 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_851, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_856;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_862;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_851, sizeof(NI64), &X60QconstRefTempX60Qh_862);
                    memSizeX60Qh_856 = X60QconstRefTempX60Qh_862;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_864;}
                    ;
                    XC2QXB4QczX60Qh_863: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_851))) {
                      goto XC2QXB4QceX60Qh_865;}
                    ;
                    XC2QXB4QctX60Qh_864: ;
                    {
                      memSizeX60Qh_856 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_865: ;
                    returnLabelX60Qh_866: ;}}
                void* X60QxX60Qh_857 = alloc_1_sysvq0asl(memSizeX60Qh_856);
                X60Qx_98 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_851, .data_0 = ((NI64*)X60QxX60Qh_857)}
                ;
                if  ((!(X60Qx_98.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_858 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_98.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_856);}
                ;}
              ;
              returnLabelX60Qh_859: ;}}
          returnLabelX60Qh_853: ;}}
      if  ((!(X60Qx_98.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_844;
        {
          {
            NI64 X60QxX60Qh_869;
            {
              {
                X60QxX60Qh_869 = axes_4.len_0;
                returnLabelX60Qh_873: ;}}
            X60QxX60Qh_844 = ((NI64)(X60QxX60Qh_869 - IL64(1)));
            returnLabelX60Qh_870: ;}}
        {
          NI64 X60QlfX60Qh_845 = IL64(0);
          NI64 X60QiiX60Qh_846 = X60QlfX60Qh_845;
          if  (X60QiiX60Qh_846 <= X60QxX60Qh_844) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_847;
                {
                  {
                    X60QiiX60Qh_847 = (&axes_4.a_0[X60QiiX60Qh_846]);
                    returnLabelX60Qh_877: ;}}
                X60Qx_98.data_0[X60QiiX60Qh_846] = (*X60QiiX60Qh_847);}
              X60QiiX60Qh_846 = ((NI64)(X60QiiX60Qh_846 + IL64(1)));
              if (!(X60QiiX60Qh_846 <= X60QxX60Qh_844)) break;}}
          ;
          X60QiiX60Qh_848: ;}
        XC2QXB4QlxX60Qh_849: ;}
      ;
      returnLabelX60Qh_850: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = overAxes_0_fou1hvkhq(x_15, X60Qx_97, X60Qx_98, NIM_TRUE, NIM_FALSE, norm_15, (string_0_sysvq0asl){
    .bytes_0 = 121446213249285ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0.fld_0) {
    result_19.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_880 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_880) {
              NB8 X60QxX60Qh_881 = arcDec_0_sysvq0asl((&(*destX60Qh_880).r_00));
              if  (X60QxX60Qh_881) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_880).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_880);}
              ;}
            ;
            returnLabelX60Qh_882: ;}}
        returnLabelX60Qh_879: ;}}
    {
      {
        if  ((!(X60Qx_98.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_884 = IL64(0);
            XC2QXB4QlxX60Qh_885: ;
            NB8 fencedX60Qh_886;
            {
              {
                fencedX60Qh_886 = NIM_FALSE;
                returnLabelX60Qh_889: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_98.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_886);}}
        ;
        returnLabelX60Qh_887: ;}}
    {
      {
        if  ((!(X60Qx_97.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_891 = IL64(0);
            XC2QXB4QlxX60Qh_892: ;
            NB8 fencedX60Qh_893;
            {
              {
                fencedX60Qh_893 = NIM_FALSE;
                returnLabelX60Qh_896: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_97.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_893);}}
        ;
        returnLabelX60Qh_894: ;}}
    exc_0_sysvq0asl = X60QexitExc_54;
    return result_19;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_19.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_897 = (*X60Qlhs_16);
    {
      if  (destX60Qh_897) {
        NB8 X60QxX60Qh_898 = arcDec_0_sysvq0asl((&(*destX60Qh_897).r_00));
        if  (X60QxX60Qh_898) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_897).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_897);}
        ;}
      ;
      returnLabelX60Qh_899: ;}}
  (*X60Qlhs_16) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_900 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_900) = NIM_NIL;
      returnLabelX60Qh_901: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_904 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_904) {
            NB8 X60QxX60Qh_905 = arcDec_0_sysvq0asl((&(*destX60Qh_904).r_00));
            if  (X60QxX60Qh_905) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_904).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_904);}
            ;}
          ;
          returnLabelX60Qh_906: ;}}
      returnLabelX60Qh_903: ;}}
  {
    {
      if  ((!(X60Qx_98.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_908 = IL64(0);
          XC2QXB4QlxX60Qh_909: ;
          NB8 fencedX60Qh_910;
          {
            {
              fencedX60Qh_910 = NIM_FALSE;
              returnLabelX60Qh_913: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_98.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_910);}}
      ;
      returnLabelX60Qh_911: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
  exc_0_sysvq0asl = X60QexitExc_55;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rfftn_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_16, string_0_sysvq0asl norm_16){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_20;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_916 = (&(*(&result_20)).fld_1);
        {
          (*destX60Qh_916) = NIM_NIL;
          returnLabelX60Qh_917: ;}}
      returnLabelX60Qh_915: ;}}
  result_20.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = realOnly_0_fou1hvkhq(x_16, (string_0_sysvq0asl){
    .bytes_0 = 121446213251589ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_20.fld_0 = X60QcanRaise_0;
    return result_20;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_99;
  {
    {
      X60Qx_99 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_923: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_100;
  {
    {
      {
        {
          (*(&X60Qx_100)).len_0 = IL64(0);
          (*(&X60Qx_100)).data_0 = NIM_NIL;
          returnLabelX60Qh_939: ;}}
      {
        {
          X60Qx_100 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_945: ;}}
      NI64 X60QxX60Qh_933;
      {
        {
          X60QxX60Qh_933 = X60Qx_100.len_0;
          returnLabelX60Qh_955: ;}}
      NI64 X60QxX60Qh_934 = ndim_0_funtz6gny(x_16);
      if  (X60QxX60Qh_933 < X60QxX60Qh_934) {
        while  (NIM_TRUE) {
          {
            NI64 X60QxX60Qh_935;
            {
              {
                X60QxX60Qh_935 = X60Qx_100.len_0;
                returnLabelX60Qh_958: ;}}
            {
              {
                NB8 fencedX60Qh_961;
                {
                  {
                    fencedX60Qh_961 = NIM_FALSE;
                    returnLabelX60Qh_970: ;}}
                NI64 LX60Qh_962 = (*(&X60Qx_100)).len_0;
                {
                  NI64 X60QxX60Qh_963;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_971 = (*(&X60Qx_100));
                    {
                      if  ((!(sX60Qh_971.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_974 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_971.data_0)));
                          X60QxX60Qh_963 = X60QxX60Qh_974;}}
                      else {
                        {
                          X60QxX60Qh_963 = IL64(0);}}
                      ;
                      returnLabelX60Qh_975: ;}}
                  if  ((!(X60QxX60Qh_963 < ((NI64)(((NI64)(LX60Qh_962 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_965;}
                  ;
                  {
                    NB8 X60QxX60Qh_964;
                    {
                      {
                        NI64 X60QxX60Qh_979;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_986 = (*(&X60Qx_100));
                          {
                            if  ((!(sX60Qh_986.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_989 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_986.data_0)));
                                X60QxX60Qh_979 = X60QxX60Qh_989;}}
                            else {
                              {
                                X60QxX60Qh_979 = IL64(0);}}
                            ;
                            returnLabelX60Qh_990: ;}}
                        NI64 oldCapX60Qh_980 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_979, sizeof(NI64)));
                        NI64 newCapX60Qh_981 = recalcCap_0_sysvq0asl(oldCapX60Qh_980, IL64(1));
                        NI64 memSizeX60Qh_982;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_993;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_981, sizeof(NI64), &X60QconstRefTempX60Qh_993);
                            memSizeX60Qh_982 = X60QconstRefTempX60Qh_993;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_995;}
                            ;
                            XC2QXB4QczX60Qh_994: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_981))) {
                              goto XC2QXB4QceX60Qh_996;}
                            ;
                            XC2QXB4QctX60Qh_995: ;
                            {
                              memSizeX60Qh_982 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_996: ;
                            returnLabelX60Qh_997: ;}}
                        void* X60QxX60Qh_983 = realloc_1_sysvq0asl(((void*)((void*)(*(&X60Qx_100)).data_0)), memSizeX60Qh_982);
                        NI64* pX60Qh_984 = ((NI64*)X60QxX60Qh_983);
                        if  (pX60Qh_984 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_982);
                          X60QxX60Qh_964 = NIM_FALSE;}
                        else {
                          (*(&X60Qx_100)).data_0 = pX60Qh_984;
                          X60QxX60Qh_964 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_985: ;}}
                    if  (X60QxX60Qh_964) {
                      goto X60QLX60Qh_965;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_961);}
                goto X60QLX60Qh_967;
                X60QLX60Qh_965: ;
                {
                  (*(&X60Qx_100)).data_0[LX60Qh_962] = X60QxX60Qh_935;
                  NI64* X60QdesugarX60Qh_966 = (&(*(&X60Qx_100)).len_0);
                  (*X60QdesugarX60Qh_966) = ((NI64)((*X60QdesugarX60Qh_966) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_961);}
                X60QLX60Qh_967: ;
                returnLabelX60Qh_968: ;}}}
          {
            {
              X60QxX60Qh_933 = X60Qx_100.len_0;
              returnLabelX60Qh_1000: ;}}
          X60QxX60Qh_934 = ndim_0_funtz6gny(x_16);
          if (!(X60QxX60Qh_933 < X60QxX60Qh_934)) break;}}
      ;
      XC2QXB4QlxX60Qh_936: ;
      returnLabelX60Qh_937: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = overAxes_0_fou1hvkhq(x_16, X60Qx_99, X60Qx_100, NIM_FALSE, NIM_TRUE, norm_16, (string_0_sysvq0asl){
    .bytes_0 = 121446213251589ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_1.fld_0) {
    result_20.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1003 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_1003) {
              NB8 X60QxX60Qh_1004 = arcDec_0_sysvq0asl((&(*destX60Qh_1003).r_00));
              if  (X60QxX60Qh_1004) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1003).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1003);}
              ;}
            ;
            returnLabelX60Qh_1005: ;}}
        returnLabelX60Qh_1002: ;}}
    {
      {
        if  ((!(X60Qx_100.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1007 = IL64(0);
            XC2QXB4QlxX60Qh_1008: ;
            NB8 fencedX60Qh_1009;
            {
              {
                fencedX60Qh_1009 = NIM_FALSE;
                returnLabelX60Qh_1012: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_100.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1009);}}
        ;
        returnLabelX60Qh_1010: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_99);
    exc_0_sysvq0asl = X60QexitExc_56;
    return result_20;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&result_20.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((*X60Qlhs_17));
  (*X60Qlhs_17) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1013 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_1013) = NIM_NIL;
      returnLabelX60Qh_1014: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_1.fld_1);
      returnLabelX60Qh_1016: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_100);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_99);
  exc_0_sysvq0asl = X60QexitExc_57;
  return result_20;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rfftn_1_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_17, openArray_0_Ij9i6zj_alg6wab0a axes_5, string_0_sysvq0asl norm_17){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_21;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1019 = (&(*(&result_21)).fld_1);
        {
          (*destX60Qh_1019) = NIM_NIL;
          returnLabelX60Qh_1020: ;}}
      returnLabelX60Qh_1018: ;}}
  result_21.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = realOnly_0_fou1hvkhq(x_17, (string_0_sysvq0asl){
    .bytes_0 = 121446213251589ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_21.fld_0 = X60QcanRaise_0;
    return result_21;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_101;
  {
    {
      X60Qx_101 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1026: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_102;
  {
    {
      {
        NI64 sizeX60Qh_1043 = axes_5.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_1043))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_1043 == IL64(0)) {
                X60Qx_102 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1043, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1048;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1054;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_1043, sizeof(NI64), &X60QconstRefTempX60Qh_1054);
                    memSizeX60Qh_1048 = X60QconstRefTempX60Qh_1054;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1056;}
                    ;
                    XC2QXB4QczX60Qh_1055: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_1043))) {
                      goto XC2QXB4QceX60Qh_1057;}
                    ;
                    XC2QXB4QctX60Qh_1056: ;
                    {
                      memSizeX60Qh_1048 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1057: ;
                    returnLabelX60Qh_1058: ;}}
                void* X60QxX60Qh_1049 = alloc_1_sysvq0asl(memSizeX60Qh_1048);
                X60Qx_102 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1043, .data_0 = ((NI64*)X60QxX60Qh_1049)}
                ;
                if  ((!(X60Qx_102.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1050 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_102.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1048);}
                ;}
              ;
              returnLabelX60Qh_1051: ;}}
          returnLabelX60Qh_1045: ;}}
      if  ((!(X60Qx_102.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_1036;
        {
          {
            NI64 X60QxX60Qh_1061;
            {
              {
                X60QxX60Qh_1061 = axes_5.len_0;
                returnLabelX60Qh_1065: ;}}
            X60QxX60Qh_1036 = ((NI64)(X60QxX60Qh_1061 - IL64(1)));
            returnLabelX60Qh_1062: ;}}
        {
          NI64 X60QlfX60Qh_1037 = IL64(0);
          NI64 X60QiiX60Qh_1038 = X60QlfX60Qh_1037;
          if  (X60QiiX60Qh_1038 <= X60QxX60Qh_1036) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_1039;
                {
                  {
                    X60QiiX60Qh_1039 = (&axes_5.a_0[X60QiiX60Qh_1038]);
                    returnLabelX60Qh_1069: ;}}
                X60Qx_102.data_0[X60QiiX60Qh_1038] = (*X60QiiX60Qh_1039);}
              X60QiiX60Qh_1038 = ((NI64)(X60QiiX60Qh_1038 + IL64(1)));
              if (!(X60QiiX60Qh_1038 <= X60QxX60Qh_1036)) break;}}
          ;
          X60QiiX60Qh_1040: ;}
        XC2QXB4QlxX60Qh_1041: ;}
      ;
      returnLabelX60Qh_1042: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = overAxes_0_fou1hvkhq(x_17, X60Qx_101, X60Qx_102, NIM_FALSE, NIM_TRUE, norm_17, (string_0_sysvq0asl){
    .bytes_0 = 121446213251589ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_1.fld_0) {
    result_21.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1072 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_1072) {
              NB8 X60QxX60Qh_1073 = arcDec_0_sysvq0asl((&(*destX60Qh_1072).r_00));
              if  (X60QxX60Qh_1073) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1072).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1072);}
              ;}
            ;
            returnLabelX60Qh_1074: ;}}
        returnLabelX60Qh_1071: ;}}
    {
      {
        if  ((!(X60Qx_102.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1076 = IL64(0);
            XC2QXB4QlxX60Qh_1077: ;
            NB8 fencedX60Qh_1078;
            {
              {
                fencedX60Qh_1078 = NIM_FALSE;
                returnLabelX60Qh_1081: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_102.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1078);}}
        ;
        returnLabelX60Qh_1079: ;}}
    {
      {
        if  ((!(X60Qx_101.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1083 = IL64(0);
            XC2QXB4QlxX60Qh_1084: ;
            NB8 fencedX60Qh_1085;
            {
              {
                fencedX60Qh_1085 = NIM_FALSE;
                returnLabelX60Qh_1088: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_101.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1085);}}
        ;
        returnLabelX60Qh_1086: ;}}
    exc_0_sysvq0asl = X60QexitExc_58;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_21.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1089 = (*X60Qlhs_18);
    {
      if  (destX60Qh_1089) {
        NB8 X60QxX60Qh_1090 = arcDec_0_sysvq0asl((&(*destX60Qh_1089).r_00));
        if  (X60QxX60Qh_1090) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1089).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1089);}
        ;}
      ;
      returnLabelX60Qh_1091: ;}}
  (*X60Qlhs_18) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1092 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_1092) = NIM_NIL;
      returnLabelX60Qh_1093: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1096 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_1096) {
            NB8 X60QxX60Qh_1097 = arcDec_0_sysvq0asl((&(*destX60Qh_1096).r_00));
            if  (X60QxX60Qh_1097) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1096).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1096);}
            ;}
          ;
          returnLabelX60Qh_1098: ;}}
      returnLabelX60Qh_1095: ;}}
  {
    {
      if  ((!(X60Qx_102.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1100 = IL64(0);
          XC2QXB4QlxX60Qh_1101: ;
          NB8 fencedX60Qh_1102;
          {
            {
              fencedX60Qh_1102 = NIM_FALSE;
              returnLabelX60Qh_1105: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_102.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1102);}}
      ;
      returnLabelX60Qh_1103: ;}}
  {
    {
      if  ((!(X60Qx_101.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1107 = IL64(0);
          XC2QXB4QlxX60Qh_1108: ;
          NB8 fencedX60Qh_1109;
          {
            {
              fencedX60Qh_1109 = NIM_FALSE;
              returnLabelX60Qh_1112: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_101.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1109);}}
      ;
      returnLabelX60Qh_1110: ;}}
  exc_0_sysvq0asl = X60QexitExc_59;
  return result_21;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rfftn_2_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_18, openArray_0_Ij9i6zj_alg6wab0a axes_6, openArray_0_Ij9i6zj_alg6wab0a s_3, string_0_sysvq0asl norm_18){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_22;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1115 = (&(*(&result_22)).fld_1);
        {
          (*destX60Qh_1115) = NIM_NIL;
          returnLabelX60Qh_1116: ;}}
      returnLabelX60Qh_1114: ;}}
  result_22.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = realOnly_0_fou1hvkhq(x_18, (string_0_sysvq0asl){
    .bytes_0 = 121446213251589ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_22.fld_0 = X60QcanRaise_0;
    return result_22;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_103;
  {
    {
      {
        NI64 sizeX60Qh_1126 = s_3.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_1126))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_1126 == IL64(0)) {
                X60Qx_103 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1126, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1131;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1137;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_1126, sizeof(NI64), &X60QconstRefTempX60Qh_1137);
                    memSizeX60Qh_1131 = X60QconstRefTempX60Qh_1137;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1139;}
                    ;
                    XC2QXB4QczX60Qh_1138: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_1126))) {
                      goto XC2QXB4QceX60Qh_1140;}
                    ;
                    XC2QXB4QctX60Qh_1139: ;
                    {
                      memSizeX60Qh_1131 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1140: ;
                    returnLabelX60Qh_1141: ;}}
                void* X60QxX60Qh_1132 = alloc_1_sysvq0asl(memSizeX60Qh_1131);
                X60Qx_103 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1126, .data_0 = ((NI64*)X60QxX60Qh_1132)}
                ;
                if  ((!(X60Qx_103.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1133 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_103.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1131);}
                ;}
              ;
              returnLabelX60Qh_1134: ;}}
          returnLabelX60Qh_1128: ;}}
      if  ((!(X60Qx_103.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_1119;
        {
          {
            NI64 X60QxX60Qh_1144;
            {
              {
                X60QxX60Qh_1144 = s_3.len_0;
                returnLabelX60Qh_1148: ;}}
            X60QxX60Qh_1119 = ((NI64)(X60QxX60Qh_1144 - IL64(1)));
            returnLabelX60Qh_1145: ;}}
        {
          NI64 X60QlfX60Qh_1120 = IL64(0);
          NI64 X60QiiX60Qh_1121 = X60QlfX60Qh_1120;
          if  (X60QiiX60Qh_1121 <= X60QxX60Qh_1119) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_1122;
                {
                  {
                    X60QiiX60Qh_1122 = (&s_3.a_0[X60QiiX60Qh_1121]);
                    returnLabelX60Qh_1152: ;}}
                X60Qx_103.data_0[X60QiiX60Qh_1121] = (*X60QiiX60Qh_1122);}
              X60QiiX60Qh_1121 = ((NI64)(X60QiiX60Qh_1121 + IL64(1)));
              if (!(X60QiiX60Qh_1121 <= X60QxX60Qh_1119)) break;}}
          ;
          X60QiiX60Qh_1123: ;}
        XC2QXB4QlxX60Qh_1124: ;}
      ;
      returnLabelX60Qh_1125: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_104;
  {
    {
      {
        NI64 sizeX60Qh_1162 = axes_6.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_1162))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_1162 == IL64(0)) {
                X60Qx_104 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1162, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1167;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1173;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_1162, sizeof(NI64), &X60QconstRefTempX60Qh_1173);
                    memSizeX60Qh_1167 = X60QconstRefTempX60Qh_1173;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1175;}
                    ;
                    XC2QXB4QczX60Qh_1174: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_1162))) {
                      goto XC2QXB4QceX60Qh_1176;}
                    ;
                    XC2QXB4QctX60Qh_1175: ;
                    {
                      memSizeX60Qh_1167 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1176: ;
                    returnLabelX60Qh_1177: ;}}
                void* X60QxX60Qh_1168 = alloc_1_sysvq0asl(memSizeX60Qh_1167);
                X60Qx_104 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1162, .data_0 = ((NI64*)X60QxX60Qh_1168)}
                ;
                if  ((!(X60Qx_104.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1169 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_104.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1167);}
                ;}
              ;
              returnLabelX60Qh_1170: ;}}
          returnLabelX60Qh_1164: ;}}
      if  ((!(X60Qx_104.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_1155;
        {
          {
            NI64 X60QxX60Qh_1180;
            {
              {
                X60QxX60Qh_1180 = axes_6.len_0;
                returnLabelX60Qh_1184: ;}}
            X60QxX60Qh_1155 = ((NI64)(X60QxX60Qh_1180 - IL64(1)));
            returnLabelX60Qh_1181: ;}}
        {
          NI64 X60QlfX60Qh_1156 = IL64(0);
          NI64 X60QiiX60Qh_1157 = X60QlfX60Qh_1156;
          if  (X60QiiX60Qh_1157 <= X60QxX60Qh_1155) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_1158;
                {
                  {
                    X60QiiX60Qh_1158 = (&axes_6.a_0[X60QiiX60Qh_1157]);
                    returnLabelX60Qh_1188: ;}}
                X60Qx_104.data_0[X60QiiX60Qh_1157] = (*X60QiiX60Qh_1158);}
              X60QiiX60Qh_1157 = ((NI64)(X60QiiX60Qh_1157 + IL64(1)));
              if (!(X60QiiX60Qh_1157 <= X60QxX60Qh_1155)) break;}}
          ;
          X60QiiX60Qh_1159: ;}
        XC2QXB4QlxX60Qh_1160: ;}
      ;
      returnLabelX60Qh_1161: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = overAxes_0_fou1hvkhq(x_18, X60Qx_103, X60Qx_104, NIM_FALSE, NIM_TRUE, norm_18, (string_0_sysvq0asl){
    .bytes_0 = 121446213251589ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_1.fld_0) {
    result_22.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1191 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_1191) {
              NB8 X60QxX60Qh_1192 = arcDec_0_sysvq0asl((&(*destX60Qh_1191).r_00));
              if  (X60QxX60Qh_1192) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1191).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1191);}
              ;}
            ;
            returnLabelX60Qh_1193: ;}}
        returnLabelX60Qh_1190: ;}}
    {
      {
        if  ((!(X60Qx_104.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1195 = IL64(0);
            XC2QXB4QlxX60Qh_1196: ;
            NB8 fencedX60Qh_1197;
            {
              {
                fencedX60Qh_1197 = NIM_FALSE;
                returnLabelX60Qh_1200: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_104.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1197);}}
        ;
        returnLabelX60Qh_1198: ;}}
    {
      {
        if  ((!(X60Qx_103.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1202 = IL64(0);
            XC2QXB4QlxX60Qh_1203: ;
            NB8 fencedX60Qh_1204;
            {
              {
                fencedX60Qh_1204 = NIM_FALSE;
                returnLabelX60Qh_1207: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_103.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1204);}}
        ;
        returnLabelX60Qh_1205: ;}}
    exc_0_sysvq0asl = X60QexitExc_60;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_19 = (&result_22.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1208 = (*X60Qlhs_19);
    {
      if  (destX60Qh_1208) {
        NB8 X60QxX60Qh_1209 = arcDec_0_sysvq0asl((&(*destX60Qh_1208).r_00));
        if  (X60QxX60Qh_1209) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1208).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1208);}
        ;}
      ;
      returnLabelX60Qh_1210: ;}}
  (*X60Qlhs_19) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1211 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_1211) = NIM_NIL;
      returnLabelX60Qh_1212: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1215 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_1215) {
            NB8 X60QxX60Qh_1216 = arcDec_0_sysvq0asl((&(*destX60Qh_1215).r_00));
            if  (X60QxX60Qh_1216) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1215).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1215);}
            ;}
          ;
          returnLabelX60Qh_1217: ;}}
      returnLabelX60Qh_1214: ;}}
  {
    {
      if  ((!(X60Qx_104.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1219 = IL64(0);
          XC2QXB4QlxX60Qh_1220: ;
          NB8 fencedX60Qh_1221;
          {
            {
              fencedX60Qh_1221 = NIM_FALSE;
              returnLabelX60Qh_1224: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_104.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1221);}}
      ;
      returnLabelX60Qh_1222: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
  exc_0_sysvq0asl = X60QexitExc_61;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm irfftn_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_19, string_0_sysvq0asl norm_19){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_23;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1227 = (&(*(&result_23)).fld_1);
        {
          (*destX60Qh_1227) = NIM_NIL;
          returnLabelX60Qh_1228: ;}}
      returnLabelX60Qh_1226: ;}}
  result_23.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_105;
  {
    {
      X60Qx_105 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1234: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_106;
  {
    {
      {
        {
          (*(&X60Qx_106)).len_0 = IL64(0);
          (*(&X60Qx_106)).data_0 = NIM_NIL;
          returnLabelX60Qh_1250: ;}}
      {
        {
          X60Qx_106 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_1256: ;}}
      NI64 X60QxX60Qh_1244;
      {
        {
          X60QxX60Qh_1244 = X60Qx_106.len_0;
          returnLabelX60Qh_1266: ;}}
      NI64 X60QxX60Qh_1245 = ndim_0_funtz6gny(x_19);
      if  (X60QxX60Qh_1244 < X60QxX60Qh_1245) {
        while  (NIM_TRUE) {
          {
            NI64 X60QxX60Qh_1246;
            {
              {
                X60QxX60Qh_1246 = X60Qx_106.len_0;
                returnLabelX60Qh_1269: ;}}
            {
              {
                NB8 fencedX60Qh_1272;
                {
                  {
                    fencedX60Qh_1272 = NIM_FALSE;
                    returnLabelX60Qh_1281: ;}}
                NI64 LX60Qh_1273 = (*(&X60Qx_106)).len_0;
                {
                  NI64 X60QxX60Qh_1274;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_1282 = (*(&X60Qx_106));
                    {
                      if  ((!(sX60Qh_1282.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_1285 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1282.data_0)));
                          X60QxX60Qh_1274 = X60QxX60Qh_1285;}}
                      else {
                        {
                          X60QxX60Qh_1274 = IL64(0);}}
                      ;
                      returnLabelX60Qh_1286: ;}}
                  if  ((!(X60QxX60Qh_1274 < ((NI64)(((NI64)(LX60Qh_1273 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_1276;}
                  ;
                  {
                    NB8 X60QxX60Qh_1275;
                    {
                      {
                        NI64 X60QxX60Qh_1290;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_1297 = (*(&X60Qx_106));
                          {
                            if  ((!(sX60Qh_1297.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_1300 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1297.data_0)));
                                X60QxX60Qh_1290 = X60QxX60Qh_1300;}}
                            else {
                              {
                                X60QxX60Qh_1290 = IL64(0);}}
                            ;
                            returnLabelX60Qh_1301: ;}}
                        NI64 oldCapX60Qh_1291 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1290, sizeof(NI64)));
                        NI64 newCapX60Qh_1292 = recalcCap_0_sysvq0asl(oldCapX60Qh_1291, IL64(1));
                        NI64 memSizeX60Qh_1293;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_1304;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1292, sizeof(NI64), &X60QconstRefTempX60Qh_1304);
                            memSizeX60Qh_1293 = X60QconstRefTempX60Qh_1304;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_1306;}
                            ;
                            XC2QXB4QczX60Qh_1305: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1292))) {
                              goto XC2QXB4QceX60Qh_1307;}
                            ;
                            XC2QXB4QctX60Qh_1306: ;
                            {
                              memSizeX60Qh_1293 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_1307: ;
                            returnLabelX60Qh_1308: ;}}
                        void* X60QxX60Qh_1294 = realloc_1_sysvq0asl(((void*)((void*)(*(&X60Qx_106)).data_0)), memSizeX60Qh_1293);
                        NI64* pX60Qh_1295 = ((NI64*)X60QxX60Qh_1294);
                        if  (pX60Qh_1295 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_1293);
                          X60QxX60Qh_1275 = NIM_FALSE;}
                        else {
                          (*(&X60Qx_106)).data_0 = pX60Qh_1295;
                          X60QxX60Qh_1275 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_1296: ;}}
                    if  (X60QxX60Qh_1275) {
                      goto X60QLX60Qh_1276;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1272);}
                goto X60QLX60Qh_1278;
                X60QLX60Qh_1276: ;
                {
                  (*(&X60Qx_106)).data_0[LX60Qh_1273] = X60QxX60Qh_1246;
                  NI64* X60QdesugarX60Qh_1277 = (&(*(&X60Qx_106)).len_0);
                  (*X60QdesugarX60Qh_1277) = ((NI64)((*X60QdesugarX60Qh_1277) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1272);}
                X60QLX60Qh_1278: ;
                returnLabelX60Qh_1279: ;}}}
          {
            {
              X60QxX60Qh_1244 = X60Qx_106.len_0;
              returnLabelX60Qh_1311: ;}}
          X60QxX60Qh_1245 = ndim_0_funtz6gny(x_19);
          if (!(X60QxX60Qh_1244 < X60QxX60Qh_1245)) break;}}
      ;
      XC2QXB4QlxX60Qh_1247: ;
      returnLabelX60Qh_1248: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = overAxes_0_fou1hvkhq(x_19, X60Qx_105, X60Qx_106, NIM_TRUE, NIM_TRUE, norm_19, (string_0_sysvq0asl){
    .bytes_0 = 31090230592432390ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0.fld_0) {
    result_23.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1314 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1314) {
              NB8 X60QxX60Qh_1315 = arcDec_0_sysvq0asl((&(*destX60Qh_1314).r_00));
              if  (X60QxX60Qh_1315) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1314).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1314);}
              ;}
            ;
            returnLabelX60Qh_1316: ;}}
        returnLabelX60Qh_1313: ;}}
    {
      {
        if  ((!(X60Qx_106.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1318 = IL64(0);
            XC2QXB4QlxX60Qh_1319: ;
            NB8 fencedX60Qh_1320;
            {
              {
                fencedX60Qh_1320 = NIM_FALSE;
                returnLabelX60Qh_1323: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_106.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1320);}}
        ;
        returnLabelX60Qh_1321: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
    exc_0_sysvq0asl = X60QexitExc_62;
    return result_23;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_20 = (&result_23.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((*X60Qlhs_20));
  (*X60Qlhs_20) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1324 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1324) = NIM_NIL;
      returnLabelX60Qh_1325: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_0.fld_1);
      returnLabelX60Qh_1327: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_106);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
  exc_0_sysvq0asl = X60QexitExc_63;
  return result_23;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm irfftn_1_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_20, openArray_0_Ij9i6zj_alg6wab0a axes_7, string_0_sysvq0asl norm_20){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_24;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1330 = (&(*(&result_24)).fld_1);
        {
          (*destX60Qh_1330) = NIM_NIL;
          returnLabelX60Qh_1331: ;}}
      returnLabelX60Qh_1329: ;}}
  result_24.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_107;
  {
    {
      X60Qx_107 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1337: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_108;
  {
    {
      {
        NI64 sizeX60Qh_1354 = axes_7.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_1354))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_1354 == IL64(0)) {
                X60Qx_108 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1354, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1359;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1365;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_1354, sizeof(NI64), &X60QconstRefTempX60Qh_1365);
                    memSizeX60Qh_1359 = X60QconstRefTempX60Qh_1365;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1367;}
                    ;
                    XC2QXB4QczX60Qh_1366: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_1354))) {
                      goto XC2QXB4QceX60Qh_1368;}
                    ;
                    XC2QXB4QctX60Qh_1367: ;
                    {
                      memSizeX60Qh_1359 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1368: ;
                    returnLabelX60Qh_1369: ;}}
                void* X60QxX60Qh_1360 = alloc_1_sysvq0asl(memSizeX60Qh_1359);
                X60Qx_108 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1354, .data_0 = ((NI64*)X60QxX60Qh_1360)}
                ;
                if  ((!(X60Qx_108.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1361 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_108.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1359);}
                ;}
              ;
              returnLabelX60Qh_1362: ;}}
          returnLabelX60Qh_1356: ;}}
      if  ((!(X60Qx_108.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_1347;
        {
          {
            NI64 X60QxX60Qh_1372;
            {
              {
                X60QxX60Qh_1372 = axes_7.len_0;
                returnLabelX60Qh_1376: ;}}
            X60QxX60Qh_1347 = ((NI64)(X60QxX60Qh_1372 - IL64(1)));
            returnLabelX60Qh_1373: ;}}
        {
          NI64 X60QlfX60Qh_1348 = IL64(0);
          NI64 X60QiiX60Qh_1349 = X60QlfX60Qh_1348;
          if  (X60QiiX60Qh_1349 <= X60QxX60Qh_1347) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_1350;
                {
                  {
                    X60QiiX60Qh_1350 = (&axes_7.a_0[X60QiiX60Qh_1349]);
                    returnLabelX60Qh_1380: ;}}
                X60Qx_108.data_0[X60QiiX60Qh_1349] = (*X60QiiX60Qh_1350);}
              X60QiiX60Qh_1349 = ((NI64)(X60QiiX60Qh_1349 + IL64(1)));
              if (!(X60QiiX60Qh_1349 <= X60QxX60Qh_1347)) break;}}
          ;
          X60QiiX60Qh_1351: ;}
        XC2QXB4QlxX60Qh_1352: ;}
      ;
      returnLabelX60Qh_1353: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = overAxes_0_fou1hvkhq(x_20, X60Qx_107, X60Qx_108, NIM_TRUE, NIM_TRUE, norm_20, (string_0_sysvq0asl){
    .bytes_0 = 31090230592432390ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0.fld_0) {
    result_24.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1383 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1383) {
              NB8 X60QxX60Qh_1384 = arcDec_0_sysvq0asl((&(*destX60Qh_1383).r_00));
              if  (X60QxX60Qh_1384) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1383).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1383);}
              ;}
            ;
            returnLabelX60Qh_1385: ;}}
        returnLabelX60Qh_1382: ;}}
    {
      {
        if  ((!(X60Qx_108.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1387 = IL64(0);
            XC2QXB4QlxX60Qh_1388: ;
            NB8 fencedX60Qh_1389;
            {
              {
                fencedX60Qh_1389 = NIM_FALSE;
                returnLabelX60Qh_1392: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_108.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1389);}}
        ;
        returnLabelX60Qh_1390: ;}}
    {
      {
        if  ((!(X60Qx_107.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1394 = IL64(0);
            XC2QXB4QlxX60Qh_1395: ;
            NB8 fencedX60Qh_1396;
            {
              {
                fencedX60Qh_1396 = NIM_FALSE;
                returnLabelX60Qh_1399: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_107.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1396);}}
        ;
        returnLabelX60Qh_1397: ;}}
    exc_0_sysvq0asl = X60QexitExc_64;
    return result_24;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_21 = (&result_24.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1400 = (*X60Qlhs_21);
    {
      if  (destX60Qh_1400) {
        NB8 X60QxX60Qh_1401 = arcDec_0_sysvq0asl((&(*destX60Qh_1400).r_00));
        if  (X60QxX60Qh_1401) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1400).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1400);}
        ;}
      ;
      returnLabelX60Qh_1402: ;}}
  (*X60Qlhs_21) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1403 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1403) = NIM_NIL;
      returnLabelX60Qh_1404: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1407 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1407) {
            NB8 X60QxX60Qh_1408 = arcDec_0_sysvq0asl((&(*destX60Qh_1407).r_00));
            if  (X60QxX60Qh_1408) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1407).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1407);}
            ;}
          ;
          returnLabelX60Qh_1409: ;}}
      returnLabelX60Qh_1406: ;}}
  {
    {
      if  ((!(X60Qx_108.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1411 = IL64(0);
          XC2QXB4QlxX60Qh_1412: ;
          NB8 fencedX60Qh_1413;
          {
            {
              fencedX60Qh_1413 = NIM_FALSE;
              returnLabelX60Qh_1416: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_108.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1413);}}
      ;
      returnLabelX60Qh_1414: ;}}
  {
    {
      if  ((!(X60Qx_107.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1418 = IL64(0);
          XC2QXB4QlxX60Qh_1419: ;
          NB8 fencedX60Qh_1420;
          {
            {
              fencedX60Qh_1420 = NIM_FALSE;
              returnLabelX60Qh_1423: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_107.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1420);}}
      ;
      returnLabelX60Qh_1421: ;}}
  exc_0_sysvq0asl = X60QexitExc_65;
  return result_24;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm irfftn_2_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_21, openArray_0_Ij9i6zj_alg6wab0a axes_8, openArray_0_Ij9i6zj_alg6wab0a s_4, string_0_sysvq0asl norm_21){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_25;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1426 = (&(*(&result_25)).fld_1);
        {
          (*destX60Qh_1426) = NIM_NIL;
          returnLabelX60Qh_1427: ;}}
      returnLabelX60Qh_1425: ;}}
  result_25.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_109;
  {
    {
      {
        NI64 sizeX60Qh_1437 = s_4.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_1437))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_1437 == IL64(0)) {
                X60Qx_109 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1437, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1442;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1448;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_1437, sizeof(NI64), &X60QconstRefTempX60Qh_1448);
                    memSizeX60Qh_1442 = X60QconstRefTempX60Qh_1448;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1450;}
                    ;
                    XC2QXB4QczX60Qh_1449: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_1437))) {
                      goto XC2QXB4QceX60Qh_1451;}
                    ;
                    XC2QXB4QctX60Qh_1450: ;
                    {
                      memSizeX60Qh_1442 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1451: ;
                    returnLabelX60Qh_1452: ;}}
                void* X60QxX60Qh_1443 = alloc_1_sysvq0asl(memSizeX60Qh_1442);
                X60Qx_109 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1437, .data_0 = ((NI64*)X60QxX60Qh_1443)}
                ;
                if  ((!(X60Qx_109.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1444 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_109.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1442);}
                ;}
              ;
              returnLabelX60Qh_1445: ;}}
          returnLabelX60Qh_1439: ;}}
      if  ((!(X60Qx_109.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_1430;
        {
          {
            NI64 X60QxX60Qh_1455;
            {
              {
                X60QxX60Qh_1455 = s_4.len_0;
                returnLabelX60Qh_1459: ;}}
            X60QxX60Qh_1430 = ((NI64)(X60QxX60Qh_1455 - IL64(1)));
            returnLabelX60Qh_1456: ;}}
        {
          NI64 X60QlfX60Qh_1431 = IL64(0);
          NI64 X60QiiX60Qh_1432 = X60QlfX60Qh_1431;
          if  (X60QiiX60Qh_1432 <= X60QxX60Qh_1430) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_1433;
                {
                  {
                    X60QiiX60Qh_1433 = (&s_4.a_0[X60QiiX60Qh_1432]);
                    returnLabelX60Qh_1463: ;}}
                X60Qx_109.data_0[X60QiiX60Qh_1432] = (*X60QiiX60Qh_1433);}
              X60QiiX60Qh_1432 = ((NI64)(X60QiiX60Qh_1432 + IL64(1)));
              if (!(X60QiiX60Qh_1432 <= X60QxX60Qh_1430)) break;}}
          ;
          X60QiiX60Qh_1434: ;}
        XC2QXB4QlxX60Qh_1435: ;}
      ;
      returnLabelX60Qh_1436: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_110;
  {
    {
      {
        NI64 sizeX60Qh_1473 = axes_8.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_1473))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_1473 == IL64(0)) {
                X60Qx_110 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1473, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1478;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1484;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_1473, sizeof(NI64), &X60QconstRefTempX60Qh_1484);
                    memSizeX60Qh_1478 = X60QconstRefTempX60Qh_1484;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1486;}
                    ;
                    XC2QXB4QczX60Qh_1485: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_1473))) {
                      goto XC2QXB4QceX60Qh_1487;}
                    ;
                    XC2QXB4QctX60Qh_1486: ;
                    {
                      memSizeX60Qh_1478 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1487: ;
                    returnLabelX60Qh_1488: ;}}
                void* X60QxX60Qh_1479 = alloc_1_sysvq0asl(memSizeX60Qh_1478);
                X60Qx_110 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_1473, .data_0 = ((NI64*)X60QxX60Qh_1479)}
                ;
                if  ((!(X60Qx_110.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1480 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_110.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1478);}
                ;}
              ;
              returnLabelX60Qh_1481: ;}}
          returnLabelX60Qh_1475: ;}}
      if  ((!(X60Qx_110.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_1466;
        {
          {
            NI64 X60QxX60Qh_1491;
            {
              {
                X60QxX60Qh_1491 = axes_8.len_0;
                returnLabelX60Qh_1495: ;}}
            X60QxX60Qh_1466 = ((NI64)(X60QxX60Qh_1491 - IL64(1)));
            returnLabelX60Qh_1492: ;}}
        {
          NI64 X60QlfX60Qh_1467 = IL64(0);
          NI64 X60QiiX60Qh_1468 = X60QlfX60Qh_1467;
          if  (X60QiiX60Qh_1468 <= X60QxX60Qh_1466) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_1469;
                {
                  {
                    X60QiiX60Qh_1469 = (&axes_8.a_0[X60QiiX60Qh_1468]);
                    returnLabelX60Qh_1499: ;}}
                X60Qx_110.data_0[X60QiiX60Qh_1468] = (*X60QiiX60Qh_1469);}
              X60QiiX60Qh_1468 = ((NI64)(X60QiiX60Qh_1468 + IL64(1)));
              if (!(X60QiiX60Qh_1468 <= X60QxX60Qh_1466)) break;}}
          ;
          X60QiiX60Qh_1470: ;}
        XC2QXB4QlxX60Qh_1471: ;}
      ;
      returnLabelX60Qh_1472: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = overAxes_0_fou1hvkhq(x_21, X60Qx_109, X60Qx_110, NIM_TRUE, NIM_TRUE, norm_21, (string_0_sysvq0asl){
    .bytes_0 = 31090230592432390ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0.fld_0) {
    result_25.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1502 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1502) {
              NB8 X60QxX60Qh_1503 = arcDec_0_sysvq0asl((&(*destX60Qh_1502).r_00));
              if  (X60QxX60Qh_1503) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1502).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1502);}
              ;}
            ;
            returnLabelX60Qh_1504: ;}}
        returnLabelX60Qh_1501: ;}}
    {
      {
        if  ((!(X60Qx_110.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1506 = IL64(0);
            XC2QXB4QlxX60Qh_1507: ;
            NB8 fencedX60Qh_1508;
            {
              {
                fencedX60Qh_1508 = NIM_FALSE;
                returnLabelX60Qh_1511: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_110.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1508);}}
        ;
        returnLabelX60Qh_1509: ;}}
    {
      {
        if  ((!(X60Qx_109.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1513 = IL64(0);
            XC2QXB4QlxX60Qh_1514: ;
            NB8 fencedX60Qh_1515;
            {
              {
                fencedX60Qh_1515 = NIM_FALSE;
                returnLabelX60Qh_1518: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_109.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1515);}}
        ;
        returnLabelX60Qh_1516: ;}}
    exc_0_sysvq0asl = X60QexitExc_66;
    return result_25;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&result_25.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1519 = (*X60Qlhs_22);
    {
      if  (destX60Qh_1519) {
        NB8 X60QxX60Qh_1520 = arcDec_0_sysvq0asl((&(*destX60Qh_1519).r_00));
        if  (X60QxX60Qh_1520) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1519).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1519);}
        ;}
      ;
      returnLabelX60Qh_1521: ;}}
  (*X60Qlhs_22) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1522 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1522) = NIM_NIL;
      returnLabelX60Qh_1523: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1526 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1526) {
            NB8 X60QxX60Qh_1527 = arcDec_0_sysvq0asl((&(*destX60Qh_1526).r_00));
            if  (X60QxX60Qh_1527) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1526).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1526);}
            ;}
          ;
          returnLabelX60Qh_1528: ;}}
      returnLabelX60Qh_1525: ;}}
  {
    {
      if  ((!(X60Qx_110.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1530 = IL64(0);
          XC2QXB4QlxX60Qh_1531: ;
          NB8 fencedX60Qh_1532;
          {
            {
              fencedX60Qh_1532 = NIM_FALSE;
              returnLabelX60Qh_1535: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_110.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1532);}}
      ;
      returnLabelX60Qh_1533: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
  exc_0_sysvq0asl = X60QexitExc_67;
  return result_25;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm pitches_0_fou1hvkhq(NI64 first_0, NI64 last_0, NI64 n_8, NF64 d_0, DType_0_dtyez3dct1 dtype_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_26;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&result_26));
  result_26.fld_0 = IL64(0);
  if  (n_8 < IL64(1)) {
    {
      string_0_sysvq0asl X60Qdc_9 = dollarQ_6_Iubkifn_braz3ue8c(n_8);
      NI64 X60Qx_111 = len_4_sysvq0asl(X60Qdc_9);
      string_0_sysvq0asl X60Qdc_10 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_111 + IL64(64))));
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 7310017434502067454ull, .more_0 = (&strlit_0_I5344049636081725843_fou1hvkhq)}
      );
      add_2_sysvq0asl((&X60Qdc_10), X60Qdc_9);
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I10520234568956092726_fou1hvkhq)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_10);
      if  (X60QcanRaise_0) {
        result_26.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_10);
        nimStrDestroy(X60Qdc_9);
        exc_0_sysvq0asl = X60QexitExc_68;
        return result_26;}
      ;
      nimStrDestroy(X60Qdc_10);
      nimStrDestroy(X60Qdc_9);}}
  ;
  DKind_0_dtyez3dct1 X60Qx_112 = kind_0_dtyez3dct1(dtype_0);
  if  ((!(X60Qx_112 == IL64(3)))) {
    {
      string_0_sysvq0asl X60Qdc_11 = name_0_dtyez3dct1(dtype_0);
      NI64 X60Qx_113 = len_4_sysvq0asl(X60Qdc_11);
      string_0_sysvq0asl X60Qdc_12 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_113 + IL64(32))));
      add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
        .bytes_0 = 7954893446713599742ull, .more_0 = (&strlit_0_I3193112845085814852_fou1hvkhq)}
      );
      add_2_sysvq0asl((&X60Qdc_12), X60Qdc_11);
      add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
        .bytes_0 = 2340012980694956798ull, .more_0 = (&strlit_0_I7766896908555421502_fou1hvkhq)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_12);
      if  (X60QcanRaise_1) {
        result_26.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_12);
        nimStrDestroy(X60Qdc_11);
        exc_0_sysvq0asl = X60QexitExc_69;
        return result_26;}
      ;
      nimStrDestroy(X60Qdc_12);
      nimStrDestroy(X60Qdc_11);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_114 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      ((NI64)(((NI64)(last_0 - first_0)) + IL64(1)))}}
  );
  Values_0_val65rcmq1* X60Qlhs_23 = (&result_26.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_23)));
  Values_0_val65rcmq1 X60Qxc_0 = emptyValues_0_val65rcmq1(dtype_0, X60Qx_114);
  (*X60Qlhs_23) = X60Qxc_0;
  NF64 by_0 = ((NF64)(1.0 / ((NF64)(((NF64)n_8) * d_0))));
  NI64 k_4 = first_0;
  if  (k_4 <= last_0) {
    while  (NIM_TRUE) {
      {
        add_0_Irfqsxp_con0ljxz8((&result_26.fld_1.f_0), ((NF64)(((NF64)k_4) * by_0)));
        k_4 = ((NI64)(k_4 + IL64(1)));}
      if (!(k_4 <= last_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
  exc_0_sysvq0asl = X60QexitExc_70;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bothSides_0_fou1hvkhq(NI64 n_9, NF64 d_1, DType_0_dtyez3dct1 dtype_1, Backend_0_dis5o5k5u1 backend_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_27;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((&result_27));
  result_27.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_9 = pitches_0_fou1hvkhq(IL64(0), ((NI64)(((NI64)(n_9 - IL64(1))) / IL64(2))), n_9, d_1, dtype_1);
  if  (v_9.fld_0) {
    result_27.fld_0 = v_9.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_9));
    exc_0_sysvq0asl = X60QexitExc_71;
    return result_27;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm below_0 = pitches_0_fou1hvkhq(((NI64)- ((NI64)(n_9 / IL64(2)))), IL64(-1), n_9, d_1, dtype_1);
  if  (below_0.fld_0) {
    result_27.fld_0 = below_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&below_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_9));
    exc_0_sysvq0asl = X60QexitExc_72;
    return result_27;}
  ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_115 = toOpenArray_1_I4quhor1_ask8eew22((&below_0.fld_1.f_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ikw51oq1_ask5c81m5(X60Qx_115);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_2 = getQ_11_In0lw1jX60Qbody_0_fou1hvkhq(X60Qx_115, X60Qii_0);
          {
            add_0_Irfqsxp_con0ljxz8((&v_9.fld_1.f_0), (*X60Qii_2));}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ikw51oq1_ask5c81m5(X60Qx_115);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  putQ_8_Ijgx1q61_bufycwoyy1((&v_9.fld_1.shape_0), IL64(0), n_9);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = asarray_0_bachjlq201((&v_9.fld_1), backend_0);
  if  (X60QcanRaise_0.fld_0) {
    result_27.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&below_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_9));
    exc_0_sysvq0asl = X60QexitExc_73;
    return result_27;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_27.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((*X60Qlhs_24));
  (*X60Qlhs_24) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&below_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&v_9));
  exc_0_sysvq0asl = X60QexitExc_74;
  return result_27;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm oneSide_0_fou1hvkhq(NI64 n_10, NF64 d_2, DType_0_dtyez3dct1 dtype_2, Backend_0_dis5o5k5u1 backend_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_29;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((&result_29));
  result_29.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_116 = pitches_0_fou1hvkhq(IL64(0), ((NI64)(n_10 / IL64(2))), n_10, d_2, dtype_2);
  if  (X60Qx_116.fld_0) {
    result_29.fld_0 = X60Qx_116.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&X60Qx_116));
    exc_0_sysvq0asl = X60QexitExc_75;
    return result_29;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = asarray_0_bachjlq201((&X60Qx_116.fld_1), backend_1);
  if  (X60QcanRaise_0.fld_0) {
    result_29.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&X60Qx_116));
    exc_0_sysvq0asl = X60QexitExc_76;
    return result_29;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_25 = (&result_29.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((*X60Qlhs_25));
  (*X60Qlhs_25) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq((&X60Qx_116));
  exc_0_sysvq0asl = X60QexitExc_77;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fftfreq_0_fou1hvkhq(NI64 n_11, NF64 d_3, Backend_0_dis5o5k5u1 backend_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_30;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1538 = (&(*(&result_30)).fld_1);
        {
          (*destX60Qh_1538) = NIM_NIL;
          returnLabelX60Qh_1539: ;}}
      returnLabelX60Qh_1537: ;}}
  result_30.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_117 = fitted_0_defnmf4di(IL64(10), backend_2);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bothSides_0_fou1hvkhq(n_11, d_3, X60Qx_117, backend_2);
  if  (X60QcanRaise_0.fld_0) {
    result_30.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1542 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1542) {
              NB8 X60QxX60Qh_1543 = arcDec_0_sysvq0asl((&(*destX60Qh_1542).r_00));
              if  (X60QxX60Qh_1543) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1542).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1542);}
              ;}
            ;
            returnLabelX60Qh_1544: ;}}
        returnLabelX60Qh_1541: ;}}
    exc_0_sysvq0asl = X60QexitExc_78;
    return result_30;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_26 = (&result_30.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1545 = (*X60Qlhs_26);
    {
      if  (destX60Qh_1545) {
        NB8 X60QxX60Qh_1546 = arcDec_0_sysvq0asl((&(*destX60Qh_1545).r_00));
        if  (X60QxX60Qh_1546) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1545).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1545);}
        ;}
      ;
      returnLabelX60Qh_1547: ;}}
  (*X60Qlhs_26) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1548 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1548) = NIM_NIL;
      returnLabelX60Qh_1549: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1552 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1552) {
            NB8 X60QxX60Qh_1553 = arcDec_0_sysvq0asl((&(*destX60Qh_1552).r_00));
            if  (X60QxX60Qh_1553) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1552).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1552);}
            ;}
          ;
          returnLabelX60Qh_1554: ;}}
      returnLabelX60Qh_1551: ;}}
  exc_0_sysvq0asl = X60QexitExc_79;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fftfreq_1_fou1hvkhq(NI64 n_12, NF64 d_4, DType_0_dtyez3dct1 dtype_3, Backend_0_dis5o5k5u1 backend_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_31;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1557 = (&(*(&result_31)).fld_1);
        {
          (*destX60Qh_1557) = NIM_NIL;
          returnLabelX60Qh_1558: ;}}
      returnLabelX60Qh_1556: ;}}
  result_31.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bothSides_0_fou1hvkhq(n_12, d_4, dtype_3, backend_3);
  if  (X60QcanRaise_0.fld_0) {
    result_31.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1561 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1561) {
              NB8 X60QxX60Qh_1562 = arcDec_0_sysvq0asl((&(*destX60Qh_1561).r_00));
              if  (X60QxX60Qh_1562) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1561).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1561);}
              ;}
            ;
            returnLabelX60Qh_1563: ;}}
        returnLabelX60Qh_1560: ;}}
    exc_0_sysvq0asl = X60QexitExc_80;
    return result_31;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_27 = (&result_31.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1564 = (*X60Qlhs_27);
    {
      if  (destX60Qh_1564) {
        NB8 X60QxX60Qh_1565 = arcDec_0_sysvq0asl((&(*destX60Qh_1564).r_00));
        if  (X60QxX60Qh_1565) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1564).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1564);}
        ;}
      ;
      returnLabelX60Qh_1566: ;}}
  (*X60Qlhs_27) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1567 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1567) = NIM_NIL;
      returnLabelX60Qh_1568: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1571 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1571) {
            NB8 X60QxX60Qh_1572 = arcDec_0_sysvq0asl((&(*destX60Qh_1571).r_00));
            if  (X60QxX60Qh_1572) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1571).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1571);}
            ;}
          ;
          returnLabelX60Qh_1573: ;}}
      returnLabelX60Qh_1570: ;}}
  exc_0_sysvq0asl = X60QexitExc_81;
  return result_31;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fftfreq_2_fou1hvkhq(NI64 n_13, NF64 d_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_32;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1576 = (&(*(&result_32)).fld_1);
        {
          (*destX60Qh_1576) = NIM_NIL;
          returnLabelX60Qh_1577: ;}}
      returnLabelX60Qh_1575: ;}}
  result_32.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_118 = dtype_0_bachjlq201(like_0);
  Backend_0_dis5o5k5u1 X60Qx_119 = backend_1_bachjlq201(like_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bothSides_0_fou1hvkhq(n_13, d_5, X60Qx_118, X60Qx_119);
  if  (X60QcanRaise_0.fld_0) {
    result_32.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1580 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1580) {
              NB8 X60QxX60Qh_1581 = arcDec_0_sysvq0asl((&(*destX60Qh_1580).r_00));
              if  (X60QxX60Qh_1581) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1580).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1580);}
              ;}
            ;
            returnLabelX60Qh_1582: ;}}
        returnLabelX60Qh_1579: ;}}
    exc_0_sysvq0asl = X60QexitExc_82;
    return result_32;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&result_32.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1583 = (*X60Qlhs_28);
    {
      if  (destX60Qh_1583) {
        NB8 X60QxX60Qh_1584 = arcDec_0_sysvq0asl((&(*destX60Qh_1583).r_00));
        if  (X60QxX60Qh_1584) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1583).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1583);}
        ;}
      ;
      returnLabelX60Qh_1585: ;}}
  (*X60Qlhs_28) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1586 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1586) = NIM_NIL;
      returnLabelX60Qh_1587: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1590 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1590) {
            NB8 X60QxX60Qh_1591 = arcDec_0_sysvq0asl((&(*destX60Qh_1590).r_00));
            if  (X60QxX60Qh_1591) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1590).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1590);}
            ;}
          ;
          returnLabelX60Qh_1592: ;}}
      returnLabelX60Qh_1589: ;}}
  exc_0_sysvq0asl = X60QexitExc_83;
  return result_32;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rfftfreq_0_fou1hvkhq(NI64 n_14, NF64 d_6, Backend_0_dis5o5k5u1 backend_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_33;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1595 = (&(*(&result_33)).fld_1);
        {
          (*destX60Qh_1595) = NIM_NIL;
          returnLabelX60Qh_1596: ;}}
      returnLabelX60Qh_1594: ;}}
  result_33.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_120 = fitted_0_defnmf4di(IL64(10), backend_4);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = oneSide_0_fou1hvkhq(n_14, d_6, X60Qx_120, backend_4);
  if  (X60QcanRaise_0.fld_0) {
    result_33.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1599 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1599) {
              NB8 X60QxX60Qh_1600 = arcDec_0_sysvq0asl((&(*destX60Qh_1599).r_00));
              if  (X60QxX60Qh_1600) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1599).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1599);}
              ;}
            ;
            returnLabelX60Qh_1601: ;}}
        returnLabelX60Qh_1598: ;}}
    exc_0_sysvq0asl = X60QexitExc_84;
    return result_33;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_29 = (&result_33.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1602 = (*X60Qlhs_29);
    {
      if  (destX60Qh_1602) {
        NB8 X60QxX60Qh_1603 = arcDec_0_sysvq0asl((&(*destX60Qh_1602).r_00));
        if  (X60QxX60Qh_1603) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1602).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1602);}
        ;}
      ;
      returnLabelX60Qh_1604: ;}}
  (*X60Qlhs_29) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1605 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1605) = NIM_NIL;
      returnLabelX60Qh_1606: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1609 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1609) {
            NB8 X60QxX60Qh_1610 = arcDec_0_sysvq0asl((&(*destX60Qh_1609).r_00));
            if  (X60QxX60Qh_1610) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1609).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1609);}
            ;}
          ;
          returnLabelX60Qh_1611: ;}}
      returnLabelX60Qh_1608: ;}}
  exc_0_sysvq0asl = X60QexitExc_85;
  return result_33;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rfftfreq_1_fou1hvkhq(NI64 n_15, NF64 d_7, DType_0_dtyez3dct1 dtype_4, Backend_0_dis5o5k5u1 backend_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_34;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1614 = (&(*(&result_34)).fld_1);
        {
          (*destX60Qh_1614) = NIM_NIL;
          returnLabelX60Qh_1615: ;}}
      returnLabelX60Qh_1613: ;}}
  result_34.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = oneSide_0_fou1hvkhq(n_15, d_7, dtype_4, backend_5);
  if  (X60QcanRaise_0.fld_0) {
    result_34.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1618 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1618) {
              NB8 X60QxX60Qh_1619 = arcDec_0_sysvq0asl((&(*destX60Qh_1618).r_00));
              if  (X60QxX60Qh_1619) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1618).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1618);}
              ;}
            ;
            returnLabelX60Qh_1620: ;}}
        returnLabelX60Qh_1617: ;}}
    exc_0_sysvq0asl = X60QexitExc_86;
    return result_34;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_34.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1621 = (*X60Qlhs_30);
    {
      if  (destX60Qh_1621) {
        NB8 X60QxX60Qh_1622 = arcDec_0_sysvq0asl((&(*destX60Qh_1621).r_00));
        if  (X60QxX60Qh_1622) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1621).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1621);}
        ;}
      ;
      returnLabelX60Qh_1623: ;}}
  (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1624 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1624) = NIM_NIL;
      returnLabelX60Qh_1625: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1628 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1628) {
            NB8 X60QxX60Qh_1629 = arcDec_0_sysvq0asl((&(*destX60Qh_1628).r_00));
            if  (X60QxX60Qh_1629) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1628).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1628);}
            ;}
          ;
          returnLabelX60Qh_1630: ;}}
      returnLabelX60Qh_1627: ;}}
  exc_0_sysvq0asl = X60QexitExc_87;
  return result_34;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rfftfreq_2_fou1hvkhq(NI64 n_16, NF64 d_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_35;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1633 = (&(*(&result_35)).fld_1);
        {
          (*destX60Qh_1633) = NIM_NIL;
          returnLabelX60Qh_1634: ;}}
      returnLabelX60Qh_1632: ;}}
  result_35.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_121 = dtype_0_bachjlq201(like_1);
  Backend_0_dis5o5k5u1 X60Qx_122 = backend_1_bachjlq201(like_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = oneSide_0_fou1hvkhq(n_16, d_8, X60Qx_121, X60Qx_122);
  if  (X60QcanRaise_0.fld_0) {
    result_35.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1637 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1637) {
              NB8 X60QxX60Qh_1638 = arcDec_0_sysvq0asl((&(*destX60Qh_1637).r_00));
              if  (X60QxX60Qh_1638) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1637).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1637);}
              ;}
            ;
            returnLabelX60Qh_1639: ;}}
        returnLabelX60Qh_1636: ;}}
    exc_0_sysvq0asl = X60QexitExc_88;
    return result_35;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_31 = (&result_35.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1640 = (*X60Qlhs_31);
    {
      if  (destX60Qh_1640) {
        NB8 X60QxX60Qh_1641 = arcDec_0_sysvq0asl((&(*destX60Qh_1640).r_00));
        if  (X60QxX60Qh_1641) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1640).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1640);}
        ;}
      ;
      returnLabelX60Qh_1642: ;}}
  (*X60Qlhs_31) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1643 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1643) = NIM_NIL;
      returnLabelX60Qh_1644: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1647 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1647) {
            NB8 X60QxX60Qh_1648 = arcDec_0_sysvq0asl((&(*destX60Qh_1647).r_00));
            if  (X60QxX60Qh_1648) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1647).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1647);}
            ;}
          ;
          returnLabelX60Qh_1649: ;}}
      returnLabelX60Qh_1646: ;}}
  exc_0_sysvq0asl = X60QexitExc_89;
  return result_35;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm moved_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_22, openArray_0_Ij9i6zj_alg6wab0a axes_9, NB8 back_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_36;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((&result_36));
  result_36.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a by_1 = newSeqUninit_0_I7whkjh1X60Qbody_0_fou1hvkhq(IL64(0));
  {
    NI64 X60Qii_4 = IL64(0);
    NI64 X60Qii_5 = len_6_I1j98r6_ans73xenm(axes_9);
    if  (X60Qii_4 < X60Qii_5) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_6 = getQ_11_I07krrj1X60Qbody_0_fou1hvkhq(axes_9, X60Qii_4);
          {
            seq_0_Iotb7mc_alg6wab0a X60Qii_8 = shape_0_bachjlq201(x_22);
            NI64 X60Qii_9 = ndim_0_funtz6gny(x_22);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_10 = axisIndex_0_shahzjeb5((*X60Qii_6), X60Qii_9);
            if  (X60Qii_10.fld_0) {
              result_36.fld_0 = X60Qii_10.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(by_1);
              exc_0_sysvq0asl = X60QexitExc_90;
              return result_36;}
            ;
            NI64* X60Qii_11 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_8), X60Qii_10.fld_1);
            NI64 X60Qii_12 = (*X60Qii_11);
            NI64 X60Qii_13;
            if  (back_2) {
              {
                X60Qii_13 = ((NI64)- ((NI64)(X60Qii_12 / IL64(2))));}}
            else {
              {
                X60Qii_13 = ((NI64)(X60Qii_12 / IL64(2)));}}
            ;
            add_0_I8fahwb_ask5c81m5((&by_1), X60Qii_13);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_8);}
          X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
        X60Qii_5 = len_6_I1j98r6_ans73xenm(axes_9);
        if (!(X60Qii_4 < X60Qii_5)) break;}}
    ;
    X60Qii_7: ;}
  XC2QXB4Qlx_1: ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_128 = toOpenArray_1_I0f1kd4_ans73xenm((&by_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = roll_2_funtz6gny(x_22, X60Qx_128, axes_9);
  if  (X60QcanRaise_0.fld_0) {
    result_36.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(by_1);
    exc_0_sysvq0asl = X60QexitExc_91;
    return result_36;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_36.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((*X60Qlhs_32));
  (*X60Qlhs_32) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(by_1);
  exc_0_sysvq0asl = X60QexitExc_92;
  return result_36;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fftshift_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_23){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_37;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1652 = (&(*(&result_37)).fld_1);
        {
          (*destX60Qh_1652) = NIM_NIL;
          returnLabelX60Qh_1653: ;}}
      returnLabelX60Qh_1651: ;}}
  result_37.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_129;
  {
    {
      {
        {
          (*(&X60Qx_129)).len_0 = IL64(0);
          (*(&X60Qx_129)).data_0 = NIM_NIL;
          returnLabelX60Qh_1662: ;}}
      {
        {
          X60Qx_129 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_1668: ;}}
      NI64 X60QxX60Qh_1656;
      {
        {
          X60QxX60Qh_1656 = X60Qx_129.len_0;
          returnLabelX60Qh_1678: ;}}
      NI64 X60QxX60Qh_1657 = ndim_0_funtz6gny(x_23);
      if  (X60QxX60Qh_1656 < X60QxX60Qh_1657) {
        while  (NIM_TRUE) {
          {
            NI64 X60QxX60Qh_1658;
            {
              {
                X60QxX60Qh_1658 = X60Qx_129.len_0;
                returnLabelX60Qh_1681: ;}}
            {
              {
                NB8 fencedX60Qh_1684;
                {
                  {
                    fencedX60Qh_1684 = NIM_FALSE;
                    returnLabelX60Qh_1693: ;}}
                NI64 LX60Qh_1685 = (*(&X60Qx_129)).len_0;
                {
                  NI64 X60QxX60Qh_1686;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_1694 = (*(&X60Qx_129));
                    {
                      if  ((!(sX60Qh_1694.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_1697 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1694.data_0)));
                          X60QxX60Qh_1686 = X60QxX60Qh_1697;}}
                      else {
                        {
                          X60QxX60Qh_1686 = IL64(0);}}
                      ;
                      returnLabelX60Qh_1698: ;}}
                  if  ((!(X60QxX60Qh_1686 < ((NI64)(((NI64)(LX60Qh_1685 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_1688;}
                  ;
                  {
                    NB8 X60QxX60Qh_1687;
                    {
                      {
                        NI64 X60QxX60Qh_1702;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_1709 = (*(&X60Qx_129));
                          {
                            if  ((!(sX60Qh_1709.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_1712 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1709.data_0)));
                                X60QxX60Qh_1702 = X60QxX60Qh_1712;}}
                            else {
                              {
                                X60QxX60Qh_1702 = IL64(0);}}
                            ;
                            returnLabelX60Qh_1713: ;}}
                        NI64 oldCapX60Qh_1703 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1702, sizeof(NI64)));
                        NI64 newCapX60Qh_1704 = recalcCap_0_sysvq0asl(oldCapX60Qh_1703, IL64(1));
                        NI64 memSizeX60Qh_1705;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_1716;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1704, sizeof(NI64), &X60QconstRefTempX60Qh_1716);
                            memSizeX60Qh_1705 = X60QconstRefTempX60Qh_1716;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_1718;}
                            ;
                            XC2QXB4QczX60Qh_1717: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1704))) {
                              goto XC2QXB4QceX60Qh_1719;}
                            ;
                            XC2QXB4QctX60Qh_1718: ;
                            {
                              memSizeX60Qh_1705 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_1719: ;
                            returnLabelX60Qh_1720: ;}}
                        void* X60QxX60Qh_1706 = realloc_1_sysvq0asl(((void*)((void*)(*(&X60Qx_129)).data_0)), memSizeX60Qh_1705);
                        NI64* pX60Qh_1707 = ((NI64*)X60QxX60Qh_1706);
                        if  (pX60Qh_1707 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_1705);
                          X60QxX60Qh_1687 = NIM_FALSE;}
                        else {
                          (*(&X60Qx_129)).data_0 = pX60Qh_1707;
                          X60QxX60Qh_1687 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_1708: ;}}
                    if  (X60QxX60Qh_1687) {
                      goto X60QLX60Qh_1688;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1684);}
                goto X60QLX60Qh_1690;
                X60QLX60Qh_1688: ;
                {
                  (*(&X60Qx_129)).data_0[LX60Qh_1685] = X60QxX60Qh_1658;
                  NI64* X60QdesugarX60Qh_1689 = (&(*(&X60Qx_129)).len_0);
                  (*X60QdesugarX60Qh_1689) = ((NI64)((*X60QdesugarX60Qh_1689) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1684);}
                X60QLX60Qh_1690: ;
                returnLabelX60Qh_1691: ;}}}
          {
            {
              X60QxX60Qh_1656 = X60Qx_129.len_0;
              returnLabelX60Qh_1723: ;}}
          X60QxX60Qh_1657 = ndim_0_funtz6gny(x_23);
          if (!(X60QxX60Qh_1656 < X60QxX60Qh_1657)) break;}}
      ;
      XC2QXB4QlxX60Qh_1659: ;
      returnLabelX60Qh_1660: ;}}
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_130;
  {
    {
      NI64* X60QxX60Qh_1726;
      {
        {
          X60QxX60Qh_1726 = (*(&X60Qx_129)).data_0;
          returnLabelX60Qh_1730: ;}}
      X60Qx_130 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_1726, .len_0 = (*(&X60Qx_129)).len_0}
      ;
      returnLabelX60Qh_1727: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = moved_0_fou1hvkhq(x_23, X60Qx_130, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_37.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1733 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1733) {
              NB8 X60QxX60Qh_1734 = arcDec_0_sysvq0asl((&(*destX60Qh_1733).r_00));
              if  (X60QxX60Qh_1734) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1733).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1733);}
              ;}
            ;
            returnLabelX60Qh_1735: ;}}
        returnLabelX60Qh_1732: ;}}
    {
      {
        if  ((!(X60Qx_129.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1737 = IL64(0);
            XC2QXB4QlxX60Qh_1738: ;
            NB8 fencedX60Qh_1739;
            {
              {
                fencedX60Qh_1739 = NIM_FALSE;
                returnLabelX60Qh_1742: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_129.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1739);}}
        ;
        returnLabelX60Qh_1740: ;}}
    exc_0_sysvq0asl = X60QexitExc_93;
    return result_37;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_33 = (&result_37.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1743 = (*X60Qlhs_33);
    {
      if  (destX60Qh_1743) {
        NB8 X60QxX60Qh_1744 = arcDec_0_sysvq0asl((&(*destX60Qh_1743).r_00));
        if  (X60QxX60Qh_1744) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1743).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1743);}
        ;}
      ;
      returnLabelX60Qh_1745: ;}}
  (*X60Qlhs_33) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1746 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1746) = NIM_NIL;
      returnLabelX60Qh_1747: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1750 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1750) {
            NB8 X60QxX60Qh_1751 = arcDec_0_sysvq0asl((&(*destX60Qh_1750).r_00));
            if  (X60QxX60Qh_1751) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1750).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1750);}
            ;}
          ;
          returnLabelX60Qh_1752: ;}}
      returnLabelX60Qh_1749: ;}}
  {
    {
      if  ((!(X60Qx_129.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1754 = IL64(0);
          XC2QXB4QlxX60Qh_1755: ;
          NB8 fencedX60Qh_1756;
          {
            {
              fencedX60Qh_1756 = NIM_FALSE;
              returnLabelX60Qh_1759: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_129.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1756);}}
      ;
      returnLabelX60Qh_1757: ;}}
  exc_0_sysvq0asl = X60QexitExc_94;
  return result_37;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fftshift_1_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_24, NI64 axes_10){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_38;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1762 = (&(*(&result_38)).fld_1);
        {
          (*destX60Qh_1762) = NIM_NIL;
          returnLabelX60Qh_1763: ;}}
      returnLabelX60Qh_1761: ;}}
  result_38.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_131 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      axes_10}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_132;
  {
    {
      NI64* X60QxX60Qh_1766;
      {
        {
          X60QxX60Qh_1766 = (*(&X60Qx_131)).data_0;
          returnLabelX60Qh_1770: ;}}
      X60Qx_132 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_1766, .len_0 = (*(&X60Qx_131)).len_0}
      ;
      returnLabelX60Qh_1767: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = moved_0_fou1hvkhq(x_24, X60Qx_132, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_38.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1773 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1773) {
              NB8 X60QxX60Qh_1774 = arcDec_0_sysvq0asl((&(*destX60Qh_1773).r_00));
              if  (X60QxX60Qh_1774) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1773).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1773);}
              ;}
            ;
            returnLabelX60Qh_1775: ;}}
        returnLabelX60Qh_1772: ;}}
    {
      {
        if  ((!(X60Qx_131.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1777 = IL64(0);
            XC2QXB4QlxX60Qh_1778: ;
            NB8 fencedX60Qh_1779;
            {
              {
                fencedX60Qh_1779 = NIM_FALSE;
                returnLabelX60Qh_1782: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_131.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1779);}}
        ;
        returnLabelX60Qh_1780: ;}}
    exc_0_sysvq0asl = X60QexitExc_95;
    return result_38;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_38.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1783 = (*X60Qlhs_34);
    {
      if  (destX60Qh_1783) {
        NB8 X60QxX60Qh_1784 = arcDec_0_sysvq0asl((&(*destX60Qh_1783).r_00));
        if  (X60QxX60Qh_1784) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1783).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1783);}
        ;}
      ;
      returnLabelX60Qh_1785: ;}}
  (*X60Qlhs_34) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1786 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1786) = NIM_NIL;
      returnLabelX60Qh_1787: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1790 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1790) {
            NB8 X60QxX60Qh_1791 = arcDec_0_sysvq0asl((&(*destX60Qh_1790).r_00));
            if  (X60QxX60Qh_1791) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1790).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1790);}
            ;}
          ;
          returnLabelX60Qh_1792: ;}}
      returnLabelX60Qh_1789: ;}}
  {
    {
      if  ((!(X60Qx_131.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1794 = IL64(0);
          XC2QXB4QlxX60Qh_1795: ;
          NB8 fencedX60Qh_1796;
          {
            {
              fencedX60Qh_1796 = NIM_FALSE;
              returnLabelX60Qh_1799: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_131.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1796);}}
      ;
      returnLabelX60Qh_1797: ;}}
  exc_0_sysvq0asl = X60QexitExc_96;
  return result_38;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fftshift_2_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_25, openArray_0_Ij9i6zj_alg6wab0a axes_11){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_39;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1802 = (&(*(&result_39)).fld_1);
        {
          (*destX60Qh_1802) = NIM_NIL;
          returnLabelX60Qh_1803: ;}}
      returnLabelX60Qh_1801: ;}}
  result_39.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = moved_0_fou1hvkhq(x_25, axes_11, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_39.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1806 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1806) {
              NB8 X60QxX60Qh_1807 = arcDec_0_sysvq0asl((&(*destX60Qh_1806).r_00));
              if  (X60QxX60Qh_1807) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1806).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1806);}
              ;}
            ;
            returnLabelX60Qh_1808: ;}}
        returnLabelX60Qh_1805: ;}}
    exc_0_sysvq0asl = X60QexitExc_97;
    return result_39;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_35 = (&result_39.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1809 = (*X60Qlhs_35);
    {
      if  (destX60Qh_1809) {
        NB8 X60QxX60Qh_1810 = arcDec_0_sysvq0asl((&(*destX60Qh_1809).r_00));
        if  (X60QxX60Qh_1810) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1809).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1809);}
        ;}
      ;
      returnLabelX60Qh_1811: ;}}
  (*X60Qlhs_35) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1812 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1812) = NIM_NIL;
      returnLabelX60Qh_1813: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1816 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1816) {
            NB8 X60QxX60Qh_1817 = arcDec_0_sysvq0asl((&(*destX60Qh_1816).r_00));
            if  (X60QxX60Qh_1817) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1816).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1816);}
            ;}
          ;
          returnLabelX60Qh_1818: ;}}
      returnLabelX60Qh_1815: ;}}
  exc_0_sysvq0asl = X60QexitExc_98;
  return result_39;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ifftshift_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_26){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_40;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1821 = (&(*(&result_40)).fld_1);
        {
          (*destX60Qh_1821) = NIM_NIL;
          returnLabelX60Qh_1822: ;}}
      returnLabelX60Qh_1820: ;}}
  result_40.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_133;
  {
    {
      {
        {
          (*(&X60Qx_133)).len_0 = IL64(0);
          (*(&X60Qx_133)).data_0 = NIM_NIL;
          returnLabelX60Qh_1831: ;}}
      {
        {
          X60Qx_133 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_1837: ;}}
      NI64 X60QxX60Qh_1825;
      {
        {
          X60QxX60Qh_1825 = X60Qx_133.len_0;
          returnLabelX60Qh_1847: ;}}
      NI64 X60QxX60Qh_1826 = ndim_0_funtz6gny(x_26);
      if  (X60QxX60Qh_1825 < X60QxX60Qh_1826) {
        while  (NIM_TRUE) {
          {
            NI64 X60QxX60Qh_1827;
            {
              {
                X60QxX60Qh_1827 = X60Qx_133.len_0;
                returnLabelX60Qh_1850: ;}}
            {
              {
                NB8 fencedX60Qh_1853;
                {
                  {
                    fencedX60Qh_1853 = NIM_FALSE;
                    returnLabelX60Qh_1862: ;}}
                NI64 LX60Qh_1854 = (*(&X60Qx_133)).len_0;
                {
                  NI64 X60QxX60Qh_1855;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_1863 = (*(&X60Qx_133));
                    {
                      if  ((!(sX60Qh_1863.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_1866 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1863.data_0)));
                          X60QxX60Qh_1855 = X60QxX60Qh_1866;}}
                      else {
                        {
                          X60QxX60Qh_1855 = IL64(0);}}
                      ;
                      returnLabelX60Qh_1867: ;}}
                  if  ((!(X60QxX60Qh_1855 < ((NI64)(((NI64)(LX60Qh_1854 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_1857;}
                  ;
                  {
                    NB8 X60QxX60Qh_1856;
                    {
                      {
                        NI64 X60QxX60Qh_1871;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_1878 = (*(&X60Qx_133));
                          {
                            if  ((!(sX60Qh_1878.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_1881 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1878.data_0)));
                                X60QxX60Qh_1871 = X60QxX60Qh_1881;}}
                            else {
                              {
                                X60QxX60Qh_1871 = IL64(0);}}
                            ;
                            returnLabelX60Qh_1882: ;}}
                        NI64 oldCapX60Qh_1872 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1871, sizeof(NI64)));
                        NI64 newCapX60Qh_1873 = recalcCap_0_sysvq0asl(oldCapX60Qh_1872, IL64(1));
                        NI64 memSizeX60Qh_1874;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_1885;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1873, sizeof(NI64), &X60QconstRefTempX60Qh_1885);
                            memSizeX60Qh_1874 = X60QconstRefTempX60Qh_1885;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_1887;}
                            ;
                            XC2QXB4QczX60Qh_1886: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1873))) {
                              goto XC2QXB4QceX60Qh_1888;}
                            ;
                            XC2QXB4QctX60Qh_1887: ;
                            {
                              memSizeX60Qh_1874 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_1888: ;
                            returnLabelX60Qh_1889: ;}}
                        void* X60QxX60Qh_1875 = realloc_1_sysvq0asl(((void*)((void*)(*(&X60Qx_133)).data_0)), memSizeX60Qh_1874);
                        NI64* pX60Qh_1876 = ((NI64*)X60QxX60Qh_1875);
                        if  (pX60Qh_1876 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_1874);
                          X60QxX60Qh_1856 = NIM_FALSE;}
                        else {
                          (*(&X60Qx_133)).data_0 = pX60Qh_1876;
                          X60QxX60Qh_1856 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_1877: ;}}
                    if  (X60QxX60Qh_1856) {
                      goto X60QLX60Qh_1857;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1853);}
                goto X60QLX60Qh_1859;
                X60QLX60Qh_1857: ;
                {
                  (*(&X60Qx_133)).data_0[LX60Qh_1854] = X60QxX60Qh_1827;
                  NI64* X60QdesugarX60Qh_1858 = (&(*(&X60Qx_133)).len_0);
                  (*X60QdesugarX60Qh_1858) = ((NI64)((*X60QdesugarX60Qh_1858) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1853);}
                X60QLX60Qh_1859: ;
                returnLabelX60Qh_1860: ;}}}
          {
            {
              X60QxX60Qh_1825 = X60Qx_133.len_0;
              returnLabelX60Qh_1892: ;}}
          X60QxX60Qh_1826 = ndim_0_funtz6gny(x_26);
          if (!(X60QxX60Qh_1825 < X60QxX60Qh_1826)) break;}}
      ;
      XC2QXB4QlxX60Qh_1828: ;
      returnLabelX60Qh_1829: ;}}
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_134;
  {
    {
      NI64* X60QxX60Qh_1895;
      {
        {
          X60QxX60Qh_1895 = (*(&X60Qx_133)).data_0;
          returnLabelX60Qh_1899: ;}}
      X60Qx_134 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_1895, .len_0 = (*(&X60Qx_133)).len_0}
      ;
      returnLabelX60Qh_1896: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = moved_0_fou1hvkhq(x_26, X60Qx_134, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_40.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1902 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1902) {
              NB8 X60QxX60Qh_1903 = arcDec_0_sysvq0asl((&(*destX60Qh_1902).r_00));
              if  (X60QxX60Qh_1903) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1902).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1902);}
              ;}
            ;
            returnLabelX60Qh_1904: ;}}
        returnLabelX60Qh_1901: ;}}
    {
      {
        if  ((!(X60Qx_133.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1906 = IL64(0);
            XC2QXB4QlxX60Qh_1907: ;
            NB8 fencedX60Qh_1908;
            {
              {
                fencedX60Qh_1908 = NIM_FALSE;
                returnLabelX60Qh_1911: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_133.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1908);}}
        ;
        returnLabelX60Qh_1909: ;}}
    exc_0_sysvq0asl = X60QexitExc_99;
    return result_40;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_40.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1912 = (*X60Qlhs_36);
    {
      if  (destX60Qh_1912) {
        NB8 X60QxX60Qh_1913 = arcDec_0_sysvq0asl((&(*destX60Qh_1912).r_00));
        if  (X60QxX60Qh_1913) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1912).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1912);}
        ;}
      ;
      returnLabelX60Qh_1914: ;}}
  (*X60Qlhs_36) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1915 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1915) = NIM_NIL;
      returnLabelX60Qh_1916: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1919 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1919) {
            NB8 X60QxX60Qh_1920 = arcDec_0_sysvq0asl((&(*destX60Qh_1919).r_00));
            if  (X60QxX60Qh_1920) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1919).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1919);}
            ;}
          ;
          returnLabelX60Qh_1921: ;}}
      returnLabelX60Qh_1918: ;}}
  {
    {
      if  ((!(X60Qx_133.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1923 = IL64(0);
          XC2QXB4QlxX60Qh_1924: ;
          NB8 fencedX60Qh_1925;
          {
            {
              fencedX60Qh_1925 = NIM_FALSE;
              returnLabelX60Qh_1928: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_133.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1925);}}
      ;
      returnLabelX60Qh_1926: ;}}
  exc_0_sysvq0asl = X60QexitExc_100;
  return result_40;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ifftshift_1_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_27, NI64 axes_12){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_41;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1931 = (&(*(&result_41)).fld_1);
        {
          (*destX60Qh_1931) = NIM_NIL;
          returnLabelX60Qh_1932: ;}}
      returnLabelX60Qh_1930: ;}}
  result_41.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_135 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      axes_12}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_136;
  {
    {
      NI64* X60QxX60Qh_1935;
      {
        {
          X60QxX60Qh_1935 = (*(&X60Qx_135)).data_0;
          returnLabelX60Qh_1939: ;}}
      X60Qx_136 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_1935, .len_0 = (*(&X60Qx_135)).len_0}
      ;
      returnLabelX60Qh_1936: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = moved_0_fou1hvkhq(x_27, X60Qx_136, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_41.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1942 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1942) {
              NB8 X60QxX60Qh_1943 = arcDec_0_sysvq0asl((&(*destX60Qh_1942).r_00));
              if  (X60QxX60Qh_1943) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1942).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1942);}
              ;}
            ;
            returnLabelX60Qh_1944: ;}}
        returnLabelX60Qh_1941: ;}}
    {
      {
        if  ((!(X60Qx_135.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1946 = IL64(0);
            XC2QXB4QlxX60Qh_1947: ;
            NB8 fencedX60Qh_1948;
            {
              {
                fencedX60Qh_1948 = NIM_FALSE;
                returnLabelX60Qh_1951: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_135.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1948);}}
        ;
        returnLabelX60Qh_1949: ;}}
    exc_0_sysvq0asl = X60QexitExc_101;
    return result_41;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_37 = (&result_41.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1952 = (*X60Qlhs_37);
    {
      if  (destX60Qh_1952) {
        NB8 X60QxX60Qh_1953 = arcDec_0_sysvq0asl((&(*destX60Qh_1952).r_00));
        if  (X60QxX60Qh_1953) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1952).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1952);}
        ;}
      ;
      returnLabelX60Qh_1954: ;}}
  (*X60Qlhs_37) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1955 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1955) = NIM_NIL;
      returnLabelX60Qh_1956: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1959 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1959) {
            NB8 X60QxX60Qh_1960 = arcDec_0_sysvq0asl((&(*destX60Qh_1959).r_00));
            if  (X60QxX60Qh_1960) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1959).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1959);}
            ;}
          ;
          returnLabelX60Qh_1961: ;}}
      returnLabelX60Qh_1958: ;}}
  {
    {
      if  ((!(X60Qx_135.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1963 = IL64(0);
          XC2QXB4QlxX60Qh_1964: ;
          NB8 fencedX60Qh_1965;
          {
            {
              fencedX60Qh_1965 = NIM_FALSE;
              returnLabelX60Qh_1968: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_135.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1965);}}
      ;
      returnLabelX60Qh_1966: ;}}
  exc_0_sysvq0asl = X60QexitExc_102;
  return result_41;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ifftshift_2_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_28, openArray_0_Ij9i6zj_alg6wab0a axes_13){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_42;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1971 = (&(*(&result_42)).fld_1);
        {
          (*destX60Qh_1971) = NIM_NIL;
          returnLabelX60Qh_1972: ;}}
      returnLabelX60Qh_1970: ;}}
  result_42.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = moved_0_fou1hvkhq(x_28, axes_13, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_42.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1975 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1975) {
              NB8 X60QxX60Qh_1976 = arcDec_0_sysvq0asl((&(*destX60Qh_1975).r_00));
              if  (X60QxX60Qh_1976) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1975).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1975);}
              ;}
            ;
            returnLabelX60Qh_1977: ;}}
        returnLabelX60Qh_1974: ;}}
    exc_0_sysvq0asl = X60QexitExc_103;
    return result_42;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_38 = (&result_42.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1978 = (*X60Qlhs_38);
    {
      if  (destX60Qh_1978) {
        NB8 X60QxX60Qh_1979 = arcDec_0_sysvq0asl((&(*destX60Qh_1978).r_00));
        if  (X60QxX60Qh_1979) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1978).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1978);}
        ;}
      ;
      returnLabelX60Qh_1980: ;}}
  (*X60Qlhs_38) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1981 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1981) = NIM_NIL;
      returnLabelX60Qh_1982: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1985 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1985) {
            NB8 X60QxX60Qh_1986 = arcDec_0_sysvq0asl((&(*destX60Qh_1985).r_00));
            if  (X60QxX60Qh_1986) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1985).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1985);}
            ;}
          ;
          returnLabelX60Qh_1987: ;}}
      returnLabelX60Qh_1984: ;}}
  exc_0_sysvq0asl = X60QexitExc_104;
  return result_42;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_fou1hvkhq(seq_0_Iotb7mc_alg6wab0a* sX60Qb_16, NI64 iX60Qb_4){
  NI64* result_46;
  result_46 = (&(*sX60Qb_16).data_0[iX60Qb_4]);
  return result_46;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_fou1hvkhq(NI64 sizeX60Qb_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_52;
  if  (sizeX60Qb_1 == IL64(0)) {
    result_52 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_1, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_2006;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_1, sizeof(NI64), &X60QconstRefTempX60Qh_2006);
        memSize_0 = X60QconstRefTempX60Qh_2006;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_2008;}
        ;
        XC2QXB4QczX60Qh_2007: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_1))) {
          goto XC2QXB4QceX60Qh_2009;}
        ;
        XC2QXB4QctX60Qh_2008: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_2009: ;
        returnLabelX60Qh_2010: ;}}
    void* X60Qx_137 = alloc_1_sysvq0asl(memSize_0);
    result_52 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_1, .data_0 = ((NI64*)X60Qx_137)}
    ;
    if  ((!(result_52.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_138 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_52.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_52;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_fou1hvkhq(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_34, NI64 idxX60Qb_2){
  NI64* result_75;
  result_75 = (&xX60Qb_34.a_0[idxX60Qb_2]);
  return result_75;}
static inline NF64* getQ_11_In0lw1jX60Qbody_0_fou1hvkhq(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_35, NI64 idxX60Qb_3){
  NF64* result_83;
  result_83 = (&xX60Qb_35.a_0[idxX60Qb_3]);
  return result_83;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2210 = dest_0.fld_1;
    {
      if  (destX60Qh_2210) {
        NB8 X60QxX60Qh_2211 = arcDec_0_sysvq0asl((&(*destX60Qh_2210).r_00));
        if  (X60QxX60Qh_2211) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2210).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2210);}
        ;}
      ;
      returnLabelX60Qh_2212: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq dest_0){
  eQdestroy_1_Ittbaxj1_ans73xenm(dest_0.fld_1);}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2213 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_2213) = NIM_NIL;
      returnLabelX60Qh_2214: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_fou1hvkhq(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_fou1hvkhq(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 dest_0){
  eQdestroy_1_I7a20g9_con0ljxz8(dest_0.fld_1);}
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
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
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
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51){
  string_0_sysvq0asl result_165;
  NI64 X60Qx_138;
  {
    {
      X60Qx_138 = ((NI64)((NU64)(s_51.bytes_0 & 255ull)));
      returnLabelX60Qh_1079: ;}}
  if  (X60Qx_138 == ((NI64)IL64(255))) {
    {
      NI64* memLocX60Qh_1080 = (&(*s_51.more_0).rc_0);
      {
        NI64 X60QxX60Qh_1081 = __atomic_add_fetch((&(*memLocX60Qh_1080)), IL64(1), __ATOMIC_SEQ_CST);
        returnLabelX60Qh_1082: ;}}}
  ;
  result_165 = (string_0_sysvq0asl){
    .bytes_0 = s_51.bytes_0, .more_0 = s_51.more_0}
  ;
  return result_165;}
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
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3){
  openArray_0_I8jqt5c1_ask5c81m5 result_11;
  NF64* X60Qx_344;
  {
    {
      X60Qx_344 = (*s_3).data_0;
      returnLabelX60Qh_10372: ;}}
  result_11 = (openArray_0_I8jqt5c1_ask5c81m5){
    .a_0 = X60Qx_344, .len_0 = (*s_3).len_0}
  ;
  return result_11;}
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16){
  NI64 result_110;
  result_110 = a_16.len_0;
  return result_110;}
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25){
  NI64 result_72;
  result_72 = a_25.len_0;
  return result_72;}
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
