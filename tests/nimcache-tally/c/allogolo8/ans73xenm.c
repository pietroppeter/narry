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
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Pair_0_opt6oz4ft1 Pair_0_opt6oz4ft1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct openArray_0_I3bzrjr1_ans73xenm{
  RefArg_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_I3bzrjr1_ans73xenm;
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
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct HSlice_0_Ii5kgy01_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_Ii5kgy01_ans73xenm;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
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
typedef struct X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  NF64 fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm{
  Index_0_braz3ue8c a[IL64(1)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  Descent_0_opt6oz4ft1 fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm{
  NI64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  Descent_0_opt6oz4ft1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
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
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I83u3f8_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm* x_7);
seq_0_I2o7qlg1_ans73xenm atQ_0_I15pl661_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm a_17);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_1_Ih0z3b6_ans73xenm(seq_0_I2o7qlg1_ans73xenm* s_10);
seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline HSlice_0_Ii5kgy01_ans73xenm ___1_It2rgl21_ans73xenm(NI64 a_20, NI64 b_5);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_ans73xenm(NI64 sizeX60Qb_2);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_ans73xenm(NI64 sizeX60Qb_4);
void eQdestroy_1_Iqer3mv1_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_34);
seq_0_Izimvvd1_ans73xenm eQdup_1_Imfj8kj_ans73xenm(seq_0_Izimvvd1_ans73xenm a_32);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm* dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_ans73xenm(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0);
void eQdestroyQ_AtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0);
void eQdestroyQ_AtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_0_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern Values_0_val65rcmq1 toValues_0_con0ljxz8(RefArray_0_ref3e1grm1* a_0, NB8* ok_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern RefArray_0_ref3e1grm1 arrayArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_4, string_0_sysvq0asl name_4);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern DType_0_dtyez3dct1 dtypeNamed_0_dtyez3dct1(string_0_sysvq0asl s_0, NB8* ok_0);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
extern ErrorCode_0_sysvq0asl settled_0_defnmf4di(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 b_3);
extern void eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
extern seq_0_Ijmiee61_con0ljxz8 eQdup_1_Iwccgs4_con0ljxz8(seq_0_Ijmiee61_con0ljxz8 a_91);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expandDims_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_96, NI64 axis_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_46, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_46);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern NI64 before_0_braz3ue8c(NI64 last_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm T_5_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_95);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
extern Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_122, NI64 axis_16, NB8 keepdims_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_92, NF64 x2_92);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm exp_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_110, NI64 axis_8, NB8 keepdims_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_7_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm log_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_23, NF64 x2_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_3_opeox9hqg(NF64 x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm concat_0_funtz6gny(openArray_0_Ilo3aqy1_ans73xenm arrays_1, NI64 axis_36);
extern RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3);
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_0_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_0, Backend_0_dis5o5k5u1 backend_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_3_funtz6gny(NI64 stop_4, Backend_0_dis5o5k5u1 backend_37);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, NI64 x2_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_3_opeox9hqg(NF64 x1_42, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_42);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_41, NI64 x2_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_9, NF64 x2_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sin_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_10);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cos_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_11);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_3_opeox9hqg(NF64 x1_25, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_25);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_3_opeox9hqg(NF64 x1_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_11);
extern Index_0_braz3ue8c toIndex_3_braz3ue8c(HSlice_0_Ii5kgy01_ans73xenm s_1);
extern void eQwasmovedQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Descent_0_opt6oz4ft1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm lbfgs_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x0_0, NF64 gtol_0, NF64 ftol_0, NI64 maxiter_0, NI64 maxcor_0, NI64 maxls_0, NI64 maxfun_0);
extern void eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Descent_0_opt6oz4ft1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_24, seq_0_Iotb7mc_alg6wab0a shape_2);
extern ErrorCode_0_sysvq0asl tell_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_5, NF64 fun_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* jac_0);
extern Index_0_braz3ue8c startingAt_0_braz3ue8c(NI64 first_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_135, NB8 keepdims_26);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern RefArg_0_ref3e1grm1 eQdupQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* src_0);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
LongString_0_sysvq0asl const strlit_0_I8109438712584922037_ans73xenm = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "intercept"}
;
LongString_0_sysvq0asl const strlit_0_I5021836085480680314_ans73xenm = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "at-the-bottom"}
;
LongString_0_sysvq0asl const strlit_0_I7546566096127368929_ans73xenm = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exponentials"}
;
LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm = {
  .fullLen_0 = IL64(85), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/seqimpl.nim(245, 41): i < s.len [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm = {
  .fullLen_0 = IL64(82), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/seqimpl.nim(245, 41): 0 <= i [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I1217903439175288556_ans73xenm = {
  .fullLen_0 = IL64(86), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/openarrays.nim(10, 49): 0 <= idx [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I15481615969907068260_ans73xenm = {
  .fullLen_0 = IL64(89), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/openarrays.nim(10, 49): idx < x.len [AssertionDefect]\012"}
;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm number_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_0;
  result_0.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_0 = values_1_bachjlq201(a_0);
  if  (X60Qx_0.fld_0) {
    result_0.fld_0 = X60Qx_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_0)).fld_1));
        returnLabelX60Qh_2: ;}}
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_0;}
  ;
  NF64* X60Qx_1;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_3 = (&X60Qx_0.fld_1.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_3).len_0))) {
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
          X60Qx_1 = (&(*(&(*sX60Qh_3))).data_0[IL64(0)]);
          returnLabelX60Qh_10: ;}}
      returnLabelX60Qh_6: ;}}
  result_0.fld_1 = (*X60Qx_1);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_0)).fld_1));
      returnLabelX60Qh_12: ;}}
  exc_0_sysvq0asl = X60QexitExc_1;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm toArray_0_ans73xenm(RefArray_0_ref3e1grm1* a_1, Backend_0_dis5o5k5u1 backend_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_1;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_15 = (&(*(&result_1)).fld_1);
        {
          (*destX60Qh_15) = NIM_NIL;
          returnLabelX60Qh_16: ;}}
      returnLabelX60Qh_14: ;}}
  result_1.fld_0 = IL64(0);
  NB8 ok_0 = NIM_TRUE;
  Values_0_val65rcmq1 X60Qx_2 = toValues_0_con0ljxz8((&(*a_1)), (&ok_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = asarray_0_bachjlq201((&X60Qx_2), backend_0);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_19 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_19) {
              NB8 X60QxX60Qh_20 = arcDec_0_sysvq0asl((&(*destX60Qh_19).r_00));
              if  (X60QxX60Qh_20) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_19).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_19);}
              ;}
            ;
            returnLabelX60Qh_21: ;}}
        returnLabelX60Qh_18: ;}}
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_2));
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&result_1.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_22 = (*X60Qlhs_0);
    {
      if  (destX60Qh_22) {
        NB8 X60QxX60Qh_23 = arcDec_0_sysvq0asl((&(*destX60Qh_22).r_00));
        if  (X60QxX60Qh_23) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_22).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_22);}
        ;}
      ;
      returnLabelX60Qh_24: ;}}
  (*X60Qlhs_0) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_25 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_25) = NIM_NIL;
      returnLabelX60Qh_26: ;}}
  if  ((!ok_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_29 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_29) {
            NB8 X60QxX60Qh_30 = arcDec_0_sysvq0asl((&(*destX60Qh_29).r_00));
            if  (X60QxX60Qh_30) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_29).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_29);}
            ;}
          ;
          returnLabelX60Qh_31: ;}}
      returnLabelX60Qh_28: ;}}
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_2));
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm given_0_ans73xenm(RefCase_0_ref3e1grm1* c_0, string_0_sysvq0asl name_0, Backend_0_dis5o5k5u1 backend_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&result_2));
  result_2.fld_0 = IL64(0);
  RefArray_0_ref3e1grm1 X60Qx_3 = arrayArg_0_ref3e1grm1((&(*c_0)), name_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = toArray_0_ans73xenm((&X60Qx_3), backend_1);
  if  (X60QcanRaise_0.fld_0) {
    result_2.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_0);
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_3));
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_1 = (&result_2.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_1));
  (*X60Qlhs_1) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_0);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_3));
  exc_0_sysvq0asl = X60QexitExc_5;
  return result_2;}
NB8 heldBy_0_ans73xenm(RefCase_0_ref3e1grm1* c_1, Backend_0_dis5o5k5u1 backend_2){
  NB8 result_3;
  result_3 = NIM_TRUE;
  NB8 ok_1 = NIM_TRUE;
  openArray_0_I3bzrjr1_ans73xenm X60Qx_4;
  {
    seq_0_I0tuylb_ans73xenm* sX60Qh_32 = (&(*c_1).args_0);
    {
      RefArg_0_ref3e1grm1* X60QxX60Qh_34;
      {
        {
          X60QxX60Qh_34 = (*sX60Qh_32).data_0;
          returnLabelX60Qh_38: ;}}
      X60Qx_4 = (openArray_0_I3bzrjr1_ans73xenm){
        .a_0 = X60QxX60Qh_34, .len_0 = (*sX60Qh_32).len_0}
      ;
      returnLabelX60Qh_35: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = X60Qx_4.len_0;
        returnLabelX60Qh_41: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          RefArg_0_ref3e1grm1* X60Qii_2;
          {
            {
              X60Qii_2 = (&X60Qx_4.a_0[X60Qii_0]);
              returnLabelX60Qh_45: ;}}
          {
            {
              NB8 X60Qii_4 = eqQ_21_sysvq0asl((*X60Qii_2).kind_0, (string_0_sysvq0asl){
                .bytes_0 = 133459438887173ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_4)) {
                {
                  goto X60Qii_7;}}
              ;
              {
                DType_0_dtyez3dct1 X60Qii_5 = dtypeNamed_0_dtyez3dct1((*X60Qii_2).arr_0.dtype_0, (&ok_1));
                NB8 X60Qii_6 = held_0_defnmf4di(X60Qii_5, backend_2);
                if  (X60Qii_6) {
                  {
                    goto X60Qii_7;}}
                ;}
              result_3 = NIM_FALSE;}
            X60Qii_7: ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = X60Qx_4.len_0;
            returnLabelX60Qh_48: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm wanted_0_ans73xenm(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_1, Backend_0_dis5o5k5u1 backend_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&result_5));
  result_5.fld_0 = IL64(0);
  NB8 ok_2 = NIM_TRUE;
  RefArray_0_ref3e1grm1 X60Qx_9 = answer_0_ref3e1grm1((&(*c_2)), name_1);
  Values_0_val65rcmq1 v_1 = toValues_0_con0ljxz8((&X60Qx_9), (&ok_2));
  if  ((!ok_2)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = settled_0_defnmf4di((&v_1), backend_3);
  if  (X60QcanRaise_0) {
    result_5.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_1));
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_9));
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_1), backend_3);
  if  (X60QcanRaise_1.fld_0) {
    result_5.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_1);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_1));
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_9));
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&result_5.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_2));
  (*X60Qlhs_2) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_9));
  exc_0_sysvq0asl = X60QexitExc_8;
  return result_5;}
RefArray_0_ref3e1grm1 toRef_0_ans73xenm(Values_0_val65rcmq1* v_0){
  RefArray_0_ref3e1grm1 result_6;
  eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&result_6));
  string_0_sysvq0asl X60Qx_10 = name_0_dtyez3dct1((*v_0).dtype_0);
  string_0_sysvq0asl X60Qtmp_3 = X60Qx_10;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_0 = eQdup_1_Is27omc_alg6wab0a((*v_0).shape_0);
  seq_0_Izimvvd1_ans73xenm X60Qxc_1 = eQdup_1_Imfj8kj_ans73xenm((*v_0).f_0);
  seq_0_Iotb7mc_alg6wab0a X60Qxc_2 = eQdup_1_Is27omc_alg6wab0a((*v_0).i_0);
  seq_0_Ijmiee61_con0ljxz8 X60Qxc_3 = eQdup_1_Iwccgs4_con0ljxz8((*v_0).u_0);
  result_6 = (RefArray_0_ref3e1grm1){
    .dtype_0 = X60Qtmp_3, .shape_0 = X60Qxc_0, .f_0 = X60Qxc_1, .i_0 = X60Qxc_2, .u_0 = X60Qxc_3}
  ;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm columnsOfOnes_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* classes_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&result_7));
  result_7.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_11 = expandDims_0_funtz6gny(y_0, IL64(1));
  if  (X60Qx_11.fld_0) {
    result_7.fld_0 = X60Qx_11.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_11);
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_12 = eqQ_0_opeox9hqg(X60Qx_11.fld_1, classes_0);
  if  (X60Qx_12.fld_0) {
    result_7.fld_0 = X60Qx_12.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_12);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_11);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_0 = astype_0_bachjlq201(X60Qx_12.fld_1, IL64(10), NIM_TRUE);
  if  (all_0.fld_0) {
    result_7.fld_0 = all_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(all_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_12);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_11);
    exc_0_sysvq0asl = X60QexitExc_11;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_13;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_13));
  seq_0_Iotb7mc_alg6wab0a X60Qx_14 = shape_0_bachjlq201(classes_0);
  NI64* X60Qx_15 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_14), IL64(0));
  if  ((*X60Qx_15) == IL64(2)) {
    {
      Index_0_braz3ue8c X60Qx_16 = specialIndex_0_braz3ue8c(IL64(2));
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_17 = ___1_If4noih_ans73xenm(IL64(1), IL64(1));
      Index_0_braz3ue8c X60Qx_18 = toIndex_2_braz3ue8c(X60Qx_17);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_16, X60Qx_18}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_19 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20 = index_0_braz3ue8c(all_0.fld_1, X60Qx_19);
      if  (X60Qx_20.fld_0) {
        result_7.fld_0 = X60Qx_20.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_20);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_18));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_16));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_14);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_13);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(all_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_12);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_11);
        exc_0_sysvq0asl = X60QexitExc_12;
        return result_7;}
      ;
      X60Qx_13 = X60Qx_20.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_20.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_20);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_18));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_16));}}
  else {
    {
      X60Qx_13 = all_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&all_0.fld_1));}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_7.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_4));
  (*X60Qlhs_4) = X60Qx_13;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_14);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(all_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_12);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_11);
  exc_0_sysvq0asl = X60QexitExc_13;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm lossAndSlope_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Y_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* w_0, NF64 alpha_0, NB8 intercept_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm result_9;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_ans73xenm((&result_9));
  result_9.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_21 = shape_0_bachjlq201(X_0);
  NI64* X60Qx_22 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_21), IL64(0));
  NF64 n_0 = ((NF64)(*X60Qx_22));
  seq_0_Iotb7mc_alg6wab0a X60Qx_23 = shape_0_bachjlq201(X_0);
  NI64* X60Qx_24 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_23), IL64(1));
  NI64 d_0 = (*X60Qx_24);
  seq_0_Iotb7mc_alg6wab0a X60Qx_25 = shape_0_bachjlq201(Y_0);
  NI64* X60Qx_26 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_25), IL64(1));
  NB8 two_0 = ((*X60Qx_26) == IL64(1));
  Index_0_braz3ue8c X60Qx_27 = specialIndex_0_braz3ue8c(IL64(2));
  NI64 X60Qx_28 = before_0_braz3ue8c(d_0);
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_29 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_28);
  Index_0_braz3ue8c X60Qx_30 = toIndex_2_braz3ue8c(X60Qx_29);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_27, X60Qx_30}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_31 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm coef_1 = index_0_braz3ue8c(w_0, X60Qx_31);
  if  (coef_1.fld_0) {
    result_9.fld_0 = coef_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_32 = T_5_funtz6gny(coef_1.fld_1);
  if  (X60Qx_32.fld_0) {
    result_9.fld_0 = X60Qx_32.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm z_0 = XE2QX88QX99Q_0_opeox9hqg(X_0, X60Qx_32.fld_1);
  if  (z_0.fld_0) {
    result_9.fld_0 = z_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_9;}
  ;
  if  (intercept_0) {
    {
      Index_0_braz3ue8c X60Qx_33 = specialIndex_0_braz3ue8c(IL64(2));
      Index_0_braz3ue8c X60Qx_34 = toIndex_0_braz3ue8c(d_0);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_33, X60Qx_34}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_35 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_36 = index_0_braz3ue8c(w_0, X60Qx_35);
      if  (X60Qx_36.fld_0) {
        result_9.fld_0 = X60Qx_36.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_36);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_34));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_17;
        return result_9;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = z_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&z_0.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qx_36.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_36.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_5, X60Qtmp_6);
      if  (X60QcanRaise_0.fld_0) {
        result_9.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_36);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_34));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_18;
        return result_9;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&z_0.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_7));
      (*X60Qlhs_7) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_36);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_34));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm top_0 = max_1_funtz6gny(z_0.fld_1, IL64(1), NIM_TRUE);
  if  (top_0.fld_0) {
    result_9.fld_0 = top_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_9;}
  ;
  if  (two_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = maximum_0_witlvx8bf(top_0.fld_1, 0.0);
      if  (X60QcanRaise_1.fld_0) {
        result_9.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_20;
        return result_9;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&top_0.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_8));
      (*X60Qlhs_8) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_1);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_37 = minusQ_0_opeox9hqg(X60Qxc_4, X60Qxc_5);
  if  (X60Qx_37.fld_0) {
    result_9.fld_0 = X60Qx_37.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_38 = exp_0_funtz6gny(X60Qx_37.fld_1);
  if  (X60Qx_38.fld_0) {
    result_9.fld_0 = X60Qx_38.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm total_0 = sum_1_funtz6gny(X60Qx_38.fld_1, IL64(1), NIM_TRUE);
  if  (total_0.fld_0) {
    result_9.fld_0 = total_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_23;
    return result_9;}
  ;
  if  (two_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_39 = minusQ_7_opeox9hqg(top_0.fld_1);
      if  (X60Qx_39.fld_0) {
        result_9.fld_0 = X60Qx_39.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_39);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_24;
        return result_9;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_40 = exp_0_funtz6gny(X60Qx_39.fld_1);
      if  (X60Qx_40.fld_0) {
        result_9.fld_0 = X60Qx_40.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_40);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_39);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_25;
        return result_9;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = total_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&total_0.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qx_40.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_40.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = plusQ_0_opeox9hqg(X60Qtmp_9, X60Qtmp_10);
      if  (X60QcanRaise_2.fld_0) {
        result_9.fld_0 = X60QcanRaise_2.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_40);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_39);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_26;
        return result_9;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&total_0.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_11));
      (*X60Qlhs_11) = X60QcanRaise_2.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60QcanRaise_2.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_2);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_40);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_39);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_6 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_7 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_41 = minusQ_0_opeox9hqg(X60Qxc_6, X60Qxc_7);
  if  (X60Qx_41.fld_0) {
    result_9.fld_0 = X60Qx_41.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_27;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_42 = exp_0_funtz6gny(X60Qx_41.fld_1);
  if  (X60Qx_42.fld_0) {
    result_9.fld_0 = X60Qx_42.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_12 = X60Qx_42.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_42.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_8 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm P_0 = slashQ_0_opeox9hqg(X60Qtmp_12, X60Qxc_8);
  if  (P_0.fld_0) {
    result_9.fld_0 = P_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_29;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_43 = log_0_funtz6gny(total_0.fld_1);
  if  (X60Qx_43.fld_0) {
    result_9.fld_0 = X60Qx_43.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = top_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&top_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_14 = X60Qx_43.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_43.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_44 = plusQ_0_opeox9hqg(X60Qtmp_13, X60Qtmp_14);
  if  (X60Qx_44.fld_0) {
    result_9.fld_0 = X60Qx_44.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_31;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_45 = sum_1_funtz6gny(X60Qx_44.fld_1, IL64(1), NIM_FALSE);
  if  (X60Qx_45.fld_0) {
    result_9.fld_0 = X60Qx_45.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_32;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_15 = z_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&z_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_9 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_46 = starQ_0_opeox9hqg(X60Qxc_9, X60Qtmp_15);
  if  (X60Qx_46.fld_0) {
    result_9.fld_0 = X60Qx_46.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_33;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_47 = sum_1_funtz6gny(X60Qx_46.fld_1, IL64(1), NIM_FALSE);
  if  (X60Qx_47.fld_0) {
    result_9.fld_0 = X60Qx_47.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_34;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_16 = X60Qx_45.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_45.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_17 = X60Qx_47.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_47.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm each_0 = minusQ_0_opeox9hqg(X60Qtmp_16, X60Qtmp_17);
  if  (each_0.fld_0) {
    result_9.fld_0 = each_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_35;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_48 = sum_0_funtz6gny(each_0.fld_1, NIM_FALSE);
  if  (X60Qx_48.fld_0) {
    result_9.fld_0 = X60Qx_48.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_18 = X60Qx_48.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_48.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_49 = slashQ_1_opeox9hqg(X60Qtmp_18, n_0);
  if  (X60Qx_49.fld_0) {
    result_9.fld_0 = X60Qx_49.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_37;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_10 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_11 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_50 = starQ_0_opeox9hqg(X60Qxc_10, X60Qxc_11);
  if  (X60Qx_50.fld_0) {
    result_9.fld_0 = X60Qx_50.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_51 = sum_0_funtz6gny(X60Qx_50.fld_1, NIM_FALSE);
  if  (X60Qx_51.fld_0) {
    result_9.fld_0 = X60Qx_51.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_39;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_19 = X60Qx_51.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_51.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_52 = starQ_3_opeox9hqg(((NF64)(alpha_0 / ((NF64)(2.0 * n_0)))), X60Qtmp_19);
  if  (X60Qx_52.fld_0) {
    result_9.fld_0 = X60Qx_52.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_40;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_20 = X60Qx_49.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_49.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_21 = X60Qx_52.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_52.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm loss_0 = plusQ_0_opeox9hqg(X60Qtmp_20, X60Qtmp_21);
  if  (loss_0.fld_0) {
    result_9.fld_0 = loss_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_41;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_12 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_13 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_53 = minusQ_0_opeox9hqg(X60Qxc_12, X60Qxc_13);
  if  (X60Qx_53.fld_0) {
    result_9.fld_0 = X60Qx_53.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_42;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_54 = T_5_funtz6gny(X60Qx_53.fld_1);
  if  (X60Qx_54.fld_0) {
    result_9.fld_0 = X60Qx_54.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_43;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_55 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_54.fld_1, X_0);
  if  (X60Qx_55.fld_0) {
    result_9.fld_0 = X60Qx_55.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_44;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_22 = X60Qx_55.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_55.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_56 = slashQ_1_opeox9hqg(X60Qtmp_22, n_0);
  if  (X60Qx_56.fld_0) {
    result_9.fld_0 = X60Qx_56.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_45;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_23 = coef_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&coef_1.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_57 = starQ_3_opeox9hqg(((NF64)(alpha_0 / n_0)), X60Qtmp_23);
  if  (X60Qx_57.fld_0) {
    result_9.fld_0 = X60Qx_57.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_46;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_24 = X60Qx_56.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_56.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_25 = X60Qx_57.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_57.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slope_0 = plusQ_0_opeox9hqg(X60Qtmp_24, X60Qtmp_25);
  if  (slope_0.fld_0) {
    result_9.fld_0 = slope_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slope_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
    exc_0_sysvq0asl = X60QexitExc_47;
    return result_9;}
  ;
  if  (intercept_0) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_26 = P_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&P_0.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_14 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_0);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_58 = minusQ_0_opeox9hqg(X60Qtmp_26, X60Qxc_14);
      if  (X60Qx_58.fld_0) {
        result_9.fld_0 = X60Qx_58.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slope_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_48;
        return result_9;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_59 = sum_1_funtz6gny(X60Qx_58.fld_1, IL64(0), NIM_FALSE);
      if  (X60Qx_59.fld_0) {
        result_9.fld_0 = X60Qx_59.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_59);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slope_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_49;
        return result_9;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_27 = X60Qx_59.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_59.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_60 = slashQ_1_opeox9hqg(X60Qtmp_27, n_0);
      if  (X60Qx_60.fld_0) {
        result_9.fld_0 = X60Qx_60.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_60);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_59);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slope_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_50;
        return result_9;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_61 = expandDims_0_funtz6gny(X60Qx_60.fld_1, IL64(1));
      if  (X60Qx_61.fld_0) {
        result_9.fld_0 = X60Qx_61.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_61);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_60);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_59);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slope_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_51;
        return result_9;}
      ;
      X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
        .a = {
          slope_0.fld_1, X60Qx_61.fld_1}}
      ;
      openArray_0_Ilo3aqy1_ans73xenm X60Qx_62 = toOpenArray_0_I83u3f8_ans73xenm((&X60QconstRefTemp_2));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = concat_0_funtz6gny(X60Qx_62, IL64(1));
      if  (X60QcanRaise_3.fld_0) {
        result_9.fld_0 = X60QcanRaise_3.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_61);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_60);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_59);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slope_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
        exc_0_sysvq0asl = X60QexitExc_52;
        return result_9;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&slope_0.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_28));
      (*X60Qlhs_28) = X60QcanRaise_3.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60QcanRaise_3.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_61);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_60);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_59);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_58);}}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* X60Qlhs_29 = (&result_9.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_30 = loss_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&loss_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_31 = slope_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&slope_0.fld_1));
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_ans73xenm((*X60Qlhs_29));
  (*X60Qlhs_29) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
    .fld_0 = X60Qtmp_30, .fld_1 = X60Qtmp_31}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slope_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_57);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_56);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_55);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_54);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_53);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(loss_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_52);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_51);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_50);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_49);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_48);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(each_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_47);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_46);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_45);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_44);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_43);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(P_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_42);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_41);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(total_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_38);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_37);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(top_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(z_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_32);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(coef_1);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_30));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_27));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_25);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
  exc_0_sysvq0asl = X60QexitExc_53;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm withIntercept_0_ans73xenm(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl coef_0, string_0_sysvq0asl intercept_1, Backend_0_dis5o5k5u1 backend_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_11;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_51 = (&(*(&result_11)).fld_1);
        {
          (*destX60Qh_51) = NIM_NIL;
          returnLabelX60Qh_52: ;}}
      returnLabelX60Qh_50: ;}}
  result_11.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = wanted_0_ans73xenm((&(*c_3)), coef_0, backend_4);
  if  (X60QcanRaise_0.fld_0) {
    result_11.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_55 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_55) {
              NB8 X60QxX60Qh_56 = arcDec_0_sysvq0asl((&(*destX60Qh_55).r_00));
              if  (X60QxX60Qh_56) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_55).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_55);}
              ;}
            ;
            returnLabelX60Qh_57: ;}}
        returnLabelX60Qh_54: ;}}
    exc_0_sysvq0asl = X60QexitExc_54;
    return result_11;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_11.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_58 = (*X60Qlhs_32);
    {
      if  (destX60Qh_58) {
        NB8 X60QxX60Qh_59 = arcDec_0_sysvq0asl((&(*destX60Qh_58).r_00));
        if  (X60QxX60Qh_59) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_58).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_58);}
        ;}
      ;
      returnLabelX60Qh_60: ;}}
  (*X60Qlhs_32) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_61 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_61) = NIM_NIL;
      returnLabelX60Qh_62: ;}}
  RefArg_0_ref3e1grm1 X60Qx_63 = arg_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 7305808800595732990ull, .more_0 = (&strlit_0_I8109438712584922037_ans73xenm)}
  );
  if  (X60Qx_63.boolValue_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_64 = wanted_0_ans73xenm((&(*c_3)), intercept_1, backend_4);
      if  (X60Qx_64.fld_0) {
        result_11.fld_0 = X60Qx_64.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_65 = X60Qx_64.fld_1;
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
        eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_63));
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_70 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_70) {
                  NB8 X60QxX60Qh_71 = arcDec_0_sysvq0asl((&(*destX60Qh_70).r_00));
                  if  (X60QxX60Qh_71) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_70).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_70);}
                  ;}
                ;
                returnLabelX60Qh_72: ;}}
            returnLabelX60Qh_69: ;}}
        exc_0_sysvq0asl = X60QexitExc_55;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_65 = expandDims_0_funtz6gny(X60Qx_64.fld_1, IL64(1));
      if  (X60Qx_65.fld_0) {
        result_11.fld_0 = X60Qx_65.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_75 = X60Qx_65.fld_1;
              {
                if  (destX60Qh_75) {
                  NB8 X60QxX60Qh_76 = arcDec_0_sysvq0asl((&(*destX60Qh_75).r_00));
                  if  (X60QxX60Qh_76) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_75).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_75);}
                  ;}
                ;
                returnLabelX60Qh_77: ;}}
            returnLabelX60Qh_74: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_80 = X60Qx_64.fld_1;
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
        eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_63));
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_85 = X60QcanRaise_0.fld_1;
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
        exc_0_sysvq0asl = X60QexitExc_56;
        return result_11;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_33 = X60Qx_65.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_88 = (&X60Qx_65.fld_1);
        {
          (*destX60Qh_88) = NIM_NIL;
          returnLabelX60Qh_89: ;}}
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_15;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_90 = result_11.fld_1;
        {
          if  (srcX60Qh_90) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_90).r_00));}
          ;
          X60Qxc_15 = srcX60Qh_90;
          returnLabelX60Qh_92: ;}}
      seq_0_I2o7qlg1_ans73xenm X60Qx_66 = atQ_0_I15pl661_ans73xenm((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
        .a = {
          X60Qxc_15, X60Qtmp_33}}
      );
      openArray_0_Ilo3aqy1_ans73xenm X60Qx_67;
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QxX60Qh_95;
          {
            {
              X60QxX60Qh_95 = (*(&X60Qx_66)).data_0;
              returnLabelX60Qh_99: ;}}
          X60Qx_67 = (openArray_0_Ilo3aqy1_ans73xenm){
            .a_0 = X60QxX60Qh_95, .len_0 = (*(&X60Qx_66)).len_0}
          ;
          returnLabelX60Qh_96: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = concat_0_funtz6gny(X60Qx_67, IL64(1));
      if  (X60QcanRaise_1.fld_0) {
        result_11.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_102 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_102) {
                  NB8 X60QxX60Qh_103 = arcDec_0_sysvq0asl((&(*destX60Qh_102).r_00));
                  if  (X60QxX60Qh_103) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_102).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_102);}
                  ;}
                ;
                returnLabelX60Qh_104: ;}}
            returnLabelX60Qh_101: ;}}
        {
          {
            if  ((!(X60Qx_66.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_106 = IL64(0);
                if  (iX60Qh_106 < X60Qx_66.len_0) {
                  while  (NIM_TRUE) {
                    {
                      {
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_110 = X60Qx_66.data_0[iX60Qh_106];
                        {
                          if  (destX60Qh_110) {
                            NB8 X60QxX60Qh_111 = arcDec_0_sysvq0asl((&(*destX60Qh_110).r_00));
                            if  (X60QxX60Qh_111) {
                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_110).d_00);
                              deallocFixed_0_sysvq0asl(destX60Qh_110);}
                            ;}
                          ;
                          returnLabelX60Qh_112: ;}}
                      iX60Qh_106 = ((NI64)(iX60Qh_106 + IL64(1)));}
                    if (!(iX60Qh_106 < X60Qx_66.len_0)) break;}}
                ;
                XC2QXB4QlxX60Qh_107: ;
                NB8 fencedX60Qh_108;
                {
                  {
                    fencedX60Qh_108 = NIM_FALSE;
                    returnLabelX60Qh_114: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_66.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_108);}}
            ;
            returnLabelX60Qh_109: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_117 = X60Qx_65.fld_1;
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
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_122 = X60Qx_64.fld_1;
              {
                if  (destX60Qh_122) {
                  NB8 X60QxX60Qh_123 = arcDec_0_sysvq0asl((&(*destX60Qh_122).r_00));
                  if  (X60QxX60Qh_123) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_122).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_122);}
                  ;}
                ;
                returnLabelX60Qh_124: ;}}
            returnLabelX60Qh_121: ;}}
        eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_63));
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_127 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_127) {
                  NB8 X60QxX60Qh_128 = arcDec_0_sysvq0asl((&(*destX60Qh_127).r_00));
                  if  (X60QxX60Qh_128) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_127).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_127);}
                  ;}
                ;
                returnLabelX60Qh_129: ;}}
            returnLabelX60Qh_126: ;}}
        exc_0_sysvq0asl = X60QexitExc_57;
        return result_11;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_11.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_130 = (*X60Qlhs_34);
        {
          if  (destX60Qh_130) {
            NB8 X60QxX60Qh_131 = arcDec_0_sysvq0asl((&(*destX60Qh_130).r_00));
            if  (X60QxX60Qh_131) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_130).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_130);}
            ;}
          ;
          returnLabelX60Qh_132: ;}}
      (*X60Qlhs_34) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_133 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_133) = NIM_NIL;
          returnLabelX60Qh_134: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_137 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_137) {
                NB8 X60QxX60Qh_138 = arcDec_0_sysvq0asl((&(*destX60Qh_137).r_00));
                if  (X60QxX60Qh_138) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_137).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_137);}
                ;}
              ;
              returnLabelX60Qh_139: ;}}
          returnLabelX60Qh_136: ;}}
      {
        {
          if  ((!(X60Qx_66.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_141 = IL64(0);
              if  (iX60Qh_141 < X60Qx_66.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_145 = X60Qx_66.data_0[iX60Qh_141];
                      {
                        if  (destX60Qh_145) {
                          NB8 X60QxX60Qh_146 = arcDec_0_sysvq0asl((&(*destX60Qh_145).r_00));
                          if  (X60QxX60Qh_146) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_145).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_145);}
                          ;}
                        ;
                        returnLabelX60Qh_147: ;}}
                    iX60Qh_141 = ((NI64)(iX60Qh_141 + IL64(1)));}
                  if (!(iX60Qh_141 < X60Qx_66.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_142: ;
              NB8 fencedX60Qh_143;
              {
                {
                  fencedX60Qh_143 = NIM_FALSE;
                  returnLabelX60Qh_149: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_66.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_143);}}
          ;
          returnLabelX60Qh_144: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_152 = X60Qx_65.fld_1;
            {
              if  (destX60Qh_152) {
                NB8 X60QxX60Qh_153 = arcDec_0_sysvq0asl((&(*destX60Qh_152).r_00));
                if  (X60QxX60Qh_153) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_152).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_152);}
                ;}
              ;
              returnLabelX60Qh_154: ;}}
          returnLabelX60Qh_151: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_157 = X60Qx_64.fld_1;
            {
              if  (destX60Qh_157) {
                NB8 X60QxX60Qh_158 = arcDec_0_sysvq0asl((&(*destX60Qh_157).r_00));
                if  (X60QxX60Qh_158) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_157).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_157);}
                ;}
              ;
              returnLabelX60Qh_159: ;}}
          returnLabelX60Qh_156: ;}}}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_63));
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_162 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_162) {
            NB8 X60QxX60Qh_163 = arcDec_0_sysvq0asl((&(*destX60Qh_162).r_00));
            if  (X60QxX60Qh_163) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_162).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_162);}
            ;}
          ;
          returnLabelX60Qh_164: ;}}
      returnLabelX60Qh_161: ;}}
  exc_0_sysvq0asl = X60QexitExc_58;
  return result_11;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm end1_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_13;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&result_13));
  result_13.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_68 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(1)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_69 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_68));
  Backend_0_dis5o5k5u1 X60Qx_70 = backend_1_bachjlq201(x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = zeros_0_funtz6gny(X60Qx_69, X60Qx_70);
  if  (X60QcanRaise_0.fld_0) {
    result_13.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    exc_0_sysvq0asl = X60QexitExc_59;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_35 = (&result_13.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_35));
  (*X60Qlhs_35) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
  exc_0_sysvq0asl = X60QexitExc_60;
  return result_13;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm functionAt_0_ans73xenm(string_0_sysvq0asl name_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0AfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_15;
  {
    {
      {
        X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_167 = (&(*(&result_15)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_169 = (&(*destX60Qh_167).fld_1);
            {
              (*destX60Qh_169) = NIM_NIL;
              returnLabelX60Qh_170: ;}}
          returnLabelX60Qh_168: ;}}
      returnLabelX60Qh_166: ;}}
  result_15.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_71 = shape_0_bachjlq201(x_1);
  NI64* X60Qx_72;
  {
    {
      if  ((!(IL64(0) < (*(&X60Qx_71)).len_0))) {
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
          X60Qx_72 = (&(*(&(*(&X60Qx_71)))).data_0[IL64(0)]);
          returnLabelX60Qh_178: ;}}
      returnLabelX60Qh_174: ;}}
  NI64 n_1 = (*X60Qx_72);
  {
    NB8 X60Qx_76 = eqQ_21_sysvq0asl(name_2, (string_0_sysvq0asl){
      .bytes_0 = 465860256260ull, .more_0 = NIM_NIL}
    );
    if  (X60Qx_76) {
      {
        goto X60QL_75;}}
    ;
    {
      NB8 X60Qx_77 = eqQ_21_sysvq0asl(name_2, (string_0_sysvq0asl){
        .bytes_0 = 3271135552542630398ull, .more_0 = (&strlit_0_I5021836085480680314_ans73xenm)}
      );
      if  ((!X60Qx_77)) {
        {
          goto X60QL_74;}}
      ;}
    X60QL_75: ;
    Backend_0_dis5o5k5u1 X60Qx_78 = backend_1_bachjlq201(x_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm i_2 = arange_3_funtz6gny(n_1, X60Qx_78);
    if  (i_2.fld_0) {
      result_15.fld_0 = i_2.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_181 = i_2.fld_1;
            {
              if  (destX60Qh_181) {
                NB8 X60QxX60Qh_182 = arcDec_0_sysvq0asl((&(*destX60Qh_181).r_00));
                if  (X60QxX60Qh_182) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_181).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_181);}
                ;}
              ;
              returnLabelX60Qh_183: ;}}
          returnLabelX60Qh_180: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_61;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_16;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_184 = i_2.fld_1;
      {
        if  (srcX60Qh_184) {
          arcInc_0_sysvq0asl((&(*srcX60Qh_184).r_00));}
        ;
        X60Qxc_16 = srcX60Qh_184;
        returnLabelX60Qh_186: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_79 = plusQ_2_opeox9hqg(X60Qxc_16, IL64(1));
    if  (X60Qx_79.fld_0) {
      result_15.fld_0 = X60Qx_79.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_189 = X60Qx_79.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_194 = i_2.fld_1;
            {
              if  (destX60Qh_194) {
                NB8 X60QxX60Qh_195 = arcDec_0_sysvq0asl((&(*destX60Qh_194).r_00));
                if  (X60QxX60Qh_195) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_194).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_194);}
                ;}
              ;
              returnLabelX60Qh_196: ;}}
          returnLabelX60Qh_193: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_62;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_36 = X60Qx_79.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_197 = (&X60Qx_79.fld_1);
      {
        (*destX60Qh_197) = NIM_NIL;
        returnLabelX60Qh_198: ;}}
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_17;
    {
      {
        if  (x_1) {
          arcInc_0_sysvq0asl((&(*x_1).r_00));}
        ;
        X60Qxc_17 = x_1;
        returnLabelX60Qh_201: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm off_0 = minusQ_0_opeox9hqg(X60Qxc_17, X60Qtmp_36);
    if  (off_0.fld_0) {
      result_15.fld_0 = off_0.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_204 = off_0.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_209 = X60Qx_79.fld_1;
            {
              if  (destX60Qh_209) {
                NB8 X60QxX60Qh_210 = arcDec_0_sysvq0asl((&(*destX60Qh_209).r_00));
                if  (X60QxX60Qh_210) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_209).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_209);}
                ;}
              ;
              returnLabelX60Qh_211: ;}}
          returnLabelX60Qh_208: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_214 = i_2.fld_1;
            {
              if  (destX60Qh_214) {
                NB8 X60QxX60Qh_215 = arcDec_0_sysvq0asl((&(*destX60Qh_214).r_00));
                if  (X60QxX60Qh_215) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_214).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_214);}
                ;}
              ;
              returnLabelX60Qh_216: ;}}
          returnLabelX60Qh_213: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_63;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_80 = roofQ_3_opeox9hqg(10.0, i_2.fld_1);
    if  (X60Qx_80.fld_0) {
      result_15.fld_0 = X60Qx_80.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_219 = X60Qx_80.fld_1;
            {
              if  (destX60Qh_219) {
                NB8 X60QxX60Qh_220 = arcDec_0_sysvq0asl((&(*destX60Qh_219).r_00));
                if  (X60QxX60Qh_220) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_219).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_219);}
                ;}
              ;
              returnLabelX60Qh_221: ;}}
          returnLabelX60Qh_218: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_224 = off_0.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_229 = X60Qx_79.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_234 = i_2.fld_1;
            {
              if  (destX60Qh_234) {
                NB8 X60QxX60Qh_235 = arcDec_0_sysvq0asl((&(*destX60Qh_234).r_00));
                if  (X60QxX60Qh_235) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_234).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_234);}
                ;}
              ;
              returnLabelX60Qh_236: ;}}
          returnLabelX60Qh_233: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_64;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_81 = roofQ_2_opeox9hqg(off_0.fld_1, IL64(2));
    if  (X60Qx_81.fld_0) {
      result_15.fld_0 = X60Qx_81.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_239 = X60Qx_81.fld_1;
            {
              if  (destX60Qh_239) {
                NB8 X60QxX60Qh_240 = arcDec_0_sysvq0asl((&(*destX60Qh_239).r_00));
                if  (X60QxX60Qh_240) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_239).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_239);}
                ;}
              ;
              returnLabelX60Qh_241: ;}}
          returnLabelX60Qh_238: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_244 = X60Qx_80.fld_1;
            {
              if  (destX60Qh_244) {
                NB8 X60QxX60Qh_245 = arcDec_0_sysvq0asl((&(*destX60Qh_244).r_00));
                if  (X60QxX60Qh_245) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_244).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_244);}
                ;}
              ;
              returnLabelX60Qh_246: ;}}
          returnLabelX60Qh_243: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_249 = off_0.fld_1;
            {
              if  (destX60Qh_249) {
                NB8 X60QxX60Qh_250 = arcDec_0_sysvq0asl((&(*destX60Qh_249).r_00));
                if  (X60QxX60Qh_250) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_249).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_249);}
                ;}
              ;
              returnLabelX60Qh_251: ;}}
          returnLabelX60Qh_248: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_254 = X60Qx_79.fld_1;
            {
              if  (destX60Qh_254) {
                NB8 X60QxX60Qh_255 = arcDec_0_sysvq0asl((&(*destX60Qh_254).r_00));
                if  (X60QxX60Qh_255) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_254).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_254);}
                ;}
              ;
              returnLabelX60Qh_256: ;}}
          returnLabelX60Qh_253: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_259 = i_2.fld_1;
            {
              if  (destX60Qh_259) {
                NB8 X60QxX60Qh_260 = arcDec_0_sysvq0asl((&(*destX60Qh_259).r_00));
                if  (X60QxX60Qh_260) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_259).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_259);}
                ;}
              ;
              returnLabelX60Qh_261: ;}}
          returnLabelX60Qh_258: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_65;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_37 = X60Qx_80.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_262 = (&X60Qx_80.fld_1);
      {
        (*destX60Qh_262) = NIM_NIL;
        returnLabelX60Qh_263: ;}}
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_38 = X60Qx_81.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_264 = (&X60Qx_81.fld_1);
      {
        (*destX60Qh_264) = NIM_NIL;
        returnLabelX60Qh_265: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_82 = starQ_0_opeox9hqg(X60Qtmp_37, X60Qtmp_38);
    if  (X60Qx_82.fld_0) {
      result_15.fld_0 = X60Qx_82.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_268 = X60Qx_82.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_273 = X60Qx_81.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_278 = X60Qx_80.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_283 = off_0.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_288 = X60Qx_79.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_293 = i_2.fld_1;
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
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_66;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_83 = sum_0_funtz6gny(X60Qx_82.fld_1, NIM_FALSE);
    if  (X60Qx_83.fld_0) {
      result_15.fld_0 = X60Qx_83.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_298 = X60Qx_83.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_303 = X60Qx_82.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_308 = X60Qx_81.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_313 = X60Qx_80.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_318 = off_0.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_323 = X60Qx_79.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_328 = i_2.fld_1;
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
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_67;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_84 = toFloat_0_funtz6gny(X60Qx_83.fld_1);
    if  (X60Qx_84.fld_0) {
      result_15.fld_0 = X60Qx_84.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_333 = X60Qx_83.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_338 = X60Qx_82.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_343 = X60Qx_81.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_348 = X60Qx_80.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_353 = off_0.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_358 = X60Qx_79.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_363 = i_2.fld_1;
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
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_68;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_85 = roofQ_3_opeox9hqg(10.0, i_2.fld_1);
    if  (X60Qx_85.fld_0) {
      result_15.fld_0 = X60Qx_85.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_368 = X60Qx_85.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_373 = X60Qx_83.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_378 = X60Qx_82.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_383 = X60Qx_81.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_388 = X60Qx_80.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_393 = off_0.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_398 = X60Qx_79.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_403 = i_2.fld_1;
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
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_69;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_39 = X60Qx_85.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_406 = (&X60Qx_85.fld_1);
      {
        (*destX60Qh_406) = NIM_NIL;
        returnLabelX60Qh_407: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_86 = starQ_3_opeox9hqg(2.0, X60Qtmp_39);
    if  (X60Qx_86.fld_0) {
      result_15.fld_0 = X60Qx_86.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_410 = X60Qx_86.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_415 = X60Qx_85.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_420 = X60Qx_83.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_425 = X60Qx_82.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_430 = X60Qx_81.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_435 = X60Qx_80.fld_1;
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
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_440 = off_0.fld_1;
            {
              if  (destX60Qh_440) {
                NB8 X60QxX60Qh_441 = arcDec_0_sysvq0asl((&(*destX60Qh_440).r_00));
                if  (X60QxX60Qh_441) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_440).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_440);}
                ;}
              ;
              returnLabelX60Qh_442: ;}}
          returnLabelX60Qh_439: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_445 = X60Qx_79.fld_1;
            {
              if  (destX60Qh_445) {
                NB8 X60QxX60Qh_446 = arcDec_0_sysvq0asl((&(*destX60Qh_445).r_00));
                if  (X60QxX60Qh_446) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_445).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_445);}
                ;}
              ;
              returnLabelX60Qh_447: ;}}
          returnLabelX60Qh_444: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_450 = i_2.fld_1;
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
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_70;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_40 = X60Qx_86.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_453 = (&X60Qx_86.fld_1);
      {
        (*destX60Qh_453) = NIM_NIL;
        returnLabelX60Qh_454: ;}}
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_41 = off_0.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_455 = (&off_0.fld_1);
      {
        (*destX60Qh_455) = NIM_NIL;
        returnLabelX60Qh_456: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_87 = starQ_0_opeox9hqg(X60Qtmp_40, X60Qtmp_41);
    if  (X60Qx_87.fld_0) {
      result_15.fld_0 = X60Qx_87.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_459 = X60Qx_87.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_464 = X60Qx_86.fld_1;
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
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_469 = X60Qx_85.fld_1;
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
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_474 = X60Qx_83.fld_1;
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
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_479 = X60Qx_82.fld_1;
            {
              if  (destX60Qh_479) {
                NB8 X60QxX60Qh_480 = arcDec_0_sysvq0asl((&(*destX60Qh_479).r_00));
                if  (X60QxX60Qh_480) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_479).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_479);}
                ;}
              ;
              returnLabelX60Qh_481: ;}}
          returnLabelX60Qh_478: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_484 = X60Qx_81.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_489 = X60Qx_80.fld_1;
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
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_494 = off_0.fld_1;
            {
              if  (destX60Qh_494) {
                NB8 X60QxX60Qh_495 = arcDec_0_sysvq0asl((&(*destX60Qh_494).r_00));
                if  (X60QxX60Qh_495) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_494).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_494);}
                ;}
              ;
              returnLabelX60Qh_496: ;}}
          returnLabelX60Qh_493: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_499 = X60Qx_79.fld_1;
            {
              if  (destX60Qh_499) {
                NB8 X60QxX60Qh_500 = arcDec_0_sysvq0asl((&(*destX60Qh_499).r_00));
                if  (X60QxX60Qh_500) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_499).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_499);}
                ;}
              ;
              returnLabelX60Qh_501: ;}}
          returnLabelX60Qh_498: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_504 = i_2.fld_1;
            {
              if  (destX60Qh_504) {
                NB8 X60QxX60Qh_505 = arcDec_0_sysvq0asl((&(*destX60Qh_504).r_00));
                if  (X60QxX60Qh_505) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_504).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_504);}
                ;}
              ;
              returnLabelX60Qh_506: ;}}
          returnLabelX60Qh_503: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_71;
      return result_15;}
    ;
    X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_42 = (&result_15.fld_1);
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_43 = X60Qx_87.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_507 = (&X60Qx_87.fld_1);
      {
        (*destX60Qh_507) = NIM_NIL;
        returnLabelX60Qh_508: ;}}
    {
      X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm destX60Qh_509 = (*X60Qlhs_42);
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_511 = destX60Qh_509.fld_1;
          {
            if  (destX60Qh_511) {
              NB8 X60QxX60Qh_512 = arcDec_0_sysvq0asl((&(*destX60Qh_511).r_00));
              if  (X60QxX60Qh_512) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_511).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_511);}
              ;}
            ;
            returnLabelX60Qh_513: ;}}
        returnLabelX60Qh_510: ;}}
    (*X60Qlhs_42) = (X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
      .fld_0 = X60Qx_84.fld_1, .fld_1 = X60Qtmp_43}
    ;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_516 = X60Qx_87.fld_1;
          {
            if  (destX60Qh_516) {
              NB8 X60QxX60Qh_517 = arcDec_0_sysvq0asl((&(*destX60Qh_516).r_00));
              if  (X60QxX60Qh_517) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_516).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_516);}
              ;}
            ;
            returnLabelX60Qh_518: ;}}
        returnLabelX60Qh_515: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_521 = X60Qx_86.fld_1;
          {
            if  (destX60Qh_521) {
              NB8 X60QxX60Qh_522 = arcDec_0_sysvq0asl((&(*destX60Qh_521).r_00));
              if  (X60QxX60Qh_522) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_521).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_521);}
              ;}
            ;
            returnLabelX60Qh_523: ;}}
        returnLabelX60Qh_520: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_526 = X60Qx_85.fld_1;
          {
            if  (destX60Qh_526) {
              NB8 X60QxX60Qh_527 = arcDec_0_sysvq0asl((&(*destX60Qh_526).r_00));
              if  (X60QxX60Qh_527) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_526).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_526);}
              ;}
            ;
            returnLabelX60Qh_528: ;}}
        returnLabelX60Qh_525: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_531 = X60Qx_83.fld_1;
          {
            if  (destX60Qh_531) {
              NB8 X60QxX60Qh_532 = arcDec_0_sysvq0asl((&(*destX60Qh_531).r_00));
              if  (X60QxX60Qh_532) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_531).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_531);}
              ;}
            ;
            returnLabelX60Qh_533: ;}}
        returnLabelX60Qh_530: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_536 = X60Qx_82.fld_1;
          {
            if  (destX60Qh_536) {
              NB8 X60QxX60Qh_537 = arcDec_0_sysvq0asl((&(*destX60Qh_536).r_00));
              if  (X60QxX60Qh_537) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_536).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_536);}
              ;}
            ;
            returnLabelX60Qh_538: ;}}
        returnLabelX60Qh_535: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_541 = X60Qx_81.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_546 = X60Qx_80.fld_1;
          {
            if  (destX60Qh_546) {
              NB8 X60QxX60Qh_547 = arcDec_0_sysvq0asl((&(*destX60Qh_546).r_00));
              if  (X60QxX60Qh_547) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_546).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_546);}
              ;}
            ;
            returnLabelX60Qh_548: ;}}
        returnLabelX60Qh_545: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_551 = off_0.fld_1;
          {
            if  (destX60Qh_551) {
              NB8 X60QxX60Qh_552 = arcDec_0_sysvq0asl((&(*destX60Qh_551).r_00));
              if  (X60QxX60Qh_552) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_551).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_551);}
              ;}
            ;
            returnLabelX60Qh_553: ;}}
        returnLabelX60Qh_550: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_556 = X60Qx_79.fld_1;
          {
            if  (destX60Qh_556) {
              NB8 X60QxX60Qh_557 = arcDec_0_sysvq0asl((&(*destX60Qh_556).r_00));
              if  (X60QxX60Qh_557) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_556).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_556);}
              ;}
            ;
            returnLabelX60Qh_558: ;}}
        returnLabelX60Qh_555: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_561 = i_2.fld_1;
          {
            if  (destX60Qh_561) {
              NB8 X60QxX60Qh_562 = arcDec_0_sysvq0asl((&(*destX60Qh_561).r_00));
              if  (X60QxX60Qh_562) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_561).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_561);}
              ;}
            ;
            returnLabelX60Qh_563: ;}}
        returnLabelX60Qh_560: ;}}}
  goto X60QL_73;
  X60QL_74: ;
  {
    NB8 X60Qx_89 = eqQ_21_sysvq0asl(name_2, (string_0_sysvq0asl){
      .bytes_0 = 7163384716919664903ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_89)) {
      {
        goto X60QL_88;}}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_90 = roofQ_2_opeox9hqg(x_1, IL64(4));
    if  (X60Qx_90.fld_0) {
      result_15.fld_0 = X60Qx_90.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_566 = X60Qx_90.fld_1;
            {
              if  (destX60Qh_566) {
                NB8 X60QxX60Qh_567 = arcDec_0_sysvq0asl((&(*destX60Qh_566).r_00));
                if  (X60QxX60Qh_567) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_566).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_566);}
                ;}
              ;
              returnLabelX60Qh_568: ;}}
          returnLabelX60Qh_565: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_72;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_91 = sum_0_funtz6gny(X60Qx_90.fld_1, NIM_FALSE);
    if  (X60Qx_91.fld_0) {
      result_15.fld_0 = X60Qx_91.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_571 = X60Qx_91.fld_1;
            {
              if  (destX60Qh_571) {
                NB8 X60QxX60Qh_572 = arcDec_0_sysvq0asl((&(*destX60Qh_571).r_00));
                if  (X60QxX60Qh_572) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_571).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_571);}
                ;}
              ;
              returnLabelX60Qh_573: ;}}
          returnLabelX60Qh_570: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_576 = X60Qx_90.fld_1;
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
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_73;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_92 = toFloat_0_funtz6gny(X60Qx_91.fld_1);
    if  (X60Qx_92.fld_0) {
      result_15.fld_0 = X60Qx_92.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_581 = X60Qx_91.fld_1;
            {
              if  (destX60Qh_581) {
                NB8 X60QxX60Qh_582 = arcDec_0_sysvq0asl((&(*destX60Qh_581).r_00));
                if  (X60QxX60Qh_582) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_581).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_581);}
                ;}
              ;
              returnLabelX60Qh_583: ;}}
          returnLabelX60Qh_580: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_586 = X60Qx_90.fld_1;
            {
              if  (destX60Qh_586) {
                NB8 X60QxX60Qh_587 = arcDec_0_sysvq0asl((&(*destX60Qh_586).r_00));
                if  (X60QxX60Qh_587) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_586).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_586);}
                ;}
              ;
              returnLabelX60Qh_588: ;}}
          returnLabelX60Qh_585: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_74;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_93 = roofQ_2_opeox9hqg(x_1, IL64(3));
    if  (X60Qx_93.fld_0) {
      result_15.fld_0 = X60Qx_93.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_591 = X60Qx_93.fld_1;
            {
              if  (destX60Qh_591) {
                NB8 X60QxX60Qh_592 = arcDec_0_sysvq0asl((&(*destX60Qh_591).r_00));
                if  (X60QxX60Qh_592) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_591).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_591);}
                ;}
              ;
              returnLabelX60Qh_593: ;}}
          returnLabelX60Qh_590: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_596 = X60Qx_91.fld_1;
            {
              if  (destX60Qh_596) {
                NB8 X60QxX60Qh_597 = arcDec_0_sysvq0asl((&(*destX60Qh_596).r_00));
                if  (X60QxX60Qh_597) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_596).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_596);}
                ;}
              ;
              returnLabelX60Qh_598: ;}}
          returnLabelX60Qh_595: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_601 = X60Qx_90.fld_1;
            {
              if  (destX60Qh_601) {
                NB8 X60QxX60Qh_602 = arcDec_0_sysvq0asl((&(*destX60Qh_601).r_00));
                if  (X60QxX60Qh_602) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_601).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_601);}
                ;}
              ;
              returnLabelX60Qh_603: ;}}
          returnLabelX60Qh_600: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_75;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_44 = X60Qx_93.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_604 = (&X60Qx_93.fld_1);
      {
        (*destX60Qh_604) = NIM_NIL;
        returnLabelX60Qh_605: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_94 = starQ_3_opeox9hqg(4.0, X60Qtmp_44);
    if  (X60Qx_94.fld_0) {
      result_15.fld_0 = X60Qx_94.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_608 = X60Qx_94.fld_1;
            {
              if  (destX60Qh_608) {
                NB8 X60QxX60Qh_609 = arcDec_0_sysvq0asl((&(*destX60Qh_608).r_00));
                if  (X60QxX60Qh_609) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_608).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_608);}
                ;}
              ;
              returnLabelX60Qh_610: ;}}
          returnLabelX60Qh_607: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_613 = X60Qx_93.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_618 = X60Qx_91.fld_1;
            {
              if  (destX60Qh_618) {
                NB8 X60QxX60Qh_619 = arcDec_0_sysvq0asl((&(*destX60Qh_618).r_00));
                if  (X60QxX60Qh_619) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_618).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_618);}
                ;}
              ;
              returnLabelX60Qh_620: ;}}
          returnLabelX60Qh_617: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_623 = X60Qx_90.fld_1;
            {
              if  (destX60Qh_623) {
                NB8 X60QxX60Qh_624 = arcDec_0_sysvq0asl((&(*destX60Qh_623).r_00));
                if  (X60QxX60Qh_624) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_623).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_623);}
                ;}
              ;
              returnLabelX60Qh_625: ;}}
          returnLabelX60Qh_622: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_76;
      return result_15;}
    ;
    X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_45 = (&result_15.fld_1);
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_46 = X60Qx_94.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_626 = (&X60Qx_94.fld_1);
      {
        (*destX60Qh_626) = NIM_NIL;
        returnLabelX60Qh_627: ;}}
    {
      X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm destX60Qh_628 = (*X60Qlhs_45);
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_630 = destX60Qh_628.fld_1;
          {
            if  (destX60Qh_630) {
              NB8 X60QxX60Qh_631 = arcDec_0_sysvq0asl((&(*destX60Qh_630).r_00));
              if  (X60QxX60Qh_631) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_630).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_630);}
              ;}
            ;
            returnLabelX60Qh_632: ;}}
        returnLabelX60Qh_629: ;}}
    (*X60Qlhs_45) = (X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
      .fld_0 = X60Qx_92.fld_1, .fld_1 = X60Qtmp_46}
    ;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_635 = X60Qx_94.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_640 = X60Qx_93.fld_1;
          {
            if  (destX60Qh_640) {
              NB8 X60QxX60Qh_641 = arcDec_0_sysvq0asl((&(*destX60Qh_640).r_00));
              if  (X60QxX60Qh_641) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_640).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_640);}
              ;}
            ;
            returnLabelX60Qh_642: ;}}
        returnLabelX60Qh_639: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_645 = X60Qx_91.fld_1;
          {
            if  (destX60Qh_645) {
              NB8 X60QxX60Qh_646 = arcDec_0_sysvq0asl((&(*destX60Qh_645).r_00));
              if  (X60QxX60Qh_646) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_645).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_645);}
              ;}
            ;
            returnLabelX60Qh_647: ;}}
        returnLabelX60Qh_644: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_650 = X60Qx_90.fld_1;
          {
            if  (destX60Qh_650) {
              NB8 X60QxX60Qh_651 = arcDec_0_sysvq0asl((&(*destX60Qh_650).r_00));
              if  (X60QxX60Qh_651) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_650).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_650);}
              ;}
            ;
            returnLabelX60Qh_652: ;}}
        returnLabelX60Qh_649: ;}}}
  goto X60QL_73;
  X60QL_88: ;
  {
    NB8 X60Qx_96 = eqQ_21_sysvq0asl(name_2, (string_0_sysvq0asl){
      .bytes_0 = 7954885741727213054ull, .more_0 = (&strlit_0_I7546566096127368929_ans73xenm)}
    );
    if  ((!X60Qx_96)) {
      {
        goto X60QL_95;}}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_97 = exp_0_funtz6gny(x_1);
    if  (X60Qx_97.fld_0) {
      result_15.fld_0 = X60Qx_97.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_655 = X60Qx_97.fld_1;
            {
              if  (destX60Qh_655) {
                NB8 X60QxX60Qh_656 = arcDec_0_sysvq0asl((&(*destX60Qh_655).r_00));
                if  (X60QxX60Qh_656) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_655).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_655);}
                ;}
              ;
              returnLabelX60Qh_657: ;}}
          returnLabelX60Qh_654: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_77;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_18;
    {
      {
        if  (x_1) {
          arcInc_0_sysvq0asl((&(*x_1).r_00));}
        ;
        X60Qxc_18 = x_1;
        returnLabelX60Qh_660: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_98 = starQ_3_opeox9hqg(3.0, X60Qxc_18);
    if  (X60Qx_98.fld_0) {
      result_15.fld_0 = X60Qx_98.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_663 = X60Qx_98.fld_1;
            {
              if  (destX60Qh_663) {
                NB8 X60QxX60Qh_664 = arcDec_0_sysvq0asl((&(*destX60Qh_663).r_00));
                if  (X60QxX60Qh_664) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_663).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_663);}
                ;}
              ;
              returnLabelX60Qh_665: ;}}
          returnLabelX60Qh_662: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_668 = X60Qx_97.fld_1;
            {
              if  (destX60Qh_668) {
                NB8 X60QxX60Qh_669 = arcDec_0_sysvq0asl((&(*destX60Qh_668).r_00));
                if  (X60QxX60Qh_669) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_668).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_668);}
                ;}
              ;
              returnLabelX60Qh_670: ;}}
          returnLabelX60Qh_667: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_78;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_47 = X60Qx_97.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_671 = (&X60Qx_97.fld_1);
      {
        (*destX60Qh_671) = NIM_NIL;
        returnLabelX60Qh_672: ;}}
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_48 = X60Qx_98.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_673 = (&X60Qx_98.fld_1);
      {
        (*destX60Qh_673) = NIM_NIL;
        returnLabelX60Qh_674: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_99 = minusQ_0_opeox9hqg(X60Qtmp_47, X60Qtmp_48);
    if  (X60Qx_99.fld_0) {
      result_15.fld_0 = X60Qx_99.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_677 = X60Qx_99.fld_1;
            {
              if  (destX60Qh_677) {
                NB8 X60QxX60Qh_678 = arcDec_0_sysvq0asl((&(*destX60Qh_677).r_00));
                if  (X60QxX60Qh_678) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_677).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_677);}
                ;}
              ;
              returnLabelX60Qh_679: ;}}
          returnLabelX60Qh_676: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_682 = X60Qx_98.fld_1;
            {
              if  (destX60Qh_682) {
                NB8 X60QxX60Qh_683 = arcDec_0_sysvq0asl((&(*destX60Qh_682).r_00));
                if  (X60QxX60Qh_683) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_682).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_682);}
                ;}
              ;
              returnLabelX60Qh_684: ;}}
          returnLabelX60Qh_681: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_687 = X60Qx_97.fld_1;
            {
              if  (destX60Qh_687) {
                NB8 X60QxX60Qh_688 = arcDec_0_sysvq0asl((&(*destX60Qh_687).r_00));
                if  (X60QxX60Qh_688) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_687).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_687);}
                ;}
              ;
              returnLabelX60Qh_689: ;}}
          returnLabelX60Qh_686: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_79;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_100 = sum_0_funtz6gny(X60Qx_99.fld_1, NIM_FALSE);
    if  (X60Qx_100.fld_0) {
      result_15.fld_0 = X60Qx_100.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_692 = X60Qx_100.fld_1;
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
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_697 = X60Qx_99.fld_1;
            {
              if  (destX60Qh_697) {
                NB8 X60QxX60Qh_698 = arcDec_0_sysvq0asl((&(*destX60Qh_697).r_00));
                if  (X60QxX60Qh_698) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_697).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_697);}
                ;}
              ;
              returnLabelX60Qh_699: ;}}
          returnLabelX60Qh_696: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_702 = X60Qx_98.fld_1;
            {
              if  (destX60Qh_702) {
                NB8 X60QxX60Qh_703 = arcDec_0_sysvq0asl((&(*destX60Qh_702).r_00));
                if  (X60QxX60Qh_703) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_702).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_702);}
                ;}
              ;
              returnLabelX60Qh_704: ;}}
          returnLabelX60Qh_701: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_707 = X60Qx_97.fld_1;
            {
              if  (destX60Qh_707) {
                NB8 X60QxX60Qh_708 = arcDec_0_sysvq0asl((&(*destX60Qh_707).r_00));
                if  (X60QxX60Qh_708) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_707).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_707);}
                ;}
              ;
              returnLabelX60Qh_709: ;}}
          returnLabelX60Qh_706: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_80;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_101 = toFloat_0_funtz6gny(X60Qx_100.fld_1);
    if  (X60Qx_101.fld_0) {
      result_15.fld_0 = X60Qx_101.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_712 = X60Qx_100.fld_1;
            {
              if  (destX60Qh_712) {
                NB8 X60QxX60Qh_713 = arcDec_0_sysvq0asl((&(*destX60Qh_712).r_00));
                if  (X60QxX60Qh_713) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_712).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_712);}
                ;}
              ;
              returnLabelX60Qh_714: ;}}
          returnLabelX60Qh_711: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_717 = X60Qx_99.fld_1;
            {
              if  (destX60Qh_717) {
                NB8 X60QxX60Qh_718 = arcDec_0_sysvq0asl((&(*destX60Qh_717).r_00));
                if  (X60QxX60Qh_718) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_717).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_717);}
                ;}
              ;
              returnLabelX60Qh_719: ;}}
          returnLabelX60Qh_716: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_722 = X60Qx_98.fld_1;
            {
              if  (destX60Qh_722) {
                NB8 X60QxX60Qh_723 = arcDec_0_sysvq0asl((&(*destX60Qh_722).r_00));
                if  (X60QxX60Qh_723) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_722).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_722);}
                ;}
              ;
              returnLabelX60Qh_724: ;}}
          returnLabelX60Qh_721: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_727 = X60Qx_97.fld_1;
            {
              if  (destX60Qh_727) {
                NB8 X60QxX60Qh_728 = arcDec_0_sysvq0asl((&(*destX60Qh_727).r_00));
                if  (X60QxX60Qh_728) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_727).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_727);}
                ;}
              ;
              returnLabelX60Qh_729: ;}}
          returnLabelX60Qh_726: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_81;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_102 = exp_0_funtz6gny(x_1);
    if  (X60Qx_102.fld_0) {
      result_15.fld_0 = X60Qx_102.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_732 = X60Qx_102.fld_1;
            {
              if  (destX60Qh_732) {
                NB8 X60QxX60Qh_733 = arcDec_0_sysvq0asl((&(*destX60Qh_732).r_00));
                if  (X60QxX60Qh_733) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_732).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_732);}
                ;}
              ;
              returnLabelX60Qh_734: ;}}
          returnLabelX60Qh_731: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_737 = X60Qx_100.fld_1;
            {
              if  (destX60Qh_737) {
                NB8 X60QxX60Qh_738 = arcDec_0_sysvq0asl((&(*destX60Qh_737).r_00));
                if  (X60QxX60Qh_738) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_737).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_737);}
                ;}
              ;
              returnLabelX60Qh_739: ;}}
          returnLabelX60Qh_736: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_742 = X60Qx_99.fld_1;
            {
              if  (destX60Qh_742) {
                NB8 X60QxX60Qh_743 = arcDec_0_sysvq0asl((&(*destX60Qh_742).r_00));
                if  (X60QxX60Qh_743) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_742).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_742);}
                ;}
              ;
              returnLabelX60Qh_744: ;}}
          returnLabelX60Qh_741: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_747 = X60Qx_98.fld_1;
            {
              if  (destX60Qh_747) {
                NB8 X60QxX60Qh_748 = arcDec_0_sysvq0asl((&(*destX60Qh_747).r_00));
                if  (X60QxX60Qh_748) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_747).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_747);}
                ;}
              ;
              returnLabelX60Qh_749: ;}}
          returnLabelX60Qh_746: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_752 = X60Qx_97.fld_1;
            {
              if  (destX60Qh_752) {
                NB8 X60QxX60Qh_753 = arcDec_0_sysvq0asl((&(*destX60Qh_752).r_00));
                if  (X60QxX60Qh_753) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_752).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_752);}
                ;}
              ;
              returnLabelX60Qh_754: ;}}
          returnLabelX60Qh_751: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_82;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_49 = X60Qx_102.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_755 = (&X60Qx_102.fld_1);
      {
        (*destX60Qh_755) = NIM_NIL;
        returnLabelX60Qh_756: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_103 = minusQ_1_opeox9hqg(X60Qtmp_49, 3.0);
    if  (X60Qx_103.fld_0) {
      result_15.fld_0 = X60Qx_103.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_759 = X60Qx_103.fld_1;
            {
              if  (destX60Qh_759) {
                NB8 X60QxX60Qh_760 = arcDec_0_sysvq0asl((&(*destX60Qh_759).r_00));
                if  (X60QxX60Qh_760) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_759).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_759);}
                ;}
              ;
              returnLabelX60Qh_761: ;}}
          returnLabelX60Qh_758: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_764 = X60Qx_102.fld_1;
            {
              if  (destX60Qh_764) {
                NB8 X60QxX60Qh_765 = arcDec_0_sysvq0asl((&(*destX60Qh_764).r_00));
                if  (X60QxX60Qh_765) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_764).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_764);}
                ;}
              ;
              returnLabelX60Qh_766: ;}}
          returnLabelX60Qh_763: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_769 = X60Qx_100.fld_1;
            {
              if  (destX60Qh_769) {
                NB8 X60QxX60Qh_770 = arcDec_0_sysvq0asl((&(*destX60Qh_769).r_00));
                if  (X60QxX60Qh_770) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_769).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_769);}
                ;}
              ;
              returnLabelX60Qh_771: ;}}
          returnLabelX60Qh_768: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_774 = X60Qx_99.fld_1;
            {
              if  (destX60Qh_774) {
                NB8 X60QxX60Qh_775 = arcDec_0_sysvq0asl((&(*destX60Qh_774).r_00));
                if  (X60QxX60Qh_775) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_774).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_774);}
                ;}
              ;
              returnLabelX60Qh_776: ;}}
          returnLabelX60Qh_773: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_779 = X60Qx_98.fld_1;
            {
              if  (destX60Qh_779) {
                NB8 X60QxX60Qh_780 = arcDec_0_sysvq0asl((&(*destX60Qh_779).r_00));
                if  (X60QxX60Qh_780) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_779).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_779);}
                ;}
              ;
              returnLabelX60Qh_781: ;}}
          returnLabelX60Qh_778: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_784 = X60Qx_97.fld_1;
            {
              if  (destX60Qh_784) {
                NB8 X60QxX60Qh_785 = arcDec_0_sysvq0asl((&(*destX60Qh_784).r_00));
                if  (X60QxX60Qh_785) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_784).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_784);}
                ;}
              ;
              returnLabelX60Qh_786: ;}}
          returnLabelX60Qh_783: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_83;
      return result_15;}
    ;
    X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_50 = (&result_15.fld_1);
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_51 = X60Qx_103.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_787 = (&X60Qx_103.fld_1);
      {
        (*destX60Qh_787) = NIM_NIL;
        returnLabelX60Qh_788: ;}}
    {
      X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm destX60Qh_789 = (*X60Qlhs_50);
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_791 = destX60Qh_789.fld_1;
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
    (*X60Qlhs_50) = (X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
      .fld_0 = X60Qx_101.fld_1, .fld_1 = X60Qtmp_51}
    ;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_796 = X60Qx_103.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_801 = X60Qx_102.fld_1;
          {
            if  (destX60Qh_801) {
              NB8 X60QxX60Qh_802 = arcDec_0_sysvq0asl((&(*destX60Qh_801).r_00));
              if  (X60QxX60Qh_802) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_801).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_801);}
              ;}
            ;
            returnLabelX60Qh_803: ;}}
        returnLabelX60Qh_800: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_806 = X60Qx_100.fld_1;
          {
            if  (destX60Qh_806) {
              NB8 X60QxX60Qh_807 = arcDec_0_sysvq0asl((&(*destX60Qh_806).r_00));
              if  (X60QxX60Qh_807) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_806).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_806);}
              ;}
            ;
            returnLabelX60Qh_808: ;}}
        returnLabelX60Qh_805: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_811 = X60Qx_99.fld_1;
          {
            if  (destX60Qh_811) {
              NB8 X60QxX60Qh_812 = arcDec_0_sysvq0asl((&(*destX60Qh_811).r_00));
              if  (X60QxX60Qh_812) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_811).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_811);}
              ;}
            ;
            returnLabelX60Qh_813: ;}}
        returnLabelX60Qh_810: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_816 = X60Qx_98.fld_1;
          {
            if  (destX60Qh_816) {
              NB8 X60QxX60Qh_817 = arcDec_0_sysvq0asl((&(*destX60Qh_816).r_00));
              if  (X60QxX60Qh_817) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_816).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_816);}
              ;}
            ;
            returnLabelX60Qh_818: ;}}
        returnLabelX60Qh_815: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_821 = X60Qx_97.fld_1;
          {
            if  (destX60Qh_821) {
              NB8 X60QxX60Qh_822 = arcDec_0_sysvq0asl((&(*destX60Qh_821).r_00));
              if  (X60QxX60Qh_822) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_821).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_821);}
              ;}
            ;
            returnLabelX60Qh_823: ;}}
        returnLabelX60Qh_820: ;}}}
  goto X60QL_73;
  X60QL_95: ;
  {
    NB8 X60Qx_105 = eqQ_21_sysvq0asl(name_2, (string_0_sysvq0asl){
      .bytes_0 = 126879614990085ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_105)) {
      {
        goto X60QL_104;}}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_106 = sin_0_funtz6gny(x_1);
    if  (X60Qx_106.fld_0) {
      result_15.fld_0 = X60Qx_106.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_826 = X60Qx_106.fld_1;
            {
              if  (destX60Qh_826) {
                NB8 X60QxX60Qh_827 = arcDec_0_sysvq0asl((&(*destX60Qh_826).r_00));
                if  (X60QxX60Qh_827) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_826).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_826);}
                ;}
              ;
              returnLabelX60Qh_828: ;}}
          returnLabelX60Qh_825: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_84;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_19;
    {
      {
        if  (x_1) {
          arcInc_0_sysvq0asl((&(*x_1).r_00));}
        ;
        X60Qxc_19 = x_1;
        returnLabelX60Qh_831: ;}}
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_20;
    {
      {
        if  (x_1) {
          arcInc_0_sysvq0asl((&(*x_1).r_00));}
        ;
        X60Qxc_20 = x_1;
        returnLabelX60Qh_834: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_107 = starQ_0_opeox9hqg(X60Qxc_19, X60Qxc_20);
    if  (X60Qx_107.fld_0) {
      result_15.fld_0 = X60Qx_107.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_837 = X60Qx_107.fld_1;
            {
              if  (destX60Qh_837) {
                NB8 X60QxX60Qh_838 = arcDec_0_sysvq0asl((&(*destX60Qh_837).r_00));
                if  (X60QxX60Qh_838) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_837).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_837);}
                ;}
              ;
              returnLabelX60Qh_839: ;}}
          returnLabelX60Qh_836: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_842 = X60Qx_106.fld_1;
            {
              if  (destX60Qh_842) {
                NB8 X60QxX60Qh_843 = arcDec_0_sysvq0asl((&(*destX60Qh_842).r_00));
                if  (X60QxX60Qh_843) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_842).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_842);}
                ;}
              ;
              returnLabelX60Qh_844: ;}}
          returnLabelX60Qh_841: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_85;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_52 = X60Qx_107.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_845 = (&X60Qx_107.fld_1);
      {
        (*destX60Qh_845) = NIM_NIL;
        returnLabelX60Qh_846: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_108 = slashQ_1_opeox9hqg(X60Qtmp_52, 50.0);
    if  (X60Qx_108.fld_0) {
      result_15.fld_0 = X60Qx_108.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_849 = X60Qx_108.fld_1;
            {
              if  (destX60Qh_849) {
                NB8 X60QxX60Qh_850 = arcDec_0_sysvq0asl((&(*destX60Qh_849).r_00));
                if  (X60QxX60Qh_850) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_849).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_849);}
                ;}
              ;
              returnLabelX60Qh_851: ;}}
          returnLabelX60Qh_848: ;}}
      {
        {
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_107.fld_1);
          returnLabelX60Qh_853: ;}}
      {
        {
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_106.fld_1);
          returnLabelX60Qh_855: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_86;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_53 = X60Qx_106.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_856 = (&X60Qx_106.fld_1);
      {
        (*destX60Qh_856) = NIM_NIL;
        returnLabelX60Qh_857: ;}}
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_54 = X60Qx_108.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_858 = (&X60Qx_108.fld_1);
      {
        (*destX60Qh_858) = NIM_NIL;
        returnLabelX60Qh_859: ;}}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_109 = plusQ_0_opeox9hqg(X60Qtmp_53, X60Qtmp_54);
    if  (X60Qx_109.fld_0) {
      result_15.fld_0 = X60Qx_109.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_109.fld_1);
          returnLabelX60Qh_861: ;}}
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_107);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_106);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_87;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_110 = sum_0_funtz6gny(X60Qx_109.fld_1, NIM_FALSE);
    if  (X60Qx_110.fld_0) {
      result_15.fld_0 = X60Qx_110.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_110);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_109);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_107);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_106);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_88;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_111 = toFloat_0_funtz6gny(X60Qx_110.fld_1);
    if  (X60Qx_111.fld_0) {
      result_15.fld_0 = X60Qx_111.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_110);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_109);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_107);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_106);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_89;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_112 = cos_0_funtz6gny(x_1);
    if  (X60Qx_112.fld_0) {
      result_15.fld_0 = X60Qx_112.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_112);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_110);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_109);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_107);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_106);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_90;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_21 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(x_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_113 = slashQ_1_opeox9hqg(X60Qxc_21, 25.0);
    if  (X60Qx_113.fld_0) {
      result_15.fld_0 = X60Qx_113.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_113);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_112);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_110);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_109);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_107);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_106);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_91;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_55 = X60Qx_112.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_112.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_56 = X60Qx_113.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_113.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_114 = plusQ_0_opeox9hqg(X60Qtmp_55, X60Qtmp_56);
    if  (X60Qx_114.fld_0) {
      result_15.fld_0 = X60Qx_114.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_114);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_113);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_112);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_110);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_109);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_107);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_106);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_92;
      return result_15;}
    ;
    X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_57 = (&result_15.fld_1);
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_58 = X60Qx_114.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_114.fld_1));
    eQdestroyQ_AtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_57));
    (*X60Qlhs_57) = (X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
      .fld_0 = X60Qx_111.fld_1, .fld_1 = X60Qtmp_58}
    ;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_113);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_110);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_107);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_106);}
  goto X60QL_73;
  X60QL_104: ;
  {
    NB8 X60Qx_116 = eqQ_21_sysvq0asl(name_2, (string_0_sysvq0asl){
      .bytes_0 = 8243110633237733895ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_116)) {
      {
        goto X60QL_115;}}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_117 = log_0_funtz6gny(x_1);
    if  (X60Qx_117.fld_0) {
      result_15.fld_0 = X60Qx_117.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_117);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_93;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_59 = X60Qx_117.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_117.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_22 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(x_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_118 = minusQ_0_opeox9hqg(X60Qxc_22, X60Qtmp_59);
    if  (X60Qx_118.fld_0) {
      result_15.fld_0 = X60Qx_118.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_118);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_117);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_94;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_119 = sum_0_funtz6gny(X60Qx_118.fld_1, NIM_FALSE);
    if  (X60Qx_119.fld_0) {
      result_15.fld_0 = X60Qx_119.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_119);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_118);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_117);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_95;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_120 = toFloat_0_funtz6gny(X60Qx_119.fld_1);
    if  (X60Qx_120.fld_0) {
      result_15.fld_0 = X60Qx_120.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_119);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_118);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_117);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_96;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_23 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(x_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_121 = slashQ_3_opeox9hqg(1.0, X60Qxc_23);
    if  (X60Qx_121.fld_0) {
      result_15.fld_0 = X60Qx_121.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_121);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_119);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_118);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_117);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_97;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_60 = X60Qx_121.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_121.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_122 = minusQ_3_opeox9hqg(1.0, X60Qtmp_60);
    if  (X60Qx_122.fld_0) {
      result_15.fld_0 = X60Qx_122.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_122);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_121);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_119);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_118);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_117);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_98;
      return result_15;}
    ;
    X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_61 = (&result_15.fld_1);
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_62 = X60Qx_122.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_122.fld_1));
    eQdestroyQ_AtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_61));
    (*X60Qlhs_61) = (X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
      .fld_0 = X60Qx_120.fld_1, .fld_1 = X60Qtmp_62}
    ;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_122);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_121);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_119);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_118);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_117);}
  goto X60QL_73;
  X60QL_115: ;
  {
    HSlice_0_Ii5kgy01_ans73xenm X60Qx_123 = ___1_It2rgl21_ans73xenm(IL64(0), IL64(2));
    Index_0_braz3ue8c X60Qx_124 = toIndex_3_braz3ue8c(X60Qx_123);
    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
      .a = {
        X60Qx_124}}
    ;
    openArray_0_Iud7g38_ans73xenm X60Qx_125 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm a_8 = index_0_braz3ue8c(x_1, X60Qx_125);
    if  (a_8.fld_0) {
      result_15.fld_0 = a_8.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_99;
      return result_15;}
    ;
    HSlice_0_Ii5kgy01_ans73xenm X60Qx_126 = ___1_It2rgl21_ans73xenm(IL64(1), IL64(1));
    Index_0_braz3ue8c X60Qx_127 = toIndex_3_braz3ue8c(X60Qx_126);
    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
      .a = {
        X60Qx_127}}
    ;
    openArray_0_Iud7g38_ans73xenm X60Qx_128 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = index_0_braz3ue8c(x_1, X60Qx_128);
    if  (X60Qx_129.fld_0) {
      result_15.fld_0 = X60Qx_129.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_100;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_130 = roofQ_2_opeox9hqg(a_8.fld_1, IL64(2));
    if  (X60Qx_130.fld_0) {
      result_15.fld_0 = X60Qx_130.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_101;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_63 = X60Qx_129.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_129.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_64 = X60Qx_130.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_130.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm off_1 = minusQ_0_opeox9hqg(X60Qtmp_63, X60Qtmp_64);
    if  (off_1.fld_0) {
      result_15.fld_0 = off_1.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_102;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_131 = roofQ_2_opeox9hqg(off_1.fld_1, IL64(2));
    if  (X60Qx_131.fld_0) {
      result_15.fld_0 = X60Qx_131.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_103;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_65 = X60Qx_131.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_131.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_132 = starQ_3_opeox9hqg(100.0, X60Qtmp_65);
    if  (X60Qx_132.fld_0) {
      result_15.fld_0 = X60Qx_132.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_104;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_24 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8.fld_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_133 = minusQ_3_opeox9hqg(1.0, X60Qxc_24);
    if  (X60Qx_133.fld_0) {
      result_15.fld_0 = X60Qx_133.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_105;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_134 = roofQ_2_opeox9hqg(X60Qx_133.fld_1, IL64(2));
    if  (X60Qx_134.fld_0) {
      result_15.fld_0 = X60Qx_134.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_106;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_66 = X60Qx_132.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_132.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_67 = X60Qx_134.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_134.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_135 = plusQ_0_opeox9hqg(X60Qtmp_66, X60Qtmp_67);
    if  (X60Qx_135.fld_0) {
      result_15.fld_0 = X60Qx_135.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_107;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_136 = sum_0_funtz6gny(X60Qx_135.fld_1, NIM_FALSE);
    if  (X60Qx_136.fld_0) {
      result_15.fld_0 = X60Qx_136.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_108;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_137 = toFloat_0_funtz6gny(X60Qx_136.fld_1);
    if  (X60Qx_137.fld_0) {
      result_15.fld_0 = X60Qx_137.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_109;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_25 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8.fld_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_138 = starQ_3_opeox9hqg(-400.0, X60Qxc_25);
    if  (X60Qx_138.fld_0) {
      result_15.fld_0 = X60Qx_138.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_110;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_68 = X60Qx_138.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_138.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_26 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1.fld_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_139 = starQ_0_opeox9hqg(X60Qtmp_68, X60Qxc_26);
    if  (X60Qx_139.fld_0) {
      result_15.fld_0 = X60Qx_139.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_111;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_69 = a_8.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&a_8.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_140 = minusQ_3_opeox9hqg(1.0, X60Qtmp_69);
    if  (X60Qx_140.fld_0) {
      result_15.fld_0 = X60Qx_140.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_112;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_70 = X60Qx_140.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_140.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_141 = starQ_3_opeox9hqg(2.0, X60Qtmp_70);
    if  (X60Qx_141.fld_0) {
      result_15.fld_0 = X60Qx_141.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_141);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_113;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_71 = X60Qx_139.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_139.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_72 = X60Qx_141.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_141.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_142 = minusQ_0_opeox9hqg(X60Qtmp_71, X60Qtmp_72);
    if  (X60Qx_142.fld_0) {
      result_15.fld_0 = X60Qx_142.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_142);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_141);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_114;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_143 = end1_0_ans73xenm(x_1);
    if  (X60Qx_143.fld_0) {
      result_15.fld_0 = X60Qx_143.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_143);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_142);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_141);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_115;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_73 = X60Qx_142.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_142.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_74 = X60Qx_143.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_143.fld_1));
    seq_0_I2o7qlg1_ans73xenm X60Qx_144 = atQ_0_I15pl661_ans73xenm((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
      .a = {
        X60Qtmp_73, X60Qtmp_74}}
    );
    openArray_0_Ilo3aqy1_ans73xenm X60Qx_145 = toOpenArray_1_Ih0z3b6_ans73xenm((&X60Qx_144));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_146 = concat_0_funtz6gny(X60Qx_145, IL64(0));
    if  (X60Qx_146.fld_0) {
      result_15.fld_0 = X60Qx_146.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_146);
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_144);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_143);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_142);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_141);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_116;
      return result_15;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_147 = end1_0_ans73xenm(x_1);
    if  (X60Qx_147.fld_0) {
      result_15.fld_0 = X60Qx_147.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_147);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_146);
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_144);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_143);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_142);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_141);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_117;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_75 = off_1.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&off_1.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_148 = starQ_3_opeox9hqg(200.0, X60Qtmp_75);
    if  (X60Qx_148.fld_0) {
      result_15.fld_0 = X60Qx_148.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_148);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_147);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_146);
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_144);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_143);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_142);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_141);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_118;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_76 = X60Qx_147.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_147.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_77 = X60Qx_148.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_148.fld_1));
    seq_0_I2o7qlg1_ans73xenm X60Qx_149 = atQ_0_I15pl661_ans73xenm((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
      .a = {
        X60Qtmp_76, X60Qtmp_77}}
    );
    openArray_0_Ilo3aqy1_ans73xenm X60Qx_150 = toOpenArray_1_Ih0z3b6_ans73xenm((&X60Qx_149));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_151 = concat_0_funtz6gny(X60Qx_150, IL64(0));
    if  (X60Qx_151.fld_0) {
      result_15.fld_0 = X60Qx_151.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_151);
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_149);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_148);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_147);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_146);
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_144);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_143);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_142);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_141);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_119;
      return result_15;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_78 = X60Qx_146.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_146.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_79 = X60Qx_151.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_151.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_152 = plusQ_0_opeox9hqg(X60Qtmp_78, X60Qtmp_79);
    if  (X60Qx_152.fld_0) {
      result_15.fld_0 = X60Qx_152.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_152);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_151);
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_149);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_148);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_147);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_146);
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_144);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_143);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_142);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_141);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
      exc_0_sysvq0asl = X60QexitExc_120;
      return result_15;}
    ;
    X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_80 = (&result_15.fld_1);
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_81 = X60Qx_152.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_152.fld_1));
    eQdestroyQ_AtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_80));
    (*X60Qlhs_80) = (X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
      .fld_0 = X60Qx_137.fld_1, .fld_1 = X60Qtmp_81}
    ;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_152);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_151);
    eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_149);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_148);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_147);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_146);
    eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_144);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_143);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_133);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_132);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(off_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_129);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(a_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));}
  X60QL_73: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
  exc_0_sysvq0asl = X60QexitExc_121;
  return result_15;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fitOf_0_ans73xenm(RefCase_0_ref3e1grm1* c_4, NF64 tol_0, NI64 maxiter_0, Backend_0_dis5o5k5u1 backend_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0SX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_17;
  {
    {
      {
        X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_864 = (&(*(&result_17)).fld_1);
        {
          eQwasmovedQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*destX60Qh_864).fld_0));
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_866 = (&(*destX60Qh_864).fld_1);
            {
              (*destX60Qh_866) = NIM_NIL;
              returnLabelX60Qh_867: ;}}
          returnLabelX60Qh_865: ;}}
      returnLabelX60Qh_863: ;}}
  result_17.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X_1 = given_0_ans73xenm((&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 22529ull, .more_0 = NIM_NIL}
  , backend_5);
  if  (X_1.fld_0) {
    result_17.fld_0 = X_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_870 = X_1.fld_1;
          {
            if  (destX60Qh_870) {
              NB8 X60QxX60Qh_871 = arcDec_0_sysvq0asl((&(*destX60Qh_870).r_00));
              if  (X60QxX60Qh_871) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_870).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_870);}
              ;}
            ;
            returnLabelX60Qh_872: ;}}
        returnLabelX60Qh_869: ;}}
    exc_0_sysvq0asl = X60QexitExc_122;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_153 = given_0_ans73xenm((&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 30977ull, .more_0 = NIM_NIL}
  , backend_5);
  if  (X60Qx_153.fld_0) {
    result_17.fld_0 = X60Qx_153.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_875 = X60Qx_153.fld_1;
          {
            if  (destX60Qh_875) {
              NB8 X60QxX60Qh_876 = arcDec_0_sysvq0asl((&(*destX60Qh_875).r_00));
              if  (X60QxX60Qh_876) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_875).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_875);}
              ;}
            ;
            returnLabelX60Qh_877: ;}}
        returnLabelX60Qh_874: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_880 = X_1.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_123;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_154 = wanted_0_ans73xenm((&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 8315179226402415367ull, .more_0 = NIM_NIL}
  , backend_5);
  if  (X60Qx_154.fld_0) {
    result_17.fld_0 = X60Qx_154.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_885 = X60Qx_154.fld_1;
          {
            if  (destX60Qh_885) {
              NB8 X60QxX60Qh_886 = arcDec_0_sysvq0asl((&(*destX60Qh_885).r_00));
              if  (X60QxX60Qh_886) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_885).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_885);}
              ;}
            ;
            returnLabelX60Qh_887: ;}}
        returnLabelX60Qh_884: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_890 = X60Qx_153.fld_1;
          {
            if  (destX60Qh_890) {
              NB8 X60QxX60Qh_891 = arcDec_0_sysvq0asl((&(*destX60Qh_890).r_00));
              if  (X60QxX60Qh_891) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_890).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_890);}
              ;}
            ;
            returnLabelX60Qh_892: ;}}
        returnLabelX60Qh_889: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_895 = X_1.fld_1;
          {
            if  (destX60Qh_895) {
              NB8 X60QxX60Qh_896 = arcDec_0_sysvq0asl((&(*destX60Qh_895).r_00));
              if  (X60QxX60Qh_896) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_895).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_895);}
              ;}
            ;
            returnLabelX60Qh_897: ;}}
        returnLabelX60Qh_894: ;}}
    exc_0_sysvq0asl = X60QexitExc_124;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm Y_1 = columnsOfOnes_0_ans73xenm(X60Qx_153.fld_1, X60Qx_154.fld_1);
  if  (Y_1.fld_0) {
    result_17.fld_0 = Y_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_900 = Y_1.fld_1;
          {
            if  (destX60Qh_900) {
              NB8 X60QxX60Qh_901 = arcDec_0_sysvq0asl((&(*destX60Qh_900).r_00));
              if  (X60QxX60Qh_901) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_900).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_900);}
              ;}
            ;
            returnLabelX60Qh_902: ;}}
        returnLabelX60Qh_899: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_905 = X60Qx_154.fld_1;
          {
            if  (destX60Qh_905) {
              NB8 X60QxX60Qh_906 = arcDec_0_sysvq0asl((&(*destX60Qh_905).r_00));
              if  (X60QxX60Qh_906) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_905).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_905);}
              ;}
            ;
            returnLabelX60Qh_907: ;}}
        returnLabelX60Qh_904: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_910 = X60Qx_153.fld_1;
          {
            if  (destX60Qh_910) {
              NB8 X60QxX60Qh_911 = arcDec_0_sysvq0asl((&(*destX60Qh_910).r_00));
              if  (X60QxX60Qh_911) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_910).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_910);}
              ;}
            ;
            returnLabelX60Qh_912: ;}}
        returnLabelX60Qh_909: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_915 = X_1.fld_1;
          {
            if  (destX60Qh_915) {
              NB8 X60QxX60Qh_916 = arcDec_0_sysvq0asl((&(*destX60Qh_915).r_00));
              if  (X60QxX60Qh_916) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_915).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_915);}
              ;}
            ;
            returnLabelX60Qh_917: ;}}
        returnLabelX60Qh_914: ;}}
    exc_0_sysvq0asl = X60QexitExc_125;
    return result_17;}
  ;
  RefArg_0_ref3e1grm1 X60Qx_155 = arg_0_ref3e1grm1((&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 107101190643973ull, .more_0 = NIM_NIL}
  );
  NF64 alpha_1 = X60Qx_155.floatValue_0;
  RefArg_0_ref3e1grm1 X60Qx_156 = arg_0_ref3e1grm1((&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 7305808800595732990ull, .more_0 = (&strlit_0_I8109438712584922037_ans73xenm)}
  );
  NB8 intercept_2 = X60Qx_156.boolValue_0;
  seq_0_Iotb7mc_alg6wab0a X60Qx_157 = shape_0_bachjlq201(Y_1.fld_1);
  NI64* X60Qx_158;
  {
    {
      if  ((!(IL64(1) < (*(&X60Qx_157)).len_0))) {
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
          X60Qx_158 = (&(*(&(*(&X60Qx_157)))).data_0[IL64(1)]);
          returnLabelX60Qh_925: ;}}
      returnLabelX60Qh_921: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_159 = shape_0_bachjlq201(X_1.fld_1);
  NI64* X60Qx_160;
  {
    {
      if  ((!(IL64(1) < (*(&X60Qx_159)).len_0))) {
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
          X60Qx_160 = (&(*(&(*(&X60Qx_159)))).data_0[IL64(1)]);
          returnLabelX60Qh_933: ;}}
      returnLabelX60Qh_929: ;}}
  X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm X60Qtmptup_0 = (X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm){
    .fld_0 = (*X60Qx_158), .fld_1 = (*X60Qx_160)}
  ;
  NI64 k_0 = X60Qtmptup_0.fld_0;
  NI64 d_1 = X60Qtmptup_0.fld_1;
  NI64 X60Qx_161;
  if  (intercept_2) {
    {
      X60Qx_161 = ((NI64)(d_1 + IL64(1)));}}
  else {
    {
      X60Qx_161 = d_1;}}
  ;
  NI64 p_0 = X60Qx_161;
  seq_0_Iotb7mc_alg6wab0a X60Qx_162 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      ((NI64)(k_0 * p_0))}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_163;
  {
    {
      NI64* X60QxX60Qh_936;
      {
        {
          X60QxX60Qh_936 = (*(&X60Qx_162)).data_0;
          returnLabelX60Qh_940: ;}}
      X60Qx_163 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_936, .len_0 = (*(&X60Qx_162)).len_0}
      ;
      returnLabelX60Qh_937: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_164 = zeros_0_funtz6gny(X60Qx_163, backend_5);
  if  (X60Qx_164.fld_0) {
    result_17.fld_0 = X60Qx_164.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_943 = X60Qx_164.fld_1;
          {
            if  (destX60Qh_943) {
              NB8 X60QxX60Qh_944 = arcDec_0_sysvq0asl((&(*destX60Qh_943).r_00));
              if  (X60QxX60Qh_944) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_943).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_943);}
              ;}
            ;
            returnLabelX60Qh_945: ;}}
        returnLabelX60Qh_942: ;}}
    {
      {
        if  ((!(X60Qx_162.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_947 = IL64(0);
            XC2QXB4QlxX60Qh_948: ;
            NB8 fencedX60Qh_949;
            {
              {
                fencedX60Qh_949 = NIM_FALSE;
                returnLabelX60Qh_952: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_162.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_949);}}
        ;
        returnLabelX60Qh_950: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
    eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
    eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_955 = Y_1.fld_1;
          {
            if  (destX60Qh_955) {
              NB8 X60QxX60Qh_956 = arcDec_0_sysvq0asl((&(*destX60Qh_955).r_00));
              if  (X60QxX60Qh_956) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_955).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_955);}
              ;}
            ;
            returnLabelX60Qh_957: ;}}
        returnLabelX60Qh_954: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_960 = X60Qx_154.fld_1;
          {
            if  (destX60Qh_960) {
              NB8 X60QxX60Qh_961 = arcDec_0_sysvq0asl((&(*destX60Qh_960).r_00));
              if  (X60QxX60Qh_961) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_960).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_960);}
              ;}
            ;
            returnLabelX60Qh_962: ;}}
        returnLabelX60Qh_959: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_965 = X60Qx_153.fld_1;
          {
            if  (destX60Qh_965) {
              NB8 X60QxX60Qh_966 = arcDec_0_sysvq0asl((&(*destX60Qh_965).r_00));
              if  (X60QxX60Qh_966) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_965).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_965);}
              ;}
            ;
            returnLabelX60Qh_967: ;}}
        returnLabelX60Qh_964: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_970 = X_1.fld_1;
          {
            if  (destX60Qh_970) {
              NB8 X60QxX60Qh_971 = arcDec_0_sysvq0asl((&(*destX60Qh_970).r_00));
              if  (X60QxX60Qh_971) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_970).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_970);}
              ;}
            ;
            returnLabelX60Qh_972: ;}}
        returnLabelX60Qh_969: ;}}
    exc_0_sysvq0asl = X60QexitExc_126;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm w_1 = lbfgs_0_opt6oz4ft1(X60Qx_164.fld_1, tol_0, ((NF64)1.4210854715202004e-14), maxiter_0, IL64(10), IL64(50), IL64(15000));
  if  (w_1.fld_0) {
    result_17.fld_0 = w_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*(&w_1)).fld_1));
        returnLabelX60Qh_974: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_977 = X60Qx_164.fld_1;
          {
            if  (destX60Qh_977) {
              NB8 X60QxX60Qh_978 = arcDec_0_sysvq0asl((&(*destX60Qh_977).r_00));
              if  (X60QxX60Qh_978) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_977).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_977);}
              ;}
            ;
            returnLabelX60Qh_979: ;}}
        returnLabelX60Qh_976: ;}}
    {
      {
        if  ((!(X60Qx_162.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_981 = IL64(0);
            XC2QXB4QlxX60Qh_982: ;
            NB8 fencedX60Qh_983;
            {
              {
                fencedX60Qh_983 = NIM_FALSE;
                returnLabelX60Qh_986: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_162.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_983);}}
        ;
        returnLabelX60Qh_984: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
    eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
    eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_989 = Y_1.fld_1;
          {
            if  (destX60Qh_989) {
              NB8 X60QxX60Qh_990 = arcDec_0_sysvq0asl((&(*destX60Qh_989).r_00));
              if  (X60QxX60Qh_990) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_989).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_989);}
              ;}
            ;
            returnLabelX60Qh_991: ;}}
        returnLabelX60Qh_988: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_994 = X60Qx_154.fld_1;
          {
            if  (destX60Qh_994) {
              NB8 X60QxX60Qh_995 = arcDec_0_sysvq0asl((&(*destX60Qh_994).r_00));
              if  (X60QxX60Qh_995) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_994).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_994);}
              ;}
            ;
            returnLabelX60Qh_996: ;}}
        returnLabelX60Qh_993: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_999 = X60Qx_153.fld_1;
          {
            if  (destX60Qh_999) {
              NB8 X60QxX60Qh_1000 = arcDec_0_sysvq0asl((&(*destX60Qh_999).r_00));
              if  (X60QxX60Qh_1000) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_999).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_999);}
              ;}
            ;
            returnLabelX60Qh_1001: ;}}
        returnLabelX60Qh_998: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1004 = X_1.fld_1;
          {
            if  (destX60Qh_1004) {
              NB8 X60QxX60Qh_1005 = arcDec_0_sysvq0asl((&(*destX60Qh_1004).r_00));
              if  (X60QxX60Qh_1005) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1004).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1004);}
              ;}
            ;
            returnLabelX60Qh_1006: ;}}
        returnLabelX60Qh_1003: ;}}
    exc_0_sysvq0asl = X60QexitExc_127;
    return result_17;}
  ;
  if  (w_1.fld_1.why_0 == IL64(0)) {
    while  (NIM_TRUE) {
      {
        seq_0_Iotb7mc_alg6wab0a X60Qx_165 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
          .a = {
            k_0, p_0}}
        );
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_166 = reshape_1_bachjlq201(w_1.fld_1.x_0, X60Qx_165);
        if  (X60Qx_166.fld_0) {
          result_17.fld_0 = X60Qx_166.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1009 = X60Qx_166.fld_1;
                {
                  if  (destX60Qh_1009) {
                    NB8 X60QxX60Qh_1010 = arcDec_0_sysvq0asl((&(*destX60Qh_1009).r_00));
                    if  (X60QxX60Qh_1010) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1009).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1009);}
                    ;}
                  ;
                  returnLabelX60Qh_1011: ;}}
              returnLabelX60Qh_1008: ;}}
          {
            {
              if  ((!(X60Qx_165.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1013 = IL64(0);
                  XC2QXB4QlxX60Qh_1014: ;
                  NB8 fencedX60Qh_1015;
                  {
                    {
                      fencedX60Qh_1015 = NIM_FALSE;
                      returnLabelX60Qh_1018: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_165.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1015);}}
              ;
              returnLabelX60Qh_1016: ;}}
          {
            {
              eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*(&w_1)).fld_1));
              returnLabelX60Qh_1020: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1023 = X60Qx_164.fld_1;
                {
                  if  (destX60Qh_1023) {
                    NB8 X60QxX60Qh_1024 = arcDec_0_sysvq0asl((&(*destX60Qh_1023).r_00));
                    if  (X60QxX60Qh_1024) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1023).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1023);}
                    ;}
                  ;
                  returnLabelX60Qh_1025: ;}}
              returnLabelX60Qh_1022: ;}}
          {
            {
              if  ((!(X60Qx_162.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1027 = IL64(0);
                  XC2QXB4QlxX60Qh_1028: ;
                  NB8 fencedX60Qh_1029;
                  {
                    {
                      fencedX60Qh_1029 = NIM_FALSE;
                      returnLabelX60Qh_1032: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_162.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1029);}}
              ;
              returnLabelX60Qh_1030: ;}}
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1035 = Y_1.fld_1;
                {
                  if  (destX60Qh_1035) {
                    NB8 X60QxX60Qh_1036 = arcDec_0_sysvq0asl((&(*destX60Qh_1035).r_00));
                    if  (X60QxX60Qh_1036) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1035).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1035);}
                    ;}
                  ;
                  returnLabelX60Qh_1037: ;}}
              returnLabelX60Qh_1034: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1040 = X60Qx_154.fld_1;
                {
                  if  (destX60Qh_1040) {
                    NB8 X60QxX60Qh_1041 = arcDec_0_sysvq0asl((&(*destX60Qh_1040).r_00));
                    if  (X60QxX60Qh_1041) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1040).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1040);}
                    ;}
                  ;
                  returnLabelX60Qh_1042: ;}}
              returnLabelX60Qh_1039: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1045 = X60Qx_153.fld_1;
                {
                  if  (destX60Qh_1045) {
                    NB8 X60QxX60Qh_1046 = arcDec_0_sysvq0asl((&(*destX60Qh_1045).r_00));
                    if  (X60QxX60Qh_1046) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1045).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1045);}
                    ;}
                  ;
                  returnLabelX60Qh_1047: ;}}
              returnLabelX60Qh_1044: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1050 = X_1.fld_1;
                {
                  if  (destX60Qh_1050) {
                    NB8 X60QxX60Qh_1051 = arcDec_0_sysvq0asl((&(*destX60Qh_1050).r_00));
                    if  (X60QxX60Qh_1051) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1050).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1050);}
                    ;}
                  ;
                  returnLabelX60Qh_1052: ;}}
              returnLabelX60Qh_1049: ;}}
          exc_0_sysvq0asl = X60QexitExc_128;
          return result_17;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qtmptup_1 = lossAndSlope_0_ans73xenm(X_1.fld_1, Y_1.fld_1, X60Qx_166.fld_1, alpha_1, intercept_2);
        if  (X60Qtmptup_1.fld_0) {
          result_17.fld_0 = X60Qtmptup_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_1055 = X60Qtmptup_1.fld_1;
                {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1057 = destX60Qh_1055.fld_0;
                    {
                      if  (destX60Qh_1057) {
                        NB8 X60QxX60Qh_1058 = arcDec_0_sysvq0asl((&(*destX60Qh_1057).r_00));
                        if  (X60QxX60Qh_1058) {
                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1057).d_00);
                          deallocFixed_0_sysvq0asl(destX60Qh_1057);}
                        ;}
                      ;
                      returnLabelX60Qh_1059: ;}}
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1060 = destX60Qh_1055.fld_1;
                    {
                      if  (destX60Qh_1060) {
                        NB8 X60QxX60Qh_1061 = arcDec_0_sysvq0asl((&(*destX60Qh_1060).r_00));
                        if  (X60QxX60Qh_1061) {
                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1060).d_00);
                          deallocFixed_0_sysvq0asl(destX60Qh_1060);}
                        ;}
                      ;
                      returnLabelX60Qh_1062: ;}}
                  returnLabelX60Qh_1056: ;}}
              returnLabelX60Qh_1054: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1065 = X60Qx_166.fld_1;
                {
                  if  (destX60Qh_1065) {
                    NB8 X60QxX60Qh_1066 = arcDec_0_sysvq0asl((&(*destX60Qh_1065).r_00));
                    if  (X60QxX60Qh_1066) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1065).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1065);}
                    ;}
                  ;
                  returnLabelX60Qh_1067: ;}}
              returnLabelX60Qh_1064: ;}}
          {
            {
              if  ((!(X60Qx_165.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1069 = IL64(0);
                  XC2QXB4QlxX60Qh_1070: ;
                  NB8 fencedX60Qh_1071;
                  {
                    {
                      fencedX60Qh_1071 = NIM_FALSE;
                      returnLabelX60Qh_1074: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_165.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1071);}}
              ;
              returnLabelX60Qh_1072: ;}}
          {
            {
              eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*(&w_1)).fld_1));
              returnLabelX60Qh_1076: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1079 = X60Qx_164.fld_1;
                {
                  if  (destX60Qh_1079) {
                    NB8 X60QxX60Qh_1080 = arcDec_0_sysvq0asl((&(*destX60Qh_1079).r_00));
                    if  (X60QxX60Qh_1080) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1079).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1079);}
                    ;}
                  ;
                  returnLabelX60Qh_1081: ;}}
              returnLabelX60Qh_1078: ;}}
          {
            {
              if  ((!(X60Qx_162.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1083 = IL64(0);
                  XC2QXB4QlxX60Qh_1084: ;
                  NB8 fencedX60Qh_1085;
                  {
                    {
                      fencedX60Qh_1085 = NIM_FALSE;
                      returnLabelX60Qh_1088: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_162.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1085);}}
              ;
              returnLabelX60Qh_1086: ;}}
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1091 = Y_1.fld_1;
                {
                  if  (destX60Qh_1091) {
                    NB8 X60QxX60Qh_1092 = arcDec_0_sysvq0asl((&(*destX60Qh_1091).r_00));
                    if  (X60QxX60Qh_1092) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1091).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1091);}
                    ;}
                  ;
                  returnLabelX60Qh_1093: ;}}
              returnLabelX60Qh_1090: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1096 = X60Qx_154.fld_1;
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
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1101 = X60Qx_153.fld_1;
                {
                  if  (destX60Qh_1101) {
                    NB8 X60QxX60Qh_1102 = arcDec_0_sysvq0asl((&(*destX60Qh_1101).r_00));
                    if  (X60QxX60Qh_1102) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1101).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1101);}
                    ;}
                  ;
                  returnLabelX60Qh_1103: ;}}
              returnLabelX60Qh_1100: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1106 = X_1.fld_1;
                {
                  if  (destX60Qh_1106) {
                    NB8 X60QxX60Qh_1107 = arcDec_0_sysvq0asl((&(*destX60Qh_1106).r_00));
                    if  (X60QxX60Qh_1107) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1106).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1106);}
                    ;}
                  ;
                  returnLabelX60Qh_1108: ;}}
              returnLabelX60Qh_1105: ;}}
          exc_0_sysvq0asl = X60QexitExc_129;
          return result_17;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* value_0 = X60Qtmptup_1.fld_1.fld_0;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1109 = (&X60Qtmptup_1.fld_1.fld_0);
          {
            (*destX60Qh_1109) = NIM_NIL;
            returnLabelX60Qh_1110: ;}}
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* slopes_0 = X60Qtmptup_1.fld_1.fld_1;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1111 = (&X60Qtmptup_1.fld_1.fld_1);
          {
            (*destX60Qh_1111) = NIM_NIL;
            returnLabelX60Qh_1112: ;}}
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_167;
        {
          {
            X60Qx_167.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QxX60Qh_1115 = values_1_bachjlq201(value_0);
            if  (X60QxX60Qh_1115.fld_0) {
              X60Qx_167.fld_0 = X60QxX60Qh_1115.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1116 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QxX60Qh_1115)).fld_1));
                  returnLabelX60Qh_1121: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1116;
              goto returnLabelX60Qh_1119;}
            ;
            NF64* X60QxX60Qh_1117;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_1122 = (&X60QxX60Qh_1115.fld_1.f_0);
              {
                if  ((!(IL64(0) < (*sX60Qh_1122).len_0))) {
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
                    X60QxX60Qh_1117 = (&(*(&(*sX60Qh_1122))).data_0[IL64(0)]);
                    returnLabelX60Qh_1129: ;}}
                returnLabelX60Qh_1125: ;}}
            X60Qx_167.fld_1 = (*X60QxX60Qh_1117);
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1118 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QxX60Qh_1115)).fld_1));
                returnLabelX60Qh_1131: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1118;
            returnLabelX60Qh_1119: ;}}
        if  (X60Qx_167.fld_0) {
          result_17.fld_0 = X60Qx_167.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              if  (slopes_0) {
                NB8 X60QxX60Qh_1133 = arcDec_0_sysvq0asl((&(*slopes_0).r_00));
                if  (X60QxX60Qh_1133) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*slopes_0).d_00);
                  deallocFixed_0_sysvq0asl(slopes_0);}
                ;}
              ;
              returnLabelX60Qh_1134: ;}}
          {
            {
              if  (value_0) {
                NB8 X60QxX60Qh_1136 = arcDec_0_sysvq0asl((&(*value_0).r_00));
                if  (X60QxX60Qh_1136) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*value_0).d_00);
                  deallocFixed_0_sysvq0asl(value_0);}
                ;}
              ;
              returnLabelX60Qh_1137: ;}}
          {
            {
              {
                X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_1140 = X60Qtmptup_1.fld_1;
                {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1142 = destX60Qh_1140.fld_0;
                    {
                      if  (destX60Qh_1142) {
                        NB8 X60QxX60Qh_1143 = arcDec_0_sysvq0asl((&(*destX60Qh_1142).r_00));
                        if  (X60QxX60Qh_1143) {
                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1142).d_00);
                          deallocFixed_0_sysvq0asl(destX60Qh_1142);}
                        ;}
                      ;
                      returnLabelX60Qh_1144: ;}}
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1145 = destX60Qh_1140.fld_1;
                    {
                      if  (destX60Qh_1145) {
                        NB8 X60QxX60Qh_1146 = arcDec_0_sysvq0asl((&(*destX60Qh_1145).r_00));
                        if  (X60QxX60Qh_1146) {
                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1145).d_00);
                          deallocFixed_0_sysvq0asl(destX60Qh_1145);}
                        ;}
                      ;
                      returnLabelX60Qh_1147: ;}}
                  returnLabelX60Qh_1141: ;}}
              returnLabelX60Qh_1139: ;}}
          {
            {
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_166.fld_1);
              returnLabelX60Qh_1149: ;}}
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_165);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
          exc_0_sysvq0asl = X60QexitExc_130;
          return result_17;}
        ;
        seq_0_Iotb7mc_alg6wab0a X60Qx_168 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
          .a = {
            ((NI64)(k_0 * p_0))}}
        );
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_169 = reshape_1_bachjlq201(slopes_0, X60Qx_168);
        if  (X60Qx_169.fld_0) {
          result_17.fld_0 = X60Qx_169.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_169);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_168);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slopes_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(value_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_ans73xenm(X60Qtmptup_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_166);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_165);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
          exc_0_sysvq0asl = X60QexitExc_131;
          return result_17;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = tell_0_opt6oz4ft1((&w_1.fld_1), X60Qx_167.fld_1, X60Qx_169.fld_1);
        if  (X60QcanRaise_0) {
          result_17.fld_0 = X60QcanRaise_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_169);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_168);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slopes_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(value_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_ans73xenm(X60Qtmptup_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_166);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_165);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
          exc_0_sysvq0asl = X60QexitExc_132;
          return result_17;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_169);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_168);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(slopes_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(value_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_ans73xenm(X60Qtmptup_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_166);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_165);}
      if (!(w_1.fld_1.why_0 == IL64(0))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_170 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      k_0, p_0}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fit_0 = reshape_1_bachjlq201(w_1.fld_1.x_0, X60Qx_170);
  if  (fit_0.fld_0) {
    result_17.fld_0 = fit_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(fit_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
    eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
    eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
    exc_0_sysvq0asl = X60QexitExc_133;
    return result_17;}
  ;
  if  ((!(IL64(1) < k_0))) {
    goto XC2QXB4Qce_4;}
  ;
  XC2QXB4Qcz_5: ;
  if  ((!intercept_2)) {
    goto XC2QXB4Qce_4;}
  ;
  XC2QXB4Qct_3: ;
  {
    Index_0_braz3ue8c X60Qx_171 = specialIndex_0_braz3ue8c(IL64(2));
    NI64 X60Qx_172 = before_0_braz3ue8c(d_1);
    HSlice_0_I6e0t4q1_ans73xenm X60Qx_173 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_172);
    Index_0_braz3ue8c X60Qx_174 = toIndex_2_braz3ue8c(X60Qx_173);
    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
      .a = {
        X60Qx_171, X60Qx_174}}
    ;
    openArray_0_Iud7g38_ans73xenm X60Qx_175 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_176 = index_0_braz3ue8c(fit_0.fld_1, X60Qx_175);
    if  (X60Qx_176.fld_0) {
      result_17.fld_0 = X60Qx_176.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_134 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_176);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_174));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_171));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(fit_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
      exc_0_sysvq0asl = X60QexitExc_134;
      return result_17;}
    ;
    Index_0_braz3ue8c X60Qx_177 = specialIndex_0_braz3ue8c(IL64(2));
    Index_0_braz3ue8c X60Qx_178 = startingAt_0_braz3ue8c(d_1);
    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
      .a = {
        X60Qx_177, X60Qx_178}}
    ;
    openArray_0_Iud7g38_ans73xenm X60Qx_179 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_180 = index_0_braz3ue8c(fit_0.fld_1, X60Qx_179);
    if  (X60Qx_180.fld_0) {
      result_17.fld_0 = X60Qx_180.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_135 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_180);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_178));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_177));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_176);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_174));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_171));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(fit_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
      exc_0_sysvq0asl = X60QexitExc_135;
      return result_17;}
    ;
    Index_0_braz3ue8c X60Qx_181 = specialIndex_0_braz3ue8c(IL64(2));
    Index_0_braz3ue8c X60Qx_182 = startingAt_0_braz3ue8c(d_1);
    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
      .a = {
        X60Qx_181, X60Qx_182}}
    ;
    openArray_0_Iud7g38_ans73xenm X60Qx_183 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_2));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_184 = index_0_braz3ue8c(fit_0.fld_1, X60Qx_183);
    if  (X60Qx_184.fld_0) {
      result_17.fld_0 = X60Qx_184.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_136 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_184);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_181));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_180);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_178));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_177));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_176);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_174));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_171));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(fit_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
      exc_0_sysvq0asl = X60QexitExc_136;
      return result_17;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_185 = mean_0_funtz6gny(X60Qx_184.fld_1, NIM_FALSE);
    if  (X60Qx_185.fld_0) {
      result_17.fld_0 = X60Qx_185.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_137 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_184);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_181));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_180);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_178));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_177));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_176);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_174));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_171));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(fit_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
      exc_0_sysvq0asl = X60QexitExc_137;
      return result_17;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_82 = X60Qx_180.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_180.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_83 = X60Qx_185.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_185.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_186 = minusQ_0_opeox9hqg(X60Qtmp_82, X60Qtmp_83);
    if  (X60Qx_186.fld_0) {
      result_17.fld_0 = X60Qx_186.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_138 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_186);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_184);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_181));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_180);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_178));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_177));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_176);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_174));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_171));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(fit_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
      exc_0_sysvq0asl = X60QexitExc_138;
      return result_17;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_84 = X60Qx_176.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_176.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_85 = X60Qx_186.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60Qx_186.fld_1));
    seq_0_I2o7qlg1_ans73xenm X60Qx_187 = atQ_0_I15pl661_ans73xenm((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
      .a = {
        X60Qtmp_84, X60Qtmp_85}}
    );
    openArray_0_Ilo3aqy1_ans73xenm X60Qx_188 = toOpenArray_1_Ih0z3b6_ans73xenm((&X60Qx_187));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = concat_0_funtz6gny(X60Qx_188, IL64(1));
    if  (X60QcanRaise_1.fld_0) {
      result_17.fld_0 = X60QcanRaise_1.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_139 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_1);
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_187);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_186);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_184);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_181));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_180);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_178));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_177));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_176);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_174));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_171));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(fit_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
      exc_0_sysvq0asl = X60QexitExc_139;
      return result_17;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_86 = (&fit_0.fld_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((*X60Qlhs_86));
    (*X60Qlhs_86) = X60QcanRaise_1.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&X60QcanRaise_1.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60QcanRaise_1);
    eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_186);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_184);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_181));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_180);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_178));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_177));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_176);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_174));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_171));}
  XC2QXB4Qce_4: ;
  X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_87 = (&result_17.fld_1);
  Descent_0_opt6oz4ft1 X60Qtmp_88 = w_1.fld_1;
  eQwasmovedQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&w_1.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_89 = fit_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&fit_0.fld_1));
  eQdestroyQ_AtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm((&(*X60Qlhs_87)));
  (*X60Qlhs_87) = (X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
    .fld_0 = X60Qtmp_88, .fld_1 = X60Qtmp_89}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_140 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(fit_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm((&w_1));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_164);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_157);
  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_156));
  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_155));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(Y_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_154);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qx_153);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X_1);
  exc_0_sysvq0asl = X60QexitExc_140;
  return result_17;}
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
static inline openArray_0_I3bzrjr1_ans73xenm toOpenArray_1_I66pqs6_ans73xenm(seq_0_I0tuylb_ans73xenm* s_6){
  openArray_0_I3bzrjr1_ans73xenm result_20;
  RefArg_0_ref3e1grm1* X60Qx_189;
  {
    {
      X60Qx_189 = (*s_6).data_0;
      returnLabelX60Qh_1156: ;}}
  result_20 = (openArray_0_I3bzrjr1_ans73xenm){
    .a_0 = X60Qx_189, .len_0 = (*s_6).len_0}
  ;
  return result_20;}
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
static inline HSlice_0_I6e0t4q1_ans73xenm __ltQ_1_I4td1a9_ans73xenm(NI64 a_15, NI64 b_4){
  HSlice_0_I6e0t4q1_ans73xenm result_30;
  result_30 = (HSlice_0_I6e0t4q1_ans73xenm){
    .a_0 = a_15, .b_0 = ((NI64)(b_4 - IL64(1)))}
  ;
  return result_30;}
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
seq_0_I2o7qlg1_ans73xenm atQ_0_I15pl661_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm a_17){
  seq_0_I2o7qlg1_ans73xenm result_35;
  result_35 = newSeqUninit_0_I0qr8ziX60Qbody_0_ans73xenm(((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_35.data_0 == NIM_NIL))) {
    NI64 i_6 = IL64(0);
    if  (i_6 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_35.data_0[i_6] = a_17.a[((NI)((NI64)(i_6 + ((NI64)((NI64)IL64(0))))))];
        i_6 = ((NI64)(i_6 + IL64(1)));
        if (!(i_6 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    eQdestroyQ_AarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_0_ans73xenm(a_17);}
  ;
  return result_35;}
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_1_Ih0z3b6_ans73xenm(seq_0_I2o7qlg1_ans73xenm* s_10){
  openArray_0_Ilo3aqy1_ans73xenm result_37;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_192;
  {
    {
      X60Qx_192 = (*s_10).data_0;
      returnLabelX60Qh_1163: ;}}
  result_37 = (openArray_0_Ilo3aqy1_ans73xenm){
    .a_0 = X60Qx_192, .len_0 = (*s_10).len_0}
  ;
  return result_37;}
seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18){
  seq_0_Iotb7mc_alg6wab0a result_40;
  result_40 = newSeqUninit_0_I7whkjh1X60Qbody_0_ans73xenm(((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_40.data_0 == NIM_NIL))) {
    NI64 i_7 = IL64(0);
    if  (i_7 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_40.data_0[i_7] = a_18.a[((NI)((NI64)(i_7 + ((NI64)((NI64)IL64(0))))))];
        i_7 = ((NI64)(i_7 + IL64(1)));
        if (!(i_7 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_40;}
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
static inline HSlice_0_Ii5kgy01_ans73xenm ___1_It2rgl21_ans73xenm(NI64 a_20, NI64 b_5){
  HSlice_0_Ii5kgy01_ans73xenm result_46;
  result_46 = (HSlice_0_Ii5kgy01_ans73xenm){
    .a_0 = a_20, .b_0 = b_5}
  ;
  return result_46;}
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
seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21){
  seq_0_Iotb7mc_alg6wab0a result_50;
  result_50 = newSeqUninit_0_I7whkjh1X60Qbody_0_ans73xenm(((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_50.data_0 == NIM_NIL))) {
    NI64 i_8 = IL64(0);
    if  (i_8 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_50.data_0[i_8] = a_21.a[((NI)((NI64)(i_8 + ((NI64)((NI64)IL64(0))))))];
        i_8 = ((NI64)(i_8 + IL64(1)));
        if (!(i_8 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_50;}
static inline NI64 len_6_Iix9xc91_ans73xenm(openArray_0_I3bzrjr1_ans73xenm a_22){
  NI64 result_52;
  result_52 = a_22.len_0;
  return result_52;}
static inline NI64 len_3_Iopntv11_ans73xenm(seq_0_I0tuylb_ans73xenm s_16){
  NI64 result_55;
  result_55 = s_16.len_0;
  return result_55;}
static inline NI64 len_6_Iq00o2l_ans73xenm(openArray_0_Iud7g38_ans73xenm a_23){
  NI64 result_60;
  result_60 = a_23.len_0;
  return result_60;}
static inline NI64 len_6_I9p49p5_ans73xenm(openArray_0_Ilo3aqy1_ans73xenm a_24){
  NI64 result_63;
  result_63 = a_24.len_0;
  return result_63;}
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_ans73xenm(NI64 sizeX60Qb_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I2o7qlg1_ans73xenm result_65;
  if  (sizeX60Qb_2 == IL64(0)) {
    result_65 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_2, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_1173;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_2, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTempX60Qh_1173);
        memSize_0 = X60QconstRefTempX60Qh_1173;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1175;}
        ;
        XC2QXB4QczX60Qh_1174: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_2))) {
          goto XC2QXB4QceX60Qh_1176;}
        ;
        XC2QXB4QctX60Qh_1175: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1176: ;
        returnLabelX60Qh_1177: ;}}
    void* X60Qx_194 = alloc_1_sysvq0asl(memSize_0);
    result_65 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_2, .data_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)X60Qx_194)}
    ;
    if  ((!(result_65.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_195 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_65.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_65;}
static inline NI64 len_3_Imm3s7b_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_18){
  NI64 result_67;
  result_67 = s_18.len_0;
  return result_67;}
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** rawData_0_Ih4h3ac1_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_19){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** result_69;
  result_69 = s_19.data_0;
  return result_69;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_ans73xenm(NI64 sizeX60Qb_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_70;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_70 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_1193;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_4, sizeof(NI64), &X60QconstRefTempX60Qh_1193);
        memSize_1 = X60QconstRefTempX60Qh_1193;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1195;}
        ;
        XC2QXB4QczX60Qh_1194: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_4))) {
          goto XC2QXB4QceX60Qh_1196;}
        ;
        XC2QXB4QctX60Qh_1195: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1196: ;
        returnLabelX60Qh_1197: ;}}
    void* X60Qx_196 = alloc_1_sysvq0asl(memSize_1);
    result_70 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = ((NI64*)X60Qx_196)}
    ;
    if  ((!(result_70.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_197 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_70.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_70;}
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25){
  NI64 result_72;
  result_72 = a_25.len_0;
  return result_72;}
static inline NI64* rawData_0_I9jwclu_ans73xenm(seq_0_Iotb7mc_alg6wab0a s_21){
  NI64* result_77;
  result_77 = s_21.data_0;
  return result_77;}
static inline NI64 memSizeInBytes_0_Ivxxnml1_ans73xenm(NI64 size_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_78;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_6, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTemp_0);
  result_78 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_6))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_78 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_78;}
void eQdestroy_1_Iqer3mv1_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_34){
  if  ((!(s_34.data_0 == NIM_NIL))) {
    {
      NI64 i_9 = IL64(0);
      if  (i_9 < s_34.len_0) {
        while  (NIM_TRUE) {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1211 = s_34.data_0[i_9];
              {
                if  (destX60Qh_1211) {
                  NB8 X60QxX60Qh_1212 = arcDec_0_sysvq0asl((&(*destX60Qh_1211).r_00));
                  if  (X60QxX60Qh_1212) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1211).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_1211);}
                  ;}
                ;
                returnLabelX60Qh_1213: ;}}
            i_9 = ((NI64)(i_9 + IL64(1)));}
          if (!(i_9 < s_34.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_0;
      {
        {
          fenced_0 = NIM_FALSE;
          returnLabelX60Qh_1215: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_34.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_0);}}
  ;}
static inline void eQwasMoved_1_I1eslkg_ans73xenm(seq_0_I2o7qlg1_ans73xenm* s_35){
  (*s_35).len_0 = IL64(0);
  (*s_35).data_0 = NIM_NIL;}
seq_0_I2o7qlg1_ans73xenm eQdup_1_Imeqq6_ans73xenm(seq_0_I2o7qlg1_ans73xenm a_30){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I2o7qlg1_ans73xenm result_80;
  NI64 X60Qx_198;
  {
    {
      X60Qx_198 = a_30.len_0;
      returnLabelX60Qh_1218: ;}}
  {
    {
      if  (X60Qx_198 == IL64(0)) {
        result_80 = (seq_0_I2o7qlg1_ans73xenm){
          .len_0 = X60Qx_198, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_1221;
        {
          {
            NI64 X60QconstRefTempX60Qh_1227;
            LENGC_OVF_ = __builtin_mul_overflow(X60Qx_198, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTempX60Qh_1227);
            memSizeX60Qh_1221 = X60QconstRefTempX60Qh_1227;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_1229;}
            ;
            XC2QXB4QczX60Qh_1228: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < X60Qx_198))) {
              goto XC2QXB4QceX60Qh_1230;}
            ;
            XC2QXB4QctX60Qh_1229: ;
            {
              memSizeX60Qh_1221 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_1230: ;
            returnLabelX60Qh_1231: ;}}
        void* X60QxX60Qh_1222 = alloc_1_sysvq0asl(memSizeX60Qh_1221);
        result_80 = (seq_0_I2o7qlg1_ans73xenm){
          .len_0 = X60Qx_198, .data_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)X60QxX60Qh_1222)}
        ;
        if  ((!(result_80.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_1223 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_80.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_1221);}
        ;}
      ;
      returnLabelX60Qh_1224: ;}}
  NI64 i_10 = IL64(0);
  if  (i_10 < result_80.len_0) {
    while  (NIM_TRUE) {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_27;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_1232 = a_30.data_0[i_10];
        {
          if  (srcX60Qh_1232) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_1232).r_00));}
          ;
          X60Qxc_27 = srcX60Qh_1232;
          returnLabelX60Qh_1234: ;}}
      result_80.data_0[i_10] = X60Qxc_27;
      i_10 = ((NI64)(i_10 + IL64(1)));
      if (!(i_10 < result_80.len_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_80;}
void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40){
  if  ((!(s_40.data_0 == NIM_NIL))) {
    {
      NI64 i_15 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_4;
      {
        {
          fenced_4 = NIM_FALSE;
          returnLabelX60Qh_1258: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_40.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_4);}}
  ;}
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
seq_0_Izimvvd1_ans73xenm eQdup_1_Imfj8kj_ans73xenm(seq_0_Izimvvd1_ans73xenm a_32){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_82;
  NI64 X60Qx_200;
  {
    {
      X60Qx_200 = a_32.len_0;
      returnLabelX60Qh_1261: ;}}
  {
    {
      if  (X60Qx_200 == IL64(0)) {
        result_82 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = X60Qx_200, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_1264;
        {
          {
            NI64 X60QconstRefTempX60Qh_1270;
            LENGC_OVF_ = __builtin_mul_overflow(X60Qx_200, sizeof(NF64), &X60QconstRefTempX60Qh_1270);
            memSizeX60Qh_1264 = X60QconstRefTempX60Qh_1270;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_1272;}
            ;
            XC2QXB4QczX60Qh_1271: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < X60Qx_200))) {
              goto XC2QXB4QceX60Qh_1273;}
            ;
            XC2QXB4QctX60Qh_1272: ;
            {
              memSizeX60Qh_1264 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_1273: ;
            returnLabelX60Qh_1274: ;}}
        void* X60QxX60Qh_1265 = alloc_1_sysvq0asl(memSizeX60Qh_1264);
        result_82 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = X60Qx_200, .data_0 = ((NF64*)X60QxX60Qh_1265)}
        ;
        if  ((!(result_82.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_1266 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_82.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_1264);}
        ;}
      ;
      returnLabelX60Qh_1267: ;}}
  NI64 i_16 = IL64(0);
  if  (i_16 < result_82.len_0) {
    while  (NIM_TRUE) {
      result_82.data_0[i_16] = a_32.data_0[i_16];
      i_16 = ((NI64)(i_16 + IL64(1)));
      if (!(i_16 < result_82.len_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_82;}
void eQdestroy_1_Iyihpmo1_ans73xenm(seq_0_I0tuylb_ans73xenm s_44){
  if  ((!(s_44.data_0 == NIM_NIL))) {
    {
      NI64 i_18 = IL64(0);
      if  (i_18 < s_44.len_0) {
        while  (NIM_TRUE) {
          {
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&s_44.data_0[i_18]));
            i_18 = ((NI64)(i_18 + IL64(1)));}
          if (!(i_18 < s_44.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_6;
      {
        {
          fenced_6 = NIM_FALSE;
          returnLabelX60Qh_1278: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_44.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_6);}}
  ;}
static inline void eQwasMoved_1_I3w89lf_ans73xenm(seq_0_I0tuylb_ans73xenm* s_45){
  (*s_45).len_0 = IL64(0);
  (*s_45).data_0 = NIM_NIL;}
seq_0_I0tuylb_ans73xenm eQdup_1_Iagbclt_ans73xenm(seq_0_I0tuylb_ans73xenm a_33){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I0tuylb_ans73xenm result_84;
  NI64 X60Qx_201;
  {
    {
      X60Qx_201 = a_33.len_0;
      returnLabelX60Qh_1281: ;}}
  {
    {
      if  (X60Qx_201 == IL64(0)) {
        result_84 = (seq_0_I0tuylb_ans73xenm){
          .len_0 = X60Qx_201, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_1284;
        {
          {
            NI64 X60QconstRefTempX60Qh_1290;
            LENGC_OVF_ = __builtin_mul_overflow(X60Qx_201, sizeof(RefArg_0_ref3e1grm1), &X60QconstRefTempX60Qh_1290);
            memSizeX60Qh_1284 = X60QconstRefTempX60Qh_1290;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_1292;}
            ;
            XC2QXB4QczX60Qh_1291: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < X60Qx_201))) {
              goto XC2QXB4QceX60Qh_1293;}
            ;
            XC2QXB4QctX60Qh_1292: ;
            {
              memSizeX60Qh_1284 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_1293: ;
            returnLabelX60Qh_1294: ;}}
        void* X60QxX60Qh_1285 = alloc_1_sysvq0asl(memSizeX60Qh_1284);
        result_84 = (seq_0_I0tuylb_ans73xenm){
          .len_0 = X60Qx_201, .data_0 = ((RefArg_0_ref3e1grm1*)X60QxX60Qh_1285)}
        ;
        if  ((!(result_84.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_1286 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_84.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_1284);}
        ;}
      ;
      returnLabelX60Qh_1287: ;}}
  NI64 i_19 = IL64(0);
  if  (i_19 < result_84.len_0) {
    while  (NIM_TRUE) {
      RefArg_0_ref3e1grm1 X60Qxc_28 = eQdupQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&a_33.data_0[i_19]));
      result_84.data_0[i_19] = X60Qxc_28;
      i_19 = ((NI64)(i_19 + IL64(1)));
      if (!(i_19 < result_84.len_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_84;}
static inline NB8 seqFenceEnter_0_Ilzwzrs1_ans73xenm(void){
  NB8 result_85;
  result_85 = NIM_FALSE;
  return result_85;}
static inline NB8 seqFenceEnter_0_Itfcbe51_ans73xenm(void){
  NB8 result_87;
  result_87 = NIM_FALSE;
  return result_87;}
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
static inline NB8 seqFenceEnter_0_I5lekq31_ans73xenm(void){
  NB8 result_92;
  result_92 = NIM_FALSE;
  return result_92;}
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
static inline NI64 capInBytes_0_Ip5tpl61_ans73xenm(seq_0_Izimvvd1_ans73xenm s_54){
  NI64 result_97;
  NI64 X60Qx_226;
  if  ((!(s_54.data_0 == NIM_NIL))) {
    {
      NI64 X60Qx_227 = allocatedSize_0_sysvq0asl(((void*)((void*)s_54.data_0)));
      X60Qx_226 = X60Qx_227;}}
  else {
    {
      X60Qx_226 = IL64(0);}}
  ;
  result_97 = X60Qx_226;
  return result_97;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1337 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_1337) = NIM_NIL;
      returnLabelX60Qh_1338: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1339 = dest_0.fld_1;
    {
      if  (destX60Qh_1339) {
        NB8 X60QxX60Qh_1340 = arcDec_0_sysvq0asl((&(*destX60Qh_1339).r_00));
        if  (X60QxX60Qh_1340) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1339).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1339);}
        ;}
      ;
      returnLabelX60Qh_1341: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_1342 = (&(*dest_0).fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1344 = (&(*destX60Qh_1342).fld_0);
        {
          (*destX60Qh_1344) = NIM_NIL;
          returnLabelX60Qh_1345: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1346 = (&(*destX60Qh_1342).fld_1);
        {
          (*destX60Qh_1346) = NIM_NIL;
          returnLabelX60Qh_1347: ;}}
      returnLabelX60Qh_1343: ;}}}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_ans73xenm(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1348 = dest_0.fld_0;
    {
      if  (destX60Qh_1348) {
        NB8 X60QxX60Qh_1349 = arcDec_0_sysvq0asl((&(*destX60Qh_1348).r_00));
        if  (X60QxX60Qh_1349) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1348).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1348);}
        ;}
      ;
      returnLabelX60Qh_1350: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1351 = dest_0.fld_1;
    {
      if  (destX60Qh_1351) {
        NB8 X60QxX60Qh_1352 = arcDec_0_sysvq0asl((&(*destX60Qh_1351).r_00));
        if  (X60QxX60Qh_1352) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1351).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1351);}
        ;}
      ;
      returnLabelX60Qh_1353: ;}}}
void eQdestroyQ_AtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IAtupleAfS64ZArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1358 = dest_0.fld_1;
    {
      if  (destX60Qh_1358) {
        NB8 X60QxX60Qh_1359 = arcDec_0_sysvq0asl((&(*destX60Qh_1358).r_00));
        if  (X60QxX60Qh_1359) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1358).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1358);}
        ;}
      ;
      returnLabelX60Qh_1360: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0){
  eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_ans73xenm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_1365 = dest_0.fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1367 = destX60Qh_1365.fld_0;
        {
          if  (destX60Qh_1367) {
            NB8 X60QxX60Qh_1368 = arcDec_0_sysvq0asl((&(*destX60Qh_1367).r_00));
            if  (X60QxX60Qh_1368) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1367).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1367);}
            ;}
          ;
          returnLabelX60Qh_1369: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1370 = destX60Qh_1365.fld_1;
        {
          if  (destX60Qh_1370) {
            NB8 X60QxX60Qh_1371 = arcDec_0_sysvq0asl((&(*destX60Qh_1370).r_00));
            if  (X60QxX60Qh_1371) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1370).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1370);}
            ;}
          ;
          returnLabelX60Qh_1372: ;}}
      returnLabelX60Qh_1366: ;}}}
void eQdestroyQ_AtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ans73xenm(X60Qt_0_IAtupleSX44escentX2e0X2eopt6oz4ft1ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*dest_0).fld_0));
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1373 = (*dest_0).fld_1;
    {
      if  (destX60Qh_1373) {
        NB8 X60QxX60Qh_1374 = arcDec_0_sysvq0asl((&(*destX60Qh_1373).r_00));
        if  (X60QxX60Qh_1374) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1373).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1373);}
        ;}
      ;
      returnLabelX60Qh_1375: ;}}}
void eQdestroyQ_AarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_0_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm dest_0){
  NI idx_0 = IL64(0);
  if  (idx_0 < IL64(2)) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1376 = dest_0.a[idx_0];
        {
          if  (destX60Qh_1376) {
            NB8 X60QxX60Qh_1377 = arcDec_0_sysvq0asl((&(*destX60Qh_1376).r_00));
            if  (X60QxX60Qh_1377) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1376).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1376);}
            ;}
          ;
          returnLabelX60Qh_1378: ;}}
      idx_0 = ((NI)(idx_0 + IL64(1)));
      if (!(idx_0 < IL64(2))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
