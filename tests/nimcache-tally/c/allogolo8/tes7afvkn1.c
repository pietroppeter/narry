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
typedef struct seq_0_Izimvvd1_ans73xenm seq_0_Izimvvd1_ans73xenm;
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct seq_0_Iylyr1x_funtz6gny{
  NI64 len_0;
  seq_0_Izimvvd1_ans73xenm* data_0;}
seq_0_Iylyr1x_funtz6gny;
typedef struct openArray_0_I3jo71a1_priyr5l701{
  seq_0_Izimvvd1_ans73xenm* a_0;
  NI64 len_0;}
openArray_0_I3jo71a1_priyr5l701;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1{
  ErrorCode_0_sysvq0asl fld_0;
  FittedLogisticRegression_0_logcha8zn1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct X60Qt_0_IAarrayAfS64ZS1_ask8eew22{
  NF64 a[IL64(1)];}
X60Qt_0_IAarrayAfS64ZS1_ask8eew22;
typedef struct X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S6_tes7afvkn1{
  seq_0_Izimvvd1_ans73xenm a[IL64(6)];}
X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S6_tes7afvkn1;
typedef struct X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1{
  NI64 a[IL64(6)];}
X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1;
typedef struct X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb{
  seq_0_Izimvvd1_ans73xenm a[IL64(2)];}
X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb;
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
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(2)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm;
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
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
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
seq_0_Iylyr1x_funtz6gny atQ_0_Ijyxded_tes7afvkn1(X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S6_tes7afvkn1 a_11);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ivxs1if_tes7afvkn1(openArray_0_I3jo71a1_priyr5l701 x_10, Backend_0_dis5o5k5u1 backend_5);
seq_0_Iotb7mc_alg6wab0a atQ_0_I898dpt1_tes7afvkn1(X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1 a_13);
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tes7afvkn1(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_17, NI64 idxX60Qb_1);
DType_0_dtyez3dct1 heldByLists_4_I92xpa2_tes7afvkn1(void);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tes7afvkn1(NI64 sizeX60Qb_7);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_121, NB8 keepdims_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm number_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3);
extern LongString_0_sysvq0asl const strlit_0_I8109438712584922037_ans73xenm;
extern LogisticRegression_0_logcha8zn1 logisticRegression_0_logcha8zn1(NF64 alpha_0, NB8 fitIntercept_0, NF64 tol_0, NI64 maxIter_0);
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
extern string_0_sysvq0asl const logisticRegressionCases_0_log39fpzo1;
static inline NI64 len_3_Iiitoqm1_con0ljxz8(seq_0_Ikibori_con0ljxz8 s_89);
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm given_0_ans73xenm(RefCase_0_ref3e1grm1* c_0, string_0_sysvq0asl name_0, Backend_0_dis5o5k5u1 backend_1);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm wanted_0_ans73xenm(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_1, Backend_0_dis5o5k5u1 backend_3);
extern LongString_0_sysvq0asl const strlit_0_I2426676091060453746_tes6ki73k1;
extern LongString_0_sysvq0asl const strlit_0_I2803769751245238544_tes6ki73k1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 fit_0_logcha8zn1(LogisticRegression_0_logcha8zn1* s_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0);
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern NB8 converged_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_0);
extern string_0_sysvq0asl answerText_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_6, string_0_sysvq0asl name_6);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern string_0_sysvq0asl X60Qdollar_0_ISX57hyX2e0X2eopt6oz4ft1_opt6oz4ft1(Why_0_opt6oz4ft1 e_0);
extern LongString_0_sysvq0asl const strlit_0_I9502416728291509465_tes6ki73k1;
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern LongString_0_sysvq0asl const strlit_0_I15570970843218753099_tes6ki73k1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_46, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_46);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_130, NB8 keepdims_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 toBool_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_90);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predict_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_5);
extern LongString_0_sysvq0asl const strlit_0_I3321167643848816501_tes6ki73k1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predictProba_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_6);
extern LongString_0_sysvq0asl const strlit_0_I6742021470827554472_tes6ki73k1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predictLogProba_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm exp_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm score_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_1);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Ijmawcr1_ask8eew22(X60Qt_0_IAarrayAfS64ZS1_ask8eew22 a_12);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
static inline openArray_0_I3jo71a1_priyr5l701 toOpenArray_1_Imvtbm91_priyr5l701(seq_0_Iylyr1x_funtz6gny* s_31);
extern void eQdestroy_1_I6atjoi1_funtz6gny(seq_0_Iylyr1x_funtz6gny s_141);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ib5h0g11_ask8eew22(openArray_0_Ij9i6zj_alg6wab0a x_11, Backend_0_dis5o5k5u1 backend_4);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_48, NI64 x2_48);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_17, NI64 x2_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_3_opeox9hqg(NF64 x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
extern seq_0_Iylyr1x_funtz6gny atQ_0_Itc463g_tes0spfyb(X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb a_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm decisionFunction_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isfinite_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_38);
extern Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
extern Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expandDims_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_96, NI64 axis_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_23, NF64 x2_23);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I83u3f8_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm concat_0_funtz6gny(openArray_0_Ilo3aqy1_ans73xenm arrays_1, NI64 axis_36);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arrayOfLists_0_Igw515w_tes0spfyb(openArray_0_I3jo71a1_priyr5l701 x_26, DType_0_dtyez3dct1 dtype_13, Backend_0_dis5o5k5u1 backend_20);
extern DType_0_dtyez3dct1 heldByLists_0_funtz6gny(void);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern void eQdestroyQ_SX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* dest_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern N_NOINLINE void X60Qini_0_jud0a8e9p1(void);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I17166085074374028585_tes7afvkn1 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " from scikit-learn"}
;
LongString_0_sysvq0asl const strlit_0_I6616152639747121658_tes7afvkn1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "stopped because "}
;
LongString_0_sysvq0asl const strlit_0_I7207761961176698128_tes7afvkn1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " from the lowest point"}
;
LongString_0_sysvq0asl const strlit_0_I2094644050051105134_tes7afvkn1 = {
  .fullLen_0 = IL64(53), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "with a small tolerance, it is not at the lowest point"}
;
LongString_0_sysvq0asl const strlit_0_I1714273746738588587_tes7afvkn1 = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the probabilities"}
;
NB8 X60QiniGuard_0_tes7afvkn1;
void check_0_tes7afvkn1(NB8 condition_0, string_0_sysvq0asl label_0, string_0_sysvq0asl what_0){
  if  ((!condition_0)) {
    {
      NI64 X60Qx_0 = len_4_sysvq0asl(label_0);
      NI64 X60Qx_1 = len_4_sysvq0asl(what_0);
      string_0_sysvq0asl X60Qdc_1 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_0 + X60Qx_1)) + IL64(8))));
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
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm distance_0_tes7afvkn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_0;
  result_0.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_2 = shape_0_bachjlq201(a_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_3 = shape_0_bachjlq201(b_0);
  NB8 X60Qx_4 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_2, X60Qx_3);
  if  ((!X60Qx_4)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(a_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(b_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_5 = minusQ_0_opeox9hqg(X60Qxc_0, X60Qxc_1);
  if  (X60Qx_5.fld_0) {
    result_0.fld_0 = X60Qx_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_6 = abs_0_funtz6gny(X60Qx_5.fld_1);
  if  (X60Qx_6.fld_0) {
    result_0.fld_0 = X60Qx_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_7 = max_0_funtz6gny(X60Qx_6.fld_1, NIM_FALSE);
  if  (X60Qx_7.fld_0) {
    result_0.fld_0 = X60Qx_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60QcanRaise_0 = number_0_ans73xenm(X60Qx_7.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_0;}
  ;
  result_0.fld_1 = X60QcanRaise_0.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_7);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_6);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_5);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_2);
  exc_0_sysvq0asl = X60QexitExc_4;
  return result_0;}
LogisticRegression_0_logcha8zn1 regressionOf_0_tes7afvkn1(RefCase_0_ref3e1grm1* c_0, NF64 tol_0, NI64 maxIter_0){
  LogisticRegression_0_logcha8zn1 result_1;
  RefArg_0_ref3e1grm1 X60Qx_8 = arg_0_ref3e1grm1((&(*c_0)), (string_0_sysvq0asl){
    .bytes_0 = 107101190643973ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_9 = arg_0_ref3e1grm1((&(*c_0)), (string_0_sysvq0asl){
    .bytes_0 = 7305808800595732990ull, .more_0 = (&strlit_0_I8109438712584922037_ans73xenm)}
  );
  result_1 = logisticRegression_0_logcha8zn1(X60Qx_8.floatValue_0, X60Qx_9.boolValue_0, tol_0, maxIter_0);
  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_9));
  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_8));
  return result_1;}
ErrorCode_0_sysvq0asl testFits_0_tes7afvkn1(Backend_0_dis5o5k5u1 backend_0){
  RefFile_0_ref3e1grm1 file_0 = parseReference_0_ref3e1grm1(logisticRegressionCases_0_log39fpzo1);
  NI64 X60Qx_10 = len_3_Iiitoqm1_con0ljxz8(file_0.cases_0);
  if  ((!(X60Qx_10 == IL64(9)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NI64 arrived_0 = IL64(0);
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_11 = toOpenArray_1_I95j6tz_con0ljxz8((&file_0.cases_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_11);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_2 = getQ_11_Iq4ir5q1X60Qbody_0_tes7afvkn1(X60Qx_11, X60Qii_0);
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_4 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 22529ull, .more_0 = NIM_NIL}
            , backend_0);
            if  (X60Qii_4.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_5;
              return X60Qii_4.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_5 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 30977ull, .more_0 = NIM_NIL}
            , backend_0);
            if  (X60Qii_5.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_6;
              return X60Qii_5.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_6 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 2003136003ull, .more_0 = NIM_NIL}
            , backend_0);
            if  (X60Qii_6.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_7;
              return X60Qii_6.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_7 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 4860636777472290046ull, .more_0 = (&strlit_0_I2426676091060453746_tes6ki73k1)}
            , backend_0);
            if  (X60Qii_7.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_8;
              return X60Qii_7.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_8 = abs_0_funtz6gny(X60Qii_7.fld_1);
            if  (X60Qii_8.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_9;
              return X60Qii_8.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_9 = max_0_funtz6gny(X60Qii_8.fld_1, NIM_FALSE);
            if  (X60Qii_9.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_10;
              return X60Qii_9.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_10 = number_0_ans73xenm(X60Qii_9.fld_1);
            if  (X60Qii_10.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_11;
              return X60Qii_10.fld_0;}
            ;
            RefArg_0_ref3e1grm1 X60Qii_11 = arg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 1819243523ull, .more_0 = NIM_NIL}
            );
            RefArg_0_ref3e1grm1 X60Qii_12 = arg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 8099007406746463742ull, .more_0 = (&strlit_0_I2803769751245238544_tes6ki73k1)}
            );
            LogisticRegression_0_logcha8zn1 X60Qii_13 = regressionOf_0_tes7afvkn1((&(*X60Qii_2)), X60Qii_11.floatValue_0, X60Qii_12.intValue_0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qii_14 = fit_0_logcha8zn1((&X60Qii_13), X60Qii_4.fld_1, X60Qii_5.fld_1);
            if  (X60Qii_14.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_12;
              return X60Qii_14.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_15 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 439788462852ull, .more_0 = NIM_NIL}
            , backend_0);
            if  (X60Qii_15.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_13;
              return X60Qii_15.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_16 = distance_0_tes7afvkn1(X60Qii_14.fld_1.coef_0, X60Qii_15.fld_1);
            if  (X60Qii_16.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_14;
              return X60Qii_16.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_17 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 7305808800595732990ull, .more_0 = (&strlit_0_I8109438712584922037_ans73xenm)}
            , backend_0);
            if  (X60Qii_17.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_15;
              return X60Qii_17.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_18 = distance_0_tes7afvkn1(X60Qii_14.fld_1.intercept_0, X60Qii_17.fld_1);
            if  (X60Qii_18.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_16;
              return X60Qii_18.fld_0;}
            ;
            NF64 X60Qii_19 = max_5_sysvq0asl(X60Qii_16.fld_1, X60Qii_18.fld_1);
            RefArray_0_ref3e1grm1 X60Qii_20 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 126926575661829ull, .more_0 = NIM_NIL}
            );
            NI64* X60Qii_21 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_20.i_0), IL64(0));
            string_0_sysvq0asl X60Qii_22 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_14.fld_1.nIter_0);
            string_0_sysvq0asl X60Qii_23 = ampQ_3_sysvq0asl(X60Qii_22, (string_0_sysvq0asl){
              .bytes_0 = 32493203369435142ull, .more_0 = NIM_NIL}
            );
            check_0_tes7afvkn1((X60Qii_14.fld_1.nIter_0 == (*X60Qii_21)), (*X60Qii_2).label_0, X60Qii_23);
            string_0_sysvq0asl X60Qii_24 = dollarQ_8_sysvq0asl(X60Qii_19);
            string_0_sysvq0asl X60Qii_25 = ampQ_3_sysvq0asl(X60Qii_24, (string_0_sysvq0asl){
              .bytes_0 = 8295750839044546814ull, .more_0 = (&strlit_0_I17166085074374028585_tes7afvkn1)}
            );
            check_0_tes7afvkn1((X60Qii_19 <= ((NF64)(0.000001 * X60Qii_10.fld_1))), (*X60Qii_2).label_0, X60Qii_25);
            NB8 X60Qii_26 = converged_0_logcha8zn1((&X60Qii_14.fld_1));
            string_0_sysvq0asl X60Qii_27 = answerText_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 482906239748ull, .more_0 = NIM_NIL}
            );
            NB8 X60Qii_28 = eqQ_21_sysvq0asl(X60Qii_27, (string_0_sysvq0asl){
              .bytes_0 = 126926575661829ull, .more_0 = NIM_NIL}
            );
            string_0_sysvq0asl X60Qtmp_0 = X60Qdollar_0_ISX57hyX2e0X2eopt6oz4ft1_opt6oz4ft1(X60Qii_14.fld_1.why_0);
            string_0_sysvq0asl X60Qii_29 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 7234312004649120766ull, .more_0 = (&strlit_0_I6616152639747121658_tes7afvkn1)}
            , X60Qtmp_0);
            check_0_tes7afvkn1((X60Qii_26 == (!X60Qii_28)), (*X60Qii_2).label_0, X60Qii_29);
            NB8 X60Qii_30 = converged_0_logcha8zn1((&X60Qii_14.fld_1));
            if  (X60Qii_30) {
              {
                arrived_0 = ((NI64)(arrived_0 + IL64(1)));}}
            ;
            RefArray_0_ref3e1grm1 X60Qii_31 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 7299320629640852478ull, .more_0 = (&strlit_0_I9502416728291509465_tes6ki73k1)}
            );
            NF64* X60Qii_32 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_31.f_0), IL64(0));
            NF64 X60Qii_33 = (*X60Qii_32);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_34 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 4860636777472290046ull, .more_0 = (&strlit_0_I2426676091060453746_tes6ki73k1)}
            , backend_0);
            if  (X60Qii_34.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_17;
              return X60Qii_34.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_35 = distance_0_tes7afvkn1(X60Qii_14.fld_1.coef_0, X60Qii_34.fld_1);
            if  (X60Qii_35.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_18;
              return X60Qii_35.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_36 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 5292982341699857662ull, .more_0 = (&strlit_0_I15570970843218753099_tes6ki73k1)}
            , backend_0);
            if  (X60Qii_36.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_19;
              return X60Qii_36.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_37 = distance_0_tes7afvkn1(X60Qii_14.fld_1.intercept_0, X60Qii_36.fld_1);
            if  (X60Qii_37.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_20;
              return X60Qii_37.fld_0;}
            ;
            NF64 X60Qii_38 = max_5_sysvq0asl(X60Qii_35.fld_1, X60Qii_37.fld_1);
            NB8 X60Qii_39 = converged_0_logcha8zn1((&X60Qii_14.fld_1));
            if  (X60Qii_39) {
              {
                RefArray_0_ref3e1grm1 X60Qii_40 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                  .bytes_0 = 114776045089285ull, .more_0 = NIM_NIL}
                );
                NF64* X60Qii_41 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_40.f_0), IL64(0));
                string_0_sysvq0asl X60Qii_42 = dollarQ_8_sysvq0asl(X60Qii_38);
                string_0_sysvq0asl X60Qii_43 = ampQ_3_sysvq0asl(X60Qii_42, (string_0_sysvq0asl){
                  .bytes_0 = 8367808433082474750ull, .more_0 = (&strlit_0_I7207761961176698128_tes7afvkn1)}
                );
                check_0_tes7afvkn1((X60Qii_38 <= ((NF64)(((NF64)(2.0 * X60Qii_33)) * (*X60Qii_41)))), (*X60Qii_2).label_0, X60Qii_43);
                nimStrDestroy(X60Qii_43);
                nimStrDestroy(X60Qii_42);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_40));}}
            ;
            LogisticRegression_0_logcha8zn1 X60Qii_44 = regressionOf_0_tes7afvkn1((&(*X60Qii_2)), 1e-8, IL64(1000));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qii_45 = fit_0_logcha8zn1((&X60Qii_44), X60Qii_4.fld_1, X60Qii_5.fld_1);
            if  (X60Qii_45.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_21;
              return X60Qii_45.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_46 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 4860636777472290046ull, .more_0 = (&strlit_0_I2426676091060453746_tes6ki73k1)}
            , backend_0);
            if  (X60Qii_46.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_22;
              return X60Qii_46.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_47 = distance_0_tes7afvkn1(X60Qii_45.fld_1.coef_0, X60Qii_46.fld_1);
            if  (X60Qii_47.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_23;
              return X60Qii_47.fld_0;}
            ;
            check_0_tes7afvkn1((X60Qii_47.fld_1 <= ((NF64)(0.000001 * X60Qii_10.fld_1))), (*X60Qii_2).label_0, (string_0_sysvq0asl){
              .bytes_0 = 2333181714956384254ull, .more_0 = (&strlit_0_I2094644050051105134_tes7afvkn1)}
            );
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_48 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                .bytes_0 = 8315179226402415367ull, .more_0 = NIM_NIL}
              , backend_0);
              if  (X60Qii_48.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_48);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
                nimStrDestroy(X60Qii_29);
                nimStrDestroy(X60Qtmp_0);
                nimStrDestroy(X60Qii_27);
                nimStrDestroy(X60Qii_25);
                nimStrDestroy(X60Qii_24);
                nimStrDestroy(X60Qii_23);
                nimStrDestroy(X60Qii_22);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_24;
                return X60Qii_48.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_49 = eqQ_0_opeox9hqg(X60Qii_14.fld_1.classes_0, X60Qii_48.fld_1);
              if  (X60Qii_49.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_49);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_48);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
                nimStrDestroy(X60Qii_29);
                nimStrDestroy(X60Qtmp_0);
                nimStrDestroy(X60Qii_27);
                nimStrDestroy(X60Qii_25);
                nimStrDestroy(X60Qii_24);
                nimStrDestroy(X60Qii_23);
                nimStrDestroy(X60Qii_22);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_25;
                return X60Qii_49.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_50 = all_0_funtz6gny(X60Qii_49.fld_1, NIM_FALSE);
              if  (X60Qii_50.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_50);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_49);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_48);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
                nimStrDestroy(X60Qii_29);
                nimStrDestroy(X60Qtmp_0);
                nimStrDestroy(X60Qii_27);
                nimStrDestroy(X60Qii_25);
                nimStrDestroy(X60Qii_24);
                nimStrDestroy(X60Qii_23);
                nimStrDestroy(X60Qii_22);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_26;
                return X60Qii_50.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qii_51 = toBool_0_funtz6gny(X60Qii_50.fld_1);
              if  (X60Qii_51.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_50);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_49);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_48);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
                nimStrDestroy(X60Qii_29);
                nimStrDestroy(X60Qtmp_0);
                nimStrDestroy(X60Qii_27);
                nimStrDestroy(X60Qii_25);
                nimStrDestroy(X60Qii_24);
                nimStrDestroy(X60Qii_23);
                nimStrDestroy(X60Qii_22);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                exc_0_sysvq0asl = X60QexitExc_27;
                return X60Qii_51.fld_0;}
              ;
              if  ((!X60Qii_51.fld_1)) {
                {
                  goto X60Qii_54;}}
              ;
              {
                DType_0_dtyez3dct1 X60Qii_52 = dtype_0_bachjlq201(X60Qii_14.fld_1.classes_0);
                DType_0_dtyez3dct1 X60Qii_53 = dtype_0_bachjlq201(X60Qii_5.fld_1);
                if  (X60Qii_52 == X60Qii_53) {
                  {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_50);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_49);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_48);
                    exc_0_sysvq0asl = X60QexitExc_28;
                    goto X60Qii_55;}}
                ;}
              X60Qii_54: ;
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_50);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_49);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_48);}
            X60Qii_55: ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_56 = predict_0_logcha8zn1((&X60Qii_14.fld_1), X60Qii_6.fld_1);
            if  (X60Qii_56.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_29;
              return X60Qii_56.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_57 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 8386662811013640446ull, .more_0 = (&strlit_0_I3321167643848816501_tes6ki73k1)}
            , backend_0);
            if  (X60Qii_57.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_30;
              return X60Qii_57.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_58 = eqQ_0_opeox9hqg(X60Qii_56.fld_1, X60Qii_57.fld_1);
            if  (X60Qii_58.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_31;
              return X60Qii_58.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_59 = all_0_funtz6gny(X60Qii_58.fld_1, NIM_FALSE);
            if  (X60Qii_59.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_32;
              return X60Qii_59.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qii_60 = toBool_0_funtz6gny(X60Qii_59.fld_1);
            if  (X60Qii_60.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_33;
              return X60Qii_60.fld_0;}
            ;
            if  ((!X60Qii_60.fld_1)) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_61 = predictProba_0_logcha8zn1((&X60Qii_14.fld_1), X60Qii_6.fld_1);
            if  (X60Qii_61.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_34;
              return X60Qii_61.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_62 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 7593738997104537854ull, .more_0 = (&strlit_0_I6742021470827554472_tes6ki73k1)}
            , backend_0);
            if  (X60Qii_62.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_35;
              return X60Qii_62.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_63 = distance_0_tes7afvkn1(X60Qii_61.fld_1, X60Qii_62.fld_1);
            if  (X60Qii_63.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_36;
              return X60Qii_63.fld_0;}
            ;
            check_0_tes7afvkn1((X60Qii_63.fld_1 <= 0.000001), (*X60Qii_2).label_0, (string_0_sysvq0asl){
              .bytes_0 = 8030604369997624574ull, .more_0 = (&strlit_0_I1714273746738588587_tes7afvkn1)}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_64 = predictLogProba_0_logcha8zn1((&X60Qii_14.fld_1), X60Qii_6.fld_1);
            if  (X60Qii_64.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_64);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_37;
              return X60Qii_64.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_65 = exp_0_funtz6gny(X60Qii_64.fld_1);
            if  (X60Qii_65.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_65);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_64);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_38;
              return X60Qii_65.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_66 = distance_0_tes7afvkn1(X60Qii_65.fld_1, X60Qii_61.fld_1);
            if  (X60Qii_66.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_65);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_64);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_39;
              return X60Qii_66.fld_0;}
            ;
            if  ((!(X60Qii_66.fld_1 <= 1e-14))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_67 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 8386662811013640446ull, .more_0 = (&strlit_0_I3321167643848816501_tes6ki73k1)}
            , backend_0);
            if  (X60Qii_67.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_67);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_65);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_64);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_40;
              return X60Qii_67.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_68 = score_0_logcha8zn1((&X60Qii_14.fld_1), X60Qii_6.fld_1, X60Qii_67.fld_1);
            if  (X60Qii_68.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_67);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_65);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_64);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
              nimStrDestroy(X60Qii_29);
              nimStrDestroy(X60Qtmp_0);
              nimStrDestroy(X60Qii_27);
              nimStrDestroy(X60Qii_25);
              nimStrDestroy(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              nimStrDestroy(X60Qii_22);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_41;
              return X60Qii_68.fld_0;}
            ;
            if  ((!(X60Qii_68.fld_1 == 1.0))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_67);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_65);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_64);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_62);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_61);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_59);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_58);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_57);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_56);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_46);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_45));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_36);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_34);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_31));
            nimStrDestroy(X60Qii_29);
            nimStrDestroy(X60Qtmp_0);
            nimStrDestroy(X60Qii_27);
            nimStrDestroy(X60Qii_25);
            nimStrDestroy(X60Qii_24);
            nimStrDestroy(X60Qii_23);
            nimStrDestroy(X60Qii_22);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_20));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_17);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_15);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qii_14));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_12));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_9);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_8);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_7);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_5);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qii_4);}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_11);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  if  ((!(arrived_0 == IL64(8)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
  exc_0_sysvq0asl = X60QexitExc_42;
  return IL64(0);}
ErrorCode_0_sysvq0asl testManners_0_tes7afvkn1(Backend_0_dis5o5k5u1 backend_1){
  seq_0_Izimvvd1_ans73xenm X60Qx_67 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      -2.0}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_68 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      -1.0}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_69 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      0.5}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_70 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      -0.5}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_71 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      1.0}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_72 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      2.0}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qtmp_1 = X60Qx_67;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_67));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_2 = X60Qx_68;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_68));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_3 = X60Qx_69;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_69));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_4 = X60Qx_70;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_70));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_5 = X60Qx_71;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_71));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_6 = X60Qx_72;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_72));
  seq_0_Iylyr1x_funtz6gny X60Qx_73 = atQ_0_Ijyxded_tes7afvkn1((X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S6_tes7afvkn1){
    .a = {
      X60Qtmp_1, X60Qtmp_2, X60Qtmp_3, X60Qtmp_4, X60Qtmp_5, X60Qtmp_6}}
  );
  openArray_0_I3jo71a1_priyr5l701 X60Qx_74 = toOpenArray_1_Imvtbm91_priyr5l701((&X60Qx_73));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X_1 = asarray_0_Ivxs1if_tes7afvkn1(X60Qx_74, backend_1);
  if  (X_1.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_43;
    return X_1.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_75 = atQ_0_I898dpt1_tes7afvkn1((X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1){
    .a = {
      IL64(0), IL64(0), IL64(0), IL64(1), IL64(1), IL64(1)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_76 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_75));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm y_2 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_76, backend_1);
  if  (y_2.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_44;
    return y_2.fld_0;}
  ;
  LogisticRegression_0_logcha8zn1 plain_0 = logisticRegression_0_logcha8zn1(1.0, NIM_TRUE, 0.0001, IL64(100));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 m_1 = fit_0_logcha8zn1((&plain_0), X_1.fld_1, y_2.fld_1);
  if  (m_1.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_45;
    return m_1.fld_0;}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_79 = number_0_ans73xenm(m_1.fld_1.coef_0);
    if  (X60Qx_79.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
      exc_0_sysvq0asl = X60QexitExc_46;
      return X60Qx_79.fld_0;}
    ;
    NF64 X60Qx_80 = abs_1_sysvq0asl(((NF64)(X60Qx_79.fld_1 - 0.76050953)));
    if  ((!(X60Qx_80 < 1e-8))) {
      {
        goto X60QL_78;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_81 = number_0_ans73xenm(m_1.fld_1.intercept_0);
      if  (X60Qx_81.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_47;
        return X60Qx_81.fld_0;}
      ;
      NF64 X60Qx_82 = abs_1_sysvq0asl(X60Qx_81.fld_1);
      if  (X60Qx_82 < 1e-8) {
        {
          goto X60QL_77;}}
      ;}
    X60QL_78: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_77: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_83 = eqQ_2_opeox9hqg(y_2.fld_1, IL64(1));
  if  (X60Qx_83.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_48;
    return X60Qx_83.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 asBools_0 = fit_0_logcha8zn1((&plain_0), X_1.fld_1, X60Qx_83.fld_1);
  if  (asBools_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_49;
    return asBools_0.fld_0;}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_86 = distance_0_tes7afvkn1(asBools_0.fld_1.coef_0, m_1.fld_1.coef_0);
    if  (X60Qx_86.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
      exc_0_sysvq0asl = X60QexitExc_50;
      return X60Qx_86.fld_0;}
    ;
    if  ((!(X60Qx_86.fld_1 == 0.0))) {
      {
        goto X60QL_85;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_87 = predict_0_logcha8zn1((&asBools_0.fld_1), X_1.fld_1);
      if  (X60Qx_87.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_87);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_51;
        return X60Qx_87.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_88 = dtype_0_bachjlq201(X60Qx_87.fld_1);
      if  (X60Qx_88 == IL64(0)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_87);
          exc_0_sysvq0asl = X60QexitExc_52;
          goto X60QL_84;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_87);}
    X60QL_85: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_84: ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_89 = starQ_2_opeox9hqg(X60Qxc_2, IL64(-7));
  if  (X60Qx_89.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_53;
    return X60Qx_89.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_90 = fit_0_logcha8zn1((&plain_0), X_1.fld_1, X60Qx_89.fld_1);
  if  (X60Qx_90.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_54;
    return X60Qx_90.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_91 = predict_0_logcha8zn1((&X60Qx_90.fld_1), X_1.fld_1);
  if  (X60Qx_91.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_55;
    return X60Qx_91.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_92 = atQ_0_I898dpt1_tes7afvkn1((X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1){
    .a = {
      IL64(0), IL64(0), IL64(-7), IL64(0), IL64(-7), IL64(-7)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_93 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_92));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_94 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_93, backend_1);
  if  (X60Qx_94.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_56;
    return X60Qx_94.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_95 = eqQ_0_opeox9hqg(X60Qx_91.fld_1, X60Qx_94.fld_1);
  if  (X60Qx_95.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_57;
    return X60Qx_95.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_96 = all_0_funtz6gny(X60Qx_95.fld_1, NIM_FALSE);
  if  (X60Qx_96.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_58;
    return X60Qx_96.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_97 = toBool_0_funtz6gny(X60Qx_96.fld_1);
  if  (X60Qx_97.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_59;
    return X60Qx_97.fld_0;}
  ;
  if  ((!X60Qx_97.fld_1)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_98 = astype_0_bachjlq201(y_2.fld_1, IL64(9), NIM_TRUE);
  if  (X60Qx_98.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_60;
    return X60Qx_98.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_99 = fit_0_logcha8zn1((&plain_0), X_1.fld_1, X60Qx_98.fld_1);
  if  (X60Qx_99.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_61;
    return X60Qx_99.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_100 = predict_0_logcha8zn1((&X60Qx_99.fld_1), X_1.fld_1);
  if  (X60Qx_100.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_62;
    return X60Qx_100.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_101 = dtype_0_bachjlq201(X60Qx_100.fld_1);
  if  ((!(X60Qx_101 == IL64(9)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_102 = starQ_3_opeox9hqg(2.0, X60Qxc_3);
  if  (X60Qx_102.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_63;
    return X60Qx_102.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_103 = astype_0_bachjlq201(X60Qx_102.fld_1, IL64(4), NIM_TRUE);
  if  (X60Qx_103.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_64;
    return X60Qx_103.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_104 = fit_0_logcha8zn1((&plain_0), X60Qx_103.fld_1, y_2.fld_1);
  if  (X60Qx_104.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_65;
    return X60Qx_104.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_105 = starQ_3_opeox9hqg(2.0, X60Qxc_4);
  if  (X60Qx_105.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_66;
    return X60Qx_105.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_106 = fit_0_logcha8zn1((&plain_0), X60Qx_105.fld_1, y_2.fld_1);
  if  (X60Qx_106.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_67;
    return X60Qx_106.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_107 = distance_0_tes7afvkn1(X60Qx_104.fld_1.coef_0, X60Qx_106.fld_1.coef_0);
  if  (X60Qx_107.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_68;
    return X60Qx_107.fld_0;}
  ;
  if  ((!(X60Qx_107.fld_1 == 0.0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_108 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      60.0}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_109 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      -2000.0}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qtmp_7 = X60Qx_108;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_108));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_8 = X60Qx_109;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_109));
  seq_0_Iylyr1x_funtz6gny X60Qx_110 = atQ_0_Itc463g_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb){
    .a = {
      X60Qtmp_7, X60Qtmp_8}}
  );
  openArray_0_I3jo71a1_priyr5l701 X60Qx_111 = toOpenArray_1_Imvtbm91_priyr5l701((&X60Qx_110));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm far_0 = asarray_0_Ivxs1if_tes7afvkn1(X60Qx_111, backend_1);
  if  (far_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_69;
    return far_0.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm z_0 = decisionFunction_0_logcha8zn1((&m_1.fld_1), far_0.fld_1);
  if  (z_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_70;
    return z_0.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logs_0 = predictLogProba_0_logcha8zn1((&m_1.fld_1), far_0.fld_1);
  if  (logs_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_71;
    return logs_0.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_112 = isfinite_0_funtz6gny(logs_0.fld_1);
  if  (X60Qx_112.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_72;
    return X60Qx_112.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_113 = all_0_funtz6gny(X60Qx_112.fld_1, NIM_FALSE);
  if  (X60Qx_113.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_73;
    return X60Qx_113.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_114 = toBool_0_funtz6gny(X60Qx_113.fld_1);
  if  (X60Qx_114.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_74;
    return X60Qx_114.fld_0;}
  ;
  if  ((!X60Qx_114.fld_1)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    Index_0_braz3ue8c X60Qx_117 = toIndex_0_braz3ue8c(IL64(0));
    Index_0_braz3ue8c X60Qx_118 = toIndex_0_braz3ue8c(IL64(0));
    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
      .a = {
        X60Qx_117, X60Qx_118}}
    ;
    openArray_0_Iud7g38_ans73xenm X60Qx_119 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_120 = index_0_braz3ue8c(logs_0.fld_1, X60Qx_119);
    if  (X60Qx_120.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
      exc_0_sysvq0asl = X60QexitExc_75;
      return X60Qx_120.fld_0;}
    ;
    Index_0_braz3ue8c X60Qx_121 = toIndex_0_braz3ue8c(IL64(0));
    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
      .a = {
        X60Qx_121}}
    ;
    openArray_0_Iud7g38_ans73xenm X60Qx_122 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_123 = index_0_braz3ue8c(z_0.fld_1, X60Qx_122);
    if  (X60Qx_123.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_123);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
      exc_0_sysvq0asl = X60QexitExc_76;
      return X60Qx_123.fld_0;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_120.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1((&X60Qx_120.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qx_123.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1((&X60Qx_123.fld_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_124 = plusQ_0_opeox9hqg(X60Qtmp_9, X60Qtmp_10);
    if  (X60Qx_124.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_124);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_123);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
      exc_0_sysvq0asl = X60QexitExc_77;
      return X60Qx_124.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_125 = toFloat_0_funtz6gny(X60Qx_124.fld_1);
    if  (X60Qx_125.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_124);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_123);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
      exc_0_sysvq0asl = X60QexitExc_78;
      return X60Qx_125.fld_0;}
    ;
    NF64 X60Qx_126 = abs_1_sysvq0asl(X60Qx_125.fld_1);
    if  ((!(X60Qx_126 < 1e-12))) {
      {
        goto X60QL_116;}}
    ;
    {
      Index_0_braz3ue8c X60Qx_127 = toIndex_0_braz3ue8c(IL64(1));
      Index_0_braz3ue8c X60Qx_128 = toIndex_0_braz3ue8c(IL64(1));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_127, X60Qx_128}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_129 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_2));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_130 = index_0_braz3ue8c(logs_0.fld_1, X60Qx_129);
      if  (X60Qx_130.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_130);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_128));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_124);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_123);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_79;
        return X60Qx_130.fld_0;}
      ;
      Index_0_braz3ue8c X60Qx_131 = toIndex_0_braz3ue8c(IL64(1));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
        .a = {
          X60Qx_131}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_132 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_3));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_133 = index_0_braz3ue8c(z_0.fld_1, X60Qx_132);
      if  (X60Qx_133.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_133);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_131));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_130);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_128));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_124);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_123);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_80;
        return X60Qx_133.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_11 = X60Qx_130.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1((&X60Qx_130.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_12 = X60Qx_133.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1((&X60Qx_133.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_134 = minusQ_0_opeox9hqg(X60Qtmp_11, X60Qtmp_12);
      if  (X60Qx_134.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_134);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_133);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_131));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_130);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_128));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_124);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_123);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_81;
        return X60Qx_134.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_135 = toFloat_0_funtz6gny(X60Qx_134.fld_1);
      if  (X60Qx_135.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_134);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_133);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_131));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_130);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_128));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_124);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_123);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_82;
        return X60Qx_135.fld_0;}
      ;
      NF64 X60Qx_136 = abs_1_sysvq0asl(X60Qx_135.fld_1);
      if  (X60Qx_136 < 1e-9) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_134);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_133);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_131));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_130);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_128));
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_124);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_123);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));
          exc_0_sysvq0asl = X60QexitExc_83;
          goto X60QL_115;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_133);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_131));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_130);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_128));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));}
    X60QL_116: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_120);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_117));}
  X60QL_115: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_137 = predictProba_0_logcha8zn1((&m_1.fld_1), far_0.fld_1);
  if  (X60Qx_137.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_84;
    return X60Qx_137.fld_0;}
  ;
  Index_0_braz3ue8c X60Qx_138 = toIndex_0_braz3ue8c(IL64(0));
  Index_0_braz3ue8c X60Qx_139 = toIndex_0_braz3ue8c(IL64(0));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_138, X60Qx_139}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_140 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_4));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_141 = index_0_braz3ue8c(X60Qx_137.fld_1, X60Qx_140);
  if  (X60Qx_141.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_85;
    return X60Qx_141.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_142 = toFloat_0_funtz6gny(X60Qx_141.fld_1);
  if  (X60Qx_142.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
    exc_0_sysvq0asl = X60QexitExc_86;
    return X60Qx_142.fld_0;}
  ;
  if  ((!(0.0 < X60Qx_142.fld_1))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_0 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_2;
  {
    {
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_143 = ___1_If4noih_ans73xenm(IL64(0), IL64(4));
      Index_0_braz3ue8c X60Qx_144 = toIndex_2_braz3ue8c(X60Qx_143);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
        .a = {
          X60Qx_144}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_145 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_5));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_146 = index_0_braz3ue8c(y_2.fld_1, X60Qx_145);
      if  (X60Qx_146.fld_0) {
        X60Qcode_2 = X60Qx_146.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_146);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_144));
        exc_0_sysvq0asl = X60QexitExc_87;
        goto X60Qexlab_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_147 = fit_0_logcha8zn1((&plain_0), X_1.fld_1, X60Qx_146.fld_1);
      if  (X60Qx_147.fld_0) {
        X60Qcode_2 = X60Qx_147.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_147));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_146);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_144));
        exc_0_sysvq0asl = X60QexitExc_88;
        goto X60Qexlab_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_147));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_146);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_144));}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_2 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_2 != NIM_NIL))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      NB8 X60Qxc_5;
      Rtti_0_sysvq0asl* X60QvtableTemp_0;
      if  (((void*)X60Qerr_2) == NIM_NIL) {
        X60Qxc_5 = NIM_TRUE;}
      else {
        X60QvtableTemp_0 = (*X60Qerr_2).d_00.Q.vt_00;
        NB8 X60Qxc_6;
        if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
          X60Qxc_6 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_6 = NIM_FALSE;}
        ;
        X60Qxc_5 = X60Qxc_6;}
      ;
      if  ((!X60Qxc_5)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        failed_0 = NIM_TRUE;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_89;
        return X60Qcode_2;}
      XC2QXB4Qce_2: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qerr_2);}}
  X60Qexend_1: ;
  if  ((!failed_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_1 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_3;
  {
    {
      Index_0_braz3ue8c X60Qx_148 = specialIndex_0_braz3ue8c(IL64(2));
      Index_0_braz3ue8c X60Qx_149 = toIndex_0_braz3ue8c(IL64(0));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_6 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_148, X60Qx_149}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_150 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_6));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_151 = index_0_braz3ue8c(X_1.fld_1, X60Qx_150);
      if  (X60Qx_151.fld_0) {
        X60Qcode_3 = X60Qx_151.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_151);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_148));
        exc_0_sysvq0asl = X60QexitExc_90;
        goto X60Qexlab_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_152 = fit_0_logcha8zn1((&plain_0), X60Qx_151.fld_1, y_2.fld_1);
      if  (X60Qx_152.fld_0) {
        X60Qcode_3 = X60Qx_152.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_152));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_151);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_148));
        exc_0_sysvq0asl = X60QexitExc_91;
        goto X60Qexlab_2;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_152));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_151);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_148));}}
  goto X60Qexend_3;
  X60Qexlab_2: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_3 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_3 != NIM_NIL))) {
        goto XC2QXB4Qcl_7;}
      ;
      XC2QXB4Qcz_8: ;
      NB8 X60Qxc_7;
      Rtti_0_sysvq0asl* X60QvtableTemp_1;
      if  (((void*)X60Qerr_3) == NIM_NIL) {
        X60Qxc_7 = NIM_TRUE;}
      else {
        X60QvtableTemp_1 = (*X60Qerr_3).d_00.Q.vt_00;
        NB8 X60Qxc_8;
        if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
          X60Qxc_8 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_8 = NIM_FALSE;}
        ;
        X60Qxc_7 = X60Qxc_8;}
      ;
      if  ((!X60Qxc_7)) {
        goto XC2QXB4Qcl_7;}
      ;
      XC2QXB4Qct_5: ;
      {
        failed_1 = NIM_TRUE;}
      goto XC2QXB4Qce_6;
      XC2QXB4Qcl_7: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_3;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_92;
        return X60Qcode_3;}
      XC2QXB4Qce_6: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qerr_3);}}
  X60Qexend_3: ;
  if  ((!failed_1)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_2 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_4;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_153 = expandDims_0_funtz6gny(y_2.fld_1, IL64(1));
      if  (X60Qx_153.fld_0) {
        X60Qcode_4 = X60Qx_153.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_153);
        exc_0_sysvq0asl = X60QexitExc_93;
        goto X60Qexlab_4;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_154 = fit_0_logcha8zn1((&plain_0), X_1.fld_1, X60Qx_153.fld_1);
      if  (X60Qx_154.fld_0) {
        X60Qcode_4 = X60Qx_154.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_154));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_153);
        exc_0_sysvq0asl = X60QexitExc_94;
        goto X60Qexlab_4;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_154));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_153);}}
  goto X60Qexend_5;
  X60Qexlab_4: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_4 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_4 != NIM_NIL))) {
        goto XC2QXB4Qcl_11;}
      ;
      XC2QXB4Qcz_12: ;
      NB8 X60Qxc_9;
      Rtti_0_sysvq0asl* X60QvtableTemp_2;
      if  (((void*)X60Qerr_4) == NIM_NIL) {
        X60Qxc_9 = NIM_TRUE;}
      else {
        X60QvtableTemp_2 = (*X60Qerr_4).d_00.Q.vt_00;
        NB8 X60Qxc_10;
        if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
          X60Qxc_10 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_10 = NIM_FALSE;}
        ;
        X60Qxc_9 = X60Qxc_10;}
      ;
      if  ((!X60Qxc_9)) {
        goto XC2QXB4Qcl_11;}
      ;
      XC2QXB4Qct_9: ;
      {
        failed_2 = NIM_TRUE;}
      goto XC2QXB4Qce_10;
      XC2QXB4Qcl_11: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_4;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_95;
        return X60Qcode_4;}
      XC2QXB4Qce_10: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qerr_4);}}
  X60Qexend_5: ;
  if  ((!failed_2)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_3 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_5;
  {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_11 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_155 = starQ_2_opeox9hqg(X60Qxc_11, IL64(0));
      if  (X60Qx_155.fld_0) {
        X60Qcode_5 = X60Qx_155.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_155);
        exc_0_sysvq0asl = X60QexitExc_96;
        goto X60Qexlab_6;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_156 = fit_0_logcha8zn1((&plain_0), X_1.fld_1, X60Qx_155.fld_1);
      if  (X60Qx_156.fld_0) {
        X60Qcode_5 = X60Qx_156.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_156));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_155);
        exc_0_sysvq0asl = X60QexitExc_97;
        goto X60Qexlab_6;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_156));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_155);}}
  goto X60Qexend_7;
  X60Qexlab_6: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_5 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_5 != NIM_NIL))) {
        goto XC2QXB4Qcl_15;}
      ;
      XC2QXB4Qcz_16: ;
      NB8 X60Qxc_12;
      Rtti_0_sysvq0asl* X60QvtableTemp_3;
      if  (((void*)X60Qerr_5) == NIM_NIL) {
        X60Qxc_12 = NIM_TRUE;}
      else {
        X60QvtableTemp_3 = (*X60Qerr_5).d_00.Q.vt_00;
        NB8 X60Qxc_13;
        if  (IL64(2) < (*X60QvtableTemp_3).dl_0) {
          X60Qxc_13 = ((*X60QvtableTemp_3).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_13 = NIM_FALSE;}
        ;
        X60Qxc_12 = X60Qxc_13;}
      ;
      if  ((!X60Qxc_12)) {
        goto XC2QXB4Qcl_15;}
      ;
      XC2QXB4Qct_13: ;
      {
        failed_3 = NIM_TRUE;}
      goto XC2QXB4Qce_14;
      XC2QXB4Qcl_15: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_5;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_98;
        return X60Qcode_5;}
      XC2QXB4Qce_14: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qerr_5);}}
  X60Qexend_7: ;
  if  ((!failed_3)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_4 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_6;
  {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_14 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_157 = starQ_3_opeox9hqg(0.5, X60Qxc_14);
      if  (X60Qx_157.fld_0) {
        X60Qcode_6 = X60Qx_157.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_157);
        exc_0_sysvq0asl = X60QexitExc_99;
        goto X60Qexlab_8;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = X60Qx_157.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1((&X60Qx_157.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_15 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_158 = plusQ_0_opeox9hqg(X60Qxc_15, X60Qtmp_13);
      if  (X60Qx_158.fld_0) {
        X60Qcode_6 = X60Qx_158.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_158);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_157);
        exc_0_sysvq0asl = X60QexitExc_100;
        goto X60Qexlab_8;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_159 = fit_0_logcha8zn1((&plain_0), X_1.fld_1, X60Qx_158.fld_1);
      if  (X60Qx_159.fld_0) {
        X60Qcode_6 = X60Qx_159.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_159));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_158);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_157);
        exc_0_sysvq0asl = X60QexitExc_101;
        goto X60Qexlab_8;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_159));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_158);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_157);}}
  goto X60Qexend_9;
  X60Qexlab_8: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_6 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_6 != NIM_NIL))) {
        goto XC2QXB4Qcl_19;}
      ;
      XC2QXB4Qcz_20: ;
      NB8 X60Qxc_16;
      Rtti_0_sysvq0asl* X60QvtableTemp_4;
      if  (((void*)X60Qerr_6) == NIM_NIL) {
        X60Qxc_16 = NIM_TRUE;}
      else {
        X60QvtableTemp_4 = (*X60Qerr_6).d_00.Q.vt_00;
        NB8 X60Qxc_17;
        if  (IL64(2) < (*X60QvtableTemp_4).dl_0) {
          X60Qxc_17 = ((*X60QvtableTemp_4).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_17 = NIM_FALSE;}
        ;
        X60Qxc_16 = X60Qxc_17;}
      ;
      if  ((!X60Qxc_16)) {
        goto XC2QXB4Qcl_19;}
      ;
      XC2QXB4Qct_17: ;
      {
        failed_4 = NIM_TRUE;}
      goto XC2QXB4Qce_18;
      XC2QXB4Qcl_19: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_6;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_102;
        return X60Qcode_6;}
      XC2QXB4Qce_18: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qerr_6);}}
  X60Qexend_9: ;
  if  ((!failed_4)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_5 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_7;
  {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_18 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_160 = slashQ_1_opeox9hqg(X60Qxc_18, 0.0);
      if  (X60Qx_160.fld_0) {
        X60Qcode_7 = X60Qx_160.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_160);
        exc_0_sysvq0asl = X60QexitExc_103;
        goto X60Qexlab_10;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qx_161 = fit_0_logcha8zn1((&plain_0), X60Qx_160.fld_1, y_2.fld_1);
      if  (X60Qx_161.fld_0) {
        X60Qcode_7 = X60Qx_161.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_161));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_160);
        exc_0_sysvq0asl = X60QexitExc_104;
        goto X60Qexlab_10;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_161));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_160);}}
  goto X60Qexend_11;
  X60Qexlab_10: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_7 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_7 != NIM_NIL))) {
        goto XC2QXB4Qcl_23;}
      ;
      XC2QXB4Qcz_24: ;
      NB8 X60Qxc_19;
      Rtti_0_sysvq0asl* X60QvtableTemp_5;
      if  (((void*)X60Qerr_7) == NIM_NIL) {
        X60Qxc_19 = NIM_TRUE;}
      else {
        X60QvtableTemp_5 = (*X60Qerr_7).d_00.Q.vt_00;
        NB8 X60Qxc_20;
        if  (IL64(2) < (*X60QvtableTemp_5).dl_0) {
          X60Qxc_20 = ((*X60QvtableTemp_5).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_20 = NIM_FALSE;}
        ;
        X60Qxc_19 = X60Qxc_20;}
      ;
      if  ((!X60Qxc_19)) {
        goto XC2QXB4Qcl_23;}
      ;
      XC2QXB4Qct_21: ;
      {
        failed_5 = NIM_TRUE;}
      goto XC2QXB4Qce_22;
      XC2QXB4Qcl_23: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_7;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_105;
        return X60Qcode_7;}
      XC2QXB4Qce_22: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qerr_7);}}
  X60Qexend_11: ;
  if  ((!failed_5)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_6 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_8;
  {
    {
      X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTemp_7 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
        .a = {
          X_1.fld_1, X_1.fld_1}}
      ;
      openArray_0_Ilo3aqy1_ans73xenm X60Qx_162 = toOpenArray_0_I83u3f8_ans73xenm((&X60QconstRefTemp_7));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_163 = concat_0_funtz6gny(X60Qx_162, IL64(1));
      if  (X60Qx_163.fld_0) {
        X60Qcode_8 = X60Qx_163.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_163);
        exc_0_sysvq0asl = X60QexitExc_106;
        goto X60Qexlab_12;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_164 = predict_0_logcha8zn1((&m_1.fld_1), X60Qx_163.fld_1);
      if  (X60Qx_164.fld_0) {
        X60Qcode_8 = X60Qx_164.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_164);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_163);
        exc_0_sysvq0asl = X60QexitExc_107;
        goto X60Qexlab_12;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_164);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_163);}}
  goto X60Qexend_13;
  X60Qexlab_12: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_8 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_8 != NIM_NIL))) {
        goto XC2QXB4Qcl_27;}
      ;
      XC2QXB4Qcz_28: ;
      NB8 X60Qxc_21;
      Rtti_0_sysvq0asl* X60QvtableTemp_6;
      if  (((void*)X60Qerr_8) == NIM_NIL) {
        X60Qxc_21 = NIM_TRUE;}
      else {
        X60QvtableTemp_6 = (*X60Qerr_8).d_00.Q.vt_00;
        NB8 X60Qxc_22;
        if  (IL64(2) < (*X60QvtableTemp_6).dl_0) {
          X60Qxc_22 = ((*X60QvtableTemp_6).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_22 = NIM_FALSE;}
        ;
        X60Qxc_21 = X60Qxc_22;}
      ;
      if  ((!X60Qxc_21)) {
        goto XC2QXB4Qcl_27;}
      ;
      XC2QXB4Qct_25: ;
      {
        failed_6 = NIM_TRUE;}
      goto XC2QXB4Qce_26;
      XC2QXB4Qcl_27: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_8;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_108;
        return X60Qcode_8;}
      XC2QXB4Qce_26: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qerr_8);}}
  X60Qexend_13: ;
  if  ((!failed_6)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_7 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_9;
  {
    {
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_165 = ___1_If4noih_ans73xenm(IL64(0), IL64(0));
      Index_0_braz3ue8c X60Qx_166 = toIndex_2_braz3ue8c(X60Qx_165);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_8 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
        .a = {
          X60Qx_166}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_167 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_8));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_168 = index_0_braz3ue8c(y_2.fld_1, X60Qx_167);
      if  (X60Qx_168.fld_0) {
        X60Qcode_9 = X60Qx_168.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_168);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_166));
        exc_0_sysvq0asl = X60QexitExc_109;
        goto X60Qexlab_14;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_169 = score_0_logcha8zn1((&m_1.fld_1), X_1.fld_1, X60Qx_168.fld_1);
      if  (X60Qx_169.fld_0) {
        X60Qcode_9 = X60Qx_169.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_168);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_166));
        exc_0_sysvq0asl = X60QexitExc_110;
        goto X60Qexlab_14;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_168);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_166));}}
  goto X60Qexend_15;
  X60Qexlab_14: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_9 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_9 != NIM_NIL))) {
        goto XC2QXB4Qcl_31;}
      ;
      XC2QXB4Qcz_32: ;
      NB8 X60Qxc_23;
      Rtti_0_sysvq0asl* X60QvtableTemp_7;
      if  (((void*)X60Qerr_9) == NIM_NIL) {
        X60Qxc_23 = NIM_TRUE;}
      else {
        X60QvtableTemp_7 = (*X60Qerr_9).d_00.Q.vt_00;
        NB8 X60Qxc_24;
        if  (IL64(2) < (*X60QvtableTemp_7).dl_0) {
          X60Qxc_24 = ((*X60QvtableTemp_7).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_24 = NIM_FALSE;}
        ;
        X60Qxc_23 = X60Qxc_24;}
      ;
      if  ((!X60Qxc_23)) {
        goto XC2QXB4Qcl_31;}
      ;
      XC2QXB4Qct_29: ;
      {
        failed_7 = NIM_TRUE;}
      goto XC2QXB4Qce_30;
      XC2QXB4Qcl_31: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_9;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
        exc_0_sysvq0asl = X60QexitExc_111;
        return X60Qcode_9;}
      XC2QXB4Qce_30: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qerr_9);}}
  X60Qexend_15: ;
  if  ((!failed_7)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_141);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_138));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_137);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_113);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_112);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(logs_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(z_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(far_0);
  eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_110);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_109);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_108);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_106));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_105);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_104));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_103);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_102);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_100);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_99));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_98);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_96);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_95);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_94);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_91);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&X60Qx_90));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_89);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&asBools_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qx_83);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1((&m_1));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(y_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_75);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X_1);
  eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_73);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_72);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_71);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_70);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_69);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_68);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_67);
  exc_0_sysvq0asl = X60QexitExc_112;
  return IL64(0);}
ErrorCode_0_sysvq0asl main_0_tes7afvkn1(void){
  {
    Backend_0_dis5o5k5u1 X60Qii_69 = IL64(0);
    {
      {
        NB8 X60Qii_71 = held_0_defnmf4di(IL64(10), X60Qii_69);
        if  ((!X60Qii_71)) {
          {
            goto X60Qii_72;}}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = testFits_0_tes7afvkn1(X60Qii_69);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = testManners_0_tes7afvkn1(X60Qii_69);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;}
      X60Qii_72: ;}
    if  (X60Qii_69 == IL64(2)) {
      {
        goto X60Qii_70;}}
    ;
    while  (NIM_TRUE) {
      X60Qii_69 = ((Backend_0_dis5o5k5u1)(X60Qii_69 + ((Backend_0_dis5o5k5u1)IL64(1))));
      {
        {
          NB8 X60Qrot_89 = held_0_defnmf4di(IL64(10), X60Qii_69);
          if  ((!X60Qrot_89)) {
            {
              goto X60Qrot_92;}}
          ;
          ErrorCode_0_sysvq0asl X60Qrot_90 = testFits_0_tes7afvkn1(X60Qii_69);
          if  (X60Qrot_90) {
            return X60Qrot_90;}
          ;
          ErrorCode_0_sysvq0asl X60Qrot_91 = testManners_0_tes7afvkn1(X60Qii_69);
          if  (X60Qrot_91) {
            return X60Qrot_91;}
          ;}
        X60Qrot_92: ;}
      if (!((!(X60Qii_69 == IL64(2))))) break;}
    X60Qii_70: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
seq_0_Iylyr1x_funtz6gny atQ_0_Ijyxded_tes7afvkn1(X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S6_tes7afvkn1 a_11){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iylyr1x_funtz6gny result_22;
  {
    NI64 sizeX60QbX60Qh_26 = ((NI64)(((NI64)(((NI64)((NI64)IL64(5))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_26 == IL64(0)) {
        result_22 = (seq_0_Iylyr1x_funtz6gny){
          .len_0 = sizeX60QbX60Qh_26, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_28;
        {
          {
            NI64 X60QconstRefTempX60Qh_34;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_26, sizeof(seq_0_Izimvvd1_ans73xenm), &X60QconstRefTempX60Qh_34);
            memSizeX60Qh_28 = X60QconstRefTempX60Qh_34;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_36;}
            ;
            XC2QXB4QczX60Qh_35: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_26))) {
              goto XC2QXB4QceX60Qh_37;}
            ;
            XC2QXB4QctX60Qh_36: ;
            {
              memSizeX60Qh_28 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_37: ;
            returnLabelX60Qh_38: ;}}
        void* X60QxX60Qh_29 = alloc_1_sysvq0asl(memSizeX60Qh_28);
        result_22 = (seq_0_Iylyr1x_funtz6gny){
          .len_0 = sizeX60QbX60Qh_26, .data_0 = ((seq_0_Izimvvd1_ans73xenm*)X60QxX60Qh_29)}
        ;
        if  ((!(result_22.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_30 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_22.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_28);}
        ;}
      ;
      returnLabelX60Qh_31: ;}}
  if  ((!(result_22.data_0 == NIM_NIL))) {
    NI64 i_7 = IL64(0);
    if  (i_7 < ((NI64)(((NI64)(((NI64)((NI64)IL64(5))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_22.data_0[i_7] = a_11.a[((NI)((NI64)(i_7 + ((NI64)((NI64)IL64(0))))))];
        i_7 = ((NI64)(i_7 + IL64(1)));
        if (!(i_7 < ((NI64)(((NI64)(((NI64)((NI64)IL64(5))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    {
      {
        NI idxX60Qh_40 = IL64(0);
        if  (idxX60Qh_40 < IL64(6)) {
          while  (NIM_TRUE) {
            {
              seq_0_Izimvvd1_ans73xenm sX60Qh_43 = (*(&a_11)).a[idxX60Qh_40];
              {
                if  ((!(sX60Qh_43.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_44 = IL64(0);
                    XC2QXB4QlxX60Qh_45: ;
                    NB8 fencedX60Qh_46;
                    {
                      {
                        fencedX60Qh_46 = NIM_FALSE;
                        returnLabelX60Qh_49: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_43.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_46);}}
                ;
                returnLabelX60Qh_47: ;}}
            idxX60Qh_40 = ((NI)(idxX60Qh_40 + IL64(1)));
            if (!(idxX60Qh_40 < IL64(6))) break;}}
        ;
        XC2QXB4QlxX60Qh_41: ;
        returnLabelX60Qh_42: ;}}}
  ;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ivxs1if_tes7afvkn1(openArray_0_I3jo71a1_priyr5l701 x_10, Backend_0_dis5o5k5u1 backend_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_28;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1((&result_28));
  result_28.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_180 = heldByLists_4_I92xpa2_tes7afvkn1();
  DType_0_dtyez3dct1 X60Qx_181 = fitted_0_defnmf4di(X60Qx_180, backend_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = arrayOfLists_0_Igw515w_tes0spfyb(x_10, X60Qx_181, backend_5);
  if  (X60QcanRaise_0.fld_0) {
    result_28.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_113;
    return result_28;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_14 = (&result_28.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1((*X60Qlhs_14));
  (*X60Qlhs_14) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_114;
  return result_28;}
seq_0_Iotb7mc_alg6wab0a atQ_0_I898dpt1_tes7afvkn1(X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1 a_13){
  seq_0_Iotb7mc_alg6wab0a result_29;
  result_29 = newSeqUninit_0_I7whkjh1X60Qbody_0_tes7afvkn1(((NI64)(((NI64)(((NI64)((NI64)IL64(5))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_29.data_0 == NIM_NIL))) {
    NI64 i_8 = IL64(0);
    if  (i_8 < ((NI64)(((NI64)(((NI64)((NI64)IL64(5))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_29.data_0[i_8] = a_13.a[((NI)((NI64)(i_8 + ((NI64)((NI64)IL64(0))))))];
        i_8 = ((NI64)(i_8 + IL64(1)));
        if (!(i_8 < ((NI64)(((NI64)(((NI64)((NI64)IL64(5))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_29;}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tes7afvkn1(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_17, NI64 idxX60Qb_1){
  RefCase_0_ref3e1grm1* result_56;
  result_56 = (&xX60Qb_17.a_0[idxX60Qb_1]);
  return result_56;}
DType_0_dtyez3dct1 heldByLists_4_I92xpa2_tes7afvkn1(void){
  DType_0_dtyez3dct1 result_66;
  result_66 = heldByLists_0_funtz6gny();
  return result_66;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tes7afvkn1(NI64 sizeX60Qb_7){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_68;
  if  (sizeX60Qb_7 == IL64(0)) {
    result_68 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_7, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_145;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_7, sizeof(NI64), &X60QconstRefTempX60Qh_145);
        memSize_2 = X60QconstRefTempX60Qh_145;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_147;}
        ;
        XC2QXB4QczX60Qh_146: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_7))) {
          goto XC2QXB4QceX60Qh_148;}
        ;
        XC2QXB4QctX60Qh_147: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_148: ;
        returnLabelX60Qh_149: ;}}
    void* X60Qx_189 = alloc_1_sysvq0asl(memSize_2);
    result_68 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_7, .data_0 = ((NI64*)X60Qx_189)}
    ;
    if  ((!(result_68.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_190 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_68.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_68;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_501 = dest_0.fld_1;
    {
      if  (destX60Qh_501) {
        NB8 X60QxX60Qh_502 = arcDec_0_sysvq0asl((&(*destX60Qh_501).r_00));
        if  (X60QxX60Qh_502) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_501).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_501);}
        ;}
      ;
      returnLabelX60Qh_503: ;}}}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tes7afvkn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1* dest_0){
  eQdestroyQ_SX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_logcha8zn1((&(*dest_0).fld_1));}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      Exception_0_sysvq0asl* X60QvtableTemp_8 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_8).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_8)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_511 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_511) = NIM_NIL;
      returnLabelX60Qh_512: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7afvkn1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_2 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_2) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
N_NOINLINE void X60Qini_0_tes7afvkn1(void){
  if (X60QiniGuard_0_tes7afvkn1){
    return;}
  X60QiniGuard_0_tes7afvkn1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  X60Qini_0_jud0a8e9p1();
  ErrorCode_0_sysvq0asl X60Qcode_10;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tes7afvkn1();
      if  (X60QcanRaise_2) {
        X60Qcode_10 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_10 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_10);
      string_0_sysvq0asl X60Qx_171 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      , (*e_0).d_00.Q.msg_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qx_171);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      nimStrDestroy(X60Qx_171);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7afvkn1(X60Qerr_10);}}
  X60Qexend_1: ;}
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
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
static inline openArray_0_I3jo71a1_priyr5l701 toOpenArray_1_Imvtbm91_priyr5l701(seq_0_Iylyr1x_funtz6gny* s_31){
  openArray_0_I3jo71a1_priyr5l701 result_37;
  seq_0_Izimvvd1_ans73xenm* X60Qx_21;
  {
    {
      X60Qx_21 = (*s_31).data_0;
      returnLabelX60Qh_152: ;}}
  result_37 = (openArray_0_I3jo71a1_priyr5l701){
    .a_0 = X60Qx_21, .len_0 = (*s_31).len_0}
  ;
  return result_37;}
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
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3){
  HSlice_0_I6e0t4q1_ans73xenm result_25;
  result_25 = (HSlice_0_I6e0t4q1_ans73xenm){
    .a_0 = a_13, .b_0 = b_3}
  ;
  return result_25;}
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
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
