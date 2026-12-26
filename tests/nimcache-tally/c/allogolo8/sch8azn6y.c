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
typedef struct Grid_0_fac3w2uql{
  NI64 rows_0;
  NI64 cols_0;
  NI64 w_0;
  seq_0_Izimvvd1_ans73xenm at_0;}
Grid_0_fac3w2uql;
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
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_sch8azn6y(NI64 sizeX60Qb_4);
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(NI64 sizeX60Qb_6);
extern void eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0);
extern Grid_0_fac3w2uql newGrid_0_fac3w2uql(NI64 rows_0, NI64 cols_0, NI64 w_0);
static inline NF64* rowOf_0_Iorj5i8_deceqey121(seq_0_Izimvvd1_ans73xenm s_43);
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline void swap_0_Ie8ilpo1_regd46mwj1(NI64* x_67, NI64* y_12);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20);
static inline seq_0_Izimvvd1_ans73xenm unwritten_0_Iyuaeze1_cpuy20tdr1(NI64 n_27, NB8 zeros_3);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern void eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I18379272799612419387_alg6wab0a;
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9);
LongString_0_sysvq0asl const strlit_0_I11374089888003184918_sch8azn6y = {
  .fullLen_0 = IL64(35), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "eig: the eigenvalues did not settle"}
;
Grid_0_fac3w2uql inComplex_0_sch8azn6y(Grid_0_fac3w2uql* a_0){
  Grid_0_fac3w2uql result_0;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_0));
  result_0 = newGrid_0_fac3w2uql((*a_0).rows_0, (*a_0).cols_0, IL64(2));
  if  ((*a_0).w_0 == IL64(2)) {
    {
      NF64* x_0 = rowOf_0_Iorj5i8_deceqey121((*a_0).at_0);
      NF64* y_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_0.at_0));
      NI64 k_0 = IL64(0);
      if  (k_0 < ((NI64)(((NI64)((*a_0).rows_0 * (*a_0).cols_0)) * IL64(2)))) {
        while  (NIM_TRUE) {
          {
            y_0[k_0] = x_0[k_0];
            k_0 = ((NI64)(k_0 + IL64(1)));}
          if (!(k_0 < ((NI64)(((NI64)((*a_0).rows_0 * (*a_0).cols_0)) * IL64(2))))) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  else {
    {
      NF64* x_1 = rowOf_0_Iorj5i8_deceqey121((*a_0).at_0);
      NF64* y_1 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_0.at_0));
      NI64 k_1 = IL64(0);
      if  (k_1 < ((NI64)((*a_0).rows_0 * (*a_0).cols_0))) {
        while  (NIM_TRUE) {
          {
            y_1[((NI64)(IL64(2) * k_1))] = x_1[k_1];
            k_1 = ((NI64)(k_1 + IL64(1)));}
          if (!(k_1 < ((NI64)((*a_0).rows_0 * (*a_0).cols_0)))) break;}}
      ;
      XC2QXB4Qlx_3: ;}}
  ;
  return result_0;}
void squareRoot_0_sch8azn6y(NF64 re_0, NF64 im_0, NF64* outRe_0, NF64* outIm_0){
  NF64 size_0 = __builtin_sqrt(((NF64)(((NF64)(re_0 * re_0)) + ((NF64)(im_0 * im_0)))));
  if  (size_0 == 0.0) {
    {
      (*outRe_0) = 0.0;
      (*outIm_0) = 0.0;}}
  else {
    {
      NF64 X60Qx_0 = abs_1_sysvq0asl(re_0);
      NF64 s_2 = __builtin_sqrt(((NF64)(((NF64)(size_0 + X60Qx_0)) * 0.5)));
      if  (0.0 <= re_0) {
        {
          (*outRe_0) = s_2;
          (*outIm_0) = ((NF64)(im_0 / ((NF64)(2.0 * s_2))));}}
      else {
        {
          NF64 X60Qx_1 = abs_1_sysvq0asl(im_0);
          (*outRe_0) = ((NF64)(X60Qx_1 / ((NF64)(2.0 * s_2))));
          NF64 X60Qx_2;
          if  (im_0 < 0.0) {
            {
              X60Qx_2 = ((NF64)- s_2);}}
          else {
            {
              X60Qx_2 = s_2;}}
          ;
          (*outIm_0) = X60Qx_2;}}
      ;}}
  ;}
NF64 lengthOf_0_sch8azn6y(NF64* g_0, NI64 start_0, NI64 step_0, NI64 count_0){
  NF64 result_1;
  NF64 top_0 = 0.0;
  NI64 i_0 = IL64(0);
  if  (i_0 < count_0) {
    while  (NIM_TRUE) {
      {
        NI64 at_1 = ((NI64)(IL64(2) * ((NI64)(start_0 + ((NI64)(i_0 * step_0))))));
        NF64 X60Qx_3 = abs_1_sysvq0asl(g_0[at_1]);
        NF64 X60Qx_4 = abs_1_sysvq0asl(g_0[((NI64)(at_1 + IL64(1)))]);
        NF64 X60Qx_5 = max_5_sysvq0asl(X60Qx_3, X60Qx_4);
        top_0 = max_5_sysvq0asl(top_0, X60Qx_5);
        i_0 = ((NI64)(i_0 + IL64(1)));}
      if (!(i_0 < count_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  result_1 = 0.0;
  if  (0.0 < top_0) {
    {
      i_0 = IL64(0);
      if  (i_0 < count_0) {
        while  (NIM_TRUE) {
          {
            NI64 at_2 = ((NI64)(IL64(2) * ((NI64)(start_0 + ((NI64)(i_0 * step_0))))));
            NF64 p_0 = ((NF64)(g_0[at_2] / top_0));
            NF64 r_0 = ((NF64)(g_0[((NI64)(at_2 + IL64(1)))] / top_0));
            result_1 = ((NF64)(((NF64)(result_1 + ((NF64)(p_0 * p_0)))) + ((NF64)(r_0 * r_0))));
            i_0 = ((NI64)(i_0 + IL64(1)));}
          if (!(i_0 < count_0)) break;}}
      ;
      XC2QXB4Qlx_3: ;
      NF64 X60Qx_6 = __builtin_sqrt(result_1);
      result_1 = ((NF64)(top_0 * X60Qx_6));}}
  ;
  return result_1;}
void balance_0_sch8azn6y(Grid_0_fac3w2uql* a_1, seq_0_Iotb7mc_alg6wab0a* order_0, seq_0_Izimvvd1_ans73xenm* by_0){
  NI64 n_0 = (*a_1).rows_0;
  NF64* g_2 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*a_1).at_0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_7 = newSeqUninit_0_I7whkjh1X60Qbody_0_sch8azn6y(IL64(0));
  eQdestroy_1_Iez2nr5_alg6wab0a((*order_0));
  (*order_0) = X60Qx_7;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_7));
  seq_0_Izimvvd1_ans73xenm X60Qx_8 = newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(IL64(0));
  eQdestroy_1_Ittbaxj1_ans73xenm((*by_0));
  (*by_0) = X60Qx_8;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_8));
  NI64 i_1 = IL64(0);
  if  (i_1 < n_0) {
    while  (NIM_TRUE) {
      {
        add_0_I8fahwb_ask5c81m5(order_0, i_1);
        add_0_Irfqsxp_con0ljxz8(by_0, 1.0);
        i_1 = ((NI64)(i_1 + IL64(1)));}
      if (!(i_1 < n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 low_0 = IL64(0);
  NI64 high_0 = ((NI64)(n_0 - IL64(1)));
  NI64 corner_0 = IL64(0);
  while  (NIM_TRUE) {
    if  ((!(corner_0 < IL64(2)))) {
      goto XC2QXB4Qcl_7;}
    ;
    XC2QXB4Qcz_8: ;
    if  ((!(low_0 < high_0))) {
      goto XC2QXB4Qcl_7;}
    ;
    XC2QXB4Qct_5: ;
    {
      NI64 found_0 = IL64(-1);
      i_1 = high_0;
      while  (NIM_TRUE) {
        if  ((!(low_0 <= i_1))) {
          goto XC2QXB4Qcl_13;}
        ;
        XC2QXB4Qcz_14: ;
        if  ((!(found_0 < IL64(0)))) {
          goto XC2QXB4Qcl_13;}
        ;
        XC2QXB4Qct_11: ;
        {
          NB8 alone_0 = NIM_TRUE;
          NI64 j_0 = low_0;
          while  (NIM_TRUE) {
            if  ((!(j_0 <= high_0))) {
              goto XC2QXB4Qcl_19;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!alone_0)) {
              goto XC2QXB4Qcl_19;}
            ;
            XC2QXB4Qct_17: ;
            {
              NI64 X60Qx_9;
              if  (corner_0 == IL64(0)) {
                {
                  X60Qx_9 = ((NI64)(IL64(2) * ((NI64)(((NI64)(i_1 * n_0)) + j_0))));}}
              else {
                {
                  X60Qx_9 = ((NI64)(IL64(2) * ((NI64)(((NI64)(j_0 * n_0)) + i_1))));}}
              ;
              NI64 at_3 = X60Qx_9;
              if  (j_0 == i_1) {
                goto XC2QXB4Qce_22;}
              ;
              XC2QXB4Qcz_23: ;
              if  ((!(g_2[at_3] == 0.0))) {
                goto XC2QXB4Qct_21;}
              ;
              XC2QXB4Qcz_24: ;
              if  (g_2[((NI64)(at_3 + IL64(1)))] == 0.0) {
                goto XC2QXB4Qce_22;}
              ;
              XC2QXB4Qct_21: ;
              {
                alone_0 = NIM_FALSE;}
              XC2QXB4Qce_22: ;
              j_0 = ((NI64)(j_0 + IL64(1)));}
            goto XC2QXB4Qce_18;
            XC2QXB4Qcl_19: ;
            {
              goto XC2QXB4Qlx_15;}
            XC2QXB4Qce_18: ;}
          XC2QXB4Qlx_15: ;
          if  (alone_0) {
            {
              found_0 = i_1;}}
          ;
          i_1 = ((NI64)(i_1 - IL64(1)));}
        goto XC2QXB4Qce_12;
        XC2QXB4Qcl_13: ;
        {
          goto XC2QXB4Qlx_9;}
        XC2QXB4Qce_12: ;}
      XC2QXB4Qlx_9: ;
      if  (found_0 < IL64(0)) {
        {
          corner_0 = ((NI64)(corner_0 + IL64(1)));}}
      else {
        {
          NI64 X60Qx_10;
          if  (corner_0 == IL64(0)) {
            {
              X60Qx_10 = high_0;}}
          else {
            {
              X60Qx_10 = low_0;}}
          ;
          NI64 to_0 = X60Qx_10;
          if  ((!(found_0 == to_0))) {
            {
              NI64* X60Qx_11 = getQ_8_Ii9b88k_ans73xenm((&(*order_0)), found_0);
              NI64* X60Qx_12 = getQ_8_Ii9b88k_ans73xenm((&(*order_0)), to_0);
              swap_0_Ie8ilpo1_regd46mwj1(X60Qx_11, X60Qx_12);
              NI64 k_2 = IL64(0);
              if  (k_2 < ((NI64)(IL64(2) * n_0))) {
                while  (NIM_TRUE) {
                  {
                    NF64 x_3 = g_2[((NI64)(((NI64)(((NI64)(IL64(2) * found_0)) * n_0)) + k_2))];
                    g_2[((NI64)(((NI64)(((NI64)(IL64(2) * found_0)) * n_0)) + k_2))] = g_2[((NI64)(((NI64)(((NI64)(IL64(2) * to_0)) * n_0)) + k_2))];
                    g_2[((NI64)(((NI64)(((NI64)(IL64(2) * to_0)) * n_0)) + k_2))] = x_3;
                    k_2 = ((NI64)(k_2 + IL64(1)));}
                  if (!(k_2 < ((NI64)(IL64(2) * n_0)))) break;}}
              ;
              XC2QXB4Qlx_25: ;
              k_2 = IL64(0);
              if  (k_2 < n_0) {
                while  (NIM_TRUE) {
                  {
                    NI64 part_0 = IL64(0);
                    if  (part_0 < IL64(2)) {
                      while  (NIM_TRUE) {
                        {
                          NF64 x_4 = g_2[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(k_2 * n_0)) + found_0)))) + part_0))];
                          g_2[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(k_2 * n_0)) + found_0)))) + part_0))] = g_2[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(k_2 * n_0)) + to_0)))) + part_0))];
                          g_2[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(k_2 * n_0)) + to_0)))) + part_0))] = x_4;
                          part_0 = ((NI64)(part_0 + IL64(1)));}
                        if (!(part_0 < IL64(2))) break;}}
                    ;
                    XC2QXB4Qlx_29: ;
                    k_2 = ((NI64)(k_2 + IL64(1)));}
                  if (!(k_2 < n_0)) break;}}
              ;
              XC2QXB4Qlx_27: ;}}
          ;
          if  (corner_0 == IL64(0)) {
            {
              high_0 = ((NI64)(high_0 - IL64(1)));}}
          else {
            {
              low_0 = ((NI64)(low_0 + IL64(1)));}}
          ;}}
      ;}
    goto XC2QXB4Qce_6;
    XC2QXB4Qcl_7: ;
    {
      goto XC2QXB4Qlx_3;}
    XC2QXB4Qce_6: ;}
  XC2QXB4Qlx_3: ;
  NB8 moved_0 = (low_0 < high_0);
  if  (moved_0) {
    while  (NIM_TRUE) {
      {
        moved_0 = NIM_FALSE;
        i_1 = low_0;
        if  (i_1 <= high_0) {
          while  (NIM_TRUE) {
            {
              NF64 column_0 = lengthOf_0_sch8azn6y(g_2, ((NI64)(((NI64)(low_0 * n_0)) + i_1)), n_0, ((NI64)(((NI64)(high_0 - low_0)) + IL64(1))));
              NF64 row_0 = lengthOf_0_sch8azn6y(g_2, ((NI64)(((NI64)(i_1 * n_0)) + low_0)), IL64(1), ((NI64)(((NI64)(high_0 - low_0)) + IL64(1))));
              NF64 before_0 = ((NF64)(column_0 + row_0));
              NF64 f_0 = 1.0;
              if  ((!(0.0 < column_0))) {
                goto XC2QXB4Qce_36;}
              ;
              XC2QXB4Qcz_37: ;
              if  ((!(0.0 < row_0))) {
                goto XC2QXB4Qce_36;}
              ;
              XC2QXB4Qct_35: ;
              {
                while  (NIM_TRUE) {
                  if  ((!(column_0 < ((NF64)(row_0 * 0.5))))) {
                    {
                      goto X60QL_14;}}
                  ;
                  {
                    NF64* X60Qx_15 = getQ_8_Icpmxdm_ans73xenm((&(*by_0)), i_1);
                    if  (((NF64)((*X60Qx_15) * f_0)) < 2.582249878086909e+120) {
                      {
                        goto X60QL_13;}}
                    ;}
                  X60QL_14: ;
                  goto XC2QXB4Qlx_38;
                  X60QL_13: ;
                  column_0 = ((NF64)(column_0 * 2.0));
                  row_0 = ((NF64)(row_0 * 0.5));
                  f_0 = ((NF64)(f_0 * 2.0));}
                XC2QXB4Qlx_38: ;
                while  (NIM_TRUE) {
                  if  ((!(row_0 <= ((NF64)(column_0 * 0.5))))) {
                    {
                      goto X60QL_17;}}
                  ;
                  {
                    NF64* X60Qx_18 = getQ_8_Icpmxdm_ans73xenm((&(*by_0)), i_1);
                    if  (((NF64)3.8725919148493174e-121) < ((NF64)((*X60Qx_18) * f_0))) {
                      {
                        goto X60QL_16;}}
                    ;}
                  X60QL_17: ;
                  goto XC2QXB4Qlx_40;
                  X60QL_16: ;
                  column_0 = ((NF64)(column_0 * 0.5));
                  row_0 = ((NF64)(row_0 * 2.0));
                  f_0 = ((NF64)(f_0 * 0.5));}
                XC2QXB4Qlx_40: ;}
              XC2QXB4Qce_36: ;
              if  (f_0 == 1.0) {
                goto XC2QXB4Qce_43;}
              ;
              XC2QXB4Qcz_44: ;
              if  ((!(((NF64)(column_0 + row_0)) < ((NF64)(0.95 * before_0))))) {
                goto XC2QXB4Qce_43;}
              ;
              XC2QXB4Qct_42: ;
              {
                moved_0 = NIM_TRUE;
                NF64* X60Qx_19 = getQ_8_Icpmxdm_ans73xenm((&(*by_0)), i_1);
                putQ_8_I2kr6wk1_con0ljxz8(by_0, i_1, ((NF64)((*X60Qx_19) * f_0)));
                NI64 k_3 = IL64(0);
                if  (k_3 < n_0) {
                  while  (NIM_TRUE) {
                    {
                      if  ((!(k_3 == i_1))) {
                        {
                          g_2[((NI64)(IL64(2) * ((NI64)(((NI64)(k_3 * n_0)) + i_1))))] = ((NF64)(g_2[((NI64)(IL64(2) * ((NI64)(((NI64)(k_3 * n_0)) + i_1))))] * f_0));
                          g_2[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(k_3 * n_0)) + i_1)))) + IL64(1)))] = ((NF64)(g_2[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(k_3 * n_0)) + i_1)))) + IL64(1)))] * f_0));
                          g_2[((NI64)(IL64(2) * ((NI64)(((NI64)(i_1 * n_0)) + k_3))))] = ((NF64)(g_2[((NI64)(IL64(2) * ((NI64)(((NI64)(i_1 * n_0)) + k_3))))] / f_0));
                          g_2[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_1 * n_0)) + k_3)))) + IL64(1)))] = ((NF64)(g_2[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_1 * n_0)) + k_3)))) + IL64(1)))] / f_0));}}
                      ;
                      k_3 = ((NI64)(k_3 + IL64(1)));}
                    if (!(k_3 < n_0)) break;}}
                ;
                XC2QXB4Qlx_45: ;}
              XC2QXB4Qce_43: ;
              i_1 = ((NI64)(i_1 + IL64(1)));}
            if (!(i_1 <= high_0)) break;}}
        ;
        XC2QXB4Qlx_33: ;}
      if (!(moved_0)) break;}}
  ;
  XC2QXB4Qlx_31: ;
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_8);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);}
void almostTriangle_0_sch8azn6y(Grid_0_fac3w2uql* a_2, Grid_0_fac3w2uql* q_0, NB8 vectors_0){
  NI64 n_1 = (*a_2).rows_0;
  NF64* g_3 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*a_2).at_0));
  NF64* z_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*q_0).at_0));
  seq_0_Izimvvd1_ans73xenm vs_0 = newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(IL64(0));
  vs_0 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)(((NI64)(IL64(2) * n_1)) + IL64(2))), NIM_FALSE);
  seq_0_Izimvvd1_ans73xenm ws_0 = newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(IL64(0));
  ws_0 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)(((NI64)(IL64(2) * n_1)) + IL64(2))), NIM_FALSE);
  NF64* v_1 = rowToWrite_0_I89wz3t_cpuy20tdr1((&vs_0));
  NF64* w_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&ws_0));
  NI64 k_4 = IL64(0);
  if  (k_4 < ((NI64)(n_1 - IL64(2)))) {
    while  (NIM_TRUE) {
      {
        NF64 alphaRe_0 = g_3[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(k_4 + IL64(1))) * n_1)) + k_4))))];
        NF64 alphaIm_0 = g_3[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(k_4 + IL64(1))) * n_1)) + k_4)))) + IL64(1)))];
        NF64 rest_0 = 0.0;
        NI64 i_5 = ((NI64)(k_4 + IL64(2)));
        if  (i_5 < n_1) {
          while  (NIM_TRUE) {
            {
              NF64 p_1 = g_3[((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + k_4))))];
              NF64 r_1 = g_3[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + k_4)))) + IL64(1)))];
              rest_0 = ((NF64)(((NF64)(rest_0 + ((NF64)(p_1 * p_1)))) + ((NF64)(r_1 * r_1))));
              i_5 = ((NI64)(i_5 + IL64(1)));}
            if (!(i_5 < n_1)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        if  ((!(rest_0 == 0.0))) {
          goto XC2QXB4Qct_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  (alphaIm_0 == 0.0) {
          goto XC2QXB4Qce_6;}
        ;
        XC2QXB4Qct_5: ;
        {
          NF64 size_3 = __builtin_sqrt(((NF64)(((NF64)(((NF64)(alphaRe_0 * alphaRe_0)) + ((NF64)(alphaIm_0 * alphaIm_0)))) + rest_0)));
          NF64 X60Qx_20;
          if  (0.0 <= alphaRe_0) {
            {
              X60Qx_20 = ((NF64)- size_3);}}
          else {
            {
              X60Qx_20 = size_3;}}
          ;
          NF64 beta_0 = X60Qx_20;
          NF64 tauRe_0 = ((NF64)(((NF64)(beta_0 - alphaRe_0)) / beta_0));
          NF64 tauIm_0 = ((NF64)(((NF64)- alphaIm_0) / beta_0));
          NF64 dRe_0 = ((NF64)(alphaRe_0 - beta_0));
          NF64 den_0 = ((NF64)(((NF64)(dRe_0 * dRe_0)) + ((NF64)(alphaIm_0 * alphaIm_0))));
          NF64 sRe_0 = ((NF64)(dRe_0 / den_0));
          NF64 sIm_0 = ((NF64)(((NF64)- alphaIm_0) / den_0));
          v_1[((NI64)(IL64(2) * ((NI64)(k_4 + IL64(1)))))] = 1.0;
          v_1[((NI64)(((NI64)(IL64(2) * ((NI64)(k_4 + IL64(1))))) + IL64(1)))] = 0.0;
          i_5 = ((NI64)(k_4 + IL64(2)));
          if  (i_5 < n_1) {
            while  (NIM_TRUE) {
              {
                NF64 p_2 = g_3[((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + k_4))))];
                NF64 r_2 = g_3[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + k_4)))) + IL64(1)))];
                v_1[((NI64)(IL64(2) * i_5))] = ((NF64)(((NF64)(p_2 * sRe_0)) - ((NF64)(r_2 * sIm_0))));
                v_1[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))] = ((NF64)(((NF64)(p_2 * sIm_0)) + ((NF64)(r_2 * sRe_0))));
                g_3[((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + k_4))))] = 0.0;
                g_3[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + k_4)))) + IL64(1)))] = 0.0;
                i_5 = ((NI64)(i_5 + IL64(1)));}
              if (!(i_5 < n_1)) break;}}
          ;
          XC2QXB4Qlx_8: ;
          g_3[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(k_4 + IL64(1))) * n_1)) + k_4))))] = beta_0;
          g_3[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(k_4 + IL64(1))) * n_1)) + k_4)))) + IL64(1)))] = 0.0;
          NI64 pass_0 = IL64(0);
          NI64 X60Qx_21;
          if  (vectors_0) {
            {
              X60Qx_21 = IL64(2);}}
          else {
            {
              X60Qx_21 = IL64(1);}}
          ;
          if  (pass_0 < X60Qx_21) {
            while  (NIM_TRUE) {
              {
                NF64* X60Qx_22;
                if  (pass_0 == IL64(0)) {
                  {
                    X60Qx_22 = g_3;}}
                else {
                  {
                    X60Qx_22 = z_0;}}
                ;
                NF64* t_0 = X60Qx_22;
                NI64 row_1 = IL64(0);
                if  (row_1 < n_1) {
                  while  (NIM_TRUE) {
                    {
                      NF64 sumRe_0 = 0.0;
                      NF64 sumIm_0 = 0.0;
                      NI64 j_1 = ((NI64)(k_4 + IL64(1)));
                      if  (j_1 < n_1) {
                        while  (NIM_TRUE) {
                          {
                            NF64 p_3 = t_0[((NI64)(IL64(2) * ((NI64)(((NI64)(row_1 * n_1)) + j_1))))];
                            NF64 r_3 = t_0[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(row_1 * n_1)) + j_1)))) + IL64(1)))];
                            sumRe_0 = ((NF64)(sumRe_0 + ((NF64)(((NF64)(p_3 * v_1[((NI64)(IL64(2) * j_1))])) - ((NF64)(r_3 * v_1[((NI64)(((NI64)(IL64(2) * j_1)) + IL64(1)))]))))));
                            sumIm_0 = ((NF64)(sumIm_0 + ((NF64)(((NF64)(p_3 * v_1[((NI64)(((NI64)(IL64(2) * j_1)) + IL64(1)))])) + ((NF64)(r_3 * v_1[((NI64)(IL64(2) * j_1))]))))));
                            j_1 = ((NI64)(j_1 + IL64(1)));}
                          if (!(j_1 < n_1)) break;}}
                      ;
                      XC2QXB4Qlx_14: ;
                      NF64 mRe_0 = ((NF64)(((NF64)(sumRe_0 * tauRe_0)) - ((NF64)(sumIm_0 * tauIm_0))));
                      NF64 mIm_0 = ((NF64)(((NF64)(sumRe_0 * tauIm_0)) + ((NF64)(sumIm_0 * tauRe_0))));
                      j_1 = ((NI64)(k_4 + IL64(1)));
                      if  (j_1 < n_1) {
                        while  (NIM_TRUE) {
                          {
                            t_0[((NI64)(IL64(2) * ((NI64)(((NI64)(row_1 * n_1)) + j_1))))] = ((NF64)(t_0[((NI64)(IL64(2) * ((NI64)(((NI64)(row_1 * n_1)) + j_1))))] - ((NF64)(((NF64)(mRe_0 * v_1[((NI64)(IL64(2) * j_1))])) + ((NF64)(mIm_0 * v_1[((NI64)(((NI64)(IL64(2) * j_1)) + IL64(1)))]))))));
                            t_0[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(row_1 * n_1)) + j_1)))) + IL64(1)))] = ((NF64)(t_0[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(row_1 * n_1)) + j_1)))) + IL64(1)))] - ((NF64)(((NF64)(mIm_0 * v_1[((NI64)(IL64(2) * j_1))])) - ((NF64)(mRe_0 * v_1[((NI64)(((NI64)(IL64(2) * j_1)) + IL64(1)))]))))));
                            j_1 = ((NI64)(j_1 + IL64(1)));}
                          if (!(j_1 < n_1)) break;}}
                      ;
                      XC2QXB4Qlx_16: ;
                      row_1 = ((NI64)(row_1 + IL64(1)));}
                    if (!(row_1 < n_1)) break;}}
                ;
                XC2QXB4Qlx_12: ;
                pass_0 = ((NI64)(pass_0 + IL64(1)));}
              if  (vectors_0) {
                {
                  X60Qx_21 = IL64(2);}}
              else {
                {
                  X60Qx_21 = IL64(1);}}
              ;
              if (!(pass_0 < X60Qx_21)) break;}}
          ;
          XC2QXB4Qlx_10: ;
          NI64 j_2 = ((NI64)(k_4 + IL64(1)));
          if  (j_2 < n_1) {
            while  (NIM_TRUE) {
              {
                w_0[((NI64)(IL64(2) * j_2))] = 0.0;
                w_0[((NI64)(((NI64)(IL64(2) * j_2)) + IL64(1)))] = 0.0;
                j_2 = ((NI64)(j_2 + IL64(1)));}
              if (!(j_2 < n_1)) break;}}
          ;
          XC2QXB4Qlx_18: ;
          i_5 = ((NI64)(k_4 + IL64(1)));
          if  (i_5 < n_1) {
            while  (NIM_TRUE) {
              {
                NF64 vr_0 = v_1[((NI64)(IL64(2) * i_5))];
                NF64 vi_0 = v_1[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))];
                j_2 = ((NI64)(k_4 + IL64(1)));
                if  (j_2 < n_1) {
                  while  (NIM_TRUE) {
                    {
                      NF64 p_4 = g_3[((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + j_2))))];
                      NF64 r_4 = g_3[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + j_2)))) + IL64(1)))];
                      w_0[((NI64)(IL64(2) * j_2))] = ((NF64)(w_0[((NI64)(IL64(2) * j_2))] + ((NF64)(((NF64)(vr_0 * p_4)) + ((NF64)(vi_0 * r_4))))));
                      w_0[((NI64)(((NI64)(IL64(2) * j_2)) + IL64(1)))] = ((NF64)(w_0[((NI64)(((NI64)(IL64(2) * j_2)) + IL64(1)))] + ((NF64)(((NF64)(vr_0 * r_4)) - ((NF64)(vi_0 * p_4))))));
                      j_2 = ((NI64)(j_2 + IL64(1)));}
                    if (!(j_2 < n_1)) break;}}
                ;
                XC2QXB4Qlx_22: ;
                i_5 = ((NI64)(i_5 + IL64(1)));}
              if (!(i_5 < n_1)) break;}}
          ;
          XC2QXB4Qlx_20: ;
          i_5 = ((NI64)(k_4 + IL64(1)));
          if  (i_5 < n_1) {
            while  (NIM_TRUE) {
              {
                NF64 mRe_1 = ((NF64)(((NF64)(v_1[((NI64)(IL64(2) * i_5))] * tauRe_0)) + ((NF64)(v_1[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))] * tauIm_0))));
                NF64 mIm_1 = ((NF64)(((NF64)(v_1[((NI64)(((NI64)(IL64(2) * i_5)) + IL64(1)))] * tauRe_0)) - ((NF64)(v_1[((NI64)(IL64(2) * i_5))] * tauIm_0))));
                j_2 = ((NI64)(k_4 + IL64(1)));
                if  (j_2 < n_1) {
                  while  (NIM_TRUE) {
                    {
                      g_3[((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + j_2))))] = ((NF64)(g_3[((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + j_2))))] - ((NF64)(((NF64)(mRe_1 * w_0[((NI64)(IL64(2) * j_2))])) - ((NF64)(mIm_1 * w_0[((NI64)(((NI64)(IL64(2) * j_2)) + IL64(1)))]))))));
                      g_3[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + j_2)))) + IL64(1)))] = ((NF64)(g_3[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_5 * n_1)) + j_2)))) + IL64(1)))] - ((NF64)(((NF64)(mRe_1 * w_0[((NI64)(((NI64)(IL64(2) * j_2)) + IL64(1)))])) + ((NF64)(mIm_1 * w_0[((NI64)(IL64(2) * j_2))]))))));
                      j_2 = ((NI64)(j_2 + IL64(1)));}
                    if (!(j_2 < n_1)) break;}}
                ;
                XC2QXB4Qlx_26: ;
                i_5 = ((NI64)(i_5 + IL64(1)));}
              if (!(i_5 < n_1)) break;}}
          ;
          XC2QXB4Qlx_24: ;}
        XC2QXB4Qce_6: ;
        k_4 = ((NI64)(k_4 + IL64(1)));}
      if (!(k_4 < ((NI64)(n_1 - IL64(2))))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ittbaxj1_ans73xenm(ws_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(vs_0);}
static inline NF64 size1_0_sch8azn6y(NF64* g_1, NI64 at_0){
  NF64 result_2;
  NF64 X60Qx_23 = abs_1_sysvq0asl(g_1[at_0]);
  NF64 X60Qx_24 = abs_1_sysvq0asl(g_1[((NI64)(at_0 + IL64(1)))]);
  result_2 = ((NF64)(X60Qx_23 + X60Qx_24));
  return result_2;}
seq_0_Izimvvd1_ans73xenm pieces_0_sch8azn6y(Grid_0_fac3w2uql* a_3){
  seq_0_Izimvvd1_ans73xenm result_3;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&result_3));
  NI64 n_3 = (*a_3).rows_0;
  NF64* g_4 = rowOf_0_Iorj5i8_deceqey121((*a_3).at_0);
  result_3 = newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(IL64(0));
  NI64 first_0 = IL64(0);
  if  (first_0 < n_3) {
    while  (NIM_TRUE) {
      {
        NI64 last_0 = first_0;
        while  (NIM_TRUE) {
          if  ((!(last_0 < ((NI64)(n_3 - IL64(1)))))) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qcz_8: ;
          if  ((!(g_4[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(last_0 + IL64(1))) * n_3)) + last_0))))] == 0.0))) {
            goto XC2QXB4Qct_5;}
          ;
          XC2QXB4Qcz_9: ;
          if  (g_4[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(last_0 + IL64(1))) * n_3)) + last_0)))) + IL64(1)))] == 0.0) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qct_5: ;
          {
            last_0 = ((NI64)(last_0 + IL64(1)));}
          goto XC2QXB4Qce_6;
          XC2QXB4Qcl_7: ;
          {
            goto XC2QXB4Qlx_3;}
          XC2QXB4Qce_6: ;}
        XC2QXB4Qlx_3: ;
        NF64 sum_0 = 0.0;
        NI64 i_6 = first_0;
        if  (i_6 <= last_0) {
          while  (NIM_TRUE) {
            {
              NI64 j_3 = first_0;
              if  (j_3 <= last_0) {
                while  (NIM_TRUE) {
                  {
                    NI64 at_4 = ((NI64)(IL64(2) * ((NI64)(((NI64)(i_6 * n_3)) + j_3))));
                    sum_0 = ((NF64)(((NF64)(sum_0 + ((NF64)(g_4[at_4] * g_4[at_4])))) + ((NF64)(g_4[((NI64)(at_4 + IL64(1)))] * g_4[((NI64)(at_4 + IL64(1)))]))));
                    j_3 = ((NI64)(j_3 + IL64(1)));}
                  if (!(j_3 <= last_0)) break;}}
              ;
              XC2QXB4Qlx_12: ;
              i_6 = ((NI64)(i_6 + IL64(1)));}
            if (!(i_6 <= last_0)) break;}}
        ;
        XC2QXB4Qlx_10: ;
        i_6 = first_0;
        if  (i_6 <= last_0) {
          while  (NIM_TRUE) {
            {
              NF64 X60Qx_25 = __builtin_sqrt(sum_0);
              add_0_Irfqsxp_con0ljxz8((&result_3), X60Qx_25);
              i_6 = ((NI64)(i_6 + IL64(1)));}
            if (!(i_6 <= last_0)) break;}}
        ;
        XC2QXB4Qlx_14: ;
        first_0 = ((NI64)(last_0 + IL64(1)));}
      if (!(first_0 < n_3)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_3;}
ErrorCode_0_sysvq0asl walkToTriangle_0_sch8azn6y(Grid_0_fac3w2uql* a_4, Grid_0_fac3w2uql* q_1, seq_0_Izimvvd1_ans73xenm sizes_0, NB8 vectors_1){
  NI64 n_4 = (*a_4).rows_0;
  NF64* g_5 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*a_4).at_0));
  NF64* z_1 = rowToWrite_0_I89wz3t_cpuy20tdr1((&(*q_1).at_0));
  seq_0_Izimvvd1_ans73xenm turns_0 = newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(IL64(0));
  turns_0 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)(((NI64)(IL64(4) * n_4)) + IL64(4))), NIM_FALSE);
  NF64* t_1 = rowToWrite_0_I89wz3t_cpuy20tdr1((&turns_0));
  NI64 last_1 = ((NI64)(n_4 - IL64(1)));
  NI64 sweeps_0 = IL64(0);
  if  (IL64(0) <= last_1) {
    while  (NIM_TRUE) {
      {
        NI64 first_1 = last_1;
        if  (IL64(0) < first_1) {
          while  (NIM_TRUE) {
            {
              NF64 X60Qx_26 = size1_0_sch8azn6y(g_5, ((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(((NI64)(first_1 - IL64(1))) * n_4)) + first_1)) - IL64(1))))));
              NF64 X60Qx_27 = size1_0_sch8azn6y(g_5, ((NI64)(IL64(2) * ((NI64)(((NI64)(first_1 * n_4)) + first_1)))));
              NF64 near_0 = ((NF64)(X60Qx_26 + X60Qx_27));
              if  (near_0 == 0.0) {
                {
                  NF64* X60Qx_28 = getQ_8_Icpmxdm_ans73xenm((&sizes_0), first_1);
                  near_0 = (*X60Qx_28);}}
              ;
              NF64 X60Qx_29 = size1_0_sch8azn6y(g_5, ((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(first_1 * n_4)) + first_1)) - IL64(1))))));
              if  (X60Qx_29 <= ((NF64)(2.220446049250313e-16 * near_0))) {
                {
                  g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(first_1 * n_4)) + first_1)) - IL64(1)))))] = 0.0;
                  g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(first_1 * n_4)) + first_1)) - IL64(1))))) + IL64(1)))] = 0.0;
                  goto XC2QXB4Qlx_3;}}
              ;
              first_1 = ((NI64)(first_1 - IL64(1)));}
            if (!(IL64(0) < first_1)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        if  (first_1 == last_1) {
          {
            last_1 = ((NI64)(last_1 - IL64(1)));
            sweeps_0 = IL64(0);}}
        else {
          {
            sweeps_0 = ((NI64)(sweeps_0 + IL64(1)));
            if  (IL64(60) < sweeps_0) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
                  .bytes_0 = 7526676312458094078ull, .more_0 = (&strlit_0_I11374089888003184918_sch8azn6y)}
                );
                if  (X60QcanRaise_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroy_1_Ittbaxj1_ans73xenm(turns_0);
                  exc_0_sysvq0asl = X60QexitExc_0;
                  return X60QcanRaise_0;}
                ;}}
            ;
            NF64 shiftRe_0 = 0.0;
            NF64 shiftIm_0 = 0.0;
            if  (sweeps_0 == IL64(10)) {
              goto XC2QXB4Qct_5;}
            ;
            XC2QXB4Qcz_9: ;
            if  (sweeps_0 == IL64(20)) {
              goto XC2QXB4Qct_5;}
            ;
            XC2QXB4Qcz_8: ;
            if  ((!(sweeps_0 == IL64(40)))) {
              goto XC2QXB4Qcl_7;}
            ;
            XC2QXB4Qct_5: ;
            {
              shiftRe_0 = abs_1_sysvq0asl(g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(last_1 * n_4)) + last_1)) - IL64(1)))))]);
              if  (IL64(2) <= last_1) {
                {
                  NF64 X60Qx_30 = abs_1_sysvq0asl(g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(((NI64)(last_1 - IL64(1))) * n_4)) + last_1)) - IL64(2)))))]);
                  shiftRe_0 = ((NF64)(shiftRe_0 + X60Qx_30));}}
              ;}
            goto XC2QXB4Qce_6;
            XC2QXB4Qcl_7: ;
            {
              NF64 aRe_0 = g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(((NI64)(last_1 - IL64(1))) * n_4)) + last_1)) - IL64(1)))))];
              NF64 aIm_0 = g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(((NI64)(last_1 - IL64(1))) * n_4)) + last_1)) - IL64(1))))) + IL64(1)))];
              NF64 bRe_0 = g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(last_1 - IL64(1))) * n_4)) + last_1))))];
              NF64 bIm_0 = g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(last_1 - IL64(1))) * n_4)) + last_1)))) + IL64(1)))];
              NF64 cRe_0 = g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(last_1 * n_4)) + last_1)) - IL64(1)))))];
              NF64 cIm_0 = g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(last_1 * n_4)) + last_1)) - IL64(1))))) + IL64(1)))];
              NF64 dRe_1 = g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(last_1 * n_4)) + last_1))))];
              NF64 dIm_0 = g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(last_1 * n_4)) + last_1)))) + IL64(1)))];
              NF64 pRe_0 = ((NF64)(((NF64)(aRe_0 - dRe_1)) * 0.5));
              NF64 pIm_0 = ((NF64)(((NF64)(aIm_0 - dIm_0)) * 0.5));
              NF64 qRe_0 = ((NF64)(((NF64)(bRe_0 * cRe_0)) - ((NF64)(bIm_0 * cIm_0))));
              NF64 qIm_0 = ((NF64)(((NF64)(bRe_0 * cIm_0)) + ((NF64)(bIm_0 * cRe_0))));
              NF64 rootRe_0 = 0.0;
              NF64 rootIm_0 = 0.0;
              squareRoot_0_sch8azn6y(((NF64)(((NF64)(((NF64)(pRe_0 * pRe_0)) - ((NF64)(pIm_0 * pIm_0)))) + qRe_0)), ((NF64)(((NF64)(((NF64)(2.0 * pRe_0)) * pIm_0)) + qIm_0)), (&rootRe_0), (&rootIm_0));
              if  (((NF64)(((NF64)(pRe_0 * rootRe_0)) + ((NF64)(pIm_0 * rootIm_0)))) < 0.0) {
                {
                  rootRe_0 = ((NF64)- rootRe_0);
                  rootIm_0 = ((NF64)- rootIm_0);}}
              ;
              NF64 eRe_0 = ((NF64)(pRe_0 + rootRe_0));
              NF64 eIm_0 = ((NF64)(pIm_0 + rootIm_0));
              NF64 den_1 = ((NF64)(((NF64)(eRe_0 * eRe_0)) + ((NF64)(eIm_0 * eIm_0))));
              shiftRe_0 = dRe_1;
              shiftIm_0 = dIm_0;
              if  (0.0 < den_1) {
                {
                  shiftRe_0 = ((NF64)(dRe_1 - ((NF64)(((NF64)(((NF64)(qRe_0 * eRe_0)) + ((NF64)(qIm_0 * eIm_0)))) / den_1))));
                  shiftIm_0 = ((NF64)(dIm_0 - ((NF64)(((NF64)(((NF64)(qIm_0 * eRe_0)) - ((NF64)(qRe_0 * eIm_0)))) / den_1))));}}
              ;}
            XC2QXB4Qce_6: ;
            NI64 i_7 = first_1;
            if  (i_7 <= last_1) {
              while  (NIM_TRUE) {
                {
                  g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7))))] = ((NF64)(g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7))))] - shiftRe_0));
                  g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7)))) + IL64(1)))] = ((NF64)(g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7)))) + IL64(1)))] - shiftIm_0));
                  i_7 = ((NI64)(i_7 + IL64(1)));}
                if (!(i_7 <= last_1)) break;}}
            ;
            XC2QXB4Qlx_10: ;
            NI64 X60Qx_31;
            if  (vectors_1) {
              {
                X60Qx_31 = ((NI64)(n_4 - IL64(1)));}}
            else {
              {
                X60Qx_31 = last_1;}}
            ;
            NI64 lastCol_0 = X60Qx_31;
            NI64 X60Qx_32;
            if  (vectors_1) {
              {
                X60Qx_32 = IL64(0);}}
            else {
              {
                X60Qx_32 = first_1;}}
            ;
            NI64 firstRow_0 = X60Qx_32;
            i_7 = first_1;
            if  (i_7 < last_1) {
              while  (NIM_TRUE) {
                {
                  NF64 xRe_0 = g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7))))];
                  NF64 xIm_0 = g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7)))) + IL64(1)))];
                  NF64 yRe_0 = g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(i_7 + IL64(1))) * n_4)) + i_7))))];
                  NF64 yIm_0 = g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(((NI64)(i_7 + IL64(1))) * n_4)) + i_7)))) + IL64(1)))];
                  NF64 r_5 = __builtin_sqrt(((NF64)(((NF64)(((NF64)(((NF64)(xRe_0 * xRe_0)) + ((NF64)(xIm_0 * xIm_0)))) + ((NF64)(yRe_0 * yRe_0)))) + ((NF64)(yIm_0 * yIm_0)))));
                  NF64 cRe_1 = 1.0;
                  NF64 cIm_1 = 0.0;
                  NF64 sRe_1 = 0.0;
                  NF64 sIm_1 = 0.0;
                  if  (0.0 < r_5) {
                    {
                      cRe_1 = ((NF64)(xRe_0 / r_5));
                      cIm_1 = ((NF64)(xIm_0 / r_5));
                      sRe_1 = ((NF64)(yRe_0 / r_5));
                      sIm_1 = ((NF64)(yIm_0 / r_5));}}
                  ;
                  t_1[((NI64)(IL64(4) * i_7))] = cRe_1;
                  t_1[((NI64)(((NI64)(IL64(4) * i_7)) + IL64(1)))] = cIm_1;
                  t_1[((NI64)(((NI64)(IL64(4) * i_7)) + IL64(2)))] = sRe_1;
                  t_1[((NI64)(((NI64)(IL64(4) * i_7)) + IL64(3)))] = sIm_1;
                  NI64 up_0 = ((NI64)(IL64(2) * ((NI64)(i_7 * n_4))));
                  NI64 down_0 = ((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 + IL64(1))) * n_4))));
                  NI64 j_4 = i_7;
                  if  (j_4 <= lastCol_0) {
                    while  (NIM_TRUE) {
                      {
                        NF64 pRe_1 = g_5[((NI64)(up_0 + ((NI64)(IL64(2) * j_4))))];
                        NF64 pIm_1 = g_5[((NI64)(((NI64)(up_0 + ((NI64)(IL64(2) * j_4)))) + IL64(1)))];
                        NF64 qRe_1 = g_5[((NI64)(down_0 + ((NI64)(IL64(2) * j_4))))];
                        NF64 qIm_1 = g_5[((NI64)(((NI64)(down_0 + ((NI64)(IL64(2) * j_4)))) + IL64(1)))];
                        g_5[((NI64)(up_0 + ((NI64)(IL64(2) * j_4))))] = ((NF64)(((NF64)(((NF64)(((NF64)(cRe_1 * pRe_1)) + ((NF64)(cIm_1 * pIm_1)))) + ((NF64)(sRe_1 * qRe_1)))) + ((NF64)(sIm_1 * qIm_1))));
                        g_5[((NI64)(((NI64)(up_0 + ((NI64)(IL64(2) * j_4)))) + IL64(1)))] = ((NF64)(((NF64)(((NF64)(((NF64)(cRe_1 * pIm_1)) - ((NF64)(cIm_1 * pRe_1)))) + ((NF64)(sRe_1 * qIm_1)))) - ((NF64)(sIm_1 * qRe_1))));
                        g_5[((NI64)(down_0 + ((NI64)(IL64(2) * j_4))))] = ((NF64)(((NF64)(((NF64)(cRe_1 * qRe_1)) - ((NF64)(cIm_1 * qIm_1)))) - ((NF64)(((NF64)(sRe_1 * pRe_1)) - ((NF64)(sIm_1 * pIm_1))))));
                        g_5[((NI64)(((NI64)(down_0 + ((NI64)(IL64(2) * j_4)))) + IL64(1)))] = ((NF64)(((NF64)(((NF64)(cRe_1 * qIm_1)) + ((NF64)(cIm_1 * qRe_1)))) - ((NF64)(((NF64)(sRe_1 * pIm_1)) + ((NF64)(sIm_1 * pRe_1))))));
                        j_4 = ((NI64)(j_4 + IL64(1)));}
                      if (!(j_4 <= lastCol_0)) break;}}
                  ;
                  XC2QXB4Qlx_14: ;
                  g_5[((NI64)(down_0 + ((NI64)(IL64(2) * i_7))))] = 0.0;
                  g_5[((NI64)(((NI64)(down_0 + ((NI64)(IL64(2) * i_7)))) + IL64(1)))] = 0.0;
                  i_7 = ((NI64)(i_7 + IL64(1)));}
                if (!(i_7 < last_1)) break;}}
            ;
            XC2QXB4Qlx_12: ;
            i_7 = first_1;
            if  (i_7 < last_1) {
              while  (NIM_TRUE) {
                {
                  NF64 cRe_2 = t_1[((NI64)(IL64(4) * i_7))];
                  NF64 cIm_2 = t_1[((NI64)(((NI64)(IL64(4) * i_7)) + IL64(1)))];
                  NF64 sRe_2 = t_1[((NI64)(((NI64)(IL64(4) * i_7)) + IL64(2)))];
                  NF64 sIm_2 = t_1[((NI64)(((NI64)(IL64(4) * i_7)) + IL64(3)))];
                  NI64 pass_1 = IL64(0);
                  NI64 X60Qx_33;
                  if  (vectors_1) {
                    {
                      X60Qx_33 = IL64(2);}}
                  else {
                    {
                      X60Qx_33 = IL64(1);}}
                  ;
                  if  (pass_1 < X60Qx_33) {
                    while  (NIM_TRUE) {
                      {
                        NF64* X60Qx_34;
                        if  (pass_1 == IL64(0)) {
                          {
                            X60Qx_34 = g_5;}}
                        else {
                          {
                            X60Qx_34 = z_1;}}
                        ;
                        NF64* m_0 = X60Qx_34;
                        NI64 X60Qx_35;
                        if  (pass_1 == IL64(0)) {
                          {
                            X60Qx_35 = firstRow_0;}}
                        else {
                          {
                            X60Qx_35 = IL64(0);}}
                        ;
                        NI64 row_2 = X60Qx_35;
                        NI64 X60Qx_36;
                        if  (pass_1 == IL64(0)) {
                          {
                            X60Qx_36 = ((NI64)(i_7 + IL64(1)));}}
                        else {
                          {
                            X60Qx_36 = ((NI64)(n_4 - IL64(1)));}}
                        ;
                        NI64 stop_0 = X60Qx_36;
                        if  (row_2 <= stop_0) {
                          while  (NIM_TRUE) {
                            {
                              NI64 at_5 = ((NI64)(IL64(2) * ((NI64)(((NI64)(row_2 * n_4)) + i_7))));
                              NF64 pRe_2 = m_0[at_5];
                              NF64 pIm_2 = m_0[((NI64)(at_5 + IL64(1)))];
                              NF64 qRe_2 = m_0[((NI64)(at_5 + IL64(2)))];
                              NF64 qIm_2 = m_0[((NI64)(at_5 + IL64(3)))];
                              m_0[at_5] = ((NF64)(((NF64)(((NF64)(((NF64)(pRe_2 * cRe_2)) - ((NF64)(pIm_2 * cIm_2)))) + ((NF64)(qRe_2 * sRe_2)))) - ((NF64)(qIm_2 * sIm_2))));
                              m_0[((NI64)(at_5 + IL64(1)))] = ((NF64)(((NF64)(((NF64)(((NF64)(pRe_2 * cIm_2)) + ((NF64)(pIm_2 * cRe_2)))) + ((NF64)(qRe_2 * sIm_2)))) + ((NF64)(qIm_2 * sRe_2))));
                              m_0[((NI64)(at_5 + IL64(2)))] = ((NF64)(((NF64)(((NF64)(qRe_2 * cRe_2)) + ((NF64)(qIm_2 * cIm_2)))) - ((NF64)(((NF64)(pRe_2 * sRe_2)) + ((NF64)(pIm_2 * sIm_2))))));
                              m_0[((NI64)(at_5 + IL64(3)))] = ((NF64)(((NF64)(((NF64)(qIm_2 * cRe_2)) - ((NF64)(qRe_2 * cIm_2)))) - ((NF64)(((NF64)(pIm_2 * sRe_2)) - ((NF64)(pRe_2 * sIm_2))))));
                              row_2 = ((NI64)(row_2 + IL64(1)));}
                            if (!(row_2 <= stop_0)) break;}}
                        ;
                        XC2QXB4Qlx_20: ;
                        pass_1 = ((NI64)(pass_1 + IL64(1)));}
                      if  (vectors_1) {
                        {
                          X60Qx_33 = IL64(2);}}
                      else {
                        {
                          X60Qx_33 = IL64(1);}}
                      ;
                      if (!(pass_1 < X60Qx_33)) break;}}
                  ;
                  XC2QXB4Qlx_18: ;
                  i_7 = ((NI64)(i_7 + IL64(1)));}
                if (!(i_7 < last_1)) break;}}
            ;
            XC2QXB4Qlx_16: ;
            i_7 = first_1;
            if  (i_7 <= last_1) {
              while  (NIM_TRUE) {
                {
                  g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7))))] = ((NF64)(g_5[((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7))))] + shiftRe_0));
                  g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7)))) + IL64(1)))] = ((NF64)(g_5[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_7 * n_4)) + i_7)))) + IL64(1)))] + shiftIm_0));
                  i_7 = ((NI64)(i_7 + IL64(1)));}
                if (!(i_7 <= last_1)) break;}}
            ;
            XC2QXB4Qlx_22: ;}}
        ;}
      if (!(IL64(0) <= last_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Ittbaxj1_ans73xenm(turns_0);
  exc_0_sysvq0asl = X60QexitExc_1;
  return IL64(0);}
Grid_0_fac3w2uql vectorsOf_0_sch8azn6y(Grid_0_fac3w2uql* a_5, Grid_0_fac3w2uql* q_2, seq_0_Iotb7mc_alg6wab0a order_1, seq_0_Izimvvd1_ans73xenm by_1){
  Grid_0_fac3w2uql result_4;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_4));
  NI64 n_5 = (*a_5).rows_0;
  result_4 = newGrid_0_fac3w2uql(n_5, n_5, IL64(2));
  NF64* g_6 = rowOf_0_Iorj5i8_deceqey121((*a_5).at_0);
  NF64* z_2 = rowOf_0_Iorj5i8_deceqey121((*q_2).at_0);
  NF64* o_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_4.at_0));
  seq_0_Izimvvd1_ans73xenm xs_0 = newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(IL64(0));
  xs_0 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)(((NI64)(IL64(2) * n_5)) + IL64(2))), NIM_FALSE);
  seq_0_Izimvvd1_ans73xenm ys_0 = newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(IL64(0));
  ys_0 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)(((NI64)(IL64(2) * n_5)) + IL64(2))), NIM_FALSE);
  NF64* x_5 = rowToWrite_0_I89wz3t_cpuy20tdr1((&xs_0));
  NF64* y_3 = rowToWrite_0_I89wz3t_cpuy20tdr1((&ys_0));
  NF64 whole_0 = 0.0;
  NI64 k_5 = IL64(0);
  if  (k_5 < ((NI64)(n_5 * n_5))) {
    while  (NIM_TRUE) {
      {
        NF64 X60Qx_37 = size1_0_sch8azn6y(g_6, ((NI64)(IL64(2) * k_5)));
        whole_0 = max_5_sysvq0asl(whole_0, X60Qx_37);
        k_5 = ((NI64)(k_5 + IL64(1)));}
      if (!(k_5 < ((NI64)(n_5 * n_5)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NF64 small_0 = max_5_sysvq0asl(((NF64)(2.220446049250313e-16 * whole_0)), 1e-290);
  k_5 = IL64(0);
  if  (k_5 < n_5) {
    while  (NIM_TRUE) {
      {
        x_5[((NI64)(IL64(2) * k_5))] = 1.0;
        x_5[((NI64)(((NI64)(IL64(2) * k_5)) + IL64(1)))] = 0.0;
        NI64 i_8 = ((NI64)(k_5 - IL64(1)));
        if  (IL64(0) <= i_8) {
          while  (NIM_TRUE) {
            {
              NF64 sumRe_1 = 0.0;
              NF64 sumIm_1 = 0.0;
              NI64 j_5 = ((NI64)(i_8 + IL64(1)));
              if  (j_5 <= k_5) {
                while  (NIM_TRUE) {
                  {
                    NF64 pRe_3 = g_6[((NI64)(IL64(2) * ((NI64)(((NI64)(i_8 * n_5)) + j_5))))];
                    NF64 pIm_3 = g_6[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_8 * n_5)) + j_5)))) + IL64(1)))];
                    sumRe_1 = ((NF64)(sumRe_1 + ((NF64)(((NF64)(pRe_3 * x_5[((NI64)(IL64(2) * j_5))])) - ((NF64)(pIm_3 * x_5[((NI64)(((NI64)(IL64(2) * j_5)) + IL64(1)))]))))));
                    sumIm_1 = ((NF64)(sumIm_1 + ((NF64)(((NF64)(pRe_3 * x_5[((NI64)(((NI64)(IL64(2) * j_5)) + IL64(1)))])) + ((NF64)(pIm_3 * x_5[((NI64)(IL64(2) * j_5))]))))));
                    j_5 = ((NI64)(j_5 + IL64(1)));}
                  if (!(j_5 <= k_5)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              NF64 dRe_2 = ((NF64)(g_6[((NI64)(IL64(2) * ((NI64)(((NI64)(i_8 * n_5)) + i_8))))] - g_6[((NI64)(IL64(2) * ((NI64)(((NI64)(k_5 * n_5)) + k_5))))]));
              NF64 dIm_1 = ((NF64)(g_6[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_8 * n_5)) + i_8)))) + IL64(1)))] - g_6[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(k_5 * n_5)) + k_5)))) + IL64(1)))]));
              NF64 X60Qx_38 = abs_1_sysvq0asl(dRe_2);
              NF64 X60Qx_39 = abs_1_sysvq0asl(dIm_1);
              if  (((NF64)(X60Qx_38 + X60Qx_39)) < small_0) {
                {
                  dRe_2 = small_0;
                  dIm_1 = 0.0;}}
              ;
              NF64 X60Qx_40 = abs_1_sysvq0asl(dRe_2);
              NF64 X60Qx_41 = abs_1_sysvq0asl(dIm_1);
              NF64 m_1 = max_5_sysvq0asl(X60Qx_40, X60Qx_41);
              dRe_2 = ((NF64)(dRe_2 / m_1));
              dIm_1 = ((NF64)(dIm_1 / m_1));
              NF64 den_2 = ((NF64)(((NF64)(dRe_2 * dRe_2)) + ((NF64)(dIm_1 * dIm_1))));
              x_5[((NI64)(IL64(2) * i_8))] = ((NF64)(((NF64)(((NF64)- ((NF64)(((NF64)(sumRe_1 * dRe_2)) + ((NF64)(sumIm_1 * dIm_1))))) / den_2)) / m_1));
              x_5[((NI64)(((NI64)(IL64(2) * i_8)) + IL64(1)))] = ((NF64)(((NF64)(((NF64)- ((NF64)(((NF64)(sumIm_1 * dRe_2)) - ((NF64)(sumRe_1 * dIm_1))))) / den_2)) / m_1));
              NF64 X60Qx_42 = abs_1_sysvq0asl(x_5[((NI64)(IL64(2) * i_8))]);
              NF64 X60Qx_43 = abs_1_sysvq0asl(x_5[((NI64)(((NI64)(IL64(2) * i_8)) + IL64(1)))]);
              if  (1e+150 < ((NF64)(X60Qx_42 + X60Qx_43))) {
                {
                  j_5 = i_8;
                  if  (j_5 <= k_5) {
                    while  (NIM_TRUE) {
                      {
                        x_5[((NI64)(IL64(2) * j_5))] = ((NF64)(x_5[((NI64)(IL64(2) * j_5))] * 1e-150));
                        x_5[((NI64)(((NI64)(IL64(2) * j_5)) + IL64(1)))] = ((NF64)(x_5[((NI64)(((NI64)(IL64(2) * j_5)) + IL64(1)))] * 1e-150));
                        j_5 = ((NI64)(j_5 + IL64(1)));}
                      if (!(j_5 <= k_5)) break;}}
                  ;
                  XC2QXB4Qlx_9: ;}}
              ;
              i_8 = ((NI64)(i_8 - IL64(1)));}
            if (!(IL64(0) <= i_8)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        NF64 top_1 = 0.0;
        NI64 topAt_0 = IL64(0);
        NI64 row_3 = IL64(0);
        if  (row_3 < n_5) {
          while  (NIM_TRUE) {
            {
              NF64 sumRe_2 = 0.0;
              NF64 sumIm_2 = 0.0;
              NI64 j_6 = IL64(0);
              if  (j_6 <= k_5) {
                while  (NIM_TRUE) {
                  {
                    NF64 pRe_4 = z_2[((NI64)(IL64(2) * ((NI64)(((NI64)(row_3 * n_5)) + j_6))))];
                    NF64 pIm_4 = z_2[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(row_3 * n_5)) + j_6)))) + IL64(1)))];
                    sumRe_2 = ((NF64)(sumRe_2 + ((NF64)(((NF64)(pRe_4 * x_5[((NI64)(IL64(2) * j_6))])) - ((NF64)(pIm_4 * x_5[((NI64)(((NI64)(IL64(2) * j_6)) + IL64(1)))]))))));
                    sumIm_2 = ((NF64)(sumIm_2 + ((NF64)(((NF64)(pRe_4 * x_5[((NI64)(((NI64)(IL64(2) * j_6)) + IL64(1)))])) + ((NF64)(pIm_4 * x_5[((NI64)(IL64(2) * j_6))]))))));
                    j_6 = ((NI64)(j_6 + IL64(1)));}
                  if (!(j_6 <= k_5)) break;}}
              ;
              XC2QXB4Qlx_13: ;
              NF64* X60Qx_44 = getQ_8_Icpmxdm_ans73xenm((&by_1), row_3);
              sumRe_2 = ((NF64)(sumRe_2 * (*X60Qx_44)));
              NF64* X60Qx_45 = getQ_8_Icpmxdm_ans73xenm((&by_1), row_3);
              sumIm_2 = ((NF64)(sumIm_2 * (*X60Qx_45)));
              NI64* X60Qx_46 = getQ_8_Ii9b88k_ans73xenm((&order_1), row_3);
              y_3[((NI64)(IL64(2) * (*X60Qx_46)))] = sumRe_2;
              NI64* X60Qx_47 = getQ_8_Ii9b88k_ans73xenm((&order_1), row_3);
              y_3[((NI64)(((NI64)(IL64(2) * (*X60Qx_47))) + IL64(1)))] = sumIm_2;
              NF64 X60Qx_48 = abs_1_sysvq0asl(sumRe_2);
              NF64 X60Qx_49 = abs_1_sysvq0asl(sumIm_2);
              if  (top_1 < ((NF64)(X60Qx_48 + X60Qx_49))) {
                {
                  NF64 X60Qx_50 = abs_1_sysvq0asl(sumRe_2);
                  NF64 X60Qx_51 = abs_1_sysvq0asl(sumIm_2);
                  top_1 = ((NF64)(X60Qx_50 + X60Qx_51));
                  NI64* X60Qx_52 = getQ_8_Ii9b88k_ans73xenm((&order_1), row_3);
                  topAt_0 = (*X60Qx_52);}}
              ;
              row_3 = ((NI64)(row_3 + IL64(1)));}
            if (!(row_3 < n_5)) break;}}
        ;
        XC2QXB4Qlx_11: ;
        if  (0.0 < top_1) {
          {
            NF64 length_0 = 0.0;
            row_3 = IL64(0);
            if  (row_3 < n_5) {
              while  (NIM_TRUE) {
                {
                  NF64 pRe_5 = ((NF64)(y_3[((NI64)(IL64(2) * row_3))] / top_1));
                  NF64 pIm_5 = ((NF64)(y_3[((NI64)(((NI64)(IL64(2) * row_3)) + IL64(1)))] / top_1));
                  length_0 = ((NF64)(((NF64)(length_0 + ((NF64)(pRe_5 * pRe_5)))) + ((NF64)(pIm_5 * pIm_5))));
                  row_3 = ((NI64)(row_3 + IL64(1)));}
                if (!(row_3 < n_5)) break;}}
            ;
            XC2QXB4Qlx_15: ;
            length_0 = __builtin_sqrt(length_0);
            NF64 tRe_0 = ((NF64)(y_3[((NI64)(IL64(2) * topAt_0))] / top_1));
            NF64 tIm_0 = ((NF64)(y_3[((NI64)(((NI64)(IL64(2) * topAt_0)) + IL64(1)))] / top_1));
            NF64 tSize_0 = __builtin_sqrt(((NF64)(((NF64)(tRe_0 * tRe_0)) + ((NF64)(tIm_0 * tIm_0)))));
            NF64 fRe_0 = ((NF64)(((NF64)(((NF64)(tRe_0 / tSize_0)) / length_0)) / top_1));
            NF64 fIm_0 = ((NF64)(((NF64)(((NF64)(((NF64)- tIm_0) / tSize_0)) / length_0)) / top_1));
            row_3 = IL64(0);
            if  (row_3 < n_5) {
              while  (NIM_TRUE) {
                {
                  o_0[((NI64)(IL64(2) * ((NI64)(((NI64)(row_3 * n_5)) + k_5))))] = ((NF64)(((NF64)(y_3[((NI64)(IL64(2) * row_3))] * fRe_0)) - ((NF64)(y_3[((NI64)(((NI64)(IL64(2) * row_3)) + IL64(1)))] * fIm_0))));
                  o_0[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(row_3 * n_5)) + k_5)))) + IL64(1)))] = ((NF64)(((NF64)(y_3[((NI64)(IL64(2) * row_3))] * fIm_0)) + ((NF64)(y_3[((NI64)(((NI64)(IL64(2) * row_3)) + IL64(1)))] * fRe_0))));
                  row_3 = ((NI64)(row_3 + IL64(1)));}
                if (!(row_3 < n_5)) break;}}
            ;
            XC2QXB4Qlx_17: ;}}
        ;
        k_5 = ((NI64)(k_5 + IL64(1)));}
      if (!(k_5 < n_5)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  eQdestroy_1_Ittbaxj1_ans73xenm(ys_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(xs_0);
  return result_4;}
ErrorCode_0_sysvq0asl eigOf_0_sch8azn6y(Grid_0_fac3w2uql* a_6, NB8 vectors_2, seq_0_Izimvvd1_ans73xenm* values_0, seq_0_Izimvvd1_ans73xenm* sizes_1, Grid_0_fac3w2uql* v_0){
  NI64 n_6 = (*a_6).rows_0;
  seq_0_Izimvvd1_ans73xenm X60Qx_53;
  {
    {
      X60Qx_53 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_6: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qtmp_0 = X60Qx_53;
  {
    {
      (*(&X60Qx_53)).len_0 = IL64(0);
      (*(&X60Qx_53)).data_0 = NIM_NIL;
      returnLabelX60Qh_15: ;}}
  Grid_0_fac3w2uql left_0 = (Grid_0_fac3w2uql){
    .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(2), .at_0 = X60Qtmp_0}
  ;
  Grid_0_fac3w2uql X60Qx_54 = inComplex_0_sch8azn6y((&(*a_6)));
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_1 = (&left_0.at_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_1));
  (*X60Qlhs_1) = X60Qx_54.at_0;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_54.at_0));
  left_0.rows_0 = n_6;
  left_0.cols_0 = n_6;
  seq_0_Izimvvd1_ans73xenm X60Qx_55;
  {
    {
      X60Qx_55 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_21: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qtmp_2 = X60Qx_55;
  {
    {
      (*(&X60Qx_55)).len_0 = IL64(0);
      (*(&X60Qx_55)).data_0 = NIM_NIL;
      returnLabelX60Qh_30: ;}}
  Grid_0_fac3w2uql q_3 = (Grid_0_fac3w2uql){
    .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = IL64(2), .at_0 = X60Qtmp_2}
  ;
  Grid_0_fac3w2uql X60Qx_56 = newGrid_0_fac3w2uql(n_6, n_6, IL64(2));
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_3 = (&q_3.at_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_3));
  (*X60Qlhs_3) = X60Qx_56.at_0;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_56.at_0));
  q_3.rows_0 = n_6;
  q_3.cols_0 = n_6;
  NF64* turned_0;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_31 = (&q_3.at_0);
    {
      NI64 X60QxX60Qh_34;
      {
        {
          X60QxX60Qh_34 = (*sX60Qh_31).len_0;
          returnLabelX60Qh_39: ;}}
      if  (X60QxX60Qh_34 == IL64(0)) {
        {
          turned_0 = ((NF64*)((NI64)IL64(8)));}}
      else {
        {
          NF64* X60QxX60Qh_35;
          {
            {
              X60QxX60Qh_35 = (&(*(&(*sX60Qh_31))).data_0[IL64(0)]);
              returnLabelX60Qh_43: ;}}
          turned_0 = ((NF64*)(&(*X60QxX60Qh_35)));}}
      ;
      returnLabelX60Qh_36: ;}}
  NI64 k_6 = IL64(0);
  if  (k_6 < n_6) {
    while  (NIM_TRUE) {
      {
        turned_0[((NI64)(IL64(2) * ((NI64)(((NI64)(k_6 * n_6)) + k_6))))] = 1.0;
        k_6 = ((NI64)(k_6 + IL64(1)));}
      if (!(k_6 < n_6)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  seq_0_Iotb7mc_alg6wab0a order_2;
  {
    {
      order_2 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_49: ;}}
  seq_0_Izimvvd1_ans73xenm by_2;
  {
    {
      by_2 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_62: ;}}
  balance_0_sch8azn6y((&left_0), (&order_2), (&by_2));
  almostTriangle_0_sch8azn6y((&left_0), (&q_3), vectors_2);
  seq_0_Izimvvd1_ans73xenm X60Qx_57 = pieces_0_sch8azn6y((&left_0));
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_70 = (*sizes_1);
    {
      if  ((!(sX60Qh_70.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_71 = IL64(0);
          XC2QXB4QlxX60Qh_72: ;
          NB8 fencedX60Qh_73;
          {
            {
              fencedX60Qh_73 = NIM_FALSE;
              returnLabelX60Qh_76: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_70.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_73);}}
      ;
      returnLabelX60Qh_74: ;}}
  (*sizes_1) = X60Qx_57;
  {
    {
      (*(&X60Qx_57)).len_0 = IL64(0);
      (*(&X60Qx_57)).data_0 = NIM_NIL;
      returnLabelX60Qh_78: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = walkToTriangle_0_sch8azn6y((&left_0), (&q_3), (*sizes_1), vectors_2);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  ((!(X60Qx_57.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_80 = IL64(0);
            XC2QXB4QlxX60Qh_81: ;
            NB8 fencedX60Qh_82;
            {
              {
                fencedX60Qh_82 = NIM_FALSE;
                returnLabelX60Qh_85: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_57.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_82);}}
        ;
        returnLabelX60Qh_83: ;}}
    {
      {
        if  ((!(by_2.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_87 = IL64(0);
            XC2QXB4QlxX60Qh_88: ;
            NB8 fencedX60Qh_89;
            {
              {
                fencedX60Qh_89 = NIM_FALSE;
                returnLabelX60Qh_92: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)by_2.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_89);}}
        ;
        returnLabelX60Qh_90: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(order_2);
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_56));
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&q_3));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_55);
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_54));
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&left_0));
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_2;
    return X60QcanRaise_0;}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_58 = newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(IL64(0));
  eQdestroy_1_Ittbaxj1_ans73xenm((*values_0));
  (*values_0) = X60Qx_58;
  NF64* g_7 = rowOf_0_Iorj5i8_deceqey121(left_0.at_0);
  k_6 = IL64(0);
  if  (k_6 < n_6) {
    while  (NIM_TRUE) {
      {
        add_0_Irfqsxp_con0ljxz8(values_0, g_7[((NI64)(IL64(2) * ((NI64)(((NI64)(k_6 * n_6)) + k_6))))]);
        add_0_Irfqsxp_con0ljxz8(values_0, g_7[((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(k_6 * n_6)) + k_6)))) + IL64(1)))]);
        k_6 = ((NI64)(k_6 + IL64(1)));}
      if (!(k_6 < n_6)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  if  (vectors_2) {
    {
      Grid_0_fac3w2uql found_1 = vectorsOf_0_sch8azn6y((&left_0), (&q_3), order_2, by_2);
      (*v_0).rows_0 = n_6;
      (*v_0).cols_0 = n_6;
      (*v_0).w_0 = IL64(2);
      seq_0_Izimvvd1_ans73xenm* X60Qlhs_4 = (&(*v_0).at_0);
      eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_4));
      (*X60Qlhs_4) = found_1.at_0;
      eQwasMoved_1_Iu8y1ro1_ans73xenm((&found_1.at_0));
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&found_1));}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_57);
  eQdestroy_1_Ittbaxj1_ans73xenm(by_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(order_2);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_56));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&q_3));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_55);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_54));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&left_0));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_53);
  exc_0_sysvq0asl = X60QexitExc_3;
  return IL64(0);}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_sch8azn6y(NI64 sizeX60Qb_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_8;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_8 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_109;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_4, sizeof(NI64), &X60QconstRefTempX60Qh_109);
        memSize_0 = X60QconstRefTempX60Qh_109;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_111;}
        ;
        XC2QXB4QczX60Qh_110: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_4))) {
          goto XC2QXB4QceX60Qh_112;}
        ;
        XC2QXB4QctX60Qh_111: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_112: ;
        returnLabelX60Qh_113: ;}}
    void* X60Qx_65 = alloc_1_sysvq0asl(memSize_0);
    result_8 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = ((NI64*)X60Qx_65)}
    ;
    if  ((!(result_8.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_66 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_8.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_8;}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_sch8azn6y(NI64 sizeX60Qb_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_9;
  if  (sizeX60Qb_6 == IL64(0)) {
    result_9 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_6, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_129;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_6, sizeof(NF64), &X60QconstRefTempX60Qh_129);
        memSize_1 = X60QconstRefTempX60Qh_129;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_131;}
        ;
        XC2QXB4QczX60Qh_130: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_6))) {
          goto XC2QXB4QceX60Qh_132;}
        ;
        XC2QXB4QctX60Qh_131: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_132: ;
        returnLabelX60Qh_133: ;}}
    void* X60Qx_67 = alloc_1_sysvq0asl(memSize_1);
    result_9 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_6, .data_0 = ((NF64*)X60Qx_67)}
    ;
    if  ((!(result_9.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_68 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_9.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_9;}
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
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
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
static inline void swap_0_Ie8ilpo1_regd46mwj1(NI64* x_67, NI64* y_12){
  NI64 tmp_2 = (*x_67);
  (*x_67) = (*y_12);
  (*y_12) = tmp_2;}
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
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9){
  memset(dest_10, ((int)IL64(0)), ((size_t)size_9));}
