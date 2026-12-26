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
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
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
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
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
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_bes7hmm4v1(NI64 sizeX60Qb_1);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
extern NI64 bits_0_dtyez3dct1(DType_0_dtyez3dct1 d_2);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern NB8 isRealFloat_0_dtyez3dct1(DType_0_dtyez3dct1 d_5);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern Scalar_0_scaaox7jj scalar_0_scaaox7jj(NF64 x_0, DType_0_dtyez3dct1 dtype_0);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm filled_0_bachjlq201(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_7, Scalar_0_scaaox7jj* s_1, Backend_0_dis5o5k5u1 backend_1);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern Scalar_0_scaaox7jj scalar_1_scaaox7jj(NI64 x_1, DType_0_dtyez3dct1 dtype_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 fit_0_scaaox7jj(Scalar_0_scaaox7jj* s_5, DType_0_dtyez3dct1 to_0);
extern Scalar_0_scaaox7jj scalar_2_scaaox7jj(NB8 x_2);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern DType_0_dtyez3dct1 complexDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_8);
extern Scalar_0_scaaox7jj scalar_3_scaaox7jj(Complex_0_Ilfacl51_ask5c81m5 x_3, DType_0_dtyez3dct1 dtype_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm square_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sqrt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reciprocal_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_7);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
NB8 holds_0_bes7hmm4v1(DType_0_dtyez3dct1 d_0, NI64 v_0){
  NB8 result_0;
  NI64 wide_0 = v_0;
  DKind_0_dtyez3dct1 X60Qx_0 = kind_0_dtyez3dct1(d_0);
  switch (X60Qx_0){
    case IL64(1):
    {
      {
        NI64 X60Qx_1 = bits_0_dtyez3dct1(d_0);
        if  (X60Qx_1 == IL64(64)) {
          {
            result_0 = NIM_TRUE;}}
        else {
          {
            NI64 X60Qx_2 = bits_0_dtyez3dct1(d_0);
            NI64 half_0 = ((NI64)(((NI64)IL64(1)) << ((NI64)(X60Qx_2 - IL64(1)))));
            NB8 X60Qx_3;
            if  (((NI64)- half_0) <= wide_0) {
              {
                X60Qx_3 = (wide_0 < half_0);}}
            else {
              {
                X60Qx_3 = NIM_FALSE;}}
            ;
            result_0 = X60Qx_3;}}
        ;}}
    break;
    case IL64(2):
    {
      {
        if  (wide_0 < ((NI64)IL64(0))) {
          {
            result_0 = NIM_FALSE;}}
        else {
          {
            NI64 X60Qx_4 = bits_0_dtyez3dct1(d_0);
            if  (IL64(63) <= X60Qx_4) {
              {
                result_0 = NIM_TRUE;}}
            else {
              {
                NI64 X60Qx_5 = bits_0_dtyez3dct1(d_0);
                result_0 = (wide_0 < ((NI64)(((NI64)IL64(1)) << X60Qx_5)));}}
            ;}}
        ;}}
    break;
    case IL64(0):
    case IL64(3):
    case IL64(4):
    {
      {
        result_0 = NIM_TRUE;}}
    break;}
  return result_0;}
NB8 holdsFloats_0_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0){
  NB8 result_1;
  NB8 X60Qx_6;
  DType_0_dtyez3dct1 X60Qx_7 = dtype_0_bachjlq201(x_0);
  NB8 X60Qx_8 = isRealFloat_0_dtyez3dct1(X60Qx_7);
  if  (X60Qx_8) {
    {
      X60Qx_6 = NIM_TRUE;}}
  else {
    {
      DType_0_dtyez3dct1 X60Qx_9 = dtype_0_bachjlq201(x_0);
      NB8 X60Qx_10 = isComplex_0_dtyez3dct1(X60Qx_9);
      X60Qx_6 = X60Qx_10;}}
  ;
  result_1 = X60Qx_6;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_1_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, NF64 v_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((&result_2));
  result_2.fld_0 = IL64(0);
  NB8 X60Qx_11 = holdsFloats_0_bes7hmm4v1(x_1);
  if  (X60Qx_11) {
    {
      DType_0_dtyez3dct1 X60Qx_12 = dtype_0_bachjlq201(x_1);
      seq_0_Iotb7mc_alg6wab0a X60Qx_13 = newSeqUninit_0_I7whkjh1X60Qbody_0_bes7hmm4v1(IL64(0));
      Scalar_0_scaaox7jj X60Qx_14 = scalar_0_scaaox7jj(v_1, IL64(10));
      Backend_0_dis5o5k5u1 X60Qx_15 = backend_1_bachjlq201(x_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = filled_0_bachjlq201(X60Qx_12, X60Qx_13, (&X60Qx_14), X60Qx_15);
      if  (X60QcanRaise_0.fld_0) {
        result_2.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60QcanRaise_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_13);
        exc_0_sysvq0asl = X60QexitExc_0;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&result_2.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((*X60Qlhs_0));
      (*X60Qlhs_0) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60QcanRaise_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_13);}}
  else {
    {
      Backend_0_dis5o5k5u1 X60Qx_16 = backend_1_bachjlq201(x_1);
      DType_0_dtyez3dct1 X60Qx_17 = fitted_0_defnmf4di(IL64(10), X60Qx_16);
      seq_0_Iotb7mc_alg6wab0a X60Qx_18 = newSeqUninit_0_I7whkjh1X60Qbody_0_bes7hmm4v1(IL64(0));
      Scalar_0_scaaox7jj X60Qx_19 = scalar_0_scaaox7jj(v_1, IL64(10));
      Backend_0_dis5o5k5u1 X60Qx_20 = backend_1_bachjlq201(x_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = filled_0_bachjlq201(X60Qx_17, X60Qx_18, (&X60Qx_19), X60Qx_20);
      if  (X60QcanRaise_1.fld_0) {
        result_2.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60QcanRaise_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_18);
        exc_0_sysvq0asl = X60QexitExc_1;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_1 = (&result_2.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((*X60Qlhs_1));
      (*X60Qlhs_1) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60QcanRaise_1);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_18);}}
  ;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_2_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, NI64 v_2, NB8 comparing_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((&result_3));
  result_3.fld_0 = IL64(0);
  DType_0_dtyez3dct1 d_1 = dtype_0_bachjlq201(x_2);
  {
    if  (d_1 == IL64(0)) {
      {
        goto X60QL_23;}}
    ;
    if  ((!comparing_0)) {
      {
        goto X60QL_22;}}
    ;
    {
      NB8 X60Qx_24 = holds_0_bes7hmm4v1(d_1, v_2);
      if  (X60Qx_24) {
        {
          goto X60QL_22;}}
      ;}
    X60QL_23: ;
    Backend_0_dis5o5k5u1 X60Qx_25 = backend_1_bachjlq201(x_2);
    DType_0_dtyez3dct1 X60Qx_26 = fitted_0_defnmf4di(IL64(4), X60Qx_25);
    seq_0_Iotb7mc_alg6wab0a X60Qx_27 = newSeqUninit_0_I7whkjh1X60Qbody_0_bes7hmm4v1(IL64(0));
    Scalar_0_scaaox7jj X60Qx_28 = scalar_1_scaaox7jj(v_2, IL64(4));
    Backend_0_dis5o5k5u1 X60Qx_29 = backend_1_bachjlq201(x_2);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = filled_0_bachjlq201(X60Qx_26, X60Qx_27, (&X60Qx_28), X60Qx_29);
    if  (X60QcanRaise_0.fld_0) {
      result_3.fld_0 = X60QcanRaise_0.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60QcanRaise_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);
      exc_0_sysvq0asl = X60QexitExc_2;
      return result_3;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&result_3.fld_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((*X60Qlhs_2));
    (*X60Qlhs_2) = X60QcanRaise_0.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((&X60QcanRaise_0.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_27);}
  goto X60QL_21;
  X60QL_22: ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_30 = newSeqUninit_0_I7whkjh1X60Qbody_0_bes7hmm4v1(IL64(0));
    Scalar_0_scaaox7jj X60Qx_31 = scalar_1_scaaox7jj(v_2, IL64(4));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_32 = fit_0_scaaox7jj((&X60Qx_31), d_1);
    if  (X60Qx_32.fld_0) {
      result_3.fld_0 = X60Qx_32.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_30);
      exc_0_sysvq0asl = X60QexitExc_3;
      return result_3;}
    ;
    Backend_0_dis5o5k5u1 X60Qx_33 = backend_1_bachjlq201(x_2);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = filled_0_bachjlq201(d_1, X60Qx_30, (&X60Qx_32.fld_1), X60Qx_33);
    if  (X60QcanRaise_1.fld_0) {
      result_3.fld_0 = X60QcanRaise_1.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60QcanRaise_1);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_30);
      exc_0_sysvq0asl = X60QexitExc_4;
      return result_3;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_3 = (&result_3.fld_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((*X60Qlhs_3));
    (*X60Qlhs_3) = X60QcanRaise_1.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1((&X60QcanRaise_1.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60QcanRaise_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_30);}
  X60QL_21: ;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_3_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, NB8 v_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_4;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3 = (&(*(&result_4)).fld_1);
        {
          (*destX60Qh_3) = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_4.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_34;
  {
    {
      X60Qx_34 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_10: ;}}
  Scalar_0_scaaox7jj X60Qx_35 = scalar_2_scaaox7jj(v_3);
  Backend_0_dis5o5k5u1 X60Qx_36 = backend_1_bachjlq201(x_3);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = filled_0_bachjlq201(IL64(0), X60Qx_34, (&X60Qx_35), X60Qx_36);
  if  (X60QcanRaise_0.fld_0) {
    result_4.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_20 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_20) {
              NB8 X60QxX60Qh_21 = arcDec_0_sysvq0asl((&(*destX60Qh_20).r_00));
              if  (X60QxX60Qh_21) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_20).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_20);}
              ;}
            ;
            returnLabelX60Qh_22: ;}}
        returnLabelX60Qh_19: ;}}
    {
      {
        if  ((!(X60Qx_34.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_24 = IL64(0);
            XC2QXB4QlxX60Qh_25: ;
            NB8 fencedX60Qh_26;
            {
              {
                fencedX60Qh_26 = NIM_FALSE;
                returnLabelX60Qh_29: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_34.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_26);}}
        ;
        returnLabelX60Qh_27: ;}}
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_4.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_30 = (*X60Qlhs_4);
    {
      if  (destX60Qh_30) {
        NB8 X60QxX60Qh_31 = arcDec_0_sysvq0asl((&(*destX60Qh_30).r_00));
        if  (X60QxX60Qh_31) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_30).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_30);}
        ;}
      ;
      returnLabelX60Qh_32: ;}}
  (*X60Qlhs_4) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_33 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_33) = NIM_NIL;
      returnLabelX60Qh_34: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_37 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_37) {
            NB8 X60QxX60Qh_38 = arcDec_0_sysvq0asl((&(*destX60Qh_37).r_00));
            if  (X60QxX60Qh_38) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_37).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_37);}
            ;}
          ;
          returnLabelX60Qh_39: ;}}
      returnLabelX60Qh_36: ;}}
  {
    {
      if  ((!(X60Qx_34.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_41 = IL64(0);
          XC2QXB4QlxX60Qh_42: ;
          NB8 fencedX60Qh_43;
          {
            {
              fencedX60Qh_43 = NIM_FALSE;
              returnLabelX60Qh_46: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_34.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_43);}}
      ;
      returnLabelX60Qh_44: ;}}
  exc_0_sysvq0asl = X60QexitExc_6;
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_4_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, Complex_0_Ilfacl51_ask5c81m5 v_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_49 = (&(*(&result_5)).fld_1);
        {
          (*destX60Qh_49) = NIM_NIL;
          returnLabelX60Qh_50: ;}}
      returnLabelX60Qh_48: ;}}
  result_5.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_37;
  DType_0_dtyez3dct1 X60Qx_38 = dtype_0_bachjlq201(x_4);
  NB8 X60Qx_39 = isComplex_0_dtyez3dct1(X60Qx_38);
  if  (X60Qx_39) {
    {
      DType_0_dtyez3dct1 X60Qx_40 = dtype_0_bachjlq201(x_4);
      X60Qx_37 = X60Qx_40;}}
  else {
    {
      DType_0_dtyez3dct1 X60Qx_41 = dtype_0_bachjlq201(x_4);
      DType_0_dtyez3dct1 X60Qx_42 = complexDType_0_dtyez3dct1(X60Qx_41);
      Backend_0_dis5o5k5u1 X60Qx_43 = backend_1_bachjlq201(x_4);
      DType_0_dtyez3dct1 X60Qx_44 = fitted_0_defnmf4di(X60Qx_42, X60Qx_43);
      X60Qx_37 = X60Qx_44;}}
  ;
  DType_0_dtyez3dct1 d_2 = X60Qx_37;
  seq_0_Iotb7mc_alg6wab0a X60Qx_45;
  {
    {
      X60Qx_45 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_56: ;}}
  Scalar_0_scaaox7jj X60Qx_46 = scalar_3_scaaox7jj(v_4, IL64(12));
  Backend_0_dis5o5k5u1 X60Qx_47 = backend_1_bachjlq201(x_4);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = filled_0_bachjlq201(d_2, X60Qx_45, (&X60Qx_46), X60Qx_47);
  if  (X60QcanRaise_0.fld_0) {
    result_5.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_66 = X60QcanRaise_0.fld_1;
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
    {
      {
        if  ((!(X60Qx_45.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_70 = IL64(0);
            XC2QXB4QlxX60Qh_71: ;
            NB8 fencedX60Qh_72;
            {
              {
                fencedX60Qh_72 = NIM_FALSE;
                returnLabelX60Qh_75: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_45.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_72);}}
        ;
        returnLabelX60Qh_73: ;}}
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_5 = (&result_5.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_76 = (*X60Qlhs_5);
    {
      if  (destX60Qh_76) {
        NB8 X60QxX60Qh_77 = arcDec_0_sysvq0asl((&(*destX60Qh_76).r_00));
        if  (X60QxX60Qh_77) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_76).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_76);}
        ;}
      ;
      returnLabelX60Qh_78: ;}}
  (*X60Qlhs_5) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_79 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_79) = NIM_NIL;
      returnLabelX60Qh_80: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_83 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_83) {
            NB8 X60QxX60Qh_84 = arcDec_0_sysvq0asl((&(*destX60Qh_83).r_00));
            if  (X60QxX60Qh_84) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_83).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_83);}
            ;}
          ;
          returnLabelX60Qh_85: ;}}
      returnLabelX60Qh_82: ;}}
  {
    {
      if  ((!(X60Qx_45.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_87 = IL64(0);
          XC2QXB4QlxX60Qh_88: ;
          NB8 fencedX60Qh_89;
          {
            {
              fencedX60Qh_89 = NIM_FALSE;
              returnLabelX60Qh_92: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_45.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_89);}}
      ;
      returnLabelX60Qh_90: ;}}
  exc_0_sysvq0asl = X60QexitExc_8;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_5_bes7hmm4v1(BinaryOp_0_opsouyxpu op_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, NF64 v_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_6;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_95 = (&(*(&result_6)).fld_1);
        {
          (*destX60Qh_95) = NIM_NIL;
          returnLabelX60Qh_96: ;}}
      returnLabelX60Qh_94: ;}}
  result_6.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = beside_1_bes7hmm4v1(x_5, v_5);
  if  (X60QcanRaise_0.fld_0) {
    result_6.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_99 = X60QcanRaise_0.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_6 = (&result_6.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_102 = (*X60Qlhs_6);
    {
      if  (destX60Qh_102) {
        NB8 X60QxX60Qh_103 = arcDec_0_sysvq0asl((&(*destX60Qh_102).r_00));
        if  (X60QxX60Qh_103) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_102).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_102);}
        ;}
      ;
      returnLabelX60Qh_104: ;}}
  (*X60Qlhs_6) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_105 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_105) = NIM_NIL;
      returnLabelX60Qh_106: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_109 = X60QcanRaise_0.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_10;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_6_bes7hmm4v1(BinaryOp_0_opsouyxpu op_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NI64 v_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_114 = (&(*(&result_7)).fld_1);
        {
          (*destX60Qh_114) = NIM_NIL;
          returnLabelX60Qh_115: ;}}
      returnLabelX60Qh_113: ;}}
  result_7.fld_0 = IL64(0);
  {
    if  ((!(op_1 == IL64(3)))) {
      {
        goto X60QL_49;}}
    ;
    {
      NB8 X60Qx_50;
      {
        {
          DType_0_dtyez3dct1 X60QxX60Qh_119 = dtype_0_bachjlq201(x_6);
          NB8 X60QxX60Qh_120 = isRealFloat_0_dtyez3dct1(X60QxX60Qh_119);
          if  (X60QxX60Qh_120) {
            {
              X60Qx_50 = NIM_TRUE;}}
          else {
            {
              DType_0_dtyez3dct1 X60QxX60Qh_121 = dtype_0_bachjlq201(x_6);
              NB8 X60QxX60Qh_122 = isComplex_0_dtyez3dct1(X60QxX60Qh_121);
              X60Qx_50 = X60QxX60Qh_122;}}
          ;
          returnLabelX60Qh_123: ;}}
      if  (X60Qx_50) {
        {
          goto X60QL_49;}}
      ;}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = beside_1_bes7hmm4v1(x_6, ((NF64)v_6));
    if  (X60QcanRaise_0.fld_0) {
      result_7.fld_0 = X60QcanRaise_0.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_126 = X60QcanRaise_0.fld_1;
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
      exc_0_sysvq0asl = X60QexitExc_11;
      return result_7;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&result_7.fld_1);
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_129 = (*X60Qlhs_7);
      {
        if  (destX60Qh_129) {
          NB8 X60QxX60Qh_130 = arcDec_0_sysvq0asl((&(*destX60Qh_129).r_00));
          if  (X60QxX60Qh_130) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_129).d_00);
            deallocFixed_0_sysvq0asl(destX60Qh_129);}
          ;}
        ;
        returnLabelX60Qh_131: ;}}
    (*X60Qlhs_7) = X60QcanRaise_0.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_132 = (&X60QcanRaise_0.fld_1);
      {
        (*destX60Qh_132) = NIM_NIL;
        returnLabelX60Qh_133: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_136 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_136) {
              NB8 X60QxX60Qh_137 = arcDec_0_sysvq0asl((&(*destX60Qh_136).r_00));
              if  (X60QxX60Qh_137) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_136).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_136);}
              ;}
            ;
            returnLabelX60Qh_138: ;}}
        returnLabelX60Qh_135: ;}}}
  goto X60QL_48;
  X60QL_49: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = beside_2_bes7hmm4v1(x_6, v_6, NIM_FALSE);
    if  (X60QcanRaise_1.fld_0) {
      result_7.fld_0 = X60QcanRaise_1.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_141 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_141) {
                NB8 X60QxX60Qh_142 = arcDec_0_sysvq0asl((&(*destX60Qh_141).r_00));
                if  (X60QxX60Qh_142) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_141).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_141);}
                ;}
              ;
              returnLabelX60Qh_143: ;}}
          returnLabelX60Qh_140: ;}}
      exc_0_sysvq0asl = X60QexitExc_12;
      return result_7;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&result_7.fld_1);
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_144 = (*X60Qlhs_8);
      {
        if  (destX60Qh_144) {
          NB8 X60QxX60Qh_145 = arcDec_0_sysvq0asl((&(*destX60Qh_144).r_00));
          if  (X60QxX60Qh_145) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_144).d_00);
            deallocFixed_0_sysvq0asl(destX60Qh_144);}
          ;}
        ;
        returnLabelX60Qh_146: ;}}
    (*X60Qlhs_8) = X60QcanRaise_1.fld_1;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_147 = (&X60QcanRaise_1.fld_1);
      {
        (*destX60Qh_147) = NIM_NIL;
        returnLabelX60Qh_148: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_151 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_151) {
              NB8 X60QxX60Qh_152 = arcDec_0_sysvq0asl((&(*destX60Qh_151).r_00));
              if  (X60QxX60Qh_152) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_151).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_151);}
              ;}
            ;
            returnLabelX60Qh_153: ;}}
        returnLabelX60Qh_150: ;}}}
  X60QL_48: ;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm powerOf_0_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7, NF64 n_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_8;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_156 = (&(*(&result_8)).fld_1);
        {
          (*destX60Qh_156) = NIM_NIL;
          returnLabelX60Qh_157: ;}}
      returnLabelX60Qh_155: ;}}
  result_8.fld_0 = IL64(0);
  if  (n_0 == 2.0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = square_0_funtz6gny(x_7);
      if  (X60QcanRaise_0.fld_0) {
        result_8.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_160 = X60QcanRaise_0.fld_1;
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
        exc_0_sysvq0asl = X60QexitExc_13;
        return result_8;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_9 = (&result_8.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_163 = (*X60Qlhs_9);
        {
          if  (destX60Qh_163) {
            NB8 X60QxX60Qh_164 = arcDec_0_sysvq0asl((&(*destX60Qh_163).r_00));
            if  (X60QxX60Qh_164) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_163).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_163);}
            ;}
          ;
          returnLabelX60Qh_165: ;}}
      (*X60Qlhs_9) = X60QcanRaise_0.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_166 = (&X60QcanRaise_0.fld_1);
        {
          (*destX60Qh_166) = NIM_NIL;
          returnLabelX60Qh_167: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_170 = X60QcanRaise_0.fld_1;
            {
              if  (destX60Qh_170) {
                NB8 X60QxX60Qh_171 = arcDec_0_sysvq0asl((&(*destX60Qh_170).r_00));
                if  (X60QxX60Qh_171) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_170).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_170);}
                ;}
              ;
              returnLabelX60Qh_172: ;}}
          returnLabelX60Qh_169: ;}}}}
  else {
    {
      if  (n_0 == 0.5) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = sqrt_0_funtz6gny(x_7);
          if  (X60QcanRaise_1.fld_0) {
            result_8.fld_0 = X60QcanRaise_1.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_175 = X60QcanRaise_1.fld_1;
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
            exc_0_sysvq0asl = X60QexitExc_14;
            return result_8;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&result_8.fld_1);
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_178 = (*X60Qlhs_10);
            {
              if  (destX60Qh_178) {
                NB8 X60QxX60Qh_179 = arcDec_0_sysvq0asl((&(*destX60Qh_178).r_00));
                if  (X60QxX60Qh_179) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_178).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_178);}
                ;}
              ;
              returnLabelX60Qh_180: ;}}
          (*X60Qlhs_10) = X60QcanRaise_1.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_181 = (&X60QcanRaise_1.fld_1);
            {
              (*destX60Qh_181) = NIM_NIL;
              returnLabelX60Qh_182: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_185 = X60QcanRaise_1.fld_1;
                {
                  if  (destX60Qh_185) {
                    NB8 X60QxX60Qh_186 = arcDec_0_sysvq0asl((&(*destX60Qh_185).r_00));
                    if  (X60QxX60Qh_186) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_185).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_185);}
                    ;}
                  ;
                  returnLabelX60Qh_187: ;}}
              returnLabelX60Qh_184: ;}}}}
      else {
        {
          if  (n_0 == -1.0) {
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = reciprocal_0_funtz6gny(x_7);
              if  (X60QcanRaise_2.fld_0) {
                result_8.fld_0 = X60QcanRaise_2.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_190 = X60QcanRaise_2.fld_1;
                      {
                        if  (destX60Qh_190) {
                          NB8 X60QxX60Qh_191 = arcDec_0_sysvq0asl((&(*destX60Qh_190).r_00));
                          if  (X60QxX60Qh_191) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_190).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_190);}
                          ;}
                        ;
                        returnLabelX60Qh_192: ;}}
                    returnLabelX60Qh_189: ;}}
                exc_0_sysvq0asl = X60QexitExc_15;
                return result_8;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_8.fld_1);
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_193 = (*X60Qlhs_11);
                {
                  if  (destX60Qh_193) {
                    NB8 X60QxX60Qh_194 = arcDec_0_sysvq0asl((&(*destX60Qh_193).r_00));
                    if  (X60QxX60Qh_194) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_193).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_193);}
                    ;}
                  ;
                  returnLabelX60Qh_195: ;}}
              (*X60Qlhs_11) = X60QcanRaise_2.fld_1;
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_196 = (&X60QcanRaise_2.fld_1);
                {
                  (*destX60Qh_196) = NIM_NIL;
                  returnLabelX60Qh_197: ;}}
              {
                {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_200 = X60QcanRaise_2.fld_1;
                    {
                      if  (destX60Qh_200) {
                        NB8 X60QxX60Qh_201 = arcDec_0_sysvq0asl((&(*destX60Qh_200).r_00));
                        if  (X60QxX60Qh_201) {
                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_200).d_00);
                          deallocFixed_0_sysvq0asl(destX60Qh_200);}
                        ;}
                      ;
                      returnLabelX60Qh_202: ;}}
                  returnLabelX60Qh_199: ;}}}}
          else {
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_51 = beside_1_bes7hmm4v1(x_7, n_0);
              if  (X60Qx_51.fld_0) {
                result_8.fld_0 = X60Qx_51.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_205 = X60Qx_51.fld_1;
                      {
                        if  (destX60Qh_205) {
                          NB8 X60QxX60Qh_206 = arcDec_0_sysvq0asl((&(*destX60Qh_205).r_00));
                          if  (X60QxX60Qh_206) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_205).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_205);}
                          ;}
                        ;
                        returnLabelX60Qh_207: ;}}
                    returnLabelX60Qh_204: ;}}
                exc_0_sysvq0asl = X60QexitExc_16;
                return result_8;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = pow_0_funtz6gny(x_7, X60Qx_51.fld_1);
              if  (X60QcanRaise_3.fld_0) {
                result_8.fld_0 = X60QcanRaise_3.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_210 = X60QcanRaise_3.fld_1;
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
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_215 = X60Qx_51.fld_1;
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
                exc_0_sysvq0asl = X60QexitExc_17;
                return result_8;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_8.fld_1);
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_218 = (*X60Qlhs_12);
                {
                  if  (destX60Qh_218) {
                    NB8 X60QxX60Qh_219 = arcDec_0_sysvq0asl((&(*destX60Qh_218).r_00));
                    if  (X60QxX60Qh_219) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_218).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_218);}
                    ;}
                  ;
                  returnLabelX60Qh_220: ;}}
              (*X60Qlhs_12) = X60QcanRaise_3.fld_1;
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_221 = (&X60QcanRaise_3.fld_1);
                {
                  (*destX60Qh_221) = NIM_NIL;
                  returnLabelX60Qh_222: ;}}
              {
                {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_225 = X60QcanRaise_3.fld_1;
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
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_230 = X60Qx_51.fld_1;
                    {
                      if  (destX60Qh_230) {
                        NB8 X60QxX60Qh_231 = arcDec_0_sysvq0asl((&(*destX60Qh_230).r_00));
                        if  (X60QxX60Qh_231) {
                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_230).d_00);
                          deallocFixed_0_sysvq0asl(destX60Qh_230);}
                        ;}
                      ;
                      returnLabelX60Qh_232: ;}}
                  returnLabelX60Qh_229: ;}}}}
          ;}}
      ;}}
  ;
  return result_8;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_bes7hmm4v1(NI64 sizeX60Qb_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_9;
  if  (sizeX60Qb_1 == IL64(0)) {
    result_9 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_1, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_235;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_1, sizeof(NI64), &X60QconstRefTempX60Qh_235);
        memSize_0 = X60QconstRefTempX60Qh_235;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_237;}
        ;
        XC2QXB4QczX60Qh_236: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_1))) {
          goto XC2QXB4QceX60Qh_238;}
        ;
        XC2QXB4QctX60Qh_237: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_238: ;
        returnLabelX60Qh_239: ;}}
    void* X60Qx_52 = alloc_1_sysvq0asl(memSize_0);
    result_9 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_1, .data_0 = ((NI64*)X60Qx_52)}
    ;
    if  ((!(result_9.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_53 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_9.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_9;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_273 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_273) = NIM_NIL;
      returnLabelX60Qh_274: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_275 = dest_0.fld_1;
    {
      if  (destX60Qh_275) {
        NB8 X60QxX60Qh_276 = arcDec_0_sysvq0asl((&(*destX60Qh_275).r_00));
        if  (X60QxX60Qh_276) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_275).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_275);}
        ;}
      ;
      returnLabelX60Qh_277: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
