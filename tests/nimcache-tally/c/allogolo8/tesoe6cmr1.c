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
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Pair_0_opt6oz4ft1 Pair_0_opt6oz4ft1;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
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
typedef NU8 Why_0_opt6oz4ft1;

#define walking_0_opt6oz4ft1 ((NU8)IL64(0))
#define slope_0_opt6oz4ft1 ((NU8)IL64(1))
#define loss_0_opt6oz4ft1 ((NU8)IL64(2))
#define steps_0_opt6oz4ft1 ((NU8)IL64(3))
#define looks_0_opt6oz4ft1 ((NU8)IL64(4))
#define stuck_0_opt6oz4ft1 ((NU8)IL64(5))
#define lost_0_opt6oz4ft1 ((NU8)IL64(6))
typedef struct seq_0_Itlwv63_opt6oz4ft1{
  NI64 len_0;
  Pair_0_opt6oz4ft1* data_0;}
seq_0_Itlwv63_opt6oz4ft1;
typedef struct Search_0_seacgtqit{
  NF64 t_0;
  NB8 done_0;
  NB8 bracketed_0;
  NB8 second_0;
  NF64 v0_0;
  NF64 slope0_0;
  NF64 near_0;
  NF64 nearV_0;
  NF64 nearSlope_0;
  NF64 far_0;
  NF64 farV_0;
  NF64 farSlope_0;
  NF64 low_0;
  NF64 high_0;
  NF64 width_0;
  NF64 oldWidth_0;
  NF64 wall_0;}
Search_0_seacgtqit;
typedef struct Descent_0_opt6oz4ft1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0;
  NF64 fun_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* jac_0;
  NI64 nit_0;
  NI64 nfev_0;
  Why_0_opt6oz4ft1 why_0;
  NF64 gtol_0;
  NF64 ftol_0;
  NI64 maxiter_0;
  NI64 maxcor_0;
  NI64 maxls_0;
  NI64 maxfun_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x0_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* jac0_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* d_0;
  NF64 fun0_0;
  NF64 slope0_0;
  seq_0_Itlwv63_opt6oz4ft1 memory_0;
  Search_0_seacgtqit search_0;
  NI64 tries_0;}
Descent_0_opt6oz4ft1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  Descent_0_opt6oz4ft1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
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
typedef struct X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  NF64 fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
typedef NU8 IndexKind_0_braz3ue8c;

#define ikOne_0_braz3ue8c ((NU8)IL64(0))
#define ikRange_0_braz3ue8c ((NU8)IL64(1))
#define ikWhole_0_braz3ue8c ((NU8)IL64(2))
#define ikNewAxis_0_braz3ue8c ((NU8)IL64(3))
#define ikRest_0_braz3ue8c ((NU8)IL64(4))
#define ikArray_0_braz3ue8c ((NU8)IL64(5))
typedef NU8 IndexWay_0_braz3ue8c;

#define wayAlone_0_braz3ue8c ((NU8)IL64(0))
#define wayPairs_0_braz3ue8c ((NU8)IL64(1))
#define wayBlock_0_braz3ue8c ((NU8)IL64(2))
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
typedef struct Index_0_braz3ue8c{
  IndexKind_0_braz3ue8c kind_0;
  NI64 first_0;
  NI64 last_0;
  NI64 step_0;
  NB8 firstFromEnd_0;
  NB8 lastFromEnd_0;
  NB8 firstOpen_0;
  NB8 lastOpen_0;
  IndexWay_0_braz3ue8c way_0;
  seq_0_I2o7qlg1_ans73xenm by_0;}
Index_0_braz3ue8c;
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm{
  Index_0_braz3ue8c a[IL64(1)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm;
typedef struct X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1{
  NF64 fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5{
  NF64 a[IL64(2)];}
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
typedef struct X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  Descent_0_opt6oz4ft1 fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAarrayAfS64ZS1_ask8eew22{
  NF64 a[IL64(1)];}
X60Qt_0_IAarrayAfS64ZS1_ask8eew22;
typedef struct ArrayError_Obj_0_faignbvsy1{
  Exception_0_sysvq0asl Q;}
ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22{
  NI r_00;
  ArrayError_Obj_0_faignbvsy1 d_00;}
X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(Exception_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1SEAnimcallZAfalseZAR51_ask8eew22)(ArrayError_Obj_0_faignbvsy1*);
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
typedef struct seq_0_Ijmiee61_con0ljxz8{
  NI64 len_0;
  NU64* data_0;}
seq_0_Ijmiee61_con0ljxz8;
typedef struct RefArray_0_ref3e1grm1{
  string_0_sysvq0asl dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
RefArray_0_ref3e1grm1;
typedef struct RefCase_0_ref3e1grm1{
  string_0_sysvq0asl function_0;
  string_0_sysvq0asl label_0;
  NI64 tol_0;
  NI64 whole_0;
  NI64 signal_0;
  seq_0_I0tuylb_ans73xenm args_0;
  RefArray_0_ref3e1grm1 expected_0;
  seq_0_I0tuylb_ans73xenm answers_0;}
RefCase_0_ref3e1grm1;
typedef struct RefArg_0_ref3e1grm1{
  string_0_sysvq0asl name_0;
  string_0_sysvq0asl kind_0;
  RefArray_0_ref3e1grm1 arr_0;
  NI64 intValue_0;
  NF64 floatValue_0;
  NF64 imagValue_0;
  NB8 boolValue_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;
  string_0_sysvq0asl str_0;}
RefArg_0_ref3e1grm1;
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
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
typedef struct seq_0_I7epg22_syn1lfpjv{
  NI64 len_0;
  NC8* data_0;}
seq_0_I7epg22_syn1lfpjv;
typedef struct FileObj_0_syn1lfpjv{
  int fd_0;
  NU8 flags_0;
  seq_0_I7epg22_syn1lfpjv wbuf_0;
  seq_0_I7epg22_syn1lfpjv rbuf_0;
  NI64 rpos_0;}
FileObj_0_syn1lfpjv;
typedef struct X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy{
  NI r_00;
  FileObj_0_syn1lfpjv d_00;}
X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct Pair_0_opt6oz4ft1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* s_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0;
  NF64 sy_0;
  NF64 yy_0;}
Pair_0_opt6oz4ft1;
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
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_tesoe6cmr1(NI64 sizeX60Qb_1);
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_tesoe6cmr1(seq_0_Izimvvd1_ans73xenm* sX60Qb_19, NI64 iX60Qb_7);
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesoe6cmr1(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_18, NI64 idxX60Qb_2);
static inline NF64* getQ_11_In0lw1jX60Qbody_0_tesoe6cmr1(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_19, NI64 idxX60Qb_3);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern NB8 hasArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_2);
extern RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3);
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm given_0_ans73xenm(RefCase_0_ref3e1grm1* c_0, string_0_sysvq0asl name_0, Backend_0_dis5o5k5u1 backend_1);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm lbfgs_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x0_0, NF64 gtol_0, NF64 ftol_0, NI64 maxiter_0, NI64 maxcor_0, NI64 maxls_0, NI64 maxfun_0);
extern void eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Descent_0_opt6oz4ft1* dest_0);
extern void eQwasmovedQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Descent_0_opt6oz4ft1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm functionAt_0_ans73xenm(string_0_sysvq0asl name_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1);
extern ErrorCode_0_sysvq0asl tell_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_5, NF64 fun_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* jac_0);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
extern string_0_sysvq0asl const optimizeCases_0_optim0j43;
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
static inline NI64 len_3_Iiitoqm1_con0ljxz8(seq_0_Ikibori_con0ljxz8 s_89);
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm wanted_0_ans73xenm(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_1, Backend_0_dis5o5k5u1 backend_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_121, NB8 keepdims_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm number_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern string_0_sysvq0asl answerText_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_6, string_0_sysvq0asl name_6);
extern Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
extern string_0_sysvq0asl X60Qdollar_0_ISX57hyX2e0X2eopt6oz4ft1_opt6oz4ft1(Why_0_opt6oz4ft1 e_0);
extern LongString_0_sysvq0asl const strlit_0_I6616152639747121658_tes7afvkn1;
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern NB8 success_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_6);
extern NF64 sin_1_trie5hbg31(NF64 x_18);
extern NF64 cos_1_trie5hbg31(NF64 x_20);
extern NC8 getQ_10_sysvq0asl(string_0_sysvq0asl s_65, NI64 i_17);
extern void setLen_1_sysvq0asl(string_0_sysvq0asl* s_64, NI64 newLen_16);
extern Search_0_seacgtqit startSearch_0_seacgtqit(NF64 v_0, NF64 slope_0, NF64 t_0);
extern void tell_0_seacgtqit(Search_0_seacgtqit* s_0, NF64 v_2, NF64 slope_2);
extern string_0_sysvq0asl const logisticRegressionCases_0_log39fpzo1;
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I4t9o4d_ask5c81m5(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5* x_17);
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16);
extern LongString_0_sysvq0asl const strlit_0_I2803769751245238544_tes6ki73k1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fitOf_0_ans73xenm(RefCase_0_ref3e1grm1* c_4, NF64 tol_0, NI64 maxiter_0, Backend_0_dis5o5k5u1 backend_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm withIntercept_0_ans73xenm(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl coef_0, string_0_sysvq0asl intercept_1, Backend_0_dis5o5k5u1 backend_4);
extern LongString_0_sysvq0asl const strlit_0_I15096694565322941514_tes6ki73k1;
extern LongString_0_sysvq0asl const strlit_0_I9373769962931156579_tes6ki73k1;
extern LongString_0_sysvq0asl const strlit_0_I8109438712584922037_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I2426676091060453746_tes6ki73k1;
extern LongString_0_sysvq0asl const strlit_0_I15570970843218753099_tes6ki73k1;
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
static inline NI64 abs_0_Ibvf099_bufycwoyy1(NI64 x_17);
extern LongString_0_sysvq0asl const strlit_0_I17166085074374028585_tes7afvkn1;
extern LongString_0_sysvq0asl const strlit_0_I7207761961176698128_tes7afvkn1;
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_0_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_0, Backend_0_dis5o5k5u1 backend_14);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ib5h0g11_ask8eew22(openArray_0_Ij9i6zj_alg6wab0a x_11, Backend_0_dis5o5k5u1 backend_4);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_3_opeox9hqg(NF64 x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iob1gro_ask8eew22(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 a_23);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I3vc22c1_ask8eew22(openArray_0_I8jqt5c1_ask5c81m5 x_8, Backend_0_dis5o5k5u1 backend_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15);
extern ErrorCode_0_sysvq0asl assign_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_12, openArray_0_Iud7g38_ans73xenm indices_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* value_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Ijmawcr1_ask8eew22(X60Qt_0_IAarrayAfS64ZS1_ask8eew22 a_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_9, NF64 x2_9);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern N_NOINLINE void X60Qini_0_jud0a8e9p1(void);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I15886490168133918541_tesoe6cmr1 = {
  .fullLen_0 = IL64(45), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "SciPy no longer stops at 5: see decision 0075"}
;
LongString_0_sysvq0asl const strlit_0_I15761309816350163075_tesoe6cmr1 = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "it did not arrive"}
;
LongString_0_sysvq0asl const strlit_0_I8982542862431469823_tesoe6cmr1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", SciPy: "}
;
LongString_0_sysvq0asl const strlit_0_I17408190218480627236_tesoe6cmr1 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "evaluations"}
;
LongString_0_sysvq0asl const strlit_0_I14610175245403292708_tesoe6cmr1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the heights are up to "}
;
LongString_0_sysvq0asl const strlit_0_I9834211885591685348_tesoe6cmr1 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "it is not where SciPy is"}
;
LongString_0_sysvq0asl const strlit_0_I457027179949634029_tesoe6cmr1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the value"}
;
LongString_0_sysvq0asl const strlit_0_I8888570765678678975_tesoe6cmr1 = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "far from the lowest point"}
;
LongString_0_sysvq0asl const strlit_0_I12491892080696439373_tesoe6cmr1 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "slow-return"}
;
LongString_0_sysvq0asl const strlit_0_I8252101189906358255_tesoe6cmr1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "flat-start"}
;
LongString_0_sysvq0asl const strlit_0_I14799986962507110244_tesoe6cmr1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "two-hills"}
;
LongString_0_sysvq0asl const strlit_0_I917955134386861645_tesoe6cmr1 = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "hill-on-the-right"}
;
LongString_0_sysvq0asl const strlit_0_I7615148780489645208_tesoe6cmr1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "hill-on-the-left"}
;
LongString_0_sysvq0asl const strlit_0_I667159397714226779_tesoe6cmr1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "forever-down"}
;
LongString_0_sysvq0asl const strlit_0_I2279477206771547254_tesoe6cmr1 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", SciPy at "}
;
LongString_0_sysvq0asl const strlit_0_I10024586162585286395_tesoe6cmr1 = {
  .fullLen_0 = IL64(37), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "SciPy stopped looking, and it did not"}
;
LongString_0_sysvq0asl const strlit_0_I11779010367122366230_tesoe6cmr1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "closeSteps"}
;
LongString_0_sysvq0asl const strlit_0_I4080310114041229190_tesoe6cmr1 = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " steps, scikit-learn "}
;
LongString_0_sysvq0asl const strlit_0_I6852012755774411789_tesoe6cmr1 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "it did not run out of steps"}
;
NB8 X60QiniGuard_0_tesoe6cmr1;
NB8 isNear_0_tesoe6cmr1(NF64 a_0, NF64 b_0, NF64 within_0){
  NB8 result_0;
  NF64 X60Qx_0 = abs_1_sysvq0asl(((NF64)(a_0 - b_0)));
  NF64 X60Qx_1 = abs_1_sysvq0asl(b_0);
  NF64 X60Qx_2 = max_5_sysvq0asl(1.0, X60Qx_1);
  result_0 = (X60Qx_0 <= ((NF64)(within_0 * X60Qx_2)));
  return result_0;}
void check_0_tesoe6cmr1(NB8 condition_0, string_0_sysvq0asl label_0, string_0_sysvq0asl what_0){
  if  ((!condition_0)) {
    {
      NI64 X60Qx_3 = len_4_sysvq0asl(label_0);
      NI64 X60Qx_4 = len_4_sysvq0asl(what_0);
      string_0_sysvq0asl X60Qdc_1 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_3 + X60Qx_4)) + IL64(8))));
      add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_1), label_0);
      add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_1), what_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_1);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      nimStrDestroy(X60Qdc_1);}}
  ;
  if  ((!condition_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;}
NI64 intOption_0_tesoe6cmr1(RefCase_0_ref3e1grm1* c_0, string_0_sysvq0asl name_0, NI64 default_0){
  NI64 result_1;
  NI64 X60Qx_5;
  NB8 X60Qx_6 = hasArg_0_ref3e1grm1((&(*c_0)), name_0);
  if  (X60Qx_6) {
    {
      RefArg_0_ref3e1grm1 X60Qx_7 = arg_0_ref3e1grm1((&(*c_0)), name_0);
      X60Qx_5 = X60Qx_7.intValue_0;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_7));}}
  else {
    {
      X60Qx_5 = default_0;}}
  ;
  result_1 = X60Qx_5;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm walkOf_0_tesoe6cmr1(RefCase_0_ref3e1grm1* c_1, Backend_0_dis5o5k5u1 backend_0, seq_0_Izimvvd1_ans73xenm* heights_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&result_2));
  result_2.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_8 = given_0_ans73xenm((&(*c_1)), (string_0_sysvq0asl){
    .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
  , backend_0);
  if  (X60Qx_8.fld_0) {
    result_2.fld_0 = X60Qx_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_8);
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_2;}
  ;
  NI64 X60Qx_9 = intOption_0_tesoe6cmr1((&(*c_1)), (string_0_sysvq0asl){
    .bytes_0 = 8243122689311599879ull, .more_0 = NIM_NIL}
  , IL64(15000));
  NI64 X60Qx_10 = intOption_0_tesoe6cmr1((&(*c_1)), (string_0_sysvq0asl){
    .bytes_0 = 126909713313029ull, .more_0 = NIM_NIL}
  , IL64(20));
  NI64 X60Qx_11 = intOption_0_tesoe6cmr1((&(*c_1)), (string_0_sysvq0asl){
    .bytes_0 = 31091330404936966ull, .more_0 = NIM_NIL}
  , IL64(15000));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm X60QcanRaise_0 = lbfgs_0_opt6oz4ft1(X60Qx_8.fld_1, 0.00001, ((NF64)2.220446049250313e-9), X60Qx_9, IL64(10), X60Qx_10, X60Qx_11);
  if  (X60QcanRaise_0.fld_0) {
    result_2.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60QcanRaise_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_8);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_2;}
  ;
  Descent_0_opt6oz4ft1* X60Qlhs_0 = (&result_2.fld_1);
  eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*X60Qlhs_0)));
  (*X60Qlhs_0) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60QcanRaise_0.fld_1));
  if  (result_2.fld_1.why_0 == IL64(0)) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qtmptup_0 = functionAt_0_ans73xenm((*c_1).label_0, result_2.fld_1.x_0);
        if  (X60Qtmptup_0.fld_0) {
          result_2.fld_0 = X60Qtmptup_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60QcanRaise_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_8);
          exc_0_sysvq0asl = X60QexitExc_2;
          return result_2;}
        ;
        NF64 value_0 = X60Qtmptup_0.fld_1.fld_0;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* slopes_0 = X60Qtmptup_0.fld_1.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qtmptup_0.fld_1.fld_1));
        NI64 steps_0 = result_2.fld_1.nit_0;
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = tell_0_opt6oz4ft1((&result_2.fld_1), value_0, slopes_0);
        if  (X60QcanRaise_1) {
          result_2.fld_0 = X60QcanRaise_1;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60QcanRaise_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_8);
          exc_0_sysvq0asl = X60QexitExc_3;
          return result_2;}
        ;
        if  (steps_0 < result_2.fld_1.nit_0) {
          {
            add_0_Irfqsxp_con0ljxz8(heights_0, value_0);}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_0);}
      if (!(result_2.fld_1.why_0 == IL64(0))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60QcanRaise_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_8);
  exc_0_sysvq0asl = X60QexitExc_4;
  return result_2;}
ErrorCode_0_sysvq0asl testDescents_0_tesoe6cmr1(Backend_0_dis5o5k5u1 backend_1){
  RefFile_0_ref3e1grm1 file_0 = parseReference_0_ref3e1grm1(optimizeCases_0_optim0j43);
  {
    NI64 X60Qx_14 = len_3_Ixq6taz_alg6wab0a(file_0.problems_0);
    if  ((!(X60Qx_14 == IL64(0)))) {
      {
        goto X60QL_13;}}
    ;
    {
      NI64 X60Qx_15 = len_3_Iiitoqm1_con0ljxz8(file_0.cases_0);
      if  ((!(X60Qx_15 == IL64(44)))) {
        {
          goto X60QL_13;}}
      ;}
    {
      NI64 X60Qx_16 = len_4_sysvq0asl(file_0.scipy_0);
      if  (IL64(0) < X60Qx_16) {
        {
          goto X60QL_12;}}
      ;}
    X60QL_13: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_12: ;
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_17 = toOpenArray_1_I95j6tz_con0ljxz8((&file_0.cases_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_17);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_2 = getQ_11_Iq4ir5q1X60Qbody_0_tesoe6cmr1(X60Qx_17, X60Qii_0);
          {
            {
              NB8 X60Qii_4 = eqQ_21_sysvq0asl((*X60Qii_2).function_0, (string_0_sysvq0asl){
                .bytes_0 = 27711435654196230ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_4)) {
                {
                  goto X60Qii_73;}}
              ;
              string_0_sysvq0asl X60Qii_5 = nimStrDup((*X60Qii_2).label_0);
              seq_0_Izimvvd1_ans73xenm X60Qii_6 = newSeqUninit_0_I02czk9X60Qbody_0_tesoe6cmr1(IL64(0));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm X60Qii_7 = walkOf_0_tesoe6cmr1((&(*X60Qii_2)), backend_1, (&X60Qii_6));
              if  (X60Qii_7.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_5;
                return X60Qii_7.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_8 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                .bytes_0 = 30721ull, .more_0 = NIM_NIL}
              , backend_1);
              if  (X60Qii_8.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_6;
                return X60Qii_8.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_9 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                .bytes_0 = 32777976931118086ull, .more_0 = NIM_NIL}
              , backend_1);
              if  (X60Qii_9.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_7;
                return X60Qii_9.fld_0;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qii_9.fld_1;
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_9.fld_1));
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_7.fld_1.x_0);
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_10 = minusQ_0_opeox9hqg(X60Qxc_0, X60Qtmp_1);
              if  (X60Qii_10.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_8;
                return X60Qii_10.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_11 = abs_0_funtz6gny(X60Qii_10.fld_1);
              if  (X60Qii_11.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_9;
                return X60Qii_11.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_12 = max_0_funtz6gny(X60Qii_11.fld_1, NIM_FALSE);
              if  (X60Qii_12.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_10;
                return X60Qii_12.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_13 = number_0_ans73xenm(X60Qii_12.fld_1);
              if  (X60Qii_13.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_11;
                return X60Qii_13.fld_0;}
              ;
              NB8 X60Qii_14 = eqQ_21_sysvq0asl(X60Qii_5, (string_0_sysvq0asl){
                .bytes_0 = 8243110633237733895ull, .more_0 = NIM_NIL}
              );
              if  (X60Qii_14) {
                {
                  NB8 X60Qii_15;
                  string_0_sysvq0asl X60Qii_16 = answerText_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                    .bytes_0 = 482906239748ull, .more_0 = NIM_NIL}
                  );
                  NB8 X60Qii_17 = eqQ_21_sysvq0asl(X60Qii_16, (string_0_sysvq0asl){
                    .bytes_0 = 495857921028ull, .more_0 = NIM_NIL}
                  );
                  if  (X60Qii_17) {
                    {
                      Index_0_braz3ue8c X60Qii_18 = toIndex_0_braz3ue8c(IL64(0));
                      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
                        .a = {
                          X60Qii_18}}
                      ;
                      openArray_0_Iud7g38_ans73xenm X60Qii_19 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_20 = index_0_braz3ue8c(X60Qii_8.fld_1, X60Qii_19);
                      if  (X60Qii_20.fld_0) {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_20);
                        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_18));
                        nimStrDestroy(X60Qii_16);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                        nimStrDestroy(X60Qii_5);
                        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                        exc_0_sysvq0asl = X60QexitExc_12;
                        return X60Qii_20.fld_0;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_21 = number_0_ans73xenm(X60Qii_20.fld_1);
                      if  (X60Qii_21.fld_0) {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_20);
                        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_18));
                        nimStrDestroy(X60Qii_16);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                        nimStrDestroy(X60Qii_5);
                        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                        exc_0_sysvq0asl = X60QexitExc_13;
                        return X60Qii_21.fld_0;}
                      ;
                      X60Qii_15 = (X60Qii_21.fld_1 == 5.0);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_20);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_18));}}
                  else {
                    {
                      X60Qii_15 = NIM_FALSE;}}
                  ;
                  check_0_tesoe6cmr1(X60Qii_15, X60Qii_5, (string_0_sysvq0asl){
                    .bytes_0 = 7935475929699275774ull, .more_0 = (&strlit_0_I15886490168133918541_tesoe6cmr1)}
                  );
                  NB8 X60Qii_22;
                  if  (X60Qii_7.fld_1.why_0 == IL64(1)) {
                    {
                      X60Qii_22 = (X60Qii_13.fld_1 < 0.00001);}}
                  else {
                    {
                      X60Qii_22 = NIM_FALSE;}}
                  ;
                  check_0_tesoe6cmr1(X60Qii_22, X60Qii_5, (string_0_sysvq0asl){
                    .bytes_0 = 2334106385646905854ull, .more_0 = (&strlit_0_I15761309816350163075_tesoe6cmr1)}
                  );
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  nimStrDestroy(X60Qii_16);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                  nimStrDestroy(X60Qii_5);
                  exc_0_sysvq0asl = X60QexitExc_14;
                  goto X60Qii_73;}}
              ;
              string_0_sysvq0asl X60Qii_23 = answerText_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                .bytes_0 = 482906239748ull, .more_0 = NIM_NIL}
              );
              Why_0_opt6oz4ft1 X60Qii_24;
              NB8 X60Qii_25 = eqQ_21_sysvq0asl(X60Qii_23, (string_0_sysvq0asl){
                .bytes_0 = 111533580120837ull, .more_0 = NIM_NIL}
              );
              if  (X60Qii_25) {
                {
                  X60Qii_24 = IL64(1);}}
              else {
                {
                  NB8 X60Qii_26 = eqQ_21_sysvq0asl(X60Qii_23, (string_0_sysvq0asl){
                    .bytes_0 = 495857921028ull, .more_0 = NIM_NIL}
                  );
                  if  (X60Qii_26) {
                    {
                      X60Qii_24 = IL64(2);}}
                  else {
                    {
                      NB8 X60Qii_27 = eqQ_21_sysvq0asl(X60Qii_23, (string_0_sysvq0asl){
                        .bytes_0 = 126926575661829ull, .more_0 = NIM_NIL}
                      );
                      if  (X60Qii_27) {
                        {
                          X60Qii_24 = IL64(3);}}
                      else {
                        {
                          NB8 X60Qii_28 = eqQ_21_sysvq0asl(X60Qii_23, (string_0_sysvq0asl){
                            .bytes_0 = 126905268268037ull, .more_0 = NIM_NIL}
                          );
                          if  (X60Qii_28) {
                            {
                              X60Qii_24 = IL64(4);}}
                          else {
                            {
                              X60Qii_24 = IL64(5);}}
                          ;}}
                      ;}}
                  ;}}
              ;
              Why_0_opt6oz4ft1 X60Qii_29 = X60Qii_24;
              string_0_sysvq0asl X60Qii_30 = X60Qdollar_0_ISX57hyX2e0X2eopt6oz4ft1_opt6oz4ft1(X60Qii_7.fld_1.why_0);
              NI64 X60Qii_31 = len_4_sysvq0asl(X60Qii_30);
              NI64 X60Qii_32 = len_4_sysvq0asl(X60Qii_23);
              string_0_sysvq0asl X60Qii_33 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_31 + X60Qii_32)) + IL64(25))));
              add_2_sysvq0asl((&X60Qii_33), (string_0_sysvq0asl){
                .bytes_0 = 7234312004649120766ull, .more_0 = (&strlit_0_I6616152639747121658_tes7afvkn1)}
              );
              add_2_sysvq0asl((&X60Qii_33), X60Qii_30);
              add_2_sysvq0asl((&X60Qii_33), (string_0_sysvq0asl){
                .bytes_0 = 8741602752043429118ull, .more_0 = (&strlit_0_I8982542862431469823_tesoe6cmr1)}
              );
              add_2_sysvq0asl((&X60Qii_33), X60Qii_23);
              check_0_tesoe6cmr1((X60Qii_7.fld_1.why_0 == X60Qii_29), X60Qii_5, X60Qii_33);
              RefArray_0_ref3e1grm1 X60Qii_34 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                .bytes_0 = 126926575661829ull, .more_0 = NIM_NIL}
              );
              NI64* X60Qii_35 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_34.i_0), IL64(0));
              string_0_sysvq0asl X60Qii_36 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_7.fld_1.nit_0);
              string_0_sysvq0asl X60Qii_37 = ampQ_3_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                .bytes_0 = 32493203369435142ull, .more_0 = NIM_NIL}
              );
              check_0_tesoe6cmr1((X60Qii_7.fld_1.nit_0 == (*X60Qii_35)), X60Qii_5, X60Qii_37);
              RefArray_0_ref3e1grm1 X60Qii_38 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                .bytes_0 = 8386113089492641278ull, .more_0 = (&strlit_0_I17408190218480627236_tesoe6cmr1)}
              );
              NI64* X60Qii_39 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_38.i_0), IL64(0));
              string_0_sysvq0asl X60Qii_40 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_7.fld_1.nfev_0);
              string_0_sysvq0asl X60Qii_41 = ampQ_3_sysvq0asl(X60Qii_40, (string_0_sysvq0asl){
                .bytes_0 = 32487748676624390ull, .more_0 = NIM_NIL}
              );
              check_0_tesoe6cmr1((X60Qii_7.fld_1.nfev_0 == (*X60Qii_39)), X60Qii_5, X60Qii_41);
              RefArray_0_ref3e1grm1 X60Qii_42 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                .bytes_0 = 8319389205019322375ull, .more_0 = NIM_NIL}
              );
              seq_0_Izimvvd1_ans73xenm X60Qii_43 = X60Qii_42.f_0;
              eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qii_42.f_0));
              NI64 X60Qii_44 = len_3_I9o6asf_ans73xenm(X60Qii_6);
              NI64 X60Qii_45 = len_3_I9o6asf_ans73xenm(X60Qii_43);
              check_0_tesoe6cmr1((X60Qii_44 == X60Qii_45), X60Qii_5, (string_0_sysvq0asl){
                .bytes_0 = 8319389205019322375ull, .more_0 = NIM_NIL}
              );
              NF64 X60Qii_46 = 0.0;
              NI64 X60Qii_47 = len_3_I9o6asf_ans73xenm(X60Qii_43);
              {
                NI64 X60Qlf_3 = IL64(0);
                NI64 X60Qii_74 = X60Qlf_3;
                if  (X60Qii_74 < X60Qii_47) {
                  while  (NIM_TRUE) {
                    {
                      {
                        NF64* X60Qii_76 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_6), X60Qii_74);
                        NF64* X60Qii_77 = getQ_8_IcpmxdmX60Qbody_0_tesoe6cmr1((&X60Qii_43), X60Qii_74);
                        NF64 X60Qii_78 = abs_1_sysvq0asl(((NF64)((*X60Qii_76) - (*X60Qii_77))));
                        NF64* X60Qii_79 = getQ_8_IcpmxdmX60Qbody_0_tesoe6cmr1((&X60Qii_43), X60Qii_74);
                        NF64 X60Qii_80 = abs_1_sysvq0asl((*X60Qii_79));
                        NF64 X60Qii_81 = max_5_sysvq0asl(1.0, X60Qii_80);
                        X60Qii_46 = max_5_sysvq0asl(X60Qii_46, ((NF64)(X60Qii_78 / X60Qii_81)));}
                      X60Qii_74 = ((NI64)(X60Qii_74 + IL64(1)));}
                    if (!(X60Qii_74 < X60Qii_47)) break;}}
                ;
                X60Qii_75: ;}
              X60Qii_55: ;
              string_0_sysvq0asl X60Qii_56 = dollarQ_8_sysvq0asl(X60Qii_46);
              NI64 X60Qii_57 = len_4_sysvq0asl(X60Qii_56);
              string_0_sysvq0asl X60Qii_58 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qii_57 + IL64(28))));
              add_2_sysvq0asl((&X60Qii_58), (string_0_sysvq0asl){
                .bytes_0 = 7594590834979796222ull, .more_0 = (&strlit_0_I14610175245403292708_tesoe6cmr1)}
              );
              add_2_sysvq0asl((&X60Qii_58), X60Qii_56);
              add_2_sysvq0asl((&X60Qii_58), (string_0_sysvq0asl){
                .bytes_0 = 32776860121243654ull, .more_0 = NIM_NIL}
              );
              check_0_tesoe6cmr1((X60Qii_46 < 0.000001), X60Qii_5, X60Qii_58);
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = X60Qii_8.fld_1;
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_8.fld_1));
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_7.fld_1.x_0);
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_59 = minusQ_0_opeox9hqg(X60Qxc_1, X60Qtmp_2);
              if  (X60Qii_59.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_59);
                nimStrDestroy(X60Qii_58);
                nimStrDestroy(X60Qii_56);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_43);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_42));
                nimStrDestroy(X60Qii_41);
                nimStrDestroy(X60Qii_40);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_38));
                nimStrDestroy(X60Qii_37);
                nimStrDestroy(X60Qii_36);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_34));
                nimStrDestroy(X60Qii_33);
                nimStrDestroy(X60Qii_30);
                nimStrDestroy(X60Qii_23);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_15;
                return X60Qii_59.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_60 = abs_0_funtz6gny(X60Qii_59.fld_1);
              if  (X60Qii_60.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_60);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_59);
                nimStrDestroy(X60Qii_58);
                nimStrDestroy(X60Qii_56);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_43);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_42));
                nimStrDestroy(X60Qii_41);
                nimStrDestroy(X60Qii_40);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_38));
                nimStrDestroy(X60Qii_37);
                nimStrDestroy(X60Qii_36);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_34));
                nimStrDestroy(X60Qii_33);
                nimStrDestroy(X60Qii_30);
                nimStrDestroy(X60Qii_23);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_16;
                return X60Qii_60.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_61 = max_0_funtz6gny(X60Qii_60.fld_1, NIM_FALSE);
              if  (X60Qii_61.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_61);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_60);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_59);
                nimStrDestroy(X60Qii_58);
                nimStrDestroy(X60Qii_56);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_43);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_42));
                nimStrDestroy(X60Qii_41);
                nimStrDestroy(X60Qii_40);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_38));
                nimStrDestroy(X60Qii_37);
                nimStrDestroy(X60Qii_36);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_34));
                nimStrDestroy(X60Qii_33);
                nimStrDestroy(X60Qii_30);
                nimStrDestroy(X60Qii_23);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_17;
                return X60Qii_61.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_62 = number_0_ans73xenm(X60Qii_61.fld_1);
              if  (X60Qii_62.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_61);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_60);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_59);
                nimStrDestroy(X60Qii_58);
                nimStrDestroy(X60Qii_56);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_43);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_42));
                nimStrDestroy(X60Qii_41);
                nimStrDestroy(X60Qii_40);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_38));
                nimStrDestroy(X60Qii_37);
                nimStrDestroy(X60Qii_36);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_34));
                nimStrDestroy(X60Qii_33);
                nimStrDestroy(X60Qii_30);
                nimStrDestroy(X60Qii_23);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
                nimStrDestroy(X60Qii_5);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_18;
                return X60Qii_62.fld_0;}
              ;
              check_0_tesoe6cmr1((X60Qii_62.fld_1 < 1e-8), X60Qii_5, (string_0_sysvq0asl){
                .bytes_0 = 7935469438780074494ull, .more_0 = (&strlit_0_I9834211885591685348_tesoe6cmr1)}
              );
              RefArray_0_ref3e1grm1 X60Qii_63 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                .bytes_0 = 111555003905541ull, .more_0 = NIM_NIL}
              );
              NF64* X60Qii_64 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_63.f_0), IL64(0));
              NB8 X60Qii_65 = isNear_0_tesoe6cmr1(X60Qii_7.fld_1.fun_0, (*X60Qii_64), 1e-12);
              check_0_tesoe6cmr1(X60Qii_65, X60Qii_5, (string_0_sysvq0asl){
                .bytes_0 = 7809653110349526270ull, .more_0 = (&strlit_0_I457027179949634029_tesoe6cmr1)}
              );
              {
                NB8 X60Qii_66 = success_0_opt6oz4ft1((&X60Qii_7.fld_1));
                if  ((!X60Qii_66)) {
                  {
                    goto X60Qii_68;}}
                ;
                {
                  NB8 X60Qii_67 = eqQ_21_sysvq0asl(X60Qii_5, (string_0_sysvq0asl){
                    .bytes_0 = 7163384716919664903ull, .more_0 = NIM_NIL}
                  );
                  if  (X60Qii_67) {
                    {
                      goto X60Qii_68;}}
                  ;}
                check_0_tesoe6cmr1((X60Qii_13.fld_1 < 0.0001), X60Qii_5, (string_0_sysvq0asl){
                  .bytes_0 = 8030593375098988286ull, .more_0 = (&strlit_0_I8888570765678678975_tesoe6cmr1)}
                );}
              X60Qii_68: ;
              NB8 X60Qii_69 = success_0_opt6oz4ft1((&X60Qii_7.fld_1));
              NB8 X60Qii_70;
              NB8 X60Qii_71 = eqQ_21_sysvq0asl(X60Qii_23, (string_0_sysvq0asl){
                .bytes_0 = 111533580120837ull, .more_0 = NIM_NIL}
              );
              if  (X60Qii_71) {
                {
                  X60Qii_70 = NIM_TRUE;}}
              else {
                {
                  NB8 X60Qii_72 = eqQ_21_sysvq0asl(X60Qii_23, (string_0_sysvq0asl){
                    .bytes_0 = 495857921028ull, .more_0 = NIM_NIL}
                  );
                  X60Qii_70 = X60Qii_72;}}
              ;
              if  ((!(X60Qii_69 == X60Qii_70))) {
                {
                  failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                    .bytes_0 = 0ull, .more_0 = NIM_NIL}
                  );}}
              ;
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_59);
              nimStrDestroy(X60Qii_58);
              nimStrDestroy(X60Qii_56);
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_43);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_42));
              nimStrDestroy(X60Qii_41);
              nimStrDestroy(X60Qii_40);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_38));
              nimStrDestroy(X60Qii_37);
              nimStrDestroy(X60Qii_36);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_34));
              nimStrDestroy(X60Qii_33);
              nimStrDestroy(X60Qii_30);
              nimStrDestroy(X60Qii_23);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_12);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_11);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_10);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qii_7));
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_6);
              nimStrDestroy(X60Qii_5);}
            X60Qii_73: ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_17);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
  exc_0_sysvq0asl = X60QexitExc_19;
  return IL64(0);}
X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 twoHills_0_tesoe6cmr1(NF64 a_4, NF64 b1_0, NF64 b2_0){
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 result_10;
  NF64 X60Qx_71 = __builtin_sqrt(((NF64)(1.0 + ((NF64)(b1_0 * b1_0)))));
  NF64 g1_0 = ((NF64)(X60Qx_71 - b1_0));
  NF64 X60Qx_72 = __builtin_sqrt(((NF64)(1.0 + ((NF64)(b2_0 * b2_0)))));
  NF64 g2_0 = ((NF64)(X60Qx_72 - b2_0));
  NF64 right_0 = __builtin_sqrt(((NF64)(((NF64)(((NF64)(1.0 - a_4)) * ((NF64)(1.0 - a_4)))) + ((NF64)(b2_0 * b2_0)))));
  NF64 left_0 = __builtin_sqrt(((NF64)(((NF64)(a_4 * a_4)) + ((NF64)(b1_0 * b1_0)))));
  result_10 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = ((NF64)(((NF64)(g1_0 * right_0)) + ((NF64)(g2_0 * left_0)))), .fld_1 = ((NF64)(((NF64)(((NF64)(g1_0 * ((NF64)(a_4 - 1.0)))) / right_0)) + ((NF64)(((NF64)(g2_0 * a_4)) / left_0))))}
  ;
  return result_10;}
X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 along_0_tesoe6cmr1(string_0_sysvq0asl name_1, NF64 a_1){
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 result_9;
  NB8 X60Qx_73 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
    .bytes_0 = 7309955136169473022ull, .more_0 = (&strlit_0_I12491892080696439373_tesoe6cmr1)}
  );
  if  (X60Qx_73) {
    {
      NF64 under_0 = ((NF64)(((NF64)(a_1 * a_1)) + 2.0));
      result_9 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
        .fld_0 = ((NF64)(((NF64)- a_1) / under_0)), .fld_1 = ((NF64)(((NF64)(((NF64)(a_1 * a_1)) - 2.0)) / ((NF64)(under_0 * under_0))))}
      ;}}
  else {
    {
      NB8 X60Qx_74 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
        .bytes_0 = 8391100508595316478ull, .more_0 = (&strlit_0_I8252101189906358255_tesoe6cmr1)}
      );
      if  (X60Qx_74) {
        {
          NF64 b_2 = ((NF64)(a_1 + 0.004));
          NF64 cube_0 = ((NF64)(((NF64)(b_2 * b_2)) * b_2));
          result_9 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
            .fld_0 = ((NF64)(((NF64)(((NF64)(cube_0 * b_2)) * b_2)) - ((NF64)(((NF64)(2.0 * cube_0)) * b_2)))), .fld_1 = ((NF64)(((NF64)(((NF64)(5.0 * cube_0)) * b_2)) - ((NF64)(8.0 * cube_0))))}
          ;}}
      else {
        {
          NB8 X60Qx_75 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
            .bytes_0 = 133523779707397ull, .more_0 = NIM_NIL}
          );
          if  (X60Qx_75) {
            {
              NF64 turns_0 = ((NF64)61.261056745000964);
              X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_1 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
                .fld_0 = ((NF64)(1.0 - a_1)), .fld_1 = -1.0}
              ;
              NF64 v_0 = X60Qtmptup_1.fld_0;
              NF64 s_7 = X60Qtmptup_1.fld_1;
              if  (1.01 <= a_1) {
                {
                  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qdesugar_0 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
                    .fld_0 = ((NF64)(a_1 - 1.0)), .fld_1 = 1.0}
                  ;
                  v_0 = X60Qdesugar_0.fld_0;
                  s_7 = X60Qdesugar_0.fld_1;}}
              else {
                {
                  if  (0.99 < a_1) {
                    {
                      X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qdesugar_1 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
                        .fld_0 = ((NF64)(((NF64)(((NF64)(((NF64)(a_1 - 1.0)) * ((NF64)(a_1 - 1.0)))) / 0.02)) + 0.005)), .fld_1 = ((NF64)(((NF64)(a_1 - 1.0)) / 0.01))}
                      ;
                      v_0 = X60Qdesugar_1.fld_0;
                      s_7 = X60Qdesugar_1.fld_1;}}
                  ;}}
              ;
              NF64 X60Qx_76 = sin_1_trie5hbg31(((NF64)(turns_0 * a_1)));
              NF64 X60Qx_77 = cos_1_trie5hbg31(((NF64)(turns_0 * a_1)));
              result_9 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
                .fld_0 = ((NF64)(v_0 + ((NF64)(((NF64)0.01616034806779245) * X60Qx_76)))), .fld_1 = ((NF64)(s_7 + ((NF64)(0.99 * X60Qx_77))))}
              ;}}
          else {
            {
              NB8 X60Qx_78 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                .bytes_0 = 7811889573003752702ull, .more_0 = (&strlit_0_I14799986962507110244_tesoe6cmr1)}
              );
              if  (X60Qx_78) {
                {
                  result_9 = twoHills_0_tesoe6cmr1(a_1, 0.001, 0.001);}}
              else {
                {
                  NB8 X60Qx_79 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                    .bytes_0 = 7957629010285521150ull, .more_0 = (&strlit_0_I917955134386861645_tesoe6cmr1)}
                  );
                  if  (X60Qx_79) {
                    {
                      result_9 = twoHills_0_tesoe6cmr1(a_1, 0.01, 0.001);}}
                  else {
                    {
                      NB8 X60Qx_80 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                        .bytes_0 = 7957629010285521150ull, .more_0 = (&strlit_0_I7615148780489645208_tesoe6cmr1)}
                      );
                      if  (X60Qx_80) {
                        {
                          result_9 = twoHills_0_tesoe6cmr1(a_1, 0.001, 0.01);}}
                      else {
                        {
                          NB8 X60Qx_81 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                            .bytes_0 = 8243124871055238910ull, .more_0 = (&strlit_0_I667159397714226779_tesoe6cmr1)}
                          );
                          if  (X60Qx_81) {
                            {
                              result_9 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
                                .fld_0 = ((NF64)- a_1), .fld_1 = -1.0}
                              ;}}
                          else {
                            {
                              result_9 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
                                .fld_0 = ((NF64)(((NF64)(a_1 * a_1)) + a_1)), .fld_1 = ((NF64)(((NF64)(-2.0 * a_1)) - 1.0))}
                              ;}}
                          ;}}
                      ;}}
                  ;}}
              ;}}
          ;}}
      ;}}
  ;
  return result_9;}
ErrorCode_0_sysvq0asl testSearch_0_tesoe6cmr1(void){
  RefFile_0_ref3e1grm1 file_1 = parseReference_0_ref3e1grm1(optimizeCases_0_optim0j43);
  NI64 tried_0 = IL64(0);
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_82 = toOpenArray_1_I95j6tz_con0ljxz8((&file_1.cases_0));
  {
    NI64 X60Qii_82 = IL64(0);
    NI64 X60Qii_83 = len_6_Ijtdt35_con0ljxz8(X60Qx_82);
    if  (X60Qii_82 < X60Qii_83) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_84 = getQ_11_Iq4ir5q1X60Qbody_0_tesoe6cmr1(X60Qx_82, X60Qii_82);
          {
            {
              NB8 X60Qii_86 = eqQ_21_sysvq0asl((*X60Qii_84).function_0, (string_0_sysvq0asl){
                .bytes_0 = 29382740489368326ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_86)) {
                {
                  goto X60Qii_125;}}
              ;
              tried_0 = ((NI64)(tried_0 + IL64(1)));
              RefArg_0_ref3e1grm1 X60Qii_87 = arg_0_ref3e1grm1((&(*X60Qii_84)), (string_0_sysvq0asl){
                .bytes_0 = 111516164780805ull, .more_0 = NIM_NIL}
              );
              NF64 X60Qii_88 = X60Qii_87.floatValue_0;
              string_0_sysvq0asl X60Qii_89 = nimStrDup((*X60Qii_84).label_0);
              NI64 X60Qii_90 = len_4_sysvq0asl(X60Qii_89);
              NC8 X60Qii_91 = getQ_10_sysvq0asl(X60Qii_89, ((NI64)(X60Qii_90 - IL64(1))));
              if  ((!(X60Qii_91 == (NC8)'-'))) {
                while  (NIM_TRUE) {
                  {
                    NI64 X60Qii_92 = len_4_sysvq0asl(X60Qii_89);
                    setLen_1_sysvq0asl((&X60Qii_89), ((NI64)(X60Qii_92 - IL64(1))));}
                  X60Qii_90 = len_4_sysvq0asl(X60Qii_89);
                  X60Qii_91 = getQ_10_sysvq0asl(X60Qii_89, ((NI64)(X60Qii_90 - IL64(1))));
                  if (!((!(X60Qii_91 == (NC8)'-')))) break;}}
              ;
              X60Qii_93: ;
              NI64 X60Qii_94 = len_4_sysvq0asl(X60Qii_89);
              setLen_1_sysvq0asl((&X60Qii_89), ((NI64)(X60Qii_94 - IL64(1))));
              RefArray_0_ref3e1grm1 X60Qii_95 = answer_0_ref3e1grm1((&(*X60Qii_84)), (string_0_sysvq0asl){
                .bytes_0 = 126905268268037ull, .more_0 = NIM_NIL}
              );
              seq_0_Izimvvd1_ans73xenm X60Qii_96 = X60Qii_95.f_0;
              eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qii_95.f_0));
              X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qii_97 = along_0_tesoe6cmr1(X60Qii_89, 0.0);
              NF64 X60Qii_98 = X60Qii_97.fld_0;
              NF64 X60Qii_99 = X60Qii_97.fld_1;
              NF64 X60Qii_100 = ((NF64)(((NF64)- X60Qii_88) * X60Qii_99));
              NF64 X60Qii_101 = abs_1_sysvq0asl(X60Qii_100);
              Search_0_seacgtqit X60Qii_102 = startSearch_0_seacgtqit(X60Qii_98, ((NF64)(((NF64)- X60Qii_100) * X60Qii_100)), ((NF64)(1.0 / X60Qii_101)));
              NI64 X60Qii_103 = len_3_I9o6asf_ans73xenm(X60Qii_96);
              {
                NI64 X60Qlf_8 = IL64(1);
                NI64 X60Qii_126 = X60Qlf_8;
                if  (X60Qii_126 < X60Qii_103) {
                  while  (NIM_TRUE) {
                    {
                      {
                        NF64 X60Qii_128 = ((NF64)(X60Qii_102.t_0 * X60Qii_100));
                        NB8 X60Qii_129;
                        if  ((!X60Qii_102.done_0)) {
                          {
                            NF64* X60Qii_130 = getQ_8_IcpmxdmX60Qbody_0_tesoe6cmr1((&X60Qii_96), X60Qii_126);
                            NF64 X60Qii_131 = abs_1_sysvq0asl(((NF64)(X60Qii_128 - (*X60Qii_130))));
                            NF64* X60Qii_132 = getQ_8_IcpmxdmX60Qbody_0_tesoe6cmr1((&X60Qii_96), X60Qii_126);
                            NF64 X60Qii_133 = abs_1_sysvq0asl((*X60Qii_132));
                            X60Qii_129 = (X60Qii_131 <= ((NF64)(1e-9 * X60Qii_133)));}}
                        else {
                          {
                            X60Qii_129 = NIM_FALSE;}}
                        ;
                        string_0_sysvq0asl X60Qii_134 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_126);
                        string_0_sysvq0asl X60Qii_135 = dollarQ_8_sysvq0asl(X60Qii_128);
                        NF64* X60Qii_136 = getQ_8_IcpmxdmX60Qbody_0_tesoe6cmr1((&X60Qii_96), X60Qii_126);
                        string_0_sysvq0asl X60Qii_137 = dollarQ_8_sysvq0asl((*X60Qii_136));
                        NI64 X60Qii_138 = len_4_sysvq0asl(X60Qii_134);
                        NI64 X60Qii_139 = len_4_sysvq0asl(X60Qii_135);
                        NI64 X60Qii_140 = len_4_sysvq0asl(X60Qii_137);
                        string_0_sysvq0asl X60Qii_141 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qii_138 + X60Qii_139)) + X60Qii_140)) + IL64(20))));
                        add_2_sysvq0asl((&X60Qii_141), (string_0_sysvq0asl){
                          .bytes_0 = 35645803162629ull, .more_0 = NIM_NIL}
                        );
                        add_2_sysvq0asl((&X60Qii_141), X60Qii_134);
                        add_2_sysvq0asl((&X60Qii_141), (string_0_sysvq0asl){
                          .bytes_0 = 139391475716ull, .more_0 = NIM_NIL}
                        );
                        add_2_sysvq0asl((&X60Qii_141), X60Qii_135);
                        add_2_sysvq0asl((&X60Qii_141), (string_0_sysvq0asl){
                          .bytes_0 = 8741602752043429118ull, .more_0 = (&strlit_0_I2279477206771547254_tesoe6cmr1)}
                        );
                        add_2_sysvq0asl((&X60Qii_141), X60Qii_137);
                        check_0_tesoe6cmr1(X60Qii_129, (*X60Qii_84).label_0, X60Qii_141);
                        X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qii_142 = along_0_tesoe6cmr1(X60Qii_89, ((NF64)(X60Qii_88 * X60Qii_128)));
                        NF64 X60Qii_143 = X60Qii_142.fld_0;
                        NF64 X60Qii_144 = X60Qii_142.fld_1;
                        tell_0_seacgtqit((&X60Qii_102), X60Qii_143, ((NF64)(((NF64)(X60Qii_88 * X60Qii_144)) * X60Qii_100)));
                        nimStrDestroy(X60Qii_141);
                        nimStrDestroy(X60Qii_137);
                        nimStrDestroy(X60Qii_135);
                        nimStrDestroy(X60Qii_134);}
                      X60Qii_126 = ((NI64)(X60Qii_126 + IL64(1)));}
                    if (!(X60Qii_126 < X60Qii_103)) break;}}
                ;
                X60Qii_127: ;}
              X60Qii_122: ;
              RefArray_0_ref3e1grm1 X60Qii_123 = answer_0_ref3e1grm1((&(*X60Qii_84)), (string_0_sysvq0asl){
                .bytes_0 = 126926575661829ull, .more_0 = NIM_NIL}
              );
              NI64* X60Qii_124 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_123.i_0), IL64(0));
              check_0_tesoe6cmr1((X60Qii_102.done_0 == ((*X60Qii_124) == IL64(1))), (*X60Qii_84).label_0, (string_0_sysvq0asl){
                .bytes_0 = 8295763899888915454ull, .more_0 = (&strlit_0_I10024586162585286395_tesoe6cmr1)}
              );
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_123));
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_96);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_95));
              nimStrDestroy(X60Qii_89);
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_87));}
            X60Qii_125: ;}
          X60Qii_82 = ((NI64)(X60Qii_82 + IL64(1)));}
        X60Qii_83 = len_6_Ijtdt35_con0ljxz8(X60Qx_82);
        if (!(X60Qii_82 < X60Qii_83)) break;}}
    ;
    X60Qii_85: ;}
  XC2QXB4Qlx_1: ;
  if  ((!(tried_0 == IL64(32)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
  exc_0_sysvq0asl = X60QexitExc_20;
  return IL64(0);}
ErrorCode_0_sysvq0asl testRegressions_0_tesoe6cmr1(Backend_0_dis5o5k5u1 backend_2){
  RefFile_0_ref3e1grm1 file_2 = parseReference_0_ref3e1grm1(logisticRegressionCases_0_log39fpzo1);
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_103 = toOpenArray_1_I95j6tz_con0ljxz8((&file_2.cases_0));
  {
    NI64 X60Qii_145 = IL64(0);
    NI64 X60Qii_146 = len_6_Ijtdt35_con0ljxz8(X60Qx_103);
    if  (X60Qii_145 < X60Qii_146) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_147 = getQ_11_Iq4ir5q1X60Qbody_0_tesoe6cmr1(X60Qx_103, X60Qii_145);
          {
            RefArg_0_ref3e1grm1 X60Qii_149 = arg_0_ref3e1grm1((&(*X60Qii_147)), (string_0_sysvq0asl){
              .bytes_0 = 1819243523ull, .more_0 = NIM_NIL}
            );
            X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 X60QconstRefTemp_0 = (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
              .a = {
                X60Qii_149.floatValue_0, 1e-8}}
            ;
            openArray_0_I8jqt5c1_ask5c81m5 X60Qii_150 = toOpenArray_0_I4t9o4d_ask5c81m5((&X60QconstRefTemp_0));
            {
              NI64 X60Qii_200 = IL64(0);
              NI64 X60Qii_201 = len_6_Ikw51oq1_ask5c81m5(X60Qii_150);
              if  (X60Qii_200 < X60Qii_201) {
                while  (NIM_TRUE) {
                  {
                    NF64* X60Qii_202 = getQ_11_In0lw1jX60Qbody_0_tesoe6cmr1(X60Qii_150, X60Qii_200);
                    {
                      {
                        NB8 X60Qii_204 = ((*X60Qii_202) == 1e-8);
                        NI64 X60Qii_205;
                        if  (X60Qii_204) {
                          {
                            X60Qii_205 = IL64(1000);}}
                        else {
                          {
                            RefArg_0_ref3e1grm1 X60Qii_206 = arg_0_ref3e1grm1((&(*X60Qii_147)), (string_0_sysvq0asl){
                              .bytes_0 = 8099007406746463742ull, .more_0 = (&strlit_0_I2803769751245238544_tes6ki73k1)}
                            );
                            X60Qii_205 = X60Qii_206.intValue_0;
                            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_206));}}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_207 = fitOf_0_ans73xenm((&(*X60Qii_147)), (*X60Qii_202), X60Qii_205, backend_2);
                        if  (X60Qii_207.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_21;
                          return X60Qii_207.fld_0;}
                        ;
                        Descent_0_opt6oz4ft1 X60Qii_208 = X60Qii_207.fld_1.fld_0;
                        eQwasmovedQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_207.fld_1.fld_0));
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_209 = X60Qii_207.fld_1.fld_1;
                        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207.fld_1.fld_1));
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_210;
                        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_210));
                        if  (X60Qii_204) {
                          {
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_211 = withIntercept_0_ans73xenm((&(*X60Qii_147)), (string_0_sysvq0asl){
                              .bytes_0 = 8017363308114633726ull, .more_0 = (&strlit_0_I15096694565322941514_tes6ki73k1)}
                            , (string_0_sysvq0asl){
                              .bytes_0 = 7946994563936969726ull, .more_0 = (&strlit_0_I9373769962931156579_tes6ki73k1)}
                            , backend_2);
                            if  (X60Qii_211.fld_0) {
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_211);
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                              eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                              exc_0_sysvq0asl = X60QexitExc_22;
                              return X60Qii_211.fld_0;}
                            ;
                            X60Qii_210 = X60Qii_211.fld_1;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_211.fld_1));
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_211);}}
                        else {
                          {
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_212 = withIntercept_0_ans73xenm((&(*X60Qii_147)), (string_0_sysvq0asl){
                              .bytes_0 = 439788462852ull, .more_0 = NIM_NIL}
                            , (string_0_sysvq0asl){
                              .bytes_0 = 7305808800595732990ull, .more_0 = (&strlit_0_I8109438712584922037_ans73xenm)}
                            , backend_2);
                            if  (X60Qii_212.fld_0) {
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_212);
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                              eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                              exc_0_sysvq0asl = X60QexitExc_23;
                              return X60Qii_212.fld_0;}
                            ;
                            X60Qii_210 = X60Qii_212.fld_1;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_212.fld_1));
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_212);}}
                        ;
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_213 = X60Qii_210;
                        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_210));
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_214 = withIntercept_0_ans73xenm((&(*X60Qii_147)), (string_0_sysvq0asl){
                          .bytes_0 = 4860636777472290046ull, .more_0 = (&strlit_0_I2426676091060453746_tes6ki73k1)}
                        , (string_0_sysvq0asl){
                          .bytes_0 = 5292982341699857662ull, .more_0 = (&strlit_0_I15570970843218753099_tes6ki73k1)}
                        , backend_2);
                        if  (X60Qii_214.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_24;
                          return X60Qii_214.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_215 = abs_0_funtz6gny(X60Qii_214.fld_1);
                        if  (X60Qii_215.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_25;
                          return X60Qii_215.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_216 = max_0_funtz6gny(X60Qii_215.fld_1, NIM_FALSE);
                        if  (X60Qii_216.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_26;
                          return X60Qii_216.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_217 = number_0_ans73xenm(X60Qii_216.fld_1);
                        if  (X60Qii_217.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_27;
                          return X60Qii_217.fld_0;}
                        ;
                        string_0_sysvq0asl X60Qii_218;
                        nimStrWasMoved((&X60Qii_218));
                        if  (X60Qii_204) {
                          {
                            X60Qii_218 = (string_0_sysvq0asl){
                              .bytes_0 = 8382154877931643902ull, .more_0 = (&strlit_0_I11779010367122366230_tesoe6cmr1)}
                            ;}}
                        else {
                          {
                            X60Qii_218 = (string_0_sysvq0asl){
                              .bytes_0 = 126926575661829ull, .more_0 = NIM_NIL}
                            ;}}
                        ;
                        RefArray_0_ref3e1grm1 X60Qii_219 = answer_0_ref3e1grm1((&(*X60Qii_147)), X60Qii_218);
                        NI64* X60Qii_220 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_219.i_0), IL64(0));
                        NI64 X60Qii_221 = (*X60Qii_220);
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qii_213;
                        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_213));
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_222 = minusQ_0_opeox9hqg(X60Qxc_2, X60Qtmp_3);
                        if  (X60Qii_222.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_28;
                          return X60Qii_222.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_223 = abs_0_funtz6gny(X60Qii_222.fld_1);
                        if  (X60Qii_223.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_29;
                          return X60Qii_223.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_224 = max_0_funtz6gny(X60Qii_223.fld_1, NIM_FALSE);
                        if  (X60Qii_224.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_30;
                          return X60Qii_224.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_225 = number_0_ans73xenm(X60Qii_224.fld_1);
                        if  (X60Qii_225.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_31;
                          return X60Qii_225.fld_0;}
                        ;
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qii_209;
                        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_209));
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qii_214.fld_1;
                        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_214.fld_1));
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_226 = minusQ_0_opeox9hqg(X60Qtmp_4, X60Qtmp_5);
                        if  (X60Qii_226.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_226);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_32;
                          return X60Qii_226.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_227 = abs_0_funtz6gny(X60Qii_226.fld_1);
                        if  (X60Qii_227.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_227);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_226);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_33;
                          return X60Qii_227.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_228 = max_0_funtz6gny(X60Qii_227.fld_1, NIM_FALSE);
                        if  (X60Qii_228.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_228);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_227);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_226);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_34;
                          return X60Qii_228.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_229 = number_0_ans73xenm(X60Qii_228.fld_1);
                        if  (X60Qii_229.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_228);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_227);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_226);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_35;
                          return X60Qii_229.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_230 = abs_0_funtz6gny(X60Qii_208.jac_0);
                        if  (X60Qii_230.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_230);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_228);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_227);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_226);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_36;
                          return X60Qii_230.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_231 = max_0_funtz6gny(X60Qii_230.fld_1, NIM_FALSE);
                        if  (X60Qii_231.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_231);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_230);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_228);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_227);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_226);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_37;
                          return X60Qii_231.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_232 = number_0_ans73xenm(X60Qii_231.fld_1);
                        if  (X60Qii_232.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_231);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_230);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_228);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_227);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_226);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
                          exc_0_sysvq0asl = X60QexitExc_38;
                          return X60Qii_232.fld_0;}
                        ;
                        NI64 X60Qii_233 = abs_0_Ibvf099_bufycwoyy1(((NI64)(X60Qii_208.nit_0 - X60Qii_221)));
                        string_0_sysvq0asl X60Qii_234 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_208.nit_0);
                        string_0_sysvq0asl X60Qii_235 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_221);
                        NI64 X60Qii_236 = len_4_sysvq0asl(X60Qii_234);
                        NI64 X60Qii_237 = len_4_sysvq0asl(X60Qii_235);
                        string_0_sysvq0asl X60Qii_238 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_236 + X60Qii_237)) + IL64(21))));
                        add_2_sysvq0asl((&X60Qii_238), X60Qii_234);
                        add_2_sysvq0asl((&X60Qii_238), (string_0_sysvq0asl){
                          .bytes_0 = 3203027341038264574ull, .more_0 = (&strlit_0_I4080310114041229190_tesoe6cmr1)}
                        );
                        add_2_sysvq0asl((&X60Qii_238), X60Qii_235);
                        check_0_tesoe6cmr1((X60Qii_233 <= IL64(1)), (*X60Qii_147).label_0, X60Qii_238);
                        {
                          if  (X60Qii_204) {
                            {
                              goto X60Qii_241;}}
                          ;
                          {
                            string_0_sysvq0asl X60Qii_239 = answerText_0_ref3e1grm1((&(*X60Qii_147)), (string_0_sysvq0asl){
                              .bytes_0 = 482906239748ull, .more_0 = NIM_NIL}
                            );
                            NB8 X60Qii_240 = eqQ_21_sysvq0asl(X60Qii_239, (string_0_sysvq0asl){
                              .bytes_0 = 126926575661829ull, .more_0 = NIM_NIL}
                            );
                            if  ((!X60Qii_240)) {
                              {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                nimStrDestroy(X60Qii_239);
                                exc_0_sysvq0asl = X60QexitExc_39;
                                goto X60Qii_241;}}
                            ;
                            nimStrDestroy(X60Qii_239);}
                          check_0_tesoe6cmr1((X60Qii_208.why_0 == IL64(3)), (*X60Qii_147).label_0, (string_0_sysvq0asl){
                            .bytes_0 = 2334106385646905854ull, .more_0 = (&strlit_0_I6852012755774411789_tesoe6cmr1)}
                          );
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          nimStrDestroy(X60Qii_238);
                          nimStrDestroy(X60Qii_235);
                          nimStrDestroy(X60Qii_234);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_231);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_230);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_228);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_227);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_226);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                          nimStrDestroy(X60Qii_218);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                          eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));
                          exc_0_sysvq0asl = X60QexitExc_40;
                          goto X60Qii_250;}
                        X60Qii_241: ;
                        NB8 X60Qii_242 = success_0_opt6oz4ft1((&X60Qii_208));
                        string_0_sysvq0asl X60Qtmp_6 = X60Qdollar_0_ISX57hyX2e0X2eopt6oz4ft1_opt6oz4ft1(X60Qii_208.why_0);
                        string_0_sysvq0asl X60Qii_243 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 7234312004649120766ull, .more_0 = (&strlit_0_I6616152639747121658_tes7afvkn1)}
                        , X60Qtmp_6);
                        check_0_tesoe6cmr1(X60Qii_242, (*X60Qii_147).label_0, X60Qii_243);
                        string_0_sysvq0asl X60Qii_244 = dollarQ_8_sysvq0asl(X60Qii_225.fld_1);
                        string_0_sysvq0asl X60Qii_245 = ampQ_3_sysvq0asl(X60Qii_244, (string_0_sysvq0asl){
                          .bytes_0 = 8295750839044546814ull, .more_0 = (&strlit_0_I17166085074374028585_tes7afvkn1)}
                        );
                        check_0_tesoe6cmr1((X60Qii_225.fld_1 <= ((NF64)(0.000001 * X60Qii_217.fld_1))), (*X60Qii_147).label_0, X60Qii_245);
                        if  (X60Qii_208.why_0 == IL64(1)) {
                          {
                            RefArray_0_ref3e1grm1 X60Qii_246 = answer_0_ref3e1grm1((&(*X60Qii_147)), (string_0_sysvq0asl){
                              .bytes_0 = 114776045089285ull, .more_0 = NIM_NIL}
                            );
                            NF64* X60Qii_247 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_246.f_0), IL64(0));
                            string_0_sysvq0asl X60Qii_248 = dollarQ_8_sysvq0asl(X60Qii_229.fld_1);
                            string_0_sysvq0asl X60Qii_249 = ampQ_3_sysvq0asl(X60Qii_248, (string_0_sysvq0asl){
                              .bytes_0 = 8367808433082474750ull, .more_0 = (&strlit_0_I7207761961176698128_tes7afvkn1)}
                            );
                            check_0_tesoe6cmr1((X60Qii_229.fld_1 <= ((NF64)(((NF64)(((NF64)(2.0 * X60Qii_232.fld_1)) * (*X60Qii_247))) + 1e-9))), (*X60Qii_147).label_0, X60Qii_249);
                            nimStrDestroy(X60Qii_249);
                            nimStrDestroy(X60Qii_248);
                            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_246));}}
                        ;
                        nimStrDestroy(X60Qii_245);
                        nimStrDestroy(X60Qii_244);
                        nimStrDestroy(X60Qii_243);
                        nimStrDestroy(X60Qtmp_6);
                        nimStrDestroy(X60Qii_238);
                        nimStrDestroy(X60Qii_235);
                        nimStrDestroy(X60Qii_234);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_231);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_230);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_228);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_227);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_226);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_224);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_223);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_222);
                        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_219));
                        nimStrDestroy(X60Qii_218);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_216);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_215);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_214);
                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_213);
                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_210);
                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qii_209);
                        eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&X60Qii_208));
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qii_207));}
                      X60Qii_250: ;}
                    X60Qii_200 = ((NI64)(X60Qii_200 + IL64(1)));}
                  X60Qii_201 = len_6_Ikw51oq1_ask5c81m5(X60Qii_150);
                  if (!(X60Qii_200 < X60Qii_201)) break;}}
              ;
              X60Qii_203: ;}
            X60Qii_199: ;
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_149));}
          X60Qii_145 = ((NI64)(X60Qii_145 + IL64(1)));}
        X60Qii_146 = len_6_Ijtdt35_con0ljxz8(X60Qx_103);
        if (!(X60Qii_145 < X60Qii_146)) break;}}
    ;
    X60Qii_148: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_2));
  exc_0_sysvq0asl = X60QexitExc_41;
  return IL64(0);}
ErrorCode_0_sysvq0asl testManners_0_tesoe6cmr1(void){
  NB8 failed_0 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_13;
  {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_138 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(2), IL64(2)}}
      );
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_139 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_138));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_140 = zeros_0_funtz6gny(X60Qx_139, IL64(0));
      if  (X60Qx_140.fld_0) {
        X60Qcode_13 = X60Qx_140.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_140);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_138);
        exc_0_sysvq0asl = X60QexitExc_42;
        goto X60Qexlab_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm X60Qx_141 = lbfgs_0_opt6oz4ft1(X60Qx_140.fld_1, 0.00001, ((NF64)2.220446049250313e-9), IL64(15000), IL64(10), IL64(20), IL64(15000));
      if  (X60Qx_141.fld_0) {
        X60Qcode_13 = X60Qx_141.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qx_141));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_140);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_138);
        exc_0_sysvq0asl = X60QexitExc_43;
        goto X60Qexlab_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&X60Qx_141));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_140);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_138);}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_13 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_13 != NIM_NIL))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      NB8 X60Qxc_3;
      Rtti_0_sysvq0asl* X60QvtableTemp_0;
      if  (((void*)X60Qerr_13) == NIM_NIL) {
        X60Qxc_3 = NIM_TRUE;}
      else {
        X60QvtableTemp_0 = (*X60Qerr_13).d_00.Q.vt_00;
        NB8 X60Qxc_4;
        if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
          X60Qxc_4 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_4 = NIM_FALSE;}
        ;
        X60Qxc_3 = X60Qxc_4;}
      ;
      if  ((!X60Qxc_3)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        failed_0 = NIM_TRUE;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_13;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        exc_0_sysvq0asl = X60QexitExc_44;
        return X60Qcode_13;}
      XC2QXB4Qce_2: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(X60Qerr_13);}}
  X60Qexend_1: ;
  if  ((!failed_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_142 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(3), IL64(4)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_143 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_142));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_144 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_143, IL64(0));
  if  (X60Qx_144.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    exc_0_sysvq0asl = X60QexitExc_45;
    return X60Qx_144.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm w_2 = lbfgs_0_opt6oz4ft1(X60Qx_144.fld_1, 0.00001, ((NF64)2.220446049250313e-9), IL64(15000), IL64(10), IL64(20), IL64(15000));
  if  (w_2.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    exc_0_sysvq0asl = X60QexitExc_46;
    return w_2.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_145 = dtype_0_bachjlq201(w_2.fld_1.x_0);
  if  ((!(X60Qx_145 == IL64(10)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_1 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_14;
  {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_146 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(1)}}
      );
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_147 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_146));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_148 = zeros_0_funtz6gny(X60Qx_147, IL64(0));
      if  (X60Qx_148.fld_0) {
        X60Qcode_14 = X60Qx_148.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_148);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
        exc_0_sysvq0asl = X60QexitExc_47;
        goto X60Qexlab_2;}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_4 = tell_0_opt6oz4ft1((&w_2.fld_1), 1.0, X60Qx_148.fld_1);
      if  (X60QcanRaise_4) {
        X60Qcode_14 = X60QcanRaise_4;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_148);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
        exc_0_sysvq0asl = X60QexitExc_48;
        goto X60Qexlab_2;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_148);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);}}
  goto X60Qexend_3;
  X60Qexlab_2: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_14 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_14 != NIM_NIL))) {
        goto XC2QXB4Qcl_7;}
      ;
      XC2QXB4Qcz_8: ;
      NB8 X60Qxc_5;
      Rtti_0_sysvq0asl* X60QvtableTemp_1;
      if  (((void*)X60Qerr_14) == NIM_NIL) {
        X60Qxc_5 = NIM_TRUE;}
      else {
        X60QvtableTemp_1 = (*X60Qerr_14).d_00.Q.vt_00;
        NB8 X60Qxc_6;
        if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
          X60Qxc_6 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_6 = NIM_FALSE;}
        ;
        X60Qxc_5 = X60Qxc_6;}
      ;
      if  ((!X60Qxc_5)) {
        goto XC2QXB4Qcl_7;}
      ;
      XC2QXB4Qct_5: ;
      {
        failed_1 = NIM_TRUE;}
      goto XC2QXB4Qce_6;
      XC2QXB4Qcl_7: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_14;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
        exc_0_sysvq0asl = X60QexitExc_49;
        return X60Qcode_14;}
      XC2QXB4Qce_6: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(X60Qerr_14);}}
  X60Qexend_3: ;
  if  ((!failed_1)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_149 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(2)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_150 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_149));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slopes_1 = zeros_0_funtz6gny(X60Qx_150, IL64(0));
  if  (slopes_1.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    exc_0_sysvq0asl = X60QexitExc_50;
    return slopes_1.fld_0;}
  ;
  if  (w_2.fld_1.why_0 == IL64(0)) {
    while  (NIM_TRUE) {
      {
        Index_0_braz3ue8c X60Qx_151 = specialIndex_0_braz3ue8c(IL64(2));
        X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
          .a = {
            X60Qx_151}}
        ;
        openArray_0_Iud7g38_ans73xenm X60Qx_152 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_7 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(w_2.fld_1.x_0);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_153 = starQ_3_opeox9hqg(2.0, X60Qxc_7);
        if  (X60Qx_153.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_51;
          return X60Qx_153.fld_0;}
        ;
        seq_0_Izimvvd1_ans73xenm X60Qx_154 = atQ_0_Iob1gro_ask8eew22((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
          .a = {
            1.0, 30.0}}
        );
        openArray_0_I8jqt5c1_ask5c81m5 X60Qx_155 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_154));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_156 = asarray_0_I3vc22c1_ask8eew22(X60Qx_155, IL64(0));
        if  (X60Qx_156.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_52;
          return X60Qx_156.fld_0;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = X60Qx_153.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qx_153.fld_1));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = X60Qx_156.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qx_156.fld_1));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_157 = starQ_0_opeox9hqg(X60Qtmp_7, X60Qtmp_8);
        if  (X60Qx_157.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_157);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_53;
          return X60Qx_157.fld_0;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_5 = assign_0_braz3ue8c(slopes_1.fld_1, X60Qx_152, X60Qx_157.fld_1);
        if  (X60QcanRaise_5) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_157);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_54;
          return X60QcanRaise_5;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_8 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(w_2.fld_1.x_0);
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_9 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(w_2.fld_1.x_0);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_158 = starQ_0_opeox9hqg(X60Qxc_8, X60Qxc_9);
        if  (X60Qx_158.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_158);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_157);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_55;
          return X60Qx_158.fld_0;}
        ;
        seq_0_Izimvvd1_ans73xenm X60Qx_159 = atQ_0_Iob1gro_ask8eew22((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
          .a = {
            1.0, 30.0}}
        );
        openArray_0_I8jqt5c1_ask5c81m5 X60Qx_160 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_159));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_161 = asarray_0_I3vc22c1_ask8eew22(X60Qx_160, IL64(0));
        if  (X60Qx_161.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_161);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_159);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_158);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_157);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_56;
          return X60Qx_161.fld_0;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_158.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qx_158.fld_1));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qx_161.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qx_161.fld_1));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_162 = starQ_0_opeox9hqg(X60Qtmp_9, X60Qtmp_10);
        if  (X60Qx_162.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_162);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_161);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_159);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_158);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_157);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_57;
          return X60Qx_162.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_163 = sum_0_funtz6gny(X60Qx_162.fld_1, NIM_FALSE);
        if  (X60Qx_163.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_163);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_162);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_161);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_159);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_158);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_157);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_58;
          return X60Qx_163.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_164 = toFloat_0_funtz6gny(X60Qx_163.fld_1);
        if  (X60Qx_164.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_163);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_162);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_161);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_159);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_158);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_157);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_59;
          return X60Qx_164.fld_0;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_6 = tell_0_opt6oz4ft1((&w_2.fld_1), X60Qx_164.fld_1, slopes_1.fld_1);
        if  (X60QcanRaise_6) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_163);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_162);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_161);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_159);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_158);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_157);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_60;
          return X60QcanRaise_6;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_163);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_162);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_161);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_159);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_158);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_157);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_156);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_154);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_153);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));}
      if (!(w_2.fld_1.why_0 == IL64(0))) break;}}
  ;
  XC2QXB4Qlx_9: ;
  {
    NB8 X60Qx_167 = success_0_opt6oz4ft1((&w_2.fld_1));
    if  ((!X60Qx_167)) {
      {
        goto X60QL_166;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_168 = abs_0_funtz6gny(w_2.fld_1.x_0);
      if  (X60Qx_168.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_168);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
        exc_0_sysvq0asl = X60QexitExc_61;
        return X60Qx_168.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_169 = max_0_funtz6gny(X60Qx_168.fld_1, NIM_FALSE);
      if  (X60Qx_169.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_169);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_168);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
        exc_0_sysvq0asl = X60QexitExc_62;
        return X60Qx_169.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_170 = toFloat_0_funtz6gny(X60Qx_169.fld_1);
      if  (X60Qx_170.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_169);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_168);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
        exc_0_sysvq0asl = X60QexitExc_63;
        return X60Qx_170.fld_0;}
      ;
      if  (X60Qx_170.fld_1 < 0.00001) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_169);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_168);
          exc_0_sysvq0asl = X60QexitExc_64;
          goto X60QL_165;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_169);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_168);}
    X60QL_166: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_165: ;
  NB8 failed_2 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_15;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_9 = tell_0_opt6oz4ft1((&w_2.fld_1), 0.0, slopes_1.fld_1);
      if  (X60QcanRaise_9) {
        X60Qcode_15 = X60QcanRaise_9;
        goto X60Qexlab_7;}
      ;}}
  goto X60Qexend_8;
  X60Qexlab_7: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_15 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_15 != NIM_NIL))) {
        goto XC2QXB4Qcl_13;}
      ;
      XC2QXB4Qcz_14: ;
      NB8 X60Qxc_10;
      Rtti_0_sysvq0asl* X60QvtableTemp_2;
      if  (((void*)X60Qerr_15) == NIM_NIL) {
        X60Qxc_10 = NIM_TRUE;}
      else {
        X60QvtableTemp_2 = (*X60Qerr_15).d_00.Q.vt_00;
        NB8 X60Qxc_11;
        if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
          X60Qxc_11 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_11 = NIM_FALSE;}
        ;
        X60Qxc_10 = X60Qxc_11;}
      ;
      if  ((!X60Qxc_10)) {
        goto XC2QXB4Qcl_13;}
      ;
      XC2QXB4Qct_11: ;
      {
        failed_2 = NIM_TRUE;}
      goto XC2QXB4Qce_12;
      XC2QXB4Qcl_13: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_15;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
        exc_0_sysvq0asl = X60QexitExc_65;
        return X60Qcode_15;}
      XC2QXB4Qce_12: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(X60Qerr_15);}}
  X60Qexend_8: ;
  if  ((!failed_2)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_171 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      -1.0}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_172 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_171));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_173 = asarray_0_I3vc22c1_ask8eew22(X60Qx_172, IL64(0));
  if  (X60Qx_173.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    exc_0_sysvq0asl = X60QexitExc_66;
    return X60Qx_173.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm lostOne_0 = lbfgs_0_opt6oz4ft1(X60Qx_173.fld_1, 0.00001, ((NF64)2.220446049250313e-9), IL64(15000), IL64(10), IL64(20), IL64(15000));
  if  (lostOne_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    exc_0_sysvq0asl = X60QexitExc_67;
    return lostOne_0.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qtmptup_5 = functionAt_0_ans73xenm((string_0_sysvq0asl){
    .bytes_0 = 8243110633237733895ull, .more_0 = NIM_NIL}
  , lostOne_0.fld_1.x_0);
  if  (X60Qtmptup_5.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    exc_0_sysvq0asl = X60QexitExc_68;
    return X60Qtmptup_5.fld_0;}
  ;
  NF64 value_1 = X60Qtmptup_5.fld_1.fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* slope_1 = X60Qtmptup_5.fld_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qtmptup_5.fld_1.fld_1));
  ErrorCode_0_sysvq0asl X60QcanRaise_10 = tell_0_opt6oz4ft1((&lostOne_0.fld_1), value_1, slope_1);
  if  (X60QcanRaise_10) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    exc_0_sysvq0asl = X60QexitExc_69;
    return X60QcanRaise_10;}
  ;
  {
    if  ((!(lostOne_0.fld_1.why_0 == IL64(6)))) {
      {
        goto X60QL_175;}}
    ;
    {
      NB8 X60Qx_176 = success_0_opt6oz4ft1((&lostOne_0.fld_1));
      if  ((!X60Qx_176)) {
        {
          goto X60QL_174;}}
      ;}
    X60QL_175: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_174: ;
  seq_0_Izimvvd1_ans73xenm X60Qx_177 = atQ_0_Iob1gro_ask8eew22((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
    .a = {
      30.0, 2.0}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_178 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_177));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_179 = asarray_0_I3vc22c1_ask8eew22(X60Qx_178, IL64(0));
  if  (X60Qx_179.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_179);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_177);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    exc_0_sysvq0asl = X60QexitExc_70;
    return X60Qx_179.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm far_0 = lbfgs_0_opt6oz4ft1(X60Qx_179.fld_1, 0.00001, ((NF64)2.220446049250313e-9), IL64(15000), IL64(10), IL64(20), IL64(15000));
  if  (far_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&far_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_179);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_177);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    exc_0_sysvq0asl = X60QexitExc_71;
    return far_0.fld_0;}
  ;
  if  (far_0.fld_1.why_0 == IL64(0)) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qtmptup_6 = functionAt_0_ans73xenm((string_0_sysvq0asl){
          .bytes_0 = 8243110633237733895ull, .more_0 = NIM_NIL}
        , far_0.fld_1.x_0);
        if  (X60Qtmptup_6.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_6);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&far_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_179);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_177);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_72;
          return X60Qtmptup_6.fld_0;}
        ;
        NF64 value_2 = X60Qtmptup_6.fld_1.fld_0;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* slopes_2 = X60Qtmptup_6.fld_1.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&X60Qtmptup_6.fld_1.fld_1));
        ErrorCode_0_sysvq0asl X60QcanRaise_11 = tell_0_opt6oz4ft1((&far_0.fld_1), value_2, slopes_2);
        if  (X60QcanRaise_11) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_2);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_6);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&far_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_179);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_177);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
          exc_0_sysvq0asl = X60QexitExc_73;
          return X60QcanRaise_11;}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_6);}
      if (!(far_0.fld_1.why_0 == IL64(0))) break;}}
  ;
  XC2QXB4Qlx_15: ;
  {
    NB8 X60Qx_182 = success_0_opt6oz4ft1((&far_0.fld_1));
    if  ((!X60Qx_182)) {
      {
        goto X60QL_181;}}
    ;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_11 = far_0.fld_1.x_0;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1((&far_0.fld_1.x_0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_183 = minusQ_1_opeox9hqg(X60Qtmp_11, 1.0);
      if  (X60Qx_183.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_183);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&far_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_179);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_177);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
        exc_0_sysvq0asl = X60QexitExc_74;
        return X60Qx_183.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_184 = abs_0_funtz6gny(X60Qx_183.fld_1);
      if  (X60Qx_184.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_184);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_183);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&far_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_179);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_177);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
        exc_0_sysvq0asl = X60QexitExc_75;
        return X60Qx_184.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_185 = max_0_funtz6gny(X60Qx_184.fld_1, NIM_FALSE);
      if  (X60Qx_185.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_184);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_183);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&far_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_179);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_177);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
        exc_0_sysvq0asl = X60QexitExc_76;
        return X60Qx_185.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_186 = toFloat_0_funtz6gny(X60Qx_185.fld_1);
      if  (X60Qx_186.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_184);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_183);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&far_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_179);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_177);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
        exc_0_sysvq0asl = X60QexitExc_77;
        return X60Qx_186.fld_0;}
      ;
      if  (X60Qx_186.fld_1 < 0.00001) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_185);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_184);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_183);
          exc_0_sysvq0asl = X60QexitExc_78;
          goto X60QL_180;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_184);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_183);}
    X60QL_181: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_180: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&far_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_179);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_177);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slope_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qtmptup_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&lostOne_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_173);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_171);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(slopes_1);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1((&w_2));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qx_144);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
  exc_0_sysvq0asl = X60QexitExc_79;
  return IL64(0);}
ErrorCode_0_sysvq0asl main_0_tesoe6cmr1(void){
  {
    Backend_0_dis5o5k5u1 X60Qii_251 = IL64(0);
    {
      {
        NB8 X60Qii_253 = held_0_defnmf4di(IL64(10), X60Qii_251);
        if  ((!X60Qii_253)) {
          {
            goto X60Qii_254;}}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = testDescents_0_tesoe6cmr1(X60Qii_251);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = testRegressions_0_tesoe6cmr1(X60Qii_251);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;}
      X60Qii_254: ;}
    if  (X60Qii_251 == IL64(2)) {
      {
        goto X60Qii_252;}}
    ;
    while  (NIM_TRUE) {
      X60Qii_251 = ((Backend_0_dis5o5k5u1)(X60Qii_251 + ((Backend_0_dis5o5k5u1)IL64(1))));
      {
        {
          NB8 X60Qrot_255 = held_0_defnmf4di(IL64(10), X60Qii_251);
          if  ((!X60Qrot_255)) {
            {
              goto X60Qrot_258;}}
          ;
          ErrorCode_0_sysvq0asl X60Qrot_256 = testDescents_0_tesoe6cmr1(X60Qii_251);
          if  (X60Qrot_256) {
            return X60Qrot_256;}
          ;
          ErrorCode_0_sysvq0asl X60Qrot_257 = testRegressions_0_tesoe6cmr1(X60Qii_251);
          if  (X60Qrot_257) {
            return X60Qrot_257;}
          ;}
        X60Qrot_258: ;}
      if (!((!(X60Qii_251 == IL64(2))))) break;}
    X60Qii_252: ;}
  XC2QXB4Qlx_1: ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = testSearch_0_tesoe6cmr1();
  if  (X60QcanRaise_2) {
    return X60QcanRaise_2;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_3 = testManners_0_tesoe6cmr1();
  if  (X60QcanRaise_3) {
    return X60QcanRaise_3;}
  ;
  return IL64(0);}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_tesoe6cmr1(NI64 sizeX60Qb_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_24;
  if  (sizeX60Qb_1 == IL64(0)) {
    result_24 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_35;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_1, sizeof(NF64), &X60QconstRefTempX60Qh_35);
        memSize_0 = X60QconstRefTempX60Qh_35;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_37;}
        ;
        XC2QXB4QczX60Qh_36: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_1))) {
          goto XC2QXB4QceX60Qh_38;}
        ;
        XC2QXB4QctX60Qh_37: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_38: ;
        returnLabelX60Qh_39: ;}}
    void* X60Qx_196 = alloc_1_sysvq0asl(memSize_0);
    result_24 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = ((NF64*)X60Qx_196)}
    ;
    if  ((!(result_24.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_197 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_24.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_24;}
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_tesoe6cmr1(seq_0_Izimvvd1_ans73xenm* sX60Qb_19, NI64 iX60Qb_7){
  NF64* result_36;
  result_36 = (&(*sX60Qb_19).data_0[iX60Qb_7]);
  return result_36;}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesoe6cmr1(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_18, NI64 idxX60Qb_2){
  RefCase_0_ref3e1grm1* result_63;
  result_63 = (&xX60Qb_18.a_0[idxX60Qb_2]);
  return result_63;}
static inline NF64* getQ_11_In0lw1jX60Qbody_0_tesoe6cmr1(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_19, NI64 idxX60Qb_3){
  NF64* result_71;
  result_71 = (&xX60Qb_19.a_0[idxX60Qb_3]);
  return result_71;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0){
  eQwasmovedQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_603 = dest_0.fld_1;
    {
      if  (destX60Qh_603) {
        NB8 X60QxX60Qh_604 = arcDec_0_sysvq0asl((&(*destX60Qh_603).r_00));
        if  (X60QxX60Qh_604) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_603).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_603);}
        ;}
      ;
      returnLabelX60Qh_605: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0){
  eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm destX60Qh_606 = dest_0.fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_608 = destX60Qh_606.fld_1;
        {
          if  (destX60Qh_608) {
            NB8 X60QxX60Qh_609 = arcDec_0_sysvq0asl((&(*destX60Qh_608).r_00));
            if  (X60QxX60Qh_609) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_608).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_608);}
            ;}
          ;
          returnLabelX60Qh_610: ;}}
      returnLabelX60Qh_607: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesoe6cmr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_611 = (&(*dest_0).fld_1);
    {
      eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*destX60Qh_611).fld_0));
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_613 = (*destX60Qh_611).fld_1;
        {
          if  (destX60Qh_613) {
            NB8 X60QxX60Qh_614 = arcDec_0_sysvq0asl((&(*destX60Qh_613).r_00));
            if  (X60QxX60Qh_614) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_613).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_613);}
            ;}
          ;
          returnLabelX60Qh_615: ;}}
      returnLabelX60Qh_612: ;}}}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      Exception_0_sysvq0asl* X60QvtableTemp_3 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_3).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_3)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
N_NOINLINE void X60Qini_0_tesoe6cmr1(void){
  if (X60QiniGuard_0_tesoe6cmr1){
    return;}
  X60QiniGuard_0_tesoe6cmr1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  X60Qini_0_jud0a8e9p1();
  ErrorCode_0_sysvq0asl X60Qcode_16;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tesoe6cmr1();
      if  (X60QcanRaise_2) {
        X60Qcode_16 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_16 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_16);
      string_0_sysvq0asl X60Qx_188 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      , (*e_0).d_00.Q.msg_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qx_188);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      nimStrDestroy(X60Qx_188);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesoe6cmr1(X60Qerr_16);}}
  X60Qexend_1: ;}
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
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
static inline NI64 len_3_Iiitoqm1_con0ljxz8(seq_0_Ikibori_con0ljxz8 s_89){
  NI64 result_149;
  result_149 = s_89.len_0;
  return result_149;}
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87){
  openArray_0_Is78vjs1_con0ljxz8 result_145;
  RefCase_0_ref3e1grm1* X60Qx_2238;
  {
    {
      X60Qx_2238 = (*s_87).data_0;
      returnLabelX60Qh_817: ;}}
  result_145 = (openArray_0_Is78vjs1_con0ljxz8){
    .a_0 = X60Qx_2238, .len_0 = (*s_87).len_0}
  ;
  return result_145;}
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74){
  NI64 result_237;
  result_237 = a_74.len_0;
  return result_237;}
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
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8){
  openArray_0_Iud7g38_ans73xenm result_48;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_48 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_48 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = ((Index_0_braz3ue8c*)(&(*x_8))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_48;}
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
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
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
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I4t9o4d_ask5c81m5(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5* x_17){
  openArray_0_I8jqt5c1_ask5c81m5 result_88;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_88 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_88 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = ((NF64*)(&(*x_17))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_88;}
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16){
  NI64 result_110;
  result_110 = a_16.len_0;
  return result_110;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline NI64 abs_0_Ibvf099_bufycwoyy1(NI64 x_17){
  NI64 result_49;
  NI64 X60Qx_179;
  if  (x_17 < IL64(0)) {
    {
      X60Qx_179 = ((NI64)- x_17);}}
  else {
    {
      X60Qx_179 = x_17;}}
  ;
  result_49 = X60Qx_179;
  return result_49;}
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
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
