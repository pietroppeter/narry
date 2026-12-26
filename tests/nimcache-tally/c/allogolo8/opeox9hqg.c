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
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1{
  ErrorCode_0_sysvq0asl fld_0;
  DType_0_dtyez3dct1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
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
static inline Index_0_braz3ue8c* getQ_11_Ipbuhzo1X60Qbody_0_opeox9hqg(openArray_0_Iud7g38_ans73xenm xX60Qb_4, NI64 idxX60Qb_1);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern DType_0_dtyez3dct1 operandDType_0_opsouyxpu(BinaryOp_0_opsouyxpu op_8, DType_0_dtyez3dct1 d_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binaryOver_0_bachjlq201(BinaryOp_0_opsouyxpu op_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_4, NB8 first_0, NB8 second_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_dtyez3dct1(DType_0_dtyez3dct1 a_1, DType_0_dtyez3dct1 b_1);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_1_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, NF64 v_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_2_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, NI64 v_2, NB8 comparing_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_4_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, Complex_0_Ilfacl51_ask5c81m5 v_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm add_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm subtract_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm negative_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_6_bes7hmm4v1(BinaryOp_0_opsouyxpu op_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NI64 v_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm divide_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm floorDivide_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm remainder_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm positive_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_7);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm powerOf_0_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7, NF64 n_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_32, NF64 x2_32);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_33, NI64 x2_33);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_3_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, NB8 v_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm less_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm lessEqual_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_17, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_17);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseInvert_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseAnd_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_25, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_25);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseOr_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_26, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_26);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseXor_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_27, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseLeftShift_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_28, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_28);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseRightShift_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_29, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_29);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matmul_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_33, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_33);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern NB8 sameShape_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a a_0, seq_0_Iotb7mc_alg6wab0a b_0);
extern string_0_sysvq0asl shapeText_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_2);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern LongString_0_sysvq0asl const strlit_0_I14803565864370819106_braz3ue8c;
extern ErrorCode_0_sysvq0asl write_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_13, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_6);
extern NB8 isPlain_0_opsouyxpu(BinaryOp_0_opsouyxpu op_7, DType_0_dtyez3dct1 d_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 update_0_bachjlq201(BinaryOp_0_opsouyxpu op_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_9, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm apply_0_funtz6gny(BinaryOp_0_opsouyxpu op_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_0);
extern string_0_sysvq0asl name_1_opsouyxpu(BinaryOp_0_opsouyxpu op_1);
extern NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0);
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
static inline NI64 len_6_Iq00o2l_ans73xenm(openArray_0_Iud7g38_ans73xenm a_23);
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1_ask5c81m5(seq_0_I2o7qlg1_ans73xenm* s_12, NI64 i_4);
extern NB8 picksItems_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm indices_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern ErrorCode_0_sysvq0asl assignWhere_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_13, openArray_0_Iud7g38_ans73xenm indices_12, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* value_2);
extern ErrorCode_0_sysvq0asl assign_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_12, openArray_0_Iud7g38_ans73xenm indices_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* value_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_3_funtz6gny(NF64 x_51, Backend_0_dis5o5k5u1 backend_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_6_funtz6gny(NI64 x_54, Backend_0_dis5o5k5u1 backend_7);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I3926707804419303285_opeox9hqg = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "` between "}
;
LongString_0_sysvq0asl const strlit_0_I2354722810803904219_opeox9hqg = {
  .fullLen_0 = IL64(38), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": it takes two arrays of bools or two "}
;
LongString_0_sysvq0asl const strlit_0_I11162136697668861719_opeox9hqg = {
  .fullLen_0 = IL64(61), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "of integers. In Nim it is weaker than a comparison: write (a "}
;
LongString_0_sysvq0asl const strlit_0_I14194836558132714725_opeox9hqg = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " b) == c"}
;
LongString_0_sysvq0asl const strlit_0_I2624352920135744600_opeox9hqg = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " in place: the answer has the shape "}
;
LongString_0_sysvq0asl const strlit_0_I16093726713939120939_opeox9hqg = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", which is not the shape "}
;
LongString_0_sysvq0asl const strlit_0_I12075008716041098778_opeox9hqg = {
  .fullLen_0 = IL64(32), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " of the array it is written into"}
;
LongString_0_sysvq0asl const strlit_0_I7820010568387184307_opeox9hqg = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " in place would write "}
;
LongString_0_sysvq0asl const strlit_0_I10656205351546817498_opeox9hqg = {
  .fullLen_0 = IL64(38), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": convert the array first, with astype"}
;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reusing_0_opeox9hqg(BinaryOp_0_opsouyxpu op_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_0, NB8 first_0, NB8 second_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_0;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&result_0));
  result_0.fld_0 = IL64(0);
  DType_0_dtyez3dct1 d1_1 = dtype_0_bachjlq201(x1_0);
  DType_0_dtyez3dct1 d2_1 = dtype_0_bachjlq201(x2_0);
  {
    if  ((!(d1_1 == d2_1))) {
      {
        goto X60QL_1;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_2 = operandDType_0_opsouyxpu(op_0, d1_1);
      if  ((!(X60Qx_2 == d1_1))) {
        {
          goto X60QL_1;}}
      ;}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = binaryOver_0_bachjlq201(op_0, x1_0, x2_0, first_0, second_0);
    if  (X60QcanRaise_0.fld_0) {
      result_0.fld_0 = X60QcanRaise_0.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_0);
      exc_0_sysvq0asl = X60QexitExc_0;
      return result_0;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&result_0.fld_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((*X60Qlhs_0));
    (*X60Qlhs_0) = X60QcanRaise_0.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&X60QcanRaise_0.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_0);}
  goto X60QL_0;
  X60QL_1: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_3 = resultType_0_dtyez3dct1(d1_1, d2_1);
    if  (X60Qx_3.fld_0) {
      result_0.fld_0 = X60Qx_3.fld_0;
      return result_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_4 = operandDType_0_opsouyxpu(op_0, X60Qx_3.fld_1);
    Backend_0_dis5o5k5u1 X60Qx_5 = backend_1_bachjlq201(x1_0);
    DType_0_dtyez3dct1 t_0 = fitted_0_defnmf4di(X60Qx_4, X60Qx_5);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_6 = astype_0_bachjlq201(x1_0, t_0, NIM_FALSE);
    if  (X60Qx_6.fld_0) {
      result_0.fld_0 = X60Qx_6.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_6);
      exc_0_sysvq0asl = X60QexitExc_1;
      return result_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_7 = astype_0_bachjlq201(x2_0, t_0, NIM_FALSE);
    if  (X60Qx_7.fld_0) {
      result_0.fld_0 = X60Qx_7.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_7);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_6);
      exc_0_sysvq0asl = X60QexitExc_2;
      return result_0;}
    ;
    NB8 X60Qx_8;
    if  (first_0) {
      {
        X60Qx_8 = NIM_TRUE;}}
    else {
      {
        X60Qx_8 = (!(d1_1 == t_0));}}
    ;
    NB8 X60Qx_9;
    if  (second_0) {
      {
        X60Qx_9 = NIM_TRUE;}}
    else {
      {
        X60Qx_9 = (!(d2_1 == t_0));}}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = binaryOver_0_bachjlq201(op_0, X60Qx_6.fld_1, X60Qx_7.fld_1, X60Qx_8, X60Qx_9);
    if  (X60QcanRaise_1.fld_0) {
      result_0.fld_0 = X60QcanRaise_1.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_7);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_6);
      exc_0_sysvq0asl = X60QexitExc_3;
      return result_0;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_1 = (&result_0.fld_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((*X60Qlhs_1));
    (*X60Qlhs_1) = X60QcanRaise_1.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&X60QcanRaise_1.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_6);}
  X60QL_0: ;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_1;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3 = (&(*(&result_1)).fld_1);
        {
          (*destX60Qh_3) = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_1.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(0), x1_1, x2_1, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_7 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_7) {
              NB8 X60QxX60Qh_8 = arcDec_0_sysvq0asl((&(*destX60Qh_7).r_00));
              if  (X60QxX60Qh_8) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_7).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_7);}
              ;}
            ;
            returnLabelX60Qh_9: ;}}
        returnLabelX60Qh_6: ;}}
    {
      {
        if  (x2_1) {
          NB8 X60QxX60Qh_11 = arcDec_0_sysvq0asl((&(*x2_1).r_00));
          if  (X60QxX60Qh_11) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_1).d_00);
            deallocFixed_0_sysvq0asl(x2_1);}
          ;}
        ;
        returnLabelX60Qh_12: ;}}
    {
      {
        if  (x1_1) {
          NB8 X60QxX60Qh_14 = arcDec_0_sysvq0asl((&(*x1_1).r_00));
          if  (X60QxX60Qh_14) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_1).d_00);
            deallocFixed_0_sysvq0asl(x1_1);}
          ;}
        ;
        returnLabelX60Qh_15: ;}}
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&result_1.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_16 = (*X60Qlhs_2);
    {
      if  (destX60Qh_16) {
        NB8 X60QxX60Qh_17 = arcDec_0_sysvq0asl((&(*destX60Qh_16).r_00));
        if  (X60QxX60Qh_17) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_16).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_16);}
        ;}
      ;
      returnLabelX60Qh_18: ;}}
  (*X60Qlhs_2) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_19 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_19) = NIM_NIL;
      returnLabelX60Qh_20: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_23 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_23) {
            NB8 X60QxX60Qh_24 = arcDec_0_sysvq0asl((&(*destX60Qh_23).r_00));
            if  (X60QxX60Qh_24) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_23).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_23);}
            ;}
          ;
          returnLabelX60Qh_25: ;}}
      returnLabelX60Qh_22: ;}}
  {
    {
      if  (x2_1) {
        NB8 X60QxX60Qh_27 = arcDec_0_sysvq0asl((&(*x2_1).r_00));
        if  (X60QxX60Qh_27) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_1).d_00);
          deallocFixed_0_sysvq0asl(x2_1);}
        ;}
      ;
      returnLabelX60Qh_28: ;}}
  {
    {
      if  (x1_1) {
        NB8 X60QxX60Qh_30 = arcDec_0_sysvq0asl((&(*x1_1).r_00));
        if  (X60QxX60Qh_30) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_1).d_00);
          deallocFixed_0_sysvq0asl(x1_1);}
        ;}
      ;
      returnLabelX60Qh_31: ;}}
  exc_0_sysvq0asl = X60QexitExc_5;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_2, NF64 x2_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_34 = (&(*(&result_2)).fld_1);
        {
          (*destX60Qh_34) = NIM_NIL;
          returnLabelX60Qh_35: ;}}
      returnLabelX60Qh_33: ;}}
  result_2.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_0 = beside_1_bes7hmm4v1(x1_2, x2_2);
  if  (n_0.fld_0) {
    result_2.fld_0 = n_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_38 = n_0.fld_1;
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
    {
      {
        if  (x1_2) {
          NB8 X60QxX60Qh_42 = arcDec_0_sysvq0asl((&(*x1_2).r_00));
          if  (X60QxX60Qh_42) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_2).d_00);
            deallocFixed_0_sysvq0asl(x1_2);}
          ;}
        ;
        returnLabelX60Qh_43: ;}}
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(0), x1_2, n_0.fld_1, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_2.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_46 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_46) {
              NB8 X60QxX60Qh_47 = arcDec_0_sysvq0asl((&(*destX60Qh_46).r_00));
              if  (X60QxX60Qh_47) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_46).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_46);}
              ;}
            ;
            returnLabelX60Qh_48: ;}}
        returnLabelX60Qh_45: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_51 = n_0.fld_1;
          {
            if  (destX60Qh_51) {
              NB8 X60QxX60Qh_52 = arcDec_0_sysvq0asl((&(*destX60Qh_51).r_00));
              if  (X60QxX60Qh_52) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_51).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_51);}
              ;}
            ;
            returnLabelX60Qh_53: ;}}
        returnLabelX60Qh_50: ;}}
    {
      {
        if  (x1_2) {
          NB8 X60QxX60Qh_55 = arcDec_0_sysvq0asl((&(*x1_2).r_00));
          if  (X60QxX60Qh_55) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_2).d_00);
            deallocFixed_0_sysvq0asl(x1_2);}
          ;}
        ;
        returnLabelX60Qh_56: ;}}
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_3 = (&result_2.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_57 = (*X60Qlhs_3);
    {
      if  (destX60Qh_57) {
        NB8 X60QxX60Qh_58 = arcDec_0_sysvq0asl((&(*destX60Qh_57).r_00));
        if  (X60QxX60Qh_58) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_57).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_57);}
        ;}
      ;
      returnLabelX60Qh_59: ;}}
  (*X60Qlhs_3) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_60 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_60) = NIM_NIL;
      returnLabelX60Qh_61: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_64 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_69 = n_0.fld_1;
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
      if  (x1_2) {
        NB8 X60QxX60Qh_73 = arcDec_0_sysvq0asl((&(*x1_2).r_00));
        if  (X60QxX60Qh_73) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_2).d_00);
          deallocFixed_0_sysvq0asl(x1_2);}
        ;}
      ;
      returnLabelX60Qh_74: ;}}
  exc_0_sysvq0asl = X60QexitExc_8;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, NI64 x2_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_77 = (&(*(&result_3)).fld_1);
        {
          (*destX60Qh_77) = NIM_NIL;
          returnLabelX60Qh_78: ;}}
      returnLabelX60Qh_76: ;}}
  result_3.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_1 = beside_2_bes7hmm4v1(x1_3, x2_3, NIM_FALSE);
  if  (n_1.fld_0) {
    result_3.fld_0 = n_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_81 = n_1.fld_1;
          {
            if  (destX60Qh_81) {
              NB8 X60QxX60Qh_82 = arcDec_0_sysvq0asl((&(*destX60Qh_81).r_00));
              if  (X60QxX60Qh_82) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_81).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_81);}
              ;}
            ;
            returnLabelX60Qh_83: ;}}
        returnLabelX60Qh_80: ;}}
    {
      {
        if  (x1_3) {
          NB8 X60QxX60Qh_85 = arcDec_0_sysvq0asl((&(*x1_3).r_00));
          if  (X60QxX60Qh_85) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_3).d_00);
            deallocFixed_0_sysvq0asl(x1_3);}
          ;}
        ;
        returnLabelX60Qh_86: ;}}
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(0), x1_3, n_1.fld_1, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_3.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_89 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_94 = n_1.fld_1;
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
    {
      {
        if  (x1_3) {
          NB8 X60QxX60Qh_98 = arcDec_0_sysvq0asl((&(*x1_3).r_00));
          if  (X60QxX60Qh_98) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_3).d_00);
            deallocFixed_0_sysvq0asl(x1_3);}
          ;}
        ;
        returnLabelX60Qh_99: ;}}
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_3.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_100 = (*X60Qlhs_4);
    {
      if  (destX60Qh_100) {
        NB8 X60QxX60Qh_101 = arcDec_0_sysvq0asl((&(*destX60Qh_100).r_00));
        if  (X60QxX60Qh_101) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_100).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_100);}
        ;}
      ;
      returnLabelX60Qh_102: ;}}
  (*X60Qlhs_4) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_103 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_103) = NIM_NIL;
      returnLabelX60Qh_104: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_107 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_107) {
            NB8 X60QxX60Qh_108 = arcDec_0_sysvq0asl((&(*destX60Qh_107).r_00));
            if  (X60QxX60Qh_108) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_107).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_107);}
            ;}
          ;
          returnLabelX60Qh_109: ;}}
      returnLabelX60Qh_106: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_112 = n_1.fld_1;
        {
          if  (destX60Qh_112) {
            NB8 X60QxX60Qh_113 = arcDec_0_sysvq0asl((&(*destX60Qh_112).r_00));
            if  (X60QxX60Qh_113) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_112).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_112);}
            ;}
          ;
          returnLabelX60Qh_114: ;}}
      returnLabelX60Qh_111: ;}}
  {
    {
      if  (x1_3) {
        NB8 X60QxX60Qh_116 = arcDec_0_sysvq0asl((&(*x1_3).r_00));
        if  (X60QxX60Qh_116) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_3).d_00);
          deallocFixed_0_sysvq0asl(x1_3);}
        ;}
      ;
      returnLabelX60Qh_117: ;}}
  exc_0_sysvq0asl = X60QexitExc_11;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_3_opeox9hqg(NF64 x1_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_4;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_120 = (&(*(&result_4)).fld_1);
        {
          (*destX60Qh_120) = NIM_NIL;
          returnLabelX60Qh_121: ;}}
      returnLabelX60Qh_119: ;}}
  result_4.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_2 = beside_1_bes7hmm4v1(x2_4, x1_4);
  if  (n_2.fld_0) {
    result_4.fld_0 = n_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_124 = n_2.fld_1;
          {
            if  (destX60Qh_124) {
              NB8 X60QxX60Qh_125 = arcDec_0_sysvq0asl((&(*destX60Qh_124).r_00));
              if  (X60QxX60Qh_125) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_124).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_124);}
              ;}
            ;
            returnLabelX60Qh_126: ;}}
        returnLabelX60Qh_123: ;}}
    {
      {
        if  (x2_4) {
          NB8 X60QxX60Qh_128 = arcDec_0_sysvq0asl((&(*x2_4).r_00));
          if  (X60QxX60Qh_128) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_4).d_00);
            deallocFixed_0_sysvq0asl(x2_4);}
          ;}
        ;
        returnLabelX60Qh_129: ;}}
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(0), n_2.fld_1, x2_4, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_4.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_132 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_132) {
              NB8 X60QxX60Qh_133 = arcDec_0_sysvq0asl((&(*destX60Qh_132).r_00));
              if  (X60QxX60Qh_133) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_132).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_132);}
              ;}
            ;
            returnLabelX60Qh_134: ;}}
        returnLabelX60Qh_131: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_137 = n_2.fld_1;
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
        if  (x2_4) {
          NB8 X60QxX60Qh_141 = arcDec_0_sysvq0asl((&(*x2_4).r_00));
          if  (X60QxX60Qh_141) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_4).d_00);
            deallocFixed_0_sysvq0asl(x2_4);}
          ;}
        ;
        returnLabelX60Qh_142: ;}}
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_5 = (&result_4.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_143 = (*X60Qlhs_5);
    {
      if  (destX60Qh_143) {
        NB8 X60QxX60Qh_144 = arcDec_0_sysvq0asl((&(*destX60Qh_143).r_00));
        if  (X60QxX60Qh_144) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_143).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_143);}
        ;}
      ;
      returnLabelX60Qh_145: ;}}
  (*X60Qlhs_5) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_146 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_146) = NIM_NIL;
      returnLabelX60Qh_147: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_150 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_155 = n_2.fld_1;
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
  {
    {
      if  (x2_4) {
        NB8 X60QxX60Qh_159 = arcDec_0_sysvq0asl((&(*x2_4).r_00));
        if  (X60QxX60Qh_159) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_4).d_00);
          deallocFixed_0_sysvq0asl(x2_4);}
        ;}
      ;
      returnLabelX60Qh_160: ;}}
  exc_0_sysvq0asl = X60QexitExc_14;
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_4_opeox9hqg(NI64 x1_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_163 = (&(*(&result_5)).fld_1);
        {
          (*destX60Qh_163) = NIM_NIL;
          returnLabelX60Qh_164: ;}}
      returnLabelX60Qh_162: ;}}
  result_5.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_3 = beside_2_bes7hmm4v1(x2_5, x1_5, NIM_FALSE);
  if  (n_3.fld_0) {
    result_5.fld_0 = n_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_167 = n_3.fld_1;
          {
            if  (destX60Qh_167) {
              NB8 X60QxX60Qh_168 = arcDec_0_sysvq0asl((&(*destX60Qh_167).r_00));
              if  (X60QxX60Qh_168) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_167).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_167);}
              ;}
            ;
            returnLabelX60Qh_169: ;}}
        returnLabelX60Qh_166: ;}}
    {
      {
        if  (x2_5) {
          NB8 X60QxX60Qh_171 = arcDec_0_sysvq0asl((&(*x2_5).r_00));
          if  (X60QxX60Qh_171) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_5).d_00);
            deallocFixed_0_sysvq0asl(x2_5);}
          ;}
        ;
        returnLabelX60Qh_172: ;}}
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(0), n_3.fld_1, x2_5, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_5.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_175 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_180 = n_3.fld_1;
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
    {
      {
        if  (x2_5) {
          NB8 X60QxX60Qh_184 = arcDec_0_sysvq0asl((&(*x2_5).r_00));
          if  (X60QxX60Qh_184) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_5).d_00);
            deallocFixed_0_sysvq0asl(x2_5);}
          ;}
        ;
        returnLabelX60Qh_185: ;}}
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_6 = (&result_5.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_186 = (*X60Qlhs_6);
    {
      if  (destX60Qh_186) {
        NB8 X60QxX60Qh_187 = arcDec_0_sysvq0asl((&(*destX60Qh_186).r_00));
        if  (X60QxX60Qh_187) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_186).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_186);}
        ;}
      ;
      returnLabelX60Qh_188: ;}}
  (*X60Qlhs_6) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_189 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_189) = NIM_NIL;
      returnLabelX60Qh_190: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_193 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_198 = n_3.fld_1;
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
  {
    {
      if  (x2_5) {
        NB8 X60QxX60Qh_202 = arcDec_0_sysvq0asl((&(*x2_5).r_00));
        if  (X60QxX60Qh_202) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_5).d_00);
          deallocFixed_0_sysvq0asl(x2_5);}
        ;}
      ;
      returnLabelX60Qh_203: ;}}
  exc_0_sysvq0asl = X60QexitExc_17;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_5_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_6, Complex_0_Ilfacl51_ask5c81m5 x2_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_6;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_206 = (&(*(&result_6)).fld_1);
        {
          (*destX60Qh_206) = NIM_NIL;
          returnLabelX60Qh_207: ;}}
      returnLabelX60Qh_205: ;}}
  result_6.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_10 = beside_4_bes7hmm4v1(x1_6, x2_6);
  if  (X60Qx_10.fld_0) {
    result_6.fld_0 = X60Qx_10.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_210 = X60Qx_10.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = add_0_funtz6gny(x1_6, X60Qx_10.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_6.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_215 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_215) {
              NB8 X60QxX60Qh_216 = arcDec_0_sysvq0asl((&(*destX60Qh_215).r_00));
              if  (X60QxX60Qh_216) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_215).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_215);}
              ;}
            ;
            returnLabelX60Qh_217: ;}}
        returnLabelX60Qh_214: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_220 = X60Qx_10.fld_1;
          {
            if  (destX60Qh_220) {
              NB8 X60QxX60Qh_221 = arcDec_0_sysvq0asl((&(*destX60Qh_220).r_00));
              if  (X60QxX60Qh_221) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_220).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_220);}
              ;}
            ;
            returnLabelX60Qh_222: ;}}
        returnLabelX60Qh_219: ;}}
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&result_6.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_223 = (*X60Qlhs_7);
    {
      if  (destX60Qh_223) {
        NB8 X60QxX60Qh_224 = arcDec_0_sysvq0asl((&(*destX60Qh_223).r_00));
        if  (X60QxX60Qh_224) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_223).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_223);}
        ;}
      ;
      returnLabelX60Qh_225: ;}}
  (*X60Qlhs_7) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_226 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_226) = NIM_NIL;
      returnLabelX60Qh_227: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_230 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_230) {
            NB8 X60QxX60Qh_231 = arcDec_0_sysvq0asl((&(*destX60Qh_230).r_00));
            if  (X60QxX60Qh_231) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_230).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_230);}
            ;}
          ;
          returnLabelX60Qh_232: ;}}
      returnLabelX60Qh_229: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_235 = X60Qx_10.fld_1;
        {
          if  (destX60Qh_235) {
            NB8 X60QxX60Qh_236 = arcDec_0_sysvq0asl((&(*destX60Qh_235).r_00));
            if  (X60QxX60Qh_236) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_235).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_235);}
            ;}
          ;
          returnLabelX60Qh_237: ;}}
      returnLabelX60Qh_234: ;}}
  exc_0_sysvq0asl = X60QexitExc_20;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_6_opeox9hqg(Complex_0_Ilfacl51_ask5c81m5 x1_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_240 = (&(*(&result_7)).fld_1);
        {
          (*destX60Qh_240) = NIM_NIL;
          returnLabelX60Qh_241: ;}}
      returnLabelX60Qh_239: ;}}
  result_7.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_11 = beside_4_bes7hmm4v1(x2_7, x1_7);
  if  (X60Qx_11.fld_0) {
    result_7.fld_0 = X60Qx_11.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_244 = X60Qx_11.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = add_0_funtz6gny(X60Qx_11.fld_1, x2_7);
  if  (X60QcanRaise_0.fld_0) {
    result_7.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_249 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_254 = X60Qx_11.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&result_7.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_257 = (*X60Qlhs_8);
    {
      if  (destX60Qh_257) {
        NB8 X60QxX60Qh_258 = arcDec_0_sysvq0asl((&(*destX60Qh_257).r_00));
        if  (X60QxX60Qh_258) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_257).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_257);}
        ;}
      ;
      returnLabelX60Qh_259: ;}}
  (*X60Qlhs_8) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_260 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_260) = NIM_NIL;
      returnLabelX60Qh_261: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_264 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_264) {
            NB8 X60QxX60Qh_265 = arcDec_0_sysvq0asl((&(*destX60Qh_264).r_00));
            if  (X60QxX60Qh_265) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_264).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_264);}
            ;}
          ;
          returnLabelX60Qh_266: ;}}
      returnLabelX60Qh_263: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_269 = X60Qx_11.fld_1;
        {
          if  (destX60Qh_269) {
            NB8 X60QxX60Qh_270 = arcDec_0_sysvq0asl((&(*destX60Qh_269).r_00));
            if  (X60QxX60Qh_270) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_269).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_269);}
            ;}
          ;
          returnLabelX60Qh_271: ;}}
      returnLabelX60Qh_268: ;}}
  exc_0_sysvq0asl = X60QexitExc_23;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_8;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_274 = (&(*(&result_8)).fld_1);
        {
          (*destX60Qh_274) = NIM_NIL;
          returnLabelX60Qh_275: ;}}
      returnLabelX60Qh_273: ;}}
  result_8.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(1), x1_8, x2_8, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_8.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_278 = X60QcanRaise_0.fld_1;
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
        if  (x2_8) {
          NB8 X60QxX60Qh_282 = arcDec_0_sysvq0asl((&(*x2_8).r_00));
          if  (X60QxX60Qh_282) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_8).d_00);
            deallocFixed_0_sysvq0asl(x2_8);}
          ;}
        ;
        returnLabelX60Qh_283: ;}}
    {
      {
        if  (x1_8) {
          NB8 X60QxX60Qh_285 = arcDec_0_sysvq0asl((&(*x1_8).r_00));
          if  (X60QxX60Qh_285) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_8).d_00);
            deallocFixed_0_sysvq0asl(x1_8);}
          ;}
        ;
        returnLabelX60Qh_286: ;}}
    exc_0_sysvq0asl = X60QexitExc_24;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_9 = (&result_8.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_287 = (*X60Qlhs_9);
    {
      if  (destX60Qh_287) {
        NB8 X60QxX60Qh_288 = arcDec_0_sysvq0asl((&(*destX60Qh_287).r_00));
        if  (X60QxX60Qh_288) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_287).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_287);}
        ;}
      ;
      returnLabelX60Qh_289: ;}}
  (*X60Qlhs_9) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_290 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_290) = NIM_NIL;
      returnLabelX60Qh_291: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_294 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_294) {
            NB8 X60QxX60Qh_295 = arcDec_0_sysvq0asl((&(*destX60Qh_294).r_00));
            if  (X60QxX60Qh_295) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_294).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_294);}
            ;}
          ;
          returnLabelX60Qh_296: ;}}
      returnLabelX60Qh_293: ;}}
  {
    {
      if  (x2_8) {
        NB8 X60QxX60Qh_298 = arcDec_0_sysvq0asl((&(*x2_8).r_00));
        if  (X60QxX60Qh_298) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_8).d_00);
          deallocFixed_0_sysvq0asl(x2_8);}
        ;}
      ;
      returnLabelX60Qh_299: ;}}
  {
    {
      if  (x1_8) {
        NB8 X60QxX60Qh_301 = arcDec_0_sysvq0asl((&(*x1_8).r_00));
        if  (X60QxX60Qh_301) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_8).d_00);
          deallocFixed_0_sysvq0asl(x1_8);}
        ;}
      ;
      returnLabelX60Qh_302: ;}}
  exc_0_sysvq0asl = X60QexitExc_25;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_9, NF64 x2_9){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_9;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_305 = (&(*(&result_9)).fld_1);
        {
          (*destX60Qh_305) = NIM_NIL;
          returnLabelX60Qh_306: ;}}
      returnLabelX60Qh_304: ;}}
  result_9.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_4 = beside_1_bes7hmm4v1(x1_9, x2_9);
  if  (n_4.fld_0) {
    result_9.fld_0 = n_4.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_309 = n_4.fld_1;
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
    {
      {
        if  (x1_9) {
          NB8 X60QxX60Qh_313 = arcDec_0_sysvq0asl((&(*x1_9).r_00));
          if  (X60QxX60Qh_313) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_9).d_00);
            deallocFixed_0_sysvq0asl(x1_9);}
          ;}
        ;
        returnLabelX60Qh_314: ;}}
    exc_0_sysvq0asl = X60QexitExc_26;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(1), x1_9, n_4.fld_1, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_9.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_317 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_317) {
              NB8 X60QxX60Qh_318 = arcDec_0_sysvq0asl((&(*destX60Qh_317).r_00));
              if  (X60QxX60Qh_318) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_317).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_317);}
              ;}
            ;
            returnLabelX60Qh_319: ;}}
        returnLabelX60Qh_316: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_322 = n_4.fld_1;
          {
            if  (destX60Qh_322) {
              NB8 X60QxX60Qh_323 = arcDec_0_sysvq0asl((&(*destX60Qh_322).r_00));
              if  (X60QxX60Qh_323) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_322).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_322);}
              ;}
            ;
            returnLabelX60Qh_324: ;}}
        returnLabelX60Qh_321: ;}}
    {
      {
        if  (x1_9) {
          NB8 X60QxX60Qh_326 = arcDec_0_sysvq0asl((&(*x1_9).r_00));
          if  (X60QxX60Qh_326) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_9).d_00);
            deallocFixed_0_sysvq0asl(x1_9);}
          ;}
        ;
        returnLabelX60Qh_327: ;}}
    exc_0_sysvq0asl = X60QexitExc_27;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&result_9.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_328 = (*X60Qlhs_10);
    {
      if  (destX60Qh_328) {
        NB8 X60QxX60Qh_329 = arcDec_0_sysvq0asl((&(*destX60Qh_328).r_00));
        if  (X60QxX60Qh_329) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_328).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_328);}
        ;}
      ;
      returnLabelX60Qh_330: ;}}
  (*X60Qlhs_10) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_331 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_331) = NIM_NIL;
      returnLabelX60Qh_332: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_335 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_335) {
            NB8 X60QxX60Qh_336 = arcDec_0_sysvq0asl((&(*destX60Qh_335).r_00));
            if  (X60QxX60Qh_336) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_335).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_335);}
            ;}
          ;
          returnLabelX60Qh_337: ;}}
      returnLabelX60Qh_334: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_340 = n_4.fld_1;
        {
          if  (destX60Qh_340) {
            NB8 X60QxX60Qh_341 = arcDec_0_sysvq0asl((&(*destX60Qh_340).r_00));
            if  (X60QxX60Qh_341) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_340).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_340);}
            ;}
          ;
          returnLabelX60Qh_342: ;}}
      returnLabelX60Qh_339: ;}}
  {
    {
      if  (x1_9) {
        NB8 X60QxX60Qh_344 = arcDec_0_sysvq0asl((&(*x1_9).r_00));
        if  (X60QxX60Qh_344) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_9).d_00);
          deallocFixed_0_sysvq0asl(x1_9);}
        ;}
      ;
      returnLabelX60Qh_345: ;}}
  exc_0_sysvq0asl = X60QexitExc_28;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_10, NI64 x2_10){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_10;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_348 = (&(*(&result_10)).fld_1);
        {
          (*destX60Qh_348) = NIM_NIL;
          returnLabelX60Qh_349: ;}}
      returnLabelX60Qh_347: ;}}
  result_10.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_5 = beside_2_bes7hmm4v1(x1_10, x2_10, NIM_FALSE);
  if  (n_5.fld_0) {
    result_10.fld_0 = n_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_352 = n_5.fld_1;
          {
            if  (destX60Qh_352) {
              NB8 X60QxX60Qh_353 = arcDec_0_sysvq0asl((&(*destX60Qh_352).r_00));
              if  (X60QxX60Qh_353) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_352).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_352);}
              ;}
            ;
            returnLabelX60Qh_354: ;}}
        returnLabelX60Qh_351: ;}}
    {
      {
        if  (x1_10) {
          NB8 X60QxX60Qh_356 = arcDec_0_sysvq0asl((&(*x1_10).r_00));
          if  (X60QxX60Qh_356) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_10).d_00);
            deallocFixed_0_sysvq0asl(x1_10);}
          ;}
        ;
        returnLabelX60Qh_357: ;}}
    exc_0_sysvq0asl = X60QexitExc_29;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(1), x1_10, n_5.fld_1, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_10.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_360 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_365 = n_5.fld_1;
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
        if  (x1_10) {
          NB8 X60QxX60Qh_369 = arcDec_0_sysvq0asl((&(*x1_10).r_00));
          if  (X60QxX60Qh_369) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_10).d_00);
            deallocFixed_0_sysvq0asl(x1_10);}
          ;}
        ;
        returnLabelX60Qh_370: ;}}
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_10;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_10.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_371 = (*X60Qlhs_11);
    {
      if  (destX60Qh_371) {
        NB8 X60QxX60Qh_372 = arcDec_0_sysvq0asl((&(*destX60Qh_371).r_00));
        if  (X60QxX60Qh_372) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_371).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_371);}
        ;}
      ;
      returnLabelX60Qh_373: ;}}
  (*X60Qlhs_11) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_374 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_374) = NIM_NIL;
      returnLabelX60Qh_375: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_378 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_383 = n_5.fld_1;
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
      if  (x1_10) {
        NB8 X60QxX60Qh_387 = arcDec_0_sysvq0asl((&(*x1_10).r_00));
        if  (X60QxX60Qh_387) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_10).d_00);
          deallocFixed_0_sysvq0asl(x1_10);}
        ;}
      ;
      returnLabelX60Qh_388: ;}}
  exc_0_sysvq0asl = X60QexitExc_31;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_3_opeox9hqg(NF64 x1_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_11){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_11;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_391 = (&(*(&result_11)).fld_1);
        {
          (*destX60Qh_391) = NIM_NIL;
          returnLabelX60Qh_392: ;}}
      returnLabelX60Qh_390: ;}}
  result_11.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_6 = beside_1_bes7hmm4v1(x2_11, x1_11);
  if  (n_6.fld_0) {
    result_11.fld_0 = n_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_395 = n_6.fld_1;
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
    {
      {
        if  (x2_11) {
          NB8 X60QxX60Qh_399 = arcDec_0_sysvq0asl((&(*x2_11).r_00));
          if  (X60QxX60Qh_399) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_11).d_00);
            deallocFixed_0_sysvq0asl(x2_11);}
          ;}
        ;
        returnLabelX60Qh_400: ;}}
    exc_0_sysvq0asl = X60QexitExc_32;
    return result_11;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(1), n_6.fld_1, x2_11, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_11.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_403 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_408 = n_6.fld_1;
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
        if  (x2_11) {
          NB8 X60QxX60Qh_412 = arcDec_0_sysvq0asl((&(*x2_11).r_00));
          if  (X60QxX60Qh_412) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_11).d_00);
            deallocFixed_0_sysvq0asl(x2_11);}
          ;}
        ;
        returnLabelX60Qh_413: ;}}
    exc_0_sysvq0asl = X60QexitExc_33;
    return result_11;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_11.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_414 = (*X60Qlhs_12);
    {
      if  (destX60Qh_414) {
        NB8 X60QxX60Qh_415 = arcDec_0_sysvq0asl((&(*destX60Qh_414).r_00));
        if  (X60QxX60Qh_415) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_414).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_414);}
        ;}
      ;
      returnLabelX60Qh_416: ;}}
  (*X60Qlhs_12) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_417 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_417) = NIM_NIL;
      returnLabelX60Qh_418: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_421 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_421) {
            NB8 X60QxX60Qh_422 = arcDec_0_sysvq0asl((&(*destX60Qh_421).r_00));
            if  (X60QxX60Qh_422) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_421).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_421);}
            ;}
          ;
          returnLabelX60Qh_423: ;}}
      returnLabelX60Qh_420: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_426 = n_6.fld_1;
        {
          if  (destX60Qh_426) {
            NB8 X60QxX60Qh_427 = arcDec_0_sysvq0asl((&(*destX60Qh_426).r_00));
            if  (X60QxX60Qh_427) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_426).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_426);}
            ;}
          ;
          returnLabelX60Qh_428: ;}}
      returnLabelX60Qh_425: ;}}
  {
    {
      if  (x2_11) {
        NB8 X60QxX60Qh_430 = arcDec_0_sysvq0asl((&(*x2_11).r_00));
        if  (X60QxX60Qh_430) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_11).d_00);
          deallocFixed_0_sysvq0asl(x2_11);}
        ;}
      ;
      returnLabelX60Qh_431: ;}}
  exc_0_sysvq0asl = X60QexitExc_34;
  return result_11;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_4_opeox9hqg(NI64 x1_12, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_12){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_12;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_434 = (&(*(&result_12)).fld_1);
        {
          (*destX60Qh_434) = NIM_NIL;
          returnLabelX60Qh_435: ;}}
      returnLabelX60Qh_433: ;}}
  result_12.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_7 = beside_2_bes7hmm4v1(x2_12, x1_12, NIM_FALSE);
  if  (n_7.fld_0) {
    result_12.fld_0 = n_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_438 = n_7.fld_1;
          {
            if  (destX60Qh_438) {
              NB8 X60QxX60Qh_439 = arcDec_0_sysvq0asl((&(*destX60Qh_438).r_00));
              if  (X60QxX60Qh_439) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_438).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_438);}
              ;}
            ;
            returnLabelX60Qh_440: ;}}
        returnLabelX60Qh_437: ;}}
    {
      {
        if  (x2_12) {
          NB8 X60QxX60Qh_442 = arcDec_0_sysvq0asl((&(*x2_12).r_00));
          if  (X60QxX60Qh_442) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_12).d_00);
            deallocFixed_0_sysvq0asl(x2_12);}
          ;}
        ;
        returnLabelX60Qh_443: ;}}
    exc_0_sysvq0asl = X60QexitExc_35;
    return result_12;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(1), n_7.fld_1, x2_12, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_12.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_446 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_446) {
              NB8 X60QxX60Qh_447 = arcDec_0_sysvq0asl((&(*destX60Qh_446).r_00));
              if  (X60QxX60Qh_447) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_446).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_446);}
              ;}
            ;
            returnLabelX60Qh_448: ;}}
        returnLabelX60Qh_445: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_451 = n_7.fld_1;
          {
            if  (destX60Qh_451) {
              NB8 X60QxX60Qh_452 = arcDec_0_sysvq0asl((&(*destX60Qh_451).r_00));
              if  (X60QxX60Qh_452) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_451).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_451);}
              ;}
            ;
            returnLabelX60Qh_453: ;}}
        returnLabelX60Qh_450: ;}}
    {
      {
        if  (x2_12) {
          NB8 X60QxX60Qh_455 = arcDec_0_sysvq0asl((&(*x2_12).r_00));
          if  (X60QxX60Qh_455) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_12).d_00);
            deallocFixed_0_sysvq0asl(x2_12);}
          ;}
        ;
        returnLabelX60Qh_456: ;}}
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_12;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_13 = (&result_12.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_457 = (*X60Qlhs_13);
    {
      if  (destX60Qh_457) {
        NB8 X60QxX60Qh_458 = arcDec_0_sysvq0asl((&(*destX60Qh_457).r_00));
        if  (X60QxX60Qh_458) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_457).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_457);}
        ;}
      ;
      returnLabelX60Qh_459: ;}}
  (*X60Qlhs_13) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_460 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_460) = NIM_NIL;
      returnLabelX60Qh_461: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_464 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_469 = n_7.fld_1;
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
      if  (x2_12) {
        NB8 X60QxX60Qh_473 = arcDec_0_sysvq0asl((&(*x2_12).r_00));
        if  (X60QxX60Qh_473) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_12).d_00);
          deallocFixed_0_sysvq0asl(x2_12);}
        ;}
      ;
      returnLabelX60Qh_474: ;}}
  exc_0_sysvq0asl = X60QexitExc_37;
  return result_12;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_5_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_13, Complex_0_Ilfacl51_ask5c81m5 x2_13){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_13;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_477 = (&(*(&result_13)).fld_1);
        {
          (*destX60Qh_477) = NIM_NIL;
          returnLabelX60Qh_478: ;}}
      returnLabelX60Qh_476: ;}}
  result_13.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_12 = beside_4_bes7hmm4v1(x1_13, x2_13);
  if  (X60Qx_12.fld_0) {
    result_13.fld_0 = X60Qx_12.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_481 = X60Qx_12.fld_1;
          {
            if  (destX60Qh_481) {
              NB8 X60QxX60Qh_482 = arcDec_0_sysvq0asl((&(*destX60Qh_481).r_00));
              if  (X60QxX60Qh_482) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_481).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_481);}
              ;}
            ;
            returnLabelX60Qh_483: ;}}
        returnLabelX60Qh_480: ;}}
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_13;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = subtract_0_funtz6gny(x1_13, X60Qx_12.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_13.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_486 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_486) {
              NB8 X60QxX60Qh_487 = arcDec_0_sysvq0asl((&(*destX60Qh_486).r_00));
              if  (X60QxX60Qh_487) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_486).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_486);}
              ;}
            ;
            returnLabelX60Qh_488: ;}}
        returnLabelX60Qh_485: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_491 = X60Qx_12.fld_1;
          {
            if  (destX60Qh_491) {
              NB8 X60QxX60Qh_492 = arcDec_0_sysvq0asl((&(*destX60Qh_491).r_00));
              if  (X60QxX60Qh_492) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_491).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_491);}
              ;}
            ;
            returnLabelX60Qh_493: ;}}
        returnLabelX60Qh_490: ;}}
    exc_0_sysvq0asl = X60QexitExc_39;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_14 = (&result_13.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_494 = (*X60Qlhs_14);
    {
      if  (destX60Qh_494) {
        NB8 X60QxX60Qh_495 = arcDec_0_sysvq0asl((&(*destX60Qh_494).r_00));
        if  (X60QxX60Qh_495) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_494).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_494);}
        ;}
      ;
      returnLabelX60Qh_496: ;}}
  (*X60Qlhs_14) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_497 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_497) = NIM_NIL;
      returnLabelX60Qh_498: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_501 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_501) {
            NB8 X60QxX60Qh_502 = arcDec_0_sysvq0asl((&(*destX60Qh_501).r_00));
            if  (X60QxX60Qh_502) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_501).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_501);}
            ;}
          ;
          returnLabelX60Qh_503: ;}}
      returnLabelX60Qh_500: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_506 = X60Qx_12.fld_1;
        {
          if  (destX60Qh_506) {
            NB8 X60QxX60Qh_507 = arcDec_0_sysvq0asl((&(*destX60Qh_506).r_00));
            if  (X60QxX60Qh_507) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_506).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_506);}
            ;}
          ;
          returnLabelX60Qh_508: ;}}
      returnLabelX60Qh_505: ;}}
  exc_0_sysvq0asl = X60QexitExc_40;
  return result_13;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_6_opeox9hqg(Complex_0_Ilfacl51_ask5c81m5 x1_14, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_14){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_14;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_511 = (&(*(&result_14)).fld_1);
        {
          (*destX60Qh_511) = NIM_NIL;
          returnLabelX60Qh_512: ;}}
      returnLabelX60Qh_510: ;}}
  result_14.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_13 = beside_4_bes7hmm4v1(x2_14, x1_14);
  if  (X60Qx_13.fld_0) {
    result_14.fld_0 = X60Qx_13.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_515 = X60Qx_13.fld_1;
          {
            if  (destX60Qh_515) {
              NB8 X60QxX60Qh_516 = arcDec_0_sysvq0asl((&(*destX60Qh_515).r_00));
              if  (X60QxX60Qh_516) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_515).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_515);}
              ;}
            ;
            returnLabelX60Qh_517: ;}}
        returnLabelX60Qh_514: ;}}
    exc_0_sysvq0asl = X60QexitExc_41;
    return result_14;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = subtract_0_funtz6gny(X60Qx_13.fld_1, x2_14);
  if  (X60QcanRaise_0.fld_0) {
    result_14.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_520 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_520) {
              NB8 X60QxX60Qh_521 = arcDec_0_sysvq0asl((&(*destX60Qh_520).r_00));
              if  (X60QxX60Qh_521) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_520).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_520);}
              ;}
            ;
            returnLabelX60Qh_522: ;}}
        returnLabelX60Qh_519: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_525 = X60Qx_13.fld_1;
          {
            if  (destX60Qh_525) {
              NB8 X60QxX60Qh_526 = arcDec_0_sysvq0asl((&(*destX60Qh_525).r_00));
              if  (X60QxX60Qh_526) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_525).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_525);}
              ;}
            ;
            returnLabelX60Qh_527: ;}}
        returnLabelX60Qh_524: ;}}
    exc_0_sysvq0asl = X60QexitExc_42;
    return result_14;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&result_14.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_528 = (*X60Qlhs_15);
    {
      if  (destX60Qh_528) {
        NB8 X60QxX60Qh_529 = arcDec_0_sysvq0asl((&(*destX60Qh_528).r_00));
        if  (X60QxX60Qh_529) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_528).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_528);}
        ;}
      ;
      returnLabelX60Qh_530: ;}}
  (*X60Qlhs_15) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_531 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_531) = NIM_NIL;
      returnLabelX60Qh_532: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_535 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_535) {
            NB8 X60QxX60Qh_536 = arcDec_0_sysvq0asl((&(*destX60Qh_535).r_00));
            if  (X60QxX60Qh_536) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_535).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_535);}
            ;}
          ;
          returnLabelX60Qh_537: ;}}
      returnLabelX60Qh_534: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_540 = X60Qx_13.fld_1;
        {
          if  (destX60Qh_540) {
            NB8 X60QxX60Qh_541 = arcDec_0_sysvq0asl((&(*destX60Qh_540).r_00));
            if  (X60QxX60Qh_541) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_540).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_540);}
            ;}
          ;
          returnLabelX60Qh_542: ;}}
      returnLabelX60Qh_539: ;}}
  exc_0_sysvq0asl = X60QexitExc_43;
  return result_14;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_7_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_15;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_545 = (&(*(&result_15)).fld_1);
        {
          (*destX60Qh_545) = NIM_NIL;
          returnLabelX60Qh_546: ;}}
      returnLabelX60Qh_544: ;}}
  result_15.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = negative_0_funtz6gny(x_0);
  if  (X60QcanRaise_0.fld_0) {
    result_15.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_549 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_549) {
              NB8 X60QxX60Qh_550 = arcDec_0_sysvq0asl((&(*destX60Qh_549).r_00));
              if  (X60QxX60Qh_550) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_549).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_549);}
              ;}
            ;
            returnLabelX60Qh_551: ;}}
        returnLabelX60Qh_548: ;}}
    exc_0_sysvq0asl = X60QexitExc_44;
    return result_15;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_15.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_552 = (*X60Qlhs_16);
    {
      if  (destX60Qh_552) {
        NB8 X60QxX60Qh_553 = arcDec_0_sysvq0asl((&(*destX60Qh_552).r_00));
        if  (X60QxX60Qh_553) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_552).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_552);}
        ;}
      ;
      returnLabelX60Qh_554: ;}}
  (*X60Qlhs_16) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_555 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_555) = NIM_NIL;
      returnLabelX60Qh_556: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_559 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_559) {
            NB8 X60QxX60Qh_560 = arcDec_0_sysvq0asl((&(*destX60Qh_559).r_00));
            if  (X60QxX60Qh_560) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_559).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_559);}
            ;}
          ;
          returnLabelX60Qh_561: ;}}
      returnLabelX60Qh_558: ;}}
  exc_0_sysvq0asl = X60QexitExc_45;
  return result_15;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_16;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_564 = (&(*(&result_16)).fld_1);
        {
          (*destX60Qh_564) = NIM_NIL;
          returnLabelX60Qh_565: ;}}
      returnLabelX60Qh_563: ;}}
  result_16.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(2), x1_15, x2_15, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_16.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_568 = X60QcanRaise_0.fld_1;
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
        if  (x2_15) {
          NB8 X60QxX60Qh_572 = arcDec_0_sysvq0asl((&(*x2_15).r_00));
          if  (X60QxX60Qh_572) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_15).d_00);
            deallocFixed_0_sysvq0asl(x2_15);}
          ;}
        ;
        returnLabelX60Qh_573: ;}}
    {
      {
        if  (x1_15) {
          NB8 X60QxX60Qh_575 = arcDec_0_sysvq0asl((&(*x1_15).r_00));
          if  (X60QxX60Qh_575) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_15).d_00);
            deallocFixed_0_sysvq0asl(x1_15);}
          ;}
        ;
        returnLabelX60Qh_576: ;}}
    exc_0_sysvq0asl = X60QexitExc_46;
    return result_16;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&result_16.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_577 = (*X60Qlhs_17);
    {
      if  (destX60Qh_577) {
        NB8 X60QxX60Qh_578 = arcDec_0_sysvq0asl((&(*destX60Qh_577).r_00));
        if  (X60QxX60Qh_578) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_577).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_577);}
        ;}
      ;
      returnLabelX60Qh_579: ;}}
  (*X60Qlhs_17) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_580 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_580) = NIM_NIL;
      returnLabelX60Qh_581: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_584 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_584) {
            NB8 X60QxX60Qh_585 = arcDec_0_sysvq0asl((&(*destX60Qh_584).r_00));
            if  (X60QxX60Qh_585) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_584).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_584);}
            ;}
          ;
          returnLabelX60Qh_586: ;}}
      returnLabelX60Qh_583: ;}}
  {
    {
      if  (x2_15) {
        NB8 X60QxX60Qh_588 = arcDec_0_sysvq0asl((&(*x2_15).r_00));
        if  (X60QxX60Qh_588) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_15).d_00);
          deallocFixed_0_sysvq0asl(x2_15);}
        ;}
      ;
      returnLabelX60Qh_589: ;}}
  {
    {
      if  (x1_15) {
        NB8 X60QxX60Qh_591 = arcDec_0_sysvq0asl((&(*x1_15).r_00));
        if  (X60QxX60Qh_591) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_15).d_00);
          deallocFixed_0_sysvq0asl(x1_15);}
        ;}
      ;
      returnLabelX60Qh_592: ;}}
  exc_0_sysvq0asl = X60QexitExc_47;
  return result_16;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, NF64 x2_16){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_17;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_595 = (&(*(&result_17)).fld_1);
        {
          (*destX60Qh_595) = NIM_NIL;
          returnLabelX60Qh_596: ;}}
      returnLabelX60Qh_594: ;}}
  result_17.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_8 = beside_1_bes7hmm4v1(x1_16, x2_16);
  if  (n_8.fld_0) {
    result_17.fld_0 = n_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_599 = n_8.fld_1;
          {
            if  (destX60Qh_599) {
              NB8 X60QxX60Qh_600 = arcDec_0_sysvq0asl((&(*destX60Qh_599).r_00));
              if  (X60QxX60Qh_600) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_599).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_599);}
              ;}
            ;
            returnLabelX60Qh_601: ;}}
        returnLabelX60Qh_598: ;}}
    {
      {
        if  (x1_16) {
          NB8 X60QxX60Qh_603 = arcDec_0_sysvq0asl((&(*x1_16).r_00));
          if  (X60QxX60Qh_603) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_16).d_00);
            deallocFixed_0_sysvq0asl(x1_16);}
          ;}
        ;
        returnLabelX60Qh_604: ;}}
    exc_0_sysvq0asl = X60QexitExc_48;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(2), x1_16, n_8.fld_1, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_17.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_607 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_612 = n_8.fld_1;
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
        if  (x1_16) {
          NB8 X60QxX60Qh_616 = arcDec_0_sysvq0asl((&(*x1_16).r_00));
          if  (X60QxX60Qh_616) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_16).d_00);
            deallocFixed_0_sysvq0asl(x1_16);}
          ;}
        ;
        returnLabelX60Qh_617: ;}}
    exc_0_sysvq0asl = X60QexitExc_49;
    return result_17;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_17.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_618 = (*X60Qlhs_18);
    {
      if  (destX60Qh_618) {
        NB8 X60QxX60Qh_619 = arcDec_0_sysvq0asl((&(*destX60Qh_618).r_00));
        if  (X60QxX60Qh_619) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_618).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_618);}
        ;}
      ;
      returnLabelX60Qh_620: ;}}
  (*X60Qlhs_18) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_621 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_621) = NIM_NIL;
      returnLabelX60Qh_622: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_625 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_625) {
            NB8 X60QxX60Qh_626 = arcDec_0_sysvq0asl((&(*destX60Qh_625).r_00));
            if  (X60QxX60Qh_626) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_625).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_625);}
            ;}
          ;
          returnLabelX60Qh_627: ;}}
      returnLabelX60Qh_624: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_630 = n_8.fld_1;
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
  {
    {
      if  (x1_16) {
        NB8 X60QxX60Qh_634 = arcDec_0_sysvq0asl((&(*x1_16).r_00));
        if  (X60QxX60Qh_634) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_16).d_00);
          deallocFixed_0_sysvq0asl(x1_16);}
        ;}
      ;
      returnLabelX60Qh_635: ;}}
  exc_0_sysvq0asl = X60QexitExc_50;
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_17, NI64 x2_17){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_18;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_638 = (&(*(&result_18)).fld_1);
        {
          (*destX60Qh_638) = NIM_NIL;
          returnLabelX60Qh_639: ;}}
      returnLabelX60Qh_637: ;}}
  result_18.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_9 = beside_2_bes7hmm4v1(x1_17, x2_17, NIM_FALSE);
  if  (n_9.fld_0) {
    result_18.fld_0 = n_9.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_642 = n_9.fld_1;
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
        if  (x1_17) {
          NB8 X60QxX60Qh_646 = arcDec_0_sysvq0asl((&(*x1_17).r_00));
          if  (X60QxX60Qh_646) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_17).d_00);
            deallocFixed_0_sysvq0asl(x1_17);}
          ;}
        ;
        returnLabelX60Qh_647: ;}}
    exc_0_sysvq0asl = X60QexitExc_51;
    return result_18;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(2), x1_17, n_9.fld_1, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_18.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_650 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_655 = n_9.fld_1;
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
    {
      {
        if  (x1_17) {
          NB8 X60QxX60Qh_659 = arcDec_0_sysvq0asl((&(*x1_17).r_00));
          if  (X60QxX60Qh_659) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_17).d_00);
            deallocFixed_0_sysvq0asl(x1_17);}
          ;}
        ;
        returnLabelX60Qh_660: ;}}
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_18;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_19 = (&result_18.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_661 = (*X60Qlhs_19);
    {
      if  (destX60Qh_661) {
        NB8 X60QxX60Qh_662 = arcDec_0_sysvq0asl((&(*destX60Qh_661).r_00));
        if  (X60QxX60Qh_662) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_661).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_661);}
        ;}
      ;
      returnLabelX60Qh_663: ;}}
  (*X60Qlhs_19) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_664 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_664) = NIM_NIL;
      returnLabelX60Qh_665: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_668 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_673 = n_9.fld_1;
        {
          if  (destX60Qh_673) {
            NB8 X60QxX60Qh_674 = arcDec_0_sysvq0asl((&(*destX60Qh_673).r_00));
            if  (X60QxX60Qh_674) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_673).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_673);}
            ;}
          ;
          returnLabelX60Qh_675: ;}}
      returnLabelX60Qh_672: ;}}
  {
    {
      if  (x1_17) {
        NB8 X60QxX60Qh_677 = arcDec_0_sysvq0asl((&(*x1_17).r_00));
        if  (X60QxX60Qh_677) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_17).d_00);
          deallocFixed_0_sysvq0asl(x1_17);}
        ;}
      ;
      returnLabelX60Qh_678: ;}}
  exc_0_sysvq0asl = X60QexitExc_53;
  return result_18;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_3_opeox9hqg(NF64 x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_19;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_681 = (&(*(&result_19)).fld_1);
        {
          (*destX60Qh_681) = NIM_NIL;
          returnLabelX60Qh_682: ;}}
      returnLabelX60Qh_680: ;}}
  result_19.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_10 = beside_1_bes7hmm4v1(x2_18, x1_18);
  if  (n_10.fld_0) {
    result_19.fld_0 = n_10.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_685 = n_10.fld_1;
          {
            if  (destX60Qh_685) {
              NB8 X60QxX60Qh_686 = arcDec_0_sysvq0asl((&(*destX60Qh_685).r_00));
              if  (X60QxX60Qh_686) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_685).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_685);}
              ;}
            ;
            returnLabelX60Qh_687: ;}}
        returnLabelX60Qh_684: ;}}
    {
      {
        if  (x2_18) {
          NB8 X60QxX60Qh_689 = arcDec_0_sysvq0asl((&(*x2_18).r_00));
          if  (X60QxX60Qh_689) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_18).d_00);
            deallocFixed_0_sysvq0asl(x2_18);}
          ;}
        ;
        returnLabelX60Qh_690: ;}}
    exc_0_sysvq0asl = X60QexitExc_54;
    return result_19;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(2), n_10.fld_1, x2_18, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_19.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_693 = X60QcanRaise_0.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_698 = n_10.fld_1;
          {
            if  (destX60Qh_698) {
              NB8 X60QxX60Qh_699 = arcDec_0_sysvq0asl((&(*destX60Qh_698).r_00));
              if  (X60QxX60Qh_699) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_698).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_698);}
              ;}
            ;
            returnLabelX60Qh_700: ;}}
        returnLabelX60Qh_697: ;}}
    {
      {
        if  (x2_18) {
          NB8 X60QxX60Qh_702 = arcDec_0_sysvq0asl((&(*x2_18).r_00));
          if  (X60QxX60Qh_702) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_18).d_00);
            deallocFixed_0_sysvq0asl(x2_18);}
          ;}
        ;
        returnLabelX60Qh_703: ;}}
    exc_0_sysvq0asl = X60QexitExc_55;
    return result_19;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_20 = (&result_19.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_704 = (*X60Qlhs_20);
    {
      if  (destX60Qh_704) {
        NB8 X60QxX60Qh_705 = arcDec_0_sysvq0asl((&(*destX60Qh_704).r_00));
        if  (X60QxX60Qh_705) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_704).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_704);}
        ;}
      ;
      returnLabelX60Qh_706: ;}}
  (*X60Qlhs_20) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_707 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_707) = NIM_NIL;
      returnLabelX60Qh_708: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_711 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_711) {
            NB8 X60QxX60Qh_712 = arcDec_0_sysvq0asl((&(*destX60Qh_711).r_00));
            if  (X60QxX60Qh_712) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_711).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_711);}
            ;}
          ;
          returnLabelX60Qh_713: ;}}
      returnLabelX60Qh_710: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_716 = n_10.fld_1;
        {
          if  (destX60Qh_716) {
            NB8 X60QxX60Qh_717 = arcDec_0_sysvq0asl((&(*destX60Qh_716).r_00));
            if  (X60QxX60Qh_717) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_716).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_716);}
            ;}
          ;
          returnLabelX60Qh_718: ;}}
      returnLabelX60Qh_715: ;}}
  {
    {
      if  (x2_18) {
        NB8 X60QxX60Qh_720 = arcDec_0_sysvq0asl((&(*x2_18).r_00));
        if  (X60QxX60Qh_720) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_18).d_00);
          deallocFixed_0_sysvq0asl(x2_18);}
        ;}
      ;
      returnLabelX60Qh_721: ;}}
  exc_0_sysvq0asl = X60QexitExc_56;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_4_opeox9hqg(NI64 x1_19, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_19){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_20;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_724 = (&(*(&result_20)).fld_1);
        {
          (*destX60Qh_724) = NIM_NIL;
          returnLabelX60Qh_725: ;}}
      returnLabelX60Qh_723: ;}}
  result_20.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_11 = beside_2_bes7hmm4v1(x2_19, x1_19, NIM_FALSE);
  if  (n_11.fld_0) {
    result_20.fld_0 = n_11.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_728 = n_11.fld_1;
          {
            if  (destX60Qh_728) {
              NB8 X60QxX60Qh_729 = arcDec_0_sysvq0asl((&(*destX60Qh_728).r_00));
              if  (X60QxX60Qh_729) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_728).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_728);}
              ;}
            ;
            returnLabelX60Qh_730: ;}}
        returnLabelX60Qh_727: ;}}
    {
      {
        if  (x2_19) {
          NB8 X60QxX60Qh_732 = arcDec_0_sysvq0asl((&(*x2_19).r_00));
          if  (X60QxX60Qh_732) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_19).d_00);
            deallocFixed_0_sysvq0asl(x2_19);}
          ;}
        ;
        returnLabelX60Qh_733: ;}}
    exc_0_sysvq0asl = X60QexitExc_57;
    return result_20;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(2), n_11.fld_1, x2_19, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_20.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_736 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_736) {
              NB8 X60QxX60Qh_737 = arcDec_0_sysvq0asl((&(*destX60Qh_736).r_00));
              if  (X60QxX60Qh_737) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_736).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_736);}
              ;}
            ;
            returnLabelX60Qh_738: ;}}
        returnLabelX60Qh_735: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_741 = n_11.fld_1;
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
    {
      {
        if  (x2_19) {
          NB8 X60QxX60Qh_745 = arcDec_0_sysvq0asl((&(*x2_19).r_00));
          if  (X60QxX60Qh_745) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_19).d_00);
            deallocFixed_0_sysvq0asl(x2_19);}
          ;}
        ;
        returnLabelX60Qh_746: ;}}
    exc_0_sysvq0asl = X60QexitExc_58;
    return result_20;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_21 = (&result_20.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_747 = (*X60Qlhs_21);
    {
      if  (destX60Qh_747) {
        NB8 X60QxX60Qh_748 = arcDec_0_sysvq0asl((&(*destX60Qh_747).r_00));
        if  (X60QxX60Qh_748) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_747).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_747);}
        ;}
      ;
      returnLabelX60Qh_749: ;}}
  (*X60Qlhs_21) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_750 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_750) = NIM_NIL;
      returnLabelX60Qh_751: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_754 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_754) {
            NB8 X60QxX60Qh_755 = arcDec_0_sysvq0asl((&(*destX60Qh_754).r_00));
            if  (X60QxX60Qh_755) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_754).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_754);}
            ;}
          ;
          returnLabelX60Qh_756: ;}}
      returnLabelX60Qh_753: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_759 = n_11.fld_1;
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
      if  (x2_19) {
        NB8 X60QxX60Qh_763 = arcDec_0_sysvq0asl((&(*x2_19).r_00));
        if  (X60QxX60Qh_763) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_19).d_00);
          deallocFixed_0_sysvq0asl(x2_19);}
        ;}
      ;
      returnLabelX60Qh_764: ;}}
  exc_0_sysvq0asl = X60QexitExc_59;
  return result_20;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_5_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_20, Complex_0_Ilfacl51_ask5c81m5 x2_20){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_21;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_767 = (&(*(&result_21)).fld_1);
        {
          (*destX60Qh_767) = NIM_NIL;
          returnLabelX60Qh_768: ;}}
      returnLabelX60Qh_766: ;}}
  result_21.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_14 = beside_4_bes7hmm4v1(x1_20, x2_20);
  if  (X60Qx_14.fld_0) {
    result_21.fld_0 = X60Qx_14.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_771 = X60Qx_14.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_60;
    return result_21;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = multiply_0_funtz6gny(x1_20, X60Qx_14.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_21.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_776 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_781 = X60Qx_14.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_61;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&result_21.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_784 = (*X60Qlhs_22);
    {
      if  (destX60Qh_784) {
        NB8 X60QxX60Qh_785 = arcDec_0_sysvq0asl((&(*destX60Qh_784).r_00));
        if  (X60QxX60Qh_785) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_784).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_784);}
        ;}
      ;
      returnLabelX60Qh_786: ;}}
  (*X60Qlhs_22) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_787 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_787) = NIM_NIL;
      returnLabelX60Qh_788: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_791 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_796 = X60Qx_14.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_62;
  return result_21;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_6_opeox9hqg(Complex_0_Ilfacl51_ask5c81m5 x1_21, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_21){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_22;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_801 = (&(*(&result_22)).fld_1);
        {
          (*destX60Qh_801) = NIM_NIL;
          returnLabelX60Qh_802: ;}}
      returnLabelX60Qh_800: ;}}
  result_22.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_15 = beside_4_bes7hmm4v1(x2_21, x1_21);
  if  (X60Qx_15.fld_0) {
    result_22.fld_0 = X60Qx_15.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_805 = X60Qx_15.fld_1;
          {
            if  (destX60Qh_805) {
              NB8 X60QxX60Qh_806 = arcDec_0_sysvq0asl((&(*destX60Qh_805).r_00));
              if  (X60QxX60Qh_806) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_805).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_805);}
              ;}
            ;
            returnLabelX60Qh_807: ;}}
        returnLabelX60Qh_804: ;}}
    exc_0_sysvq0asl = X60QexitExc_63;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = multiply_0_funtz6gny(X60Qx_15.fld_1, x2_21);
  if  (X60QcanRaise_0.fld_0) {
    result_22.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_810 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_810) {
              NB8 X60QxX60Qh_811 = arcDec_0_sysvq0asl((&(*destX60Qh_810).r_00));
              if  (X60QxX60Qh_811) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_810).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_810);}
              ;}
            ;
            returnLabelX60Qh_812: ;}}
        returnLabelX60Qh_809: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_815 = X60Qx_15.fld_1;
          {
            if  (destX60Qh_815) {
              NB8 X60QxX60Qh_816 = arcDec_0_sysvq0asl((&(*destX60Qh_815).r_00));
              if  (X60QxX60Qh_816) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_815).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_815);}
              ;}
            ;
            returnLabelX60Qh_817: ;}}
        returnLabelX60Qh_814: ;}}
    exc_0_sysvq0asl = X60QexitExc_64;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_23 = (&result_22.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_818 = (*X60Qlhs_23);
    {
      if  (destX60Qh_818) {
        NB8 X60QxX60Qh_819 = arcDec_0_sysvq0asl((&(*destX60Qh_818).r_00));
        if  (X60QxX60Qh_819) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_818).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_818);}
        ;}
      ;
      returnLabelX60Qh_820: ;}}
  (*X60Qlhs_23) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_821 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_821) = NIM_NIL;
      returnLabelX60Qh_822: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_825 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_825) {
            NB8 X60QxX60Qh_826 = arcDec_0_sysvq0asl((&(*destX60Qh_825).r_00));
            if  (X60QxX60Qh_826) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_825).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_825);}
            ;}
          ;
          returnLabelX60Qh_827: ;}}
      returnLabelX60Qh_824: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_830 = X60Qx_15.fld_1;
        {
          if  (destX60Qh_830) {
            NB8 X60QxX60Qh_831 = arcDec_0_sysvq0asl((&(*destX60Qh_830).r_00));
            if  (X60QxX60Qh_831) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_830).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_830);}
            ;}
          ;
          returnLabelX60Qh_832: ;}}
      returnLabelX60Qh_829: ;}}
  exc_0_sysvq0asl = X60QexitExc_65;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_23;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_835 = (&(*(&result_23)).fld_1);
        {
          (*destX60Qh_835) = NIM_NIL;
          returnLabelX60Qh_836: ;}}
      returnLabelX60Qh_834: ;}}
  result_23.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(3), x1_22, x2_22, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_23.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_839 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_839) {
              NB8 X60QxX60Qh_840 = arcDec_0_sysvq0asl((&(*destX60Qh_839).r_00));
              if  (X60QxX60Qh_840) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_839).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_839);}
              ;}
            ;
            returnLabelX60Qh_841: ;}}
        returnLabelX60Qh_838: ;}}
    {
      {
        if  (x2_22) {
          NB8 X60QxX60Qh_843 = arcDec_0_sysvq0asl((&(*x2_22).r_00));
          if  (X60QxX60Qh_843) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_22).d_00);
            deallocFixed_0_sysvq0asl(x2_22);}
          ;}
        ;
        returnLabelX60Qh_844: ;}}
    {
      {
        if  (x1_22) {
          NB8 X60QxX60Qh_846 = arcDec_0_sysvq0asl((&(*x1_22).r_00));
          if  (X60QxX60Qh_846) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_22).d_00);
            deallocFixed_0_sysvq0asl(x1_22);}
          ;}
        ;
        returnLabelX60Qh_847: ;}}
    exc_0_sysvq0asl = X60QexitExc_66;
    return result_23;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_23.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_848 = (*X60Qlhs_24);
    {
      if  (destX60Qh_848) {
        NB8 X60QxX60Qh_849 = arcDec_0_sysvq0asl((&(*destX60Qh_848).r_00));
        if  (X60QxX60Qh_849) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_848).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_848);}
        ;}
      ;
      returnLabelX60Qh_850: ;}}
  (*X60Qlhs_24) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_851 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_851) = NIM_NIL;
      returnLabelX60Qh_852: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_855 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_855) {
            NB8 X60QxX60Qh_856 = arcDec_0_sysvq0asl((&(*destX60Qh_855).r_00));
            if  (X60QxX60Qh_856) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_855).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_855);}
            ;}
          ;
          returnLabelX60Qh_857: ;}}
      returnLabelX60Qh_854: ;}}
  {
    {
      if  (x2_22) {
        NB8 X60QxX60Qh_859 = arcDec_0_sysvq0asl((&(*x2_22).r_00));
        if  (X60QxX60Qh_859) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_22).d_00);
          deallocFixed_0_sysvq0asl(x2_22);}
        ;}
      ;
      returnLabelX60Qh_860: ;}}
  {
    {
      if  (x1_22) {
        NB8 X60QxX60Qh_862 = arcDec_0_sysvq0asl((&(*x1_22).r_00));
        if  (X60QxX60Qh_862) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_22).d_00);
          deallocFixed_0_sysvq0asl(x1_22);}
        ;}
      ;
      returnLabelX60Qh_863: ;}}
  exc_0_sysvq0asl = X60QexitExc_67;
  return result_23;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_23, NF64 x2_23){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_24;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_866 = (&(*(&result_24)).fld_1);
        {
          (*destX60Qh_866) = NIM_NIL;
          returnLabelX60Qh_867: ;}}
      returnLabelX60Qh_865: ;}}
  result_24.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_12 = beside_1_bes7hmm4v1(x1_23, x2_23);
  if  (n_12.fld_0) {
    result_24.fld_0 = n_12.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_870 = n_12.fld_1;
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
    {
      {
        if  (x1_23) {
          NB8 X60QxX60Qh_874 = arcDec_0_sysvq0asl((&(*x1_23).r_00));
          if  (X60QxX60Qh_874) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_23).d_00);
            deallocFixed_0_sysvq0asl(x1_23);}
          ;}
        ;
        returnLabelX60Qh_875: ;}}
    exc_0_sysvq0asl = X60QexitExc_68;
    return result_24;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(3), x1_23, n_12.fld_1, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_24.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_878 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_878) {
              NB8 X60QxX60Qh_879 = arcDec_0_sysvq0asl((&(*destX60Qh_878).r_00));
              if  (X60QxX60Qh_879) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_878).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_878);}
              ;}
            ;
            returnLabelX60Qh_880: ;}}
        returnLabelX60Qh_877: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_883 = n_12.fld_1;
          {
            if  (destX60Qh_883) {
              NB8 X60QxX60Qh_884 = arcDec_0_sysvq0asl((&(*destX60Qh_883).r_00));
              if  (X60QxX60Qh_884) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_883).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_883);}
              ;}
            ;
            returnLabelX60Qh_885: ;}}
        returnLabelX60Qh_882: ;}}
    {
      {
        if  (x1_23) {
          NB8 X60QxX60Qh_887 = arcDec_0_sysvq0asl((&(*x1_23).r_00));
          if  (X60QxX60Qh_887) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_23).d_00);
            deallocFixed_0_sysvq0asl(x1_23);}
          ;}
        ;
        returnLabelX60Qh_888: ;}}
    exc_0_sysvq0asl = X60QexitExc_69;
    return result_24;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_25 = (&result_24.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_889 = (*X60Qlhs_25);
    {
      if  (destX60Qh_889) {
        NB8 X60QxX60Qh_890 = arcDec_0_sysvq0asl((&(*destX60Qh_889).r_00));
        if  (X60QxX60Qh_890) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_889).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_889);}
        ;}
      ;
      returnLabelX60Qh_891: ;}}
  (*X60Qlhs_25) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_892 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_892) = NIM_NIL;
      returnLabelX60Qh_893: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_896 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_896) {
            NB8 X60QxX60Qh_897 = arcDec_0_sysvq0asl((&(*destX60Qh_896).r_00));
            if  (X60QxX60Qh_897) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_896).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_896);}
            ;}
          ;
          returnLabelX60Qh_898: ;}}
      returnLabelX60Qh_895: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_901 = n_12.fld_1;
        {
          if  (destX60Qh_901) {
            NB8 X60QxX60Qh_902 = arcDec_0_sysvq0asl((&(*destX60Qh_901).r_00));
            if  (X60QxX60Qh_902) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_901).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_901);}
            ;}
          ;
          returnLabelX60Qh_903: ;}}
      returnLabelX60Qh_900: ;}}
  {
    {
      if  (x1_23) {
        NB8 X60QxX60Qh_905 = arcDec_0_sysvq0asl((&(*x1_23).r_00));
        if  (X60QxX60Qh_905) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_23).d_00);
          deallocFixed_0_sysvq0asl(x1_23);}
        ;}
      ;
      returnLabelX60Qh_906: ;}}
  exc_0_sysvq0asl = X60QexitExc_70;
  return result_24;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_24, NI64 x2_24){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_25;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_909 = (&(*(&result_25)).fld_1);
        {
          (*destX60Qh_909) = NIM_NIL;
          returnLabelX60Qh_910: ;}}
      returnLabelX60Qh_908: ;}}
  result_25.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_13 = beside_6_bes7hmm4v1(IL64(3), x1_24, x2_24);
  if  (n_13.fld_0) {
    result_25.fld_0 = n_13.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_913 = n_13.fld_1;
          {
            if  (destX60Qh_913) {
              NB8 X60QxX60Qh_914 = arcDec_0_sysvq0asl((&(*destX60Qh_913).r_00));
              if  (X60QxX60Qh_914) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_913).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_913);}
              ;}
            ;
            returnLabelX60Qh_915: ;}}
        returnLabelX60Qh_912: ;}}
    {
      {
        if  (x1_24) {
          NB8 X60QxX60Qh_917 = arcDec_0_sysvq0asl((&(*x1_24).r_00));
          if  (X60QxX60Qh_917) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_24).d_00);
            deallocFixed_0_sysvq0asl(x1_24);}
          ;}
        ;
        returnLabelX60Qh_918: ;}}
    exc_0_sysvq0asl = X60QexitExc_71;
    return result_25;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(3), x1_24, n_13.fld_1, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_25.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_921 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_921) {
              NB8 X60QxX60Qh_922 = arcDec_0_sysvq0asl((&(*destX60Qh_921).r_00));
              if  (X60QxX60Qh_922) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_921).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_921);}
              ;}
            ;
            returnLabelX60Qh_923: ;}}
        returnLabelX60Qh_920: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_926 = n_13.fld_1;
          {
            if  (destX60Qh_926) {
              NB8 X60QxX60Qh_927 = arcDec_0_sysvq0asl((&(*destX60Qh_926).r_00));
              if  (X60QxX60Qh_927) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_926).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_926);}
              ;}
            ;
            returnLabelX60Qh_928: ;}}
        returnLabelX60Qh_925: ;}}
    {
      {
        if  (x1_24) {
          NB8 X60QxX60Qh_930 = arcDec_0_sysvq0asl((&(*x1_24).r_00));
          if  (X60QxX60Qh_930) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_24).d_00);
            deallocFixed_0_sysvq0asl(x1_24);}
          ;}
        ;
        returnLabelX60Qh_931: ;}}
    exc_0_sysvq0asl = X60QexitExc_72;
    return result_25;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_26 = (&result_25.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_932 = (*X60Qlhs_26);
    {
      if  (destX60Qh_932) {
        NB8 X60QxX60Qh_933 = arcDec_0_sysvq0asl((&(*destX60Qh_932).r_00));
        if  (X60QxX60Qh_933) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_932).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_932);}
        ;}
      ;
      returnLabelX60Qh_934: ;}}
  (*X60Qlhs_26) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_935 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_935) = NIM_NIL;
      returnLabelX60Qh_936: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_939 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_939) {
            NB8 X60QxX60Qh_940 = arcDec_0_sysvq0asl((&(*destX60Qh_939).r_00));
            if  (X60QxX60Qh_940) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_939).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_939);}
            ;}
          ;
          returnLabelX60Qh_941: ;}}
      returnLabelX60Qh_938: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_944 = n_13.fld_1;
        {
          if  (destX60Qh_944) {
            NB8 X60QxX60Qh_945 = arcDec_0_sysvq0asl((&(*destX60Qh_944).r_00));
            if  (X60QxX60Qh_945) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_944).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_944);}
            ;}
          ;
          returnLabelX60Qh_946: ;}}
      returnLabelX60Qh_943: ;}}
  {
    {
      if  (x1_24) {
        NB8 X60QxX60Qh_948 = arcDec_0_sysvq0asl((&(*x1_24).r_00));
        if  (X60QxX60Qh_948) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x1_24).d_00);
          deallocFixed_0_sysvq0asl(x1_24);}
        ;}
      ;
      returnLabelX60Qh_949: ;}}
  exc_0_sysvq0asl = X60QexitExc_73;
  return result_25;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_3_opeox9hqg(NF64 x1_25, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_25){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_26;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_952 = (&(*(&result_26)).fld_1);
        {
          (*destX60Qh_952) = NIM_NIL;
          returnLabelX60Qh_953: ;}}
      returnLabelX60Qh_951: ;}}
  result_26.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_14 = beside_1_bes7hmm4v1(x2_25, x1_25);
  if  (n_14.fld_0) {
    result_26.fld_0 = n_14.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_956 = n_14.fld_1;
          {
            if  (destX60Qh_956) {
              NB8 X60QxX60Qh_957 = arcDec_0_sysvq0asl((&(*destX60Qh_956).r_00));
              if  (X60QxX60Qh_957) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_956).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_956);}
              ;}
            ;
            returnLabelX60Qh_958: ;}}
        returnLabelX60Qh_955: ;}}
    {
      {
        if  (x2_25) {
          NB8 X60QxX60Qh_960 = arcDec_0_sysvq0asl((&(*x2_25).r_00));
          if  (X60QxX60Qh_960) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_25).d_00);
            deallocFixed_0_sysvq0asl(x2_25);}
          ;}
        ;
        returnLabelX60Qh_961: ;}}
    exc_0_sysvq0asl = X60QexitExc_74;
    return result_26;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(3), n_14.fld_1, x2_25, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_26.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_964 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_964) {
              NB8 X60QxX60Qh_965 = arcDec_0_sysvq0asl((&(*destX60Qh_964).r_00));
              if  (X60QxX60Qh_965) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_964).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_964);}
              ;}
            ;
            returnLabelX60Qh_966: ;}}
        returnLabelX60Qh_963: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_969 = n_14.fld_1;
          {
            if  (destX60Qh_969) {
              NB8 X60QxX60Qh_970 = arcDec_0_sysvq0asl((&(*destX60Qh_969).r_00));
              if  (X60QxX60Qh_970) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_969).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_969);}
              ;}
            ;
            returnLabelX60Qh_971: ;}}
        returnLabelX60Qh_968: ;}}
    {
      {
        if  (x2_25) {
          NB8 X60QxX60Qh_973 = arcDec_0_sysvq0asl((&(*x2_25).r_00));
          if  (X60QxX60Qh_973) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_25).d_00);
            deallocFixed_0_sysvq0asl(x2_25);}
          ;}
        ;
        returnLabelX60Qh_974: ;}}
    exc_0_sysvq0asl = X60QexitExc_75;
    return result_26;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_27 = (&result_26.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_975 = (*X60Qlhs_27);
    {
      if  (destX60Qh_975) {
        NB8 X60QxX60Qh_976 = arcDec_0_sysvq0asl((&(*destX60Qh_975).r_00));
        if  (X60QxX60Qh_976) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_975).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_975);}
        ;}
      ;
      returnLabelX60Qh_977: ;}}
  (*X60Qlhs_27) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_978 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_978) = NIM_NIL;
      returnLabelX60Qh_979: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_982 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_982) {
            NB8 X60QxX60Qh_983 = arcDec_0_sysvq0asl((&(*destX60Qh_982).r_00));
            if  (X60QxX60Qh_983) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_982).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_982);}
            ;}
          ;
          returnLabelX60Qh_984: ;}}
      returnLabelX60Qh_981: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_987 = n_14.fld_1;
        {
          if  (destX60Qh_987) {
            NB8 X60QxX60Qh_988 = arcDec_0_sysvq0asl((&(*destX60Qh_987).r_00));
            if  (X60QxX60Qh_988) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_987).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_987);}
            ;}
          ;
          returnLabelX60Qh_989: ;}}
      returnLabelX60Qh_986: ;}}
  {
    {
      if  (x2_25) {
        NB8 X60QxX60Qh_991 = arcDec_0_sysvq0asl((&(*x2_25).r_00));
        if  (X60QxX60Qh_991) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_25).d_00);
          deallocFixed_0_sysvq0asl(x2_25);}
        ;}
      ;
      returnLabelX60Qh_992: ;}}
  exc_0_sysvq0asl = X60QexitExc_76;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_4_opeox9hqg(NI64 x1_26, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_26){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_27;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_995 = (&(*(&result_27)).fld_1);
        {
          (*destX60Qh_995) = NIM_NIL;
          returnLabelX60Qh_996: ;}}
      returnLabelX60Qh_994: ;}}
  result_27.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_15 = beside_6_bes7hmm4v1(IL64(3), x2_26, x1_26);
  if  (n_15.fld_0) {
    result_27.fld_0 = n_15.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_999 = n_15.fld_1;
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
        if  (x2_26) {
          NB8 X60QxX60Qh_1003 = arcDec_0_sysvq0asl((&(*x2_26).r_00));
          if  (X60QxX60Qh_1003) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_26).d_00);
            deallocFixed_0_sysvq0asl(x2_26);}
          ;}
        ;
        returnLabelX60Qh_1004: ;}}
    exc_0_sysvq0asl = X60QexitExc_77;
    return result_27;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reusing_0_opeox9hqg(IL64(3), n_15.fld_1, x2_26, NIM_TRUE, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_27.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1007 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1007) {
              NB8 X60QxX60Qh_1008 = arcDec_0_sysvq0asl((&(*destX60Qh_1007).r_00));
              if  (X60QxX60Qh_1008) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1007).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1007);}
              ;}
            ;
            returnLabelX60Qh_1009: ;}}
        returnLabelX60Qh_1006: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1012 = n_15.fld_1;
          {
            if  (destX60Qh_1012) {
              NB8 X60QxX60Qh_1013 = arcDec_0_sysvq0asl((&(*destX60Qh_1012).r_00));
              if  (X60QxX60Qh_1013) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1012).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1012);}
              ;}
            ;
            returnLabelX60Qh_1014: ;}}
        returnLabelX60Qh_1011: ;}}
    {
      {
        if  (x2_26) {
          NB8 X60QxX60Qh_1016 = arcDec_0_sysvq0asl((&(*x2_26).r_00));
          if  (X60QxX60Qh_1016) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_26).d_00);
            deallocFixed_0_sysvq0asl(x2_26);}
          ;}
        ;
        returnLabelX60Qh_1017: ;}}
    exc_0_sysvq0asl = X60QexitExc_78;
    return result_27;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&result_27.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1018 = (*X60Qlhs_28);
    {
      if  (destX60Qh_1018) {
        NB8 X60QxX60Qh_1019 = arcDec_0_sysvq0asl((&(*destX60Qh_1018).r_00));
        if  (X60QxX60Qh_1019) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1018).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1018);}
        ;}
      ;
      returnLabelX60Qh_1020: ;}}
  (*X60Qlhs_28) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1021 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1021) = NIM_NIL;
      returnLabelX60Qh_1022: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1025 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1025) {
            NB8 X60QxX60Qh_1026 = arcDec_0_sysvq0asl((&(*destX60Qh_1025).r_00));
            if  (X60QxX60Qh_1026) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1025).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1025);}
            ;}
          ;
          returnLabelX60Qh_1027: ;}}
      returnLabelX60Qh_1024: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1030 = n_15.fld_1;
        {
          if  (destX60Qh_1030) {
            NB8 X60QxX60Qh_1031 = arcDec_0_sysvq0asl((&(*destX60Qh_1030).r_00));
            if  (X60QxX60Qh_1031) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1030).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1030);}
            ;}
          ;
          returnLabelX60Qh_1032: ;}}
      returnLabelX60Qh_1029: ;}}
  {
    {
      if  (x2_26) {
        NB8 X60QxX60Qh_1034 = arcDec_0_sysvq0asl((&(*x2_26).r_00));
        if  (X60QxX60Qh_1034) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*x2_26).d_00);
          deallocFixed_0_sysvq0asl(x2_26);}
        ;}
      ;
      returnLabelX60Qh_1035: ;}}
  exc_0_sysvq0asl = X60QexitExc_79;
  return result_27;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_5_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_27, Complex_0_Ilfacl51_ask5c81m5 x2_27){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_28;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1038 = (&(*(&result_28)).fld_1);
        {
          (*destX60Qh_1038) = NIM_NIL;
          returnLabelX60Qh_1039: ;}}
      returnLabelX60Qh_1037: ;}}
  result_28.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_16 = beside_4_bes7hmm4v1(x1_27, x2_27);
  if  (X60Qx_16.fld_0) {
    result_28.fld_0 = X60Qx_16.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1042 = X60Qx_16.fld_1;
          {
            if  (destX60Qh_1042) {
              NB8 X60QxX60Qh_1043 = arcDec_0_sysvq0asl((&(*destX60Qh_1042).r_00));
              if  (X60QxX60Qh_1043) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1042).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1042);}
              ;}
            ;
            returnLabelX60Qh_1044: ;}}
        returnLabelX60Qh_1041: ;}}
    exc_0_sysvq0asl = X60QexitExc_80;
    return result_28;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = divide_0_funtz6gny(x1_27, X60Qx_16.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_28.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1047 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1047) {
              NB8 X60QxX60Qh_1048 = arcDec_0_sysvq0asl((&(*destX60Qh_1047).r_00));
              if  (X60QxX60Qh_1048) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1047).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1047);}
              ;}
            ;
            returnLabelX60Qh_1049: ;}}
        returnLabelX60Qh_1046: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1052 = X60Qx_16.fld_1;
          {
            if  (destX60Qh_1052) {
              NB8 X60QxX60Qh_1053 = arcDec_0_sysvq0asl((&(*destX60Qh_1052).r_00));
              if  (X60QxX60Qh_1053) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1052).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1052);}
              ;}
            ;
            returnLabelX60Qh_1054: ;}}
        returnLabelX60Qh_1051: ;}}
    exc_0_sysvq0asl = X60QexitExc_81;
    return result_28;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_29 = (&result_28.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1055 = (*X60Qlhs_29);
    {
      if  (destX60Qh_1055) {
        NB8 X60QxX60Qh_1056 = arcDec_0_sysvq0asl((&(*destX60Qh_1055).r_00));
        if  (X60QxX60Qh_1056) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1055).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1055);}
        ;}
      ;
      returnLabelX60Qh_1057: ;}}
  (*X60Qlhs_29) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1058 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1058) = NIM_NIL;
      returnLabelX60Qh_1059: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1062 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1062) {
            NB8 X60QxX60Qh_1063 = arcDec_0_sysvq0asl((&(*destX60Qh_1062).r_00));
            if  (X60QxX60Qh_1063) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1062).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1062);}
            ;}
          ;
          returnLabelX60Qh_1064: ;}}
      returnLabelX60Qh_1061: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1067 = X60Qx_16.fld_1;
        {
          if  (destX60Qh_1067) {
            NB8 X60QxX60Qh_1068 = arcDec_0_sysvq0asl((&(*destX60Qh_1067).r_00));
            if  (X60QxX60Qh_1068) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1067).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1067);}
            ;}
          ;
          returnLabelX60Qh_1069: ;}}
      returnLabelX60Qh_1066: ;}}
  exc_0_sysvq0asl = X60QexitExc_82;
  return result_28;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_6_opeox9hqg(Complex_0_Ilfacl51_ask5c81m5 x1_28, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_28){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_29;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1072 = (&(*(&result_29)).fld_1);
        {
          (*destX60Qh_1072) = NIM_NIL;
          returnLabelX60Qh_1073: ;}}
      returnLabelX60Qh_1071: ;}}
  result_29.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_17 = beside_4_bes7hmm4v1(x2_28, x1_28);
  if  (X60Qx_17.fld_0) {
    result_29.fld_0 = X60Qx_17.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1076 = X60Qx_17.fld_1;
          {
            if  (destX60Qh_1076) {
              NB8 X60QxX60Qh_1077 = arcDec_0_sysvq0asl((&(*destX60Qh_1076).r_00));
              if  (X60QxX60Qh_1077) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1076).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1076);}
              ;}
            ;
            returnLabelX60Qh_1078: ;}}
        returnLabelX60Qh_1075: ;}}
    exc_0_sysvq0asl = X60QexitExc_83;
    return result_29;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = divide_0_funtz6gny(X60Qx_17.fld_1, x2_28);
  if  (X60QcanRaise_0.fld_0) {
    result_29.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1081 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1081) {
              NB8 X60QxX60Qh_1082 = arcDec_0_sysvq0asl((&(*destX60Qh_1081).r_00));
              if  (X60QxX60Qh_1082) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1081).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1081);}
              ;}
            ;
            returnLabelX60Qh_1083: ;}}
        returnLabelX60Qh_1080: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1086 = X60Qx_17.fld_1;
          {
            if  (destX60Qh_1086) {
              NB8 X60QxX60Qh_1087 = arcDec_0_sysvq0asl((&(*destX60Qh_1086).r_00));
              if  (X60QxX60Qh_1087) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1086).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1086);}
              ;}
            ;
            returnLabelX60Qh_1088: ;}}
        returnLabelX60Qh_1085: ;}}
    exc_0_sysvq0asl = X60QexitExc_84;
    return result_29;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_29.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1089 = (*X60Qlhs_30);
    {
      if  (destX60Qh_1089) {
        NB8 X60QxX60Qh_1090 = arcDec_0_sysvq0asl((&(*destX60Qh_1089).r_00));
        if  (X60QxX60Qh_1090) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1089).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1089);}
        ;}
      ;
      returnLabelX60Qh_1091: ;}}
  (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1092 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1092) = NIM_NIL;
      returnLabelX60Qh_1093: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1096 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1101 = X60Qx_17.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_85;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQslashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_29, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_29){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_30;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1106 = (&(*(&result_30)).fld_1);
        {
          (*destX60Qh_1106) = NIM_NIL;
          returnLabelX60Qh_1107: ;}}
      returnLabelX60Qh_1105: ;}}
  result_30.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = floorDivide_0_funtz6gny(x1_29, x2_29);
  if  (X60QcanRaise_0.fld_0) {
    result_30.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1110 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1110) {
              NB8 X60QxX60Qh_1111 = arcDec_0_sysvq0asl((&(*destX60Qh_1110).r_00));
              if  (X60QxX60Qh_1111) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1110).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1110);}
              ;}
            ;
            returnLabelX60Qh_1112: ;}}
        returnLabelX60Qh_1109: ;}}
    exc_0_sysvq0asl = X60QexitExc_86;
    return result_30;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_31 = (&result_30.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1113 = (*X60Qlhs_31);
    {
      if  (destX60Qh_1113) {
        NB8 X60QxX60Qh_1114 = arcDec_0_sysvq0asl((&(*destX60Qh_1113).r_00));
        if  (X60QxX60Qh_1114) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1113).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1113);}
        ;}
      ;
      returnLabelX60Qh_1115: ;}}
  (*X60Qlhs_31) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1116 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1116) = NIM_NIL;
      returnLabelX60Qh_1117: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1120 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1120) {
            NB8 X60QxX60Qh_1121 = arcDec_0_sysvq0asl((&(*destX60Qh_1120).r_00));
            if  (X60QxX60Qh_1121) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1120).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1120);}
            ;}
          ;
          returnLabelX60Qh_1122: ;}}
      returnLabelX60Qh_1119: ;}}
  exc_0_sysvq0asl = X60QexitExc_87;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQslashQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_30, NF64 x2_30){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_31;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1125 = (&(*(&result_31)).fld_1);
        {
          (*destX60Qh_1125) = NIM_NIL;
          returnLabelX60Qh_1126: ;}}
      returnLabelX60Qh_1124: ;}}
  result_31.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_18 = beside_1_bes7hmm4v1(x1_30, x2_30);
  if  (X60Qx_18.fld_0) {
    result_31.fld_0 = X60Qx_18.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1129 = X60Qx_18.fld_1;
          {
            if  (destX60Qh_1129) {
              NB8 X60QxX60Qh_1130 = arcDec_0_sysvq0asl((&(*destX60Qh_1129).r_00));
              if  (X60QxX60Qh_1130) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1129).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1129);}
              ;}
            ;
            returnLabelX60Qh_1131: ;}}
        returnLabelX60Qh_1128: ;}}
    exc_0_sysvq0asl = X60QexitExc_88;
    return result_31;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = floorDivide_0_funtz6gny(x1_30, X60Qx_18.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_31.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1134 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1134) {
              NB8 X60QxX60Qh_1135 = arcDec_0_sysvq0asl((&(*destX60Qh_1134).r_00));
              if  (X60QxX60Qh_1135) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1134).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1134);}
              ;}
            ;
            returnLabelX60Qh_1136: ;}}
        returnLabelX60Qh_1133: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1139 = X60Qx_18.fld_1;
          {
            if  (destX60Qh_1139) {
              NB8 X60QxX60Qh_1140 = arcDec_0_sysvq0asl((&(*destX60Qh_1139).r_00));
              if  (X60QxX60Qh_1140) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1139).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1139);}
              ;}
            ;
            returnLabelX60Qh_1141: ;}}
        returnLabelX60Qh_1138: ;}}
    exc_0_sysvq0asl = X60QexitExc_89;
    return result_31;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_31.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1142 = (*X60Qlhs_32);
    {
      if  (destX60Qh_1142) {
        NB8 X60QxX60Qh_1143 = arcDec_0_sysvq0asl((&(*destX60Qh_1142).r_00));
        if  (X60QxX60Qh_1143) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1142).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1142);}
        ;}
      ;
      returnLabelX60Qh_1144: ;}}
  (*X60Qlhs_32) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1145 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1145) = NIM_NIL;
      returnLabelX60Qh_1146: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1149 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1149) {
            NB8 X60QxX60Qh_1150 = arcDec_0_sysvq0asl((&(*destX60Qh_1149).r_00));
            if  (X60QxX60Qh_1150) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1149).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1149);}
            ;}
          ;
          returnLabelX60Qh_1151: ;}}
      returnLabelX60Qh_1148: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1154 = X60Qx_18.fld_1;
        {
          if  (destX60Qh_1154) {
            NB8 X60QxX60Qh_1155 = arcDec_0_sysvq0asl((&(*destX60Qh_1154).r_00));
            if  (X60QxX60Qh_1155) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1154).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1154);}
            ;}
          ;
          returnLabelX60Qh_1156: ;}}
      returnLabelX60Qh_1153: ;}}
  exc_0_sysvq0asl = X60QexitExc_90;
  return result_31;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQslashQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_31, NI64 x2_31){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_32;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1159 = (&(*(&result_32)).fld_1);
        {
          (*destX60Qh_1159) = NIM_NIL;
          returnLabelX60Qh_1160: ;}}
      returnLabelX60Qh_1158: ;}}
  result_32.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_19 = beside_2_bes7hmm4v1(x1_31, x2_31, NIM_FALSE);
  if  (X60Qx_19.fld_0) {
    result_32.fld_0 = X60Qx_19.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1163 = X60Qx_19.fld_1;
          {
            if  (destX60Qh_1163) {
              NB8 X60QxX60Qh_1164 = arcDec_0_sysvq0asl((&(*destX60Qh_1163).r_00));
              if  (X60QxX60Qh_1164) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1163).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1163);}
              ;}
            ;
            returnLabelX60Qh_1165: ;}}
        returnLabelX60Qh_1162: ;}}
    exc_0_sysvq0asl = X60QexitExc_91;
    return result_32;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = floorDivide_0_funtz6gny(x1_31, X60Qx_19.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_32.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1168 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1168) {
              NB8 X60QxX60Qh_1169 = arcDec_0_sysvq0asl((&(*destX60Qh_1168).r_00));
              if  (X60QxX60Qh_1169) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1168).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1168);}
              ;}
            ;
            returnLabelX60Qh_1170: ;}}
        returnLabelX60Qh_1167: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1173 = X60Qx_19.fld_1;
          {
            if  (destX60Qh_1173) {
              NB8 X60QxX60Qh_1174 = arcDec_0_sysvq0asl((&(*destX60Qh_1173).r_00));
              if  (X60QxX60Qh_1174) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1173).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1173);}
              ;}
            ;
            returnLabelX60Qh_1175: ;}}
        returnLabelX60Qh_1172: ;}}
    exc_0_sysvq0asl = X60QexitExc_92;
    return result_32;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_33 = (&result_32.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1176 = (*X60Qlhs_33);
    {
      if  (destX60Qh_1176) {
        NB8 X60QxX60Qh_1177 = arcDec_0_sysvq0asl((&(*destX60Qh_1176).r_00));
        if  (X60QxX60Qh_1177) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1176).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1176);}
        ;}
      ;
      returnLabelX60Qh_1178: ;}}
  (*X60Qlhs_33) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1179 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1179) = NIM_NIL;
      returnLabelX60Qh_1180: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1183 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1183) {
            NB8 X60QxX60Qh_1184 = arcDec_0_sysvq0asl((&(*destX60Qh_1183).r_00));
            if  (X60QxX60Qh_1184) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1183).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1183);}
            ;}
          ;
          returnLabelX60Qh_1185: ;}}
      returnLabelX60Qh_1182: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1188 = X60Qx_19.fld_1;
        {
          if  (destX60Qh_1188) {
            NB8 X60QxX60Qh_1189 = arcDec_0_sysvq0asl((&(*destX60Qh_1188).r_00));
            if  (X60QxX60Qh_1189) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1188).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1188);}
            ;}
          ;
          returnLabelX60Qh_1190: ;}}
      returnLabelX60Qh_1187: ;}}
  exc_0_sysvq0asl = X60QexitExc_93;
  return result_32;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQslashQ_3_opeox9hqg(NF64 x1_32, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_32){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_33;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1193 = (&(*(&result_33)).fld_1);
        {
          (*destX60Qh_1193) = NIM_NIL;
          returnLabelX60Qh_1194: ;}}
      returnLabelX60Qh_1192: ;}}
  result_33.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20 = beside_1_bes7hmm4v1(x2_32, x1_32);
  if  (X60Qx_20.fld_0) {
    result_33.fld_0 = X60Qx_20.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1197 = X60Qx_20.fld_1;
          {
            if  (destX60Qh_1197) {
              NB8 X60QxX60Qh_1198 = arcDec_0_sysvq0asl((&(*destX60Qh_1197).r_00));
              if  (X60QxX60Qh_1198) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1197).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1197);}
              ;}
            ;
            returnLabelX60Qh_1199: ;}}
        returnLabelX60Qh_1196: ;}}
    exc_0_sysvq0asl = X60QexitExc_94;
    return result_33;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = floorDivide_0_funtz6gny(X60Qx_20.fld_1, x2_32);
  if  (X60QcanRaise_0.fld_0) {
    result_33.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1202 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1202) {
              NB8 X60QxX60Qh_1203 = arcDec_0_sysvq0asl((&(*destX60Qh_1202).r_00));
              if  (X60QxX60Qh_1203) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1202).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1202);}
              ;}
            ;
            returnLabelX60Qh_1204: ;}}
        returnLabelX60Qh_1201: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1207 = X60Qx_20.fld_1;
          {
            if  (destX60Qh_1207) {
              NB8 X60QxX60Qh_1208 = arcDec_0_sysvq0asl((&(*destX60Qh_1207).r_00));
              if  (X60QxX60Qh_1208) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1207).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1207);}
              ;}
            ;
            returnLabelX60Qh_1209: ;}}
        returnLabelX60Qh_1206: ;}}
    exc_0_sysvq0asl = X60QexitExc_95;
    return result_33;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_33.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1210 = (*X60Qlhs_34);
    {
      if  (destX60Qh_1210) {
        NB8 X60QxX60Qh_1211 = arcDec_0_sysvq0asl((&(*destX60Qh_1210).r_00));
        if  (X60QxX60Qh_1211) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1210).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1210);}
        ;}
      ;
      returnLabelX60Qh_1212: ;}}
  (*X60Qlhs_34) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1213 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1213) = NIM_NIL;
      returnLabelX60Qh_1214: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1217 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1217) {
            NB8 X60QxX60Qh_1218 = arcDec_0_sysvq0asl((&(*destX60Qh_1217).r_00));
            if  (X60QxX60Qh_1218) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1217).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1217);}
            ;}
          ;
          returnLabelX60Qh_1219: ;}}
      returnLabelX60Qh_1216: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1222 = X60Qx_20.fld_1;
        {
          if  (destX60Qh_1222) {
            NB8 X60QxX60Qh_1223 = arcDec_0_sysvq0asl((&(*destX60Qh_1222).r_00));
            if  (X60QxX60Qh_1223) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1222).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1222);}
            ;}
          ;
          returnLabelX60Qh_1224: ;}}
      returnLabelX60Qh_1221: ;}}
  exc_0_sysvq0asl = X60QexitExc_96;
  return result_33;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQslashQ_4_opeox9hqg(NI64 x1_33, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_33){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_34;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1227 = (&(*(&result_34)).fld_1);
        {
          (*destX60Qh_1227) = NIM_NIL;
          returnLabelX60Qh_1228: ;}}
      returnLabelX60Qh_1226: ;}}
  result_34.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = beside_2_bes7hmm4v1(x2_33, x1_33, NIM_FALSE);
  if  (X60Qx_21.fld_0) {
    result_34.fld_0 = X60Qx_21.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1231 = X60Qx_21.fld_1;
          {
            if  (destX60Qh_1231) {
              NB8 X60QxX60Qh_1232 = arcDec_0_sysvq0asl((&(*destX60Qh_1231).r_00));
              if  (X60QxX60Qh_1232) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1231).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1231);}
              ;}
            ;
            returnLabelX60Qh_1233: ;}}
        returnLabelX60Qh_1230: ;}}
    exc_0_sysvq0asl = X60QexitExc_97;
    return result_34;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = floorDivide_0_funtz6gny(X60Qx_21.fld_1, x2_33);
  if  (X60QcanRaise_0.fld_0) {
    result_34.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1236 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1236) {
              NB8 X60QxX60Qh_1237 = arcDec_0_sysvq0asl((&(*destX60Qh_1236).r_00));
              if  (X60QxX60Qh_1237) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1236).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1236);}
              ;}
            ;
            returnLabelX60Qh_1238: ;}}
        returnLabelX60Qh_1235: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1241 = X60Qx_21.fld_1;
          {
            if  (destX60Qh_1241) {
              NB8 X60QxX60Qh_1242 = arcDec_0_sysvq0asl((&(*destX60Qh_1241).r_00));
              if  (X60QxX60Qh_1242) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1241).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1241);}
              ;}
            ;
            returnLabelX60Qh_1243: ;}}
        returnLabelX60Qh_1240: ;}}
    exc_0_sysvq0asl = X60QexitExc_98;
    return result_34;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_35 = (&result_34.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1244 = (*X60Qlhs_35);
    {
      if  (destX60Qh_1244) {
        NB8 X60QxX60Qh_1245 = arcDec_0_sysvq0asl((&(*destX60Qh_1244).r_00));
        if  (X60QxX60Qh_1245) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1244).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1244);}
        ;}
      ;
      returnLabelX60Qh_1246: ;}}
  (*X60Qlhs_35) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1247 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1247) = NIM_NIL;
      returnLabelX60Qh_1248: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1251 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1251) {
            NB8 X60QxX60Qh_1252 = arcDec_0_sysvq0asl((&(*destX60Qh_1251).r_00));
            if  (X60QxX60Qh_1252) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1251).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1251);}
            ;}
          ;
          returnLabelX60Qh_1253: ;}}
      returnLabelX60Qh_1250: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1256 = X60Qx_21.fld_1;
        {
          if  (destX60Qh_1256) {
            NB8 X60QxX60Qh_1257 = arcDec_0_sysvq0asl((&(*destX60Qh_1256).r_00));
            if  (X60QxX60Qh_1257) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1256).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1256);}
            ;}
          ;
          returnLabelX60Qh_1258: ;}}
      returnLabelX60Qh_1255: ;}}
  exc_0_sysvq0asl = X60QexitExc_99;
  return result_34;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm percentQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_34, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_34){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_35;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1261 = (&(*(&result_35)).fld_1);
        {
          (*destX60Qh_1261) = NIM_NIL;
          returnLabelX60Qh_1262: ;}}
      returnLabelX60Qh_1260: ;}}
  result_35.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = remainder_0_funtz6gny(x1_34, x2_34);
  if  (X60QcanRaise_0.fld_0) {
    result_35.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1265 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1265) {
              NB8 X60QxX60Qh_1266 = arcDec_0_sysvq0asl((&(*destX60Qh_1265).r_00));
              if  (X60QxX60Qh_1266) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1265).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1265);}
              ;}
            ;
            returnLabelX60Qh_1267: ;}}
        returnLabelX60Qh_1264: ;}}
    exc_0_sysvq0asl = X60QexitExc_100;
    return result_35;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_35.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1268 = (*X60Qlhs_36);
    {
      if  (destX60Qh_1268) {
        NB8 X60QxX60Qh_1269 = arcDec_0_sysvq0asl((&(*destX60Qh_1268).r_00));
        if  (X60QxX60Qh_1269) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1268).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1268);}
        ;}
      ;
      returnLabelX60Qh_1270: ;}}
  (*X60Qlhs_36) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1271 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1271) = NIM_NIL;
      returnLabelX60Qh_1272: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1275 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1275) {
            NB8 X60QxX60Qh_1276 = arcDec_0_sysvq0asl((&(*destX60Qh_1275).r_00));
            if  (X60QxX60Qh_1276) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1275).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1275);}
            ;}
          ;
          returnLabelX60Qh_1277: ;}}
      returnLabelX60Qh_1274: ;}}
  exc_0_sysvq0asl = X60QexitExc_101;
  return result_35;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm percentQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_35, NF64 x2_35){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_36;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1280 = (&(*(&result_36)).fld_1);
        {
          (*destX60Qh_1280) = NIM_NIL;
          returnLabelX60Qh_1281: ;}}
      returnLabelX60Qh_1279: ;}}
  result_36.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = beside_1_bes7hmm4v1(x1_35, x2_35);
  if  (X60Qx_22.fld_0) {
    result_36.fld_0 = X60Qx_22.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1284 = X60Qx_22.fld_1;
          {
            if  (destX60Qh_1284) {
              NB8 X60QxX60Qh_1285 = arcDec_0_sysvq0asl((&(*destX60Qh_1284).r_00));
              if  (X60QxX60Qh_1285) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1284).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1284);}
              ;}
            ;
            returnLabelX60Qh_1286: ;}}
        returnLabelX60Qh_1283: ;}}
    exc_0_sysvq0asl = X60QexitExc_102;
    return result_36;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = remainder_0_funtz6gny(x1_35, X60Qx_22.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_36.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1289 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1289) {
              NB8 X60QxX60Qh_1290 = arcDec_0_sysvq0asl((&(*destX60Qh_1289).r_00));
              if  (X60QxX60Qh_1290) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1289).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1289);}
              ;}
            ;
            returnLabelX60Qh_1291: ;}}
        returnLabelX60Qh_1288: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1294 = X60Qx_22.fld_1;
          {
            if  (destX60Qh_1294) {
              NB8 X60QxX60Qh_1295 = arcDec_0_sysvq0asl((&(*destX60Qh_1294).r_00));
              if  (X60QxX60Qh_1295) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1294).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1294);}
              ;}
            ;
            returnLabelX60Qh_1296: ;}}
        returnLabelX60Qh_1293: ;}}
    exc_0_sysvq0asl = X60QexitExc_103;
    return result_36;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_37 = (&result_36.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1297 = (*X60Qlhs_37);
    {
      if  (destX60Qh_1297) {
        NB8 X60QxX60Qh_1298 = arcDec_0_sysvq0asl((&(*destX60Qh_1297).r_00));
        if  (X60QxX60Qh_1298) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1297).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1297);}
        ;}
      ;
      returnLabelX60Qh_1299: ;}}
  (*X60Qlhs_37) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1300 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1300) = NIM_NIL;
      returnLabelX60Qh_1301: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1304 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1304) {
            NB8 X60QxX60Qh_1305 = arcDec_0_sysvq0asl((&(*destX60Qh_1304).r_00));
            if  (X60QxX60Qh_1305) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1304).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1304);}
            ;}
          ;
          returnLabelX60Qh_1306: ;}}
      returnLabelX60Qh_1303: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1309 = X60Qx_22.fld_1;
        {
          if  (destX60Qh_1309) {
            NB8 X60QxX60Qh_1310 = arcDec_0_sysvq0asl((&(*destX60Qh_1309).r_00));
            if  (X60QxX60Qh_1310) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1309).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1309);}
            ;}
          ;
          returnLabelX60Qh_1311: ;}}
      returnLabelX60Qh_1308: ;}}
  exc_0_sysvq0asl = X60QexitExc_104;
  return result_36;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm percentQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_36, NI64 x2_36){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_37;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1314 = (&(*(&result_37)).fld_1);
        {
          (*destX60Qh_1314) = NIM_NIL;
          returnLabelX60Qh_1315: ;}}
      returnLabelX60Qh_1313: ;}}
  result_37.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_23 = beside_2_bes7hmm4v1(x1_36, x2_36, NIM_FALSE);
  if  (X60Qx_23.fld_0) {
    result_37.fld_0 = X60Qx_23.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1318 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_1318) {
              NB8 X60QxX60Qh_1319 = arcDec_0_sysvq0asl((&(*destX60Qh_1318).r_00));
              if  (X60QxX60Qh_1319) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1318).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1318);}
              ;}
            ;
            returnLabelX60Qh_1320: ;}}
        returnLabelX60Qh_1317: ;}}
    exc_0_sysvq0asl = X60QexitExc_105;
    return result_37;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = remainder_0_funtz6gny(x1_36, X60Qx_23.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_37.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1323 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1323) {
              NB8 X60QxX60Qh_1324 = arcDec_0_sysvq0asl((&(*destX60Qh_1323).r_00));
              if  (X60QxX60Qh_1324) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1323).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1323);}
              ;}
            ;
            returnLabelX60Qh_1325: ;}}
        returnLabelX60Qh_1322: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1328 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_1328) {
              NB8 X60QxX60Qh_1329 = arcDec_0_sysvq0asl((&(*destX60Qh_1328).r_00));
              if  (X60QxX60Qh_1329) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1328).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1328);}
              ;}
            ;
            returnLabelX60Qh_1330: ;}}
        returnLabelX60Qh_1327: ;}}
    exc_0_sysvq0asl = X60QexitExc_106;
    return result_37;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_38 = (&result_37.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1331 = (*X60Qlhs_38);
    {
      if  (destX60Qh_1331) {
        NB8 X60QxX60Qh_1332 = arcDec_0_sysvq0asl((&(*destX60Qh_1331).r_00));
        if  (X60QxX60Qh_1332) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1331).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1331);}
        ;}
      ;
      returnLabelX60Qh_1333: ;}}
  (*X60Qlhs_38) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1334 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1334) = NIM_NIL;
      returnLabelX60Qh_1335: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1338 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1338) {
            NB8 X60QxX60Qh_1339 = arcDec_0_sysvq0asl((&(*destX60Qh_1338).r_00));
            if  (X60QxX60Qh_1339) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1338).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1338);}
            ;}
          ;
          returnLabelX60Qh_1340: ;}}
      returnLabelX60Qh_1337: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1343 = X60Qx_23.fld_1;
        {
          if  (destX60Qh_1343) {
            NB8 X60QxX60Qh_1344 = arcDec_0_sysvq0asl((&(*destX60Qh_1343).r_00));
            if  (X60QxX60Qh_1344) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1343).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1343);}
            ;}
          ;
          returnLabelX60Qh_1345: ;}}
      returnLabelX60Qh_1342: ;}}
  exc_0_sysvq0asl = X60QexitExc_107;
  return result_37;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm percentQ_3_opeox9hqg(NF64 x1_37, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_37){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_38;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1348 = (&(*(&result_38)).fld_1);
        {
          (*destX60Qh_1348) = NIM_NIL;
          returnLabelX60Qh_1349: ;}}
      returnLabelX60Qh_1347: ;}}
  result_38.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = beside_1_bes7hmm4v1(x2_37, x1_37);
  if  (X60Qx_24.fld_0) {
    result_38.fld_0 = X60Qx_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1352 = X60Qx_24.fld_1;
          {
            if  (destX60Qh_1352) {
              NB8 X60QxX60Qh_1353 = arcDec_0_sysvq0asl((&(*destX60Qh_1352).r_00));
              if  (X60QxX60Qh_1353) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1352).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1352);}
              ;}
            ;
            returnLabelX60Qh_1354: ;}}
        returnLabelX60Qh_1351: ;}}
    exc_0_sysvq0asl = X60QexitExc_108;
    return result_38;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = remainder_0_funtz6gny(X60Qx_24.fld_1, x2_37);
  if  (X60QcanRaise_0.fld_0) {
    result_38.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1357 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1357) {
              NB8 X60QxX60Qh_1358 = arcDec_0_sysvq0asl((&(*destX60Qh_1357).r_00));
              if  (X60QxX60Qh_1358) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1357).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1357);}
              ;}
            ;
            returnLabelX60Qh_1359: ;}}
        returnLabelX60Qh_1356: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1362 = X60Qx_24.fld_1;
          {
            if  (destX60Qh_1362) {
              NB8 X60QxX60Qh_1363 = arcDec_0_sysvq0asl((&(*destX60Qh_1362).r_00));
              if  (X60QxX60Qh_1363) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1362).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1362);}
              ;}
            ;
            returnLabelX60Qh_1364: ;}}
        returnLabelX60Qh_1361: ;}}
    exc_0_sysvq0asl = X60QexitExc_109;
    return result_38;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_39 = (&result_38.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1365 = (*X60Qlhs_39);
    {
      if  (destX60Qh_1365) {
        NB8 X60QxX60Qh_1366 = arcDec_0_sysvq0asl((&(*destX60Qh_1365).r_00));
        if  (X60QxX60Qh_1366) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1365).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1365);}
        ;}
      ;
      returnLabelX60Qh_1367: ;}}
  (*X60Qlhs_39) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1368 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1368) = NIM_NIL;
      returnLabelX60Qh_1369: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1372 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1372) {
            NB8 X60QxX60Qh_1373 = arcDec_0_sysvq0asl((&(*destX60Qh_1372).r_00));
            if  (X60QxX60Qh_1373) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1372).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1372);}
            ;}
          ;
          returnLabelX60Qh_1374: ;}}
      returnLabelX60Qh_1371: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1377 = X60Qx_24.fld_1;
        {
          if  (destX60Qh_1377) {
            NB8 X60QxX60Qh_1378 = arcDec_0_sysvq0asl((&(*destX60Qh_1377).r_00));
            if  (X60QxX60Qh_1378) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1377).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1377);}
            ;}
          ;
          returnLabelX60Qh_1379: ;}}
      returnLabelX60Qh_1376: ;}}
  exc_0_sysvq0asl = X60QexitExc_110;
  return result_38;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm percentQ_4_opeox9hqg(NI64 x1_38, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_38){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_39;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1382 = (&(*(&result_39)).fld_1);
        {
          (*destX60Qh_1382) = NIM_NIL;
          returnLabelX60Qh_1383: ;}}
      returnLabelX60Qh_1381: ;}}
  result_39.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = beside_2_bes7hmm4v1(x2_38, x1_38, NIM_FALSE);
  if  (X60Qx_25.fld_0) {
    result_39.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1386 = X60Qx_25.fld_1;
          {
            if  (destX60Qh_1386) {
              NB8 X60QxX60Qh_1387 = arcDec_0_sysvq0asl((&(*destX60Qh_1386).r_00));
              if  (X60QxX60Qh_1387) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1386).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1386);}
              ;}
            ;
            returnLabelX60Qh_1388: ;}}
        returnLabelX60Qh_1385: ;}}
    exc_0_sysvq0asl = X60QexitExc_111;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = remainder_0_funtz6gny(X60Qx_25.fld_1, x2_38);
  if  (X60QcanRaise_0.fld_0) {
    result_39.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1391 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1391) {
              NB8 X60QxX60Qh_1392 = arcDec_0_sysvq0asl((&(*destX60Qh_1391).r_00));
              if  (X60QxX60Qh_1392) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1391).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1391);}
              ;}
            ;
            returnLabelX60Qh_1393: ;}}
        returnLabelX60Qh_1390: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1396 = X60Qx_25.fld_1;
          {
            if  (destX60Qh_1396) {
              NB8 X60QxX60Qh_1397 = arcDec_0_sysvq0asl((&(*destX60Qh_1396).r_00));
              if  (X60QxX60Qh_1397) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1396).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1396);}
              ;}
            ;
            returnLabelX60Qh_1398: ;}}
        returnLabelX60Qh_1395: ;}}
    exc_0_sysvq0asl = X60QexitExc_112;
    return result_39;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_40 = (&result_39.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1399 = (*X60Qlhs_40);
    {
      if  (destX60Qh_1399) {
        NB8 X60QxX60Qh_1400 = arcDec_0_sysvq0asl((&(*destX60Qh_1399).r_00));
        if  (X60QxX60Qh_1400) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1399).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1399);}
        ;}
      ;
      returnLabelX60Qh_1401: ;}}
  (*X60Qlhs_40) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1402 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1402) = NIM_NIL;
      returnLabelX60Qh_1403: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1406 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1406) {
            NB8 X60QxX60Qh_1407 = arcDec_0_sysvq0asl((&(*destX60Qh_1406).r_00));
            if  (X60QxX60Qh_1407) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1406).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1406);}
            ;}
          ;
          returnLabelX60Qh_1408: ;}}
      returnLabelX60Qh_1405: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1411 = X60Qx_25.fld_1;
        {
          if  (destX60Qh_1411) {
            NB8 X60QxX60Qh_1412 = arcDec_0_sysvq0asl((&(*destX60Qh_1411).r_00));
            if  (X60QxX60Qh_1412) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1411).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1411);}
            ;}
          ;
          returnLabelX60Qh_1413: ;}}
      returnLabelX60Qh_1410: ;}}
  exc_0_sysvq0asl = X60QexitExc_113;
  return result_39;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_7_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_40;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1416 = (&(*(&result_40)).fld_1);
        {
          (*destX60Qh_1416) = NIM_NIL;
          returnLabelX60Qh_1417: ;}}
      returnLabelX60Qh_1415: ;}}
  result_40.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = positive_0_funtz6gny(x_1);
  if  (X60QcanRaise_0.fld_0) {
    result_40.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1420 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1420) {
              NB8 X60QxX60Qh_1421 = arcDec_0_sysvq0asl((&(*destX60Qh_1420).r_00));
              if  (X60QxX60Qh_1421) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1420).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1420);}
              ;}
            ;
            returnLabelX60Qh_1422: ;}}
        returnLabelX60Qh_1419: ;}}
    exc_0_sysvq0asl = X60QexitExc_114;
    return result_40;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_41 = (&result_40.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1423 = (*X60Qlhs_41);
    {
      if  (destX60Qh_1423) {
        NB8 X60QxX60Qh_1424 = arcDec_0_sysvq0asl((&(*destX60Qh_1423).r_00));
        if  (X60QxX60Qh_1424) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1423).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1423);}
        ;}
      ;
      returnLabelX60Qh_1425: ;}}
  (*X60Qlhs_41) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1426 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1426) = NIM_NIL;
      returnLabelX60Qh_1427: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1430 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1430) {
            NB8 X60QxX60Qh_1431 = arcDec_0_sysvq0asl((&(*destX60Qh_1430).r_00));
            if  (X60QxX60Qh_1431) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1430).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1430);}
            ;}
          ;
          returnLabelX60Qh_1432: ;}}
      returnLabelX60Qh_1429: ;}}
  exc_0_sysvq0asl = X60QexitExc_115;
  return result_40;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_39, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_39){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_41;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1435 = (&(*(&result_41)).fld_1);
        {
          (*destX60Qh_1435) = NIM_NIL;
          returnLabelX60Qh_1436: ;}}
      returnLabelX60Qh_1434: ;}}
  result_41.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(x1_39, x2_39);
  if  (X60QcanRaise_0.fld_0) {
    result_41.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1439 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1439) {
              NB8 X60QxX60Qh_1440 = arcDec_0_sysvq0asl((&(*destX60Qh_1439).r_00));
              if  (X60QxX60Qh_1440) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1439).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1439);}
              ;}
            ;
            returnLabelX60Qh_1441: ;}}
        returnLabelX60Qh_1438: ;}}
    exc_0_sysvq0asl = X60QexitExc_116;
    return result_41;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_42 = (&result_41.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1442 = (*X60Qlhs_42);
    {
      if  (destX60Qh_1442) {
        NB8 X60QxX60Qh_1443 = arcDec_0_sysvq0asl((&(*destX60Qh_1442).r_00));
        if  (X60QxX60Qh_1443) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1442).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1442);}
        ;}
      ;
      returnLabelX60Qh_1444: ;}}
  (*X60Qlhs_42) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1445 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1445) = NIM_NIL;
      returnLabelX60Qh_1446: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1449 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1449) {
            NB8 X60QxX60Qh_1450 = arcDec_0_sysvq0asl((&(*destX60Qh_1449).r_00));
            if  (X60QxX60Qh_1450) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1449).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1449);}
            ;}
          ;
          returnLabelX60Qh_1451: ;}}
      returnLabelX60Qh_1448: ;}}
  exc_0_sysvq0asl = X60QexitExc_117;
  return result_41;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_40, NF64 x2_40){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_42;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1454 = (&(*(&result_42)).fld_1);
        {
          (*destX60Qh_1454) = NIM_NIL;
          returnLabelX60Qh_1455: ;}}
      returnLabelX60Qh_1453: ;}}
  result_42.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_26 = dtype_0_bachjlq201(x1_40);
  NB8 X60Qx_27 = isComplex_0_dtyez3dct1(X60Qx_26);
  if  (X60Qx_27) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = powerOf_0_bes7hmm4v1(x1_40, x2_40);
      if  (X60QcanRaise_0.fld_0) {
        result_42.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1458 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_1458) {
                  NB8 X60QxX60Qh_1459 = arcDec_0_sysvq0asl((&(*destX60Qh_1458).r_00));
                  if  (X60QxX60Qh_1459) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1458).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_1458);}
                  ;}
                ;
                returnLabelX60Qh_1460: ;}}
            returnLabelX60Qh_1457: ;}}
        exc_0_sysvq0asl = X60QexitExc_118;
        return result_42;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_43 = (&result_42.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1461 = (*X60Qlhs_43);
        {
          if  (destX60Qh_1461) {
            NB8 X60QxX60Qh_1462 = arcDec_0_sysvq0asl((&(*destX60Qh_1461).r_00));
            if  (X60QxX60Qh_1462) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1461).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1461);}
            ;}
          ;
          returnLabelX60Qh_1463: ;}}
      (*X60Qlhs_43) = X60QcanRaise_0.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1464 = (&X60QcanRaise_0.fld_1);
        {
          (*destX60Qh_1464) = NIM_NIL;
          returnLabelX60Qh_1465: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1468 = X60QcanRaise_0.fld_1;
            {
              if  (destX60Qh_1468) {
                NB8 X60QxX60Qh_1469 = arcDec_0_sysvq0asl((&(*destX60Qh_1468).r_00));
                if  (X60QxX60Qh_1469) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1468).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_1468);}
                ;}
              ;
              returnLabelX60Qh_1470: ;}}
          returnLabelX60Qh_1467: ;}}}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = pow_0_witlvx8bf(x1_40, x2_40);
      if  (X60QcanRaise_1.fld_0) {
        result_42.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1473 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_1473) {
                  NB8 X60QxX60Qh_1474 = arcDec_0_sysvq0asl((&(*destX60Qh_1473).r_00));
                  if  (X60QxX60Qh_1474) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1473).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_1473);}
                  ;}
                ;
                returnLabelX60Qh_1475: ;}}
            returnLabelX60Qh_1472: ;}}
        exc_0_sysvq0asl = X60QexitExc_119;
        return result_42;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_44 = (&result_42.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1476 = (*X60Qlhs_44);
        {
          if  (destX60Qh_1476) {
            NB8 X60QxX60Qh_1477 = arcDec_0_sysvq0asl((&(*destX60Qh_1476).r_00));
            if  (X60QxX60Qh_1477) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1476).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1476);}
            ;}
          ;
          returnLabelX60Qh_1478: ;}}
      (*X60Qlhs_44) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1479 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_1479) = NIM_NIL;
          returnLabelX60Qh_1480: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1483 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_1483) {
                NB8 X60QxX60Qh_1484 = arcDec_0_sysvq0asl((&(*destX60Qh_1483).r_00));
                if  (X60QxX60Qh_1484) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1483).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_1483);}
                ;}
              ;
              returnLabelX60Qh_1485: ;}}
          returnLabelX60Qh_1482: ;}}}}
  ;
  return result_42;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_41, NI64 x2_41){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_43;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1488 = (&(*(&result_43)).fld_1);
        {
          (*destX60Qh_1488) = NIM_NIL;
          returnLabelX60Qh_1489: ;}}
      returnLabelX60Qh_1487: ;}}
  result_43.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_28 = dtype_0_bachjlq201(x1_41);
  NB8 X60Qx_29 = isComplex_0_dtyez3dct1(X60Qx_28);
  if  (X60Qx_29) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = powerOf_0_bes7hmm4v1(x1_41, ((NF64)x2_41));
      if  (X60QcanRaise_0.fld_0) {
        result_43.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1492 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_1492) {
                  NB8 X60QxX60Qh_1493 = arcDec_0_sysvq0asl((&(*destX60Qh_1492).r_00));
                  if  (X60QxX60Qh_1493) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1492).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_1492);}
                  ;}
                ;
                returnLabelX60Qh_1494: ;}}
            returnLabelX60Qh_1491: ;}}
        exc_0_sysvq0asl = X60QexitExc_120;
        return result_43;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_45 = (&result_43.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1495 = (*X60Qlhs_45);
        {
          if  (destX60Qh_1495) {
            NB8 X60QxX60Qh_1496 = arcDec_0_sysvq0asl((&(*destX60Qh_1495).r_00));
            if  (X60QxX60Qh_1496) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1495).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1495);}
            ;}
          ;
          returnLabelX60Qh_1497: ;}}
      (*X60Qlhs_45) = X60QcanRaise_0.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1498 = (&X60QcanRaise_0.fld_1);
        {
          (*destX60Qh_1498) = NIM_NIL;
          returnLabelX60Qh_1499: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1502 = X60QcanRaise_0.fld_1;
            {
              if  (destX60Qh_1502) {
                NB8 X60QxX60Qh_1503 = arcDec_0_sysvq0asl((&(*destX60Qh_1502).r_00));
                if  (X60QxX60Qh_1503) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1502).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_1502);}
                ;}
              ;
              returnLabelX60Qh_1504: ;}}
          returnLabelX60Qh_1501: ;}}}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = pow_1_witlvx8bf(x1_41, x2_41);
      if  (X60QcanRaise_1.fld_0) {
        result_43.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1507 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_1507) {
                  NB8 X60QxX60Qh_1508 = arcDec_0_sysvq0asl((&(*destX60Qh_1507).r_00));
                  if  (X60QxX60Qh_1508) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1507).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_1507);}
                  ;}
                ;
                returnLabelX60Qh_1509: ;}}
            returnLabelX60Qh_1506: ;}}
        exc_0_sysvq0asl = X60QexitExc_121;
        return result_43;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_46 = (&result_43.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1510 = (*X60Qlhs_46);
        {
          if  (destX60Qh_1510) {
            NB8 X60QxX60Qh_1511 = arcDec_0_sysvq0asl((&(*destX60Qh_1510).r_00));
            if  (X60QxX60Qh_1511) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1510).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1510);}
            ;}
          ;
          returnLabelX60Qh_1512: ;}}
      (*X60Qlhs_46) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1513 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_1513) = NIM_NIL;
          returnLabelX60Qh_1514: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1517 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_1517) {
                NB8 X60QxX60Qh_1518 = arcDec_0_sysvq0asl((&(*destX60Qh_1517).r_00));
                if  (X60QxX60Qh_1518) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1517).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_1517);}
                ;}
              ;
              returnLabelX60Qh_1519: ;}}
          returnLabelX60Qh_1516: ;}}}}
  ;
  return result_43;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_3_opeox9hqg(NF64 x1_42, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_42){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_44;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1522 = (&(*(&result_44)).fld_1);
        {
          (*destX60Qh_1522) = NIM_NIL;
          returnLabelX60Qh_1523: ;}}
      returnLabelX60Qh_1521: ;}}
  result_44.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = beside_1_bes7hmm4v1(x2_42, x1_42);
  if  (X60Qx_30.fld_0) {
    result_44.fld_0 = X60Qx_30.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1526 = X60Qx_30.fld_1;
          {
            if  (destX60Qh_1526) {
              NB8 X60QxX60Qh_1527 = arcDec_0_sysvq0asl((&(*destX60Qh_1526).r_00));
              if  (X60QxX60Qh_1527) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1526).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1526);}
              ;}
            ;
            returnLabelX60Qh_1528: ;}}
        returnLabelX60Qh_1525: ;}}
    exc_0_sysvq0asl = X60QexitExc_122;
    return result_44;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(X60Qx_30.fld_1, x2_42);
  if  (X60QcanRaise_0.fld_0) {
    result_44.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1531 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1531) {
              NB8 X60QxX60Qh_1532 = arcDec_0_sysvq0asl((&(*destX60Qh_1531).r_00));
              if  (X60QxX60Qh_1532) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1531).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1531);}
              ;}
            ;
            returnLabelX60Qh_1533: ;}}
        returnLabelX60Qh_1530: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1536 = X60Qx_30.fld_1;
          {
            if  (destX60Qh_1536) {
              NB8 X60QxX60Qh_1537 = arcDec_0_sysvq0asl((&(*destX60Qh_1536).r_00));
              if  (X60QxX60Qh_1537) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1536).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1536);}
              ;}
            ;
            returnLabelX60Qh_1538: ;}}
        returnLabelX60Qh_1535: ;}}
    exc_0_sysvq0asl = X60QexitExc_123;
    return result_44;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_47 = (&result_44.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1539 = (*X60Qlhs_47);
    {
      if  (destX60Qh_1539) {
        NB8 X60QxX60Qh_1540 = arcDec_0_sysvq0asl((&(*destX60Qh_1539).r_00));
        if  (X60QxX60Qh_1540) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1539).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1539);}
        ;}
      ;
      returnLabelX60Qh_1541: ;}}
  (*X60Qlhs_47) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1542 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1542) = NIM_NIL;
      returnLabelX60Qh_1543: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1546 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1546) {
            NB8 X60QxX60Qh_1547 = arcDec_0_sysvq0asl((&(*destX60Qh_1546).r_00));
            if  (X60QxX60Qh_1547) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1546).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1546);}
            ;}
          ;
          returnLabelX60Qh_1548: ;}}
      returnLabelX60Qh_1545: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1551 = X60Qx_30.fld_1;
        {
          if  (destX60Qh_1551) {
            NB8 X60QxX60Qh_1552 = arcDec_0_sysvq0asl((&(*destX60Qh_1551).r_00));
            if  (X60QxX60Qh_1552) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1551).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1551);}
            ;}
          ;
          returnLabelX60Qh_1553: ;}}
      returnLabelX60Qh_1550: ;}}
  exc_0_sysvq0asl = X60QexitExc_124;
  return result_44;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_4_opeox9hqg(NI64 x1_43, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_43){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_45;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1556 = (&(*(&result_45)).fld_1);
        {
          (*destX60Qh_1556) = NIM_NIL;
          returnLabelX60Qh_1557: ;}}
      returnLabelX60Qh_1555: ;}}
  result_45.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = beside_2_bes7hmm4v1(x2_43, x1_43, NIM_FALSE);
  if  (X60Qx_31.fld_0) {
    result_45.fld_0 = X60Qx_31.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1560 = X60Qx_31.fld_1;
          {
            if  (destX60Qh_1560) {
              NB8 X60QxX60Qh_1561 = arcDec_0_sysvq0asl((&(*destX60Qh_1560).r_00));
              if  (X60QxX60Qh_1561) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1560).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1560);}
              ;}
            ;
            returnLabelX60Qh_1562: ;}}
        returnLabelX60Qh_1559: ;}}
    exc_0_sysvq0asl = X60QexitExc_125;
    return result_45;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(X60Qx_31.fld_1, x2_43);
  if  (X60QcanRaise_0.fld_0) {
    result_45.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1565 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1565) {
              NB8 X60QxX60Qh_1566 = arcDec_0_sysvq0asl((&(*destX60Qh_1565).r_00));
              if  (X60QxX60Qh_1566) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1565).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1565);}
              ;}
            ;
            returnLabelX60Qh_1567: ;}}
        returnLabelX60Qh_1564: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1570 = X60Qx_31.fld_1;
          {
            if  (destX60Qh_1570) {
              NB8 X60QxX60Qh_1571 = arcDec_0_sysvq0asl((&(*destX60Qh_1570).r_00));
              if  (X60QxX60Qh_1571) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1570).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1570);}
              ;}
            ;
            returnLabelX60Qh_1572: ;}}
        returnLabelX60Qh_1569: ;}}
    exc_0_sysvq0asl = X60QexitExc_126;
    return result_45;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_48 = (&result_45.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1573 = (*X60Qlhs_48);
    {
      if  (destX60Qh_1573) {
        NB8 X60QxX60Qh_1574 = arcDec_0_sysvq0asl((&(*destX60Qh_1573).r_00));
        if  (X60QxX60Qh_1574) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1573).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1573);}
        ;}
      ;
      returnLabelX60Qh_1575: ;}}
  (*X60Qlhs_48) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1576 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1576) = NIM_NIL;
      returnLabelX60Qh_1577: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1580 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1580) {
            NB8 X60QxX60Qh_1581 = arcDec_0_sysvq0asl((&(*destX60Qh_1580).r_00));
            if  (X60QxX60Qh_1581) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1580).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1580);}
            ;}
          ;
          returnLabelX60Qh_1582: ;}}
      returnLabelX60Qh_1579: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1585 = X60Qx_31.fld_1;
        {
          if  (destX60Qh_1585) {
            NB8 X60QxX60Qh_1586 = arcDec_0_sysvq0asl((&(*destX60Qh_1585).r_00));
            if  (X60QxX60Qh_1586) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1585).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1585);}
            ;}
          ;
          returnLabelX60Qh_1587: ;}}
      returnLabelX60Qh_1584: ;}}
  exc_0_sysvq0asl = X60QexitExc_127;
  return result_45;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_5_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_44, Complex_0_Ilfacl51_ask5c81m5 x2_44){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_46;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1590 = (&(*(&result_46)).fld_1);
        {
          (*destX60Qh_1590) = NIM_NIL;
          returnLabelX60Qh_1591: ;}}
      returnLabelX60Qh_1589: ;}}
  result_46.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_32 = beside_4_bes7hmm4v1(x1_44, x2_44);
  if  (X60Qx_32.fld_0) {
    result_46.fld_0 = X60Qx_32.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1594 = X60Qx_32.fld_1;
          {
            if  (destX60Qh_1594) {
              NB8 X60QxX60Qh_1595 = arcDec_0_sysvq0asl((&(*destX60Qh_1594).r_00));
              if  (X60QxX60Qh_1595) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1594).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1594);}
              ;}
            ;
            returnLabelX60Qh_1596: ;}}
        returnLabelX60Qh_1593: ;}}
    exc_0_sysvq0asl = X60QexitExc_128;
    return result_46;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(x1_44, X60Qx_32.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_46.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1599 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1599) {
              NB8 X60QxX60Qh_1600 = arcDec_0_sysvq0asl((&(*destX60Qh_1599).r_00));
              if  (X60QxX60Qh_1600) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1599).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1599);}
              ;}
            ;
            returnLabelX60Qh_1601: ;}}
        returnLabelX60Qh_1598: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1604 = X60Qx_32.fld_1;
          {
            if  (destX60Qh_1604) {
              NB8 X60QxX60Qh_1605 = arcDec_0_sysvq0asl((&(*destX60Qh_1604).r_00));
              if  (X60QxX60Qh_1605) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1604).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1604);}
              ;}
            ;
            returnLabelX60Qh_1606: ;}}
        returnLabelX60Qh_1603: ;}}
    exc_0_sysvq0asl = X60QexitExc_129;
    return result_46;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_49 = (&result_46.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1607 = (*X60Qlhs_49);
    {
      if  (destX60Qh_1607) {
        NB8 X60QxX60Qh_1608 = arcDec_0_sysvq0asl((&(*destX60Qh_1607).r_00));
        if  (X60QxX60Qh_1608) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1607).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1607);}
        ;}
      ;
      returnLabelX60Qh_1609: ;}}
  (*X60Qlhs_49) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1610 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1610) = NIM_NIL;
      returnLabelX60Qh_1611: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1614 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1614) {
            NB8 X60QxX60Qh_1615 = arcDec_0_sysvq0asl((&(*destX60Qh_1614).r_00));
            if  (X60QxX60Qh_1615) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1614).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1614);}
            ;}
          ;
          returnLabelX60Qh_1616: ;}}
      returnLabelX60Qh_1613: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1619 = X60Qx_32.fld_1;
        {
          if  (destX60Qh_1619) {
            NB8 X60QxX60Qh_1620 = arcDec_0_sysvq0asl((&(*destX60Qh_1619).r_00));
            if  (X60QxX60Qh_1620) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1619).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1619);}
            ;}
          ;
          returnLabelX60Qh_1621: ;}}
      returnLabelX60Qh_1618: ;}}
  exc_0_sysvq0asl = X60QexitExc_130;
  return result_46;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_6_opeox9hqg(Complex_0_Ilfacl51_ask5c81m5 x1_45, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_45){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_47;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1624 = (&(*(&result_47)).fld_1);
        {
          (*destX60Qh_1624) = NIM_NIL;
          returnLabelX60Qh_1625: ;}}
      returnLabelX60Qh_1623: ;}}
  result_47.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_33 = beside_4_bes7hmm4v1(x2_45, x1_45);
  if  (X60Qx_33.fld_0) {
    result_47.fld_0 = X60Qx_33.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1628 = X60Qx_33.fld_1;
          {
            if  (destX60Qh_1628) {
              NB8 X60QxX60Qh_1629 = arcDec_0_sysvq0asl((&(*destX60Qh_1628).r_00));
              if  (X60QxX60Qh_1629) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1628).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1628);}
              ;}
            ;
            returnLabelX60Qh_1630: ;}}
        returnLabelX60Qh_1627: ;}}
    exc_0_sysvq0asl = X60QexitExc_131;
    return result_47;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(X60Qx_33.fld_1, x2_45);
  if  (X60QcanRaise_0.fld_0) {
    result_47.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1633 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1633) {
              NB8 X60QxX60Qh_1634 = arcDec_0_sysvq0asl((&(*destX60Qh_1633).r_00));
              if  (X60QxX60Qh_1634) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1633).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1633);}
              ;}
            ;
            returnLabelX60Qh_1635: ;}}
        returnLabelX60Qh_1632: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1638 = X60Qx_33.fld_1;
          {
            if  (destX60Qh_1638) {
              NB8 X60QxX60Qh_1639 = arcDec_0_sysvq0asl((&(*destX60Qh_1638).r_00));
              if  (X60QxX60Qh_1639) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1638).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1638);}
              ;}
            ;
            returnLabelX60Qh_1640: ;}}
        returnLabelX60Qh_1637: ;}}
    exc_0_sysvq0asl = X60QexitExc_132;
    return result_47;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_50 = (&result_47.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1641 = (*X60Qlhs_50);
    {
      if  (destX60Qh_1641) {
        NB8 X60QxX60Qh_1642 = arcDec_0_sysvq0asl((&(*destX60Qh_1641).r_00));
        if  (X60QxX60Qh_1642) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1641).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1641);}
        ;}
      ;
      returnLabelX60Qh_1643: ;}}
  (*X60Qlhs_50) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1644 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1644) = NIM_NIL;
      returnLabelX60Qh_1645: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1648 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1648) {
            NB8 X60QxX60Qh_1649 = arcDec_0_sysvq0asl((&(*destX60Qh_1648).r_00));
            if  (X60QxX60Qh_1649) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1648).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1648);}
            ;}
          ;
          returnLabelX60Qh_1650: ;}}
      returnLabelX60Qh_1647: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1653 = X60Qx_33.fld_1;
        {
          if  (destX60Qh_1653) {
            NB8 X60QxX60Qh_1654 = arcDec_0_sysvq0asl((&(*destX60Qh_1653).r_00));
            if  (X60QxX60Qh_1654) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1653).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1653);}
            ;}
          ;
          returnLabelX60Qh_1655: ;}}
      returnLabelX60Qh_1652: ;}}
  exc_0_sysvq0asl = X60QexitExc_133;
  return result_47;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_46, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_46){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_48;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1658 = (&(*(&result_48)).fld_1);
        {
          (*destX60Qh_1658) = NIM_NIL;
          returnLabelX60Qh_1659: ;}}
      returnLabelX60Qh_1657: ;}}
  result_48.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(x1_46, x2_46);
  if  (X60QcanRaise_0.fld_0) {
    result_48.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_134 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1662 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1662) {
              NB8 X60QxX60Qh_1663 = arcDec_0_sysvq0asl((&(*destX60Qh_1662).r_00));
              if  (X60QxX60Qh_1663) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1662).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1662);}
              ;}
            ;
            returnLabelX60Qh_1664: ;}}
        returnLabelX60Qh_1661: ;}}
    exc_0_sysvq0asl = X60QexitExc_134;
    return result_48;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_51 = (&result_48.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1665 = (*X60Qlhs_51);
    {
      if  (destX60Qh_1665) {
        NB8 X60QxX60Qh_1666 = arcDec_0_sysvq0asl((&(*destX60Qh_1665).r_00));
        if  (X60QxX60Qh_1666) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1665).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1665);}
        ;}
      ;
      returnLabelX60Qh_1667: ;}}
  (*X60Qlhs_51) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1668 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1668) = NIM_NIL;
      returnLabelX60Qh_1669: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_135 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1672 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1672) {
            NB8 X60QxX60Qh_1673 = arcDec_0_sysvq0asl((&(*destX60Qh_1672).r_00));
            if  (X60QxX60Qh_1673) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1672).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1672);}
            ;}
          ;
          returnLabelX60Qh_1674: ;}}
      returnLabelX60Qh_1671: ;}}
  exc_0_sysvq0asl = X60QexitExc_135;
  return result_48;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_47, NF64 x2_47){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_49;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1677 = (&(*(&result_49)).fld_1);
        {
          (*destX60Qh_1677) = NIM_NIL;
          returnLabelX60Qh_1678: ;}}
      returnLabelX60Qh_1676: ;}}
  result_49.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_34 = beside_1_bes7hmm4v1(x1_47, x2_47);
  if  (X60Qx_34.fld_0) {
    result_49.fld_0 = X60Qx_34.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_136 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1681 = X60Qx_34.fld_1;
          {
            if  (destX60Qh_1681) {
              NB8 X60QxX60Qh_1682 = arcDec_0_sysvq0asl((&(*destX60Qh_1681).r_00));
              if  (X60QxX60Qh_1682) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1681).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1681);}
              ;}
            ;
            returnLabelX60Qh_1683: ;}}
        returnLabelX60Qh_1680: ;}}
    exc_0_sysvq0asl = X60QexitExc_136;
    return result_49;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(x1_47, X60Qx_34.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_49.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_137 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1686 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1686) {
              NB8 X60QxX60Qh_1687 = arcDec_0_sysvq0asl((&(*destX60Qh_1686).r_00));
              if  (X60QxX60Qh_1687) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1686).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1686);}
              ;}
            ;
            returnLabelX60Qh_1688: ;}}
        returnLabelX60Qh_1685: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1691 = X60Qx_34.fld_1;
          {
            if  (destX60Qh_1691) {
              NB8 X60QxX60Qh_1692 = arcDec_0_sysvq0asl((&(*destX60Qh_1691).r_00));
              if  (X60QxX60Qh_1692) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1691).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1691);}
              ;}
            ;
            returnLabelX60Qh_1693: ;}}
        returnLabelX60Qh_1690: ;}}
    exc_0_sysvq0asl = X60QexitExc_137;
    return result_49;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_52 = (&result_49.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1694 = (*X60Qlhs_52);
    {
      if  (destX60Qh_1694) {
        NB8 X60QxX60Qh_1695 = arcDec_0_sysvq0asl((&(*destX60Qh_1694).r_00));
        if  (X60QxX60Qh_1695) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1694).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1694);}
        ;}
      ;
      returnLabelX60Qh_1696: ;}}
  (*X60Qlhs_52) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1697 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1697) = NIM_NIL;
      returnLabelX60Qh_1698: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_138 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1701 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1701) {
            NB8 X60QxX60Qh_1702 = arcDec_0_sysvq0asl((&(*destX60Qh_1701).r_00));
            if  (X60QxX60Qh_1702) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1701).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1701);}
            ;}
          ;
          returnLabelX60Qh_1703: ;}}
      returnLabelX60Qh_1700: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1706 = X60Qx_34.fld_1;
        {
          if  (destX60Qh_1706) {
            NB8 X60QxX60Qh_1707 = arcDec_0_sysvq0asl((&(*destX60Qh_1706).r_00));
            if  (X60QxX60Qh_1707) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1706).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1706);}
            ;}
          ;
          returnLabelX60Qh_1708: ;}}
      returnLabelX60Qh_1705: ;}}
  exc_0_sysvq0asl = X60QexitExc_138;
  return result_49;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_48, NI64 x2_48){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_50;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1711 = (&(*(&result_50)).fld_1);
        {
          (*destX60Qh_1711) = NIM_NIL;
          returnLabelX60Qh_1712: ;}}
      returnLabelX60Qh_1710: ;}}
  result_50.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_35 = beside_2_bes7hmm4v1(x1_48, x2_48, NIM_TRUE);
  if  (X60Qx_35.fld_0) {
    result_50.fld_0 = X60Qx_35.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_139 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1715 = X60Qx_35.fld_1;
          {
            if  (destX60Qh_1715) {
              NB8 X60QxX60Qh_1716 = arcDec_0_sysvq0asl((&(*destX60Qh_1715).r_00));
              if  (X60QxX60Qh_1716) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1715).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1715);}
              ;}
            ;
            returnLabelX60Qh_1717: ;}}
        returnLabelX60Qh_1714: ;}}
    exc_0_sysvq0asl = X60QexitExc_139;
    return result_50;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(x1_48, X60Qx_35.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_50.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_140 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1720 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1720) {
              NB8 X60QxX60Qh_1721 = arcDec_0_sysvq0asl((&(*destX60Qh_1720).r_00));
              if  (X60QxX60Qh_1721) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1720).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1720);}
              ;}
            ;
            returnLabelX60Qh_1722: ;}}
        returnLabelX60Qh_1719: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1725 = X60Qx_35.fld_1;
          {
            if  (destX60Qh_1725) {
              NB8 X60QxX60Qh_1726 = arcDec_0_sysvq0asl((&(*destX60Qh_1725).r_00));
              if  (X60QxX60Qh_1726) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1725).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1725);}
              ;}
            ;
            returnLabelX60Qh_1727: ;}}
        returnLabelX60Qh_1724: ;}}
    exc_0_sysvq0asl = X60QexitExc_140;
    return result_50;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_53 = (&result_50.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1728 = (*X60Qlhs_53);
    {
      if  (destX60Qh_1728) {
        NB8 X60QxX60Qh_1729 = arcDec_0_sysvq0asl((&(*destX60Qh_1728).r_00));
        if  (X60QxX60Qh_1729) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1728).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1728);}
        ;}
      ;
      returnLabelX60Qh_1730: ;}}
  (*X60Qlhs_53) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1731 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1731) = NIM_NIL;
      returnLabelX60Qh_1732: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_141 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1735 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1735) {
            NB8 X60QxX60Qh_1736 = arcDec_0_sysvq0asl((&(*destX60Qh_1735).r_00));
            if  (X60QxX60Qh_1736) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1735).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1735);}
            ;}
          ;
          returnLabelX60Qh_1737: ;}}
      returnLabelX60Qh_1734: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1740 = X60Qx_35.fld_1;
        {
          if  (destX60Qh_1740) {
            NB8 X60QxX60Qh_1741 = arcDec_0_sysvq0asl((&(*destX60Qh_1740).r_00));
            if  (X60QxX60Qh_1741) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1740).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1740);}
            ;}
          ;
          returnLabelX60Qh_1742: ;}}
      returnLabelX60Qh_1739: ;}}
  exc_0_sysvq0asl = X60QexitExc_141;
  return result_50;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_3_opeox9hqg(NF64 x1_49, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_49){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_51;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1745 = (&(*(&result_51)).fld_1);
        {
          (*destX60Qh_1745) = NIM_NIL;
          returnLabelX60Qh_1746: ;}}
      returnLabelX60Qh_1744: ;}}
  result_51.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_36 = beside_1_bes7hmm4v1(x2_49, x1_49);
  if  (X60Qx_36.fld_0) {
    result_51.fld_0 = X60Qx_36.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_142 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1749 = X60Qx_36.fld_1;
          {
            if  (destX60Qh_1749) {
              NB8 X60QxX60Qh_1750 = arcDec_0_sysvq0asl((&(*destX60Qh_1749).r_00));
              if  (X60QxX60Qh_1750) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1749).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1749);}
              ;}
            ;
            returnLabelX60Qh_1751: ;}}
        returnLabelX60Qh_1748: ;}}
    exc_0_sysvq0asl = X60QexitExc_142;
    return result_51;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(X60Qx_36.fld_1, x2_49);
  if  (X60QcanRaise_0.fld_0) {
    result_51.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_143 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1754 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1754) {
              NB8 X60QxX60Qh_1755 = arcDec_0_sysvq0asl((&(*destX60Qh_1754).r_00));
              if  (X60QxX60Qh_1755) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1754).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1754);}
              ;}
            ;
            returnLabelX60Qh_1756: ;}}
        returnLabelX60Qh_1753: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1759 = X60Qx_36.fld_1;
          {
            if  (destX60Qh_1759) {
              NB8 X60QxX60Qh_1760 = arcDec_0_sysvq0asl((&(*destX60Qh_1759).r_00));
              if  (X60QxX60Qh_1760) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1759).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1759);}
              ;}
            ;
            returnLabelX60Qh_1761: ;}}
        returnLabelX60Qh_1758: ;}}
    exc_0_sysvq0asl = X60QexitExc_143;
    return result_51;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_54 = (&result_51.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1762 = (*X60Qlhs_54);
    {
      if  (destX60Qh_1762) {
        NB8 X60QxX60Qh_1763 = arcDec_0_sysvq0asl((&(*destX60Qh_1762).r_00));
        if  (X60QxX60Qh_1763) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1762).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1762);}
        ;}
      ;
      returnLabelX60Qh_1764: ;}}
  (*X60Qlhs_54) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1765 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1765) = NIM_NIL;
      returnLabelX60Qh_1766: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_144 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1769 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1769) {
            NB8 X60QxX60Qh_1770 = arcDec_0_sysvq0asl((&(*destX60Qh_1769).r_00));
            if  (X60QxX60Qh_1770) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1769).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1769);}
            ;}
          ;
          returnLabelX60Qh_1771: ;}}
      returnLabelX60Qh_1768: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1774 = X60Qx_36.fld_1;
        {
          if  (destX60Qh_1774) {
            NB8 X60QxX60Qh_1775 = arcDec_0_sysvq0asl((&(*destX60Qh_1774).r_00));
            if  (X60QxX60Qh_1775) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1774).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1774);}
            ;}
          ;
          returnLabelX60Qh_1776: ;}}
      returnLabelX60Qh_1773: ;}}
  exc_0_sysvq0asl = X60QexitExc_144;
  return result_51;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_4_opeox9hqg(NI64 x1_50, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_50){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_52;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1779 = (&(*(&result_52)).fld_1);
        {
          (*destX60Qh_1779) = NIM_NIL;
          returnLabelX60Qh_1780: ;}}
      returnLabelX60Qh_1778: ;}}
  result_52.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_37 = beside_2_bes7hmm4v1(x2_50, x1_50, NIM_TRUE);
  if  (X60Qx_37.fld_0) {
    result_52.fld_0 = X60Qx_37.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_145 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1783 = X60Qx_37.fld_1;
          {
            if  (destX60Qh_1783) {
              NB8 X60QxX60Qh_1784 = arcDec_0_sysvq0asl((&(*destX60Qh_1783).r_00));
              if  (X60QxX60Qh_1784) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1783).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1783);}
              ;}
            ;
            returnLabelX60Qh_1785: ;}}
        returnLabelX60Qh_1782: ;}}
    exc_0_sysvq0asl = X60QexitExc_145;
    return result_52;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(X60Qx_37.fld_1, x2_50);
  if  (X60QcanRaise_0.fld_0) {
    result_52.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_146 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1788 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1788) {
              NB8 X60QxX60Qh_1789 = arcDec_0_sysvq0asl((&(*destX60Qh_1788).r_00));
              if  (X60QxX60Qh_1789) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1788).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1788);}
              ;}
            ;
            returnLabelX60Qh_1790: ;}}
        returnLabelX60Qh_1787: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1793 = X60Qx_37.fld_1;
          {
            if  (destX60Qh_1793) {
              NB8 X60QxX60Qh_1794 = arcDec_0_sysvq0asl((&(*destX60Qh_1793).r_00));
              if  (X60QxX60Qh_1794) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1793).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1793);}
              ;}
            ;
            returnLabelX60Qh_1795: ;}}
        returnLabelX60Qh_1792: ;}}
    exc_0_sysvq0asl = X60QexitExc_146;
    return result_52;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_55 = (&result_52.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1796 = (*X60Qlhs_55);
    {
      if  (destX60Qh_1796) {
        NB8 X60QxX60Qh_1797 = arcDec_0_sysvq0asl((&(*destX60Qh_1796).r_00));
        if  (X60QxX60Qh_1797) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1796).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1796);}
        ;}
      ;
      returnLabelX60Qh_1798: ;}}
  (*X60Qlhs_55) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1799 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1799) = NIM_NIL;
      returnLabelX60Qh_1800: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_147 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1803 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1803) {
            NB8 X60QxX60Qh_1804 = arcDec_0_sysvq0asl((&(*destX60Qh_1803).r_00));
            if  (X60QxX60Qh_1804) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1803).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1803);}
            ;}
          ;
          returnLabelX60Qh_1805: ;}}
      returnLabelX60Qh_1802: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1808 = X60Qx_37.fld_1;
        {
          if  (destX60Qh_1808) {
            NB8 X60QxX60Qh_1809 = arcDec_0_sysvq0asl((&(*destX60Qh_1808).r_00));
            if  (X60QxX60Qh_1809) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1808).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1808);}
            ;}
          ;
          returnLabelX60Qh_1810: ;}}
      returnLabelX60Qh_1807: ;}}
  exc_0_sysvq0asl = X60QexitExc_147;
  return result_52;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_5_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_51, Complex_0_Ilfacl51_ask5c81m5 x2_51){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_53;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1813 = (&(*(&result_53)).fld_1);
        {
          (*destX60Qh_1813) = NIM_NIL;
          returnLabelX60Qh_1814: ;}}
      returnLabelX60Qh_1812: ;}}
  result_53.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_38 = beside_4_bes7hmm4v1(x1_51, x2_51);
  if  (X60Qx_38.fld_0) {
    result_53.fld_0 = X60Qx_38.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_148 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1817 = X60Qx_38.fld_1;
          {
            if  (destX60Qh_1817) {
              NB8 X60QxX60Qh_1818 = arcDec_0_sysvq0asl((&(*destX60Qh_1817).r_00));
              if  (X60QxX60Qh_1818) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1817).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1817);}
              ;}
            ;
            returnLabelX60Qh_1819: ;}}
        returnLabelX60Qh_1816: ;}}
    exc_0_sysvq0asl = X60QexitExc_148;
    return result_53;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(x1_51, X60Qx_38.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_53.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_149 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1822 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1822) {
              NB8 X60QxX60Qh_1823 = arcDec_0_sysvq0asl((&(*destX60Qh_1822).r_00));
              if  (X60QxX60Qh_1823) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1822).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1822);}
              ;}
            ;
            returnLabelX60Qh_1824: ;}}
        returnLabelX60Qh_1821: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1827 = X60Qx_38.fld_1;
          {
            if  (destX60Qh_1827) {
              NB8 X60QxX60Qh_1828 = arcDec_0_sysvq0asl((&(*destX60Qh_1827).r_00));
              if  (X60QxX60Qh_1828) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1827).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1827);}
              ;}
            ;
            returnLabelX60Qh_1829: ;}}
        returnLabelX60Qh_1826: ;}}
    exc_0_sysvq0asl = X60QexitExc_149;
    return result_53;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_56 = (&result_53.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1830 = (*X60Qlhs_56);
    {
      if  (destX60Qh_1830) {
        NB8 X60QxX60Qh_1831 = arcDec_0_sysvq0asl((&(*destX60Qh_1830).r_00));
        if  (X60QxX60Qh_1831) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1830).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1830);}
        ;}
      ;
      returnLabelX60Qh_1832: ;}}
  (*X60Qlhs_56) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1833 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1833) = NIM_NIL;
      returnLabelX60Qh_1834: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_150 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1837 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1837) {
            NB8 X60QxX60Qh_1838 = arcDec_0_sysvq0asl((&(*destX60Qh_1837).r_00));
            if  (X60QxX60Qh_1838) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1837).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1837);}
            ;}
          ;
          returnLabelX60Qh_1839: ;}}
      returnLabelX60Qh_1836: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1842 = X60Qx_38.fld_1;
        {
          if  (destX60Qh_1842) {
            NB8 X60QxX60Qh_1843 = arcDec_0_sysvq0asl((&(*destX60Qh_1842).r_00));
            if  (X60QxX60Qh_1843) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1842).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1842);}
            ;}
          ;
          returnLabelX60Qh_1844: ;}}
      returnLabelX60Qh_1841: ;}}
  exc_0_sysvq0asl = X60QexitExc_150;
  return result_53;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_6_opeox9hqg(Complex_0_Ilfacl51_ask5c81m5 x1_52, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_52){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_54;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1847 = (&(*(&result_54)).fld_1);
        {
          (*destX60Qh_1847) = NIM_NIL;
          returnLabelX60Qh_1848: ;}}
      returnLabelX60Qh_1846: ;}}
  result_54.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_39 = beside_4_bes7hmm4v1(x2_52, x1_52);
  if  (X60Qx_39.fld_0) {
    result_54.fld_0 = X60Qx_39.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_151 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1851 = X60Qx_39.fld_1;
          {
            if  (destX60Qh_1851) {
              NB8 X60QxX60Qh_1852 = arcDec_0_sysvq0asl((&(*destX60Qh_1851).r_00));
              if  (X60QxX60Qh_1852) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1851).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1851);}
              ;}
            ;
            returnLabelX60Qh_1853: ;}}
        returnLabelX60Qh_1850: ;}}
    exc_0_sysvq0asl = X60QexitExc_151;
    return result_54;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(X60Qx_39.fld_1, x2_52);
  if  (X60QcanRaise_0.fld_0) {
    result_54.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_152 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1856 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1856) {
              NB8 X60QxX60Qh_1857 = arcDec_0_sysvq0asl((&(*destX60Qh_1856).r_00));
              if  (X60QxX60Qh_1857) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1856).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1856);}
              ;}
            ;
            returnLabelX60Qh_1858: ;}}
        returnLabelX60Qh_1855: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1861 = X60Qx_39.fld_1;
          {
            if  (destX60Qh_1861) {
              NB8 X60QxX60Qh_1862 = arcDec_0_sysvq0asl((&(*destX60Qh_1861).r_00));
              if  (X60QxX60Qh_1862) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1861).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1861);}
              ;}
            ;
            returnLabelX60Qh_1863: ;}}
        returnLabelX60Qh_1860: ;}}
    exc_0_sysvq0asl = X60QexitExc_152;
    return result_54;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_57 = (&result_54.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1864 = (*X60Qlhs_57);
    {
      if  (destX60Qh_1864) {
        NB8 X60QxX60Qh_1865 = arcDec_0_sysvq0asl((&(*destX60Qh_1864).r_00));
        if  (X60QxX60Qh_1865) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1864).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1864);}
        ;}
      ;
      returnLabelX60Qh_1866: ;}}
  (*X60Qlhs_57) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1867 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1867) = NIM_NIL;
      returnLabelX60Qh_1868: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_153 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1871 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1871) {
            NB8 X60QxX60Qh_1872 = arcDec_0_sysvq0asl((&(*destX60Qh_1871).r_00));
            if  (X60QxX60Qh_1872) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1871).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1871);}
            ;}
          ;
          returnLabelX60Qh_1873: ;}}
      returnLabelX60Qh_1870: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1876 = X60Qx_39.fld_1;
        {
          if  (destX60Qh_1876) {
            NB8 X60QxX60Qh_1877 = arcDec_0_sysvq0asl((&(*destX60Qh_1876).r_00));
            if  (X60QxX60Qh_1877) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1876).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1876);}
            ;}
          ;
          returnLabelX60Qh_1878: ;}}
      returnLabelX60Qh_1875: ;}}
  exc_0_sysvq0asl = X60QexitExc_153;
  return result_54;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_7_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_53, NB8 x2_53){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_55;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1881 = (&(*(&result_55)).fld_1);
        {
          (*destX60Qh_1881) = NIM_NIL;
          returnLabelX60Qh_1882: ;}}
      returnLabelX60Qh_1880: ;}}
  result_55.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_40 = beside_3_bes7hmm4v1(x1_53, x2_53);
  if  (X60Qx_40.fld_0) {
    result_55.fld_0 = X60Qx_40.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_154 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1885 = X60Qx_40.fld_1;
          {
            if  (destX60Qh_1885) {
              NB8 X60QxX60Qh_1886 = arcDec_0_sysvq0asl((&(*destX60Qh_1885).r_00));
              if  (X60QxX60Qh_1886) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1885).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1885);}
              ;}
            ;
            returnLabelX60Qh_1887: ;}}
        returnLabelX60Qh_1884: ;}}
    exc_0_sysvq0asl = X60QexitExc_154;
    return result_55;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(x1_53, X60Qx_40.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_55.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_155 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1890 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1890) {
              NB8 X60QxX60Qh_1891 = arcDec_0_sysvq0asl((&(*destX60Qh_1890).r_00));
              if  (X60QxX60Qh_1891) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1890).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1890);}
              ;}
            ;
            returnLabelX60Qh_1892: ;}}
        returnLabelX60Qh_1889: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1895 = X60Qx_40.fld_1;
          {
            if  (destX60Qh_1895) {
              NB8 X60QxX60Qh_1896 = arcDec_0_sysvq0asl((&(*destX60Qh_1895).r_00));
              if  (X60QxX60Qh_1896) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1895).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1895);}
              ;}
            ;
            returnLabelX60Qh_1897: ;}}
        returnLabelX60Qh_1894: ;}}
    exc_0_sysvq0asl = X60QexitExc_155;
    return result_55;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_58 = (&result_55.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1898 = (*X60Qlhs_58);
    {
      if  (destX60Qh_1898) {
        NB8 X60QxX60Qh_1899 = arcDec_0_sysvq0asl((&(*destX60Qh_1898).r_00));
        if  (X60QxX60Qh_1899) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1898).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1898);}
        ;}
      ;
      returnLabelX60Qh_1900: ;}}
  (*X60Qlhs_58) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1901 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1901) = NIM_NIL;
      returnLabelX60Qh_1902: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_156 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1905 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1905) {
            NB8 X60QxX60Qh_1906 = arcDec_0_sysvq0asl((&(*destX60Qh_1905).r_00));
            if  (X60QxX60Qh_1906) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1905).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1905);}
            ;}
          ;
          returnLabelX60Qh_1907: ;}}
      returnLabelX60Qh_1904: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1910 = X60Qx_40.fld_1;
        {
          if  (destX60Qh_1910) {
            NB8 X60QxX60Qh_1911 = arcDec_0_sysvq0asl((&(*destX60Qh_1910).r_00));
            if  (X60QxX60Qh_1911) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1910).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1910);}
            ;}
          ;
          returnLabelX60Qh_1912: ;}}
      returnLabelX60Qh_1909: ;}}
  exc_0_sysvq0asl = X60QexitExc_156;
  return result_55;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_8_opeox9hqg(NB8 x1_54, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_54){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_56;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1915 = (&(*(&result_56)).fld_1);
        {
          (*destX60Qh_1915) = NIM_NIL;
          returnLabelX60Qh_1916: ;}}
      returnLabelX60Qh_1914: ;}}
  result_56.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_41 = beside_3_bes7hmm4v1(x2_54, x1_54);
  if  (X60Qx_41.fld_0) {
    result_56.fld_0 = X60Qx_41.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_157 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1919 = X60Qx_41.fld_1;
          {
            if  (destX60Qh_1919) {
              NB8 X60QxX60Qh_1920 = arcDec_0_sysvq0asl((&(*destX60Qh_1919).r_00));
              if  (X60QxX60Qh_1920) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1919).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1919);}
              ;}
            ;
            returnLabelX60Qh_1921: ;}}
        returnLabelX60Qh_1918: ;}}
    exc_0_sysvq0asl = X60QexitExc_157;
    return result_56;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(X60Qx_41.fld_1, x2_54);
  if  (X60QcanRaise_0.fld_0) {
    result_56.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_158 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1924 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1924) {
              NB8 X60QxX60Qh_1925 = arcDec_0_sysvq0asl((&(*destX60Qh_1924).r_00));
              if  (X60QxX60Qh_1925) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1924).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1924);}
              ;}
            ;
            returnLabelX60Qh_1926: ;}}
        returnLabelX60Qh_1923: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1929 = X60Qx_41.fld_1;
          {
            if  (destX60Qh_1929) {
              NB8 X60QxX60Qh_1930 = arcDec_0_sysvq0asl((&(*destX60Qh_1929).r_00));
              if  (X60QxX60Qh_1930) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1929).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1929);}
              ;}
            ;
            returnLabelX60Qh_1931: ;}}
        returnLabelX60Qh_1928: ;}}
    exc_0_sysvq0asl = X60QexitExc_158;
    return result_56;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_59 = (&result_56.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1932 = (*X60Qlhs_59);
    {
      if  (destX60Qh_1932) {
        NB8 X60QxX60Qh_1933 = arcDec_0_sysvq0asl((&(*destX60Qh_1932).r_00));
        if  (X60QxX60Qh_1933) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1932).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1932);}
        ;}
      ;
      returnLabelX60Qh_1934: ;}}
  (*X60Qlhs_59) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1935 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1935) = NIM_NIL;
      returnLabelX60Qh_1936: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_159 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1939 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1939) {
            NB8 X60QxX60Qh_1940 = arcDec_0_sysvq0asl((&(*destX60Qh_1939).r_00));
            if  (X60QxX60Qh_1940) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1939).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1939);}
            ;}
          ;
          returnLabelX60Qh_1941: ;}}
      returnLabelX60Qh_1938: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1944 = X60Qx_41.fld_1;
        {
          if  (destX60Qh_1944) {
            NB8 X60QxX60Qh_1945 = arcDec_0_sysvq0asl((&(*destX60Qh_1944).r_00));
            if  (X60QxX60Qh_1945) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1944).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1944);}
            ;}
          ;
          returnLabelX60Qh_1946: ;}}
      returnLabelX60Qh_1943: ;}}
  exc_0_sysvq0asl = X60QexitExc_159;
  return result_56;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_55, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_55){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_57;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1949 = (&(*(&result_57)).fld_1);
        {
          (*destX60Qh_1949) = NIM_NIL;
          returnLabelX60Qh_1950: ;}}
      returnLabelX60Qh_1948: ;}}
  result_57.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = less_0_funtz6gny(x1_55, x2_55);
  if  (X60QcanRaise_0.fld_0) {
    result_57.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_160 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1953 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1953) {
              NB8 X60QxX60Qh_1954 = arcDec_0_sysvq0asl((&(*destX60Qh_1953).r_00));
              if  (X60QxX60Qh_1954) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1953).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1953);}
              ;}
            ;
            returnLabelX60Qh_1955: ;}}
        returnLabelX60Qh_1952: ;}}
    exc_0_sysvq0asl = X60QexitExc_160;
    return result_57;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_60 = (&result_57.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1956 = (*X60Qlhs_60);
    {
      if  (destX60Qh_1956) {
        NB8 X60QxX60Qh_1957 = arcDec_0_sysvq0asl((&(*destX60Qh_1956).r_00));
        if  (X60QxX60Qh_1957) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1956).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1956);}
        ;}
      ;
      returnLabelX60Qh_1958: ;}}
  (*X60Qlhs_60) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1959 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1959) = NIM_NIL;
      returnLabelX60Qh_1960: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_161 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1963 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1963) {
            NB8 X60QxX60Qh_1964 = arcDec_0_sysvq0asl((&(*destX60Qh_1963).r_00));
            if  (X60QxX60Qh_1964) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1963).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1963);}
            ;}
          ;
          returnLabelX60Qh_1965: ;}}
      returnLabelX60Qh_1962: ;}}
  exc_0_sysvq0asl = X60QexitExc_161;
  return result_57;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_56, NF64 x2_56){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_58;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1968 = (&(*(&result_58)).fld_1);
        {
          (*destX60Qh_1968) = NIM_NIL;
          returnLabelX60Qh_1969: ;}}
      returnLabelX60Qh_1967: ;}}
  result_58.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_42 = beside_1_bes7hmm4v1(x1_56, x2_56);
  if  (X60Qx_42.fld_0) {
    result_58.fld_0 = X60Qx_42.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_162 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1972 = X60Qx_42.fld_1;
          {
            if  (destX60Qh_1972) {
              NB8 X60QxX60Qh_1973 = arcDec_0_sysvq0asl((&(*destX60Qh_1972).r_00));
              if  (X60QxX60Qh_1973) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1972).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1972);}
              ;}
            ;
            returnLabelX60Qh_1974: ;}}
        returnLabelX60Qh_1971: ;}}
    exc_0_sysvq0asl = X60QexitExc_162;
    return result_58;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = less_0_funtz6gny(x1_56, X60Qx_42.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_58.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_163 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1977 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1977) {
              NB8 X60QxX60Qh_1978 = arcDec_0_sysvq0asl((&(*destX60Qh_1977).r_00));
              if  (X60QxX60Qh_1978) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1977).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1977);}
              ;}
            ;
            returnLabelX60Qh_1979: ;}}
        returnLabelX60Qh_1976: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1982 = X60Qx_42.fld_1;
          {
            if  (destX60Qh_1982) {
              NB8 X60QxX60Qh_1983 = arcDec_0_sysvq0asl((&(*destX60Qh_1982).r_00));
              if  (X60QxX60Qh_1983) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1982).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1982);}
              ;}
            ;
            returnLabelX60Qh_1984: ;}}
        returnLabelX60Qh_1981: ;}}
    exc_0_sysvq0asl = X60QexitExc_163;
    return result_58;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_61 = (&result_58.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1985 = (*X60Qlhs_61);
    {
      if  (destX60Qh_1985) {
        NB8 X60QxX60Qh_1986 = arcDec_0_sysvq0asl((&(*destX60Qh_1985).r_00));
        if  (X60QxX60Qh_1986) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1985).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1985);}
        ;}
      ;
      returnLabelX60Qh_1987: ;}}
  (*X60Qlhs_61) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1988 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1988) = NIM_NIL;
      returnLabelX60Qh_1989: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_164 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1992 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1992) {
            NB8 X60QxX60Qh_1993 = arcDec_0_sysvq0asl((&(*destX60Qh_1992).r_00));
            if  (X60QxX60Qh_1993) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1992).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1992);}
            ;}
          ;
          returnLabelX60Qh_1994: ;}}
      returnLabelX60Qh_1991: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1997 = X60Qx_42.fld_1;
        {
          if  (destX60Qh_1997) {
            NB8 X60QxX60Qh_1998 = arcDec_0_sysvq0asl((&(*destX60Qh_1997).r_00));
            if  (X60QxX60Qh_1998) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1997).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1997);}
            ;}
          ;
          returnLabelX60Qh_1999: ;}}
      returnLabelX60Qh_1996: ;}}
  exc_0_sysvq0asl = X60QexitExc_164;
  return result_58;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_57, NI64 x2_57){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_59;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2002 = (&(*(&result_59)).fld_1);
        {
          (*destX60Qh_2002) = NIM_NIL;
          returnLabelX60Qh_2003: ;}}
      returnLabelX60Qh_2001: ;}}
  result_59.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_43 = beside_2_bes7hmm4v1(x1_57, x2_57, NIM_TRUE);
  if  (X60Qx_43.fld_0) {
    result_59.fld_0 = X60Qx_43.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_165 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2006 = X60Qx_43.fld_1;
          {
            if  (destX60Qh_2006) {
              NB8 X60QxX60Qh_2007 = arcDec_0_sysvq0asl((&(*destX60Qh_2006).r_00));
              if  (X60QxX60Qh_2007) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2006).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2006);}
              ;}
            ;
            returnLabelX60Qh_2008: ;}}
        returnLabelX60Qh_2005: ;}}
    exc_0_sysvq0asl = X60QexitExc_165;
    return result_59;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = less_0_funtz6gny(x1_57, X60Qx_43.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_59.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_166 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2011 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2011) {
              NB8 X60QxX60Qh_2012 = arcDec_0_sysvq0asl((&(*destX60Qh_2011).r_00));
              if  (X60QxX60Qh_2012) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2011).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2011);}
              ;}
            ;
            returnLabelX60Qh_2013: ;}}
        returnLabelX60Qh_2010: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2016 = X60Qx_43.fld_1;
          {
            if  (destX60Qh_2016) {
              NB8 X60QxX60Qh_2017 = arcDec_0_sysvq0asl((&(*destX60Qh_2016).r_00));
              if  (X60QxX60Qh_2017) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2016).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2016);}
              ;}
            ;
            returnLabelX60Qh_2018: ;}}
        returnLabelX60Qh_2015: ;}}
    exc_0_sysvq0asl = X60QexitExc_166;
    return result_59;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_62 = (&result_59.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2019 = (*X60Qlhs_62);
    {
      if  (destX60Qh_2019) {
        NB8 X60QxX60Qh_2020 = arcDec_0_sysvq0asl((&(*destX60Qh_2019).r_00));
        if  (X60QxX60Qh_2020) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2019).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2019);}
        ;}
      ;
      returnLabelX60Qh_2021: ;}}
  (*X60Qlhs_62) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2022 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2022) = NIM_NIL;
      returnLabelX60Qh_2023: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_167 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2026 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2026) {
            NB8 X60QxX60Qh_2027 = arcDec_0_sysvq0asl((&(*destX60Qh_2026).r_00));
            if  (X60QxX60Qh_2027) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2026).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2026);}
            ;}
          ;
          returnLabelX60Qh_2028: ;}}
      returnLabelX60Qh_2025: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2031 = X60Qx_43.fld_1;
        {
          if  (destX60Qh_2031) {
            NB8 X60QxX60Qh_2032 = arcDec_0_sysvq0asl((&(*destX60Qh_2031).r_00));
            if  (X60QxX60Qh_2032) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2031).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2031);}
            ;}
          ;
          returnLabelX60Qh_2033: ;}}
      returnLabelX60Qh_2030: ;}}
  exc_0_sysvq0asl = X60QexitExc_167;
  return result_59;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_3_opeox9hqg(NF64 x1_58, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_58){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_60;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2036 = (&(*(&result_60)).fld_1);
        {
          (*destX60Qh_2036) = NIM_NIL;
          returnLabelX60Qh_2037: ;}}
      returnLabelX60Qh_2035: ;}}
  result_60.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_44 = beside_1_bes7hmm4v1(x2_58, x1_58);
  if  (X60Qx_44.fld_0) {
    result_60.fld_0 = X60Qx_44.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_168 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2040 = X60Qx_44.fld_1;
          {
            if  (destX60Qh_2040) {
              NB8 X60QxX60Qh_2041 = arcDec_0_sysvq0asl((&(*destX60Qh_2040).r_00));
              if  (X60QxX60Qh_2041) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2040).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2040);}
              ;}
            ;
            returnLabelX60Qh_2042: ;}}
        returnLabelX60Qh_2039: ;}}
    exc_0_sysvq0asl = X60QexitExc_168;
    return result_60;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = less_0_funtz6gny(X60Qx_44.fld_1, x2_58);
  if  (X60QcanRaise_0.fld_0) {
    result_60.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_169 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2045 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2045) {
              NB8 X60QxX60Qh_2046 = arcDec_0_sysvq0asl((&(*destX60Qh_2045).r_00));
              if  (X60QxX60Qh_2046) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2045).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2045);}
              ;}
            ;
            returnLabelX60Qh_2047: ;}}
        returnLabelX60Qh_2044: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2050 = X60Qx_44.fld_1;
          {
            if  (destX60Qh_2050) {
              NB8 X60QxX60Qh_2051 = arcDec_0_sysvq0asl((&(*destX60Qh_2050).r_00));
              if  (X60QxX60Qh_2051) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2050).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2050);}
              ;}
            ;
            returnLabelX60Qh_2052: ;}}
        returnLabelX60Qh_2049: ;}}
    exc_0_sysvq0asl = X60QexitExc_169;
    return result_60;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_63 = (&result_60.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2053 = (*X60Qlhs_63);
    {
      if  (destX60Qh_2053) {
        NB8 X60QxX60Qh_2054 = arcDec_0_sysvq0asl((&(*destX60Qh_2053).r_00));
        if  (X60QxX60Qh_2054) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2053).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2053);}
        ;}
      ;
      returnLabelX60Qh_2055: ;}}
  (*X60Qlhs_63) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2056 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2056) = NIM_NIL;
      returnLabelX60Qh_2057: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_170 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2060 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2060) {
            NB8 X60QxX60Qh_2061 = arcDec_0_sysvq0asl((&(*destX60Qh_2060).r_00));
            if  (X60QxX60Qh_2061) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2060).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2060);}
            ;}
          ;
          returnLabelX60Qh_2062: ;}}
      returnLabelX60Qh_2059: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2065 = X60Qx_44.fld_1;
        {
          if  (destX60Qh_2065) {
            NB8 X60QxX60Qh_2066 = arcDec_0_sysvq0asl((&(*destX60Qh_2065).r_00));
            if  (X60QxX60Qh_2066) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2065).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2065);}
            ;}
          ;
          returnLabelX60Qh_2067: ;}}
      returnLabelX60Qh_2064: ;}}
  exc_0_sysvq0asl = X60QexitExc_170;
  return result_60;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_4_opeox9hqg(NI64 x1_59, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_59){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_61;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2070 = (&(*(&result_61)).fld_1);
        {
          (*destX60Qh_2070) = NIM_NIL;
          returnLabelX60Qh_2071: ;}}
      returnLabelX60Qh_2069: ;}}
  result_61.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_45 = beside_2_bes7hmm4v1(x2_59, x1_59, NIM_TRUE);
  if  (X60Qx_45.fld_0) {
    result_61.fld_0 = X60Qx_45.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_171 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2074 = X60Qx_45.fld_1;
          {
            if  (destX60Qh_2074) {
              NB8 X60QxX60Qh_2075 = arcDec_0_sysvq0asl((&(*destX60Qh_2074).r_00));
              if  (X60QxX60Qh_2075) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2074).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2074);}
              ;}
            ;
            returnLabelX60Qh_2076: ;}}
        returnLabelX60Qh_2073: ;}}
    exc_0_sysvq0asl = X60QexitExc_171;
    return result_61;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = less_0_funtz6gny(X60Qx_45.fld_1, x2_59);
  if  (X60QcanRaise_0.fld_0) {
    result_61.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_172 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2079 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2079) {
              NB8 X60QxX60Qh_2080 = arcDec_0_sysvq0asl((&(*destX60Qh_2079).r_00));
              if  (X60QxX60Qh_2080) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2079).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2079);}
              ;}
            ;
            returnLabelX60Qh_2081: ;}}
        returnLabelX60Qh_2078: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2084 = X60Qx_45.fld_1;
          {
            if  (destX60Qh_2084) {
              NB8 X60QxX60Qh_2085 = arcDec_0_sysvq0asl((&(*destX60Qh_2084).r_00));
              if  (X60QxX60Qh_2085) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2084).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2084);}
              ;}
            ;
            returnLabelX60Qh_2086: ;}}
        returnLabelX60Qh_2083: ;}}
    exc_0_sysvq0asl = X60QexitExc_172;
    return result_61;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_64 = (&result_61.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2087 = (*X60Qlhs_64);
    {
      if  (destX60Qh_2087) {
        NB8 X60QxX60Qh_2088 = arcDec_0_sysvq0asl((&(*destX60Qh_2087).r_00));
        if  (X60QxX60Qh_2088) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2087).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2087);}
        ;}
      ;
      returnLabelX60Qh_2089: ;}}
  (*X60Qlhs_64) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2090 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2090) = NIM_NIL;
      returnLabelX60Qh_2091: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_173 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2094 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2094) {
            NB8 X60QxX60Qh_2095 = arcDec_0_sysvq0asl((&(*destX60Qh_2094).r_00));
            if  (X60QxX60Qh_2095) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2094).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2094);}
            ;}
          ;
          returnLabelX60Qh_2096: ;}}
      returnLabelX60Qh_2093: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2099 = X60Qx_45.fld_1;
        {
          if  (destX60Qh_2099) {
            NB8 X60QxX60Qh_2100 = arcDec_0_sysvq0asl((&(*destX60Qh_2099).r_00));
            if  (X60QxX60Qh_2100) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2099).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2099);}
            ;}
          ;
          returnLabelX60Qh_2101: ;}}
      returnLabelX60Qh_2098: ;}}
  exc_0_sysvq0asl = X60QexitExc_173;
  return result_61;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_60, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_60){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_62;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2104 = (&(*(&result_62)).fld_1);
        {
          (*destX60Qh_2104) = NIM_NIL;
          returnLabelX60Qh_2105: ;}}
      returnLabelX60Qh_2103: ;}}
  result_62.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = lessEqual_0_funtz6gny(x1_60, x2_60);
  if  (X60QcanRaise_0.fld_0) {
    result_62.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_174 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2108 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2108) {
              NB8 X60QxX60Qh_2109 = arcDec_0_sysvq0asl((&(*destX60Qh_2108).r_00));
              if  (X60QxX60Qh_2109) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2108).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2108);}
              ;}
            ;
            returnLabelX60Qh_2110: ;}}
        returnLabelX60Qh_2107: ;}}
    exc_0_sysvq0asl = X60QexitExc_174;
    return result_62;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_65 = (&result_62.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2111 = (*X60Qlhs_65);
    {
      if  (destX60Qh_2111) {
        NB8 X60QxX60Qh_2112 = arcDec_0_sysvq0asl((&(*destX60Qh_2111).r_00));
        if  (X60QxX60Qh_2112) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2111).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2111);}
        ;}
      ;
      returnLabelX60Qh_2113: ;}}
  (*X60Qlhs_65) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2114 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2114) = NIM_NIL;
      returnLabelX60Qh_2115: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_175 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2118 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2118) {
            NB8 X60QxX60Qh_2119 = arcDec_0_sysvq0asl((&(*destX60Qh_2118).r_00));
            if  (X60QxX60Qh_2119) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2118).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2118);}
            ;}
          ;
          returnLabelX60Qh_2120: ;}}
      returnLabelX60Qh_2117: ;}}
  exc_0_sysvq0asl = X60QexitExc_175;
  return result_62;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_61, NF64 x2_61){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_63;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2123 = (&(*(&result_63)).fld_1);
        {
          (*destX60Qh_2123) = NIM_NIL;
          returnLabelX60Qh_2124: ;}}
      returnLabelX60Qh_2122: ;}}
  result_63.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_46 = beside_1_bes7hmm4v1(x1_61, x2_61);
  if  (X60Qx_46.fld_0) {
    result_63.fld_0 = X60Qx_46.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_176 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2127 = X60Qx_46.fld_1;
          {
            if  (destX60Qh_2127) {
              NB8 X60QxX60Qh_2128 = arcDec_0_sysvq0asl((&(*destX60Qh_2127).r_00));
              if  (X60QxX60Qh_2128) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2127).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2127);}
              ;}
            ;
            returnLabelX60Qh_2129: ;}}
        returnLabelX60Qh_2126: ;}}
    exc_0_sysvq0asl = X60QexitExc_176;
    return result_63;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = lessEqual_0_funtz6gny(x1_61, X60Qx_46.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_63.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_177 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2132 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2132) {
              NB8 X60QxX60Qh_2133 = arcDec_0_sysvq0asl((&(*destX60Qh_2132).r_00));
              if  (X60QxX60Qh_2133) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2132).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2132);}
              ;}
            ;
            returnLabelX60Qh_2134: ;}}
        returnLabelX60Qh_2131: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2137 = X60Qx_46.fld_1;
          {
            if  (destX60Qh_2137) {
              NB8 X60QxX60Qh_2138 = arcDec_0_sysvq0asl((&(*destX60Qh_2137).r_00));
              if  (X60QxX60Qh_2138) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2137).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2137);}
              ;}
            ;
            returnLabelX60Qh_2139: ;}}
        returnLabelX60Qh_2136: ;}}
    exc_0_sysvq0asl = X60QexitExc_177;
    return result_63;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_66 = (&result_63.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2140 = (*X60Qlhs_66);
    {
      if  (destX60Qh_2140) {
        NB8 X60QxX60Qh_2141 = arcDec_0_sysvq0asl((&(*destX60Qh_2140).r_00));
        if  (X60QxX60Qh_2141) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2140).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2140);}
        ;}
      ;
      returnLabelX60Qh_2142: ;}}
  (*X60Qlhs_66) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2143 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2143) = NIM_NIL;
      returnLabelX60Qh_2144: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_178 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2147 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2147) {
            NB8 X60QxX60Qh_2148 = arcDec_0_sysvq0asl((&(*destX60Qh_2147).r_00));
            if  (X60QxX60Qh_2148) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2147).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2147);}
            ;}
          ;
          returnLabelX60Qh_2149: ;}}
      returnLabelX60Qh_2146: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2152 = X60Qx_46.fld_1;
        {
          if  (destX60Qh_2152) {
            NB8 X60QxX60Qh_2153 = arcDec_0_sysvq0asl((&(*destX60Qh_2152).r_00));
            if  (X60QxX60Qh_2153) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2152).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2152);}
            ;}
          ;
          returnLabelX60Qh_2154: ;}}
      returnLabelX60Qh_2151: ;}}
  exc_0_sysvq0asl = X60QexitExc_178;
  return result_63;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_62, NI64 x2_62){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_64;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2157 = (&(*(&result_64)).fld_1);
        {
          (*destX60Qh_2157) = NIM_NIL;
          returnLabelX60Qh_2158: ;}}
      returnLabelX60Qh_2156: ;}}
  result_64.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_47 = beside_2_bes7hmm4v1(x1_62, x2_62, NIM_TRUE);
  if  (X60Qx_47.fld_0) {
    result_64.fld_0 = X60Qx_47.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_179 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2161 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_2161) {
              NB8 X60QxX60Qh_2162 = arcDec_0_sysvq0asl((&(*destX60Qh_2161).r_00));
              if  (X60QxX60Qh_2162) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2161).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2161);}
              ;}
            ;
            returnLabelX60Qh_2163: ;}}
        returnLabelX60Qh_2160: ;}}
    exc_0_sysvq0asl = X60QexitExc_179;
    return result_64;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = lessEqual_0_funtz6gny(x1_62, X60Qx_47.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_64.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_180 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2166 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2166) {
              NB8 X60QxX60Qh_2167 = arcDec_0_sysvq0asl((&(*destX60Qh_2166).r_00));
              if  (X60QxX60Qh_2167) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2166).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2166);}
              ;}
            ;
            returnLabelX60Qh_2168: ;}}
        returnLabelX60Qh_2165: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2171 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_2171) {
              NB8 X60QxX60Qh_2172 = arcDec_0_sysvq0asl((&(*destX60Qh_2171).r_00));
              if  (X60QxX60Qh_2172) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2171).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2171);}
              ;}
            ;
            returnLabelX60Qh_2173: ;}}
        returnLabelX60Qh_2170: ;}}
    exc_0_sysvq0asl = X60QexitExc_180;
    return result_64;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_67 = (&result_64.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2174 = (*X60Qlhs_67);
    {
      if  (destX60Qh_2174) {
        NB8 X60QxX60Qh_2175 = arcDec_0_sysvq0asl((&(*destX60Qh_2174).r_00));
        if  (X60QxX60Qh_2175) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2174).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2174);}
        ;}
      ;
      returnLabelX60Qh_2176: ;}}
  (*X60Qlhs_67) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2177 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2177) = NIM_NIL;
      returnLabelX60Qh_2178: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_181 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2181 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2181) {
            NB8 X60QxX60Qh_2182 = arcDec_0_sysvq0asl((&(*destX60Qh_2181).r_00));
            if  (X60QxX60Qh_2182) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2181).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2181);}
            ;}
          ;
          returnLabelX60Qh_2183: ;}}
      returnLabelX60Qh_2180: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2186 = X60Qx_47.fld_1;
        {
          if  (destX60Qh_2186) {
            NB8 X60QxX60Qh_2187 = arcDec_0_sysvq0asl((&(*destX60Qh_2186).r_00));
            if  (X60QxX60Qh_2187) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2186).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2186);}
            ;}
          ;
          returnLabelX60Qh_2188: ;}}
      returnLabelX60Qh_2185: ;}}
  exc_0_sysvq0asl = X60QexitExc_181;
  return result_64;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leQ_3_opeox9hqg(NF64 x1_63, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_63){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_65;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2191 = (&(*(&result_65)).fld_1);
        {
          (*destX60Qh_2191) = NIM_NIL;
          returnLabelX60Qh_2192: ;}}
      returnLabelX60Qh_2190: ;}}
  result_65.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_48 = beside_1_bes7hmm4v1(x2_63, x1_63);
  if  (X60Qx_48.fld_0) {
    result_65.fld_0 = X60Qx_48.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_182 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2195 = X60Qx_48.fld_1;
          {
            if  (destX60Qh_2195) {
              NB8 X60QxX60Qh_2196 = arcDec_0_sysvq0asl((&(*destX60Qh_2195).r_00));
              if  (X60QxX60Qh_2196) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2195).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2195);}
              ;}
            ;
            returnLabelX60Qh_2197: ;}}
        returnLabelX60Qh_2194: ;}}
    exc_0_sysvq0asl = X60QexitExc_182;
    return result_65;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = lessEqual_0_funtz6gny(X60Qx_48.fld_1, x2_63);
  if  (X60QcanRaise_0.fld_0) {
    result_65.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_183 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2200 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2200) {
              NB8 X60QxX60Qh_2201 = arcDec_0_sysvq0asl((&(*destX60Qh_2200).r_00));
              if  (X60QxX60Qh_2201) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2200).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2200);}
              ;}
            ;
            returnLabelX60Qh_2202: ;}}
        returnLabelX60Qh_2199: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2205 = X60Qx_48.fld_1;
          {
            if  (destX60Qh_2205) {
              NB8 X60QxX60Qh_2206 = arcDec_0_sysvq0asl((&(*destX60Qh_2205).r_00));
              if  (X60QxX60Qh_2206) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2205).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2205);}
              ;}
            ;
            returnLabelX60Qh_2207: ;}}
        returnLabelX60Qh_2204: ;}}
    exc_0_sysvq0asl = X60QexitExc_183;
    return result_65;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_68 = (&result_65.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2208 = (*X60Qlhs_68);
    {
      if  (destX60Qh_2208) {
        NB8 X60QxX60Qh_2209 = arcDec_0_sysvq0asl((&(*destX60Qh_2208).r_00));
        if  (X60QxX60Qh_2209) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2208).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2208);}
        ;}
      ;
      returnLabelX60Qh_2210: ;}}
  (*X60Qlhs_68) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2211 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2211) = NIM_NIL;
      returnLabelX60Qh_2212: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_184 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2215 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2215) {
            NB8 X60QxX60Qh_2216 = arcDec_0_sysvq0asl((&(*destX60Qh_2215).r_00));
            if  (X60QxX60Qh_2216) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2215).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2215);}
            ;}
          ;
          returnLabelX60Qh_2217: ;}}
      returnLabelX60Qh_2214: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2220 = X60Qx_48.fld_1;
        {
          if  (destX60Qh_2220) {
            NB8 X60QxX60Qh_2221 = arcDec_0_sysvq0asl((&(*destX60Qh_2220).r_00));
            if  (X60QxX60Qh_2221) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2220).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2220);}
            ;}
          ;
          returnLabelX60Qh_2222: ;}}
      returnLabelX60Qh_2219: ;}}
  exc_0_sysvq0asl = X60QexitExc_184;
  return result_65;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leQ_4_opeox9hqg(NI64 x1_64, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_64){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_66;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2225 = (&(*(&result_66)).fld_1);
        {
          (*destX60Qh_2225) = NIM_NIL;
          returnLabelX60Qh_2226: ;}}
      returnLabelX60Qh_2224: ;}}
  result_66.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_49 = beside_2_bes7hmm4v1(x2_64, x1_64, NIM_TRUE);
  if  (X60Qx_49.fld_0) {
    result_66.fld_0 = X60Qx_49.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_185 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2229 = X60Qx_49.fld_1;
          {
            if  (destX60Qh_2229) {
              NB8 X60QxX60Qh_2230 = arcDec_0_sysvq0asl((&(*destX60Qh_2229).r_00));
              if  (X60QxX60Qh_2230) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2229).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2229);}
              ;}
            ;
            returnLabelX60Qh_2231: ;}}
        returnLabelX60Qh_2228: ;}}
    exc_0_sysvq0asl = X60QexitExc_185;
    return result_66;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = lessEqual_0_funtz6gny(X60Qx_49.fld_1, x2_64);
  if  (X60QcanRaise_0.fld_0) {
    result_66.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_186 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2234 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2234) {
              NB8 X60QxX60Qh_2235 = arcDec_0_sysvq0asl((&(*destX60Qh_2234).r_00));
              if  (X60QxX60Qh_2235) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2234).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2234);}
              ;}
            ;
            returnLabelX60Qh_2236: ;}}
        returnLabelX60Qh_2233: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2239 = X60Qx_49.fld_1;
          {
            if  (destX60Qh_2239) {
              NB8 X60QxX60Qh_2240 = arcDec_0_sysvq0asl((&(*destX60Qh_2239).r_00));
              if  (X60QxX60Qh_2240) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2239).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2239);}
              ;}
            ;
            returnLabelX60Qh_2241: ;}}
        returnLabelX60Qh_2238: ;}}
    exc_0_sysvq0asl = X60QexitExc_186;
    return result_66;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_69 = (&result_66.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2242 = (*X60Qlhs_69);
    {
      if  (destX60Qh_2242) {
        NB8 X60QxX60Qh_2243 = arcDec_0_sysvq0asl((&(*destX60Qh_2242).r_00));
        if  (X60QxX60Qh_2243) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2242).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2242);}
        ;}
      ;
      returnLabelX60Qh_2244: ;}}
  (*X60Qlhs_69) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2245 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2245) = NIM_NIL;
      returnLabelX60Qh_2246: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_187 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2249 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2249) {
            NB8 X60QxX60Qh_2250 = arcDec_0_sysvq0asl((&(*destX60Qh_2249).r_00));
            if  (X60QxX60Qh_2250) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2249).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2249);}
            ;}
          ;
          returnLabelX60Qh_2251: ;}}
      returnLabelX60Qh_2248: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2254 = X60Qx_49.fld_1;
        {
          if  (destX60Qh_2254) {
            NB8 X60QxX60Qh_2255 = arcDec_0_sysvq0asl((&(*destX60Qh_2254).r_00));
            if  (X60QxX60Qh_2255) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2254).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2254);}
            ;}
          ;
          returnLabelX60Qh_2256: ;}}
      returnLabelX60Qh_2253: ;}}
  exc_0_sysvq0asl = X60QexitExc_187;
  return result_66;}
ErrorCode_0_sysvq0asl sameLogic_0_opeox9hqg(string_0_sysvq0asl op_1, DType_0_dtyez3dct1 d1_0, DType_0_dtyez3dct1 d2_0){
  if  ((!((d1_0 == IL64(0)) == (d2_0 == IL64(0))))) {
    {
      string_0_sysvq0asl X60Qdc_1 = name_0_dtyez3dct1(d1_0);
      string_0_sysvq0asl X60Qdc_2 = name_0_dtyez3dct1(d2_0);
      NI64 X60Qx_50 = len_4_sysvq0asl(op_1);
      NI64 X60Qx_51 = len_4_sysvq0asl(X60Qdc_1);
      NI64 X60Qx_52 = len_4_sysvq0asl(X60Qdc_2);
      NI64 X60Qx_53 = len_4_sysvq0asl(op_1);
      string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_50 + X60Qx_51)) + X60Qx_52)) + X60Qx_53)) + IL64(123))));
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 24577ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_3), op_1);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 7311440498846097662ull, .more_0 = (&strlit_0_I3926707804419303285_opeox9hqg)}
      );
      add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 7022273403329460990ull, .more_0 = (&strlit_0_I2354722810803904219_opeox9hqg)}
      );
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 7310589492923363326ull, .more_0 = (&strlit_0_I11162136697668861719_opeox9hqg)}
      );
      add_2_sysvq0asl((&X60Qdc_3), op_1);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 2323080191135588606ull, .more_0 = (&strlit_0_I14194836558132714725_opeox9hqg)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_3);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_188 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_3);
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        exc_0_sysvq0asl = X60QexitExc_188;
        return X60QcanRaise_0;}
      ;
      nimStrDestroy(X60Qdc_3);
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}}
  ;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm not_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_67;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2259 = (&(*(&result_67)).fld_1);
        {
          (*destX60Qh_2259) = NIM_NIL;
          returnLabelX60Qh_2260: ;}}
      returnLabelX60Qh_2258: ;}}
  result_67.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseInvert_0_funtz6gny(x_2);
  if  (X60QcanRaise_0.fld_0) {
    result_67.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_189 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2263 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2263) {
              NB8 X60QxX60Qh_2264 = arcDec_0_sysvq0asl((&(*destX60Qh_2263).r_00));
              if  (X60QxX60Qh_2264) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2263).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2263);}
              ;}
            ;
            returnLabelX60Qh_2265: ;}}
        returnLabelX60Qh_2262: ;}}
    exc_0_sysvq0asl = X60QexitExc_189;
    return result_67;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_70 = (&result_67.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2266 = (*X60Qlhs_70);
    {
      if  (destX60Qh_2266) {
        NB8 X60QxX60Qh_2267 = arcDec_0_sysvq0asl((&(*destX60Qh_2266).r_00));
        if  (X60QxX60Qh_2267) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2266).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2266);}
        ;}
      ;
      returnLabelX60Qh_2268: ;}}
  (*X60Qlhs_70) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2269 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2269) = NIM_NIL;
      returnLabelX60Qh_2270: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_190 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2273 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2273) {
            NB8 X60QxX60Qh_2274 = arcDec_0_sysvq0asl((&(*destX60Qh_2273).r_00));
            if  (X60QxX60Qh_2274) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2273).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2273);}
            ;}
          ;
          returnLabelX60Qh_2275: ;}}
      returnLabelX60Qh_2272: ;}}
  exc_0_sysvq0asl = X60QexitExc_190;
  return result_67;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm and_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_65, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_65){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_68;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2278 = (&(*(&result_68)).fld_1);
        {
          (*destX60Qh_2278) = NIM_NIL;
          returnLabelX60Qh_2279: ;}}
      returnLabelX60Qh_2277: ;}}
  result_68.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_54 = dtype_0_bachjlq201(x1_65);
  DType_0_dtyez3dct1 X60Qx_55 = dtype_0_bachjlq201(x2_65);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1684955395ull, .more_0 = NIM_NIL}
  , X60Qx_54, X60Qx_55);
  if  (X60QcanRaise_0) {
    result_68.fld_0 = X60QcanRaise_0;
    return result_68;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseAnd_0_funtz6gny(x1_65, x2_65);
  if  (X60QcanRaise_1.fld_0) {
    result_68.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_191 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2282 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2282) {
              NB8 X60QxX60Qh_2283 = arcDec_0_sysvq0asl((&(*destX60Qh_2282).r_00));
              if  (X60QxX60Qh_2283) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2282).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2282);}
              ;}
            ;
            returnLabelX60Qh_2284: ;}}
        returnLabelX60Qh_2281: ;}}
    exc_0_sysvq0asl = X60QexitExc_191;
    return result_68;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_71 = (&result_68.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2285 = (*X60Qlhs_71);
    {
      if  (destX60Qh_2285) {
        NB8 X60QxX60Qh_2286 = arcDec_0_sysvq0asl((&(*destX60Qh_2285).r_00));
        if  (X60QxX60Qh_2286) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2285).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2285);}
        ;}
      ;
      returnLabelX60Qh_2287: ;}}
  (*X60Qlhs_71) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2288 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2288) = NIM_NIL;
      returnLabelX60Qh_2289: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_192 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2292 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2292) {
            NB8 X60QxX60Qh_2293 = arcDec_0_sysvq0asl((&(*destX60Qh_2292).r_00));
            if  (X60QxX60Qh_2293) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2292).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2292);}
            ;}
          ;
          returnLabelX60Qh_2294: ;}}
      returnLabelX60Qh_2291: ;}}
  exc_0_sysvq0asl = X60QexitExc_192;
  return result_68;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm and_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_66, NI64 x2_66){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_69;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2297 = (&(*(&result_69)).fld_1);
        {
          (*destX60Qh_2297) = NIM_NIL;
          returnLabelX60Qh_2298: ;}}
      returnLabelX60Qh_2296: ;}}
  result_69.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_56 = dtype_0_bachjlq201(x1_66);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1684955395ull, .more_0 = NIM_NIL}
  , X60Qx_56, IL64(4));
  if  (X60QcanRaise_0) {
    result_69.fld_0 = X60QcanRaise_0;
    return result_69;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_57 = beside_2_bes7hmm4v1(x1_66, x2_66, NIM_FALSE);
  if  (X60Qx_57.fld_0) {
    result_69.fld_0 = X60Qx_57.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_193 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2301 = X60Qx_57.fld_1;
          {
            if  (destX60Qh_2301) {
              NB8 X60QxX60Qh_2302 = arcDec_0_sysvq0asl((&(*destX60Qh_2301).r_00));
              if  (X60QxX60Qh_2302) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2301).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2301);}
              ;}
            ;
            returnLabelX60Qh_2303: ;}}
        returnLabelX60Qh_2300: ;}}
    exc_0_sysvq0asl = X60QexitExc_193;
    return result_69;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseAnd_0_funtz6gny(x1_66, X60Qx_57.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_69.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_194 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2306 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2306) {
              NB8 X60QxX60Qh_2307 = arcDec_0_sysvq0asl((&(*destX60Qh_2306).r_00));
              if  (X60QxX60Qh_2307) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2306).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2306);}
              ;}
            ;
            returnLabelX60Qh_2308: ;}}
        returnLabelX60Qh_2305: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2311 = X60Qx_57.fld_1;
          {
            if  (destX60Qh_2311) {
              NB8 X60QxX60Qh_2312 = arcDec_0_sysvq0asl((&(*destX60Qh_2311).r_00));
              if  (X60QxX60Qh_2312) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2311).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2311);}
              ;}
            ;
            returnLabelX60Qh_2313: ;}}
        returnLabelX60Qh_2310: ;}}
    exc_0_sysvq0asl = X60QexitExc_194;
    return result_69;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_72 = (&result_69.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2314 = (*X60Qlhs_72);
    {
      if  (destX60Qh_2314) {
        NB8 X60QxX60Qh_2315 = arcDec_0_sysvq0asl((&(*destX60Qh_2314).r_00));
        if  (X60QxX60Qh_2315) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2314).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2314);}
        ;}
      ;
      returnLabelX60Qh_2316: ;}}
  (*X60Qlhs_72) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2317 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2317) = NIM_NIL;
      returnLabelX60Qh_2318: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_195 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2321 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2321) {
            NB8 X60QxX60Qh_2322 = arcDec_0_sysvq0asl((&(*destX60Qh_2321).r_00));
            if  (X60QxX60Qh_2322) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2321).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2321);}
            ;}
          ;
          returnLabelX60Qh_2323: ;}}
      returnLabelX60Qh_2320: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2326 = X60Qx_57.fld_1;
        {
          if  (destX60Qh_2326) {
            NB8 X60QxX60Qh_2327 = arcDec_0_sysvq0asl((&(*destX60Qh_2326).r_00));
            if  (X60QxX60Qh_2327) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2326).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2326);}
            ;}
          ;
          returnLabelX60Qh_2328: ;}}
      returnLabelX60Qh_2325: ;}}
  exc_0_sysvq0asl = X60QexitExc_195;
  return result_69;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm and_2_opeox9hqg(NI64 x1_67, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_67){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_70;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2331 = (&(*(&result_70)).fld_1);
        {
          (*destX60Qh_2331) = NIM_NIL;
          returnLabelX60Qh_2332: ;}}
      returnLabelX60Qh_2330: ;}}
  result_70.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_58 = dtype_0_bachjlq201(x2_67);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1684955395ull, .more_0 = NIM_NIL}
  , IL64(4), X60Qx_58);
  if  (X60QcanRaise_0) {
    result_70.fld_0 = X60QcanRaise_0;
    return result_70;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_59 = beside_2_bes7hmm4v1(x2_67, x1_67, NIM_FALSE);
  if  (X60Qx_59.fld_0) {
    result_70.fld_0 = X60Qx_59.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_196 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2335 = X60Qx_59.fld_1;
          {
            if  (destX60Qh_2335) {
              NB8 X60QxX60Qh_2336 = arcDec_0_sysvq0asl((&(*destX60Qh_2335).r_00));
              if  (X60QxX60Qh_2336) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2335).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2335);}
              ;}
            ;
            returnLabelX60Qh_2337: ;}}
        returnLabelX60Qh_2334: ;}}
    exc_0_sysvq0asl = X60QexitExc_196;
    return result_70;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseAnd_0_funtz6gny(X60Qx_59.fld_1, x2_67);
  if  (X60QcanRaise_1.fld_0) {
    result_70.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_197 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2340 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2340) {
              NB8 X60QxX60Qh_2341 = arcDec_0_sysvq0asl((&(*destX60Qh_2340).r_00));
              if  (X60QxX60Qh_2341) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2340).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2340);}
              ;}
            ;
            returnLabelX60Qh_2342: ;}}
        returnLabelX60Qh_2339: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2345 = X60Qx_59.fld_1;
          {
            if  (destX60Qh_2345) {
              NB8 X60QxX60Qh_2346 = arcDec_0_sysvq0asl((&(*destX60Qh_2345).r_00));
              if  (X60QxX60Qh_2346) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2345).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2345);}
              ;}
            ;
            returnLabelX60Qh_2347: ;}}
        returnLabelX60Qh_2344: ;}}
    exc_0_sysvq0asl = X60QexitExc_197;
    return result_70;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_73 = (&result_70.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2348 = (*X60Qlhs_73);
    {
      if  (destX60Qh_2348) {
        NB8 X60QxX60Qh_2349 = arcDec_0_sysvq0asl((&(*destX60Qh_2348).r_00));
        if  (X60QxX60Qh_2349) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2348).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2348);}
        ;}
      ;
      returnLabelX60Qh_2350: ;}}
  (*X60Qlhs_73) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2351 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2351) = NIM_NIL;
      returnLabelX60Qh_2352: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_198 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2355 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2355) {
            NB8 X60QxX60Qh_2356 = arcDec_0_sysvq0asl((&(*destX60Qh_2355).r_00));
            if  (X60QxX60Qh_2356) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2355).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2355);}
            ;}
          ;
          returnLabelX60Qh_2357: ;}}
      returnLabelX60Qh_2354: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2360 = X60Qx_59.fld_1;
        {
          if  (destX60Qh_2360) {
            NB8 X60QxX60Qh_2361 = arcDec_0_sysvq0asl((&(*destX60Qh_2360).r_00));
            if  (X60QxX60Qh_2361) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2360).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2360);}
            ;}
          ;
          returnLabelX60Qh_2362: ;}}
      returnLabelX60Qh_2359: ;}}
  exc_0_sysvq0asl = X60QexitExc_198;
  return result_70;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm and_3_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_68, NB8 x2_68){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_71;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2365 = (&(*(&result_71)).fld_1);
        {
          (*destX60Qh_2365) = NIM_NIL;
          returnLabelX60Qh_2366: ;}}
      returnLabelX60Qh_2364: ;}}
  result_71.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_60 = dtype_0_bachjlq201(x1_68);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1684955395ull, .more_0 = NIM_NIL}
  , X60Qx_60, IL64(0));
  if  (X60QcanRaise_0) {
    result_71.fld_0 = X60QcanRaise_0;
    return result_71;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_61 = beside_3_bes7hmm4v1(x1_68, x2_68);
  if  (X60Qx_61.fld_0) {
    result_71.fld_0 = X60Qx_61.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_199 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2369 = X60Qx_61.fld_1;
          {
            if  (destX60Qh_2369) {
              NB8 X60QxX60Qh_2370 = arcDec_0_sysvq0asl((&(*destX60Qh_2369).r_00));
              if  (X60QxX60Qh_2370) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2369).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2369);}
              ;}
            ;
            returnLabelX60Qh_2371: ;}}
        returnLabelX60Qh_2368: ;}}
    exc_0_sysvq0asl = X60QexitExc_199;
    return result_71;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseAnd_0_funtz6gny(x1_68, X60Qx_61.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_71.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_200 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2374 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2374) {
              NB8 X60QxX60Qh_2375 = arcDec_0_sysvq0asl((&(*destX60Qh_2374).r_00));
              if  (X60QxX60Qh_2375) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2374).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2374);}
              ;}
            ;
            returnLabelX60Qh_2376: ;}}
        returnLabelX60Qh_2373: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2379 = X60Qx_61.fld_1;
          {
            if  (destX60Qh_2379) {
              NB8 X60QxX60Qh_2380 = arcDec_0_sysvq0asl((&(*destX60Qh_2379).r_00));
              if  (X60QxX60Qh_2380) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2379).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2379);}
              ;}
            ;
            returnLabelX60Qh_2381: ;}}
        returnLabelX60Qh_2378: ;}}
    exc_0_sysvq0asl = X60QexitExc_200;
    return result_71;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_74 = (&result_71.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2382 = (*X60Qlhs_74);
    {
      if  (destX60Qh_2382) {
        NB8 X60QxX60Qh_2383 = arcDec_0_sysvq0asl((&(*destX60Qh_2382).r_00));
        if  (X60QxX60Qh_2383) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2382).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2382);}
        ;}
      ;
      returnLabelX60Qh_2384: ;}}
  (*X60Qlhs_74) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2385 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2385) = NIM_NIL;
      returnLabelX60Qh_2386: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_201 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2389 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2389) {
            NB8 X60QxX60Qh_2390 = arcDec_0_sysvq0asl((&(*destX60Qh_2389).r_00));
            if  (X60QxX60Qh_2390) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2389).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2389);}
            ;}
          ;
          returnLabelX60Qh_2391: ;}}
      returnLabelX60Qh_2388: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2394 = X60Qx_61.fld_1;
        {
          if  (destX60Qh_2394) {
            NB8 X60QxX60Qh_2395 = arcDec_0_sysvq0asl((&(*destX60Qh_2394).r_00));
            if  (X60QxX60Qh_2395) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2394).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2394);}
            ;}
          ;
          returnLabelX60Qh_2396: ;}}
      returnLabelX60Qh_2393: ;}}
  exc_0_sysvq0asl = X60QexitExc_201;
  return result_71;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm and_4_opeox9hqg(NB8 x1_69, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_69){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_72;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2399 = (&(*(&result_72)).fld_1);
        {
          (*destX60Qh_2399) = NIM_NIL;
          returnLabelX60Qh_2400: ;}}
      returnLabelX60Qh_2398: ;}}
  result_72.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_62 = dtype_0_bachjlq201(x2_69);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1684955395ull, .more_0 = NIM_NIL}
  , IL64(0), X60Qx_62);
  if  (X60QcanRaise_0) {
    result_72.fld_0 = X60QcanRaise_0;
    return result_72;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_63 = beside_3_bes7hmm4v1(x2_69, x1_69);
  if  (X60Qx_63.fld_0) {
    result_72.fld_0 = X60Qx_63.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_202 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2403 = X60Qx_63.fld_1;
          {
            if  (destX60Qh_2403) {
              NB8 X60QxX60Qh_2404 = arcDec_0_sysvq0asl((&(*destX60Qh_2403).r_00));
              if  (X60QxX60Qh_2404) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2403).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2403);}
              ;}
            ;
            returnLabelX60Qh_2405: ;}}
        returnLabelX60Qh_2402: ;}}
    exc_0_sysvq0asl = X60QexitExc_202;
    return result_72;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseAnd_0_funtz6gny(X60Qx_63.fld_1, x2_69);
  if  (X60QcanRaise_1.fld_0) {
    result_72.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_203 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2408 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2408) {
              NB8 X60QxX60Qh_2409 = arcDec_0_sysvq0asl((&(*destX60Qh_2408).r_00));
              if  (X60QxX60Qh_2409) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2408).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2408);}
              ;}
            ;
            returnLabelX60Qh_2410: ;}}
        returnLabelX60Qh_2407: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2413 = X60Qx_63.fld_1;
          {
            if  (destX60Qh_2413) {
              NB8 X60QxX60Qh_2414 = arcDec_0_sysvq0asl((&(*destX60Qh_2413).r_00));
              if  (X60QxX60Qh_2414) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2413).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2413);}
              ;}
            ;
            returnLabelX60Qh_2415: ;}}
        returnLabelX60Qh_2412: ;}}
    exc_0_sysvq0asl = X60QexitExc_203;
    return result_72;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_75 = (&result_72.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2416 = (*X60Qlhs_75);
    {
      if  (destX60Qh_2416) {
        NB8 X60QxX60Qh_2417 = arcDec_0_sysvq0asl((&(*destX60Qh_2416).r_00));
        if  (X60QxX60Qh_2417) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2416).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2416);}
        ;}
      ;
      returnLabelX60Qh_2418: ;}}
  (*X60Qlhs_75) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2419 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2419) = NIM_NIL;
      returnLabelX60Qh_2420: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_204 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2423 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2423) {
            NB8 X60QxX60Qh_2424 = arcDec_0_sysvq0asl((&(*destX60Qh_2423).r_00));
            if  (X60QxX60Qh_2424) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2423).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2423);}
            ;}
          ;
          returnLabelX60Qh_2425: ;}}
      returnLabelX60Qh_2422: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2428 = X60Qx_63.fld_1;
        {
          if  (destX60Qh_2428) {
            NB8 X60QxX60Qh_2429 = arcDec_0_sysvq0asl((&(*destX60Qh_2428).r_00));
            if  (X60QxX60Qh_2429) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2428).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2428);}
            ;}
          ;
          returnLabelX60Qh_2430: ;}}
      returnLabelX60Qh_2427: ;}}
  exc_0_sysvq0asl = X60QexitExc_204;
  return result_72;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm or_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_70, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_70){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_73;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2433 = (&(*(&result_73)).fld_1);
        {
          (*destX60Qh_2433) = NIM_NIL;
          returnLabelX60Qh_2434: ;}}
      returnLabelX60Qh_2432: ;}}
  result_73.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_64 = dtype_0_bachjlq201(x1_70);
  DType_0_dtyez3dct1 X60Qx_65 = dtype_0_bachjlq201(x2_70);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 7499522ull, .more_0 = NIM_NIL}
  , X60Qx_64, X60Qx_65);
  if  (X60QcanRaise_0) {
    result_73.fld_0 = X60QcanRaise_0;
    return result_73;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseOr_0_funtz6gny(x1_70, x2_70);
  if  (X60QcanRaise_1.fld_0) {
    result_73.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_205 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2437 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2437) {
              NB8 X60QxX60Qh_2438 = arcDec_0_sysvq0asl((&(*destX60Qh_2437).r_00));
              if  (X60QxX60Qh_2438) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2437).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2437);}
              ;}
            ;
            returnLabelX60Qh_2439: ;}}
        returnLabelX60Qh_2436: ;}}
    exc_0_sysvq0asl = X60QexitExc_205;
    return result_73;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_76 = (&result_73.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2440 = (*X60Qlhs_76);
    {
      if  (destX60Qh_2440) {
        NB8 X60QxX60Qh_2441 = arcDec_0_sysvq0asl((&(*destX60Qh_2440).r_00));
        if  (X60QxX60Qh_2441) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2440).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2440);}
        ;}
      ;
      returnLabelX60Qh_2442: ;}}
  (*X60Qlhs_76) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2443 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2443) = NIM_NIL;
      returnLabelX60Qh_2444: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_206 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2447 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2447) {
            NB8 X60QxX60Qh_2448 = arcDec_0_sysvq0asl((&(*destX60Qh_2447).r_00));
            if  (X60QxX60Qh_2448) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2447).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2447);}
            ;}
          ;
          returnLabelX60Qh_2449: ;}}
      returnLabelX60Qh_2446: ;}}
  exc_0_sysvq0asl = X60QexitExc_206;
  return result_73;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm or_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_71, NI64 x2_71){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_74;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2452 = (&(*(&result_74)).fld_1);
        {
          (*destX60Qh_2452) = NIM_NIL;
          returnLabelX60Qh_2453: ;}}
      returnLabelX60Qh_2451: ;}}
  result_74.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_66 = dtype_0_bachjlq201(x1_71);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 7499522ull, .more_0 = NIM_NIL}
  , X60Qx_66, IL64(4));
  if  (X60QcanRaise_0) {
    result_74.fld_0 = X60QcanRaise_0;
    return result_74;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_67 = beside_2_bes7hmm4v1(x1_71, x2_71, NIM_FALSE);
  if  (X60Qx_67.fld_0) {
    result_74.fld_0 = X60Qx_67.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_207 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2456 = X60Qx_67.fld_1;
          {
            if  (destX60Qh_2456) {
              NB8 X60QxX60Qh_2457 = arcDec_0_sysvq0asl((&(*destX60Qh_2456).r_00));
              if  (X60QxX60Qh_2457) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2456).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2456);}
              ;}
            ;
            returnLabelX60Qh_2458: ;}}
        returnLabelX60Qh_2455: ;}}
    exc_0_sysvq0asl = X60QexitExc_207;
    return result_74;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseOr_0_funtz6gny(x1_71, X60Qx_67.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_74.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_208 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2461 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2461) {
              NB8 X60QxX60Qh_2462 = arcDec_0_sysvq0asl((&(*destX60Qh_2461).r_00));
              if  (X60QxX60Qh_2462) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2461).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2461);}
              ;}
            ;
            returnLabelX60Qh_2463: ;}}
        returnLabelX60Qh_2460: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2466 = X60Qx_67.fld_1;
          {
            if  (destX60Qh_2466) {
              NB8 X60QxX60Qh_2467 = arcDec_0_sysvq0asl((&(*destX60Qh_2466).r_00));
              if  (X60QxX60Qh_2467) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2466).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2466);}
              ;}
            ;
            returnLabelX60Qh_2468: ;}}
        returnLabelX60Qh_2465: ;}}
    exc_0_sysvq0asl = X60QexitExc_208;
    return result_74;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_77 = (&result_74.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2469 = (*X60Qlhs_77);
    {
      if  (destX60Qh_2469) {
        NB8 X60QxX60Qh_2470 = arcDec_0_sysvq0asl((&(*destX60Qh_2469).r_00));
        if  (X60QxX60Qh_2470) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2469).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2469);}
        ;}
      ;
      returnLabelX60Qh_2471: ;}}
  (*X60Qlhs_77) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2472 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2472) = NIM_NIL;
      returnLabelX60Qh_2473: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_209 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2476 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2476) {
            NB8 X60QxX60Qh_2477 = arcDec_0_sysvq0asl((&(*destX60Qh_2476).r_00));
            if  (X60QxX60Qh_2477) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2476).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2476);}
            ;}
          ;
          returnLabelX60Qh_2478: ;}}
      returnLabelX60Qh_2475: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2481 = X60Qx_67.fld_1;
        {
          if  (destX60Qh_2481) {
            NB8 X60QxX60Qh_2482 = arcDec_0_sysvq0asl((&(*destX60Qh_2481).r_00));
            if  (X60QxX60Qh_2482) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2481).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2481);}
            ;}
          ;
          returnLabelX60Qh_2483: ;}}
      returnLabelX60Qh_2480: ;}}
  exc_0_sysvq0asl = X60QexitExc_209;
  return result_74;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm or_2_opeox9hqg(NI64 x1_72, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_72){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_75;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2486 = (&(*(&result_75)).fld_1);
        {
          (*destX60Qh_2486) = NIM_NIL;
          returnLabelX60Qh_2487: ;}}
      returnLabelX60Qh_2485: ;}}
  result_75.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_68 = dtype_0_bachjlq201(x2_72);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 7499522ull, .more_0 = NIM_NIL}
  , IL64(4), X60Qx_68);
  if  (X60QcanRaise_0) {
    result_75.fld_0 = X60QcanRaise_0;
    return result_75;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_69 = beside_2_bes7hmm4v1(x2_72, x1_72, NIM_FALSE);
  if  (X60Qx_69.fld_0) {
    result_75.fld_0 = X60Qx_69.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_210 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2490 = X60Qx_69.fld_1;
          {
            if  (destX60Qh_2490) {
              NB8 X60QxX60Qh_2491 = arcDec_0_sysvq0asl((&(*destX60Qh_2490).r_00));
              if  (X60QxX60Qh_2491) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2490).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2490);}
              ;}
            ;
            returnLabelX60Qh_2492: ;}}
        returnLabelX60Qh_2489: ;}}
    exc_0_sysvq0asl = X60QexitExc_210;
    return result_75;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseOr_0_funtz6gny(X60Qx_69.fld_1, x2_72);
  if  (X60QcanRaise_1.fld_0) {
    result_75.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_211 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2495 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2495) {
              NB8 X60QxX60Qh_2496 = arcDec_0_sysvq0asl((&(*destX60Qh_2495).r_00));
              if  (X60QxX60Qh_2496) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2495).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2495);}
              ;}
            ;
            returnLabelX60Qh_2497: ;}}
        returnLabelX60Qh_2494: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2500 = X60Qx_69.fld_1;
          {
            if  (destX60Qh_2500) {
              NB8 X60QxX60Qh_2501 = arcDec_0_sysvq0asl((&(*destX60Qh_2500).r_00));
              if  (X60QxX60Qh_2501) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2500).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2500);}
              ;}
            ;
            returnLabelX60Qh_2502: ;}}
        returnLabelX60Qh_2499: ;}}
    exc_0_sysvq0asl = X60QexitExc_211;
    return result_75;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_78 = (&result_75.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2503 = (*X60Qlhs_78);
    {
      if  (destX60Qh_2503) {
        NB8 X60QxX60Qh_2504 = arcDec_0_sysvq0asl((&(*destX60Qh_2503).r_00));
        if  (X60QxX60Qh_2504) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2503).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2503);}
        ;}
      ;
      returnLabelX60Qh_2505: ;}}
  (*X60Qlhs_78) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2506 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2506) = NIM_NIL;
      returnLabelX60Qh_2507: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_212 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2510 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2510) {
            NB8 X60QxX60Qh_2511 = arcDec_0_sysvq0asl((&(*destX60Qh_2510).r_00));
            if  (X60QxX60Qh_2511) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2510).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2510);}
            ;}
          ;
          returnLabelX60Qh_2512: ;}}
      returnLabelX60Qh_2509: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2515 = X60Qx_69.fld_1;
        {
          if  (destX60Qh_2515) {
            NB8 X60QxX60Qh_2516 = arcDec_0_sysvq0asl((&(*destX60Qh_2515).r_00));
            if  (X60QxX60Qh_2516) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2515).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2515);}
            ;}
          ;
          returnLabelX60Qh_2517: ;}}
      returnLabelX60Qh_2514: ;}}
  exc_0_sysvq0asl = X60QexitExc_212;
  return result_75;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm or_3_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_73, NB8 x2_73){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_76;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2520 = (&(*(&result_76)).fld_1);
        {
          (*destX60Qh_2520) = NIM_NIL;
          returnLabelX60Qh_2521: ;}}
      returnLabelX60Qh_2519: ;}}
  result_76.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_70 = dtype_0_bachjlq201(x1_73);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 7499522ull, .more_0 = NIM_NIL}
  , X60Qx_70, IL64(0));
  if  (X60QcanRaise_0) {
    result_76.fld_0 = X60QcanRaise_0;
    return result_76;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_71 = beside_3_bes7hmm4v1(x1_73, x2_73);
  if  (X60Qx_71.fld_0) {
    result_76.fld_0 = X60Qx_71.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_213 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2524 = X60Qx_71.fld_1;
          {
            if  (destX60Qh_2524) {
              NB8 X60QxX60Qh_2525 = arcDec_0_sysvq0asl((&(*destX60Qh_2524).r_00));
              if  (X60QxX60Qh_2525) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2524).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2524);}
              ;}
            ;
            returnLabelX60Qh_2526: ;}}
        returnLabelX60Qh_2523: ;}}
    exc_0_sysvq0asl = X60QexitExc_213;
    return result_76;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseOr_0_funtz6gny(x1_73, X60Qx_71.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_76.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_214 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2529 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2529) {
              NB8 X60QxX60Qh_2530 = arcDec_0_sysvq0asl((&(*destX60Qh_2529).r_00));
              if  (X60QxX60Qh_2530) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2529).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2529);}
              ;}
            ;
            returnLabelX60Qh_2531: ;}}
        returnLabelX60Qh_2528: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2534 = X60Qx_71.fld_1;
          {
            if  (destX60Qh_2534) {
              NB8 X60QxX60Qh_2535 = arcDec_0_sysvq0asl((&(*destX60Qh_2534).r_00));
              if  (X60QxX60Qh_2535) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2534).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2534);}
              ;}
            ;
            returnLabelX60Qh_2536: ;}}
        returnLabelX60Qh_2533: ;}}
    exc_0_sysvq0asl = X60QexitExc_214;
    return result_76;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_79 = (&result_76.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2537 = (*X60Qlhs_79);
    {
      if  (destX60Qh_2537) {
        NB8 X60QxX60Qh_2538 = arcDec_0_sysvq0asl((&(*destX60Qh_2537).r_00));
        if  (X60QxX60Qh_2538) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2537).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2537);}
        ;}
      ;
      returnLabelX60Qh_2539: ;}}
  (*X60Qlhs_79) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2540 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2540) = NIM_NIL;
      returnLabelX60Qh_2541: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_215 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2544 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2544) {
            NB8 X60QxX60Qh_2545 = arcDec_0_sysvq0asl((&(*destX60Qh_2544).r_00));
            if  (X60QxX60Qh_2545) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2544).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2544);}
            ;}
          ;
          returnLabelX60Qh_2546: ;}}
      returnLabelX60Qh_2543: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2549 = X60Qx_71.fld_1;
        {
          if  (destX60Qh_2549) {
            NB8 X60QxX60Qh_2550 = arcDec_0_sysvq0asl((&(*destX60Qh_2549).r_00));
            if  (X60QxX60Qh_2550) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2549).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2549);}
            ;}
          ;
          returnLabelX60Qh_2551: ;}}
      returnLabelX60Qh_2548: ;}}
  exc_0_sysvq0asl = X60QexitExc_215;
  return result_76;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm or_4_opeox9hqg(NB8 x1_74, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_74){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_77;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2554 = (&(*(&result_77)).fld_1);
        {
          (*destX60Qh_2554) = NIM_NIL;
          returnLabelX60Qh_2555: ;}}
      returnLabelX60Qh_2553: ;}}
  result_77.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_72 = dtype_0_bachjlq201(x2_74);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 7499522ull, .more_0 = NIM_NIL}
  , IL64(0), X60Qx_72);
  if  (X60QcanRaise_0) {
    result_77.fld_0 = X60QcanRaise_0;
    return result_77;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_73 = beside_3_bes7hmm4v1(x2_74, x1_74);
  if  (X60Qx_73.fld_0) {
    result_77.fld_0 = X60Qx_73.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_216 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2558 = X60Qx_73.fld_1;
          {
            if  (destX60Qh_2558) {
              NB8 X60QxX60Qh_2559 = arcDec_0_sysvq0asl((&(*destX60Qh_2558).r_00));
              if  (X60QxX60Qh_2559) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2558).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2558);}
              ;}
            ;
            returnLabelX60Qh_2560: ;}}
        returnLabelX60Qh_2557: ;}}
    exc_0_sysvq0asl = X60QexitExc_216;
    return result_77;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseOr_0_funtz6gny(X60Qx_73.fld_1, x2_74);
  if  (X60QcanRaise_1.fld_0) {
    result_77.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_217 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2563 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2563) {
              NB8 X60QxX60Qh_2564 = arcDec_0_sysvq0asl((&(*destX60Qh_2563).r_00));
              if  (X60QxX60Qh_2564) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2563).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2563);}
              ;}
            ;
            returnLabelX60Qh_2565: ;}}
        returnLabelX60Qh_2562: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2568 = X60Qx_73.fld_1;
          {
            if  (destX60Qh_2568) {
              NB8 X60QxX60Qh_2569 = arcDec_0_sysvq0asl((&(*destX60Qh_2568).r_00));
              if  (X60QxX60Qh_2569) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2568).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2568);}
              ;}
            ;
            returnLabelX60Qh_2570: ;}}
        returnLabelX60Qh_2567: ;}}
    exc_0_sysvq0asl = X60QexitExc_217;
    return result_77;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_80 = (&result_77.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2571 = (*X60Qlhs_80);
    {
      if  (destX60Qh_2571) {
        NB8 X60QxX60Qh_2572 = arcDec_0_sysvq0asl((&(*destX60Qh_2571).r_00));
        if  (X60QxX60Qh_2572) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2571).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2571);}
        ;}
      ;
      returnLabelX60Qh_2573: ;}}
  (*X60Qlhs_80) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2574 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2574) = NIM_NIL;
      returnLabelX60Qh_2575: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_218 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2578 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2578) {
            NB8 X60QxX60Qh_2579 = arcDec_0_sysvq0asl((&(*destX60Qh_2578).r_00));
            if  (X60QxX60Qh_2579) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2578).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2578);}
            ;}
          ;
          returnLabelX60Qh_2580: ;}}
      returnLabelX60Qh_2577: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2583 = X60Qx_73.fld_1;
        {
          if  (destX60Qh_2583) {
            NB8 X60QxX60Qh_2584 = arcDec_0_sysvq0asl((&(*destX60Qh_2583).r_00));
            if  (X60QxX60Qh_2584) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2583).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2583);}
            ;}
          ;
          returnLabelX60Qh_2585: ;}}
      returnLabelX60Qh_2582: ;}}
  exc_0_sysvq0asl = X60QexitExc_218;
  return result_77;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm xor_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_75, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_75){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_78;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2588 = (&(*(&result_78)).fld_1);
        {
          (*destX60Qh_2588) = NIM_NIL;
          returnLabelX60Qh_2589: ;}}
      returnLabelX60Qh_2587: ;}}
  result_78.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_74 = dtype_0_bachjlq201(x1_75);
  DType_0_dtyez3dct1 X60Qx_75 = dtype_0_bachjlq201(x2_75);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1919907843ull, .more_0 = NIM_NIL}
  , X60Qx_74, X60Qx_75);
  if  (X60QcanRaise_0) {
    result_78.fld_0 = X60QcanRaise_0;
    return result_78;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseXor_0_funtz6gny(x1_75, x2_75);
  if  (X60QcanRaise_1.fld_0) {
    result_78.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_219 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2592 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2592) {
              NB8 X60QxX60Qh_2593 = arcDec_0_sysvq0asl((&(*destX60Qh_2592).r_00));
              if  (X60QxX60Qh_2593) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2592).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2592);}
              ;}
            ;
            returnLabelX60Qh_2594: ;}}
        returnLabelX60Qh_2591: ;}}
    exc_0_sysvq0asl = X60QexitExc_219;
    return result_78;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_81 = (&result_78.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2595 = (*X60Qlhs_81);
    {
      if  (destX60Qh_2595) {
        NB8 X60QxX60Qh_2596 = arcDec_0_sysvq0asl((&(*destX60Qh_2595).r_00));
        if  (X60QxX60Qh_2596) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2595).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2595);}
        ;}
      ;
      returnLabelX60Qh_2597: ;}}
  (*X60Qlhs_81) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2598 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2598) = NIM_NIL;
      returnLabelX60Qh_2599: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_220 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2602 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2602) {
            NB8 X60QxX60Qh_2603 = arcDec_0_sysvq0asl((&(*destX60Qh_2602).r_00));
            if  (X60QxX60Qh_2603) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2602).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2602);}
            ;}
          ;
          returnLabelX60Qh_2604: ;}}
      returnLabelX60Qh_2601: ;}}
  exc_0_sysvq0asl = X60QexitExc_220;
  return result_78;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm xor_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_76, NI64 x2_76){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_79;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2607 = (&(*(&result_79)).fld_1);
        {
          (*destX60Qh_2607) = NIM_NIL;
          returnLabelX60Qh_2608: ;}}
      returnLabelX60Qh_2606: ;}}
  result_79.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_76 = dtype_0_bachjlq201(x1_76);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1919907843ull, .more_0 = NIM_NIL}
  , X60Qx_76, IL64(4));
  if  (X60QcanRaise_0) {
    result_79.fld_0 = X60QcanRaise_0;
    return result_79;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_77 = beside_2_bes7hmm4v1(x1_76, x2_76, NIM_FALSE);
  if  (X60Qx_77.fld_0) {
    result_79.fld_0 = X60Qx_77.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_221 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2611 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_2611) {
              NB8 X60QxX60Qh_2612 = arcDec_0_sysvq0asl((&(*destX60Qh_2611).r_00));
              if  (X60QxX60Qh_2612) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2611).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2611);}
              ;}
            ;
            returnLabelX60Qh_2613: ;}}
        returnLabelX60Qh_2610: ;}}
    exc_0_sysvq0asl = X60QexitExc_221;
    return result_79;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseXor_0_funtz6gny(x1_76, X60Qx_77.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_79.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_222 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2616 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2616) {
              NB8 X60QxX60Qh_2617 = arcDec_0_sysvq0asl((&(*destX60Qh_2616).r_00));
              if  (X60QxX60Qh_2617) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2616).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2616);}
              ;}
            ;
            returnLabelX60Qh_2618: ;}}
        returnLabelX60Qh_2615: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2621 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_2621) {
              NB8 X60QxX60Qh_2622 = arcDec_0_sysvq0asl((&(*destX60Qh_2621).r_00));
              if  (X60QxX60Qh_2622) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2621).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2621);}
              ;}
            ;
            returnLabelX60Qh_2623: ;}}
        returnLabelX60Qh_2620: ;}}
    exc_0_sysvq0asl = X60QexitExc_222;
    return result_79;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_82 = (&result_79.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2624 = (*X60Qlhs_82);
    {
      if  (destX60Qh_2624) {
        NB8 X60QxX60Qh_2625 = arcDec_0_sysvq0asl((&(*destX60Qh_2624).r_00));
        if  (X60QxX60Qh_2625) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2624).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2624);}
        ;}
      ;
      returnLabelX60Qh_2626: ;}}
  (*X60Qlhs_82) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2627 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2627) = NIM_NIL;
      returnLabelX60Qh_2628: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_223 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2631 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2631) {
            NB8 X60QxX60Qh_2632 = arcDec_0_sysvq0asl((&(*destX60Qh_2631).r_00));
            if  (X60QxX60Qh_2632) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2631).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2631);}
            ;}
          ;
          returnLabelX60Qh_2633: ;}}
      returnLabelX60Qh_2630: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2636 = X60Qx_77.fld_1;
        {
          if  (destX60Qh_2636) {
            NB8 X60QxX60Qh_2637 = arcDec_0_sysvq0asl((&(*destX60Qh_2636).r_00));
            if  (X60QxX60Qh_2637) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2636).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2636);}
            ;}
          ;
          returnLabelX60Qh_2638: ;}}
      returnLabelX60Qh_2635: ;}}
  exc_0_sysvq0asl = X60QexitExc_223;
  return result_79;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm xor_2_opeox9hqg(NI64 x1_77, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_77){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_80;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2641 = (&(*(&result_80)).fld_1);
        {
          (*destX60Qh_2641) = NIM_NIL;
          returnLabelX60Qh_2642: ;}}
      returnLabelX60Qh_2640: ;}}
  result_80.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_78 = dtype_0_bachjlq201(x2_77);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1919907843ull, .more_0 = NIM_NIL}
  , IL64(4), X60Qx_78);
  if  (X60QcanRaise_0) {
    result_80.fld_0 = X60QcanRaise_0;
    return result_80;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_79 = beside_2_bes7hmm4v1(x2_77, x1_77, NIM_FALSE);
  if  (X60Qx_79.fld_0) {
    result_80.fld_0 = X60Qx_79.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_224 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2645 = X60Qx_79.fld_1;
          {
            if  (destX60Qh_2645) {
              NB8 X60QxX60Qh_2646 = arcDec_0_sysvq0asl((&(*destX60Qh_2645).r_00));
              if  (X60QxX60Qh_2646) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2645).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2645);}
              ;}
            ;
            returnLabelX60Qh_2647: ;}}
        returnLabelX60Qh_2644: ;}}
    exc_0_sysvq0asl = X60QexitExc_224;
    return result_80;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseXor_0_funtz6gny(X60Qx_79.fld_1, x2_77);
  if  (X60QcanRaise_1.fld_0) {
    result_80.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_225 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2650 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2650) {
              NB8 X60QxX60Qh_2651 = arcDec_0_sysvq0asl((&(*destX60Qh_2650).r_00));
              if  (X60QxX60Qh_2651) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2650).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2650);}
              ;}
            ;
            returnLabelX60Qh_2652: ;}}
        returnLabelX60Qh_2649: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2655 = X60Qx_79.fld_1;
          {
            if  (destX60Qh_2655) {
              NB8 X60QxX60Qh_2656 = arcDec_0_sysvq0asl((&(*destX60Qh_2655).r_00));
              if  (X60QxX60Qh_2656) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2655).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2655);}
              ;}
            ;
            returnLabelX60Qh_2657: ;}}
        returnLabelX60Qh_2654: ;}}
    exc_0_sysvq0asl = X60QexitExc_225;
    return result_80;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_83 = (&result_80.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2658 = (*X60Qlhs_83);
    {
      if  (destX60Qh_2658) {
        NB8 X60QxX60Qh_2659 = arcDec_0_sysvq0asl((&(*destX60Qh_2658).r_00));
        if  (X60QxX60Qh_2659) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2658).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2658);}
        ;}
      ;
      returnLabelX60Qh_2660: ;}}
  (*X60Qlhs_83) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2661 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2661) = NIM_NIL;
      returnLabelX60Qh_2662: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_226 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2665 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2665) {
            NB8 X60QxX60Qh_2666 = arcDec_0_sysvq0asl((&(*destX60Qh_2665).r_00));
            if  (X60QxX60Qh_2666) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2665).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2665);}
            ;}
          ;
          returnLabelX60Qh_2667: ;}}
      returnLabelX60Qh_2664: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2670 = X60Qx_79.fld_1;
        {
          if  (destX60Qh_2670) {
            NB8 X60QxX60Qh_2671 = arcDec_0_sysvq0asl((&(*destX60Qh_2670).r_00));
            if  (X60QxX60Qh_2671) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2670).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2670);}
            ;}
          ;
          returnLabelX60Qh_2672: ;}}
      returnLabelX60Qh_2669: ;}}
  exc_0_sysvq0asl = X60QexitExc_226;
  return result_80;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm xor_3_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_78, NB8 x2_78){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_81;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2675 = (&(*(&result_81)).fld_1);
        {
          (*destX60Qh_2675) = NIM_NIL;
          returnLabelX60Qh_2676: ;}}
      returnLabelX60Qh_2674: ;}}
  result_81.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_80 = dtype_0_bachjlq201(x1_78);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1919907843ull, .more_0 = NIM_NIL}
  , X60Qx_80, IL64(0));
  if  (X60QcanRaise_0) {
    result_81.fld_0 = X60QcanRaise_0;
    return result_81;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_81 = beside_3_bes7hmm4v1(x1_78, x2_78);
  if  (X60Qx_81.fld_0) {
    result_81.fld_0 = X60Qx_81.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_227 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2679 = X60Qx_81.fld_1;
          {
            if  (destX60Qh_2679) {
              NB8 X60QxX60Qh_2680 = arcDec_0_sysvq0asl((&(*destX60Qh_2679).r_00));
              if  (X60QxX60Qh_2680) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2679).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2679);}
              ;}
            ;
            returnLabelX60Qh_2681: ;}}
        returnLabelX60Qh_2678: ;}}
    exc_0_sysvq0asl = X60QexitExc_227;
    return result_81;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseXor_0_funtz6gny(x1_78, X60Qx_81.fld_1);
  if  (X60QcanRaise_1.fld_0) {
    result_81.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_228 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2684 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2684) {
              NB8 X60QxX60Qh_2685 = arcDec_0_sysvq0asl((&(*destX60Qh_2684).r_00));
              if  (X60QxX60Qh_2685) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2684).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2684);}
              ;}
            ;
            returnLabelX60Qh_2686: ;}}
        returnLabelX60Qh_2683: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2689 = X60Qx_81.fld_1;
          {
            if  (destX60Qh_2689) {
              NB8 X60QxX60Qh_2690 = arcDec_0_sysvq0asl((&(*destX60Qh_2689).r_00));
              if  (X60QxX60Qh_2690) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2689).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2689);}
              ;}
            ;
            returnLabelX60Qh_2691: ;}}
        returnLabelX60Qh_2688: ;}}
    exc_0_sysvq0asl = X60QexitExc_228;
    return result_81;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_84 = (&result_81.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2692 = (*X60Qlhs_84);
    {
      if  (destX60Qh_2692) {
        NB8 X60QxX60Qh_2693 = arcDec_0_sysvq0asl((&(*destX60Qh_2692).r_00));
        if  (X60QxX60Qh_2693) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2692).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2692);}
        ;}
      ;
      returnLabelX60Qh_2694: ;}}
  (*X60Qlhs_84) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2695 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2695) = NIM_NIL;
      returnLabelX60Qh_2696: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_229 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2699 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2699) {
            NB8 X60QxX60Qh_2700 = arcDec_0_sysvq0asl((&(*destX60Qh_2699).r_00));
            if  (X60QxX60Qh_2700) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2699).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2699);}
            ;}
          ;
          returnLabelX60Qh_2701: ;}}
      returnLabelX60Qh_2698: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2704 = X60Qx_81.fld_1;
        {
          if  (destX60Qh_2704) {
            NB8 X60QxX60Qh_2705 = arcDec_0_sysvq0asl((&(*destX60Qh_2704).r_00));
            if  (X60QxX60Qh_2705) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2704).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2704);}
            ;}
          ;
          returnLabelX60Qh_2706: ;}}
      returnLabelX60Qh_2703: ;}}
  exc_0_sysvq0asl = X60QexitExc_229;
  return result_81;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm xor_4_opeox9hqg(NB8 x1_79, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_79){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_82;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2709 = (&(*(&result_82)).fld_1);
        {
          (*destX60Qh_2709) = NIM_NIL;
          returnLabelX60Qh_2710: ;}}
      returnLabelX60Qh_2708: ;}}
  result_82.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_82 = dtype_0_bachjlq201(x2_79);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameLogic_0_opeox9hqg((string_0_sysvq0asl){
    .bytes_0 = 1919907843ull, .more_0 = NIM_NIL}
  , IL64(0), X60Qx_82);
  if  (X60QcanRaise_0) {
    result_82.fld_0 = X60QcanRaise_0;
    return result_82;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_83 = beside_3_bes7hmm4v1(x2_79, x1_79);
  if  (X60Qx_83.fld_0) {
    result_82.fld_0 = X60Qx_83.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_230 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2713 = X60Qx_83.fld_1;
          {
            if  (destX60Qh_2713) {
              NB8 X60QxX60Qh_2714 = arcDec_0_sysvq0asl((&(*destX60Qh_2713).r_00));
              if  (X60QxX60Qh_2714) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2713).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2713);}
              ;}
            ;
            returnLabelX60Qh_2715: ;}}
        returnLabelX60Qh_2712: ;}}
    exc_0_sysvq0asl = X60QexitExc_230;
    return result_82;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = bitwiseXor_0_funtz6gny(X60Qx_83.fld_1, x2_79);
  if  (X60QcanRaise_1.fld_0) {
    result_82.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_231 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2718 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_2718) {
              NB8 X60QxX60Qh_2719 = arcDec_0_sysvq0asl((&(*destX60Qh_2718).r_00));
              if  (X60QxX60Qh_2719) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2718).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2718);}
              ;}
            ;
            returnLabelX60Qh_2720: ;}}
        returnLabelX60Qh_2717: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2723 = X60Qx_83.fld_1;
          {
            if  (destX60Qh_2723) {
              NB8 X60QxX60Qh_2724 = arcDec_0_sysvq0asl((&(*destX60Qh_2723).r_00));
              if  (X60QxX60Qh_2724) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2723).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2723);}
              ;}
            ;
            returnLabelX60Qh_2725: ;}}
        returnLabelX60Qh_2722: ;}}
    exc_0_sysvq0asl = X60QexitExc_231;
    return result_82;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_85 = (&result_82.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2726 = (*X60Qlhs_85);
    {
      if  (destX60Qh_2726) {
        NB8 X60QxX60Qh_2727 = arcDec_0_sysvq0asl((&(*destX60Qh_2726).r_00));
        if  (X60QxX60Qh_2727) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2726).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2726);}
        ;}
      ;
      returnLabelX60Qh_2728: ;}}
  (*X60Qlhs_85) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2729 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_2729) = NIM_NIL;
      returnLabelX60Qh_2730: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_232 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2733 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_2733) {
            NB8 X60QxX60Qh_2734 = arcDec_0_sysvq0asl((&(*destX60Qh_2733).r_00));
            if  (X60QxX60Qh_2734) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2733).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2733);}
            ;}
          ;
          returnLabelX60Qh_2735: ;}}
      returnLabelX60Qh_2732: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2738 = X60Qx_83.fld_1;
        {
          if  (destX60Qh_2738) {
            NB8 X60QxX60Qh_2739 = arcDec_0_sysvq0asl((&(*destX60Qh_2738).r_00));
            if  (X60QxX60Qh_2739) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2738).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2738);}
            ;}
          ;
          returnLabelX60Qh_2740: ;}}
      returnLabelX60Qh_2737: ;}}
  exc_0_sysvq0asl = X60QexitExc_232;
  return result_82;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm shl_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_80, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_80){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_83;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2743 = (&(*(&result_83)).fld_1);
        {
          (*destX60Qh_2743) = NIM_NIL;
          returnLabelX60Qh_2744: ;}}
      returnLabelX60Qh_2742: ;}}
  result_83.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseLeftShift_0_funtz6gny(x1_80, x2_80);
  if  (X60QcanRaise_0.fld_0) {
    result_83.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_233 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2747 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2747) {
              NB8 X60QxX60Qh_2748 = arcDec_0_sysvq0asl((&(*destX60Qh_2747).r_00));
              if  (X60QxX60Qh_2748) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2747).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2747);}
              ;}
            ;
            returnLabelX60Qh_2749: ;}}
        returnLabelX60Qh_2746: ;}}
    exc_0_sysvq0asl = X60QexitExc_233;
    return result_83;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_86 = (&result_83.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2750 = (*X60Qlhs_86);
    {
      if  (destX60Qh_2750) {
        NB8 X60QxX60Qh_2751 = arcDec_0_sysvq0asl((&(*destX60Qh_2750).r_00));
        if  (X60QxX60Qh_2751) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2750).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2750);}
        ;}
      ;
      returnLabelX60Qh_2752: ;}}
  (*X60Qlhs_86) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2753 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2753) = NIM_NIL;
      returnLabelX60Qh_2754: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_234 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2757 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2757) {
            NB8 X60QxX60Qh_2758 = arcDec_0_sysvq0asl((&(*destX60Qh_2757).r_00));
            if  (X60QxX60Qh_2758) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2757).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2757);}
            ;}
          ;
          returnLabelX60Qh_2759: ;}}
      returnLabelX60Qh_2756: ;}}
  exc_0_sysvq0asl = X60QexitExc_234;
  return result_83;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm shl_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_81, NI64 x2_81){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_84;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2762 = (&(*(&result_84)).fld_1);
        {
          (*destX60Qh_2762) = NIM_NIL;
          returnLabelX60Qh_2763: ;}}
      returnLabelX60Qh_2761: ;}}
  result_84.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_84 = beside_2_bes7hmm4v1(x1_81, x2_81, NIM_FALSE);
  if  (X60Qx_84.fld_0) {
    result_84.fld_0 = X60Qx_84.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_235 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2766 = X60Qx_84.fld_1;
          {
            if  (destX60Qh_2766) {
              NB8 X60QxX60Qh_2767 = arcDec_0_sysvq0asl((&(*destX60Qh_2766).r_00));
              if  (X60QxX60Qh_2767) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2766).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2766);}
              ;}
            ;
            returnLabelX60Qh_2768: ;}}
        returnLabelX60Qh_2765: ;}}
    exc_0_sysvq0asl = X60QexitExc_235;
    return result_84;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseLeftShift_0_funtz6gny(x1_81, X60Qx_84.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_84.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_236 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2771 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2771) {
              NB8 X60QxX60Qh_2772 = arcDec_0_sysvq0asl((&(*destX60Qh_2771).r_00));
              if  (X60QxX60Qh_2772) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2771).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2771);}
              ;}
            ;
            returnLabelX60Qh_2773: ;}}
        returnLabelX60Qh_2770: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2776 = X60Qx_84.fld_1;
          {
            if  (destX60Qh_2776) {
              NB8 X60QxX60Qh_2777 = arcDec_0_sysvq0asl((&(*destX60Qh_2776).r_00));
              if  (X60QxX60Qh_2777) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2776).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2776);}
              ;}
            ;
            returnLabelX60Qh_2778: ;}}
        returnLabelX60Qh_2775: ;}}
    exc_0_sysvq0asl = X60QexitExc_236;
    return result_84;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_87 = (&result_84.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2779 = (*X60Qlhs_87);
    {
      if  (destX60Qh_2779) {
        NB8 X60QxX60Qh_2780 = arcDec_0_sysvq0asl((&(*destX60Qh_2779).r_00));
        if  (X60QxX60Qh_2780) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2779).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2779);}
        ;}
      ;
      returnLabelX60Qh_2781: ;}}
  (*X60Qlhs_87) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2782 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2782) = NIM_NIL;
      returnLabelX60Qh_2783: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_237 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2786 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2786) {
            NB8 X60QxX60Qh_2787 = arcDec_0_sysvq0asl((&(*destX60Qh_2786).r_00));
            if  (X60QxX60Qh_2787) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2786).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2786);}
            ;}
          ;
          returnLabelX60Qh_2788: ;}}
      returnLabelX60Qh_2785: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2791 = X60Qx_84.fld_1;
        {
          if  (destX60Qh_2791) {
            NB8 X60QxX60Qh_2792 = arcDec_0_sysvq0asl((&(*destX60Qh_2791).r_00));
            if  (X60QxX60Qh_2792) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2791).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2791);}
            ;}
          ;
          returnLabelX60Qh_2793: ;}}
      returnLabelX60Qh_2790: ;}}
  exc_0_sysvq0asl = X60QexitExc_237;
  return result_84;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm shl_2_opeox9hqg(NI64 x1_82, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_82){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_85;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2796 = (&(*(&result_85)).fld_1);
        {
          (*destX60Qh_2796) = NIM_NIL;
          returnLabelX60Qh_2797: ;}}
      returnLabelX60Qh_2795: ;}}
  result_85.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_85 = beside_2_bes7hmm4v1(x2_82, x1_82, NIM_FALSE);
  if  (X60Qx_85.fld_0) {
    result_85.fld_0 = X60Qx_85.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_238 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2800 = X60Qx_85.fld_1;
          {
            if  (destX60Qh_2800) {
              NB8 X60QxX60Qh_2801 = arcDec_0_sysvq0asl((&(*destX60Qh_2800).r_00));
              if  (X60QxX60Qh_2801) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2800).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2800);}
              ;}
            ;
            returnLabelX60Qh_2802: ;}}
        returnLabelX60Qh_2799: ;}}
    exc_0_sysvq0asl = X60QexitExc_238;
    return result_85;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseLeftShift_0_funtz6gny(X60Qx_85.fld_1, x2_82);
  if  (X60QcanRaise_0.fld_0) {
    result_85.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_239 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2805 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2805) {
              NB8 X60QxX60Qh_2806 = arcDec_0_sysvq0asl((&(*destX60Qh_2805).r_00));
              if  (X60QxX60Qh_2806) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2805).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2805);}
              ;}
            ;
            returnLabelX60Qh_2807: ;}}
        returnLabelX60Qh_2804: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2810 = X60Qx_85.fld_1;
          {
            if  (destX60Qh_2810) {
              NB8 X60QxX60Qh_2811 = arcDec_0_sysvq0asl((&(*destX60Qh_2810).r_00));
              if  (X60QxX60Qh_2811) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2810).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2810);}
              ;}
            ;
            returnLabelX60Qh_2812: ;}}
        returnLabelX60Qh_2809: ;}}
    exc_0_sysvq0asl = X60QexitExc_239;
    return result_85;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_88 = (&result_85.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2813 = (*X60Qlhs_88);
    {
      if  (destX60Qh_2813) {
        NB8 X60QxX60Qh_2814 = arcDec_0_sysvq0asl((&(*destX60Qh_2813).r_00));
        if  (X60QxX60Qh_2814) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2813).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2813);}
        ;}
      ;
      returnLabelX60Qh_2815: ;}}
  (*X60Qlhs_88) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2816 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2816) = NIM_NIL;
      returnLabelX60Qh_2817: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_240 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2820 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2820) {
            NB8 X60QxX60Qh_2821 = arcDec_0_sysvq0asl((&(*destX60Qh_2820).r_00));
            if  (X60QxX60Qh_2821) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2820).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2820);}
            ;}
          ;
          returnLabelX60Qh_2822: ;}}
      returnLabelX60Qh_2819: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2825 = X60Qx_85.fld_1;
        {
          if  (destX60Qh_2825) {
            NB8 X60QxX60Qh_2826 = arcDec_0_sysvq0asl((&(*destX60Qh_2825).r_00));
            if  (X60QxX60Qh_2826) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2825).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2825);}
            ;}
          ;
          returnLabelX60Qh_2827: ;}}
      returnLabelX60Qh_2824: ;}}
  exc_0_sysvq0asl = X60QexitExc_240;
  return result_85;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm shr_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_84, NI64 x2_84){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_87;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2849 = (&(*(&result_87)).fld_1);
        {
          (*destX60Qh_2849) = NIM_NIL;
          returnLabelX60Qh_2850: ;}}
      returnLabelX60Qh_2848: ;}}
  result_87.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_86 = beside_2_bes7hmm4v1(x1_84, x2_84, NIM_FALSE);
  if  (X60Qx_86.fld_0) {
    result_87.fld_0 = X60Qx_86.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_243 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2853 = X60Qx_86.fld_1;
          {
            if  (destX60Qh_2853) {
              NB8 X60QxX60Qh_2854 = arcDec_0_sysvq0asl((&(*destX60Qh_2853).r_00));
              if  (X60QxX60Qh_2854) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2853).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2853);}
              ;}
            ;
            returnLabelX60Qh_2855: ;}}
        returnLabelX60Qh_2852: ;}}
    exc_0_sysvq0asl = X60QexitExc_243;
    return result_87;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseRightShift_0_funtz6gny(x1_84, X60Qx_86.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_87.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_244 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2858 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2858) {
              NB8 X60QxX60Qh_2859 = arcDec_0_sysvq0asl((&(*destX60Qh_2858).r_00));
              if  (X60QxX60Qh_2859) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2858).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2858);}
              ;}
            ;
            returnLabelX60Qh_2860: ;}}
        returnLabelX60Qh_2857: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2863 = X60Qx_86.fld_1;
          {
            if  (destX60Qh_2863) {
              NB8 X60QxX60Qh_2864 = arcDec_0_sysvq0asl((&(*destX60Qh_2863).r_00));
              if  (X60QxX60Qh_2864) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2863).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2863);}
              ;}
            ;
            returnLabelX60Qh_2865: ;}}
        returnLabelX60Qh_2862: ;}}
    exc_0_sysvq0asl = X60QexitExc_244;
    return result_87;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_90 = (&result_87.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2866 = (*X60Qlhs_90);
    {
      if  (destX60Qh_2866) {
        NB8 X60QxX60Qh_2867 = arcDec_0_sysvq0asl((&(*destX60Qh_2866).r_00));
        if  (X60QxX60Qh_2867) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2866).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2866);}
        ;}
      ;
      returnLabelX60Qh_2868: ;}}
  (*X60Qlhs_90) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2869 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2869) = NIM_NIL;
      returnLabelX60Qh_2870: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_245 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2873 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2873) {
            NB8 X60QxX60Qh_2874 = arcDec_0_sysvq0asl((&(*destX60Qh_2873).r_00));
            if  (X60QxX60Qh_2874) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2873).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2873);}
            ;}
          ;
          returnLabelX60Qh_2875: ;}}
      returnLabelX60Qh_2872: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2878 = X60Qx_86.fld_1;
        {
          if  (destX60Qh_2878) {
            NB8 X60QxX60Qh_2879 = arcDec_0_sysvq0asl((&(*destX60Qh_2878).r_00));
            if  (X60QxX60Qh_2879) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2878).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2878);}
            ;}
          ;
          returnLabelX60Qh_2880: ;}}
      returnLabelX60Qh_2877: ;}}
  exc_0_sysvq0asl = X60QexitExc_245;
  return result_87;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm shr_2_opeox9hqg(NI64 x1_85, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_85){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_88;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2883 = (&(*(&result_88)).fld_1);
        {
          (*destX60Qh_2883) = NIM_NIL;
          returnLabelX60Qh_2884: ;}}
      returnLabelX60Qh_2882: ;}}
  result_88.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_87 = beside_2_bes7hmm4v1(x2_85, x1_85, NIM_FALSE);
  if  (X60Qx_87.fld_0) {
    result_88.fld_0 = X60Qx_87.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_246 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2887 = X60Qx_87.fld_1;
          {
            if  (destX60Qh_2887) {
              NB8 X60QxX60Qh_2888 = arcDec_0_sysvq0asl((&(*destX60Qh_2887).r_00));
              if  (X60QxX60Qh_2888) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2887).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2887);}
              ;}
            ;
            returnLabelX60Qh_2889: ;}}
        returnLabelX60Qh_2886: ;}}
    exc_0_sysvq0asl = X60QexitExc_246;
    return result_88;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseRightShift_0_funtz6gny(X60Qx_87.fld_1, x2_85);
  if  (X60QcanRaise_0.fld_0) {
    result_88.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_247 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2892 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2892) {
              NB8 X60QxX60Qh_2893 = arcDec_0_sysvq0asl((&(*destX60Qh_2892).r_00));
              if  (X60QxX60Qh_2893) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2892).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2892);}
              ;}
            ;
            returnLabelX60Qh_2894: ;}}
        returnLabelX60Qh_2891: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2897 = X60Qx_87.fld_1;
          {
            if  (destX60Qh_2897) {
              NB8 X60QxX60Qh_2898 = arcDec_0_sysvq0asl((&(*destX60Qh_2897).r_00));
              if  (X60QxX60Qh_2898) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2897).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2897);}
              ;}
            ;
            returnLabelX60Qh_2899: ;}}
        returnLabelX60Qh_2896: ;}}
    exc_0_sysvq0asl = X60QexitExc_247;
    return result_88;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_91 = (&result_88.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2900 = (*X60Qlhs_91);
    {
      if  (destX60Qh_2900) {
        NB8 X60QxX60Qh_2901 = arcDec_0_sysvq0asl((&(*destX60Qh_2900).r_00));
        if  (X60QxX60Qh_2901) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2900).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2900);}
        ;}
      ;
      returnLabelX60Qh_2902: ;}}
  (*X60Qlhs_91) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2903 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2903) = NIM_NIL;
      returnLabelX60Qh_2904: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_248 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2907 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2907) {
            NB8 X60QxX60Qh_2908 = arcDec_0_sysvq0asl((&(*destX60Qh_2907).r_00));
            if  (X60QxX60Qh_2908) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2907).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2907);}
            ;}
          ;
          returnLabelX60Qh_2909: ;}}
      returnLabelX60Qh_2906: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2912 = X60Qx_87.fld_1;
        {
          if  (destX60Qh_2912) {
            NB8 X60QxX60Qh_2913 = arcDec_0_sysvq0asl((&(*destX60Qh_2912).r_00));
            if  (X60QxX60Qh_2913) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2912).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2912);}
            ;}
          ;
          returnLabelX60Qh_2914: ;}}
      returnLabelX60Qh_2911: ;}}
  exc_0_sysvq0asl = X60QexitExc_248;
  return result_88;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_89;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2917 = (&(*(&result_89)).fld_1);
        {
          (*destX60Qh_2917) = NIM_NIL;
          returnLabelX60Qh_2918: ;}}
      returnLabelX60Qh_2916: ;}}
  result_89.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = matmul_0_funtz6gny(x1_86, x2_86);
  if  (X60QcanRaise_0.fld_0) {
    result_89.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_249 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2921 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2921) {
              NB8 X60QxX60Qh_2922 = arcDec_0_sysvq0asl((&(*destX60Qh_2921).r_00));
              if  (X60QxX60Qh_2922) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2921).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2921);}
              ;}
            ;
            returnLabelX60Qh_2923: ;}}
        returnLabelX60Qh_2920: ;}}
    exc_0_sysvq0asl = X60QexitExc_249;
    return result_89;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_92 = (&result_89.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2924 = (*X60Qlhs_92);
    {
      if  (destX60Qh_2924) {
        NB8 X60QxX60Qh_2925 = arcDec_0_sysvq0asl((&(*destX60Qh_2924).r_00));
        if  (X60QxX60Qh_2925) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2924).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2924);}
        ;}
      ;
      returnLabelX60Qh_2926: ;}}
  (*X60Qlhs_92) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2927 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2927) = NIM_NIL;
      returnLabelX60Qh_2928: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_250 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2931 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2931) {
            NB8 X60QxX60Qh_2932 = arcDec_0_sysvq0asl((&(*destX60Qh_2931).r_00));
            if  (X60QxX60Qh_2932) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2931).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2931);}
            ;}
          ;
          returnLabelX60Qh_2933: ;}}
      returnLabelX60Qh_2930: ;}}
  exc_0_sysvq0asl = X60QexitExc_250;
  return result_89;}
NB8 sameKind_0_opeox9hqg(DType_0_dtyez3dct1 got_0, DType_0_dtyez3dct1 wanted_0){
  NB8 result_90;
  DKind_0_dtyez3dct1 X60Qx_88 = kind_0_dtyez3dct1(got_0);
  switch (X60Qx_88){
    case IL64(0):
    {
      {
        result_90 = NIM_TRUE;}}
    break;
    case IL64(1):
    {
      {
        NB8 X60Qx_89;
        DKind_0_dtyez3dct1 X60Qx_90 = kind_0_dtyez3dct1(wanted_0);
        if  (X60Qx_90 == IL64(1)) {
          {
            X60Qx_89 = NIM_TRUE;}}
        else {
          {
            DKind_0_dtyez3dct1 X60Qx_91 = kind_0_dtyez3dct1(wanted_0);
            X60Qx_89 = (X60Qx_91 == IL64(3));}}
        ;
        result_90 = X60Qx_89;}}
    break;
    case IL64(2):
    {
      {
        NB8 X60Qx_92;
        {
          DKind_0_dtyez3dct1 X60Qx_95 = kind_0_dtyez3dct1(wanted_0);
          if  (X60Qx_95 == IL64(1)) {
            {
              goto X60QL_93;}}
          ;
          {
            DKind_0_dtyez3dct1 X60Qx_96 = kind_0_dtyez3dct1(wanted_0);
            if  (X60Qx_96 == IL64(2)) {
              {
                goto X60QL_93;}}
            ;}
          DKind_0_dtyez3dct1 X60Qx_97 = kind_0_dtyez3dct1(wanted_0);
          X60Qx_92 = (X60Qx_97 == IL64(3));}
        goto X60QL_94;
        X60QL_93: ;
        X60Qx_92 = NIM_TRUE;
        X60QL_94: ;
        result_90 = X60Qx_92;}}
    break;
    case IL64(3):
    {
      {
        DKind_0_dtyez3dct1 X60Qx_98 = kind_0_dtyez3dct1(wanted_0);
        result_90 = (X60Qx_98 == IL64(3));}}
    break;
    case IL64(4):
    {
      {
        result_90 = NIM_FALSE;}}
    break;}
  DKind_0_dtyez3dct1 X60Qx_99 = kind_0_dtyez3dct1(wanted_0);
  if  (X60Qx_99 == IL64(4)) {
    {
      result_90 = NIM_TRUE;}}
  ;
  return result_90;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm checked_0_opeox9hqg(string_0_sysvq0asl what_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_87, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* answer_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_91;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&result_91));
  result_91.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_100 = shape_0_bachjlq201(answer_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_101 = shape_0_bachjlq201(x1_87);
  NB8 X60Qx_102 = sameShape_0_val65rcmq1(X60Qx_100, X60Qx_101);
  if  ((!X60Qx_102)) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_103 = shape_0_bachjlq201(answer_0);
      string_0_sysvq0asl X60Qdc_4 = shapeText_0_val65rcmq1(X60Qx_103);
      seq_0_Iotb7mc_alg6wab0a X60Qx_104 = shape_0_bachjlq201(x1_87);
      string_0_sysvq0asl X60Qdc_5 = shapeText_0_val65rcmq1(X60Qx_104);
      NI64 X60Qx_105 = len_4_sysvq0asl(what_0);
      NI64 X60Qx_106 = len_4_sysvq0asl(X60Qdc_4);
      NI64 X60Qx_107 = len_4_sysvq0asl(X60Qdc_5);
      string_0_sysvq0asl X60Qdc_6 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_105 + X60Qx_106)) + X60Qx_107)) + IL64(93))));
      add_2_sysvq0asl((&X60Qdc_6), what_0);
      add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
        .bytes_0 = 7020109203757408510ull, .more_0 = (&strlit_0_I2624352920135744600_opeox9hqg)}
      );
      add_2_sysvq0asl((&X60Qdc_6), X60Qdc_4);
      add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
        .bytes_0 = 7521971700034972926ull, .more_0 = (&strlit_0_I16093726713939120939_opeox9hqg)}
      );
      add_2_sysvq0asl((&X60Qdc_6), X60Qdc_5);
      add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
        .bytes_0 = 7307218077914964222ull, .more_0 = (&strlit_0_I12075008716041098778_opeox9hqg)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_6);
      if  (X60QcanRaise_0) {
        result_91.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_251 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_6);
        nimStrDestroy(X60Qdc_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_104);
        nimStrDestroy(X60Qdc_4);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_101);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_100);
        exc_0_sysvq0asl = X60QexitExc_251;
        return result_91;}
      ;
      nimStrDestroy(X60Qdc_6);
      nimStrDestroy(X60Qdc_5);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_104);
      nimStrDestroy(X60Qdc_4);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);}}
  ;
  DType_0_dtyez3dct1 X60Qx_108 = dtype_0_bachjlq201(answer_0);
  DType_0_dtyez3dct1 X60Qx_109 = dtype_0_bachjlq201(x1_87);
  NB8 X60Qx_110 = sameKind_0_opeox9hqg(X60Qx_108, X60Qx_109);
  if  ((!X60Qx_110)) {
    {
      DType_0_dtyez3dct1 X60Qx_111 = dtype_0_bachjlq201(answer_0);
      string_0_sysvq0asl X60Qdc_7 = name_0_dtyez3dct1(X60Qx_111);
      DType_0_dtyez3dct1 X60Qx_112 = dtype_0_bachjlq201(x1_87);
      string_0_sysvq0asl X60Qdc_8 = name_0_dtyez3dct1(X60Qx_112);
      NI64 X60Qx_113 = len_4_sysvq0asl(what_0);
      NI64 X60Qx_114 = len_4_sysvq0asl(X60Qdc_7);
      NI64 X60Qx_115 = len_4_sysvq0asl(X60Qdc_8);
      string_0_sysvq0asl X60Qdc_9 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_113 + X60Qx_114)) + X60Qx_115)) + IL64(78))));
      add_2_sysvq0asl((&X60Qdc_9), what_0);
      add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
        .bytes_0 = 7020109203757408510ull, .more_0 = (&strlit_0_I7820010568387184307_opeox9hqg)}
      );
      add_2_sysvq0asl((&X60Qdc_9), X60Qdc_7);
      add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
        .bytes_0 = 6998716366793023742ull, .more_0 = (&strlit_0_I14803565864370819106_braz3ue8c)}
      );
      add_2_sysvq0asl((&X60Qdc_9), X60Qdc_8);
      add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
        .bytes_0 = 7311152469766060798ull, .more_0 = (&strlit_0_I10656205351546817498_opeox9hqg)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_9);
      if  (X60QcanRaise_1) {
        result_91.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_252 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_9);
        nimStrDestroy(X60Qdc_8);
        nimStrDestroy(X60Qdc_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_101);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_100);
        exc_0_sysvq0asl = X60QexitExc_252;
        return result_91;}
      ;
      nimStrDestroy(X60Qdc_9);
      nimStrDestroy(X60Qdc_8);
      nimStrDestroy(X60Qdc_7);}}
  ;
  DType_0_dtyez3dct1 X60Qx_116 = dtype_0_bachjlq201(x1_87);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = astype_0_bachjlq201(answer_0, X60Qx_116, NIM_FALSE);
  if  (X60QcanRaise_2.fld_0) {
    result_91.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_253 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_2);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_101);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_100);
    exc_0_sysvq0asl = X60QexitExc_253;
    return result_91;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_93 = (&result_91.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((*X60Qlhs_93));
  (*X60Qlhs_93) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_254 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_101);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_100);
  exc_0_sysvq0asl = X60QexitExc_254;
  return result_91;}
ErrorCode_0_sysvq0asl writeBack_0_opeox9hqg(string_0_sysvq0asl what_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_88, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* answer_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_117 = checked_0_opeox9hqg(what_1, x1_88, answer_1);
  if  (X60Qx_117.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_255 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2936 = X60Qx_117.fld_1;
          {
            if  (destX60Qh_2936) {
              NB8 X60QxX60Qh_2937 = arcDec_0_sysvq0asl((&(*destX60Qh_2936).r_00));
              if  (X60QxX60Qh_2937) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2936).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2936);}
              ;}
            ;
            returnLabelX60Qh_2938: ;}}
        returnLabelX60Qh_2935: ;}}
    exc_0_sysvq0asl = X60QexitExc_255;
    return X60Qx_117.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = write_0_bachjlq201(x1_88, X60Qx_117.fld_1);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_256 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2941 = X60Qx_117.fld_1;
          {
            if  (destX60Qh_2941) {
              NB8 X60QxX60Qh_2942 = arcDec_0_sysvq0asl((&(*destX60Qh_2941).r_00));
              if  (X60QxX60Qh_2942) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2941).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2941);}
              ;}
            ;
            returnLabelX60Qh_2943: ;}}
        returnLabelX60Qh_2940: ;}}
    exc_0_sysvq0asl = X60QexitExc_256;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_257 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2946 = X60Qx_117.fld_1;
        {
          if  (destX60Qh_2946) {
            NB8 X60QxX60Qh_2947 = arcDec_0_sysvq0asl((&(*destX60Qh_2946).r_00));
            if  (X60QxX60Qh_2947) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2946).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2946);}
            ;}
          ;
          returnLabelX60Qh_2948: ;}}
      returnLabelX60Qh_2945: ;}}
  exc_0_sysvq0asl = X60QexitExc_257;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 updated_0_opeox9hqg(BinaryOp_0_opsouyxpu op_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_89, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_87){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_92;
  result_92.fld_0 = IL64(0);
  DType_0_dtyez3dct1 d_0 = dtype_0_bachjlq201(x1_89);
  result_92.fld_1 = NIM_FALSE;
  NB8 X60Qx_118 = isPlain_0_opsouyxpu(op_2, d_0);
  if  ((!X60Qx_118)) {
    {
      return result_92;}}
  ;
  DType_0_dtyez3dct1 X60Qx_119 = dtype_0_bachjlq201(x2_87);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_120 = resultType_0_dtyez3dct1(d_0, X60Qx_119);
  if  (X60Qx_120.fld_0) {
    result_92.fld_0 = X60Qx_120.fld_0;
    return result_92;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_121 = backend_1_bachjlq201(x1_89);
  DType_0_dtyez3dct1 t_1 = fitted_0_defnmf4di(X60Qx_120.fld_1, X60Qx_121);
  {
    if  ((!(t_1 == d_0))) {
      {
        goto X60QL_122;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_123 = operandDType_0_opsouyxpu(op_2, d_0);
      if  ((!(X60Qx_123 == d_0))) {
        {
          goto X60QL_122;}}
      ;}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_124 = astype_0_bachjlq201(x2_87, d_0, NIM_FALSE);
    if  (X60Qx_124.fld_0) {
      result_92.fld_0 = X60Qx_124.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_258 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_124);
      exc_0_sysvq0asl = X60QexitExc_258;
      return result_92;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60QcanRaise_0 = update_0_bachjlq201(op_2, x1_89, X60Qx_124.fld_1);
    if  (X60QcanRaise_0.fld_0) {
      result_92.fld_0 = X60QcanRaise_0.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_259 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_124);
      exc_0_sysvq0asl = X60QexitExc_259;
      return result_92;}
    ;
    result_92.fld_1 = X60QcanRaise_0.fld_1;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_124);}
  X60QL_122: ;
  return result_92;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm applied_0_opeox9hqg(BinaryOp_0_opsouyxpu op_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_90, NF64 x2_88){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_93;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&result_93));
  result_93.fld_0 = IL64(0);
  if  (op_3 == IL64(14)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = roofQ_1_opeox9hqg(x1_90, x2_88);
      if  (X60QcanRaise_0.fld_0) {
        result_93.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_260 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_0);
        exc_0_sysvq0asl = X60QexitExc_260;
        return result_93;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_94 = (&result_93.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((*X60Qlhs_94));
      (*X60Qlhs_94) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_0);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_125 = beside_1_bes7hmm4v1(x1_90, x2_88);
      if  (X60Qx_125.fld_0) {
        result_93.fld_0 = X60Qx_125.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_261 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_125);
        exc_0_sysvq0asl = X60QexitExc_261;
        return result_93;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = apply_0_funtz6gny(op_3, x1_90, X60Qx_125.fld_1);
      if  (X60QcanRaise_1.fld_0) {
        result_93.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_262 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_125);
        exc_0_sysvq0asl = X60QexitExc_262;
        return result_93;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_95 = (&result_93.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((*X60Qlhs_95));
      (*X60Qlhs_95) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_125);}}
  ;
  return result_93;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm applied_1_opeox9hqg(BinaryOp_0_opsouyxpu op_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_91, NI64 x2_89){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_94;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&result_94));
  result_94.fld_0 = IL64(0);
  if  (op_4 == IL64(14)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = roofQ_2_opeox9hqg(x1_91, x2_89);
      if  (X60QcanRaise_0.fld_0) {
        result_94.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_263 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_0);
        exc_0_sysvq0asl = X60QexitExc_263;
        return result_94;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_96 = (&result_94.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((*X60Qlhs_96));
      (*X60Qlhs_96) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_0);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_126 = beside_2_bes7hmm4v1(x1_91, x2_89, NIM_FALSE);
      if  (X60Qx_126.fld_0) {
        result_94.fld_0 = X60Qx_126.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_264 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_126);
        exc_0_sysvq0asl = X60QexitExc_264;
        return result_94;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = apply_0_funtz6gny(op_4, x1_91, X60Qx_126.fld_1);
      if  (X60QcanRaise_1.fld_0) {
        result_94.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_265 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_126);
        exc_0_sysvq0asl = X60QexitExc_265;
        return result_94;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_97 = (&result_94.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((*X60Qlhs_97));
      (*X60Qlhs_97) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60QcanRaise_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_126);}}
  ;
  return result_94;}
ErrorCode_0_sysvq0asl inPlace_0_opeox9hqg(BinaryOp_0_opsouyxpu op_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_92, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_90){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_127 = updated_0_opeox9hqg(op_5, x1_92, x2_90);
  if  (X60Qx_127.fld_0) {
    return X60Qx_127.fld_0;}
  ;
  if  ((!X60Qx_127.fld_1)) {
    {
      string_0_sysvq0asl X60Qx_128 = name_1_opsouyxpu(op_5);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = apply_0_funtz6gny(op_5, x1_92, x2_90);
      if  (X60Qx_129.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_266 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_129);
        nimStrDestroy(X60Qx_128);
        exc_0_sysvq0asl = X60QexitExc_266;
        return X60Qx_129.fld_0;}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = writeBack_0_opeox9hqg(X60Qx_128, x1_92, X60Qx_129.fld_1);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_267 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_129);
        nimStrDestroy(X60Qx_128);
        exc_0_sysvq0asl = X60QexitExc_267;
        return X60QcanRaise_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_129);
      nimStrDestroy(X60Qx_128);}}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl inPlace_1_opeox9hqg(BinaryOp_0_opsouyxpu op_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_93, NF64 x2_91){
  {
    if  (op_6 == IL64(14)) {
      {
        goto X60QL_131;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_132 = beside_1_bes7hmm4v1(x1_93, x2_91);
      if  (X60Qx_132.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_268 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_132);
        exc_0_sysvq0asl = X60QexitExc_268;
        return X60Qx_132.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_133 = updated_0_opeox9hqg(op_6, x1_93, X60Qx_132.fld_1);
      if  (X60Qx_133.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_269 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_132);
        exc_0_sysvq0asl = X60QexitExc_269;
        return X60Qx_133.fld_0;}
      ;
      if  (X60Qx_133.fld_1) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_270 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_132);
          exc_0_sysvq0asl = X60QexitExc_270;
          goto X60QL_130;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_132);}
    X60QL_131: ;
    string_0_sysvq0asl X60Qx_134 = name_1_opsouyxpu(op_6);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_135 = applied_0_opeox9hqg(op_6, x1_93, x2_91);
    if  (X60Qx_135.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_271 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_135);
      nimStrDestroy(X60Qx_134);
      exc_0_sysvq0asl = X60QexitExc_271;
      return X60Qx_135.fld_0;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = writeBack_0_opeox9hqg(X60Qx_134, x1_93, X60Qx_135.fld_1);
    if  (X60QcanRaise_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_272 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_135);
      nimStrDestroy(X60Qx_134);
      exc_0_sysvq0asl = X60QexitExc_272;
      return X60QcanRaise_0;}
    ;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_135);
    nimStrDestroy(X60Qx_134);}
  X60QL_130: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl inPlace_2_opeox9hqg(BinaryOp_0_opsouyxpu op_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_94, NI64 x2_92){
  {
    if  (op_7 == IL64(14)) {
      {
        goto X60QL_137;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_138 = beside_2_bes7hmm4v1(x1_94, x2_92, NIM_FALSE);
      if  (X60Qx_138.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_273 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_138);
        exc_0_sysvq0asl = X60QexitExc_273;
        return X60Qx_138.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_139 = updated_0_opeox9hqg(op_7, x1_94, X60Qx_138.fld_1);
      if  (X60Qx_139.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_274 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_138);
        exc_0_sysvq0asl = X60QexitExc_274;
        return X60Qx_139.fld_0;}
      ;
      if  (X60Qx_139.fld_1) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_275 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_138);
          exc_0_sysvq0asl = X60QexitExc_275;
          goto X60QL_136;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_138);}
    X60QL_137: ;
    string_0_sysvq0asl X60Qx_140 = name_1_opsouyxpu(op_7);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_141 = applied_1_opeox9hqg(op_7, x1_94, x2_92);
    if  (X60Qx_141.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_276 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_141);
      nimStrDestroy(X60Qx_140);
      exc_0_sysvq0asl = X60QexitExc_276;
      return X60Qx_141.fld_0;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = writeBack_0_opeox9hqg(X60Qx_140, x1_94, X60Qx_141.fld_1);
    if  (X60QcanRaise_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_277 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_141);
      nimStrDestroy(X60Qx_140);
      exc_0_sysvq0asl = X60QexitExc_277;
      return X60QcanRaise_0;}
    ;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_141);
    nimStrDestroy(X60Qx_140);}
  X60QL_136: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl inPlace_3_opeox9hqg(BinaryOp_0_opsouyxpu op_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_95, Complex_0_Ilfacl51_ask5c81m5 x2_93){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_142 = beside_4_bes7hmm4v1(x1_95, x2_93);
  if  (X60Qx_142.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_278 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2951 = X60Qx_142.fld_1;
          {
            if  (destX60Qh_2951) {
              NB8 X60QxX60Qh_2952 = arcDec_0_sysvq0asl((&(*destX60Qh_2951).r_00));
              if  (X60QxX60Qh_2952) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2951).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2951);}
              ;}
            ;
            returnLabelX60Qh_2953: ;}}
        returnLabelX60Qh_2950: ;}}
    exc_0_sysvq0asl = X60QexitExc_278;
    return X60Qx_142.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = inPlace_0_opeox9hqg(op_8, x1_95, X60Qx_142.fld_1);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_279 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2956 = X60Qx_142.fld_1;
          {
            if  (destX60Qh_2956) {
              NB8 X60QxX60Qh_2957 = arcDec_0_sysvq0asl((&(*destX60Qh_2956).r_00));
              if  (X60QxX60Qh_2957) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2956).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2956);}
              ;}
            ;
            returnLabelX60Qh_2958: ;}}
        returnLabelX60Qh_2955: ;}}
    exc_0_sysvq0asl = X60QexitExc_279;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_280 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2961 = X60Qx_142.fld_1;
        {
          if  (destX60Qh_2961) {
            NB8 X60QxX60Qh_2962 = arcDec_0_sysvq0asl((&(*destX60Qh_2961).r_00));
            if  (X60QxX60Qh_2962) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2961).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2961);}
            ;}
          ;
          returnLabelX60Qh_2963: ;}}
      returnLabelX60Qh_2960: ;}}
  exc_0_sysvq0asl = X60QexitExc_280;
  return IL64(0);}
NB8 isRecorded_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, openArray_0_Iud7g38_ans73xenm indices_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_94){
  NB8 result_95;
  result_95 = NIM_FALSE;
  {
    Backend_0_dis5o5k5u1 X60Qx_144 = backend_1_bachjlq201(a_0);
    NB8 X60Qx_145 = has_0_bachjlq201(X60Qx_144, IL64(1));
    if  (X60Qx_145) {
      {
        goto X60QL_143;}}
    ;
    {
      NI64 X60Qx_146 = ndim_0_funtz6gny(x2_94);
      if  ((!(X60Qx_146 == IL64(0)))) {
        {
          goto X60QL_143;}}
      ;}
    {
      NI64 X60Qii_0 = IL64(0);
      NI64 X60Qii_1 = len_6_Iq00o2l_ans73xenm(indices_0);
      if  (X60Qii_0 < X60Qii_1) {
        while  (NIM_TRUE) {
          {
            Index_0_braz3ue8c* X60Qii_2 = getQ_11_Ipbuhzo1X60Qbody_0_opeox9hqg(indices_0, X60Qii_0);
            {
              {
                if  ((!((*X60Qii_2).kind_0 == IL64(5)))) {
                  {
                    goto X60Qii_6;}}
                ;
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_4 = getQ_8_I9q6vih1_ask5c81m5((&(*X60Qii_2).by_0), IL64(0));
                  DType_0_dtyez3dct1 X60Qii_5 = dtype_0_bachjlq201((*X60Qii_4));
                  if  ((!(X60Qii_5 == IL64(0)))) {
                    {
                      goto X60Qii_6;}}
                  ;}
                result_95 = NIM_TRUE;}
              X60Qii_6: ;}
            X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
          X60Qii_1 = len_6_Iq00o2l_ans73xenm(indices_0);
          if (!(X60Qii_0 < X60Qii_1)) break;}}
      ;
      X60Qii_3: ;}
    XC2QXB4Qlx_1: ;}
  X60QL_143: ;
  return result_95;}
ErrorCode_0_sysvq0asl updatePart_0_opeox9hqg(BinaryOp_0_opsouyxpu op_9, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1, openArray_0_Iud7g38_ans73xenm indices_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_95){
  NB8 X60Qx_150 = picksItems_0_braz3ue8c(indices_1);
  if  ((!X60Qx_150)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_151 = index_0_braz3ue8c(a_1, indices_1);
      if  (X60Qx_151.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_281 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_151);
        exc_0_sysvq0asl = X60QexitExc_281;
        return X60Qx_151.fld_0;}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = inPlace_0_opeox9hqg(op_9, X60Qx_151.fld_1, x2_95);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_282 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_151);
        exc_0_sysvq0asl = X60QexitExc_282;
        return X60QcanRaise_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_151);}}
  else {
    {
      NB8 X60Qx_152 = isRecorded_0_opeox9hqg(a_1, indices_1, x2_95);
      if  (X60Qx_152) {
        {
          string_0_sysvq0asl X60Qx_153 = name_1_opsouyxpu(op_9);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_154 = apply_0_funtz6gny(op_9, a_1, x2_95);
          if  (X60Qx_154.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_283 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_154);
            nimStrDestroy(X60Qx_153);
            exc_0_sysvq0asl = X60QexitExc_283;
            return X60Qx_154.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_155 = checked_0_opeox9hqg(X60Qx_153, a_1, X60Qx_154.fld_1);
          if  (X60Qx_155.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_284 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_155);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_154);
            nimStrDestroy(X60Qx_153);
            exc_0_sysvq0asl = X60QexitExc_284;
            return X60Qx_155.fld_0;}
          ;
          ErrorCode_0_sysvq0asl X60QcanRaise_1 = assignWhere_0_braz3ue8c(a_1, indices_1, X60Qx_155.fld_1);
          if  (X60QcanRaise_1) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_285 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_155);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_154);
            nimStrDestroy(X60Qx_153);
            exc_0_sysvq0asl = X60QexitExc_285;
            return X60QcanRaise_1;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_155);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_154);
          nimStrDestroy(X60Qx_153);}}
      else {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm part_0 = index_0_braz3ue8c(a_1, indices_1);
          if  (part_0.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_286 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(part_0);
            exc_0_sysvq0asl = X60QexitExc_286;
            return part_0.fld_0;}
          ;
          string_0_sysvq0asl X60Qx_156 = name_1_opsouyxpu(op_9);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_157 = apply_0_funtz6gny(op_9, part_0.fld_1, x2_95);
          if  (X60Qx_157.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_287 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_157);
            nimStrDestroy(X60Qx_156);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(part_0);
            exc_0_sysvq0asl = X60QexitExc_287;
            return X60Qx_157.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_158 = checked_0_opeox9hqg(X60Qx_156, part_0.fld_1, X60Qx_157.fld_1);
          if  (X60Qx_158.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_288 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_158);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_157);
            nimStrDestroy(X60Qx_156);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(part_0);
            exc_0_sysvq0asl = X60QexitExc_288;
            return X60Qx_158.fld_0;}
          ;
          ErrorCode_0_sysvq0asl X60QcanRaise_2 = assign_0_braz3ue8c(a_1, indices_1, X60Qx_158.fld_1);
          if  (X60QcanRaise_2) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_289 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_158);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_157);
            nimStrDestroy(X60Qx_156);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(part_0);
            exc_0_sysvq0asl = X60QexitExc_289;
            return X60QcanRaise_2;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_158);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_157);
          nimStrDestroy(X60Qx_156);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(part_0);}}
      ;}}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl updatePart_1_opeox9hqg(BinaryOp_0_opsouyxpu op_10, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2, openArray_0_Iud7g38_ans73xenm indices_2, NF64 x2_96){
  NB8 X60Qx_159 = picksItems_0_braz3ue8c(indices_2);
  if  ((!X60Qx_159)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_160 = index_0_braz3ue8c(a_2, indices_2);
      if  (X60Qx_160.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_290 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2966 = X60Qx_160.fld_1;
              {
                if  (destX60Qh_2966) {
                  NB8 X60QxX60Qh_2967 = arcDec_0_sysvq0asl((&(*destX60Qh_2966).r_00));
                  if  (X60QxX60Qh_2967) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2966).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_2966);}
                  ;}
                ;
                returnLabelX60Qh_2968: ;}}
            returnLabelX60Qh_2965: ;}}
        exc_0_sysvq0asl = X60QexitExc_290;
        return X60Qx_160.fld_0;}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = inPlace_1_opeox9hqg(op_10, X60Qx_160.fld_1, x2_96);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_291 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2971 = X60Qx_160.fld_1;
              {
                if  (destX60Qh_2971) {
                  NB8 X60QxX60Qh_2972 = arcDec_0_sysvq0asl((&(*destX60Qh_2971).r_00));
                  if  (X60QxX60Qh_2972) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2971).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_2971);}
                  ;}
                ;
                returnLabelX60Qh_2973: ;}}
            returnLabelX60Qh_2970: ;}}
        exc_0_sysvq0asl = X60QexitExc_291;
        return X60QcanRaise_0;}
      ;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2976 = X60Qx_160.fld_1;
            {
              if  (destX60Qh_2976) {
                NB8 X60QxX60Qh_2977 = arcDec_0_sysvq0asl((&(*destX60Qh_2976).r_00));
                if  (X60QxX60Qh_2977) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2976).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_2976);}
                ;}
              ;
              returnLabelX60Qh_2978: ;}}
          returnLabelX60Qh_2975: ;}}}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_161 = asarray_3_funtz6gny(x2_96, IL64(0));
      if  (X60Qx_161.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_292 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2981 = X60Qx_161.fld_1;
              {
                if  (destX60Qh_2981) {
                  NB8 X60QxX60Qh_2982 = arcDec_0_sysvq0asl((&(*destX60Qh_2981).r_00));
                  if  (X60QxX60Qh_2982) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2981).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_2981);}
                  ;}
                ;
                returnLabelX60Qh_2983: ;}}
            returnLabelX60Qh_2980: ;}}
        exc_0_sysvq0asl = X60QexitExc_292;
        return X60Qx_161.fld_0;}
      ;
      NB8 X60Qx_162 = isRecorded_0_opeox9hqg(a_2, indices_2, X60Qx_161.fld_1);
      if  (X60Qx_162) {
        {
          string_0_sysvq0asl X60Qx_163 = name_1_opsouyxpu(op_10);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_164 = applied_0_opeox9hqg(op_10, a_2, x2_96);
          if  (X60Qx_164.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_293 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2986 = X60Qx_164.fld_1;
                  {
                    if  (destX60Qh_2986) {
                      NB8 X60QxX60Qh_2987 = arcDec_0_sysvq0asl((&(*destX60Qh_2986).r_00));
                      if  (X60QxX60Qh_2987) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2986).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_2986);}
                      ;}
                    ;
                    returnLabelX60Qh_2988: ;}}
                returnLabelX60Qh_2985: ;}}
            nimStrDestroy(X60Qx_163);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2991 = X60Qx_161.fld_1;
                  {
                    if  (destX60Qh_2991) {
                      NB8 X60QxX60Qh_2992 = arcDec_0_sysvq0asl((&(*destX60Qh_2991).r_00));
                      if  (X60QxX60Qh_2992) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2991).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_2991);}
                      ;}
                    ;
                    returnLabelX60Qh_2993: ;}}
                returnLabelX60Qh_2990: ;}}
            exc_0_sysvq0asl = X60QexitExc_293;
            return X60Qx_164.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_165 = checked_0_opeox9hqg(X60Qx_163, a_2, X60Qx_164.fld_1);
          if  (X60Qx_165.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_294 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2996 = X60Qx_165.fld_1;
                  {
                    if  (destX60Qh_2996) {
                      NB8 X60QxX60Qh_2997 = arcDec_0_sysvq0asl((&(*destX60Qh_2996).r_00));
                      if  (X60QxX60Qh_2997) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2996).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_2996);}
                      ;}
                    ;
                    returnLabelX60Qh_2998: ;}}
                returnLabelX60Qh_2995: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3001 = X60Qx_164.fld_1;
                  {
                    if  (destX60Qh_3001) {
                      NB8 X60QxX60Qh_3002 = arcDec_0_sysvq0asl((&(*destX60Qh_3001).r_00));
                      if  (X60QxX60Qh_3002) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3001).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3001);}
                      ;}
                    ;
                    returnLabelX60Qh_3003: ;}}
                returnLabelX60Qh_3000: ;}}
            nimStrDestroy(X60Qx_163);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3006 = X60Qx_161.fld_1;
                  {
                    if  (destX60Qh_3006) {
                      NB8 X60QxX60Qh_3007 = arcDec_0_sysvq0asl((&(*destX60Qh_3006).r_00));
                      if  (X60QxX60Qh_3007) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3006).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3006);}
                      ;}
                    ;
                    returnLabelX60Qh_3008: ;}}
                returnLabelX60Qh_3005: ;}}
            exc_0_sysvq0asl = X60QexitExc_294;
            return X60Qx_165.fld_0;}
          ;
          ErrorCode_0_sysvq0asl X60QcanRaise_1 = assignWhere_0_braz3ue8c(a_2, indices_2, X60Qx_165.fld_1);
          if  (X60QcanRaise_1) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_295 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3011 = X60Qx_165.fld_1;
                  {
                    if  (destX60Qh_3011) {
                      NB8 X60QxX60Qh_3012 = arcDec_0_sysvq0asl((&(*destX60Qh_3011).r_00));
                      if  (X60QxX60Qh_3012) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3011).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3011);}
                      ;}
                    ;
                    returnLabelX60Qh_3013: ;}}
                returnLabelX60Qh_3010: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3016 = X60Qx_164.fld_1;
                  {
                    if  (destX60Qh_3016) {
                      NB8 X60QxX60Qh_3017 = arcDec_0_sysvq0asl((&(*destX60Qh_3016).r_00));
                      if  (X60QxX60Qh_3017) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3016).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3016);}
                      ;}
                    ;
                    returnLabelX60Qh_3018: ;}}
                returnLabelX60Qh_3015: ;}}
            nimStrDestroy(X60Qx_163);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3021 = X60Qx_161.fld_1;
                  {
                    if  (destX60Qh_3021) {
                      NB8 X60QxX60Qh_3022 = arcDec_0_sysvq0asl((&(*destX60Qh_3021).r_00));
                      if  (X60QxX60Qh_3022) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3021).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3021);}
                      ;}
                    ;
                    returnLabelX60Qh_3023: ;}}
                returnLabelX60Qh_3020: ;}}
            exc_0_sysvq0asl = X60QexitExc_295;
            return X60QcanRaise_1;}
          ;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3026 = X60Qx_165.fld_1;
                {
                  if  (destX60Qh_3026) {
                    NB8 X60QxX60Qh_3027 = arcDec_0_sysvq0asl((&(*destX60Qh_3026).r_00));
                    if  (X60QxX60Qh_3027) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3026).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_3026);}
                    ;}
                  ;
                  returnLabelX60Qh_3028: ;}}
              returnLabelX60Qh_3025: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3031 = X60Qx_164.fld_1;
                {
                  if  (destX60Qh_3031) {
                    NB8 X60QxX60Qh_3032 = arcDec_0_sysvq0asl((&(*destX60Qh_3031).r_00));
                    if  (X60QxX60Qh_3032) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3031).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_3031);}
                    ;}
                  ;
                  returnLabelX60Qh_3033: ;}}
              returnLabelX60Qh_3030: ;}}
          nimStrDestroy(X60Qx_163);}}
      else {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm part_1 = index_0_braz3ue8c(a_2, indices_2);
          if  (part_1.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_296 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3036 = part_1.fld_1;
                  {
                    if  (destX60Qh_3036) {
                      NB8 X60QxX60Qh_3037 = arcDec_0_sysvq0asl((&(*destX60Qh_3036).r_00));
                      if  (X60QxX60Qh_3037) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3036).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3036);}
                      ;}
                    ;
                    returnLabelX60Qh_3038: ;}}
                returnLabelX60Qh_3035: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3041 = X60Qx_161.fld_1;
                  {
                    if  (destX60Qh_3041) {
                      NB8 X60QxX60Qh_3042 = arcDec_0_sysvq0asl((&(*destX60Qh_3041).r_00));
                      if  (X60QxX60Qh_3042) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3041).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3041);}
                      ;}
                    ;
                    returnLabelX60Qh_3043: ;}}
                returnLabelX60Qh_3040: ;}}
            exc_0_sysvq0asl = X60QexitExc_296;
            return part_1.fld_0;}
          ;
          string_0_sysvq0asl X60Qx_166 = name_1_opsouyxpu(op_10);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_167 = applied_0_opeox9hqg(op_10, part_1.fld_1, x2_96);
          if  (X60Qx_167.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_297 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3046 = X60Qx_167.fld_1;
                  {
                    if  (destX60Qh_3046) {
                      NB8 X60QxX60Qh_3047 = arcDec_0_sysvq0asl((&(*destX60Qh_3046).r_00));
                      if  (X60QxX60Qh_3047) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3046).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3046);}
                      ;}
                    ;
                    returnLabelX60Qh_3048: ;}}
                returnLabelX60Qh_3045: ;}}
            nimStrDestroy(X60Qx_166);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3051 = part_1.fld_1;
                  {
                    if  (destX60Qh_3051) {
                      NB8 X60QxX60Qh_3052 = arcDec_0_sysvq0asl((&(*destX60Qh_3051).r_00));
                      if  (X60QxX60Qh_3052) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3051).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3051);}
                      ;}
                    ;
                    returnLabelX60Qh_3053: ;}}
                returnLabelX60Qh_3050: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3056 = X60Qx_161.fld_1;
                  {
                    if  (destX60Qh_3056) {
                      NB8 X60QxX60Qh_3057 = arcDec_0_sysvq0asl((&(*destX60Qh_3056).r_00));
                      if  (X60QxX60Qh_3057) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3056).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3056);}
                      ;}
                    ;
                    returnLabelX60Qh_3058: ;}}
                returnLabelX60Qh_3055: ;}}
            exc_0_sysvq0asl = X60QexitExc_297;
            return X60Qx_167.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_168 = checked_0_opeox9hqg(X60Qx_166, part_1.fld_1, X60Qx_167.fld_1);
          if  (X60Qx_168.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_298 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3061 = X60Qx_168.fld_1;
                  {
                    if  (destX60Qh_3061) {
                      NB8 X60QxX60Qh_3062 = arcDec_0_sysvq0asl((&(*destX60Qh_3061).r_00));
                      if  (X60QxX60Qh_3062) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3061).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3061);}
                      ;}
                    ;
                    returnLabelX60Qh_3063: ;}}
                returnLabelX60Qh_3060: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3066 = X60Qx_167.fld_1;
                  {
                    if  (destX60Qh_3066) {
                      NB8 X60QxX60Qh_3067 = arcDec_0_sysvq0asl((&(*destX60Qh_3066).r_00));
                      if  (X60QxX60Qh_3067) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3066).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3066);}
                      ;}
                    ;
                    returnLabelX60Qh_3068: ;}}
                returnLabelX60Qh_3065: ;}}
            nimStrDestroy(X60Qx_166);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3071 = part_1.fld_1;
                  {
                    if  (destX60Qh_3071) {
                      NB8 X60QxX60Qh_3072 = arcDec_0_sysvq0asl((&(*destX60Qh_3071).r_00));
                      if  (X60QxX60Qh_3072) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3071).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3071);}
                      ;}
                    ;
                    returnLabelX60Qh_3073: ;}}
                returnLabelX60Qh_3070: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3076 = X60Qx_161.fld_1;
                  {
                    if  (destX60Qh_3076) {
                      NB8 X60QxX60Qh_3077 = arcDec_0_sysvq0asl((&(*destX60Qh_3076).r_00));
                      if  (X60QxX60Qh_3077) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3076).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3076);}
                      ;}
                    ;
                    returnLabelX60Qh_3078: ;}}
                returnLabelX60Qh_3075: ;}}
            exc_0_sysvq0asl = X60QexitExc_298;
            return X60Qx_168.fld_0;}
          ;
          ErrorCode_0_sysvq0asl X60QcanRaise_2 = assign_0_braz3ue8c(a_2, indices_2, X60Qx_168.fld_1);
          if  (X60QcanRaise_2) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_299 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3081 = X60Qx_168.fld_1;
                  {
                    if  (destX60Qh_3081) {
                      NB8 X60QxX60Qh_3082 = arcDec_0_sysvq0asl((&(*destX60Qh_3081).r_00));
                      if  (X60QxX60Qh_3082) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3081).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3081);}
                      ;}
                    ;
                    returnLabelX60Qh_3083: ;}}
                returnLabelX60Qh_3080: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3086 = X60Qx_167.fld_1;
                  {
                    if  (destX60Qh_3086) {
                      NB8 X60QxX60Qh_3087 = arcDec_0_sysvq0asl((&(*destX60Qh_3086).r_00));
                      if  (X60QxX60Qh_3087) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3086).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3086);}
                      ;}
                    ;
                    returnLabelX60Qh_3088: ;}}
                returnLabelX60Qh_3085: ;}}
            nimStrDestroy(X60Qx_166);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(part_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_161);
            exc_0_sysvq0asl = X60QexitExc_299;
            return X60QcanRaise_2;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_168);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_167);
          nimStrDestroy(X60Qx_166);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(part_1);}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_161);}}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl updatePart_2_opeox9hqg(BinaryOp_0_opsouyxpu op_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3, openArray_0_Iud7g38_ans73xenm indices_3, NI64 x2_97){
  NB8 X60Qx_169 = picksItems_0_braz3ue8c(indices_3);
  if  ((!X60Qx_169)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_170 = index_0_braz3ue8c(a_3, indices_3);
      if  (X60Qx_170.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_300 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3091 = X60Qx_170.fld_1;
              {
                if  (destX60Qh_3091) {
                  NB8 X60QxX60Qh_3092 = arcDec_0_sysvq0asl((&(*destX60Qh_3091).r_00));
                  if  (X60QxX60Qh_3092) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3091).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_3091);}
                  ;}
                ;
                returnLabelX60Qh_3093: ;}}
            returnLabelX60Qh_3090: ;}}
        exc_0_sysvq0asl = X60QexitExc_300;
        return X60Qx_170.fld_0;}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = inPlace_2_opeox9hqg(op_11, X60Qx_170.fld_1, x2_97);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_301 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3096 = X60Qx_170.fld_1;
              {
                if  (destX60Qh_3096) {
                  NB8 X60QxX60Qh_3097 = arcDec_0_sysvq0asl((&(*destX60Qh_3096).r_00));
                  if  (X60QxX60Qh_3097) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3096).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_3096);}
                  ;}
                ;
                returnLabelX60Qh_3098: ;}}
            returnLabelX60Qh_3095: ;}}
        exc_0_sysvq0asl = X60QexitExc_301;
        return X60QcanRaise_0;}
      ;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3101 = X60Qx_170.fld_1;
            {
              if  (destX60Qh_3101) {
                NB8 X60QxX60Qh_3102 = arcDec_0_sysvq0asl((&(*destX60Qh_3101).r_00));
                if  (X60QxX60Qh_3102) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3101).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_3101);}
                ;}
              ;
              returnLabelX60Qh_3103: ;}}
          returnLabelX60Qh_3100: ;}}}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_171 = asarray_6_funtz6gny(x2_97, IL64(0));
      if  (X60Qx_171.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_302 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3106 = X60Qx_171.fld_1;
              {
                if  (destX60Qh_3106) {
                  NB8 X60QxX60Qh_3107 = arcDec_0_sysvq0asl((&(*destX60Qh_3106).r_00));
                  if  (X60QxX60Qh_3107) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3106).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_3106);}
                  ;}
                ;
                returnLabelX60Qh_3108: ;}}
            returnLabelX60Qh_3105: ;}}
        exc_0_sysvq0asl = X60QexitExc_302;
        return X60Qx_171.fld_0;}
      ;
      NB8 X60Qx_172 = isRecorded_0_opeox9hqg(a_3, indices_3, X60Qx_171.fld_1);
      if  (X60Qx_172) {
        {
          string_0_sysvq0asl X60Qx_173 = name_1_opsouyxpu(op_11);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_174 = applied_1_opeox9hqg(op_11, a_3, x2_97);
          if  (X60Qx_174.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_303 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3111 = X60Qx_174.fld_1;
                  {
                    if  (destX60Qh_3111) {
                      NB8 X60QxX60Qh_3112 = arcDec_0_sysvq0asl((&(*destX60Qh_3111).r_00));
                      if  (X60QxX60Qh_3112) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3111).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3111);}
                      ;}
                    ;
                    returnLabelX60Qh_3113: ;}}
                returnLabelX60Qh_3110: ;}}
            nimStrDestroy(X60Qx_173);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3116 = X60Qx_171.fld_1;
                  {
                    if  (destX60Qh_3116) {
                      NB8 X60QxX60Qh_3117 = arcDec_0_sysvq0asl((&(*destX60Qh_3116).r_00));
                      if  (X60QxX60Qh_3117) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3116).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3116);}
                      ;}
                    ;
                    returnLabelX60Qh_3118: ;}}
                returnLabelX60Qh_3115: ;}}
            exc_0_sysvq0asl = X60QexitExc_303;
            return X60Qx_174.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_175 = checked_0_opeox9hqg(X60Qx_173, a_3, X60Qx_174.fld_1);
          if  (X60Qx_175.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_304 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3121 = X60Qx_175.fld_1;
                  {
                    if  (destX60Qh_3121) {
                      NB8 X60QxX60Qh_3122 = arcDec_0_sysvq0asl((&(*destX60Qh_3121).r_00));
                      if  (X60QxX60Qh_3122) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3121).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3121);}
                      ;}
                    ;
                    returnLabelX60Qh_3123: ;}}
                returnLabelX60Qh_3120: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3126 = X60Qx_174.fld_1;
                  {
                    if  (destX60Qh_3126) {
                      NB8 X60QxX60Qh_3127 = arcDec_0_sysvq0asl((&(*destX60Qh_3126).r_00));
                      if  (X60QxX60Qh_3127) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3126).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3126);}
                      ;}
                    ;
                    returnLabelX60Qh_3128: ;}}
                returnLabelX60Qh_3125: ;}}
            nimStrDestroy(X60Qx_173);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3131 = X60Qx_171.fld_1;
                  {
                    if  (destX60Qh_3131) {
                      NB8 X60QxX60Qh_3132 = arcDec_0_sysvq0asl((&(*destX60Qh_3131).r_00));
                      if  (X60QxX60Qh_3132) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3131).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3131);}
                      ;}
                    ;
                    returnLabelX60Qh_3133: ;}}
                returnLabelX60Qh_3130: ;}}
            exc_0_sysvq0asl = X60QexitExc_304;
            return X60Qx_175.fld_0;}
          ;
          ErrorCode_0_sysvq0asl X60QcanRaise_1 = assignWhere_0_braz3ue8c(a_3, indices_3, X60Qx_175.fld_1);
          if  (X60QcanRaise_1) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_305 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3136 = X60Qx_175.fld_1;
                  {
                    if  (destX60Qh_3136) {
                      NB8 X60QxX60Qh_3137 = arcDec_0_sysvq0asl((&(*destX60Qh_3136).r_00));
                      if  (X60QxX60Qh_3137) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3136).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3136);}
                      ;}
                    ;
                    returnLabelX60Qh_3138: ;}}
                returnLabelX60Qh_3135: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3141 = X60Qx_174.fld_1;
                  {
                    if  (destX60Qh_3141) {
                      NB8 X60QxX60Qh_3142 = arcDec_0_sysvq0asl((&(*destX60Qh_3141).r_00));
                      if  (X60QxX60Qh_3142) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3141).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3141);}
                      ;}
                    ;
                    returnLabelX60Qh_3143: ;}}
                returnLabelX60Qh_3140: ;}}
            nimStrDestroy(X60Qx_173);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3146 = X60Qx_171.fld_1;
                  {
                    if  (destX60Qh_3146) {
                      NB8 X60QxX60Qh_3147 = arcDec_0_sysvq0asl((&(*destX60Qh_3146).r_00));
                      if  (X60QxX60Qh_3147) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3146).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3146);}
                      ;}
                    ;
                    returnLabelX60Qh_3148: ;}}
                returnLabelX60Qh_3145: ;}}
            exc_0_sysvq0asl = X60QexitExc_305;
            return X60QcanRaise_1;}
          ;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3151 = X60Qx_175.fld_1;
                {
                  if  (destX60Qh_3151) {
                    NB8 X60QxX60Qh_3152 = arcDec_0_sysvq0asl((&(*destX60Qh_3151).r_00));
                    if  (X60QxX60Qh_3152) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3151).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_3151);}
                    ;}
                  ;
                  returnLabelX60Qh_3153: ;}}
              returnLabelX60Qh_3150: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3156 = X60Qx_174.fld_1;
                {
                  if  (destX60Qh_3156) {
                    NB8 X60QxX60Qh_3157 = arcDec_0_sysvq0asl((&(*destX60Qh_3156).r_00));
                    if  (X60QxX60Qh_3157) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3156).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_3156);}
                    ;}
                  ;
                  returnLabelX60Qh_3158: ;}}
              returnLabelX60Qh_3155: ;}}
          nimStrDestroy(X60Qx_173);}}
      else {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm part_2 = index_0_braz3ue8c(a_3, indices_3);
          if  (part_2.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_306 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3161 = part_2.fld_1;
                  {
                    if  (destX60Qh_3161) {
                      NB8 X60QxX60Qh_3162 = arcDec_0_sysvq0asl((&(*destX60Qh_3161).r_00));
                      if  (X60QxX60Qh_3162) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3161).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3161);}
                      ;}
                    ;
                    returnLabelX60Qh_3163: ;}}
                returnLabelX60Qh_3160: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3166 = X60Qx_171.fld_1;
                  {
                    if  (destX60Qh_3166) {
                      NB8 X60QxX60Qh_3167 = arcDec_0_sysvq0asl((&(*destX60Qh_3166).r_00));
                      if  (X60QxX60Qh_3167) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3166).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3166);}
                      ;}
                    ;
                    returnLabelX60Qh_3168: ;}}
                returnLabelX60Qh_3165: ;}}
            exc_0_sysvq0asl = X60QexitExc_306;
            return part_2.fld_0;}
          ;
          string_0_sysvq0asl X60Qx_176 = name_1_opsouyxpu(op_11);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_177 = applied_1_opeox9hqg(op_11, part_2.fld_1, x2_97);
          if  (X60Qx_177.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_307 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3171 = X60Qx_177.fld_1;
                  {
                    if  (destX60Qh_3171) {
                      NB8 X60QxX60Qh_3172 = arcDec_0_sysvq0asl((&(*destX60Qh_3171).r_00));
                      if  (X60QxX60Qh_3172) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3171).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3171);}
                      ;}
                    ;
                    returnLabelX60Qh_3173: ;}}
                returnLabelX60Qh_3170: ;}}
            nimStrDestroy(X60Qx_176);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3176 = part_2.fld_1;
                  {
                    if  (destX60Qh_3176) {
                      NB8 X60QxX60Qh_3177 = arcDec_0_sysvq0asl((&(*destX60Qh_3176).r_00));
                      if  (X60QxX60Qh_3177) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3176).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3176);}
                      ;}
                    ;
                    returnLabelX60Qh_3178: ;}}
                returnLabelX60Qh_3175: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3181 = X60Qx_171.fld_1;
                  {
                    if  (destX60Qh_3181) {
                      NB8 X60QxX60Qh_3182 = arcDec_0_sysvq0asl((&(*destX60Qh_3181).r_00));
                      if  (X60QxX60Qh_3182) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3181).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3181);}
                      ;}
                    ;
                    returnLabelX60Qh_3183: ;}}
                returnLabelX60Qh_3180: ;}}
            exc_0_sysvq0asl = X60QexitExc_307;
            return X60Qx_177.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_178 = checked_0_opeox9hqg(X60Qx_176, part_2.fld_1, X60Qx_177.fld_1);
          if  (X60Qx_178.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_308 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3186 = X60Qx_178.fld_1;
                  {
                    if  (destX60Qh_3186) {
                      NB8 X60QxX60Qh_3187 = arcDec_0_sysvq0asl((&(*destX60Qh_3186).r_00));
                      if  (X60QxX60Qh_3187) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3186).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3186);}
                      ;}
                    ;
                    returnLabelX60Qh_3188: ;}}
                returnLabelX60Qh_3185: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3191 = X60Qx_177.fld_1;
                  {
                    if  (destX60Qh_3191) {
                      NB8 X60QxX60Qh_3192 = arcDec_0_sysvq0asl((&(*destX60Qh_3191).r_00));
                      if  (X60QxX60Qh_3192) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3191).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3191);}
                      ;}
                    ;
                    returnLabelX60Qh_3193: ;}}
                returnLabelX60Qh_3190: ;}}
            nimStrDestroy(X60Qx_176);
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3196 = part_2.fld_1;
                  {
                    if  (destX60Qh_3196) {
                      NB8 X60QxX60Qh_3197 = arcDec_0_sysvq0asl((&(*destX60Qh_3196).r_00));
                      if  (X60QxX60Qh_3197) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3196).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3196);}
                      ;}
                    ;
                    returnLabelX60Qh_3198: ;}}
                returnLabelX60Qh_3195: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3201 = X60Qx_171.fld_1;
                  {
                    if  (destX60Qh_3201) {
                      NB8 X60QxX60Qh_3202 = arcDec_0_sysvq0asl((&(*destX60Qh_3201).r_00));
                      if  (X60QxX60Qh_3202) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3201).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3201);}
                      ;}
                    ;
                    returnLabelX60Qh_3203: ;}}
                returnLabelX60Qh_3200: ;}}
            exc_0_sysvq0asl = X60QexitExc_308;
            return X60Qx_178.fld_0;}
          ;
          ErrorCode_0_sysvq0asl X60QcanRaise_2 = assign_0_braz3ue8c(a_3, indices_3, X60Qx_178.fld_1);
          if  (X60QcanRaise_2) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_309 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3206 = X60Qx_178.fld_1;
                  {
                    if  (destX60Qh_3206) {
                      NB8 X60QxX60Qh_3207 = arcDec_0_sysvq0asl((&(*destX60Qh_3206).r_00));
                      if  (X60QxX60Qh_3207) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3206).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3206);}
                      ;}
                    ;
                    returnLabelX60Qh_3208: ;}}
                returnLabelX60Qh_3205: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3211 = X60Qx_177.fld_1;
                  {
                    if  (destX60Qh_3211) {
                      NB8 X60QxX60Qh_3212 = arcDec_0_sysvq0asl((&(*destX60Qh_3211).r_00));
                      if  (X60QxX60Qh_3212) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3211).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_3211);}
                      ;}
                    ;
                    returnLabelX60Qh_3213: ;}}
                returnLabelX60Qh_3210: ;}}
            nimStrDestroy(X60Qx_176);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(part_2);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_171);
            exc_0_sysvq0asl = X60QexitExc_309;
            return X60QcanRaise_2;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_178);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_177);
          nimStrDestroy(X60Qx_176);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(part_2);}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qx_171);}}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl updatePart_3_opeox9hqg(BinaryOp_0_opsouyxpu op_12, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_4, Complex_0_Ilfacl51_ask5c81m5 x2_98){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_179 = beside_4_bes7hmm4v1(a_4, x2_98);
  if  (X60Qx_179.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_310 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3216 = X60Qx_179.fld_1;
          {
            if  (destX60Qh_3216) {
              NB8 X60QxX60Qh_3217 = arcDec_0_sysvq0asl((&(*destX60Qh_3216).r_00));
              if  (X60QxX60Qh_3217) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3216).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3216);}
              ;}
            ;
            returnLabelX60Qh_3218: ;}}
        returnLabelX60Qh_3215: ;}}
    exc_0_sysvq0asl = X60QexitExc_310;
    return X60Qx_179.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = updatePart_0_opeox9hqg(op_12, a_4, indices_4, X60Qx_179.fld_1);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_311 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3221 = X60Qx_179.fld_1;
          {
            if  (destX60Qh_3221) {
              NB8 X60QxX60Qh_3222 = arcDec_0_sysvq0asl((&(*destX60Qh_3221).r_00));
              if  (X60QxX60Qh_3222) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3221).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3221);}
              ;}
            ;
            returnLabelX60Qh_3223: ;}}
        returnLabelX60Qh_3220: ;}}
    exc_0_sysvq0asl = X60QexitExc_311;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_312 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3226 = X60Qx_179.fld_1;
        {
          if  (destX60Qh_3226) {
            NB8 X60QxX60Qh_3227 = arcDec_0_sysvq0asl((&(*destX60Qh_3226).r_00));
            if  (X60QxX60Qh_3227) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3226).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3226);}
            ;}
          ;
          returnLabelX60Qh_3228: ;}}
      returnLabelX60Qh_3225: ;}}
  exc_0_sysvq0asl = X60QexitExc_312;
  return IL64(0);}
static inline Index_0_braz3ue8c* getQ_11_Ipbuhzo1X60Qbody_0_opeox9hqg(openArray_0_Iud7g38_ans73xenm xX60Qb_4, NI64 idxX60Qb_1){
  Index_0_braz3ue8c* result_101;
  result_101 = (&xX60Qb_4.a_0[idxX60Qb_1]);
  return result_101;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3283 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_3283) = NIM_NIL;
      returnLabelX60Qh_3284: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3285 = dest_0.fld_1;
    {
      if  (destX60Qh_3285) {
        NB8 X60QxX60Qh_3286 = arcDec_0_sysvq0asl((&(*destX60Qh_3285).r_00));
        if  (X60QxX60Qh_3286) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3285).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3285);}
        ;}
      ;
      returnLabelX60Qh_3287: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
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
static inline NI64 len_6_Iq00o2l_ans73xenm(openArray_0_Iud7g38_ans73xenm a_23){
  NI64 result_60;
  result_60 = a_23.len_0;
  return result_60;}
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1_ask5c81m5(seq_0_I2o7qlg1_ans73xenm* s_12, NI64 i_4){
  if  ((!(i_4 < (*s_12).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_4))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_12))).data_0[i_4]);
      returnLabelX60Qh_1042: ;}}
  return resultX60Qwres_0;}
