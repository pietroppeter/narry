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
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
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
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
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
typedef NU8 CopyMode_0_shahzjeb5;

#define copyIfNeeded_0_shahzjeb5 ((NU8)IL64(0))
#define copyAlways_0_shahzjeb5 ((NU8)IL64(1))
#define copyNever_0_shahzjeb5 ((NU8)IL64(2))
typedef NU8 ReduceOp_0_opsouyxpu;

#define rSum_0_opsouyxpu ((NU8)IL64(0))
#define rProd_0_opsouyxpu ((NU8)IL64(1))
#define rMax_0_opsouyxpu ((NU8)IL64(2))
#define rMin_0_opsouyxpu ((NU8)IL64(3))
#define rAny_0_opsouyxpu ((NU8)IL64(4))
#define rAll_0_opsouyxpu ((NU8)IL64(5))
#define rArgmax_0_opsouyxpu ((NU8)IL64(6))
#define rArgmin_0_opsouyxpu ((NU8)IL64(7))
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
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
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_bachjlq201(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_bachjlq201(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern string_0_sysvq0asl nameAt_0_dis5o5k5u1(Backend_0_dis5o5k5u1 b_9);
extern NB8 hasAt_0_dis5o5k5u1(Backend_0_dis5o5k5u1 b_11, Capability_0_connwz6a8 c_1);
extern Backend_0_dis5o5k5u1 backendAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_37);
extern DType_0_dtyez3dct1 dtypeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_41);
extern seq_0_Iotb7mc_alg6wab0a shapeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_45);
extern ErrorCode_0_sysvq0asl checkHeld_0_defnmf4di(DType_0_dtyez3dct1 d_2, Backend_0_dis5o5k5u1 b_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm loadAt_0_dis5o5k5u1(Values_0_val65rcmq1* v_1, Backend_0_dis5o5k5u1 b_13);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm valuesAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_52);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copyAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_56);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm unaryAt_0_dis5o5k5u1(UnaryOp_0_opsouyxpu op_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_65);
extern string_0_sysvq0asl name_1_opsouyxpu(BinaryOp_0_opsouyxpu op_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binaryAt_0_dis5o5k5u1(BinaryOp_0_opsouyxpu op_10, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_69, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binaryOverAt_0_dis5o5k5u1(BinaryOp_0_opsouyxpu op_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_175, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_43, NB8 first_1, NB8 second_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 updateAt_0_dis5o5k5u1(BinaryOp_0_opsouyxpu op_24, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_177, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_45);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astypeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_73, DType_0_dtyez3dct1 to_1, NB8 copy_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 itemAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_81, openArray_0_Ij9i6zj_alg6wab0a index_2);
extern ErrorCode_0_sysvq0asl setItemAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_85, openArray_0_Ij9i6zj_alg6wab0a index_6, Scalar_0_scaaox7jj* s_6);
extern ErrorCode_0_sysvq0asl writeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_89, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_24);
extern ErrorCode_0_sysvq0asl writeWhereAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_171, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* mask_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_39);
extern ErrorCode_0_sysvq0asl scatterAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_93, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* places_1, NI64 axis_7, NI64 axes_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_28);
extern NB8 writeableAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_97);
extern void lockAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_101);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 stridesAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_105);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 offsetAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_108);
extern NB8 sharesMemoryAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_111, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_32);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm memoryAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_114);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshapeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_118, seq_0_Iotb7mc_alg6wab0a shape_7, CopyMode_0_shahzjeb5 mode_1);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I18379272799612419387_alg6wab0a;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permuteAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_122, seq_0_Iotb7mc_alg6wab0a axes_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sliceAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_126, NI64 axis_11, NI64 start_1, NI64 stop_1, NI64 step_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pickAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_130, NI64 axis_15, NI64 at_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm broadcastToAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_134, seq_0_Iotb7mc_alg6wab0a shape_11);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm diagonalAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_138, NI64 offset_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm filledAt_0_dis5o5k5u1(DType_0_dtyez3dct1 dtype_2, seq_0_Iotb7mc_alg6wab0a shape_3, Scalar_0_scaaox7jj* s_2, Backend_0_dis5o5k5u1 b_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm selectAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* c_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_77, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_20);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reduceAt_0_dis5o5k5u1(ReduceOp_0_opsouyxpu op_14, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_142, seq_0_Iotb7mc_alg6wab0a axes_11, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm scanAt_0_dis5o5k5u1(ReduceOp_0_opsouyxpu op_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_146, NI64 axis_19);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm joinAt_0_dis5o5k5u1(openArray_0_Ilo3aqy1_ans73xenm parts_0, NI64 axis_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm takeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_151, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* indices_1, NI64 axis_24);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sortAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_155, NI64 axis_28, NB8 descending_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argsortAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_159, NI64 axis_32, NB8 descending_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm searchAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_163, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* probes_1, NB8 right_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixProductAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_167, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_35);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm toCpuAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_60);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fromCpuAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_61, Backend_0_dis5o5k5u1 b_14);
extern string_0_sysvq0asl dollarQ_0_val65rcmq1(Values_0_val65rcmq1* v_5);
extern LongString_0_sysvq0asl const strlit_0_I1217903439175288556_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I15481615969907068260_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I3235542954780162146_bachjlq201 = {
  .fullLen_0 = IL64(28), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " of an array on the backend "}
;
LongString_0_sysvq0asl const strlit_0_I13402567004456000727_bachjlq201 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " and one on "}
;
LongString_0_sysvq0asl const strlit_0_I12117941557393259661_bachjlq201 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": move one of them first"}
;
LongString_0_sysvq0asl const strlit_0_I16319899000540891119_bachjlq201 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a write through a mask"}
;
LongString_0_sysvq0asl const strlit_0_I9948364581513184633_bachjlq201 = {
  .fullLen_0 = IL64(56), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a read-only array stays read-only: write to a copy of it"}
;
LongString_0_sysvq0asl const strlit_0_I17883574211965450980_bachjlq201 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "concat of no array"}
;
LongString_0_sysvq0asl const strlit_0_I10008350220262518308_bachjlq201 = {
  .fullLen_0 = IL64(95), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an index is a whole number, and this array holds bool: a[mask], or takeWhere, picks with a mask"}
;
LongString_0_sysvq0asl const strlit_0_I4692855411580883401_bachjlq201 = {
  .fullLen_0 = IL64(48), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a mask is an array of bools, and this one holds "}
;
LongString_0_sysvq0asl const strlit_0_I10695197141313253164_bachjlq201 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "searchsorted"}
;
string_0_sysvq0asl name_0_bachjlq201(Backend_0_dis5o5k5u1 b_0){
  string_0_sysvq0asl result_0;
  nimStrWasMoved((&result_0));
  result_0 = nameAt_0_dis5o5k5u1(b_0);
  return result_0;}
NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0){
  NB8 result_1;
  result_1 = hasAt_0_dis5o5k5u1(b_1, c_0);
  return result_1;}
Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0){
  Backend_0_dis5o5k5u1 result_2;
  result_2 = backendAt_0_dis5o5k5u1(a_0);
  return result_2;}
DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1){
  DType_0_dtyez3dct1 result_3;
  result_3 = dtypeAt_0_dis5o5k5u1(a_1);
  return result_3;}
seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2){
  seq_0_Iotb7mc_alg6wab0a result_4;
  {
    {
      (*(&result_4)).len_0 = IL64(0);
      (*(&result_4)).data_0 = NIM_NIL;
      returnLabelX60Qh_2: ;}}
  result_4 = shapeAt_0_dis5o5k5u1(a_2);
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_5 = (&(*(&result_5)).fld_1);
        {
          (*destX60Qh_5) = NIM_NIL;
          returnLabelX60Qh_6: ;}}
      returnLabelX60Qh_4: ;}}
  result_5.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkHeld_0_defnmf4di((*v_0).dtype_0, backend_0);
  if  (X60QcanRaise_0) {
    result_5.fld_0 = X60QcanRaise_0;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = loadAt_0_dis5o5k5u1((&(*v_0)), backend_0);
  if  (X60QcanRaise_1.fld_0) {
    result_5.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_9 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_9) {
              NB8 X60QxX60Qh_10 = arcDec_0_sysvq0asl((&(*destX60Qh_9).r_00));
              if  (X60QxX60Qh_10) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_9).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_9);}
              ;}
            ;
            returnLabelX60Qh_11: ;}}
        returnLabelX60Qh_8: ;}}
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&result_5.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_12 = (*X60Qlhs_0);
    {
      if  (destX60Qh_12) {
        NB8 X60QxX60Qh_13 = arcDec_0_sysvq0asl((&(*destX60Qh_12).r_00));
        if  (X60QxX60Qh_13) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_12).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_12);}
        ;}
      ;
      returnLabelX60Qh_14: ;}}
  (*X60Qlhs_0) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_15 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_15) = NIM_NIL;
      returnLabelX60Qh_16: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_19 = X60QcanRaise_1.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_1;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_6;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_bachjlq201((&result_6));
  result_6.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0 = valuesAt_0_dis5o5k5u1(a_3);
  if  (X60QcanRaise_0.fld_0) {
    result_6.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_bachjlq201((&X60QcanRaise_0));
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_6;}
  ;
  Values_0_val65rcmq1* X60Qlhs_1 = (&result_6.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_1)));
  (*X60Qlhs_1) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_bachjlq201((&X60QcanRaise_0));
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copy_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_24 = (&(*(&result_7)).fld_1);
        {
          (*destX60Qh_24) = NIM_NIL;
          returnLabelX60Qh_25: ;}}
      returnLabelX60Qh_23: ;}}
  result_7.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copyAt_0_dis5o5k5u1(a_4);
  if  (X60QcanRaise_0.fld_0) {
    result_7.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_28 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_28) {
              NB8 X60QxX60Qh_29 = arcDec_0_sysvq0asl((&(*destX60Qh_28).r_00));
              if  (X60QxX60Qh_29) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_28).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_28);}
              ;}
            ;
            returnLabelX60Qh_30: ;}}
        returnLabelX60Qh_27: ;}}
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&result_7.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_31 = (*X60Qlhs_2);
    {
      if  (destX60Qh_31) {
        NB8 X60QxX60Qh_32 = arcDec_0_sysvq0asl((&(*destX60Qh_31).r_00));
        if  (X60QxX60Qh_32) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_31).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_31);}
        ;}
      ;
      returnLabelX60Qh_33: ;}}
  (*X60Qlhs_2) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_34 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_34) = NIM_NIL;
      returnLabelX60Qh_35: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_38 = X60QcanRaise_0.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_5;
  return result_7;}
ErrorCode_0_sysvq0asl sameBackend_0_bachjlq201(string_0_sysvq0asl what_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_2){
  Backend_0_dis5o5k5u1 X60Qx_0 = backendAt_0_dis5o5k5u1(a_5);
  Backend_0_dis5o5k5u1 X60Qx_1 = backendAt_0_dis5o5k5u1(b_2);
  if  ((!(X60Qx_0 == X60Qx_1))) {
    {
      Backend_0_dis5o5k5u1 X60Qx_2 = backendAt_0_dis5o5k5u1(a_5);
      string_0_sysvq0asl X60Qdc_1 = name_0_bachjlq201(X60Qx_2);
      Backend_0_dis5o5k5u1 X60Qx_3 = backendAt_0_dis5o5k5u1(b_2);
      string_0_sysvq0asl X60Qdc_2 = name_0_bachjlq201(X60Qx_3);
      NI64 X60Qx_4 = len_4_sysvq0asl(what_0);
      NI64 X60Qx_5 = len_4_sysvq0asl(X60Qdc_1);
      NI64 X60Qx_6 = len_4_sysvq0asl(X60Qdc_2);
      string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_4 + X60Qx_5)) + X60Qx_6)) + IL64(64))));
      add_2_sysvq0asl((&X60Qdc_3), what_0);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 2336912048437272830ull, .more_0 = (&strlit_0_I3235542954780162146_bachjlq201)}
      );
      add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 7957614682307633406ull, .more_0 = (&strlit_0_I13402567004456000727_bachjlq201)}
      );
      add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
      add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
        .bytes_0 = 2334402202805746430ull, .more_0 = (&strlit_0_I12117941557393259661_bachjlq201)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_3);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_3);
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        exc_0_sysvq0asl = X60QexitExc_6;
        return X60QcanRaise_0;}
      ;
      nimStrDestroy(X60Qdc_3);
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}}
  ;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm unary_0_bachjlq201(UnaryOp_0_opsouyxpu op_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_8;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_43 = (&(*(&result_8)).fld_1);
        {
          (*destX60Qh_43) = NIM_NIL;
          returnLabelX60Qh_44: ;}}
      returnLabelX60Qh_42: ;}}
  result_8.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = unaryAt_0_dis5o5k5u1(op_0, a_6);
  if  (X60QcanRaise_0.fld_0) {
    result_8.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_47 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_47) {
              NB8 X60QxX60Qh_48 = arcDec_0_sysvq0asl((&(*destX60Qh_47).r_00));
              if  (X60QxX60Qh_48) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_47).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_47);}
              ;}
            ;
            returnLabelX60Qh_49: ;}}
        returnLabelX60Qh_46: ;}}
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_3 = (&result_8.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_50 = (*X60Qlhs_3);
    {
      if  (destX60Qh_50) {
        NB8 X60QxX60Qh_51 = arcDec_0_sysvq0asl((&(*destX60Qh_50).r_00));
        if  (X60QxX60Qh_51) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_50).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_50);}
        ;}
      ;
      returnLabelX60Qh_52: ;}}
  (*X60Qlhs_3) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_53 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_53) = NIM_NIL;
      returnLabelX60Qh_54: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_57 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_57) {
            NB8 X60QxX60Qh_58 = arcDec_0_sysvq0asl((&(*destX60Qh_57).r_00));
            if  (X60QxX60Qh_58) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_57).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_57);}
            ;}
          ;
          returnLabelX60Qh_59: ;}}
      returnLabelX60Qh_56: ;}}
  exc_0_sysvq0asl = X60QexitExc_8;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binary_0_bachjlq201(BinaryOp_0_opsouyxpu op_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_9;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_62 = (&(*(&result_9)).fld_1);
        {
          (*destX60Qh_62) = NIM_NIL;
          returnLabelX60Qh_63: ;}}
      returnLabelX60Qh_61: ;}}
  result_9.fld_0 = IL64(0);
  string_0_sysvq0asl X60Qx_7 = name_1_opsouyxpu(op_1);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201(X60Qx_7, a_7, b_3);
  if  (X60QcanRaise_0) {
    result_9.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = binaryAt_0_dis5o5k5u1(op_1, a_7, b_3);
  if  (X60QcanRaise_1.fld_0) {
    result_9.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_66 = X60QcanRaise_1.fld_1;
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
    nimStrDestroy(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_9.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_69 = (*X60Qlhs_4);
    {
      if  (destX60Qh_69) {
        NB8 X60QxX60Qh_70 = arcDec_0_sysvq0asl((&(*destX60Qh_69).r_00));
        if  (X60QxX60Qh_70) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_69).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_69);}
        ;}
      ;
      returnLabelX60Qh_71: ;}}
  (*X60Qlhs_4) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_72 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_72) = NIM_NIL;
      returnLabelX60Qh_73: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_76 = X60QcanRaise_1.fld_1;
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
  nimStrDestroy(X60Qx_7);
  exc_0_sysvq0asl = X60QexitExc_11;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binaryOver_0_bachjlq201(BinaryOp_0_opsouyxpu op_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_4, NB8 first_0, NB8 second_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_10;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_81 = (&(*(&result_10)).fld_1);
        {
          (*destX60Qh_81) = NIM_NIL;
          returnLabelX60Qh_82: ;}}
      returnLabelX60Qh_80: ;}}
  result_10.fld_0 = IL64(0);
  string_0_sysvq0asl X60Qx_8 = name_1_opsouyxpu(op_2);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201(X60Qx_8, a_8, b_4);
  if  (X60QcanRaise_0) {
    result_10.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qx_8);
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = binaryOverAt_0_dis5o5k5u1(op_2, a_8, b_4, first_0, second_0);
  if  (X60QcanRaise_1.fld_0) {
    result_10.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_85 = X60QcanRaise_1.fld_1;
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
    nimStrDestroy(X60Qx_8);
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_10;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_5 = (&result_10.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_88 = (*X60Qlhs_5);
    {
      if  (destX60Qh_88) {
        NB8 X60QxX60Qh_89 = arcDec_0_sysvq0asl((&(*destX60Qh_88).r_00));
        if  (X60QxX60Qh_89) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_88).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_88);}
        ;}
      ;
      returnLabelX60Qh_90: ;}}
  (*X60Qlhs_5) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_91 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_91) = NIM_NIL;
      returnLabelX60Qh_92: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_95 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_95) {
            NB8 X60QxX60Qh_96 = arcDec_0_sysvq0asl((&(*destX60Qh_95).r_00));
            if  (X60QxX60Qh_96) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_95).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_95);}
            ;}
          ;
          returnLabelX60Qh_97: ;}}
      returnLabelX60Qh_94: ;}}
  nimStrDestroy(X60Qx_8);
  exc_0_sysvq0asl = X60QexitExc_14;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 update_0_bachjlq201(BinaryOp_0_opsouyxpu op_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_9, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_11;
  result_11.fld_0 = IL64(0);
  string_0_sysvq0asl X60Qx_9 = name_1_opsouyxpu(op_3);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201(X60Qx_9, a_9, b_5);
  if  (X60QcanRaise_0) {
    result_11.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qx_9);
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_11;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60QcanRaise_1 = updateAt_0_dis5o5k5u1(op_3, a_9, b_5);
  if  (X60QcanRaise_1.fld_0) {
    result_11.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qx_9);
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_11;}
  ;
  result_11.fld_1 = X60QcanRaise_1.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  nimStrDestroy(X60Qx_9);
  exc_0_sysvq0asl = X60QexitExc_17;
  return result_11;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_12;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_100 = (&(*(&result_12)).fld_1);
        {
          (*destX60Qh_100) = NIM_NIL;
          returnLabelX60Qh_101: ;}}
      returnLabelX60Qh_99: ;}}
  result_12.fld_0 = IL64(0);
  Backend_0_dis5o5k5u1 X60Qx_10;
  {
    {
      X60Qx_10 = backendAt_0_dis5o5k5u1(a_10);
      returnLabelX60Qh_104: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkHeld_0_defnmf4di(to_0, X60Qx_10);
  if  (X60QcanRaise_0) {
    result_12.fld_0 = X60QcanRaise_0;
    return result_12;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = astypeAt_0_dis5o5k5u1(a_10, to_0, copy_0);
  if  (X60QcanRaise_1.fld_0) {
    result_12.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_107 = X60QcanRaise_1.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_12;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_6 = (&result_12.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_110 = (*X60Qlhs_6);
    {
      if  (destX60Qh_110) {
        NB8 X60QxX60Qh_111 = arcDec_0_sysvq0asl((&(*destX60Qh_110).r_00));
        if  (X60QxX60Qh_111) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_110).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_110);}
        ;}
      ;
      returnLabelX60Qh_112: ;}}
  (*X60Qlhs_6) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_113 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_113) = NIM_NIL;
      returnLabelX60Qh_114: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_117 = X60QcanRaise_1.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_19;
  return result_12;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_11, openArray_0_Ij9i6zj_alg6wab0a index_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 result_13;
  result_13.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60QcanRaise_0 = itemAt_0_dis5o5k5u1(a_11, index_0);
  if  (X60QcanRaise_0.fld_0) {
    result_13.fld_0 = X60QcanRaise_0.fld_0;
    return result_13;}
  ;
  result_13.fld_1 = X60QcanRaise_0.fld_1;
  return result_13;}
ErrorCode_0_sysvq0asl setItem_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_12, openArray_0_Ij9i6zj_alg6wab0a index_1, Scalar_0_scaaox7jj* s_0){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = setItemAt_0_dis5o5k5u1((*a_12), index_1, (&(*s_0)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl write_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_13, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_6){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 111550659720965ull, .more_0 = NIM_NIL}
  , a_13, b_6);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = writeAt_0_dis5o5k5u1(a_13, b_6);
  if  (X60QcanRaise_1) {
    return X60QcanRaise_1;}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl writeWhere_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_14, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* mask_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_7){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 7310584035474956798ull, .more_0 = (&strlit_0_I16319899000540891119_bachjlq201)}
  , a_14, mask_0);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 7310584035474956798ull, .more_0 = (&strlit_0_I16319899000540891119_bachjlq201)}
  , a_14, b_7);
  if  (X60QcanRaise_1) {
    return X60QcanRaise_1;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = writeWhereAt_0_dis5o5k5u1(a_14, mask_0, b_7);
  if  (X60QcanRaise_2) {
    return X60QcanRaise_2;}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl scatter_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* places_0, NI64 axis_0, NI64 axes_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_8){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 8243122736170496775ull, .more_0 = NIM_NIL}
  , a_15, places_0);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 8243122736170496775ull, .more_0 = NIM_NIL}
  , a_15, b_8);
  if  (X60QcanRaise_1) {
    return X60QcanRaise_1;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = scatterAt_0_dis5o5k5u1(a_15, places_0, axis_0, axes_0, b_8);
  if  (X60QcanRaise_2) {
    return X60QcanRaise_2;}
  ;
  return IL64(0);}
NB8 writeable_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_16){
  NB8 result_14;
  result_14 = writeableAt_0_dis5o5k5u1(a_16);
  return result_14;}
ErrorCode_0_sysvq0asl writeableeQ_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_17, NB8 value_0){
  if  (value_0) {
    {
      NB8 X60Qx_11;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* aX60Qh_120 = (*a_17);
        {
          X60Qx_11 = writeableAt_0_dis5o5k5u1(aX60Qh_120);
          returnLabelX60Qh_122: ;}}
      if  ((!X60Qx_11)) {
        {
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
            .bytes_0 = 3270846317712138750ull, .more_0 = (&strlit_0_I9948364581513184633_bachjlq201)}
          );
          if  (X60QcanRaise_0) {
            return X60QcanRaise_0;}
          ;}}
      ;}}
  else {
    {
      lockAt_0_dis5o5k5u1((*a_17));}}
  ;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 strides_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_18){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_15;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_125 = (&(*(&result_15)).fld_1);
        {
          (*sX60Qh_125).len_0 = IL64(0);
          (*sX60Qh_125).data_0 = NIM_NIL;
          returnLabelX60Qh_126: ;}}
      returnLabelX60Qh_124: ;}}
  result_15.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_7 = (&result_15.fld_1);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_127 = (*X60Qlhs_7);
    {
      if  ((!(sX60Qh_127.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_128 = IL64(0);
          XC2QXB4QlxX60Qh_129: ;
          NB8 fencedX60Qh_130;
          {
            {
              fencedX60Qh_130 = NIM_FALSE;
              returnLabelX60Qh_133: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_127.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_130);}}
      ;
      returnLabelX60Qh_131: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qxc_0;
  {
    {
      X60Qxc_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_139: ;}}
  (*X60Qlhs_7) = X60Qxc_0;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60QcanRaise_0 = stridesAt_0_dis5o5k5u1(a_18);
  if  (X60QcanRaise_0.fld_0) {
    result_15.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroy_1_Iez2nr5_alg6wab0a(X60QcanRaise_0.fld_1);
        returnLabelX60Qh_148: ;}}
    exc_0_sysvq0asl = X60QexitExc_20;
    return result_15;}
  ;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_8 = (&result_15.fld_1);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_149 = (*X60Qlhs_8);
    {
      if  ((!(sX60Qh_149.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_150 = IL64(0);
          XC2QXB4QlxX60Qh_151: ;
          NB8 fencedX60Qh_152;
          {
            {
              fencedX60Qh_152 = NIM_FALSE;
              returnLabelX60Qh_155: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_149.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_152);}}
      ;
      returnLabelX60Qh_153: ;}}
  (*X60Qlhs_8) = X60QcanRaise_0.fld_1;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_156 = (&X60QcanRaise_0.fld_1);
    {
      (*sX60Qh_156).len_0 = IL64(0);
      (*sX60Qh_156).data_0 = NIM_NIL;
      returnLabelX60Qh_157: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroy_1_Iez2nr5_alg6wab0a(X60QcanRaise_0.fld_1);
      returnLabelX60Qh_159: ;}}
  exc_0_sysvq0asl = X60QexitExc_21;
  return result_15;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 offset_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_19){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_16;
  result_16.fld_0 = IL64(0);
  result_16.fld_1 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60QcanRaise_0 = offsetAt_0_dis5o5k5u1(a_19);
  if  (X60QcanRaise_0.fld_0) {
    result_16.fld_0 = X60QcanRaise_0.fld_0;
    return result_16;}
  ;
  result_16.fld_1 = X60QcanRaise_0.fld_1;
  return result_16;}
NB8 sharesMemory_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_20, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_9){
  NB8 result_17;
  result_17 = NIM_FALSE;
  Backend_0_dis5o5k5u1 X60Qx_12 = backendAt_0_dis5o5k5u1(a_20);
  Backend_0_dis5o5k5u1 X60Qx_13 = backendAt_0_dis5o5k5u1(b_9);
  if  (X60Qx_12 == X60Qx_13) {
    {
      result_17 = sharesMemoryAt_0_dis5o5k5u1(a_20, b_9);}}
  ;
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm memory_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_21){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_18;
  {
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_18)).fld_1));
      returnLabelX60Qh_161: ;}}
  result_18.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0 = memoryAt_0_dis5o5k5u1(a_21);
  if  (X60QcanRaise_0.fld_0) {
    result_18.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
        returnLabelX60Qh_163: ;}}
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_18;}
  ;
  Values_0_val65rcmq1* X60Qlhs_9 = (&result_18.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_9)));
  (*X60Qlhs_9) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
      returnLabelX60Qh_165: ;}}
  exc_0_sysvq0asl = X60QexitExc_23;
  return result_18;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshaped_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_22, seq_0_Iotb7mc_alg6wab0a shape_0, CopyMode_0_shahzjeb5 mode_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_19;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201((&result_19));
  result_19.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshapeAt_0_dis5o5k5u1(a_22, shape_0, mode_0);
  if  (X60QcanRaise_0.fld_0) {
    result_19.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_24;
    return result_19;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&result_19.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201((*X60Qlhs_10));
  (*X60Qlhs_10) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_25;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_23, openArray_0_Ij9i6zj_alg6wab0a shape_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_20;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_168 = (&(*(&result_20)).fld_1);
        {
          (*destX60Qh_168) = NIM_NIL;
          returnLabelX60Qh_169: ;}}
      returnLabelX60Qh_167: ;}}
  result_20.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_14;
  {
    {
      {
        NI64 sizeX60Qh_179 = shape_1.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_179))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_179 == IL64(0)) {
                X60Qx_14 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_179, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_184;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_190;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_179, sizeof(NI64), &X60QconstRefTempX60Qh_190);
                    memSizeX60Qh_184 = X60QconstRefTempX60Qh_190;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_192;}
                    ;
                    XC2QXB4QczX60Qh_191: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_179))) {
                      goto XC2QXB4QceX60Qh_193;}
                    ;
                    XC2QXB4QctX60Qh_192: ;
                    {
                      memSizeX60Qh_184 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_193: ;
                    returnLabelX60Qh_194: ;}}
                void* X60QxX60Qh_185 = alloc_1_sysvq0asl(memSizeX60Qh_184);
                X60Qx_14 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_179, .data_0 = ((NI64*)X60QxX60Qh_185)}
                ;
                if  ((!(X60Qx_14.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_186 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_14.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_184);}
                ;}
              ;
              returnLabelX60Qh_187: ;}}
          returnLabelX60Qh_181: ;}}
      if  ((!(X60Qx_14.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_172;
        {
          {
            NI64 X60QxX60Qh_197;
            {
              {
                X60QxX60Qh_197 = shape_1.len_0;
                returnLabelX60Qh_201: ;}}
            X60QxX60Qh_172 = ((NI64)(X60QxX60Qh_197 - IL64(1)));
            returnLabelX60Qh_198: ;}}
        {
          NI64 X60QlfX60Qh_173 = IL64(0);
          NI64 X60QiiX60Qh_174 = X60QlfX60Qh_173;
          if  (X60QiiX60Qh_174 <= X60QxX60Qh_172) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_175;
                {
                  {
                    X60QiiX60Qh_175 = (&shape_1.a_0[X60QiiX60Qh_174]);
                    returnLabelX60Qh_205: ;}}
                X60Qx_14.data_0[X60QiiX60Qh_174] = (*X60QiiX60Qh_175);}
              X60QiiX60Qh_174 = ((NI64)(X60QiiX60Qh_174 + IL64(1)));
              if (!(X60QiiX60Qh_174 <= X60QxX60Qh_172)) break;}}
          ;
          X60QiiX60Qh_176: ;}
        XC2QXB4QlxX60Qh_177: ;}
      ;
      returnLabelX60Qh_178: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshaped_0_bachjlq201(a_23, X60Qx_14, IL64(0));
  if  (X60QcanRaise_0.fld_0) {
    result_20.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_208 = X60QcanRaise_0.fld_1;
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
    {
      {
        if  ((!(X60Qx_14.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_212 = IL64(0);
            XC2QXB4QlxX60Qh_213: ;
            NB8 fencedX60Qh_214;
            {
              {
                fencedX60Qh_214 = NIM_FALSE;
                returnLabelX60Qh_217: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_14.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_214);}}
        ;
        returnLabelX60Qh_215: ;}}
    exc_0_sysvq0asl = X60QexitExc_26;
    return result_20;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_20.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_218 = (*X60Qlhs_11);
    {
      if  (destX60Qh_218) {
        NB8 X60QxX60Qh_219 = arcDec_0_sysvq0asl((&(*destX60Qh_218).r_00));
        if  (X60QxX60Qh_219) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_218).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_218);}
        ;}
      ;
      returnLabelX60Qh_220: ;}}
  (*X60Qlhs_11) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_221 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_221) = NIM_NIL;
      returnLabelX60Qh_222: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_225 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_225) {
            NB8 X60QxX60Qh_226 = arcDec_0_sysvq0asl((&(*destX60Qh_225).r_00));
            if  (X60QxX60Qh_226) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_225).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_225);}
            ;}
          ;
          returnLabelX60Qh_227: ;}}
      returnLabelX60Qh_224: ;}}
  {
    {
      if  ((!(X60Qx_14.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_229 = IL64(0);
          XC2QXB4QlxX60Qh_230: ;
          NB8 fencedX60Qh_231;
          {
            {
              fencedX60Qh_231 = NIM_FALSE;
              returnLabelX60Qh_234: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_14.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_231);}}
      ;
      returnLabelX60Qh_232: ;}}
  exc_0_sysvq0asl = X60QexitExc_27;
  return result_20;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_24, seq_0_Iotb7mc_alg6wab0a shape_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_21;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_237 = (&(*(&result_21)).fld_1);
        {
          (*destX60Qh_237) = NIM_NIL;
          returnLabelX60Qh_238: ;}}
      returnLabelX60Qh_236: ;}}
  result_21.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshaped_0_bachjlq201(a_24, shape_2, IL64(0));
  if  (X60QcanRaise_0.fld_0) {
    result_21.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_241 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_241) {
              NB8 X60QxX60Qh_242 = arcDec_0_sysvq0asl((&(*destX60Qh_241).r_00));
              if  (X60QxX60Qh_242) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_241).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_241);}
              ;}
            ;
            returnLabelX60Qh_243: ;}}
        returnLabelX60Qh_240: ;}}
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_21.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_244 = (*X60Qlhs_12);
    {
      if  (destX60Qh_244) {
        NB8 X60QxX60Qh_245 = arcDec_0_sysvq0asl((&(*destX60Qh_244).r_00));
        if  (X60QxX60Qh_245) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_244).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_244);}
        ;}
      ;
      returnLabelX60Qh_246: ;}}
  (*X60Qlhs_12) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_247 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_247) = NIM_NIL;
      returnLabelX60Qh_248: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_251 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_251) {
            NB8 X60QxX60Qh_252 = arcDec_0_sysvq0asl((&(*destX60Qh_251).r_00));
            if  (X60QxX60Qh_252) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_251).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_251);}
            ;}
          ;
          returnLabelX60Qh_253: ;}}
      returnLabelX60Qh_250: ;}}
  exc_0_sysvq0asl = X60QexitExc_29;
  return result_21;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_2_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_25, seq_0_Iotb7mc_alg6wab0a shape_3, NB8 copy_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_22;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_256 = (&(*(&result_22)).fld_1);
        {
          (*destX60Qh_256) = NIM_NIL;
          returnLabelX60Qh_257: ;}}
      returnLabelX60Qh_255: ;}}
  result_22.fld_0 = IL64(0);
  CopyMode_0_shahzjeb5 X60Qx_15;
  if  (copy_1) {
    {
      X60Qx_15 = IL64(1);}}
  else {
    {
      X60Qx_15 = IL64(2);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshaped_0_bachjlq201(a_25, shape_3, X60Qx_15);
  if  (X60QcanRaise_0.fld_0) {
    result_22.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_260 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_260) {
              NB8 X60QxX60Qh_261 = arcDec_0_sysvq0asl((&(*destX60Qh_260).r_00));
              if  (X60QxX60Qh_261) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_260).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_260);}
              ;}
            ;
            returnLabelX60Qh_262: ;}}
        returnLabelX60Qh_259: ;}}
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_13 = (&result_22.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_263 = (*X60Qlhs_13);
    {
      if  (destX60Qh_263) {
        NB8 X60QxX60Qh_264 = arcDec_0_sysvq0asl((&(*destX60Qh_263).r_00));
        if  (X60QxX60Qh_264) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_263).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_263);}
        ;}
      ;
      returnLabelX60Qh_265: ;}}
  (*X60Qlhs_13) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_266 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_266) = NIM_NIL;
      returnLabelX60Qh_267: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_270 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_270) {
            NB8 X60QxX60Qh_271 = arcDec_0_sysvq0asl((&(*destX60Qh_270).r_00));
            if  (X60QxX60Qh_271) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_270).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_270);}
            ;}
          ;
          returnLabelX60Qh_272: ;}}
      returnLabelX60Qh_269: ;}}
  exc_0_sysvq0asl = X60QexitExc_31;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_3_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_26, openArray_0_Ij9i6zj_alg6wab0a shape_4, NB8 copy_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_23;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_275 = (&(*(&result_23)).fld_1);
        {
          (*destX60Qh_275) = NIM_NIL;
          returnLabelX60Qh_276: ;}}
      returnLabelX60Qh_274: ;}}
  result_23.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_16;
  {
    {
      {
        NI64 sizeX60Qh_286 = shape_4.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_286))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_286 == IL64(0)) {
                X60Qx_16 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_286, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_291;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_297;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_286, sizeof(NI64), &X60QconstRefTempX60Qh_297);
                    memSizeX60Qh_291 = X60QconstRefTempX60Qh_297;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_299;}
                    ;
                    XC2QXB4QczX60Qh_298: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_286))) {
                      goto XC2QXB4QceX60Qh_300;}
                    ;
                    XC2QXB4QctX60Qh_299: ;
                    {
                      memSizeX60Qh_291 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_300: ;
                    returnLabelX60Qh_301: ;}}
                void* X60QxX60Qh_292 = alloc_1_sysvq0asl(memSizeX60Qh_291);
                X60Qx_16 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_286, .data_0 = ((NI64*)X60QxX60Qh_292)}
                ;
                if  ((!(X60Qx_16.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_293 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_16.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_291);}
                ;}
              ;
              returnLabelX60Qh_294: ;}}
          returnLabelX60Qh_288: ;}}
      if  ((!(X60Qx_16.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_279;
        {
          {
            NI64 X60QxX60Qh_304;
            {
              {
                X60QxX60Qh_304 = shape_4.len_0;
                returnLabelX60Qh_308: ;}}
            X60QxX60Qh_279 = ((NI64)(X60QxX60Qh_304 - IL64(1)));
            returnLabelX60Qh_305: ;}}
        {
          NI64 X60QlfX60Qh_280 = IL64(0);
          NI64 X60QiiX60Qh_281 = X60QlfX60Qh_280;
          if  (X60QiiX60Qh_281 <= X60QxX60Qh_279) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_282;
                {
                  {
                    X60QiiX60Qh_282 = (&shape_4.a_0[X60QiiX60Qh_281]);
                    returnLabelX60Qh_312: ;}}
                X60Qx_16.data_0[X60QiiX60Qh_281] = (*X60QiiX60Qh_282);}
              X60QiiX60Qh_281 = ((NI64)(X60QiiX60Qh_281 + IL64(1)));
              if (!(X60QiiX60Qh_281 <= X60QxX60Qh_279)) break;}}
          ;
          X60QiiX60Qh_283: ;}
        XC2QXB4QlxX60Qh_284: ;}
      ;
      returnLabelX60Qh_285: ;}}
  CopyMode_0_shahzjeb5 X60Qx_17;
  if  (copy_2) {
    {
      X60Qx_17 = IL64(1);}}
  else {
    {
      X60Qx_17 = IL64(2);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshaped_0_bachjlq201(a_26, X60Qx_16, X60Qx_17);
  if  (X60QcanRaise_0.fld_0) {
    result_23.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_315 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_315) {
              NB8 X60QxX60Qh_316 = arcDec_0_sysvq0asl((&(*destX60Qh_315).r_00));
              if  (X60QxX60Qh_316) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_315).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_315);}
              ;}
            ;
            returnLabelX60Qh_317: ;}}
        returnLabelX60Qh_314: ;}}
    {
      {
        if  ((!(X60Qx_16.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_319 = IL64(0);
            XC2QXB4QlxX60Qh_320: ;
            NB8 fencedX60Qh_321;
            {
              {
                fencedX60Qh_321 = NIM_FALSE;
                returnLabelX60Qh_324: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_16.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_321);}}
        ;
        returnLabelX60Qh_322: ;}}
    exc_0_sysvq0asl = X60QexitExc_32;
    return result_23;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_14 = (&result_23.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_325 = (*X60Qlhs_14);
    {
      if  (destX60Qh_325) {
        NB8 X60QxX60Qh_326 = arcDec_0_sysvq0asl((&(*destX60Qh_325).r_00));
        if  (X60QxX60Qh_326) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_325).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_325);}
        ;}
      ;
      returnLabelX60Qh_327: ;}}
  (*X60Qlhs_14) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_328 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_328) = NIM_NIL;
      returnLabelX60Qh_329: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_332 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_332) {
            NB8 X60QxX60Qh_333 = arcDec_0_sysvq0asl((&(*destX60Qh_332).r_00));
            if  (X60QxX60Qh_333) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_332).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_332);}
            ;}
          ;
          returnLabelX60Qh_334: ;}}
      returnLabelX60Qh_331: ;}}
  {
    {
      if  ((!(X60Qx_16.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_336 = IL64(0);
          XC2QXB4QlxX60Qh_337: ;
          NB8 fencedX60Qh_338;
          {
            {
              fencedX60Qh_338 = NIM_FALSE;
              returnLabelX60Qh_341: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_16.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_338);}}
      ;
      returnLabelX60Qh_339: ;}}
  exc_0_sysvq0asl = X60QexitExc_33;
  return result_23;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permuteDims_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_27, openArray_0_Ij9i6zj_alg6wab0a axes_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_24;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_344 = (&(*(&result_24)).fld_1);
        {
          (*destX60Qh_344) = NIM_NIL;
          returnLabelX60Qh_345: ;}}
      returnLabelX60Qh_343: ;}}
  result_24.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_18;
  {
    {
      {
        NI64 sizeX60Qh_355 = axes_1.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_355))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_355 == IL64(0)) {
                X60Qx_18 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_355, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_360;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_366;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_355, sizeof(NI64), &X60QconstRefTempX60Qh_366);
                    memSizeX60Qh_360 = X60QconstRefTempX60Qh_366;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_368;}
                    ;
                    XC2QXB4QczX60Qh_367: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_355))) {
                      goto XC2QXB4QceX60Qh_369;}
                    ;
                    XC2QXB4QctX60Qh_368: ;
                    {
                      memSizeX60Qh_360 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_369: ;
                    returnLabelX60Qh_370: ;}}
                void* X60QxX60Qh_361 = alloc_1_sysvq0asl(memSizeX60Qh_360);
                X60Qx_18 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_355, .data_0 = ((NI64*)X60QxX60Qh_361)}
                ;
                if  ((!(X60Qx_18.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_362 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_18.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_360);}
                ;}
              ;
              returnLabelX60Qh_363: ;}}
          returnLabelX60Qh_357: ;}}
      if  ((!(X60Qx_18.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_348;
        {
          {
            NI64 X60QxX60Qh_373;
            {
              {
                X60QxX60Qh_373 = axes_1.len_0;
                returnLabelX60Qh_377: ;}}
            X60QxX60Qh_348 = ((NI64)(X60QxX60Qh_373 - IL64(1)));
            returnLabelX60Qh_374: ;}}
        {
          NI64 X60QlfX60Qh_349 = IL64(0);
          NI64 X60QiiX60Qh_350 = X60QlfX60Qh_349;
          if  (X60QiiX60Qh_350 <= X60QxX60Qh_348) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_351;
                {
                  {
                    X60QiiX60Qh_351 = (&axes_1.a_0[X60QiiX60Qh_350]);
                    returnLabelX60Qh_381: ;}}
                X60Qx_18.data_0[X60QiiX60Qh_350] = (*X60QiiX60Qh_351);}
              X60QiiX60Qh_350 = ((NI64)(X60QiiX60Qh_350 + IL64(1)));
              if (!(X60QiiX60Qh_350 <= X60QxX60Qh_348)) break;}}
          ;
          X60QiiX60Qh_352: ;}
        XC2QXB4QlxX60Qh_353: ;}
      ;
      returnLabelX60Qh_354: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = permuteAt_0_dis5o5k5u1(a_27, X60Qx_18);
  if  (X60QcanRaise_0.fld_0) {
    result_24.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_384 = X60QcanRaise_0.fld_1;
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
    {
      {
        if  ((!(X60Qx_18.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_388 = IL64(0);
            XC2QXB4QlxX60Qh_389: ;
            NB8 fencedX60Qh_390;
            {
              {
                fencedX60Qh_390 = NIM_FALSE;
                returnLabelX60Qh_393: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_18.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_390);}}
        ;
        returnLabelX60Qh_391: ;}}
    exc_0_sysvq0asl = X60QexitExc_34;
    return result_24;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&result_24.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_394 = (*X60Qlhs_15);
    {
      if  (destX60Qh_394) {
        NB8 X60QxX60Qh_395 = arcDec_0_sysvq0asl((&(*destX60Qh_394).r_00));
        if  (X60QxX60Qh_395) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_394).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_394);}
        ;}
      ;
      returnLabelX60Qh_396: ;}}
  (*X60Qlhs_15) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_397 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_397) = NIM_NIL;
      returnLabelX60Qh_398: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_401 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_401) {
            NB8 X60QxX60Qh_402 = arcDec_0_sysvq0asl((&(*destX60Qh_401).r_00));
            if  (X60QxX60Qh_402) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_401).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_401);}
            ;}
          ;
          returnLabelX60Qh_403: ;}}
      returnLabelX60Qh_400: ;}}
  {
    {
      if  ((!(X60Qx_18.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_405 = IL64(0);
          XC2QXB4QlxX60Qh_406: ;
          NB8 fencedX60Qh_407;
          {
            {
              fencedX60Qh_407 = NIM_FALSE;
              returnLabelX60Qh_410: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_18.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_407);}}
      ;
      returnLabelX60Qh_408: ;}}
  exc_0_sysvq0asl = X60QexitExc_35;
  return result_24;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permuteDims_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_28, seq_0_Iotb7mc_alg6wab0a axes_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_25;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_413 = (&(*(&result_25)).fld_1);
        {
          (*destX60Qh_413) = NIM_NIL;
          returnLabelX60Qh_414: ;}}
      returnLabelX60Qh_412: ;}}
  result_25.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = permuteAt_0_dis5o5k5u1(a_28, axes_2);
  if  (X60QcanRaise_0.fld_0) {
    result_25.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_417 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_417) {
              NB8 X60QxX60Qh_418 = arcDec_0_sysvq0asl((&(*destX60Qh_417).r_00));
              if  (X60QxX60Qh_418) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_417).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_417);}
              ;}
            ;
            returnLabelX60Qh_419: ;}}
        returnLabelX60Qh_416: ;}}
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_25;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_25.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_420 = (*X60Qlhs_16);
    {
      if  (destX60Qh_420) {
        NB8 X60QxX60Qh_421 = arcDec_0_sysvq0asl((&(*destX60Qh_420).r_00));
        if  (X60QxX60Qh_421) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_420).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_420);}
        ;}
      ;
      returnLabelX60Qh_422: ;}}
  (*X60Qlhs_16) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_423 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_423) = NIM_NIL;
      returnLabelX60Qh_424: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_427 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_427) {
            NB8 X60QxX60Qh_428 = arcDec_0_sysvq0asl((&(*destX60Qh_427).r_00));
            if  (X60QxX60Qh_428) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_427).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_427);}
            ;}
          ;
          returnLabelX60Qh_429: ;}}
      returnLabelX60Qh_426: ;}}
  exc_0_sysvq0asl = X60QexitExc_37;
  return result_25;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slice_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_29, NI64 axis_1, NI64 start_0, NI64 stop_0, NI64 step_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_26;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_432 = (&(*(&result_26)).fld_1);
        {
          (*destX60Qh_432) = NIM_NIL;
          returnLabelX60Qh_433: ;}}
      returnLabelX60Qh_431: ;}}
  result_26.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = sliceAt_0_dis5o5k5u1(a_29, axis_1, start_0, stop_0, step_0);
  if  (X60QcanRaise_0.fld_0) {
    result_26.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_436 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_436) {
              NB8 X60QxX60Qh_437 = arcDec_0_sysvq0asl((&(*destX60Qh_436).r_00));
              if  (X60QxX60Qh_437) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_436).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_436);}
              ;}
            ;
            returnLabelX60Qh_438: ;}}
        returnLabelX60Qh_435: ;}}
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_26;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&result_26.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_439 = (*X60Qlhs_17);
    {
      if  (destX60Qh_439) {
        NB8 X60QxX60Qh_440 = arcDec_0_sysvq0asl((&(*destX60Qh_439).r_00));
        if  (X60QxX60Qh_440) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_439).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_439);}
        ;}
      ;
      returnLabelX60Qh_441: ;}}
  (*X60Qlhs_17) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_442 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_442) = NIM_NIL;
      returnLabelX60Qh_443: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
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
  exc_0_sysvq0asl = X60QexitExc_39;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pick_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_30, NI64 axis_2, NI64 at_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_27;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_451 = (&(*(&result_27)).fld_1);
        {
          (*destX60Qh_451) = NIM_NIL;
          returnLabelX60Qh_452: ;}}
      returnLabelX60Qh_450: ;}}
  result_27.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pickAt_0_dis5o5k5u1(a_30, axis_2, at_0);
  if  (X60QcanRaise_0.fld_0) {
    result_27.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_455 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_455) {
              NB8 X60QxX60Qh_456 = arcDec_0_sysvq0asl((&(*destX60Qh_455).r_00));
              if  (X60QxX60Qh_456) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_455).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_455);}
              ;}
            ;
            returnLabelX60Qh_457: ;}}
        returnLabelX60Qh_454: ;}}
    exc_0_sysvq0asl = X60QexitExc_40;
    return result_27;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_27.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_458 = (*X60Qlhs_18);
    {
      if  (destX60Qh_458) {
        NB8 X60QxX60Qh_459 = arcDec_0_sysvq0asl((&(*destX60Qh_458).r_00));
        if  (X60QxX60Qh_459) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_458).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_458);}
        ;}
      ;
      returnLabelX60Qh_460: ;}}
  (*X60Qlhs_18) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_461 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_461) = NIM_NIL;
      returnLabelX60Qh_462: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_465 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_465) {
            NB8 X60QxX60Qh_466 = arcDec_0_sysvq0asl((&(*destX60Qh_465).r_00));
            if  (X60QxX60Qh_466) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_465).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_465);}
            ;}
          ;
          returnLabelX60Qh_467: ;}}
      returnLabelX60Qh_464: ;}}
  exc_0_sysvq0asl = X60QexitExc_41;
  return result_27;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm broadcastTo_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_31, openArray_0_Ij9i6zj_alg6wab0a shape_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_28;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_470 = (&(*(&result_28)).fld_1);
        {
          (*destX60Qh_470) = NIM_NIL;
          returnLabelX60Qh_471: ;}}
      returnLabelX60Qh_469: ;}}
  result_28.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_19;
  {
    {
      {
        NI64 sizeX60Qh_481 = shape_5.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_481))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_481 == IL64(0)) {
                X60Qx_19 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_481, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_486;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_492;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_481, sizeof(NI64), &X60QconstRefTempX60Qh_492);
                    memSizeX60Qh_486 = X60QconstRefTempX60Qh_492;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_494;}
                    ;
                    XC2QXB4QczX60Qh_493: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_481))) {
                      goto XC2QXB4QceX60Qh_495;}
                    ;
                    XC2QXB4QctX60Qh_494: ;
                    {
                      memSizeX60Qh_486 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_495: ;
                    returnLabelX60Qh_496: ;}}
                void* X60QxX60Qh_487 = alloc_1_sysvq0asl(memSizeX60Qh_486);
                X60Qx_19 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_481, .data_0 = ((NI64*)X60QxX60Qh_487)}
                ;
                if  ((!(X60Qx_19.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_488 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_19.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_486);}
                ;}
              ;
              returnLabelX60Qh_489: ;}}
          returnLabelX60Qh_483: ;}}
      if  ((!(X60Qx_19.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_474;
        {
          {
            NI64 X60QxX60Qh_499;
            {
              {
                X60QxX60Qh_499 = shape_5.len_0;
                returnLabelX60Qh_503: ;}}
            X60QxX60Qh_474 = ((NI64)(X60QxX60Qh_499 - IL64(1)));
            returnLabelX60Qh_500: ;}}
        {
          NI64 X60QlfX60Qh_475 = IL64(0);
          NI64 X60QiiX60Qh_476 = X60QlfX60Qh_475;
          if  (X60QiiX60Qh_476 <= X60QxX60Qh_474) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_477;
                {
                  {
                    X60QiiX60Qh_477 = (&shape_5.a_0[X60QiiX60Qh_476]);
                    returnLabelX60Qh_507: ;}}
                X60Qx_19.data_0[X60QiiX60Qh_476] = (*X60QiiX60Qh_477);}
              X60QiiX60Qh_476 = ((NI64)(X60QiiX60Qh_476 + IL64(1)));
              if (!(X60QiiX60Qh_476 <= X60QxX60Qh_474)) break;}}
          ;
          X60QiiX60Qh_478: ;}
        XC2QXB4QlxX60Qh_479: ;}
      ;
      returnLabelX60Qh_480: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = broadcastToAt_0_dis5o5k5u1(a_31, X60Qx_19);
  if  (X60QcanRaise_0.fld_0) {
    result_28.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_510 = X60QcanRaise_0.fld_1;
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
        if  ((!(X60Qx_19.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_514 = IL64(0);
            XC2QXB4QlxX60Qh_515: ;
            NB8 fencedX60Qh_516;
            {
              {
                fencedX60Qh_516 = NIM_FALSE;
                returnLabelX60Qh_519: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_19.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_516);}}
        ;
        returnLabelX60Qh_517: ;}}
    exc_0_sysvq0asl = X60QexitExc_42;
    return result_28;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_19 = (&result_28.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_520 = (*X60Qlhs_19);
    {
      if  (destX60Qh_520) {
        NB8 X60QxX60Qh_521 = arcDec_0_sysvq0asl((&(*destX60Qh_520).r_00));
        if  (X60QxX60Qh_521) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_520).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_520);}
        ;}
      ;
      returnLabelX60Qh_522: ;}}
  (*X60Qlhs_19) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_523 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_523) = NIM_NIL;
      returnLabelX60Qh_524: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_527 = X60QcanRaise_0.fld_1;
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
  {
    {
      if  ((!(X60Qx_19.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_531 = IL64(0);
          XC2QXB4QlxX60Qh_532: ;
          NB8 fencedX60Qh_533;
          {
            {
              fencedX60Qh_533 = NIM_FALSE;
              returnLabelX60Qh_536: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_19.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_533);}}
      ;
      returnLabelX60Qh_534: ;}}
  exc_0_sysvq0asl = X60QexitExc_43;
  return result_28;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm broadcastTo_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_32, seq_0_Iotb7mc_alg6wab0a shape_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_29;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_539 = (&(*(&result_29)).fld_1);
        {
          (*destX60Qh_539) = NIM_NIL;
          returnLabelX60Qh_540: ;}}
      returnLabelX60Qh_538: ;}}
  result_29.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = broadcastToAt_0_dis5o5k5u1(a_32, shape_6);
  if  (X60QcanRaise_0.fld_0) {
    result_29.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_543 = X60QcanRaise_0.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_44;
    return result_29;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_20 = (&result_29.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_546 = (*X60Qlhs_20);
    {
      if  (destX60Qh_546) {
        NB8 X60QxX60Qh_547 = arcDec_0_sysvq0asl((&(*destX60Qh_546).r_00));
        if  (X60QxX60Qh_547) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_546).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_546);}
        ;}
      ;
      returnLabelX60Qh_548: ;}}
  (*X60Qlhs_20) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_549 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_549) = NIM_NIL;
      returnLabelX60Qh_550: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_553 = X60QcanRaise_0.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_45;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm diagonal_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, NI64 offset_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_30;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_558 = (&(*(&result_30)).fld_1);
        {
          (*destX60Qh_558) = NIM_NIL;
          returnLabelX60Qh_559: ;}}
      returnLabelX60Qh_557: ;}}
  result_30.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = diagonalAt_0_dis5o5k5u1(x_0, offset_0);
  if  (X60QcanRaise_0.fld_0) {
    result_30.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_562 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_562) {
              NB8 X60QxX60Qh_563 = arcDec_0_sysvq0asl((&(*destX60Qh_562).r_00));
              if  (X60QxX60Qh_563) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_562).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_562);}
              ;}
            ;
            returnLabelX60Qh_564: ;}}
        returnLabelX60Qh_561: ;}}
    exc_0_sysvq0asl = X60QexitExc_46;
    return result_30;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_21 = (&result_30.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_565 = (*X60Qlhs_21);
    {
      if  (destX60Qh_565) {
        NB8 X60QxX60Qh_566 = arcDec_0_sysvq0asl((&(*destX60Qh_565).r_00));
        if  (X60QxX60Qh_566) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_565).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_565);}
        ;}
      ;
      returnLabelX60Qh_567: ;}}
  (*X60Qlhs_21) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_568 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_568) = NIM_NIL;
      returnLabelX60Qh_569: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_572 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_572) {
            NB8 X60QxX60Qh_573 = arcDec_0_sysvq0asl((&(*destX60Qh_572).r_00));
            if  (X60QxX60Qh_573) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_572).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_572);}
            ;}
          ;
          returnLabelX60Qh_574: ;}}
      returnLabelX60Qh_571: ;}}
  exc_0_sysvq0asl = X60QexitExc_47;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm filled_0_bachjlq201(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_7, Scalar_0_scaaox7jj* s_1, Backend_0_dis5o5k5u1 backend_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_31;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_577 = (&(*(&result_31)).fld_1);
        {
          (*destX60Qh_577) = NIM_NIL;
          returnLabelX60Qh_578: ;}}
      returnLabelX60Qh_576: ;}}
  result_31.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkHeld_0_defnmf4di(dtype_0, backend_1);
  if  (X60QcanRaise_0) {
    result_31.fld_0 = X60QcanRaise_0;
    return result_31;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = filledAt_0_dis5o5k5u1(dtype_0, shape_7, (&(*s_1)), backend_1);
  if  (X60QcanRaise_1.fld_0) {
    result_31.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_581 = X60QcanRaise_1.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_48;
    return result_31;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&result_31.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_584 = (*X60Qlhs_22);
    {
      if  (destX60Qh_584) {
        NB8 X60QxX60Qh_585 = arcDec_0_sysvq0asl((&(*destX60Qh_584).r_00));
        if  (X60QxX60Qh_585) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_584).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_584);}
        ;}
      ;
      returnLabelX60Qh_586: ;}}
  (*X60Qlhs_22) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_587 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_587) = NIM_NIL;
      returnLabelX60Qh_588: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_591 = X60QcanRaise_1.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_49;
  return result_31;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm select_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* c_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_33, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_10){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_32;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_596 = (&(*(&result_32)).fld_1);
        {
          (*destX60Qh_596) = NIM_NIL;
          returnLabelX60Qh_597: ;}}
      returnLabelX60Qh_595: ;}}
  result_32.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 111542002022149ull, .more_0 = NIM_NIL}
  , c_1, a_33);
  if  (X60QcanRaise_0) {
    result_32.fld_0 = X60QcanRaise_0;
    return result_32;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 111542002022149ull, .more_0 = NIM_NIL}
  , a_33, b_10);
  if  (X60QcanRaise_1) {
    result_32.fld_0 = X60QcanRaise_1;
    return result_32;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = selectAt_0_dis5o5k5u1(c_1, a_33, b_10);
  if  (X60QcanRaise_2.fld_0) {
    result_32.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_600 = X60QcanRaise_2.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_50;
    return result_32;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_23 = (&result_32.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_603 = (*X60Qlhs_23);
    {
      if  (destX60Qh_603) {
        NB8 X60QxX60Qh_604 = arcDec_0_sysvq0asl((&(*destX60Qh_603).r_00));
        if  (X60QxX60Qh_604) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_603).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_603);}
        ;}
      ;
      returnLabelX60Qh_605: ;}}
  (*X60Qlhs_23) = X60QcanRaise_2.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_606 = (&X60QcanRaise_2.fld_1);
    {
      (*destX60Qh_606) = NIM_NIL;
      returnLabelX60Qh_607: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_610 = X60QcanRaise_2.fld_1;
        {
          if  (destX60Qh_610) {
            NB8 X60QxX60Qh_611 = arcDec_0_sysvq0asl((&(*destX60Qh_610).r_00));
            if  (X60QxX60Qh_611) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_610).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_610);}
            ;}
          ;
          returnLabelX60Qh_612: ;}}
      returnLabelX60Qh_609: ;}}
  exc_0_sysvq0asl = X60QexitExc_51;
  return result_32;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reduce_0_bachjlq201(ReduceOp_0_opsouyxpu op_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_34, seq_0_Iotb7mc_alg6wab0a axes_3, NB8 keepdims_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_33;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_615 = (&(*(&result_33)).fld_1);
        {
          (*destX60Qh_615) = NIM_NIL;
          returnLabelX60Qh_616: ;}}
      returnLabelX60Qh_614: ;}}
  result_33.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reduceAt_0_dis5o5k5u1(op_4, a_34, axes_3, keepdims_0);
  if  (X60QcanRaise_0.fld_0) {
    result_33.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_619 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_619) {
              NB8 X60QxX60Qh_620 = arcDec_0_sysvq0asl((&(*destX60Qh_619).r_00));
              if  (X60QxX60Qh_620) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_619).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_619);}
              ;}
            ;
            returnLabelX60Qh_621: ;}}
        returnLabelX60Qh_618: ;}}
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_33;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_33.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_622 = (*X60Qlhs_24);
    {
      if  (destX60Qh_622) {
        NB8 X60QxX60Qh_623 = arcDec_0_sysvq0asl((&(*destX60Qh_622).r_00));
        if  (X60QxX60Qh_623) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_622).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_622);}
        ;}
      ;
      returnLabelX60Qh_624: ;}}
  (*X60Qlhs_24) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_625 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_625) = NIM_NIL;
      returnLabelX60Qh_626: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_629 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_629) {
            NB8 X60QxX60Qh_630 = arcDec_0_sysvq0asl((&(*destX60Qh_629).r_00));
            if  (X60QxX60Qh_630) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_629).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_629);}
            ;}
          ;
          returnLabelX60Qh_631: ;}}
      returnLabelX60Qh_628: ;}}
  exc_0_sysvq0asl = X60QexitExc_53;
  return result_33;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm scan_0_bachjlq201(ReduceOp_0_opsouyxpu op_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_35, NI64 axis_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_34;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_634 = (&(*(&result_34)).fld_1);
        {
          (*destX60Qh_634) = NIM_NIL;
          returnLabelX60Qh_635: ;}}
      returnLabelX60Qh_633: ;}}
  result_34.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = scanAt_0_dis5o5k5u1(op_5, a_35, axis_3);
  if  (X60QcanRaise_0.fld_0) {
    result_34.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_638 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_638) {
              NB8 X60QxX60Qh_639 = arcDec_0_sysvq0asl((&(*destX60Qh_638).r_00));
              if  (X60QxX60Qh_639) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_638).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_638);}
              ;}
            ;
            returnLabelX60Qh_640: ;}}
        returnLabelX60Qh_637: ;}}
    exc_0_sysvq0asl = X60QexitExc_54;
    return result_34;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_25 = (&result_34.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_641 = (*X60Qlhs_25);
    {
      if  (destX60Qh_641) {
        NB8 X60QxX60Qh_642 = arcDec_0_sysvq0asl((&(*destX60Qh_641).r_00));
        if  (X60QxX60Qh_642) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_641).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_641);}
        ;}
      ;
      returnLabelX60Qh_643: ;}}
  (*X60Qlhs_25) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_644 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_644) = NIM_NIL;
      returnLabelX60Qh_645: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_648 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_648) {
            NB8 X60QxX60Qh_649 = arcDec_0_sysvq0asl((&(*destX60Qh_648).r_00));
            if  (X60QxX60Qh_649) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_648).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_648);}
            ;}
          ;
          returnLabelX60Qh_650: ;}}
      returnLabelX60Qh_647: ;}}
  exc_0_sysvq0asl = X60QexitExc_55;
  return result_34;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm join_0_bachjlq201(openArray_0_Ilo3aqy1_ans73xenm parts_0, NI64 axis_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_35;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_653 = (&(*(&result_35)).fld_1);
        {
          (*destX60Qh_653) = NIM_NIL;
          returnLabelX60Qh_654: ;}}
      returnLabelX60Qh_652: ;}}
  result_35.fld_0 = IL64(0);
  NI64 X60Qx_20;
  {
    {
      X60Qx_20 = parts_0.len_0;
      returnLabelX60Qh_657: ;}}
  if  (X60Qx_20 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 2338601186194580478ull, .more_0 = (&strlit_0_I17883574211965450980_bachjlq201)}
      );
      if  (X60QcanRaise_0) {
        result_35.fld_0 = X60QcanRaise_0;
        return result_35;}
      ;}}
  ;
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = parts_0.len_0;
        returnLabelX60Qh_660: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_2;
          {
            {
              X60Qii_2 = (&parts_0.a_0[X60Qii_0]);
              returnLabelX60Qh_664: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_4;
            {
              {
                X60Qii_4 = (&parts_0.a_0[IL64(0)]);
                returnLabelX60Qh_668: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
              .bytes_0 = 32758176980886278ull, .more_0 = NIM_NIL}
            , (*X60Qii_4), (*X60Qii_2));
            if  (X60QcanRaise_1) {
              result_35.fld_0 = X60QcanRaise_1;
              return result_35;}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = parts_0.len_0;
            returnLabelX60Qh_671: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = joinAt_0_dis5o5k5u1(parts_0, axis_4);
  if  (X60QcanRaise_2.fld_0) {
    result_35.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_674 = X60QcanRaise_2.fld_1;
          {
            if  (destX60Qh_674) {
              NB8 X60QxX60Qh_675 = arcDec_0_sysvq0asl((&(*destX60Qh_674).r_00));
              if  (X60QxX60Qh_675) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_674).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_674);}
              ;}
            ;
            returnLabelX60Qh_676: ;}}
        returnLabelX60Qh_673: ;}}
    exc_0_sysvq0asl = X60QexitExc_56;
    return result_35;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_26 = (&result_35.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_677 = (*X60Qlhs_26);
    {
      if  (destX60Qh_677) {
        NB8 X60QxX60Qh_678 = arcDec_0_sysvq0asl((&(*destX60Qh_677).r_00));
        if  (X60QxX60Qh_678) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_677).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_677);}
        ;}
      ;
      returnLabelX60Qh_679: ;}}
  (*X60Qlhs_26) = X60QcanRaise_2.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_680 = (&X60QcanRaise_2.fld_1);
    {
      (*destX60Qh_680) = NIM_NIL;
      returnLabelX60Qh_681: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_684 = X60QcanRaise_2.fld_1;
        {
          if  (destX60Qh_684) {
            NB8 X60QxX60Qh_685 = arcDec_0_sysvq0asl((&(*destX60Qh_684).r_00));
            if  (X60QxX60Qh_685) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_684).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_684);}
            ;}
          ;
          returnLabelX60Qh_686: ;}}
      returnLabelX60Qh_683: ;}}
  exc_0_sysvq0asl = X60QexitExc_57;
  return result_35;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm take_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* indices_0, NI64 axis_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_37;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_689 = (&(*(&result_37)).fld_1);
        {
          (*destX60Qh_689) = NIM_NIL;
          returnLabelX60Qh_690: ;}}
      returnLabelX60Qh_688: ;}}
  result_37.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 435593245700ull, .more_0 = NIM_NIL}
  , x_1, indices_0);
  if  (X60QcanRaise_0) {
    result_37.fld_0 = X60QcanRaise_0;
    return result_37;}
  ;
  DType_0_dtyez3dct1 X60Qx_22;
  {
    {
      X60Qx_22 = dtypeAt_0_dis5o5k5u1(indices_0);
      returnLabelX60Qh_693: ;}}
  if  (X60Qx_22 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 7306085893296513534ull, .more_0 = (&strlit_0_I10008350220262518308_bachjlq201)}
      );
      if  (X60QcanRaise_1) {
        result_37.fld_0 = X60QcanRaise_1;
        return result_37;}
      ;}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = takeAt_0_dis5o5k5u1(x_1, indices_0, axis_5);
  if  (X60QcanRaise_2.fld_0) {
    result_37.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_696 = X60QcanRaise_2.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_58;
    return result_37;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_27 = (&result_37.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_699 = (*X60Qlhs_27);
    {
      if  (destX60Qh_699) {
        NB8 X60QxX60Qh_700 = arcDec_0_sysvq0asl((&(*destX60Qh_699).r_00));
        if  (X60QxX60Qh_700) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_699).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_699);}
        ;}
      ;
      returnLabelX60Qh_701: ;}}
  (*X60Qlhs_27) = X60QcanRaise_2.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_702 = (&X60QcanRaise_2.fld_1);
    {
      (*destX60Qh_702) = NIM_NIL;
      returnLabelX60Qh_703: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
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
  exc_0_sysvq0asl = X60QexitExc_59;
  return result_37;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm takeWhere_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* mask_1, NI64 axis_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_38;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_711 = (&(*(&result_38)).fld_1);
        {
          (*destX60Qh_711) = NIM_NIL;
          returnLabelX60Qh_712: ;}}
      returnLabelX60Qh_710: ;}}
  result_38.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 30244684787900678ull, .more_0 = NIM_NIL}
  , x_2, mask_1);
  if  (X60QcanRaise_0) {
    result_38.fld_0 = X60QcanRaise_0;
    return result_38;}
  ;
  DType_0_dtyez3dct1 X60Qx_23;
  {
    {
      X60Qx_23 = dtypeAt_0_dis5o5k5u1(mask_1);
      returnLabelX60Qh_715: ;}}
  if  ((!(X60Qx_23 == IL64(0)))) {
    {
      DType_0_dtyez3dct1 X60Qx_24;
      {
        {
          X60Qx_24 = dtypeAt_0_dis5o5k5u1(mask_1);
          returnLabelX60Qh_718: ;}}
      string_0_sysvq0asl X60Qx_25 = name_0_dtyez3dct1(X60Qx_24);
      string_0_sysvq0asl X60Qx_26 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 2336087694001594878ull, .more_0 = (&strlit_0_I4692855411580883401_bachjlq201)}
      , X60Qx_25);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_26);
      if  (X60QcanRaise_1) {
        result_38.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_26);
        nimStrDestroy(X60Qx_25);
        exc_0_sysvq0asl = X60QexitExc_60;
        return result_38;}
      ;
      nimStrDestroy(X60Qx_26);
      nimStrDestroy(X60Qx_25);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = takeAt_0_dis5o5k5u1(x_2, mask_1, axis_6);
  if  (X60QcanRaise_2.fld_0) {
    result_38.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_721 = X60QcanRaise_2.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_61;
    return result_38;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&result_38.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_724 = (*X60Qlhs_28);
    {
      if  (destX60Qh_724) {
        NB8 X60QxX60Qh_725 = arcDec_0_sysvq0asl((&(*destX60Qh_724).r_00));
        if  (X60QxX60Qh_725) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_724).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_724);}
        ;}
      ;
      returnLabelX60Qh_726: ;}}
  (*X60Qlhs_28) = X60QcanRaise_2.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_727 = (&X60QcanRaise_2.fld_1);
    {
      (*destX60Qh_727) = NIM_NIL;
      returnLabelX60Qh_728: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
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
  exc_0_sysvq0asl = X60QexitExc_62;
  return result_38;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sort_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, NI64 axis_7, NB8 descending_0, NB8 stable_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_39;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_736 = (&(*(&result_39)).fld_1);
        {
          (*destX60Qh_736) = NIM_NIL;
          returnLabelX60Qh_737: ;}}
      returnLabelX60Qh_735: ;}}
  result_39.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = sortAt_0_dis5o5k5u1(x_3, axis_7, descending_0);
  if  (X60QcanRaise_0.fld_0) {
    result_39.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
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
    exc_0_sysvq0asl = X60QexitExc_63;
    return result_39;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_29 = (&result_39.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_743 = (*X60Qlhs_29);
    {
      if  (destX60Qh_743) {
        NB8 X60QxX60Qh_744 = arcDec_0_sysvq0asl((&(*destX60Qh_743).r_00));
        if  (X60QxX60Qh_744) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_743).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_743);}
        ;}
      ;
      returnLabelX60Qh_745: ;}}
  (*X60Qlhs_29) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_746 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_746) = NIM_NIL;
      returnLabelX60Qh_747: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_750 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_750) {
            NB8 X60QxX60Qh_751 = arcDec_0_sysvq0asl((&(*destX60Qh_750).r_00));
            if  (X60QxX60Qh_751) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_750).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_750);}
            ;}
          ;
          returnLabelX60Qh_752: ;}}
      returnLabelX60Qh_749: ;}}
  exc_0_sysvq0asl = X60QexitExc_64;
  return result_39;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argsort_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, NI64 axis_8, NB8 descending_1, NB8 stable_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_40;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_755 = (&(*(&result_40)).fld_1);
        {
          (*destX60Qh_755) = NIM_NIL;
          returnLabelX60Qh_756: ;}}
      returnLabelX60Qh_754: ;}}
  result_40.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = argsortAt_0_dis5o5k5u1(x_4, axis_8, descending_1);
  if  (X60QcanRaise_0.fld_0) {
    result_40.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_759 = X60QcanRaise_0.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_65;
    return result_40;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_40.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_762 = (*X60Qlhs_30);
    {
      if  (destX60Qh_762) {
        NB8 X60QxX60Qh_763 = arcDec_0_sysvq0asl((&(*destX60Qh_762).r_00));
        if  (X60QxX60Qh_763) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_762).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_762);}
        ;}
      ;
      returnLabelX60Qh_764: ;}}
  (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_765 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_765) = NIM_NIL;
      returnLabelX60Qh_766: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_769 = X60QcanRaise_0.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_66;
  return result_40;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm search_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_36, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* probes_0, NB8 right_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_41;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_774 = (&(*(&result_41)).fld_1);
        {
          (*destX60Qh_774) = NIM_NIL;
          returnLabelX60Qh_775: ;}}
      returnLabelX60Qh_773: ;}}
  result_41.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 8316006054851081214ull, .more_0 = (&strlit_0_I10695197141313253164_bachjlq201)}
  , a_36, probes_0);
  if  (X60QcanRaise_0) {
    result_41.fld_0 = X60QcanRaise_0;
    return result_41;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = searchAt_0_dis5o5k5u1(a_36, probes_0, right_0);
  if  (X60QcanRaise_1.fld_0) {
    result_41.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_778 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_778) {
              NB8 X60QxX60Qh_779 = arcDec_0_sysvq0asl((&(*destX60Qh_778).r_00));
              if  (X60QxX60Qh_779) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_778).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_778);}
              ;}
            ;
            returnLabelX60Qh_780: ;}}
        returnLabelX60Qh_777: ;}}
    exc_0_sysvq0asl = X60QexitExc_67;
    return result_41;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_31 = (&result_41.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_781 = (*X60Qlhs_31);
    {
      if  (destX60Qh_781) {
        NB8 X60QxX60Qh_782 = arcDec_0_sysvq0asl((&(*destX60Qh_781).r_00));
        if  (X60QxX60Qh_782) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_781).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_781);}
        ;}
      ;
      returnLabelX60Qh_783: ;}}
  (*X60Qlhs_31) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_784 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_784) = NIM_NIL;
      returnLabelX60Qh_785: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_788 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_788) {
            NB8 X60QxX60Qh_789 = arcDec_0_sysvq0asl((&(*destX60Qh_788).r_00));
            if  (X60QxX60Qh_789) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_788).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_788);}
            ;}
          ;
          returnLabelX60Qh_790: ;}}
      returnLabelX60Qh_787: ;}}
  exc_0_sysvq0asl = X60QexitExc_68;
  return result_41;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixProduct_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_37, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_11){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_42;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_793 = (&(*(&result_42)).fld_1);
        {
          (*destX60Qh_793) = NIM_NIL;
          returnLabelX60Qh_794: ;}}
      returnLabelX60Qh_792: ;}}
  result_42.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = sameBackend_0_bachjlq201((string_0_sysvq0asl){
    .bytes_0 = 30528410449177862ull, .more_0 = NIM_NIL}
  , a_37, b_11);
  if  (X60QcanRaise_0) {
    result_42.fld_0 = X60QcanRaise_0;
    return result_42;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = matrixProductAt_0_dis5o5k5u1(a_37, b_11);
  if  (X60QcanRaise_1.fld_0) {
    result_42.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_797 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_797) {
              NB8 X60QxX60Qh_798 = arcDec_0_sysvq0asl((&(*destX60Qh_797).r_00));
              if  (X60QxX60Qh_798) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_797).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_797);}
              ;}
            ;
            returnLabelX60Qh_799: ;}}
        returnLabelX60Qh_796: ;}}
    exc_0_sysvq0asl = X60QexitExc_69;
    return result_42;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_42.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_800 = (*X60Qlhs_32);
    {
      if  (destX60Qh_800) {
        NB8 X60QxX60Qh_801 = arcDec_0_sysvq0asl((&(*destX60Qh_800).r_00));
        if  (X60QxX60Qh_801) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_800).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_800);}
        ;}
      ;
      returnLabelX60Qh_802: ;}}
  (*X60Qlhs_32) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_803 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_803) = NIM_NIL;
      returnLabelX60Qh_804: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_807 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_807) {
            NB8 X60QxX60Qh_808 = arcDec_0_sysvq0asl((&(*destX60Qh_807).r_00));
            if  (X60QxX60Qh_808) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_807).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_807);}
            ;}
          ;
          returnLabelX60Qh_809: ;}}
      returnLabelX60Qh_806: ;}}
  exc_0_sysvq0asl = X60QexitExc_70;
  return result_42;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm to_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38, Backend_0_dis5o5k5u1 backend_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_43;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_812 = (&(*(&result_43)).fld_1);
        {
          (*destX60Qh_812) = NIM_NIL;
          returnLabelX60Qh_813: ;}}
      returnLabelX60Qh_811: ;}}
  result_43.fld_0 = IL64(0);
  Backend_0_dis5o5k5u1 X60Qx_27 = backendAt_0_dis5o5k5u1(a_38);
  if  (X60Qx_27 == backend_2) {
    {
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_816 = result_43.fld_1;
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
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1;
      {
        {
          if  (a_38) {
            arcInc_0_sysvq0asl((&(*a_38).r_00));}
          ;
          X60Qxc_1 = a_38;
          returnLabelX60Qh_821: ;}}
      result_43 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qxc_1}
      ;
      return result_43;}}
  ;
  DType_0_dtyez3dct1 X60Qx_28;
  {
    {
      X60Qx_28 = dtypeAt_0_dis5o5k5u1(a_38);
      returnLabelX60Qh_824: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkHeld_0_defnmf4di(X60Qx_28, backend_2);
  if  (X60QcanRaise_0) {
    result_43.fld_0 = X60QcanRaise_0;
    return result_43;}
  ;
  if  (backend_2 == IL64(0)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = toCpuAt_0_dis5o5k5u1(a_38);
      if  (X60QcanRaise_1.fld_0) {
        result_43.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_827 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_827) {
                  NB8 X60QxX60Qh_828 = arcDec_0_sysvq0asl((&(*destX60Qh_827).r_00));
                  if  (X60QxX60Qh_828) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_827).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_827);}
                  ;}
                ;
                returnLabelX60Qh_829: ;}}
            returnLabelX60Qh_826: ;}}
        exc_0_sysvq0asl = X60QexitExc_71;
        return result_43;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_33 = (&result_43.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_830 = (*X60Qlhs_33);
        {
          if  (destX60Qh_830) {
            NB8 X60QxX60Qh_831 = arcDec_0_sysvq0asl((&(*destX60Qh_830).r_00));
            if  (X60QxX60Qh_831) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_830).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_830);}
            ;}
          ;
          returnLabelX60Qh_832: ;}}
      (*X60Qlhs_33) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_833 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_833) = NIM_NIL;
          returnLabelX60Qh_834: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_837 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_837) {
                NB8 X60QxX60Qh_838 = arcDec_0_sysvq0asl((&(*destX60Qh_837).r_00));
                if  (X60QxX60Qh_838) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_837).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_837);}
                ;}
              ;
              returnLabelX60Qh_839: ;}}
          returnLabelX60Qh_836: ;}}}}
  else {
    {
      Backend_0_dis5o5k5u1 X60Qx_29 = backendAt_0_dis5o5k5u1(a_38);
      if  (X60Qx_29 == IL64(0)) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = fromCpuAt_0_dis5o5k5u1(a_38, backend_2);
          if  (X60QcanRaise_2.fld_0) {
            result_43.fld_0 = X60QcanRaise_2.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_842 = X60QcanRaise_2.fld_1;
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
            exc_0_sysvq0asl = X60QexitExc_72;
            return result_43;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_43.fld_1);
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_845 = (*X60Qlhs_34);
            {
              if  (destX60Qh_845) {
                NB8 X60QxX60Qh_846 = arcDec_0_sysvq0asl((&(*destX60Qh_845).r_00));
                if  (X60QxX60Qh_846) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_845).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_845);}
                ;}
              ;
              returnLabelX60Qh_847: ;}}
          (*X60Qlhs_34) = X60QcanRaise_2.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_848 = (&X60QcanRaise_2.fld_1);
            {
              (*destX60Qh_848) = NIM_NIL;
              returnLabelX60Qh_849: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_852 = X60QcanRaise_2.fld_1;
                {
                  if  (destX60Qh_852) {
                    NB8 X60QxX60Qh_853 = arcDec_0_sysvq0asl((&(*destX60Qh_852).r_00));
                    if  (X60QxX60Qh_853) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_852).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_852);}
                    ;}
                  ;
                  returnLabelX60Qh_854: ;}}
              returnLabelX60Qh_851: ;}}}}
      else {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_30 = values_1_bachjlq201(a_38);
          if  (X60Qx_30.fld_0) {
            result_43.fld_0 = X60Qx_30.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_30)).fld_1));
                returnLabelX60Qh_856: ;}}
            exc_0_sysvq0asl = X60QexitExc_73;
            return result_43;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3;
          {
            Values_0_val65rcmq1* vX60Qh_857 = (&X60Qx_30.fld_1);
            {
              {
                {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_868 = (&(*(&X60QcanRaise_3)).fld_1);
                    {
                      (*destX60Qh_868) = NIM_NIL;
                      returnLabelX60Qh_869: ;}}
                  returnLabelX60Qh_867: ;}}
              X60QcanRaise_3.fld_0 = IL64(0);
              ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_860 = checkHeld_0_defnmf4di((*vX60Qh_857).dtype_0, backend_2);
              if  (X60QcanRaiseX60Qh_860) {
                X60QcanRaise_3.fld_0 = X60QcanRaiseX60Qh_860;
                goto returnLabelX60Qh_865;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaiseX60Qh_861 = loadAt_0_dis5o5k5u1((&(*vX60Qh_857)), backend_2);
              if  (X60QcanRaiseX60Qh_861.fld_0) {
                X60QcanRaise_3.fld_0 = X60QcanRaiseX60Qh_861.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_862 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_872 = X60QcanRaiseX60Qh_861.fld_1;
                      {
                        if  (destX60Qh_872) {
                          NB8 X60QxX60Qh_873 = arcDec_0_sysvq0asl((&(*destX60Qh_872).r_00));
                          if  (X60QxX60Qh_873) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_872).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_872);}
                          ;}
                        ;
                        returnLabelX60Qh_874: ;}}
                    returnLabelX60Qh_871: ;}}
                exc_0_sysvq0asl = X60QexitExcX60Qh_862;
                goto returnLabelX60Qh_865;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_863 = (&X60QcanRaise_3.fld_1);
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_875 = (*X60QlhsX60Qh_863);
                {
                  if  (destX60Qh_875) {
                    NB8 X60QxX60Qh_876 = arcDec_0_sysvq0asl((&(*destX60Qh_875).r_00));
                    if  (X60QxX60Qh_876) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_875).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_875);}
                    ;}
                  ;
                  returnLabelX60Qh_877: ;}}
              (*X60QlhsX60Qh_863) = X60QcanRaiseX60Qh_861.fld_1;
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_878 = (&X60QcanRaiseX60Qh_861.fld_1);
                {
                  (*destX60Qh_878) = NIM_NIL;
                  returnLabelX60Qh_879: ;}}
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_864 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_882 = X60QcanRaiseX60Qh_861.fld_1;
                    {
                      if  (destX60Qh_882) {
                        NB8 X60QxX60Qh_883 = arcDec_0_sysvq0asl((&(*destX60Qh_882).r_00));
                        if  (X60QxX60Qh_883) {
                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_882).d_00);
                          deallocFixed_0_sysvq0asl(destX60Qh_882);}
                        ;}
                      ;
                      returnLabelX60Qh_884: ;}}
                  returnLabelX60Qh_881: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_864;
              returnLabelX60Qh_865: ;}}
          if  (X60QcanRaise_3.fld_0) {
            result_43.fld_0 = X60QcanRaise_3.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_887 = X60QcanRaise_3.fld_1;
                  {
                    if  (destX60Qh_887) {
                      NB8 X60QxX60Qh_888 = arcDec_0_sysvq0asl((&(*destX60Qh_887).r_00));
                      if  (X60QxX60Qh_888) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_887).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_887);}
                      ;}
                    ;
                    returnLabelX60Qh_889: ;}}
                returnLabelX60Qh_886: ;}}
            {
              {
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_30)).fld_1));
                returnLabelX60Qh_891: ;}}
            exc_0_sysvq0asl = X60QexitExc_74;
            return result_43;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_35 = (&result_43.fld_1);
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_892 = (*X60Qlhs_35);
            {
              if  (destX60Qh_892) {
                NB8 X60QxX60Qh_893 = arcDec_0_sysvq0asl((&(*destX60Qh_892).r_00));
                if  (X60QxX60Qh_893) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_892).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_892);}
                ;}
              ;
              returnLabelX60Qh_894: ;}}
          (*X60Qlhs_35) = X60QcanRaise_3.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_895 = (&X60QcanRaise_3.fld_1);
            {
              (*destX60Qh_895) = NIM_NIL;
              returnLabelX60Qh_896: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_899 = X60QcanRaise_3.fld_1;
                {
                  if  (destX60Qh_899) {
                    NB8 X60QxX60Qh_900 = arcDec_0_sysvq0asl((&(*destX60Qh_899).r_00));
                    if  (X60QxX60Qh_900) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_899).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_899);}
                    ;}
                  ;
                  returnLabelX60Qh_901: ;}}
              returnLabelX60Qh_898: ;}}
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_30)).fld_1));
              returnLabelX60Qh_903: ;}}}}
      ;}}
  ;
  return result_43;}
string_0_sysvq0asl dollarQ_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_39){
  string_0_sysvq0asl result_44;
  nimStrWasMoved((&result_44));
  ErrorCode_0_sysvq0asl X60Qcode_4;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_31 = values_1_bachjlq201(a_39);
      if  (X60Qx_31.fld_0) {
        X60Qcode_4 = X60Qx_31.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_31)).fld_1));
            returnLabelX60Qh_905: ;}}
        exc_0_sysvq0asl = X60QexitExc_75;
        goto X60Qexlab_0;}
      ;
      result_44 = dollarQ_0_val65rcmq1((&X60Qx_31.fld_1));
      {
        {
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_31)).fld_1));
          returnLabelX60Qh_907: ;}}}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_4;
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* srcX60Qh_908 = exc_0_sysvq0asl;
        {
          if  (srcX60Qh_908) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_908).r_00));}
          ;
          X60Qerr_4 = srcX60Qh_908;
          returnLabelX60Qh_910: ;}}
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* destX60Qh_911 = exc_0_sysvq0asl;
        {
          if  (destX60Qh_911) {
            NB8 X60QxX60Qh_912 = arcDec_0_sysvq0asl((&(*destX60Qh_911).r_00));
            if  (X60QxX60Qh_912) {
              Exception_0_sysvq0asl* X60QvtableTempX60Qh_913 = (&(*destX60Qh_911).d_00);
              ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTempX60Qh_913).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTempX60Qh_913)));
              deallocFixed_0_sysvq0asl(destX60Qh_911);}
            ;}
          ;
          returnLabelX60Qh_914: ;}}
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_4);
      string_0_sysvq0asl X60Qx_32 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 15361ull, .more_0 = NIM_NIL}
      , (*e_0).d_00.Q.msg_0);
      nimStrDestroy(result_44);
      result_44 = ampQ_3_sysvq0asl(X60Qx_32, (string_0_sysvq0asl){
        .bytes_0 = 15873ull, .more_0 = NIM_NIL}
      );
      nimStrDestroy(X60Qx_32);
      {
        {
          if  (X60Qerr_4) {
            NB8 X60QxX60Qh_916 = arcDec_0_sysvq0asl((&(*X60Qerr_4).r_00));
            if  (X60QxX60Qh_916) {
              Exception_0_sysvq0asl* X60QvtableTempX60Qh_917 = (&(*X60Qerr_4).d_00);
              ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTempX60Qh_917).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTempX60Qh_917)));
              deallocFixed_0_sysvq0asl(X60Qerr_4);}
            ;}
          ;
          returnLabelX60Qh_918: ;}}}}
  X60Qexend_1: ;
  return result_44;}
seq_0_Iotb7mc_alg6wab0a atQ_2_Ia7a1h51_bachjlq201(openArray_0_Ij9i6zj_alg6wab0a a_43){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_46;
  {
    NI64 sizeX60Qh_939 = a_43.len_0;
    {
      if  ((!(IL64(0) <= sizeX60Qh_939))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (sizeX60Qh_939 == IL64(0)) {
            result_46 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = sizeX60Qh_939, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_944;
            {
              {
                NI64 X60QconstRefTempX60Qh_950;
                LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_939, sizeof(NI64), &X60QconstRefTempX60Qh_950);
                memSizeX60Qh_944 = X60QconstRefTempX60Qh_950;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_952;}
                ;
                XC2QXB4QczX60Qh_951: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_939))) {
                  goto XC2QXB4QceX60Qh_953;}
                ;
                XC2QXB4QctX60Qh_952: ;
                {
                  memSizeX60Qh_944 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_953: ;
                returnLabelX60Qh_954: ;}}
            void* X60QxX60Qh_945 = alloc_1_sysvq0asl(memSizeX60Qh_944);
            result_46 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = sizeX60Qh_939, .data_0 = ((NI64*)X60QxX60Qh_945)}
            ;
            if  ((!(result_46.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_946 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_46.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_944);}
            ;}
          ;
          returnLabelX60Qh_947: ;}}
      returnLabelX60Qh_941: ;}}
  if  ((!(result_46.data_0 == NIM_NIL))) {
    NI64 X60Qx_35;
    {
      {
        NI64 X60QxX60Qh_957;
        {
          {
            X60QxX60Qh_957 = a_43.len_0;
            returnLabelX60Qh_961: ;}}
        X60Qx_35 = ((NI64)(X60QxX60Qh_957 - IL64(1)));
        returnLabelX60Qh_958: ;}}
    {
      NI64 X60Qlf_3 = IL64(0);
      NI64 X60Qii_5 = X60Qlf_3;
      if  (X60Qii_5 <= X60Qx_35) {
        while  (NIM_TRUE) {
          {
            NI64* X60Qii_7;
            {
              {
                X60Qii_7 = (&a_43.a_0[X60Qii_5]);
                returnLabelX60Qh_965: ;}}
            result_46.data_0[X60Qii_5] = (*X60Qii_7);}
          X60Qii_5 = ((NI64)(X60Qii_5 + IL64(1)));
          if (!(X60Qii_5 <= X60Qx_35)) break;}}
      ;
      X60Qii_6: ;}
    XC2QXB4Qlx_1: ;}
  ;
  return result_46;}
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_11_Ibvctcs_bachjlq201(openArray_0_Ilo3aqy1_ans73xenm x_7, NI64 idx_2){
  if  ((!(IL64(0) <= idx_2))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I1217903439175288556_ans73xenm)}
    );}
  ;
  if  ((!(idx_2 < x_7.len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I15481615969907068260_ans73xenm)}
    );}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&x_7.a_0[idx_2]);
      returnLabelX60Qh_969: ;}}
  return resultX60Qwres_0;}
static inline NI64* getQ_11_I07krrj1_bachjlq201(openArray_0_Ij9i6zj_alg6wab0a x_8, NI64 idx_3){
  if  ((!(IL64(0) <= idx_3))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I1217903439175288556_ans73xenm)}
    );}
  ;
  if  ((!(idx_3 < x_8.len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I15481615969907068260_ans73xenm)}
    );}
  ;
  NI64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&x_8.a_0[idx_3]);
      returnLabelX60Qh_976: ;}}
  return resultX60Qwres_0;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_997 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_997) = NIM_NIL;
      returnLabelX60Qh_998: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_999 = dest_0.fld_1;
    {
      if  (destX60Qh_999) {
        NB8 X60QxX60Qh_1000 = arcDec_0_sysvq0asl((&(*destX60Qh_999).r_00));
        if  (X60QxX60Qh_1000) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_999).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_999);}
        ;}
      ;
      returnLabelX60Qh_1001: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_bachjlq201(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_bachjlq201(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
