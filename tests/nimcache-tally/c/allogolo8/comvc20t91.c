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
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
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
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
static inline Complex_0_Ilfacl51_ask5c81m5 number_0_coml2yl7h1(NF64 re_0, NF64 im_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm parseFloat_0_str7j0ifg(string_0_sysvq0asl s_61);
static inline Complex_0_Ilfacl51_ask5c81m5 product_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 a_1, Complex_0_Ilfacl51_ask5c81m5 b_1, NB8 narrow_4);
static inline Complex_0_Ilfacl51_ask5c81m5 quotient_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 a_2, Complex_0_Ilfacl51_ask5c81m5 b_2, NB8 narrow_5);
static inline NF64 modulus_1_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_15, NB8 narrow_12);
extern Complex_0_Ilfacl51_ask5c81m5 exponential_1_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_16);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern string_0_sysvq0asl floatText_0_flom3a1441(NF64 x_0);
extern NC8 getQ_10_sysvq0asl(string_0_sysvq0asl s_65, NI64 i_17);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
static inline NF64 productRe_0_coml2yl7h1(NF64 ar_0, NF64 ai_0, NF64 br_0, NF64 bi_0, NB8 narrow_2);
static inline NF64 productIm_0_coml2yl7h1(NF64 ar_1, NF64 ai_1, NF64 br_1, NF64 bi_1, NB8 narrow_3);
static inline NF64 fabs_0_coml2yl7h1(NF64 x_0);
static inline NF64 toSingle_0_sincritmb(NF64 x_0);
extern NF64 hypot_1_powl74wog(NF64 x_13, NF64 y_3);
Complex_0_Ilfacl51_ask5c81m5 complex_1_comvc20t91(NF64 re_0, NF64 im_0){
  Complex_0_Ilfacl51_ask5c81m5 result_0;
  result_0 = number_0_coml2yl7h1(re_0, im_0);
  return result_0;}
Complex_0_Ilfacl51_ask5c81m5 X27Qj_0_comvc20t91(string_0_sysvq0asl digits_0){
  Complex_0_Ilfacl51_ask5c81m5 result_1;
  result_1 = number_0_coml2yl7h1(0.0, NAN);
  ErrorCode_0_sysvq0asl X60Qexc_2;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_0 = parseFloat_0_str7j0ifg(digits_0);
      if  (X60Qx_0.fld_0) {
        X60Qexc_2 = X60Qx_0.fld_0;
        goto X60Qexlab_0;}
      ;
      result_1.im_0 = X60Qx_0.fld_1;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      }}
  X60Qexend_1: ;
  return result_1;}
Complex_0_Ilfacl51_ask5c81m5 plusQ_2_comvc20t91(NF64 a_2, Complex_0_Ilfacl51_ask5c81m5 b_2){
  Complex_0_Ilfacl51_ask5c81m5 result_4;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_2;
  {
    {
      X60Qx_2 = number_0_coml2yl7h1(a_2, 0.0);
      returnLabelX60Qh_12: ;}}
  {
    {
      result_4 = number_0_coml2yl7h1(((NF64)(X60Qx_2.re_0 + b_2.re_0)), ((NF64)(X60Qx_2.im_0 + b_2.im_0)));
      returnLabelX60Qh_16: ;}}
  return result_4;}
Complex_0_Ilfacl51_ask5c81m5 plusQ_3_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 a_3, NI64 b_3){
  Complex_0_Ilfacl51_ask5c81m5 result_5;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_3;
  {
    NF64 reX60Qh_17 = ((NF64)b_3);
    {
      X60Qx_3 = number_0_coml2yl7h1(reX60Qh_17, 0.0);
      returnLabelX60Qh_20: ;}}
  {
    {
      result_5 = number_0_coml2yl7h1(((NF64)(a_3.re_0 + X60Qx_3.re_0)), ((NF64)(a_3.im_0 + X60Qx_3.im_0)));
      returnLabelX60Qh_24: ;}}
  return result_5;}
Complex_0_Ilfacl51_ask5c81m5 plusQ_4_comvc20t91(NI64 a_4, Complex_0_Ilfacl51_ask5c81m5 b_4){
  Complex_0_Ilfacl51_ask5c81m5 result_6;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_4;
  {
    NF64 reX60Qh_25 = ((NF64)a_4);
    {
      X60Qx_4 = number_0_coml2yl7h1(reX60Qh_25, 0.0);
      returnLabelX60Qh_28: ;}}
  {
    {
      result_6 = number_0_coml2yl7h1(((NF64)(X60Qx_4.re_0 + b_4.re_0)), ((NF64)(X60Qx_4.im_0 + b_4.im_0)));
      returnLabelX60Qh_32: ;}}
  return result_6;}
Complex_0_Ilfacl51_ask5c81m5 minusQ_2_comvc20t91(NF64 a_7, Complex_0_Ilfacl51_ask5c81m5 b_7){
  Complex_0_Ilfacl51_ask5c81m5 result_9;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_6;
  {
    {
      X60Qx_6 = number_0_coml2yl7h1(a_7, 0.0);
      returnLabelX60Qh_44: ;}}
  {
    {
      result_9 = number_0_coml2yl7h1(((NF64)(X60Qx_6.re_0 - b_7.re_0)), ((NF64)(X60Qx_6.im_0 - b_7.im_0)));
      returnLabelX60Qh_48: ;}}
  return result_9;}
Complex_0_Ilfacl51_ask5c81m5 minusQ_3_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 a_8, NI64 b_8){
  Complex_0_Ilfacl51_ask5c81m5 result_10;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_7;
  {
    NF64 reX60Qh_49 = ((NF64)b_8);
    {
      X60Qx_7 = number_0_coml2yl7h1(reX60Qh_49, 0.0);
      returnLabelX60Qh_52: ;}}
  {
    {
      result_10 = number_0_coml2yl7h1(((NF64)(a_8.re_0 - X60Qx_7.re_0)), ((NF64)(a_8.im_0 - X60Qx_7.im_0)));
      returnLabelX60Qh_56: ;}}
  return result_10;}
Complex_0_Ilfacl51_ask5c81m5 minusQ_4_comvc20t91(NI64 a_9, Complex_0_Ilfacl51_ask5c81m5 b_9){
  Complex_0_Ilfacl51_ask5c81m5 result_11;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_8;
  {
    NF64 reX60Qh_57 = ((NF64)a_9);
    {
      X60Qx_8 = number_0_coml2yl7h1(reX60Qh_57, 0.0);
      returnLabelX60Qh_60: ;}}
  {
    {
      result_11 = number_0_coml2yl7h1(((NF64)(X60Qx_8.re_0 - b_9.re_0)), ((NF64)(X60Qx_8.im_0 - b_9.im_0)));
      returnLabelX60Qh_64: ;}}
  return result_11;}
Complex_0_Ilfacl51_ask5c81m5 minusQ_5_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 a_10){
  Complex_0_Ilfacl51_ask5c81m5 result_12;
  result_12 = number_0_coml2yl7h1(((NF64)- a_10.re_0), ((NF64)- a_10.im_0));
  return result_12;}
Complex_0_Ilfacl51_ask5c81m5 starQ_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 a_11, Complex_0_Ilfacl51_ask5c81m5 b_10){
  Complex_0_Ilfacl51_ask5c81m5 result_13;
  result_13 = product_0_coml2yl7h1(a_11, b_10, NIM_FALSE);
  return result_13;}
Complex_0_Ilfacl51_ask5c81m5 starQ_1_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 a_12, NF64 b_11){
  Complex_0_Ilfacl51_ask5c81m5 result_14;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_9;
  {
    {
      X60Qx_9 = number_0_coml2yl7h1(b_11, 0.0);
      returnLabelX60Qh_68: ;}}
  {
    {
      result_14 = product_0_coml2yl7h1(a_12, X60Qx_9, NIM_FALSE);
      returnLabelX60Qh_72: ;}}
  return result_14;}
Complex_0_Ilfacl51_ask5c81m5 starQ_2_comvc20t91(NF64 a_13, Complex_0_Ilfacl51_ask5c81m5 b_12){
  Complex_0_Ilfacl51_ask5c81m5 result_15;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_10;
  {
    {
      X60Qx_10 = number_0_coml2yl7h1(a_13, 0.0);
      returnLabelX60Qh_76: ;}}
  {
    {
      result_15 = product_0_coml2yl7h1(X60Qx_10, b_12, NIM_FALSE);
      returnLabelX60Qh_80: ;}}
  return result_15;}
Complex_0_Ilfacl51_ask5c81m5 starQ_3_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 a_14, NI64 b_13){
  Complex_0_Ilfacl51_ask5c81m5 result_16;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_11;
  {
    NF64 reX60Qh_81 = ((NF64)b_13);
    {
      X60Qx_11 = number_0_coml2yl7h1(reX60Qh_81, 0.0);
      returnLabelX60Qh_84: ;}}
  {
    {
      result_16 = product_0_coml2yl7h1(a_14, X60Qx_11, NIM_FALSE);
      returnLabelX60Qh_88: ;}}
  return result_16;}
Complex_0_Ilfacl51_ask5c81m5 starQ_4_comvc20t91(NI64 a_15, Complex_0_Ilfacl51_ask5c81m5 b_14){
  Complex_0_Ilfacl51_ask5c81m5 result_17;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_12;
  {
    NF64 reX60Qh_89 = ((NF64)a_15);
    {
      X60Qx_12 = number_0_coml2yl7h1(reX60Qh_89, 0.0);
      returnLabelX60Qh_92: ;}}
  {
    {
      result_17 = product_0_coml2yl7h1(X60Qx_12, b_14, NIM_FALSE);
      returnLabelX60Qh_96: ;}}
  return result_17;}
Complex_0_Ilfacl51_ask5c81m5 slashQ_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 a_16, Complex_0_Ilfacl51_ask5c81m5 b_15){
  Complex_0_Ilfacl51_ask5c81m5 result_18;
  result_18 = quotient_0_coml2yl7h1(a_16, b_15, NIM_FALSE);
  return result_18;}
Complex_0_Ilfacl51_ask5c81m5 slashQ_4_comvc20t91(NI64 a_20, Complex_0_Ilfacl51_ask5c81m5 b_19){
  Complex_0_Ilfacl51_ask5c81m5 result_22;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_16;
  {
    NF64 reX60Qh_121 = ((NF64)a_20);
    {
      X60Qx_16 = number_0_coml2yl7h1(reX60Qh_121, 0.0);
      returnLabelX60Qh_124: ;}}
  {
    {
      result_22 = quotient_0_coml2yl7h1(X60Qx_16, b_19, NIM_FALSE);
      returnLabelX60Qh_128: ;}}
  return result_22;}
NB8 eqQ_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 a_21, Complex_0_Ilfacl51_ask5c81m5 b_20){
  NB8 result_23;
  NB8 X60Qx_17;
  if  (a_21.re_0 == b_20.re_0) {
    {
      X60Qx_17 = (a_21.im_0 == b_20.im_0);}}
  else {
    {
      X60Qx_17 = NIM_FALSE;}}
  ;
  result_23 = X60Qx_17;
  return result_23;}
NF64 abs_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 z_0){
  NF64 result_24;
  result_24 = modulus_1_coml2yl7h1(z_0, NIM_FALSE);
  return result_24;}
Complex_0_Ilfacl51_ask5c81m5 conj_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 z_1){
  Complex_0_Ilfacl51_ask5c81m5 result_25;
  result_25 = number_0_coml2yl7h1(z_1.re_0, ((NF64)- z_1.im_0));
  return result_25;}
Complex_0_Ilfacl51_ask5c81m5 exp_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 z_2){
  Complex_0_Ilfacl51_ask5c81m5 result_26;
  result_26 = exponential_1_coml2yl7h1(z_2);
  return result_26;}
string_0_sysvq0asl dollarQ_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 z_3){
  string_0_sysvq0asl result_27;
  nimStrWasMoved((&result_27));
  string_0_sysvq0asl im_1 = floatText_0_flom3a1441(z_3.im_0);
  string_0_sysvq0asl X60Qdc_1 = floatText_0_flom3a1441(z_3.re_0);
  string_0_sysvq0asl X60Qx_18;
  nimStrWasMoved((&X60Qx_18));
  NC8 X60Qx_19 = getQ_10_sysvq0asl(im_1, IL64(0));
  if  (X60Qx_19 == (NC8)'-') {
    {
      X60Qx_18 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      ;}}
  else {
    {
      X60Qx_18 = (string_0_sysvq0asl){
        .bytes_0 = 11009ull, .more_0 = NIM_NIL}
      ;}}
  ;
  string_0_sysvq0asl X60Qdc_2 = X60Qx_18;
  NI64 X60Qx_20 = len_4_sysvq0asl(X60Qdc_1);
  NI64 X60Qx_21 = len_4_sysvq0asl(X60Qdc_2);
  NI64 X60Qx_22 = len_4_sysvq0asl(im_1);
  string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_20 + X60Qx_21)) + X60Qx_22)));
  add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
  add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
  add_2_sysvq0asl((&X60Qdc_3), im_1);
  result_27 = ampQ_3_sysvq0asl(X60Qdc_3, (string_0_sysvq0asl){
    .bytes_0 = 27137ull, .more_0 = NIM_NIL}
  );
  nimStrDestroy(X60Qdc_3);
  nimStrDestroy(X60Qdc_2);
  nimStrDestroy(X60Qdc_1);
  nimStrDestroy(im_1);
  return result_27;}
static inline Complex_0_Ilfacl51_ask5c81m5 number_0_coml2yl7h1(NF64 re_0, NF64 im_0){
  Complex_0_Ilfacl51_ask5c81m5 result_0;
  result_0 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = re_0, .im_0 = im_0}
  ;
  return result_0;}
static inline Complex_0_Ilfacl51_ask5c81m5 product_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 a_1, Complex_0_Ilfacl51_ask5c81m5 b_1, NB8 narrow_4){
  Complex_0_Ilfacl51_ask5c81m5 result_10;
  NF64 X60Qx_27 = productRe_0_coml2yl7h1(a_1.re_0, a_1.im_0, b_1.re_0, b_1.im_0, narrow_4);
  NF64 X60Qx_28 = productIm_0_coml2yl7h1(a_1.re_0, a_1.im_0, b_1.re_0, b_1.im_0, narrow_4);
  result_10 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = X60Qx_27, .im_0 = X60Qx_28}
  ;
  return result_10;}
static inline Complex_0_Ilfacl51_ask5c81m5 quotient_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 a_2, Complex_0_Ilfacl51_ask5c81m5 b_2, NB8 narrow_5){
  Complex_0_Ilfacl51_ask5c81m5 result_11;
  NF64 br_2 = fabs_0_coml2yl7h1(b_2.re_0);
  NF64 bi_2 = fabs_0_coml2yl7h1(b_2.im_0);
  if  (bi_2 <= br_2) {
    {
      if  ((!(br_2 == 0.0))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      if  ((!(bi_2 == 0.0))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        NF64 X60Qx_29;
        if  (narrow_5) {
          {
            NF64 X60Qx_30 = toSingle_0_sincritmb(((NF64)(a_2.re_0 / br_2)));
            X60Qx_29 = X60Qx_30;}}
        else {
          {
            X60Qx_29 = ((NF64)(a_2.re_0 / br_2));}}
        ;
        NF64 X60Qx_31;
        if  (narrow_5) {
          {
            NF64 X60Qx_32 = toSingle_0_sincritmb(((NF64)(a_2.im_0 / bi_2)));
            X60Qx_31 = X60Qx_32;}}
        else {
          {
            X60Qx_31 = ((NF64)(a_2.im_0 / bi_2));}}
        ;
        result_11 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = X60Qx_29, .im_0 = X60Qx_31}
        ;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        NF64 X60Qx_33;
        if  (narrow_5) {
          {
            NF64 X60Qx_34 = toSingle_0_sincritmb(((NF64)(b_2.im_0 / b_2.re_0)));
            X60Qx_33 = X60Qx_34;}}
        else {
          {
            X60Qx_33 = ((NF64)(b_2.im_0 / b_2.re_0));}}
        ;
        NF64 ratio_0 = X60Qx_33;
        NF64 X60Qx_35;
        if  (narrow_5) {
          {
            NF64 X60Qx_36;
            if  (narrow_5) {
              {
                NF64 X60Qx_37;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_38 = toSingle_0_sincritmb(((NF64)(b_2.im_0 * ratio_0)));
                    X60Qx_37 = X60Qx_38;}}
                else {
                  {
                    X60Qx_37 = ((NF64)(b_2.im_0 * ratio_0));}}
                ;
                NF64 X60Qx_39 = toSingle_0_sincritmb(((NF64)(b_2.re_0 + X60Qx_37)));
                X60Qx_36 = X60Qx_39;}}
            else {
              {
                NF64 X60Qx_40;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_41 = toSingle_0_sincritmb(((NF64)(b_2.im_0 * ratio_0)));
                    X60Qx_40 = X60Qx_41;}}
                else {
                  {
                    X60Qx_40 = ((NF64)(b_2.im_0 * ratio_0));}}
                ;
                X60Qx_36 = ((NF64)(b_2.re_0 + X60Qx_40));}}
            ;
            NF64 X60Qx_42 = toSingle_0_sincritmb(((NF64)(1.0 / X60Qx_36)));
            X60Qx_35 = X60Qx_42;}}
        else {
          {
            NF64 X60Qx_43;
            if  (narrow_5) {
              {
                NF64 X60Qx_44;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_45 = toSingle_0_sincritmb(((NF64)(b_2.im_0 * ratio_0)));
                    X60Qx_44 = X60Qx_45;}}
                else {
                  {
                    X60Qx_44 = ((NF64)(b_2.im_0 * ratio_0));}}
                ;
                NF64 X60Qx_46 = toSingle_0_sincritmb(((NF64)(b_2.re_0 + X60Qx_44)));
                X60Qx_43 = X60Qx_46;}}
            else {
              {
                NF64 X60Qx_47;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_48 = toSingle_0_sincritmb(((NF64)(b_2.im_0 * ratio_0)));
                    X60Qx_47 = X60Qx_48;}}
                else {
                  {
                    X60Qx_47 = ((NF64)(b_2.im_0 * ratio_0));}}
                ;
                X60Qx_43 = ((NF64)(b_2.re_0 + X60Qx_47));}}
            ;
            X60Qx_35 = ((NF64)(1.0 / X60Qx_43));}}
        ;
        NF64 scale_0 = X60Qx_35;
        NF64 X60Qx_49;
        if  (narrow_5) {
          {
            NF64 X60Qx_50;
            if  (narrow_5) {
              {
                NF64 X60Qx_51;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_52 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_0)));
                    X60Qx_51 = X60Qx_52;}}
                else {
                  {
                    X60Qx_51 = ((NF64)(a_2.im_0 * ratio_0));}}
                ;
                NF64 X60Qx_53 = toSingle_0_sincritmb(((NF64)(a_2.re_0 + X60Qx_51)));
                X60Qx_50 = X60Qx_53;}}
            else {
              {
                NF64 X60Qx_54;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_55 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_0)));
                    X60Qx_54 = X60Qx_55;}}
                else {
                  {
                    X60Qx_54 = ((NF64)(a_2.im_0 * ratio_0));}}
                ;
                X60Qx_50 = ((NF64)(a_2.re_0 + X60Qx_54));}}
            ;
            NF64 X60Qx_56 = toSingle_0_sincritmb(((NF64)(X60Qx_50 * scale_0)));
            X60Qx_49 = X60Qx_56;}}
        else {
          {
            NF64 X60Qx_57;
            if  (narrow_5) {
              {
                NF64 X60Qx_58;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_59 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_0)));
                    X60Qx_58 = X60Qx_59;}}
                else {
                  {
                    X60Qx_58 = ((NF64)(a_2.im_0 * ratio_0));}}
                ;
                NF64 X60Qx_60 = toSingle_0_sincritmb(((NF64)(a_2.re_0 + X60Qx_58)));
                X60Qx_57 = X60Qx_60;}}
            else {
              {
                NF64 X60Qx_61;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_62 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_0)));
                    X60Qx_61 = X60Qx_62;}}
                else {
                  {
                    X60Qx_61 = ((NF64)(a_2.im_0 * ratio_0));}}
                ;
                X60Qx_57 = ((NF64)(a_2.re_0 + X60Qx_61));}}
            ;
            X60Qx_49 = ((NF64)(X60Qx_57 * scale_0));}}
        ;
        NF64 X60Qx_63;
        if  (narrow_5) {
          {
            NF64 X60Qx_64;
            if  (narrow_5) {
              {
                NF64 X60Qx_65;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_66 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_0)));
                    X60Qx_65 = X60Qx_66;}}
                else {
                  {
                    X60Qx_65 = ((NF64)(a_2.re_0 * ratio_0));}}
                ;
                NF64 X60Qx_67 = toSingle_0_sincritmb(((NF64)(a_2.im_0 - X60Qx_65)));
                X60Qx_64 = X60Qx_67;}}
            else {
              {
                NF64 X60Qx_68;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_69 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_0)));
                    X60Qx_68 = X60Qx_69;}}
                else {
                  {
                    X60Qx_68 = ((NF64)(a_2.re_0 * ratio_0));}}
                ;
                X60Qx_64 = ((NF64)(a_2.im_0 - X60Qx_68));}}
            ;
            NF64 X60Qx_70 = toSingle_0_sincritmb(((NF64)(X60Qx_64 * scale_0)));
            X60Qx_63 = X60Qx_70;}}
        else {
          {
            NF64 X60Qx_71;
            if  (narrow_5) {
              {
                NF64 X60Qx_72;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_73 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_0)));
                    X60Qx_72 = X60Qx_73;}}
                else {
                  {
                    X60Qx_72 = ((NF64)(a_2.re_0 * ratio_0));}}
                ;
                NF64 X60Qx_74 = toSingle_0_sincritmb(((NF64)(a_2.im_0 - X60Qx_72)));
                X60Qx_71 = X60Qx_74;}}
            else {
              {
                NF64 X60Qx_75;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_76 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_0)));
                    X60Qx_75 = X60Qx_76;}}
                else {
                  {
                    X60Qx_75 = ((NF64)(a_2.re_0 * ratio_0));}}
                ;
                X60Qx_71 = ((NF64)(a_2.im_0 - X60Qx_75));}}
            ;
            X60Qx_63 = ((NF64)(X60Qx_71 * scale_0));}}
        ;
        result_11 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = X60Qx_49, .im_0 = X60Qx_63}
        ;}
      XC2QXB4Qce_2: ;}}
  else {
    {
      NF64 X60Qx_77;
      if  (narrow_5) {
        {
          NF64 X60Qx_78 = toSingle_0_sincritmb(((NF64)(b_2.re_0 / b_2.im_0)));
          X60Qx_77 = X60Qx_78;}}
      else {
        {
          X60Qx_77 = ((NF64)(b_2.re_0 / b_2.im_0));}}
      ;
      NF64 ratio_1 = X60Qx_77;
      NF64 X60Qx_79;
      if  (narrow_5) {
        {
          NF64 X60Qx_80;
          if  (narrow_5) {
            {
              NF64 X60Qx_81;
              if  (narrow_5) {
                {
                  NF64 X60Qx_82 = toSingle_0_sincritmb(((NF64)(b_2.re_0 * ratio_1)));
                  X60Qx_81 = X60Qx_82;}}
              else {
                {
                  X60Qx_81 = ((NF64)(b_2.re_0 * ratio_1));}}
              ;
              NF64 X60Qx_83 = toSingle_0_sincritmb(((NF64)(b_2.im_0 + X60Qx_81)));
              X60Qx_80 = X60Qx_83;}}
          else {
            {
              NF64 X60Qx_84;
              if  (narrow_5) {
                {
                  NF64 X60Qx_85 = toSingle_0_sincritmb(((NF64)(b_2.re_0 * ratio_1)));
                  X60Qx_84 = X60Qx_85;}}
              else {
                {
                  X60Qx_84 = ((NF64)(b_2.re_0 * ratio_1));}}
              ;
              X60Qx_80 = ((NF64)(b_2.im_0 + X60Qx_84));}}
          ;
          NF64 X60Qx_86 = toSingle_0_sincritmb(((NF64)(1.0 / X60Qx_80)));
          X60Qx_79 = X60Qx_86;}}
      else {
        {
          NF64 X60Qx_87;
          if  (narrow_5) {
            {
              NF64 X60Qx_88;
              if  (narrow_5) {
                {
                  NF64 X60Qx_89 = toSingle_0_sincritmb(((NF64)(b_2.re_0 * ratio_1)));
                  X60Qx_88 = X60Qx_89;}}
              else {
                {
                  X60Qx_88 = ((NF64)(b_2.re_0 * ratio_1));}}
              ;
              NF64 X60Qx_90 = toSingle_0_sincritmb(((NF64)(b_2.im_0 + X60Qx_88)));
              X60Qx_87 = X60Qx_90;}}
          else {
            {
              NF64 X60Qx_91;
              if  (narrow_5) {
                {
                  NF64 X60Qx_92 = toSingle_0_sincritmb(((NF64)(b_2.re_0 * ratio_1)));
                  X60Qx_91 = X60Qx_92;}}
              else {
                {
                  X60Qx_91 = ((NF64)(b_2.re_0 * ratio_1));}}
              ;
              X60Qx_87 = ((NF64)(b_2.im_0 + X60Qx_91));}}
          ;
          X60Qx_79 = ((NF64)(1.0 / X60Qx_87));}}
      ;
      NF64 scale_1 = X60Qx_79;
      NF64 X60Qx_93;
      if  (narrow_5) {
        {
          NF64 X60Qx_94;
          if  (narrow_5) {
            {
              NF64 X60Qx_95;
              if  (narrow_5) {
                {
                  NF64 X60Qx_96 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_1)));
                  X60Qx_95 = X60Qx_96;}}
              else {
                {
                  X60Qx_95 = ((NF64)(a_2.re_0 * ratio_1));}}
              ;
              NF64 X60Qx_97 = toSingle_0_sincritmb(((NF64)(X60Qx_95 + a_2.im_0)));
              X60Qx_94 = X60Qx_97;}}
          else {
            {
              NF64 X60Qx_98;
              if  (narrow_5) {
                {
                  NF64 X60Qx_99 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_1)));
                  X60Qx_98 = X60Qx_99;}}
              else {
                {
                  X60Qx_98 = ((NF64)(a_2.re_0 * ratio_1));}}
              ;
              X60Qx_94 = ((NF64)(X60Qx_98 + a_2.im_0));}}
          ;
          NF64 X60Qx_100 = toSingle_0_sincritmb(((NF64)(X60Qx_94 * scale_1)));
          X60Qx_93 = X60Qx_100;}}
      else {
        {
          NF64 X60Qx_101;
          if  (narrow_5) {
            {
              NF64 X60Qx_102;
              if  (narrow_5) {
                {
                  NF64 X60Qx_103 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_1)));
                  X60Qx_102 = X60Qx_103;}}
              else {
                {
                  X60Qx_102 = ((NF64)(a_2.re_0 * ratio_1));}}
              ;
              NF64 X60Qx_104 = toSingle_0_sincritmb(((NF64)(X60Qx_102 + a_2.im_0)));
              X60Qx_101 = X60Qx_104;}}
          else {
            {
              NF64 X60Qx_105;
              if  (narrow_5) {
                {
                  NF64 X60Qx_106 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_1)));
                  X60Qx_105 = X60Qx_106;}}
              else {
                {
                  X60Qx_105 = ((NF64)(a_2.re_0 * ratio_1));}}
              ;
              X60Qx_101 = ((NF64)(X60Qx_105 + a_2.im_0));}}
          ;
          X60Qx_93 = ((NF64)(X60Qx_101 * scale_1));}}
      ;
      NF64 X60Qx_107;
      if  (narrow_5) {
        {
          NF64 X60Qx_108;
          if  (narrow_5) {
            {
              NF64 X60Qx_109;
              if  (narrow_5) {
                {
                  NF64 X60Qx_110 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_1)));
                  X60Qx_109 = X60Qx_110;}}
              else {
                {
                  X60Qx_109 = ((NF64)(a_2.im_0 * ratio_1));}}
              ;
              NF64 X60Qx_111 = toSingle_0_sincritmb(((NF64)(X60Qx_109 - a_2.re_0)));
              X60Qx_108 = X60Qx_111;}}
          else {
            {
              NF64 X60Qx_112;
              if  (narrow_5) {
                {
                  NF64 X60Qx_113 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_1)));
                  X60Qx_112 = X60Qx_113;}}
              else {
                {
                  X60Qx_112 = ((NF64)(a_2.im_0 * ratio_1));}}
              ;
              X60Qx_108 = ((NF64)(X60Qx_112 - a_2.re_0));}}
          ;
          NF64 X60Qx_114 = toSingle_0_sincritmb(((NF64)(X60Qx_108 * scale_1)));
          X60Qx_107 = X60Qx_114;}}
      else {
        {
          NF64 X60Qx_115;
          if  (narrow_5) {
            {
              NF64 X60Qx_116;
              if  (narrow_5) {
                {
                  NF64 X60Qx_117 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_1)));
                  X60Qx_116 = X60Qx_117;}}
              else {
                {
                  X60Qx_116 = ((NF64)(a_2.im_0 * ratio_1));}}
              ;
              NF64 X60Qx_118 = toSingle_0_sincritmb(((NF64)(X60Qx_116 - a_2.re_0)));
              X60Qx_115 = X60Qx_118;}}
          else {
            {
              NF64 X60Qx_119;
              if  (narrow_5) {
                {
                  NF64 X60Qx_120 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_1)));
                  X60Qx_119 = X60Qx_120;}}
              else {
                {
                  X60Qx_119 = ((NF64)(a_2.im_0 * ratio_1));}}
              ;
              X60Qx_115 = ((NF64)(X60Qx_119 - a_2.re_0));}}
          ;
          X60Qx_107 = ((NF64)(X60Qx_115 * scale_1));}}
      ;
      result_11 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = X60Qx_93, .im_0 = X60Qx_107}
      ;}}
  ;
  return result_11;}
static inline NF64 modulus_1_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_15, NB8 narrow_12){
  NF64 result_35;
  {
    NF64 reX60Qh_40 = z_15.re_0;
    NF64 imX60Qh_41 = z_15.im_0;
    {
      {
        NB8 X60QxX60Qh_44;
        {
          {
            if  (reX60Qh_40 == INF) {
              {
                X60QxX60Qh_44 = NIM_TRUE;}}
            else {
              {
                X60QxX60Qh_44 = (reX60Qh_40 == ((NF64)- INF));}}
            ;
            returnLabelX60Qh_57: ;}}
        if  (X60QxX60Qh_44) {
          {
            goto X60QLX60Qh_46;}}
        ;
        {
          NB8 X60QxX60Qh_45;
          {
            {
              if  (imX60Qh_41 == INF) {
                {
                  X60QxX60Qh_45 = NIM_TRUE;}}
              else {
                {
                  X60QxX60Qh_45 = (imX60Qh_41 == ((NF64)- INF));}}
              ;
              returnLabelX60Qh_61: ;}}
          if  ((!X60QxX60Qh_45)) {
            {
              goto X60QLX60Qh_47;}}
          ;}
        X60QLX60Qh_46: ;
        result_35 = INF;}
      goto X60QLX60Qh_52;
      X60QLX60Qh_47: ;
      {
        NF64 X60QxX60Qh_48;
        if  (narrow_12) {
          {
            NF64 X60QxX60Qh_49 = hypot_1_powl74wog(reX60Qh_40, imX60Qh_41);
            NF64 X60QxX60Qh_50 = toSingle_0_sincritmb(X60QxX60Qh_49);
            X60QxX60Qh_48 = X60QxX60Qh_50;}}
        else {
          {
            NF64 X60QxX60Qh_51 = hypot_1_powl74wog(reX60Qh_40, imX60Qh_41);
            X60QxX60Qh_48 = X60QxX60Qh_51;}}
        ;
        result_35 = X60QxX60Qh_48;}
      X60QLX60Qh_52: ;
      returnLabelX60Qh_53: ;}}
  return result_35;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline NF64 productRe_0_coml2yl7h1(NF64 ar_0, NF64 ai_0, NF64 br_0, NF64 bi_0, NB8 narrow_2){
  NF64 result_8;
  NF64 X60Qx_7;
  if  (narrow_2) {
    {
      NF64 X60Qx_8;
      if  (narrow_2) {
        {
          NF64 X60Qx_9 = toSingle_0_sincritmb(((NF64)(ar_0 * br_0)));
          X60Qx_8 = X60Qx_9;}}
      else {
        {
          X60Qx_8 = ((NF64)(ar_0 * br_0));}}
      ;
      NF64 X60Qx_10;
      if  (narrow_2) {
        {
          NF64 X60Qx_11 = toSingle_0_sincritmb(((NF64)(ai_0 * bi_0)));
          X60Qx_10 = X60Qx_11;}}
      else {
        {
          X60Qx_10 = ((NF64)(ai_0 * bi_0));}}
      ;
      NF64 X60Qx_12 = toSingle_0_sincritmb(((NF64)(X60Qx_8 - X60Qx_10)));
      X60Qx_7 = X60Qx_12;}}
  else {
    {
      NF64 X60Qx_13;
      if  (narrow_2) {
        {
          NF64 X60Qx_14 = toSingle_0_sincritmb(((NF64)(ar_0 * br_0)));
          X60Qx_13 = X60Qx_14;}}
      else {
        {
          X60Qx_13 = ((NF64)(ar_0 * br_0));}}
      ;
      NF64 X60Qx_15;
      if  (narrow_2) {
        {
          NF64 X60Qx_16 = toSingle_0_sincritmb(((NF64)(ai_0 * bi_0)));
          X60Qx_15 = X60Qx_16;}}
      else {
        {
          X60Qx_15 = ((NF64)(ai_0 * bi_0));}}
      ;
      X60Qx_7 = ((NF64)(X60Qx_13 - X60Qx_15));}}
  ;
  result_8 = X60Qx_7;
  return result_8;}
static inline NF64 productIm_0_coml2yl7h1(NF64 ar_1, NF64 ai_1, NF64 br_1, NF64 bi_1, NB8 narrow_3){
  NF64 result_9;
  NF64 X60Qx_17;
  if  (narrow_3) {
    {
      NF64 X60Qx_18;
      if  (narrow_3) {
        {
          NF64 X60Qx_19 = toSingle_0_sincritmb(((NF64)(ar_1 * bi_1)));
          X60Qx_18 = X60Qx_19;}}
      else {
        {
          X60Qx_18 = ((NF64)(ar_1 * bi_1));}}
      ;
      NF64 X60Qx_20;
      if  (narrow_3) {
        {
          NF64 X60Qx_21 = toSingle_0_sincritmb(((NF64)(ai_1 * br_1)));
          X60Qx_20 = X60Qx_21;}}
      else {
        {
          X60Qx_20 = ((NF64)(ai_1 * br_1));}}
      ;
      NF64 X60Qx_22 = toSingle_0_sincritmb(((NF64)(X60Qx_18 + X60Qx_20)));
      X60Qx_17 = X60Qx_22;}}
  else {
    {
      NF64 X60Qx_23;
      if  (narrow_3) {
        {
          NF64 X60Qx_24 = toSingle_0_sincritmb(((NF64)(ar_1 * bi_1)));
          X60Qx_23 = X60Qx_24;}}
      else {
        {
          X60Qx_23 = ((NF64)(ar_1 * bi_1));}}
      ;
      NF64 X60Qx_25;
      if  (narrow_3) {
        {
          NF64 X60Qx_26 = toSingle_0_sincritmb(((NF64)(ai_1 * br_1)));
          X60Qx_25 = X60Qx_26;}}
      else {
        {
          X60Qx_25 = ((NF64)(ai_1 * br_1));}}
      ;
      X60Qx_17 = ((NF64)(X60Qx_23 + X60Qx_25));}}
  ;
  result_9 = X60Qx_17;
  return result_9;}
static inline NF64 fabs_0_coml2yl7h1(NF64 x_0){
  NF64 result_1;
  NF64 X60Qx_0;
  if  (x_0 < 0.0) {
    {
      X60Qx_0 = ((NF64)- x_0);}}
  else {
    {
      if  (x_0 == 0.0) {
        {
          X60Qx_0 = 0.0;}}
      else {
        {
          X60Qx_0 = x_0;}}
      ;}}
  ;
  result_1 = X60Qx_0;
  return result_1;}
static inline NF64 toSingle_0_sincritmb(NF64 x_0){
  NF64 result_0;
  result_0 = ((NF64)((NF32)x_0));
  return result_0;}
