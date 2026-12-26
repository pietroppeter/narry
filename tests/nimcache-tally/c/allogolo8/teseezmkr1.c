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
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct X60Qt_0_IAarrayAfS64ZS3_ask8eew22{
  NF64 a[IL64(3)];}
X60Qt_0_IAarrayAfS64ZS3_ask8eew22;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1{
  ErrorCode_0_sysvq0asl fld_0;
  TallyArray_0_talxns6pf1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1;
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
typedef struct Scalar_0_scaaox7jj{
  DType_0_dtyez3dct1 dtype_0;
  NF64 f_0;
  NF64 im_0;
  NI64 i_0;
  NU64 u_0;}
Scalar_0_scaaox7jj;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  Scalar_0_scaaox7jj fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef NU8 Capability_0_connwz6a8;

#define capElementwise_0_connwz6a8 ((NU8)IL64(0))
#define capIndexed_0_connwz6a8 ((NU8)IL64(1))
#define capViews_0_connwz6a8 ((NU8)IL64(2))
#define capShaped_0_connwz6a8 ((NU8)IL64(3))
#define capReduced_0_connwz6a8 ((NU8)IL64(4))
#define capArranged_0_connwz6a8 ((NU8)IL64(5))
#define capMultiplied_0_connwz6a8 ((NU8)IL64(6))
#define capMasked_0_connwz6a8 ((NU8)IL64(7))
#define capReused_0_connwz6a8 ((NU8)IL64(8))
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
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
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_teseezmkr1(NI64 sizeX60Qb_3);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 dest_0);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iay5ndd_ask8eew22(X60Qt_0_IAarrayAfS64ZS3_ask8eew22 a_24);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I3vc22c1_ask8eew22(openArray_0_I8jqt5c1_ask5c81m5 x_8, Backend_0_dis5o5k5u1 backend_2);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 own_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38);
extern seq_0_Iotb7mc_alg6wab0a shape_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_1);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* asarray_1_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* own_0);
extern NB8 sharesMemory_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_20, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_9);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm to_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38, Backend_0_dis5o5k5u1 backend_2);
extern string_0_sysvq0asl name_0_bachjlq201(Backend_0_dis5o5k5u1 b_0);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Iun5roa1_tes0spfyb(openArray_0_I8jqt5c1_ask5c81m5 x_18, DType_0_dtyez3dct1 dtype_11, Backend_0_dis5o5k5u1 backend_16);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern string_0_sysvq0asl dollarQ_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_39);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 own_2_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_40);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_135, NB8 keepdims_26);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_11, openArray_0_Ij9i6zj_alg6wab0a index_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_scaaox7jj(Scalar_0_scaaox7jj* s_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copy_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4);
extern Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0);
extern ErrorCode_0_sysvq0asl assign_1_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_15, openArray_0_Iud7g38_ans73xenm indices_13, NF64 value_4);
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern void eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(CpuArray_Obj_0_bufycwoyy1* dest_0);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern void eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(TallyArray_0_talxns6pf1 dest_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
LongString_0_sysvq0asl const strlit_0_I17450744632681085851_teseezmkr1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[2.0, 4.0, 6.0]"}
;
LongString_0_sysvq0asl const strlit_0_I15675770895620891229_teseezmkr1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[7.0, 2.0, 3.0]"}
;
LongString_0_sysvq0asl const strlit_0_I15836302780920647903_teseezmkr1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[1.0, 2.0, 3.0]"}
;
NB8 X60QiniGuard_0_teseezmkr1;
ErrorCode_0_sysvq0asl main_0_teseezmkr1(void){
  seq_0_Izimvvd1_ans73xenm X60Qx_0 = atQ_0_Iay5ndd_ask8eew22((X60Qt_0_IAarrayAfS64ZS3_ask8eew22){
    .a = {
      1.0, 2.0, 3.0}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_1 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm a_0 = asarray_0_I3vc22c1_ask8eew22(X60Qx_1, IL64(0));
  if  (a_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_0;
    return a_0.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 inside_0 = own_0_dis5o5k5u1(a_0.fld_1);
  if  (inside_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_1;
    return inside_0.fld_0;}
  ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_4 = shape_0_cpuy20tdr1(inside_0.fld_1);
    seq_0_Iotb7mc_alg6wab0a X60Qx_5 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(3)}}
    );
    NB8 X60Qx_6 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_4, X60Qx_5);
    if  ((!X60Qx_6)) {
      {
        goto X60QL_3;}}
    ;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_7 = asarray_1_dis5o5k5u1(inside_0.fld_1);
      NB8 X60Qx_8 = sharesMemory_0_bachjlq201(X60Qx_7, a_0.fld_1);
      if  (X60Qx_8) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_7);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_4);
          exc_0_sysvq0asl = X60QexitExc_2;
          goto X60QL_2;}}
      ;
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_7);}
    X60QL_3: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_4);}
  X60QL_2: ;
  NB8 failed_0 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_1;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_9 = to_0_bachjlq201(a_0.fld_1, IL64(1));
      if  (X60Qx_9.fld_0) {
        X60Qcode_1 = X60Qx_9.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_9);
        exc_0_sysvq0asl = X60QexitExc_3;
        goto X60Qexlab_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_10 = own_0_dis5o5k5u1(X60Qx_9.fld_1);
      if  (X60Qx_10.fld_0) {
        X60Qcode_1 = X60Qx_10.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_9);
        exc_0_sysvq0asl = X60QexitExc_4;
        goto X60Qexlab_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(X60Qx_10);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_9);}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_1 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_1 != NIM_NIL))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      NB8 X60Qxc_0;
      Rtti_0_sysvq0asl* X60QvtableTemp_0;
      if  (((void*)X60Qerr_1) == NIM_NIL) {
        X60Qxc_0 = NIM_TRUE;}
      else {
        X60QvtableTemp_0 = (*X60Qerr_1).d_00.Q.vt_00;
        NB8 X60Qxc_1;
        if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
          X60Qxc_1 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_1 = NIM_FALSE;}
        ;
        X60Qxc_0 = X60Qxc_1;}
      ;
      if  ((!X60Qxc_0)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        failed_0 = NIM_TRUE;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
        exc_0_sysvq0asl = X60QexitExc_5;
        return X60Qcode_1;}
      XC2QXB4Qce_2: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(X60Qerr_1);}}
  X60Qexend_1: ;
  if  ((!failed_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    if  ((!(((NI64)IL64(0)) == IL64(0)))) {
      {
        goto X60QL_12;}}
    ;
    if  ((!(((NI64)IL64(1)) == IL64(1)))) {
      {
        goto X60QL_12;}}
    ;
    {
      string_0_sysvq0asl X60Qx_13 = name_0_bachjlq201(IL64(0));
      NB8 X60Qx_14 = eqQ_21_sysvq0asl(X60Qx_13, (string_0_sysvq0asl){
        .bytes_0 = 1970299651ull, .more_0 = NIM_NIL}
      );
      if  ((!X60Qx_14)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qx_13);
          exc_0_sysvq0asl = X60QexitExc_6;
          goto X60QL_12;}}
      ;
      nimStrDestroy(X60Qx_13);}
    {
      string_0_sysvq0asl X60Qx_15 = name_0_bachjlq201(IL64(1));
      NB8 X60Qx_16 = eqQ_21_sysvq0asl(X60Qx_15, (string_0_sysvq0asl){
        .bytes_0 = 435677131780ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_16) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qx_15);
          exc_0_sysvq0asl = X60QexitExc_7;
          goto X60QL_11;}}
      ;
      nimStrDestroy(X60Qx_15);}
    X60QL_12: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_11: ;
  NI64 count_0 = IL64(0);
  {
    Backend_0_dis5o5k5u1 X60Qii_0 = IL64(0);
    {
      count_0 = ((NI64)(count_0 + IL64(1)));}
    if  (X60Qii_0 == IL64(2)) {
      {
        goto X60Qii_1;}}
    ;
    while  (NIM_TRUE) {
      X60Qii_0 = ((Backend_0_dis5o5k5u1)(X60Qii_0 + ((Backend_0_dis5o5k5u1)IL64(1))));
      {
        count_0 = ((NI64)(count_0 + IL64(1)));}
      if (!((!(X60Qii_0 == IL64(2))))) break;}
    X60Qii_1: ;}
  XC2QXB4Qlx_5: ;
  {
    if  ((!(IL64(3) <= count_0))) {
      {
        goto X60QL_18;}}
    ;
    if  ((!(((NI64)IL64(2)) == IL64(2)))) {
      {
        goto X60QL_18;}}
    ;
    {
      string_0_sysvq0asl X60Qx_19 = name_0_bachjlq201(IL64(2));
      NB8 X60Qx_20 = eqQ_21_sysvq0asl(X60Qx_19, (string_0_sysvq0asl){
        .bytes_0 = 133506581754885ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_20) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qx_19);
          exc_0_sysvq0asl = X60QexitExc_8;
          goto X60QL_17;}}
      ;
      nimStrDestroy(X60Qx_19);}
    X60QL_18: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_17: ;
  {
    NB8 X60Qx_23 = has_0_bachjlq201(IL64(2), IL64(1));
    if  ((!X60Qx_23)) {
      {
        goto X60QL_22;}}
    ;
    {
      NB8 X60Qx_24 = has_0_bachjlq201(IL64(2), IL64(2));
      if  ((!X60Qx_24)) {
        {
          goto X60QL_22;}}
      ;}
    {
      NB8 X60Qx_25 = has_0_bachjlq201(IL64(2), IL64(6));
      if  (X60Qx_25) {
        {
          goto X60QL_21;}}
      ;}
    X60QL_22: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_21: ;
  seq_0_Izimvvd1_ans73xenm X60Qx_26 = atQ_0_Iay5ndd_ask8eew22((X60Qt_0_IAarrayAfS64ZS3_ask8eew22){
    .a = {
      1.0, 2.0, 3.0}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_27 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_26));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm t_0 = asarray_1_Iun5roa1_tes0spfyb(X60Qx_27, IL64(10), IL64(2));
  if  (t_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_9;
    return t_0.fld_0;}
  ;
  {
    Backend_0_dis5o5k5u1 X60Qx_30 = backend_1_bachjlq201(t_0.fld_1);
    if  ((!(X60Qx_30 == IL64(2)))) {
      {
        goto X60QL_29;}}
    ;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0.fld_1);
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = plusQ_0_opeox9hqg(X60Qxc_2, X60Qxc_3);
      if  (X60Qx_31.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_31);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
        exc_0_sysvq0asl = X60QexitExc_10;
        return X60Qx_31.fld_0;}
      ;
      Backend_0_dis5o5k5u1 X60Qx_32 = backend_1_bachjlq201(X60Qx_31.fld_1);
      if  ((!(X60Qx_32 == IL64(2)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_31);
          exc_0_sysvq0asl = X60QexitExc_11;
          goto X60QL_29;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_31);}
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0.fld_1);
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_33 = plusQ_0_opeox9hqg(X60Qxc_4, X60Qxc_5);
      if  (X60Qx_33.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_33);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
        exc_0_sysvq0asl = X60QexitExc_12;
        return X60Qx_33.fld_0;}
      ;
      string_0_sysvq0asl X60Qx_34 = dollarQ_0_bachjlq201(X60Qx_33.fld_1);
      NB8 X60Qx_35 = eqQ_21_sysvq0asl(X60Qx_34, (string_0_sysvq0asl){
        .bytes_0 = 3756050674672098302ull, .more_0 = (&strlit_0_I17450744632681085851_teseezmkr1)}
      );
      if  (X60Qx_35) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qx_34);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_33);
          exc_0_sysvq0asl = X60QexitExc_13;
          goto X60QL_28;}}
      ;
      nimStrDestroy(X60Qx_34);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_33);}
    X60QL_29: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_28: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60Qx_36 = own_2_dis5o5k5u1(t_0.fld_1);
  if  (X60Qx_36.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_14;
    return X60Qx_36.fld_0;}
  ;
  if  ((!(X60Qx_36.fld_1.asked_0 == IL64(0)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_6 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_7 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_37 = plusQ_0_opeox9hqg(X60Qxc_6, X60Qxc_7);
  if  (X60Qx_37.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_15;
    return X60Qx_37.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60Qx_38 = own_2_dis5o5k5u1(X60Qx_37.fld_1);
  if  (X60Qx_38.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_16;
    return X60Qx_38.fld_0;}
  ;
  if  ((!(X60Qx_38.fld_1.asked_0 == IL64(1)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_39 = sum_0_funtz6gny(t_0.fld_1, NIM_FALSE);
  if  (X60Qx_39.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_17;
    return X60Qx_39.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60Qx_40 = own_2_dis5o5k5u1(X60Qx_39.fld_1);
  if  (X60Qx_40.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_18;
    return X60Qx_40.fld_0;}
  ;
  if  ((!(X60Qx_40.fld_1.asked_0 == IL64(1)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_41 = ___1_If4noih_ans73xenm(IL64(1), IL64(2));
  Index_0_braz3ue8c X60Qx_42 = toIndex_2_braz3ue8c(X60Qx_41);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_42}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_43 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_44 = index_0_braz3ue8c(t_0.fld_1, X60Qx_43);
  if  (X60Qx_44.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_19;
    return X60Qx_44.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60Qx_45 = own_2_dis5o5k5u1(X60Qx_44.fld_1);
  if  (X60Qx_45.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_20;
    return X60Qx_45.fld_0;}
  ;
  if  ((!(X60Qx_45.fld_1.asked_0 == IL64(1)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_46 = sum_0_funtz6gny(t_0.fld_1, NIM_FALSE);
  if  (X60Qx_46.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_21;
    return X60Qx_46.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60Qx_47 = own_2_dis5o5k5u1(X60Qx_46.fld_1);
  if  (X60Qx_47.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_22;
    return X60Qx_47.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_48 = mean_0_funtz6gny(t_0.fld_1, NIM_FALSE);
  if  (X60Qx_48.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_23;
    return X60Qx_48.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60Qx_49 = own_2_dis5o5k5u1(X60Qx_48.fld_1);
  if  (X60Qx_49.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_24;
    return X60Qx_49.fld_0;}
  ;
  if  ((!(X60Qx_47.fld_1.asked_0 < X60Qx_49.fld_1.asked_0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    NB8 failed_1 = NIM_FALSE;
    ErrorCode_0_sysvq0asl X60Qcode_2;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_8 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0.fld_1);
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_9 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0.fld_1);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_52 = plusQ_0_opeox9hqg(X60Qxc_8, X60Qxc_9);
        if  (X60Qx_52.fld_0) {
          X60Qcode_2 = X60Qx_52.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_52);
          exc_0_sysvq0asl = X60QexitExc_25;
          goto X60Qexlab_2;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_52);}}
    goto X60Qexend_3;
    X60Qexlab_2: ;
    {
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_2 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = NIM_NIL;
        if  ((!(X60Qerr_2 != NIM_NIL))) {
          goto XC2QXB4Qcl_9;}
        ;
        XC2QXB4Qcz_10: ;
        NB8 X60Qxc_10;
        Rtti_0_sysvq0asl* X60QvtableTemp_1;
        if  (((void*)X60Qerr_2) == NIM_NIL) {
          X60Qxc_10 = NIM_TRUE;}
        else {
          X60QvtableTemp_1 = (*X60Qerr_2).d_00.Q.vt_00;
          NB8 X60Qxc_11;
          if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
            X60Qxc_11 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
          else {
            X60Qxc_11 = NIM_FALSE;}
          ;
          X60Qxc_10 = X60Qxc_11;}
        ;
        if  ((!X60Qxc_10)) {
          goto XC2QXB4Qcl_9;}
        ;
        XC2QXB4Qct_7: ;
        {
          failed_1 = NIM_TRUE;}
        goto XC2QXB4Qce_8;
        XC2QXB4Qcl_9: ;
        {
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
          exc_0_sysvq0asl = X60Qerr_2;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
          exc_0_sysvq0asl = X60QexitExc_26;
          return X60Qcode_2;}
        XC2QXB4Qce_8: ;
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(X60Qerr_2);}}
    X60Qexend_3: ;
    if  ((!failed_1)) {
      {
        goto X60QL_51;}}
    ;
    {
      NB8 failed_2 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_3;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60Qx_53 = own_2_dis5o5k5u1(a_0.fld_1);
          if  (X60Qx_53.fld_0) {
            X60Qcode_3 = X60Qx_53.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_53);
            exc_0_sysvq0asl = X60QexitExc_27;
            goto X60Qexlab_4;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_53);}}
      goto X60Qexend_5;
      X60Qexlab_4: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_3 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_3 != NIM_NIL))) {
            goto XC2QXB4Qcl_13;}
          ;
          XC2QXB4Qcz_14: ;
          NB8 X60Qxc_12;
          Rtti_0_sysvq0asl* X60QvtableTemp_2;
          if  (((void*)X60Qerr_3) == NIM_NIL) {
            X60Qxc_12 = NIM_TRUE;}
          else {
            X60QvtableTemp_2 = (*X60Qerr_3).d_00.Q.vt_00;
            NB8 X60Qxc_13;
            if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
              X60Qxc_13 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_13 = NIM_FALSE;}
            ;
            X60Qxc_12 = X60Qxc_13;}
          ;
          if  ((!X60Qxc_12)) {
            goto XC2QXB4Qcl_13;}
          ;
          XC2QXB4Qct_11: ;
          {
            failed_2 = NIM_TRUE;}
          goto XC2QXB4Qce_12;
          XC2QXB4Qcl_13: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_3;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
            exc_0_sysvq0asl = X60QexitExc_28;
            return X60Qcode_3;}
          XC2QXB4Qce_12: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(X60Qerr_3);}}
      X60Qexend_5: ;
      if  (failed_2) {
        {
          goto X60QL_50;}}
      ;}
    X60QL_51: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_50: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_56 = to_0_bachjlq201(a_0.fld_1, IL64(2));
    if  (X60Qx_56.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_56);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
      exc_0_sysvq0asl = X60QexitExc_29;
      return X60Qx_56.fld_0;}
    ;
    Backend_0_dis5o5k5u1 X60Qx_57 = backend_1_bachjlq201(X60Qx_56.fld_1);
    if  ((!(X60Qx_57 == IL64(2)))) {
      {
        goto X60QL_55;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_58 = sum_0_funtz6gny(t_0.fld_1, NIM_FALSE);
      if  (X60Qx_58.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
        exc_0_sysvq0asl = X60QexitExc_30;
        return X60Qx_58.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_59 = to_0_bachjlq201(X60Qx_58.fld_1, IL64(0));
      if  (X60Qx_59.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_59);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
        exc_0_sysvq0asl = X60QexitExc_31;
        return X60Qx_59.fld_0;}
      ;
      seq_0_Iotb7mc_alg6wab0a X60Qx_60 = newSeq_1_Ifq0odo1X60Qbody_0_teseezmkr1(IL64(0));
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_61 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_60));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_62 = item_0_bachjlq201(X60Qx_59.fld_1, X60Qx_61);
      if  (X60Qx_62.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_60);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_59);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
        exc_0_sysvq0asl = X60QexitExc_32;
        return X60Qx_62.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_63 = toFloat_0_scaaox7jj((&X60Qx_62.fld_1));
      if  (X60Qx_63.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_60);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_59);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
        exc_0_sysvq0asl = X60QexitExc_33;
        return X60Qx_63.fld_0;}
      ;
      if  (X60Qx_63.fld_1 == 6.0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_60);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_59);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_58);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_56);
          exc_0_sysvq0asl = X60QexitExc_34;
          goto X60QL_54;}}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_60);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_59);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_58);}
    X60QL_55: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_56);}
  X60QL_54: ;
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_64 = ___1_If4noih_ans73xenm(IL64(0), IL64(1));
  Index_0_braz3ue8c X60Qx_65 = toIndex_2_braz3ue8c(X60Qx_64);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_65}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_66 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_67 = index_0_braz3ue8c(t_0.fld_1, X60Qx_66);
  if  (X60Qx_67.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_67);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_65));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_35;
    return X60Qx_67.fld_0;}
  ;
  NB8 X60Qx_68 = sharesMemory_0_bachjlq201(X60Qx_67.fld_1, t_0.fld_1);
  if  ((!X60Qx_68)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm w_0 = copy_0_bachjlq201(t_0.fld_1);
  if  (w_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(w_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_67);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_65));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_36;
    return w_0.fld_0;}
  ;
  Index_0_braz3ue8c X60Qx_69 = toIndex_0_braz3ue8c(IL64(0));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_69}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_70 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
  ErrorCode_0_sysvq0asl X60QcanRaise_6 = assign_1_braz3ue8c(w_0.fld_1, X60Qx_70, 7.0);
  if  (X60QcanRaise_6) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_69));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(w_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_67);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_65));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_37;
    return X60QcanRaise_6;}
  ;
  {
    string_0_sysvq0asl X60Qx_73 = dollarQ_0_bachjlq201(w_0.fld_1);
    NB8 X60Qx_74 = eqQ_21_sysvq0asl(X60Qx_73, (string_0_sysvq0asl){
      .bytes_0 = 3611935486596570110ull, .more_0 = (&strlit_0_I15675770895620891229_teseezmkr1)}
    );
    if  ((!X60Qx_74)) {
      {
        goto X60QL_72;}}
    ;
    {
      string_0_sysvq0asl X60Qx_75 = dollarQ_0_bachjlq201(t_0.fld_1);
      NB8 X60Qx_76 = eqQ_21_sysvq0asl(X60Qx_75, (string_0_sysvq0asl){
        .bytes_0 = 3611935486596176894ull, .more_0 = (&strlit_0_I15836302780920647903_teseezmkr1)}
      );
      if  (X60Qx_76) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qx_75);
          nimStrDestroy(X60Qx_73);
          exc_0_sysvq0asl = X60QexitExc_38;
          goto X60QL_71;}}
      ;
      nimStrDestroy(X60Qx_75);}
    X60QL_72: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    nimStrDestroy(X60Qx_73);}
  X60QL_71: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_69));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(w_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_67);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_65));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_49);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_48);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_47);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_46);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_45);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_44);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_42));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_40);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_39);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_38);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qx_37);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qx_36);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(t_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_26);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(inside_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(a_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
  exc_0_sysvq0asl = X60QexitExc_39;
  return IL64(0);}
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_teseezmkr1(NI64 sizeX60Qb_3){
  seq_0_Iotb7mc_alg6wab0a result_19;
  if  (sizeX60Qb_3 == IL64(0)) {
    result_19 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_3, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(sizeX60Qb_3);
    void* X60Qx_84 = alloc_1_sysvq0asl(memSize_0);
    result_19 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_3, .data_0 = ((NI64*)X60Qx_84)}
    ;
    if  ((!(result_19.data_0 == NIM_NIL))) {
      NI64 i_4 = IL64(0);
      if  (i_4 < sizeX60Qb_3) {
        while  (NIM_TRUE) {
          result_19.data_0[i_4] = ((NI64)IL64(0));
          i_4 = ((NI64)(i_4 + IL64(1)));
          if (!(i_4 < sizeX60Qb_3)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_19.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_19;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_242 = dest_0.fld_1;
    {
      if  (destX60Qh_242) {
        NB8 X60QxX60Qh_243 = arcDec_0_sysvq0asl((&(*destX60Qh_242).r_00));
        if  (X60QxX60Qh_243) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_242).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_242);}
        ;}
      ;
      returnLabelX60Qh_244: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_teseezmkr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 dest_0){
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_245 = dest_0.fld_1;
    {
      if  (destX60Qh_245) {
        NB8 X60QxX60Qh_246 = arcDec_0_sysvq0asl((&(*destX60Qh_245).r_00));
        if  (X60QxX60Qh_246) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_245).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_245);}
        ;}
      ;
      returnLabelX60Qh_247: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      Exception_0_sysvq0asl* X60QvtableTemp_3 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_3).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_3)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teseezmkr1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_teseezmkr1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 dest_0){
  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(dest_0.fld_1);}
N_NOINLINE void X60Qini_0_teseezmkr1(void){
  if (X60QiniGuard_0_teseezmkr1){
    return;}
  X60QiniGuard_0_teseezmkr1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  ErrorCode_0_sysvq0asl X60Qcode_4;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_teseezmkr1();
      if  (X60QcanRaise_2) {
        X60Qcode_4 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_4 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_4);
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((*e_0).d_00.Q.msg_0);}}
      ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teseezmkr1(X60Qerr_4);}}
  X60Qexend_1: ;}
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
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3){
  HSlice_0_I6e0t4q1_ans73xenm result_25;
  result_25 = (HSlice_0_I6e0t4q1_ans73xenm){
    .a_0 = a_13, .b_0 = b_3}
  ;
  return result_25;}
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
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_21;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_6, sizeof(NI64), &X60QconstRefTemp_0);
  result_21 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_6))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_21 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_21;}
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
