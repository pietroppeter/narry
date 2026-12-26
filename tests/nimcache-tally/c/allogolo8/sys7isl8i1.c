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
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct Place_0_sys7isl8i1{
  NF64* x_0;
  NI64 o_0;
  NI64 s_0;}
Place_0_sys7isl8i1;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct Grid_0_fac3w2uql{
  NI64 rows_0;
  NI64 cols_0;
  NI64 w_0;
  seq_0_Izimvvd1_ans73xenm at_0;}
Grid_0_fac3w2uql;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct Triangles_0_sys7isl8i1{
  Grid_0_fac3w2uql t_0;
  seq_0_Iotb7mc_alg6wab0a order_0;
  NB8 odd_0;
  NB8 broken_0;}
Triangles_0_sys7isl8i1;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  Triangles_0_sys7isl8i1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  Grid_0_fac3w2uql fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_sys7isl8i1(NI64 sizeX60Qb_3);
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_sys7isl8i1(seq_0_Izimvvd1_ans73xenm* sX60Qb_13, NI64 iX60Qb_6);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_sys7isl8i1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline void addTimes_0_fac3w2uql(NF64* y_0, NI64 yo_0, NF64* x_0, NI64 xo_0, NI64 n_1, NI64 w_2, NF64 re_0, NF64 im_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern Values_0_val65rcmq1 emptyValues_0_val65rcmq1(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_1);
static inline seq_0_Izimvvd1_ans73xenm unwritten_0_Iyuaeze1_cpuy20tdr1(NI64 n_27, NB8 zeros_3);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matmul_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_33, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_33);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
static inline NF64* rowOf_0_Iorj5i8_deceqey121(seq_0_Izimvvd1_ans73xenm s_43);
static inline void along_0_fac3w2uql(NF64* x_1, NI64 xo_1, NF64* y_1, NI64 yo_1, NI64 n_2, NI64 w_3, NB8 conjugate_1, NF64* re_1, NF64* im_1);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
extern void eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern void eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0);
extern Grid_0_fac3w2uql copied_0_fac3w2uql(Grid_0_fac3w2uql* a_0);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
extern Grid_0_fac3w2uql newGrid_0_fac3w2uql(NI64 rows_0, NI64 cols_0, NI64 w_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern LongString_0_sysvq0asl const strlit_0_I18379272799612419387_alg6wab0a;
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
static inline Place_0_sys7isl8i1 at_0_sys7isl8i1(Place_0_sys7isl8i1 p_0, NI64 r_0, NI64 c_0, NI64 w_0){
  Place_0_sys7isl8i1 result_0;
  result_0 = (Place_0_sys7isl8i1){
    .x_0 = p_0.x_0, .o_0 = ((NI64)(((NI64)(p_0.o_0 + ((NI64)(r_0 * p_0.s_0)))) + ((NI64)(c_0 * w_0)))), .s_0 = p_0.s_0}
  ;
  return result_0;}
Place_0_sys7isl8i1 whole_0_sys7isl8i1(Grid_0_fac3w2uql* a_0){
  Place_0_sys7isl8i1 result_1;
  NF64* X60Qx_0;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_1 = (&(*a_0).at_0);
    {
      NI64 X60QxX60Qh_4;
      {
        {
          X60QxX60Qh_4 = (*sX60Qh_1).len_0;
          returnLabelX60Qh_9: ;}}
      if  (X60QxX60Qh_4 == IL64(0)) {
        {
          X60Qx_0 = ((NF64*)((NI64)IL64(8)));}}
      else {
        {
          NF64* X60QxX60Qh_5;
          {
            {
              X60QxX60Qh_5 = (&(*(&(*sX60Qh_1))).data_0[IL64(0)]);
              returnLabelX60Qh_13: ;}}
          X60Qx_0 = ((NF64*)(&(*X60QxX60Qh_5)));}}
      ;
      returnLabelX60Qh_6: ;}}
  result_1 = (Place_0_sys7isl8i1){
    .x_0 = X60Qx_0, .o_0 = IL64(0), .s_0 = ((NI64)((*a_0).cols_0 * (*a_0).w_0))}
  ;
  return result_1;}
static inline void over_0_sys7isl8i1(NF64* re_0, NF64* im_0, NF64 pr_0, NF64 pi_0, NI64 w_1){
  if  (w_1 == IL64(1)) {
    {
      (*re_0) = ((NF64)((*re_0) / pr_0));}}
  else {
    {
      NF64 X60Qx_1 = abs_1_sysvq0asl(pi_0);
      NF64 X60Qx_2 = abs_1_sysvq0asl(pr_0);
      if  (X60Qx_1 <= X60Qx_2) {
        {
          NF64 t_1 = ((NF64)(pi_0 / pr_0));
          NF64 d_0 = ((NF64)(pr_0 + ((NF64)(pi_0 * t_1))));
          NF64 a_5 = ((NF64)(((NF64)((*re_0) + ((NF64)((*im_0) * t_1)))) / d_0));
          (*im_0) = ((NF64)(((NF64)((*im_0) - ((NF64)((*re_0) * t_1)))) / d_0));
          (*re_0) = a_5;}}
      else {
        {
          NF64 t_2 = ((NF64)(pr_0 / pi_0));
          NF64 d_1 = ((NF64)(((NF64)(pr_0 * t_2)) + pi_0));
          NF64 a_6 = ((NF64)(((NF64)(((NF64)((*re_0) * t_2)) + (*im_0))) / d_1));
          (*im_0) = ((NF64)(((NF64)(((NF64)((*im_0) * t_2)) - (*re_0))) / d_1));
          (*re_0) = a_6;}}
      ;}}
  ;}
void rowOver_0_sys7isl8i1(Place_0_sys7isl8i1 b_0, NI64 r_1, NI64 m_0, Place_0_sys7isl8i1 p_1, NI64 c_1, NI64 w_2){
  NI64 q_0 = ((NI64)(((NI64)(p_1.o_0 + ((NI64)(c_1 * p_1.s_0)))) + ((NI64)(c_1 * w_2))));
  NF64 pr_1 = p_1.x_0[q_0];
  NI64 start_0 = ((NI64)(b_0.o_0 + ((NI64)(r_1 * b_0.s_0))));
  NI64 k_0 = start_0;
  if  (w_2 == IL64(1)) {
    {
      if  (k_0 < ((NI64)(start_0 + m_0))) {
        while  (NIM_TRUE) {
          {
            b_0.x_0[k_0] = ((NF64)(b_0.x_0[k_0] / pr_1));
            k_0 = ((NI64)(k_0 + IL64(1)));}
          if (!(k_0 < ((NI64)(start_0 + m_0)))) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  else {
    {
      NF64 pi_1 = p_1.x_0[((NI64)(q_0 + IL64(1)))];
      if  (k_0 < ((NI64)(start_0 + ((NI64)(IL64(2) * m_0))))) {
        while  (NIM_TRUE) {
          {
            NF64 re_2 = b_0.x_0[k_0];
            NF64 im_2 = b_0.x_0[((NI64)(k_0 + IL64(1)))];
            over_0_sys7isl8i1((&re_2), (&im_2), pr_1, pi_1, w_2);
            b_0.x_0[k_0] = re_2;
            b_0.x_0[((NI64)(k_0 + IL64(1)))] = im_2;
            k_0 = ((NI64)(k_0 + IL64(2)));}
          if (!(k_0 < ((NI64)(start_0 + ((NI64)(IL64(2) * m_0)))))) break;}}
      ;
      XC2QXB4Qlx_3: ;}}
  ;}
ErrorCode_0_sysvq0asl minusProduct_0_sys7isl8i1(Place_0_sys7isl8i1 z_0, Place_0_sys7isl8i1 x_0, Place_0_sys7isl8i1 y_0, NI64 rows_0, NI64 steps_0, NI64 cols_0, NI64 w_3){
  if  (rows_0 == IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  (steps_0 == IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(cols_0 == IL64(0)))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    return IL64(0);}
  XC2QXB4Qce_2: ;
  if  (((NI64)(((NI64)(((NI64)(((NI64)(rows_0 * steps_0)) * cols_0)) * w_3)) * w_3)) < ((NI64)IL64(20000))) {
    {
      NI64 r_2 = IL64(0);
      if  (r_2 < rows_0) {
        while  (NIM_TRUE) {
          {
            NI64 k_1 = IL64(0);
            if  (k_1 < steps_0) {
              while  (NIM_TRUE) {
                {
                  NI64 q_1 = ((NI64)(((NI64)(x_0.o_0 + ((NI64)(r_2 * x_0.s_0)))) + ((NI64)(k_1 * w_3))));
                  NF64 X60Qx_3;
                  if  (w_3 == IL64(2)) {
                    {
                      X60Qx_3 = ((NF64)- x_0.x_0[((NI64)(q_1 + IL64(1)))]);}}
                  else {
                    {
                      X60Qx_3 = 0.0;}}
                  ;
                  addTimes_0_fac3w2uql(z_0.x_0, ((NI64)(z_0.o_0 + ((NI64)(r_2 * z_0.s_0)))), y_0.x_0, ((NI64)(y_0.o_0 + ((NI64)(k_1 * y_0.s_0)))), ((NI64)(cols_0 * w_3)), w_3, ((NF64)- x_0.x_0[q_1]), X60Qx_3);
                  k_1 = ((NI64)(k_1 + IL64(1)));}
                if (!(k_1 < steps_0)) break;}}
            ;
            XC2QXB4Qlx_7: ;
            r_2 = ((NI64)(r_2 + IL64(1)));}
          if (!(r_2 < rows_0)) break;}}
      ;
      XC2QXB4Qlx_5: ;
      return IL64(0);}}
  ;
  NI64 inner_0 = ((NI64)(steps_0 * w_3));
  NI64 wide_0 = ((NI64)(cols_0 * w_3));
  seq_0_Iotb7mc_alg6wab0a X60Qx_4 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      rows_0, inner_0}}
  );
  Values_0_val65rcmq1 left_0 = emptyValues_0_val65rcmq1(IL64(10), X60Qx_4);
  seq_0_Izimvvd1_ans73xenm X60Qx_5 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)(rows_0 * inner_0)), NIM_FALSE);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_0 = (&left_0.f_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_0));
  (*X60Qlhs_0) = X60Qx_5;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_5));
  seq_0_Iotb7mc_alg6wab0a X60Qx_6 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      inner_0, wide_0}}
  );
  Values_0_val65rcmq1 right_0 = emptyValues_0_val65rcmq1(IL64(10), X60Qx_6);
  seq_0_Izimvvd1_ans73xenm X60Qx_7 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)(inner_0 * wide_0)), NIM_FALSE);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_1 = (&right_0.f_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_1));
  (*X60Qlhs_1) = X60Qx_7;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_7));
  NF64* a_8 = rowToWrite_0_I89wz3t_cpuy20tdr1((&left_0.f_0));
  NF64* b_6 = rowToWrite_0_I89wz3t_cpuy20tdr1((&right_0.f_0));
  NI64 r_3 = IL64(0);
  if  (r_3 < rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 source_0 = ((NI64)(x_0.o_0 + ((NI64)(r_3 * x_0.s_0))));
        NI64 c_2 = IL64(0);
        if  (c_2 < inner_0) {
          while  (NIM_TRUE) {
            {
              a_8[((NI64)(((NI64)(r_3 * inner_0)) + c_2))] = x_0.x_0[((NI64)(source_0 + c_2))];
              c_2 = ((NI64)(c_2 + IL64(1)));}
            if (!(c_2 < inner_0)) break;}}
        ;
        XC2QXB4Qlx_11: ;
        r_3 = ((NI64)(r_3 + IL64(1)));}
      if (!(r_3 < rows_0)) break;}}
  ;
  XC2QXB4Qlx_9: ;
  NI64 k_2 = IL64(0);
  if  (k_2 < steps_0) {
    while  (NIM_TRUE) {
      {
        NI64 source_1 = ((NI64)(y_0.o_0 + ((NI64)(k_2 * y_0.s_0))));
        NI64 to_0 = ((NI64)(((NI64)(k_2 * w_3)) * wide_0));
        NI64 c_3 = IL64(0);
        if  (c_3 < wide_0) {
          while  (NIM_TRUE) {
            {
              b_6[((NI64)(to_0 + c_3))] = y_0.x_0[((NI64)(source_1 + c_3))];
              c_3 = ((NI64)(c_3 + IL64(1)));}
            if (!(c_3 < wide_0)) break;}}
        ;
        XC2QXB4Qlx_15: ;
        if  (w_3 == IL64(2)) {
          {
            c_3 = IL64(0);
            if  (c_3 < wide_0) {
              while  (NIM_TRUE) {
                {
                  b_6[((NI64)(((NI64)(to_0 + wide_0)) + c_3))] = ((NF64)- y_0.x_0[((NI64)(((NI64)(source_1 + c_3)) + IL64(1)))]);
                  b_6[((NI64)(((NI64)(((NI64)(to_0 + wide_0)) + c_3)) + IL64(1)))] = y_0.x_0[((NI64)(source_1 + c_3))];
                  c_3 = ((NI64)(c_3 + IL64(2)));}
                if (!(c_3 < wide_0)) break;}}
            ;
            XC2QXB4Qlx_17: ;}}
        ;
        k_2 = ((NI64)(k_2 + IL64(1)));}
      if (!(k_2 < steps_0)) break;}}
  ;
  XC2QXB4Qlx_13: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_8 = newSeqUninit_0_I7whkjh1X60Qbody_0_sys7isl8i1(IL64(0));
  Values_0_val65rcmq1 made_0 = emptyValues_0_val65rcmq1(IL64(10), X60Qx_8);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_9 = asarray_0_bachjlq201((&left_0), IL64(0));
  if  (X60Qx_9.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_9);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&made_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_7);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&right_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_6);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_5);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&left_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_0;
    return X60Qx_9.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_10 = asarray_0_bachjlq201((&right_0), IL64(0));
  if  (X60Qx_10.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_9);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&made_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_7);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&right_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_6);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_5);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&left_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_1;
    return X60Qx_10.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_11 = matmul_0_funtz6gny(X60Qx_9.fld_1, X60Qx_10.fld_1);
  if  (X60Qx_11.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_11);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_9);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&made_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_7);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&right_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_6);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_5);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&left_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_2;
    return X60Qx_11.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0 = values_1_bachjlq201(X60Qx_11.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_sys7isl8i1((&X60QcanRaise_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_11);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_9);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&made_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_7);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&right_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_6);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_5);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&left_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_3;
    return X60QcanRaise_0.fld_0;}
  ;
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&made_0));
  made_0 = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
  NF64* p_2 = rowOf_0_Iorj5i8_deceqey121(made_0.f_0);
  r_3 = IL64(0);
  if  (r_3 < rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 to_1 = ((NI64)(z_0.o_0 + ((NI64)(r_3 * z_0.s_0))));
        NI64 c_4 = IL64(0);
        if  (c_4 < wide_0) {
          while  (NIM_TRUE) {
            {
              z_0.x_0[((NI64)(to_1 + c_4))] = ((NF64)(z_0.x_0[((NI64)(to_1 + c_4))] - p_2[((NI64)(((NI64)(r_3 * wide_0)) + c_4))]));
              c_4 = ((NI64)(c_4 + IL64(1)));}
            if (!(c_4 < wide_0)) break;}}
        ;
        XC2QXB4Qlx_21: ;
        r_3 = ((NI64)(r_3 + IL64(1)));}
      if (!(r_3 < rows_0)) break;}}
  ;
  XC2QXB4Qlx_19: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_sys7isl8i1((&X60QcanRaise_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_11);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_10);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qx_9);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&made_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_7);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&right_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_6);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_5);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&left_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_4);
  exc_0_sysvq0asl = X60QexitExc_4;
  return IL64(0);}
void downOne_0_sys7isl8i1(Place_0_sys7isl8i1 l_0, Place_0_sys7isl8i1 b_1, NI64 n_0, NI64 w_4, NB8 ones_0){
  NI64 r_4 = IL64(0);
  if  (r_4 < n_0) {
    while  (NIM_TRUE) {
      {
        NF64 re_3 = 0.0;
        NF64 im_3 = 0.0;
        along_0_fac3w2uql(l_0.x_0, ((NI64)(l_0.o_0 + ((NI64)(r_4 * l_0.s_0)))), b_1.x_0, b_1.o_0, ((NI64)(r_4 * w_4)), w_4, NIM_FALSE, (&re_3), (&im_3));
        b_1.x_0[((NI64)(b_1.o_0 + ((NI64)(r_4 * w_4))))] = ((NF64)(b_1.x_0[((NI64)(b_1.o_0 + ((NI64)(r_4 * w_4))))] - re_3));
        if  (w_4 == IL64(2)) {
          {
            b_1.x_0[((NI64)(((NI64)(b_1.o_0 + ((NI64)(r_4 * w_4)))) + IL64(1)))] = ((NF64)(b_1.x_0[((NI64)(((NI64)(b_1.o_0 + ((NI64)(r_4 * w_4)))) + IL64(1)))] - im_3));}}
        ;
        if  ((!ones_0)) {
          {
            rowOver_0_sys7isl8i1(b_1, r_4, IL64(1), l_0, r_4, w_4);}}
        ;
        r_4 = ((NI64)(r_4 + IL64(1)));}
      if (!(r_4 < n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
ErrorCode_0_sysvq0asl down_0_sys7isl8i1(Place_0_sys7isl8i1 l_1, Place_0_sys7isl8i1 b_2, NI64 n_1, NI64 m_1, NI64 w_5, NB8 ones_1){
  if  ((!(m_1 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(b_2.s_0 == w_5))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    downOne_0_sys7isl8i1(l_1, b_2, n_1, w_5, ones_1);}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  (n_1 <= ((NI64)IL64(16))) {
      {
        NI64 r_5 = IL64(0);
        if  (r_5 < n_1) {
          while  (NIM_TRUE) {
            {
              NI64 k_3 = IL64(0);
              if  (k_3 < r_5) {
                while  (NIM_TRUE) {
                  {
                    NI64 q_2 = ((NI64)(((NI64)(l_1.o_0 + ((NI64)(r_5 * l_1.s_0)))) + ((NI64)(k_3 * w_5))));
                    NF64 X60Qx_12;
                    if  (w_5 == IL64(2)) {
                      {
                        X60Qx_12 = ((NF64)- l_1.x_0[((NI64)(q_2 + IL64(1)))]);}}
                    else {
                      {
                        X60Qx_12 = 0.0;}}
                    ;
                    addTimes_0_fac3w2uql(b_2.x_0, ((NI64)(b_2.o_0 + ((NI64)(r_5 * b_2.s_0)))), b_2.x_0, ((NI64)(b_2.o_0 + ((NI64)(k_3 * b_2.s_0)))), ((NI64)(m_1 * w_5)), w_5, ((NF64)- l_1.x_0[q_2]), X60Qx_12);
                    k_3 = ((NI64)(k_3 + IL64(1)));}
                  if (!(k_3 < r_5)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  ((!ones_1)) {
                {
                  rowOver_0_sys7isl8i1(b_2, r_5, m_1, l_1, r_5, w_5);}}
              ;
              r_5 = ((NI64)(r_5 + IL64(1)));}
            if (!(r_5 < n_1)) break;}}
        ;
        XC2QXB4Qlx_5: ;}}
    else {
      {
        NI64 h_0 = ((NI64)(n_1 / IL64(2)));
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = down_0_sys7isl8i1(l_1, b_2, h_0, m_1, w_5, ones_1);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        Place_0_sys7isl8i1 X60Qx_13 = at_0_sys7isl8i1(b_2, h_0, IL64(0), w_5);
        Place_0_sys7isl8i1 X60Qx_14 = at_0_sys7isl8i1(l_1, h_0, IL64(0), w_5);
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = minusProduct_0_sys7isl8i1(X60Qx_13, X60Qx_14, b_2, ((NI64)(n_1 - h_0)), h_0, m_1, w_5);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        Place_0_sys7isl8i1 X60Qx_15 = at_0_sys7isl8i1(l_1, h_0, h_0, w_5);
        Place_0_sys7isl8i1 X60Qx_16 = at_0_sys7isl8i1(b_2, h_0, IL64(0), w_5);
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = down_0_sys7isl8i1(X60Qx_15, X60Qx_16, ((NI64)(n_1 - h_0)), m_1, w_5, ones_1);
        if  (X60QcanRaise_2) {
          return X60QcanRaise_2;}
        ;}}
    ;}
  XC2QXB4Qce_2: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl up_0_sys7isl8i1(Place_0_sys7isl8i1 u_0, Place_0_sys7isl8i1 b_3, NI64 n_2, NI64 m_2, NI64 w_6, NB8 ones_2){
  if  (n_2 <= ((NI64)IL64(16))) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(m_2 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_5: ;
  if  ((!(b_3.s_0 == w_6))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    NI64 r_6 = ((NI64)(n_2 - IL64(1)));
    if  (IL64(0) <= r_6) {
      while  (NIM_TRUE) {
        {
          if  ((!(m_2 == IL64(1)))) {
            goto XC2QXB4Qcl_10;}
          ;
          XC2QXB4Qcz_11: ;
          if  ((!(b_3.s_0 == w_6))) {
            goto XC2QXB4Qcl_10;}
          ;
          XC2QXB4Qct_8: ;
          {
            NF64 re_4 = 0.0;
            NF64 im_4 = 0.0;
            along_0_fac3w2uql(u_0.x_0, ((NI64)(((NI64)(u_0.o_0 + ((NI64)(r_6 * u_0.s_0)))) + ((NI64)(((NI64)(r_6 + IL64(1))) * w_6)))), b_3.x_0, ((NI64)(b_3.o_0 + ((NI64)(((NI64)(r_6 + IL64(1))) * w_6)))), ((NI64)(((NI64)(((NI64)(n_2 - r_6)) - IL64(1))) * w_6)), w_6, NIM_FALSE, (&re_4), (&im_4));
            b_3.x_0[((NI64)(b_3.o_0 + ((NI64)(r_6 * w_6))))] = ((NF64)(b_3.x_0[((NI64)(b_3.o_0 + ((NI64)(r_6 * w_6))))] - re_4));
            if  (w_6 == IL64(2)) {
              {
                b_3.x_0[((NI64)(((NI64)(b_3.o_0 + ((NI64)(r_6 * w_6)))) + IL64(1)))] = ((NF64)(b_3.x_0[((NI64)(((NI64)(b_3.o_0 + ((NI64)(r_6 * w_6)))) + IL64(1)))] - im_4));}}
            ;}
          goto XC2QXB4Qce_9;
          XC2QXB4Qcl_10: ;
          {
            NI64 k_4 = ((NI64)(r_6 + IL64(1)));
            if  (k_4 < n_2) {
              while  (NIM_TRUE) {
                {
                  NI64 q_3 = ((NI64)(((NI64)(u_0.o_0 + ((NI64)(r_6 * u_0.s_0)))) + ((NI64)(k_4 * w_6))));
                  NF64 X60Qx_17;
                  if  (w_6 == IL64(2)) {
                    {
                      X60Qx_17 = ((NF64)- u_0.x_0[((NI64)(q_3 + IL64(1)))]);}}
                  else {
                    {
                      X60Qx_17 = 0.0;}}
                  ;
                  addTimes_0_fac3w2uql(b_3.x_0, ((NI64)(b_3.o_0 + ((NI64)(r_6 * b_3.s_0)))), b_3.x_0, ((NI64)(b_3.o_0 + ((NI64)(k_4 * b_3.s_0)))), ((NI64)(m_2 * w_6)), w_6, ((NF64)- u_0.x_0[q_3]), X60Qx_17);
                  k_4 = ((NI64)(k_4 + IL64(1)));}
                if (!(k_4 < n_2)) break;}}
            ;
            XC2QXB4Qlx_12: ;}
          XC2QXB4Qce_9: ;
          if  ((!ones_2)) {
            {
              rowOver_0_sys7isl8i1(b_3, r_6, m_2, u_0, r_6, w_6);}}
          ;
          r_6 = ((NI64)(r_6 - IL64(1)));}
        if (!(IL64(0) <= r_6)) break;}}
    ;
    XC2QXB4Qlx_6: ;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    NI64 h_1 = ((NI64)(n_2 / IL64(2)));
    Place_0_sys7isl8i1 X60Qx_18 = at_0_sys7isl8i1(u_0, h_1, h_1, w_6);
    Place_0_sys7isl8i1 X60Qx_19 = at_0_sys7isl8i1(b_3, h_1, IL64(0), w_6);
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = up_0_sys7isl8i1(X60Qx_18, X60Qx_19, ((NI64)(n_2 - h_1)), m_2, w_6, ones_2);
    if  (X60QcanRaise_0) {
      return X60QcanRaise_0;}
    ;
    Place_0_sys7isl8i1 X60Qx_20 = at_0_sys7isl8i1(u_0, IL64(0), h_1, w_6);
    Place_0_sys7isl8i1 X60Qx_21 = at_0_sys7isl8i1(b_3, h_1, IL64(0), w_6);
    ErrorCode_0_sysvq0asl X60QcanRaise_1 = minusProduct_0_sys7isl8i1(b_3, X60Qx_20, X60Qx_21, h_1, ((NI64)(n_2 - h_1)), m_2, w_6);
    if  (X60QcanRaise_1) {
      return X60QcanRaise_1;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_2 = up_0_sys7isl8i1(u_0, b_3, h_1, m_2, w_6, ones_2);
    if  (X60QcanRaise_2) {
      return X60QcanRaise_2;}
    ;}
  XC2QXB4Qce_2: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl substituted_0_sys7isl8i1(Grid_0_fac3w2uql* t_0, Grid_0_fac3w2uql* b_4, NB8 lower_0, NB8 ones_3){
  Place_0_sys7isl8i1 p_3;
  {
    {
      NF64* X60QxX60Qh_16;
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_18 = (&(*t_0).at_0);
        {
          NI64 X60QxX60Qh_21;
          {
            {
              X60QxX60Qh_21 = (*sX60Qh_18).len_0;
              returnLabelX60Qh_26: ;}}
          if  (X60QxX60Qh_21 == IL64(0)) {
            {
              X60QxX60Qh_16 = ((NF64*)((NI64)IL64(8)));}}
          else {
            {
              NF64* X60QxX60Qh_22;
              {
                {
                  X60QxX60Qh_22 = (&(*(&(*sX60Qh_18))).data_0[IL64(0)]);
                  returnLabelX60Qh_30: ;}}
              X60QxX60Qh_16 = ((NF64*)(&(*X60QxX60Qh_22)));}}
          ;
          returnLabelX60Qh_23: ;}}
      p_3 = (Place_0_sys7isl8i1){
        .x_0 = X60QxX60Qh_16, .o_0 = IL64(0), .s_0 = ((NI64)((*t_0).cols_0 * (*t_0).w_0))}
      ;
      returnLabelX60Qh_17: ;}}
  Place_0_sys7isl8i1 z_1;
  {
    {
      NF64* X60QxX60Qh_33;
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_35 = (&(*b_4).at_0);
        {
          NI64 X60QxX60Qh_38;
          {
            {
              X60QxX60Qh_38 = (*sX60Qh_35).len_0;
              returnLabelX60Qh_43: ;}}
          if  (X60QxX60Qh_38 == IL64(0)) {
            {
              X60QxX60Qh_33 = ((NF64*)((NI64)IL64(8)));}}
          else {
            {
              NF64* X60QxX60Qh_39;
              {
                {
                  X60QxX60Qh_39 = (&(*(&(*sX60Qh_35))).data_0[IL64(0)]);
                  returnLabelX60Qh_47: ;}}
              X60QxX60Qh_33 = ((NF64*)(&(*X60QxX60Qh_39)));}}
          ;
          returnLabelX60Qh_40: ;}}
      z_1 = (Place_0_sys7isl8i1){
        .x_0 = X60QxX60Qh_33, .o_0 = IL64(0), .s_0 = ((NI64)((*b_4).cols_0 * (*b_4).w_0))}
      ;
      returnLabelX60Qh_34: ;}}
  if  (lower_0) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = down_0_sys7isl8i1(p_3, z_1, (*b_4).rows_0, (*b_4).cols_0, (*b_4).w_0, ones_3);
      if  (X60QcanRaise_0) {
        return X60QcanRaise_0;}
      ;}}
  else {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = up_0_sys7isl8i1(p_3, z_1, (*b_4).rows_0, (*b_4).cols_0, (*b_4).w_0, ones_3);
      if  (X60QcanRaise_1) {
        return X60QcanRaise_1;}
      ;}}
  ;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 eliminate_0_sys7isl8i1(Place_0_sys7isl8i1 a_1, NI64 n_3, NI64 first_0, NI64 width_0, NI64 w_7, seq_0_Iotb7mc_alg6wab0a* order_0, NB8* odd_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_2;
  result_2.fld_0 = IL64(0);
  NI64 stop_0 = ((NI64)(first_0 + width_0));
  if  (width_0 <= ((NI64)IL64(16))) {
    {
      NI64 c_5 = first_0;
      if  (c_5 < stop_0) {
        while  (NIM_TRUE) {
          {
            NI64 best_0 = c_5;
            NF64 most_0 = -1.0;
            NI64 r_7 = c_5;
            if  (r_7 < n_3) {
              while  (NIM_TRUE) {
                {
                  NI64 q_4 = ((NI64)(((NI64)(a_1.o_0 + ((NI64)(r_7 * a_1.s_0)))) + ((NI64)(c_5 * w_7))));
                  NF64 X60Qx_22;
                  if  (w_7 == IL64(1)) {
                    {
                      NF64 X60Qx_23 = abs_1_sysvq0asl(a_1.x_0[q_4]);
                      X60Qx_22 = X60Qx_23;}}
                  else {
                    {
                      NF64 X60Qx_24 = abs_1_sysvq0asl(a_1.x_0[q_4]);
                      NF64 X60Qx_25 = abs_1_sysvq0asl(a_1.x_0[((NI64)(q_4 + IL64(1)))]);
                      X60Qx_22 = ((NF64)(X60Qx_24 + X60Qx_25));}}
                  ;
                  NF64 size_1 = X60Qx_22;
                  if  (most_0 < size_1) {
                    goto XC2QXB4Qct_5;}
                  ;
                  XC2QXB4Qcz_7: ;
                  if  (size_1 == size_1) {
                    goto XC2QXB4Qce_6;}
                  ;
                  XC2QXB4Qct_5: ;
                  {
                    most_0 = size_1;
                    best_0 = r_7;
                    if  ((!(size_1 == size_1))) {
                      {
                        goto XC2QXB4Qlx_3;}}
                    ;}
                  XC2QXB4Qce_6: ;
                  r_7 = ((NI64)(r_7 + IL64(1)));}
                if (!(r_7 < n_3)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            if  (most_0 == 0.0) {
              {
                result_2 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22){
                  .fld_0 = IL64(0), .fld_1 = NIM_FALSE}
                ;
                return result_2;}}
            ;
            if  ((!(best_0 == c_5))) {
              {
                NI64 k_5 = IL64(0);
                if  (k_5 < a_1.s_0) {
                  while  (NIM_TRUE) {
                    {
                      NF64 held_0 = a_1.x_0[((NI64)(((NI64)(a_1.o_0 + ((NI64)(c_5 * a_1.s_0)))) + k_5))];
                      a_1.x_0[((NI64)(((NI64)(a_1.o_0 + ((NI64)(c_5 * a_1.s_0)))) + k_5))] = a_1.x_0[((NI64)(((NI64)(a_1.o_0 + ((NI64)(best_0 * a_1.s_0)))) + k_5))];
                      a_1.x_0[((NI64)(((NI64)(a_1.o_0 + ((NI64)(best_0 * a_1.s_0)))) + k_5))] = held_0;
                      k_5 = ((NI64)(k_5 + IL64(1)));}
                    if (!(k_5 < a_1.s_0)) break;}}
                ;
                XC2QXB4Qlx_8: ;
                NI64* X60Qx_26 = getQ_8_Ii9b88k_ans73xenm((&(*order_0)), c_5);
                NI64 held_1 = (*X60Qx_26);
                NI64* X60Qx_27 = getQ_8_Ii9b88k_ans73xenm((&(*order_0)), best_0);
                putQ_8_Ijgx1q61_bufycwoyy1(order_0, c_5, (*X60Qx_27));
                putQ_8_Ijgx1q61_bufycwoyy1(order_0, best_0, held_1);
                (*odd_0) = (!(*odd_0));}}
            ;
            NI64 p_4 = ((NI64)(((NI64)(a_1.o_0 + ((NI64)(c_5 * a_1.s_0)))) + ((NI64)(c_5 * w_7))));
            NF64 pr_2 = a_1.x_0[p_4];
            NF64 X60Qx_28;
            if  (w_7 == IL64(2)) {
              {
                X60Qx_28 = a_1.x_0[((NI64)(p_4 + IL64(1)))];}}
            else {
              {
                X60Qx_28 = 0.0;}}
            ;
            NF64 pi_2 = X60Qx_28;
            NI64 rest_0 = ((NI64)(((NI64)(((NI64)(stop_0 - c_5)) - IL64(1))) * w_7));
            r_7 = ((NI64)(c_5 + IL64(1)));
            if  (r_7 < n_3) {
              while  (NIM_TRUE) {
                {
                  NI64 q_5 = ((NI64)(((NI64)(a_1.o_0 + ((NI64)(r_7 * a_1.s_0)))) + ((NI64)(c_5 * w_7))));
                  NF64 re_5 = a_1.x_0[q_5];
                  NF64 X60Qx_29;
                  if  (w_7 == IL64(2)) {
                    {
                      X60Qx_29 = a_1.x_0[((NI64)(q_5 + IL64(1)))];}}
                  else {
                    {
                      X60Qx_29 = 0.0;}}
                  ;
                  NF64 im_5 = X60Qx_29;
                  if  ((!(re_5 == 0.0))) {
                    goto XC2QXB4Qct_12;}
                  ;
                  XC2QXB4Qcz_14: ;
                  if  (im_5 == 0.0) {
                    goto XC2QXB4Qce_13;}
                  ;
                  XC2QXB4Qct_12: ;
                  {
                    over_0_sys7isl8i1((&re_5), (&im_5), pr_2, pi_2, w_7);
                    a_1.x_0[q_5] = re_5;
                    if  (w_7 == IL64(2)) {
                      {
                        a_1.x_0[((NI64)(q_5 + IL64(1)))] = im_5;}}
                    ;
                    addTimes_0_fac3w2uql(a_1.x_0, ((NI64)(q_5 + w_7)), a_1.x_0, ((NI64)(p_4 + w_7)), rest_0, w_7, ((NF64)- re_5), ((NF64)- im_5));}
                  XC2QXB4Qce_13: ;
                  r_7 = ((NI64)(r_7 + IL64(1)));}
                if (!(r_7 < n_3)) break;}}
            ;
            XC2QXB4Qlx_10: ;
            c_5 = ((NI64)(c_5 + IL64(1)));}
          if (!(c_5 < stop_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      result_2 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22){
        .fld_0 = IL64(0), .fld_1 = NIM_TRUE}
      ;
      return result_2;}}
  ;
  NI64 h_2 = ((NI64)(width_0 / IL64(2)));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_30 = eliminate_0_sys7isl8i1(a_1, n_3, first_0, h_2, w_7, order_0, odd_0);
  if  (X60Qx_30.fld_0) {
    result_2.fld_0 = X60Qx_30.fld_0;
    return result_2;}
  ;
  if  ((!X60Qx_30.fld_1)) {
    {
      result_2 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22){
        .fld_0 = IL64(0), .fld_1 = NIM_FALSE}
      ;
      return result_2;}}
  ;
  NI64 mid_0 = ((NI64)(first_0 + h_2));
  Place_0_sys7isl8i1 right_1 = at_0_sys7isl8i1(a_1, first_0, mid_0, w_7);
  Place_0_sys7isl8i1 X60Qx_31 = at_0_sys7isl8i1(a_1, first_0, first_0, w_7);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = down_0_sys7isl8i1(X60Qx_31, right_1, h_2, ((NI64)(stop_0 - mid_0)), w_7, NIM_TRUE);
  if  (X60QcanRaise_0) {
    result_2.fld_0 = X60QcanRaise_0;
    return result_2;}
  ;
  Place_0_sys7isl8i1 X60Qx_32 = at_0_sys7isl8i1(a_1, mid_0, mid_0, w_7);
  Place_0_sys7isl8i1 X60Qx_33 = at_0_sys7isl8i1(a_1, mid_0, first_0, w_7);
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = minusProduct_0_sys7isl8i1(X60Qx_32, X60Qx_33, right_1, ((NI64)(n_3 - mid_0)), h_2, ((NI64)(stop_0 - mid_0)), w_7);
  if  (X60QcanRaise_1) {
    result_2.fld_0 = X60QcanRaise_1;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60QcanRaise_2 = eliminate_0_sys7isl8i1(a_1, n_3, mid_0, ((NI64)(stop_0 - mid_0)), w_7, order_0, odd_0);
  if  (X60QcanRaise_2.fld_0) {
    result_2.fld_0 = X60QcanRaise_2.fld_0;
    return result_2;}
  ;
  result_2.fld_1 = X60QcanRaise_2.fld_1;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121 triangles_0_sys7isl8i1(Grid_0_fac3w2uql* a_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121 result_3;
  {
    {
      {
        Triangles_0_sys7isl8i1* destX60Qh_50 = (&(*(&result_3)).fld_1);
        {
          eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*destX60Qh_50).t_0));
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_52 = (&(*destX60Qh_50).order_0);
            {
              (*sX60Qh_52).len_0 = IL64(0);
              (*sX60Qh_52).data_0 = NIM_NIL;
              returnLabelX60Qh_53: ;}}
          returnLabelX60Qh_51: ;}}
      returnLabelX60Qh_49: ;}}
  result_3.fld_0 = IL64(0);
  seq_0_Izimvvd1_ans73xenm X60Qx_34;
  {
    {
      X60Qx_34 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_59: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_35;
  {
    {
      X60Qx_35 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_72: ;}}
  Triangles_0_sys7isl8i1* X60Qlhs_2 = (&result_3.fld_1);
  seq_0_Izimvvd1_ans73xenm X60Qtmp_3 = X60Qx_34;
  {
    {
      (*(&X60Qx_34)).len_0 = IL64(0);
      (*(&X60Qx_34)).data_0 = NIM_NIL;
      returnLabelX60Qh_81: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_4 = X60Qx_35;
  {
    {
      (*(&X60Qx_35)).len_0 = IL64(0);
      (*(&X60Qx_35)).data_0 = NIM_NIL;
      returnLabelX60Qh_83: ;}}
  {
    Triangles_0_sys7isl8i1* destX60Qh_84 = (&(*X60Qlhs_2));
    {
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_86 = (*destX60Qh_84).order_0;
        {
          if  ((!(sX60Qh_86.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_87 = IL64(0);
              XC2QXB4QlxX60Qh_88: ;
              NB8 fencedX60Qh_89;
              {
                {
                  fencedX60Qh_89 = NIM_FALSE;
                  returnLabelX60Qh_92: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_86.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_89);}}
          ;
          returnLabelX60Qh_90: ;}}
      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*destX60Qh_84).t_0));
      returnLabelX60Qh_85: ;}}
  (*X60Qlhs_2) = (Triangles_0_sys7isl8i1){
    .t_0 = (Grid_0_fac3w2uql){
      .rows_0 = IL64(0), .cols_0 = IL64(0), .w_0 = (*a_2).w_0, .at_0 = X60Qtmp_3}
    , .order_0 = X60Qtmp_4, .odd_0 = NIM_FALSE, .broken_0 = NIM_FALSE}
  ;
  Grid_0_fac3w2uql X60Qx_36 = copied_0_fac3w2uql((&(*a_2)));
  Grid_0_fac3w2uql* X60Qlhs_5 = (&result_3.fld_1.t_0);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*X60Qlhs_5)));
  (*X60Qlhs_5) = X60Qx_36;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_36));
  NI64 k_6 = IL64(0);
  if  (k_6 < (*a_2).rows_0) {
    while  (NIM_TRUE) {
      {
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_93 = (&result_3.fld_1.order_0);
          {
            NB8 fencedX60Qh_95;
            {
              {
                fencedX60Qh_95 = NIM_FALSE;
                returnLabelX60Qh_104: ;}}
            NI64 LX60Qh_96 = (*sX60Qh_93).len_0;
            {
              NI64 X60QxX60Qh_97;
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_105 = (*sX60Qh_93);
                {
                  if  ((!(sX60Qh_105.data_0 == NIM_NIL))) {
                    {
                      NI64 X60QxX60Qh_108 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_105.data_0)));
                      X60QxX60Qh_97 = X60QxX60Qh_108;}}
                  else {
                    {
                      X60QxX60Qh_97 = IL64(0);}}
                  ;
                  returnLabelX60Qh_109: ;}}
              if  ((!(X60QxX60Qh_97 < ((NI64)(((NI64)(LX60Qh_96 * sizeof(NI64))) + sizeof(NI64)))))) {
                goto X60QLX60Qh_99;}
              ;
              {
                NB8 X60QxX60Qh_98;
                {
                  {
                    NI64 X60QxX60Qh_113;
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_120 = (*sX60Qh_93);
                      {
                        if  ((!(sX60Qh_120.data_0 == NIM_NIL))) {
                          {
                            NI64 X60QxX60Qh_123 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_120.data_0)));
                            X60QxX60Qh_113 = X60QxX60Qh_123;}}
                        else {
                          {
                            X60QxX60Qh_113 = IL64(0);}}
                        ;
                        returnLabelX60Qh_124: ;}}
                    NI64 oldCapX60Qh_114 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_113, sizeof(NI64)));
                    NI64 newCapX60Qh_115 = recalcCap_0_sysvq0asl(oldCapX60Qh_114, IL64(1));
                    NI64 memSizeX60Qh_116;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_127;
                        LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_115, sizeof(NI64), &X60QconstRefTempX60Qh_127);
                        memSizeX60Qh_116 = X60QconstRefTempX60Qh_127;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_129;}
                        ;
                        XC2QXB4QczX60Qh_128: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_115))) {
                          goto XC2QXB4QceX60Qh_130;}
                        ;
                        XC2QXB4QctX60Qh_129: ;
                        {
                          memSizeX60Qh_116 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_130: ;
                        returnLabelX60Qh_131: ;}}
                    void* X60QxX60Qh_117 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_93).data_0)), memSizeX60Qh_116);
                    NI64* pX60Qh_118 = ((NI64*)X60QxX60Qh_117);
                    if  (pX60Qh_118 == NIM_NIL) {
                      oomHandler_0_sysvq0asl(memSizeX60Qh_116);
                      X60QxX60Qh_98 = NIM_FALSE;}
                    else {
                      (*sX60Qh_93).data_0 = pX60Qh_118;
                      X60QxX60Qh_98 = NIM_TRUE;}
                    ;
                    returnLabelX60Qh_119: ;}}
                if  (X60QxX60Qh_98) {
                  goto X60QLX60Qh_99;}
                ;}
              seqFenceExit_0_sysvq0asl(fencedX60Qh_95);}
            goto X60QLX60Qh_101;
            X60QLX60Qh_99: ;
            {
              (*sX60Qh_93).data_0[LX60Qh_96] = k_6;
              NI64* X60QdesugarX60Qh_100 = (&(*sX60Qh_93).len_0);
              (*X60QdesugarX60Qh_100) = ((NI64)((*X60QdesugarX60Qh_100) + IL64(1)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_95);}
            X60QLX60Qh_101: ;
            returnLabelX60Qh_102: ;}}
        k_6 = ((NI64)(k_6 + IL64(1)));}
      if (!(k_6 < (*a_2).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  Place_0_sys7isl8i1 p_5;
  {
    Grid_0_fac3w2uql* aX60Qh_132 = (&result_3.fld_1.t_0);
    {
      NF64* X60QxX60Qh_134;
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_136 = (&(*aX60Qh_132).at_0);
        {
          NI64 X60QxX60Qh_139 = len_3_I9o6asf_ans73xenm((*sX60Qh_136));
          if  (X60QxX60Qh_139 == IL64(0)) {
            {
              X60QxX60Qh_134 = ((NF64*)((NI64)IL64(8)));}}
          else {
            {
              NF64* X60QxX60Qh_140 = getQ_8_IcpmxdmX60Qbody_0_sys7isl8i1((&(*sX60Qh_136)), IL64(0));
              X60QxX60Qh_134 = ((NF64*)(&(*X60QxX60Qh_140)));}}
          ;
          returnLabelX60Qh_141: ;}}
      p_5 = (Place_0_sys7isl8i1){
        .x_0 = X60QxX60Qh_134, .o_0 = IL64(0), .s_0 = ((NI64)((*aX60Qh_132).cols_0 * (*aX60Qh_132).w_0))}
      ;
      returnLabelX60Qh_135: ;}}
  NB8 odd_1 = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_37 = eliminate_0_sys7isl8i1(p_5, (*a_2).rows_0, IL64(0), (*a_2).rows_0, (*a_2).w_0, (&result_3.fld_1.order_0), (&odd_1));
  if  (X60Qx_37.fld_0) {
    result_3.fld_0 = X60Qx_37.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_36));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_35);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_3;}
  ;
  result_3.fld_1.broken_0 = (!X60Qx_37.fld_1);
  result_3.fld_1.odd_0 = odd_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_36));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_35);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
  exc_0_sysvq0asl = X60QexitExc_6;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 solved_0_sys7isl8i1(Triangles_0_sys7isl8i1* f_0, Grid_0_fac3w2uql* b_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 result_4;
  {
    {
      eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*(&result_4)).fld_1));
      returnLabelX60Qh_143: ;}}
  result_4.fld_0 = IL64(0);
  NI64 m_3 = (*b_5).cols_0;
  NI64 w_10 = (*b_5).w_0;
  Grid_0_fac3w2uql* X60Qlhs_6 = (&result_4.fld_1);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*X60Qlhs_6)));
  Grid_0_fac3w2uql X60Qxc_0 = newGrid_0_fac3w2uql((*b_5).rows_0, m_3, w_10);
  (*X60Qlhs_6) = X60Qxc_0;
  NF64* y_1;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_144 = (&result_4.fld_1.at_0);
    {
      NI64 X60QxX60Qh_147;
      {
        {
          X60QxX60Qh_147 = (*sX60Qh_144).len_0;
          returnLabelX60Qh_152: ;}}
      if  (X60QxX60Qh_147 == IL64(0)) {
        {
          y_1 = ((NF64*)((NI64)IL64(8)));}}
      else {
        {
          NF64* X60QxX60Qh_148;
          {
            {
              X60QxX60Qh_148 = (&(*(&(*sX60Qh_144))).data_0[IL64(0)]);
              returnLabelX60Qh_156: ;}}
          y_1 = ((NF64*)(&(*X60QxX60Qh_148)));}}
      ;
      returnLabelX60Qh_149: ;}}
  NF64* x_1;
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_157 = (*b_5).at_0;
    {
      NI64 X60QxX60Qh_160;
      {
        {
          X60QxX60Qh_160 = sX60Qh_157.len_0;
          returnLabelX60Qh_165: ;}}
      if  (X60QxX60Qh_160 == IL64(0)) {
        {
          x_1 = ((NF64*)((NI64)IL64(8)));}}
      else {
        {
          NF64* X60QxX60Qh_161;
          {
            {
              X60QxX60Qh_161 = (&(*(&sX60Qh_157)).data_0[IL64(0)]);
              returnLabelX60Qh_169: ;}}
          x_1 = ((NF64*)(&(*X60QxX60Qh_161)));}}
      ;
      returnLabelX60Qh_162: ;}}
  NI64 r_8 = IL64(0);
  if  (r_8 < (*b_5).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_38;
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_170 = (&(*f_0).order_0);
          {
            if  ((!(r_8 < (*sX60Qh_170).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= r_8))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_38 = (&(*(&(*sX60Qh_170))).data_0[r_8]);
                returnLabelX60Qh_177: ;}}
            returnLabelX60Qh_173: ;}}
        NI64 source_2 = ((NI64)(((NI64)((*X60Qx_38) * m_3)) * w_10));
        NI64 k_7 = IL64(0);
        if  (k_7 < ((NI64)(m_3 * w_10))) {
          while  (NIM_TRUE) {
            {
              y_1[((NI64)(((NI64)(((NI64)(r_8 * m_3)) * w_10)) + k_7))] = x_1[((NI64)(source_2 + k_7))];
              k_7 = ((NI64)(k_7 + IL64(1)));}
            if (!(k_7 < ((NI64)(m_3 * w_10)))) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_8 = ((NI64)(r_8 + IL64(1)));}
      if (!(r_8 < (*b_5).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  Place_0_sys7isl8i1 t_3;
  {
    Grid_0_fac3w2uql* aX60Qh_178 = (&(*f_0).t_0);
    {
      NF64* X60QxX60Qh_180;
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_182 = (&(*aX60Qh_178).at_0);
        {
          NI64 X60QxX60Qh_185;
          {
            {
              X60QxX60Qh_185 = (*sX60Qh_182).len_0;
              returnLabelX60Qh_190: ;}}
          if  (X60QxX60Qh_185 == IL64(0)) {
            {
              X60QxX60Qh_180 = ((NF64*)((NI64)IL64(8)));}}
          else {
            {
              NF64* X60QxX60Qh_186;
              {
                {
                  X60QxX60Qh_186 = (&(*(&(*sX60Qh_182))).data_0[IL64(0)]);
                  returnLabelX60Qh_194: ;}}
              X60QxX60Qh_180 = ((NF64*)(&(*X60QxX60Qh_186)));}}
          ;
          returnLabelX60Qh_187: ;}}
      t_3 = (Place_0_sys7isl8i1){
        .x_0 = X60QxX60Qh_180, .o_0 = IL64(0), .s_0 = ((NI64)((*aX60Qh_178).cols_0 * (*aX60Qh_178).w_0))}
      ;
      returnLabelX60Qh_181: ;}}
  Place_0_sys7isl8i1 z_2;
  {
    Grid_0_fac3w2uql* aX60Qh_195 = (&result_4.fld_1);
    {
      NF64* X60QxX60Qh_197;
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_199 = (&(*aX60Qh_195).at_0);
        {
          NI64 X60QxX60Qh_202;
          {
            {
              X60QxX60Qh_202 = (*sX60Qh_199).len_0;
              returnLabelX60Qh_207: ;}}
          if  (X60QxX60Qh_202 == IL64(0)) {
            {
              X60QxX60Qh_197 = ((NF64*)((NI64)IL64(8)));}}
          else {
            {
              NF64* X60QxX60Qh_203;
              {
                {
                  X60QxX60Qh_203 = (&(*(&(*sX60Qh_199))).data_0[IL64(0)]);
                  returnLabelX60Qh_211: ;}}
              X60QxX60Qh_197 = ((NF64*)(&(*X60QxX60Qh_203)));}}
          ;
          returnLabelX60Qh_204: ;}}
      z_2 = (Place_0_sys7isl8i1){
        .x_0 = X60QxX60Qh_197, .o_0 = IL64(0), .s_0 = ((NI64)((*aX60Qh_195).cols_0 * (*aX60Qh_195).w_0))}
      ;
      returnLabelX60Qh_198: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = down_0_sys7isl8i1(t_3, z_2, (*b_5).rows_0, m_3, w_10, NIM_TRUE);
  if  (X60QcanRaise_0) {
    result_4.fld_0 = X60QcanRaise_0;
    return result_4;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = up_0_sys7isl8i1(t_3, z_2, (*b_5).rows_0, m_3, w_10, NIM_FALSE);
  if  (X60QcanRaise_1) {
    result_4.fld_0 = X60QcanRaise_1;
    return result_4;}
  ;
  return result_4;}
void determinant_0_sys7isl8i1(Triangles_0_sys7isl8i1* f_1, NF64* re_1, NF64* im_1, NI64* power_0){
  (*re_1) = 1.0;
  (*im_1) = 0.0;
  (*power_0) = IL64(0);
  if  ((*f_1).broken_0) {
    {
      (*re_1) = 0.0;
      return;}}
  ;
  if  ((*f_1).odd_0) {
    {
      (*re_1) = -1.0;}}
  ;
  NI64 n_6 = (*f_1).t_0.rows_0;
  NI64 w_11 = (*f_1).t_0.w_0;
  NI64 k_8 = IL64(0);
  if  (k_8 < n_6) {
    while  (NIM_TRUE) {
      {
        NI64 q_6 = ((NI64)(((NI64)(((NI64)(k_8 * n_6)) + k_8)) * w_11));
        NF64* X60Qx_39;
        {
          seq_0_Izimvvd1_ans73xenm* sX60Qh_212 = (&(*f_1).t_0.at_0);
          {
            if  ((!(q_6 < (*sX60Qh_212).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= q_6))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_39 = (&(*(&(*sX60Qh_212))).data_0[q_6]);
                returnLabelX60Qh_219: ;}}
            returnLabelX60Qh_215: ;}}
        NF64 pr_3 = (*X60Qx_39);
        NF64 X60Qx_40;
        if  (w_11 == IL64(2)) {
          {
            NF64* X60Qx_41;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_220 = (&(*f_1).t_0.at_0);
              NI64 iX60Qh_221 = ((NI64)(q_6 + IL64(1)));
              {
                if  ((!(iX60Qh_221 < (*sX60Qh_220).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_221))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_41 = (&(*(&(*sX60Qh_220))).data_0[iX60Qh_221]);
                    returnLabelX60Qh_227: ;}}
                returnLabelX60Qh_223: ;}}
            X60Qx_40 = (*X60Qx_41);}}
        else {
          {
            X60Qx_40 = 0.0;}}
        ;
        NF64 pi_3 = X60Qx_40;
        NF64 X60Qx_42 = abs_1_sysvq0asl(pr_3);
        NF64 X60Qx_43 = abs_1_sysvq0asl(pi_3);
        NF64 top_0 = max_5_sysvq0asl(X60Qx_42, X60Qx_43);
        if  ((!(((NF64)(top_0 - top_0)) == 0.0))) {
          goto XC2QXB4Qct_3;}
        ;
        XC2QXB4Qcz_5: ;
        if  ((!(top_0 == 0.0))) {
          goto XC2QXB4Qce_4;}
        ;
        XC2QXB4Qct_3: ;
        {
          (*re_1) = ((NF64)((*re_1) * pr_3));
          (*im_1) = ((NF64)((*im_1) + pi_3));
          return;}
        XC2QXB4Qce_4: ;
        if  (1.5 <= top_0) {
          while  (NIM_TRUE) {
            {
              top_0 = ((NF64)(top_0 * 0.5));
              pr_3 = ((NF64)(pr_3 * 0.5));
              pi_3 = ((NF64)(pi_3 * 0.5));
              (*power_0) = ((NI64)((*power_0) + IL64(1)));}
            if (!(1.5 <= top_0)) break;}}
        ;
        XC2QXB4Qlx_6: ;
        if  (top_0 < 0.75) {
          while  (NIM_TRUE) {
            {
              top_0 = ((NF64)(top_0 * 2.0));
              pr_3 = ((NF64)(pr_3 * 2.0));
              pi_3 = ((NF64)(pi_3 * 2.0));
              (*power_0) = ((NI64)((*power_0) - IL64(1)));}
            if (!(top_0 < 0.75)) break;}}
        ;
        XC2QXB4Qlx_8: ;
        if  (w_11 == IL64(1)) {
          {
            (*re_1) = ((NF64)((*re_1) * pr_3));}}
        else {
          {
            NF64 held_2 = ((NF64)(((NF64)((*re_1) * pr_3)) - ((NF64)((*im_1) * pi_3))));
            (*im_1) = ((NF64)(((NF64)((*re_1) * pi_3)) + ((NF64)((*im_1) * pr_3))));
            (*re_1) = held_2;}}
        ;
        NF64 X60Qx_44 = abs_1_sysvq0asl((*re_1));
        NF64 X60Qx_45 = abs_1_sysvq0asl((*im_1));
        top_0 = max_5_sysvq0asl(X60Qx_44, X60Qx_45);
        if  (1.5 <= top_0) {
          while  (NIM_TRUE) {
            {
              top_0 = ((NF64)(top_0 * 0.5));
              (*re_1) = ((NF64)((*re_1) * 0.5));
              (*im_1) = ((NF64)((*im_1) * 0.5));
              (*power_0) = ((NI64)((*power_0) + IL64(1)));}
            if (!(1.5 <= top_0)) break;}}
        ;
        XC2QXB4Qlx_10: ;
        if  (top_0 < 0.75) {
          while  (NIM_TRUE) {
            {
              top_0 = ((NF64)(top_0 * 2.0));
              (*re_1) = ((NF64)((*re_1) * 2.0));
              (*im_1) = ((NF64)((*im_1) * 2.0));
              (*power_0) = ((NI64)((*power_0) - IL64(1)));}
            if (!(top_0 < 0.75)) break;}}
        ;
        XC2QXB4Qlx_12: ;
        k_8 = ((NI64)(k_8 + IL64(1)));}
      if (!(k_8 < n_6)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
Grid_0_fac3w2uql turnedPart_0_sys7isl8i1(Place_0_sys7isl8i1 l_2, NI64 rows_1, NI64 cols_1, NI64 w_8){
  Grid_0_fac3w2uql result_5;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_5));
  result_5 = newGrid_0_fac3w2uql(cols_1, rows_1, w_8);
  NF64* y_2;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_228 = (&result_5.at_0);
    {
      NI64 X60QxX60Qh_231;
      {
        {
          X60QxX60Qh_231 = (*sX60Qh_228).len_0;
          returnLabelX60Qh_236: ;}}
      if  (X60QxX60Qh_231 == IL64(0)) {
        {
          y_2 = ((NF64*)((NI64)IL64(8)));}}
      else {
        {
          NF64* X60QxX60Qh_232;
          {
            {
              X60QxX60Qh_232 = (&(*(&(*sX60Qh_228))).data_0[IL64(0)]);
              returnLabelX60Qh_240: ;}}
          y_2 = ((NF64*)(&(*X60QxX60Qh_232)));}}
      ;
      returnLabelX60Qh_233: ;}}
  NI64 r_9 = IL64(0);
  if  (r_9 < rows_1) {
    while  (NIM_TRUE) {
      {
        NI64 c_6 = IL64(0);
        if  (c_6 < cols_1) {
          while  (NIM_TRUE) {
            {
              NI64 p_6 = ((NI64)(((NI64)(l_2.o_0 + ((NI64)(r_9 * l_2.s_0)))) + ((NI64)(c_6 * w_8))));
              NI64 q_7 = ((NI64)(((NI64)(((NI64)(c_6 * rows_1)) + r_9)) * w_8));
              y_2[q_7] = l_2.x_0[p_6];
              if  (w_8 == IL64(2)) {
                {
                  y_2[((NI64)(q_7 + IL64(1)))] = ((NF64)- l_2.x_0[((NI64)(p_6 + IL64(1)))]);}}
              ;
              c_6 = ((NI64)(c_6 + IL64(1)));}
            if (!(c_6 < cols_1)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_9 = ((NI64)(r_9 + IL64(1)));}
      if (!(r_9 < rows_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 halve_0_sys7isl8i1(Place_0_sys7isl8i1 a_3, NI64 n_4, NI64 w_9){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_6;
  result_6.fld_0 = IL64(0);
  if  (n_4 <= ((NI64)IL64(16))) {
    {
      NI64 r_10 = IL64(0);
      if  (r_10 < n_4) {
        while  (NIM_TRUE) {
          {
            NI64 row_0 = ((NI64)(a_3.o_0 + ((NI64)(r_10 * a_3.s_0))));
            NI64 c_7 = IL64(0);
            if  (c_7 <= r_10) {
              while  (NIM_TRUE) {
                {
                  NF64 re_6 = 0.0;
                  NF64 im_6 = 0.0;
                  along_0_fac3w2uql(a_3.x_0, ((NI64)(a_3.o_0 + ((NI64)(c_7 * a_3.s_0)))), a_3.x_0, row_0, ((NI64)(c_7 * w_9)), w_9, NIM_TRUE, (&re_6), (&im_6));
                  NF64 left_1 = ((NF64)(a_3.x_0[((NI64)(row_0 + ((NI64)(c_7 * w_9))))] - re_6));
                  if  (c_7 == r_10) {
                    {
                      if  ((!(0.0 < left_1))) {
                        goto XC2QXB4Qct_5;}
                      ;
                      XC2QXB4Qcz_7: ;
                      if  ((!(left_1 == INF))) {
                        goto XC2QXB4Qce_6;}
                      ;
                      XC2QXB4Qct_5: ;
                      {
                        result_6 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22){
                          .fld_0 = IL64(0), .fld_1 = NIM_FALSE}
                        ;
                        return result_6;}
                      XC2QXB4Qce_6: ;
                      NF64 X60Qx_46 = __builtin_sqrt(left_1);
                      a_3.x_0[((NI64)(row_0 + ((NI64)(c_7 * w_9))))] = X60Qx_46;
                      if  (w_9 == IL64(2)) {
                        {
                          a_3.x_0[((NI64)(((NI64)(row_0 + ((NI64)(c_7 * w_9)))) + IL64(1)))] = 0.0;}}
                      ;}}
                  else {
                    {
                      NF64 d_2 = a_3.x_0[((NI64)(((NI64)(a_3.o_0 + ((NI64)(c_7 * a_3.s_0)))) + ((NI64)(c_7 * w_9))))];
                      a_3.x_0[((NI64)(row_0 + ((NI64)(c_7 * w_9))))] = ((NF64)(left_1 / d_2));
                      if  (w_9 == IL64(2)) {
                        {
                          a_3.x_0[((NI64)(((NI64)(row_0 + ((NI64)(c_7 * w_9)))) + IL64(1)))] = ((NF64)(((NF64)(a_3.x_0[((NI64)(((NI64)(row_0 + ((NI64)(c_7 * w_9)))) + IL64(1)))] - im_6)) / d_2));}}
                      ;}}
                  ;
                  c_7 = ((NI64)(c_7 + IL64(1)));}
                if (!(c_7 <= r_10)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_10 = ((NI64)(r_10 + IL64(1)));}
          if (!(r_10 < n_4)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      result_6 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22){
        .fld_0 = IL64(0), .fld_1 = NIM_TRUE}
      ;
      return result_6;}}
  ;
  NI64 h_3 = ((NI64)(n_4 / IL64(2)));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_47 = halve_0_sys7isl8i1(a_3, h_3, w_9);
  if  (X60Qx_47.fld_0) {
    result_6.fld_0 = X60Qx_47.fld_0;
    return result_6;}
  ;
  if  ((!X60Qx_47.fld_1)) {
    {
      result_6 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22){
        .fld_0 = IL64(0), .fld_1 = NIM_FALSE}
      ;
      return result_6;}}
  ;
  Place_0_sys7isl8i1 below_0 = at_0_sys7isl8i1(a_3, h_3, IL64(0), w_9);
  Grid_0_fac3w2uql t_4 = newGrid_0_fac3w2uql(IL64(0), IL64(0), w_9);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_4));
  t_4 = turnedPart_0_sys7isl8i1(below_0, ((NI64)(n_4 - h_3)), h_3, w_9);
  Place_0_sys7isl8i1 turned_0 = whole_0_sys7isl8i1((&t_4));
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = down_0_sys7isl8i1(a_3, turned_0, h_3, ((NI64)(n_4 - h_3)), w_9, NIM_FALSE);
  if  (X60QcanRaise_0) {
    result_6.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_4));
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_6;}
  ;
  NI64 c_8 = IL64(0);
  if  (c_8 < h_3) {
    while  (NIM_TRUE) {
      {
        NI64 r_11 = IL64(0);
        if  (r_11 < ((NI64)(n_4 - h_3))) {
          while  (NIM_TRUE) {
            {
              NI64 p_7 = ((NI64)(((NI64)(below_0.o_0 + ((NI64)(r_11 * below_0.s_0)))) + ((NI64)(c_8 * w_9))));
              NI64 q_8 = ((NI64)(((NI64)(((NI64)(c_8 * ((NI64)(n_4 - h_3)))) + r_11)) * w_9));
              a_3.x_0[p_7] = turned_0.x_0[q_8];
              if  (w_9 == IL64(2)) {
                {
                  a_3.x_0[((NI64)(p_7 + IL64(1)))] = ((NF64)- turned_0.x_0[((NI64)(q_8 + IL64(1)))]);}}
              ;
              r_11 = ((NI64)(r_11 + IL64(1)));}
            if (!(r_11 < ((NI64)(n_4 - h_3)))) break;}}
        ;
        XC2QXB4Qlx_10: ;
        c_8 = ((NI64)(c_8 + IL64(1)));}
      if (!(c_8 < h_3)) break;}}
  ;
  XC2QXB4Qlx_8: ;
  c_8 = IL64(0);
  if  (c_8 < ((NI64)(n_4 - h_3))) {
    while  (NIM_TRUE) {
      {
        NI64 many_0 = min_3_sysvq0asl(((NI64)IL64(64)), ((NI64)(((NI64)(n_4 - h_3)) - c_8)));
        Place_0_sys7isl8i1 X60Qx_48 = at_0_sys7isl8i1(a_3, ((NI64)(h_3 + c_8)), ((NI64)(h_3 + c_8)), w_9);
        Place_0_sys7isl8i1 X60Qx_49 = at_0_sys7isl8i1(a_3, ((NI64)(h_3 + c_8)), IL64(0), w_9);
        Place_0_sys7isl8i1 X60Qx_50 = at_0_sys7isl8i1(turned_0, IL64(0), c_8, w_9);
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = minusProduct_0_sys7isl8i1(X60Qx_48, X60Qx_49, X60Qx_50, ((NI64)(((NI64)(n_4 - h_3)) - c_8)), h_3, many_0, w_9);
        if  (X60QcanRaise_1) {
          result_6.fld_0 = X60QcanRaise_1;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_4));
          exc_0_sysvq0asl = X60QexitExc_8;
          return result_6;}
        ;
        c_8 = ((NI64)(c_8 + many_0));}
      if (!(c_8 < ((NI64)(n_4 - h_3)))) break;}}
  ;
  XC2QXB4Qlx_12: ;
  Place_0_sys7isl8i1 X60Qx_51 = at_0_sys7isl8i1(a_3, h_3, h_3, w_9);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60QcanRaise_2 = halve_0_sys7isl8i1(X60Qx_51, ((NI64)(n_4 - h_3)), w_9);
  if  (X60QcanRaise_2.fld_0) {
    result_6.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_4));
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_6;}
  ;
  result_6.fld_1 = X60QcanRaise_2.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_4));
  exc_0_sysvq0asl = X60QexitExc_10;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 halved_0_sys7isl8i1(Grid_0_fac3w2uql* a_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_7;
  result_7.fld_0 = IL64(0);
  Place_0_sys7isl8i1 X60Qx_52;
  {
    {
      NF64* X60QxX60Qh_243;
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_245 = (&(*a_4).at_0);
        {
          NI64 X60QxX60Qh_248;
          {
            {
              X60QxX60Qh_248 = (*sX60Qh_245).len_0;
              returnLabelX60Qh_253: ;}}
          if  (X60QxX60Qh_248 == IL64(0)) {
            {
              X60QxX60Qh_243 = ((NF64*)((NI64)IL64(8)));}}
          else {
            {
              NF64* X60QxX60Qh_249;
              {
                {
                  X60QxX60Qh_249 = (&(*(&(*sX60Qh_245))).data_0[IL64(0)]);
                  returnLabelX60Qh_257: ;}}
              X60QxX60Qh_243 = ((NF64*)(&(*X60QxX60Qh_249)));}}
          ;
          returnLabelX60Qh_250: ;}}
      X60Qx_52 = (Place_0_sys7isl8i1){
        .x_0 = X60QxX60Qh_243, .o_0 = IL64(0), .s_0 = ((NI64)((*a_4).cols_0 * (*a_4).w_0))}
      ;
      returnLabelX60Qh_244: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_53 = halve_0_sys7isl8i1(X60Qx_52, (*a_4).rows_0, (*a_4).w_0);
  if  (X60Qx_53.fld_0) {
    result_7.fld_0 = X60Qx_53.fld_0;
    return result_7;}
  ;
  if  ((!X60Qx_53.fld_1)) {
    {
      result_7 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22){
        .fld_0 = IL64(0), .fld_1 = NIM_FALSE}
      ;
      return result_7;}}
  ;
  NF64* x_2;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_258 = (&(*a_4).at_0);
    {
      NI64 X60QxX60Qh_261;
      {
        {
          X60QxX60Qh_261 = (*sX60Qh_258).len_0;
          returnLabelX60Qh_266: ;}}
      if  (X60QxX60Qh_261 == IL64(0)) {
        {
          x_2 = ((NF64*)((NI64)IL64(8)));}}
      else {
        {
          NF64* X60QxX60Qh_262;
          {
            {
              X60QxX60Qh_262 = (&(*(&(*sX60Qh_258))).data_0[IL64(0)]);
              returnLabelX60Qh_270: ;}}
          x_2 = ((NF64*)(&(*X60QxX60Qh_262)));}}
      ;
      returnLabelX60Qh_263: ;}}
  NI64 r_12 = IL64(0);
  if  (r_12 < (*a_4).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 k_9 = ((NI64)(((NI64)(((NI64)(((NI64)(r_12 * (*a_4).cols_0)) + r_12)) + IL64(1))) * (*a_4).w_0));
        if  (k_9 < ((NI64)(((NI64)(((NI64)(r_12 + IL64(1))) * (*a_4).cols_0)) * (*a_4).w_0))) {
          while  (NIM_TRUE) {
            {
              x_2[k_9] = 0.0;
              k_9 = ((NI64)(k_9 + IL64(1)));}
            if (!(k_9 < ((NI64)(((NI64)(((NI64)(r_12 + IL64(1))) * (*a_4).cols_0)) * (*a_4).w_0)))) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_12 = ((NI64)(r_12 + IL64(1)));}
      if (!(r_12 < (*a_4).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  result_7.fld_1 = NIM_TRUE;
  return result_7;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_sys7isl8i1(NI64 sizeX60Qb_3){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_12;
  if  (sizeX60Qb_3 == IL64(0)) {
    result_12 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_3, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_306;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_3, sizeof(NI64), &X60QconstRefTempX60Qh_306);
        memSize_0 = X60QconstRefTempX60Qh_306;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_308;}
        ;
        XC2QXB4QczX60Qh_307: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_3))) {
          goto XC2QXB4QceX60Qh_309;}
        ;
        XC2QXB4QctX60Qh_308: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_309: ;
        returnLabelX60Qh_310: ;}}
    void* X60Qx_58 = alloc_1_sysvq0asl(memSize_0);
    result_12 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_3, .data_0 = ((NI64*)X60Qx_58)}
    ;
    if  ((!(result_12.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_59 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_12.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_12;}
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_sys7isl8i1(seq_0_Izimvvd1_ans73xenm* sX60Qb_13, NI64 iX60Qb_6){
  NF64* result_16;
  result_16 = (&(*sX60Qb_13).data_0[iX60Qb_6]);
  return result_16;}
void eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1(Triangles_0_sys7isl8i1* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_444 = (*dest_0).order_0;
    {
      if  ((!(sX60Qh_444.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_445 = IL64(0);
          XC2QXB4QlxX60Qh_446: ;
          NB8 fencedX60Qh_447;
          {
            {
              fencedX60Qh_447 = NIM_FALSE;
              returnLabelX60Qh_450: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_444.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_447);}}
      ;
      returnLabelX60Qh_448: ;}}
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*dest_0).t_0));}
void eQwasmovedQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1(Triangles_0_sys7isl8i1* dest_0){
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*dest_0).t_0));
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_451 = (&(*dest_0).order_0);
    {
      (*sX60Qh_451).len_0 = IL64(0);
      (*sX60Qh_451).data_0 = NIM_NIL;
      returnLabelX60Qh_452: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_sys7isl8i1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_499 = dest_0.fld_1;
    {
      if  (destX60Qh_499) {
        NB8 X60QxX60Qh_500 = arcDec_0_sysvq0asl((&(*destX60Qh_499).r_00));
        if  (X60QxX60Qh_500) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_499).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_499);}
        ;}
      ;
      returnLabelX60Qh_501: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_sys7isl8i1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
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
static inline void addTimes_0_fac3w2uql(NF64* y_0, NI64 yo_0, NF64* x_0, NI64 xo_0, NI64 n_1, NI64 w_2, NF64 re_0, NF64 im_0){
  NI64 yo_3 = yo_0;
  NI64 xo_3 = xo_0;
  NI64 n_6 = n_1;
  NI64 w_5 = w_2;
  NI64 k_7 = IL64(0);
  if  (w_5 == IL64(1)) {
    {
      if  (k_7 < n_6) {
        while  (NIM_TRUE) {
          {
            y_0[((NI64)(yo_3 + k_7))] = ((NF64)(y_0[((NI64)(yo_3 + k_7))] + ((NF64)(re_0 * x_0[((NI64)(xo_3 + k_7))]))));
            k_7 = ((NI64)(k_7 + IL64(1)));}
          if (!(k_7 < n_6)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  else {
    {
      if  (k_7 < n_6) {
        while  (NIM_TRUE) {
          {
            NF64 p_1 = x_0[((NI64)(xo_3 + k_7))];
            NF64 q_2 = x_0[((NI64)(((NI64)(xo_3 + k_7)) + IL64(1)))];
            y_0[((NI64)(yo_3 + k_7))] = ((NF64)(y_0[((NI64)(yo_3 + k_7))] + ((NF64)(((NF64)(re_0 * p_1)) - ((NF64)(im_0 * q_2))))));
            y_0[((NI64)(((NI64)(yo_3 + k_7)) + IL64(1)))] = ((NF64)(y_0[((NI64)(((NI64)(yo_3 + k_7)) + IL64(1)))] + ((NF64)(((NF64)(re_0 * q_2)) + ((NF64)(im_0 * p_1))))));
            k_7 = ((NI64)(k_7 + IL64(2)));}
          if (!(k_7 < n_6)) break;}}
      ;
      XC2QXB4Qlx_3: ;}}
  ;}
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
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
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
static inline void along_0_fac3w2uql(NF64* x_1, NI64 xo_1, NF64* y_1, NI64 yo_1, NI64 n_2, NI64 w_3, NB8 conjugate_1, NF64* re_1, NF64* im_1){
  NI64 xo_4 = xo_1;
  NI64 yo_4 = yo_1;
  NI64 n_7 = n_2;
  NI64 w_6 = w_3;
  NI64 k_8 = IL64(0);
  if  (w_6 == IL64(1)) {
    {
      NF64 a_15 = 0.0;
      NF64 b_0 = 0.0;
      NF64 c_2 = 0.0;
      NF64 d_7 = 0.0;
      if  (((NI64)(k_8 + IL64(3))) < n_7) {
        while  (NIM_TRUE) {
          {
            a_15 = ((NF64)(a_15 + ((NF64)(x_1[((NI64)(xo_4 + k_8))] * y_1[((NI64)(yo_4 + k_8))]))));
            b_0 = ((NF64)(b_0 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(1)))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(1)))]))));
            c_2 = ((NF64)(c_2 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(2)))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(2)))]))));
            d_7 = ((NF64)(d_7 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(3)))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(3)))]))));
            k_8 = ((NI64)(k_8 + IL64(4)));}
          if (!(((NI64)(k_8 + IL64(3))) < n_7)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      if  (k_8 < n_7) {
        while  (NIM_TRUE) {
          {
            a_15 = ((NF64)(a_15 + ((NF64)(x_1[((NI64)(xo_4 + k_8))] * y_1[((NI64)(yo_4 + k_8))]))));
            k_8 = ((NI64)(k_8 + IL64(1)));}
          if (!(k_8 < n_7)) break;}}
      ;
      XC2QXB4Qlx_3: ;
      (*re_1) = ((NF64)(((NF64)(a_15 + b_0)) + ((NF64)(c_2 + d_7))));
      (*im_1) = 0.0;}}
  else {
    {
      NF64 rr_0 = 0.0;
      NF64 ii_0 = 0.0;
      NF64 ri_0 = 0.0;
      NF64 ir_0 = 0.0;
      if  (k_8 < n_7) {
        while  (NIM_TRUE) {
          {
            rr_0 = ((NF64)(rr_0 + ((NF64)(x_1[((NI64)(xo_4 + k_8))] * y_1[((NI64)(yo_4 + k_8))]))));
            ii_0 = ((NF64)(ii_0 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(1)))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(1)))]))));
            ri_0 = ((NF64)(ri_0 + ((NF64)(x_1[((NI64)(xo_4 + k_8))] * y_1[((NI64)(((NI64)(yo_4 + k_8)) + IL64(1)))]))));
            ir_0 = ((NF64)(ir_0 + ((NF64)(x_1[((NI64)(((NI64)(xo_4 + k_8)) + IL64(1)))] * y_1[((NI64)(yo_4 + k_8))]))));
            k_8 = ((NI64)(k_8 + IL64(2)));}
          if (!(k_8 < n_7)) break;}}
      ;
      XC2QXB4Qlx_5: ;
      if  (conjugate_1) {
        {
          (*re_1) = ((NF64)(rr_0 + ii_0));
          (*im_1) = ((NF64)(ri_0 - ir_0));}}
      else {
        {
          (*re_1) = ((NF64)(rr_0 - ii_0));
          (*im_1) = ((NF64)(ri_0 + ir_0));}}
      ;}}
  ;}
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
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2){
  if  ((!(i_6 < (*s_11).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_6))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_11).data_0[i_6] = elem_2;
      returnLabelX60Qh_1131: ;}}}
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
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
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
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9){
  memset(dest_10, ((int)IL64(0)), ((size_t)size_9));}
