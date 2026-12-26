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
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct Grid_0_fac3w2uql{
  NI64 rows_0;
  NI64 cols_0;
  NI64 w_0;
  seq_0_Izimvvd1_ans73xenm at_0;}
Grid_0_fac3w2uql;
typedef struct Mirrors_0_fac3w2uql{
  Grid_0_fac3w2uql v_0;
  NI64 first_0;
  seq_0_Izimvvd1_ans73xenm re_0;
  seq_0_Izimvvd1_ans73xenm im_0;}
Mirrors_0_fac3w2uql;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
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
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(NI64 sizeX60Qb_4);
static inline void putQ_8_I2kr6wk1X60Qbody_0_fac3w2uql(seq_0_Izimvvd1_ans73xenm* sX60Qb_19, NI64 iX60Qb_14, NF64 elemX60Qb_4);
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_fac3w2uql(seq_0_Izimvvd1_ans73xenm* sX60Qb_22, NI64 iX60Qb_15);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_fac3w2uql(NI64 sizeX60Qb_6);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_fac3w2uql(seq_0_Iotb7mc_alg6wab0a* sX60Qb_27, NI64 iX60Qb_17);
static inline NF64* getQ_11_In0lw1jX60Qbody_0_fac3w2uql(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_14, NI64 idxX60Qb_2);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_fac3w2uql(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_15, NI64 idxX60Qb_3);
void eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0);
void eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0);
void eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql(Mirrors_0_fac3w2uql* dest_0);
void eQwasmovedQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql(Mirrors_0_fac3w2uql* dest_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I18379272799612419387_alg6wab0a;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9);
static inline NI64 memSizeInBytes_0_I9xmoo4_ans73xenm(NI64 size_14);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
static inline seq_0_Izimvvd1_ans73xenm unwritten_0_Iyuaeze1_cpuy20tdr1(NI64 n_27, NB8 zeros_3);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline NF64* rowOf_0_Iorj5i8_deceqey121(seq_0_Izimvvd1_ans73xenm s_43);
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192);
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
static inline NB8 seqFenceEnter_0_Itfcbe51_ans73xenm(void);
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
static inline NF64 min_5_sysvq0asl(NF64 x_232, NF64 y_185);
extern seq_0_Izimvvd1_ans73xenm eQdup_1_Imfj8kj_ans73xenm(seq_0_Izimvvd1_ans73xenm a_32);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
LongString_0_sysvq0asl const strlit_0_I6653760743039123371_fac3w2uql = {
  .fullLen_0 = IL64(67), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the eigenvalues of a table were not found: its turns did not settle"}
;
LongString_0_sysvq0asl const strlit_0_I5185065327088124500_fac3w2uql = {
  .fullLen_0 = IL64(71), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the singular values of a table were not found: its turns did not settle"}
;
seq_0_Izimvvd1_ans73xenm floats_0_fac3w2uql(NI64 n_0){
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
  NF64* r_2;
  {
    {
      NI64 X60QxX60Qh_40;
      {
        {
          X60QxX60Qh_40 = (*(&result_0)).len_0;
          returnLabelX60Qh_45: ;}}
      if  (X60QxX60Qh_40 == IL64(0)) {
        {
          r_2 = ((NF64*)((NI64)IL64(8)));}}
      else {
        {
          NF64* X60QxX60Qh_41;
          {
            {
              X60QxX60Qh_41 = (&(*(&(*(&result_0)))).data_0[IL64(0)]);
              returnLabelX60Qh_49: ;}}
          r_2 = ((NF64*)(&(*X60QxX60Qh_41)));}}
      ;
      returnLabelX60Qh_42: ;}}
  NI64 k_3 = IL64(0);
  if  (k_3 < n_0) {
    while  (NIM_TRUE) {
      {
        r_2[k_3] = 0.0;
        k_3 = ((NI64)(k_3 + IL64(1)));}
      if (!(k_3 < n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_0;}
Grid_0_fac3w2uql newGrid_0_fac3w2uql(NI64 rows_0, NI64 cols_0, NI64 w_0){
  Grid_0_fac3w2uql result_1;
  {
    {
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_52 = (&(*(&result_1)).at_0);
        {
          (*sX60Qh_52).len_0 = IL64(0);
          (*sX60Qh_52).data_0 = NIM_NIL;
          returnLabelX60Qh_53: ;}}
      returnLabelX60Qh_51: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qx_0;
  {
    {
      X60Qx_0 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_59: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qtmp_0 = X60Qx_0;
  result_1 = (Grid_0_fac3w2uql){
    .rows_0 = rows_0, .cols_0 = cols_0, .w_0 = w_0, .at_0 = X60Qtmp_0}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_1;
  {
    NI64 nX60Qh_67 = ((NI64)(((NI64)(rows_0 * cols_0)) * w_0));
    {
      {
        {
          (*(&X60Qx_1)).len_0 = IL64(0);
          (*(&X60Qx_1)).data_0 = NIM_NIL;
          returnLabelX60Qh_74: ;}}
      {
        {
          {
            {
              (*(&X60Qx_1)).len_0 = IL64(0);
              (*(&X60Qx_1)).data_0 = NIM_NIL;
              returnLabelX60Qh_84: ;}}
          {
            {
              if  ((!(IL64(0) <= nX60Qh_67))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
                );}
              ;
              {
                {
                  if  (nX60Qh_67 == IL64(0)) {
                    X60Qx_1 = (seq_0_Izimvvd1_ans73xenm){
                      .len_0 = nX60Qh_67, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_90 = memSizeInBytes_0_I9xmoo4_ans73xenm(nX60Qh_67);
                    void* X60QxX60Qh_91 = alloc_1_sysvq0asl(memSizeX60Qh_90);
                    X60Qx_1 = (seq_0_Izimvvd1_ans73xenm){
                      .len_0 = nX60Qh_67, .data_0 = ((NF64*)X60QxX60Qh_91)}
                    ;
                    if  ((!(X60Qx_1.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_92 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60Qx_1.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_90);}
                    ;}
                  ;
                  returnLabelX60Qh_93: ;}}
              returnLabelX60Qh_87: ;}}
          goto XC2QXB4QceX60Qh_81;
          XC2QXB4QczX60Qh_78: ;
          if  ((!(IL64(0) < nX60Qh_67))) {
            goto XC2QXB4QceX60Qh_81;}
          ;
          XC2QXB4QctX60Qh_79: ;
          {
            NF64* X60QxX60Qh_80;
            {
              {
                if  ((!(IL64(0) < (*(&X60Qx_1)).len_0))) {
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
                    X60QxX60Qh_80 = (&(*(&(*(&X60Qx_1)))).data_0[IL64(0)]);
                    returnLabelX60Qh_101: ;}}
                returnLabelX60Qh_97: ;}}
            zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_80)))), ((NI64)(nX60Qh_67 * sizeof(NF64))));}
          XC2QXB4QceX60Qh_81: ;
          returnLabelX60Qh_82: ;}}
      NF64* rX60Qh_69;
      {
        {
          NI64 X60QxX60Qh_105;
          {
            {
              X60QxX60Qh_105 = (*(&X60Qx_1)).len_0;
              returnLabelX60Qh_110: ;}}
          if  (X60QxX60Qh_105 == IL64(0)) {
            {
              rX60Qh_69 = ((NF64*)((NI64)IL64(8)));}}
          else {
            {
              NF64* X60QxX60Qh_106;
              {
                {
                  X60QxX60Qh_106 = (&(*(&(*(&X60Qx_1)))).data_0[IL64(0)]);
                  returnLabelX60Qh_114: ;}}
              rX60Qh_69 = ((NF64*)(&(*X60QxX60Qh_106)));}}
          ;
          returnLabelX60Qh_107: ;}}
      NI64 kX60Qh_70 = IL64(0);
      if  (kX60Qh_70 < nX60Qh_67) {
        while  (NIM_TRUE) {
          {
            rX60Qh_69[kX60Qh_70] = 0.0;
            kX60Qh_70 = ((NI64)(kX60Qh_70 + IL64(1)));}
          if (!(kX60Qh_70 < nX60Qh_67)) break;}}
      ;
      XC2QXB4QlxX60Qh_71: ;
      returnLabelX60Qh_72: ;}}
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_1 = (&result_1.at_0);
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_115 = (*X60Qlhs_1);
    {
      if  ((!(sX60Qh_115.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_116 = IL64(0);
          XC2QXB4QlxX60Qh_117: ;
          NB8 fencedX60Qh_118;
          {
            {
              fencedX60Qh_118 = NIM_FALSE;
              returnLabelX60Qh_121: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_115.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_118);}}
      ;
      returnLabelX60Qh_119: ;}}
  (*X60Qlhs_1) = X60Qx_1;
  return result_1;}
Grid_0_fac3w2uql onesDown_0_fac3w2uql(NI64 rows_1, NI64 cols_1, NI64 w_1){
  Grid_0_fac3w2uql result_2;
  {
    {
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_124 = (&(*(&result_2)).at_0);
        {
          (*sX60Qh_124).len_0 = IL64(0);
          (*sX60Qh_124).data_0 = NIM_NIL;
          returnLabelX60Qh_125: ;}}
      returnLabelX60Qh_123: ;}}
  {
    {
      {
        {
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_137 = (&(*(&result_2)).at_0);
            {
              (*sX60Qh_137).len_0 = IL64(0);
              (*sX60Qh_137).data_0 = NIM_NIL;
              returnLabelX60Qh_138: ;}}
          returnLabelX60Qh_136: ;}}
      seq_0_Izimvvd1_ans73xenm X60QxX60Qh_130;
      {
        {
          X60QxX60Qh_130 = (seq_0_Izimvvd1_ans73xenm){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_144: ;}}
      seq_0_Izimvvd1_ans73xenm X60QtmpX60Qh_131 = X60QxX60Qh_130;
      result_2 = (Grid_0_fac3w2uql){
        .rows_0 = rows_1, .cols_0 = cols_1, .w_0 = w_1, .at_0 = X60QtmpX60Qh_131}
      ;
      seq_0_Izimvvd1_ans73xenm X60QxX60Qh_132;
      {
        NI64 nX60Qh_152 = ((NI64)(((NI64)(rows_1 * cols_1)) * w_1));
        {
          {
            {
              (*(&X60QxX60Qh_132)).len_0 = IL64(0);
              (*(&X60QxX60Qh_132)).data_0 = NIM_NIL;
              returnLabelX60Qh_159: ;}}
          {
            {
              {
                {
                  (*(&X60QxX60Qh_132)).len_0 = IL64(0);
                  (*(&X60QxX60Qh_132)).data_0 = NIM_NIL;
                  returnLabelX60Qh_169: ;}}
              {
                {
                  if  ((!(IL64(0) <= nX60Qh_152))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
                    );}
                  ;
                  X60QxX60Qh_132 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(nX60Qh_152);
                  returnLabelX60Qh_172: ;}}
              goto XC2QXB4QceX60Qh_166;
              XC2QXB4QczX60Qh_163: ;
              if  ((!(IL64(0) < nX60Qh_152))) {
                goto XC2QXB4QceX60Qh_166;}
              ;
              XC2QXB4QctX60Qh_164: ;
              {
                NF64* X60QxX60Qh_165;
                {
                  {
                    if  ((!(IL64(0) < (*(&X60QxX60Qh_132)).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= IL64(0)))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    X60QxX60Qh_165 = getQ_8_IcpmxdmX60Qbody_0_fac3w2uql((&(*(&X60QxX60Qh_132))), IL64(0));
                    returnLabelX60Qh_176: ;}}
                zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_165)))), ((NI64)(nX60Qh_152 * sizeof(NF64))));}
              XC2QXB4QceX60Qh_166: ;
              returnLabelX60Qh_167: ;}}
          NF64* rX60Qh_154;
          {
            {
              NI64 X60QxX60Qh_180;
              {
                {
                  X60QxX60Qh_180 = (*(&X60QxX60Qh_132)).len_0;
                  returnLabelX60Qh_185: ;}}
              if  (X60QxX60Qh_180 == IL64(0)) {
                {
                  rX60Qh_154 = ((NF64*)((NI64)IL64(8)));}}
              else {
                {
                  NF64* X60QxX60Qh_181;
                  {
                    {
                      X60QxX60Qh_181 = (&(*(&(*(&X60QxX60Qh_132)))).data_0[IL64(0)]);
                      returnLabelX60Qh_189: ;}}
                  rX60Qh_154 = ((NF64*)(&(*X60QxX60Qh_181)));}}
              ;
              returnLabelX60Qh_182: ;}}
          NI64 kX60Qh_155 = IL64(0);
          if  (kX60Qh_155 < nX60Qh_152) {
            while  (NIM_TRUE) {
              {
                rX60Qh_154[kX60Qh_155] = 0.0;
                kX60Qh_155 = ((NI64)(kX60Qh_155 + IL64(1)));}
              if (!(kX60Qh_155 < nX60Qh_152)) break;}}
          ;
          XC2QXB4QlxX60Qh_156: ;
          returnLabelX60Qh_157: ;}}
      seq_0_Izimvvd1_ans73xenm* X60QlhsX60Qh_133 = (&result_2.at_0);
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_190 = (*X60QlhsX60Qh_133);
        {
          if  ((!(sX60Qh_190.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_191 = IL64(0);
              XC2QXB4QlxX60Qh_192: ;
              NB8 fencedX60Qh_193;
              {
                {
                  fencedX60Qh_193 = NIM_FALSE;
                  returnLabelX60Qh_196: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_190.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_193);}}
          ;
          returnLabelX60Qh_194: ;}}
      (*X60QlhsX60Qh_133) = X60QxX60Qh_132;
      returnLabelX60Qh_134: ;}}
  NI64 k_4 = IL64(0);
  while  (NIM_TRUE) {
    if  ((!(k_4 < rows_1))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_6: ;
    if  ((!(k_4 < cols_1))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qct_3: ;
    {
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_197 = (&result_2.at_0);
        NI64 iX60Qh_198 = ((NI64)(((NI64)(((NI64)(k_4 * cols_1)) + k_4)) * w_1));
        {
          if  ((!(iX60Qh_198 < (*sX60Qh_197).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
            );}
          ;
          if  ((!(IL64(0) <= iX60Qh_198))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
            );}
          ;
          {
            {
              (*sX60Qh_197).data_0[iX60Qh_198] = 1.0;
              returnLabelX60Qh_204: ;}}
          returnLabelX60Qh_200: ;}}
      k_4 = ((NI64)(k_4 + IL64(1)));}
    goto XC2QXB4Qce_4;
    XC2QXB4Qcl_5: ;
    {
      goto XC2QXB4Qlx_1;}
    XC2QXB4Qce_4: ;}
  XC2QXB4Qlx_1: ;
  return result_2;}
Grid_0_fac3w2uql copied_0_fac3w2uql(Grid_0_fac3w2uql* a_0){
  Grid_0_fac3w2uql result_3;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_3));
  seq_0_Izimvvd1_ans73xenm X60Qx_2 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_2 = X60Qx_2;
  result_3 = (Grid_0_fac3w2uql){
    .rows_0 = (*a_0).rows_0, .cols_0 = (*a_0).cols_0, .w_0 = (*a_0).w_0, .at_0 = X60Qtmp_2}
  ;
  NI64 n_5 = ((NI64)(((NI64)((*a_0).rows_0 * (*a_0).cols_0)) * (*a_0).w_0));
  seq_0_Izimvvd1_ans73xenm X60Qx_3 = unwritten_0_Iyuaeze1_cpuy20tdr1(n_5, NIM_FALSE);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_3 = (&result_3.at_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_3));
  (*X60Qlhs_3) = X60Qx_3;
  NF64* x_2 = rowOf_0_Iorj5i8_deceqey121((*a_0).at_0);
  NF64* y_2 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_3.at_0));
  NI64 k_5 = IL64(0);
  if  (k_5 < n_5) {
    while  (NIM_TRUE) {
      {
        y_2[k_5] = x_2[k_5];
        k_5 = ((NI64)(k_5 + IL64(1)));}
      if (!(k_5 < n_5)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_3;}
void give_0_fac3w2uql(Grid_0_fac3w2uql* dest_0, Grid_0_fac3w2uql* source_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  (*dest_0).rows_0 = (*source_0).rows_0;
  (*dest_0).cols_0 = (*source_0).cols_0;
  (*dest_0).w_0 = (*source_0).w_0;
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_4 = (&(*dest_0).at_0);
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_205 = (*X60Qlhs_4);
    {
      if  ((!(sX60Qh_205.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_206 = IL64(0);
          XC2QXB4QlxX60Qh_207: ;
          NB8 fencedX60Qh_208;
          {
            {
              fencedX60Qh_208 = NIM_FALSE;
              returnLabelX60Qh_211: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_205.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_208);}}
      ;
      returnLabelX60Qh_209: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qxc_0;
  {
    seq_0_Izimvvd1_ans73xenm aX60Qh_212 = (*source_0).at_0;
    {
      NI64 X60QxX60Qh_214;
      {
        {
          X60QxX60Qh_214 = aX60Qh_212.len_0;
          returnLabelX60Qh_220: ;}}
      {
        {
          if  (X60QxX60Qh_214 == IL64(0)) {
            X60Qxc_0 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_214, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_223;
            {
              {
                NI64 X60QconstRefTempX60Qh_229;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_214, sizeof(NF64), &X60QconstRefTempX60Qh_229);
                memSizeX60Qh_223 = X60QconstRefTempX60Qh_229;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_231;}
                ;
                XC2QXB4QczX60Qh_230: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_214))) {
                  goto XC2QXB4QceX60Qh_232;}
                ;
                XC2QXB4QctX60Qh_231: ;
                {
                  memSizeX60Qh_223 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_232: ;
                returnLabelX60Qh_233: ;}}
            void* X60QxX60Qh_224 = alloc_1_sysvq0asl(memSizeX60Qh_223);
            X60Qxc_0 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_214, .data_0 = ((NF64*)X60QxX60Qh_224)}
            ;
            if  ((!(X60Qxc_0.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_225 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_0.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_223);}
            ;}
          ;
          returnLabelX60Qh_226: ;}}
      NI64 iX60Qh_215 = IL64(0);
      if  (iX60Qh_215 < X60Qxc_0.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_0.data_0[iX60Qh_215] = aX60Qh_212.data_0[iX60Qh_215];
          iX60Qh_215 = ((NI64)(iX60Qh_215 + IL64(1)));
          if (!(iX60Qh_215 < X60Qxc_0.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_216: ;
      returnLabelX60Qh_217: ;}}
  (*X60Qlhs_4) = X60Qxc_0;}
Grid_0_fac3w2uql turnedOver_0_fac3w2uql(Grid_0_fac3w2uql* a_1, NB8 conjugate_0){
  Grid_0_fac3w2uql result_4;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_4));
  result_4 = newGrid_0_fac3w2uql((*a_1).cols_0, (*a_1).rows_0, (*a_1).w_0);
  NF64* x_3 = rowOf_0_Iorj5i8_deceqey121((*a_1).at_0);
  NF64* y_3 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_4.at_0));
  NF64 X60Qx_4;
  if  (conjugate_0) {
    {
      X60Qx_4 = -1.0;}}
  else {
    {
      X60Qx_4 = 1.0;}}
  ;
  NF64 sign_0 = X60Qx_4;
  NI64 i_1 = IL64(0);
  if  (i_1 < (*a_1).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 j_0 = IL64(0);
        if  ((*a_1).w_0 == IL64(1)) {
          {
            if  (j_0 < (*a_1).cols_0) {
              while  (NIM_TRUE) {
                {
                  y_3[((NI64)(((NI64)(j_0 * (*a_1).rows_0)) + i_1))] = x_3[((NI64)(((NI64)(i_1 * (*a_1).cols_0)) + j_0))];
                  j_0 = ((NI64)(j_0 + IL64(1)));}
                if (!(j_0 < (*a_1).cols_0)) break;}}
            ;
            XC2QXB4Qlx_3: ;}}
        else {
          {
            if  (j_0 < (*a_1).cols_0) {
              while  (NIM_TRUE) {
                {
                  NI64 p_0 = ((NI64)(IL64(2) * ((NI64)(((NI64)(i_1 * (*a_1).cols_0)) + j_0))));
                  NI64 q_1 = ((NI64)(IL64(2) * ((NI64)(((NI64)(j_0 * (*a_1).rows_0)) + i_1))));
                  y_3[q_1] = x_3[p_0];
                  y_3[((NI64)(q_1 + IL64(1)))] = ((NF64)(sign_0 * x_3[((NI64)(p_0 + IL64(1)))]));
                  j_0 = ((NI64)(j_0 + IL64(1)));}
                if (!(j_0 < (*a_1).cols_0)) break;}}
            ;
            XC2QXB4Qlx_5: ;}}
        ;
        i_1 = ((NI64)(i_1 + IL64(1)));}
      if (!(i_1 < (*a_1).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_4;}
void conjugate_0_fac3w2uql(Grid_0_fac3w2uql* a_2){
  if  ((*a_2).w_0 == IL64(2)) {
    {
      NI64 k_6 = IL64(1);
      NI64 X60Qx_5;
      {
        {
          X60Qx_5 = (*a_2).at_0.len_0;
          returnLabelX60Qh_236: ;}}
      if  (k_6 < X60Qx_5) {
        while  (NIM_TRUE) {
          {
            NF64* X60Qx_6;
            {
              {
                X60Qx_6 = (&(*(&(*a_2).at_0)).data_0[k_6]);
                returnLabelX60Qh_240: ;}}
            {
              seq_0_Izimvvd1_ans73xenm* sX60QbX60Qh_241 = (&(*a_2).at_0);
              NF64 elemX60QbX60Qh_243 = ((NF64)- (*X60Qx_6));
              {
                (*sX60QbX60Qh_241).data_0[k_6] = elemX60QbX60Qh_243;
                returnLabelX60Qh_244: ;}}
            k_6 = ((NI64)(k_6 + IL64(2)));}
          {
            {
              X60Qx_5 = (*a_2).at_0.len_0;
              returnLabelX60Qh_247: ;}}
          if (!(k_6 < X60Qx_5)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  ;}
static inline void addTimes_0_fac3w2uql(NF64* y_0, NI64 yo_0, NF64* x_0, NI64 xo_0, NI64 n_1, NI64 w_2, NF64 re_0, NF64 im_0){
  NI64 yo_3 = yo_0;
  NI64 xo_3 = xo_0;
  NI64 n_6 = n_1;
  NI64 w_5 = w_2;
  NI64 k_7 = IL64(0);
  if  (w_5 == IL64(1)) {
    {
      if  (k_7 < n_6) {
        while  (NIM_TRUE) {
          {
            y_0[((NI64)(yo_3 + k_7))] = ((NF64)(y_0[((NI64)(yo_3 + k_7))] + ((NF64)(re_0 * x_0[((NI64)(xo_3 + k_7))]))));
            k_7 = ((NI64)(k_7 + IL64(1)));}
          if (!(k_7 < n_6)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  else {
    {
      if  (k_7 < n_6) {
        while  (NIM_TRUE) {
          {
            NF64 p_1 = x_0[((NI64)(xo_3 + k_7))];
            NF64 q_2 = x_0[((NI64)(((NI64)(xo_3 + k_7)) + IL64(1)))];
            y_0[((NI64)(yo_3 + k_7))] = ((NF64)(y_0[((NI64)(yo_3 + k_7))] + ((NF64)(((NF64)(re_0 * p_1)) - ((NF64)(im_0 * q_2))))));
            y_0[((NI64)(((NI64)(yo_3 + k_7)) + IL64(1)))] = ((NF64)(y_0[((NI64)(((NI64)(yo_3 + k_7)) + IL64(1)))] + ((NF64)(((NF64)(re_0 * q_2)) + ((NF64)(im_0 * p_1))))));
            k_7 = ((NI64)(k_7 + IL64(2)));}
          if (!(k_7 < n_6)) break;}}
      ;
      XC2QXB4Qlx_3: ;}}
  ;}
static inline void along_0_fac3w2uql(NF64* x_1, NI64 xo_1, NF64* y_1, NI64 yo_1, NI64 n_2, NI64 w_3, NB8 conjugate_1, NF64* re_1, NF64* im_1){
  NI64 xo_4 = xo_1;
  NI64 yo_4 = yo_1;
  NI64 n_7 = n_2;
  NI64 w_6 = w_3;
  NI64 k_8 = IL64(0);
  if  (w_6 == IL64(1)) {
    {
      NF64 a_15 = 0.0;
      NF64 b_0 = 0.0;
      NF64 c_2 = 0.0;
      NF64 d_7 = 0.0;
      if  (((NI64)(k_8 + IL64(3))) < n_7) {
        while  (NIM_TRUE) {
          {
            a_15 = ((NF64)(a_15 + ((NF64)(x_1[((NI64)(xo_4 + k_8))] * y_1[((NI64)(yo_4 + k_8))]))));
            b_0 = ((NF64)(b_0 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(1)))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(1)))]))));
            c_2 = ((NF64)(c_2 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(2)))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(2)))]))));
            d_7 = ((NF64)(d_7 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(3)))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(3)))]))));
            k_8 = ((NI64)(k_8 + IL64(4)));}
          if (!(((NI64)(k_8 + IL64(3))) < n_7)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      if  (k_8 < n_7) {
        while  (NIM_TRUE) {
          {
            a_15 = ((NF64)(a_15 + ((NF64)(x_1[((NI64)(xo_4 + k_8))] * y_1[((NI64)(yo_4 + k_8))]))));
            k_8 = ((NI64)(k_8 + IL64(1)));}
          if (!(k_8 < n_7)) break;}}
      ;
      XC2QXB4Qlx_3: ;
      (*re_1) = ((NF64)(((NF64)(a_15 + b_0)) + ((NF64)(c_2 + d_7))));
      (*im_1) = 0.0;}}
  else {
    {
      NF64 rr_0 = 0.0;
      NF64 ii_0 = 0.0;
      NF64 ri_0 = 0.0;
      NF64 ir_0 = 0.0;
      if  (k_8 < n_7) {
        while  (NIM_TRUE) {
          {
            rr_0 = ((NF64)(rr_0 + ((NF64)(x_1[((NI64)(xo_4 + k_8))] * y_1[((NI64)(yo_4 + k_8))]))));
            ii_0 = ((NF64)(ii_0 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(1)))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(1)))]))));
            ri_0 = ((NF64)(ri_0 + ((NF64)(x_1[((NI64)(xo_4 + k_8))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(1)))]))));
            ir_0 = ((NF64)(ir_0 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(1)))] * y_1[((NI64)(yo_4 + k_8))]))));
            k_8 = ((NI64)(k_8 + IL64(2)));}
          if (!(k_8 < n_7)) break;}}
      ;
      XC2QXB4Qlx_5: ;
      if  (conjugate_1) {
        {
          (*re_1) = ((NF64)(rr_0 + ii_0));
          (*im_1) = ((NF64)(ri_0 - ir_0));}}
      else {
        {
          (*re_1) = ((NF64)(rr_0 - ii_0));
          (*im_1) = ((NF64)(ri_0 + ir_0));}}
      ;}}
  ;}
static inline void turn_0_fac3w2uql(NF64* a_3, NI64 xo_2, NI64 yo_2, NI64 n_3, NF64 c_0, NF64 s_0){
  NI64 xo_5 = xo_2;
  NI64 yo_5 = yo_2;
  NI64 n_8 = n_3;
  NI64 k_9 = IL64(0);
  if  (k_9 < n_8) {
    while  (NIM_TRUE) {
      {
        NF64 x_4 = a_3[((NI64)(xo_5 + k_9))];
        NF64 y_4 = a_3[((NI64)(yo_5 + k_9))];
        a_3[((NI64)(xo_5 + k_9))] = ((NF64)(((NF64)(c_0 * x_4)) + ((NF64)(s_0 * y_4))));
        a_3[((NI64)(yo_5 + k_9))] = ((NF64)(((NF64)(c_0 * y_4)) - ((NF64)(s_0 * x_4))));
        k_9 = ((NI64)(k_9 + IL64(1)));}
      if (!(k_9 < n_8)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
static inline void turnFor_0_fac3w2uql(NF64 f_0, NF64 g_0, NF64* c_1, NF64* s_1, NF64* r_0){
  if  (g_0 == 0.0) {
    {
      (*c_1) = 1.0;
      (*s_1) = 0.0;
      (*r_0) = f_0;}}
  else {
    {
      if  (f_0 == 0.0) {
        {
          (*c_1) = 0.0;
          (*s_1) = 1.0;
          (*r_0) = g_0;}}
      else {
        {
          NF64 X60Qx_7 = abs_1_sysvq0asl(f_0);
          NF64 X60Qx_8 = abs_1_sysvq0asl(g_0);
          NF64 top_0 = max_5_sysvq0asl(X60Qx_7, X60Qx_8);
          NF64 x_5 = ((NF64)(f_0 / top_0));
          NF64 y_5 = ((NF64)(g_0 / top_0));
          NF64 d_8 = __builtin_sqrt(((NF64)(((NF64)(x_5 * x_5)) + ((NF64)(y_5 * y_5)))));
          (*c_1) = ((NF64)(x_5 / d_8));
          (*s_1) = ((NF64)(y_5 / d_8));
          (*r_0) = ((NF64)(d_8 * top_0));}}
      ;}}
  ;}
Mirrors_0_fac3w2uql newMirrors_0_fac3w2uql(NI64 count_0, NI64 length_0, NI64 first_0, NI64 w_4){
  Mirrors_0_fac3w2uql result_6;
  eQwasmovedQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&result_6));
  seq_0_Izimvvd1_ans73xenm X60Qx_9 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_10 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_11 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_5 = X60Qx_9;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_6 = X60Qx_10;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_7 = X60Qx_11;
  result_6 = (Mirrors_0_fac3w2uql){
    .v_0 = (Grid_0_fac3w2uql){
      .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = w_4, .at_0 = X60Qtmp_5}
    , .first_0 = first_0, .re_0 = X60Qtmp_6, .im_0 = X60Qtmp_7}
  ;
  Grid_0_fac3w2uql X60Qx_12 = newGrid_0_fac3w2uql(count_0, length_0, w_4);
  Grid_0_fac3w2uql* X60Qlhs_8 = (&result_6.v_0);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*X60Qlhs_8)));
  (*X60Qlhs_8) = X60Qx_12;
  seq_0_Izimvvd1_ans73xenm X60Qx_13 = floats_0_fac3w2uql(count_0);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_9 = (&result_6.re_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_9));
  (*X60Qlhs_9) = X60Qx_13;
  seq_0_Izimvvd1_ans73xenm X60Qx_14 = floats_0_fac3w2uql(count_0);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_10 = (&result_6.im_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_10));
  (*X60Qlhs_10) = X60Qx_14;
  return result_6;}
void give_1_fac3w2uql(Mirrors_0_fac3w2uql* dest_1, Mirrors_0_fac3w2uql* source_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  {
    Grid_0_fac3w2uql* destX60Qh_248 = (&(*dest_1).v_0);
    Grid_0_fac3w2uql* sourceX60Qh_249 = (&(*source_1).v_0);
    {
      (*destX60Qh_248).rows_0 = (*sourceX60Qh_249).rows_0;
      (*destX60Qh_248).cols_0 = (*sourceX60Qh_249).cols_0;
      (*destX60Qh_248).w_0 = (*sourceX60Qh_249).w_0;
      seq_0_Izimvvd1_ans73xenm* X60QlhsX60Qh_250 = (&(*destX60Qh_248).at_0);
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_253 = (*X60QlhsX60Qh_250);
        {
          if  ((!(sX60Qh_253.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_254 = IL64(0);
              XC2QXB4QlxX60Qh_255: ;
              NB8 fencedX60Qh_256;
              {
                {
                  fencedX60Qh_256 = NIM_FALSE;
                  returnLabelX60Qh_259: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_253.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_256);}}
          ;
          returnLabelX60Qh_257: ;}}
      seq_0_Izimvvd1_ans73xenm X60QxcX60Qh_251;
      {
        seq_0_Izimvvd1_ans73xenm aX60Qh_260 = (*sourceX60Qh_249).at_0;
        {
          NI64 X60QxX60Qh_262;
          {
            {
              X60QxX60Qh_262 = aX60Qh_260.len_0;
              returnLabelX60Qh_268: ;}}
          {
            {
              if  (X60QxX60Qh_262 == IL64(0)) {
                X60QxcX60Qh_251 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = X60QxX60Qh_262, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_271;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_277;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_262, sizeof(NF64), &X60QconstRefTempX60Qh_277);
                    memSizeX60Qh_271 = X60QconstRefTempX60Qh_277;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_279;}
                    ;
                    XC2QXB4QczX60Qh_278: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_262))) {
                      goto XC2QXB4QceX60Qh_280;}
                    ;
                    XC2QXB4QctX60Qh_279: ;
                    {
                      memSizeX60Qh_271 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_280: ;
                    returnLabelX60Qh_281: ;}}
                void* X60QxX60Qh_272 = alloc_1_sysvq0asl(memSizeX60Qh_271);
                X60QxcX60Qh_251 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = X60QxX60Qh_262, .data_0 = ((NF64*)X60QxX60Qh_272)}
                ;
                if  ((!(X60QxcX60Qh_251.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_273 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxcX60Qh_251.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_271);}
                ;}
              ;
              returnLabelX60Qh_274: ;}}
          NI64 iX60Qh_263 = IL64(0);
          if  (iX60Qh_263 < X60QxcX60Qh_251.len_0) {
            while  (NIM_TRUE) {
              X60QxcX60Qh_251.data_0[iX60Qh_263] = aX60Qh_260.data_0[iX60Qh_263];
              iX60Qh_263 = ((NI64)(iX60Qh_263 + IL64(1)));
              if (!(iX60Qh_263 < X60QxcX60Qh_251.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_264: ;
          returnLabelX60Qh_265: ;}}
      (*X60QlhsX60Qh_250) = X60QxcX60Qh_251;
      returnLabelX60Qh_252: ;}}
  (*dest_1).first_0 = (*source_1).first_0;
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_11 = (&(*dest_1).re_0);
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_282 = (*X60Qlhs_11);
    {
      if  ((!(sX60Qh_282.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_283 = IL64(0);
          XC2QXB4QlxX60Qh_284: ;
          NB8 fencedX60Qh_285;
          {
            {
              fencedX60Qh_285 = NIM_FALSE;
              returnLabelX60Qh_288: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_282.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_285);}}
      ;
      returnLabelX60Qh_286: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qxc_1;
  {
    seq_0_Izimvvd1_ans73xenm aX60Qh_289 = (*source_1).re_0;
    {
      NI64 X60QxX60Qh_291;
      {
        {
          X60QxX60Qh_291 = aX60Qh_289.len_0;
          returnLabelX60Qh_297: ;}}
      {
        {
          if  (X60QxX60Qh_291 == IL64(0)) {
            X60Qxc_1 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_291, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_300;
            {
              {
                NI64 X60QconstRefTempX60Qh_306;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_291, sizeof(NF64), &X60QconstRefTempX60Qh_306);
                memSizeX60Qh_300 = X60QconstRefTempX60Qh_306;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_308;}
                ;
                XC2QXB4QczX60Qh_307: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_291))) {
                  goto XC2QXB4QceX60Qh_309;}
                ;
                XC2QXB4QctX60Qh_308: ;
                {
                  memSizeX60Qh_300 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_309: ;
                returnLabelX60Qh_310: ;}}
            void* X60QxX60Qh_301 = alloc_1_sysvq0asl(memSizeX60Qh_300);
            X60Qxc_1 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_291, .data_0 = ((NF64*)X60QxX60Qh_301)}
            ;
            if  ((!(X60Qxc_1.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_302 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_1.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_300);}
            ;}
          ;
          returnLabelX60Qh_303: ;}}
      NI64 iX60Qh_292 = IL64(0);
      if  (iX60Qh_292 < X60Qxc_1.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_1.data_0[iX60Qh_292] = aX60Qh_289.data_0[iX60Qh_292];
          iX60Qh_292 = ((NI64)(iX60Qh_292 + IL64(1)));
          if (!(iX60Qh_292 < X60Qxc_1.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_293: ;
      returnLabelX60Qh_294: ;}}
  (*X60Qlhs_11) = X60Qxc_1;
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_12 = (&(*dest_1).im_0);
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_311 = (*X60Qlhs_12);
    {
      if  ((!(sX60Qh_311.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_312 = IL64(0);
          XC2QXB4QlxX60Qh_313: ;
          NB8 fencedX60Qh_314;
          {
            {
              fencedX60Qh_314 = NIM_FALSE;
              returnLabelX60Qh_317: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_311.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_314);}}
      ;
      returnLabelX60Qh_315: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qxc_2;
  {
    seq_0_Izimvvd1_ans73xenm aX60Qh_318 = (*source_1).im_0;
    {
      NI64 X60QxX60Qh_320;
      {
        {
          X60QxX60Qh_320 = aX60Qh_318.len_0;
          returnLabelX60Qh_326: ;}}
      {
        {
          if  (X60QxX60Qh_320 == IL64(0)) {
            X60Qxc_2 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_320, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_329;
            {
              {
                NI64 X60QconstRefTempX60Qh_335;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_320, sizeof(NF64), &X60QconstRefTempX60Qh_335);
                memSizeX60Qh_329 = X60QconstRefTempX60Qh_335;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_337;}
                ;
                XC2QXB4QczX60Qh_336: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_320))) {
                  goto XC2QXB4QceX60Qh_338;}
                ;
                XC2QXB4QctX60Qh_337: ;
                {
                  memSizeX60Qh_329 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_338: ;
                returnLabelX60Qh_339: ;}}
            void* X60QxX60Qh_330 = alloc_1_sysvq0asl(memSizeX60Qh_329);
            X60Qxc_2 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_320, .data_0 = ((NF64*)X60QxX60Qh_330)}
            ;
            if  ((!(X60Qxc_2.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_331 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_2.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_329);}
            ;}
          ;
          returnLabelX60Qh_332: ;}}
      NI64 iX60Qh_321 = IL64(0);
      if  (iX60Qh_321 < X60Qxc_2.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_2.data_0[iX60Qh_321] = aX60Qh_318.data_0[iX60Qh_321];
          iX60Qh_321 = ((NI64)(iX60Qh_321 + IL64(1)));
          if (!(iX60Qh_321 < X60Qxc_2.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_322: ;
      returnLabelX60Qh_323: ;}}
  (*X60Qlhs_12) = X60Qxc_2;}
NF64 aim_0_fac3w2uql(Mirrors_0_fac3w2uql* m_0, NI64 k_0){
  NF64 result_7;
  NI64 w_7 = (*m_0).v_0.w_0;
  NI64 n_9 = (*m_0).v_0.cols_0;
  NF64* v_1 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*m_0).v_0.at_0));
  NI64 start_0 = ((NI64)(((NI64)(((NI64)(((NI64)(k_0 * n_9)) + (*m_0).first_0)) + k_0)) * w_7));
  NI64 stop_0 = ((NI64)(((NI64)(((NI64)(k_0 + IL64(1))) * n_9)) * w_7));
  if  (stop_0 <= start_0) {
    {
      return 0.0;}}
  ;
  NF64 top_1 = 0.0;
  NI64 j_1 = start_0;
  if  (j_1 < stop_0) {
    while  (NIM_TRUE) {
      {
        NF64 X60Qx_15 = abs_1_sysvq0asl(v_1[j_1]);
        top_1 = max_5_sysvq0asl(top_1, X60Qx_15);
        j_1 = ((NI64)(j_1 + IL64(1)));}
      if (!(j_1 < stop_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NB8 X60Qx_16;
  if  (top_1 < 1e-140) {
    {
      X60Qx_16 = (0.0 < top_1);}}
  else {
    {
      X60Qx_16 = NIM_FALSE;}}
  ;
  NB8 closer_0 = X60Qx_16;
  if  (closer_0) {
    {
      j_1 = start_0;
      if  (j_1 < stop_0) {
        while  (NIM_TRUE) {
          {
            v_1[j_1] = ((NF64)(v_1[j_1] * 1e+200));
            j_1 = ((NI64)(j_1 + IL64(1)));}
          if (!(j_1 < stop_0)) break;}}
      ;
      XC2QXB4Qlx_3: ;}}
  ;
  NF64 rest_0 = 0.0;
  j_1 = ((NI64)(start_0 + w_7));
  if  (j_1 < stop_0) {
    while  (NIM_TRUE) {
      {
        rest_0 = ((NF64)(rest_0 + ((NF64)(v_1[j_1] * v_1[j_1]))));
        j_1 = ((NI64)(j_1 + IL64(1)));}
      if (!(j_1 < stop_0)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  NF64 re_2 = v_1[start_0];
  NF64 X60Qx_17;
  if  (w_7 == IL64(2)) {
    {
      X60Qx_17 = v_1[((NI64)(start_0 + IL64(1)))];}}
  else {
    {
      X60Qx_17 = 0.0;}}
  ;
  NF64 im_2 = X60Qx_17;
  if  ((!(rest_0 == 0.0))) {
    goto XC2QXB4Qcl_9;}
  ;
  XC2QXB4Qcz_10: ;
  if  ((!(im_2 == 0.0))) {
    goto XC2QXB4Qcl_9;}
  ;
  XC2QXB4Qct_7: ;
  {
    result_7 = re_2;}
  goto XC2QXB4Qce_8;
  XC2QXB4Qcl_9: ;
  {
    NF64 size_1 = __builtin_sqrt(((NF64)(((NF64)(((NF64)(re_2 * re_2)) + ((NF64)(im_2 * im_2)))) + rest_0)));
    NF64 X60Qx_18;
    if  (0.0 <= re_2) {
      {
        X60Qx_18 = ((NF64)- size_1);}}
    else {
      {
        X60Qx_18 = size_1;}}
    ;
    result_7 = X60Qx_18;
    putQ_8_I2kr6wk1_con0ljxz8((&(*m_0).re_0), k_0, ((NF64)(((NF64)(result_7 - re_2)) / result_7)));
    putQ_8_I2kr6wk1_con0ljxz8((&(*m_0).im_0), k_0, ((NF64)(((NF64)- im_2) / result_7)));
    NF64 dr_0 = ((NF64)(re_2 - result_7));
    NF64 d_9 = ((NF64)(((NF64)(dr_0 * dr_0)) + ((NF64)(im_2 * im_2))));
    j_1 = ((NI64)(start_0 + w_7));
    if  (w_7 == IL64(1)) {
      {
        if  (j_1 < stop_0) {
          while  (NIM_TRUE) {
            {
              v_1[j_1] = ((NF64)(v_1[j_1] / dr_0));
              j_1 = ((NI64)(j_1 + IL64(1)));}
            if (!(j_1 < stop_0)) break;}}
        ;
        XC2QXB4Qlx_11: ;}}
    else {
      {
        if  (j_1 < stop_0) {
          while  (NIM_TRUE) {
            {
              NF64 p_2 = v_1[j_1];
              NF64 q_3 = v_1[((NI64)(j_1 + IL64(1)))];
              v_1[j_1] = ((NF64)(((NF64)(((NF64)(p_2 * dr_0)) + ((NF64)(q_3 * im_2)))) / d_9));
              v_1[((NI64)(j_1 + IL64(1)))] = ((NF64)(((NF64)(((NF64)(q_3 * dr_0)) - ((NF64)(p_2 * im_2)))) / d_9));
              j_1 = ((NI64)(j_1 + IL64(2)));}
            if (!(j_1 < stop_0)) break;}}
        ;
        XC2QXB4Qlx_13: ;}}
    ;}
  XC2QXB4Qce_8: ;
  v_1[start_0] = 1.0;
  if  (w_7 == IL64(2)) {
    {
      v_1[((NI64)(start_0 + IL64(1)))] = 0.0;}}
  ;
  if  (closer_0) {
    {
      result_7 = ((NF64)(result_7 / 1e+200));}}
  ;
  return result_7;}
void reflect_0_fac3w2uql(Mirrors_0_fac3w2uql* m_1, NI64 k_1, Grid_0_fac3w2uql* a_4, NI64 fromCol_0, NB8 conjugate_2, seq_0_Izimvvd1_ans73xenm* work_0){
  NF64* X60Qx_19 = getQ_8_Icpmxdm_ans73xenm((&(*m_1).re_0), k_1);
  NF64 re_3 = (*X60Qx_19);
  NF64 X60Qx_20;
  if  (conjugate_2) {
    {
      NF64* X60Qx_21 = getQ_8_Icpmxdm_ans73xenm((&(*m_1).im_0), k_1);
      X60Qx_20 = ((NF64)- (*X60Qx_21));}}
  else {
    {
      NF64* X60Qx_22 = getQ_8_Icpmxdm_ans73xenm((&(*m_1).im_0), k_1);
      X60Qx_20 = (*X60Qx_22);}}
  ;
  NF64 im_3 = X60Qx_20;
  if  ((!(re_3 == 0.0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(im_3 == 0.0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    return;}
  XC2QXB4Qce_2: ;
  NI64 w_8 = (*a_4).w_0;
  NI64 n_10 = ((NI64)(((NI64)((*a_4).cols_0 - fromCol_0)) * w_8));
  NF64* x_6 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*a_4).at_0));
  NF64* v_2 = rowOf_0_Iorj5i8_deceqey121((*m_1).v_0.at_0);
  NF64* t_0 = rowToWrite_0_I89wz3t_cpuy20tdr1(work_0);
  NI64 j_2 = IL64(0);
  if  (j_2 < n_10) {
    while  (NIM_TRUE) {
      {
        t_0[j_2] = 0.0;
        j_2 = ((NI64)(j_2 + IL64(1)));}
      if (!(j_2 < n_10)) break;}}
  ;
  XC2QXB4Qlx_4: ;
  NI64 i_3 = ((NI64)((*m_1).first_0 + k_1));
  if  (i_3 < (*a_4).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 p_3 = ((NI64)(((NI64)(((NI64)(k_1 * (*m_1).v_0.cols_0)) + i_3)) * w_8));
        NF64 X60Qx_23;
        if  (w_8 == IL64(2)) {
          {
            X60Qx_23 = ((NF64)- v_2[((NI64)(p_3 + IL64(1)))]);}}
        else {
          {
            X60Qx_23 = 0.0;}}
        ;
        addTimes_0_fac3w2uql(t_0, IL64(0), x_6, ((NI64)(((NI64)(((NI64)(i_3 * (*a_4).cols_0)) + fromCol_0)) * w_8)), n_10, w_8, v_2[p_3], X60Qx_23);
        i_3 = ((NI64)(i_3 + IL64(1)));}
      if (!(i_3 < (*a_4).rows_0)) break;}}
  ;
  XC2QXB4Qlx_6: ;
  i_3 = ((NI64)((*m_1).first_0 + k_1));
  if  (i_3 < (*a_4).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 p_4 = ((NI64)(((NI64)(((NI64)(k_1 * (*m_1).v_0.cols_0)) + i_3)) * w_8));
        NF64 vr_0 = v_2[p_4];
        NF64 X60Qx_24;
        if  (w_8 == IL64(2)) {
          {
            X60Qx_24 = v_2[((NI64)(p_4 + IL64(1)))];}}
        else {
          {
            X60Qx_24 = 0.0;}}
        ;
        NF64 vi_0 = X60Qx_24;
        addTimes_0_fac3w2uql(x_6, ((NI64)(((NI64)(((NI64)(i_3 * (*a_4).cols_0)) + fromCol_0)) * w_8)), t_0, IL64(0), n_10, w_8, ((NF64)- ((NF64)(((NF64)(re_3 * vr_0)) - ((NF64)(im_3 * vi_0))))), ((NF64)- ((NF64)(((NF64)(re_3 * vi_0)) + ((NF64)(im_3 * vr_0))))));
        i_3 = ((NI64)(i_3 + IL64(1)));}
      if (!(i_3 < (*a_4).rows_0)) break;}}
  ;
  XC2QXB4Qlx_8: ;}
void reflectAll_0_fac3w2uql(Mirrors_0_fac3w2uql* m_2, Grid_0_fac3w2uql* a_5, NB8 corner_0){
  seq_0_Izimvvd1_ans73xenm work_1 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  work_1 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)((*a_5).cols_0 * (*a_5).w_0)), NIM_FALSE);
  NI64 k_10 = ((NI64)((*m_2).v_0.rows_0 - IL64(1)));
  if  (IL64(0) <= k_10) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_25;
        if  (corner_0) {
          {
            NI64 X60Qx_26 = min_3_sysvq0asl(((NI64)((*m_2).first_0 + k_10)), (*a_5).cols_0);
            X60Qx_25 = X60Qx_26;}}
        else {
          {
            X60Qx_25 = IL64(0);}}
        ;
        reflect_0_fac3w2uql((&(*m_2)), k_10, a_5, X60Qx_25, NIM_FALSE, (&work_1));
        k_10 = ((NI64)(k_10 - IL64(1)));}
      if (!(IL64(0) <= k_10)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ittbaxj1_ans73xenm(work_1);}
Mirrors_0_fac3w2uql triangle_0_fac3w2uql(Grid_0_fac3w2uql* a_6){
  Mirrors_0_fac3w2uql result_8;
  eQwasmovedQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&result_8));
  NI64 count_2 = min_3_sysvq0asl((*a_6).rows_0, (*a_6).cols_0);
  NI64 w_9 = (*a_6).w_0;
  result_8 = newMirrors_0_fac3w2uql(count_2, (*a_6).rows_0, IL64(0), w_9);
  seq_0_Izimvvd1_ans73xenm work_2 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  work_2 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)((*a_6).cols_0 * w_9)), NIM_FALSE);
  NI64 k_11 = IL64(0);
  if  (k_11 < count_2) {
    while  (NIM_TRUE) {
      {
        NI64 i_4 = k_11;
        if  (i_4 < (*a_6).rows_0) {
          while  (NIM_TRUE) {
            {
              NI64 p_5 = IL64(0);
              if  (p_5 < w_9) {
                while  (NIM_TRUE) {
                  {
                    NF64* X60Qx_27 = getQ_8_Icpmxdm_ans73xenm((&(*a_6).at_0), ((NI64)(((NI64)(((NI64)(((NI64)(i_4 * (*a_6).cols_0)) + k_11)) * w_9)) + p_5)));
                    putQ_8_I2kr6wk1_con0ljxz8((&result_8.v_0.at_0), ((NI64)(((NI64)(((NI64)(((NI64)(k_11 * (*a_6).rows_0)) + i_4)) * w_9)) + p_5)), (*X60Qx_27));
                    p_5 = ((NI64)(p_5 + IL64(1)));}
                  if (!(p_5 < w_9)) break;}}
              ;
              XC2QXB4Qlx_5: ;
              i_4 = ((NI64)(i_4 + IL64(1)));}
            if (!(i_4 < (*a_6).rows_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NF64 beta_0 = aim_0_fac3w2uql((&result_8), k_11);
        reflect_0_fac3w2uql((&result_8), k_11, a_6, ((NI64)(k_11 + IL64(1))), NIM_TRUE, (&work_2));
        i_4 = k_11;
        if  (i_4 < (*a_6).rows_0) {
          while  (NIM_TRUE) {
            {
              NI64 p_6 = IL64(0);
              if  (p_6 < w_9) {
                while  (NIM_TRUE) {
                  {
                    putQ_8_I2kr6wk1_con0ljxz8((&(*a_6).at_0), ((NI64)(((NI64)(((NI64)(((NI64)(i_4 * (*a_6).cols_0)) + k_11)) * w_9)) + p_6)), 0.0);
                    p_6 = ((NI64)(p_6 + IL64(1)));}
                  if (!(p_6 < w_9)) break;}}
              ;
              XC2QXB4Qlx_9: ;
              i_4 = ((NI64)(i_4 + IL64(1)));}
            if (!(i_4 < (*a_6).rows_0)) break;}}
        ;
        XC2QXB4Qlx_7: ;
        putQ_8_I2kr6wk1_con0ljxz8((&(*a_6).at_0), ((NI64)(((NI64)(((NI64)(k_11 * (*a_6).cols_0)) + k_11)) * w_9)), beta_0);
        k_11 = ((NI64)(k_11 + IL64(1)));}
      if (!(k_11 < count_2)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ittbaxj1_ans73xenm(work_2);
  return result_8;}
Grid_0_fac3w2uql firstRows_0_fac3w2uql(Grid_0_fac3w2uql* a_7, NI64 count_1){
  Grid_0_fac3w2uql result_9;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_9));
  result_9 = newGrid_0_fac3w2uql(count_1, (*a_7).cols_0, (*a_7).w_0);
  NI64 k_12 = IL64(0);
  NI64 X60Qx_28 = len_3_I9o6asf_ans73xenm(result_9.at_0);
  if  (k_12 < X60Qx_28) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_29 = getQ_8_Icpmxdm_ans73xenm((&(*a_7).at_0), k_12);
        putQ_8_I2kr6wk1X60Qbody_0_fac3w2uql((&result_9.at_0), k_12, (*X60Qx_29));
        k_12 = ((NI64)(k_12 + IL64(1)));}
      X60Qx_28 = len_3_I9o6asf_ans73xenm(result_9.at_0);
      if (!(k_12 < X60Qx_28)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_9;}
void qrOf_0_fac3w2uql(Grid_0_fac3w2uql* a_8, NB8 complete_0, Grid_0_fac3w2uql* q_0, Grid_0_fac3w2uql* r_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm X60Qx_30;
  {
    {
      X60Qx_30 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_345: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qtmp_13 = X60Qx_30;
  Grid_0_fac3w2uql left_0 = (Grid_0_fac3w2uql){
    .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = (*a_8).w_0, .at_0 = X60Qtmp_13}
  ;
  Grid_0_fac3w2uql X60Qx_31 = copied_0_fac3w2uql((&(*a_8)));
  {
    {
      (*(&left_0)).rows_0 = (*(&X60Qx_31)).rows_0;
      (*(&left_0)).cols_0 = (*(&X60Qx_31)).cols_0;
      (*(&left_0)).w_0 = (*(&X60Qx_31)).w_0;
      seq_0_Izimvvd1_ans73xenm* X60QlhsX60Qh_355 = (&(*(&left_0)).at_0);
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_358 = (*X60QlhsX60Qh_355);
        {
          if  ((!(sX60Qh_358.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_359 = IL64(0);
              XC2QXB4QlxX60Qh_360: ;
              NB8 fencedX60Qh_361;
              {
                {
                  fencedX60Qh_361 = NIM_FALSE;
                  returnLabelX60Qh_364: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_358.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_361);}}
          ;
          returnLabelX60Qh_362: ;}}
      seq_0_Izimvvd1_ans73xenm X60QxcX60Qh_356;
      {
        seq_0_Izimvvd1_ans73xenm aX60Qh_365 = (*(&X60Qx_31)).at_0;
        {
          NI64 X60QxX60Qh_367;
          {
            {
              X60QxX60Qh_367 = aX60Qh_365.len_0;
              returnLabelX60Qh_373: ;}}
          {
            {
              if  (X60QxX60Qh_367 == IL64(0)) {
                X60QxcX60Qh_356 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = X60QxX60Qh_367, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_376;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_382;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_367, sizeof(NF64), &X60QconstRefTempX60Qh_382);
                    memSizeX60Qh_376 = X60QconstRefTempX60Qh_382;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_384;}
                    ;
                    XC2QXB4QczX60Qh_383: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_367))) {
                      goto XC2QXB4QceX60Qh_385;}
                    ;
                    XC2QXB4QctX60Qh_384: ;
                    {
                      memSizeX60Qh_376 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_385: ;
                    returnLabelX60Qh_386: ;}}
                void* X60QxX60Qh_377 = alloc_1_sysvq0asl(memSizeX60Qh_376);
                X60QxcX60Qh_356 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = X60QxX60Qh_367, .data_0 = ((NF64*)X60QxX60Qh_377)}
                ;
                if  ((!(X60QxcX60Qh_356.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_378 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxcX60Qh_356.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_376);}
                ;}
              ;
              returnLabelX60Qh_379: ;}}
          NI64 iX60Qh_368 = IL64(0);
          if  (iX60Qh_368 < X60QxcX60Qh_356.len_0) {
            while  (NIM_TRUE) {
              X60QxcX60Qh_356.data_0[iX60Qh_368] = aX60Qh_365.data_0[iX60Qh_368];
              iX60Qh_368 = ((NI64)(iX60Qh_368 + IL64(1)));
              if (!(iX60Qh_368 < X60QxcX60Qh_356.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_369: ;
          returnLabelX60Qh_370: ;}}
      (*X60QlhsX60Qh_355) = X60QxcX60Qh_356;
      returnLabelX60Qh_357: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qx_32;
  {
    {
      X60Qx_32 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_392: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qx_33;
  {
    {
      X60Qx_33 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_405: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qx_34;
  {
    {
      X60Qx_34 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_418: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qtmp_14 = X60Qx_32;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_15 = X60Qx_33;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_16 = X60Qx_34;
  Mirrors_0_fac3w2uql mirrors_0 = (Mirrors_0_fac3w2uql){
    .v_0 = (Grid_0_fac3w2uql){
      .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_14}
    , .first_0 = IL64(0), .re_0 = X60Qtmp_15, .im_0 = X60Qtmp_16}
  ;
  Mirrors_0_fac3w2uql X60Qx_35 = triangle_0_fac3w2uql((&left_0));
  give_1_fac3w2uql((&mirrors_0), (&X60Qx_35));
  NI64 X60Qx_36;
  if  (complete_0) {
    {
      X60Qx_36 = (*a_8).rows_0;}}
  else {
    {
      NI64 X60Qx_37 = min_3_sysvq0asl((*a_8).rows_0, (*a_8).cols_0);
      X60Qx_36 = X60Qx_37;}}
  ;
  NI64 inner_0 = X60Qx_36;
  Grid_0_fac3w2uql X60Qx_38 = onesDown_0_fac3w2uql((*a_8).rows_0, inner_0, (*a_8).w_0);
  give_0_fac3w2uql(q_0, (&X60Qx_38));
  reflectAll_0_fac3w2uql((&mirrors_0), q_0, NIM_TRUE);
  Grid_0_fac3w2uql X60Qx_39 = firstRows_0_fac3w2uql((&left_0), inner_0);
  give_0_fac3w2uql(r_1, (&X60Qx_39));
  {
    {
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_421 = (*(&X60Qx_39)).at_0;
        {
          if  ((!(sX60Qh_421.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_422 = IL64(0);
              XC2QXB4QlxX60Qh_423: ;
              NB8 fencedX60Qh_424 = seqFenceEnter_0_Itfcbe51_ans73xenm();
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_421.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_424);}}
          ;
          returnLabelX60Qh_425: ;}}
      returnLabelX60Qh_420: ;}}
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_38));
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_35));
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&mirrors_0));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_31));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&left_0));}
Mirrors_0_fac3w2uql threeDiagonals_0_fac3w2uql(Grid_0_fac3w2uql* a_9, seq_0_Izimvvd1_ans73xenm* d_0, seq_0_Izimvvd1_ans73xenm* e_0){
  Mirrors_0_fac3w2uql result_10;
  eQwasmovedQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&result_10));
  NI64 n_11 = (*a_9).rows_0;
  NI64 w_10 = (*a_9).w_0;
  NI64 X60Qx_40 = max_3_sysvq0asl(((NI64)(n_11 - IL64(1))), IL64(0));
  result_10 = newMirrors_0_fac3w2uql(X60Qx_40, n_11, IL64(1), w_10);
  seq_0_Izimvvd1_ans73xenm x_7 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  x_7 = floats_0_fac3w2uql(((NI64)(n_11 * w_10)));
  NF64* g_2 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*a_9).at_0));
  NF64* v_3 = rowOf_0_Iorj5i8_deceqey121(result_10.v_0.at_0);
  NF64* y_6 = rowToWrite_0_I89wz3t_cpuy20tdr1((&x_7));
  seq_0_Izimvvd1_ans73xenm vc_0 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  vc_0 = floats_0_fac3w2uql(((NI64)(n_11 * w_10)));
  seq_0_Izimvvd1_ans73xenm yc_0 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  yc_0 = floats_0_fac3w2uql(((NI64)(n_11 * w_10)));
  NF64* cv_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&vc_0));
  NF64* cy_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&yc_0));
  NI64 k_13 = IL64(0);
  if  (((NI64)(k_13 + IL64(1))) < n_11) {
    while  (NIM_TRUE) {
      {
        putQ_8_I2kr6wk1_con0ljxz8(d_0, k_13, g_2[((NI64)(((NI64)(((NI64)(k_13 * n_11)) + k_13)) * w_10))]);
        NI64 from1_0 = ((NI64)(k_13 + IL64(1)));
        NI64 vo_0 = ((NI64)(((NI64)(k_13 * n_11)) * w_10));
        NI64 i_5 = from1_0;
        if  (i_5 < n_11) {
          while  (NIM_TRUE) {
            {
              NI64 p_7 = IL64(0);
              if  (p_7 < w_10) {
                while  (NIM_TRUE) {
                  {
                    putQ_8_I2kr6wk1_con0ljxz8((&result_10.v_0.at_0), ((NI64)(((NI64)(vo_0 + ((NI64)(i_5 * w_10)))) + p_7)), g_2[((NI64)(((NI64)(((NI64)(((NI64)(i_5 * n_11)) + k_13)) * w_10)) + p_7))]);
                    p_7 = ((NI64)(p_7 + IL64(1)));}
                  if (!(p_7 < w_10)) break;}}
              ;
              XC2QXB4Qlx_5: ;
              i_5 = ((NI64)(i_5 + IL64(1)));}
            if (!(i_5 < n_11)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NF64 X60Qx_41 = aim_0_fac3w2uql((&result_10), k_13);
        putQ_8_I2kr6wk1_con0ljxz8(e_0, k_13, X60Qx_41);
        NF64* X60Qx_42 = getQ_8_Icpmxdm_ans73xenm((&result_10.re_0), k_13);
        NF64 tr_0 = (*X60Qx_42);
        NF64* X60Qx_43 = getQ_8_Icpmxdm_ans73xenm((&result_10.im_0), k_13);
        NF64 ti_0 = (*X60Qx_43);
        if  ((!(tr_0 == 0.0))) {
          goto XC2QXB4Qct_7;}
        ;
        XC2QXB4Qcz_9: ;
        if  (ti_0 == 0.0) {
          goto XC2QXB4Qce_8;}
        ;
        XC2QXB4Qct_7: ;
        {
          i_5 = ((NI64)(from1_0 * w_10));
          if  (i_5 < ((NI64)(n_11 * w_10))) {
            while  (NIM_TRUE) {
              {
                y_6[i_5] = 0.0;
                cv_0[i_5] = v_3[((NI64)(vo_0 + i_5))];
                i_5 = ((NI64)(i_5 + IL64(1)));}
              if (!(i_5 < ((NI64)(n_11 * w_10)))) break;}}
          ;
          XC2QXB4Qlx_10: ;
          if  (w_10 == IL64(2)) {
            {
              i_5 = from1_0;
              if  (i_5 < n_11) {
                while  (NIM_TRUE) {
                  {
                    cv_0[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))] = ((NF64)- cv_0[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))]);
                    i_5 = ((NI64)(i_5 + IL64(1)));}
                  if (!(i_5 < n_11)) break;}}
              ;
              XC2QXB4Qlx_12: ;}}
          ;
          i_5 = from1_0;
          if  (i_5 < n_11) {
            while  (NIM_TRUE) {
              {
                NI64 row_0 = ((NI64)(((NI64)(((NI64)(i_5 * n_11)) + from1_0)) * w_10));
                NI64 count_3 = ((NI64)(((NI64)(i_5 - from1_0)) * w_10));
                NF64 sr_0 = 0.0;
                NF64 si_0 = 0.0;
                along_0_fac3w2uql(g_2, row_0, v_3, ((NI64)(vo_0 + ((NI64)(from1_0 * w_10)))), count_3, w_10, NIM_FALSE, (&sr_0), (&si_0));
                NF64 vr_1 = v_3[((NI64)(vo_0 + ((NI64)(i_5 * w_10))))];
                NF64 X60Qx_44;
                if  (w_10 == IL64(2)) {
                  {
                    X60Qx_44 = v_3[((NI64)(((NI64)(vo_0 + ((NI64)(i_5 * w_10)))) + IL64(1)))];}}
                else {
                  {
                    X60Qx_44 = 0.0;}}
                ;
                NF64 vi_1 = X60Qx_44;
                NF64 middle_0 = g_2[((NI64)(((NI64)(((NI64)(i_5 * n_11)) + i_5)) * w_10))];
                y_6[((NI64)(i_5 * w_10))] = ((NF64)(((NF64)(y_6[((NI64)(i_5 * w_10))] + sr_0)) + ((NF64)(middle_0 * vr_1))));
                if  (w_10 == IL64(1)) {
                  {
                    addTimes_0_fac3w2uql(y_6, from1_0, g_2, row_0, count_3, IL64(1), vr_1, 0.0);}}
                else {
                  {
                    y_6[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))] = ((NF64)(((NF64)(y_6[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))] + si_0)) + ((NF64)(middle_0 * vi_1))));
                    NI64 j_3 = IL64(0);
                    if  (j_3 < count_3) {
                      while  (NIM_TRUE) {
                        {
                          NF64 p_8 = g_2[((NI64)(row_0 + j_3))];
                          NF64 q_4 = g_2[((NI64)(((NI64)(row_0 + j_3)) + IL64(1)))];
                          y_6[((NI64)(((NI64)(IL64(2) * from1_0)) + j_3))] = ((NF64)(y_6[((NI64)(((NI64)(IL64(2) * from1_0)) + j_3))] + ((NF64)(((NF64)(vr_1 * p_8)) + ((NF64)(vi_1 * q_4))))));
                          y_6[((NI64)(((NI64)(((NI64)(IL64(2) * from1_0)) + j_3)) + IL64(1)))] = ((NF64)(y_6[((NI64)(((NI64)(((NI64)(IL64(2) * from1_0)) + j_3)) + IL64(1)))] + ((NF64)(((NF64)(vi_1 * p_8)) - ((NF64)(vr_1 * q_4))))));
                          j_3 = ((NI64)(j_3 + IL64(2)));}
                        if (!(j_3 < count_3)) break;}}
                    ;
                    XC2QXB4Qlx_16: ;}}
                ;
                i_5 = ((NI64)(i_5 + IL64(1)));}
              if (!(i_5 < n_11)) break;}}
          ;
          XC2QXB4Qlx_14: ;
          i_5 = ((NI64)(from1_0 * w_10));
          if  (w_10 == IL64(1)) {
            {
              if  (i_5 < n_11) {
                while  (NIM_TRUE) {
                  {
                    y_6[i_5] = ((NF64)(tr_0 * y_6[i_5]));
                    i_5 = ((NI64)(i_5 + IL64(1)));}
                  if (!(i_5 < n_11)) break;}}
              ;
              XC2QXB4Qlx_18: ;}}
          else {
            {
              if  (i_5 < ((NI64)(IL64(2) * n_11))) {
                while  (NIM_TRUE) {
                  {
                    NF64 p_9 = y_6[i_5];
                    NF64 q_5 = y_6[((NI64)(i_5 + IL64(1)))];
                    y_6[i_5] = ((NF64)(((NF64)(tr_0 * p_9)) - ((NF64)(ti_0 * q_5))));
                    y_6[((NI64)(i_5 + IL64(1)))] = ((NF64)(((NF64)(tr_0 * q_5)) + ((NF64)(ti_0 * p_9))));
                    i_5 = ((NI64)(i_5 + IL64(2)));}
                  if (!(i_5 < ((NI64)(IL64(2) * n_11)))) break;}}
              ;
              XC2QXB4Qlx_20: ;}}
          ;
          NF64 sr_1 = 0.0;
          NF64 si_1 = 0.0;
          along_0_fac3w2uql(y_6, ((NI64)(from1_0 * w_10)), v_3, ((NI64)(vo_0 + ((NI64)(from1_0 * w_10)))), ((NI64)(((NI64)(n_11 - from1_0)) * w_10)), w_10, NIM_TRUE, (&sr_1), (&si_1));
          addTimes_0_fac3w2uql(y_6, ((NI64)(from1_0 * w_10)), v_3, ((NI64)(vo_0 + ((NI64)(from1_0 * w_10)))), ((NI64)(((NI64)(n_11 - from1_0)) * w_10)), w_10, ((NF64)(-0.5 * ((NF64)(((NF64)(tr_0 * sr_1)) - ((NF64)(ti_0 * si_1)))))), ((NF64)(-0.5 * ((NF64)(((NF64)(tr_0 * si_1)) + ((NF64)(ti_0 * sr_1)))))));
          i_5 = ((NI64)(from1_0 * w_10));
          if  (i_5 < ((NI64)(n_11 * w_10))) {
            while  (NIM_TRUE) {
              {
                cy_0[i_5] = y_6[i_5];
                i_5 = ((NI64)(i_5 + IL64(1)));}
              if (!(i_5 < ((NI64)(n_11 * w_10)))) break;}}
          ;
          XC2QXB4Qlx_22: ;
          if  (w_10 == IL64(2)) {
            {
              i_5 = from1_0;
              if  (i_5 < n_11) {
                while  (NIM_TRUE) {
                  {
                    cy_0[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))] = ((NF64)- cy_0[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))]);
                    i_5 = ((NI64)(i_5 + IL64(1)));}
                  if (!(i_5 < n_11)) break;}}
              ;
              XC2QXB4Qlx_24: ;}}
          ;
          i_5 = from1_0;
          if  (i_5 < n_11) {
            while  (NIM_TRUE) {
              {
                NI64 row_1 = ((NI64)(((NI64)(((NI64)(i_5 * n_11)) + from1_0)) * w_10));
                NI64 count_4 = ((NI64)(((NI64)(((NI64)(i_5 - from1_0)) + IL64(1))) * w_10));
                if  (w_10 == IL64(1)) {
                  {
                    NF64 p_10 = v_3[((NI64)(vo_0 + i_5))];
                    NF64 q_6 = y_6[i_5];
                    NI64 j_4 = IL64(0);
                    if  (j_4 < count_4) {
                      while  (NIM_TRUE) {
                        {
                          g_2[((NI64)(row_1 + j_4))] = ((NF64)(g_2[((NI64)(row_1 + j_4))] - ((NF64)(((NF64)(p_10 * y_6[((NI64)(from1_0 + j_4))])) + ((NF64)(q_6 * v_3[((NI64)(((NI64)(vo_0 + from1_0)) + j_4))]))))));
                          j_4 = ((NI64)(j_4 + IL64(1)));}
                        if (!(j_4 < count_4)) break;}}
                    ;
                    XC2QXB4Qlx_28: ;}}
                else {
                  {
                    addTimes_0_fac3w2uql(g_2, row_1, cy_0, ((NI64)(from1_0 * IL64(2))), count_4, IL64(2), ((NF64)- v_3[((NI64)(vo_0 + ((NI64)(IL64(2) * i_5))))]), ((NF64)- v_3[((NI64)(((NI64)(vo_0 + ((NI64)(IL64(2) * i_5)))) + IL64(1)))]));
                    addTimes_0_fac3w2uql(g_2, row_1, cv_0, ((NI64)(from1_0 * IL64(2))), count_4, IL64(2), ((NF64)- y_6[((NI64)(IL64(2) * i_5))]), ((NF64)- y_6[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))]));}}
                ;
                i_5 = ((NI64)(i_5 + IL64(1)));}
              if (!(i_5 < n_11)) break;}}
          ;
          XC2QXB4Qlx_26: ;}
        XC2QXB4Qce_8: ;
        k_13 = ((NI64)(k_13 + IL64(1)));}
      if (!(((NI64)(k_13 + IL64(1))) < n_11)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (IL64(0) < n_11) {
    {
      putQ_8_I2kr6wk1_con0ljxz8(d_0, ((NI64)(n_11 - IL64(1))), g_2[((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(n_11 - IL64(1))) * n_11)) + n_11)) - IL64(1))) * w_10))]);}}
  ;
  eQdestroy_1_Ittbaxj1_ans73xenm(yc_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(vc_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(x_7);
  return result_10;}
NF64 largestOf_0_fac3w2uql(seq_0_Izimvvd1_ans73xenm d_1, seq_0_Izimvvd1_ans73xenm e_1){
  NF64 result_11;
  result_11 = 0.0;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_45 = toOpenArray_1_I4quhor1_ask8eew22((&d_1));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ikw51oq1_ask5c81m5(X60Qx_45);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_2 = getQ_11_In0lw1jX60Qbody_0_fac3w2uql(X60Qx_45, X60Qii_0);
          {
            NF64 X60Qii_4 = abs_1_sysvq0asl((*X60Qii_2));
            result_11 = max_5_sysvq0asl(result_11, X60Qii_4);}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ikw51oq1_ask5c81m5(X60Qx_45);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_47 = toOpenArray_1_I4quhor1_ask8eew22((&e_1));
  {
    NI64 X60Qii_5 = IL64(0);
    NI64 X60Qii_6 = len_6_Ikw51oq1_ask5c81m5(X60Qx_47);
    if  (X60Qii_5 < X60Qii_6) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_7 = getQ_11_In0lw1jX60Qbody_0_fac3w2uql(X60Qx_47, X60Qii_5);
          {
            NF64 X60Qii_9 = abs_1_sysvq0asl((*X60Qii_7));
            result_11 = max_5_sysvq0asl(result_11, X60Qii_9);}
          X60Qii_5 = ((NI64)(X60Qii_5 + IL64(1)));}
        X60Qii_6 = len_6_Ikw51oq1_ask5c81m5(X60Qx_47);
        if (!(X60Qii_5 < X60Qii_6)) break;}}
    ;
    X60Qii_8: ;}
  XC2QXB4Qlx_3: ;
  return result_11;}
ErrorCode_0_sysvq0asl walkEigenvalues_0_fac3w2uql(seq_0_Izimvvd1_ans73xenm* d_2, seq_0_Izimvvd1_ans73xenm* e_2, Grid_0_fac3w2uql* z_0, NB8 vectors_0){
  NI64 n_12 = len_3_I9o6asf_ans73xenm((*d_2));
  NI64 width_0 = ((NI64)((*z_0).cols_0 * (*z_0).w_0));
  NF64 X60Qx_49 = largestOf_0_fac3w2uql((*d_2), (*e_2));
  NF64 nothing_1 = ((NF64)(((NF64)(2.220446049250313e-16 * X60Qx_49)) * 0.125));
  NF64* rowsOfZ_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*z_0).at_0));
  NI64 left_1 = ((NI64)(IL64(60) * n_12));
  NI64 l_0 = IL64(0);
  if  (l_0 < n_12) {
    while  (NIM_TRUE) {
      {
        NI64 m_3 = l_0;
        if  (m_3 < ((NI64)(n_12 - IL64(1)))) {
          while  (NIM_TRUE) {
            {
              NF64* X60Qx_50 = getQ_8_Icpmxdm_ans73xenm((&(*e_2)), m_3);
              NF64 size_2 = abs_1_sysvq0asl((*X60Qx_50));
              {
                if  (size_2 <= nothing_1) {
                  {
                    goto X60QL_52;}}
                ;
                {
                  NF64* X60Qx_53 = getQ_8_Icpmxdm_ans73xenm((&(*d_2)), m_3);
                  NF64 X60Qx_54 = abs_1_sysvq0asl((*X60Qx_53));
                  NF64* X60Qx_55 = getQ_8_Icpmxdm_ans73xenm((&(*d_2)), ((NI64)(m_3 + IL64(1))));
                  NF64 X60Qx_56 = abs_1_sysvq0asl((*X60Qx_55));
                  if  ((!(size_2 <= ((NF64)(2.220446049250313e-16 * ((NF64)(X60Qx_54 + X60Qx_56))))))) {
                    {
                      goto X60QL_51;}}
                  ;}
                X60QL_52: ;
                goto XC2QXB4Qlx_3;}
              X60QL_51: ;
              m_3 = ((NI64)(m_3 + IL64(1)));}
            if (!(m_3 < ((NI64)(n_12 - IL64(1))))) break;}}
        ;
        XC2QXB4Qlx_3: ;
        if  (m_3 < ((NI64)(n_12 - IL64(1)))) {
          {
            putQ_8_I2kr6wk1_con0ljxz8(e_2, m_3, 0.0);}}
        ;
        if  (m_3 == l_0) {
          {
            l_0 = ((NI64)(l_0 + IL64(1)));}}
        else {
          {
            if  (left_1 == IL64(0)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
                  .bytes_0 = 7451598248275899646ull, .more_0 = (&strlit_0_I6653760743039123371_fac3w2uql)}
                );
                if  (X60QcanRaise_0) {
                  return X60QcanRaise_0;}
                ;}}
            ;
            left_1 = ((NI64)(left_1 - IL64(1)));
            NF64* X60Qx_57 = getQ_8_Icpmxdm_ans73xenm((&(*d_2)), ((NI64)(l_0 + IL64(1))));
            NF64* X60Qx_58 = getQ_8_Icpmxdm_ans73xenm((&(*d_2)), l_0);
            NF64* X60Qx_59 = getQ_8_Icpmxdm_ans73xenm((&(*e_2)), l_0);
            NF64 g_3 = ((NF64)(((NF64)((*X60Qx_57) - (*X60Qx_58))) / ((NF64)(2.0 * (*X60Qx_59)))));
            NF64 X60Qx_60 = abs_1_sysvq0asl(g_3);
            NB8 far_0 = (100000000.0 < X60Qx_60);
            NF64 X60Qx_61;
            if  (far_0) {
              {
                NF64 X60Qx_62 = abs_1_sysvq0asl(g_3);
                X60Qx_61 = X60Qx_62;}}
            else {
              {
                NF64 X60Qx_63 = __builtin_sqrt(((NF64)(((NF64)(g_3 * g_3)) + 1.0)));
                X60Qx_61 = X60Qx_63;}}
            ;
            NF64 root_0 = X60Qx_61;
            NF64* X60Qx_64 = getQ_8_Icpmxdm_ans73xenm((&(*d_2)), m_3);
            NF64* X60Qx_65 = getQ_8_Icpmxdm_ans73xenm((&(*d_2)), l_0);
            NF64* X60Qx_66 = getQ_8_Icpmxdm_ans73xenm((&(*e_2)), l_0);
            NF64 X60Qx_67;
            if  (0.0 <= g_3) {
              {
                X60Qx_67 = ((NF64)(g_3 + root_0));}}
            else {
              {
                X60Qx_67 = ((NF64)(g_3 - root_0));}}
            ;
            g_3 = ((NF64)(((NF64)((*X60Qx_64) - (*X60Qx_65))) + ((NF64)((*X60Qx_66) / X60Qx_67))));
            NF64 s_8 = 1.0;
            NF64 c_3 = 1.0;
            NF64 p_11 = 0.0;
            NI64 i_6 = ((NI64)(m_3 - IL64(1)));
            if  (l_0 <= i_6) {
              while  (NIM_TRUE) {
                {
                  NF64* X60Qx_68 = getQ_8_Icpmxdm_ans73xenm((&(*e_2)), i_6);
                  NF64 f_2 = ((NF64)(s_8 * (*X60Qx_68)));
                  NF64* X60Qx_69 = getQ_8_Icpmxdm_ans73xenm((&(*e_2)), i_6);
                  NF64 b_1 = ((NF64)(c_3 * (*X60Qx_69)));
                  NF64 r_3 = 0.0;
                  turnFor_0_fac3w2uql(g_3, f_2, (&c_3), (&s_8), (&r_3));
                  if  ((!(i_6 == ((NI64)(m_3 - IL64(1)))))) {
                    {
                      putQ_8_I2kr6wk1_con0ljxz8(e_2, ((NI64)(i_6 + IL64(1))), r_3);}}
                  ;
                  NF64* X60Qx_70 = getQ_8_Icpmxdm_ans73xenm((&(*d_2)), ((NI64)(i_6 + IL64(1))));
                  g_3 = ((NF64)((*X60Qx_70) - p_11));
                  NF64* X60Qx_71 = getQ_8_Icpmxdm_ans73xenm((&(*d_2)), i_6);
                  r_3 = ((NF64)(((NF64)(((NF64)((*X60Qx_71) - g_3)) * s_8)) + ((NF64)(((NF64)(2.0 * c_3)) * b_1))));
                  p_11 = ((NF64)(s_8 * r_3));
                  putQ_8_I2kr6wk1_con0ljxz8(d_2, ((NI64)(i_6 + IL64(1))), ((NF64)(g_3 + p_11)));
                  g_3 = ((NF64)(((NF64)(c_3 * r_3)) - b_1));
                  if  (vectors_0) {
                    {
                      turn_0_fac3w2uql(rowsOfZ_0, ((NI64)(((NI64)(i_6 + IL64(1))) * width_0)), ((NI64)(i_6 * width_0)), width_0, c_3, s_8);}}
                  ;
                  i_6 = ((NI64)(i_6 - IL64(1)));}
                if (!(l_0 <= i_6)) break;}}
            ;
            XC2QXB4Qlx_5: ;
            NF64* X60Qx_72 = getQ_8_Icpmxdm_ans73xenm((&(*d_2)), l_0);
            putQ_8_I2kr6wk1_con0ljxz8(d_2, l_0, ((NF64)((*X60Qx_72) - p_11)));
            putQ_8_I2kr6wk1_con0ljxz8(e_2, l_0, g_3);}}
        ;}
      if (!(l_0 < n_12)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return IL64(0);}
seq_0_Iotb7mc_alg6wab0a inOrder_0_fac3w2uql(seq_0_Izimvvd1_ans73xenm d_3, NB8 falling_0){
  seq_0_Iotb7mc_alg6wab0a result_13;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_13));
  result_13 = newSeqUninit_0_I7whkjh1X60Qbody_0_fac3w2uql(IL64(0));
  NI64 k_14 = IL64(0);
  NI64 X60Qx_73 = len_3_I9o6asf_ans73xenm(d_3);
  if  (k_14 < X60Qx_73) {
    while  (NIM_TRUE) {
      {
        add_0_I8fahwb_ask5c81m5((&result_13), k_14);
        k_14 = ((NI64)(k_14 + IL64(1)));}
      X60Qx_73 = len_3_I9o6asf_ans73xenm(d_3);
      if (!(k_14 < X60Qx_73)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  seq_0_Iotb7mc_alg6wab0a spare_0 = eQdup_1_Is27omc_alg6wab0a(result_13);
  NI64 width_1 = IL64(1);
  NI64 X60Qx_74 = len_3_I9o6asf_ans73xenm(d_3);
  if  (width_1 < X60Qx_74) {
    while  (NIM_TRUE) {
      {
        NI64 start_1 = IL64(0);
        NI64 X60Qx_75 = len_3_I9o6asf_ans73xenm(d_3);
        if  (start_1 < X60Qx_75) {
          while  (NIM_TRUE) {
            {
              NI64 X60Qx_76 = len_3_I9o6asf_ans73xenm(d_3);
              NI64 middle_1 = min_3_sysvq0asl(((NI64)(start_1 + width_1)), X60Qx_76);
              NI64 X60Qx_77 = len_3_I9o6asf_ans73xenm(d_3);
              NI64 stop_1 = min_3_sysvq0asl(((NI64)(start_1 + ((NI64)(IL64(2) * width_1)))), X60Qx_77);
              NI64 a_17 = start_1;
              NI64 b_2 = middle_1;
              NI64 to_0 = start_1;
              if  (to_0 < stop_1) {
                while  (NIM_TRUE) {
                  {
                    NB8 first_1 = (stop_1 <= b_2);
                    if  (first_1) {
                      goto XC2QXB4Qce_10;}
                    ;
                    XC2QXB4Qcz_11: ;
                    if  ((!(a_17 < middle_1))) {
                      goto XC2QXB4Qce_10;}
                    ;
                    XC2QXB4Qct_9: ;
                    {
                      NI64* X60Qx_78 = getQ_8_Ii9b88k_ans73xenm((&result_13), a_17);
                      NF64* X60Qx_79 = getQ_8_Icpmxdm_ans73xenm((&d_3), (*X60Qx_78));
                      NF64 x_10 = (*X60Qx_79);
                      NI64* X60Qx_80 = getQ_8_Ii9b88k_ans73xenm((&result_13), b_2);
                      NF64* X60Qx_81 = getQ_8_Icpmxdm_ans73xenm((&d_3), (*X60Qx_80));
                      NF64 y_7 = (*X60Qx_81);
                      NB8 X60Qx_82;
                      if  (falling_0) {
                        {
                          X60Qx_82 = (y_7 <= x_10);}}
                      else {
                        {
                          X60Qx_82 = (x_10 <= y_7);}}
                      ;
                      first_1 = X60Qx_82;}
                    XC2QXB4Qce_10: ;
                    if  (first_1) {
                      {
                        NI64* X60Qx_83 = getQ_8_Ii9b88k_ans73xenm((&result_13), a_17);
                        putQ_8_Ijgx1q61_bufycwoyy1((&spare_0), to_0, (*X60Qx_83));
                        a_17 = ((NI64)(a_17 + IL64(1)));}}
                    else {
                      {
                        NI64* X60Qx_84 = getQ_8_Ii9b88k_ans73xenm((&result_13), b_2);
                        putQ_8_Ijgx1q61_bufycwoyy1((&spare_0), to_0, (*X60Qx_84));
                        b_2 = ((NI64)(b_2 + IL64(1)));}}
                    ;
                    to_0 = ((NI64)(to_0 + IL64(1)));}
                  if (!(to_0 < stop_1)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              start_1 = stop_1;}
            X60Qx_75 = len_3_I9o6asf_ans73xenm(d_3);
            if (!(start_1 < X60Qx_75)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        eQdestroy_1_Iez2nr5_alg6wab0a(result_13);
        result_13 = eQdup_1_Is27omc_alg6wab0a(spare_0);
        width_1 = ((NI64)(IL64(2) * width_1));}
      X60Qx_74 = len_3_I9o6asf_ans73xenm(d_3);
      if (!(width_1 < X60Qx_74)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  eQdestroy_1_Iez2nr5_alg6wab0a(spare_0);
  return result_13;}
Grid_0_fac3w2uql rowsInOrder_0_fac3w2uql(Grid_0_fac3w2uql* a_10, seq_0_Iotb7mc_alg6wab0a order_0){
  Grid_0_fac3w2uql result_14;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_14));
  result_14 = newGrid_0_fac3w2uql((*a_10).rows_0, (*a_10).cols_0, (*a_10).w_0);
  NI64 width_2 = ((NI64)((*a_10).cols_0 * (*a_10).w_0));
  NF64* x_11 = rowOf_0_Iorj5i8_deceqey121((*a_10).at_0);
  NF64* y_8 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_14.at_0));
  NI64 i_9 = IL64(0);
  if  (i_9 < (*a_10).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_85;
        NI64 X60Qx_86 = len_3_I12oavy1_alg6wab0a(order_0);
        if  (i_9 < X60Qx_86) {
          {
            NI64* X60Qx_87 = getQ_8_Ii9b88kX60Qbody_0_fac3w2uql((&order_0), i_9);
            X60Qx_85 = (*X60Qx_87);}}
        else {
          {
            X60Qx_85 = i_9;}}
        ;
        NI64 source_2 = X60Qx_85;
        NI64 j_5 = IL64(0);
        if  (j_5 < width_2) {
          while  (NIM_TRUE) {
            {
              y_8[((NI64)(((NI64)(i_9 * width_2)) + j_5))] = x_11[((NI64)(((NI64)(source_2 * width_2)) + j_5))];
              j_5 = ((NI64)(j_5 + IL64(1)));}
            if (!(j_5 < width_2)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        i_9 = ((NI64)(i_9 + IL64(1)));}
      if (!(i_9 < (*a_10).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_14;}
ErrorCode_0_sysvq0asl eighOf_0_fac3w2uql(Grid_0_fac3w2uql* a_11, NB8 vectors_1, seq_0_Izimvvd1_ans73xenm* values_0, Grid_0_fac3w2uql* v_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 n_13 = (*a_11).rows_0;
  seq_0_Izimvvd1_ans73xenm X60Qx_88;
  {
    {
      X60Qx_88 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_431: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qtmp_17 = X60Qx_88;
  {
    {
      (*(&X60Qx_88)).len_0 = IL64(0);
      (*(&X60Qx_88)).data_0 = NIM_NIL;
      returnLabelX60Qh_440: ;}}
  Grid_0_fac3w2uql left_2 = (Grid_0_fac3w2uql){
    .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = (*a_11).w_0, .at_0 = X60Qtmp_17}
  ;
  Grid_0_fac3w2uql X60Qx_89 = copied_0_fac3w2uql((&(*a_11)));
  {
    {
      (*(&left_2)).rows_0 = (*(&X60Qx_89)).rows_0;
      (*(&left_2)).cols_0 = (*(&X60Qx_89)).cols_0;
      (*(&left_2)).w_0 = (*(&X60Qx_89)).w_0;
      seq_0_Izimvvd1_ans73xenm* X60QlhsX60Qh_443 = (&(*(&left_2)).at_0);
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_446 = (*X60QlhsX60Qh_443);
        {
          if  ((!(sX60Qh_446.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_447 = IL64(0);
              XC2QXB4QlxX60Qh_448: ;
              NB8 fencedX60Qh_449;
              {
                {
                  fencedX60Qh_449 = NIM_FALSE;
                  returnLabelX60Qh_452: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_446.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_449);}}
          ;
          returnLabelX60Qh_450: ;}}
      seq_0_Izimvvd1_ans73xenm X60QxcX60Qh_444;
      {
        seq_0_Izimvvd1_ans73xenm aX60Qh_453 = (*(&X60Qx_89)).at_0;
        {
          NI64 X60QxX60Qh_455;
          {
            {
              X60QxX60Qh_455 = aX60Qh_453.len_0;
              returnLabelX60Qh_461: ;}}
          {
            {
              if  (X60QxX60Qh_455 == IL64(0)) {
                X60QxcX60Qh_444 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = X60QxX60Qh_455, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_464;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_470;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_455, sizeof(NF64), &X60QconstRefTempX60Qh_470);
                    memSizeX60Qh_464 = X60QconstRefTempX60Qh_470;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_472;}
                    ;
                    XC2QXB4QczX60Qh_471: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_455))) {
                      goto XC2QXB4QceX60Qh_473;}
                    ;
                    XC2QXB4QctX60Qh_472: ;
                    {
                      memSizeX60Qh_464 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_473: ;
                    returnLabelX60Qh_474: ;}}
                void* X60QxX60Qh_465 = alloc_1_sysvq0asl(memSizeX60Qh_464);
                X60QxcX60Qh_444 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = X60QxX60Qh_455, .data_0 = ((NF64*)X60QxX60Qh_465)}
                ;
                if  ((!(X60QxcX60Qh_444.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_466 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxcX60Qh_444.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_464);}
                ;}
              ;
              returnLabelX60Qh_467: ;}}
          NI64 iX60Qh_456 = IL64(0);
          if  (iX60Qh_456 < X60QxcX60Qh_444.len_0) {
            while  (NIM_TRUE) {
              X60QxcX60Qh_444.data_0[iX60Qh_456] = aX60Qh_453.data_0[iX60Qh_456];
              iX60Qh_456 = ((NI64)(iX60Qh_456 + IL64(1)));
              if (!(iX60Qh_456 < X60QxcX60Qh_444.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_457: ;
          returnLabelX60Qh_458: ;}}
      (*X60QlhsX60Qh_443) = X60QxcX60Qh_444;
      returnLabelX60Qh_445: ;}}
  seq_0_Izimvvd1_ans73xenm d_10;
  {
    {
      d_10 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_480: ;}}
  {
    {
      {
        {
          (*(&d_10)).len_0 = IL64(0);
          (*(&d_10)).data_0 = NIM_NIL;
          returnLabelX60Qh_495: ;}}
      {
        {
          {
            {
              (*(&d_10)).len_0 = IL64(0);
              (*(&d_10)).data_0 = NIM_NIL;
              returnLabelX60Qh_505: ;}}
          {
            {
              if  ((!(IL64(0) <= n_13))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
                );}
              ;
              d_10 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(n_13);
              returnLabelX60Qh_508: ;}}
          goto XC2QXB4QceX60Qh_502;
          XC2QXB4QczX60Qh_499: ;
          if  ((!(IL64(0) < n_13))) {
            goto XC2QXB4QceX60Qh_502;}
          ;
          XC2QXB4QctX60Qh_500: ;
          {
            NF64* X60QxX60Qh_501;
            {
              {
                if  ((!(IL64(0) < (*(&d_10)).len_0))) {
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
                    X60QxX60Qh_501 = (&(*(&(*(&d_10)))).data_0[IL64(0)]);
                    returnLabelX60Qh_516: ;}}
                returnLabelX60Qh_512: ;}}
            zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_501)))), ((NI64)(n_13 * sizeof(NF64))));}
          XC2QXB4QceX60Qh_502: ;
          returnLabelX60Qh_503: ;}}
      NF64* rX60Qh_490 = rowToWrite_0_I89wz3t_cpuy20tdr1((&d_10));
      NI64 kX60Qh_491 = IL64(0);
      if  (kX60Qh_491 < n_13) {
        while  (NIM_TRUE) {
          {
            rX60Qh_490[kX60Qh_491] = 0.0;
            kX60Qh_491 = ((NI64)(kX60Qh_491 + IL64(1)));}
          if (!(kX60Qh_491 < n_13)) break;}}
      ;
      XC2QXB4QlxX60Qh_492: ;
      returnLabelX60Qh_493: ;}}
  seq_0_Izimvvd1_ans73xenm e_6 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  e_6 = floats_0_fac3w2uql(n_13);
  seq_0_Izimvvd1_ans73xenm X60Qx_90 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_91 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_92 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_18 = X60Qx_90;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_90));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_19 = X60Qx_91;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_91));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_20 = X60Qx_92;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_92));
  Mirrors_0_fac3w2uql mirrors_1 = (Mirrors_0_fac3w2uql){
    .v_0 = (Grid_0_fac3w2uql){
      .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_18}
    , .first_0 = IL64(0), .re_0 = X60Qtmp_19, .im_0 = X60Qtmp_20}
  ;
  Mirrors_0_fac3w2uql X60Qx_93 = threeDiagonals_0_fac3w2uql((&left_2), (&d_10), (&e_6));
  give_1_fac3w2uql((&mirrors_1), (&X60Qx_93));
  seq_0_Izimvvd1_ans73xenm X60Qx_94 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_21 = X60Qx_94;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_94));
  Grid_0_fac3w2uql z_1 = (Grid_0_fac3w2uql){
    .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_21}
  ;
  Grid_0_fac3w2uql X60Qx_95 = newGrid_0_fac3w2uql(IL64(0), IL64(0), (*a_11).w_0);
  give_0_fac3w2uql((&z_1), (&X60Qx_95));
  if  (vectors_1) {
    {
      seq_0_Izimvvd1_ans73xenm X60Qx_96 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
      seq_0_Izimvvd1_ans73xenm X60Qtmp_22 = X60Qx_96;
      Grid_0_fac3w2uql q_7 = (Grid_0_fac3w2uql){
        .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_22}
      ;
      Grid_0_fac3w2uql X60Qx_97 = onesDown_0_fac3w2uql(n_13, n_13, (*a_11).w_0);
      give_0_fac3w2uql((&q_7), (&X60Qx_97));
      reflectAll_0_fac3w2uql((&mirrors_1), (&q_7), NIM_TRUE);
      Grid_0_fac3w2uql X60Qx_98 = turnedOver_0_fac3w2uql((&q_7), NIM_FALSE);
      give_0_fac3w2uql((&z_1), (&X60Qx_98));
      {
        {
          eQdestroy_1_Ittbaxj1_ans73xenm((*(&X60Qx_98)).at_0);
          returnLabelX60Qh_518: ;}}
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_97));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&q_7));}}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = walkEigenvalues_0_fac3w2uql((&d_10), (&e_6), (&z_1), vectors_1);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_95));
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&z_1));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_94);
    eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_93));
    eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&mirrors_1));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_92);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_91);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_90);
    eQdestroy_1_Ittbaxj1_ans73xenm(e_6);
    eQdestroy_1_Ittbaxj1_ans73xenm(d_10);
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_89));
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&left_2));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_88);
    exc_0_sysvq0asl = X60QexitExc_0;
    return X60QcanRaise_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a order_1 = inOrder_0_fac3w2uql(d_10, NIM_FALSE);
  seq_0_Izimvvd1_ans73xenm X60Qx_99 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  eQdestroy_1_Ittbaxj1_ans73xenm((*values_0));
  (*values_0) = X60Qx_99;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_100 = toOpenArray_1_I0f1kd4_ans73xenm((&order_1));
  {
    NI64 X60Qii_10 = IL64(0);
    NI64 X60Qii_11 = len_6_I1j98r6_ans73xenm(X60Qx_100);
    if  (X60Qii_10 < X60Qii_11) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_12 = getQ_11_I07krrj1X60Qbody_0_fac3w2uql(X60Qx_100, X60Qii_10);
          {
            NF64* X60Qii_14 = getQ_8_Icpmxdm_ans73xenm((&d_10), (*X60Qii_12));
            add_0_Irfqsxp_con0ljxz8(values_0, (*X60Qii_14));}
          X60Qii_10 = ((NI64)(X60Qii_10 + IL64(1)));}
        X60Qii_11 = len_6_I1j98r6_ans73xenm(X60Qx_100);
        if (!(X60Qii_10 < X60Qii_11)) break;}}
    ;
    X60Qii_13: ;}
  XC2QXB4Qlx_1: ;
  if  (vectors_1) {
    {
      Grid_0_fac3w2uql X60Qx_102 = rowsInOrder_0_fac3w2uql((&z_1), order_1);
      Grid_0_fac3w2uql X60Qx_103 = turnedOver_0_fac3w2uql((&X60Qx_102), NIM_FALSE);
      give_0_fac3w2uql(v_0, (&X60Qx_103));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_103));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_102));}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(order_1);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_95));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&z_1));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_94);
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_93));
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&mirrors_1));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_92);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_91);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_90);
  eQdestroy_1_Ittbaxj1_ans73xenm(e_6);
  eQdestroy_1_Ittbaxj1_ans73xenm(d_10);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_89));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&left_2));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_88);
  exc_0_sysvq0asl = X60QexitExc_1;
  return IL64(0);}
Mirrors_0_fac3w2uql twoDiagonals_0_fac3w2uql(Grid_0_fac3w2uql* a_12, seq_0_Izimvvd1_ans73xenm* d_4, seq_0_Izimvvd1_ans73xenm* e_3, Mirrors_0_fac3w2uql* right_0){
  Mirrors_0_fac3w2uql result_17;
  eQwasmovedQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&result_17));
  NI64 m_4 = (*a_12).rows_0;
  NI64 n_14 = (*a_12).cols_0;
  NI64 w_11 = (*a_12).w_0;
  result_17 = newMirrors_0_fac3w2uql(n_14, m_4, IL64(0), w_11);
  NI64 X60Qx_104 = max_3_sysvq0asl(((NI64)(n_14 - IL64(1))), IL64(0));
  Mirrors_0_fac3w2uql X60Qx_105 = newMirrors_0_fac3w2uql(X60Qx_104, n_14, IL64(1), w_11);
  give_1_fac3w2uql(right_0, (&X60Qx_105));
  seq_0_Izimvvd1_ans73xenm work_3 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  work_3 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)(n_14 * w_11)), NIM_FALSE);
  NF64* g_4 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*a_12).at_0));
  NI64 k_16 = IL64(0);
  if  (k_16 < n_14) {
    while  (NIM_TRUE) {
      {
        NI64 i_10 = k_16;
        if  (i_10 < m_4) {
          while  (NIM_TRUE) {
            {
              NI64 p_12 = IL64(0);
              if  (p_12 < w_11) {
                while  (NIM_TRUE) {
                  {
                    putQ_8_I2kr6wk1_con0ljxz8((&result_17.v_0.at_0), ((NI64)(((NI64)(((NI64)(((NI64)(k_16 * m_4)) + i_10)) * w_11)) + p_12)), g_4[((NI64)(((NI64)(((NI64)(((NI64)(i_10 * n_14)) + k_16)) * w_11)) + p_12))]);
                    p_12 = ((NI64)(p_12 + IL64(1)));}
                  if (!(p_12 < w_11)) break;}}
              ;
              XC2QXB4Qlx_5: ;
              i_10 = ((NI64)(i_10 + IL64(1)));}
            if (!(i_10 < m_4)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NF64 X60Qx_106 = aim_0_fac3w2uql((&result_17), k_16);
        putQ_8_I2kr6wk1_con0ljxz8(d_4, k_16, X60Qx_106);
        reflect_0_fac3w2uql((&result_17), k_16, a_12, ((NI64)(k_16 + IL64(1))), NIM_TRUE, (&work_3));
        if  (((NI64)(k_16 + IL64(1))) < n_14) {
          {
            NI64 j_6 = ((NI64)(k_16 + IL64(1)));
            if  (j_6 < n_14) {
              while  (NIM_TRUE) {
                {
                  putQ_8_I2kr6wk1_con0ljxz8((&(*right_0).v_0.at_0), ((NI64)(((NI64)(((NI64)(k_16 * n_14)) + j_6)) * w_11)), g_4[((NI64)(((NI64)(((NI64)(k_16 * n_14)) + j_6)) * w_11))]);
                  if  (w_11 == IL64(2)) {
                    {
                      putQ_8_I2kr6wk1_con0ljxz8((&(*right_0).v_0.at_0), ((NI64)(((NI64)(((NI64)(((NI64)(k_16 * n_14)) + j_6)) * w_11)) + IL64(1))), ((NF64)- g_4[((NI64)(((NI64)(((NI64)(((NI64)(k_16 * n_14)) + j_6)) * w_11)) + IL64(1)))]));}}
                  ;
                  j_6 = ((NI64)(j_6 + IL64(1)));}
                if (!(j_6 < n_14)) break;}}
            ;
            XC2QXB4Qlx_7: ;
            NF64 X60Qx_107 = aim_0_fac3w2uql(right_0, k_16);
            putQ_8_I2kr6wk1_con0ljxz8(e_3, k_16, X60Qx_107);
            NF64* X60Qx_108 = getQ_8_Icpmxdm_ans73xenm((&(*right_0).re_0), k_16);
            NF64 tr_1 = (*X60Qx_108);
            NF64* X60Qx_109 = getQ_8_Icpmxdm_ans73xenm((&(*right_0).im_0), k_16);
            NF64 ti_1 = (*X60Qx_109);
            if  ((!(tr_1 == 0.0))) {
              goto XC2QXB4Qct_9;}
            ;
            XC2QXB4Qcz_11: ;
            if  (ti_1 == 0.0) {
              goto XC2QXB4Qce_10;}
            ;
            XC2QXB4Qct_9: ;
            {
              NF64* u_1 = rowOf_0_Iorj5i8_deceqey121((*right_0).v_0.at_0);
              NI64 uo_0 = ((NI64)(((NI64)(((NI64)(((NI64)(k_16 * n_14)) + k_16)) + IL64(1))) * w_11));
              NI64 count_5 = ((NI64)(((NI64)(((NI64)(n_14 - k_16)) - IL64(1))) * w_11));
              i_10 = ((NI64)(k_16 + IL64(1)));
              if  (i_10 < m_4) {
                while  (NIM_TRUE) {
                  {
                    NI64 row_2 = ((NI64)(((NI64)(((NI64)(((NI64)(i_10 * n_14)) + k_16)) + IL64(1))) * w_11));
                    NF64 sr_2 = 0.0;
                    NF64 si_2 = 0.0;
                    along_0_fac3w2uql(g_4, row_2, u_1, uo_0, count_5, w_11, NIM_FALSE, (&sr_2), (&si_2));
                    NF64 cr_0 = ((NF64)- ((NF64)(((NF64)(tr_1 * sr_2)) - ((NF64)(ti_1 * si_2)))));
                    NF64 ci_0 = ((NF64)- ((NF64)(((NF64)(tr_1 * si_2)) + ((NF64)(ti_1 * sr_2)))));
                    if  (w_11 == IL64(1)) {
                      {
                        addTimes_0_fac3w2uql(g_4, row_2, u_1, uo_0, count_5, IL64(1), cr_0, 0.0);}}
                    else {
                      {
                        j_6 = IL64(0);
                        if  (j_6 < count_5) {
                          while  (NIM_TRUE) {
                            {
                              NF64 p_13 = u_1[((NI64)(uo_0 + j_6))];
                              NF64 q_8 = ((NF64)- u_1[((NI64)(((NI64)(uo_0 + j_6)) + IL64(1)))]);
                              g_4[((NI64)(row_2 + j_6))] = ((NF64)(g_4[((NI64)(row_2 + j_6))] + ((NF64)(((NF64)(cr_0 * p_13)) - ((NF64)(ci_0 * q_8))))));
                              g_4[((NI64)(((NI64)(row_2 + j_6)) + IL64(1)))] = ((NF64)(g_4[((NI64)(((NI64)(row_2 + j_6)) + IL64(1)))] + ((NF64)(((NF64)(cr_0 * q_8)) + ((NF64)(ci_0 * p_13))))));
                              j_6 = ((NI64)(j_6 + IL64(2)));}
                            if (!(j_6 < count_5)) break;}}
                        ;
                        XC2QXB4Qlx_14: ;}}
                    ;
                    i_10 = ((NI64)(i_10 + IL64(1)));}
                  if (!(i_10 < m_4)) break;}}
              ;
              XC2QXB4Qlx_12: ;}
            XC2QXB4Qce_10: ;}}
        ;
        k_16 = ((NI64)(k_16 + IL64(1)));}
      if (!(k_16 < n_14)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ittbaxj1_ans73xenm(work_3);
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_105));
  return result_17;}
NF64 smallestOfTwo_0_fac3w2uql(NF64 f_1, NF64 g_1, NF64 h_0){
  NF64 result_18;
  NF64 X60Qx_110 = abs_1_sysvq0asl(f_1);
  NF64 X60Qx_111 = abs_1_sysvq0asl(h_0);
  NF64 small_0 = min_5_sysvq0asl(X60Qx_110, X60Qx_111);
  NF64 X60Qx_112 = abs_1_sysvq0asl(f_1);
  NF64 X60Qx_113 = abs_1_sysvq0asl(h_0);
  NF64 large_0 = max_5_sysvq0asl(X60Qx_112, X60Qx_113);
  NF64 beside_0 = abs_1_sysvq0asl(g_1);
  if  (small_0 == 0.0) {
    {
      return 0.0;}}
  ;
  if  (beside_0 < large_0) {
    {
      NF64 s_15 = ((NF64)(1.0 + ((NF64)(small_0 / large_0))));
      NF64 t_1 = ((NF64)(((NF64)(large_0 - small_0)) / large_0));
      NF64 u_2 = ((NF64)(((NF64)(beside_0 / large_0)) * ((NF64)(beside_0 / large_0))));
      NF64 X60Qx_114 = __builtin_sqrt(((NF64)(((NF64)(s_15 * s_15)) + u_2)));
      NF64 X60Qx_115 = __builtin_sqrt(((NF64)(((NF64)(t_1 * t_1)) + u_2)));
      result_18 = ((NF64)(small_0 * ((NF64)(2.0 / ((NF64)(X60Qx_114 + X60Qx_115))))));}}
  else {
    {
      NF64 u_3 = ((NF64)(large_0 / beside_0));
      if  (u_3 == 0.0) {
        {
          result_18 = ((NF64)(((NF64)(small_0 * large_0)) / beside_0));
          return result_18;}}
      ;
      NF64 s_16 = ((NF64)(((NF64)(1.0 + ((NF64)(small_0 / large_0)))) * u_3));
      NF64 t_2 = ((NF64)(((NF64)(((NF64)(large_0 - small_0)) / large_0)) * u_3));
      NF64 X60Qx_116 = __builtin_sqrt(((NF64)(1.0 + ((NF64)(s_16 * s_16)))));
      NF64 X60Qx_117 = __builtin_sqrt(((NF64)(1.0 + ((NF64)(t_2 * t_2)))));
      result_18 = ((NF64)(((NF64)(2.0 * ((NF64)(small_0 / ((NF64)(X60Qx_116 + X60Qx_117)))))) * u_3));}}
  ;
  return result_18;}
static inline NB8 gone_0_fac3w2uql(seq_0_Izimvvd1_ans73xenm d_5, seq_0_Izimvvd1_ans73xenm e_4, NI64 k_2, NF64 nothing_0){
  NB8 result_19;
  NB8 X60Qx_118;
  NF64* X60Qx_119;
  {
    {
      if  ((!(k_2 < (*(&e_4)).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= k_2))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_119 = (&(*(&(*(&e_4)))).data_0[k_2]);
          returnLabelX60Qh_526: ;}}
      returnLabelX60Qh_522: ;}}
  NF64 X60Qx_120 = abs_1_sysvq0asl((*X60Qx_119));
  if  (X60Qx_120 <= nothing_0) {
    {
      X60Qx_118 = NIM_TRUE;}}
  else {
    {
      NF64* X60Qx_121;
      {
        {
          if  ((!(k_2 < (*(&e_4)).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= k_2))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_121 = (&(*(&(*(&e_4)))).data_0[k_2]);
              returnLabelX60Qh_534: ;}}
          returnLabelX60Qh_530: ;}}
      NF64 X60Qx_122 = abs_1_sysvq0asl((*X60Qx_121));
      NF64* X60Qx_123;
      {
        {
          if  ((!(k_2 < (*(&d_5)).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= k_2))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_123 = (&(*(&(*(&d_5)))).data_0[k_2]);
              returnLabelX60Qh_542: ;}}
          returnLabelX60Qh_538: ;}}
      NF64 X60Qx_124 = abs_1_sysvq0asl((*X60Qx_123));
      NF64* X60Qx_125;
      {
        NI64 iX60Qh_544 = ((NI64)(k_2 + IL64(1)));
        {
          if  ((!(iX60Qh_544 < (*(&d_5)).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= iX60Qh_544))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_125 = (&(*(&(*(&d_5)))).data_0[iX60Qh_544]);
              returnLabelX60Qh_550: ;}}
          returnLabelX60Qh_546: ;}}
      NF64 X60Qx_126 = abs_1_sysvq0asl((*X60Qx_125));
      X60Qx_118 = (X60Qx_122 <= ((NF64)(((NF64)4.440892098500626e-16) * ((NF64)(X60Qx_124 + X60Qx_126)))));}}
  ;
  result_19 = X60Qx_118;
  return result_19;}
ErrorCode_0_sysvq0asl walkSingularValues_0_fac3w2uql(seq_0_Izimvvd1_ans73xenm* d_6, seq_0_Izimvvd1_ans73xenm* e_5, Grid_0_fac3w2uql* ut_0, Grid_0_fac3w2uql* vh_0, NB8 vectors_2){
  NI64 n_15 = len_3_I9o6asf_ans73xenm((*d_6));
  NI64 uWidth_0 = ((NI64)((*ut_0).cols_0 * (*ut_0).w_0));
  NI64 vWidth_0 = ((NI64)((*vh_0).cols_0 * (*vh_0).w_0));
  NF64* u_4 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*ut_0).at_0));
  NF64* v_4 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*vh_0).at_0));
  NF64 X60Qx_127 = largestOf_0_fac3w2uql((*d_6), (*e_5));
  NF64 nothing_2 = ((NF64)(((NF64)(2.220446049250313e-16 * X60Qx_127)) * 0.125));
  NI64 left_3 = ((NI64)(IL64(60) * n_15));
  NI64 m_5 = ((NI64)(n_15 - IL64(1)));
  if  (IL64(0) < m_5) {
    while  (NIM_TRUE) {
      {
        NB8 X60Qx_128 = gone_0_fac3w2uql((*d_6), (*e_5), ((NI64)(m_5 - IL64(1))), nothing_2);
        if  (X60Qx_128) {
          {
            putQ_8_I2kr6wk1_con0ljxz8(e_5, ((NI64)(m_5 - IL64(1))), 0.0);
            m_5 = ((NI64)(m_5 - IL64(1)));
            goto XC2QXB4Qlc_2;}}
        ;
        NI64 l_1 = ((NI64)(m_5 - IL64(1)));
        while  (NIM_TRUE) {
          if  ((!(IL64(0) < l_1))) {
            {
              goto X60QL_130;}}
          ;
          {
            NB8 X60Qx_131 = gone_0_fac3w2uql((*d_6), (*e_5), ((NI64)(l_1 - IL64(1))), nothing_2);
            if  ((!X60Qx_131)) {
              {
                goto X60QL_129;}}
            ;}
          X60QL_130: ;
          goto XC2QXB4Qlx_3;
          X60QL_129: ;
          l_1 = ((NI64)(l_1 - IL64(1)));}
        XC2QXB4Qlx_3: ;
        if  (IL64(0) < l_1) {
          {
            putQ_8_I2kr6wk1_con0ljxz8(e_5, ((NI64)(l_1 - IL64(1))), 0.0);}}
        ;
        if  (left_3 == IL64(0)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
              .bytes_0 = 7956016799704184062ull, .more_0 = (&strlit_0_I5185065327088124500_fac3w2uql)}
            );
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;}}
        ;
        left_3 = ((NI64)(left_3 - IL64(1)));
        NF64* X60Qx_132 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), ((NI64)(m_5 - IL64(1))));
        NF64* X60Qx_133 = getQ_8_Icpmxdm_ans73xenm((&(*e_5)), ((NI64)(m_5 - IL64(1))));
        NF64* X60Qx_134 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), m_5);
        NF64 shift_0 = smallestOfTwo_0_fac3w2uql((*X60Qx_132), (*X60Qx_133), (*X60Qx_134));
        NF64* X60Qx_135 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), l_1);
        NF64 first_2 = abs_1_sysvq0asl((*X60Qx_135));
        if  (first_2 == 0.0) {
          goto XC2QXB4Qct_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!(((NF64)(((NF64)(shift_0 / first_2)) * ((NF64)(shift_0 / first_2)))) < 2.220446049250313e-16))) {
          goto XC2QXB4Qce_6;}
        ;
        XC2QXB4Qct_5: ;
        {
          shift_0 = 0.0;}
        XC2QXB4Qce_6: ;
        NF64 c_4 = 1.0;
        NF64 s_17 = 0.0;
        NF64 r_4 = 0.0;
        if  (shift_0 == 0.0) {
          {
            NF64 oldC_0 = 1.0;
            NF64 oldS_0 = 0.0;
            NI64 i_11 = l_1;
            if  (i_11 < m_5) {
              while  (NIM_TRUE) {
                {
                  NF64* X60Qx_136 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), i_11);
                  NF64* X60Qx_137 = getQ_8_Icpmxdm_ans73xenm((&(*e_5)), i_11);
                  turnFor_0_fac3w2uql(((NF64)((*X60Qx_136) * c_4)), (*X60Qx_137), (&c_4), (&s_17), (&r_4));
                  if  (l_1 < i_11) {
                    {
                      putQ_8_I2kr6wk1_con0ljxz8(e_5, ((NI64)(i_11 - IL64(1))), ((NF64)(oldS_0 * r_4)));}}
                  ;
                  NF64* X60Qx_138 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), ((NI64)(i_11 + IL64(1))));
                  NF64 below_0 = ((NF64)((*X60Qx_138) * s_17));
                  if  (vectors_2) {
                    {
                      turn_0_fac3w2uql(v_4, ((NI64)(i_11 * vWidth_0)), ((NI64)(((NI64)(i_11 + IL64(1))) * vWidth_0)), vWidth_0, c_4, s_17);}}
                  ;
                  NF64 now_0 = 0.0;
                  turnFor_0_fac3w2uql(((NF64)(oldC_0 * r_4)), below_0, (&oldC_0), (&oldS_0), (&now_0));
                  putQ_8_I2kr6wk1_con0ljxz8(d_6, i_11, now_0);
                  if  (vectors_2) {
                    {
                      turn_0_fac3w2uql(u_4, ((NI64)(i_11 * uWidth_0)), ((NI64)(((NI64)(i_11 + IL64(1))) * uWidth_0)), uWidth_0, oldC_0, oldS_0);}}
                  ;
                  i_11 = ((NI64)(i_11 + IL64(1)));}
                if (!(i_11 < m_5)) break;}}
            ;
            XC2QXB4Qlx_8: ;
            NF64* X60Qx_139 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), m_5);
            NF64 h_1 = ((NF64)((*X60Qx_139) * c_4));
            putQ_8_I2kr6wk1_con0ljxz8(d_6, m_5, ((NF64)(h_1 * oldC_0)));
            putQ_8_I2kr6wk1_con0ljxz8(e_5, ((NI64)(m_5 - IL64(1))), ((NF64)(h_1 * oldS_0)));}}
        else {
          {
            NF64 X60Qx_140;
            NF64* X60Qx_141 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), l_1);
            if  (0.0 <= (*X60Qx_141)) {
              {
                X60Qx_140 = 1.0;}}
            else {
              {
                X60Qx_140 = -1.0;}}
            ;
            NF64* X60Qx_142 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), l_1);
            NF64 f_3 = ((NF64)(((NF64)(first_2 - shift_0)) * ((NF64)(X60Qx_140 + ((NF64)(shift_0 / (*X60Qx_142)))))));
            NF64* X60Qx_143 = getQ_8_Icpmxdm_ans73xenm((&(*e_5)), l_1);
            NF64 g_5 = (*X60Qx_143);
            NI64 i_12 = l_1;
            if  (i_12 < m_5) {
              while  (NIM_TRUE) {
                {
                  turnFor_0_fac3w2uql(f_3, g_5, (&c_4), (&s_17), (&r_4));
                  if  (l_1 < i_12) {
                    {
                      putQ_8_I2kr6wk1_con0ljxz8(e_5, ((NI64)(i_12 - IL64(1))), r_4);}}
                  ;
                  NF64* X60Qx_144 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), i_12);
                  NF64* X60Qx_145 = getQ_8_Icpmxdm_ans73xenm((&(*e_5)), i_12);
                  f_3 = ((NF64)(((NF64)(c_4 * (*X60Qx_144))) + ((NF64)(s_17 * (*X60Qx_145)))));
                  NF64* X60Qx_146 = getQ_8_Icpmxdm_ans73xenm((&(*e_5)), i_12);
                  NF64* X60Qx_147 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), i_12);
                  putQ_8_I2kr6wk1_con0ljxz8(e_5, i_12, ((NF64)(((NF64)(c_4 * (*X60Qx_146))) - ((NF64)(s_17 * (*X60Qx_147))))));
                  NF64* X60Qx_148 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), ((NI64)(i_12 + IL64(1))));
                  g_5 = ((NF64)(s_17 * (*X60Qx_148)));
                  NF64* X60Qx_149 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), ((NI64)(i_12 + IL64(1))));
                  putQ_8_I2kr6wk1_con0ljxz8(d_6, ((NI64)(i_12 + IL64(1))), ((NF64)(c_4 * (*X60Qx_149))));
                  if  (vectors_2) {
                    {
                      turn_0_fac3w2uql(v_4, ((NI64)(i_12 * vWidth_0)), ((NI64)(((NI64)(i_12 + IL64(1))) * vWidth_0)), vWidth_0, c_4, s_17);}}
                  ;
                  turnFor_0_fac3w2uql(f_3, g_5, (&c_4), (&s_17), (&r_4));
                  putQ_8_I2kr6wk1_con0ljxz8(d_6, i_12, r_4);
                  NF64* X60Qx_150 = getQ_8_Icpmxdm_ans73xenm((&(*e_5)), i_12);
                  NF64* X60Qx_151 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), ((NI64)(i_12 + IL64(1))));
                  f_3 = ((NF64)(((NF64)(c_4 * (*X60Qx_150))) + ((NF64)(s_17 * (*X60Qx_151)))));
                  NF64* X60Qx_152 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), ((NI64)(i_12 + IL64(1))));
                  NF64* X60Qx_153 = getQ_8_Icpmxdm_ans73xenm((&(*e_5)), i_12);
                  putQ_8_I2kr6wk1_con0ljxz8(d_6, ((NI64)(i_12 + IL64(1))), ((NF64)(((NF64)(c_4 * (*X60Qx_152))) - ((NF64)(s_17 * (*X60Qx_153))))));
                  if  (i_12 < ((NI64)(m_5 - IL64(1)))) {
                    {
                      NF64* X60Qx_154 = getQ_8_Icpmxdm_ans73xenm((&(*e_5)), ((NI64)(i_12 + IL64(1))));
                      g_5 = ((NF64)(s_17 * (*X60Qx_154)));
                      NF64* X60Qx_155 = getQ_8_Icpmxdm_ans73xenm((&(*e_5)), ((NI64)(i_12 + IL64(1))));
                      putQ_8_I2kr6wk1_con0ljxz8(e_5, ((NI64)(i_12 + IL64(1))), ((NF64)(c_4 * (*X60Qx_155))));}}
                  ;
                  if  (vectors_2) {
                    {
                      turn_0_fac3w2uql(u_4, ((NI64)(i_12 * uWidth_0)), ((NI64)(((NI64)(i_12 + IL64(1))) * uWidth_0)), uWidth_0, c_4, s_17);}}
                  ;
                  i_12 = ((NI64)(i_12 + IL64(1)));}
                if (!(i_12 < m_5)) break;}}
            ;
            XC2QXB4Qlx_10: ;
            putQ_8_I2kr6wk1_con0ljxz8(e_5, ((NI64)(m_5 - IL64(1))), f_3);}}
        ;}
      XC2QXB4Qlc_2: ;
      if (!(IL64(0) < m_5)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 k_17 = IL64(0);
  if  (k_17 < n_15) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_156 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), k_17);
        if  ((*X60Qx_156) < 0.0) {
          {
            NF64* X60Qx_157 = getQ_8_Icpmxdm_ans73xenm((&(*d_6)), k_17);
            putQ_8_I2kr6wk1_con0ljxz8(d_6, k_17, ((NF64)- (*X60Qx_157)));
            if  (vectors_2) {
              {
                NI64 j_7 = ((NI64)(k_17 * vWidth_0));
                if  (j_7 < ((NI64)(((NI64)(k_17 + IL64(1))) * vWidth_0))) {
                  while  (NIM_TRUE) {
                    {
                      v_4[j_7] = ((NF64)- v_4[j_7]);
                      j_7 = ((NI64)(j_7 + IL64(1)));}
                    if (!(j_7 < ((NI64)(((NI64)(k_17 + IL64(1))) * vWidth_0)))) break;}}
                ;
                XC2QXB4Qlx_14: ;}}
            ;}}
        ;
        k_17 = ((NI64)(k_17 + IL64(1)));}
      if (!(k_17 < n_15)) break;}}
  ;
  XC2QXB4Qlx_12: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl tallSvd_0_fac3w2uql(Grid_0_fac3w2uql* a_13, NB8 vectors_3, NB8 full_0, seq_0_Izimvvd1_ans73xenm* values_1, Grid_0_fac3w2uql* ut_1, Grid_0_fac3w2uql* vh_1){
  NI64 m_6 = (*a_13).rows_0;
  NI64 n_16 = (*a_13).cols_0;
  NI64 w_12 = (*a_13).w_0;
  seq_0_Izimvvd1_ans73xenm X60Qx_158 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_23 = X60Qx_158;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_158));
  Grid_0_fac3w2uql left_4 = (Grid_0_fac3w2uql){
    .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = (*a_13).w_0, .at_0 = X60Qtmp_23}
  ;
  Grid_0_fac3w2uql X60Qx_159 = copied_0_fac3w2uql((&(*a_13)));
  give_0_fac3w2uql((&left_4), (&X60Qx_159));
  seq_0_Izimvvd1_ans73xenm d_11 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  d_11 = floats_0_fac3w2uql(n_16);
  seq_0_Izimvvd1_ans73xenm e_7 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  e_7 = floats_0_fac3w2uql(n_16);
  NB8 first_3 = (((NI64)(IL64(5) * n_16)) <= ((NI64)(IL64(3) * m_6)));
  seq_0_Izimvvd1_ans73xenm X60Qx_160 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_161 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_162 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_24 = X60Qx_160;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_160));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_25 = X60Qx_161;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_161));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_26 = X60Qx_162;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_162));
  Mirrors_0_fac3w2uql outer_0 = (Mirrors_0_fac3w2uql){
    .v_0 = (Grid_0_fac3w2uql){
      .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_24}
    , .first_0 = IL64(0), .re_0 = X60Qtmp_25, .im_0 = X60Qtmp_26}
  ;
  Mirrors_0_fac3w2uql X60Qx_163 = newMirrors_0_fac3w2uql(IL64(0), m_6, IL64(0), w_12);
  give_1_fac3w2uql((&outer_0), (&X60Qx_163));
  if  (first_3) {
    {
      Mirrors_0_fac3w2uql X60Qx_164 = triangle_0_fac3w2uql((&left_4));
      give_1_fac3w2uql((&outer_0), (&X60Qx_164));
      Grid_0_fac3w2uql X60Qx_165 = firstRows_0_fac3w2uql((&left_4), n_16);
      give_0_fac3w2uql((&left_4), (&X60Qx_165));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_165));
      eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_164));}}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_166 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_167 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_168 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_27 = X60Qx_166;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_166));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_28 = X60Qx_167;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_167));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_29 = X60Qx_168;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_168));
  Mirrors_0_fac3w2uql right_1 = (Mirrors_0_fac3w2uql){
    .v_0 = (Grid_0_fac3w2uql){
      .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_27}
    , .first_0 = IL64(0), .re_0 = X60Qtmp_28, .im_0 = X60Qtmp_29}
  ;
  Mirrors_0_fac3w2uql X60Qx_169 = newMirrors_0_fac3w2uql(IL64(0), n_16, IL64(1), w_12);
  give_1_fac3w2uql((&right_1), (&X60Qx_169));
  seq_0_Izimvvd1_ans73xenm X60Qx_170 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_171 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_172 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_30 = X60Qx_170;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_170));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_31 = X60Qx_171;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_171));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_32 = X60Qx_172;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_172));
  Mirrors_0_fac3w2uql inner_1 = (Mirrors_0_fac3w2uql){
    .v_0 = (Grid_0_fac3w2uql){
      .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_30}
    , .first_0 = IL64(0), .re_0 = X60Qtmp_31, .im_0 = X60Qtmp_32}
  ;
  Mirrors_0_fac3w2uql X60Qx_173 = twoDiagonals_0_fac3w2uql((&left_4), (&d_11), (&e_7), (&right_1));
  give_1_fac3w2uql((&inner_1), (&X60Qx_173));
  Grid_0_fac3w2uql X60Qx_174 = newGrid_0_fac3w2uql(IL64(0), IL64(0), w_12);
  give_0_fac3w2uql(ut_1, (&X60Qx_174));
  Grid_0_fac3w2uql X60Qx_175 = newGrid_0_fac3w2uql(IL64(0), IL64(0), w_12);
  give_0_fac3w2uql(vh_1, (&X60Qx_175));
  if  (vectors_3) {
    {
      seq_0_Izimvvd1_ans73xenm X60Qx_176 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
      seq_0_Izimvvd1_ans73xenm X60Qtmp_33 = X60Qx_176;
      Grid_0_fac3w2uql u_5 = (Grid_0_fac3w2uql){
        .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_33}
      ;
      NI64 X60Qx_177;
      if  (full_0) {
        {
          X60Qx_177 = m_6;}}
      else {
        {
          X60Qx_177 = n_16;}}
      ;
      Grid_0_fac3w2uql X60Qx_178 = onesDown_0_fac3w2uql(m_6, X60Qx_177, w_12);
      give_0_fac3w2uql((&u_5), (&X60Qx_178));
      if  (first_3) {
        {
          seq_0_Izimvvd1_ans73xenm X60Qx_179 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
          seq_0_Izimvvd1_ans73xenm X60Qtmp_34 = X60Qx_179;
          Grid_0_fac3w2uql square_0 = (Grid_0_fac3w2uql){
            .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_34}
          ;
          Grid_0_fac3w2uql X60Qx_180 = onesDown_0_fac3w2uql(n_16, n_16, w_12);
          give_0_fac3w2uql((&square_0), (&X60Qx_180));
          reflectAll_0_fac3w2uql((&inner_1), (&square_0), NIM_TRUE);
          NI64 i_13 = IL64(0);
          if  (i_13 < n_16) {
            while  (NIM_TRUE) {
              {
                NI64 j_8 = IL64(0);
                if  (j_8 < ((NI64)(n_16 * w_12))) {
                  while  (NIM_TRUE) {
                    {
                      NF64* X60Qx_181 = getQ_8_Icpmxdm_ans73xenm((&square_0.at_0), ((NI64)(((NI64)(((NI64)(i_13 * n_16)) * w_12)) + j_8)));
                      putQ_8_I2kr6wk1_con0ljxz8((&u_5.at_0), ((NI64)(((NI64)(((NI64)(i_13 * u_5.cols_0)) * w_12)) + j_8)), (*X60Qx_181));
                      j_8 = ((NI64)(j_8 + IL64(1)));}
                    if (!(j_8 < ((NI64)(n_16 * w_12)))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                i_13 = ((NI64)(i_13 + IL64(1)));}
              if (!(i_13 < n_16)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          reflectAll_0_fac3w2uql((&outer_0), (&u_5), NIM_FALSE);
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_180));
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&square_0));}}
      else {
        {
          reflectAll_0_fac3w2uql((&inner_1), (&u_5), NIM_TRUE);}}
      ;
      Grid_0_fac3w2uql X60Qx_182 = turnedOver_0_fac3w2uql((&u_5), NIM_FALSE);
      give_0_fac3w2uql(ut_1, (&X60Qx_182));
      seq_0_Izimvvd1_ans73xenm X60Qx_183 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
      seq_0_Izimvvd1_ans73xenm X60Qtmp_35 = X60Qx_183;
      Grid_0_fac3w2uql q_9 = (Grid_0_fac3w2uql){
        .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_35}
      ;
      Grid_0_fac3w2uql X60Qx_184 = onesDown_0_fac3w2uql(n_16, n_16, w_12);
      give_0_fac3w2uql((&q_9), (&X60Qx_184));
      reflectAll_0_fac3w2uql((&right_1), (&q_9), NIM_TRUE);
      Grid_0_fac3w2uql X60Qx_185 = turnedOver_0_fac3w2uql((&q_9), NIM_TRUE);
      give_0_fac3w2uql(vh_1, (&X60Qx_185));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_185));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_184));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&q_9));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_182));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_178));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&u_5));}}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = walkSingularValues_0_fac3w2uql((&d_11), (&e_7), ut_1, vh_1, vectors_3);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_175));
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_174));
    eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_173));
    eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&inner_1));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_172);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_170);
    eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_169));
    eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&right_1));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_168);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_167);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_166);
    eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_163));
    eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&outer_0));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_162);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_161);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_160);
    eQdestroy_1_Ittbaxj1_ans73xenm(e_7);
    eQdestroy_1_Ittbaxj1_ans73xenm(d_11);
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_159));
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&left_4));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_158);
    exc_0_sysvq0asl = X60QexitExc_2;
    return X60QcanRaise_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a order_2 = inOrder_0_fac3w2uql(d_11, NIM_TRUE);
  seq_0_Izimvvd1_ans73xenm X60Qx_186 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
  eQdestroy_1_Ittbaxj1_ans73xenm((*values_1));
  (*values_1) = X60Qx_186;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_187 = toOpenArray_1_I0f1kd4_ans73xenm((&order_2));
  {
    NI64 X60Qii_15 = IL64(0);
    NI64 X60Qii_16 = len_6_I1j98r6_ans73xenm(X60Qx_187);
    if  (X60Qii_15 < X60Qii_16) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_17 = getQ_11_I07krrj1X60Qbody_0_fac3w2uql(X60Qx_187, X60Qii_15);
          {
            NF64* X60Qii_19 = getQ_8_Icpmxdm_ans73xenm((&d_11), (*X60Qii_17));
            add_0_Irfqsxp_con0ljxz8(values_1, (*X60Qii_19));}
          X60Qii_15 = ((NI64)(X60Qii_15 + IL64(1)));}
        X60Qii_16 = len_6_I1j98r6_ans73xenm(X60Qx_187);
        if (!(X60Qii_15 < X60Qii_16)) break;}}
    ;
    X60Qii_18: ;}
  XC2QXB4Qlx_5: ;
  if  (vectors_3) {
    {
      Grid_0_fac3w2uql X60Qx_189 = rowsInOrder_0_fac3w2uql((&(*ut_1)), order_2);
      give_0_fac3w2uql(ut_1, (&X60Qx_189));
      Grid_0_fac3w2uql X60Qx_190 = rowsInOrder_0_fac3w2uql((&(*vh_1)), order_2);
      give_0_fac3w2uql(vh_1, (&X60Qx_190));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_190));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_189));}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(order_2);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_175));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_174));
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_173));
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&inner_1));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_172);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_170);
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_169));
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&right_1));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_168);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_167);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_166);
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_163));
  eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql((&outer_0));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_162);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_161);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_160);
  eQdestroy_1_Ittbaxj1_ans73xenm(e_7);
  eQdestroy_1_Ittbaxj1_ans73xenm(d_11);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_159));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&left_4));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_158);
  exc_0_sysvq0asl = X60QexitExc_3;
  return IL64(0);}
ErrorCode_0_sysvq0asl svdOf_0_fac3w2uql(Grid_0_fac3w2uql* a_14, NB8 vectors_4, NB8 full_1, seq_0_Izimvvd1_ans73xenm* values_2, Grid_0_fac3w2uql* u_0, Grid_0_fac3w2uql* vh_2){
  seq_0_Izimvvd1_ans73xenm X60Qx_191;
  {
    {
      X60Qx_191 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_556: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qtmp_36 = X60Qx_191;
  {
    {
      (*(&X60Qx_191)).len_0 = IL64(0);
      (*(&X60Qx_191)).data_0 = NIM_NIL;
      returnLabelX60Qh_565: ;}}
  Grid_0_fac3w2uql ut_2 = (Grid_0_fac3w2uql){
    .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_36}
  ;
  Grid_0_fac3w2uql X60Qx_192;
  {
    NI64 wX60Qh_568 = (*a_14).w_0;
    {
      {
        {
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_577 = (&(*(&X60Qx_192)).at_0);
            {
              (*sX60Qh_577).len_0 = IL64(0);
              (*sX60Qh_577).data_0 = NIM_NIL;
              returnLabelX60Qh_578: ;}}
          returnLabelX60Qh_576: ;}}
      seq_0_Izimvvd1_ans73xenm X60QxX60Qh_570;
      {
        {
          X60QxX60Qh_570 = (seq_0_Izimvvd1_ans73xenm){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_584: ;}}
      seq_0_Izimvvd1_ans73xenm X60QtmpX60Qh_571 = X60QxX60Qh_570;
      X60Qx_192 = (Grid_0_fac3w2uql){
        .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = wX60Qh_568, .at_0 = X60QtmpX60Qh_571}
      ;
      seq_0_Izimvvd1_ans73xenm X60QxX60Qh_572;
      {
        NI64 nX60Qh_592 = ((NI64)(((NI64)(IL64(0) * IL64(0))) * wX60Qh_568));
        {
          {
            {
              (*(&X60QxX60Qh_572)).len_0 = IL64(0);
              (*(&X60QxX60Qh_572)).data_0 = NIM_NIL;
              returnLabelX60Qh_599: ;}}
          {
            {
              {
                {
                  (*(&X60QxX60Qh_572)).len_0 = IL64(0);
                  (*(&X60QxX60Qh_572)).data_0 = NIM_NIL;
                  returnLabelX60Qh_609: ;}}
              {
                {
                  if  ((!(IL64(0) <= nX60Qh_592))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
                    );}
                  ;
                  X60QxX60Qh_572 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(nX60Qh_592);
                  returnLabelX60Qh_612: ;}}
              goto XC2QXB4QceX60Qh_606;
              XC2QXB4QczX60Qh_603: ;
              if  ((!(IL64(0) < nX60Qh_592))) {
                goto XC2QXB4QceX60Qh_606;}
              ;
              XC2QXB4QctX60Qh_604: ;
              {
                NF64* X60QxX60Qh_605;
                {
                  {
                    if  ((!(IL64(0) < (*(&X60QxX60Qh_572)).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= IL64(0)))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    X60QxX60Qh_605 = getQ_8_IcpmxdmX60Qbody_0_fac3w2uql((&(*(&X60QxX60Qh_572))), IL64(0));
                    returnLabelX60Qh_616: ;}}
                zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_605)))), ((NI64)(nX60Qh_592 * sizeof(NF64))));}
              XC2QXB4QceX60Qh_606: ;
              returnLabelX60Qh_607: ;}}
          NF64* rX60Qh_594;
          {
            {
              NI64 X60QxX60Qh_620;
              {
                {
                  X60QxX60Qh_620 = (*(&X60QxX60Qh_572)).len_0;
                  returnLabelX60Qh_625: ;}}
              if  (X60QxX60Qh_620 == IL64(0)) {
                {
                  rX60Qh_594 = ((NF64*)((NI64)IL64(8)));}}
              else {
                {
                  NF64* X60QxX60Qh_621;
                  {
                    {
                      X60QxX60Qh_621 = (&(*(&(*(&X60QxX60Qh_572)))).data_0[IL64(0)]);
                      returnLabelX60Qh_629: ;}}
                  rX60Qh_594 = ((NF64*)(&(*X60QxX60Qh_621)));}}
              ;
              returnLabelX60Qh_622: ;}}
          NI64 kX60Qh_595 = IL64(0);
          if  (kX60Qh_595 < nX60Qh_592) {
            while  (NIM_TRUE) {
              {
                rX60Qh_594[kX60Qh_595] = 0.0;
                kX60Qh_595 = ((NI64)(kX60Qh_595 + IL64(1)));}
              if (!(kX60Qh_595 < nX60Qh_592)) break;}}
          ;
          XC2QXB4QlxX60Qh_596: ;
          returnLabelX60Qh_597: ;}}
      seq_0_Izimvvd1_ans73xenm* X60QlhsX60Qh_573 = (&X60Qx_192.at_0);
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_630 = (*X60QlhsX60Qh_573);
        {
          if  ((!(sX60Qh_630.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_631 = IL64(0);
              XC2QXB4QlxX60Qh_632: ;
              NB8 fencedX60Qh_633;
              {
                {
                  fencedX60Qh_633 = NIM_FALSE;
                  returnLabelX60Qh_636: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_630.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_633);}}
          ;
          returnLabelX60Qh_634: ;}}
      (*X60QlhsX60Qh_573) = X60QxX60Qh_572;
      returnLabelX60Qh_574: ;}}
  {
    {
      (*(&ut_2)).rows_0 = (*(&X60Qx_192)).rows_0;
      (*(&ut_2)).cols_0 = (*(&X60Qx_192)).cols_0;
      (*(&ut_2)).w_0 = (*(&X60Qx_192)).w_0;
      seq_0_Izimvvd1_ans73xenm* X60QlhsX60Qh_639 = (&(*(&ut_2)).at_0);
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_642 = (*X60QlhsX60Qh_639);
        {
          if  ((!(sX60Qh_642.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_643 = IL64(0);
              XC2QXB4QlxX60Qh_644: ;
              NB8 fencedX60Qh_645;
              {
                {
                  fencedX60Qh_645 = NIM_FALSE;
                  returnLabelX60Qh_648: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_642.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_645);}}
          ;
          returnLabelX60Qh_646: ;}}
      seq_0_Izimvvd1_ans73xenm X60QxcX60Qh_640 = eQdup_1_Imfj8kj_ans73xenm((*(&X60Qx_192)).at_0);
      (*X60QlhsX60Qh_639) = X60QxcX60Qh_640;
      returnLabelX60Qh_641: ;}}
  if  ((*a_14).cols_0 <= (*a_14).rows_0) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = tallSvd_0_fac3w2uql((&(*a_14)), vectors_4, full_1, values_2, (&ut_2), vh_2);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            eQdestroy_1_Ittbaxj1_ans73xenm((*(&X60Qx_192)).at_0);
            returnLabelX60Qh_650: ;}}
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&ut_2));
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_191);
        exc_0_sysvq0asl = X60QexitExc_4;
        return X60QcanRaise_0;}
      ;}}
  else {
    {
      seq_0_Izimvvd1_ans73xenm X60Qx_193 = newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(IL64(0));
      seq_0_Izimvvd1_ans73xenm X60Qtmp_37 = X60Qx_193;
      eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_193));
      Grid_0_fac3w2uql right_2 = (Grid_0_fac3w2uql){
        .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(1), .at_0 = X60Qtmp_37}
      ;
      Grid_0_fac3w2uql X60Qx_194 = newGrid_0_fac3w2uql(IL64(0), IL64(0), (*a_14).w_0);
      give_0_fac3w2uql((&right_2), (&X60Qx_194));
      Grid_0_fac3w2uql X60Qx_195 = turnedOver_0_fac3w2uql((&(*a_14)), NIM_TRUE);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = tallSvd_0_fac3w2uql((&X60Qx_195), vectors_4, full_1, values_2, (&right_2), (&ut_2));
      if  (X60QcanRaise_1) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_195));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_194));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&right_2));
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_193);
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_192));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&ut_2));
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_191);
        exc_0_sysvq0asl = X60QexitExc_5;
        return X60QcanRaise_1;}
      ;
      conjugate_0_fac3w2uql((&right_2));
      conjugate_0_fac3w2uql((&ut_2));
      give_0_fac3w2uql(vh_2, (&right_2));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_195));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_194));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&right_2));
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_193);}}
  ;
  if  (vectors_4) {
    {
      Grid_0_fac3w2uql X60Qx_196 = turnedOver_0_fac3w2uql((&ut_2), NIM_FALSE);
      give_0_fac3w2uql(u_0, (&X60Qx_196));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_196));}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_192));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&ut_2));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_191);
  exc_0_sysvq0asl = X60QexitExc_6;
  return IL64(0);}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_fac3w2uql(NI64 sizeX60Qb_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_22;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_22 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_686;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_4, sizeof(NF64), &X60QconstRefTempX60Qh_686);
        memSize_0 = X60QconstRefTempX60Qh_686;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_688;}
        ;
        XC2QXB4QczX60Qh_687: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_4))) {
          goto XC2QXB4QceX60Qh_689;}
        ;
        XC2QXB4QctX60Qh_688: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_689: ;
        returnLabelX60Qh_690: ;}}
    void* X60Qx_201 = alloc_1_sysvq0asl(memSize_0);
    result_22 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_4, .data_0 = ((NF64*)X60Qx_201)}
    ;
    if  ((!(result_22.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_202 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_22.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_22;}
static inline void putQ_8_I2kr6wk1X60Qbody_0_fac3w2uql(seq_0_Izimvvd1_ans73xenm* sX60Qb_19, NI64 iX60Qb_14, NF64 elemX60Qb_4){
  (*sX60Qb_19).data_0[iX60Qb_14] = elemX60Qb_4;}
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_fac3w2uql(seq_0_Izimvvd1_ans73xenm* sX60Qb_22, NI64 iX60Qb_15){
  NF64* result_27;
  result_27 = (&(*sX60Qb_22).data_0[iX60Qb_15]);
  return result_27;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_fac3w2uql(NI64 sizeX60Qb_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_32;
  if  (sizeX60Qb_6 == IL64(0)) {
    result_32 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_6, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_724;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_6, sizeof(NI64), &X60QconstRefTempX60Qh_724);
        memSize_1 = X60QconstRefTempX60Qh_724;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_726;}
        ;
        XC2QXB4QczX60Qh_725: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_6))) {
          goto XC2QXB4QceX60Qh_727;}
        ;
        XC2QXB4QctX60Qh_726: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_727: ;
        returnLabelX60Qh_728: ;}}
    void* X60Qx_209 = alloc_1_sysvq0asl(memSize_1);
    result_32 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_6, .data_0 = ((NI64*)X60Qx_209)}
    ;
    if  ((!(result_32.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_210 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_32.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_32;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_fac3w2uql(seq_0_Iotb7mc_alg6wab0a* sX60Qb_27, NI64 iX60Qb_17){
  NI64* result_33;
  result_33 = (&(*sX60Qb_27).data_0[iX60Qb_17]);
  return result_33;}
static inline NF64* getQ_11_In0lw1jX60Qbody_0_fac3w2uql(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_14, NI64 idxX60Qb_2){
  NF64* result_46;
  result_46 = (&xX60Qb_14.a_0[idxX60Qb_2]);
  return result_46;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_fac3w2uql(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_15, NI64 idxX60Qb_3){
  NI64* result_55;
  result_55 = (&xX60Qb_15.a_0[idxX60Qb_3]);
  return result_55;}
void eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0){
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_883 = (*dest_0).at_0;
    {
      if  ((!(sX60Qh_883.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_884 = IL64(0);
          XC2QXB4QlxX60Qh_885: ;
          NB8 fencedX60Qh_886;
          {
            {
              fencedX60Qh_886 = NIM_FALSE;
              returnLabelX60Qh_889: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_883.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_886);}}
      ;
      returnLabelX60Qh_887: ;}}}
void eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0){
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_890 = (&(*dest_0).at_0);
    {
      (*sX60Qh_890).len_0 = IL64(0);
      (*sX60Qh_890).data_0 = NIM_NIL;
      returnLabelX60Qh_891: ;}}}
void eQdestroyQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql(Mirrors_0_fac3w2uql* dest_0){
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_931 = (*dest_0).im_0;
    {
      if  ((!(sX60Qh_931.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_932 = IL64(0);
          XC2QXB4QlxX60Qh_933: ;
          NB8 fencedX60Qh_934;
          {
            {
              fencedX60Qh_934 = NIM_FALSE;
              returnLabelX60Qh_937: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_931.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_934);}}
      ;
      returnLabelX60Qh_935: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_938 = (*dest_0).re_0;
    {
      if  ((!(sX60Qh_938.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_939 = IL64(0);
          XC2QXB4QlxX60Qh_940: ;
          NB8 fencedX60Qh_941;
          {
            {
              fencedX60Qh_941 = NIM_FALSE;
              returnLabelX60Qh_944: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_938.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_941);}}
      ;
      returnLabelX60Qh_942: ;}}
  {
    Grid_0_fac3w2uql* destX60Qh_945 = (&(*dest_0).v_0);
    {
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_947 = (*destX60Qh_945).at_0;
        {
          if  ((!(sX60Qh_947.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_948 = IL64(0);
              XC2QXB4QlxX60Qh_949: ;
              NB8 fencedX60Qh_950;
              {
                {
                  fencedX60Qh_950 = NIM_FALSE;
                  returnLabelX60Qh_953: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_947.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_950);}}
          ;
          returnLabelX60Qh_951: ;}}
      returnLabelX60Qh_946: ;}}}
void eQwasmovedQ_SX4dirrorsX2e0X2efac3w2uql_0_fac3w2uql(Mirrors_0_fac3w2uql* dest_0){
  {
    Grid_0_fac3w2uql* destX60Qh_954 = (&(*dest_0).v_0);
    {
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_956 = (&(*destX60Qh_954).at_0);
        {
          (*sX60Qh_956).len_0 = IL64(0);
          (*sX60Qh_956).data_0 = NIM_NIL;
          returnLabelX60Qh_957: ;}}
      returnLabelX60Qh_955: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_958 = (&(*dest_0).re_0);
    {
      (*sX60Qh_958).len_0 = IL64(0);
      (*sX60Qh_958).data_0 = NIM_NIL;
      returnLabelX60Qh_959: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_960 = (&(*dest_0).im_0);
    {
      (*sX60Qh_960).len_0 = IL64(0);
      (*sX60Qh_960).data_0 = NIM_NIL;
      returnLabelX60Qh_961: ;}}}
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9){
  memset(dest_10, ((int)IL64(0)), ((size_t)size_9));}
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
static inline seq_0_Izimvvd1_ans73xenm unwritten_0_Iyuaeze1_cpuy20tdr1(NI64 n_27, NB8 zeros_3){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_103;
  {
    {
      (*(&result_103)).len_0 = IL64(0);
      (*(&result_103)).data_0 = NIM_NIL;
      returnLabelX60Qh_1269: ;}}
  {
    {
      if  ((!(IL64(0) <= n_27))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_27 == IL64(0)) {
            result_103 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = n_27, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1275;
            {
              {
                NI64 X60QconstRefTempX60Qh_1281;
                LENGC_OVF_ = __builtin_mul_overflow(n_27, sizeof(NF64), &X60QconstRefTempX60Qh_1281);
                memSizeX60Qh_1275 = X60QconstRefTempX60Qh_1281;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1283;}
                ;
                XC2QXB4QczX60Qh_1282: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_27))) {
                  goto XC2QXB4QceX60Qh_1284;}
                ;
                XC2QXB4QctX60Qh_1283: ;
                {
                  memSizeX60Qh_1275 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1284: ;
                returnLabelX60Qh_1285: ;}}
            void* X60QxX60Qh_1276 = alloc_1_sysvq0asl(memSizeX60Qh_1275);
            result_103 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = n_27, .data_0 = ((NF64*)X60QxX60Qh_1276)}
            ;
            if  ((!(result_103.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1277 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_103.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1275);}
            ;}
          ;
          returnLabelX60Qh_1278: ;}}
      returnLabelX60Qh_1272: ;}}
  if  ((!zeros_3)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_27))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NF64* X60Qx_752;
    {
      {
        if  ((!(IL64(0) < (*(&result_103)).len_0))) {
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
            X60Qx_752 = (&(*(&(*(&result_103)))).data_0[IL64(0)]);
            returnLabelX60Qh_1293: ;}}
        returnLabelX60Qh_1289: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_752)))), ((NI64)(n_27 * sizeof(NF64))));}
  XC2QXB4Qce_2: ;
  return result_103;}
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
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192){
  NF64 result_34;
  NF64 X60Qx_11;
  if  (y_192 <= x_239) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  (y_192 == y_192) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_11 = x_239;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_11 = y_192;}
  XC2QXB4Qce_2: ;
  result_34 = X60Qx_11;
  return result_34;}
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20){
  if  ((!(i_22 < (*s_78).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_22))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_78).data_0[i_22] = elem_20;
      returnLabelX60Qh_805: ;}}}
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
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
static inline NB8 seqFenceEnter_0_Itfcbe51_ans73xenm(void){
  NB8 result_87;
  result_87 = NIM_FALSE;
  return result_87;}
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
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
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
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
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
static inline NF64 min_5_sysvq0asl(NF64 x_232, NF64 y_185){
  NF64 result_23;
  NF64 X60Qx_5;
  if  (x_232 <= y_185) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  (y_185 == y_185) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_5 = x_232;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_5 = y_185;}
  XC2QXB4Qce_2: ;
  result_23 = X60Qx_5;
  return result_23;}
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
