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
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Pair_0_opt6oz4ft1 Pair_0_opt6oz4ft1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct LogisticRegression_0_logcha8zn1{
  NF64 alpha_0;
  NB8 fitIntercept_0;
  NF64 tol_0;
  NI64 maxIter_0;}
LogisticRegression_0_logcha8zn1;
typedef NU8 Why_0_opt6oz4ft1;

#define walking_0_opt6oz4ft1 ((NU8)IL64(0))
#define slope_0_opt6oz4ft1 ((NU8)IL64(1))
#define loss_0_opt6oz4ft1 ((NU8)IL64(2))
#define steps_0_opt6oz4ft1 ((NU8)IL64(3))
#define looks_0_opt6oz4ft1 ((NU8)IL64(4))
#define stuck_0_opt6oz4ft1 ((NU8)IL64(5))
#define lost_0_opt6oz4ft1 ((NU8)IL64(6))
typedef struct FittedLogisticRegression_0_logcha8zn1{
  LogisticRegression_0_logcha8zn1 settings_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* classes_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* coef_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* intercept_0;
  NI64 nIter_0;
  Why_0_opt6oz4ft1 why_0;}
FittedLogisticRegression_0_logcha8zn1;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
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
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm{
  Index_0_braz3ue8c a[IL64(2)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm;
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(2)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1{
  ErrorCode_0_sysvq0asl fld_0;
  FittedLogisticRegression_0_logcha8zn1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1{
  ErrorCode_0_sysvq0asl fld_0;
  DType_0_dtyez3dct1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1;
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm{
  Index_0_braz3ue8c a[IL64(1)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm;
typedef struct X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm{
  NI64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm;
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
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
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
typedef struct Pair_0_opt6oz4ft1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* s_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0;
  NF64 sy_0;
  NF64 yy_0;}
Pair_0_opt6oz4ft1;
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
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iatvttu1_logcha8zn1(X60Qt_0_IAarrayAiS64ZS2_ans73xenm* x_13);
void eQdestroyQ_SX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_logcha8zn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0);
extern NI64 before_0_braz3ue8c(NI64 last_0);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm T_5_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_95);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
extern Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm logaddexpAndExpit_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm logsumexpAndSoftmax_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NI64 axis_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_110, NI64 axis_8, NB8 keepdims_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_23, NF64 x2_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_3_opeox9hqg(NF64 x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I83u3f8_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm concat_0_funtz6gny(openArray_0_Ilo3aqy1_ans73xenm arrays_1, NI64 axis_36);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I55vxv1_elef3abwb1(X60Qt_0_IAarrayAiS64ZS1_ans73xenm* x_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_23, openArray_0_Ij9i6zj_alg6wab0a shape_1);
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern LongString_0_sysvq0asl const strlit_0_I11104225715742706621_cheybldiy1;
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isfinite_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_38);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_130, NB8 keepdims_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 toBool_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_90);
extern LongString_0_sysvq0asl const strlit_0_I10748491892679276527_cheybldiy1;
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I9902928478167115564_linvt8yul;
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 isdtype_0_funtz6gny(DType_0_dtyez3dct1 dtype_36, string_0_sysvq0asl kind_0);
extern LongString_0_sysvq0asl const strlit_0_I7104363709461916821_con0ljxz8;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm round_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_29);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_46, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_46);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm uniqueValues_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_176);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 floatOf_1_flo3nmwhj1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expandDims_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_96, NI64 axis_1);
extern Index_0_braz3ue8c startingAt_0_braz3ue8c(NI64 first_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_4_funtz6gny(NI64 n_1, DType_0_dtyez3dct1 dtype_10, Backend_0_dis5o5k5u1 backend_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm lbfgs_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x0_0, NF64 gtol_0, NF64 ftol_0, NI64 maxiter_0, NI64 maxcor_0, NI64 maxls_0, NI64 maxfun_0);
extern void eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Descent_0_opt6oz4ft1* dest_0);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm to_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38, Backend_0_dis5o5k5u1 backend_2);
extern Index_0_braz3ue8c toIndex_1_braz3ue8c(NI64 i_1);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
extern ErrorCode_0_sysvq0asl tell_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_5, NF64 fun_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* jac_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_5_funtz6gny(NI64 n_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_135, NB8 keepdims_26);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm squeeze_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_97, NI64 axis_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_3_opeox9hqg(NF64 x1_58, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_58);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_9_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_9, NI64 x1_131, NI64 x2_131);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argmax_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_172, NI64 axis_49, NB8 keepdims_42);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm take_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* indices_0, NI64 axis_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_7_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expit_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm softmax_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, NI64 axis_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logExpit_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logsumexp_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, NI64 axis_1, NB8 keepdims_0);
extern string_0_sysvq0asl collectionToString_0_Irkicjn_elef3abwb1(openArray_0_Ij9i6zj_alg6wab0a x_43, string_0_sysvq0asl prefix_1, string_0_sysvq0asl suffix_1);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
LongString_0_sysvq0asl const strlit_0_I9485003537653823073_logcha8zn1 = {
  .fullLen_0 = IL64(46), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " axes, and must have one: a class for each row"}
;
LongString_0_sysvq0asl const strlit_0_I14628334899226996173_logcha8zn1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " classes"}
;
LongString_0_sysvq0asl const strlit_0_I17408242807614956043_logcha8zn1 = {
  .fullLen_0 = IL64(38), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "y has fractions: these are not classes"}
;
LongString_0_sysvq0asl const strlit_0_I12290147238566869718_logcha8zn1 = {
  .fullLen_0 = IL64(41), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "y must have two classes or more, and has "}
;
LongString_0_sysvq0asl const strlit_0_I11668107810822066165_logcha8zn1 = {
  .fullLen_0 = IL64(41), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " columns, and the regression learnt from "}
;
LongString_0_sysvq0asl const strlit_0_I12042413506930716234_logcha8zn1 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " rows, and y has the shape "}
;
LogisticRegression_0_logcha8zn1 logisticRegression_0_logcha8zn1(NF64 alpha_0, NB8 fitIntercept_0, NF64 tol_0, NI64 maxIter_0){
  LogisticRegression_0_logcha8zn1 result_0;
  result_0 = (LogisticRegression_0_logcha8zn1){
    .alpha_0 = alpha_0, .fitIntercept_0 = fitIntercept_0, .tol_0 = tol_0, .maxIter_0 = maxIter_0}
  ;
  return result_0;}
NB8 converged_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_0){
  NB8 result_1;
  NB8 X60Qx_0;
  if  ((*m_0).why_0 == IL64(1)) {
    {
      X60Qx_0 = NIM_TRUE;}}
  else {
    {
      X60Qx_0 = ((*m_0).why_0 == IL64(2));}}
  ;
  result_1 = X60Qx_0;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slopesAndLoss_0_logcha8zn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Y_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* w_0, LogisticRegression_0_logcha8zn1* s_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&result_2));
  result_2.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_1 = shape_0_bachjlq201(X_0);
  NI64* X60Qx_2 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_1), IL64(0));
  NF64 n_0 = ((NF64)(*X60Qx_2));
  seq_0_Iotb7mc_alg6wab0a X60Qx_3 = shape_0_bachjlq201(X_0);
  NI64* X60Qx_4 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_3), IL64(1));
  NI64 d_0 = (*X60Qx_4);
  Index_0_braz3ue8c X60Qx_5 = specialIndex_0_braz3ue8c(IL64(2));
  NI64 X60Qx_6 = before_0_braz3ue8c(d_0);
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_7 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_6);
  Index_0_braz3ue8c X60Qx_8 = toIndex_2_braz3ue8c(X60Qx_7);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_5, X60Qx_8}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_9 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm coef_0 = index_0_braz3ue8c(w_0, X60Qx_9);
  if  (coef_0.fld_0) {
    result_2.fld_0 = coef_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_10 = T_5_funtz6gny(coef_0.fld_1);
  if  (X60Qx_10.fld_0) {
    result_2.fld_0 = X60Qx_10.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm z_0 = XE2QX88QX99Q_0_opeox9hqg(X_0, X60Qx_10.fld_1);
  if  (z_0.fld_0) {
    result_2.fld_0 = z_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_2;}
  ;
  if  ((*s_0).fitIntercept_0) {
    {
      Index_0_braz3ue8c X60Qx_11 = specialIndex_0_braz3ue8c(IL64(2));
      Index_0_braz3ue8c X60Qx_12 = toIndex_0_braz3ue8c(d_0);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_11, X60Qx_12}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_13 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_14 = index_0_braz3ue8c(w_0, X60Qx_13);
      if  (X60Qx_14.fld_0) {
        result_2.fld_0 = X60Qx_14.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_14);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_12));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_11));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_3;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_0 = z_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&z_0.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qx_14.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_14.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_0, X60Qtmp_1);
      if  (X60QcanRaise_0.fld_0) {
        result_2.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_14);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_12));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_11));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_4;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&z_0.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_2));
      (*X60Qlhs_2) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_14);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_12));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_11));}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_15 = shape_0_bachjlq201(Y_0);
  NI64* X60Qx_16 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_15), IL64(1));
  NB8 two_0 = ((*X60Qx_16) == IL64(1));
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm X60Qx_17;
  eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1((&X60Qx_17));
  if  (two_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_18 = logaddexpAndExpit_0_spe7ko8lg(z_0.fld_1);
      if  (X60Qx_18.fld_0) {
        result_2.fld_0 = X60Qx_18.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_logcha8zn1(X60Qx_18);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_5;
        return result_2;}
      ;
      X60Qx_17 = X60Qx_18.fld_1;
      eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1((&X60Qx_18.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_logcha8zn1(X60Qx_18);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_19 = logsumexpAndSoftmax_0_spe7ko8lg(z_0.fld_1, IL64(1));
      if  (X60Qx_19.fld_0) {
        result_2.fld_0 = X60Qx_19.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_logcha8zn1(X60Qx_19);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_6;
        return result_2;}
      ;
      X60Qx_17 = X60Qx_19.fld_1;
      eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1((&X60Qx_19.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_logcha8zn1(X60Qx_19);}}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm X60Qtmptup_0 = X60Qx_17;
  eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1((&X60Qx_17));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* total_0 = X60Qtmptup_0.fld_0;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qtmptup_0.fld_0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* chances_0 = X60Qtmptup_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qtmptup_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_20;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_20));
  if  (two_0) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = z_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&z_0.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_0);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = starQ_0_opeox9hqg(X60Qxc_0, X60Qtmp_3);
      if  (X60Qx_21.fld_0) {
        result_2.fld_0 = X60Qx_21.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_21);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_7;
        return result_2;}
      ;
      X60Qx_20 = X60Qx_21.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_21.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_21);}}
  else {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = z_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&z_0.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_0);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = starQ_0_opeox9hqg(X60Qxc_1, X60Qtmp_4);
      if  (X60Qx_22.fld_0) {
        result_2.fld_0 = X60Qx_22.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_22);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_8;
        return result_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_23 = sum_1_funtz6gny(X60Qx_22.fld_1, IL64(1), NIM_TRUE);
      if  (X60Qx_23.fld_0) {
        result_2.fld_0 = X60Qx_23.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_23);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_22);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_9;
        return result_2;}
      ;
      X60Qx_20 = X60Qx_23.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_23.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_23);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_22);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = total_0;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&total_0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qx_20;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_20));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm surprise_0 = minusQ_0_opeox9hqg(X60Qtmp_5, X60Qtmp_6);
  if  (surprise_0.fld_0) {
    result_2.fld_0 = surprise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = chances_0;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&chances_0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm off_0 = minusQ_0_opeox9hqg(X60Qtmp_7, X60Qxc_2);
  if  (off_0.fld_0) {
    result_2.fld_0 = off_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_11;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = sum_0_funtz6gny(surprise_0.fld_1, NIM_FALSE);
  if  (X60Qx_24.fld_0) {
    result_2.fld_0 = X60Qx_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = X60Qx_24.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_24.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = slashQ_1_opeox9hqg(X60Qtmp_8, n_0);
  if  (X60Qx_25.fld_0) {
    result_2.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_26 = starQ_0_opeox9hqg(X60Qxc_3, X60Qxc_4);
  if  (X60Qx_26.fld_0) {
    result_2.fld_0 = X60Qx_26.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_27 = sum_0_funtz6gny(X60Qx_26.fld_1, NIM_FALSE);
  if  (X60Qx_27.fld_0) {
    result_2.fld_0 = X60Qx_27.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_27.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_27.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = starQ_3_opeox9hqg(((NF64)((*s_0).alpha_0 / ((NF64)(2.0 * n_0)))), X60Qtmp_9);
  if  (X60Qx_28.fld_0) {
    result_2.fld_0 = X60Qx_28.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qx_25.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_25.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_11 = X60Qx_28.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_28.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm value_0 = plusQ_0_opeox9hqg(X60Qtmp_10, X60Qtmp_11);
  if  (value_0.fld_0) {
    result_2.fld_0 = value_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_17;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_29 = T_5_funtz6gny(off_0.fld_1);
  if  (X60Qx_29.fld_0) {
    result_2.fld_0 = X60Qx_29.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_29.fld_1, X_0);
  if  (X60Qx_30.fld_0) {
    result_2.fld_0 = X60Qx_30.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_12 = coef_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&coef_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = starQ_3_opeox9hqg((*s_0).alpha_0, X60Qtmp_12);
  if  (X60Qx_31.fld_0) {
    result_2.fld_0 = X60Qx_31.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_20;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = X60Qx_30.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_30.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_14 = X60Qx_31.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_31.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_32 = plusQ_0_opeox9hqg(X60Qtmp_13, X60Qtmp_14);
  if  (X60Qx_32.fld_0) {
    result_2.fld_0 = X60Qx_32.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_15 = X60Qx_32.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_32.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slopes_0 = slashQ_1_opeox9hqg(X60Qtmp_15, n_0);
  if  (slopes_0.fld_0) {
    result_2.fld_0 = slopes_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(slopes_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_2;}
  ;
  if  ((*s_0).fitIntercept_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_33 = sum_1_funtz6gny(off_0.fld_1, IL64(0), NIM_TRUE);
      if  (X60Qx_33.fld_0) {
        result_2.fld_0 = X60Qx_33.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_33);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(slopes_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_23;
        return result_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_34 = T_5_funtz6gny(X60Qx_33.fld_1);
      if  (X60Qx_34.fld_0) {
        result_2.fld_0 = X60Qx_34.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_34);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_33);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(slopes_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_24;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_16 = X60Qx_34.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_34.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_35 = slashQ_1_opeox9hqg(X60Qtmp_16, n_0);
      if  (X60Qx_35.fld_0) {
        result_2.fld_0 = X60Qx_35.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_35);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_34);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_33);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(slopes_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_25;
        return result_2;}
      ;
      X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
        .a = {
          slopes_0.fld_1, X60Qx_35.fld_1}}
      ;
      openArray_0_Ilo3aqy1_ans73xenm X60Qx_36 = toOpenArray_0_I83u3f8_ans73xenm((&X60QconstRefTemp_2));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = concat_0_funtz6gny(X60Qx_36, IL64(1));
      if  (X60QcanRaise_1.fld_0) {
        result_2.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_35);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_34);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_33);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(slopes_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
        exc_0_sysvq0asl = X60QexitExc_26;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&slopes_0.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_17));
      (*X60Qlhs_17) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_35);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_34);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_33);}}
  ;
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(-1)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_37 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_3));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_38 = reshape_0_bachjlq201(slopes_0.fld_1, X60Qx_37);
  if  (X60Qx_38.fld_0) {
    result_2.fld_0 = X60Qx_38.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(slopes_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_27;
    return result_2;}
  ;
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(1)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_39 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_4));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_40 = reshape_0_bachjlq201(value_0.fld_1, X60Qx_39);
  if  (X60Qx_40.fld_0) {
    result_2.fld_0 = X60Qx_40.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(slopes_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_2;}
  ;
  X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
    .a = {
      X60Qx_38.fld_1, X60Qx_40.fld_1}}
  ;
  openArray_0_Ilo3aqy1_ans73xenm X60Qx_41 = toOpenArray_0_I83u3f8_ans73xenm((&X60QconstRefTemp_5));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = concat_0_funtz6gny(X60Qx_41, IL64(0));
  if  (X60QcanRaise_2.fld_0) {
    result_2.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(slopes_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_29;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_2.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_18));
  (*X60Qlhs_18) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_40);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_38);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(slopes_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_32);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_31);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_30);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_29);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(value_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_28);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_27);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_26);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_25);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_24);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(off_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(surprise_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_20);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(chances_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(total_0);
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qtmptup_0);
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qx_17);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_10);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(coef_0);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_8));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_5));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_1);
  exc_0_sysvq0asl = X60QexitExc_30;
  return result_2;}
ErrorCode_0_sysvq0asl checkRows_0_logcha8zn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_1){
  NI64 X60Qx_42 = ndim_0_funtz6gny(X_1);
  if  ((!(X60Qx_42 == IL64(2)))) {
    {
      NI64 X60Qx_43 = ndim_0_funtz6gny(X_1);
      string_0_sysvq0asl X60Qdc_1 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_43);
      NI64 X60Qx_44 = len_4_sysvq0asl(X60Qdc_1);
      string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_44 + IL64(48))));
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 9134061450713094ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 2318354787837485310ull, .more_0 = (&strlit_0_I11104225715742706621_cheybldiy1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        exc_0_sysvq0asl = X60QexitExc_31;
        return X60QcanRaise_0;}
      ;
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_45 = isfinite_0_funtz6gny(X_1);
  if  (X60Qx_45.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_45);
    exc_0_sysvq0asl = X60QexitExc_32;
    return X60Qx_45.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_46 = all_0_funtz6gny(X60Qx_45.fld_1, NIM_FALSE);
  if  (X60Qx_46.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_45);
    exc_0_sysvq0asl = X60QexitExc_33;
    return X60Qx_46.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_47 = toBool_0_funtz6gny(X60Qx_46.fld_1);
  if  (X60Qx_47.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_45);
    exc_0_sysvq0asl = X60QexitExc_34;
    return X60Qx_47.fld_0;}
  ;
  if  ((!X60Qx_47.fld_1)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 6998720683129723134ull, .more_0 = (&strlit_0_I10748491892679276527_cheybldiy1)}
      );
      if  (X60QcanRaise_1) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_45);
        exc_0_sysvq0asl = X60QexitExc_35;
        return X60QcanRaise_1;}
      ;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_46);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_45);
  exc_0_sysvq0asl = X60QexitExc_36;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 fit_0_logcha8zn1(LogisticRegression_0_logcha8zn1* s_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 result_6;
  {
    {
      {
        FittedLogisticRegression_0_logcha8zn1* destX60Qh_3 = (&(*(&result_6)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_5 = (&(*destX60Qh_3).classes_0);
            {
              (*destX60Qh_5) = NIM_NIL;
              returnLabelX60Qh_6: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_7 = (&(*destX60Qh_3).coef_0);
            {
              (*destX60Qh_7) = NIM_NIL;
              returnLabelX60Qh_8: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_9 = (&(*destX60Qh_3).intercept_0);
            {
              (*destX60Qh_9) = NIM_NIL;
              returnLabelX60Qh_10: ;}}
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_6.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkRows_0_logcha8zn1(X_2);
  if  (X60QcanRaise_0) {
    result_6.fld_0 = X60QcanRaise_0;
    return result_6;}
  ;
  NI64 X60Qx_48 = ndim_0_funtz6gny(y_0);
  if  ((!(X60Qx_48 == IL64(1)))) {
    {
      NI64 X60Qx_49 = ndim_0_funtz6gny(y_0);
      string_0_sysvq0asl X60Qdc_3;
      {
        {
          nimStrWasMoved((&X60Qdc_3));
          X60Qdc_3 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_3), X60Qx_49);
          returnLabelX60Qh_13: ;}}
      NI64 X60Qx_50 = len_4_sysvq0asl(X60Qdc_3);
      string_0_sysvq0asl X60Qdc_4 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_50 + IL64(52))));
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 9134061450721542ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_4), X60Qdc_3);
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 2318354787837485310ull, .more_0 = (&strlit_0_I9485003537653823073_logcha8zn1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_4);
      if  (X60QcanRaise_1) {
        result_6.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_4);
        nimStrDestroy(X60Qdc_3);
        exc_0_sysvq0asl = X60QexitExc_37;
        return result_6;}
      ;
      nimStrDestroy(X60Qdc_4);
      nimStrDestroy(X60Qdc_3);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_51 = shape_0_bachjlq201(y_0);
  NI64* X60Qx_52;
  {
    {
      if  ((!(IL64(0) < (*(&X60Qx_51)).len_0))) {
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
          X60Qx_52 = (&(*(&(*(&X60Qx_51)))).data_0[IL64(0)]);
          returnLabelX60Qh_21: ;}}
      returnLabelX60Qh_17: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_53 = shape_0_bachjlq201(X_2);
  NI64* X60Qx_54;
  {
    {
      if  ((!(IL64(0) < (*(&X60Qx_53)).len_0))) {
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
          X60Qx_54 = (&(*(&(*(&X60Qx_53)))).data_0[IL64(0)]);
          returnLabelX60Qh_29: ;}}
      returnLabelX60Qh_25: ;}}
  if  ((!((*X60Qx_52) == (*X60Qx_54)))) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_55 = shape_0_bachjlq201(X_2);
      NI64* X60Qx_56;
      {
        {
          if  ((!(IL64(0) < (*(&X60Qx_55)).len_0))) {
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
              X60Qx_56 = (&(*(&(*(&X60Qx_55)))).data_0[IL64(0)]);
              returnLabelX60Qh_37: ;}}
          returnLabelX60Qh_33: ;}}
      string_0_sysvq0asl X60Qdc_5;
      {
        NI64 xX60Qh_38 = (*X60Qx_56);
        {
          nimStrWasMoved((&X60Qdc_5));
          X60Qdc_5 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_5), xX60Qh_38);
          returnLabelX60Qh_40: ;}}
      seq_0_Iotb7mc_alg6wab0a X60Qx_57 = shape_0_bachjlq201(y_0);
      NI64* X60Qx_58;
      {
        {
          if  ((!(IL64(0) < (*(&X60Qx_57)).len_0))) {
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
              X60Qx_58 = (&(*(&(*(&X60Qx_57)))).data_0[IL64(0)]);
              returnLabelX60Qh_48: ;}}
          returnLabelX60Qh_44: ;}}
      string_0_sysvq0asl X60Qdc_6;
      {
        NI64 xX60Qh_49 = (*X60Qx_58);
        {
          nimStrWasMoved((&X60Qdc_6));
          X60Qdc_6 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_6), xX60Qh_49);
          returnLabelX60Qh_51: ;}}
      NI64 X60Qx_59 = len_4_sysvq0asl(X60Qdc_5);
      NI64 X60Qx_60 = len_4_sysvq0asl(X60Qdc_6);
      string_0_sysvq0asl X60Qdc_7 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_59 + X60Qx_60)) + IL64(31))));
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 9134061450713094ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_7), X60Qdc_5);
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 2318354864997015806ull, .more_0 = (&strlit_0_I9902928478167115564_linvt8yul)}
      );
      add_2_sysvq0asl((&X60Qdc_7), X60Qdc_6);
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 7310313482419904766ull, .more_0 = (&strlit_0_I14628334899226996173_logcha8zn1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_7);
      if  (X60QcanRaise_2) {
        result_6.fld_0 = X60QcanRaise_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_7);
        nimStrDestroy(X60Qdc_6);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_57);
        nimStrDestroy(X60Qdc_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
        exc_0_sysvq0asl = X60QexitExc_38;
        return result_6;}
      ;
      nimStrDestroy(X60Qdc_7);
      nimStrDestroy(X60Qdc_6);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_57);
      nimStrDestroy(X60Qdc_5);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);}}
  ;
  {
    DType_0_dtyez3dct1 X60Qx_62 = dtype_0_bachjlq201(y_0);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_63 = isdtype_0_funtz6gny(X60Qx_62, (string_0_sysvq0asl){
      .bytes_0 = 7810966253583299326ull, .more_0 = (&strlit_0_I7104363709461916821_con0ljxz8)}
    );
    if  (X60Qx_63.fld_0) {
      result_6.fld_0 = X60Qx_63.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
      exc_0_sysvq0asl = X60QexitExc_39;
      return result_6;}
    ;
    if  ((!X60Qx_63.fld_1)) {
      {
        goto X60QL_61;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_64 = round_0_funtz6gny(y_0);
      if  (X60Qx_64.fld_0) {
        result_6.fld_0 = X60Qx_64.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_54 = X60Qx_64.fld_1;
              {
                if  (destX60Qh_54) {
                  NB8 X60QxX60Qh_55 = arcDec_0_sysvq0asl((&(*destX60Qh_54).r_00));
                  if  (X60QxX60Qh_55) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_54).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_54);}
                  ;}
                ;
                returnLabelX60Qh_56: ;}}
            returnLabelX60Qh_53: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
        exc_0_sysvq0asl = X60QexitExc_40;
        return result_6;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_65 = eqQ_0_opeox9hqg(y_0, X60Qx_64.fld_1);
      if  (X60Qx_65.fld_0) {
        result_6.fld_0 = X60Qx_65.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_59 = X60Qx_65.fld_1;
              {
                if  (destX60Qh_59) {
                  NB8 X60QxX60Qh_60 = arcDec_0_sysvq0asl((&(*destX60Qh_59).r_00));
                  if  (X60QxX60Qh_60) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_59).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_59);}
                  ;}
                ;
                returnLabelX60Qh_61: ;}}
            returnLabelX60Qh_58: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_64 = X60Qx_64.fld_1;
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
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
        exc_0_sysvq0asl = X60QexitExc_41;
        return result_6;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_66 = all_0_funtz6gny(X60Qx_65.fld_1, NIM_FALSE);
      if  (X60Qx_66.fld_0) {
        result_6.fld_0 = X60Qx_66.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_69 = X60Qx_66.fld_1;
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
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_74 = X60Qx_65.fld_1;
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
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_79 = X60Qx_64.fld_1;
              {
                if  (destX60Qh_79) {
                  NB8 X60QxX60Qh_80 = arcDec_0_sysvq0asl((&(*destX60Qh_79).r_00));
                  if  (X60QxX60Qh_80) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_79).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_79);}
                  ;}
                ;
                returnLabelX60Qh_81: ;}}
            returnLabelX60Qh_78: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
        exc_0_sysvq0asl = X60QexitExc_42;
        return result_6;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_67 = toBool_0_funtz6gny(X60Qx_66.fld_1);
      if  (X60Qx_67.fld_0) {
        result_6.fld_0 = X60Qx_67.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_84 = X60Qx_66.fld_1;
              {
                if  (destX60Qh_84) {
                  NB8 X60QxX60Qh_85 = arcDec_0_sysvq0asl((&(*destX60Qh_84).r_00));
                  if  (X60QxX60Qh_85) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_84).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_84);}
                  ;}
                ;
                returnLabelX60Qh_86: ;}}
            returnLabelX60Qh_83: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_89 = X60Qx_65.fld_1;
              {
                if  (destX60Qh_89) {
                  NB8 X60QxX60Qh_90 = arcDec_0_sysvq0asl((&(*destX60Qh_89).r_00));
                  if  (X60QxX60Qh_90) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_89).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_89);}
                  ;}
                ;
                returnLabelX60Qh_91: ;}}
            returnLabelX60Qh_88: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_94 = X60Qx_64.fld_1;
              {
                if  (destX60Qh_94) {
                  NB8 X60QxX60Qh_95 = arcDec_0_sysvq0asl((&(*destX60Qh_94).r_00));
                  if  (X60QxX60Qh_95) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_94).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_94);}
                  ;}
                ;
                returnLabelX60Qh_96: ;}}
            returnLabelX60Qh_93: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
        exc_0_sysvq0asl = X60QexitExc_43;
        return result_6;}
      ;
      if  (X60Qx_67.fld_1) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_99 = X60Qx_66.fld_1;
                {
                  if  (destX60Qh_99) {
                    NB8 X60QxX60Qh_100 = arcDec_0_sysvq0asl((&(*destX60Qh_99).r_00));
                    if  (X60QxX60Qh_100) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_99).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_99);}
                    ;}
                  ;
                  returnLabelX60Qh_101: ;}}
              returnLabelX60Qh_98: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_104 = X60Qx_65.fld_1;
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
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_109 = X60Qx_64.fld_1;
                {
                  if  (destX60Qh_109) {
                    NB8 X60QxX60Qh_110 = arcDec_0_sysvq0asl((&(*destX60Qh_109).r_00));
                    if  (X60QxX60Qh_110) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_109).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_109);}
                    ;}
                  ;
                  returnLabelX60Qh_111: ;}}
              returnLabelX60Qh_108: ;}}
          exc_0_sysvq0asl = X60QexitExc_44;
          goto X60QL_61;}}
      ;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_114 = X60Qx_66.fld_1;
            {
              if  (destX60Qh_114) {
                NB8 X60QxX60Qh_115 = arcDec_0_sysvq0asl((&(*destX60Qh_114).r_00));
                if  (X60QxX60Qh_115) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_114).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_114);}
                ;}
              ;
              returnLabelX60Qh_116: ;}}
          returnLabelX60Qh_113: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_119 = X60Qx_65.fld_1;
            {
              if  (destX60Qh_119) {
                NB8 X60QxX60Qh_120 = arcDec_0_sysvq0asl((&(*destX60Qh_119).r_00));
                if  (X60QxX60Qh_120) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_119).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_119);}
                ;}
              ;
              returnLabelX60Qh_121: ;}}
          returnLabelX60Qh_118: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_124 = X60Qx_64.fld_1;
            {
              if  (destX60Qh_124) {
                NB8 X60QxX60Qh_125 = arcDec_0_sysvq0asl((&(*destX60Qh_124).r_00));
                if  (X60QxX60Qh_125) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_124).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_124);}
                ;}
              ;
              returnLabelX60Qh_126: ;}}
          returnLabelX60Qh_123: ;}}}
    ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1((string_0_sysvq0asl){
      .bytes_0 = 7359008653319371262ull, .more_0 = (&strlit_0_I17408242807614956043_logcha8zn1)}
    );
    if  (X60QcanRaise_3) {
      result_6.fld_0 = X60QcanRaise_3;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
      exc_0_sysvq0asl = X60QexitExc_45;
      return result_6;}
    ;}
  X60QL_61: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm classes_0 = uniqueValues_0_funtz6gny(y_0);
  if  (classes_0.fld_0) {
    result_6.fld_0 = classes_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_129 = classes_0.fld_1;
          {
            if  (destX60Qh_129) {
              NB8 X60QxX60Qh_130 = arcDec_0_sysvq0asl((&(*destX60Qh_129).r_00));
              if  (X60QxX60Qh_130) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_129).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_129);}
              ;}
            ;
            returnLabelX60Qh_131: ;}}
        returnLabelX60Qh_128: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_46;
    return result_6;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_68 = shape_0_bachjlq201(classes_0.fld_1);
  NI64* X60Qx_69;
  {
    {
      if  ((!(IL64(0) < (*(&X60Qx_68)).len_0))) {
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
          X60Qx_69 = (&(*(&(*(&X60Qx_68)))).data_0[IL64(0)]);
          returnLabelX60Qh_139: ;}}
      returnLabelX60Qh_135: ;}}
  NI64 found_0 = (*X60Qx_69);
  if  (found_0 < IL64(2)) {
    {
      string_0_sysvq0asl X60Qx_70;
      {
        {
          nimStrWasMoved((&X60Qx_70));
          X60Qx_70 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qx_70), found_0);
          returnLabelX60Qh_142: ;}}
      string_0_sysvq0asl X60Qx_71 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 2338621054691342846ull, .more_0 = (&strlit_0_I12290147238566869718_logcha8zn1)}
      , X60Qx_70);
      ErrorCode_0_sysvq0asl X60QcanRaise_4 = fail_0_faignbvsy1(X60Qx_71);
      if  (X60QcanRaise_4) {
        result_6.fld_0 = X60QcanRaise_4;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_71);
        nimStrDestroy(X60Qx_70);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_145 = classes_0.fld_1;
              {
                if  (destX60Qh_145) {
                  NB8 X60QxX60Qh_146 = arcDec_0_sysvq0asl((&(*destX60Qh_145).r_00));
                  if  (X60QxX60Qh_146) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_145).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_145);}
                  ;}
                ;
                returnLabelX60Qh_147: ;}}
            returnLabelX60Qh_144: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
        exc_0_sysvq0asl = X60QexitExc_47;
        return result_6;}
      ;
      nimStrDestroy(X60Qx_71);
      nimStrDestroy(X60Qx_70);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_72 = floatOf_1_flo3nmwhj1(X_2);
  if  (X60Qx_72.fld_0) {
    result_6.fld_0 = X60Qx_72.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_150 = classes_0.fld_1;
          {
            if  (destX60Qh_150) {
              NB8 X60QxX60Qh_151 = arcDec_0_sysvq0asl((&(*destX60Qh_150).r_00));
              if  (X60QxX60Qh_151) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_150).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_150);}
              ;}
            ;
            returnLabelX60Qh_152: ;}}
        returnLabelX60Qh_149: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_48;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rows_0 = astype_0_bachjlq201(X_2, X60Qx_72.fld_1, NIM_TRUE);
  if  (rows_0.fld_0) {
    result_6.fld_0 = rows_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_155 = rows_0.fld_1;
          {
            if  (destX60Qh_155) {
              NB8 X60QxX60Qh_156 = arcDec_0_sysvq0asl((&(*destX60Qh_155).r_00));
              if  (X60QxX60Qh_156) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_155).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_155);}
              ;}
            ;
            returnLabelX60Qh_157: ;}}
        returnLabelX60Qh_154: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_160 = classes_0.fld_1;
          {
            if  (destX60Qh_160) {
              NB8 X60QxX60Qh_161 = arcDec_0_sysvq0asl((&(*destX60Qh_160).r_00));
              if  (X60QxX60Qh_161) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_160).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_160);}
              ;}
            ;
            returnLabelX60Qh_162: ;}}
        returnLabelX60Qh_159: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_49;
    return result_6;}
  ;
  NI64 X60Qx_73;
  if  (found_0 == IL64(2)) {
    {
      X60Qx_73 = IL64(1);}}
  else {
    {
      X60Qx_73 = IL64(0);}}
  ;
  NI64 first_0 = X60Qx_73;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_74 = expandDims_0_funtz6gny(y_0, IL64(1));
  if  (X60Qx_74.fld_0) {
    result_6.fld_0 = X60Qx_74.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_165 = X60Qx_74.fld_1;
          {
            if  (destX60Qh_165) {
              NB8 X60QxX60Qh_166 = arcDec_0_sysvq0asl((&(*destX60Qh_165).r_00));
              if  (X60QxX60Qh_166) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_165).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_165);}
              ;}
            ;
            returnLabelX60Qh_167: ;}}
        returnLabelX60Qh_164: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_170 = rows_0.fld_1;
          {
            if  (destX60Qh_170) {
              NB8 X60QxX60Qh_171 = arcDec_0_sysvq0asl((&(*destX60Qh_170).r_00));
              if  (X60QxX60Qh_171) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_170).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_170);}
              ;}
            ;
            returnLabelX60Qh_172: ;}}
        returnLabelX60Qh_169: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_175 = classes_0.fld_1;
          {
            if  (destX60Qh_175) {
              NB8 X60QxX60Qh_176 = arcDec_0_sysvq0asl((&(*destX60Qh_175).r_00));
              if  (X60QxX60Qh_176) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_175).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_175);}
              ;}
            ;
            returnLabelX60Qh_177: ;}}
        returnLabelX60Qh_174: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_50;
    return result_6;}
  ;
  Index_0_braz3ue8c X60Qx_75 = startingAt_0_braz3ue8c(first_0);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_75}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_76;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_76 = (openArray_0_Iud7g38_ans73xenm){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_76 = (openArray_0_Iud7g38_ans73xenm){
            .a_0 = ((Index_0_braz3ue8c*)(&(*(&X60QconstRefTemp_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_180: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_77 = index_0_braz3ue8c(classes_0.fld_1, X60Qx_76);
  if  (X60Qx_77.fld_0) {
    result_6.fld_0 = X60Qx_77.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_183 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_183) {
              NB8 X60QxX60Qh_184 = arcDec_0_sysvq0asl((&(*destX60Qh_183).r_00));
              if  (X60QxX60Qh_184) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_183).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_183);}
              ;}
            ;
            returnLabelX60Qh_185: ;}}
        returnLabelX60Qh_182: ;}}
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_188 = X60Qx_74.fld_1;
          {
            if  (destX60Qh_188) {
              NB8 X60QxX60Qh_189 = arcDec_0_sysvq0asl((&(*destX60Qh_188).r_00));
              if  (X60QxX60Qh_189) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_188).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_188);}
              ;}
            ;
            returnLabelX60Qh_190: ;}}
        returnLabelX60Qh_187: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_193 = rows_0.fld_1;
          {
            if  (destX60Qh_193) {
              NB8 X60QxX60Qh_194 = arcDec_0_sysvq0asl((&(*destX60Qh_193).r_00));
              if  (X60QxX60Qh_194) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_193).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_193);}
              ;}
            ;
            returnLabelX60Qh_195: ;}}
        returnLabelX60Qh_192: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_198 = classes_0.fld_1;
          {
            if  (destX60Qh_198) {
              NB8 X60QxX60Qh_199 = arcDec_0_sysvq0asl((&(*destX60Qh_198).r_00));
              if  (X60QxX60Qh_199) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_198).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_198);}
              ;}
            ;
            returnLabelX60Qh_200: ;}}
        returnLabelX60Qh_197: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_51;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_78 = eqQ_0_opeox9hqg(X60Qx_74.fld_1, X60Qx_77.fld_1);
  if  (X60Qx_78.fld_0) {
    result_6.fld_0 = X60Qx_78.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_203 = X60Qx_78.fld_1;
          {
            if  (destX60Qh_203) {
              NB8 X60QxX60Qh_204 = arcDec_0_sysvq0asl((&(*destX60Qh_203).r_00));
              if  (X60QxX60Qh_204) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_203).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_203);}
              ;}
            ;
            returnLabelX60Qh_205: ;}}
        returnLabelX60Qh_202: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_208 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_208) {
              NB8 X60QxX60Qh_209 = arcDec_0_sysvq0asl((&(*destX60Qh_208).r_00));
              if  (X60QxX60Qh_209) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_208).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_208);}
              ;}
            ;
            returnLabelX60Qh_210: ;}}
        returnLabelX60Qh_207: ;}}
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_213 = X60Qx_74.fld_1;
          {
            if  (destX60Qh_213) {
              NB8 X60QxX60Qh_214 = arcDec_0_sysvq0asl((&(*destX60Qh_213).r_00));
              if  (X60QxX60Qh_214) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_213).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_213);}
              ;}
            ;
            returnLabelX60Qh_215: ;}}
        returnLabelX60Qh_212: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_218 = rows_0.fld_1;
          {
            if  (destX60Qh_218) {
              NB8 X60QxX60Qh_219 = arcDec_0_sysvq0asl((&(*destX60Qh_218).r_00));
              if  (X60QxX60Qh_219) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_218).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_218);}
              ;}
            ;
            returnLabelX60Qh_220: ;}}
        returnLabelX60Qh_217: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_223 = classes_0.fld_1;
          {
            if  (destX60Qh_223) {
              NB8 X60QxX60Qh_224 = arcDec_0_sysvq0asl((&(*destX60Qh_223).r_00));
              if  (X60QxX60Qh_224) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_223).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_223);}
              ;}
            ;
            returnLabelX60Qh_225: ;}}
        returnLabelX60Qh_222: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_6;}
  ;
  DType_0_dtyez3dct1 X60Qx_79 = dtype_0_bachjlq201(rows_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm Y_1 = astype_0_bachjlq201(X60Qx_78.fld_1, X60Qx_79, NIM_TRUE);
  if  (Y_1.fld_0) {
    result_6.fld_0 = Y_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_228 = Y_1.fld_1;
          {
            if  (destX60Qh_228) {
              NB8 X60QxX60Qh_229 = arcDec_0_sysvq0asl((&(*destX60Qh_228).r_00));
              if  (X60QxX60Qh_229) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_228).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_228);}
              ;}
            ;
            returnLabelX60Qh_230: ;}}
        returnLabelX60Qh_227: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_233 = X60Qx_78.fld_1;
          {
            if  (destX60Qh_233) {
              NB8 X60QxX60Qh_234 = arcDec_0_sysvq0asl((&(*destX60Qh_233).r_00));
              if  (X60QxX60Qh_234) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_233).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_233);}
              ;}
            ;
            returnLabelX60Qh_235: ;}}
        returnLabelX60Qh_232: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_238 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_238) {
              NB8 X60QxX60Qh_239 = arcDec_0_sysvq0asl((&(*destX60Qh_238).r_00));
              if  (X60QxX60Qh_239) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_238).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_238);}
              ;}
            ;
            returnLabelX60Qh_240: ;}}
        returnLabelX60Qh_237: ;}}
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_243 = X60Qx_74.fld_1;
          {
            if  (destX60Qh_243) {
              NB8 X60QxX60Qh_244 = arcDec_0_sysvq0asl((&(*destX60Qh_243).r_00));
              if  (X60QxX60Qh_244) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_243).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_243);}
              ;}
            ;
            returnLabelX60Qh_245: ;}}
        returnLabelX60Qh_242: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_248 = rows_0.fld_1;
          {
            if  (destX60Qh_248) {
              NB8 X60QxX60Qh_249 = arcDec_0_sysvq0asl((&(*destX60Qh_248).r_00));
              if  (X60QxX60Qh_249) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_248).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_248);}
              ;}
            ;
            returnLabelX60Qh_250: ;}}
        returnLabelX60Qh_247: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_253 = classes_0.fld_1;
          {
            if  (destX60Qh_253) {
              NB8 X60QxX60Qh_254 = arcDec_0_sysvq0asl((&(*destX60Qh_253).r_00));
              if  (X60QxX60Qh_254) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_253).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_253);}
              ;}
            ;
            returnLabelX60Qh_255: ;}}
        returnLabelX60Qh_252: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_53;
    return result_6;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_80 = shape_0_bachjlq201(X_2);
  NI64* X60Qx_81;
  {
    {
      if  ((!(IL64(1) < (*(&X60Qx_80)).len_0))) {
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
          X60Qx_81 = (&(*(&(*(&X60Qx_80)))).data_0[IL64(1)]);
          returnLabelX60Qh_263: ;}}
      returnLabelX60Qh_259: ;}}
  NI64 d_1 = (*X60Qx_81);
  NI64 X60Qx_82;
  if  ((*s_1).fitIntercept_0) {
    {
      X60Qx_82 = ((NI64)(d_1 + IL64(1)));}}
  else {
    {
      X60Qx_82 = d_1;}}
  ;
  X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm X60Qtmptup_1 = (X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm){
    .fld_0 = ((NI64)(found_0 - first_0)), .fld_1 = X60Qx_82}
  ;
  NI64 k_0 = X60Qtmptup_1.fld_0;
  NI64 p_0 = X60Qtmptup_1.fld_1;
  DType_0_dtyez3dct1 X60Qx_83 = dtype_0_bachjlq201(rows_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_84 = zeros_4_funtz6gny(((NI64)(k_0 * p_0)), X60Qx_83, IL64(0));
  if  (X60Qx_84.fld_0) {
    result_6.fld_0 = X60Qx_84.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_266 = X60Qx_84.fld_1;
          {
            if  (destX60Qh_266) {
              NB8 X60QxX60Qh_267 = arcDec_0_sysvq0asl((&(*destX60Qh_266).r_00));
              if  (X60QxX60Qh_267) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_266).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_266);}
              ;}
            ;
            returnLabelX60Qh_268: ;}}
        returnLabelX60Qh_265: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_271 = Y_1.fld_1;
          {
            if  (destX60Qh_271) {
              NB8 X60QxX60Qh_272 = arcDec_0_sysvq0asl((&(*destX60Qh_271).r_00));
              if  (X60QxX60Qh_272) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_271).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_271);}
              ;}
            ;
            returnLabelX60Qh_273: ;}}
        returnLabelX60Qh_270: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_276 = X60Qx_78.fld_1;
          {
            if  (destX60Qh_276) {
              NB8 X60QxX60Qh_277 = arcDec_0_sysvq0asl((&(*destX60Qh_276).r_00));
              if  (X60QxX60Qh_277) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_276).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_276);}
              ;}
            ;
            returnLabelX60Qh_278: ;}}
        returnLabelX60Qh_275: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_281 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_281) {
              NB8 X60QxX60Qh_282 = arcDec_0_sysvq0asl((&(*destX60Qh_281).r_00));
              if  (X60QxX60Qh_282) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_281).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_281);}
              ;}
            ;
            returnLabelX60Qh_283: ;}}
        returnLabelX60Qh_280: ;}}
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_286 = X60Qx_74.fld_1;
          {
            if  (destX60Qh_286) {
              NB8 X60QxX60Qh_287 = arcDec_0_sysvq0asl((&(*destX60Qh_286).r_00));
              if  (X60QxX60Qh_287) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_286).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_286);}
              ;}
            ;
            returnLabelX60Qh_288: ;}}
        returnLabelX60Qh_285: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_291 = rows_0.fld_1;
          {
            if  (destX60Qh_291) {
              NB8 X60QxX60Qh_292 = arcDec_0_sysvq0asl((&(*destX60Qh_291).r_00));
              if  (X60QxX60Qh_292) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_291).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_291);}
              ;}
            ;
            returnLabelX60Qh_293: ;}}
        returnLabelX60Qh_290: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_296 = classes_0.fld_1;
          {
            if  (destX60Qh_296) {
              NB8 X60QxX60Qh_297 = arcDec_0_sysvq0asl((&(*destX60Qh_296).r_00));
              if  (X60QxX60Qh_297) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_296).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_296);}
              ;}
            ;
            returnLabelX60Qh_298: ;}}
        returnLabelX60Qh_295: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_54;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm w_1 = lbfgs_0_opt6oz4ft1(X60Qx_84.fld_1, (*s_1).tol_0, ((NF64)1.4210854715202004e-14), (*s_1).maxIter_0, IL64(10), IL64(50), IL64(15000));
  if  (w_1.fld_0) {
    result_6.fld_0 = w_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*(&w_1)).fld_1));
        returnLabelX60Qh_300: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_303 = X60Qx_84.fld_1;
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
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_308 = Y_1.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_313 = X60Qx_78.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_318 = X60Qx_77.fld_1;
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
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_323 = X60Qx_74.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_328 = rows_0.fld_1;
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
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_333 = classes_0.fld_1;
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
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_55;
    return result_6;}
  ;
  if  (w_1.fld_1.why_0 == IL64(0)) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
          .a = {
            k_0, p_0}}
        ;
        openArray_0_Ij9i6zj_alg6wab0a X60Qx_85;
        {
          {
            if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
              {
                X60Qx_85 = (openArray_0_Ij9i6zj_alg6wab0a){
                  .a_0 = NIM_NIL, .len_0 = IL64(0)}
                ;}}
            else {
              {
                X60Qx_85 = (openArray_0_Ij9i6zj_alg6wab0a){
                  .a_0 = ((NI64*)(&(*(&X60QconstRefTemp_1)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
                ;}}
            ;
            returnLabelX60Qh_338: ;}}
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_86 = reshape_0_bachjlq201(w_1.fld_1.x_0, X60Qx_85);
        if  (X60Qx_86.fld_0) {
          result_6.fld_0 = X60Qx_86.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_341 = X60Qx_86.fld_1;
                {
                  if  (destX60Qh_341) {
                    NB8 X60QxX60Qh_342 = arcDec_0_sysvq0asl((&(*destX60Qh_341).r_00));
                    if  (X60QxX60Qh_342) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_341).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_341);}
                    ;}
                  ;
                  returnLabelX60Qh_343: ;}}
              returnLabelX60Qh_340: ;}}
          {
            {
              eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*(&w_1)).fld_1));
              returnLabelX60Qh_345: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_348 = X60Qx_84.fld_1;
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
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_353 = Y_1.fld_1;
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
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_358 = X60Qx_78.fld_1;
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
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_363 = X60Qx_77.fld_1;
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
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_368 = X60Qx_74.fld_1;
                {
                  if  (destX60Qh_368) {
                    NB8 X60QxX60Qh_369 = arcDec_0_sysvq0asl((&(*destX60Qh_368).r_00));
                    if  (X60QxX60Qh_369) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_368).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_368);}
                    ;}
                  ;
                  returnLabelX60Qh_370: ;}}
              returnLabelX60Qh_367: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_373 = rows_0.fld_1;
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
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_378 = classes_0.fld_1;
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
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
          exc_0_sysvq0asl = X60QexitExc_56;
          return result_6;}
        ;
        Backend_0_dis5o5k5u1 X60Qx_87 = backend_1_bachjlq201(rows_0.fld_1);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_88 = to_0_bachjlq201(X60Qx_86.fld_1, X60Qx_87);
        if  (X60Qx_88.fld_0) {
          result_6.fld_0 = X60Qx_88.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_383 = X60Qx_88.fld_1;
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
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_388 = X60Qx_86.fld_1;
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
              eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*(&w_1)).fld_1));
              returnLabelX60Qh_392: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_395 = X60Qx_84.fld_1;
                {
                  if  (destX60Qh_395) {
                    NB8 X60QxX60Qh_396 = arcDec_0_sysvq0asl((&(*destX60Qh_395).r_00));
                    if  (X60QxX60Qh_396) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_395).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_395);}
                    ;}
                  ;
                  returnLabelX60Qh_397: ;}}
              returnLabelX60Qh_394: ;}}
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_400 = Y_1.fld_1;
                {
                  if  (destX60Qh_400) {
                    NB8 X60QxX60Qh_401 = arcDec_0_sysvq0asl((&(*destX60Qh_400).r_00));
                    if  (X60QxX60Qh_401) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_400).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_400);}
                    ;}
                  ;
                  returnLabelX60Qh_402: ;}}
              returnLabelX60Qh_399: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_405 = X60Qx_78.fld_1;
                {
                  if  (destX60Qh_405) {
                    NB8 X60QxX60Qh_406 = arcDec_0_sysvq0asl((&(*destX60Qh_405).r_00));
                    if  (X60QxX60Qh_406) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_405).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_405);}
                    ;}
                  ;
                  returnLabelX60Qh_407: ;}}
              returnLabelX60Qh_404: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_410 = X60Qx_77.fld_1;
                {
                  if  (destX60Qh_410) {
                    NB8 X60QxX60Qh_411 = arcDec_0_sysvq0asl((&(*destX60Qh_410).r_00));
                    if  (X60QxX60Qh_411) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_410).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_410);}
                    ;}
                  ;
                  returnLabelX60Qh_412: ;}}
              returnLabelX60Qh_409: ;}}
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_415 = X60Qx_74.fld_1;
                {
                  if  (destX60Qh_415) {
                    NB8 X60QxX60Qh_416 = arcDec_0_sysvq0asl((&(*destX60Qh_415).r_00));
                    if  (X60QxX60Qh_416) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_415).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_415);}
                    ;}
                  ;
                  returnLabelX60Qh_417: ;}}
              returnLabelX60Qh_414: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_420 = rows_0.fld_1;
                {
                  if  (destX60Qh_420) {
                    NB8 X60QxX60Qh_421 = arcDec_0_sysvq0asl((&(*destX60Qh_420).r_00));
                    if  (X60QxX60Qh_421) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_420).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_420);}
                    ;}
                  ;
                  returnLabelX60Qh_422: ;}}
              returnLabelX60Qh_419: ;}}
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_425 = classes_0.fld_1;
                {
                  if  (destX60Qh_425) {
                    NB8 X60QxX60Qh_426 = arcDec_0_sysvq0asl((&(*destX60Qh_425).r_00));
                    if  (X60QxX60Qh_426) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_425).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_425);}
                    ;}
                  ;
                  returnLabelX60Qh_427: ;}}
              returnLabelX60Qh_424: ;}}
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
          exc_0_sysvq0asl = X60QexitExc_57;
          return result_6;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_89 = slopesAndLoss_0_logcha8zn1(rows_0.fld_1, Y_1.fld_1, X60Qx_88.fld_1, (&(*s_1)));
        if  (X60Qx_89.fld_0) {
          result_6.fld_0 = X60Qx_89.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_430 = X60Qx_89.fld_1;
                {
                  if  (destX60Qh_430) {
                    NB8 X60QxX60Qh_431 = arcDec_0_sysvq0asl((&(*destX60Qh_430).r_00));
                    if  (X60QxX60Qh_431) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_430).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_430);}
                    ;}
                  ;
                  returnLabelX60Qh_432: ;}}
              returnLabelX60Qh_429: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_435 = X60Qx_88.fld_1;
                {
                  if  (destX60Qh_435) {
                    NB8 X60QxX60Qh_436 = arcDec_0_sysvq0asl((&(*destX60Qh_435).r_00));
                    if  (X60QxX60Qh_436) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_435).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_435);}
                    ;}
                  ;
                  returnLabelX60Qh_437: ;}}
              returnLabelX60Qh_434: ;}}
          {
            {
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_86.fld_1);
              returnLabelX60Qh_439: ;}}
          {
            {
              eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*(&w_1)).fld_1));
              returnLabelX60Qh_441: ;}}
          {
            {
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84.fld_1);
              returnLabelX60Qh_443: ;}}
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
          exc_0_sysvq0asl = X60QexitExc_58;
          return result_6;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm seen_0 = to_0_bachjlq201(X60Qx_89.fld_1, IL64(0));
        if  (seen_0.fld_0) {
          result_6.fld_0 = seen_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(seen_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_88);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
          exc_0_sysvq0asl = X60QexitExc_59;
          return result_6;}
        ;
        Index_0_braz3ue8c X60Qx_90 = toIndex_1_braz3ue8c(IL64(1));
        X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
          .a = {
            X60Qx_90}}
        ;
        openArray_0_Iud7g38_ans73xenm X60Qx_91 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_92 = index_0_braz3ue8c(seen_0.fld_1, X60Qx_91);
        if  (X60Qx_92.fld_0) {
          result_6.fld_0 = X60Qx_92.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_92);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(seen_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_88);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
          exc_0_sysvq0asl = X60QexitExc_60;
          return result_6;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_93 = toFloat_0_funtz6gny(X60Qx_92.fld_1);
        if  (X60Qx_93.fld_0) {
          result_6.fld_0 = X60Qx_93.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_92);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(seen_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_88);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
          exc_0_sysvq0asl = X60QexitExc_61;
          return result_6;}
        ;
        NI64 X60Qx_94 = before_0_braz3ue8c(((NI64)(k_0 * p_0)));
        HSlice_0_I6e0t4q1_ans73xenm X60Qx_95 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_94);
        Index_0_braz3ue8c X60Qx_96 = toIndex_2_braz3ue8c(X60Qx_95);
        X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
          .a = {
            X60Qx_96}}
        ;
        openArray_0_Iud7g38_ans73xenm X60Qx_97 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_3));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_98 = index_0_braz3ue8c(seen_0.fld_1, X60Qx_97);
        if  (X60Qx_98.fld_0) {
          result_6.fld_0 = X60Qx_98.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_98);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_96));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_92);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(seen_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_88);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
          exc_0_sysvq0asl = X60QexitExc_62;
          return result_6;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_5 = tell_0_opt6oz4ft1((&w_1.fld_1), X60Qx_93.fld_1, X60Qx_98.fld_1);
        if  (X60QcanRaise_5) {
          result_6.fld_0 = X60QcanRaise_5;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_98);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_96));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_92);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(seen_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_88);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
          exc_0_sysvq0asl = X60QexitExc_63;
          return result_6;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_98);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_96));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_92);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(seen_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_88);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_86);}
      if (!(w_1.fld_1.why_0 == IL64(0))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      k_0, p_0}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_99 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_4));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_100 = reshape_0_bachjlq201(w_1.fld_1.x_0, X60Qx_99);
  if  (X60Qx_100.fld_0) {
    result_6.fld_0 = X60Qx_100.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_64;
    return result_6;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_101 = backend_1_bachjlq201(rows_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm learnt_0 = to_0_bachjlq201(X60Qx_100.fld_1, X60Qx_101);
  if  (learnt_0.fld_0) {
    result_6.fld_0 = learnt_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(learnt_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_65;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm intercept_0 = zeros_5_funtz6gny(k_0, rows_0.fld_1);
  if  (intercept_0.fld_0) {
    result_6.fld_0 = intercept_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(intercept_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(learnt_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_66;
    return result_6;}
  ;
  if  ((*s_1).fitIntercept_0) {
    {
      Index_0_braz3ue8c X60Qx_102 = specialIndex_0_braz3ue8c(IL64(2));
      Index_0_braz3ue8c X60Qx_103 = toIndex_0_braz3ue8c(d_1);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_102, X60Qx_103}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_104 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_5));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_6 = index_0_braz3ue8c(learnt_0.fld_1, X60Qx_104);
      if  (X60QcanRaise_6.fld_0) {
        result_6.fld_0 = X60QcanRaise_6.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_6);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_103));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_102));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(intercept_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(learnt_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
        exc_0_sysvq0asl = X60QexitExc_67;
        return result_6;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_19 = (&intercept_0.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_19));
      (*X60Qlhs_19) = X60QcanRaise_6.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_444 = (&X60QcanRaise_6.fld_1);
        {
          (*destX60Qh_444) = NIM_NIL;
          returnLabelX60Qh_445: ;}}
      if  (IL64(1) < k_0) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_105 = mean_0_funtz6gny(intercept_0.fld_1, NIM_FALSE);
          if  (X60Qx_105.fld_0) {
            result_6.fld_0 = X60Qx_105.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_105);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_6);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_103));
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_102));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(intercept_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(learnt_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
            exc_0_sysvq0asl = X60QexitExc_68;
            return result_6;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_20 = intercept_0.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&intercept_0.fld_1));
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_21 = X60Qx_105.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_105.fld_1));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_7 = minusQ_0_opeox9hqg(X60Qtmp_20, X60Qtmp_21);
          if  (X60QcanRaise_7.fld_0) {
            result_6.fld_0 = X60QcanRaise_7.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_7);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_105);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_6);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_103));
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_102));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(intercept_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(learnt_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
            exc_0_sysvq0asl = X60QexitExc_69;
            return result_6;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&intercept_0.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_22));
          (*X60Qlhs_22) = X60QcanRaise_7.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60QcanRaise_7.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_7);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_105);}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_6);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_103));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_102));}}
  ;
  Index_0_braz3ue8c X60Qx_106 = specialIndex_0_braz3ue8c(IL64(2));
  NI64 X60Qx_107 = before_0_braz3ue8c(d_1);
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_108 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_107);
  Index_0_braz3ue8c X60Qx_109 = toIndex_2_braz3ue8c(X60Qx_108);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_6 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_106, X60Qx_109}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_110 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_6));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_111 = index_0_braz3ue8c(learnt_0.fld_1, X60Qx_110);
  if  (X60Qx_111.fld_0) {
    result_6.fld_0 = X60Qx_111.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_111);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_109));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(intercept_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(learnt_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
    exc_0_sysvq0asl = X60QexitExc_70;
    return result_6;}
  ;
  FittedLogisticRegression_0_logcha8zn1* X60Qlhs_23 = (&result_6.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_24 = classes_0.fld_1;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_25 = X60Qx_111.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_111.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_26 = intercept_0.fld_1;
  eQdestroyQ_SX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_logcha8zn1((&(*X60Qlhs_23)));
  FittedLogisticRegression_0_logcha8zn1 X60Qtmp_27 = (FittedLogisticRegression_0_logcha8zn1){
    .settings_0 = (*s_1), .classes_0 = X60Qtmp_24, .coef_0 = X60Qtmp_25, .intercept_0 = X60Qtmp_26, .nIter_0 = w_1.fld_1.nit_0, .why_0 = w_1.fld_1.why_0}
  ;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&classes_0.fld_1));
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&intercept_0.fld_1));
  (*X60Qlhs_23) = X60Qtmp_27;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_111);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_109));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_106));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(intercept_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(learnt_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_100);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1((&w_1));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_84);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(Y_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_78);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_77);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_74);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(rows_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(classes_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_51);
  exc_0_sysvq0asl = X60QexitExc_71;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm scores_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_9;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&result_9));
  result_9.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkRows_0_logcha8zn1(X_3);
  if  (X60QcanRaise_0) {
    result_9.fld_0 = X60QcanRaise_0;
    return result_9;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_112 = shape_0_bachjlq201(X_3);
  NI64* X60Qx_113 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_112), IL64(1));
  seq_0_Iotb7mc_alg6wab0a X60Qx_114 = shape_0_bachjlq201((*m_1).coef_0);
  NI64* X60Qx_115 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_114), IL64(1));
  if  ((!((*X60Qx_113) == (*X60Qx_115)))) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_116 = shape_0_bachjlq201(X_3);
      NI64* X60Qx_117 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_116), IL64(1));
      string_0_sysvq0asl X60Qdc_8 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_117));
      seq_0_Iotb7mc_alg6wab0a X60Qx_118 = shape_0_bachjlq201((*m_1).coef_0);
      NI64* X60Qx_119 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_118), IL64(1));
      string_0_sysvq0asl X60Qdc_9 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_119));
      NI64 X60Qx_120 = len_4_sysvq0asl(X60Qdc_8);
      NI64 X60Qx_121 = len_4_sysvq0asl(X60Qdc_9);
      string_0_sysvq0asl X60Qdc_10 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_120 + X60Qx_121)) + IL64(47))));
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 9134061450713094ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_10), X60Qdc_8);
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 7957145225219219710ull, .more_0 = (&strlit_0_I11668107810822066165_logcha8zn1)}
      );
      add_2_sysvq0asl((&X60Qdc_10), X60Qdc_9);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_10);
      if  (X60QcanRaise_1) {
        result_9.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_10);
        nimStrDestroy(X60Qdc_9);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_118);
        nimStrDestroy(X60Qdc_8);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_116);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
        exc_0_sysvq0asl = X60QexitExc_72;
        return result_9;}
      ;
      nimStrDestroy(X60Qdc_10);
      nimStrDestroy(X60Qdc_9);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_118);
      nimStrDestroy(X60Qdc_8);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_116);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_122 = T_5_funtz6gny((*m_1).coef_0);
  if  (X60Qx_122.fld_0) {
    result_9.fld_0 = X60Qx_122.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_122);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    exc_0_sysvq0asl = X60QexitExc_73;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_123 = XE2QX88QX99Q_0_opeox9hqg(X_3, X60Qx_122.fld_1);
  if  (X60Qx_123.fld_0) {
    result_9.fld_0 = X60Qx_123.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_122);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    exc_0_sysvq0asl = X60QexitExc_74;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_28 = X60Qx_123.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_123.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*m_1).intercept_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = plusQ_0_opeox9hqg(X60Qtmp_28, X60Qxc_5);
  if  (X60QcanRaise_2.fld_0) {
    result_9.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_122);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    exc_0_sysvq0asl = X60QexitExc_75;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_29 = (&result_9.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_29));
  (*X60Qlhs_29) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_123);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_122);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
  exc_0_sysvq0asl = X60QexitExc_76;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 isTwo_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_10;
  result_10.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_124 = shape_0_bachjlq201((*m_2).classes_0);
  NI64* X60Qx_125;
  {
    {
      if  ((!(IL64(0) < (*(&X60Qx_124)).len_0))) {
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
          X60Qx_125 = (&(*(&(*(&X60Qx_124)))).data_0[IL64(0)]);
          returnLabelX60Qh_453: ;}}
      returnLabelX60Qh_449: ;}}
  result_10.fld_1 = ((*X60Qx_125) == IL64(2));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
  exc_0_sysvq0asl = X60QexitExc_77;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm decisionFunction_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_11;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&result_11));
  result_11.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = scores_0_logcha8zn1((&(*m_3)), X_4);
  if  (X60QcanRaise_0.fld_0) {
    result_11.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_78;
    return result_11;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_11.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_30));
  (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_126 = isTwo_0_logcha8zn1((&(*m_3)));
  if  (X60Qx_126.fld_0) {
    result_11.fld_0 = X60Qx_126.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_79;
    return result_11;}
  ;
  if  (X60Qx_126.fld_1) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = squeeze_0_funtz6gny(result_11.fld_1, IL64(1));
      if  (X60QcanRaise_1.fld_0) {
        result_11.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_0);
        exc_0_sysvq0asl = X60QexitExc_80;
        return result_11;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_31 = (&result_11.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_31));
      (*X60Qlhs_31) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_1);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_81;
  return result_11;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predict_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_12;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&result_12));
  result_12.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm z_1 = decisionFunction_0_logcha8zn1((&(*m_4)), X_5);
  if  (z_1.fld_0) {
    result_12.fld_0 = z_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_1);
    exc_0_sysvq0asl = X60QexitExc_82;
    return result_12;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_127;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_127));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_128 = isTwo_0_logcha8zn1((&(*m_4)));
  if  (X60Qx_128.fld_0) {
    result_12.fld_0 = X60Qx_128.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_1);
    exc_0_sysvq0asl = X60QexitExc_83;
    return result_12;}
  ;
  if  (X60Qx_128.fld_1) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = ltQ_3_opeox9hqg(0.0, z_1.fld_1);
      if  (X60Qx_129.fld_0) {
        result_12.fld_0 = X60Qx_129.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_129);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_127);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_1);
        exc_0_sysvq0asl = X60QexitExc_84;
        return result_12;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_130 = where_9_witlvx8bf(X60Qx_129.fld_1, IL64(1), IL64(0));
      if  (X60Qx_130.fld_0) {
        result_12.fld_0 = X60Qx_130.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_130);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_129);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_127);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_1);
        exc_0_sysvq0asl = X60QexitExc_85;
        return result_12;}
      ;
      X60Qx_127 = X60Qx_130.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_130.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_129);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_131 = argmax_1_funtz6gny(z_1.fld_1, IL64(1), NIM_FALSE);
      if  (X60Qx_131.fld_0) {
        result_12.fld_0 = X60Qx_131.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_131);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_127);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_1);
        exc_0_sysvq0asl = X60QexitExc_86;
        return result_12;}
      ;
      X60Qx_127 = X60Qx_131.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_131.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_131);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* which_0 = X60Qx_127;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_127));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = take_0_bachjlq201((*m_4).classes_0, which_0, IL64(0));
  if  (X60QcanRaise_0.fld_0) {
    result_12.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(which_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_1);
    exc_0_sysvq0asl = X60QexitExc_87;
    return result_12;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_12.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_32));
  (*X60Qlhs_32) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60QcanRaise_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(which_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_127);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_1);
  exc_0_sysvq0asl = X60QexitExc_88;
  return result_12;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predictProba_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_13;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_456 = (&(*(&result_13)).fld_1);
        {
          (*destX60Qh_456) = NIM_NIL;
          returnLabelX60Qh_457: ;}}
      returnLabelX60Qh_455: ;}}
  result_13.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm z_2 = scores_0_logcha8zn1((&(*m_5)), X_6);
  if  (z_2.fld_0) {
    result_13.fld_0 = z_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_460 = z_2.fld_1;
          {
            if  (destX60Qh_460) {
              NB8 X60QxX60Qh_461 = arcDec_0_sysvq0asl((&(*destX60Qh_460).r_00));
              if  (X60QxX60Qh_461) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_460).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_460);}
              ;}
            ;
            returnLabelX60Qh_462: ;}}
        returnLabelX60Qh_459: ;}}
    exc_0_sysvq0asl = X60QexitExc_89;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_132;
  {
    {
      (*(&X60Qx_132)) = NIM_NIL;
      returnLabelX60Qh_464: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_133;
  {
    FittedLogisticRegression_0_logcha8zn1* mX60Qh_465 = (&(*m_5));
    {
      X60Qx_133.fld_0 = IL64(0);
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_467 = shape_0_bachjlq201((*mX60Qh_465).classes_0);
      NI64* X60QxX60Qh_468;
      {
        {
          if  ((!(IL64(0) < (*(&X60QxX60Qh_467)).len_0))) {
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
              X60QxX60Qh_468 = (&(*(&(*(&X60QxX60Qh_467)))).data_0[IL64(0)]);
              returnLabelX60Qh_478: ;}}
          returnLabelX60Qh_474: ;}}
      X60Qx_133.fld_1 = ((*X60QxX60Qh_468) == IL64(2));
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_469 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60QxX60Qh_467);
      exc_0_sysvq0asl = X60QexitExcX60Qh_469;
      returnLabelX60Qh_470: ;}}
  if  (X60Qx_133.fld_0) {
    result_13.fld_0 = X60Qx_133.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  (X60Qx_132) {
          NB8 X60QxX60Qh_480 = arcDec_0_sysvq0asl((&(*X60Qx_132).r_00));
          if  (X60QxX60Qh_480) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_132).d_00);
            deallocFixed_0_sysvq0asl(X60Qx_132);}
          ;}
        ;
        returnLabelX60Qh_481: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_484 = z_2.fld_1;
          {
            if  (destX60Qh_484) {
              NB8 X60QxX60Qh_485 = arcDec_0_sysvq0asl((&(*destX60Qh_484).r_00));
              if  (X60QxX60Qh_485) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_484).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_484);}
              ;}
            ;
            returnLabelX60Qh_486: ;}}
        returnLabelX60Qh_483: ;}}
    exc_0_sysvq0asl = X60QexitExc_90;
    return result_13;}
  ;
  if  (X60Qx_133.fld_1) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_134 = minusQ_7_opeox9hqg(z_2.fld_1);
      if  (X60Qx_134.fld_0) {
        result_13.fld_0 = X60Qx_134.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_489 = X60Qx_134.fld_1;
              {
                if  (destX60Qh_489) {
                  NB8 X60QxX60Qh_490 = arcDec_0_sysvq0asl((&(*destX60Qh_489).r_00));
                  if  (X60QxX60Qh_490) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_489).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_489);}
                  ;}
                ;
                returnLabelX60Qh_491: ;}}
            returnLabelX60Qh_488: ;}}
        {
          {
            if  (X60Qx_132) {
              NB8 X60QxX60Qh_493 = arcDec_0_sysvq0asl((&(*X60Qx_132).r_00));
              if  (X60QxX60Qh_493) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_132).d_00);
                deallocFixed_0_sysvq0asl(X60Qx_132);}
              ;}
            ;
            returnLabelX60Qh_494: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_497 = z_2.fld_1;
              {
                if  (destX60Qh_497) {
                  NB8 X60QxX60Qh_498 = arcDec_0_sysvq0asl((&(*destX60Qh_497).r_00));
                  if  (X60QxX60Qh_498) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_497).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_497);}
                  ;}
                ;
                returnLabelX60Qh_499: ;}}
            returnLabelX60Qh_496: ;}}
        exc_0_sysvq0asl = X60QexitExc_91;
        return result_13;}
      ;
      X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
        .a = {
          X60Qx_134.fld_1, z_2.fld_1}}
      ;
      openArray_0_Ilo3aqy1_ans73xenm X60Qx_135;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60Qx_135 = (openArray_0_Ilo3aqy1_ans73xenm){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60Qx_135 = (openArray_0_Ilo3aqy1_ans73xenm){
                .a_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)(&(*(&X60QconstRefTemp_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_502: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_136 = concat_0_funtz6gny(X60Qx_135, IL64(1));
      if  (X60Qx_136.fld_0) {
        result_13.fld_0 = X60Qx_136.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_505 = X60Qx_136.fld_1;
              {
                if  (destX60Qh_505) {
                  NB8 X60QxX60Qh_506 = arcDec_0_sysvq0asl((&(*destX60Qh_505).r_00));
                  if  (X60QxX60Qh_506) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_505).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_505);}
                  ;}
                ;
                returnLabelX60Qh_507: ;}}
            returnLabelX60Qh_504: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_510 = X60Qx_134.fld_1;
              {
                if  (destX60Qh_510) {
                  NB8 X60QxX60Qh_511 = arcDec_0_sysvq0asl((&(*destX60Qh_510).r_00));
                  if  (X60QxX60Qh_511) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_510).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_510);}
                  ;}
                ;
                returnLabelX60Qh_512: ;}}
            returnLabelX60Qh_509: ;}}
        {
          {
            if  (X60Qx_132) {
              NB8 X60QxX60Qh_514 = arcDec_0_sysvq0asl((&(*X60Qx_132).r_00));
              if  (X60QxX60Qh_514) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_132).d_00);
                deallocFixed_0_sysvq0asl(X60Qx_132);}
              ;}
            ;
            returnLabelX60Qh_515: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_518 = z_2.fld_1;
              {
                if  (destX60Qh_518) {
                  NB8 X60QxX60Qh_519 = arcDec_0_sysvq0asl((&(*destX60Qh_518).r_00));
                  if  (X60QxX60Qh_519) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_518).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_518);}
                  ;}
                ;
                returnLabelX60Qh_520: ;}}
            returnLabelX60Qh_517: ;}}
        exc_0_sysvq0asl = X60QexitExc_92;
        return result_13;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_137 = expit_0_spe7ko8lg(X60Qx_136.fld_1);
      if  (X60Qx_137.fld_0) {
        result_13.fld_0 = X60Qx_137.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_523 = X60Qx_137.fld_1;
              {
                if  (destX60Qh_523) {
                  NB8 X60QxX60Qh_524 = arcDec_0_sysvq0asl((&(*destX60Qh_523).r_00));
                  if  (X60QxX60Qh_524) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_523).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_523);}
                  ;}
                ;
                returnLabelX60Qh_525: ;}}
            returnLabelX60Qh_522: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_528 = X60Qx_136.fld_1;
              {
                if  (destX60Qh_528) {
                  NB8 X60QxX60Qh_529 = arcDec_0_sysvq0asl((&(*destX60Qh_528).r_00));
                  if  (X60QxX60Qh_529) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_528).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_528);}
                  ;}
                ;
                returnLabelX60Qh_530: ;}}
            returnLabelX60Qh_527: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_533 = X60Qx_134.fld_1;
              {
                if  (destX60Qh_533) {
                  NB8 X60QxX60Qh_534 = arcDec_0_sysvq0asl((&(*destX60Qh_533).r_00));
                  if  (X60QxX60Qh_534) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_533).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_533);}
                  ;}
                ;
                returnLabelX60Qh_535: ;}}
            returnLabelX60Qh_532: ;}}
        {
          {
            if  (X60Qx_132) {
              NB8 X60QxX60Qh_537 = arcDec_0_sysvq0asl((&(*X60Qx_132).r_00));
              if  (X60QxX60Qh_537) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_132).d_00);
                deallocFixed_0_sysvq0asl(X60Qx_132);}
              ;}
            ;
            returnLabelX60Qh_538: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_541 = z_2.fld_1;
              {
                if  (destX60Qh_541) {
                  NB8 X60QxX60Qh_542 = arcDec_0_sysvq0asl((&(*destX60Qh_541).r_00));
                  if  (X60QxX60Qh_542) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_541).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_541);}
                  ;}
                ;
                returnLabelX60Qh_543: ;}}
            returnLabelX60Qh_540: ;}}
        exc_0_sysvq0asl = X60QexitExc_93;
        return result_13;}
      ;
      X60Qx_132 = X60Qx_137.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_544 = (&X60Qx_137.fld_1);
        {
          (*destX60Qh_544) = NIM_NIL;
          returnLabelX60Qh_545: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_548 = X60Qx_137.fld_1;
            {
              if  (destX60Qh_548) {
                NB8 X60QxX60Qh_549 = arcDec_0_sysvq0asl((&(*destX60Qh_548).r_00));
                if  (X60QxX60Qh_549) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_548).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_548);}
                ;}
              ;
              returnLabelX60Qh_550: ;}}
          returnLabelX60Qh_547: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_553 = X60Qx_136.fld_1;
            {
              if  (destX60Qh_553) {
                NB8 X60QxX60Qh_554 = arcDec_0_sysvq0asl((&(*destX60Qh_553).r_00));
                if  (X60QxX60Qh_554) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_553).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_553);}
                ;}
              ;
              returnLabelX60Qh_555: ;}}
          returnLabelX60Qh_552: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_558 = X60Qx_134.fld_1;
            {
              if  (destX60Qh_558) {
                NB8 X60QxX60Qh_559 = arcDec_0_sysvq0asl((&(*destX60Qh_558).r_00));
                if  (X60QxX60Qh_559) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_558).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_558);}
                ;}
              ;
              returnLabelX60Qh_560: ;}}
          returnLabelX60Qh_557: ;}}}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_138 = softmax_0_spe7ko8lg(z_2.fld_1, IL64(1));
      if  (X60Qx_138.fld_0) {
        result_13.fld_0 = X60Qx_138.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_563 = X60Qx_138.fld_1;
              {
                if  (destX60Qh_563) {
                  NB8 X60QxX60Qh_564 = arcDec_0_sysvq0asl((&(*destX60Qh_563).r_00));
                  if  (X60QxX60Qh_564) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_563).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_563);}
                  ;}
                ;
                returnLabelX60Qh_565: ;}}
            returnLabelX60Qh_562: ;}}
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_132);
        {
          {
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_2.fld_1);
            returnLabelX60Qh_567: ;}}
        exc_0_sysvq0asl = X60QexitExc_94;
        return result_13;}
      ;
      X60Qx_132 = X60Qx_138.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_568 = (&X60Qx_138.fld_1);
        {
          (*destX60Qh_568) = NIM_NIL;
          returnLabelX60Qh_569: ;}}
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_138);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_33 = (&result_13.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_33));
  (*X60Qlhs_33) = X60Qx_132;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_2);
  exc_0_sysvq0asl = X60QexitExc_95;
  return result_13;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predictLogProba_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_14;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_572 = (&(*(&result_14)).fld_1);
        {
          (*destX60Qh_572) = NIM_NIL;
          returnLabelX60Qh_573: ;}}
      returnLabelX60Qh_571: ;}}
  result_14.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm z_3 = scores_0_logcha8zn1((&(*m_6)), X_7);
  if  (z_3.fld_0) {
    result_14.fld_0 = z_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_576 = z_3.fld_1;
          {
            if  (destX60Qh_576) {
              NB8 X60QxX60Qh_577 = arcDec_0_sysvq0asl((&(*destX60Qh_576).r_00));
              if  (X60QxX60Qh_577) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_576).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_576);}
              ;}
            ;
            returnLabelX60Qh_578: ;}}
        returnLabelX60Qh_575: ;}}
    exc_0_sysvq0asl = X60QexitExc_96;
    return result_14;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_139;
  {
    {
      (*(&X60Qx_139)) = NIM_NIL;
      returnLabelX60Qh_580: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_140;
  {
    FittedLogisticRegression_0_logcha8zn1* mX60Qh_581 = (&(*m_6));
    {
      X60Qx_140.fld_0 = IL64(0);
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_583 = shape_0_bachjlq201((*mX60Qh_581).classes_0);
      NI64* X60QxX60Qh_584;
      {
        {
          if  ((!(IL64(0) < (*(&X60QxX60Qh_583)).len_0))) {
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
              X60QxX60Qh_584 = (&(*(&(*(&X60QxX60Qh_583)))).data_0[IL64(0)]);
              returnLabelX60Qh_594: ;}}
          returnLabelX60Qh_590: ;}}
      X60Qx_140.fld_1 = ((*X60QxX60Qh_584) == IL64(2));
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_585 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60QxX60Qh_583);
      exc_0_sysvq0asl = X60QexitExcX60Qh_585;
      returnLabelX60Qh_586: ;}}
  if  (X60Qx_140.fld_0) {
    result_14.fld_0 = X60Qx_140.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        if  (X60Qx_139) {
          NB8 X60QxX60Qh_596 = arcDec_0_sysvq0asl((&(*X60Qx_139).r_00));
          if  (X60QxX60Qh_596) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_139).d_00);
            deallocFixed_0_sysvq0asl(X60Qx_139);}
          ;}
        ;
        returnLabelX60Qh_597: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_600 = z_3.fld_1;
          {
            if  (destX60Qh_600) {
              NB8 X60QxX60Qh_601 = arcDec_0_sysvq0asl((&(*destX60Qh_600).r_00));
              if  (X60QxX60Qh_601) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_600).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_600);}
              ;}
            ;
            returnLabelX60Qh_602: ;}}
        returnLabelX60Qh_599: ;}}
    exc_0_sysvq0asl = X60QexitExc_97;
    return result_14;}
  ;
  if  (X60Qx_140.fld_1) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_141 = minusQ_7_opeox9hqg(z_3.fld_1);
      if  (X60Qx_141.fld_0) {
        result_14.fld_0 = X60Qx_141.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_605 = X60Qx_141.fld_1;
              {
                if  (destX60Qh_605) {
                  NB8 X60QxX60Qh_606 = arcDec_0_sysvq0asl((&(*destX60Qh_605).r_00));
                  if  (X60QxX60Qh_606) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_605).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_605);}
                  ;}
                ;
                returnLabelX60Qh_607: ;}}
            returnLabelX60Qh_604: ;}}
        {
          {
            if  (X60Qx_139) {
              NB8 X60QxX60Qh_609 = arcDec_0_sysvq0asl((&(*X60Qx_139).r_00));
              if  (X60QxX60Qh_609) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_139).d_00);
                deallocFixed_0_sysvq0asl(X60Qx_139);}
              ;}
            ;
            returnLabelX60Qh_610: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_613 = z_3.fld_1;
              {
                if  (destX60Qh_613) {
                  NB8 X60QxX60Qh_614 = arcDec_0_sysvq0asl((&(*destX60Qh_613).r_00));
                  if  (X60QxX60Qh_614) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_613).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_613);}
                  ;}
                ;
                returnLabelX60Qh_615: ;}}
            returnLabelX60Qh_612: ;}}
        exc_0_sysvq0asl = X60QexitExc_98;
        return result_14;}
      ;
      X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
        .a = {
          X60Qx_141.fld_1, z_3.fld_1}}
      ;
      openArray_0_Ilo3aqy1_ans73xenm X60Qx_142;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60Qx_142 = (openArray_0_Ilo3aqy1_ans73xenm){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60Qx_142 = (openArray_0_Ilo3aqy1_ans73xenm){
                .a_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)(&(*(&X60QconstRefTemp_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_618: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_143 = concat_0_funtz6gny(X60Qx_142, IL64(1));
      if  (X60Qx_143.fld_0) {
        result_14.fld_0 = X60Qx_143.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_621 = X60Qx_143.fld_1;
              {
                if  (destX60Qh_621) {
                  NB8 X60QxX60Qh_622 = arcDec_0_sysvq0asl((&(*destX60Qh_621).r_00));
                  if  (X60QxX60Qh_622) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_621).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_621);}
                  ;}
                ;
                returnLabelX60Qh_623: ;}}
            returnLabelX60Qh_620: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_626 = X60Qx_141.fld_1;
              {
                if  (destX60Qh_626) {
                  NB8 X60QxX60Qh_627 = arcDec_0_sysvq0asl((&(*destX60Qh_626).r_00));
                  if  (X60QxX60Qh_627) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_626).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_626);}
                  ;}
                ;
                returnLabelX60Qh_628: ;}}
            returnLabelX60Qh_625: ;}}
        {
          {
            if  (X60Qx_139) {
              NB8 X60QxX60Qh_630 = arcDec_0_sysvq0asl((&(*X60Qx_139).r_00));
              if  (X60QxX60Qh_630) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_139).d_00);
                deallocFixed_0_sysvq0asl(X60Qx_139);}
              ;}
            ;
            returnLabelX60Qh_631: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_634 = z_3.fld_1;
              {
                if  (destX60Qh_634) {
                  NB8 X60QxX60Qh_635 = arcDec_0_sysvq0asl((&(*destX60Qh_634).r_00));
                  if  (X60QxX60Qh_635) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_634).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_634);}
                  ;}
                ;
                returnLabelX60Qh_636: ;}}
            returnLabelX60Qh_633: ;}}
        exc_0_sysvq0asl = X60QexitExc_99;
        return result_14;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_144 = logExpit_0_spe7ko8lg(X60Qx_143.fld_1);
      if  (X60Qx_144.fld_0) {
        result_14.fld_0 = X60Qx_144.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_639 = X60Qx_144.fld_1;
              {
                if  (destX60Qh_639) {
                  NB8 X60QxX60Qh_640 = arcDec_0_sysvq0asl((&(*destX60Qh_639).r_00));
                  if  (X60QxX60Qh_640) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_639).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_639);}
                  ;}
                ;
                returnLabelX60Qh_641: ;}}
            returnLabelX60Qh_638: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_644 = X60Qx_143.fld_1;
              {
                if  (destX60Qh_644) {
                  NB8 X60QxX60Qh_645 = arcDec_0_sysvq0asl((&(*destX60Qh_644).r_00));
                  if  (X60QxX60Qh_645) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_644).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_644);}
                  ;}
                ;
                returnLabelX60Qh_646: ;}}
            returnLabelX60Qh_643: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_649 = X60Qx_141.fld_1;
              {
                if  (destX60Qh_649) {
                  NB8 X60QxX60Qh_650 = arcDec_0_sysvq0asl((&(*destX60Qh_649).r_00));
                  if  (X60QxX60Qh_650) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_649).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_649);}
                  ;}
                ;
                returnLabelX60Qh_651: ;}}
            returnLabelX60Qh_648: ;}}
        {
          {
            if  (X60Qx_139) {
              NB8 X60QxX60Qh_653 = arcDec_0_sysvq0asl((&(*X60Qx_139).r_00));
              if  (X60QxX60Qh_653) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_139).d_00);
                deallocFixed_0_sysvq0asl(X60Qx_139);}
              ;}
            ;
            returnLabelX60Qh_654: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_657 = z_3.fld_1;
              {
                if  (destX60Qh_657) {
                  NB8 X60QxX60Qh_658 = arcDec_0_sysvq0asl((&(*destX60Qh_657).r_00));
                  if  (X60QxX60Qh_658) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_657).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_657);}
                  ;}
                ;
                returnLabelX60Qh_659: ;}}
            returnLabelX60Qh_656: ;}}
        exc_0_sysvq0asl = X60QexitExc_100;
        return result_14;}
      ;
      X60Qx_139 = X60Qx_144.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_660 = (&X60Qx_144.fld_1);
        {
          (*destX60Qh_660) = NIM_NIL;
          returnLabelX60Qh_661: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_664 = X60Qx_144.fld_1;
            {
              if  (destX60Qh_664) {
                NB8 X60QxX60Qh_665 = arcDec_0_sysvq0asl((&(*destX60Qh_664).r_00));
                if  (X60QxX60Qh_665) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_664).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_664);}
                ;}
              ;
              returnLabelX60Qh_666: ;}}
          returnLabelX60Qh_663: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_669 = X60Qx_143.fld_1;
            {
              if  (destX60Qh_669) {
                NB8 X60QxX60Qh_670 = arcDec_0_sysvq0asl((&(*destX60Qh_669).r_00));
                if  (X60QxX60Qh_670) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_669).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_669);}
                ;}
              ;
              returnLabelX60Qh_671: ;}}
          returnLabelX60Qh_668: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_674 = X60Qx_141.fld_1;
            {
              if  (destX60Qh_674) {
                NB8 X60QxX60Qh_675 = arcDec_0_sysvq0asl((&(*destX60Qh_674).r_00));
                if  (X60QxX60Qh_675) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_674).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_674);}
                ;}
              ;
              returnLabelX60Qh_676: ;}}
          returnLabelX60Qh_673: ;}}}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_145 = logsumexp_0_spe7ko8lg(z_3.fld_1, IL64(1), NIM_TRUE);
      if  (X60Qx_145.fld_0) {
        result_14.fld_0 = X60Qx_145.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_679 = X60Qx_145.fld_1;
              {
                if  (destX60Qh_679) {
                  NB8 X60QxX60Qh_680 = arcDec_0_sysvq0asl((&(*destX60Qh_679).r_00));
                  if  (X60QxX60Qh_680) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_679).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_679);}
                  ;}
                ;
                returnLabelX60Qh_681: ;}}
            returnLabelX60Qh_678: ;}}
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_139);
        {
          {
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_3.fld_1);
            returnLabelX60Qh_683: ;}}
        exc_0_sysvq0asl = X60QexitExc_101;
        return result_14;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_34 = z_3.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_684 = (&z_3.fld_1);
        {
          (*destX60Qh_684) = NIM_NIL;
          returnLabelX60Qh_685: ;}}
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_35 = X60Qx_145.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_145.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_146 = minusQ_0_opeox9hqg(X60Qtmp_34, X60Qtmp_35);
      if  (X60Qx_146.fld_0) {
        result_14.fld_0 = X60Qx_146.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_146);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_145);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_139);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_3);
        exc_0_sysvq0asl = X60QexitExc_102;
        return result_14;}
      ;
      X60Qx_139 = X60Qx_146.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((&X60Qx_146.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_146);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qx_145);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_14.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1((*X60Qlhs_36));
  (*X60Qlhs_36) = X60Qx_139;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(z_3);
  exc_0_sysvq0asl = X60QexitExc_103;
  return result_14;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm score_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_15;
  result_15.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm answers_0 = predict_0_logcha8zn1((&(*m_7)), X_8);
  if  (answers_0.fld_0) {
    result_15.fld_0 = answers_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_688 = answers_0.fld_1;
          {
            if  (destX60Qh_688) {
              NB8 X60QxX60Qh_689 = arcDec_0_sysvq0asl((&(*destX60Qh_688).r_00));
              if  (X60QxX60Qh_689) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_688).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_688);}
              ;}
            ;
            returnLabelX60Qh_690: ;}}
        returnLabelX60Qh_687: ;}}
    exc_0_sysvq0asl = X60QexitExc_104;
    return result_15;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_147 = shape_0_bachjlq201(answers_0.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_148 = shape_0_bachjlq201(y_1);
  NB8 X60Qx_149;
  {
    seq_0_Iotb7mc_alg6wab0a xX60Qh_691 = X60Qx_147;
    seq_0_Iotb7mc_alg6wab0a yX60Qh_692 = X60Qx_148;
    {
      NB8 resultX60Qh_693;
      if  ((!(xX60Qh_691.len_0 == yX60Qh_692.len_0))) {
        {
          X60Qx_149 = NIM_FALSE;
          goto returnLabelX60Qh_702;}}
      ;
      NI64* X60QxX60Qh_694;
      {
        {
          X60QxX60Qh_694 = yX60Qh_692.data_0;
          returnLabelX60Qh_705: ;}}
      NI64* X60QxX60Qh_695;
      {
        {
          X60QxX60Qh_695 = xX60Qh_691.data_0;
          returnLabelX60Qh_708: ;}}
      if  (X60QxX60Qh_694 == X60QxX60Qh_695) {
        {
          X60Qx_149 = NIM_TRUE;
          goto returnLabelX60Qh_702;}}
      ;
      {
        NI64 X60QlfX60Qh_696 = IL64(0);
        NI64 X60QiiX60Qh_697 = X60QlfX60Qh_696;
        if  (X60QiiX60Qh_697 < xX60Qh_691.len_0) {
          while  (NIM_TRUE) {
            {
              {
                NI64* X60QiiX60Qh_698;
                {
                  {
                    X60QiiX60Qh_698 = (&(*(&xX60Qh_691)).data_0[X60QiiX60Qh_697]);
                    returnLabelX60Qh_712: ;}}
                NI64* X60QiiX60Qh_699;
                {
                  {
                    X60QiiX60Qh_699 = (&(*(&yX60Qh_692)).data_0[X60QiiX60Qh_697]);
                    returnLabelX60Qh_716: ;}}
                if  ((!((*X60QiiX60Qh_698) == (*X60QiiX60Qh_699)))) {
                  {
                    X60Qx_149 = NIM_FALSE;
                    goto returnLabelX60Qh_702;}}
                ;}
              X60QiiX60Qh_697 = ((NI64)(X60QiiX60Qh_697 + IL64(1)));}
            if (!(X60QiiX60Qh_697 < xX60Qh_691.len_0)) break;}}
        ;
        X60QiiX60Qh_700: ;}
      XC2QXB4QlxX60Qh_701: ;
      X60Qx_149 = NIM_TRUE;
      returnLabelX60Qh_702: ;}}
  if  ((!X60Qx_149)) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_150 = shape_0_bachjlq201(X_8);
      NI64* X60Qx_151;
      {
        {
          if  ((!(IL64(0) < (*(&X60Qx_150)).len_0))) {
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
              X60Qx_151 = (&(*(&(*(&X60Qx_150)))).data_0[IL64(0)]);
              returnLabelX60Qh_724: ;}}
          returnLabelX60Qh_720: ;}}
      string_0_sysvq0asl X60Qdc_11;
      {
        NI64 xX60Qh_725 = (*X60Qx_151);
        {
          nimStrWasMoved((&X60Qdc_11));
          X60Qdc_11 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_11), xX60Qh_725);
          returnLabelX60Qh_727: ;}}
      seq_0_Iotb7mc_alg6wab0a X60Qx_152 = shape_0_bachjlq201(y_1);
      string_0_sysvq0asl X60Qdc_12;
      {
        seq_0_Iotb7mc_alg6wab0a xX60Qh_728 = X60Qx_152;
        {
          nimStrWasMoved((&X60Qdc_12));
          openArray_0_Ij9i6zj_alg6wab0a X60QxX60Qh_730;
          {
            {
              NI64* X60QxX60Qh_734;
              {
                {
                  X60QxX60Qh_734 = (*(&xX60Qh_728)).data_0;
                  returnLabelX60Qh_738: ;}}
              X60QxX60Qh_730 = (openArray_0_Ij9i6zj_alg6wab0a){
                .a_0 = X60QxX60Qh_734, .len_0 = (*(&xX60Qh_728)).len_0}
              ;
              returnLabelX60Qh_735: ;}}
          X60Qdc_12 = collectionToString_0_Irkicjn_elef3abwb1(X60QxX60Qh_730, (string_0_sysvq0asl){
            .bytes_0 = 5980162ull, .more_0 = NIM_NIL}
          , (string_0_sysvq0asl){
            .bytes_0 = 23809ull, .more_0 = NIM_NIL}
          );
          returnLabelX60Qh_731: ;}}
      NI64 X60Qx_153 = len_4_sysvq0asl(X60Qdc_11);
      NI64 X60Qx_154 = len_4_sysvq0asl(X60Qdc_12);
      string_0_sysvq0asl X60Qdc_13 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_153 + X60Qx_154)) + IL64(33))));
      add_2_sysvq0asl((&X60Qdc_13), (string_0_sysvq0asl){
        .bytes_0 = 9134061450713094ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_13), X60Qdc_11);
      add_2_sysvq0asl((&X60Qdc_13), (string_0_sysvq0asl){
        .bytes_0 = 2318354864997015806ull, .more_0 = (&strlit_0_I12042413506930716234_logcha8zn1)}
      );
      add_2_sysvq0asl((&X60Qdc_13), X60Qdc_12);
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_13);
      if  (X60QcanRaise_0) {
        result_15.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_13);
        nimStrDestroy(X60Qdc_12);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_152);
        nimStrDestroy(X60Qdc_11);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_150);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_148);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_147);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_741 = answers_0.fld_1;
              {
                if  (destX60Qh_741) {
                  NB8 X60QxX60Qh_742 = arcDec_0_sysvq0asl((&(*destX60Qh_741).r_00));
                  if  (X60QxX60Qh_742) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_741).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_741);}
                  ;}
                ;
                returnLabelX60Qh_743: ;}}
            returnLabelX60Qh_740: ;}}
        exc_0_sysvq0asl = X60QexitExc_105;
        return result_15;}
      ;
      nimStrDestroy(X60Qdc_13);
      nimStrDestroy(X60Qdc_12);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_152);
      nimStrDestroy(X60Qdc_11);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_150);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_155 = eqQ_0_opeox9hqg(answers_0.fld_1, y_1);
  if  (X60Qx_155.fld_0) {
    result_15.fld_0 = X60Qx_155.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_746 = X60Qx_155.fld_1;
          {
            if  (destX60Qh_746) {
              NB8 X60QxX60Qh_747 = arcDec_0_sysvq0asl((&(*destX60Qh_746).r_00));
              if  (X60QxX60Qh_747) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_746).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_746);}
              ;}
            ;
            returnLabelX60Qh_748: ;}}
        returnLabelX60Qh_745: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_148);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_147);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_751 = answers_0.fld_1;
          {
            if  (destX60Qh_751) {
              NB8 X60QxX60Qh_752 = arcDec_0_sysvq0asl((&(*destX60Qh_751).r_00));
              if  (X60QxX60Qh_752) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_751).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_751);}
              ;}
            ;
            returnLabelX60Qh_753: ;}}
        returnLabelX60Qh_750: ;}}
    exc_0_sysvq0asl = X60QexitExc_106;
    return result_15;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_156 = mean_0_funtz6gny(X60Qx_155.fld_1, NIM_FALSE);
  if  (X60Qx_156.fld_0) {
    result_15.fld_0 = X60Qx_156.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_756 = X60Qx_156.fld_1;
          {
            if  (destX60Qh_756) {
              NB8 X60QxX60Qh_757 = arcDec_0_sysvq0asl((&(*destX60Qh_756).r_00));
              if  (X60QxX60Qh_757) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_756).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_756);}
              ;}
            ;
            returnLabelX60Qh_758: ;}}
        returnLabelX60Qh_755: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_761 = X60Qx_155.fld_1;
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
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_148);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_147);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_766 = answers_0.fld_1;
          {
            if  (destX60Qh_766) {
              NB8 X60QxX60Qh_767 = arcDec_0_sysvq0asl((&(*destX60Qh_766).r_00));
              if  (X60QxX60Qh_767) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_766).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_766);}
              ;}
            ;
            returnLabelX60Qh_768: ;}}
        returnLabelX60Qh_765: ;}}
    exc_0_sysvq0asl = X60QexitExc_107;
    return result_15;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60QcanRaise_1 = toFloat_0_funtz6gny(X60Qx_156.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_15.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_771 = X60Qx_156.fld_1;
          {
            if  (destX60Qh_771) {
              NB8 X60QxX60Qh_772 = arcDec_0_sysvq0asl((&(*destX60Qh_771).r_00));
              if  (X60QxX60Qh_772) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_771).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_771);}
              ;}
            ;
            returnLabelX60Qh_773: ;}}
        returnLabelX60Qh_770: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_776 = X60Qx_155.fld_1;
          {
            if  (destX60Qh_776) {
              NB8 X60QxX60Qh_777 = arcDec_0_sysvq0asl((&(*destX60Qh_776).r_00));
              if  (X60QxX60Qh_777) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_776).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_776);}
              ;}
            ;
            returnLabelX60Qh_778: ;}}
        returnLabelX60Qh_775: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_148);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_147);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_781 = answers_0.fld_1;
          {
            if  (destX60Qh_781) {
              NB8 X60QxX60Qh_782 = arcDec_0_sysvq0asl((&(*destX60Qh_781).r_00));
              if  (X60QxX60Qh_782) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_781).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_781);}
              ;}
            ;
            returnLabelX60Qh_783: ;}}
        returnLabelX60Qh_780: ;}}
    exc_0_sysvq0asl = X60QexitExc_108;
    return result_15;}
  ;
  result_15.fld_1 = X60QcanRaise_1.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_786 = X60Qx_156.fld_1;
        {
          if  (destX60Qh_786) {
            NB8 X60QxX60Qh_787 = arcDec_0_sysvq0asl((&(*destX60Qh_786).r_00));
            if  (X60QxX60Qh_787) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_786).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_786);}
            ;}
          ;
          returnLabelX60Qh_788: ;}}
      returnLabelX60Qh_785: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_791 = X60Qx_155.fld_1;
        {
          if  (destX60Qh_791) {
            NB8 X60QxX60Qh_792 = arcDec_0_sysvq0asl((&(*destX60Qh_791).r_00));
            if  (X60QxX60Qh_792) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_791).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_791);}
            ;}
          ;
          returnLabelX60Qh_793: ;}}
      returnLabelX60Qh_790: ;}}
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_148);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_147);
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_796 = answers_0.fld_1;
        {
          if  (destX60Qh_796) {
            NB8 X60QxX60Qh_797 = arcDec_0_sysvq0asl((&(*destX60Qh_796).r_00));
            if  (X60QxX60Qh_797) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_796).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_796);}
            ;}
          ;
          returnLabelX60Qh_798: ;}}
      returnLabelX60Qh_795: ;}}
  exc_0_sysvq0asl = X60QexitExc_109;
  return result_15;}
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iatvttu1_logcha8zn1(X60Qt_0_IAarrayAiS64ZS2_ans73xenm* x_13){
  openArray_0_Ij9i6zj_alg6wab0a result_36;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_36 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_36 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_13))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_36;}
void eQdestroyQ_SX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_884 = (*dest_0).intercept_0;
    {
      if  (destX60Qh_884) {
        NB8 X60QxX60Qh_885 = arcDec_0_sysvq0asl((&(*destX60Qh_884).r_00));
        if  (X60QxX60Qh_885) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_884).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_884);}
        ;}
      ;
      returnLabelX60Qh_886: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_887 = (*dest_0).coef_0;
    {
      if  (destX60Qh_887) {
        NB8 X60QxX60Qh_888 = arcDec_0_sysvq0asl((&(*destX60Qh_887).r_00));
        if  (X60QxX60Qh_888) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_887).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_887);}
        ;}
      ;
      returnLabelX60Qh_889: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_890 = (*dest_0).classes_0;
    {
      if  (destX60Qh_890) {
        NB8 X60QxX60Qh_891 = arcDec_0_sysvq0asl((&(*destX60Qh_890).r_00));
        if  (X60QxX60Qh_891) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_890).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_890);}
        ;}
      ;
      returnLabelX60Qh_892: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_177 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_177) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_950 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_950) = NIM_NIL;
      returnLabelX60Qh_951: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_logcha8zn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_952 = dest_0.fld_1;
    {
      if  (destX60Qh_952) {
        NB8 X60QxX60Qh_953 = arcDec_0_sysvq0asl((&(*destX60Qh_952).r_00));
        if  (X60QxX60Qh_953) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_952).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_952);}
        ;}
      ;
      returnLabelX60Qh_954: ;}}}
void eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_955 = (&(*dest_0).fld_0);
    {
      (*destX60Qh_955) = NIM_NIL;
      returnLabelX60Qh_956: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_957 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_957) = NIM_NIL;
      returnLabelX60Qh_958: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_logcha8zn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_959 = dest_0.fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_961 = destX60Qh_959.fld_0;
        {
          if  (destX60Qh_961) {
            NB8 X60QxX60Qh_962 = arcDec_0_sysvq0asl((&(*destX60Qh_961).r_00));
            if  (X60QxX60Qh_962) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_961).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_961);}
            ;}
          ;
          returnLabelX60Qh_963: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_964 = destX60Qh_959.fld_1;
        {
          if  (destX60Qh_964) {
            NB8 X60QxX60Qh_965 = arcDec_0_sysvq0asl((&(*destX60Qh_964).r_00));
            if  (X60QxX60Qh_965) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_964).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_964);}
            ;}
          ;
          returnLabelX60Qh_966: ;}}
      returnLabelX60Qh_960: ;}}}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_logcha8zn1(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_967 = dest_0.fld_0;
    {
      if  (destX60Qh_967) {
        NB8 X60QxX60Qh_968 = arcDec_0_sysvq0asl((&(*destX60Qh_967).r_00));
        if  (X60QxX60Qh_968) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_967).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_967);}
        ;}
      ;
      returnLabelX60Qh_969: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_970 = dest_0.fld_1;
    {
      if  (destX60Qh_970) {
        NB8 X60QxX60Qh_971 = arcDec_0_sysvq0asl((&(*destX60Qh_970).r_00));
        if  (X60QxX60Qh_971) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_970).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_970);}
        ;}
      ;
      returnLabelX60Qh_972: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_logcha8zn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0){
  eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*dest_0).fld_1));}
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
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3){
  HSlice_0_I6e0t4q1_ans73xenm result_25;
  result_25 = (HSlice_0_I6e0t4q1_ans73xenm){
    .a_0 = a_13, .b_0 = b_3}
  ;
  return result_25;}
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6){
  openArray_0_Iud7g38_ans73xenm result_27;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_27 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_27 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = ((Index_0_braz3ue8c*)(&(*x_6))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_27;}
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I83u3f8_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm* x_7){
  openArray_0_Ilo3aqy1_ans73xenm result_32;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_32 = (openArray_0_Ilo3aqy1_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_32 = (openArray_0_Ilo3aqy1_ans73xenm){
        .a_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)(&(*x_7))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_32;}
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I55vxv1_elef3abwb1(X60Qt_0_IAarrayAiS64ZS1_ans73xenm* x_27){
  openArray_0_Ij9i6zj_alg6wab0a result_58;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_58 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_58 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_27))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_58;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
