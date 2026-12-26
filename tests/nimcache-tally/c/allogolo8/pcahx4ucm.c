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
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef NU8 SvdSolver_0_pcahx4ucm;

#define autoSolver_0_pcahx4ucm ((NU8)IL64(0))
#define fullSvd_0_pcahx4ucm ((NU8)IL64(1))
#define covarianceEigh_0_pcahx4ucm ((NU8)IL64(2))
typedef struct PCA_0_pcahx4ucm{
  NI64 nComponents_0;
  NF64 share_0;
  NB8 whiten_0;
  SvdSolver_0_pcahx4ucm svdSolver_0;}
PCA_0_pcahx4ucm;
typedef struct FittedPCA_0_pcahx4ucm{
  PCA_0_pcahx4ucm settings_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* components_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* explainedVariance_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* explainedVarianceRatio_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* singularValues_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* mean_0;
  NF64 noiseVariance_0;
  NI64 nComponents_0;
  SvdSolver_0_pcahx4ucm svdSolver_0;}
FittedPCA_0_pcahx4ucm;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm{
  ErrorCode_0_sysvq0asl fld_0;
  FittedPCA_0_pcahx4ucm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm;
typedef struct X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm{
  NI64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_2;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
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
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm{
  Index_0_braz3ue8c a[IL64(1)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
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
typedef struct FloatInfo_0_limlgyv5e1{
  DType_0_dtyez3dct1 dtype_0;
  NI64 bits_0;
  NF64 eps_0;
  NF64 max_0;
  NF64 min_0;
  NF64 smallestNormal_0;}
FloatInfo_0_limlgyv5e1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  FloatInfo_0_limlgyv5e1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8;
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
void eQdestroyQ_SX46ittedX50X43X41X2e0X2epcahx4ucm_0_pcahx4ucm(FittedPCA_0_pcahx4ucm* dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_pcahx4ucm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argmax_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_172, NI64 axis_49, NB8 keepdims_42);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm takeAlongAxis_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_168, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* indices_3, NI64 axis_47);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sign_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm checkedRows_0_cheybldiy1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0, NI64 columns_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_136, NI64 axis_24, NB8 keepdims_27);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 svd_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NB8 fullMatrices_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_41, NI64 x2_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_23, NF64 x2_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm T_5_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_95);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm outer_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_3_opeox9hqg(NF64 x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm eigh_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm flip_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_98);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_92, NF64 x2_92);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, NF64 x2_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sqrt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm flip_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_99, NI64 axis_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cumulativeSum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_149, NB8 includeInitial_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_61, NF64 x2_61);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm countNonzero_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_145, NB8 keepdims_36);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 toInt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_89);
extern NI64 before_0_braz3ue8c(NI64 last_0);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
extern Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern Index_0_braz3ue8c startingAt_0_braz3ue8c(NI64 first_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_135, NB8 keepdims_26);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 finfo_0_limlgyv5e1(DType_0_dtyez3dct1 dtype_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
LongString_0_sysvq0asl const strlit_0_I2161163906682473784_pcahx4ucm = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "X has one row, and one point has no spread"}
;
LongString_0_sysvq0asl const strlit_0_I1034654966897891569_pcahx4ucm = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "nComponents is "}
;
LongString_0_sysvq0asl const strlit_0_I3972304969779990218_pcahx4ucm = {
  .fullLen_0 = IL64(28), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", and must be between 1 and "}
;
LongString_0_sysvq0asl const strlit_0_I3986682022884070500_pcahx4ucm = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", or 0 for all"}
;
LongString_0_sysvq0asl const strlit_0_I585643192081626272_pcahx4ucm = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "share is "}
;
LongString_0_sysvq0asl const strlit_0_I3167100229020796522_pcahx4ucm = {
  .fullLen_0 = IL64(29), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", and must be between 0 and 1"}
;
PCA_0_pcahx4ucm pca_1_pcahx4ucm(NI64 nComponents_0, NB8 whiten_0, SvdSolver_0_pcahx4ucm svdSolver_0){
  PCA_0_pcahx4ucm result_0;
  result_0 = (PCA_0_pcahx4ucm){
    .nComponents_0 = nComponents_0, .share_0 = 0.0, .whiten_0 = whiten_0, .svdSolver_0 = svdSolver_0}
  ;
  return result_0;}
PCA_0_pcahx4ucm pca_2_pcahx4ucm(NF64 share_0, NB8 whiten_1, SvdSolver_0_pcahx4ucm svdSolver_1){
  PCA_0_pcahx4ucm result_1;
  result_1 = (PCA_0_pcahx4ucm){
    .nComponents_0 = IL64(0), .share_0 = share_0, .whiten_0 = whiten_1, .svdSolver_0 = svdSolver_1}
  ;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pointed_0_pcahx4ucm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* directions_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&result_2));
  result_2.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_0 = abs_0_funtz6gny(directions_0);
  if  (X60Qx_0.fld_0) {
    result_2.fld_0 = X60Qx_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm largest_0 = argmax_1_funtz6gny(X60Qx_0.fld_1, IL64(1), NIM_TRUE);
  if  (largest_0.fld_0) {
    result_2.fld_0 = largest_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(largest_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_1 = takeAlongAxis_0_funtz6gny(directions_0, largest_0.fld_1, IL64(1));
  if  (X60Qx_1.fld_0) {
    result_2.fld_0 = X60Qx_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(largest_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_2 = sign_0_funtz6gny(X60Qx_1.fld_1);
  if  (X60Qx_2.fld_0) {
    result_2.fld_0 = X60Qx_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(largest_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_0 = X60Qx_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60Qx_2.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = starQ_0_opeox9hqg(X60Qxc_0, X60Qtmp_0);
  if  (X60QcanRaise_0.fld_0) {
    result_2.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(largest_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_1 = (&result_2.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((*X60Qlhs_1));
  (*X60Qlhs_1) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(largest_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_0);
  exc_0_sysvq0asl = X60QexitExc_5;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm fit_0_pcahx4ucm(PCA_0_pcahx4ucm s_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm result_3;
  {
    {
      {
        FittedPCA_0_pcahx4ucm* destX60Qh_3 = (&(*(&result_3)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_5 = (&(*destX60Qh_3).components_0);
            {
              (*destX60Qh_5) = NIM_NIL;
              returnLabelX60Qh_6: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_7 = (&(*destX60Qh_3).explainedVariance_0);
            {
              (*destX60Qh_7) = NIM_NIL;
              returnLabelX60Qh_8: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_9 = (&(*destX60Qh_3).explainedVarianceRatio_0);
            {
              (*destX60Qh_9) = NIM_NIL;
              returnLabelX60Qh_10: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_11 = (&(*destX60Qh_3).singularValues_0);
            {
              (*destX60Qh_11) = NIM_NIL;
              returnLabelX60Qh_12: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_13 = (&(*destX60Qh_3).mean_0);
            {
              (*destX60Qh_13) = NIM_NIL;
              returnLabelX60Qh_14: ;}}
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_3.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rows_0 = checkedRows_0_cheybldiy1(X_0, IL64(-1));
  if  (rows_0.fld_0) {
    result_3.fld_0 = rows_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_17 = rows_0.fld_1;
          {
            if  (destX60Qh_17) {
              NB8 X60QxX60Qh_18 = arcDec_0_sysvq0asl((&(*destX60Qh_17).r_00));
              if  (X60QxX60Qh_18) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_17).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_17);}
              ;}
            ;
            returnLabelX60Qh_19: ;}}
        returnLabelX60Qh_16: ;}}
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_3;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_3 = shape_0_bachjlq201(X_0);
  NI64* X60Qx_4;
  {
    {
      if  ((!(IL64(0) < (*(&X60Qx_3)).len_0))) {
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
          X60Qx_4 = (&(*(&(*(&X60Qx_3)))).data_0[IL64(0)]);
          returnLabelX60Qh_27: ;}}
      returnLabelX60Qh_23: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_5 = shape_0_bachjlq201(X_0);
  NI64* X60Qx_6;
  {
    {
      if  ((!(IL64(1) < (*(&X60Qx_5)).len_0))) {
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
          X60Qx_6 = (&(*(&(*(&X60Qx_5)))).data_0[IL64(1)]);
          returnLabelX60Qh_35: ;}}
      returnLabelX60Qh_31: ;}}
  X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm X60Qtmptup_0 = (X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm){
    .fld_0 = (*X60Qx_4), .fld_1 = (*X60Qx_6)}
  ;
  NI64 n_0 = X60Qtmptup_0.fld_0;
  NI64 d_0 = X60Qtmptup_0.fld_1;
  if  (n_0 < IL64(2)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 8007526999660714238ull, .more_0 = (&strlit_0_I2161163906682473784_pcahx4ucm)}
      );
      if  (X60QcanRaise_0) {
        result_3.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_38 = rows_0.fld_1;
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
        exc_0_sysvq0asl = X60QexitExc_7;
        return result_3;}
      ;}}
  ;
  {
    if  (s_0.nComponents_0 < IL64(0)) {
      {
        goto X60QL_8;}}
    ;
    {
      NI64 X60Qx_9 = min_3_sysvq0asl(n_0, d_0);
      if  ((!(X60Qx_9 < s_0.nComponents_0))) {
        {
          goto X60QL_7;}}
      ;}
    X60QL_8: ;
    string_0_sysvq0asl X60Qdc_1;
    {
      NI64 xX60Qh_41 = s_0.nComponents_0;
      {
        nimStrWasMoved((&X60Qdc_1));
        X60Qdc_1 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_1), xX60Qh_41);
        returnLabelX60Qh_43: ;}}
    NI64 X60Qx_10 = min_3_sysvq0asl(n_0, d_0);
    string_0_sysvq0asl X60Qdc_2;
    {
      {
        nimStrWasMoved((&X60Qdc_2));
        X60Qdc_2 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_2), X60Qx_10);
        returnLabelX60Qh_46: ;}}
    NI64 X60Qx_11 = len_4_sysvq0asl(X60Qdc_1);
    NI64 X60Qx_12 = len_4_sysvq0asl(X60Qdc_2);
    string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_11 + X60Qx_12)) + IL64(57))));
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 7957702681907392254ull, .more_0 = (&strlit_0_I1034654966897891569_pcahx4ucm)}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 7863395374627564798ull, .more_0 = (&strlit_0_I3972304969779990218_pcahx4ucm)}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 2319389483958545662ull, .more_0 = (&strlit_0_I3986682022884070500_pcahx4ucm)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_3);
    if  (X60QcanRaise_1) {
      result_3.fld_0 = X60QcanRaise_1;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_3);
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_49 = rows_0.fld_1;
            {
              if  (destX60Qh_49) {
                NB8 X60QxX60Qh_50 = arcDec_0_sysvq0asl((&(*destX60Qh_49).r_00));
                if  (X60QxX60Qh_50) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_49).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_49);}
                ;}
              ;
              returnLabelX60Qh_51: ;}}
          returnLabelX60Qh_48: ;}}
      exc_0_sysvq0asl = X60QexitExc_8;
      return result_3;}
    ;
    nimStrDestroy(X60Qdc_3);
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);}
  X60QL_7: ;
  if  (s_0.share_0 < 0.0) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(1.0 <= s_0.share_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qdc_4 = dollarQ_8_sysvq0asl(s_0.share_0);
    NI64 X60Qx_13 = len_4_sysvq0asl(X60Qdc_4);
    string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_13 + IL64(38))));
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 7575166115172086782ull, .more_0 = (&strlit_0_I585643192081626272_pcahx4ucm)}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 7863395374627564798ull, .more_0 = (&strlit_0_I3167100229020796522_pcahx4ucm)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_5);
    if  (X60QcanRaise_2) {
      result_3.fld_0 = X60QcanRaise_2;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_5);
      nimStrDestroy(X60Qdc_4);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_54 = rows_0.fld_1;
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
      exc_0_sysvq0asl = X60QexitExc_9;
      return result_3;}
    ;
    nimStrDestroy(X60Qdc_5);
    nimStrDestroy(X60Qdc_4);}
  XC2QXB4Qce_2: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm middle_0 = mean_1_funtz6gny(rows_0.fld_1, IL64(0), NIM_FALSE);
  if  (middle_0.fld_0) {
    result_3.fld_0 = middle_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_59 = middle_0.fld_1;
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
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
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
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_3;}
  ;
  SvdSolver_0_pcahx4ucm X60Qx_14;
  if  ((!(s_0.svdSolver_0 == IL64(0)))) {
    {
      X60Qx_14 = s_0.svdSolver_0;}}
  else {
    {
      if  ((!(d_0 <= IL64(1000)))) {
        goto XC2QXB4Qcl_6;}
      ;
      XC2QXB4Qcz_7: ;
      if  ((!(((NI64)(IL64(10) * d_0)) <= n_0))) {
        goto XC2QXB4Qcl_6;}
      ;
      XC2QXB4Qct_4: ;
      {
        X60Qx_14 = IL64(2);}
      goto XC2QXB4Qce_5;
      XC2QXB4Qcl_6: ;
      {
        X60Qx_14 = IL64(1);}
      XC2QXB4Qce_5: ;}}
  ;
  SvdSolver_0_pcahx4ucm solver_0 = X60Qx_14;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* spread_0;
  {
    {
      (*(&spread_0)) = NIM_NIL;
      returnLabelX60Qh_68: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* singular_0;
  {
    {
      (*(&singular_0)) = NIM_NIL;
      returnLabelX60Qh_70: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* directions_1;
  {
    {
      (*(&directions_1)) = NIM_NIL;
      returnLabelX60Qh_72: ;}}
  if  (solver_0 == IL64(1)) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = rows_0.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_73 = (&rows_0.fld_1);
        {
          (*destX60Qh_73) = NIM_NIL;
          returnLabelX60Qh_74: ;}}
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_75 = middle_0.fld_1;
        {
          if  (srcX60Qh_75) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_75).r_00));}
          ;
          X60Qxc_1 = srcX60Qh_75;
          returnLabelX60Qh_77: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_15 = minusQ_0_opeox9hqg(X60Qtmp_2, X60Qxc_1);
      if  (X60Qx_15.fld_0) {
        result_3.fld_0 = X60Qx_15.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_80 = X60Qx_15.fld_1;
              {
                if  (destX60Qh_80) {
                  NB8 X60QxX60Qh_81 = arcDec_0_sysvq0asl((&(*destX60Qh_80).r_00));
                  if  (X60QxX60Qh_81) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_80).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_80);}
                  ;}
                ;
                returnLabelX60Qh_82: ;}}
            returnLabelX60Qh_79: ;}}
        {
          {
            if  (directions_1) {
              NB8 X60QxX60Qh_84 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_84) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_85: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_87 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_87) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_88: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_90 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_90) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_91: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_94 = middle_0.fld_1;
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
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_99 = rows_0.fld_1;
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
        exc_0_sysvq0asl = X60QexitExc_11;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 found_0 = svd_0_deceqey121(X60Qx_15.fld_1, NIM_FALSE);
      if  (found_0.fld_0) {
        result_3.fld_0 = found_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_104 = (*(&found_0)).fld_1;
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_106 = destX60Qh_104.fld_0;
                  {
                    if  (destX60Qh_106) {
                      NB8 X60QxX60Qh_107 = arcDec_0_sysvq0asl((&(*destX60Qh_106).r_00));
                      if  (X60QxX60Qh_107) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_106).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_106);}
                      ;}
                    ;
                    returnLabelX60Qh_108: ;}}
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_109 = destX60Qh_104.fld_1;
                  {
                    if  (destX60Qh_109) {
                      NB8 X60QxX60Qh_110 = arcDec_0_sysvq0asl((&(*destX60Qh_109).r_00));
                      if  (X60QxX60Qh_110) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_109).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_109);}
                      ;}
                    ;
                    returnLabelX60Qh_111: ;}}
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_112 = destX60Qh_104.fld_2;
                  {
                    if  (destX60Qh_112) {
                      NB8 X60QxX60Qh_113 = arcDec_0_sysvq0asl((&(*destX60Qh_112).r_00));
                      if  (X60QxX60Qh_113) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_112).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_112);}
                      ;}
                    ;
                    returnLabelX60Qh_114: ;}}
                returnLabelX60Qh_105: ;}}
            returnLabelX60Qh_103: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_117 = X60Qx_15.fld_1;
              {
                if  (destX60Qh_117) {
                  NB8 X60QxX60Qh_118 = arcDec_0_sysvq0asl((&(*destX60Qh_117).r_00));
                  if  (X60QxX60Qh_118) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_117).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_117);}
                  ;}
                ;
                returnLabelX60Qh_119: ;}}
            returnLabelX60Qh_116: ;}}
        {
          {
            if  (directions_1) {
              NB8 X60QxX60Qh_121 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_121) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_122: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_124 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_124) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_125: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_127 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_127) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_128: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_131 = middle_0.fld_1;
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
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_136 = rows_0.fld_1;
              {
                if  (destX60Qh_136) {
                  NB8 X60QxX60Qh_137 = arcDec_0_sysvq0asl((&(*destX60Qh_136).r_00));
                  if  (X60QxX60Qh_137) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_136).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_136);}
                  ;}
                ;
                returnLabelX60Qh_138: ;}}
            returnLabelX60Qh_135: ;}}
        exc_0_sysvq0asl = X60QexitExc_12;
        return result_3;}
      ;
      singular_0 = found_0.fld_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_139 = (&found_0.fld_1.fld_1);
        {
          (*destX60Qh_139) = NIM_NIL;
          returnLabelX60Qh_140: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_16 = roofQ_2_opeox9hqg(singular_0, IL64(2));
      if  (X60Qx_16.fld_0) {
        result_3.fld_0 = X60Qx_16.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_143 = X60Qx_16.fld_1;
              {
                if  (destX60Qh_143) {
                  NB8 X60QxX60Qh_144 = arcDec_0_sysvq0asl((&(*destX60Qh_143).r_00));
                  if  (X60QxX60Qh_144) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_143).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_143);}
                  ;}
                ;
                returnLabelX60Qh_145: ;}}
            returnLabelX60Qh_142: ;}}
        {
          {
            {
              X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_148 = (*(&found_0)).fld_1;
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_150 = destX60Qh_148.fld_0;
                  {
                    if  (destX60Qh_150) {
                      NB8 X60QxX60Qh_151 = arcDec_0_sysvq0asl((&(*destX60Qh_150).r_00));
                      if  (X60QxX60Qh_151) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_150).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_150);}
                      ;}
                    ;
                    returnLabelX60Qh_152: ;}}
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_153 = destX60Qh_148.fld_1;
                  {
                    if  (destX60Qh_153) {
                      NB8 X60QxX60Qh_154 = arcDec_0_sysvq0asl((&(*destX60Qh_153).r_00));
                      if  (X60QxX60Qh_154) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_153).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_153);}
                      ;}
                    ;
                    returnLabelX60Qh_155: ;}}
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_156 = destX60Qh_148.fld_2;
                  {
                    if  (destX60Qh_156) {
                      NB8 X60QxX60Qh_157 = arcDec_0_sysvq0asl((&(*destX60Qh_156).r_00));
                      if  (X60QxX60Qh_157) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_156).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_156);}
                      ;}
                    ;
                    returnLabelX60Qh_158: ;}}
                returnLabelX60Qh_149: ;}}
            returnLabelX60Qh_147: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_161 = X60Qx_15.fld_1;
              {
                if  (destX60Qh_161) {
                  NB8 X60QxX60Qh_162 = arcDec_0_sysvq0asl((&(*destX60Qh_161).r_00));
                  if  (X60QxX60Qh_162) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_161).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_161);}
                  ;}
                ;
                returnLabelX60Qh_163: ;}}
            returnLabelX60Qh_160: ;}}
        {
          {
            if  (directions_1) {
              NB8 X60QxX60Qh_165 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_165) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_166: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_168 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_168) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_169: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_171 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_171) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_172: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_175 = middle_0.fld_1;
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
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_180 = rows_0.fld_1;
              {
                if  (destX60Qh_180) {
                  NB8 X60QxX60Qh_181 = arcDec_0_sysvq0asl((&(*destX60Qh_180).r_00));
                  if  (X60QxX60Qh_181) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_180).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_180);}
                  ;}
                ;
                returnLabelX60Qh_182: ;}}
            returnLabelX60Qh_179: ;}}
        exc_0_sysvq0asl = X60QexitExc_13;
        return result_3;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_16.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_183 = (&X60Qx_16.fld_1);
        {
          (*destX60Qh_183) = NIM_NIL;
          returnLabelX60Qh_184: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = slashQ_1_opeox9hqg(X60Qtmp_3, ((NF64)((NI64)(n_0 - IL64(1)))));
      if  (X60QcanRaise_3.fld_0) {
        result_3.fld_0 = X60QcanRaise_3.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_187 = X60QcanRaise_3.fld_1;
              {
                if  (destX60Qh_187) {
                  NB8 X60QxX60Qh_188 = arcDec_0_sysvq0asl((&(*destX60Qh_187).r_00));
                  if  (X60QxX60Qh_188) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_187).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_187);}
                  ;}
                ;
                returnLabelX60Qh_189: ;}}
            returnLabelX60Qh_186: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_192 = X60Qx_16.fld_1;
              {
                if  (destX60Qh_192) {
                  NB8 X60QxX60Qh_193 = arcDec_0_sysvq0asl((&(*destX60Qh_192).r_00));
                  if  (X60QxX60Qh_193) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_192).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_192);}
                  ;}
                ;
                returnLabelX60Qh_194: ;}}
            returnLabelX60Qh_191: ;}}
        {
          {
            {
              X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_197 = (*(&found_0)).fld_1;
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_199 = destX60Qh_197.fld_0;
                  {
                    if  (destX60Qh_199) {
                      NB8 X60QxX60Qh_200 = arcDec_0_sysvq0asl((&(*destX60Qh_199).r_00));
                      if  (X60QxX60Qh_200) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_199).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_199);}
                      ;}
                    ;
                    returnLabelX60Qh_201: ;}}
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_202 = destX60Qh_197.fld_1;
                  {
                    if  (destX60Qh_202) {
                      NB8 X60QxX60Qh_203 = arcDec_0_sysvq0asl((&(*destX60Qh_202).r_00));
                      if  (X60QxX60Qh_203) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_202).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_202);}
                      ;}
                    ;
                    returnLabelX60Qh_204: ;}}
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_205 = destX60Qh_197.fld_2;
                  {
                    if  (destX60Qh_205) {
                      NB8 X60QxX60Qh_206 = arcDec_0_sysvq0asl((&(*destX60Qh_205).r_00));
                      if  (X60QxX60Qh_206) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_205).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_205);}
                      ;}
                    ;
                    returnLabelX60Qh_207: ;}}
                returnLabelX60Qh_198: ;}}
            returnLabelX60Qh_196: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_210 = X60Qx_15.fld_1;
              {
                if  (destX60Qh_210) {
                  NB8 X60QxX60Qh_211 = arcDec_0_sysvq0asl((&(*destX60Qh_210).r_00));
                  if  (X60QxX60Qh_211) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_210).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_210);}
                  ;}
                ;
                returnLabelX60Qh_212: ;}}
            returnLabelX60Qh_209: ;}}
        {
          {
            if  (directions_1) {
              NB8 X60QxX60Qh_214 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_214) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_215: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_217 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_217) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_218: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_220 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_220) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_221: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_224 = middle_0.fld_1;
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
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_229 = rows_0.fld_1;
              {
                if  (destX60Qh_229) {
                  NB8 X60QxX60Qh_230 = arcDec_0_sysvq0asl((&(*destX60Qh_229).r_00));
                  if  (X60QxX60Qh_230) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_229).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_229);}
                  ;}
                ;
                returnLabelX60Qh_231: ;}}
            returnLabelX60Qh_228: ;}}
        exc_0_sysvq0asl = X60QexitExc_14;
        return result_3;}
      ;
      spread_0 = X60QcanRaise_3.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_232 = (&X60QcanRaise_3.fld_1);
        {
          (*destX60Qh_232) = NIM_NIL;
          returnLabelX60Qh_233: ;}}
      directions_1 = found_0.fld_1.fld_2;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_234 = (&found_0.fld_1.fld_2);
        {
          (*destX60Qh_234) = NIM_NIL;
          returnLabelX60Qh_235: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_238 = X60QcanRaise_3.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_243 = X60Qx_16.fld_1;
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
            X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_248 = (*(&found_0)).fld_1;
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_250 = destX60Qh_248.fld_0;
                {
                  if  (destX60Qh_250) {
                    NB8 X60QxX60Qh_251 = arcDec_0_sysvq0asl((&(*destX60Qh_250).r_00));
                    if  (X60QxX60Qh_251) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_250).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_250);}
                    ;}
                  ;
                  returnLabelX60Qh_252: ;}}
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_253 = destX60Qh_248.fld_1;
                {
                  if  (destX60Qh_253) {
                    NB8 X60QxX60Qh_254 = arcDec_0_sysvq0asl((&(*destX60Qh_253).r_00));
                    if  (X60QxX60Qh_254) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_253).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_253);}
                    ;}
                  ;
                  returnLabelX60Qh_255: ;}}
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_256 = destX60Qh_248.fld_2;
                {
                  if  (destX60Qh_256) {
                    NB8 X60QxX60Qh_257 = arcDec_0_sysvq0asl((&(*destX60Qh_256).r_00));
                    if  (X60QxX60Qh_257) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_256).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_256);}
                    ;}
                  ;
                  returnLabelX60Qh_258: ;}}
              returnLabelX60Qh_249: ;}}
          returnLabelX60Qh_247: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_261 = X60Qx_15.fld_1;
            {
              if  (destX60Qh_261) {
                NB8 X60QxX60Qh_262 = arcDec_0_sysvq0asl((&(*destX60Qh_261).r_00));
                if  (X60QxX60Qh_262) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_261).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_261);}
                ;}
              ;
              returnLabelX60Qh_263: ;}}
          returnLabelX60Qh_260: ;}}}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_17 = T_5_funtz6gny(rows_0.fld_1);
      if  (X60Qx_17.fld_0) {
        result_3.fld_0 = X60Qx_17.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_266 = X60Qx_17.fld_1;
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
        {
          {
            if  (directions_1) {
              NB8 X60QxX60Qh_270 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_270) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_271: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_273 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_273) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_274: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_276 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_276) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_277: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_280 = middle_0.fld_1;
              {
                if  (destX60Qh_280) {
                  NB8 X60QxX60Qh_281 = arcDec_0_sysvq0asl((&(*destX60Qh_280).r_00));
                  if  (X60QxX60Qh_281) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_280).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_280);}
                  ;}
                ;
                returnLabelX60Qh_282: ;}}
            returnLabelX60Qh_279: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_285 = rows_0.fld_1;
              {
                if  (destX60Qh_285) {
                  NB8 X60QxX60Qh_286 = arcDec_0_sysvq0asl((&(*destX60Qh_285).r_00));
                  if  (X60QxX60Qh_286) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_285).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_285);}
                  ;}
                ;
                returnLabelX60Qh_287: ;}}
            returnLabelX60Qh_284: ;}}
        exc_0_sysvq0asl = X60QexitExc_15;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_18 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_17.fld_1, rows_0.fld_1);
      if  (X60Qx_18.fld_0) {
        result_3.fld_0 = X60Qx_18.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_290 = X60Qx_18.fld_1;
              {
                if  (destX60Qh_290) {
                  NB8 X60QxX60Qh_291 = arcDec_0_sysvq0asl((&(*destX60Qh_290).r_00));
                  if  (X60QxX60Qh_291) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_290).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_290);}
                  ;}
                ;
                returnLabelX60Qh_292: ;}}
            returnLabelX60Qh_289: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_295 = X60Qx_17.fld_1;
              {
                if  (destX60Qh_295) {
                  NB8 X60QxX60Qh_296 = arcDec_0_sysvq0asl((&(*destX60Qh_295).r_00));
                  if  (X60QxX60Qh_296) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_295).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_295);}
                  ;}
                ;
                returnLabelX60Qh_297: ;}}
            returnLabelX60Qh_294: ;}}
        {
          {
            if  (directions_1) {
              NB8 X60QxX60Qh_299 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_299) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_300: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_302 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_302) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_303: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_305 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_305) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_306: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_309 = middle_0.fld_1;
              {
                if  (destX60Qh_309) {
                  NB8 X60QxX60Qh_310 = arcDec_0_sysvq0asl((&(*destX60Qh_309).r_00));
                  if  (X60QxX60Qh_310) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_309).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_309);}
                  ;}
                ;
                returnLabelX60Qh_311: ;}}
            returnLabelX60Qh_308: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_314 = rows_0.fld_1;
              {
                if  (destX60Qh_314) {
                  NB8 X60QxX60Qh_315 = arcDec_0_sysvq0asl((&(*destX60Qh_314).r_00));
                  if  (X60QxX60Qh_315) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_314).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_314);}
                  ;}
                ;
                returnLabelX60Qh_316: ;}}
            returnLabelX60Qh_313: ;}}
        exc_0_sysvq0asl = X60QexitExc_16;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_19 = outer_0_lin4r0h4e(middle_0.fld_1, middle_0.fld_1);
      if  (X60Qx_19.fld_0) {
        result_3.fld_0 = X60Qx_19.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_319 = X60Qx_19.fld_1;
              {
                if  (destX60Qh_319) {
                  NB8 X60QxX60Qh_320 = arcDec_0_sysvq0asl((&(*destX60Qh_319).r_00));
                  if  (X60QxX60Qh_320) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_319).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_319);}
                  ;}
                ;
                returnLabelX60Qh_321: ;}}
            returnLabelX60Qh_318: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_324 = X60Qx_18.fld_1;
              {
                if  (destX60Qh_324) {
                  NB8 X60QxX60Qh_325 = arcDec_0_sysvq0asl((&(*destX60Qh_324).r_00));
                  if  (X60QxX60Qh_325) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_324).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_324);}
                  ;}
                ;
                returnLabelX60Qh_326: ;}}
            returnLabelX60Qh_323: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_329 = X60Qx_17.fld_1;
              {
                if  (destX60Qh_329) {
                  NB8 X60QxX60Qh_330 = arcDec_0_sysvq0asl((&(*destX60Qh_329).r_00));
                  if  (X60QxX60Qh_330) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_329).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_329);}
                  ;}
                ;
                returnLabelX60Qh_331: ;}}
            returnLabelX60Qh_328: ;}}
        {
          {
            if  (directions_1) {
              NB8 X60QxX60Qh_333 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_333) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_334: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_336 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_336) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_337: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_339 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_339) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_340: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_343 = middle_0.fld_1;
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
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_348 = rows_0.fld_1;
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
        exc_0_sysvq0asl = X60QexitExc_17;
        return result_3;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qx_19.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_351 = (&X60Qx_19.fld_1);
        {
          (*destX60Qh_351) = NIM_NIL;
          returnLabelX60Qh_352: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20 = starQ_3_opeox9hqg(((NF64)n_0), X60Qtmp_4);
      if  (X60Qx_20.fld_0) {
        result_3.fld_0 = X60Qx_20.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_355 = X60Qx_20.fld_1;
              {
                if  (destX60Qh_355) {
                  NB8 X60QxX60Qh_356 = arcDec_0_sysvq0asl((&(*destX60Qh_355).r_00));
                  if  (X60QxX60Qh_356) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_355).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_355);}
                  ;}
                ;
                returnLabelX60Qh_357: ;}}
            returnLabelX60Qh_354: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_360 = X60Qx_19.fld_1;
              {
                if  (destX60Qh_360) {
                  NB8 X60QxX60Qh_361 = arcDec_0_sysvq0asl((&(*destX60Qh_360).r_00));
                  if  (X60QxX60Qh_361) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_360).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_360);}
                  ;}
                ;
                returnLabelX60Qh_362: ;}}
            returnLabelX60Qh_359: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_365 = X60Qx_18.fld_1;
              {
                if  (destX60Qh_365) {
                  NB8 X60QxX60Qh_366 = arcDec_0_sysvq0asl((&(*destX60Qh_365).r_00));
                  if  (X60QxX60Qh_366) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_365).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_365);}
                  ;}
                ;
                returnLabelX60Qh_367: ;}}
            returnLabelX60Qh_364: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_370 = X60Qx_17.fld_1;
              {
                if  (destX60Qh_370) {
                  NB8 X60QxX60Qh_371 = arcDec_0_sysvq0asl((&(*destX60Qh_370).r_00));
                  if  (X60QxX60Qh_371) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_370).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_370);}
                  ;}
                ;
                returnLabelX60Qh_372: ;}}
            returnLabelX60Qh_369: ;}}
        {
          {
            if  (directions_1) {
              NB8 X60QxX60Qh_374 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_374) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_375: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_377 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_377) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_378: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_380 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_380) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_381: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_384 = middle_0.fld_1;
              {
                if  (destX60Qh_384) {
                  NB8 X60QxX60Qh_385 = arcDec_0_sysvq0asl((&(*destX60Qh_384).r_00));
                  if  (X60QxX60Qh_385) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_384).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_384);}
                  ;}
                ;
                returnLabelX60Qh_386: ;}}
            returnLabelX60Qh_383: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_389 = rows_0.fld_1;
              {
                if  (destX60Qh_389) {
                  NB8 X60QxX60Qh_390 = arcDec_0_sysvq0asl((&(*destX60Qh_389).r_00));
                  if  (X60QxX60Qh_390) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_389).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_389);}
                  ;}
                ;
                returnLabelX60Qh_391: ;}}
            returnLabelX60Qh_388: ;}}
        exc_0_sysvq0asl = X60QexitExc_18;
        return result_3;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qx_18.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_392 = (&X60Qx_18.fld_1);
        {
          (*destX60Qh_392) = NIM_NIL;
          returnLabelX60Qh_393: ;}}
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qx_20.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_394 = (&X60Qx_20.fld_1);
        {
          (*destX60Qh_394) = NIM_NIL;
          returnLabelX60Qh_395: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = minusQ_0_opeox9hqg(X60Qtmp_5, X60Qtmp_6);
      if  (X60Qx_21.fld_0) {
        result_3.fld_0 = X60Qx_21.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_398 = X60Qx_21.fld_1;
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
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_403 = X60Qx_20.fld_1;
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
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_408 = X60Qx_19.fld_1;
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
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_413 = X60Qx_18.fld_1;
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
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_418 = X60Qx_17.fld_1;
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
            if  (directions_1) {
              NB8 X60QxX60Qh_422 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_422) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_423: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_425 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_425) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_426: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_428 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_428) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_429: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_432 = middle_0.fld_1;
              {
                if  (destX60Qh_432) {
                  NB8 X60QxX60Qh_433 = arcDec_0_sysvq0asl((&(*destX60Qh_432).r_00));
                  if  (X60QxX60Qh_433) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_432).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_432);}
                  ;}
                ;
                returnLabelX60Qh_434: ;}}
            returnLabelX60Qh_431: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_437 = rows_0.fld_1;
              {
                if  (destX60Qh_437) {
                  NB8 X60QxX60Qh_438 = arcDec_0_sysvq0asl((&(*destX60Qh_437).r_00));
                  if  (X60QxX60Qh_438) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_437).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_437);}
                  ;}
                ;
                returnLabelX60Qh_439: ;}}
            returnLabelX60Qh_436: ;}}
        exc_0_sysvq0asl = X60QexitExc_19;
        return result_3;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = X60Qx_21.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_440 = (&X60Qx_21.fld_1);
        {
          (*destX60Qh_440) = NIM_NIL;
          returnLabelX60Qh_441: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = slashQ_1_opeox9hqg(X60Qtmp_7, ((NF64)((NI64)(n_0 - IL64(1)))));
      if  (X60Qx_22.fld_0) {
        result_3.fld_0 = X60Qx_22.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_444 = X60Qx_22.fld_1;
              {
                if  (destX60Qh_444) {
                  NB8 X60QxX60Qh_445 = arcDec_0_sysvq0asl((&(*destX60Qh_444).r_00));
                  if  (X60QxX60Qh_445) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_444).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_444);}
                  ;}
                ;
                returnLabelX60Qh_446: ;}}
            returnLabelX60Qh_443: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_449 = X60Qx_21.fld_1;
              {
                if  (destX60Qh_449) {
                  NB8 X60QxX60Qh_450 = arcDec_0_sysvq0asl((&(*destX60Qh_449).r_00));
                  if  (X60QxX60Qh_450) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_449).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_449);}
                  ;}
                ;
                returnLabelX60Qh_451: ;}}
            returnLabelX60Qh_448: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_454 = X60Qx_20.fld_1;
              {
                if  (destX60Qh_454) {
                  NB8 X60QxX60Qh_455 = arcDec_0_sysvq0asl((&(*destX60Qh_454).r_00));
                  if  (X60QxX60Qh_455) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_454).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_454);}
                  ;}
                ;
                returnLabelX60Qh_456: ;}}
            returnLabelX60Qh_453: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_459 = X60Qx_19.fld_1;
              {
                if  (destX60Qh_459) {
                  NB8 X60QxX60Qh_460 = arcDec_0_sysvq0asl((&(*destX60Qh_459).r_00));
                  if  (X60QxX60Qh_460) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_459).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_459);}
                  ;}
                ;
                returnLabelX60Qh_461: ;}}
            returnLabelX60Qh_458: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_464 = X60Qx_18.fld_1;
              {
                if  (destX60Qh_464) {
                  NB8 X60QxX60Qh_465 = arcDec_0_sysvq0asl((&(*destX60Qh_464).r_00));
                  if  (X60QxX60Qh_465) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_464).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_464);}
                  ;}
                ;
                returnLabelX60Qh_466: ;}}
            returnLabelX60Qh_463: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_469 = X60Qx_17.fld_1;
              {
                if  (destX60Qh_469) {
                  NB8 X60QxX60Qh_470 = arcDec_0_sysvq0asl((&(*destX60Qh_469).r_00));
                  if  (X60QxX60Qh_470) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_469).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_469);}
                  ;}
                ;
                returnLabelX60Qh_471: ;}}
            returnLabelX60Qh_468: ;}}
        {
          {
            if  (directions_1) {
              NB8 X60QxX60Qh_473 = arcDec_0_sysvq0asl((&(*directions_1).r_00));
              if  (X60QxX60Qh_473) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*directions_1).d_00);
                deallocFixed_0_sysvq0asl(directions_1);}
              ;}
            ;
            returnLabelX60Qh_474: ;}}
        {
          {
            if  (singular_0) {
              NB8 X60QxX60Qh_476 = arcDec_0_sysvq0asl((&(*singular_0).r_00));
              if  (X60QxX60Qh_476) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*singular_0).d_00);
                deallocFixed_0_sysvq0asl(singular_0);}
              ;}
            ;
            returnLabelX60Qh_477: ;}}
        {
          {
            if  (spread_0) {
              NB8 X60QxX60Qh_479 = arcDec_0_sysvq0asl((&(*spread_0).r_00));
              if  (X60QxX60Qh_479) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*spread_0).d_00);
                deallocFixed_0_sysvq0asl(spread_0);}
              ;}
            ;
            returnLabelX60Qh_480: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_483 = middle_0.fld_1;
              {
                if  (destX60Qh_483) {
                  NB8 X60QxX60Qh_484 = arcDec_0_sysvq0asl((&(*destX60Qh_483).r_00));
                  if  (X60QxX60Qh_484) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_483).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_483);}
                  ;}
                ;
                returnLabelX60Qh_485: ;}}
            returnLabelX60Qh_482: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_488 = rows_0.fld_1;
              {
                if  (destX60Qh_488) {
                  NB8 X60QxX60Qh_489 = arcDec_0_sysvq0asl((&(*destX60Qh_488).r_00));
                  if  (X60QxX60Qh_489) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_488).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_488);}
                  ;}
                ;
                returnLabelX60Qh_490: ;}}
            returnLabelX60Qh_487: ;}}
        exc_0_sysvq0asl = X60QexitExc_20;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm found_1 = eigh_0_deceqey121(X60Qx_22.fld_1);
      if  (found_1.fld_0) {
        result_3.fld_0 = found_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_493 = found_1.fld_1;
              {
                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(destX60Qh_493.fld_0);
                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(destX60Qh_493.fld_1);
                returnLabelX60Qh_494: ;}}
            returnLabelX60Qh_492: ;}}
        {
          {
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_22.fld_1);
            returnLabelX60Qh_496: ;}}
        {
          {
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_21.fld_1);
            returnLabelX60Qh_498: ;}}
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_17);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_21;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_23 = flip_0_funtz6gny(found_1.fld_1.fld_0);
      if  (X60Qx_23.fld_0) {
        result_3.fld_0 = X60Qx_23.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_23);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_pcahx4ucm(found_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_21);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_17);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_22;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = maximum_0_witlvx8bf(X60Qx_23.fld_1, 0.0);
      if  (X60QcanRaise_4.fld_0) {
        result_3.fld_0 = X60QcanRaise_4.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_23);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_pcahx4ucm(found_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_21);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_17);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_23;
        return result_3;}
      ;
      spread_0 = X60QcanRaise_4.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60QcanRaise_4.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = starQ_1_opeox9hqg(X60Qxc_2, ((NF64)((NI64)(n_0 - IL64(1)))));
      if  (X60Qx_24.fld_0) {
        result_3.fld_0 = X60Qx_24.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_23);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_pcahx4ucm(found_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_21);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_17);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_24;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_5 = sqrt_0_funtz6gny(X60Qx_24.fld_1);
      if  (X60QcanRaise_5.fld_0) {
        result_3.fld_0 = X60QcanRaise_5.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_23);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_pcahx4ucm(found_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_21);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_17);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_25;
        return result_3;}
      ;
      singular_0 = X60QcanRaise_5.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60QcanRaise_5.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = flip_1_funtz6gny(found_1.fld_1.fld_1, IL64(1));
      if  (X60Qx_25.fld_0) {
        result_3.fld_0 = X60Qx_25.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_23);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_pcahx4ucm(found_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_21);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_17);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_26;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_6 = T_5_funtz6gny(X60Qx_25.fld_1);
      if  (X60QcanRaise_6.fld_0) {
        result_3.fld_0 = X60QcanRaise_6.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_6);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_23);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_pcahx4ucm(found_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_21);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_17);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_27;
        return result_3;}
      ;
      directions_1 = X60QcanRaise_6.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60QcanRaise_6.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_6);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_25);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_24);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_23);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_pcahx4ucm(found_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_22);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_21);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_20);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_19);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_18);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_17);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_7 = pointed_0_pcahx4ucm(directions_1);
  if  (X60QcanRaise_7.fld_0) {
    result_3.fld_0 = X60QcanRaise_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_3;}
  ;
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
  directions_1 = X60QcanRaise_7.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60QcanRaise_7.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_26 = sum_0_funtz6gny(spread_0, NIM_FALSE);
  if  (X60Qx_26.fld_0) {
    result_3.fld_0 = X60Qx_26.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
    exc_0_sysvq0asl = X60QexitExc_29;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = X60Qx_26.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60Qx_26.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm part_0 = slashQ_0_opeox9hqg(X60Qxc_3, X60Qtmp_8);
  if  (part_0.fld_0) {
    result_3.fld_0 = part_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_3;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_27 = shape_0_bachjlq201(spread_0);
  NI64* X60Qx_28 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_27), IL64(0));
  NI64 all_0 = (*X60Qx_28);
  NI64 X60Qx_29;
  if  (0.0 < s_0.share_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = cumulativeSum_1_funtz6gny(part_0.fld_1, NIM_FALSE);
      if  (X60Qx_30.fld_0) {
        result_3.fld_0 = X60Qx_30.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_30);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_31;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = leQ_1_opeox9hqg(X60Qx_30.fld_1, s_0.share_0);
      if  (X60Qx_31.fld_0) {
        result_3.fld_0 = X60Qx_31.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_31);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_30);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_32;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_32 = countNonzero_0_funtz6gny(X60Qx_31.fld_1, NIM_FALSE);
      if  (X60Qx_32.fld_0) {
        result_3.fld_0 = X60Qx_32.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_31);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_30);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_33;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_33 = toInt_0_funtz6gny(X60Qx_32.fld_1);
      if  (X60Qx_33.fld_0) {
        result_3.fld_0 = X60Qx_33.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_31);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_30);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_34;
        return result_3;}
      ;
      NI64 X60Qx_34 = min_3_sysvq0asl(all_0, ((NI64)(X60Qx_33.fld_1 + IL64(1))));
      X60Qx_29 = X60Qx_34;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_32);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_31);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_30);}}
  else {
    {
      if  (s_0.nComponents_0 == IL64(0)) {
        {
          NI64 X60Qx_35 = min_3_sysvq0asl(n_0, d_0);
          X60Qx_29 = X60Qx_35;}}
      else {
        {
          X60Qx_29 = s_0.nComponents_0;}}
      ;}}
  ;
  NI64 k_0 = X60Qx_29;
  NI64 X60Qx_36 = before_0_braz3ue8c(k_0);
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_37 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_36);
  Index_0_braz3ue8c X60Qx_38 = toIndex_2_braz3ue8c(X60Qx_37);
  Index_0_braz3ue8c X60Qx_39 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_38, X60Qx_39}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_40 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_41 = index_0_braz3ue8c(directions_1, X60Qx_40);
  if  (X60Qx_41.fld_0) {
    result_3.fld_0 = X60Qx_41.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_41);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_39));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_38));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
    exc_0_sysvq0asl = X60QexitExc_35;
    return result_3;}
  ;
  NI64 X60Qx_42 = before_0_braz3ue8c(k_0);
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_43 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_42);
  Index_0_braz3ue8c X60Qx_44 = toIndex_2_braz3ue8c(X60Qx_43);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_44}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_45 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_46 = index_0_braz3ue8c(spread_0, X60Qx_45);
  if  (X60Qx_46.fld_0) {
    result_3.fld_0 = X60Qx_46.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_46);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_44));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_41);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_39));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_38));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_3;}
  ;
  NI64 X60Qx_47 = before_0_braz3ue8c(k_0);
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_48 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_47);
  Index_0_braz3ue8c X60Qx_49 = toIndex_2_braz3ue8c(X60Qx_48);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_49}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_50 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_51 = index_0_braz3ue8c(part_0.fld_1, X60Qx_50);
  if  (X60Qx_51.fld_0) {
    result_3.fld_0 = X60Qx_51.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_51);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_49));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_46);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_44));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_41);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_39));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_38));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
    exc_0_sysvq0asl = X60QexitExc_37;
    return result_3;}
  ;
  NI64 X60Qx_52 = before_0_braz3ue8c(k_0);
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_53 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_52);
  Index_0_braz3ue8c X60Qx_54 = toIndex_2_braz3ue8c(X60Qx_53);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_54}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_55 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_3));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_56 = index_0_braz3ue8c(singular_0, X60Qx_55);
  if  (X60Qx_56.fld_0) {
    result_3.fld_0 = X60Qx_56.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_56);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_54));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_51);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_49));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_46);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_44));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_41);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_39));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_38));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_3;}
  ;
  NF64 X60Qx_57;
  NI64 X60Qx_58 = min_3_sysvq0asl(n_0, d_0);
  if  (k_0 < X60Qx_58) {
    {
      Index_0_braz3ue8c X60Qx_59 = startingAt_0_braz3ue8c(k_0);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
        .a = {
          X60Qx_59}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_60 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_4));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_61 = index_0_braz3ue8c(spread_0, X60Qx_60);
      if  (X60Qx_61.fld_0) {
        result_3.fld_0 = X60Qx_61.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_61);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_56);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_54));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_51);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_49));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_46);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_44));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_41);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_39));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_38));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_39;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_62 = mean_0_funtz6gny(X60Qx_61.fld_1, NIM_FALSE);
      if  (X60Qx_62.fld_0) {
        result_3.fld_0 = X60Qx_62.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_62);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_61);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_56);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_54));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_51);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_49));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_46);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_44));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_41);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_39));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_38));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_40;
        return result_3;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_63 = toFloat_0_funtz6gny(X60Qx_62.fld_1);
      if  (X60Qx_63.fld_0) {
        result_3.fld_0 = X60Qx_63.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_62);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_61);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_56);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_54));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_51);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_49));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_46);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_44));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_41);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_39));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_38));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
        exc_0_sysvq0asl = X60QexitExc_41;
        return result_3;}
      ;
      X60Qx_57 = X60Qx_63.fld_1;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_62);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_61);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));}}
  else {
    {
      X60Qx_57 = 0.0;}}
  ;
  FittedPCA_0_pcahx4ucm* X60Qlhs_9 = (&result_3.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qx_41.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60Qx_41.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_11 = X60Qx_46.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60Qx_46.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_12 = X60Qx_51.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60Qx_51.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = X60Qx_56.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60Qx_56.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_14 = middle_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&middle_0.fld_1));
  eQdestroyQ_SX46ittedX50X43X41X2e0X2epcahx4ucm_0_pcahx4ucm((&(*X60Qlhs_9)));
  (*X60Qlhs_9) = (FittedPCA_0_pcahx4ucm){
    .settings_0 = s_0, .components_0 = X60Qtmp_10, .explainedVariance_0 = X60Qtmp_11, .explainedVarianceRatio_0 = X60Qtmp_12, .singularValues_0 = X60Qtmp_13, .mean_0 = X60Qtmp_14, .noiseVariance_0 = X60Qx_57, .nComponents_0 = k_0, .svdSolver_0 = solver_0}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_56);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_54));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_51);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_49));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_46);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_44));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_41);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_39));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_38));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(part_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_26);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_7);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(directions_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(singular_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(spread_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(middle_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_0);
  exc_0_sysvq0asl = X60QexitExc_42;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm scale_0_pcahx4ucm(FittedPCA_0_pcahx4ucm* m_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_6;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&result_6));
  result_6.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_64 = sqrt_0_funtz6gny((*m_0).explainedVariance_0);
  if  (X60Qx_64.fld_0) {
    result_6.fld_0 = X60Qx_64.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_64);
    exc_0_sysvq0asl = X60QexitExc_43;
    return result_6;}
  ;
  DType_0_dtyez3dct1 X60Qx_65 = dtype_0_bachjlq201((*m_0).explainedVariance_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_66 = finfo_0_limlgyv5e1(X60Qx_65);
  if  (X60Qx_66.fld_0) {
    result_6.fld_0 = X60Qx_66.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_64);
    exc_0_sysvq0asl = X60QexitExc_44;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = maximum_0_witlvx8bf(X60Qx_64.fld_1, X60Qx_66.fld_1.eps_0);
  if  (X60QcanRaise_0.fld_0) {
    result_6.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_64);
    exc_0_sysvq0asl = X60QexitExc_45;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&result_6.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((*X60Qlhs_15));
  (*X60Qlhs_15) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_64);
  exc_0_sysvq0asl = X60QexitExc_46;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm transform_0_pcahx4ucm(FittedPCA_0_pcahx4ucm* m_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_501 = (&(*(&result_7)).fld_1);
        {
          (*destX60Qh_501) = NIM_NIL;
          returnLabelX60Qh_502: ;}}
      returnLabelX60Qh_500: ;}}
  result_7.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_67 = shape_0_bachjlq201((*m_1).components_0);
  NI64* X60Qx_68;
  {
    {
      if  ((!(IL64(1) < (*(&X60Qx_67)).len_0))) {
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
          X60Qx_68 = (&(*(&(*(&X60Qx_67)))).data_0[IL64(1)]);
          returnLabelX60Qh_510: ;}}
      returnLabelX60Qh_506: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rows_1 = checkedRows_0_cheybldiy1(X_1, (*X60Qx_68));
  if  (rows_1.fld_0) {
    result_7.fld_0 = rows_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_513 = rows_1.fld_1;
          {
            if  (destX60Qh_513) {
              NB8 X60QxX60Qh_514 = arcDec_0_sysvq0asl((&(*destX60Qh_513).r_00));
              if  (X60QxX60Qh_514) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_513).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_513);}
              ;}
            ;
            returnLabelX60Qh_515: ;}}
        returnLabelX60Qh_512: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_47;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_69 = T_5_funtz6gny((*m_1).components_0);
  if  (X60Qx_69.fld_0) {
    result_7.fld_0 = X60Qx_69.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_518 = X60Qx_69.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_523 = rows_1.fld_1;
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
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_48;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_70 = XE2QX88QX99Q_0_opeox9hqg(rows_1.fld_1, X60Qx_69.fld_1);
  if  (X60Qx_70.fld_0) {
    result_7.fld_0 = X60Qx_70.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_528 = X60Qx_70.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_533 = X60Qx_69.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_538 = rows_1.fld_1;
          {
            if  (destX60Qh_538) {
              NB8 X60QxX60Qh_539 = arcDec_0_sysvq0asl((&(*destX60Qh_538).r_00));
              if  (X60QxX60Qh_539) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_538).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_538);}
              ;}
            ;
            returnLabelX60Qh_540: ;}}
        returnLabelX60Qh_537: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_49;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_71 = T_5_funtz6gny((*m_1).components_0);
  if  (X60Qx_71.fld_0) {
    result_7.fld_0 = X60Qx_71.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_543 = X60Qx_71.fld_1;
          {
            if  (destX60Qh_543) {
              NB8 X60QxX60Qh_544 = arcDec_0_sysvq0asl((&(*destX60Qh_543).r_00));
              if  (X60QxX60Qh_544) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_543).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_543);}
              ;}
            ;
            returnLabelX60Qh_545: ;}}
        returnLabelX60Qh_542: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_548 = X60Qx_70.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_553 = X60Qx_69.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_558 = rows_1.fld_1;
          {
            if  (destX60Qh_558) {
              NB8 X60QxX60Qh_559 = arcDec_0_sysvq0asl((&(*destX60Qh_558).r_00));
              if  (X60QxX60Qh_559) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_558).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_558);}
              ;}
            ;
            returnLabelX60Qh_560: ;}}
        returnLabelX60Qh_557: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_50;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_72 = XE2QX88QX99Q_0_opeox9hqg((*m_1).mean_0, X60Qx_71.fld_1);
  if  (X60Qx_72.fld_0) {
    result_7.fld_0 = X60Qx_72.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_563 = X60Qx_72.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_568 = X60Qx_71.fld_1;
          {
            if  (destX60Qh_568) {
              NB8 X60QxX60Qh_569 = arcDec_0_sysvq0asl((&(*destX60Qh_568).r_00));
              if  (X60QxX60Qh_569) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_568).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_568);}
              ;}
            ;
            returnLabelX60Qh_570: ;}}
        returnLabelX60Qh_567: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_573 = X60Qx_70.fld_1;
          {
            if  (destX60Qh_573) {
              NB8 X60QxX60Qh_574 = arcDec_0_sysvq0asl((&(*destX60Qh_573).r_00));
              if  (X60QxX60Qh_574) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_573).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_573);}
              ;}
            ;
            returnLabelX60Qh_575: ;}}
        returnLabelX60Qh_572: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_578 = X60Qx_69.fld_1;
          {
            if  (destX60Qh_578) {
              NB8 X60QxX60Qh_579 = arcDec_0_sysvq0asl((&(*destX60Qh_578).r_00));
              if  (X60QxX60Qh_579) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_578).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_578);}
              ;}
            ;
            returnLabelX60Qh_580: ;}}
        returnLabelX60Qh_577: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_583 = rows_1.fld_1;
          {
            if  (destX60Qh_583) {
              NB8 X60QxX60Qh_584 = arcDec_0_sysvq0asl((&(*destX60Qh_583).r_00));
              if  (X60QxX60Qh_584) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_583).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_583);}
              ;}
            ;
            returnLabelX60Qh_585: ;}}
        returnLabelX60Qh_582: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_51;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_16 = X60Qx_70.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_586 = (&X60Qx_70.fld_1);
    {
      (*destX60Qh_586) = NIM_NIL;
      returnLabelX60Qh_587: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_17 = X60Qx_72.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_588 = (&X60Qx_72.fld_1);
    {
      (*destX60Qh_588) = NIM_NIL;
      returnLabelX60Qh_589: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qtmp_16, X60Qtmp_17);
  if  (X60QcanRaise_0.fld_0) {
    result_7.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_592 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_592) {
              NB8 X60QxX60Qh_593 = arcDec_0_sysvq0asl((&(*destX60Qh_592).r_00));
              if  (X60QxX60Qh_593) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_592).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_592);}
              ;}
            ;
            returnLabelX60Qh_594: ;}}
        returnLabelX60Qh_591: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_597 = X60Qx_72.fld_1;
          {
            if  (destX60Qh_597) {
              NB8 X60QxX60Qh_598 = arcDec_0_sysvq0asl((&(*destX60Qh_597).r_00));
              if  (X60QxX60Qh_598) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_597).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_597);}
              ;}
            ;
            returnLabelX60Qh_599: ;}}
        returnLabelX60Qh_596: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_602 = X60Qx_71.fld_1;
          {
            if  (destX60Qh_602) {
              NB8 X60QxX60Qh_603 = arcDec_0_sysvq0asl((&(*destX60Qh_602).r_00));
              if  (X60QxX60Qh_603) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_602).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_602);}
              ;}
            ;
            returnLabelX60Qh_604: ;}}
        returnLabelX60Qh_601: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_607 = X60Qx_70.fld_1;
          {
            if  (destX60Qh_607) {
              NB8 X60QxX60Qh_608 = arcDec_0_sysvq0asl((&(*destX60Qh_607).r_00));
              if  (X60QxX60Qh_608) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_607).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_607);}
              ;}
            ;
            returnLabelX60Qh_609: ;}}
        returnLabelX60Qh_606: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_612 = X60Qx_69.fld_1;
          {
            if  (destX60Qh_612) {
              NB8 X60QxX60Qh_613 = arcDec_0_sysvq0asl((&(*destX60Qh_612).r_00));
              if  (X60QxX60Qh_613) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_612).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_612);}
              ;}
            ;
            returnLabelX60Qh_614: ;}}
        returnLabelX60Qh_611: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_617 = rows_1.fld_1;
          {
            if  (destX60Qh_617) {
              NB8 X60QxX60Qh_618 = arcDec_0_sysvq0asl((&(*destX60Qh_617).r_00));
              if  (X60QxX60Qh_618) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_617).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_617);}
              ;}
            ;
            returnLabelX60Qh_619: ;}}
        returnLabelX60Qh_616: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_7.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_620 = (*X60Qlhs_18);
    {
      if  (destX60Qh_620) {
        NB8 X60QxX60Qh_621 = arcDec_0_sysvq0asl((&(*destX60Qh_620).r_00));
        if  (X60QxX60Qh_621) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_620).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_620);}
        ;}
      ;
      returnLabelX60Qh_622: ;}}
  (*X60Qlhs_18) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_623 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_623) = NIM_NIL;
      returnLabelX60Qh_624: ;}}
  if  ((*m_1).settings_0.whiten_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_73 = scale_0_pcahx4ucm((&(*m_1)));
      if  (X60Qx_73.fld_0) {
        result_7.fld_0 = X60Qx_73.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_73.fld_1);
            returnLabelX60Qh_626: ;}}
        {
          {
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_0.fld_1);
            returnLabelX60Qh_628: ;}}
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_72);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_71);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_70);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_53;
        return result_7;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_19 = X60Qx_73.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60Qx_73.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(result_7.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = slashQ_0_opeox9hqg(X60Qxc_4, X60Qtmp_19);
      if  (X60QcanRaise_1.fld_0) {
        result_7.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_73);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_72);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_71);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_70);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_54;
        return result_7;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_20 = (&result_7.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((*X60Qlhs_20));
      (*X60Qlhs_20) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_73);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_72);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_71);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_70);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qx_69);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_1);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
  exc_0_sysvq0asl = X60QexitExc_55;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm inverseTransform_0_pcahx4ucm(FittedPCA_0_pcahx4ucm* m_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Z_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_8;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_631 = (&(*(&result_8)).fld_1);
        {
          (*destX60Qh_631) = NIM_NIL;
          returnLabelX60Qh_632: ;}}
      returnLabelX60Qh_630: ;}}
  result_8.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rows_2 = checkedRows_0_cheybldiy1(Z_0, (*m_2).nComponents_0);
  if  (rows_2.fld_0) {
    result_8.fld_0 = rows_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_635 = rows_2.fld_1;
          {
            if  (destX60Qh_635) {
              NB8 X60QxX60Qh_636 = arcDec_0_sysvq0asl((&(*destX60Qh_635).r_00));
              if  (X60QxX60Qh_636) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_635).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_635);}
              ;}
            ;
            returnLabelX60Qh_637: ;}}
        returnLabelX60Qh_634: ;}}
    exc_0_sysvq0asl = X60QexitExc_56;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_74;
  {
    {
      (*(&X60Qx_74)) = NIM_NIL;
      returnLabelX60Qh_639: ;}}
  if  ((*m_2).settings_0.whiten_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_75 = sqrt_0_funtz6gny((*m_2).explainedVariance_0);
      if  (X60Qx_75.fld_0) {
        result_8.fld_0 = X60Qx_75.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_642 = X60Qx_75.fld_1;
              {
                if  (destX60Qh_642) {
                  NB8 X60QxX60Qh_643 = arcDec_0_sysvq0asl((&(*destX60Qh_642).r_00));
                  if  (X60QxX60Qh_643) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_642).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_642);}
                  ;}
                ;
                returnLabelX60Qh_644: ;}}
            returnLabelX60Qh_641: ;}}
        {
          {
            if  (X60Qx_74) {
              NB8 X60QxX60Qh_646 = arcDec_0_sysvq0asl((&(*X60Qx_74).r_00));
              if  (X60QxX60Qh_646) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_74).d_00);
                deallocFixed_0_sysvq0asl(X60Qx_74);}
              ;}
            ;
            returnLabelX60Qh_647: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_650 = rows_2.fld_1;
              {
                if  (destX60Qh_650) {
                  NB8 X60QxX60Qh_651 = arcDec_0_sysvq0asl((&(*destX60Qh_650).r_00));
                  if  (X60QxX60Qh_651) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_650).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_650);}
                  ;}
                ;
                returnLabelX60Qh_652: ;}}
            returnLabelX60Qh_649: ;}}
        exc_0_sysvq0asl = X60QexitExc_57;
        return result_8;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_21 = rows_2.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_653 = (&rows_2.fld_1);
        {
          (*destX60Qh_653) = NIM_NIL;
          returnLabelX60Qh_654: ;}}
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_22 = X60Qx_75.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_655 = (&X60Qx_75.fld_1);
        {
          (*destX60Qh_655) = NIM_NIL;
          returnLabelX60Qh_656: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_76 = starQ_0_opeox9hqg(X60Qtmp_21, X60Qtmp_22);
      if  (X60Qx_76.fld_0) {
        result_8.fld_0 = X60Qx_76.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_659 = X60Qx_76.fld_1;
              {
                if  (destX60Qh_659) {
                  NB8 X60QxX60Qh_660 = arcDec_0_sysvq0asl((&(*destX60Qh_659).r_00));
                  if  (X60QxX60Qh_660) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_659).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_659);}
                  ;}
                ;
                returnLabelX60Qh_661: ;}}
            returnLabelX60Qh_658: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_664 = X60Qx_75.fld_1;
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
            if  (X60Qx_74) {
              NB8 X60QxX60Qh_668 = arcDec_0_sysvq0asl((&(*X60Qx_74).r_00));
              if  (X60QxX60Qh_668) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_74).d_00);
                deallocFixed_0_sysvq0asl(X60Qx_74);}
              ;}
            ;
            returnLabelX60Qh_669: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_672 = rows_2.fld_1;
              {
                if  (destX60Qh_672) {
                  NB8 X60QxX60Qh_673 = arcDec_0_sysvq0asl((&(*destX60Qh_672).r_00));
                  if  (X60QxX60Qh_673) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_672).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_672);}
                  ;}
                ;
                returnLabelX60Qh_674: ;}}
            returnLabelX60Qh_671: ;}}
        exc_0_sysvq0asl = X60QexitExc_58;
        return result_8;}
      ;
      X60Qx_74 = X60Qx_76.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_675 = (&X60Qx_76.fld_1);
        {
          (*destX60Qh_675) = NIM_NIL;
          returnLabelX60Qh_676: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_679 = X60Qx_76.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_684 = X60Qx_75.fld_1;
            {
              if  (destX60Qh_684) {
                NB8 X60QxX60Qh_685 = arcDec_0_sysvq0asl((&(*destX60Qh_684).r_00));
                if  (X60QxX60Qh_685) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_684).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_684);}
                ;}
              ;
              returnLabelX60Qh_686: ;}}
          returnLabelX60Qh_683: ;}}}}
  else {
    {
      X60Qx_74 = rows_2.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_687 = (&rows_2.fld_1);
        {
          (*destX60Qh_687) = NIM_NIL;
          returnLabelX60Qh_688: ;}}}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* stretched_0 = X60Qx_74;
  {
    {
      (*(&X60Qx_74)) = NIM_NIL;
      returnLabelX60Qh_690: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_77 = XE2QX88QX99Q_0_opeox9hqg(stretched_0, (*m_2).components_0);
  if  (X60Qx_77.fld_0) {
    result_8.fld_0 = X60Qx_77.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_693 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_693) {
              NB8 X60QxX60Qh_694 = arcDec_0_sysvq0asl((&(*destX60Qh_693).r_00));
              if  (X60QxX60Qh_694) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_693).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_693);}
              ;}
            ;
            returnLabelX60Qh_695: ;}}
        returnLabelX60Qh_692: ;}}
    {
      {
        if  (stretched_0) {
          NB8 X60QxX60Qh_697 = arcDec_0_sysvq0asl((&(*stretched_0).r_00));
          if  (X60QxX60Qh_697) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*stretched_0).d_00);
            deallocFixed_0_sysvq0asl(stretched_0);}
          ;}
        ;
        returnLabelX60Qh_698: ;}}
    {
      {
        if  (X60Qx_74) {
          NB8 X60QxX60Qh_700 = arcDec_0_sysvq0asl((&(*X60Qx_74).r_00));
          if  (X60QxX60Qh_700) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_74).d_00);
            deallocFixed_0_sysvq0asl(X60Qx_74);}
          ;}
        ;
        returnLabelX60Qh_701: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_704 = rows_2.fld_1;
          {
            if  (destX60Qh_704) {
              NB8 X60QxX60Qh_705 = arcDec_0_sysvq0asl((&(*destX60Qh_704).r_00));
              if  (X60QxX60Qh_705) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_704).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_704);}
              ;}
            ;
            returnLabelX60Qh_706: ;}}
        returnLabelX60Qh_703: ;}}
    exc_0_sysvq0asl = X60QexitExc_59;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_23 = X60Qx_77.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_707 = (&X60Qx_77.fld_1);
    {
      (*destX60Qh_707) = NIM_NIL;
      returnLabelX60Qh_708: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_709 = (*m_2).mean_0;
    {
      if  (srcX60Qh_709) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_709).r_00));}
      ;
      X60Qxc_5 = srcX60Qh_709;
      returnLabelX60Qh_711: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_23, X60Qxc_5);
  if  (X60QcanRaise_0.fld_0) {
    result_8.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_714 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_714) {
              NB8 X60QxX60Qh_715 = arcDec_0_sysvq0asl((&(*destX60Qh_714).r_00));
              if  (X60QxX60Qh_715) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_714).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_714);}
              ;}
            ;
            returnLabelX60Qh_716: ;}}
        returnLabelX60Qh_713: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_719 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_719) {
              NB8 X60QxX60Qh_720 = arcDec_0_sysvq0asl((&(*destX60Qh_719).r_00));
              if  (X60QxX60Qh_720) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_719).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_719);}
              ;}
            ;
            returnLabelX60Qh_721: ;}}
        returnLabelX60Qh_718: ;}}
    {
      {
        if  (stretched_0) {
          NB8 X60QxX60Qh_723 = arcDec_0_sysvq0asl((&(*stretched_0).r_00));
          if  (X60QxX60Qh_723) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*stretched_0).d_00);
            deallocFixed_0_sysvq0asl(stretched_0);}
          ;}
        ;
        returnLabelX60Qh_724: ;}}
    {
      {
        if  (X60Qx_74) {
          NB8 X60QxX60Qh_726 = arcDec_0_sysvq0asl((&(*X60Qx_74).r_00));
          if  (X60QxX60Qh_726) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_74).d_00);
            deallocFixed_0_sysvq0asl(X60Qx_74);}
          ;}
        ;
        returnLabelX60Qh_727: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_730 = rows_2.fld_1;
          {
            if  (destX60Qh_730) {
              NB8 X60QxX60Qh_731 = arcDec_0_sysvq0asl((&(*destX60Qh_730).r_00));
              if  (X60QxX60Qh_731) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_730).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_730);}
              ;}
            ;
            returnLabelX60Qh_732: ;}}
        returnLabelX60Qh_729: ;}}
    exc_0_sysvq0asl = X60QexitExc_60;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_8.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_733 = (*X60Qlhs_24);
    {
      if  (destX60Qh_733) {
        NB8 X60QxX60Qh_734 = arcDec_0_sysvq0asl((&(*destX60Qh_733).r_00));
        if  (X60QxX60Qh_734) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_733).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_733);}
        ;}
      ;
      returnLabelX60Qh_735: ;}}
  (*X60Qlhs_24) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_736 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_736) = NIM_NIL;
      returnLabelX60Qh_737: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_740 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_740) {
            NB8 X60QxX60Qh_741 = arcDec_0_sysvq0asl((&(*destX60Qh_740).r_00));
            if  (X60QxX60Qh_741) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_740).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_740);}
            ;}
          ;
          returnLabelX60Qh_742: ;}}
      returnLabelX60Qh_739: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_745 = X60Qx_77.fld_1;
        {
          if  (destX60Qh_745) {
            NB8 X60QxX60Qh_746 = arcDec_0_sysvq0asl((&(*destX60Qh_745).r_00));
            if  (X60QxX60Qh_746) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_745).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_745);}
            ;}
          ;
          returnLabelX60Qh_747: ;}}
      returnLabelX60Qh_744: ;}}
  {
    {
      if  (stretched_0) {
        NB8 X60QxX60Qh_749 = arcDec_0_sysvq0asl((&(*stretched_0).r_00));
        if  (X60QxX60Qh_749) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*stretched_0).d_00);
          deallocFixed_0_sysvq0asl(stretched_0);}
        ;}
      ;
      returnLabelX60Qh_750: ;}}
  {
    {
      if  (X60Qx_74) {
        NB8 X60QxX60Qh_752 = arcDec_0_sysvq0asl((&(*X60Qx_74).r_00));
        if  (X60QxX60Qh_752) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qx_74).d_00);
          deallocFixed_0_sysvq0asl(X60Qx_74);}
        ;}
      ;
      returnLabelX60Qh_753: ;}}
  {
    {
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(rows_2.fld_1);
      returnLabelX60Qh_755: ;}}
  exc_0_sysvq0asl = X60QexitExc_61;
  return result_8;}
void eQdestroyQ_SX46ittedX50X43X41X2e0X2epcahx4ucm_0_pcahx4ucm(FittedPCA_0_pcahx4ucm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_800 = (*dest_0).mean_0;
    {
      if  (destX60Qh_800) {
        NB8 X60QxX60Qh_801 = arcDec_0_sysvq0asl((&(*destX60Qh_800).r_00));
        if  (X60QxX60Qh_801) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_800).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_800);}
        ;}
      ;
      returnLabelX60Qh_802: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_803 = (*dest_0).singularValues_0;
    {
      if  (destX60Qh_803) {
        NB8 X60QxX60Qh_804 = arcDec_0_sysvq0asl((&(*destX60Qh_803).r_00));
        if  (X60QxX60Qh_804) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_803).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_803);}
        ;}
      ;
      returnLabelX60Qh_805: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_806 = (*dest_0).explainedVarianceRatio_0;
    {
      if  (destX60Qh_806) {
        NB8 X60QxX60Qh_807 = arcDec_0_sysvq0asl((&(*destX60Qh_806).r_00));
        if  (X60QxX60Qh_807) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_806).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_806);}
        ;}
      ;
      returnLabelX60Qh_808: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_809 = (*dest_0).explainedVariance_0;
    {
      if  (destX60Qh_809) {
        NB8 X60QxX60Qh_810 = arcDec_0_sysvq0asl((&(*destX60Qh_809).r_00));
        if  (X60QxX60Qh_810) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_809).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_809);}
        ;}
      ;
      returnLabelX60Qh_811: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_812 = (*dest_0).components_0;
    {
      if  (destX60Qh_812) {
        NB8 X60QxX60Qh_813 = arcDec_0_sysvq0asl((&(*destX60Qh_812).r_00));
        if  (X60QxX60Qh_813) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_812).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_812);}
        ;}
      ;
      returnLabelX60Qh_814: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_92 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_92) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_906 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_906) = NIM_NIL;
      returnLabelX60Qh_907: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_pcahx4ucm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_908 = dest_0.fld_1;
    {
      if  (destX60Qh_908) {
        NB8 X60QxX60Qh_909 = arcDec_0_sysvq0asl((&(*destX60Qh_908).r_00));
        if  (X60QxX60Qh_909) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_908).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_908);}
        ;}
      ;
      returnLabelX60Qh_910: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_pcahx4ucm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_934 = dest_0.fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_936 = destX60Qh_934.fld_0;
        {
          if  (destX60Qh_936) {
            NB8 X60QxX60Qh_937 = arcDec_0_sysvq0asl((&(*destX60Qh_936).r_00));
            if  (X60QxX60Qh_937) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_936).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_936);}
            ;}
          ;
          returnLabelX60Qh_938: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_939 = destX60Qh_934.fld_1;
        {
          if  (destX60Qh_939) {
            NB8 X60QxX60Qh_940 = arcDec_0_sysvq0asl((&(*destX60Qh_939).r_00));
            if  (X60QxX60Qh_940) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_939).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_939);}
            ;}
          ;
          returnLabelX60Qh_941: ;}}
      returnLabelX60Qh_935: ;}}}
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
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
