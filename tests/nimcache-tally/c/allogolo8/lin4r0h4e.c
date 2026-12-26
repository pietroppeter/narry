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
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_2;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121;
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(3)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iflf8jf1_con0ljxz8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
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
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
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
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_lin4r0h4e(seq_0_Iotb7mc_alg6wab0a* sX60Qb_7, NI64 iX60Qb_2);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_lin4r0h4e(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 dest_0);
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expandDims_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_96, NI64 axis_1);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 axisIndex_0_shahzjeb5(NI64 axis_0, NI64 ndim_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern string_0_sysvq0asl shapeText_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pick_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_30, NI64 axis_2, NI64 at_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm subtract_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_2);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I4jpusc_funtz6gny(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1* x_194);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm stack_0_funtz6gny(openArray_0_Ilo3aqy1_ans73xenm arrays_2, NI64 axis_37);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm moveaxis_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_102, NI64 source_1, NI64 destination_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm diagonal_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, NI64 offset_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_110, NI64 axis_8, NB8 keepdims_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_4_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_113, NI64 axis_10, DType_0_dtyez3dct1 dtype_31, NB8 keepdims_5);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm inv_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_18);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eye_1_funtz6gny(NI64 nRows_2, NI64 nCols_2, NI64 k_2, DType_0_dtyez3dct1 dtype_28, Backend_0_dis5o5k5u1 backend_49);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm broadcastTo_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_32, seq_0_Iotb7mc_alg6wab0a shape_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copy_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matmul_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_33, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_33);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm conj_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_35);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm real_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_33);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_122, NI64 axis_16, NB8 keepdims_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sqrt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm min_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_125, NI64 axis_18, NB8 keepdims_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zerosLike_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_71);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_20, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_20);
extern DType_0_dtyez3dct1 realDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_4_funtz6gny(NF64 x_52, DType_0_dtyez3dct1 dtype_3, Backend_0_dis5o5k5u1 backend_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reciprocal_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_24, seq_0_Iotb7mc_alg6wab0a shape_2);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 axesOf_0_shahzjeb5(openArray_0_Ij9i6zj_alg6wab0a axes_0, NI64 ndim_1);
extern void eQdestroy_1_I7a20g9_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8 s_168);
static inline NB8* getQ_8_Ist65uy_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_33, NI64 i_120);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permuteDims_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_28, seq_0_Iotb7mc_alg6wab0a axes_2);
extern seq_0_Iotb7mc_alg6wab0a reducedShape_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_4, seq_0_Iflf8jf1_con0ljxz8 reduced_0, NB8 keepdims_0);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm svdvals_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_111, openArray_0_Ij9i6zj_alg6wab0a axis_9, NB8 keepdims_3);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
LongString_0_sysvq0asl const strlit_0_I7166167427797020405_lin4r0h4e = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "outer of arrays with "}
;
LongString_0_sysvq0asl const strlit_0_I12473788148502271974_lin4r0h4e = {
  .fullLen_0 = IL64(39), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " axes: it takes two rows, one axis each"}
;
LongString_0_sysvq0asl const strlit_0_I17504579437526367685_lin4r0h4e = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "cross of the shapes "}
;
LongString_0_sysvq0asl const strlit_0_I17020700395296280855_lin4r0h4e = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " along axis "}
;
LongString_0_sysvq0asl const strlit_0_I9359899669647564916_lin4r0h4e = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": it is for vectors of three numbers"}
;
LongString_0_sysvq0asl const strlit_0_I643848312006180560_lin4r0h4e = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "matrixPower of the shape "}
;
LongString_0_sysvq0asl const strlit_0_I12140126203542099302_lin4r0h4e = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": it takes square tables"}
;
LongString_0_sysvq0asl const strlit_0_I10997140491838371831_lin4r0h4e = {
  .fullLen_0 = IL64(28), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "matrixNorm of an array with "}
;
LongString_0_sysvq0asl const strlit_0_I14468553244410990605_lin4r0h4e = {
  .fullLen_0 = IL64(51), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " axes: it takes at least two (vectorNorm takes any)"}
;
LongString_0_sysvq0asl const strlit_0_I13678782125784866440_lin4r0h4e = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "matrixNorm with ord = \""}
;
LongString_0_sysvq0asl const strlit_0_I15482572281898628508_lin4r0h4e = {
  .fullLen_0 = IL64(34), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\": it is \"fro\", \"nuc\", or a number"}
;
LongString_0_sysvq0asl const strlit_0_I10230699895051990125_lin4r0h4e = {
  .fullLen_0 = IL64(83), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "matrixNorm with an ord that is not one of 1, -1, 2, -2, inf, -inf (or \"fro\", \"nuc\")"}
;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm outer_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_0;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3 = (&(*(&result_0)).fld_1);
        {
          (*destX60Qh_3) = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_0.fld_0 = IL64(0);
  {
    NI64 X60Qx_2 = ndim_0_funtz6gny(x1_0);
    if  ((!(X60Qx_2 == IL64(1)))) {
      {
        goto X60QL_1;}}
    ;
    {
      NI64 X60Qx_3 = ndim_0_funtz6gny(x2_0);
      if  (X60Qx_3 == IL64(1)) {
        {
          goto X60QL_0;}}
      ;}
    X60QL_1: ;
    NI64 X60Qx_4 = ndim_0_funtz6gny(x1_0);
    string_0_sysvq0asl X60Qdc_1;
    {
      {
        nimStrWasMoved((&X60Qdc_1));
        X60Qdc_1 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_1), X60Qx_4);
        returnLabelX60Qh_7: ;}}
    NI64 X60Qx_5 = ndim_0_funtz6gny(x2_0);
    string_0_sysvq0asl X60Qdc_2;
    {
      {
        nimStrWasMoved((&X60Qdc_2));
        X60Qdc_2 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_2), X60Qx_5);
        returnLabelX60Qh_10: ;}}
    NI64 X60Qx_6 = len_4_sysvq0asl(X60Qdc_1);
    NI64 X60Qx_7 = len_4_sysvq0asl(X60Qdc_2);
    string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_6 + X60Qx_7)) + IL64(65))));
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 8007525917535858686ull, .more_0 = (&strlit_0_I7166167427797020405_lin4r0h4e)}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 2322295437511434494ull, .more_0 = (&strlit_0_I12473788148502271974_lin4r0h4e)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_3);
    if  (X60QcanRaise_0) {
      result_0.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_3);
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);
      exc_0_sysvq0asl = X60QexitExc_0;
      return result_0;}
    ;
    nimStrDestroy(X60Qdc_3);
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);}
  X60QL_0: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_8 = expandDims_0_funtz6gny(x1_0, IL64(1));
  if  (X60Qx_8.fld_0) {
    result_0.fld_0 = X60Qx_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_13 = X60Qx_8.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = multiply_0_funtz6gny(X60Qx_8.fld_1, x2_0);
  if  (X60QcanRaise_1.fld_0) {
    result_0.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_18 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_18) {
              NB8 X60QxX60Qh_19 = arcDec_0_sysvq0asl((&(*destX60Qh_18).r_00));
              if  (X60QxX60Qh_19) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_18).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_18);}
              ;}
            ;
            returnLabelX60Qh_20: ;}}
        returnLabelX60Qh_17: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_23 = X60Qx_8.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&result_0.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_26 = (*X60Qlhs_0);
    {
      if  (destX60Qh_26) {
        NB8 X60QxX60Qh_27 = arcDec_0_sysvq0asl((&(*destX60Qh_26).r_00));
        if  (X60QxX60Qh_27) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_26).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_26);}
        ;}
      ;
      returnLabelX60Qh_28: ;}}
  (*X60Qlhs_0) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_29 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_29) = NIM_NIL;
      returnLabelX60Qh_30: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_33 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_33) {
            NB8 X60QxX60Qh_34 = arcDec_0_sysvq0asl((&(*destX60Qh_33).r_00));
            if  (X60QxX60Qh_34) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_33).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_33);}
            ;}
          ;
          returnLabelX60Qh_35: ;}}
      returnLabelX60Qh_32: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_38 = X60Qx_8.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cross_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1, NI64 axis_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_1;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_43 = (&(*(&result_1)).fld_1);
        {
          (*destX60Qh_43) = NIM_NIL;
          returnLabelX60Qh_44: ;}}
      returnLabelX60Qh_42: ;}}
  result_1.fld_0 = IL64(0);
  NI64 X60Qx_9 = ndim_0_funtz6gny(x1_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 p1_0 = axisIndex_0_shahzjeb5(axis_0, X60Qx_9);
  if  (p1_0.fld_0) {
    result_1.fld_0 = p1_0.fld_0;
    return result_1;}
  ;
  NI64 X60Qx_10 = ndim_0_funtz6gny(x2_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 p2_0 = axisIndex_0_shahzjeb5(axis_0, X60Qx_10);
  if  (p2_0.fld_0) {
    result_1.fld_0 = p2_0.fld_0;
    return result_1;}
  ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_13 = shape_0_bachjlq201(x1_1);
    NI64* X60Qx_14;
    {
      NI64 iX60Qh_46 = p1_0.fld_1;
      {
        if  ((!(iX60Qh_46 < (*(&X60Qx_13)).len_0))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
          );}
        ;
        if  ((!(IL64(0) <= iX60Qh_46))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
          );}
        ;
        {
          {
            X60Qx_14 = (&(*(&(*(&X60Qx_13)))).data_0[iX60Qh_46]);
            returnLabelX60Qh_52: ;}}
        returnLabelX60Qh_48: ;}}
    if  ((!((*X60Qx_14) == IL64(3)))) {
      {
        goto X60QL_12;}}
    ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_15 = shape_0_bachjlq201(x2_1);
      NI64* X60Qx_16;
      {
        NI64 iX60Qh_54 = p2_0.fld_1;
        {
          if  ((!(iX60Qh_54 < (*(&X60Qx_15)).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= iX60Qh_54))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_16 = (&(*(&(*(&X60Qx_15)))).data_0[iX60Qh_54]);
              returnLabelX60Qh_60: ;}}
          returnLabelX60Qh_56: ;}}
      if  ((*X60Qx_16) == IL64(3)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_13);
          exc_0_sysvq0asl = X60QexitExc_4;
          goto X60QL_11;}}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);}
    X60QL_12: ;
    seq_0_Iotb7mc_alg6wab0a X60Qx_17 = shape_0_bachjlq201(x1_1);
    string_0_sysvq0asl X60Qdc_4 = shapeText_0_val65rcmq1(X60Qx_17);
    seq_0_Iotb7mc_alg6wab0a X60Qx_18 = shape_0_bachjlq201(x2_1);
    string_0_sysvq0asl X60Qdc_5 = shapeText_0_val65rcmq1(X60Qx_18);
    string_0_sysvq0asl X60Qdc_6;
    {
      {
        nimStrWasMoved((&X60Qdc_6));
        X60Qdc_6 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_6), axis_0);
        returnLabelX60Qh_63: ;}}
    NI64 X60Qx_19 = len_4_sysvq0asl(X60Qdc_4);
    NI64 X60Qx_20 = len_4_sysvq0asl(X60Qdc_5);
    NI64 X60Qx_21 = len_4_sysvq0asl(X60Qdc_6);
    string_0_sysvq0asl X60Qdc_7 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_19 + X60Qx_20)) + X60Qx_21)) + IL64(73))));
    add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
      .bytes_0 = 8007527077092942846ull, .more_0 = (&strlit_0_I17504579437526367685_lin4r0h4e)}
    );
    add_2_sysvq0asl((&X60Qdc_7), X60Qdc_4);
    add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
      .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_7), X60Qdc_5);
    add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
      .bytes_0 = 2334956356653621502ull, .more_0 = (&strlit_0_I17020700395296280855_lin4r0h4e)}
    );
    add_2_sysvq0asl((&X60Qdc_7), X60Qdc_6);
    add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
      .bytes_0 = 8316213871268346622ull, .more_0 = (&strlit_0_I9359899669647564916_lin4r0h4e)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_7);
    if  (X60QcanRaise_0) {
      result_1.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_7);
      nimStrDestroy(X60Qdc_6);
      nimStrDestroy(X60Qdc_5);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_18);
      nimStrDestroy(X60Qdc_4);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_17);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_13);
      exc_0_sysvq0asl = X60QexitExc_5;
      return result_1;}
    ;
    nimStrDestroy(X60Qdc_7);
    nimStrDestroy(X60Qdc_6);
    nimStrDestroy(X60Qdc_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_18);
    nimStrDestroy(X60Qdc_4);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_17);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_13);}
  X60QL_11: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = pick_0_bachjlq201(x1_1, p1_0.fld_1, IL64(0));
  if  (X60Qx_22.fld_0) {
    result_1.fld_0 = X60Qx_22.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_66 = X60Qx_22.fld_1;
          {
            if  (destX60Qh_66) {
              NB8 X60QxX60Qh_67 = arcDec_0_sysvq0asl((&(*destX60Qh_66).r_00));
              if  (X60QxX60Qh_67) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_66).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_66);}
              ;}
            ;
            returnLabelX60Qh_68: ;}}
        returnLabelX60Qh_65: ;}}
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_23 = pick_0_bachjlq201(x1_1, p1_0.fld_1, IL64(1));
  if  (X60Qx_23.fld_0) {
    result_1.fld_0 = X60Qx_23.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_71 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_71) {
              NB8 X60QxX60Qh_72 = arcDec_0_sysvq0asl((&(*destX60Qh_71).r_00));
              if  (X60QxX60Qh_72) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_71).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_71);}
              ;}
            ;
            returnLabelX60Qh_73: ;}}
        returnLabelX60Qh_70: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_76 = X60Qx_22.fld_1;
          {
            if  (destX60Qh_76) {
              NB8 X60QxX60Qh_77 = arcDec_0_sysvq0asl((&(*destX60Qh_76).r_00));
              if  (X60QxX60Qh_77) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_76).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_76);}
              ;}
            ;
            returnLabelX60Qh_78: ;}}
        returnLabelX60Qh_75: ;}}
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = pick_0_bachjlq201(x1_1, p1_0.fld_1, IL64(2));
  if  (X60Qx_24.fld_0) {
    result_1.fld_0 = X60Qx_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_81 = X60Qx_24.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_86 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_86) {
              NB8 X60QxX60Qh_87 = arcDec_0_sysvq0asl((&(*destX60Qh_86).r_00));
              if  (X60QxX60Qh_87) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_86).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_86);}
              ;}
            ;
            returnLabelX60Qh_88: ;}}
        returnLabelX60Qh_85: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_91 = X60Qx_22.fld_1;
          {
            if  (destX60Qh_91) {
              NB8 X60QxX60Qh_92 = arcDec_0_sysvq0asl((&(*destX60Qh_91).r_00));
              if  (X60QxX60Qh_92) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_91).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_91);}
              ;}
            ;
            returnLabelX60Qh_93: ;}}
        returnLabelX60Qh_90: ;}}
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qx_22.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_94 = (&X60Qx_22.fld_1);
    {
      (*destX60Qh_94) = NIM_NIL;
      returnLabelX60Qh_95: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = X60Qx_23.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_96 = (&X60Qx_23.fld_1);
    {
      (*destX60Qh_96) = NIM_NIL;
      returnLabelX60Qh_97: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_24.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_98 = (&X60Qx_24.fld_1);
    {
      (*destX60Qh_98) = NIM_NIL;
      returnLabelX60Qh_99: ;}}
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 X60Qtmptup_0 = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121){
    .fld_0 = X60Qtmp_1, .fld_1 = X60Qtmp_2, .fld_2 = X60Qtmp_3}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a0_0 = X60Qtmptup_0.fld_0;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_100 = (&X60Qtmptup_0.fld_0);
    {
      (*destX60Qh_100) = NIM_NIL;
      returnLabelX60Qh_101: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a1_0 = X60Qtmptup_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_102 = (&X60Qtmptup_0.fld_1);
    {
      (*destX60Qh_102) = NIM_NIL;
      returnLabelX60Qh_103: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a2_0 = X60Qtmptup_0.fld_2;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_104 = (&X60Qtmptup_0.fld_2);
    {
      (*destX60Qh_104) = NIM_NIL;
      returnLabelX60Qh_105: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = pick_0_bachjlq201(x2_1, p2_0.fld_1, IL64(0));
  if  (X60Qx_25.fld_0) {
    result_1.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_108 = X60Qx_25.fld_1;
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
        if  (a2_0) {
          NB8 X60QxX60Qh_112 = arcDec_0_sysvq0asl((&(*a2_0).r_00));
          if  (X60QxX60Qh_112) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a2_0).d_00);
            deallocFixed_0_sysvq0asl(a2_0);}
          ;}
        ;
        returnLabelX60Qh_113: ;}}
    {
      {
        if  (a1_0) {
          NB8 X60QxX60Qh_115 = arcDec_0_sysvq0asl((&(*a1_0).r_00));
          if  (X60QxX60Qh_115) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a1_0).d_00);
            deallocFixed_0_sysvq0asl(a1_0);}
          ;}
        ;
        returnLabelX60Qh_116: ;}}
    {
      {
        if  (a0_0) {
          NB8 X60QxX60Qh_118 = arcDec_0_sysvq0asl((&(*a0_0).r_00));
          if  (X60QxX60Qh_118) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a0_0).d_00);
            deallocFixed_0_sysvq0asl(a0_0);}
          ;}
        ;
        returnLabelX60Qh_119: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_122 = X60Qtmptup_0.fld_0;
          {
            if  (destX60Qh_122) {
              NB8 X60QxX60Qh_123 = arcDec_0_sysvq0asl((&(*destX60Qh_122).r_00));
              if  (X60QxX60Qh_123) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_122).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_122);}
              ;}
            ;
            returnLabelX60Qh_124: ;}}
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_125 = X60Qtmptup_0.fld_1;
          {
            if  (destX60Qh_125) {
              NB8 X60QxX60Qh_126 = arcDec_0_sysvq0asl((&(*destX60Qh_125).r_00));
              if  (X60QxX60Qh_126) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_125).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_125);}
              ;}
            ;
            returnLabelX60Qh_127: ;}}
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_128 = X60Qtmptup_0.fld_2;
          {
            if  (destX60Qh_128) {
              NB8 X60QxX60Qh_129 = arcDec_0_sysvq0asl((&(*destX60Qh_128).r_00));
              if  (X60QxX60Qh_129) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_128).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_128);}
              ;}
            ;
            returnLabelX60Qh_130: ;}}
        returnLabelX60Qh_121: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_133 = X60Qx_24.fld_1;
          {
            if  (destX60Qh_133) {
              NB8 X60QxX60Qh_134 = arcDec_0_sysvq0asl((&(*destX60Qh_133).r_00));
              if  (X60QxX60Qh_134) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_133).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_133);}
              ;}
            ;
            returnLabelX60Qh_135: ;}}
        returnLabelX60Qh_132: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_138 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_138) {
              NB8 X60QxX60Qh_139 = arcDec_0_sysvq0asl((&(*destX60Qh_138).r_00));
              if  (X60QxX60Qh_139) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_138).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_138);}
              ;}
            ;
            returnLabelX60Qh_140: ;}}
        returnLabelX60Qh_137: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_143 = X60Qx_22.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_26 = pick_0_bachjlq201(x2_1, p2_0.fld_1, IL64(1));
  if  (X60Qx_26.fld_0) {
    result_1.fld_0 = X60Qx_26.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_148 = X60Qx_26.fld_1;
          {
            if  (destX60Qh_148) {
              NB8 X60QxX60Qh_149 = arcDec_0_sysvq0asl((&(*destX60Qh_148).r_00));
              if  (X60QxX60Qh_149) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_148).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_148);}
              ;}
            ;
            returnLabelX60Qh_150: ;}}
        returnLabelX60Qh_147: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_153 = X60Qx_25.fld_1;
          {
            if  (destX60Qh_153) {
              NB8 X60QxX60Qh_154 = arcDec_0_sysvq0asl((&(*destX60Qh_153).r_00));
              if  (X60QxX60Qh_154) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_153).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_153);}
              ;}
            ;
            returnLabelX60Qh_155: ;}}
        returnLabelX60Qh_152: ;}}
    {
      {
        if  (a2_0) {
          NB8 X60QxX60Qh_157 = arcDec_0_sysvq0asl((&(*a2_0).r_00));
          if  (X60QxX60Qh_157) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a2_0).d_00);
            deallocFixed_0_sysvq0asl(a2_0);}
          ;}
        ;
        returnLabelX60Qh_158: ;}}
    {
      {
        if  (a1_0) {
          NB8 X60QxX60Qh_160 = arcDec_0_sysvq0asl((&(*a1_0).r_00));
          if  (X60QxX60Qh_160) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a1_0).d_00);
            deallocFixed_0_sysvq0asl(a1_0);}
          ;}
        ;
        returnLabelX60Qh_161: ;}}
    {
      {
        if  (a0_0) {
          NB8 X60QxX60Qh_163 = arcDec_0_sysvq0asl((&(*a0_0).r_00));
          if  (X60QxX60Qh_163) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a0_0).d_00);
            deallocFixed_0_sysvq0asl(a0_0);}
          ;}
        ;
        returnLabelX60Qh_164: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_167 = X60Qtmptup_0.fld_0;
          {
            if  (destX60Qh_167) {
              NB8 X60QxX60Qh_168 = arcDec_0_sysvq0asl((&(*destX60Qh_167).r_00));
              if  (X60QxX60Qh_168) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_167).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_167);}
              ;}
            ;
            returnLabelX60Qh_169: ;}}
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_170 = X60Qtmptup_0.fld_1;
          {
            if  (destX60Qh_170) {
              NB8 X60QxX60Qh_171 = arcDec_0_sysvq0asl((&(*destX60Qh_170).r_00));
              if  (X60QxX60Qh_171) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_170).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_170);}
              ;}
            ;
            returnLabelX60Qh_172: ;}}
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_173 = X60Qtmptup_0.fld_2;
          {
            if  (destX60Qh_173) {
              NB8 X60QxX60Qh_174 = arcDec_0_sysvq0asl((&(*destX60Qh_173).r_00));
              if  (X60QxX60Qh_174) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_173).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_173);}
              ;}
            ;
            returnLabelX60Qh_175: ;}}
        returnLabelX60Qh_166: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_178 = X60Qx_24.fld_1;
          {
            if  (destX60Qh_178) {
              NB8 X60QxX60Qh_179 = arcDec_0_sysvq0asl((&(*destX60Qh_178).r_00));
              if  (X60QxX60Qh_179) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_178).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_178);}
              ;}
            ;
            returnLabelX60Qh_180: ;}}
        returnLabelX60Qh_177: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_183 = X60Qx_23.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_188 = X60Qx_22.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_27 = pick_0_bachjlq201(x2_1, p2_0.fld_1, IL64(2));
  if  (X60Qx_27.fld_0) {
    result_1.fld_0 = X60Qx_27.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_193 = X60Qx_27.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_198 = X60Qx_26.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_203 = X60Qx_25.fld_1;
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
        if  (a2_0) {
          NB8 X60QxX60Qh_207 = arcDec_0_sysvq0asl((&(*a2_0).r_00));
          if  (X60QxX60Qh_207) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a2_0).d_00);
            deallocFixed_0_sysvq0asl(a2_0);}
          ;}
        ;
        returnLabelX60Qh_208: ;}}
    {
      {
        if  (a1_0) {
          NB8 X60QxX60Qh_210 = arcDec_0_sysvq0asl((&(*a1_0).r_00));
          if  (X60QxX60Qh_210) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a1_0).d_00);
            deallocFixed_0_sysvq0asl(a1_0);}
          ;}
        ;
        returnLabelX60Qh_211: ;}}
    {
      {
        if  (a0_0) {
          NB8 X60QxX60Qh_213 = arcDec_0_sysvq0asl((&(*a0_0).r_00));
          if  (X60QxX60Qh_213) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a0_0).d_00);
            deallocFixed_0_sysvq0asl(a0_0);}
          ;}
        ;
        returnLabelX60Qh_214: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_217 = X60Qtmptup_0.fld_0;
          {
            if  (destX60Qh_217) {
              NB8 X60QxX60Qh_218 = arcDec_0_sysvq0asl((&(*destX60Qh_217).r_00));
              if  (X60QxX60Qh_218) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_217).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_217);}
              ;}
            ;
            returnLabelX60Qh_219: ;}}
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_220 = X60Qtmptup_0.fld_1;
          {
            if  (destX60Qh_220) {
              NB8 X60QxX60Qh_221 = arcDec_0_sysvq0asl((&(*destX60Qh_220).r_00));
              if  (X60QxX60Qh_221) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_220).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_220);}
              ;}
            ;
            returnLabelX60Qh_222: ;}}
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_223 = X60Qtmptup_0.fld_2;
          {
            if  (destX60Qh_223) {
              NB8 X60QxX60Qh_224 = arcDec_0_sysvq0asl((&(*destX60Qh_223).r_00));
              if  (X60QxX60Qh_224) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_223).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_223);}
              ;}
            ;
            returnLabelX60Qh_225: ;}}
        returnLabelX60Qh_216: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_228 = X60Qx_24.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_233 = X60Qx_23.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_238 = X60Qx_22.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_11;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qx_25.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_241 = (&X60Qx_25.fld_1);
    {
      (*destX60Qh_241) = NIM_NIL;
      returnLabelX60Qh_242: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qx_26.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_243 = (&X60Qx_26.fld_1);
    {
      (*destX60Qh_243) = NIM_NIL;
      returnLabelX60Qh_244: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qx_27.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_245 = (&X60Qx_27.fld_1);
    {
      (*destX60Qh_245) = NIM_NIL;
      returnLabelX60Qh_246: ;}}
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 X60Qtmptup_1 = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121){
    .fld_0 = X60Qtmp_4, .fld_1 = X60Qtmp_5, .fld_2 = X60Qtmp_6}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b0_0 = X60Qtmptup_1.fld_0;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_247 = (&X60Qtmptup_1.fld_0);
    {
      (*destX60Qh_247) = NIM_NIL;
      returnLabelX60Qh_248: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b1_0 = X60Qtmptup_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_249 = (&X60Qtmptup_1.fld_1);
    {
      (*destX60Qh_249) = NIM_NIL;
      returnLabelX60Qh_250: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b2_0 = X60Qtmptup_1.fld_2;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_251 = (&X60Qtmptup_1.fld_2);
    {
      (*destX60Qh_251) = NIM_NIL;
      returnLabelX60Qh_252: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = multiply_0_funtz6gny(a1_0, b2_0);
  if  (X60Qx_28.fld_0) {
    result_1.fld_0 = X60Qx_28.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_255 = X60Qx_28.fld_1;
          {
            if  (destX60Qh_255) {
              NB8 X60QxX60Qh_256 = arcDec_0_sysvq0asl((&(*destX60Qh_255).r_00));
              if  (X60QxX60Qh_256) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_255).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_255);}
              ;}
            ;
            returnLabelX60Qh_257: ;}}
        returnLabelX60Qh_254: ;}}
    {
      {
        if  (b2_0) {
          NB8 X60QxX60Qh_259 = arcDec_0_sysvq0asl((&(*b2_0).r_00));
          if  (X60QxX60Qh_259) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*b2_0).d_00);
            deallocFixed_0_sysvq0asl(b2_0);}
          ;}
        ;
        returnLabelX60Qh_260: ;}}
    {
      {
        if  (b1_0) {
          NB8 X60QxX60Qh_262 = arcDec_0_sysvq0asl((&(*b1_0).r_00));
          if  (X60QxX60Qh_262) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*b1_0).d_00);
            deallocFixed_0_sysvq0asl(b1_0);}
          ;}
        ;
        returnLabelX60Qh_263: ;}}
    {
      {
        if  (b0_0) {
          NB8 X60QxX60Qh_265 = arcDec_0_sysvq0asl((&(*b0_0).r_00));
          if  (X60QxX60Qh_265) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*b0_0).d_00);
            deallocFixed_0_sysvq0asl(b0_0);}
          ;}
        ;
        returnLabelX60Qh_266: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_269 = X60Qtmptup_1.fld_0;
          {
            if  (destX60Qh_269) {
              NB8 X60QxX60Qh_270 = arcDec_0_sysvq0asl((&(*destX60Qh_269).r_00));
              if  (X60QxX60Qh_270) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_269).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_269);}
              ;}
            ;
            returnLabelX60Qh_271: ;}}
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_272 = X60Qtmptup_1.fld_1;
          {
            if  (destX60Qh_272) {
              NB8 X60QxX60Qh_273 = arcDec_0_sysvq0asl((&(*destX60Qh_272).r_00));
              if  (X60QxX60Qh_273) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_272).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_272);}
              ;}
            ;
            returnLabelX60Qh_274: ;}}
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_275 = X60Qtmptup_1.fld_2;
          {
            if  (destX60Qh_275) {
              NB8 X60QxX60Qh_276 = arcDec_0_sysvq0asl((&(*destX60Qh_275).r_00));
              if  (X60QxX60Qh_276) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_275).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_275);}
              ;}
            ;
            returnLabelX60Qh_277: ;}}
        returnLabelX60Qh_268: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_280 = X60Qx_27.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_285 = X60Qx_26.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_290 = X60Qx_25.fld_1;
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
        if  (a2_0) {
          NB8 X60QxX60Qh_294 = arcDec_0_sysvq0asl((&(*a2_0).r_00));
          if  (X60QxX60Qh_294) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a2_0).d_00);
            deallocFixed_0_sysvq0asl(a2_0);}
          ;}
        ;
        returnLabelX60Qh_295: ;}}
    {
      {
        if  (a1_0) {
          NB8 X60QxX60Qh_297 = arcDec_0_sysvq0asl((&(*a1_0).r_00));
          if  (X60QxX60Qh_297) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a1_0).d_00);
            deallocFixed_0_sysvq0asl(a1_0);}
          ;}
        ;
        returnLabelX60Qh_298: ;}}
    {
      {
        if  (a0_0) {
          NB8 X60QxX60Qh_300 = arcDec_0_sysvq0asl((&(*a0_0).r_00));
          if  (X60QxX60Qh_300) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*a0_0).d_00);
            deallocFixed_0_sysvq0asl(a0_0);}
          ;}
        ;
        returnLabelX60Qh_301: ;}}
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_29 = multiply_0_funtz6gny(a2_0, b1_0);
  if  (X60Qx_29.fld_0) {
    result_1.fld_0 = X60Qx_29.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm c0_0 = subtract_0_funtz6gny(X60Qx_28.fld_1, X60Qx_29.fld_1);
  if  (c0_0.fld_0) {
    result_1.fld_0 = c0_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = multiply_0_funtz6gny(a2_0, b0_0);
  if  (X60Qx_30.fld_0) {
    result_1.fld_0 = X60Qx_30.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = multiply_0_funtz6gny(a0_0, b2_0);
  if  (X60Qx_31.fld_0) {
    result_1.fld_0 = X60Qx_31.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm c1_0 = subtract_0_funtz6gny(X60Qx_30.fld_1, X60Qx_31.fld_1);
  if  (c1_0.fld_0) {
    result_1.fld_0 = c1_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c1_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_17;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_32 = multiply_0_funtz6gny(a0_0, b1_0);
  if  (X60Qx_32.fld_0) {
    result_1.fld_0 = X60Qx_32.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c1_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_33 = multiply_0_funtz6gny(a1_0, b0_0);
  if  (X60Qx_33.fld_0) {
    result_1.fld_0 = X60Qx_33.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_33);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c1_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm c2_0 = subtract_0_funtz6gny(X60Qx_32.fld_1, X60Qx_33.fld_1);
  if  (c2_0.fld_0) {
    result_1.fld_0 = c2_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c2_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_33);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c1_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_20;
    return result_1;}
  ;
  X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1 X60QconstRefTemp_0 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1){
    .a = {
      c0_0.fld_1, c1_0.fld_1, c2_0.fld_1}}
  ;
  openArray_0_Ilo3aqy1_ans73xenm X60Qx_34 = toOpenArray_0_I4jpusc_funtz6gny((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_35 = stack_0_funtz6gny(X60Qx_34, IL64(-1));
  if  (X60Qx_35.fld_0) {
    result_1.fld_0 = X60Qx_35.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_35);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c2_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_33);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c1_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = moveaxis_1_funtz6gny(X60Qx_35.fld_1, IL64(-1), axis_0);
  if  (X60QcanRaise_1.fld_0) {
    result_1.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_35);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c2_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_33);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c1_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&result_1.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_7));
  (*X60Qlhs_7) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_35);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c2_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_33);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_32);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c1_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_31);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_30);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(c0_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_29);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_28);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b2_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b1_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(b0_0);
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_27);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_26);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_25);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a2_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a1_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(a0_0);
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qtmptup_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_24);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_23);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_22);
  exc_0_sysvq0asl = X60QexitExc_23;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm trace_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, NI64 offset_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_304 = (&(*(&result_3)).fld_1);
        {
          (*destX60Qh_304) = NIM_NIL;
          returnLabelX60Qh_305: ;}}
      returnLabelX60Qh_303: ;}}
  result_3.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_36 = diagonal_0_bachjlq201(x_0, offset_0);
  if  (X60Qx_36.fld_0) {
    result_3.fld_0 = X60Qx_36.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_308 = X60Qx_36.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_24;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = sum_1_funtz6gny(X60Qx_36.fld_1, IL64(-1), NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_3.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_313 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_318 = X60Qx_36.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_25;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&result_3.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_321 = (*X60Qlhs_8);
    {
      if  (destX60Qh_321) {
        NB8 X60QxX60Qh_322 = arcDec_0_sysvq0asl((&(*destX60Qh_321).r_00));
        if  (X60QxX60Qh_322) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_321).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_321);}
        ;}
      ;
      returnLabelX60Qh_323: ;}}
  (*X60Qlhs_8) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_324 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_324) = NIM_NIL;
      returnLabelX60Qh_325: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_328 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_333 = X60Qx_36.fld_1;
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
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm trace_1_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, DType_0_dtyez3dct1 dtype_0, NI64 offset_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_4;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_338 = (&(*(&result_4)).fld_1);
        {
          (*destX60Qh_338) = NIM_NIL;
          returnLabelX60Qh_339: ;}}
      returnLabelX60Qh_337: ;}}
  result_4.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_37 = diagonal_0_bachjlq201(x_1, offset_1);
  if  (X60Qx_37.fld_0) {
    result_4.fld_0 = X60Qx_37.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_342 = X60Qx_37.fld_1;
          {
            if  (destX60Qh_342) {
              NB8 X60QxX60Qh_343 = arcDec_0_sysvq0asl((&(*destX60Qh_342).r_00));
              if  (X60QxX60Qh_343) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_342).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_342);}
              ;}
            ;
            returnLabelX60Qh_344: ;}}
        returnLabelX60Qh_341: ;}}
    exc_0_sysvq0asl = X60QexitExc_27;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = sum_4_funtz6gny(X60Qx_37.fld_1, IL64(-1), dtype_0, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_4.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_347 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_347) {
              NB8 X60QxX60Qh_348 = arcDec_0_sysvq0asl((&(*destX60Qh_347).r_00));
              if  (X60QxX60Qh_348) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_347).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_347);}
              ;}
            ;
            returnLabelX60Qh_349: ;}}
        returnLabelX60Qh_346: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_352 = X60Qx_37.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_9 = (&result_4.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_355 = (*X60Qlhs_9);
    {
      if  (destX60Qh_355) {
        NB8 X60QxX60Qh_356 = arcDec_0_sysvq0asl((&(*destX60Qh_355).r_00));
        if  (X60QxX60Qh_356) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_355).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_355);}
        ;}
      ;
      returnLabelX60Qh_357: ;}}
  (*X60Qlhs_9) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_358 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_358) = NIM_NIL;
      returnLabelX60Qh_359: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_362 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_362) {
            NB8 X60QxX60Qh_363 = arcDec_0_sysvq0asl((&(*destX60Qh_362).r_00));
            if  (X60QxX60Qh_363) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_362).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_362);}
            ;}
          ;
          returnLabelX60Qh_364: ;}}
      returnLabelX60Qh_361: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_367 = X60Qx_37.fld_1;
        {
          if  (destX60Qh_367) {
            NB8 X60QxX60Qh_368 = arcDec_0_sysvq0asl((&(*destX60Qh_367).r_00));
            if  (X60QxX60Qh_368) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_367).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_367);}
            ;}
          ;
          returnLabelX60Qh_369: ;}}
      returnLabelX60Qh_366: ;}}
  exc_0_sysvq0asl = X60QexitExc_29;
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixPower_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, NI64 n_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&result_5));
  result_5.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a s_1 = shape_0_bachjlq201(x_2);
  {
    NI64 X60Qx_40 = len_3_I12oavy1_alg6wab0a(s_1);
    if  (X60Qx_40 < IL64(2)) {
      {
        goto X60QL_39;}}
    ;
    {
      NI64 X60Qx_41 = len_3_I12oavy1_alg6wab0a(s_1);
      NI64* X60Qx_42 = getQ_8_Ii9b88kX60Qbody_0_lin4r0h4e((&s_1), ((NI64)(X60Qx_41 - IL64(1))));
      NI64 X60Qx_43 = len_3_I12oavy1_alg6wab0a(s_1);
      NI64* X60Qx_44 = getQ_8_Ii9b88kX60Qbody_0_lin4r0h4e((&s_1), ((NI64)(X60Qx_43 - IL64(2))));
      if  ((*X60Qx_42) == (*X60Qx_44)) {
        {
          goto X60QL_38;}}
      ;}
    X60QL_39: ;
    string_0_sysvq0asl X60Qdc_8 = shapeText_0_val65rcmq1(s_1);
    NI64 X60Qx_45 = len_4_sysvq0asl(X60Qdc_8);
    string_0_sysvq0asl X60Qdc_9 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_45 + IL64(49))));
    add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
      .bytes_0 = 5798500460539244030ull, .more_0 = (&strlit_0_I643848312006180560_lin4r0h4e)}
    );
    add_2_sysvq0asl((&X60Qdc_9), X60Qdc_8);
    add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
      .bytes_0 = 7022273403329460990ull, .more_0 = (&strlit_0_I12140126203542099302_lin4r0h4e)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_9);
    if  (X60QcanRaise_0) {
      result_5.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_9);
      nimStrDestroy(X60Qdc_8);
      eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
      exc_0_sysvq0asl = X60QexitExc_30;
      return result_5;}
    ;
    nimStrDestroy(X60Qdc_9);
    nimStrDestroy(X60Qdc_8);}
  X60QL_38: ;
  if  (n_0 < IL64(0)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_46 = inv_0_deceqey121(x_2);
      if  (X60Qx_46.fld_0) {
        result_5.fld_0 = X60Qx_46.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_46);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
        exc_0_sysvq0asl = X60QexitExc_31;
        return result_5;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_47 = matrixPower_0_lin4r0h4e(X60Qx_46.fld_1, ((NI64)- n_0));
      if  (X60Qx_47.fld_0) {
        result_5.fld_0 = X60Qx_47.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_47);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_46);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
        exc_0_sysvq0asl = X60QexitExc_32;
        return result_5;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qx_47.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60Qx_47.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(result_5);
      result_5 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_10}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_47);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_46);
      eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
      exc_0_sysvq0asl = X60QexitExc_33;
      return result_5;}}
  ;
  if  (n_0 == IL64(0)) {
    {
      NI64 X60Qx_48 = len_3_I12oavy1_alg6wab0a(s_1);
      NI64* X60Qx_49 = getQ_8_Ii9b88kX60Qbody_0_lin4r0h4e((&s_1), ((NI64)(X60Qx_48 - IL64(1))));
      DType_0_dtyez3dct1 X60Qx_50 = dtype_0_bachjlq201(x_2);
      Backend_0_dis5o5k5u1 X60Qx_51 = backend_1_bachjlq201(x_2);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_52 = eye_1_funtz6gny((*X60Qx_49), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(0), X60Qx_50, X60Qx_51);
      if  (X60Qx_52.fld_0) {
        result_5.fld_0 = X60Qx_52.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_52);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
        exc_0_sysvq0asl = X60QexitExc_34;
        return result_5;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_53 = broadcastTo_1_bachjlq201(X60Qx_52.fld_1, s_1);
      if  (X60Qx_53.fld_0) {
        result_5.fld_0 = X60Qx_53.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_53);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_52);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
        exc_0_sysvq0asl = X60QexitExc_35;
        return result_5;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = copy_0_bachjlq201(X60Qx_53.fld_1);
      if  (X60QcanRaise_1.fld_0) {
        result_5.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_53);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_52);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
        exc_0_sysvq0asl = X60QexitExc_36;
        return result_5;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_5.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_11));
      (*X60Qlhs_11) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_53);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_52);}}
  else {
    {
      if  (n_0 == IL64(1)) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = copy_0_bachjlq201(x_2);
          if  (X60QcanRaise_2.fld_0) {
            result_5.fld_0 = X60QcanRaise_2.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_2);
            eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
            exc_0_sysvq0asl = X60QexitExc_37;
            return result_5;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_5.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_12));
          (*X60Qlhs_12) = X60QcanRaise_2.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_2.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_2);}}
      else {
        {
          if  (n_0 == IL64(3)) {
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_54 = matmul_0_funtz6gny(x_2, x_2);
              if  (X60Qx_54.fld_0) {
                result_5.fld_0 = X60Qx_54.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_54);
                eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
                exc_0_sysvq0asl = X60QexitExc_38;
                return result_5;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = matmul_0_funtz6gny(X60Qx_54.fld_1, x_2);
              if  (X60QcanRaise_3.fld_0) {
                result_5.fld_0 = X60QcanRaise_3.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_3);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_54);
                eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
                exc_0_sysvq0asl = X60QexitExc_39;
                return result_5;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_13 = (&result_5.fld_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_13));
              (*X60Qlhs_13) = X60QcanRaise_3.fld_1;
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_3.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_3);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_54);}}
          else {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* power_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(x_2);
              NI64 left_0 = n_0;
              if  (((NI64)(left_0 % IL64(2))) == IL64(0)) {
                while  (NIM_TRUE) {
                  {
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = matmul_0_funtz6gny(power_0, power_0);
                    if  (X60QcanRaise_4.fld_0) {
                      result_5.fld_0 = X60QcanRaise_4.fld_0;
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_4);
                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(power_0);
                      eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
                      exc_0_sysvq0asl = X60QexitExc_40;
                      return result_5;}
                    ;
                    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(power_0);
                    power_0 = X60QcanRaise_4.fld_1;
                    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_4.fld_1));
                    left_0 = ((NI64)(left_0 / IL64(2)));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_4);}
                  if (!(((NI64)(left_0 % IL64(2))) == IL64(0))) break;}}
              ;
              XC2QXB4Qlx_1: ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_14 = (&result_5.fld_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_14));
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(power_0);
              (*X60Qlhs_14) = X60Qxc_0;
              left_0 = ((NI64)(left_0 / IL64(2)));
              if  (IL64(0) < left_0) {
                while  (NIM_TRUE) {
                  {
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_5 = matmul_0_funtz6gny(power_0, power_0);
                    if  (X60QcanRaise_5.fld_0) {
                      result_5.fld_0 = X60QcanRaise_5.fld_0;
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_5);
                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(power_0);
                      eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
                      exc_0_sysvq0asl = X60QexitExc_41;
                      return result_5;}
                    ;
                    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(power_0);
                    power_0 = X60QcanRaise_5.fld_1;
                    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_5.fld_1));
                    if  (((NI64)(left_0 % IL64(2))) == IL64(1)) {
                      {
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_6 = matmul_0_funtz6gny(result_5.fld_1, power_0);
                        if  (X60QcanRaise_6.fld_0) {
                          result_5.fld_0 = X60QcanRaise_6.fld_0;
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_6);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_5);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(power_0);
                          eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
                          exc_0_sysvq0asl = X60QexitExc_42;
                          return result_5;}
                        ;
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&result_5.fld_1);
                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_15));
                        (*X60Qlhs_15) = X60QcanRaise_6.fld_1;
                        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_6.fld_1));
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_6);}}
                    ;
                    left_0 = ((NI64)(left_0 / IL64(2)));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_5);}
                  if (!(IL64(0) < left_0)) break;}}
              ;
              XC2QXB4Qlx_3: ;
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(power_0);}}
          ;}}
      ;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(s_1);
  exc_0_sysvq0asl = X60QexitExc_43;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm inFloats_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&result_7));
  result_7.fld_0 = IL64(0);
  {
    DType_0_dtyez3dct1 X60Qx_58 = dtype_0_bachjlq201(x_3);
    DKind_0_dtyez3dct1 X60Qx_59 = kind_0_dtyez3dct1(X60Qx_58);
    if  (X60Qx_59 == IL64(3)) {
      {
        goto X60QL_57;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_60 = dtype_0_bachjlq201(x_3);
      DKind_0_dtyez3dct1 X60Qx_61 = kind_0_dtyez3dct1(X60Qx_60);
      if  ((!(X60Qx_61 == IL64(4)))) {
        {
          goto X60QL_56;}}
      ;}
    X60QL_57: ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_7.fld_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_16));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(x_3);
    (*X60Qlhs_16) = X60Qxc_1;}
  goto X60QL_55;
  X60QL_56: ;
  {
    Backend_0_dis5o5k5u1 X60Qx_62 = backend_1_bachjlq201(x_3);
    DType_0_dtyez3dct1 X60Qx_63 = fitted_0_defnmf4di(IL64(10), X60Qx_62);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = astype_0_bachjlq201(x_3, X60Qx_63, NIM_TRUE);
    if  (X60QcanRaise_0.fld_0) {
      result_7.fld_0 = X60QcanRaise_0.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
      exc_0_sysvq0asl = X60QexitExc_44;
      return result_7;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&result_7.fld_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_17));
    (*X60Qlhs_17) = X60QcanRaise_0.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_0.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);}
  X60QL_55: ;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm squares_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_8;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&result_8));
  result_8.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_64 = dtype_0_bachjlq201(x_4);
  NB8 X60Qx_65 = isComplex_0_dtyez3dct1(X60Qx_64);
  if  (X60Qx_65) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_66 = conj_0_funtz6gny(x_4);
      if  (X60Qx_66.fld_0) {
        result_8.fld_0 = X60Qx_66.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_66);
        exc_0_sysvq0asl = X60QexitExc_45;
        return result_8;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_67 = multiply_0_funtz6gny(X60Qx_66.fld_1, x_4);
      if  (X60Qx_67.fld_0) {
        result_8.fld_0 = X60Qx_67.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_67);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_66);
        exc_0_sysvq0asl = X60QexitExc_46;
        return result_8;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = real_0_funtz6gny(X60Qx_67.fld_1);
      if  (X60QcanRaise_0.fld_0) {
        result_8.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_67);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_66);
        exc_0_sysvq0asl = X60QexitExc_47;
        return result_8;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_8.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_18));
      (*X60Qlhs_18) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_67);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_66);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = multiply_0_funtz6gny(x_4, x_4);
      if  (X60QcanRaise_1.fld_0) {
        result_8.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
        exc_0_sysvq0asl = X60QexitExc_48;
        return result_8;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_19 = (&result_8.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_19));
      (*X60Qlhs_19) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);}}
  ;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm largestOf_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, NI64 axis_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_9;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&result_9));
  result_9.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_68 = shape_0_bachjlq201(x_5);
  NI64 X60Qx_69 = ndim_0_funtz6gny(x_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_70 = axisIndex_0_shahzjeb5(axis_1, X60Qx_69);
  if  (X60Qx_70.fld_0) {
    result_9.fld_0 = X60Qx_70.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    exc_0_sysvq0asl = X60QexitExc_49;
    return result_9;}
  ;
  NI64* X60Qx_71 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_68), X60Qx_70.fld_1);
  if  ((*X60Qx_71) == IL64(0)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = sum_1_funtz6gny(x_5, axis_1, NIM_FALSE);
      if  (X60QcanRaise_0.fld_0) {
        result_9.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
        exc_0_sysvq0asl = X60QexitExc_50;
        return result_9;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_20 = (&result_9.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_20));
      (*X60Qlhs_20) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = max_1_funtz6gny(x_5, axis_1, NIM_FALSE);
      if  (X60QcanRaise_1.fld_0) {
        result_9.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
        exc_0_sysvq0asl = X60QexitExc_51;
        return result_9;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_21 = (&result_9.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_21));
      (*X60Qlhs_21) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
  exc_0_sysvq0asl = X60QexitExc_52;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm normAlong_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NI64 axis_2, NF64 ord_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_10;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&result_10));
  result_10.fld_0 = IL64(0);
  if  (ord_0 == 2.0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_72 = squares_0_lin4r0h4e(x_6);
      if  (X60Qx_72.fld_0) {
        result_10.fld_0 = X60Qx_72.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_72);
        exc_0_sysvq0asl = X60QexitExc_53;
        return result_10;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_73 = sum_1_funtz6gny(X60Qx_72.fld_1, axis_2, NIM_FALSE);
      if  (X60Qx_73.fld_0) {
        result_10.fld_0 = X60Qx_73.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_73);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_72);
        exc_0_sysvq0asl = X60QexitExc_54;
        return result_10;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = sqrt_0_funtz6gny(X60Qx_73.fld_1);
      if  (X60QcanRaise_0.fld_0) {
        result_10.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_73);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_72);
        exc_0_sysvq0asl = X60QexitExc_55;
        return result_10;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&result_10.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_22));
      (*X60Qlhs_22) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_73);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_72);}}
  else {
    {
      if  (ord_0 == 1.0) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_74 = abs_0_funtz6gny(x_6);
          if  (X60Qx_74.fld_0) {
            result_10.fld_0 = X60Qx_74.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_74);
            exc_0_sysvq0asl = X60QexitExc_56;
            return result_10;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = sum_1_funtz6gny(X60Qx_74.fld_1, axis_2, NIM_FALSE);
          if  (X60QcanRaise_1.fld_0) {
            result_10.fld_0 = X60QcanRaise_1.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_74);
            exc_0_sysvq0asl = X60QexitExc_57;
            return result_10;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_23 = (&result_10.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_23));
          (*X60Qlhs_23) = X60QcanRaise_1.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_1.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_74);}}
      else {
        {
          if  (ord_0 == INF) {
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_75 = abs_0_funtz6gny(x_6);
              if  (X60Qx_75.fld_0) {
                result_10.fld_0 = X60Qx_75.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_75);
                exc_0_sysvq0asl = X60QexitExc_58;
                return result_10;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = largestOf_0_lin4r0h4e(X60Qx_75.fld_1, axis_2);
              if  (X60QcanRaise_2.fld_0) {
                result_10.fld_0 = X60QcanRaise_2.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_2);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_75);
                exc_0_sysvq0asl = X60QexitExc_59;
                return result_10;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_10.fld_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_24));
              (*X60Qlhs_24) = X60QcanRaise_2.fld_1;
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_2.fld_1));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_2);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_75);}}
          else {
            {
              if  (ord_0 == ((NF64)- INF)) {
                {
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_76 = abs_0_funtz6gny(x_6);
                  if  (X60Qx_76.fld_0) {
                    result_10.fld_0 = X60Qx_76.fld_0;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_76);
                    exc_0_sysvq0asl = X60QexitExc_60;
                    return result_10;}
                  ;
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = min_1_funtz6gny(X60Qx_76.fld_1, axis_2, NIM_FALSE);
                  if  (X60QcanRaise_3.fld_0) {
                    result_10.fld_0 = X60QcanRaise_3.fld_0;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_3);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_76);
                    exc_0_sysvq0asl = X60QexitExc_61;
                    return result_10;}
                  ;
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_25 = (&result_10.fld_1);
                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_25));
                  (*X60Qlhs_25) = X60QcanRaise_3.fld_1;
                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_3.fld_1));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_3);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_76);}}
              else {
                {
                  if  (ord_0 == 0.0) {
                    {
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_77 = zerosLike_0_funtz6gny(x_6);
                      if  (X60Qx_77.fld_0) {
                        result_10.fld_0 = X60Qx_77.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_77);
                        exc_0_sysvq0asl = X60QexitExc_62;
                        return result_10;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_78 = notEqual_0_funtz6gny(x_6, X60Qx_77.fld_1);
                      if  (X60Qx_78.fld_0) {
                        result_10.fld_0 = X60Qx_78.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_78);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_77);
                        exc_0_sysvq0asl = X60QexitExc_63;
                        return result_10;}
                      ;
                      DType_0_dtyez3dct1 X60Qx_79 = dtype_0_bachjlq201(x_6);
                      DType_0_dtyez3dct1 X60Qx_80 = realDType_0_dtyez3dct1(X60Qx_79);
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_81 = astype_0_bachjlq201(X60Qx_78.fld_1, X60Qx_80, NIM_TRUE);
                      if  (X60Qx_81.fld_0) {
                        result_10.fld_0 = X60Qx_81.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_81);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_78);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_77);
                        exc_0_sysvq0asl = X60QexitExc_64;
                        return result_10;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = sum_1_funtz6gny(X60Qx_81.fld_1, axis_2, NIM_FALSE);
                      if  (X60QcanRaise_4.fld_0) {
                        result_10.fld_0 = X60QcanRaise_4.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_4);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_81);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_78);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_77);
                        exc_0_sysvq0asl = X60QexitExc_65;
                        return result_10;}
                      ;
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_26 = (&result_10.fld_1);
                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_26));
                      (*X60Qlhs_26) = X60QcanRaise_4.fld_1;
                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_4.fld_1));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_4);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_81);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_78);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_77);}}
                  else {
                    {
                      DType_0_dtyez3dct1 X60Qx_82 = dtype_0_bachjlq201(x_6);
                      DType_0_dtyez3dct1 X60Qx_83 = realDType_0_dtyez3dct1(X60Qx_82);
                      Backend_0_dis5o5k5u1 X60Qx_84 = backend_1_bachjlq201(x_6);
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm p_0 = asarray_4_funtz6gny(ord_0, X60Qx_83, X60Qx_84);
                      if  (p_0.fld_0) {
                        result_10.fld_0 = p_0.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(p_0);
                        exc_0_sysvq0asl = X60QexitExc_66;
                        return result_10;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_85 = abs_0_funtz6gny(x_6);
                      if  (X60Qx_85.fld_0) {
                        result_10.fld_0 = X60Qx_85.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_85);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(p_0);
                        exc_0_sysvq0asl = X60QexitExc_67;
                        return result_10;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_86 = pow_0_funtz6gny(X60Qx_85.fld_1, p_0.fld_1);
                      if  (X60Qx_86.fld_0) {
                        result_10.fld_0 = X60Qx_86.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_86);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_85);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(p_0);
                        exc_0_sysvq0asl = X60QexitExc_68;
                        return result_10;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_87 = sum_1_funtz6gny(X60Qx_86.fld_1, axis_2, NIM_FALSE);
                      if  (X60Qx_87.fld_0) {
                        result_10.fld_0 = X60Qx_87.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_87);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_86);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_85);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(p_0);
                        exc_0_sysvq0asl = X60QexitExc_69;
                        return result_10;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_88 = reciprocal_0_funtz6gny(p_0.fld_1);
                      if  (X60Qx_88.fld_0) {
                        result_10.fld_0 = X60Qx_88.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_88);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_87);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_86);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_85);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(p_0);
                        exc_0_sysvq0asl = X60QexitExc_70;
                        return result_10;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_5 = pow_0_funtz6gny(X60Qx_87.fld_1, X60Qx_88.fld_1);
                      if  (X60QcanRaise_5.fld_0) {
                        result_10.fld_0 = X60QcanRaise_5.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_5);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_88);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_87);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_86);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_85);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(p_0);
                        exc_0_sysvq0asl = X60QexitExc_71;
                        return result_10;}
                      ;
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_27 = (&result_10.fld_1);
                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_27));
                      (*X60Qlhs_27) = X60QcanRaise_5.fld_1;
                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_5.fld_1));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_5);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_88);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_87);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_86);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_85);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(p_0);}}
                  ;}}
              ;}}
          ;}}
      ;}}
  ;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm vectorNorm_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7, NF64 ord_1, NB8 keepdims_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_11;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_372 = (&(*(&result_11)).fld_1);
        {
          (*destX60Qh_372) = NIM_NIL;
          returnLabelX60Qh_373: ;}}
      returnLabelX60Qh_371: ;}}
  result_11.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_89 = inFloats_0_lin4r0h4e(x_7);
  if  (X60Qx_89.fld_0) {
    result_11.fld_0 = X60Qx_89.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_376 = X60Qx_89.fld_1;
          {
            if  (destX60Qh_376) {
              NB8 X60QxX60Qh_377 = arcDec_0_sysvq0asl((&(*destX60Qh_376).r_00));
              if  (X60QxX60Qh_377) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_376).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_376);}
              ;}
            ;
            returnLabelX60Qh_378: ;}}
        returnLabelX60Qh_375: ;}}
    exc_0_sysvq0asl = X60QexitExc_72;
    return result_11;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_90 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(-1)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_91 = reshape_1_bachjlq201(X60Qx_89.fld_1, X60Qx_90);
  if  (X60Qx_91.fld_0) {
    result_11.fld_0 = X60Qx_91.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_381 = X60Qx_91.fld_1;
          {
            if  (destX60Qh_381) {
              NB8 X60QxX60Qh_382 = arcDec_0_sysvq0asl((&(*destX60Qh_381).r_00));
              if  (X60QxX60Qh_382) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_381).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_381);}
              ;}
            ;
            returnLabelX60Qh_383: ;}}
        returnLabelX60Qh_380: ;}}
    {
      {
        if  ((!(X60Qx_90.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_385 = IL64(0);
            XC2QXB4QlxX60Qh_386: ;
            NB8 fencedX60Qh_387;
            {
              {
                fencedX60Qh_387 = NIM_FALSE;
                returnLabelX60Qh_390: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_90.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_387);}}
        ;
        returnLabelX60Qh_388: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_393 = X60Qx_89.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_73;
    return result_11;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = normAlong_0_lin4r0h4e(X60Qx_91.fld_1, IL64(0), ord_1);
  if  (X60QcanRaise_0.fld_0) {
    result_11.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_398 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_403 = X60Qx_91.fld_1;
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
        if  ((!(X60Qx_90.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_407 = IL64(0);
            XC2QXB4QlxX60Qh_408: ;
            NB8 fencedX60Qh_409;
            {
              {
                fencedX60Qh_409 = NIM_FALSE;
                returnLabelX60Qh_412: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_90.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_409);}}
        ;
        returnLabelX60Qh_410: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_415 = X60Qx_89.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_74;
    return result_11;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&result_11.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_418 = (*X60Qlhs_28);
    {
      if  (destX60Qh_418) {
        NB8 X60QxX60Qh_419 = arcDec_0_sysvq0asl((&(*destX60Qh_418).r_00));
        if  (X60QxX60Qh_419) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_418).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_418);}
        ;}
      ;
      returnLabelX60Qh_420: ;}}
  (*X60Qlhs_28) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_421 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_421) = NIM_NIL;
      returnLabelX60Qh_422: ;}}
  if  (keepdims_0) {
    {
      seq_0_Iotb7mc_alg6wab0a ones_0;
      {
        {
          ones_0 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_428: ;}}
      NI64 X60Qx_92;
      {
        {
          X60Qx_92 = ones_0.len_0;
          returnLabelX60Qh_438: ;}}
      NI64 X60Qx_93 = ndim_0_funtz6gny(x_7);
      if  (X60Qx_92 < X60Qx_93) {
        while  (NIM_TRUE) {
          {
            {
              {
                NB8 fencedX60Qh_441;
                {
                  {
                    fencedX60Qh_441 = NIM_FALSE;
                    returnLabelX60Qh_450: ;}}
                NI64 LX60Qh_442 = (*(&ones_0)).len_0;
                {
                  NI64 X60QxX60Qh_443;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_451 = (*(&ones_0));
                    {
                      if  ((!(sX60Qh_451.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_454 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_451.data_0)));
                          X60QxX60Qh_443 = X60QxX60Qh_454;}}
                      else {
                        {
                          X60QxX60Qh_443 = IL64(0);}}
                      ;
                      returnLabelX60Qh_455: ;}}
                  if  ((!(X60QxX60Qh_443 < ((NI64)(((NI64)(LX60Qh_442 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_445;}
                  ;
                  {
                    NB8 X60QxX60Qh_444;
                    {
                      {
                        NI64 X60QxX60Qh_459;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_466 = (*(&ones_0));
                          {
                            if  ((!(sX60Qh_466.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_469 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_466.data_0)));
                                X60QxX60Qh_459 = X60QxX60Qh_469;}}
                            else {
                              {
                                X60QxX60Qh_459 = IL64(0);}}
                            ;
                            returnLabelX60Qh_470: ;}}
                        NI64 oldCapX60Qh_460 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_459, sizeof(NI64)));
                        NI64 newCapX60Qh_461 = recalcCap_0_sysvq0asl(oldCapX60Qh_460, IL64(1));
                        NI64 memSizeX60Qh_462;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_473;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_461, sizeof(NI64), &X60QconstRefTempX60Qh_473);
                            memSizeX60Qh_462 = X60QconstRefTempX60Qh_473;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_475;}
                            ;
                            XC2QXB4QczX60Qh_474: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_461))) {
                              goto XC2QXB4QceX60Qh_476;}
                            ;
                            XC2QXB4QctX60Qh_475: ;
                            {
                              memSizeX60Qh_462 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_476: ;
                            returnLabelX60Qh_477: ;}}
                        void* X60QxX60Qh_463 = realloc_1_sysvq0asl(((void*)((void*)(*(&ones_0)).data_0)), memSizeX60Qh_462);
                        NI64* pX60Qh_464 = ((NI64*)X60QxX60Qh_463);
                        if  (pX60Qh_464 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_462);
                          X60QxX60Qh_444 = NIM_FALSE;}
                        else {
                          (*(&ones_0)).data_0 = pX60Qh_464;
                          X60QxX60Qh_444 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_465: ;}}
                    if  (X60QxX60Qh_444) {
                      goto X60QLX60Qh_445;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_441);}
                goto X60QLX60Qh_447;
                X60QLX60Qh_445: ;
                {
                  (*(&ones_0)).data_0[LX60Qh_442] = IL64(1);
                  NI64* X60QdesugarX60Qh_446 = (&(*(&ones_0)).len_0);
                  (*X60QdesugarX60Qh_446) = ((NI64)((*X60QdesugarX60Qh_446) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_441);}
                X60QLX60Qh_447: ;
                returnLabelX60Qh_448: ;}}}
          {
            {
              X60Qx_92 = ones_0.len_0;
              returnLabelX60Qh_480: ;}}
          X60Qx_93 = ndim_0_funtz6gny(x_7);
          if (!(X60Qx_92 < X60Qx_93)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = reshape_1_bachjlq201(result_11.fld_1, ones_0);
      if  (X60QcanRaise_1.fld_0) {
        result_11.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(ones_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_91);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_90);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_89);
        exc_0_sysvq0asl = X60QexitExc_75;
        return result_11;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_29 = (&result_11.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_29));
      (*X60Qlhs_29) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
      eQdestroy_1_Iez2nr5_alg6wab0a(ones_0);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_91);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_90);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_89);
  exc_0_sysvq0asl = X60QexitExc_76;
  return result_11;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm vectorNorm_1_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_8, NI64 axis_3, NF64 ord_2, NB8 keepdims_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_12;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_483 = (&(*(&result_12)).fld_1);
        {
          (*destX60Qh_483) = NIM_NIL;
          returnLabelX60Qh_484: ;}}
      returnLabelX60Qh_482: ;}}
  result_12.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_94 = inFloats_0_lin4r0h4e(x_8);
  if  (X60Qx_94.fld_0) {
    result_12.fld_0 = X60Qx_94.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_487 = X60Qx_94.fld_1;
          {
            if  (destX60Qh_487) {
              NB8 X60QxX60Qh_488 = arcDec_0_sysvq0asl((&(*destX60Qh_487).r_00));
              if  (X60QxX60Qh_488) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_487).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_487);}
              ;}
            ;
            returnLabelX60Qh_489: ;}}
        returnLabelX60Qh_486: ;}}
    exc_0_sysvq0asl = X60QexitExc_77;
    return result_12;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = normAlong_0_lin4r0h4e(X60Qx_94.fld_1, axis_3, ord_2);
  if  (X60QcanRaise_0.fld_0) {
    result_12.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_492 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_492) {
              NB8 X60QxX60Qh_493 = arcDec_0_sysvq0asl((&(*destX60Qh_492).r_00));
              if  (X60QxX60Qh_493) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_492).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_492);}
              ;}
            ;
            returnLabelX60Qh_494: ;}}
        returnLabelX60Qh_491: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_497 = X60Qx_94.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_78;
    return result_12;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_12.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_500 = (*X60Qlhs_30);
    {
      if  (destX60Qh_500) {
        NB8 X60QxX60Qh_501 = arcDec_0_sysvq0asl((&(*destX60Qh_500).r_00));
        if  (X60QxX60Qh_501) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_500).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_500);}
        ;}
      ;
      returnLabelX60Qh_502: ;}}
  (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_503 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_503) = NIM_NIL;
      returnLabelX60Qh_504: ;}}
  if  (keepdims_1) {
    {
      NI64 X60Qx_95 = ndim_0_funtz6gny(x_8);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_96 = axisIndex_0_shahzjeb5(axis_3, X60Qx_95);
      if  (X60Qx_96.fld_0) {
        result_12.fld_0 = X60Qx_96.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_507 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_507) {
                  NB8 X60QxX60Qh_508 = arcDec_0_sysvq0asl((&(*destX60Qh_507).r_00));
                  if  (X60QxX60Qh_508) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_507).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_507);}
                  ;}
                ;
                returnLabelX60Qh_509: ;}}
            returnLabelX60Qh_506: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_512 = X60Qx_94.fld_1;
              {
                if  (destX60Qh_512) {
                  NB8 X60QxX60Qh_513 = arcDec_0_sysvq0asl((&(*destX60Qh_512).r_00));
                  if  (X60QxX60Qh_513) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_512).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_512);}
                  ;}
                ;
                returnLabelX60Qh_514: ;}}
            returnLabelX60Qh_511: ;}}
        exc_0_sysvq0asl = X60QexitExc_79;
        return result_12;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = expandDims_0_funtz6gny(result_12.fld_1, X60Qx_96.fld_1);
      if  (X60QcanRaise_1.fld_0) {
        result_12.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_517 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_517) {
                  NB8 X60QxX60Qh_518 = arcDec_0_sysvq0asl((&(*destX60Qh_517).r_00));
                  if  (X60QxX60Qh_518) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_517).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_517);}
                  ;}
                ;
                returnLabelX60Qh_519: ;}}
            returnLabelX60Qh_516: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_522 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_522) {
                  NB8 X60QxX60Qh_523 = arcDec_0_sysvq0asl((&(*destX60Qh_522).r_00));
                  if  (X60QxX60Qh_523) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_522).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_522);}
                  ;}
                ;
                returnLabelX60Qh_524: ;}}
            returnLabelX60Qh_521: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_527 = X60Qx_94.fld_1;
              {
                if  (destX60Qh_527) {
                  NB8 X60QxX60Qh_528 = arcDec_0_sysvq0asl((&(*destX60Qh_527).r_00));
                  if  (X60QxX60Qh_528) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_527).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_527);}
                  ;}
                ;
                returnLabelX60Qh_529: ;}}
            returnLabelX60Qh_526: ;}}
        exc_0_sysvq0asl = X60QexitExc_80;
        return result_12;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_31 = (&result_12.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_530 = (*X60Qlhs_31);
        {
          if  (destX60Qh_530) {
            NB8 X60QxX60Qh_531 = arcDec_0_sysvq0asl((&(*destX60Qh_530).r_00));
            if  (X60QxX60Qh_531) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_530).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_530);}
            ;}
          ;
          returnLabelX60Qh_532: ;}}
      (*X60Qlhs_31) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_533 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_533) = NIM_NIL;
          returnLabelX60Qh_534: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_537 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_537) {
                NB8 X60QxX60Qh_538 = arcDec_0_sysvq0asl((&(*destX60Qh_537).r_00));
                if  (X60QxX60Qh_538) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_537).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_537);}
                ;}
              ;
              returnLabelX60Qh_539: ;}}
          returnLabelX60Qh_536: ;}}}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_542 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_542) {
            NB8 X60QxX60Qh_543 = arcDec_0_sysvq0asl((&(*destX60Qh_542).r_00));
            if  (X60QxX60Qh_543) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_542).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_542);}
            ;}
          ;
          returnLabelX60Qh_544: ;}}
      returnLabelX60Qh_541: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_547 = X60Qx_94.fld_1;
        {
          if  (destX60Qh_547) {
            NB8 X60QxX60Qh_548 = arcDec_0_sysvq0asl((&(*destX60Qh_547).r_00));
            if  (X60QxX60Qh_548) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_547).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_547);}
            ;}
          ;
          returnLabelX60Qh_549: ;}}
      returnLabelX60Qh_546: ;}}
  exc_0_sysvq0asl = X60QexitExc_81;
  return result_12;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm vectorNorm_2_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_9, seq_0_Iotb7mc_alg6wab0a axis_4, NF64 ord_3, NB8 keepdims_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_13;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_552 = (&(*(&result_13)).fld_1);
        {
          (*destX60Qh_552) = NIM_NIL;
          returnLabelX60Qh_553: ;}}
      returnLabelX60Qh_551: ;}}
  result_13.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a s_4 = shape_0_bachjlq201(x_9);
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_97;
  {
    {
      NI64* X60QxX60Qh_556;
      {
        {
          X60QxX60Qh_556 = (*(&axis_4)).data_0;
          returnLabelX60Qh_560: ;}}
      X60Qx_97 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_556, .len_0 = (*(&axis_4)).len_0}
      ;
      returnLabelX60Qh_557: ;}}
  NI64 X60Qx_98;
  {
    {
      X60Qx_98 = s_4.len_0;
      returnLabelX60Qh_563: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 folded_0 = axesOf_0_shahzjeb5(X60Qx_97, X60Qx_98);
  if  (folded_0.fld_0) {
    result_13.fld_0 = folded_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroy_1_I7a20g9_con0ljxz8(folded_0.fld_1);
        returnLabelX60Qh_565: ;}}
    {
      {
        if  ((!(s_4.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_567 = IL64(0);
            XC2QXB4QlxX60Qh_568: ;
            NB8 fencedX60Qh_569;
            {
              {
                fencedX60Qh_569 = NIM_FALSE;
                returnLabelX60Qh_572: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)s_4.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_569);}}
        ;
        returnLabelX60Qh_570: ;}}
    exc_0_sysvq0asl = X60QexitExc_82;
    return result_13;}
  ;
  seq_0_Iotb7mc_alg6wab0a order_0;
  {
    {
      order_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_578: ;}}
  NI64 length_0 = IL64(1);
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_99;
  {
    {
      NI64* X60QxX60Qh_588;
      {
        {
          X60QxX60Qh_588 = (*(&axis_4)).data_0;
          returnLabelX60Qh_592: ;}}
      X60Qx_99 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_588, .len_0 = (*(&axis_4)).len_0}
      ;
      returnLabelX60Qh_589: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = X60Qx_99.len_0;
        returnLabelX60Qh_595: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_2;
          {
            {
              X60Qii_2 = (&X60Qx_99.a_0[X60Qii_0]);
              returnLabelX60Qh_599: ;}}
          {
            NI64 X60Qii_4;
            {
              {
                X60Qii_4 = s_4.len_0;
                returnLabelX60Qh_602: ;}}
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_5 = axisIndex_0_shahzjeb5((*X60Qii_2), X60Qii_4);
            if  (X60Qii_5.fld_0) {
              result_13.fld_0 = X60Qii_5.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  if  ((!(order_0.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_604 = IL64(0);
                      XC2QXB4QlxX60Qh_605: ;
                      NB8 fencedX60Qh_606;
                      {
                        {
                          fencedX60Qh_606 = NIM_FALSE;
                          returnLabelX60Qh_609: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)order_0.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_606);}}
                  ;
                  returnLabelX60Qh_607: ;}}
              {
                {
                  eQdestroy_1_I7a20g9_con0ljxz8(folded_0.fld_1);
                  returnLabelX60Qh_611: ;}}
              {
                {
                  if  ((!(s_4.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_613 = IL64(0);
                      XC2QXB4QlxX60Qh_614: ;
                      NB8 fencedX60Qh_615;
                      {
                        {
                          fencedX60Qh_615 = NIM_FALSE;
                          returnLabelX60Qh_618: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)s_4.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_615);}}
                  ;
                  returnLabelX60Qh_616: ;}}
              exc_0_sysvq0asl = X60QexitExc_83;
              return result_13;}
            ;
            {
              NI64 elemX60Qh_620 = X60Qii_5.fld_1;
              {
                NB8 fencedX60Qh_621;
                {
                  {
                    fencedX60Qh_621 = NIM_FALSE;
                    returnLabelX60Qh_630: ;}}
                NI64 LX60Qh_622 = (*(&order_0)).len_0;
                {
                  NI64 X60QxX60Qh_623;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_631 = (*(&order_0));
                    {
                      if  ((!(sX60Qh_631.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_634 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_631.data_0)));
                          X60QxX60Qh_623 = X60QxX60Qh_634;}}
                      else {
                        {
                          X60QxX60Qh_623 = IL64(0);}}
                      ;
                      returnLabelX60Qh_635: ;}}
                  if  ((!(X60QxX60Qh_623 < ((NI64)(((NI64)(LX60Qh_622 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_625;}
                  ;
                  {
                    NB8 X60QxX60Qh_624;
                    {
                      {
                        NI64 X60QxX60Qh_639;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_646 = (*(&order_0));
                          {
                            if  ((!(sX60Qh_646.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_649 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_646.data_0)));
                                X60QxX60Qh_639 = X60QxX60Qh_649;}}
                            else {
                              {
                                X60QxX60Qh_639 = IL64(0);}}
                            ;
                            returnLabelX60Qh_650: ;}}
                        NI64 oldCapX60Qh_640 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_639, sizeof(NI64)));
                        NI64 newCapX60Qh_641 = recalcCap_0_sysvq0asl(oldCapX60Qh_640, IL64(1));
                        NI64 memSizeX60Qh_642;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_653;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_641, sizeof(NI64), &X60QconstRefTempX60Qh_653);
                            memSizeX60Qh_642 = X60QconstRefTempX60Qh_653;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_655;}
                            ;
                            XC2QXB4QczX60Qh_654: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_641))) {
                              goto XC2QXB4QceX60Qh_656;}
                            ;
                            XC2QXB4QctX60Qh_655: ;
                            {
                              memSizeX60Qh_642 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_656: ;
                            returnLabelX60Qh_657: ;}}
                        void* X60QxX60Qh_643 = realloc_1_sysvq0asl(((void*)((void*)(*(&order_0)).data_0)), memSizeX60Qh_642);
                        NI64* pX60Qh_644 = ((NI64*)X60QxX60Qh_643);
                        if  (pX60Qh_644 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_642);
                          X60QxX60Qh_624 = NIM_FALSE;}
                        else {
                          (*(&order_0)).data_0 = pX60Qh_644;
                          X60QxX60Qh_624 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_645: ;}}
                    if  (X60QxX60Qh_624) {
                      goto X60QLX60Qh_625;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_621);}
                goto X60QLX60Qh_627;
                X60QLX60Qh_625: ;
                {
                  (*(&order_0)).data_0[LX60Qh_622] = elemX60Qh_620;
                  NI64* X60QdesugarX60Qh_626 = (&(*(&order_0)).len_0);
                  (*X60QdesugarX60Qh_626) = ((NI64)((*X60QdesugarX60Qh_626) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_621);}
                X60QLX60Qh_627: ;
                returnLabelX60Qh_628: ;}}
            NI64* X60Qii_6;
            {
              NI64 iX60Qh_659 = X60Qii_5.fld_1;
              {
                if  ((!(iX60Qh_659 < (*(&s_4)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_659))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                X60Qii_6 = getQ_8_Ii9b88kX60Qbody_0_lin4r0h4e((&(*(&s_4))), iX60Qh_659);
                returnLabelX60Qh_661: ;}}
            length_0 = ((NI64)(length_0 * (*X60Qii_6)));}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = X60Qx_99.len_0;
            returnLabelX60Qh_664: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  seq_0_Iotb7mc_alg6wab0a target_0 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      length_0}}
  );
  NI64 k_1 = IL64(0);
  NI64 X60Qx_102 = len_3_I12oavy1_alg6wab0a(s_4);
  if  (k_1 < X60Qx_102) {
    while  (NIM_TRUE) {
      {
        NB8* X60Qx_103 = getQ_8_Ist65uy_cpuy20tdr1((&folded_0.fld_1), k_1);
        if  ((!(*X60Qx_103))) {
          {
            add_0_I8fahwb_ask5c81m5((&order_0), k_1);
            NI64* X60Qx_104 = getQ_8_Ii9b88kX60Qbody_0_lin4r0h4e((&s_4), k_1);
            add_0_I8fahwb_ask5c81m5((&target_0), (*X60Qx_104));}}
        ;
        k_1 = ((NI64)(k_1 + IL64(1)));}
      X60Qx_102 = len_3_I12oavy1_alg6wab0a(s_4);
      if (!(k_1 < X60Qx_102)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_105 = inFloats_0_lin4r0h4e(x_9);
  if  (X60Qx_105.fld_0) {
    result_13.fld_0 = X60Qx_105.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_105);
    eQdestroy_1_Iez2nr5_alg6wab0a(target_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_lin4r0h4e(folded_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
    exc_0_sysvq0asl = X60QexitExc_84;
    return result_13;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_106 = permuteDims_1_bachjlq201(X60Qx_105.fld_1, order_0);
  if  (X60Qx_106.fld_0) {
    result_13.fld_0 = X60Qx_106.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_106);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_105);
    eQdestroy_1_Iez2nr5_alg6wab0a(target_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_lin4r0h4e(folded_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
    exc_0_sysvq0asl = X60QexitExc_85;
    return result_13;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_107 = reshape_1_bachjlq201(X60Qx_106.fld_1, target_0);
  if  (X60Qx_107.fld_0) {
    result_13.fld_0 = X60Qx_107.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_107);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_106);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_105);
    eQdestroy_1_Iez2nr5_alg6wab0a(target_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_lin4r0h4e(folded_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
    exc_0_sysvq0asl = X60QexitExc_86;
    return result_13;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = normAlong_0_lin4r0h4e(X60Qx_107.fld_1, IL64(0), ord_3);
  if  (X60QcanRaise_0.fld_0) {
    result_13.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_107);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_106);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_105);
    eQdestroy_1_Iez2nr5_alg6wab0a(target_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_lin4r0h4e(folded_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
    exc_0_sysvq0asl = X60QexitExc_87;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_13.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_32));
  (*X60Qlhs_32) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_0.fld_1));
  if  (keepdims_2) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_108 = reducedShape_0_shahzjeb5(s_4, folded_0.fld_1, NIM_TRUE);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = reshape_1_bachjlq201(result_13.fld_1, X60Qx_108);
      if  (X60QcanRaise_1.fld_0) {
        result_13.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_107);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_106);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_105);
        eQdestroy_1_Iez2nr5_alg6wab0a(target_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(order_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_lin4r0h4e(folded_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
        exc_0_sysvq0asl = X60QexitExc_88;
        return result_13;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_33 = (&result_13.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_33));
      (*X60Qlhs_33) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_1);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_108);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_107);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_106);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_105);
  eQdestroy_1_Iez2nr5_alg6wab0a(target_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(order_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_lin4r0h4e(folded_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
  exc_0_sysvq0asl = X60QexitExc_89;
  return result_13;}
ErrorCode_0_sysvq0asl tablesOnly_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_10){
  NI64 X60Qx_109 = ndim_0_funtz6gny(x_10);
  if  (X60Qx_109 < IL64(2)) {
    {
      NI64 X60Qx_110 = ndim_0_funtz6gny(x_10);
      string_0_sysvq0asl X60Qdc_10 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_110);
      NI64 X60Qx_111 = len_4_sysvq0asl(X60Qdc_10);
      string_0_sysvq0asl X60Qdc_11 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_111 + IL64(79))));
      add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
        .bytes_0 = 5654385272463388158ull, .more_0 = (&strlit_0_I10997140491838371831_lin4r0h4e)}
      );
      add_2_sysvq0asl((&X60Qdc_11), X60Qdc_10);
      add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
        .bytes_0 = 2322295437511434494ull, .more_0 = (&strlit_0_I14468553244410990605_lin4r0h4e)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_11);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_11);
        nimStrDestroy(X60Qdc_10);
        exc_0_sysvq0asl = X60QexitExc_90;
        return X60QcanRaise_0;}
      ;
      nimStrDestroy(X60Qdc_11);
      nimStrDestroy(X60Qdc_10);}}
  ;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixNorm_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_11, string_0_sysvq0asl ord_4, NB8 keepdims_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_15;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_667 = (&(*(&result_15)).fld_1);
        {
          (*destX60Qh_667) = NIM_NIL;
          returnLabelX60Qh_668: ;}}
      returnLabelX60Qh_666: ;}}
  result_15.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = tablesOnly_0_lin4r0h4e(x_11);
  if  (X60QcanRaise_0) {
    result_15.fld_0 = X60QcanRaise_0;
    return result_15;}
  ;
  NB8 X60Qx_112 = eqQ_21_sysvq0asl(ord_4, (string_0_sysvq0asl){
    .bytes_0 = 1668640259ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_112) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_113 = svdvals_0_deceqey121(x_11);
      if  (X60Qx_113.fld_0) {
        result_15.fld_0 = X60Qx_113.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_671 = X60Qx_113.fld_1;
              {
                if  (destX60Qh_671) {
                  NB8 X60QxX60Qh_672 = arcDec_0_sysvq0asl((&(*destX60Qh_671).r_00));
                  if  (X60QxX60Qh_672) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_671).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_671);}
                  ;}
                ;
                returnLabelX60Qh_673: ;}}
            returnLabelX60Qh_670: ;}}
        exc_0_sysvq0asl = X60QexitExc_91;
        return result_15;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = sum_1_funtz6gny(X60Qx_113.fld_1, IL64(-1), NIM_FALSE);
      if  (X60QcanRaise_1.fld_0) {
        result_15.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_676 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_676) {
                  NB8 X60QxX60Qh_677 = arcDec_0_sysvq0asl((&(*destX60Qh_676).r_00));
                  if  (X60QxX60Qh_677) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_676).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_676);}
                  ;}
                ;
                returnLabelX60Qh_678: ;}}
            returnLabelX60Qh_675: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_681 = X60Qx_113.fld_1;
              {
                if  (destX60Qh_681) {
                  NB8 X60QxX60Qh_682 = arcDec_0_sysvq0asl((&(*destX60Qh_681).r_00));
                  if  (X60QxX60Qh_682) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_681).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_681);}
                  ;}
                ;
                returnLabelX60Qh_683: ;}}
            returnLabelX60Qh_680: ;}}
        exc_0_sysvq0asl = X60QexitExc_92;
        return result_15;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_15.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_684 = (*X60Qlhs_34);
        {
          if  (destX60Qh_684) {
            NB8 X60QxX60Qh_685 = arcDec_0_sysvq0asl((&(*destX60Qh_684).r_00));
            if  (X60QxX60Qh_685) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_684).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_684);}
            ;}
          ;
          returnLabelX60Qh_686: ;}}
      (*X60Qlhs_34) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_687 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_687) = NIM_NIL;
          returnLabelX60Qh_688: ;}}
      if  (keepdims_3) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_114 = expandDims_0_funtz6gny(result_15.fld_1, IL64(-1));
          if  (X60Qx_114.fld_0) {
            result_15.fld_0 = X60Qx_114.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_691 = X60Qx_114.fld_1;
                  {
                    if  (destX60Qh_691) {
                      NB8 X60QxX60Qh_692 = arcDec_0_sysvq0asl((&(*destX60Qh_691).r_00));
                      if  (X60QxX60Qh_692) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_691).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_691);}
                      ;}
                    ;
                    returnLabelX60Qh_693: ;}}
                returnLabelX60Qh_690: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_696 = X60QcanRaise_1.fld_1;
                  {
                    if  (destX60Qh_696) {
                      NB8 X60QxX60Qh_697 = arcDec_0_sysvq0asl((&(*destX60Qh_696).r_00));
                      if  (X60QxX60Qh_697) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_696).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_696);}
                      ;}
                    ;
                    returnLabelX60Qh_698: ;}}
                returnLabelX60Qh_695: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_701 = X60Qx_113.fld_1;
                  {
                    if  (destX60Qh_701) {
                      NB8 X60QxX60Qh_702 = arcDec_0_sysvq0asl((&(*destX60Qh_701).r_00));
                      if  (X60QxX60Qh_702) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_701).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_701);}
                      ;}
                    ;
                    returnLabelX60Qh_703: ;}}
                returnLabelX60Qh_700: ;}}
            exc_0_sysvq0asl = X60QexitExc_93;
            return result_15;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = expandDims_0_funtz6gny(X60Qx_114.fld_1, IL64(-1));
          if  (X60QcanRaise_2.fld_0) {
            result_15.fld_0 = X60QcanRaise_2.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_706 = X60QcanRaise_2.fld_1;
                  {
                    if  (destX60Qh_706) {
                      NB8 X60QxX60Qh_707 = arcDec_0_sysvq0asl((&(*destX60Qh_706).r_00));
                      if  (X60QxX60Qh_707) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_706).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_706);}
                      ;}
                    ;
                    returnLabelX60Qh_708: ;}}
                returnLabelX60Qh_705: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_711 = X60Qx_114.fld_1;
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
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_716 = X60QcanRaise_1.fld_1;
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
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_721 = X60Qx_113.fld_1;
                  {
                    if  (destX60Qh_721) {
                      NB8 X60QxX60Qh_722 = arcDec_0_sysvq0asl((&(*destX60Qh_721).r_00));
                      if  (X60QxX60Qh_722) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_721).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_721);}
                      ;}
                    ;
                    returnLabelX60Qh_723: ;}}
                returnLabelX60Qh_720: ;}}
            exc_0_sysvq0asl = X60QexitExc_94;
            return result_15;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_35 = (&result_15.fld_1);
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_724 = (*X60Qlhs_35);
            {
              if  (destX60Qh_724) {
                NB8 X60QxX60Qh_725 = arcDec_0_sysvq0asl((&(*destX60Qh_724).r_00));
                if  (X60QxX60Qh_725) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_724).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_724);}
                ;}
              ;
              returnLabelX60Qh_726: ;}}
          (*X60Qlhs_35) = X60QcanRaise_2.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_727 = (&X60QcanRaise_2.fld_1);
            {
              (*destX60Qh_727) = NIM_NIL;
              returnLabelX60Qh_728: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_731 = X60QcanRaise_2.fld_1;
                {
                  if  (destX60Qh_731) {
                    NB8 X60QxX60Qh_732 = arcDec_0_sysvq0asl((&(*destX60Qh_731).r_00));
                    if  (X60QxX60Qh_732) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_731).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_731);}
                    ;}
                  ;
                  returnLabelX60Qh_733: ;}}
              returnLabelX60Qh_730: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_736 = X60Qx_114.fld_1;
                {
                  if  (destX60Qh_736) {
                    NB8 X60QxX60Qh_737 = arcDec_0_sysvq0asl((&(*destX60Qh_736).r_00));
                    if  (X60QxX60Qh_737) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_736).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_736);}
                    ;}
                  ;
                  returnLabelX60Qh_738: ;}}
              returnLabelX60Qh_735: ;}}}}
      ;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_741 = X60QcanRaise_1.fld_1;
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
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_746 = X60Qx_113.fld_1;
            {
              if  (destX60Qh_746) {
                NB8 X60QxX60Qh_747 = arcDec_0_sysvq0asl((&(*destX60Qh_746).r_00));
                if  (X60QxX60Qh_747) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_746).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_746);}
                ;}
              ;
              returnLabelX60Qh_748: ;}}
          returnLabelX60Qh_745: ;}}}}
  else {
    {
      NB8 X60Qx_115 = eqQ_21_sysvq0asl(ord_4, (string_0_sysvq0asl){
        .bytes_0 = 1869768195ull, .more_0 = NIM_NIL}
      );
      if  ((!X60Qx_115)) {
        {
          NI64 X60Qx_116 = len_4_sysvq0asl(ord_4);
          string_0_sysvq0asl X60Qdc_12 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_116 + IL64(57))));
          add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
            .bytes_0 = 5654385272463388158ull, .more_0 = (&strlit_0_I13678782125784866440_lin4r0h4e)}
          );
          add_2_sysvq0asl((&X60Qdc_12), ord_4);
          add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
            .bytes_0 = 7575182568098243326ull, .more_0 = (&strlit_0_I15482572281898628508_lin4r0h4e)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1(X60Qdc_12);
          if  (X60QcanRaise_3) {
            result_15.fld_0 = X60QcanRaise_3;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_12);
            exc_0_sysvq0asl = X60QexitExc_95;
            return result_15;}
          ;
          nimStrDestroy(X60Qdc_12);}}
      else {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_117 = inFloats_0_lin4r0h4e(x_11);
          if  (X60Qx_117.fld_0) {
            result_15.fld_0 = X60Qx_117.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_751 = X60Qx_117.fld_1;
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
            exc_0_sysvq0asl = X60QexitExc_96;
            return result_15;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_118 = squares_0_lin4r0h4e(X60Qx_117.fld_1);
          if  (X60Qx_118.fld_0) {
            result_15.fld_0 = X60Qx_118.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_756 = X60Qx_118.fld_1;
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
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_761 = X60Qx_117.fld_1;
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
            exc_0_sysvq0asl = X60QexitExc_97;
            return result_15;}
          ;
          seq_0_Iotb7mc_alg6wab0a X60Qx_119 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
            .a = {
              IL64(-2), IL64(-1)}}
          );
          openArray_0_Ij9i6zj_alg6wab0a X60Qx_120;
          {
            {
              NI64* X60QxX60Qh_766;
              {
                {
                  X60QxX60Qh_766 = (*(&X60Qx_119)).data_0;
                  returnLabelX60Qh_770: ;}}
              X60Qx_120 = (openArray_0_Ij9i6zj_alg6wab0a){
                .a_0 = X60QxX60Qh_766, .len_0 = (*(&X60Qx_119)).len_0}
              ;
              returnLabelX60Qh_767: ;}}
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_121 = sum_2_funtz6gny(X60Qx_118.fld_1, X60Qx_120, keepdims_3);
          if  (X60Qx_121.fld_0) {
            result_15.fld_0 = X60Qx_121.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_773 = X60Qx_121.fld_1;
                  {
                    if  (destX60Qh_773) {
                      NB8 X60QxX60Qh_774 = arcDec_0_sysvq0asl((&(*destX60Qh_773).r_00));
                      if  (X60QxX60Qh_774) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_773).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_773);}
                      ;}
                    ;
                    returnLabelX60Qh_775: ;}}
                returnLabelX60Qh_772: ;}}
            {
              {
                if  ((!(X60Qx_119.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_777 = IL64(0);
                    XC2QXB4QlxX60Qh_778: ;
                    NB8 fencedX60Qh_779;
                    {
                      {
                        fencedX60Qh_779 = NIM_FALSE;
                        returnLabelX60Qh_782: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)X60Qx_119.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_779);}}
                ;
                returnLabelX60Qh_780: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_785 = X60Qx_118.fld_1;
                  {
                    if  (destX60Qh_785) {
                      NB8 X60QxX60Qh_786 = arcDec_0_sysvq0asl((&(*destX60Qh_785).r_00));
                      if  (X60QxX60Qh_786) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_785).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_785);}
                      ;}
                    ;
                    returnLabelX60Qh_787: ;}}
                returnLabelX60Qh_784: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_790 = X60Qx_117.fld_1;
                  {
                    if  (destX60Qh_790) {
                      NB8 X60QxX60Qh_791 = arcDec_0_sysvq0asl((&(*destX60Qh_790).r_00));
                      if  (X60QxX60Qh_791) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_790).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_790);}
                      ;}
                    ;
                    returnLabelX60Qh_792: ;}}
                returnLabelX60Qh_789: ;}}
            exc_0_sysvq0asl = X60QexitExc_98;
            return result_15;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = sqrt_0_funtz6gny(X60Qx_121.fld_1);
          if  (X60QcanRaise_4.fld_0) {
            result_15.fld_0 = X60QcanRaise_4.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_4);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_121);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_119);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_118);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_117);
            exc_0_sysvq0asl = X60QexitExc_99;
            return result_15;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_15.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_36));
          (*X60Qlhs_36) = X60QcanRaise_4.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_793 = (&X60QcanRaise_4.fld_1);
            {
              (*destX60Qh_793) = NIM_NIL;
              returnLabelX60Qh_794: ;}}
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_4);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_121);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_119);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_118);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_117);}}
      ;}}
  ;
  return result_15;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixNorm_1_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_12, NF64 ord_5, NB8 keepdims_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_16;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_797 = (&(*(&result_16)).fld_1);
        {
          (*destX60Qh_797) = NIM_NIL;
          returnLabelX60Qh_798: ;}}
      returnLabelX60Qh_796: ;}}
  result_16.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = tablesOnly_0_lin4r0h4e(x_12);
  if  (X60QcanRaise_0) {
    result_16.fld_0 = X60QcanRaise_0;
    return result_16;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_122 = inFloats_0_lin4r0h4e(x_12);
  if  (X60Qx_122.fld_0) {
    result_16.fld_0 = X60Qx_122.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_801 = X60Qx_122.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_100;
    return result_16;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sizes_0 = abs_0_funtz6gny(X60Qx_122.fld_1);
  if  (sizes_0.fld_0) {
    result_16.fld_0 = sizes_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_806 = sizes_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_811 = X60Qx_122.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_101;
    return result_16;}
  ;
  if  (ord_5 == 2.0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_123 = svdvals_0_deceqey121(x_12);
      if  (X60Qx_123.fld_0) {
        result_16.fld_0 = X60Qx_123.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_816 = X60Qx_123.fld_1;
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
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_821 = sizes_0.fld_1;
              {
                if  (destX60Qh_821) {
                  NB8 X60QxX60Qh_822 = arcDec_0_sysvq0asl((&(*destX60Qh_821).r_00));
                  if  (X60QxX60Qh_822) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_821).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_821);}
                  ;}
                ;
                returnLabelX60Qh_823: ;}}
            returnLabelX60Qh_820: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_826 = X60Qx_122.fld_1;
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
        exc_0_sysvq0asl = X60QexitExc_102;
        return result_16;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = max_1_funtz6gny(X60Qx_123.fld_1, IL64(-1), NIM_FALSE);
      if  (X60QcanRaise_1.fld_0) {
        result_16.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_831 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_831) {
                  NB8 X60QxX60Qh_832 = arcDec_0_sysvq0asl((&(*destX60Qh_831).r_00));
                  if  (X60QxX60Qh_832) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_831).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_831);}
                  ;}
                ;
                returnLabelX60Qh_833: ;}}
            returnLabelX60Qh_830: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_836 = X60Qx_123.fld_1;
              {
                if  (destX60Qh_836) {
                  NB8 X60QxX60Qh_837 = arcDec_0_sysvq0asl((&(*destX60Qh_836).r_00));
                  if  (X60QxX60Qh_837) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_836).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_836);}
                  ;}
                ;
                returnLabelX60Qh_838: ;}}
            returnLabelX60Qh_835: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_841 = sizes_0.fld_1;
              {
                if  (destX60Qh_841) {
                  NB8 X60QxX60Qh_842 = arcDec_0_sysvq0asl((&(*destX60Qh_841).r_00));
                  if  (X60QxX60Qh_842) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_841).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_841);}
                  ;}
                ;
                returnLabelX60Qh_843: ;}}
            returnLabelX60Qh_840: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_846 = X60Qx_122.fld_1;
              {
                if  (destX60Qh_846) {
                  NB8 X60QxX60Qh_847 = arcDec_0_sysvq0asl((&(*destX60Qh_846).r_00));
                  if  (X60QxX60Qh_847) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_846).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_846);}
                  ;}
                ;
                returnLabelX60Qh_848: ;}}
            returnLabelX60Qh_845: ;}}
        exc_0_sysvq0asl = X60QexitExc_103;
        return result_16;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_37 = (&result_16.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_849 = (*X60Qlhs_37);
        {
          if  (destX60Qh_849) {
            NB8 X60QxX60Qh_850 = arcDec_0_sysvq0asl((&(*destX60Qh_849).r_00));
            if  (X60QxX60Qh_850) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_849).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_849);}
            ;}
          ;
          returnLabelX60Qh_851: ;}}
      (*X60Qlhs_37) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_852 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_852) = NIM_NIL;
          returnLabelX60Qh_853: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_856 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_856) {
                NB8 X60QxX60Qh_857 = arcDec_0_sysvq0asl((&(*destX60Qh_856).r_00));
                if  (X60QxX60Qh_857) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_856).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_856);}
                ;}
              ;
              returnLabelX60Qh_858: ;}}
          returnLabelX60Qh_855: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_861 = X60Qx_123.fld_1;
            {
              if  (destX60Qh_861) {
                NB8 X60QxX60Qh_862 = arcDec_0_sysvq0asl((&(*destX60Qh_861).r_00));
                if  (X60QxX60Qh_862) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_861).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_861);}
                ;}
              ;
              returnLabelX60Qh_863: ;}}
          returnLabelX60Qh_860: ;}}}}
  else {
    {
      if  (ord_5 == -2.0) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_124 = svdvals_0_deceqey121(x_12);
          if  (X60Qx_124.fld_0) {
            result_16.fld_0 = X60Qx_124.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_866 = X60Qx_124.fld_1;
                  {
                    if  (destX60Qh_866) {
                      NB8 X60QxX60Qh_867 = arcDec_0_sysvq0asl((&(*destX60Qh_866).r_00));
                      if  (X60QxX60Qh_867) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_866).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_866);}
                      ;}
                    ;
                    returnLabelX60Qh_868: ;}}
                returnLabelX60Qh_865: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_871 = sizes_0.fld_1;
                  {
                    if  (destX60Qh_871) {
                      NB8 X60QxX60Qh_872 = arcDec_0_sysvq0asl((&(*destX60Qh_871).r_00));
                      if  (X60QxX60Qh_872) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_871).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_871);}
                      ;}
                    ;
                    returnLabelX60Qh_873: ;}}
                returnLabelX60Qh_870: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_876 = X60Qx_122.fld_1;
                  {
                    if  (destX60Qh_876) {
                      NB8 X60QxX60Qh_877 = arcDec_0_sysvq0asl((&(*destX60Qh_876).r_00));
                      if  (X60QxX60Qh_877) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_876).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_876);}
                      ;}
                    ;
                    returnLabelX60Qh_878: ;}}
                returnLabelX60Qh_875: ;}}
            exc_0_sysvq0asl = X60QexitExc_104;
            return result_16;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = min_1_funtz6gny(X60Qx_124.fld_1, IL64(-1), NIM_FALSE);
          if  (X60QcanRaise_2.fld_0) {
            result_16.fld_0 = X60QcanRaise_2.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_881 = X60QcanRaise_2.fld_1;
                  {
                    if  (destX60Qh_881) {
                      NB8 X60QxX60Qh_882 = arcDec_0_sysvq0asl((&(*destX60Qh_881).r_00));
                      if  (X60QxX60Qh_882) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_881).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_881);}
                      ;}
                    ;
                    returnLabelX60Qh_883: ;}}
                returnLabelX60Qh_880: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_886 = X60Qx_124.fld_1;
                  {
                    if  (destX60Qh_886) {
                      NB8 X60QxX60Qh_887 = arcDec_0_sysvq0asl((&(*destX60Qh_886).r_00));
                      if  (X60QxX60Qh_887) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_886).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_886);}
                      ;}
                    ;
                    returnLabelX60Qh_888: ;}}
                returnLabelX60Qh_885: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_891 = sizes_0.fld_1;
                  {
                    if  (destX60Qh_891) {
                      NB8 X60QxX60Qh_892 = arcDec_0_sysvq0asl((&(*destX60Qh_891).r_00));
                      if  (X60QxX60Qh_892) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_891).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_891);}
                      ;}
                    ;
                    returnLabelX60Qh_893: ;}}
                returnLabelX60Qh_890: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_896 = X60Qx_122.fld_1;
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
            exc_0_sysvq0asl = X60QexitExc_105;
            return result_16;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_38 = (&result_16.fld_1);
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_899 = (*X60Qlhs_38);
            {
              if  (destX60Qh_899) {
                NB8 X60QxX60Qh_900 = arcDec_0_sysvq0asl((&(*destX60Qh_899).r_00));
                if  (X60QxX60Qh_900) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_899).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_899);}
                ;}
              ;
              returnLabelX60Qh_901: ;}}
          (*X60Qlhs_38) = X60QcanRaise_2.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_902 = (&X60QcanRaise_2.fld_1);
            {
              (*destX60Qh_902) = NIM_NIL;
              returnLabelX60Qh_903: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_906 = X60QcanRaise_2.fld_1;
                {
                  if  (destX60Qh_906) {
                    NB8 X60QxX60Qh_907 = arcDec_0_sysvq0asl((&(*destX60Qh_906).r_00));
                    if  (X60QxX60Qh_907) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_906).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_906);}
                    ;}
                  ;
                  returnLabelX60Qh_908: ;}}
              returnLabelX60Qh_905: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_911 = X60Qx_124.fld_1;
                {
                  if  (destX60Qh_911) {
                    NB8 X60QxX60Qh_912 = arcDec_0_sysvq0asl((&(*destX60Qh_911).r_00));
                    if  (X60QxX60Qh_912) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_911).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_911);}
                    ;}
                  ;
                  returnLabelX60Qh_913: ;}}
              returnLabelX60Qh_910: ;}}}}
      else {
        {
          if  (ord_5 == 1.0) {
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_125 = sum_1_funtz6gny(sizes_0.fld_1, IL64(-2), NIM_FALSE);
              if  (X60Qx_125.fld_0) {
                result_16.fld_0 = X60Qx_125.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_916 = X60Qx_125.fld_1;
                      {
                        if  (destX60Qh_916) {
                          NB8 X60QxX60Qh_917 = arcDec_0_sysvq0asl((&(*destX60Qh_916).r_00));
                          if  (X60QxX60Qh_917) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_916).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_916);}
                          ;}
                        ;
                        returnLabelX60Qh_918: ;}}
                    returnLabelX60Qh_915: ;}}
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_921 = sizes_0.fld_1;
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
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_926 = X60Qx_122.fld_1;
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
                exc_0_sysvq0asl = X60QexitExc_106;
                return result_16;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = largestOf_0_lin4r0h4e(X60Qx_125.fld_1, IL64(-1));
              if  (X60QcanRaise_3.fld_0) {
                result_16.fld_0 = X60QcanRaise_3.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_931 = X60QcanRaise_3.fld_1;
                      {
                        if  (destX60Qh_931) {
                          NB8 X60QxX60Qh_932 = arcDec_0_sysvq0asl((&(*destX60Qh_931).r_00));
                          if  (X60QxX60Qh_932) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_931).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_931);}
                          ;}
                        ;
                        returnLabelX60Qh_933: ;}}
                    returnLabelX60Qh_930: ;}}
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_936 = X60Qx_125.fld_1;
                      {
                        if  (destX60Qh_936) {
                          NB8 X60QxX60Qh_937 = arcDec_0_sysvq0asl((&(*destX60Qh_936).r_00));
                          if  (X60QxX60Qh_937) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_936).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_936);}
                          ;}
                        ;
                        returnLabelX60Qh_938: ;}}
                    returnLabelX60Qh_935: ;}}
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_941 = sizes_0.fld_1;
                      {
                        if  (destX60Qh_941) {
                          NB8 X60QxX60Qh_942 = arcDec_0_sysvq0asl((&(*destX60Qh_941).r_00));
                          if  (X60QxX60Qh_942) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_941).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_941);}
                          ;}
                        ;
                        returnLabelX60Qh_943: ;}}
                    returnLabelX60Qh_940: ;}}
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_946 = X60Qx_122.fld_1;
                      {
                        if  (destX60Qh_946) {
                          NB8 X60QxX60Qh_947 = arcDec_0_sysvq0asl((&(*destX60Qh_946).r_00));
                          if  (X60QxX60Qh_947) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_946).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_946);}
                          ;}
                        ;
                        returnLabelX60Qh_948: ;}}
                    returnLabelX60Qh_945: ;}}
                exc_0_sysvq0asl = X60QexitExc_107;
                return result_16;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_39 = (&result_16.fld_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_39));
              (*X60Qlhs_39) = X60QcanRaise_3.fld_1;
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_949 = (&X60QcanRaise_3.fld_1);
                {
                  (*destX60Qh_949) = NIM_NIL;
                  returnLabelX60Qh_950: ;}}
              {
                {
                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_3.fld_1);
                  returnLabelX60Qh_952: ;}}
              {
                {
                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_125.fld_1);
                  returnLabelX60Qh_954: ;}}}}
          else {
            {
              if  (ord_5 == INF) {
                {
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_126 = sum_1_funtz6gny(sizes_0.fld_1, IL64(-1), NIM_FALSE);
                  if  (X60Qx_126.fld_0) {
                    result_16.fld_0 = X60Qx_126.fld_0;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    {
                      {
                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_126.fld_1);
                        returnLabelX60Qh_956: ;}}
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
                    exc_0_sysvq0asl = X60QexitExc_108;
                    return result_16;}
                  ;
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = largestOf_0_lin4r0h4e(X60Qx_126.fld_1, IL64(-1));
                  if  (X60QcanRaise_4.fld_0) {
                    result_16.fld_0 = X60QcanRaise_4.fld_0;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_4);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_126);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
                    exc_0_sysvq0asl = X60QexitExc_109;
                    return result_16;}
                  ;
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_40 = (&result_16.fld_1);
                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_40));
                  (*X60Qlhs_40) = X60QcanRaise_4.fld_1;
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_957 = (&X60QcanRaise_4.fld_1);
                    {
                      (*destX60Qh_957) = NIM_NIL;
                      returnLabelX60Qh_958: ;}}
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_4);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_126);}}
              else {
                {
                  if  (ord_5 == -1.0) {
                    {
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_127 = sum_1_funtz6gny(sizes_0.fld_1, IL64(-2), NIM_FALSE);
                      if  (X60Qx_127.fld_0) {
                        result_16.fld_0 = X60Qx_127.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_127);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
                        exc_0_sysvq0asl = X60QexitExc_110;
                        return result_16;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_5 = min_1_funtz6gny(X60Qx_127.fld_1, IL64(-1), NIM_FALSE);
                      if  (X60QcanRaise_5.fld_0) {
                        result_16.fld_0 = X60QcanRaise_5.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_5);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_127);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
                        exc_0_sysvq0asl = X60QexitExc_111;
                        return result_16;}
                      ;
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_41 = (&result_16.fld_1);
                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_41));
                      (*X60Qlhs_41) = X60QcanRaise_5.fld_1;
                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_5.fld_1));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_5);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_127);}}
                  else {
                    {
                      if  (ord_5 == ((NF64)- INF)) {
                        {
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_128 = sum_1_funtz6gny(sizes_0.fld_1, IL64(-1), NIM_FALSE);
                          if  (X60Qx_128.fld_0) {
                            result_16.fld_0 = X60Qx_128.fld_0;
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_128);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
                            exc_0_sysvq0asl = X60QexitExc_112;
                            return result_16;}
                          ;
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_6 = min_1_funtz6gny(X60Qx_128.fld_1, IL64(-1), NIM_FALSE);
                          if  (X60QcanRaise_6.fld_0) {
                            result_16.fld_0 = X60QcanRaise_6.fld_0;
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_6);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_128);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
                            exc_0_sysvq0asl = X60QexitExc_113;
                            return result_16;}
                          ;
                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_42 = (&result_16.fld_1);
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_42));
                          (*X60Qlhs_42) = X60QcanRaise_6.fld_1;
                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_6.fld_1));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_6);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_128);}}
                      else {
                        {
                          ErrorCode_0_sysvq0asl X60QcanRaise_7 = fail_0_faignbvsy1((string_0_sysvq0asl){
                            .bytes_0 = 5654385272463388158ull, .more_0 = (&strlit_0_I10230699895051990125_lin4r0h4e)}
                          );
                          if  (X60QcanRaise_7) {
                            result_16.fld_0 = X60QcanRaise_7;
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
                            exc_0_sysvq0asl = X60QexitExc_114;
                            return result_16;}
                          ;}}
                      ;}}
                  ;}}
              ;}}
          ;}}
      ;}}
  ;
  if  (keepdims_4) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = expandDims_0_funtz6gny(result_16.fld_1, IL64(-1));
      if  (X60Qx_129.fld_0) {
        result_16.fld_0 = X60Qx_129.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_129);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
        exc_0_sysvq0asl = X60QexitExc_115;
        return result_16;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_8 = expandDims_0_funtz6gny(X60Qx_129.fld_1, IL64(-1));
      if  (X60QcanRaise_8.fld_0) {
        result_16.fld_0 = X60QcanRaise_8.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_8);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_129);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
        exc_0_sysvq0asl = X60QexitExc_116;
        return result_16;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_43 = (&result_16.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((*X60Qlhs_43));
      (*X60Qlhs_43) = X60QcanRaise_8.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e((&X60QcanRaise_8.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60QcanRaise_8);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_129);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(sizes_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qx_122);
  exc_0_sysvq0asl = X60QexitExc_117;
  return result_16;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_lin4r0h4e(seq_0_Iotb7mc_alg6wab0a* sX60Qb_7, NI64 iX60Qb_2){
  NI64* result_18;
  result_18 = (&(*sX60Qb_7).data_0[iX60Qb_2]);
  return result_18;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1108 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_1108) = NIM_NIL;
      returnLabelX60Qh_1109: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1110 = dest_0.fld_1;
    {
      if  (destX60Qh_1110) {
        NB8 X60QxX60Qh_1111 = arcDec_0_sysvq0asl((&(*destX60Qh_1110).r_00));
        if  (X60QxX60Qh_1111) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1110).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1110);}
        ;}
      ;
      returnLabelX60Qh_1112: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_lin4r0h4e(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1113 = dest_0.fld_0;
    {
      if  (destX60Qh_1113) {
        NB8 X60QxX60Qh_1114 = arcDec_0_sysvq0asl((&(*destX60Qh_1113).r_00));
        if  (X60QxX60Qh_1114) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1113).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1113);}
        ;}
      ;
      returnLabelX60Qh_1115: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1116 = dest_0.fld_1;
    {
      if  (destX60Qh_1116) {
        NB8 X60QxX60Qh_1117 = arcDec_0_sysvq0asl((&(*destX60Qh_1116).r_00));
        if  (X60QxX60Qh_1117) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1116).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1116);}
        ;}
      ;
      returnLabelX60Qh_1118: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1119 = dest_0.fld_2;
    {
      if  (destX60Qh_1119) {
        NB8 X60QxX60Qh_1120 = arcDec_0_sysvq0asl((&(*destX60Qh_1119).r_00));
        if  (X60QxX60Qh_1120) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1119).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1119);}
        ;}
      ;
      returnLabelX60Qh_1121: ;}}}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_0_lin4r0h4e(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49flf8jf1_cpuy20tdr1 dest_0){
  eQdestroy_1_I7a20g9_con0ljxz8(dest_0.fld_1);}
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
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I4jpusc_funtz6gny(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1* x_194){
  openArray_0_Ilo3aqy1_ans73xenm result_351;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_351 = (openArray_0_Ilo3aqy1_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_351 = (openArray_0_Ilo3aqy1_ans73xenm){
        .a_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)(&(*x_194))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_351;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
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
static inline NB8* getQ_8_Ist65uy_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_33, NI64 i_120){
  if  ((!(i_120 < (*s_33).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_120))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NB8* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_33))).data_0[i_120]);
      returnLabelX60Qh_1526: ;}}
  return resultX60Qwres_0;}
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_1180: ;}}
  NI64 L_0 = (*s_18).len_0;
  {
    NI64 X60Qx_654;
    {
      seq_0_Iotb7mc_alg6wab0a sX60Qh_1181 = (*s_18);
      {
        if  ((!(sX60Qh_1181.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_1184 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1181.data_0)));
            X60Qx_654 = X60QxX60Qh_1184;}}
        else {
          {
            X60Qx_654 = IL64(0);}}
        ;
        returnLabelX60Qh_1185: ;}}
    if  ((!(X60Qx_654 < ((NI64)(((NI64)(L_0 * sizeof(NI64))) + sizeof(NI64)))))) {
      goto X60QL_653;}
    ;
    {
      NB8 X60Qx_655;
      {
        {
          NI64 X60QxX60Qh_1189;
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_1196 = (*s_18);
            {
              if  ((!(sX60Qh_1196.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_1199 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1196.data_0)));
                  X60QxX60Qh_1189 = X60QxX60Qh_1199;}}
              else {
                {
                  X60QxX60Qh_1189 = IL64(0);}}
              ;
              returnLabelX60Qh_1200: ;}}
          NI64 oldCapX60Qh_1190 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1189, sizeof(NI64)));
          NI64 newCapX60Qh_1191 = recalcCap_0_sysvq0asl(oldCapX60Qh_1190, IL64(1));
          NI64 memSizeX60Qh_1192;
          {
            {
              NI64 X60QconstRefTempX60Qh_1203;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1191, sizeof(NI64), &X60QconstRefTempX60Qh_1203);
              memSizeX60Qh_1192 = X60QconstRefTempX60Qh_1203;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_1205;}
              ;
              XC2QXB4QczX60Qh_1204: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1191))) {
                goto XC2QXB4QceX60Qh_1206;}
              ;
              XC2QXB4QctX60Qh_1205: ;
              {
                memSizeX60Qh_1192 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1206: ;
              returnLabelX60Qh_1207: ;}}
          void* X60QxX60Qh_1193 = realloc_1_sysvq0asl(((void*)((void*)(*s_18).data_0)), memSizeX60Qh_1192);
          NI64* pX60Qh_1194 = ((NI64*)X60QxX60Qh_1193);
          if  (pX60Qh_1194 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_1192);
            X60Qx_655 = NIM_FALSE;}
          else {
            (*s_18).data_0 = pX60Qh_1194;
            X60Qx_655 = NIM_TRUE;}
          ;
          returnLabelX60Qh_1195: ;}}
      if  (X60Qx_655) {
        goto X60QL_653;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);}
  goto X60QL_652;
  X60QL_653: ;
  {
    (*s_18).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_0 = (&(*s_18).len_0);
    (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_652: ;}
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
