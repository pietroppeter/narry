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
typedef struct Scalar_0_scaaox7jj{
  DType_0_dtyez3dct1 dtype_0;
  NF64 f_0;
  NF64 im_0;
  NI64 i_0;
  NU64 u_0;}
Scalar_0_scaaox7jj;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX43omplexX2e0X2eX49lfacl51_funtz6gny{
  ErrorCode_0_sysvq0asl fld_0;
  Complex_0_Ilfacl51_ask5c81m5 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX43omplexX2e0X2eX49lfacl51_funtz6gny;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  Scalar_0_scaaox7jj fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
extern string_0_sysvq0asl castRefusal_0_opsouyxpu(DType_0_dtyez3dct1 source_0, DType_0_dtyez3dct1 to_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern Complex_0_Ilfacl51_ask5c81m5 complex_1_comvc20t91(NF64 re_0, NF64 im_0);
extern string_0_sysvq0asl floatText_0_flom3a1441(NF64 x_0);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern void addInt_1_sysvq0asl(string_0_sysvq0asl* s_1, NU64 x_267);
extern string_0_sysvq0asl dollarQ_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 z_3);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern NI64 bits_0_dtyez3dct1(DType_0_dtyez3dct1 d_2);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern LongString_0_sysvq0asl const strlit_0_I14803565864370819106_braz3ue8c;
LongString_0_sysvq0asl const strlit_0_I8483063331874416062_scaaox7jj = {
  .fullLen_0 = IL64(29), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is not a number an int holds"}
;
LongString_0_sysvq0asl const strlit_0_I3252481096090321271_scaaox7jj = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is not a whole number"}
;
LongString_0_sysvq0asl const strlit_0_I13633769160332625294_scaaox7jj = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " does not fit an int"}
;
LongString_0_sysvq0asl const strlit_0_I10248420672227897456_scaaox7jj = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " does not fit "}
;
Scalar_0_scaaox7jj scalar_0_scaaox7jj(NF64 x_0, DType_0_dtyez3dct1 dtype_0){
  Scalar_0_scaaox7jj result_0;
  result_0 = (Scalar_0_scaaox7jj){
    .dtype_0 = dtype_0, .f_0 = x_0, .im_0 = 0.0, .i_0 = ((NI64)IL64(0)), .u_0 = ((NU64)0ull)}
  ;
  return result_0;}
Scalar_0_scaaox7jj scalar_1_scaaox7jj(NI64 x_1, DType_0_dtyez3dct1 dtype_1){
  Scalar_0_scaaox7jj result_1;
  result_1 = (Scalar_0_scaaox7jj){
    .dtype_0 = dtype_1, .f_0 = 0.0, .im_0 = 0.0, .i_0 = ((NI64)IL64(0)), .u_0 = ((NU64)0ull)}
  ;
  DKind_0_dtyez3dct1 X60Qx_0 = kind_0_dtyez3dct1(dtype_1);
  switch (X60Qx_0){
    case IL64(2):
    {
      {
        result_1.u_0 = ((NU64)x_1);}}
    break;
    case IL64(3):
    case IL64(4):
    {
      {
        result_1.f_0 = ((NF64)x_1);}}
    break;
    case IL64(0):
    {
      {
        NI64 X60Qx_1;
        if  ((!(x_1 == IL64(0)))) {
          {
            X60Qx_1 = ((NI64)IL64(1));}}
        else {
          {
            X60Qx_1 = ((NI64)IL64(0));}}
        ;
        result_1.i_0 = X60Qx_1;}}
    break;
    case IL64(1):
    {
      {
        result_1.i_0 = x_1;}}
    break;}
  return result_1;}
Scalar_0_scaaox7jj scalar_2_scaaox7jj(NB8 x_2){
  Scalar_0_scaaox7jj result_2;
  NI64 X60Qx_2;
  if  (x_2) {
    {
      X60Qx_2 = ((NI64)IL64(1));}}
  else {
    {
      X60Qx_2 = ((NI64)IL64(0));}}
  ;
  result_2 = (Scalar_0_scaaox7jj){
    .dtype_0 = IL64(0), .f_0 = 0.0, .im_0 = 0.0, .i_0 = X60Qx_2, .u_0 = ((NU64)0ull)}
  ;
  return result_2;}
Scalar_0_scaaox7jj scalar_3_scaaox7jj(Complex_0_Ilfacl51_ask5c81m5 x_3, DType_0_dtyez3dct1 dtype_2){
  Scalar_0_scaaox7jj result_3;
  result_3 = (Scalar_0_scaaox7jj){
    .dtype_0 = dtype_2, .f_0 = x_3.re_0, .im_0 = x_3.im_0, .i_0 = ((NI64)IL64(0)), .u_0 = ((NU64)0ull)}
  ;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_scaaox7jj(Scalar_0_scaaox7jj* s_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_4;
  result_4.fld_0 = IL64(0);
  result_4.fld_1 = 0.0;
  DKind_0_dtyez3dct1 X60Qx_3 = kind_0_dtyez3dct1((*s_0).dtype_0);
  switch (X60Qx_3){
    case IL64(3):
    {
      {
        result_4.fld_1 = (*s_0).f_0;}}
    break;
    case IL64(0):
    case IL64(1):
    {
      {
        result_4.fld_1 = ((NF64)(*s_0).i_0);}}
    break;
    case IL64(2):
    {
      {
        result_4.fld_1 = ((NF64)(*s_0).u_0);}}
    break;
    case IL64(4):
    {
      {
        string_0_sysvq0asl X60Qx_4 = castRefusal_0_opsouyxpu((*s_0).dtype_0, IL64(10));
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_4);
        if  (X60QcanRaise_0) {
          result_4.fld_0 = X60QcanRaise_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qx_4);
          exc_0_sysvq0asl = X60QexitExc_0;
          return result_4;}
        ;
        nimStrDestroy(X60Qx_4);}}
    break;}
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX43omplexX2e0X2eX49lfacl51_funtz6gny toComplex_0_scaaox7jj(Scalar_0_scaaox7jj* s_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX43omplexX2e0X2eX49lfacl51_funtz6gny result_5;
  result_5.fld_0 = IL64(0);
  NB8 X60Qx_5 = isComplex_0_dtyez3dct1((*s_1).dtype_0);
  if  (X60Qx_5) {
    {
      Complex_0_Ilfacl51_ask5c81m5 X60Qxc_0 = complex_1_comvc20t91((*s_1).f_0, (*s_1).im_0);
      result_5.fld_1 = X60Qxc_0;}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_6 = toFloat_0_scaaox7jj((&(*s_1)));
      if  (X60Qx_6.fld_0) {
        result_5.fld_0 = X60Qx_6.fld_0;
        return result_5;}
      ;
      Complex_0_Ilfacl51_ask5c81m5 X60Qxc_1 = complex_1_comvc20t91(X60Qx_6.fld_1, 0.0);
      result_5.fld_1 = X60Qxc_1;}}
  ;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 toInt_0_scaaox7jj(Scalar_0_scaaox7jj* s_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_6;
  result_6.fld_0 = IL64(0);
  result_6.fld_1 = IL64(0);
  DKind_0_dtyez3dct1 X60Qx_7 = kind_0_dtyez3dct1((*s_2).dtype_0);
  switch (X60Qx_7){
    case IL64(4):
    {
      {
        string_0_sysvq0asl X60Qx_8 = castRefusal_0_opsouyxpu((*s_2).dtype_0, IL64(4));
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_8);
        if  (X60QcanRaise_0) {
          result_6.fld_0 = X60QcanRaise_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qx_8);
          exc_0_sysvq0asl = X60QexitExc_1;
          return result_6;}
        ;
        nimStrDestroy(X60Qx_8);}}
    break;
    case IL64(3):
    {
      {
        if  ((!((*s_2).f_0 == (*s_2).f_0))) {
          goto XC2QXB4Qct_1;}
        ;
        XC2QXB4Qcz_5: ;
        if  ((!(((NF64)((*s_2).f_0 - (*s_2).f_0)) == 0.0))) {
          goto XC2QXB4Qct_1;}
        ;
        XC2QXB4Qcz_4: ;
        if  (9000000000000000.0 <= (*s_2).f_0) {
          goto XC2QXB4Qct_1;}
        ;
        XC2QXB4Qcz_3: ;
        if  ((!((*s_2).f_0 <= -9000000000000000.0))) {
          goto XC2QXB4Qce_2;}
        ;
        XC2QXB4Qct_1: ;
        {
          string_0_sysvq0asl X60Qx_9 = floatText_0_flom3a1441((*s_2).f_0);
          string_0_sysvq0asl X60Qx_10 = ampQ_3_sysvq0asl(X60Qx_9, (string_0_sysvq0asl){
            .bytes_0 = 8390045716468801790ull, .more_0 = (&strlit_0_I8483063331874416062_scaaox7jj)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_10);
          if  (X60QcanRaise_1) {
            result_6.fld_0 = X60QcanRaise_1;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qx_10);
            nimStrDestroy(X60Qx_9);
            exc_0_sysvq0asl = X60QexitExc_2;
            return result_6;}
          ;
          nimStrDestroy(X60Qx_10);
          nimStrDestroy(X60Qx_9);}
        XC2QXB4Qce_2: ;
        result_6.fld_1 = ((NI64)(*s_2).f_0);
        if  ((!(((NF64)result_6.fld_1) == (*s_2).f_0))) {
          {
            string_0_sysvq0asl X60Qx_11 = floatText_0_flom3a1441((*s_2).f_0);
            string_0_sysvq0asl X60Qx_12 = ampQ_3_sysvq0asl(X60Qx_11, (string_0_sysvq0asl){
              .bytes_0 = 8390045716468801790ull, .more_0 = (&strlit_0_I3252481096090321271_scaaox7jj)}
            );
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qx_12);
            if  (X60QcanRaise_2) {
              result_6.fld_0 = X60QcanRaise_2;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              nimStrDestroy(X60Qx_12);
              nimStrDestroy(X60Qx_11);
              exc_0_sysvq0asl = X60QexitExc_3;
              return result_6;}
            ;
            nimStrDestroy(X60Qx_12);
            nimStrDestroy(X60Qx_11);}}
        ;}}
    break;
    case IL64(0):
    case IL64(1):
    {
      {
        if  (((NI64)((NI64)IL64(9223372036854775807))) < (*s_2).i_0) {
          goto XC2QXB4Qct_6;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!((*s_2).i_0 < ((NI64)((NI64)(IL64(-9223372036854775807) - IL64(1))))))) {
          goto XC2QXB4Qce_7;}
        ;
        XC2QXB4Qct_6: ;
        {
          string_0_sysvq0asl X60Qx_13;
          {
            NI64 xX60Qh_1 = (*s_2).i_0;
            {
              nimStrWasMoved((&X60Qx_13));
              X60Qx_13 = (string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              ;
              addInt_0_sysvq0asl((&X60Qx_13), xX60Qh_1);
              returnLabelX60Qh_3: ;}}
          string_0_sysvq0asl X60Qx_14 = ampQ_3_sysvq0asl(X60Qx_13, (string_0_sysvq0asl){
            .bytes_0 = 7935469422924538110ull, .more_0 = (&strlit_0_I13633769160332625294_scaaox7jj)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1(X60Qx_14);
          if  (X60QcanRaise_3) {
            result_6.fld_0 = X60QcanRaise_3;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qx_14);
            nimStrDestroy(X60Qx_13);
            exc_0_sysvq0asl = X60QexitExc_4;
            return result_6;}
          ;
          nimStrDestroy(X60Qx_14);
          nimStrDestroy(X60Qx_13);}
        XC2QXB4Qce_7: ;
        result_6.fld_1 = (*s_2).i_0;}}
    break;
    case IL64(2):
    {
      {
        if  (((NU64)((NI64)IL64(9223372036854775807))) < (*s_2).u_0) {
          {
            string_0_sysvq0asl X60Qx_15;
            {
              NU64 xX60Qh_4 = (*s_2).u_0;
              {
                nimStrWasMoved((&X60Qx_15));
                X60Qx_15 = (string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                ;
                addInt_1_sysvq0asl((&X60Qx_15), xX60Qh_4);
                returnLabelX60Qh_6: ;}}
            string_0_sysvq0asl X60Qx_16 = ampQ_3_sysvq0asl(X60Qx_15, (string_0_sysvq0asl){
              .bytes_0 = 7935469422924538110ull, .more_0 = (&strlit_0_I13633769160332625294_scaaox7jj)}
            );
            ErrorCode_0_sysvq0asl X60QcanRaise_4 = fail_0_faignbvsy1(X60Qx_16);
            if  (X60QcanRaise_4) {
              result_6.fld_0 = X60QcanRaise_4;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              nimStrDestroy(X60Qx_16);
              nimStrDestroy(X60Qx_15);
              exc_0_sysvq0asl = X60QexitExc_5;
              return result_6;}
            ;
            nimStrDestroy(X60Qx_16);
            nimStrDestroy(X60Qx_15);}}
        ;
        result_6.fld_1 = ((NI64)(*s_2).u_0);}}
    break;}
  return result_6;}
NB8 toBool_0_scaaox7jj(Scalar_0_scaaox7jj* s_3){
  NB8 result_7;
  DKind_0_dtyez3dct1 X60Qx_17 = kind_0_dtyez3dct1((*s_3).dtype_0);
  switch (X60Qx_17){
    case IL64(3):
    {
      {
        result_7 = (!((*s_3).f_0 == 0.0));}}
    break;
    case IL64(4):
    {
      {
        NB8 X60Qx_18;
        if  ((!((*s_3).f_0 == 0.0))) {
          {
            X60Qx_18 = NIM_TRUE;}}
        else {
          {
            X60Qx_18 = (!((*s_3).im_0 == 0.0));}}
        ;
        result_7 = X60Qx_18;}}
    break;
    case IL64(0):
    case IL64(1):
    {
      {
        result_7 = (!((*s_3).i_0 == ((NI64)IL64(0))));}}
    break;
    case IL64(2):
    {
      {
        result_7 = (!((*s_3).u_0 == ((NU64)0ull)));}}
    break;}
  return result_7;}
string_0_sysvq0asl dollarQ_0_scaaox7jj(Scalar_0_scaaox7jj* s_4){
  string_0_sysvq0asl result_8;
  nimStrWasMoved((&result_8));
  DKind_0_dtyez3dct1 X60Qx_19 = kind_0_dtyez3dct1((*s_4).dtype_0);
  switch (X60Qx_19){
    case IL64(3):
    {
      {
        result_8 = floatText_0_flom3a1441((*s_4).f_0);}}
    break;
    case IL64(0):
    {
      {
        string_0_sysvq0asl X60Qx_20;
        nimStrWasMoved((&X60Qx_20));
        if  ((!((*s_4).i_0 == ((NI64)IL64(0))))) {
          {
            X60Qx_20 = (string_0_sysvq0asl){
              .bytes_0 = 435762131972ull, .more_0 = NIM_NIL}
            ;}}
        else {
          {
            X60Qx_20 = (string_0_sysvq0asl){
              .bytes_0 = 111546413966853ull, .more_0 = NIM_NIL}
            ;}}
        ;
        result_8 = X60Qx_20;}}
    break;
    case IL64(1):
    {
      {
        {
          NI64 xX60Qh_7 = (*s_4).i_0;
          {
            nimStrWasMoved((&result_8));
            result_8 = (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            ;
            addInt_0_sysvq0asl((&result_8), xX60Qh_7);
            returnLabelX60Qh_9: ;}}}}
    break;
    case IL64(2):
    {
      {
        {
          NU64 xX60Qh_10 = (*s_4).u_0;
          {
            nimStrWasMoved((&result_8));
            result_8 = (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            ;
            addInt_1_sysvq0asl((&result_8), xX60Qh_10);
            returnLabelX60Qh_12: ;}}}}
    break;
    case IL64(4):
    {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_21 = complex_1_comvc20t91((*s_4).f_0, (*s_4).im_0);
        result_8 = dollarQ_0_comvc20t91(X60Qx_21);}}
    break;}
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 fit_0_scaaox7jj(Scalar_0_scaaox7jj* s_5, DType_0_dtyez3dct1 to_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 result_10;
  result_10.fld_0 = IL64(0);
  result_10.fld_1 = (Scalar_0_scaaox7jj){
    .dtype_0 = to_0, .f_0 = 0.0, .im_0 = 0.0, .i_0 = ((NI64)IL64(0)), .u_0 = ((NU64)0ull)}
  ;
  if  ((*s_5).dtype_0 == to_0) {
    {
      result_10.fld_1 = (Scalar_0_scaaox7jj){
        .dtype_0 = to_0, .f_0 = (*s_5).f_0, .im_0 = (*s_5).im_0, .i_0 = (*s_5).i_0, .u_0 = (*s_5).u_0}
      ;
      return result_10;}}
  ;
  DKind_0_dtyez3dct1 from0_0 = kind_0_dtyez3dct1((*s_5).dtype_0);
  string_0_sysvq0asl refused_0 = castRefusal_0_opsouyxpu((*s_5).dtype_0, to_0);
  NI64 X60Qx_22 = len_4_sysvq0asl(refused_0);
  if  (IL64(0) < X60Qx_22) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(refused_0);
      if  (X60QcanRaise_0) {
        result_10.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(refused_0);
        exc_0_sysvq0asl = X60QexitExc_6;
        return result_10;}
      ;}}
  ;
  DKind_0_dtyez3dct1 X60Qx_23 = kind_0_dtyez3dct1(to_0);
  switch (X60Qx_23){
    case IL64(3):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_24 = toFloat_0_scaaox7jj((&(*s_5)));
        if  (X60Qx_24.fld_0) {
          result_10.fld_0 = X60Qx_24.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(refused_0);
          exc_0_sysvq0asl = X60QexitExc_7;
          return result_10;}
        ;
        result_10.fld_1.f_0 = X60Qx_24.fld_1;}}
    break;
    case IL64(0):
    {
      {
        NI64 X60Qx_25;
        NB8 X60Qx_26;
        {
          Scalar_0_scaaox7jj* sX60Qh_13 = (&(*s_5));
          {
            DKind_0_dtyez3dct1 X60QxX60Qh_15 = kind_0_dtyez3dct1((*sX60Qh_13).dtype_0);
            switch (X60QxX60Qh_15){
              case IL64(3):
              {
                {
                  X60Qx_26 = (!((*sX60Qh_13).f_0 == 0.0));}}
              break;
              case IL64(4):
              {
                {
                  NB8 X60QxX60Qh_16;
                  if  ((!((*sX60Qh_13).f_0 == 0.0))) {
                    {
                      X60QxX60Qh_16 = NIM_TRUE;}}
                  else {
                    {
                      X60QxX60Qh_16 = (!((*sX60Qh_13).im_0 == 0.0));}}
                  ;
                  X60Qx_26 = X60QxX60Qh_16;}}
              break;
              case IL64(0):
              case IL64(1):
              {
                {
                  X60Qx_26 = (!((*sX60Qh_13).i_0 == ((NI64)IL64(0))));}}
              break;
              case IL64(2):
              {
                {
                  X60Qx_26 = (!((*sX60Qh_13).u_0 == ((NU64)0ull)));}}
              break;}
            returnLabelX60Qh_17: ;}}
        if  (X60Qx_26) {
          {
            X60Qx_25 = ((NI64)IL64(1));}}
        else {
          {
            X60Qx_25 = ((NI64)IL64(0));}}
        ;
        result_10.fld_1.i_0 = X60Qx_25;}}
    break;
    case IL64(1):
    {
      {
        NI64 lo_1 = ((NI64)IL64(0));
        NI64 hi_1 = ((NI64)IL64(0));
        NI64 X60Qx_27 = bits_0_dtyez3dct1(to_0);
        {
          {
            (*(&hi_1)) = ((NI64)IL64(9223372036854775807));
            (*(&lo_1)) = ((NI64)(IL64(-9223372036854775807) - IL64(1)));
            if  (X60Qx_27 == IL64(8)) {
              {
                (*(&hi_1)) = ((NI64)IL64(127));
                (*(&lo_1)) = ((NI64)IL64(-128));}}
            else {
              {
                if  (X60Qx_27 == IL64(16)) {
                  {
                    (*(&hi_1)) = ((NI64)IL64(32767));
                    (*(&lo_1)) = ((NI64)IL64(-32768));}}
                else {
                  {
                    if  (X60Qx_27 == IL64(32)) {
                      {
                        (*(&hi_1)) = ((NI64)IL64(2147483647));
                        (*(&lo_1)) = ((NI64)IL64(-2147483648));}}
                    ;}}
                ;}}
            ;
            returnLabelX60Qh_21: ;}}
        if  (from0_0 == IL64(3)) {
          {
            string_0_sysvq0asl X60Qdc_1 = name_0_dtyez3dct1((*s_5).dtype_0);
            string_0_sysvq0asl X60Qdc_2 = name_0_dtyez3dct1(to_0);
            NI64 X60Qx_28 = len_4_sysvq0asl(X60Qdc_1);
            NI64 X60Qx_29 = len_4_sysvq0asl(X60Qdc_2);
            string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_28 + X60Qx_29)) + IL64(20))));
            add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
              .bytes_0 = 2121986ull, .more_0 = NIM_NIL}
            );
            add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
            add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
              .bytes_0 = 6998716366793023742ull, .more_0 = (&strlit_0_I14803565864370819106_braz3ue8c)}
            );
            add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_3);
            if  (X60QcanRaise_1) {
              result_10.fld_0 = X60QcanRaise_1;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              nimStrDestroy(X60Qdc_3);
              nimStrDestroy(X60Qdc_2);
              nimStrDestroy(X60Qdc_1);
              nimStrDestroy(refused_0);
              exc_0_sysvq0asl = X60QexitExc_8;
              return result_10;}
            ;
            nimStrDestroy(X60Qdc_3);
            nimStrDestroy(X60Qdc_2);
            nimStrDestroy(X60Qdc_1);}}
        else {
          {
            if  (from0_0 == IL64(2)) {
              {
                if  (((NU64)hi_1) < (*s_5).u_0) {
                  {
                    string_0_sysvq0asl X60Qdc_4;
                    {
                      NU64 xX60Qh_22 = (*s_5).u_0;
                      {
                        nimStrWasMoved((&X60Qdc_4));
                        X60Qdc_4 = (string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        ;
                        addInt_1_sysvq0asl((&X60Qdc_4), xX60Qh_22);
                        returnLabelX60Qh_24: ;}}
                    string_0_sysvq0asl X60Qdc_5 = name_0_dtyez3dct1(to_0);
                    NI64 X60Qx_30 = len_4_sysvq0asl(X60Qdc_4);
                    NI64 X60Qx_31 = len_4_sysvq0asl(X60Qdc_5);
                    string_0_sysvq0asl X60Qdc_6 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_30 + X60Qx_31)) + IL64(14))));
                    add_2_sysvq0asl((&X60Qdc_6), X60Qdc_4);
                    add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
                      .bytes_0 = 7935469422924538110ull, .more_0 = (&strlit_0_I10248420672227897456_scaaox7jj)}
                    );
                    add_2_sysvq0asl((&X60Qdc_6), X60Qdc_5);
                    ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_6);
                    if  (X60QcanRaise_2) {
                      result_10.fld_0 = X60QcanRaise_2;
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      nimStrDestroy(X60Qdc_6);
                      nimStrDestroy(X60Qdc_5);
                      nimStrDestroy(X60Qdc_4);
                      nimStrDestroy(refused_0);
                      exc_0_sysvq0asl = X60QexitExc_9;
                      return result_10;}
                    ;
                    nimStrDestroy(X60Qdc_6);
                    nimStrDestroy(X60Qdc_5);
                    nimStrDestroy(X60Qdc_4);}}
                ;
                result_10.fld_1.i_0 = ((NI64)(*s_5).u_0);}}
            else {
              {
                if  (hi_1 < (*s_5).i_0) {
                  goto XC2QXB4Qct_1;}
                ;
                XC2QXB4Qcz_3: ;
                if  ((!((*s_5).i_0 < lo_1))) {
                  goto XC2QXB4Qce_2;}
                ;
                XC2QXB4Qct_1: ;
                {
                  string_0_sysvq0asl X60Qdc_7;
                  {
                    NI64 xX60Qh_25 = (*s_5).i_0;
                    {
                      nimStrWasMoved((&X60Qdc_7));
                      X60Qdc_7 = (string_0_sysvq0asl){
                        .bytes_0 = 0ull, .more_0 = NIM_NIL}
                      ;
                      addInt_0_sysvq0asl((&X60Qdc_7), xX60Qh_25);
                      returnLabelX60Qh_27: ;}}
                  string_0_sysvq0asl X60Qdc_8 = name_0_dtyez3dct1(to_0);
                  NI64 X60Qx_32 = len_4_sysvq0asl(X60Qdc_7);
                  NI64 X60Qx_33 = len_4_sysvq0asl(X60Qdc_8);
                  string_0_sysvq0asl X60Qdc_9 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_32 + X60Qx_33)) + IL64(14))));
                  add_2_sysvq0asl((&X60Qdc_9), X60Qdc_7);
                  add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
                    .bytes_0 = 7935469422924538110ull, .more_0 = (&strlit_0_I10248420672227897456_scaaox7jj)}
                  );
                  add_2_sysvq0asl((&X60Qdc_9), X60Qdc_8);
                  ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1(X60Qdc_9);
                  if  (X60QcanRaise_3) {
                    result_10.fld_0 = X60QcanRaise_3;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    nimStrDestroy(X60Qdc_9);
                    nimStrDestroy(X60Qdc_8);
                    nimStrDestroy(X60Qdc_7);
                    nimStrDestroy(refused_0);
                    exc_0_sysvq0asl = X60QexitExc_10;
                    return result_10;}
                  ;
                  nimStrDestroy(X60Qdc_9);
                  nimStrDestroy(X60Qdc_8);
                  nimStrDestroy(X60Qdc_7);}
                XC2QXB4Qce_2: ;
                result_10.fld_1.i_0 = (*s_5).i_0;}}
            ;}}
        ;}}
    break;
    case IL64(2):
    {
      {
        NI64 X60Qx_34 = bits_0_dtyez3dct1(to_0);
        NU64 hi_2;
        {
          {
            hi_2 = ((NU64)18446744073709551615ull);
            if  (X60Qx_34 == IL64(8)) {
              {
                hi_2 = ((NU64)255ull);}}
            else {
              {
                if  (X60Qx_34 == IL64(16)) {
                  {
                    hi_2 = ((NU64)65535ull);}}
                else {
                  {
                    if  (X60Qx_34 == IL64(32)) {
                      {
                        hi_2 = ((NU64)4294967295ull);}}
                    ;}}
                ;}}
            ;
            returnLabelX60Qh_30: ;}}
        if  (from0_0 == IL64(3)) {
          {
            string_0_sysvq0asl X60Qdc_10 = name_0_dtyez3dct1((*s_5).dtype_0);
            string_0_sysvq0asl X60Qdc_11 = name_0_dtyez3dct1(to_0);
            NI64 X60Qx_35 = len_4_sysvq0asl(X60Qdc_10);
            NI64 X60Qx_36 = len_4_sysvq0asl(X60Qdc_11);
            string_0_sysvq0asl X60Qdc_12 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_35 + X60Qx_36)) + IL64(20))));
            add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
              .bytes_0 = 2121986ull, .more_0 = NIM_NIL}
            );
            add_2_sysvq0asl((&X60Qdc_12), X60Qdc_10);
            add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
              .bytes_0 = 6998716366793023742ull, .more_0 = (&strlit_0_I14803565864370819106_braz3ue8c)}
            );
            add_2_sysvq0asl((&X60Qdc_12), X60Qdc_11);
            ErrorCode_0_sysvq0asl X60QcanRaise_4 = fail_0_faignbvsy1(X60Qdc_12);
            if  (X60QcanRaise_4) {
              result_10.fld_0 = X60QcanRaise_4;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              nimStrDestroy(X60Qdc_12);
              nimStrDestroy(X60Qdc_11);
              nimStrDestroy(X60Qdc_10);
              nimStrDestroy(refused_0);
              exc_0_sysvq0asl = X60QexitExc_11;
              return result_10;}
            ;
            nimStrDestroy(X60Qdc_12);
            nimStrDestroy(X60Qdc_11);
            nimStrDestroy(X60Qdc_10);}}
        else {
          {
            if  (from0_0 == IL64(2)) {
              {
                if  (hi_2 < (*s_5).u_0) {
                  {
                    string_0_sysvq0asl X60Qdc_13;
                    {
                      NU64 xX60Qh_31 = (*s_5).u_0;
                      {
                        nimStrWasMoved((&X60Qdc_13));
                        X60Qdc_13 = (string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        ;
                        addInt_1_sysvq0asl((&X60Qdc_13), xX60Qh_31);
                        returnLabelX60Qh_33: ;}}
                    string_0_sysvq0asl X60Qdc_14 = name_0_dtyez3dct1(to_0);
                    NI64 X60Qx_37 = len_4_sysvq0asl(X60Qdc_13);
                    NI64 X60Qx_38 = len_4_sysvq0asl(X60Qdc_14);
                    string_0_sysvq0asl X60Qdc_15 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_37 + X60Qx_38)) + IL64(14))));
                    add_2_sysvq0asl((&X60Qdc_15), X60Qdc_13);
                    add_2_sysvq0asl((&X60Qdc_15), (string_0_sysvq0asl){
                      .bytes_0 = 7935469422924538110ull, .more_0 = (&strlit_0_I10248420672227897456_scaaox7jj)}
                    );
                    add_2_sysvq0asl((&X60Qdc_15), X60Qdc_14);
                    ErrorCode_0_sysvq0asl X60QcanRaise_5 = fail_0_faignbvsy1(X60Qdc_15);
                    if  (X60QcanRaise_5) {
                      result_10.fld_0 = X60QcanRaise_5;
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      nimStrDestroy(X60Qdc_15);
                      nimStrDestroy(X60Qdc_14);
                      nimStrDestroy(X60Qdc_13);
                      nimStrDestroy(refused_0);
                      exc_0_sysvq0asl = X60QexitExc_12;
                      return result_10;}
                    ;
                    nimStrDestroy(X60Qdc_15);
                    nimStrDestroy(X60Qdc_14);
                    nimStrDestroy(X60Qdc_13);}}
                ;
                result_10.fld_1.u_0 = (*s_5).u_0;}}
            else {
              {
                if  ((*s_5).i_0 < ((NI64)IL64(0))) {
                  goto XC2QXB4Qct_4;}
                ;
                XC2QXB4Qcz_6: ;
                if  ((!(hi_2 < ((NU64)(*s_5).i_0)))) {
                  goto XC2QXB4Qce_5;}
                ;
                XC2QXB4Qct_4: ;
                {
                  string_0_sysvq0asl X60Qdc_16;
                  {
                    NI64 xX60Qh_34 = (*s_5).i_0;
                    {
                      nimStrWasMoved((&X60Qdc_16));
                      X60Qdc_16 = (string_0_sysvq0asl){
                        .bytes_0 = 0ull, .more_0 = NIM_NIL}
                      ;
                      addInt_0_sysvq0asl((&X60Qdc_16), xX60Qh_34);
                      returnLabelX60Qh_36: ;}}
                  string_0_sysvq0asl X60Qdc_17 = name_0_dtyez3dct1(to_0);
                  NI64 X60Qx_39 = len_4_sysvq0asl(X60Qdc_16);
                  NI64 X60Qx_40 = len_4_sysvq0asl(X60Qdc_17);
                  string_0_sysvq0asl X60Qdc_18 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_39 + X60Qx_40)) + IL64(14))));
                  add_2_sysvq0asl((&X60Qdc_18), X60Qdc_16);
                  add_2_sysvq0asl((&X60Qdc_18), (string_0_sysvq0asl){
                    .bytes_0 = 7935469422924538110ull, .more_0 = (&strlit_0_I10248420672227897456_scaaox7jj)}
                  );
                  add_2_sysvq0asl((&X60Qdc_18), X60Qdc_17);
                  ErrorCode_0_sysvq0asl X60QcanRaise_6 = fail_0_faignbvsy1(X60Qdc_18);
                  if  (X60QcanRaise_6) {
                    result_10.fld_0 = X60QcanRaise_6;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    nimStrDestroy(X60Qdc_18);
                    nimStrDestroy(X60Qdc_17);
                    nimStrDestroy(X60Qdc_16);
                    nimStrDestroy(refused_0);
                    exc_0_sysvq0asl = X60QexitExc_13;
                    return result_10;}
                  ;
                  nimStrDestroy(X60Qdc_18);
                  nimStrDestroy(X60Qdc_17);
                  nimStrDestroy(X60Qdc_16);}
                XC2QXB4Qce_5: ;
                result_10.fld_1.u_0 = ((NU64)(*s_5).i_0);}}
            ;}}
        ;}}
    break;
    case IL64(4):
    {
      {
        if  (from0_0 == IL64(4)) {
          {
            result_10.fld_1.f_0 = (*s_5).f_0;
            result_10.fld_1.im_0 = (*s_5).im_0;}}
        else {
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_41 = toFloat_0_scaaox7jj((&(*s_5)));
            if  (X60Qx_41.fld_0) {
              result_10.fld_0 = X60Qx_41.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              nimStrDestroy(refused_0);
              exc_0_sysvq0asl = X60QexitExc_14;
              return result_10;}
            ;
            result_10.fld_1.f_0 = X60Qx_41.fld_1;}}
        ;}}
    break;}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  nimStrDestroy(refused_0);
  exc_0_sysvq0asl = X60QexitExc_15;
  return result_10;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
