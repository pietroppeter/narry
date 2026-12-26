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
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct LinearRegression_0_linvt8yul{
  NB8 fitIntercept_0;
  NF64 tol_0;}
LinearRegression_0_linvt8yul;
typedef struct FittedLinearRegression_0_linvt8yul{
  LinearRegression_0_linvt8yul settings_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* coef_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* intercept_0;
  NI64 rank_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* singular_0;}
FittedLinearRegression_0_linvt8yul;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul{
  ErrorCode_0_sysvq0asl fld_0;
  FittedLinearRegression_0_linvt8yul fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul;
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
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS0_braz3ue8c{
  NI64 a[IL64(0)];}
X60Qt_0_IAarrayAiS64ZS0_braz3ue8c;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;
  NI64 fld_2;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_3;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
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
void eQdestroyQ_SX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_linvt8yul(FittedLinearRegression_0_linvt8yul* dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* dest_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_linvt8yul(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm checkedRows_0_cheybldiy1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0, NI64 columns_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern LongString_0_sysvq0asl const strlit_0_I3329311491482082729_lingkalot;
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_136, NI64 axis_24, NB8 keepdims_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_5_funtz6gny(NI64 n_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_2_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot lstsq_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_5, NF64 cond_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm T_5_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_95);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern string_0_sysvq0asl collectionToString_0_Irkicjn_elef3abwb1(openArray_0_Ij9i6zj_alg6wab0a x_43, string_0_sysvq0asl prefix_1, string_0_sysvq0asl suffix_1);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_41, NI64 x2_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_110, NI64 axis_8, NB8 keepdims_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_3_opeox9hqg(NF64 x1_58, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_58);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_122, NF64 x2_122);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_3_opeox9hqg(NF64 x1_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_11);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_8_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_8, NF64 x1_130, NF64 x2_130);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_24, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_24);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_135, NB8 keepdims_26);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
LongString_0_sysvq0asl const strlit_0_I9902928478167115564_linvt8yul = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " rows, and y has "}
;
LongString_0_sysvq0asl const strlit_0_I2974498899531932882_linvt8yul = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "y has the shape "}
;
LongString_0_sysvq0asl const strlit_0_I7550203922142043290_linvt8yul = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", and the answers "}
;
LinearRegression_0_linvt8yul linearRegression_0_linvt8yul(NB8 fitIntercept_0, NF64 tol_0){
  LinearRegression_0_linvt8yul result_0;
  result_0 = (LinearRegression_0_linvt8yul){
    .fitIntercept_0 = fitIntercept_0, .tol_0 = tol_0}
  ;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul fit_0_linvt8yul(LinearRegression_0_linvt8yul s_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul result_1;
  {
    {
      {
        FittedLinearRegression_0_linvt8yul* destX60Qh_3 = (&(*(&result_1)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_5 = (&(*destX60Qh_3).coef_0);
            {
              (*destX60Qh_5) = NIM_NIL;
              returnLabelX60Qh_6: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_7 = (&(*destX60Qh_3).intercept_0);
            {
              (*destX60Qh_7) = NIM_NIL;
              returnLabelX60Qh_8: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_9 = (&(*destX60Qh_3).singular_0);
            {
              (*destX60Qh_9) = NIM_NIL;
              returnLabelX60Qh_10: ;}}
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_1.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rows_0 = checkedRows_0_cheybldiy1(X_0, IL64(-1));
  if  (rows_0.fld_0) {
    result_1.fld_0 = rows_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_13 = rows_0.fld_1;
          {
            if  (destX60Qh_13) {
              NB8 X60QxX60Qh_14 = arcDec_0_sysvq0asl((&(*destX60Qh_13).r_00));
              if  (X60QxX60Qh_14) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_13).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_13);}
              ;}
            ;
            returnLabelX60Qh_15: ;}}
        returnLabelX60Qh_12: ;}}
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_1;}
  ;
  {
    NI64 X60Qx_1 = ndim_0_funtz6gny(y_0);
    if  (X60Qx_1 == IL64(1)) {
      {
        goto X60QL_0;}}
    ;
    {
      NI64 X60Qx_2 = ndim_0_funtz6gny(y_0);
      if  (X60Qx_2 == IL64(2)) {
        {
          goto X60QL_0;}}
      ;}
    NI64 X60Qx_3 = ndim_0_funtz6gny(y_0);
    string_0_sysvq0asl X60Qdc_1;
    {
      {
        nimStrWasMoved((&X60Qdc_1));
        X60Qdc_1 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_1), X60Qx_3);
        returnLabelX60Qh_18: ;}}
    NI64 X60Qx_4 = len_4_sysvq0asl(X60Qdc_1);
    string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_4 + IL64(37))));
    add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
      .bytes_0 = 9134061450721542ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
    add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
      .bytes_0 = 2318354787837485310ull, .more_0 = (&strlit_0_I3329311491482082729_lingkalot)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
    if  (X60QcanRaise_0) {
      result_1.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_21 = rows_0.fld_1;
            {
              if  (destX60Qh_21) {
                NB8 X60QxX60Qh_22 = arcDec_0_sysvq0asl((&(*destX60Qh_21).r_00));
                if  (X60QxX60Qh_22) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_21).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_21);}
                ;}
              ;
              returnLabelX60Qh_23: ;}}
          returnLabelX60Qh_20: ;}}
      exc_0_sysvq0asl = X60QexitExc_1;
      return result_1;}
    ;
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);}
  X60QL_0: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_5 = shape_0_bachjlq201(y_0);
  NI64* X60Qx_6;
  {
    {
      if  ((!(IL64(0) < (*(&X60Qx_5)).len_0))) {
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
          X60Qx_6 = (&(*(&(*(&X60Qx_5)))).data_0[IL64(0)]);
          returnLabelX60Qh_31: ;}}
      returnLabelX60Qh_27: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_7 = shape_0_bachjlq201(X_0);
  NI64* X60Qx_8;
  {
    {
      if  ((!(IL64(0) < (*(&X60Qx_7)).len_0))) {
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
          X60Qx_8 = (&(*(&(*(&X60Qx_7)))).data_0[IL64(0)]);
          returnLabelX60Qh_39: ;}}
      returnLabelX60Qh_35: ;}}
  if  ((!((*X60Qx_6) == (*X60Qx_8)))) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_9 = shape_0_bachjlq201(X_0);
      NI64* X60Qx_10;
      {
        {
          if  ((!(IL64(0) < (*(&X60Qx_9)).len_0))) {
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
              X60Qx_10 = (&(*(&(*(&X60Qx_9)))).data_0[IL64(0)]);
              returnLabelX60Qh_47: ;}}
          returnLabelX60Qh_43: ;}}
      string_0_sysvq0asl X60Qdc_3;
      {
        NI64 xX60Qh_48 = (*X60Qx_10);
        {
          nimStrWasMoved((&X60Qdc_3));
          X60Qdc_3 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_3), xX60Qh_48);
          returnLabelX60Qh_50: ;}}
      seq_0_Iotb7mc_alg6wab0a X60Qx_11 = shape_0_bachjlq201(y_0);
      NI64* X60Qx_12;
      {
        {
          if  ((!(IL64(0) < (*(&X60Qx_11)).len_0))) {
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
              X60Qx_12 = (&(*(&(*(&X60Qx_11)))).data_0[IL64(0)]);
              returnLabelX60Qh_58: ;}}
          returnLabelX60Qh_54: ;}}
      string_0_sysvq0asl X60Qdc_4;
      {
        NI64 xX60Qh_59 = (*X60Qx_12);
        {
          nimStrWasMoved((&X60Qdc_4));
          X60Qdc_4 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_4), xX60Qh_59);
          returnLabelX60Qh_61: ;}}
      NI64 X60Qx_13 = len_4_sysvq0asl(X60Qdc_3);
      NI64 X60Qx_14 = len_4_sysvq0asl(X60Qdc_4);
      string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_13 + X60Qx_14)) + IL64(23))));
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 9134061450713094ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_5), X60Qdc_3);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 2318354864997015806ull, .more_0 = (&strlit_0_I9902928478167115564_linvt8yul)}
      );
      add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_5);
      if  (X60QcanRaise_1) {
        result_1.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_5);
        nimStrDestroy(X60Qdc_4);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_11);
        nimStrDestroy(X60Qdc_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_9);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_64 = rows_0.fld_1;
              {
                if  (destX60Qh_64) {
                  NB8 X60QxX60Qh_65 = arcDec_0_sysvq0asl((&(*destX60Qh_64).r_00));
                  if  (X60QxX60Qh_65) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_64).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_64);}
                  ;}
                ;
                returnLabelX60Qh_66: ;}}
            returnLabelX60Qh_63: ;}}
        exc_0_sysvq0asl = X60QexitExc_2;
        return result_1;}
      ;
      nimStrDestroy(X60Qdc_5);
      nimStrDestroy(X60Qdc_4);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_11);
      nimStrDestroy(X60Qdc_3);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_9);}}
  ;
  DType_0_dtyez3dct1 X60Qx_15 = dtype_0_bachjlq201(rows_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm told_0 = astype_0_bachjlq201(y_0, X60Qx_15, NIM_FALSE);
  if  (told_0.fld_0) {
    result_1.fld_0 = told_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_69 = told_0.fld_1;
          {
            if  (destX60Qh_69) {
              NB8 X60QxX60Qh_70 = arcDec_0_sysvq0asl((&(*destX60Qh_69).r_00));
              if  (X60QxX60Qh_70) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_69).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_69);}
              ;}
            ;
            returnLabelX60Qh_71: ;}}
        returnLabelX60Qh_68: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_74 = rows_0.fld_1;
          {
            if  (destX60Qh_74) {
              NB8 X60QxX60Qh_75 = arcDec_0_sysvq0asl((&(*destX60Qh_74).r_00));
              if  (X60QxX60Qh_75) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_74).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_74);}
              ;}
            ;
            returnLabelX60Qh_76: ;}}
        returnLabelX60Qh_73: ;}}
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_1;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm X60Qx_16;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_79 = (&(*(&X60Qx_16)).fld_0);
        {
          (*destX60Qh_79) = NIM_NIL;
          returnLabelX60Qh_80: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_81 = (&(*(&X60Qx_16)).fld_1);
        {
          (*destX60Qh_81) = NIM_NIL;
          returnLabelX60Qh_82: ;}}
      returnLabelX60Qh_78: ;}}
  if  (s_0.fitIntercept_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_17 = mean_1_funtz6gny(rows_0.fld_1, IL64(0), NIM_FALSE);
      if  (X60Qx_17.fld_0) {
        result_1.fld_0 = X60Qx_17.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_85 = X60Qx_17.fld_1;
              {
                if  (destX60Qh_85) {
                  NB8 X60QxX60Qh_86 = arcDec_0_sysvq0asl((&(*destX60Qh_85).r_00));
                  if  (X60QxX60Qh_86) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_85).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_85);}
                  ;}
                ;
                returnLabelX60Qh_87: ;}}
            returnLabelX60Qh_84: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_90 = X60Qx_16.fld_0;
              {
                if  (destX60Qh_90) {
                  NB8 X60QxX60Qh_91 = arcDec_0_sysvq0asl((&(*destX60Qh_90).r_00));
                  if  (X60QxX60Qh_91) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_90).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_90);}
                  ;}
                ;
                returnLabelX60Qh_92: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_93 = X60Qx_16.fld_1;
              {
                if  (destX60Qh_93) {
                  NB8 X60QxX60Qh_94 = arcDec_0_sysvq0asl((&(*destX60Qh_93).r_00));
                  if  (X60QxX60Qh_94) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_93).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_93);}
                  ;}
                ;
                returnLabelX60Qh_95: ;}}
            returnLabelX60Qh_89: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_98 = told_0.fld_1;
              {
                if  (destX60Qh_98) {
                  NB8 X60QxX60Qh_99 = arcDec_0_sysvq0asl((&(*destX60Qh_98).r_00));
                  if  (X60QxX60Qh_99) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_98).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_98);}
                  ;}
                ;
                returnLabelX60Qh_100: ;}}
            returnLabelX60Qh_97: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_103 = rows_0.fld_1;
              {
                if  (destX60Qh_103) {
                  NB8 X60QxX60Qh_104 = arcDec_0_sysvq0asl((&(*destX60Qh_103).r_00));
                  if  (X60QxX60Qh_104) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_103).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_103);}
                  ;}
                ;
                returnLabelX60Qh_105: ;}}
            returnLabelX60Qh_102: ;}}
        exc_0_sysvq0asl = X60QexitExc_4;
        return result_1;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_18 = mean_1_funtz6gny(told_0.fld_1, IL64(0), NIM_FALSE);
      if  (X60Qx_18.fld_0) {
        result_1.fld_0 = X60Qx_18.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_108 = X60Qx_18.fld_1;
              {
                if  (destX60Qh_108) {
                  NB8 X60QxX60Qh_109 = arcDec_0_sysvq0asl((&(*destX60Qh_108).r_00));
                  if  (X60QxX60Qh_109) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_108).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_108);}
                  ;}
                ;
                returnLabelX60Qh_110: ;}}
            returnLabelX60Qh_107: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_113 = X60Qx_17.fld_1;
              {
                if  (destX60Qh_113) {
                  NB8 X60QxX60Qh_114 = arcDec_0_sysvq0asl((&(*destX60Qh_113).r_00));
                  if  (X60QxX60Qh_114) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_113).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_113);}
                  ;}
                ;
                returnLabelX60Qh_115: ;}}
            returnLabelX60Qh_112: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_118 = X60Qx_16.fld_0;
              {
                if  (destX60Qh_118) {
                  NB8 X60QxX60Qh_119 = arcDec_0_sysvq0asl((&(*destX60Qh_118).r_00));
                  if  (X60QxX60Qh_119) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_118).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_118);}
                  ;}
                ;
                returnLabelX60Qh_120: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_121 = X60Qx_16.fld_1;
              {
                if  (destX60Qh_121) {
                  NB8 X60QxX60Qh_122 = arcDec_0_sysvq0asl((&(*destX60Qh_121).r_00));
                  if  (X60QxX60Qh_122) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_121).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_121);}
                  ;}
                ;
                returnLabelX60Qh_123: ;}}
            returnLabelX60Qh_117: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_126 = told_0.fld_1;
              {
                if  (destX60Qh_126) {
                  NB8 X60QxX60Qh_127 = arcDec_0_sysvq0asl((&(*destX60Qh_126).r_00));
                  if  (X60QxX60Qh_127) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_126).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_126);}
                  ;}
                ;
                returnLabelX60Qh_128: ;}}
            returnLabelX60Qh_125: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_131 = rows_0.fld_1;
              {
                if  (destX60Qh_131) {
                  NB8 X60QxX60Qh_132 = arcDec_0_sysvq0asl((&(*destX60Qh_131).r_00));
                  if  (X60QxX60Qh_132) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_131).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_131);}
                  ;}
                ;
                returnLabelX60Qh_133: ;}}
            returnLabelX60Qh_130: ;}}
        exc_0_sysvq0asl = X60QexitExc_5;
        return result_1;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_0 = X60Qx_17.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_134 = (&X60Qx_17.fld_1);
        {
          (*destX60Qh_134) = NIM_NIL;
          returnLabelX60Qh_135: ;}}
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qx_18.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_136 = (&X60Qx_18.fld_1);
        {
          (*destX60Qh_136) = NIM_NIL;
          returnLabelX60Qh_137: ;}}
      X60Qx_16 = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
        .fld_0 = X60Qtmp_0, .fld_1 = X60Qtmp_1}
      ;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_140 = X60Qx_18.fld_1;
            {
              if  (destX60Qh_140) {
                NB8 X60QxX60Qh_141 = arcDec_0_sysvq0asl((&(*destX60Qh_140).r_00));
                if  (X60QxX60Qh_141) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_140).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_140);}
                ;}
              ;
              returnLabelX60Qh_142: ;}}
          returnLabelX60Qh_139: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_145 = X60Qx_17.fld_1;
            {
              if  (destX60Qh_145) {
                NB8 X60QxX60Qh_146 = arcDec_0_sysvq0asl((&(*destX60Qh_145).r_00));
                if  (X60QxX60Qh_146) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_145).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_145);}
                ;}
              ;
              returnLabelX60Qh_147: ;}}
          returnLabelX60Qh_144: ;}}}}
  else {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_19 = shape_0_bachjlq201(X_0);
      NI64* X60Qx_20;
      {
        {
          if  ((!(IL64(1) < (*(&X60Qx_19)).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(1)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_20 = (&(*(&(*(&X60Qx_19)))).data_0[IL64(1)]);
              returnLabelX60Qh_155: ;}}
          returnLabelX60Qh_151: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = zeros_5_funtz6gny((*X60Qx_20), rows_0.fld_1);
      if  (X60Qx_21.fld_0) {
        result_1.fld_0 = X60Qx_21.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_158 = X60Qx_21.fld_1;
              {
                if  (destX60Qh_158) {
                  NB8 X60QxX60Qh_159 = arcDec_0_sysvq0asl((&(*destX60Qh_158).r_00));
                  if  (X60QxX60Qh_159) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_158).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_158);}
                  ;}
                ;
                returnLabelX60Qh_160: ;}}
            returnLabelX60Qh_157: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_19);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_163 = X60Qx_16.fld_0;
              {
                if  (destX60Qh_163) {
                  NB8 X60QxX60Qh_164 = arcDec_0_sysvq0asl((&(*destX60Qh_163).r_00));
                  if  (X60QxX60Qh_164) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_163).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_163);}
                  ;}
                ;
                returnLabelX60Qh_165: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_166 = X60Qx_16.fld_1;
              {
                if  (destX60Qh_166) {
                  NB8 X60QxX60Qh_167 = arcDec_0_sysvq0asl((&(*destX60Qh_166).r_00));
                  if  (X60QxX60Qh_167) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_166).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_166);}
                  ;}
                ;
                returnLabelX60Qh_168: ;}}
            returnLabelX60Qh_162: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_171 = told_0.fld_1;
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
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_176 = rows_0.fld_1;
              {
                if  (destX60Qh_176) {
                  NB8 X60QxX60Qh_177 = arcDec_0_sysvq0asl((&(*destX60Qh_176).r_00));
                  if  (X60QxX60Qh_177) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_176).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_176);}
                  ;}
                ;
                returnLabelX60Qh_178: ;}}
            returnLabelX60Qh_175: ;}}
        exc_0_sysvq0asl = X60QexitExc_6;
        return result_1;}
      ;
      X60Qt_0_IAarrayAiS64ZS0_braz3ue8c X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS0_braz3ue8c){
        .a = {
          }}
      ;
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_22;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(-1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60Qx_22 = (openArray_0_Ij9i6zj_alg6wab0a){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60Qx_22 = (openArray_0_Ij9i6zj_alg6wab0a){
                .a_0 = ((NI64*)(&(*(&X60QconstRefTemp_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(-1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_181: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_23 = zeros_2_funtz6gny(X60Qx_22, rows_0.fld_1);
      if  (X60Qx_23.fld_0) {
        result_1.fld_0 = X60Qx_23.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_184 = X60Qx_23.fld_1;
              {
                if  (destX60Qh_184) {
                  NB8 X60QxX60Qh_185 = arcDec_0_sysvq0asl((&(*destX60Qh_184).r_00));
                  if  (X60QxX60Qh_185) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_184).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_184);}
                  ;}
                ;
                returnLabelX60Qh_186: ;}}
            returnLabelX60Qh_183: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_189 = X60Qx_21.fld_1;
              {
                if  (destX60Qh_189) {
                  NB8 X60QxX60Qh_190 = arcDec_0_sysvq0asl((&(*destX60Qh_189).r_00));
                  if  (X60QxX60Qh_190) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_189).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_189);}
                  ;}
                ;
                returnLabelX60Qh_191: ;}}
            returnLabelX60Qh_188: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_19);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_194 = X60Qx_16.fld_0;
              {
                if  (destX60Qh_194) {
                  NB8 X60QxX60Qh_195 = arcDec_0_sysvq0asl((&(*destX60Qh_194).r_00));
                  if  (X60QxX60Qh_195) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_194).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_194);}
                  ;}
                ;
                returnLabelX60Qh_196: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_197 = X60Qx_16.fld_1;
              {
                if  (destX60Qh_197) {
                  NB8 X60QxX60Qh_198 = arcDec_0_sysvq0asl((&(*destX60Qh_197).r_00));
                  if  (X60QxX60Qh_198) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_197).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_197);}
                  ;}
                ;
                returnLabelX60Qh_199: ;}}
            returnLabelX60Qh_193: ;}}
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(told_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_0);
        exc_0_sysvq0asl = X60QexitExc_7;
        return result_1;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = X60Qx_21.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_200 = (&X60Qx_21.fld_1);
        {
          (*destX60Qh_200) = NIM_NIL;
          returnLabelX60Qh_201: ;}}
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_23.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_23.fld_1));
      X60Qx_16 = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
        .fld_0 = X60Qtmp_2, .fld_1 = X60Qtmp_3}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_23);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_21);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_19);}}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm X60Qtmptup_0 = X60Qx_16;
  eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul((&X60Qx_16));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* left_0 = X60Qtmptup_0.fld_0;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qtmptup_0.fld_0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* up_0 = X60Qtmptup_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qtmptup_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = rows_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&rows_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(left_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = minusQ_0_opeox9hqg(X60Qtmp_4, X60Qxc_0);
  if  (X60Qx_24.fld_0) {
    result_1.fld_0 = X60Qx_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_24);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(up_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(left_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(told_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_0);
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = told_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&told_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(up_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = minusQ_0_opeox9hqg(X60Qtmp_5, X60Qxc_1);
  if  (X60Qx_25.fld_0) {
    result_1.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_24);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(up_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(left_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(told_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_0);
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot found_0 = lstsq_0_lingkalot(X60Qx_24.fld_1, X60Qx_25.fld_1, s_0.tol_0);
  if  (found_0.fld_0) {
    result_1.fld_0 = found_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_linvt8yul((&found_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_24);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(up_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(left_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(told_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_0);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_26;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_26));
  NI64 X60Qx_27 = ndim_0_funtz6gny(y_0);
  if  (X60Qx_27 == IL64(2)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = T_5_funtz6gny(found_0.fld_1.fld_0);
      if  (X60Qx_28.fld_0) {
        result_1.fld_0 = X60Qx_28.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_28);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_linvt8yul((&found_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_24);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(up_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(left_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qx_16);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(told_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_0);
        exc_0_sysvq0asl = X60QexitExc_11;
        return result_1;}
      ;
      X60Qx_26 = X60Qx_28.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_28.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_28);}}
  else {
    {
      X60Qx_26 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(found_0.fld_1.fld_0);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_29;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_29));
  if  (s_0.fitIntercept_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = XE2QX88QX99Q_0_opeox9hqg(left_0, found_0.fld_1.fld_0);
      if  (X60Qx_30.fld_0) {
        result_1.fld_0 = X60Qx_30.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_30);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_29);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_linvt8yul((&found_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_24);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(up_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(left_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qx_16);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(told_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_0);
        exc_0_sysvq0asl = X60QexitExc_12;
        return result_1;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = up_0;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&up_0));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = X60Qx_30.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_30.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = minusQ_0_opeox9hqg(X60Qtmp_6, X60Qtmp_7);
      if  (X60Qx_31.fld_0) {
        result_1.fld_0 = X60Qx_31.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_31);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_30);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_29);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_linvt8yul((&found_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_24);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(up_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(left_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qx_16);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(told_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_0);
        exc_0_sysvq0asl = X60QexitExc_13;
        return result_1;}
      ;
      X60Qx_29 = X60Qx_31.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_31.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_31);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_30);}}
  else {
    {
      X60Qx_29 = up_0;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&up_0));}}
  ;
  FittedLinearRegression_0_linvt8yul* X60Qlhs_8 = (&result_1.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_26;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qx_29;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_11 = found_0.fld_1.fld_3;
  eQdestroyQ_SX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_linvt8yul((&(*X60Qlhs_8)));
  FittedLinearRegression_0_linvt8yul X60Qtmp_12 = (FittedLinearRegression_0_linvt8yul){
    .settings_0 = s_0, .coef_0 = X60Qtmp_9, .intercept_0 = X60Qtmp_10, .rank_0 = found_0.fld_1.fld_2, .singular_0 = X60Qtmp_11}
  ;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&found_0.fld_1.fld_3));
  (*X60Qlhs_8) = X60Qtmp_12;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_linvt8yul((&found_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_25);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_24);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(up_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(left_0);
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qtmptup_0);
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qx_16);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(told_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_0);
  exc_0_sysvq0asl = X60QexitExc_14;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predict_0_linvt8yul(FittedLinearRegression_0_linvt8yul* m_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&result_3));
  result_3.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_32 = shape_0_bachjlq201((*m_0).coef_0);
  NI64 X60Qx_33 = ndim_0_funtz6gny((*m_0).coef_0);
  NI64* X60Qx_34 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_32), ((NI64)(X60Qx_33 - IL64(1))));
  NI64 columns_0 = (*X60Qx_34);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rows_1 = checkedRows_0_cheybldiy1(X_1, columns_0);
  if  (rows_1.fld_0) {
    result_3.fld_0 = rows_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_32);
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_35;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_35));
  NI64 X60Qx_36 = ndim_0_funtz6gny((*m_0).coef_0);
  if  (X60Qx_36 == IL64(2)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_37 = T_5_funtz6gny((*m_0).coef_0);
      if  (X60Qx_37.fld_0) {
        result_3.fld_0 = X60Qx_37.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_37);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_35);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_32);
        exc_0_sysvq0asl = X60QexitExc_16;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_38 = XE2QX88QX99Q_0_opeox9hqg(rows_1.fld_1, X60Qx_37.fld_1);
      if  (X60Qx_38.fld_0) {
        result_3.fld_0 = X60Qx_38.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_37);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_35);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_32);
        exc_0_sysvq0asl = X60QexitExc_17;
        return result_3;}
      ;
      X60Qx_35 = X60Qx_38.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_38.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_38);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_37);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_39 = XE2QX88QX99Q_0_opeox9hqg(rows_1.fld_1, (*m_0).coef_0);
      if  (X60Qx_39.fld_0) {
        result_3.fld_0 = X60Qx_39.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_39);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_35);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_32);
        exc_0_sysvq0asl = X60QexitExc_18;
        return result_3;}
      ;
      X60Qx_35 = X60Qx_39.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_39.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_39);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = X60Qx_35;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_35));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((*m_0).intercept_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_13, X60Qxc_2);
  if  (X60QcanRaise_0.fld_0) {
    result_3.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60QcanRaise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_35);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_32);
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_14 = (&result_3.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((*X60Qlhs_14));
  (*X60Qlhs_14) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60QcanRaise_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_35);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(rows_1);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_32);
  exc_0_sysvq0asl = X60QexitExc_20;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm score_0_linvt8yul(FittedLinearRegression_0_linvt8yul* m_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_4;
  result_4.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm guesses_0 = predict_0_linvt8yul((&(*m_1)), X_2);
  if  (guesses_0.fld_0) {
    result_4.fld_0 = guesses_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_204 = guesses_0.fld_1;
          {
            if  (destX60Qh_204) {
              NB8 X60QxX60Qh_205 = arcDec_0_sysvq0asl((&(*destX60Qh_204).r_00));
              if  (X60QxX60Qh_205) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_204).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_204);}
              ;}
            ;
            returnLabelX60Qh_206: ;}}
        returnLabelX60Qh_203: ;}}
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_4;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_40 = shape_0_bachjlq201(guesses_0.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_41 = shape_0_bachjlq201(y_1);
  NB8 X60Qx_42;
  {
    seq_0_Iotb7mc_alg6wab0a xX60Qh_207 = X60Qx_40;
    seq_0_Iotb7mc_alg6wab0a yX60Qh_208 = X60Qx_41;
    {
      NB8 resultX60Qh_209;
      if  ((!(xX60Qh_207.len_0 == yX60Qh_208.len_0))) {
        {
          X60Qx_42 = NIM_FALSE;
          goto returnLabelX60Qh_218;}}
      ;
      NI64* X60QxX60Qh_210;
      {
        {
          X60QxX60Qh_210 = yX60Qh_208.data_0;
          returnLabelX60Qh_221: ;}}
      NI64* X60QxX60Qh_211;
      {
        {
          X60QxX60Qh_211 = xX60Qh_207.data_0;
          returnLabelX60Qh_224: ;}}
      if  (X60QxX60Qh_210 == X60QxX60Qh_211) {
        {
          X60Qx_42 = NIM_TRUE;
          goto returnLabelX60Qh_218;}}
      ;
      {
        NI64 X60QlfX60Qh_212 = IL64(0);
        NI64 X60QiiX60Qh_213 = X60QlfX60Qh_212;
        if  (X60QiiX60Qh_213 < xX60Qh_207.len_0) {
          while  (NIM_TRUE) {
            {
              {
                NI64* X60QiiX60Qh_214;
                {
                  {
                    X60QiiX60Qh_214 = (&(*(&xX60Qh_207)).data_0[X60QiiX60Qh_213]);
                    returnLabelX60Qh_228: ;}}
                NI64* X60QiiX60Qh_215;
                {
                  {
                    X60QiiX60Qh_215 = (&(*(&yX60Qh_208)).data_0[X60QiiX60Qh_213]);
                    returnLabelX60Qh_232: ;}}
                if  ((!((*X60QiiX60Qh_214) == (*X60QiiX60Qh_215)))) {
                  {
                    X60Qx_42 = NIM_FALSE;
                    goto returnLabelX60Qh_218;}}
                ;}
              X60QiiX60Qh_213 = ((NI64)(X60QiiX60Qh_213 + IL64(1)));}
            if (!(X60QiiX60Qh_213 < xX60Qh_207.len_0)) break;}}
        ;
        X60QiiX60Qh_216: ;}
      XC2QXB4QlxX60Qh_217: ;
      X60Qx_42 = NIM_TRUE;
      returnLabelX60Qh_218: ;}}
  if  ((!X60Qx_42)) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_43 = shape_0_bachjlq201(y_1);
      string_0_sysvq0asl X60Qdc_6;
      {
        seq_0_Iotb7mc_alg6wab0a xX60Qh_233 = X60Qx_43;
        {
          nimStrWasMoved((&X60Qdc_6));
          openArray_0_Ij9i6zj_alg6wab0a X60QxX60Qh_235;
          {
            {
              NI64* X60QxX60Qh_239;
              {
                {
                  X60QxX60Qh_239 = (*(&xX60Qh_233)).data_0;
                  returnLabelX60Qh_243: ;}}
              X60QxX60Qh_235 = (openArray_0_Ij9i6zj_alg6wab0a){
                .a_0 = X60QxX60Qh_239, .len_0 = (*(&xX60Qh_233)).len_0}
              ;
              returnLabelX60Qh_240: ;}}
          X60Qdc_6 = collectionToString_0_Irkicjn_elef3abwb1(X60QxX60Qh_235, (string_0_sysvq0asl){
            .bytes_0 = 5980162ull, .more_0 = NIM_NIL}
          , (string_0_sysvq0asl){
            .bytes_0 = 23809ull, .more_0 = NIM_NIL}
          );
          returnLabelX60Qh_236: ;}}
      seq_0_Iotb7mc_alg6wab0a X60Qx_44 = shape_0_bachjlq201(guesses_0.fld_1);
      string_0_sysvq0asl X60Qdc_7;
      {
        seq_0_Iotb7mc_alg6wab0a xX60Qh_244 = X60Qx_44;
        {
          nimStrWasMoved((&X60Qdc_7));
          openArray_0_Ij9i6zj_alg6wab0a X60QxX60Qh_246;
          {
            {
              NI64* X60QxX60Qh_250;
              {
                {
                  X60QxX60Qh_250 = (*(&xX60Qh_244)).data_0;
                  returnLabelX60Qh_254: ;}}
              X60QxX60Qh_246 = (openArray_0_Ij9i6zj_alg6wab0a){
                .a_0 = X60QxX60Qh_250, .len_0 = (*(&xX60Qh_244)).len_0}
              ;
              returnLabelX60Qh_251: ;}}
          X60Qdc_7 = collectionToString_0_Irkicjn_elef3abwb1(X60QxX60Qh_246, (string_0_sysvq0asl){
            .bytes_0 = 5980162ull, .more_0 = NIM_NIL}
          , (string_0_sysvq0asl){
            .bytes_0 = 23809ull, .more_0 = NIM_NIL}
          );
          returnLabelX60Qh_247: ;}}
      NI64 X60Qx_45 = len_4_sysvq0asl(X60Qdc_6);
      NI64 X60Qx_46 = len_4_sysvq0asl(X60Qdc_7);
      string_0_sysvq0asl X60Qdc_8 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_45 + X60Qx_46)) + IL64(34))));
      add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
        .bytes_0 = 8367814969850362366ull, .more_0 = (&strlit_0_I2974498899531932882_linvt8yul)}
      );
      add_2_sysvq0asl((&X60Qdc_8), X60Qdc_6);
      add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
        .bytes_0 = 8367798532893060350ull, .more_0 = (&strlit_0_I7550203922142043290_linvt8yul)}
      );
      add_2_sysvq0asl((&X60Qdc_8), X60Qdc_7);
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_8);
      if  (X60QcanRaise_0) {
        result_4.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_8);
        nimStrDestroy(X60Qdc_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_44);
        nimStrDestroy(X60Qdc_6);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_43);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_257 = guesses_0.fld_1;
              {
                if  (destX60Qh_257) {
                  NB8 X60QxX60Qh_258 = arcDec_0_sysvq0asl((&(*destX60Qh_257).r_00));
                  if  (X60QxX60Qh_258) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_257).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_257);}
                  ;}
                ;
                returnLabelX60Qh_259: ;}}
            returnLabelX60Qh_256: ;}}
        exc_0_sysvq0asl = X60QexitExc_22;
        return result_4;}
      ;
      nimStrDestroy(X60Qdc_8);
      nimStrDestroy(X60Qdc_7);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_44);
      nimStrDestroy(X60Qdc_6);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_43);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3;
  {
    {
      if  (y_1) {
        arcInc_0_sysvq0asl((&(*y_1).r_00));}
      ;
      X60Qxc_3 = y_1;
      returnLabelX60Qh_262: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_263 = guesses_0.fld_1;
    {
      if  (srcX60Qh_263) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_263).r_00));}
      ;
      X60Qxc_4 = srcX60Qh_263;
      returnLabelX60Qh_265: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_47 = minusQ_0_opeox9hqg(X60Qxc_3, X60Qxc_4);
  if  (X60Qx_47.fld_0) {
    result_4.fld_0 = X60Qx_47.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_268 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_268) {
              NB8 X60QxX60Qh_269 = arcDec_0_sysvq0asl((&(*destX60Qh_268).r_00));
              if  (X60QxX60Qh_269) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_268).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_268);}
              ;}
            ;
            returnLabelX60Qh_270: ;}}
        returnLabelX60Qh_267: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_273 = guesses_0.fld_1;
          {
            if  (destX60Qh_273) {
              NB8 X60QxX60Qh_274 = arcDec_0_sysvq0asl((&(*destX60Qh_273).r_00));
              if  (X60QxX60Qh_274) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_273).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_273);}
              ;}
            ;
            returnLabelX60Qh_275: ;}}
        returnLabelX60Qh_272: ;}}
    exc_0_sysvq0asl = X60QexitExc_23;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_48 = roofQ_2_opeox9hqg(X60Qx_47.fld_1, IL64(2));
  if  (X60Qx_48.fld_0) {
    result_4.fld_0 = X60Qx_48.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_278 = X60Qx_48.fld_1;
          {
            if  (destX60Qh_278) {
              NB8 X60QxX60Qh_279 = arcDec_0_sysvq0asl((&(*destX60Qh_278).r_00));
              if  (X60QxX60Qh_279) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_278).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_278);}
              ;}
            ;
            returnLabelX60Qh_280: ;}}
        returnLabelX60Qh_277: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_283 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_283) {
              NB8 X60QxX60Qh_284 = arcDec_0_sysvq0asl((&(*destX60Qh_283).r_00));
              if  (X60QxX60Qh_284) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_283).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_283);}
              ;}
            ;
            returnLabelX60Qh_285: ;}}
        returnLabelX60Qh_282: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_288 = guesses_0.fld_1;
          {
            if  (destX60Qh_288) {
              NB8 X60QxX60Qh_289 = arcDec_0_sysvq0asl((&(*destX60Qh_288).r_00));
              if  (X60QxX60Qh_289) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_288).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_288);}
              ;}
            ;
            returnLabelX60Qh_290: ;}}
        returnLabelX60Qh_287: ;}}
    exc_0_sysvq0asl = X60QexitExc_24;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm missed_0 = sum_1_funtz6gny(X60Qx_48.fld_1, IL64(0), NIM_FALSE);
  if  (missed_0.fld_0) {
    result_4.fld_0 = missed_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_293 = missed_0.fld_1;
          {
            if  (destX60Qh_293) {
              NB8 X60QxX60Qh_294 = arcDec_0_sysvq0asl((&(*destX60Qh_293).r_00));
              if  (X60QxX60Qh_294) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_293).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_293);}
              ;}
            ;
            returnLabelX60Qh_295: ;}}
        returnLabelX60Qh_292: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_298 = X60Qx_48.fld_1;
          {
            if  (destX60Qh_298) {
              NB8 X60QxX60Qh_299 = arcDec_0_sysvq0asl((&(*destX60Qh_298).r_00));
              if  (X60QxX60Qh_299) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_298).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_298);}
              ;}
            ;
            returnLabelX60Qh_300: ;}}
        returnLabelX60Qh_297: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_303 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_303) {
              NB8 X60QxX60Qh_304 = arcDec_0_sysvq0asl((&(*destX60Qh_303).r_00));
              if  (X60QxX60Qh_304) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_303).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_303);}
              ;}
            ;
            returnLabelX60Qh_305: ;}}
        returnLabelX60Qh_302: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_308 = guesses_0.fld_1;
          {
            if  (destX60Qh_308) {
              NB8 X60QxX60Qh_309 = arcDec_0_sysvq0asl((&(*destX60Qh_308).r_00));
              if  (X60QxX60Qh_309) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_308).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_308);}
              ;}
            ;
            returnLabelX60Qh_310: ;}}
        returnLabelX60Qh_307: ;}}
    exc_0_sysvq0asl = X60QexitExc_25;
    return result_4;}
  ;
  DType_0_dtyez3dct1 X60Qx_49 = dtype_0_bachjlq201(guesses_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_50 = astype_0_bachjlq201(y_1, X60Qx_49, NIM_TRUE);
  if  (X60Qx_50.fld_0) {
    result_4.fld_0 = X60Qx_50.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_313 = X60Qx_50.fld_1;
          {
            if  (destX60Qh_313) {
              NB8 X60QxX60Qh_314 = arcDec_0_sysvq0asl((&(*destX60Qh_313).r_00));
              if  (X60QxX60Qh_314) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_313).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_313);}
              ;}
            ;
            returnLabelX60Qh_315: ;}}
        returnLabelX60Qh_312: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_318 = missed_0.fld_1;
          {
            if  (destX60Qh_318) {
              NB8 X60QxX60Qh_319 = arcDec_0_sysvq0asl((&(*destX60Qh_318).r_00));
              if  (X60QxX60Qh_319) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_318).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_318);}
              ;}
            ;
            returnLabelX60Qh_320: ;}}
        returnLabelX60Qh_317: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_323 = X60Qx_48.fld_1;
          {
            if  (destX60Qh_323) {
              NB8 X60QxX60Qh_324 = arcDec_0_sysvq0asl((&(*destX60Qh_323).r_00));
              if  (X60QxX60Qh_324) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_323).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_323);}
              ;}
            ;
            returnLabelX60Qh_325: ;}}
        returnLabelX60Qh_322: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_328 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_328) {
              NB8 X60QxX60Qh_329 = arcDec_0_sysvq0asl((&(*destX60Qh_328).r_00));
              if  (X60QxX60Qh_329) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_328).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_328);}
              ;}
            ;
            returnLabelX60Qh_330: ;}}
        returnLabelX60Qh_327: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_333 = guesses_0.fld_1;
          {
            if  (destX60Qh_333) {
              NB8 X60QxX60Qh_334 = arcDec_0_sysvq0asl((&(*destX60Qh_333).r_00));
              if  (X60QxX60Qh_334) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_333).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_333);}
              ;}
            ;
            returnLabelX60Qh_335: ;}}
        returnLabelX60Qh_332: ;}}
    exc_0_sysvq0asl = X60QexitExc_26;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_51 = mean_1_funtz6gny(X60Qx_50.fld_1, IL64(0), NIM_FALSE);
  if  (X60Qx_51.fld_0) {
    result_4.fld_0 = X60Qx_51.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_338 = X60Qx_51.fld_1;
          {
            if  (destX60Qh_338) {
              NB8 X60QxX60Qh_339 = arcDec_0_sysvq0asl((&(*destX60Qh_338).r_00));
              if  (X60QxX60Qh_339) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_338).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_338);}
              ;}
            ;
            returnLabelX60Qh_340: ;}}
        returnLabelX60Qh_337: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_343 = X60Qx_50.fld_1;
          {
            if  (destX60Qh_343) {
              NB8 X60QxX60Qh_344 = arcDec_0_sysvq0asl((&(*destX60Qh_343).r_00));
              if  (X60QxX60Qh_344) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_343).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_343);}
              ;}
            ;
            returnLabelX60Qh_345: ;}}
        returnLabelX60Qh_342: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_348 = missed_0.fld_1;
          {
            if  (destX60Qh_348) {
              NB8 X60QxX60Qh_349 = arcDec_0_sysvq0asl((&(*destX60Qh_348).r_00));
              if  (X60QxX60Qh_349) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_348).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_348);}
              ;}
            ;
            returnLabelX60Qh_350: ;}}
        returnLabelX60Qh_347: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_353 = X60Qx_48.fld_1;
          {
            if  (destX60Qh_353) {
              NB8 X60QxX60Qh_354 = arcDec_0_sysvq0asl((&(*destX60Qh_353).r_00));
              if  (X60QxX60Qh_354) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_353).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_353);}
              ;}
            ;
            returnLabelX60Qh_355: ;}}
        returnLabelX60Qh_352: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_358 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_358) {
              NB8 X60QxX60Qh_359 = arcDec_0_sysvq0asl((&(*destX60Qh_358).r_00));
              if  (X60QxX60Qh_359) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_358).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_358);}
              ;}
            ;
            returnLabelX60Qh_360: ;}}
        returnLabelX60Qh_357: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_363 = guesses_0.fld_1;
          {
            if  (destX60Qh_363) {
              NB8 X60QxX60Qh_364 = arcDec_0_sysvq0asl((&(*destX60Qh_363).r_00));
              if  (X60QxX60Qh_364) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_363).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_363);}
              ;}
            ;
            returnLabelX60Qh_365: ;}}
        returnLabelX60Qh_362: ;}}
    exc_0_sysvq0asl = X60QexitExc_27;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_15 = X60Qx_51.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_366 = (&X60Qx_51.fld_1);
    {
      (*destX60Qh_366) = NIM_NIL;
      returnLabelX60Qh_367: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5;
  {
    {
      if  (y_1) {
        arcInc_0_sysvq0asl((&(*y_1).r_00));}
      ;
      X60Qxc_5 = y_1;
      returnLabelX60Qh_370: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_52 = minusQ_0_opeox9hqg(X60Qxc_5, X60Qtmp_15);
  if  (X60Qx_52.fld_0) {
    result_4.fld_0 = X60Qx_52.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_373 = X60Qx_52.fld_1;
          {
            if  (destX60Qh_373) {
              NB8 X60QxX60Qh_374 = arcDec_0_sysvq0asl((&(*destX60Qh_373).r_00));
              if  (X60QxX60Qh_374) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_373).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_373);}
              ;}
            ;
            returnLabelX60Qh_375: ;}}
        returnLabelX60Qh_372: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_378 = X60Qx_51.fld_1;
          {
            if  (destX60Qh_378) {
              NB8 X60QxX60Qh_379 = arcDec_0_sysvq0asl((&(*destX60Qh_378).r_00));
              if  (X60QxX60Qh_379) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_378).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_378);}
              ;}
            ;
            returnLabelX60Qh_380: ;}}
        returnLabelX60Qh_377: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_383 = X60Qx_50.fld_1;
          {
            if  (destX60Qh_383) {
              NB8 X60QxX60Qh_384 = arcDec_0_sysvq0asl((&(*destX60Qh_383).r_00));
              if  (X60QxX60Qh_384) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_383).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_383);}
              ;}
            ;
            returnLabelX60Qh_385: ;}}
        returnLabelX60Qh_382: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_388 = missed_0.fld_1;
          {
            if  (destX60Qh_388) {
              NB8 X60QxX60Qh_389 = arcDec_0_sysvq0asl((&(*destX60Qh_388).r_00));
              if  (X60QxX60Qh_389) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_388).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_388);}
              ;}
            ;
            returnLabelX60Qh_390: ;}}
        returnLabelX60Qh_387: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_393 = X60Qx_48.fld_1;
          {
            if  (destX60Qh_393) {
              NB8 X60QxX60Qh_394 = arcDec_0_sysvq0asl((&(*destX60Qh_393).r_00));
              if  (X60QxX60Qh_394) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_393).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_393);}
              ;}
            ;
            returnLabelX60Qh_395: ;}}
        returnLabelX60Qh_392: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_398 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_398) {
              NB8 X60QxX60Qh_399 = arcDec_0_sysvq0asl((&(*destX60Qh_398).r_00));
              if  (X60QxX60Qh_399) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_398).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_398);}
              ;}
            ;
            returnLabelX60Qh_400: ;}}
        returnLabelX60Qh_397: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_403 = guesses_0.fld_1;
          {
            if  (destX60Qh_403) {
              NB8 X60QxX60Qh_404 = arcDec_0_sysvq0asl((&(*destX60Qh_403).r_00));
              if  (X60QxX60Qh_404) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_403).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_403);}
              ;}
            ;
            returnLabelX60Qh_405: ;}}
        returnLabelX60Qh_402: ;}}
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_53 = roofQ_2_opeox9hqg(X60Qx_52.fld_1, IL64(2));
  if  (X60Qx_53.fld_0) {
    result_4.fld_0 = X60Qx_53.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_408 = X60Qx_53.fld_1;
          {
            if  (destX60Qh_408) {
              NB8 X60QxX60Qh_409 = arcDec_0_sysvq0asl((&(*destX60Qh_408).r_00));
              if  (X60QxX60Qh_409) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_408).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_408);}
              ;}
            ;
            returnLabelX60Qh_410: ;}}
        returnLabelX60Qh_407: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_413 = X60Qx_52.fld_1;
          {
            if  (destX60Qh_413) {
              NB8 X60QxX60Qh_414 = arcDec_0_sysvq0asl((&(*destX60Qh_413).r_00));
              if  (X60QxX60Qh_414) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_413).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_413);}
              ;}
            ;
            returnLabelX60Qh_415: ;}}
        returnLabelX60Qh_412: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_418 = X60Qx_51.fld_1;
          {
            if  (destX60Qh_418) {
              NB8 X60QxX60Qh_419 = arcDec_0_sysvq0asl((&(*destX60Qh_418).r_00));
              if  (X60QxX60Qh_419) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_418).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_418);}
              ;}
            ;
            returnLabelX60Qh_420: ;}}
        returnLabelX60Qh_417: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_423 = X60Qx_50.fld_1;
          {
            if  (destX60Qh_423) {
              NB8 X60QxX60Qh_424 = arcDec_0_sysvq0asl((&(*destX60Qh_423).r_00));
              if  (X60QxX60Qh_424) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_423).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_423);}
              ;}
            ;
            returnLabelX60Qh_425: ;}}
        returnLabelX60Qh_422: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_428 = missed_0.fld_1;
          {
            if  (destX60Qh_428) {
              NB8 X60QxX60Qh_429 = arcDec_0_sysvq0asl((&(*destX60Qh_428).r_00));
              if  (X60QxX60Qh_429) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_428).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_428);}
              ;}
            ;
            returnLabelX60Qh_430: ;}}
        returnLabelX60Qh_427: ;}}
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48.fld_1);
        returnLabelX60Qh_432: ;}}
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47.fld_1);
        returnLabelX60Qh_434: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0.fld_1);
        returnLabelX60Qh_436: ;}}
    exc_0_sysvq0asl = X60QexitExc_29;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm whole_0 = sum_1_funtz6gny(X60Qx_53.fld_1, IL64(0), NIM_FALSE);
  if  (whole_0.fld_0) {
    result_4.fld_0 = whole_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0.fld_1);
        returnLabelX60Qh_438: ;}}
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53.fld_1);
        returnLabelX60Qh_440: ;}}
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_54 = ltQ_3_opeox9hqg(0.0, whole_0.fld_1);
  if  (X60Qx_54.fld_0) {
    result_4.fld_0 = X60Qx_54.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_31;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_55 = ltQ_3_opeox9hqg(0.0, whole_0.fld_1);
  if  (X60Qx_55.fld_0) {
    result_4.fld_0 = X60Qx_55.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_32;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_56 = where_0_witlvx8bf(X60Qx_55.fld_1, whole_0.fld_1, 1.0);
  if  (X60Qx_56.fld_0) {
    result_4.fld_0 = X60Qx_56.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_33;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_16 = X60Qx_56.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_56.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_6 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_57 = slashQ_0_opeox9hqg(X60Qxc_6, X60Qtmp_16);
  if  (X60Qx_57.fld_0) {
    result_4.fld_0 = X60Qx_57.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_34;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_17 = X60Qx_57.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul((&X60Qx_57.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_58 = minusQ_3_opeox9hqg(1.0, X60Qtmp_17);
  if  (X60Qx_58.fld_0) {
    result_4.fld_0 = X60Qx_58.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_58);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_35;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_59 = ltQ_3_opeox9hqg(0.0, missed_0.fld_1);
  if  (X60Qx_59.fld_0) {
    result_4.fld_0 = X60Qx_59.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_58);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_60 = where_8_witlvx8bf(X60Qx_59.fld_1, 0.0, 1.0);
  if  (X60Qx_60.fld_0) {
    result_4.fld_0 = X60Qx_60.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_58);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_37;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_61 = where_0_funtz6gny(X60Qx_54.fld_1, X60Qx_58.fld_1, X60Qx_60.fld_1);
  if  (X60Qx_61.fld_0) {
    result_4.fld_0 = X60Qx_61.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_61);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_58);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_62 = mean_0_funtz6gny(X60Qx_61.fld_1, NIM_FALSE);
  if  (X60Qx_62.fld_0) {
    result_4.fld_0 = X60Qx_62.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_62);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_61);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_58);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_39;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60QcanRaise_1 = toFloat_0_funtz6gny(X60Qx_62.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_4.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_62);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_61);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_58);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
    exc_0_sysvq0asl = X60QexitExc_40;
    return result_4;}
  ;
  result_4.fld_1 = X60QcanRaise_1.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_62);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_61);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_60);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_59);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_58);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_57);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_56);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_55);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_54);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(whole_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_53);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_52);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_51);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_50);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(missed_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_48);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qx_47);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_41);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_40);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(guesses_0);
  exc_0_sysvq0asl = X60QexitExc_41;
  return result_4;}
void eQdestroyQ_SX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_linvt8yul(FittedLinearRegression_0_linvt8yul* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_526 = (*dest_0).singular_0;
    {
      if  (destX60Qh_526) {
        NB8 X60QxX60Qh_527 = arcDec_0_sysvq0asl((&(*destX60Qh_526).r_00));
        if  (X60QxX60Qh_527) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_526).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_526);}
        ;}
      ;
      returnLabelX60Qh_528: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_529 = (*dest_0).intercept_0;
    {
      if  (destX60Qh_529) {
        NB8 X60QxX60Qh_530 = arcDec_0_sysvq0asl((&(*destX60Qh_529).r_00));
        if  (X60QxX60Qh_530) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_529).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_529);}
        ;}
      ;
      returnLabelX60Qh_531: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_532 = (*dest_0).coef_0;
    {
      if  (destX60Qh_532) {
        NB8 X60QxX60Qh_533 = arcDec_0_sysvq0asl((&(*destX60Qh_532).r_00));
        if  (X60QxX60Qh_533) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_532).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_532);}
        ;}
      ;
      returnLabelX60Qh_534: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_83 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_83) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_600 = dest_0.fld_1;
    {
      if  (destX60Qh_600) {
        NB8 X60QxX60Qh_601 = arcDec_0_sysvq0asl((&(*destX60Qh_600).r_00));
        if  (X60QxX60Qh_601) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_600).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_600);}
        ;}
      ;
      returnLabelX60Qh_602: ;}}}
void eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_603 = (&(*dest_0).fld_0);
    {
      (*destX60Qh_603) = NIM_NIL;
      returnLabelX60Qh_604: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_605 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_605) = NIM_NIL;
      returnLabelX60Qh_606: ;}}}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_linvt8yul(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_607 = dest_0.fld_0;
    {
      if  (destX60Qh_607) {
        NB8 X60QxX60Qh_608 = arcDec_0_sysvq0asl((&(*destX60Qh_607).r_00));
        if  (X60QxX60Qh_608) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_607).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_607);}
        ;}
      ;
      returnLabelX60Qh_609: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_610 = dest_0.fld_1;
    {
      if  (destX60Qh_610) {
        NB8 X60QxX60Qh_611 = arcDec_0_sysvq0asl((&(*destX60Qh_610).r_00));
        if  (X60QxX60Qh_611) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_610).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_610);}
        ;}
      ;
      returnLabelX60Qh_612: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_linvt8yul(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* destX60Qh_613 = (&(*dest_0).fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_615 = (*destX60Qh_613).fld_0;
        {
          if  (destX60Qh_615) {
            NB8 X60QxX60Qh_616 = arcDec_0_sysvq0asl((&(*destX60Qh_615).r_00));
            if  (X60QxX60Qh_616) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_615).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_615);}
            ;}
          ;
          returnLabelX60Qh_617: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_618 = (*destX60Qh_613).fld_1;
        {
          if  (destX60Qh_618) {
            NB8 X60QxX60Qh_619 = arcDec_0_sysvq0asl((&(*destX60Qh_618).r_00));
            if  (X60QxX60Qh_619) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_618).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_618);}
            ;}
          ;
          returnLabelX60Qh_620: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_621 = (*destX60Qh_613).fld_3;
        {
          if  (destX60Qh_621) {
            NB8 X60QxX60Qh_622 = arcDec_0_sysvq0asl((&(*destX60Qh_621).r_00));
            if  (X60QxX60Qh_622) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_621).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_621);}
            ;}
          ;
          returnLabelX60Qh_623: ;}}
      returnLabelX60Qh_614: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_linvt8yul(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_624 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_624) = NIM_NIL;
      returnLabelX60Qh_625: ;}}}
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
