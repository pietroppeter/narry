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
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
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
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_1_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, NF64 v_1);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm add_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_2_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, NI64 v_2, NB8 comparing_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_4_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, Complex_0_Ilfacl51_ask5c81m5 v_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm subtract_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_5_bes7hmm4v1(BinaryOp_0_opsouyxpu op_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, NF64 v_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm divide_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_6_bes7hmm4v1(BinaryOp_0_opsouyxpu op_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NI64 v_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm floorDivide_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm remainder_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_6);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_7);
extern NB8 holdsFloats_0_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm powerOf_0_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7, NF64 n_0);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern string_0_sysvq0asl const negativePower_0_opsouyxpu;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm beside_3_bes7hmm4v1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, NB8 v_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_20, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_20);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm less_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm lessEqual_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_17, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greater_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greaterEqual_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_19, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_19);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logicalAnd_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_21, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_21);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logicalOr_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logicalXor_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_23, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseAnd_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_25, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_25);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseOr_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_26, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_26);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseXor_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_27, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseLeftShift_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_28, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_28);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseRightShift_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_29, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_29);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_13, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minimum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_14, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm atan2_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_9, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm hypot_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_10, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_10);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logaddexp_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copysign_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_11);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm nextafter_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_12, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isin_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_32, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_32, NB8 invert_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_24, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_24);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_9_funtz6gny(NB8 x_57, Backend_0_dis5o5k5u1 backend_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_3_funtz6gny(NF64 x_51, Backend_0_dis5o5k5u1 backend_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_6_funtz6gny(NI64 x_54, Backend_0_dis5o5k5u1 backend_7);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_dtyez3dct1(DType_0_dtyez3dct1 a_1, DType_0_dtyez3dct1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm searchsorted_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_30, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_30, string_0_sysvq0asl side_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm searchsorted_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_31, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_31, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* sorter_0, string_0_sysvq0asl side_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm complex_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* re_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* im_0);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm add_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_0, NF64 x2_0){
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
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_0 = beside_1_bes7hmm4v1(x1_0, x2_0);
  if  (X60Qx_0.fld_0) {
    result_0.fld_0 = X60Qx_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_7 = X60Qx_0.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = add_0_funtz6gny(x1_0, X60Qx_0.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_12 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_12) {
              NB8 X60QxX60Qh_13 = arcDec_0_sysvq0asl((&(*destX60Qh_12).r_00));
              if  (X60QxX60Qh_13) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_12).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_12);}
              ;}
            ;
            returnLabelX60Qh_14: ;}}
        returnLabelX60Qh_11: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_17 = X60Qx_0.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&result_0.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_20 = (*X60Qlhs_0);
    {
      if  (destX60Qh_20) {
        NB8 X60QxX60Qh_21 = arcDec_0_sysvq0asl((&(*destX60Qh_20).r_00));
        if  (X60QxX60Qh_21) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_20).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_20);}
        ;}
      ;
      returnLabelX60Qh_22: ;}}
  (*X60Qlhs_0) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_23 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_23) = NIM_NIL;
      returnLabelX60Qh_24: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_27 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_27) {
            NB8 X60QxX60Qh_28 = arcDec_0_sysvq0asl((&(*destX60Qh_27).r_00));
            if  (X60QxX60Qh_28) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_27).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_27);}
            ;}
          ;
          returnLabelX60Qh_29: ;}}
      returnLabelX60Qh_26: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_32 = X60Qx_0.fld_1;
        {
          if  (destX60Qh_32) {
            NB8 X60QxX60Qh_33 = arcDec_0_sysvq0asl((&(*destX60Qh_32).r_00));
            if  (X60QxX60Qh_33) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_32).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_32);}
            ;}
          ;
          returnLabelX60Qh_34: ;}}
      returnLabelX60Qh_31: ;}}
  exc_0_sysvq0asl = X60QexitExc_2;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm add_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, NI64 x2_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_1;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_37 = (&(*(&result_1)).fld_1);
        {
          (*destX60Qh_37) = NIM_NIL;
          returnLabelX60Qh_38: ;}}
      returnLabelX60Qh_36: ;}}
  result_1.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_1 = beside_2_bes7hmm4v1(x1_1, x2_1, NIM_FALSE);
  if  (X60Qx_1.fld_0) {
    result_1.fld_0 = X60Qx_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_41 = X60Qx_1.fld_1;
          {
            if  (destX60Qh_41) {
              NB8 X60QxX60Qh_42 = arcDec_0_sysvq0asl((&(*destX60Qh_41).r_00));
              if  (X60QxX60Qh_42) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_41).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_41);}
              ;}
            ;
            returnLabelX60Qh_43: ;}}
        returnLabelX60Qh_40: ;}}
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = add_0_funtz6gny(x1_1, X60Qx_1.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_51 = X60Qx_1.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_1 = (&result_1.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_54 = (*X60Qlhs_1);
    {
      if  (destX60Qh_54) {
        NB8 X60QxX60Qh_55 = arcDec_0_sysvq0asl((&(*destX60Qh_54).r_00));
        if  (X60QxX60Qh_55) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_54).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_54);}
        ;}
      ;
      returnLabelX60Qh_56: ;}}
  (*X60Qlhs_1) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_57 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_57) = NIM_NIL;
      returnLabelX60Qh_58: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_61 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_61) {
            NB8 X60QxX60Qh_62 = arcDec_0_sysvq0asl((&(*destX60Qh_61).r_00));
            if  (X60QxX60Qh_62) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_61).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_61);}
            ;}
          ;
          returnLabelX60Qh_63: ;}}
      returnLabelX60Qh_60: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_66 = X60Qx_1.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_5;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm add_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_2, Complex_0_Ilfacl51_ask5c81m5 x2_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_71 = (&(*(&result_2)).fld_1);
        {
          (*destX60Qh_71) = NIM_NIL;
          returnLabelX60Qh_72: ;}}
      returnLabelX60Qh_70: ;}}
  result_2.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_2 = beside_4_bes7hmm4v1(x1_2, x2_2);
  if  (X60Qx_2.fld_0) {
    result_2.fld_0 = X60Qx_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_75 = X60Qx_2.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = add_0_funtz6gny(x1_2, X60Qx_2.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_2.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_80 = X60QcanRaise_0.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_85 = X60Qx_2.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&result_2.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_88 = (*X60Qlhs_2);
    {
      if  (destX60Qh_88) {
        NB8 X60QxX60Qh_89 = arcDec_0_sysvq0asl((&(*destX60Qh_88).r_00));
        if  (X60QxX60Qh_89) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_88).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_88);}
        ;}
      ;
      returnLabelX60Qh_90: ;}}
  (*X60Qlhs_2) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_91 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_91) = NIM_NIL;
      returnLabelX60Qh_92: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_95 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_100 = X60Qx_2.fld_1;
        {
          if  (destX60Qh_100) {
            NB8 X60QxX60Qh_101 = arcDec_0_sysvq0asl((&(*destX60Qh_100).r_00));
            if  (X60QxX60Qh_101) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_100).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_100);}
            ;}
          ;
          returnLabelX60Qh_102: ;}}
      returnLabelX60Qh_99: ;}}
  exc_0_sysvq0asl = X60QexitExc_8;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm add_3_witlvx8bf(NF64 x1_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_105 = (&(*(&result_3)).fld_1);
        {
          (*destX60Qh_105) = NIM_NIL;
          returnLabelX60Qh_106: ;}}
      returnLabelX60Qh_104: ;}}
  result_3.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_3 = beside_1_bes7hmm4v1(x2_3, x1_3);
  if  (X60Qx_3.fld_0) {
    result_3.fld_0 = X60Qx_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_109 = X60Qx_3.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = add_0_funtz6gny(X60Qx_3.fld_1, x2_3);
  if  (X60QcanRaise_0.fld_0) {
    result_3.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_114 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_119 = X60Qx_3.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_3 = (&result_3.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_122 = (*X60Qlhs_3);
    {
      if  (destX60Qh_122) {
        NB8 X60QxX60Qh_123 = arcDec_0_sysvq0asl((&(*destX60Qh_122).r_00));
        if  (X60QxX60Qh_123) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_122).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_122);}
        ;}
      ;
      returnLabelX60Qh_124: ;}}
  (*X60Qlhs_3) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_125 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_125) = NIM_NIL;
      returnLabelX60Qh_126: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_129 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_134 = X60Qx_3.fld_1;
        {
          if  (destX60Qh_134) {
            NB8 X60QxX60Qh_135 = arcDec_0_sysvq0asl((&(*destX60Qh_134).r_00));
            if  (X60QxX60Qh_135) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_134).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_134);}
            ;}
          ;
          returnLabelX60Qh_136: ;}}
      returnLabelX60Qh_133: ;}}
  exc_0_sysvq0asl = X60QexitExc_11;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm add_4_witlvx8bf(NI64 x1_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_4;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_139 = (&(*(&result_4)).fld_1);
        {
          (*destX60Qh_139) = NIM_NIL;
          returnLabelX60Qh_140: ;}}
      returnLabelX60Qh_138: ;}}
  result_4.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_4 = beside_2_bes7hmm4v1(x2_4, x1_4, NIM_FALSE);
  if  (X60Qx_4.fld_0) {
    result_4.fld_0 = X60Qx_4.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_143 = X60Qx_4.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = add_0_funtz6gny(X60Qx_4.fld_1, x2_4);
  if  (X60QcanRaise_0.fld_0) {
    result_4.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_148 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_153 = X60Qx_4.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_4.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_156 = (*X60Qlhs_4);
    {
      if  (destX60Qh_156) {
        NB8 X60QxX60Qh_157 = arcDec_0_sysvq0asl((&(*destX60Qh_156).r_00));
        if  (X60QxX60Qh_157) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_156).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_156);}
        ;}
      ;
      returnLabelX60Qh_158: ;}}
  (*X60Qlhs_4) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_159 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_159) = NIM_NIL;
      returnLabelX60Qh_160: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_163 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_163) {
            NB8 X60QxX60Qh_164 = arcDec_0_sysvq0asl((&(*destX60Qh_163).r_00));
            if  (X60QxX60Qh_164) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_163).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_163);}
            ;}
          ;
          returnLabelX60Qh_165: ;}}
      returnLabelX60Qh_162: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_168 = X60Qx_4.fld_1;
        {
          if  (destX60Qh_168) {
            NB8 X60QxX60Qh_169 = arcDec_0_sysvq0asl((&(*destX60Qh_168).r_00));
            if  (X60QxX60Qh_169) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_168).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_168);}
            ;}
          ;
          returnLabelX60Qh_170: ;}}
      returnLabelX60Qh_167: ;}}
  exc_0_sysvq0asl = X60QexitExc_14;
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm add_5_witlvx8bf(Complex_0_Ilfacl51_ask5c81m5 x1_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_173 = (&(*(&result_5)).fld_1);
        {
          (*destX60Qh_173) = NIM_NIL;
          returnLabelX60Qh_174: ;}}
      returnLabelX60Qh_172: ;}}
  result_5.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_5 = beside_4_bes7hmm4v1(x2_5, x1_5);
  if  (X60Qx_5.fld_0) {
    result_5.fld_0 = X60Qx_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_177 = X60Qx_5.fld_1;
          {
            if  (destX60Qh_177) {
              NB8 X60QxX60Qh_178 = arcDec_0_sysvq0asl((&(*destX60Qh_177).r_00));
              if  (X60QxX60Qh_178) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_177).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_177);}
              ;}
            ;
            returnLabelX60Qh_179: ;}}
        returnLabelX60Qh_176: ;}}
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = add_0_funtz6gny(X60Qx_5.fld_1, x2_5);
  if  (X60QcanRaise_0.fld_0) {
    result_5.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_182 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_182) {
              NB8 X60QxX60Qh_183 = arcDec_0_sysvq0asl((&(*destX60Qh_182).r_00));
              if  (X60QxX60Qh_183) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_182).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_182);}
              ;}
            ;
            returnLabelX60Qh_184: ;}}
        returnLabelX60Qh_181: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_187 = X60Qx_5.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_5 = (&result_5.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_190 = (*X60Qlhs_5);
    {
      if  (destX60Qh_190) {
        NB8 X60QxX60Qh_191 = arcDec_0_sysvq0asl((&(*destX60Qh_190).r_00));
        if  (X60QxX60Qh_191) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_190).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_190);}
        ;}
      ;
      returnLabelX60Qh_192: ;}}
  (*X60Qlhs_5) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_193 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_193) = NIM_NIL;
      returnLabelX60Qh_194: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_197 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_197) {
            NB8 X60QxX60Qh_198 = arcDec_0_sysvq0asl((&(*destX60Qh_197).r_00));
            if  (X60QxX60Qh_198) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_197).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_197);}
            ;}
          ;
          returnLabelX60Qh_199: ;}}
      returnLabelX60Qh_196: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_202 = X60Qx_5.fld_1;
        {
          if  (destX60Qh_202) {
            NB8 X60QxX60Qh_203 = arcDec_0_sysvq0asl((&(*destX60Qh_202).r_00));
            if  (X60QxX60Qh_203) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_202).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_202);}
            ;}
          ;
          returnLabelX60Qh_204: ;}}
      returnLabelX60Qh_201: ;}}
  exc_0_sysvq0asl = X60QexitExc_17;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm subtract_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_6, NF64 x2_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_6;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_207 = (&(*(&result_6)).fld_1);
        {
          (*destX60Qh_207) = NIM_NIL;
          returnLabelX60Qh_208: ;}}
      returnLabelX60Qh_206: ;}}
  result_6.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_6 = beside_1_bes7hmm4v1(x1_6, x2_6);
  if  (X60Qx_6.fld_0) {
    result_6.fld_0 = X60Qx_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_211 = X60Qx_6.fld_1;
          {
            if  (destX60Qh_211) {
              NB8 X60QxX60Qh_212 = arcDec_0_sysvq0asl((&(*destX60Qh_211).r_00));
              if  (X60QxX60Qh_212) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_211).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_211);}
              ;}
            ;
            returnLabelX60Qh_213: ;}}
        returnLabelX60Qh_210: ;}}
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = subtract_0_funtz6gny(x1_6, X60Qx_6.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_6.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_216 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_216) {
              NB8 X60QxX60Qh_217 = arcDec_0_sysvq0asl((&(*destX60Qh_216).r_00));
              if  (X60QxX60Qh_217) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_216).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_216);}
              ;}
            ;
            returnLabelX60Qh_218: ;}}
        returnLabelX60Qh_215: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_221 = X60Qx_6.fld_1;
          {
            if  (destX60Qh_221) {
              NB8 X60QxX60Qh_222 = arcDec_0_sysvq0asl((&(*destX60Qh_221).r_00));
              if  (X60QxX60Qh_222) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_221).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_221);}
              ;}
            ;
            returnLabelX60Qh_223: ;}}
        returnLabelX60Qh_220: ;}}
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_6 = (&result_6.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_224 = (*X60Qlhs_6);
    {
      if  (destX60Qh_224) {
        NB8 X60QxX60Qh_225 = arcDec_0_sysvq0asl((&(*destX60Qh_224).r_00));
        if  (X60QxX60Qh_225) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_224).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_224);}
        ;}
      ;
      returnLabelX60Qh_226: ;}}
  (*X60Qlhs_6) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_227 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_227) = NIM_NIL;
      returnLabelX60Qh_228: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_231 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_231) {
            NB8 X60QxX60Qh_232 = arcDec_0_sysvq0asl((&(*destX60Qh_231).r_00));
            if  (X60QxX60Qh_232) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_231).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_231);}
            ;}
          ;
          returnLabelX60Qh_233: ;}}
      returnLabelX60Qh_230: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_236 = X60Qx_6.fld_1;
        {
          if  (destX60Qh_236) {
            NB8 X60QxX60Qh_237 = arcDec_0_sysvq0asl((&(*destX60Qh_236).r_00));
            if  (X60QxX60Qh_237) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_236).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_236);}
            ;}
          ;
          returnLabelX60Qh_238: ;}}
      returnLabelX60Qh_235: ;}}
  exc_0_sysvq0asl = X60QexitExc_20;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm subtract_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_7, NI64 x2_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_241 = (&(*(&result_7)).fld_1);
        {
          (*destX60Qh_241) = NIM_NIL;
          returnLabelX60Qh_242: ;}}
      returnLabelX60Qh_240: ;}}
  result_7.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_7 = beside_2_bes7hmm4v1(x1_7, x2_7, NIM_FALSE);
  if  (X60Qx_7.fld_0) {
    result_7.fld_0 = X60Qx_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_245 = X60Qx_7.fld_1;
          {
            if  (destX60Qh_245) {
              NB8 X60QxX60Qh_246 = arcDec_0_sysvq0asl((&(*destX60Qh_245).r_00));
              if  (X60QxX60Qh_246) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_245).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_245);}
              ;}
            ;
            returnLabelX60Qh_247: ;}}
        returnLabelX60Qh_244: ;}}
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = subtract_0_funtz6gny(x1_7, X60Qx_7.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_7.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_250 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_250) {
              NB8 X60QxX60Qh_251 = arcDec_0_sysvq0asl((&(*destX60Qh_250).r_00));
              if  (X60QxX60Qh_251) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_250).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_250);}
              ;}
            ;
            returnLabelX60Qh_252: ;}}
        returnLabelX60Qh_249: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_255 = X60Qx_7.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&result_7.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_258 = (*X60Qlhs_7);
    {
      if  (destX60Qh_258) {
        NB8 X60QxX60Qh_259 = arcDec_0_sysvq0asl((&(*destX60Qh_258).r_00));
        if  (X60QxX60Qh_259) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_258).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_258);}
        ;}
      ;
      returnLabelX60Qh_260: ;}}
  (*X60Qlhs_7) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_261 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_261) = NIM_NIL;
      returnLabelX60Qh_262: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_265 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_265) {
            NB8 X60QxX60Qh_266 = arcDec_0_sysvq0asl((&(*destX60Qh_265).r_00));
            if  (X60QxX60Qh_266) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_265).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_265);}
            ;}
          ;
          returnLabelX60Qh_267: ;}}
      returnLabelX60Qh_264: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_270 = X60Qx_7.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_23;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm subtract_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, Complex_0_Ilfacl51_ask5c81m5 x2_8){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_8;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_275 = (&(*(&result_8)).fld_1);
        {
          (*destX60Qh_275) = NIM_NIL;
          returnLabelX60Qh_276: ;}}
      returnLabelX60Qh_274: ;}}
  result_8.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_8 = beside_4_bes7hmm4v1(x1_8, x2_8);
  if  (X60Qx_8.fld_0) {
    result_8.fld_0 = X60Qx_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_279 = X60Qx_8.fld_1;
          {
            if  (destX60Qh_279) {
              NB8 X60QxX60Qh_280 = arcDec_0_sysvq0asl((&(*destX60Qh_279).r_00));
              if  (X60QxX60Qh_280) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_279).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_279);}
              ;}
            ;
            returnLabelX60Qh_281: ;}}
        returnLabelX60Qh_278: ;}}
    exc_0_sysvq0asl = X60QexitExc_24;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = subtract_0_funtz6gny(x1_8, X60Qx_8.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_8.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_284 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_284) {
              NB8 X60QxX60Qh_285 = arcDec_0_sysvq0asl((&(*destX60Qh_284).r_00));
              if  (X60QxX60Qh_285) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_284).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_284);}
              ;}
            ;
            returnLabelX60Qh_286: ;}}
        returnLabelX60Qh_283: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_289 = X60Qx_8.fld_1;
          {
            if  (destX60Qh_289) {
              NB8 X60QxX60Qh_290 = arcDec_0_sysvq0asl((&(*destX60Qh_289).r_00));
              if  (X60QxX60Qh_290) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_289).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_289);}
              ;}
            ;
            returnLabelX60Qh_291: ;}}
        returnLabelX60Qh_288: ;}}
    exc_0_sysvq0asl = X60QexitExc_25;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&result_8.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_292 = (*X60Qlhs_8);
    {
      if  (destX60Qh_292) {
        NB8 X60QxX60Qh_293 = arcDec_0_sysvq0asl((&(*destX60Qh_292).r_00));
        if  (X60QxX60Qh_293) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_292).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_292);}
        ;}
      ;
      returnLabelX60Qh_294: ;}}
  (*X60Qlhs_8) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_295 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_295) = NIM_NIL;
      returnLabelX60Qh_296: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_299 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_299) {
            NB8 X60QxX60Qh_300 = arcDec_0_sysvq0asl((&(*destX60Qh_299).r_00));
            if  (X60QxX60Qh_300) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_299).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_299);}
            ;}
          ;
          returnLabelX60Qh_301: ;}}
      returnLabelX60Qh_298: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_304 = X60Qx_8.fld_1;
        {
          if  (destX60Qh_304) {
            NB8 X60QxX60Qh_305 = arcDec_0_sysvq0asl((&(*destX60Qh_304).r_00));
            if  (X60QxX60Qh_305) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_304).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_304);}
            ;}
          ;
          returnLabelX60Qh_306: ;}}
      returnLabelX60Qh_303: ;}}
  exc_0_sysvq0asl = X60QexitExc_26;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm subtract_3_witlvx8bf(NF64 x1_9, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_9){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_9;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_309 = (&(*(&result_9)).fld_1);
        {
          (*destX60Qh_309) = NIM_NIL;
          returnLabelX60Qh_310: ;}}
      returnLabelX60Qh_308: ;}}
  result_9.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_9 = beside_1_bes7hmm4v1(x2_9, x1_9);
  if  (X60Qx_9.fld_0) {
    result_9.fld_0 = X60Qx_9.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_313 = X60Qx_9.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_27;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = subtract_0_funtz6gny(X60Qx_9.fld_1, x2_9);
  if  (X60QcanRaise_0.fld_0) {
    result_9.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_318 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_323 = X60Qx_9.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_9 = (&result_9.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_326 = (*X60Qlhs_9);
    {
      if  (destX60Qh_326) {
        NB8 X60QxX60Qh_327 = arcDec_0_sysvq0asl((&(*destX60Qh_326).r_00));
        if  (X60QxX60Qh_327) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_326).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_326);}
        ;}
      ;
      returnLabelX60Qh_328: ;}}
  (*X60Qlhs_9) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_329 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_329) = NIM_NIL;
      returnLabelX60Qh_330: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_333 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_338 = X60Qx_9.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_29;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm subtract_4_witlvx8bf(NI64 x1_10, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_10){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_10;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_343 = (&(*(&result_10)).fld_1);
        {
          (*destX60Qh_343) = NIM_NIL;
          returnLabelX60Qh_344: ;}}
      returnLabelX60Qh_342: ;}}
  result_10.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_10 = beside_2_bes7hmm4v1(x2_10, x1_10, NIM_FALSE);
  if  (X60Qx_10.fld_0) {
    result_10.fld_0 = X60Qx_10.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_347 = X60Qx_10.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = subtract_0_funtz6gny(X60Qx_10.fld_1, x2_10);
  if  (X60QcanRaise_0.fld_0) {
    result_10.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_352 = X60QcanRaise_0.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_357 = X60Qx_10.fld_1;
          {
            if  (destX60Qh_357) {
              NB8 X60QxX60Qh_358 = arcDec_0_sysvq0asl((&(*destX60Qh_357).r_00));
              if  (X60QxX60Qh_358) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_357).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_357);}
              ;}
            ;
            returnLabelX60Qh_359: ;}}
        returnLabelX60Qh_356: ;}}
    exc_0_sysvq0asl = X60QexitExc_31;
    return result_10;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&result_10.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_360 = (*X60Qlhs_10);
    {
      if  (destX60Qh_360) {
        NB8 X60QxX60Qh_361 = arcDec_0_sysvq0asl((&(*destX60Qh_360).r_00));
        if  (X60QxX60Qh_361) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_360).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_360);}
        ;}
      ;
      returnLabelX60Qh_362: ;}}
  (*X60Qlhs_10) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_363 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_363) = NIM_NIL;
      returnLabelX60Qh_364: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_367 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_372 = X60Qx_10.fld_1;
        {
          if  (destX60Qh_372) {
            NB8 X60QxX60Qh_373 = arcDec_0_sysvq0asl((&(*destX60Qh_372).r_00));
            if  (X60QxX60Qh_373) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_372).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_372);}
            ;}
          ;
          returnLabelX60Qh_374: ;}}
      returnLabelX60Qh_371: ;}}
  exc_0_sysvq0asl = X60QexitExc_32;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm subtract_5_witlvx8bf(Complex_0_Ilfacl51_ask5c81m5 x1_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_11){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_11;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_377 = (&(*(&result_11)).fld_1);
        {
          (*destX60Qh_377) = NIM_NIL;
          returnLabelX60Qh_378: ;}}
      returnLabelX60Qh_376: ;}}
  result_11.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_11 = beside_4_bes7hmm4v1(x2_11, x1_11);
  if  (X60Qx_11.fld_0) {
    result_11.fld_0 = X60Qx_11.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_381 = X60Qx_11.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_33;
    return result_11;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = subtract_0_funtz6gny(X60Qx_11.fld_1, x2_11);
  if  (X60QcanRaise_0.fld_0) {
    result_11.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_386 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_386) {
              NB8 X60QxX60Qh_387 = arcDec_0_sysvq0asl((&(*destX60Qh_386).r_00));
              if  (X60QxX60Qh_387) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_386).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_386);}
              ;}
            ;
            returnLabelX60Qh_388: ;}}
        returnLabelX60Qh_385: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_391 = X60Qx_11.fld_1;
          {
            if  (destX60Qh_391) {
              NB8 X60QxX60Qh_392 = arcDec_0_sysvq0asl((&(*destX60Qh_391).r_00));
              if  (X60QxX60Qh_392) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_391).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_391);}
              ;}
            ;
            returnLabelX60Qh_393: ;}}
        returnLabelX60Qh_390: ;}}
    exc_0_sysvq0asl = X60QexitExc_34;
    return result_11;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_11.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_394 = (*X60Qlhs_11);
    {
      if  (destX60Qh_394) {
        NB8 X60QxX60Qh_395 = arcDec_0_sysvq0asl((&(*destX60Qh_394).r_00));
        if  (X60QxX60Qh_395) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_394).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_394);}
        ;}
      ;
      returnLabelX60Qh_396: ;}}
  (*X60Qlhs_11) = X60QcanRaise_0.fld_1;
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
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_406 = X60Qx_11.fld_1;
        {
          if  (destX60Qh_406) {
            NB8 X60QxX60Qh_407 = arcDec_0_sysvq0asl((&(*destX60Qh_406).r_00));
            if  (X60QxX60Qh_407) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_406).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_406);}
            ;}
          ;
          returnLabelX60Qh_408: ;}}
      returnLabelX60Qh_405: ;}}
  exc_0_sysvq0asl = X60QexitExc_35;
  return result_11;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_12, NF64 x2_12){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_12;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_411 = (&(*(&result_12)).fld_1);
        {
          (*destX60Qh_411) = NIM_NIL;
          returnLabelX60Qh_412: ;}}
      returnLabelX60Qh_410: ;}}
  result_12.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_12 = beside_1_bes7hmm4v1(x1_12, x2_12);
  if  (X60Qx_12.fld_0) {
    result_12.fld_0 = X60Qx_12.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_415 = X60Qx_12.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_12;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = multiply_0_funtz6gny(x1_12, X60Qx_12.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_12.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_420 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_425 = X60Qx_12.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_37;
    return result_12;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_12.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_428 = (*X60Qlhs_12);
    {
      if  (destX60Qh_428) {
        NB8 X60QxX60Qh_429 = arcDec_0_sysvq0asl((&(*destX60Qh_428).r_00));
        if  (X60QxX60Qh_429) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_428).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_428);}
        ;}
      ;
      returnLabelX60Qh_430: ;}}
  (*X60Qlhs_12) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_431 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_431) = NIM_NIL;
      returnLabelX60Qh_432: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_435 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_440 = X60Qx_12.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_38;
  return result_12;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_13, NI64 x2_13){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_13;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_445 = (&(*(&result_13)).fld_1);
        {
          (*destX60Qh_445) = NIM_NIL;
          returnLabelX60Qh_446: ;}}
      returnLabelX60Qh_444: ;}}
  result_13.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_13 = beside_2_bes7hmm4v1(x1_13, x2_13, NIM_FALSE);
  if  (X60Qx_13.fld_0) {
    result_13.fld_0 = X60Qx_13.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_449 = X60Qx_13.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_39;
    return result_13;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = multiply_0_funtz6gny(x1_13, X60Qx_13.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_13.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_454 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_459 = X60Qx_13.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_40;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_13 = (&result_13.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_462 = (*X60Qlhs_13);
    {
      if  (destX60Qh_462) {
        NB8 X60QxX60Qh_463 = arcDec_0_sysvq0asl((&(*destX60Qh_462).r_00));
        if  (X60QxX60Qh_463) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_462).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_462);}
        ;}
      ;
      returnLabelX60Qh_464: ;}}
  (*X60Qlhs_13) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_465 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_465) = NIM_NIL;
      returnLabelX60Qh_466: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_469 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_474 = X60Qx_13.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_41;
  return result_13;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_14, Complex_0_Ilfacl51_ask5c81m5 x2_14){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_14;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_479 = (&(*(&result_14)).fld_1);
        {
          (*destX60Qh_479) = NIM_NIL;
          returnLabelX60Qh_480: ;}}
      returnLabelX60Qh_478: ;}}
  result_14.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_14 = beside_4_bes7hmm4v1(x1_14, x2_14);
  if  (X60Qx_14.fld_0) {
    result_14.fld_0 = X60Qx_14.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_483 = X60Qx_14.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_42;
    return result_14;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = multiply_0_funtz6gny(x1_14, X60Qx_14.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_14.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_488 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_493 = X60Qx_14.fld_1;
          {
            if  (destX60Qh_493) {
              NB8 X60QxX60Qh_494 = arcDec_0_sysvq0asl((&(*destX60Qh_493).r_00));
              if  (X60QxX60Qh_494) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_493).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_493);}
              ;}
            ;
            returnLabelX60Qh_495: ;}}
        returnLabelX60Qh_492: ;}}
    exc_0_sysvq0asl = X60QexitExc_43;
    return result_14;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_14 = (&result_14.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_496 = (*X60Qlhs_14);
    {
      if  (destX60Qh_496) {
        NB8 X60QxX60Qh_497 = arcDec_0_sysvq0asl((&(*destX60Qh_496).r_00));
        if  (X60QxX60Qh_497) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_496).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_496);}
        ;}
      ;
      returnLabelX60Qh_498: ;}}
  (*X60Qlhs_14) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_499 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_499) = NIM_NIL;
      returnLabelX60Qh_500: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_503 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_503) {
            NB8 X60QxX60Qh_504 = arcDec_0_sysvq0asl((&(*destX60Qh_503).r_00));
            if  (X60QxX60Qh_504) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_503).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_503);}
            ;}
          ;
          returnLabelX60Qh_505: ;}}
      returnLabelX60Qh_502: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_508 = X60Qx_14.fld_1;
        {
          if  (destX60Qh_508) {
            NB8 X60QxX60Qh_509 = arcDec_0_sysvq0asl((&(*destX60Qh_508).r_00));
            if  (X60QxX60Qh_509) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_508).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_508);}
            ;}
          ;
          returnLabelX60Qh_510: ;}}
      returnLabelX60Qh_507: ;}}
  exc_0_sysvq0asl = X60QexitExc_44;
  return result_14;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_3_witlvx8bf(NF64 x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_15;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_513 = (&(*(&result_15)).fld_1);
        {
          (*destX60Qh_513) = NIM_NIL;
          returnLabelX60Qh_514: ;}}
      returnLabelX60Qh_512: ;}}
  result_15.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_15 = beside_1_bes7hmm4v1(x2_15, x1_15);
  if  (X60Qx_15.fld_0) {
    result_15.fld_0 = X60Qx_15.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_517 = X60Qx_15.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_45;
    return result_15;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = multiply_0_funtz6gny(X60Qx_15.fld_1, x2_15);
  if  (X60QcanRaise_0.fld_0) {
    result_15.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_527 = X60Qx_15.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_46;
    return result_15;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&result_15.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_530 = (*X60Qlhs_15);
    {
      if  (destX60Qh_530) {
        NB8 X60QxX60Qh_531 = arcDec_0_sysvq0asl((&(*destX60Qh_530).r_00));
        if  (X60QxX60Qh_531) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_530).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_530);}
        ;}
      ;
      returnLabelX60Qh_532: ;}}
  (*X60Qlhs_15) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_533 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_533) = NIM_NIL;
      returnLabelX60Qh_534: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_537 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_537) {
            NB8 X60QxX60Qh_538 = arcDec_0_sysvq0asl((&(*destX60Qh_537).r_00));
            if  (X60QxX60Qh_538) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_537).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_537);}
            ;}
          ;
          returnLabelX60Qh_539: ;}}
      returnLabelX60Qh_536: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_542 = X60Qx_15.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_47;
  return result_15;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_4_witlvx8bf(NI64 x1_16, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_16){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_16;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_547 = (&(*(&result_16)).fld_1);
        {
          (*destX60Qh_547) = NIM_NIL;
          returnLabelX60Qh_548: ;}}
      returnLabelX60Qh_546: ;}}
  result_16.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_16 = beside_2_bes7hmm4v1(x2_16, x1_16, NIM_FALSE);
  if  (X60Qx_16.fld_0) {
    result_16.fld_0 = X60Qx_16.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_551 = X60Qx_16.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_48;
    return result_16;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = multiply_0_funtz6gny(X60Qx_16.fld_1, x2_16);
  if  (X60QcanRaise_0.fld_0) {
    result_16.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_556 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_561 = X60Qx_16.fld_1;
          {
            if  (destX60Qh_561) {
              NB8 X60QxX60Qh_562 = arcDec_0_sysvq0asl((&(*destX60Qh_561).r_00));
              if  (X60QxX60Qh_562) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_561).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_561);}
              ;}
            ;
            returnLabelX60Qh_563: ;}}
        returnLabelX60Qh_560: ;}}
    exc_0_sysvq0asl = X60QexitExc_49;
    return result_16;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_16.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_564 = (*X60Qlhs_16);
    {
      if  (destX60Qh_564) {
        NB8 X60QxX60Qh_565 = arcDec_0_sysvq0asl((&(*destX60Qh_564).r_00));
        if  (X60QxX60Qh_565) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_564).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_564);}
        ;}
      ;
      returnLabelX60Qh_566: ;}}
  (*X60Qlhs_16) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_567 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_567) = NIM_NIL;
      returnLabelX60Qh_568: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_571 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_576 = X60Qx_16.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_50;
  return result_16;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_5_witlvx8bf(Complex_0_Ilfacl51_ask5c81m5 x1_17, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_17){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_17;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_581 = (&(*(&result_17)).fld_1);
        {
          (*destX60Qh_581) = NIM_NIL;
          returnLabelX60Qh_582: ;}}
      returnLabelX60Qh_580: ;}}
  result_17.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_17 = beside_4_bes7hmm4v1(x2_17, x1_17);
  if  (X60Qx_17.fld_0) {
    result_17.fld_0 = X60Qx_17.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_585 = X60Qx_17.fld_1;
          {
            if  (destX60Qh_585) {
              NB8 X60QxX60Qh_586 = arcDec_0_sysvq0asl((&(*destX60Qh_585).r_00));
              if  (X60QxX60Qh_586) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_585).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_585);}
              ;}
            ;
            returnLabelX60Qh_587: ;}}
        returnLabelX60Qh_584: ;}}
    exc_0_sysvq0asl = X60QexitExc_51;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = multiply_0_funtz6gny(X60Qx_17.fld_1, x2_17);
  if  (X60QcanRaise_0.fld_0) {
    result_17.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_590 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_590) {
              NB8 X60QxX60Qh_591 = arcDec_0_sysvq0asl((&(*destX60Qh_590).r_00));
              if  (X60QxX60Qh_591) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_590).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_590);}
              ;}
            ;
            returnLabelX60Qh_592: ;}}
        returnLabelX60Qh_589: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_595 = X60Qx_17.fld_1;
          {
            if  (destX60Qh_595) {
              NB8 X60QxX60Qh_596 = arcDec_0_sysvq0asl((&(*destX60Qh_595).r_00));
              if  (X60QxX60Qh_596) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_595).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_595);}
              ;}
            ;
            returnLabelX60Qh_597: ;}}
        returnLabelX60Qh_594: ;}}
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_17;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&result_17.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_598 = (*X60Qlhs_17);
    {
      if  (destX60Qh_598) {
        NB8 X60QxX60Qh_599 = arcDec_0_sysvq0asl((&(*destX60Qh_598).r_00));
        if  (X60QxX60Qh_599) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_598).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_598);}
        ;}
      ;
      returnLabelX60Qh_600: ;}}
  (*X60Qlhs_17) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_601 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_601) = NIM_NIL;
      returnLabelX60Qh_602: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_605 = X60QcanRaise_0.fld_1;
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
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_610 = X60Qx_17.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_53;
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm divide_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_18, NF64 x2_18){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_18;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_615 = (&(*(&result_18)).fld_1);
        {
          (*destX60Qh_615) = NIM_NIL;
          returnLabelX60Qh_616: ;}}
      returnLabelX60Qh_614: ;}}
  result_18.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_18 = beside_5_bes7hmm4v1(IL64(3), x1_18, x2_18);
  if  (X60Qx_18.fld_0) {
    result_18.fld_0 = X60Qx_18.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_619 = X60Qx_18.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_54;
    return result_18;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = divide_0_funtz6gny(x1_18, X60Qx_18.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_18.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_624 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_624) {
              NB8 X60QxX60Qh_625 = arcDec_0_sysvq0asl((&(*destX60Qh_624).r_00));
              if  (X60QxX60Qh_625) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_624).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_624);}
              ;}
            ;
            returnLabelX60Qh_626: ;}}
        returnLabelX60Qh_623: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_629 = X60Qx_18.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_55;
    return result_18;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_18.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_632 = (*X60Qlhs_18);
    {
      if  (destX60Qh_632) {
        NB8 X60QxX60Qh_633 = arcDec_0_sysvq0asl((&(*destX60Qh_632).r_00));
        if  (X60QxX60Qh_633) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_632).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_632);}
        ;}
      ;
      returnLabelX60Qh_634: ;}}
  (*X60Qlhs_18) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_635 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_635) = NIM_NIL;
      returnLabelX60Qh_636: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_639 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_644 = X60Qx_18.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_56;
  return result_18;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm divide_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_19, NI64 x2_19){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_19;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_649 = (&(*(&result_19)).fld_1);
        {
          (*destX60Qh_649) = NIM_NIL;
          returnLabelX60Qh_650: ;}}
      returnLabelX60Qh_648: ;}}
  result_19.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_19 = beside_6_bes7hmm4v1(IL64(3), x1_19, x2_19);
  if  (X60Qx_19.fld_0) {
    result_19.fld_0 = X60Qx_19.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_653 = X60Qx_19.fld_1;
          {
            if  (destX60Qh_653) {
              NB8 X60QxX60Qh_654 = arcDec_0_sysvq0asl((&(*destX60Qh_653).r_00));
              if  (X60QxX60Qh_654) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_653).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_653);}
              ;}
            ;
            returnLabelX60Qh_655: ;}}
        returnLabelX60Qh_652: ;}}
    exc_0_sysvq0asl = X60QexitExc_57;
    return result_19;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = divide_0_funtz6gny(x1_19, X60Qx_19.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_19.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_658 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_658) {
              NB8 X60QxX60Qh_659 = arcDec_0_sysvq0asl((&(*destX60Qh_658).r_00));
              if  (X60QxX60Qh_659) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_658).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_658);}
              ;}
            ;
            returnLabelX60Qh_660: ;}}
        returnLabelX60Qh_657: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_663 = X60Qx_19.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_58;
    return result_19;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_19 = (&result_19.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_666 = (*X60Qlhs_19);
    {
      if  (destX60Qh_666) {
        NB8 X60QxX60Qh_667 = arcDec_0_sysvq0asl((&(*destX60Qh_666).r_00));
        if  (X60QxX60Qh_667) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_666).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_666);}
        ;}
      ;
      returnLabelX60Qh_668: ;}}
  (*X60Qlhs_19) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_669 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_669) = NIM_NIL;
      returnLabelX60Qh_670: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_673 = X60QcanRaise_0.fld_1;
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
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_678 = X60Qx_19.fld_1;
        {
          if  (destX60Qh_678) {
            NB8 X60QxX60Qh_679 = arcDec_0_sysvq0asl((&(*destX60Qh_678).r_00));
            if  (X60QxX60Qh_679) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_678).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_678);}
            ;}
          ;
          returnLabelX60Qh_680: ;}}
      returnLabelX60Qh_677: ;}}
  exc_0_sysvq0asl = X60QexitExc_59;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm divide_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_20, Complex_0_Ilfacl51_ask5c81m5 x2_20){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_20;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_683 = (&(*(&result_20)).fld_1);
        {
          (*destX60Qh_683) = NIM_NIL;
          returnLabelX60Qh_684: ;}}
      returnLabelX60Qh_682: ;}}
  result_20.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20 = beside_4_bes7hmm4v1(x1_20, x2_20);
  if  (X60Qx_20.fld_0) {
    result_20.fld_0 = X60Qx_20.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_687 = X60Qx_20.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_60;
    return result_20;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = divide_0_funtz6gny(x1_20, X60Qx_20.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_20.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_692 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_697 = X60Qx_20.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_61;
    return result_20;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_20 = (&result_20.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_700 = (*X60Qlhs_20);
    {
      if  (destX60Qh_700) {
        NB8 X60QxX60Qh_701 = arcDec_0_sysvq0asl((&(*destX60Qh_700).r_00));
        if  (X60QxX60Qh_701) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_700).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_700);}
        ;}
      ;
      returnLabelX60Qh_702: ;}}
  (*X60Qlhs_20) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_703 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_703) = NIM_NIL;
      returnLabelX60Qh_704: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_707 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_712 = X60Qx_20.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_62;
  return result_20;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm divide_3_witlvx8bf(NF64 x1_21, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_21){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_21;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_717 = (&(*(&result_21)).fld_1);
        {
          (*destX60Qh_717) = NIM_NIL;
          returnLabelX60Qh_718: ;}}
      returnLabelX60Qh_716: ;}}
  result_21.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = beside_5_bes7hmm4v1(IL64(3), x2_21, x1_21);
  if  (X60Qx_21.fld_0) {
    result_21.fld_0 = X60Qx_21.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_721 = X60Qx_21.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_63;
    return result_21;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = divide_0_funtz6gny(X60Qx_21.fld_1, x2_21);
  if  (X60QcanRaise_0.fld_0) {
    result_21.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_726 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_726) {
              NB8 X60QxX60Qh_727 = arcDec_0_sysvq0asl((&(*destX60Qh_726).r_00));
              if  (X60QxX60Qh_727) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_726).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_726);}
              ;}
            ;
            returnLabelX60Qh_728: ;}}
        returnLabelX60Qh_725: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_731 = X60Qx_21.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_64;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_21 = (&result_21.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_734 = (*X60Qlhs_21);
    {
      if  (destX60Qh_734) {
        NB8 X60QxX60Qh_735 = arcDec_0_sysvq0asl((&(*destX60Qh_734).r_00));
        if  (X60QxX60Qh_735) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_734).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_734);}
        ;}
      ;
      returnLabelX60Qh_736: ;}}
  (*X60Qlhs_21) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_737 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_737) = NIM_NIL;
      returnLabelX60Qh_738: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_741 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_746 = X60Qx_21.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_65;
  return result_21;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm divide_4_witlvx8bf(NI64 x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_22;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_751 = (&(*(&result_22)).fld_1);
        {
          (*destX60Qh_751) = NIM_NIL;
          returnLabelX60Qh_752: ;}}
      returnLabelX60Qh_750: ;}}
  result_22.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = beside_6_bes7hmm4v1(IL64(3), x2_22, x1_22);
  if  (X60Qx_22.fld_0) {
    result_22.fld_0 = X60Qx_22.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_755 = X60Qx_22.fld_1;
          {
            if  (destX60Qh_755) {
              NB8 X60QxX60Qh_756 = arcDec_0_sysvq0asl((&(*destX60Qh_755).r_00));
              if  (X60QxX60Qh_756) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_755).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_755);}
              ;}
            ;
            returnLabelX60Qh_757: ;}}
        returnLabelX60Qh_754: ;}}
    exc_0_sysvq0asl = X60QexitExc_66;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = divide_0_funtz6gny(X60Qx_22.fld_1, x2_22);
  if  (X60QcanRaise_0.fld_0) {
    result_22.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_760 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_760) {
              NB8 X60QxX60Qh_761 = arcDec_0_sysvq0asl((&(*destX60Qh_760).r_00));
              if  (X60QxX60Qh_761) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_760).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_760);}
              ;}
            ;
            returnLabelX60Qh_762: ;}}
        returnLabelX60Qh_759: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_765 = X60Qx_22.fld_1;
          {
            if  (destX60Qh_765) {
              NB8 X60QxX60Qh_766 = arcDec_0_sysvq0asl((&(*destX60Qh_765).r_00));
              if  (X60QxX60Qh_766) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_765).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_765);}
              ;}
            ;
            returnLabelX60Qh_767: ;}}
        returnLabelX60Qh_764: ;}}
    exc_0_sysvq0asl = X60QexitExc_67;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&result_22.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_768 = (*X60Qlhs_22);
    {
      if  (destX60Qh_768) {
        NB8 X60QxX60Qh_769 = arcDec_0_sysvq0asl((&(*destX60Qh_768).r_00));
        if  (X60QxX60Qh_769) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_768).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_768);}
        ;}
      ;
      returnLabelX60Qh_770: ;}}
  (*X60Qlhs_22) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_771 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_771) = NIM_NIL;
      returnLabelX60Qh_772: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_775 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_775) {
            NB8 X60QxX60Qh_776 = arcDec_0_sysvq0asl((&(*destX60Qh_775).r_00));
            if  (X60QxX60Qh_776) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_775).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_775);}
            ;}
          ;
          returnLabelX60Qh_777: ;}}
      returnLabelX60Qh_774: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_780 = X60Qx_22.fld_1;
        {
          if  (destX60Qh_780) {
            NB8 X60QxX60Qh_781 = arcDec_0_sysvq0asl((&(*destX60Qh_780).r_00));
            if  (X60QxX60Qh_781) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_780).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_780);}
            ;}
          ;
          returnLabelX60Qh_782: ;}}
      returnLabelX60Qh_779: ;}}
  exc_0_sysvq0asl = X60QexitExc_68;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm divide_5_witlvx8bf(Complex_0_Ilfacl51_ask5c81m5 x1_23, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_23){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_23;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_785 = (&(*(&result_23)).fld_1);
        {
          (*destX60Qh_785) = NIM_NIL;
          returnLabelX60Qh_786: ;}}
      returnLabelX60Qh_784: ;}}
  result_23.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_23 = beside_4_bes7hmm4v1(x2_23, x1_23);
  if  (X60Qx_23.fld_0) {
    result_23.fld_0 = X60Qx_23.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_789 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_789) {
              NB8 X60QxX60Qh_790 = arcDec_0_sysvq0asl((&(*destX60Qh_789).r_00));
              if  (X60QxX60Qh_790) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_789).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_789);}
              ;}
            ;
            returnLabelX60Qh_791: ;}}
        returnLabelX60Qh_788: ;}}
    exc_0_sysvq0asl = X60QexitExc_69;
    return result_23;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = divide_0_funtz6gny(X60Qx_23.fld_1, x2_23);
  if  (X60QcanRaise_0.fld_0) {
    result_23.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_794 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_794) {
              NB8 X60QxX60Qh_795 = arcDec_0_sysvq0asl((&(*destX60Qh_794).r_00));
              if  (X60QxX60Qh_795) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_794).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_794);}
              ;}
            ;
            returnLabelX60Qh_796: ;}}
        returnLabelX60Qh_793: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_799 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_799) {
              NB8 X60QxX60Qh_800 = arcDec_0_sysvq0asl((&(*destX60Qh_799).r_00));
              if  (X60QxX60Qh_800) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_799).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_799);}
              ;}
            ;
            returnLabelX60Qh_801: ;}}
        returnLabelX60Qh_798: ;}}
    exc_0_sysvq0asl = X60QexitExc_70;
    return result_23;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_23 = (&result_23.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_802 = (*X60Qlhs_23);
    {
      if  (destX60Qh_802) {
        NB8 X60QxX60Qh_803 = arcDec_0_sysvq0asl((&(*destX60Qh_802).r_00));
        if  (X60QxX60Qh_803) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_802).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_802);}
        ;}
      ;
      returnLabelX60Qh_804: ;}}
  (*X60Qlhs_23) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_805 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_805) = NIM_NIL;
      returnLabelX60Qh_806: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_809 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_809) {
            NB8 X60QxX60Qh_810 = arcDec_0_sysvq0asl((&(*destX60Qh_809).r_00));
            if  (X60QxX60Qh_810) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_809).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_809);}
            ;}
          ;
          returnLabelX60Qh_811: ;}}
      returnLabelX60Qh_808: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_814 = X60Qx_23.fld_1;
        {
          if  (destX60Qh_814) {
            NB8 X60QxX60Qh_815 = arcDec_0_sysvq0asl((&(*destX60Qh_814).r_00));
            if  (X60QxX60Qh_815) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_814).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_814);}
            ;}
          ;
          returnLabelX60Qh_816: ;}}
      returnLabelX60Qh_813: ;}}
  exc_0_sysvq0asl = X60QexitExc_71;
  return result_23;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm floorDivide_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_24, NF64 x2_24){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_24;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_819 = (&(*(&result_24)).fld_1);
        {
          (*destX60Qh_819) = NIM_NIL;
          returnLabelX60Qh_820: ;}}
      returnLabelX60Qh_818: ;}}
  result_24.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = beside_1_bes7hmm4v1(x1_24, x2_24);
  if  (X60Qx_24.fld_0) {
    result_24.fld_0 = X60Qx_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_823 = X60Qx_24.fld_1;
          {
            if  (destX60Qh_823) {
              NB8 X60QxX60Qh_824 = arcDec_0_sysvq0asl((&(*destX60Qh_823).r_00));
              if  (X60QxX60Qh_824) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_823).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_823);}
              ;}
            ;
            returnLabelX60Qh_825: ;}}
        returnLabelX60Qh_822: ;}}
    exc_0_sysvq0asl = X60QexitExc_72;
    return result_24;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = floorDivide_0_funtz6gny(x1_24, X60Qx_24.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_24.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_828 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_828) {
              NB8 X60QxX60Qh_829 = arcDec_0_sysvq0asl((&(*destX60Qh_828).r_00));
              if  (X60QxX60Qh_829) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_828).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_828);}
              ;}
            ;
            returnLabelX60Qh_830: ;}}
        returnLabelX60Qh_827: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_833 = X60Qx_24.fld_1;
          {
            if  (destX60Qh_833) {
              NB8 X60QxX60Qh_834 = arcDec_0_sysvq0asl((&(*destX60Qh_833).r_00));
              if  (X60QxX60Qh_834) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_833).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_833);}
              ;}
            ;
            returnLabelX60Qh_835: ;}}
        returnLabelX60Qh_832: ;}}
    exc_0_sysvq0asl = X60QexitExc_73;
    return result_24;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_24.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_836 = (*X60Qlhs_24);
    {
      if  (destX60Qh_836) {
        NB8 X60QxX60Qh_837 = arcDec_0_sysvq0asl((&(*destX60Qh_836).r_00));
        if  (X60QxX60Qh_837) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_836).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_836);}
        ;}
      ;
      returnLabelX60Qh_838: ;}}
  (*X60Qlhs_24) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_839 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_839) = NIM_NIL;
      returnLabelX60Qh_840: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_843 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_843) {
            NB8 X60QxX60Qh_844 = arcDec_0_sysvq0asl((&(*destX60Qh_843).r_00));
            if  (X60QxX60Qh_844) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_843).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_843);}
            ;}
          ;
          returnLabelX60Qh_845: ;}}
      returnLabelX60Qh_842: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_848 = X60Qx_24.fld_1;
        {
          if  (destX60Qh_848) {
            NB8 X60QxX60Qh_849 = arcDec_0_sysvq0asl((&(*destX60Qh_848).r_00));
            if  (X60QxX60Qh_849) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_848).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_848);}
            ;}
          ;
          returnLabelX60Qh_850: ;}}
      returnLabelX60Qh_847: ;}}
  exc_0_sysvq0asl = X60QexitExc_74;
  return result_24;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm floorDivide_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_25, NI64 x2_25){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_25;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_853 = (&(*(&result_25)).fld_1);
        {
          (*destX60Qh_853) = NIM_NIL;
          returnLabelX60Qh_854: ;}}
      returnLabelX60Qh_852: ;}}
  result_25.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = beside_2_bes7hmm4v1(x1_25, x2_25, NIM_FALSE);
  if  (X60Qx_25.fld_0) {
    result_25.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_857 = X60Qx_25.fld_1;
          {
            if  (destX60Qh_857) {
              NB8 X60QxX60Qh_858 = arcDec_0_sysvq0asl((&(*destX60Qh_857).r_00));
              if  (X60QxX60Qh_858) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_857).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_857);}
              ;}
            ;
            returnLabelX60Qh_859: ;}}
        returnLabelX60Qh_856: ;}}
    exc_0_sysvq0asl = X60QexitExc_75;
    return result_25;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = floorDivide_0_funtz6gny(x1_25, X60Qx_25.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_25.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_862 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_862) {
              NB8 X60QxX60Qh_863 = arcDec_0_sysvq0asl((&(*destX60Qh_862).r_00));
              if  (X60QxX60Qh_863) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_862).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_862);}
              ;}
            ;
            returnLabelX60Qh_864: ;}}
        returnLabelX60Qh_861: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_867 = X60Qx_25.fld_1;
          {
            if  (destX60Qh_867) {
              NB8 X60QxX60Qh_868 = arcDec_0_sysvq0asl((&(*destX60Qh_867).r_00));
              if  (X60QxX60Qh_868) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_867).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_867);}
              ;}
            ;
            returnLabelX60Qh_869: ;}}
        returnLabelX60Qh_866: ;}}
    exc_0_sysvq0asl = X60QexitExc_76;
    return result_25;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_25 = (&result_25.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_870 = (*X60Qlhs_25);
    {
      if  (destX60Qh_870) {
        NB8 X60QxX60Qh_871 = arcDec_0_sysvq0asl((&(*destX60Qh_870).r_00));
        if  (X60QxX60Qh_871) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_870).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_870);}
        ;}
      ;
      returnLabelX60Qh_872: ;}}
  (*X60Qlhs_25) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_873 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_873) = NIM_NIL;
      returnLabelX60Qh_874: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_877 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_877) {
            NB8 X60QxX60Qh_878 = arcDec_0_sysvq0asl((&(*destX60Qh_877).r_00));
            if  (X60QxX60Qh_878) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_877).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_877);}
            ;}
          ;
          returnLabelX60Qh_879: ;}}
      returnLabelX60Qh_876: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_882 = X60Qx_25.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_77;
  return result_25;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm floorDivide_2_witlvx8bf(NF64 x1_26, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_26){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_26;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_887 = (&(*(&result_26)).fld_1);
        {
          (*destX60Qh_887) = NIM_NIL;
          returnLabelX60Qh_888: ;}}
      returnLabelX60Qh_886: ;}}
  result_26.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_26 = beside_1_bes7hmm4v1(x2_26, x1_26);
  if  (X60Qx_26.fld_0) {
    result_26.fld_0 = X60Qx_26.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_891 = X60Qx_26.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_78;
    return result_26;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = floorDivide_0_funtz6gny(X60Qx_26.fld_1, x2_26);
  if  (X60QcanRaise_0.fld_0) {
    result_26.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_901 = X60Qx_26.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_79;
    return result_26;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_26 = (&result_26.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_904 = (*X60Qlhs_26);
    {
      if  (destX60Qh_904) {
        NB8 X60QxX60Qh_905 = arcDec_0_sysvq0asl((&(*destX60Qh_904).r_00));
        if  (X60QxX60Qh_905) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_904).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_904);}
        ;}
      ;
      returnLabelX60Qh_906: ;}}
  (*X60Qlhs_26) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_907 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_907) = NIM_NIL;
      returnLabelX60Qh_908: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_911 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_911) {
            NB8 X60QxX60Qh_912 = arcDec_0_sysvq0asl((&(*destX60Qh_911).r_00));
            if  (X60QxX60Qh_912) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_911).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_911);}
            ;}
          ;
          returnLabelX60Qh_913: ;}}
      returnLabelX60Qh_910: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_916 = X60Qx_26.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_80;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm floorDivide_3_witlvx8bf(NI64 x1_27, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_27){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_27;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_921 = (&(*(&result_27)).fld_1);
        {
          (*destX60Qh_921) = NIM_NIL;
          returnLabelX60Qh_922: ;}}
      returnLabelX60Qh_920: ;}}
  result_27.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_27 = beside_2_bes7hmm4v1(x2_27, x1_27, NIM_FALSE);
  if  (X60Qx_27.fld_0) {
    result_27.fld_0 = X60Qx_27.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_925 = X60Qx_27.fld_1;
          {
            if  (destX60Qh_925) {
              NB8 X60QxX60Qh_926 = arcDec_0_sysvq0asl((&(*destX60Qh_925).r_00));
              if  (X60QxX60Qh_926) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_925).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_925);}
              ;}
            ;
            returnLabelX60Qh_927: ;}}
        returnLabelX60Qh_924: ;}}
    exc_0_sysvq0asl = X60QexitExc_81;
    return result_27;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = floorDivide_0_funtz6gny(X60Qx_27.fld_1, x2_27);
  if  (X60QcanRaise_0.fld_0) {
    result_27.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_930 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_930) {
              NB8 X60QxX60Qh_931 = arcDec_0_sysvq0asl((&(*destX60Qh_930).r_00));
              if  (X60QxX60Qh_931) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_930).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_930);}
              ;}
            ;
            returnLabelX60Qh_932: ;}}
        returnLabelX60Qh_929: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_935 = X60Qx_27.fld_1;
          {
            if  (destX60Qh_935) {
              NB8 X60QxX60Qh_936 = arcDec_0_sysvq0asl((&(*destX60Qh_935).r_00));
              if  (X60QxX60Qh_936) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_935).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_935);}
              ;}
            ;
            returnLabelX60Qh_937: ;}}
        returnLabelX60Qh_934: ;}}
    exc_0_sysvq0asl = X60QexitExc_82;
    return result_27;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_27 = (&result_27.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_938 = (*X60Qlhs_27);
    {
      if  (destX60Qh_938) {
        NB8 X60QxX60Qh_939 = arcDec_0_sysvq0asl((&(*destX60Qh_938).r_00));
        if  (X60QxX60Qh_939) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_938).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_938);}
        ;}
      ;
      returnLabelX60Qh_940: ;}}
  (*X60Qlhs_27) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_941 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_941) = NIM_NIL;
      returnLabelX60Qh_942: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_945 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_945) {
            NB8 X60QxX60Qh_946 = arcDec_0_sysvq0asl((&(*destX60Qh_945).r_00));
            if  (X60QxX60Qh_946) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_945).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_945);}
            ;}
          ;
          returnLabelX60Qh_947: ;}}
      returnLabelX60Qh_944: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_950 = X60Qx_27.fld_1;
        {
          if  (destX60Qh_950) {
            NB8 X60QxX60Qh_951 = arcDec_0_sysvq0asl((&(*destX60Qh_950).r_00));
            if  (X60QxX60Qh_951) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_950).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_950);}
            ;}
          ;
          returnLabelX60Qh_952: ;}}
      returnLabelX60Qh_949: ;}}
  exc_0_sysvq0asl = X60QexitExc_83;
  return result_27;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm remainder_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_28, NF64 x2_28){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_28;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_955 = (&(*(&result_28)).fld_1);
        {
          (*destX60Qh_955) = NIM_NIL;
          returnLabelX60Qh_956: ;}}
      returnLabelX60Qh_954: ;}}
  result_28.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = beside_1_bes7hmm4v1(x1_28, x2_28);
  if  (X60Qx_28.fld_0) {
    result_28.fld_0 = X60Qx_28.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_959 = X60Qx_28.fld_1;
          {
            if  (destX60Qh_959) {
              NB8 X60QxX60Qh_960 = arcDec_0_sysvq0asl((&(*destX60Qh_959).r_00));
              if  (X60QxX60Qh_960) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_959).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_959);}
              ;}
            ;
            returnLabelX60Qh_961: ;}}
        returnLabelX60Qh_958: ;}}
    exc_0_sysvq0asl = X60QexitExc_84;
    return result_28;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = remainder_0_funtz6gny(x1_28, X60Qx_28.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_28.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_969 = X60Qx_28.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_85;
    return result_28;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&result_28.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_972 = (*X60Qlhs_28);
    {
      if  (destX60Qh_972) {
        NB8 X60QxX60Qh_973 = arcDec_0_sysvq0asl((&(*destX60Qh_972).r_00));
        if  (X60QxX60Qh_973) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_972).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_972);}
        ;}
      ;
      returnLabelX60Qh_974: ;}}
  (*X60Qlhs_28) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_975 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_975) = NIM_NIL;
      returnLabelX60Qh_976: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_979 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_979) {
            NB8 X60QxX60Qh_980 = arcDec_0_sysvq0asl((&(*destX60Qh_979).r_00));
            if  (X60QxX60Qh_980) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_979).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_979);}
            ;}
          ;
          returnLabelX60Qh_981: ;}}
      returnLabelX60Qh_978: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_984 = X60Qx_28.fld_1;
        {
          if  (destX60Qh_984) {
            NB8 X60QxX60Qh_985 = arcDec_0_sysvq0asl((&(*destX60Qh_984).r_00));
            if  (X60QxX60Qh_985) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_984).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_984);}
            ;}
          ;
          returnLabelX60Qh_986: ;}}
      returnLabelX60Qh_983: ;}}
  exc_0_sysvq0asl = X60QexitExc_86;
  return result_28;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm remainder_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_29, NI64 x2_29){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_29;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_989 = (&(*(&result_29)).fld_1);
        {
          (*destX60Qh_989) = NIM_NIL;
          returnLabelX60Qh_990: ;}}
      returnLabelX60Qh_988: ;}}
  result_29.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_29 = beside_2_bes7hmm4v1(x1_29, x2_29, NIM_FALSE);
  if  (X60Qx_29.fld_0) {
    result_29.fld_0 = X60Qx_29.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_993 = X60Qx_29.fld_1;
          {
            if  (destX60Qh_993) {
              NB8 X60QxX60Qh_994 = arcDec_0_sysvq0asl((&(*destX60Qh_993).r_00));
              if  (X60QxX60Qh_994) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_993).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_993);}
              ;}
            ;
            returnLabelX60Qh_995: ;}}
        returnLabelX60Qh_992: ;}}
    exc_0_sysvq0asl = X60QexitExc_87;
    return result_29;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = remainder_0_funtz6gny(x1_29, X60Qx_29.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_29.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_998 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_998) {
              NB8 X60QxX60Qh_999 = arcDec_0_sysvq0asl((&(*destX60Qh_998).r_00));
              if  (X60QxX60Qh_999) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_998).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_998);}
              ;}
            ;
            returnLabelX60Qh_1000: ;}}
        returnLabelX60Qh_997: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1003 = X60Qx_29.fld_1;
          {
            if  (destX60Qh_1003) {
              NB8 X60QxX60Qh_1004 = arcDec_0_sysvq0asl((&(*destX60Qh_1003).r_00));
              if  (X60QxX60Qh_1004) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1003).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1003);}
              ;}
            ;
            returnLabelX60Qh_1005: ;}}
        returnLabelX60Qh_1002: ;}}
    exc_0_sysvq0asl = X60QexitExc_88;
    return result_29;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_29 = (&result_29.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1006 = (*X60Qlhs_29);
    {
      if  (destX60Qh_1006) {
        NB8 X60QxX60Qh_1007 = arcDec_0_sysvq0asl((&(*destX60Qh_1006).r_00));
        if  (X60QxX60Qh_1007) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1006).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1006);}
        ;}
      ;
      returnLabelX60Qh_1008: ;}}
  (*X60Qlhs_29) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1009 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1009) = NIM_NIL;
      returnLabelX60Qh_1010: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1013 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1013) {
            NB8 X60QxX60Qh_1014 = arcDec_0_sysvq0asl((&(*destX60Qh_1013).r_00));
            if  (X60QxX60Qh_1014) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1013).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1013);}
            ;}
          ;
          returnLabelX60Qh_1015: ;}}
      returnLabelX60Qh_1012: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1018 = X60Qx_29.fld_1;
        {
          if  (destX60Qh_1018) {
            NB8 X60QxX60Qh_1019 = arcDec_0_sysvq0asl((&(*destX60Qh_1018).r_00));
            if  (X60QxX60Qh_1019) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1018).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1018);}
            ;}
          ;
          returnLabelX60Qh_1020: ;}}
      returnLabelX60Qh_1017: ;}}
  exc_0_sysvq0asl = X60QexitExc_89;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm remainder_2_witlvx8bf(NF64 x1_30, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_30){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_30;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1023 = (&(*(&result_30)).fld_1);
        {
          (*destX60Qh_1023) = NIM_NIL;
          returnLabelX60Qh_1024: ;}}
      returnLabelX60Qh_1022: ;}}
  result_30.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = beside_1_bes7hmm4v1(x2_30, x1_30);
  if  (X60Qx_30.fld_0) {
    result_30.fld_0 = X60Qx_30.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1027 = X60Qx_30.fld_1;
          {
            if  (destX60Qh_1027) {
              NB8 X60QxX60Qh_1028 = arcDec_0_sysvq0asl((&(*destX60Qh_1027).r_00));
              if  (X60QxX60Qh_1028) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1027).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1027);}
              ;}
            ;
            returnLabelX60Qh_1029: ;}}
        returnLabelX60Qh_1026: ;}}
    exc_0_sysvq0asl = X60QexitExc_90;
    return result_30;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = remainder_0_funtz6gny(X60Qx_30.fld_1, x2_30);
  if  (X60QcanRaise_0.fld_0) {
    result_30.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1032 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1032) {
              NB8 X60QxX60Qh_1033 = arcDec_0_sysvq0asl((&(*destX60Qh_1032).r_00));
              if  (X60QxX60Qh_1033) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1032).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1032);}
              ;}
            ;
            returnLabelX60Qh_1034: ;}}
        returnLabelX60Qh_1031: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1037 = X60Qx_30.fld_1;
          {
            if  (destX60Qh_1037) {
              NB8 X60QxX60Qh_1038 = arcDec_0_sysvq0asl((&(*destX60Qh_1037).r_00));
              if  (X60QxX60Qh_1038) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1037).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1037);}
              ;}
            ;
            returnLabelX60Qh_1039: ;}}
        returnLabelX60Qh_1036: ;}}
    exc_0_sysvq0asl = X60QexitExc_91;
    return result_30;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_30.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1040 = (*X60Qlhs_30);
    {
      if  (destX60Qh_1040) {
        NB8 X60QxX60Qh_1041 = arcDec_0_sysvq0asl((&(*destX60Qh_1040).r_00));
        if  (X60QxX60Qh_1041) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1040).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1040);}
        ;}
      ;
      returnLabelX60Qh_1042: ;}}
  (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1043 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1043) = NIM_NIL;
      returnLabelX60Qh_1044: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1052 = X60Qx_30.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_92;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm remainder_3_witlvx8bf(NI64 x1_31, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_31){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_31;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1057 = (&(*(&result_31)).fld_1);
        {
          (*destX60Qh_1057) = NIM_NIL;
          returnLabelX60Qh_1058: ;}}
      returnLabelX60Qh_1056: ;}}
  result_31.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = beside_2_bes7hmm4v1(x2_31, x1_31, NIM_FALSE);
  if  (X60Qx_31.fld_0) {
    result_31.fld_0 = X60Qx_31.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1061 = X60Qx_31.fld_1;
          {
            if  (destX60Qh_1061) {
              NB8 X60QxX60Qh_1062 = arcDec_0_sysvq0asl((&(*destX60Qh_1061).r_00));
              if  (X60QxX60Qh_1062) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1061).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1061);}
              ;}
            ;
            returnLabelX60Qh_1063: ;}}
        returnLabelX60Qh_1060: ;}}
    exc_0_sysvq0asl = X60QexitExc_93;
    return result_31;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = remainder_0_funtz6gny(X60Qx_31.fld_1, x2_31);
  if  (X60QcanRaise_0.fld_0) {
    result_31.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1066 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1066) {
              NB8 X60QxX60Qh_1067 = arcDec_0_sysvq0asl((&(*destX60Qh_1066).r_00));
              if  (X60QxX60Qh_1067) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1066).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1066);}
              ;}
            ;
            returnLabelX60Qh_1068: ;}}
        returnLabelX60Qh_1065: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1071 = X60Qx_31.fld_1;
          {
            if  (destX60Qh_1071) {
              NB8 X60QxX60Qh_1072 = arcDec_0_sysvq0asl((&(*destX60Qh_1071).r_00));
              if  (X60QxX60Qh_1072) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1071).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1071);}
              ;}
            ;
            returnLabelX60Qh_1073: ;}}
        returnLabelX60Qh_1070: ;}}
    exc_0_sysvq0asl = X60QexitExc_94;
    return result_31;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_31 = (&result_31.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1074 = (*X60Qlhs_31);
    {
      if  (destX60Qh_1074) {
        NB8 X60QxX60Qh_1075 = arcDec_0_sysvq0asl((&(*destX60Qh_1074).r_00));
        if  (X60QxX60Qh_1075) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1074).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1074);}
        ;}
      ;
      returnLabelX60Qh_1076: ;}}
  (*X60Qlhs_31) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1077 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1077) = NIM_NIL;
      returnLabelX60Qh_1078: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1086 = X60Qx_31.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_95;
  return result_31;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_32, NF64 x2_32){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_32;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&result_32));
  result_32.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_32 = dtype_0_bachjlq201(x1_32);
  NB8 X60Qx_33 = isComplex_0_dtyez3dct1(X60Qx_32);
  if  (X60Qx_33) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_34 = beside_1_bes7hmm4v1(x1_32, x2_32);
      if  (X60Qx_34.fld_0) {
        result_32.fld_0 = X60Qx_34.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_34);
        exc_0_sysvq0asl = X60QexitExc_96;
        return result_32;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(x1_32, X60Qx_34.fld_1);
      if  (X60QcanRaise_0.fld_0) {
        result_32.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_34);
        exc_0_sysvq0asl = X60QexitExc_97;
        return result_32;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_32.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((*X60Qlhs_32));
      (*X60Qlhs_32) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_34);}}
  else {
    {
      NB8 X60Qx_35 = holdsFloats_0_bes7hmm4v1(x1_32);
      if  (X60Qx_35) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = powerOf_0_bes7hmm4v1(x1_32, x2_32);
          if  (X60QcanRaise_1.fld_0) {
            result_32.fld_0 = X60QcanRaise_1.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_1);
            exc_0_sysvq0asl = X60QexitExc_98;
            return result_32;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_33 = (&result_32.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((*X60Qlhs_33));
          (*X60Qlhs_33) = X60QcanRaise_1.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&X60QcanRaise_1.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_1);}}
      else {
        {
          Backend_0_dis5o5k5u1 X60Qx_36 = backend_1_bachjlq201(x1_32);
          DType_0_dtyez3dct1 X60Qx_37 = fitted_0_defnmf4di(IL64(10), X60Qx_36);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_38 = astype_0_bachjlq201(x1_32, X60Qx_37, NIM_TRUE);
          if  (X60Qx_38.fld_0) {
            result_32.fld_0 = X60Qx_38.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_38);
            exc_0_sysvq0asl = X60QexitExc_99;
            return result_32;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = powerOf_0_bes7hmm4v1(X60Qx_38.fld_1, x2_32);
          if  (X60QcanRaise_2.fld_0) {
            result_32.fld_0 = X60QcanRaise_2.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_2);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_38);
            exc_0_sysvq0asl = X60QexitExc_100;
            return result_32;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_32.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((*X60Qlhs_34));
          (*X60Qlhs_34) = X60QcanRaise_2.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&X60QcanRaise_2.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_2);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_38);}}
      ;}}
  ;
  return result_32;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_33, NI64 x2_33){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_33;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1091 = (&(*(&result_33)).fld_1);
        {
          (*destX60Qh_1091) = NIM_NIL;
          returnLabelX60Qh_1092: ;}}
      returnLabelX60Qh_1090: ;}}
  result_33.fld_0 = IL64(0);
  NB8 X60Qx_39 = holdsFloats_0_bes7hmm4v1(x1_33);
  if  (X60Qx_39) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_witlvx8bf(x1_33, ((NF64)x2_33));
      if  (X60QcanRaise_0.fld_0) {
        result_33.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1095 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_1095) {
                  NB8 X60QxX60Qh_1096 = arcDec_0_sysvq0asl((&(*destX60Qh_1095).r_00));
                  if  (X60QxX60Qh_1096) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1095).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_1095);}
                  ;}
                ;
                returnLabelX60Qh_1097: ;}}
            returnLabelX60Qh_1094: ;}}
        exc_0_sysvq0asl = X60QexitExc_101;
        return result_33;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_35 = (&result_33.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1098 = (*X60Qlhs_35);
        {
          if  (destX60Qh_1098) {
            NB8 X60QxX60Qh_1099 = arcDec_0_sysvq0asl((&(*destX60Qh_1098).r_00));
            if  (X60QxX60Qh_1099) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1098).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1098);}
            ;}
          ;
          returnLabelX60Qh_1100: ;}}
      (*X60Qlhs_35) = X60QcanRaise_0.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1101 = (&X60QcanRaise_0.fld_1);
        {
          (*destX60Qh_1101) = NIM_NIL;
          returnLabelX60Qh_1102: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1105 = X60QcanRaise_0.fld_1;
            {
              if  (destX60Qh_1105) {
                NB8 X60QxX60Qh_1106 = arcDec_0_sysvq0asl((&(*destX60Qh_1105).r_00));
                if  (X60QxX60Qh_1106) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1105).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_1105);}
                ;}
              ;
              returnLabelX60Qh_1107: ;}}
          returnLabelX60Qh_1104: ;}}}}
  else {
    {
      if  (x2_33 < IL64(0)) {
        {
          ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(negativePower_0_opsouyxpu);
          if  (X60QcanRaise_1) {
            result_33.fld_0 = X60QcanRaise_1;
            return result_33;}
          ;}}
      else {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_40 = beside_2_bes7hmm4v1(x1_33, x2_33, NIM_FALSE);
          if  (X60Qx_40.fld_0) {
            result_33.fld_0 = X60Qx_40.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1110 = X60Qx_40.fld_1;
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
            exc_0_sysvq0asl = X60QexitExc_102;
            return result_33;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = pow_0_funtz6gny(x1_33, X60Qx_40.fld_1);
          if  (X60QcanRaise_2.fld_0) {
            result_33.fld_0 = X60QcanRaise_2.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1115 = X60QcanRaise_2.fld_1;
                  {
                    if  (destX60Qh_1115) {
                      NB8 X60QxX60Qh_1116 = arcDec_0_sysvq0asl((&(*destX60Qh_1115).r_00));
                      if  (X60QxX60Qh_1116) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1115).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_1115);}
                      ;}
                    ;
                    returnLabelX60Qh_1117: ;}}
                returnLabelX60Qh_1114: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1120 = X60Qx_40.fld_1;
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
            exc_0_sysvq0asl = X60QexitExc_103;
            return result_33;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_33.fld_1);
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1123 = (*X60Qlhs_36);
            {
              if  (destX60Qh_1123) {
                NB8 X60QxX60Qh_1124 = arcDec_0_sysvq0asl((&(*destX60Qh_1123).r_00));
                if  (X60QxX60Qh_1124) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1123).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_1123);}
                ;}
              ;
              returnLabelX60Qh_1125: ;}}
          (*X60Qlhs_36) = X60QcanRaise_2.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1126 = (&X60QcanRaise_2.fld_1);
            {
              (*destX60Qh_1126) = NIM_NIL;
              returnLabelX60Qh_1127: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1130 = X60QcanRaise_2.fld_1;
                {
                  if  (destX60Qh_1130) {
                    NB8 X60QxX60Qh_1131 = arcDec_0_sysvq0asl((&(*destX60Qh_1130).r_00));
                    if  (X60QxX60Qh_1131) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1130).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1130);}
                    ;}
                  ;
                  returnLabelX60Qh_1132: ;}}
              returnLabelX60Qh_1129: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1135 = X60Qx_40.fld_1;
                {
                  if  (destX60Qh_1135) {
                    NB8 X60QxX60Qh_1136 = arcDec_0_sysvq0asl((&(*destX60Qh_1135).r_00));
                    if  (X60QxX60Qh_1136) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1135).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_1135);}
                    ;}
                  ;
                  returnLabelX60Qh_1137: ;}}
              returnLabelX60Qh_1134: ;}}}}
      ;}}
  ;
  return result_33;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_34, Complex_0_Ilfacl51_ask5c81m5 x2_34){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_34;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1140 = (&(*(&result_34)).fld_1);
        {
          (*destX60Qh_1140) = NIM_NIL;
          returnLabelX60Qh_1141: ;}}
      returnLabelX60Qh_1139: ;}}
  result_34.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_41 = beside_4_bes7hmm4v1(x1_34, x2_34);
  if  (X60Qx_41.fld_0) {
    result_34.fld_0 = X60Qx_41.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1144 = X60Qx_41.fld_1;
          {
            if  (destX60Qh_1144) {
              NB8 X60QxX60Qh_1145 = arcDec_0_sysvq0asl((&(*destX60Qh_1144).r_00));
              if  (X60QxX60Qh_1145) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1144).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1144);}
              ;}
            ;
            returnLabelX60Qh_1146: ;}}
        returnLabelX60Qh_1143: ;}}
    exc_0_sysvq0asl = X60QexitExc_104;
    return result_34;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(x1_34, X60Qx_41.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_34.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1154 = X60Qx_41.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_105;
    return result_34;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_37 = (&result_34.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1157 = (*X60Qlhs_37);
    {
      if  (destX60Qh_1157) {
        NB8 X60QxX60Qh_1158 = arcDec_0_sysvq0asl((&(*destX60Qh_1157).r_00));
        if  (X60QxX60Qh_1158) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1157).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1157);}
        ;}
      ;
      returnLabelX60Qh_1159: ;}}
  (*X60Qlhs_37) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1160 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1160) = NIM_NIL;
      returnLabelX60Qh_1161: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1164 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1164) {
            NB8 X60QxX60Qh_1165 = arcDec_0_sysvq0asl((&(*destX60Qh_1164).r_00));
            if  (X60QxX60Qh_1165) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1164).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1164);}
            ;}
          ;
          returnLabelX60Qh_1166: ;}}
      returnLabelX60Qh_1163: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1169 = X60Qx_41.fld_1;
        {
          if  (destX60Qh_1169) {
            NB8 X60QxX60Qh_1170 = arcDec_0_sysvq0asl((&(*destX60Qh_1169).r_00));
            if  (X60QxX60Qh_1170) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1169).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1169);}
            ;}
          ;
          returnLabelX60Qh_1171: ;}}
      returnLabelX60Qh_1168: ;}}
  exc_0_sysvq0asl = X60QexitExc_106;
  return result_34;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_3_witlvx8bf(NF64 x1_35, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_35){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_35;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1174 = (&(*(&result_35)).fld_1);
        {
          (*destX60Qh_1174) = NIM_NIL;
          returnLabelX60Qh_1175: ;}}
      returnLabelX60Qh_1173: ;}}
  result_35.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_42 = beside_1_bes7hmm4v1(x2_35, x1_35);
  if  (X60Qx_42.fld_0) {
    result_35.fld_0 = X60Qx_42.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1178 = X60Qx_42.fld_1;
          {
            if  (destX60Qh_1178) {
              NB8 X60QxX60Qh_1179 = arcDec_0_sysvq0asl((&(*destX60Qh_1178).r_00));
              if  (X60QxX60Qh_1179) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1178).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1178);}
              ;}
            ;
            returnLabelX60Qh_1180: ;}}
        returnLabelX60Qh_1177: ;}}
    exc_0_sysvq0asl = X60QexitExc_107;
    return result_35;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(X60Qx_42.fld_1, x2_35);
  if  (X60QcanRaise_0.fld_0) {
    result_35.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1188 = X60Qx_42.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_108;
    return result_35;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_38 = (&result_35.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1191 = (*X60Qlhs_38);
    {
      if  (destX60Qh_1191) {
        NB8 X60QxX60Qh_1192 = arcDec_0_sysvq0asl((&(*destX60Qh_1191).r_00));
        if  (X60QxX60Qh_1192) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1191).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1191);}
        ;}
      ;
      returnLabelX60Qh_1193: ;}}
  (*X60Qlhs_38) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1194 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1194) = NIM_NIL;
      returnLabelX60Qh_1195: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1198 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1198) {
            NB8 X60QxX60Qh_1199 = arcDec_0_sysvq0asl((&(*destX60Qh_1198).r_00));
            if  (X60QxX60Qh_1199) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1198).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1198);}
            ;}
          ;
          returnLabelX60Qh_1200: ;}}
      returnLabelX60Qh_1197: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1203 = X60Qx_42.fld_1;
        {
          if  (destX60Qh_1203) {
            NB8 X60QxX60Qh_1204 = arcDec_0_sysvq0asl((&(*destX60Qh_1203).r_00));
            if  (X60QxX60Qh_1204) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1203).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1203);}
            ;}
          ;
          returnLabelX60Qh_1205: ;}}
      returnLabelX60Qh_1202: ;}}
  exc_0_sysvq0asl = X60QexitExc_109;
  return result_35;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_4_witlvx8bf(NI64 x1_36, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_36){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_36;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1208 = (&(*(&result_36)).fld_1);
        {
          (*destX60Qh_1208) = NIM_NIL;
          returnLabelX60Qh_1209: ;}}
      returnLabelX60Qh_1207: ;}}
  result_36.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_43 = beside_2_bes7hmm4v1(x2_36, x1_36, NIM_FALSE);
  if  (X60Qx_43.fld_0) {
    result_36.fld_0 = X60Qx_43.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1212 = X60Qx_43.fld_1;
          {
            if  (destX60Qh_1212) {
              NB8 X60QxX60Qh_1213 = arcDec_0_sysvq0asl((&(*destX60Qh_1212).r_00));
              if  (X60QxX60Qh_1213) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1212).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1212);}
              ;}
            ;
            returnLabelX60Qh_1214: ;}}
        returnLabelX60Qh_1211: ;}}
    exc_0_sysvq0asl = X60QexitExc_110;
    return result_36;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(X60Qx_43.fld_1, x2_36);
  if  (X60QcanRaise_0.fld_0) {
    result_36.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1222 = X60Qx_43.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_111;
    return result_36;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_39 = (&result_36.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1225 = (*X60Qlhs_39);
    {
      if  (destX60Qh_1225) {
        NB8 X60QxX60Qh_1226 = arcDec_0_sysvq0asl((&(*destX60Qh_1225).r_00));
        if  (X60QxX60Qh_1226) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1225).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1225);}
        ;}
      ;
      returnLabelX60Qh_1227: ;}}
  (*X60Qlhs_39) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1228 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1228) = NIM_NIL;
      returnLabelX60Qh_1229: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1232 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1232) {
            NB8 X60QxX60Qh_1233 = arcDec_0_sysvq0asl((&(*destX60Qh_1232).r_00));
            if  (X60QxX60Qh_1233) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1232).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1232);}
            ;}
          ;
          returnLabelX60Qh_1234: ;}}
      returnLabelX60Qh_1231: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1237 = X60Qx_43.fld_1;
        {
          if  (destX60Qh_1237) {
            NB8 X60QxX60Qh_1238 = arcDec_0_sysvq0asl((&(*destX60Qh_1237).r_00));
            if  (X60QxX60Qh_1238) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1237).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1237);}
            ;}
          ;
          returnLabelX60Qh_1239: ;}}
      returnLabelX60Qh_1236: ;}}
  exc_0_sysvq0asl = X60QexitExc_112;
  return result_36;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pow_5_witlvx8bf(Complex_0_Ilfacl51_ask5c81m5 x1_37, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_37){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_37;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1242 = (&(*(&result_37)).fld_1);
        {
          (*destX60Qh_1242) = NIM_NIL;
          returnLabelX60Qh_1243: ;}}
      returnLabelX60Qh_1241: ;}}
  result_37.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_44 = beside_4_bes7hmm4v1(x2_37, x1_37);
  if  (X60Qx_44.fld_0) {
    result_37.fld_0 = X60Qx_44.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1246 = X60Qx_44.fld_1;
          {
            if  (destX60Qh_1246) {
              NB8 X60QxX60Qh_1247 = arcDec_0_sysvq0asl((&(*destX60Qh_1246).r_00));
              if  (X60QxX60Qh_1247) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1246).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1246);}
              ;}
            ;
            returnLabelX60Qh_1248: ;}}
        returnLabelX60Qh_1245: ;}}
    exc_0_sysvq0asl = X60QexitExc_113;
    return result_37;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = pow_0_funtz6gny(X60Qx_44.fld_1, x2_37);
  if  (X60QcanRaise_0.fld_0) {
    result_37.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1256 = X60Qx_44.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_114;
    return result_37;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_40 = (&result_37.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1259 = (*X60Qlhs_40);
    {
      if  (destX60Qh_1259) {
        NB8 X60QxX60Qh_1260 = arcDec_0_sysvq0asl((&(*destX60Qh_1259).r_00));
        if  (X60QxX60Qh_1260) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1259).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1259);}
        ;}
      ;
      returnLabelX60Qh_1261: ;}}
  (*X60Qlhs_40) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1262 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1262) = NIM_NIL;
      returnLabelX60Qh_1263: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1266 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1266) {
            NB8 X60QxX60Qh_1267 = arcDec_0_sysvq0asl((&(*destX60Qh_1266).r_00));
            if  (X60QxX60Qh_1267) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1266).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1266);}
            ;}
          ;
          returnLabelX60Qh_1268: ;}}
      returnLabelX60Qh_1265: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1271 = X60Qx_44.fld_1;
        {
          if  (destX60Qh_1271) {
            NB8 X60QxX60Qh_1272 = arcDec_0_sysvq0asl((&(*destX60Qh_1271).r_00));
            if  (X60QxX60Qh_1272) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1271).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1271);}
            ;}
          ;
          returnLabelX60Qh_1273: ;}}
      returnLabelX60Qh_1270: ;}}
  exc_0_sysvq0asl = X60QexitExc_115;
  return result_37;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_38, NF64 x2_38){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_38;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1276 = (&(*(&result_38)).fld_1);
        {
          (*destX60Qh_1276) = NIM_NIL;
          returnLabelX60Qh_1277: ;}}
      returnLabelX60Qh_1275: ;}}
  result_38.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_45 = beside_1_bes7hmm4v1(x1_38, x2_38);
  if  (X60Qx_45.fld_0) {
    result_38.fld_0 = X60Qx_45.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1280 = X60Qx_45.fld_1;
          {
            if  (destX60Qh_1280) {
              NB8 X60QxX60Qh_1281 = arcDec_0_sysvq0asl((&(*destX60Qh_1280).r_00));
              if  (X60QxX60Qh_1281) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1280).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1280);}
              ;}
            ;
            returnLabelX60Qh_1282: ;}}
        returnLabelX60Qh_1279: ;}}
    exc_0_sysvq0asl = X60QexitExc_116;
    return result_38;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(x1_38, X60Qx_45.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_38.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1285 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1285) {
              NB8 X60QxX60Qh_1286 = arcDec_0_sysvq0asl((&(*destX60Qh_1285).r_00));
              if  (X60QxX60Qh_1286) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1285).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1285);}
              ;}
            ;
            returnLabelX60Qh_1287: ;}}
        returnLabelX60Qh_1284: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1290 = X60Qx_45.fld_1;
          {
            if  (destX60Qh_1290) {
              NB8 X60QxX60Qh_1291 = arcDec_0_sysvq0asl((&(*destX60Qh_1290).r_00));
              if  (X60QxX60Qh_1291) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1290).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1290);}
              ;}
            ;
            returnLabelX60Qh_1292: ;}}
        returnLabelX60Qh_1289: ;}}
    exc_0_sysvq0asl = X60QexitExc_117;
    return result_38;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_41 = (&result_38.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1293 = (*X60Qlhs_41);
    {
      if  (destX60Qh_1293) {
        NB8 X60QxX60Qh_1294 = arcDec_0_sysvq0asl((&(*destX60Qh_1293).r_00));
        if  (X60QxX60Qh_1294) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1293).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1293);}
        ;}
      ;
      returnLabelX60Qh_1295: ;}}
  (*X60Qlhs_41) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1296 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1296) = NIM_NIL;
      returnLabelX60Qh_1297: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1300 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1300) {
            NB8 X60QxX60Qh_1301 = arcDec_0_sysvq0asl((&(*destX60Qh_1300).r_00));
            if  (X60QxX60Qh_1301) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1300).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1300);}
            ;}
          ;
          returnLabelX60Qh_1302: ;}}
      returnLabelX60Qh_1299: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1305 = X60Qx_45.fld_1;
        {
          if  (destX60Qh_1305) {
            NB8 X60QxX60Qh_1306 = arcDec_0_sysvq0asl((&(*destX60Qh_1305).r_00));
            if  (X60QxX60Qh_1306) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1305).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1305);}
            ;}
          ;
          returnLabelX60Qh_1307: ;}}
      returnLabelX60Qh_1304: ;}}
  exc_0_sysvq0asl = X60QexitExc_118;
  return result_38;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_39, NI64 x2_39){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_39;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1310 = (&(*(&result_39)).fld_1);
        {
          (*destX60Qh_1310) = NIM_NIL;
          returnLabelX60Qh_1311: ;}}
      returnLabelX60Qh_1309: ;}}
  result_39.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_46 = beside_2_bes7hmm4v1(x1_39, x2_39, NIM_TRUE);
  if  (X60Qx_46.fld_0) {
    result_39.fld_0 = X60Qx_46.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1314 = X60Qx_46.fld_1;
          {
            if  (destX60Qh_1314) {
              NB8 X60QxX60Qh_1315 = arcDec_0_sysvq0asl((&(*destX60Qh_1314).r_00));
              if  (X60QxX60Qh_1315) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1314).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1314);}
              ;}
            ;
            returnLabelX60Qh_1316: ;}}
        returnLabelX60Qh_1313: ;}}
    exc_0_sysvq0asl = X60QexitExc_119;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(x1_39, X60Qx_46.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_39.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1319 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1319) {
              NB8 X60QxX60Qh_1320 = arcDec_0_sysvq0asl((&(*destX60Qh_1319).r_00));
              if  (X60QxX60Qh_1320) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1319).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1319);}
              ;}
            ;
            returnLabelX60Qh_1321: ;}}
        returnLabelX60Qh_1318: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1324 = X60Qx_46.fld_1;
          {
            if  (destX60Qh_1324) {
              NB8 X60QxX60Qh_1325 = arcDec_0_sysvq0asl((&(*destX60Qh_1324).r_00));
              if  (X60QxX60Qh_1325) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1324).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1324);}
              ;}
            ;
            returnLabelX60Qh_1326: ;}}
        returnLabelX60Qh_1323: ;}}
    exc_0_sysvq0asl = X60QexitExc_120;
    return result_39;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_42 = (&result_39.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1327 = (*X60Qlhs_42);
    {
      if  (destX60Qh_1327) {
        NB8 X60QxX60Qh_1328 = arcDec_0_sysvq0asl((&(*destX60Qh_1327).r_00));
        if  (X60QxX60Qh_1328) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1327).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1327);}
        ;}
      ;
      returnLabelX60Qh_1329: ;}}
  (*X60Qlhs_42) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1330 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1330) = NIM_NIL;
      returnLabelX60Qh_1331: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1334 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1334) {
            NB8 X60QxX60Qh_1335 = arcDec_0_sysvq0asl((&(*destX60Qh_1334).r_00));
            if  (X60QxX60Qh_1335) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1334).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1334);}
            ;}
          ;
          returnLabelX60Qh_1336: ;}}
      returnLabelX60Qh_1333: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1339 = X60Qx_46.fld_1;
        {
          if  (destX60Qh_1339) {
            NB8 X60QxX60Qh_1340 = arcDec_0_sysvq0asl((&(*destX60Qh_1339).r_00));
            if  (X60QxX60Qh_1340) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1339).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1339);}
            ;}
          ;
          returnLabelX60Qh_1341: ;}}
      returnLabelX60Qh_1338: ;}}
  exc_0_sysvq0asl = X60QexitExc_121;
  return result_39;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_40, Complex_0_Ilfacl51_ask5c81m5 x2_40){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_40;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1344 = (&(*(&result_40)).fld_1);
        {
          (*destX60Qh_1344) = NIM_NIL;
          returnLabelX60Qh_1345: ;}}
      returnLabelX60Qh_1343: ;}}
  result_40.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_47 = beside_4_bes7hmm4v1(x1_40, x2_40);
  if  (X60Qx_47.fld_0) {
    result_40.fld_0 = X60Qx_47.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1348 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_1348) {
              NB8 X60QxX60Qh_1349 = arcDec_0_sysvq0asl((&(*destX60Qh_1348).r_00));
              if  (X60QxX60Qh_1349) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1348).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1348);}
              ;}
            ;
            returnLabelX60Qh_1350: ;}}
        returnLabelX60Qh_1347: ;}}
    exc_0_sysvq0asl = X60QexitExc_122;
    return result_40;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(x1_40, X60Qx_47.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_40.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1353 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1353) {
              NB8 X60QxX60Qh_1354 = arcDec_0_sysvq0asl((&(*destX60Qh_1353).r_00));
              if  (X60QxX60Qh_1354) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1353).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1353);}
              ;}
            ;
            returnLabelX60Qh_1355: ;}}
        returnLabelX60Qh_1352: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1358 = X60Qx_47.fld_1;
          {
            if  (destX60Qh_1358) {
              NB8 X60QxX60Qh_1359 = arcDec_0_sysvq0asl((&(*destX60Qh_1358).r_00));
              if  (X60QxX60Qh_1359) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1358).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1358);}
              ;}
            ;
            returnLabelX60Qh_1360: ;}}
        returnLabelX60Qh_1357: ;}}
    exc_0_sysvq0asl = X60QexitExc_123;
    return result_40;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_43 = (&result_40.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1361 = (*X60Qlhs_43);
    {
      if  (destX60Qh_1361) {
        NB8 X60QxX60Qh_1362 = arcDec_0_sysvq0asl((&(*destX60Qh_1361).r_00));
        if  (X60QxX60Qh_1362) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1361).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1361);}
        ;}
      ;
      returnLabelX60Qh_1363: ;}}
  (*X60Qlhs_43) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1364 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1364) = NIM_NIL;
      returnLabelX60Qh_1365: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1368 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1368) {
            NB8 X60QxX60Qh_1369 = arcDec_0_sysvq0asl((&(*destX60Qh_1368).r_00));
            if  (X60QxX60Qh_1369) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1368).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1368);}
            ;}
          ;
          returnLabelX60Qh_1370: ;}}
      returnLabelX60Qh_1367: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1373 = X60Qx_47.fld_1;
        {
          if  (destX60Qh_1373) {
            NB8 X60QxX60Qh_1374 = arcDec_0_sysvq0asl((&(*destX60Qh_1373).r_00));
            if  (X60QxX60Qh_1374) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1373).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1373);}
            ;}
          ;
          returnLabelX60Qh_1375: ;}}
      returnLabelX60Qh_1372: ;}}
  exc_0_sysvq0asl = X60QexitExc_124;
  return result_40;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_3_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_41, NB8 x2_41){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_41;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1378 = (&(*(&result_41)).fld_1);
        {
          (*destX60Qh_1378) = NIM_NIL;
          returnLabelX60Qh_1379: ;}}
      returnLabelX60Qh_1377: ;}}
  result_41.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_48 = beside_3_bes7hmm4v1(x1_41, x2_41);
  if  (X60Qx_48.fld_0) {
    result_41.fld_0 = X60Qx_48.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1382 = X60Qx_48.fld_1;
          {
            if  (destX60Qh_1382) {
              NB8 X60QxX60Qh_1383 = arcDec_0_sysvq0asl((&(*destX60Qh_1382).r_00));
              if  (X60QxX60Qh_1383) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1382).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1382);}
              ;}
            ;
            returnLabelX60Qh_1384: ;}}
        returnLabelX60Qh_1381: ;}}
    exc_0_sysvq0asl = X60QexitExc_125;
    return result_41;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(x1_41, X60Qx_48.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_41.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1387 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1387) {
              NB8 X60QxX60Qh_1388 = arcDec_0_sysvq0asl((&(*destX60Qh_1387).r_00));
              if  (X60QxX60Qh_1388) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1387).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1387);}
              ;}
            ;
            returnLabelX60Qh_1389: ;}}
        returnLabelX60Qh_1386: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1392 = X60Qx_48.fld_1;
          {
            if  (destX60Qh_1392) {
              NB8 X60QxX60Qh_1393 = arcDec_0_sysvq0asl((&(*destX60Qh_1392).r_00));
              if  (X60QxX60Qh_1393) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1392).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1392);}
              ;}
            ;
            returnLabelX60Qh_1394: ;}}
        returnLabelX60Qh_1391: ;}}
    exc_0_sysvq0asl = X60QexitExc_126;
    return result_41;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_44 = (&result_41.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1395 = (*X60Qlhs_44);
    {
      if  (destX60Qh_1395) {
        NB8 X60QxX60Qh_1396 = arcDec_0_sysvq0asl((&(*destX60Qh_1395).r_00));
        if  (X60QxX60Qh_1396) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1395).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1395);}
        ;}
      ;
      returnLabelX60Qh_1397: ;}}
  (*X60Qlhs_44) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1398 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1398) = NIM_NIL;
      returnLabelX60Qh_1399: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1402 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1402) {
            NB8 X60QxX60Qh_1403 = arcDec_0_sysvq0asl((&(*destX60Qh_1402).r_00));
            if  (X60QxX60Qh_1403) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1402).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1402);}
            ;}
          ;
          returnLabelX60Qh_1404: ;}}
      returnLabelX60Qh_1401: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1407 = X60Qx_48.fld_1;
        {
          if  (destX60Qh_1407) {
            NB8 X60QxX60Qh_1408 = arcDec_0_sysvq0asl((&(*destX60Qh_1407).r_00));
            if  (X60QxX60Qh_1408) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1407).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1407);}
            ;}
          ;
          returnLabelX60Qh_1409: ;}}
      returnLabelX60Qh_1406: ;}}
  exc_0_sysvq0asl = X60QexitExc_127;
  return result_41;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_4_witlvx8bf(NF64 x1_42, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_42){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_42;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1412 = (&(*(&result_42)).fld_1);
        {
          (*destX60Qh_1412) = NIM_NIL;
          returnLabelX60Qh_1413: ;}}
      returnLabelX60Qh_1411: ;}}
  result_42.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_49 = beside_1_bes7hmm4v1(x2_42, x1_42);
  if  (X60Qx_49.fld_0) {
    result_42.fld_0 = X60Qx_49.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1416 = X60Qx_49.fld_1;
          {
            if  (destX60Qh_1416) {
              NB8 X60QxX60Qh_1417 = arcDec_0_sysvq0asl((&(*destX60Qh_1416).r_00));
              if  (X60QxX60Qh_1417) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1416).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1416);}
              ;}
            ;
            returnLabelX60Qh_1418: ;}}
        returnLabelX60Qh_1415: ;}}
    exc_0_sysvq0asl = X60QexitExc_128;
    return result_42;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(X60Qx_49.fld_1, x2_42);
  if  (X60QcanRaise_0.fld_0) {
    result_42.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1421 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1421) {
              NB8 X60QxX60Qh_1422 = arcDec_0_sysvq0asl((&(*destX60Qh_1421).r_00));
              if  (X60QxX60Qh_1422) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1421).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1421);}
              ;}
            ;
            returnLabelX60Qh_1423: ;}}
        returnLabelX60Qh_1420: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1426 = X60Qx_49.fld_1;
          {
            if  (destX60Qh_1426) {
              NB8 X60QxX60Qh_1427 = arcDec_0_sysvq0asl((&(*destX60Qh_1426).r_00));
              if  (X60QxX60Qh_1427) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1426).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1426);}
              ;}
            ;
            returnLabelX60Qh_1428: ;}}
        returnLabelX60Qh_1425: ;}}
    exc_0_sysvq0asl = X60QexitExc_129;
    return result_42;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_45 = (&result_42.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1429 = (*X60Qlhs_45);
    {
      if  (destX60Qh_1429) {
        NB8 X60QxX60Qh_1430 = arcDec_0_sysvq0asl((&(*destX60Qh_1429).r_00));
        if  (X60QxX60Qh_1430) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1429).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1429);}
        ;}
      ;
      returnLabelX60Qh_1431: ;}}
  (*X60Qlhs_45) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1432 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1432) = NIM_NIL;
      returnLabelX60Qh_1433: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1436 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1436) {
            NB8 X60QxX60Qh_1437 = arcDec_0_sysvq0asl((&(*destX60Qh_1436).r_00));
            if  (X60QxX60Qh_1437) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1436).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1436);}
            ;}
          ;
          returnLabelX60Qh_1438: ;}}
      returnLabelX60Qh_1435: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1441 = X60Qx_49.fld_1;
        {
          if  (destX60Qh_1441) {
            NB8 X60QxX60Qh_1442 = arcDec_0_sysvq0asl((&(*destX60Qh_1441).r_00));
            if  (X60QxX60Qh_1442) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1441).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1441);}
            ;}
          ;
          returnLabelX60Qh_1443: ;}}
      returnLabelX60Qh_1440: ;}}
  exc_0_sysvq0asl = X60QexitExc_130;
  return result_42;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_5_witlvx8bf(NI64 x1_43, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_43){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_43;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1446 = (&(*(&result_43)).fld_1);
        {
          (*destX60Qh_1446) = NIM_NIL;
          returnLabelX60Qh_1447: ;}}
      returnLabelX60Qh_1445: ;}}
  result_43.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_50 = beside_2_bes7hmm4v1(x2_43, x1_43, NIM_TRUE);
  if  (X60Qx_50.fld_0) {
    result_43.fld_0 = X60Qx_50.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1450 = X60Qx_50.fld_1;
          {
            if  (destX60Qh_1450) {
              NB8 X60QxX60Qh_1451 = arcDec_0_sysvq0asl((&(*destX60Qh_1450).r_00));
              if  (X60QxX60Qh_1451) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1450).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1450);}
              ;}
            ;
            returnLabelX60Qh_1452: ;}}
        returnLabelX60Qh_1449: ;}}
    exc_0_sysvq0asl = X60QexitExc_131;
    return result_43;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(X60Qx_50.fld_1, x2_43);
  if  (X60QcanRaise_0.fld_0) {
    result_43.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1455 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1455) {
              NB8 X60QxX60Qh_1456 = arcDec_0_sysvq0asl((&(*destX60Qh_1455).r_00));
              if  (X60QxX60Qh_1456) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1455).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1455);}
              ;}
            ;
            returnLabelX60Qh_1457: ;}}
        returnLabelX60Qh_1454: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1460 = X60Qx_50.fld_1;
          {
            if  (destX60Qh_1460) {
              NB8 X60QxX60Qh_1461 = arcDec_0_sysvq0asl((&(*destX60Qh_1460).r_00));
              if  (X60QxX60Qh_1461) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1460).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1460);}
              ;}
            ;
            returnLabelX60Qh_1462: ;}}
        returnLabelX60Qh_1459: ;}}
    exc_0_sysvq0asl = X60QexitExc_132;
    return result_43;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_46 = (&result_43.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1463 = (*X60Qlhs_46);
    {
      if  (destX60Qh_1463) {
        NB8 X60QxX60Qh_1464 = arcDec_0_sysvq0asl((&(*destX60Qh_1463).r_00));
        if  (X60QxX60Qh_1464) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1463).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1463);}
        ;}
      ;
      returnLabelX60Qh_1465: ;}}
  (*X60Qlhs_46) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1466 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1466) = NIM_NIL;
      returnLabelX60Qh_1467: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1470 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1470) {
            NB8 X60QxX60Qh_1471 = arcDec_0_sysvq0asl((&(*destX60Qh_1470).r_00));
            if  (X60QxX60Qh_1471) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1470).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1470);}
            ;}
          ;
          returnLabelX60Qh_1472: ;}}
      returnLabelX60Qh_1469: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1475 = X60Qx_50.fld_1;
        {
          if  (destX60Qh_1475) {
            NB8 X60QxX60Qh_1476 = arcDec_0_sysvq0asl((&(*destX60Qh_1475).r_00));
            if  (X60QxX60Qh_1476) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1475).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1475);}
            ;}
          ;
          returnLabelX60Qh_1477: ;}}
      returnLabelX60Qh_1474: ;}}
  exc_0_sysvq0asl = X60QexitExc_133;
  return result_43;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_6_witlvx8bf(Complex_0_Ilfacl51_ask5c81m5 x1_44, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_44){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_44;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1480 = (&(*(&result_44)).fld_1);
        {
          (*destX60Qh_1480) = NIM_NIL;
          returnLabelX60Qh_1481: ;}}
      returnLabelX60Qh_1479: ;}}
  result_44.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_51 = beside_4_bes7hmm4v1(x2_44, x1_44);
  if  (X60Qx_51.fld_0) {
    result_44.fld_0 = X60Qx_51.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_134 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1484 = X60Qx_51.fld_1;
          {
            if  (destX60Qh_1484) {
              NB8 X60QxX60Qh_1485 = arcDec_0_sysvq0asl((&(*destX60Qh_1484).r_00));
              if  (X60QxX60Qh_1485) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1484).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1484);}
              ;}
            ;
            returnLabelX60Qh_1486: ;}}
        returnLabelX60Qh_1483: ;}}
    exc_0_sysvq0asl = X60QexitExc_134;
    return result_44;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(X60Qx_51.fld_1, x2_44);
  if  (X60QcanRaise_0.fld_0) {
    result_44.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_135 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1489 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1489) {
              NB8 X60QxX60Qh_1490 = arcDec_0_sysvq0asl((&(*destX60Qh_1489).r_00));
              if  (X60QxX60Qh_1490) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1489).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1489);}
              ;}
            ;
            returnLabelX60Qh_1491: ;}}
        returnLabelX60Qh_1488: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1494 = X60Qx_51.fld_1;
          {
            if  (destX60Qh_1494) {
              NB8 X60QxX60Qh_1495 = arcDec_0_sysvq0asl((&(*destX60Qh_1494).r_00));
              if  (X60QxX60Qh_1495) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1494).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1494);}
              ;}
            ;
            returnLabelX60Qh_1496: ;}}
        returnLabelX60Qh_1493: ;}}
    exc_0_sysvq0asl = X60QexitExc_135;
    return result_44;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_47 = (&result_44.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1497 = (*X60Qlhs_47);
    {
      if  (destX60Qh_1497) {
        NB8 X60QxX60Qh_1498 = arcDec_0_sysvq0asl((&(*destX60Qh_1497).r_00));
        if  (X60QxX60Qh_1498) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1497).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1497);}
        ;}
      ;
      returnLabelX60Qh_1499: ;}}
  (*X60Qlhs_47) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1500 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1500) = NIM_NIL;
      returnLabelX60Qh_1501: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_136 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1504 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1504) {
            NB8 X60QxX60Qh_1505 = arcDec_0_sysvq0asl((&(*destX60Qh_1504).r_00));
            if  (X60QxX60Qh_1505) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1504).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1504);}
            ;}
          ;
          returnLabelX60Qh_1506: ;}}
      returnLabelX60Qh_1503: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1509 = X60Qx_51.fld_1;
        {
          if  (destX60Qh_1509) {
            NB8 X60QxX60Qh_1510 = arcDec_0_sysvq0asl((&(*destX60Qh_1509).r_00));
            if  (X60QxX60Qh_1510) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1509).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1509);}
            ;}
          ;
          returnLabelX60Qh_1511: ;}}
      returnLabelX60Qh_1508: ;}}
  exc_0_sysvq0asl = X60QexitExc_136;
  return result_44;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm equal_7_witlvx8bf(NB8 x1_45, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_45){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_45;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1514 = (&(*(&result_45)).fld_1);
        {
          (*destX60Qh_1514) = NIM_NIL;
          returnLabelX60Qh_1515: ;}}
      returnLabelX60Qh_1513: ;}}
  result_45.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_52 = beside_3_bes7hmm4v1(x2_45, x1_45);
  if  (X60Qx_52.fld_0) {
    result_45.fld_0 = X60Qx_52.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_137 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1518 = X60Qx_52.fld_1;
          {
            if  (destX60Qh_1518) {
              NB8 X60QxX60Qh_1519 = arcDec_0_sysvq0asl((&(*destX60Qh_1518).r_00));
              if  (X60QxX60Qh_1519) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1518).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1518);}
              ;}
            ;
            returnLabelX60Qh_1520: ;}}
        returnLabelX60Qh_1517: ;}}
    exc_0_sysvq0asl = X60QexitExc_137;
    return result_45;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = equal_0_funtz6gny(X60Qx_52.fld_1, x2_45);
  if  (X60QcanRaise_0.fld_0) {
    result_45.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_138 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1523 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1523) {
              NB8 X60QxX60Qh_1524 = arcDec_0_sysvq0asl((&(*destX60Qh_1523).r_00));
              if  (X60QxX60Qh_1524) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1523).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1523);}
              ;}
            ;
            returnLabelX60Qh_1525: ;}}
        returnLabelX60Qh_1522: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1528 = X60Qx_52.fld_1;
          {
            if  (destX60Qh_1528) {
              NB8 X60QxX60Qh_1529 = arcDec_0_sysvq0asl((&(*destX60Qh_1528).r_00));
              if  (X60QxX60Qh_1529) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1528).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1528);}
              ;}
            ;
            returnLabelX60Qh_1530: ;}}
        returnLabelX60Qh_1527: ;}}
    exc_0_sysvq0asl = X60QexitExc_138;
    return result_45;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_48 = (&result_45.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1531 = (*X60Qlhs_48);
    {
      if  (destX60Qh_1531) {
        NB8 X60QxX60Qh_1532 = arcDec_0_sysvq0asl((&(*destX60Qh_1531).r_00));
        if  (X60QxX60Qh_1532) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1531).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1531);}
        ;}
      ;
      returnLabelX60Qh_1533: ;}}
  (*X60Qlhs_48) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1534 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1534) = NIM_NIL;
      returnLabelX60Qh_1535: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_139 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1538 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1538) {
            NB8 X60QxX60Qh_1539 = arcDec_0_sysvq0asl((&(*destX60Qh_1538).r_00));
            if  (X60QxX60Qh_1539) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1538).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1538);}
            ;}
          ;
          returnLabelX60Qh_1540: ;}}
      returnLabelX60Qh_1537: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1543 = X60Qx_52.fld_1;
        {
          if  (destX60Qh_1543) {
            NB8 X60QxX60Qh_1544 = arcDec_0_sysvq0asl((&(*destX60Qh_1543).r_00));
            if  (X60QxX60Qh_1544) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1543).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1543);}
            ;}
          ;
          returnLabelX60Qh_1545: ;}}
      returnLabelX60Qh_1542: ;}}
  exc_0_sysvq0asl = X60QexitExc_139;
  return result_45;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_46, NF64 x2_46){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_46;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1548 = (&(*(&result_46)).fld_1);
        {
          (*destX60Qh_1548) = NIM_NIL;
          returnLabelX60Qh_1549: ;}}
      returnLabelX60Qh_1547: ;}}
  result_46.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_53 = beside_1_bes7hmm4v1(x1_46, x2_46);
  if  (X60Qx_53.fld_0) {
    result_46.fld_0 = X60Qx_53.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_140 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1552 = X60Qx_53.fld_1;
          {
            if  (destX60Qh_1552) {
              NB8 X60QxX60Qh_1553 = arcDec_0_sysvq0asl((&(*destX60Qh_1552).r_00));
              if  (X60QxX60Qh_1553) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1552).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1552);}
              ;}
            ;
            returnLabelX60Qh_1554: ;}}
        returnLabelX60Qh_1551: ;}}
    exc_0_sysvq0asl = X60QexitExc_140;
    return result_46;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = notEqual_0_funtz6gny(x1_46, X60Qx_53.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_46.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_141 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1557 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1557) {
              NB8 X60QxX60Qh_1558 = arcDec_0_sysvq0asl((&(*destX60Qh_1557).r_00));
              if  (X60QxX60Qh_1558) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1557).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1557);}
              ;}
            ;
            returnLabelX60Qh_1559: ;}}
        returnLabelX60Qh_1556: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1562 = X60Qx_53.fld_1;
          {
            if  (destX60Qh_1562) {
              NB8 X60QxX60Qh_1563 = arcDec_0_sysvq0asl((&(*destX60Qh_1562).r_00));
              if  (X60QxX60Qh_1563) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1562).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1562);}
              ;}
            ;
            returnLabelX60Qh_1564: ;}}
        returnLabelX60Qh_1561: ;}}
    exc_0_sysvq0asl = X60QexitExc_141;
    return result_46;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_49 = (&result_46.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1565 = (*X60Qlhs_49);
    {
      if  (destX60Qh_1565) {
        NB8 X60QxX60Qh_1566 = arcDec_0_sysvq0asl((&(*destX60Qh_1565).r_00));
        if  (X60QxX60Qh_1566) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1565).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1565);}
        ;}
      ;
      returnLabelX60Qh_1567: ;}}
  (*X60Qlhs_49) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1568 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1568) = NIM_NIL;
      returnLabelX60Qh_1569: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_142 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1572 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1572) {
            NB8 X60QxX60Qh_1573 = arcDec_0_sysvq0asl((&(*destX60Qh_1572).r_00));
            if  (X60QxX60Qh_1573) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1572).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1572);}
            ;}
          ;
          returnLabelX60Qh_1574: ;}}
      returnLabelX60Qh_1571: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1577 = X60Qx_53.fld_1;
        {
          if  (destX60Qh_1577) {
            NB8 X60QxX60Qh_1578 = arcDec_0_sysvq0asl((&(*destX60Qh_1577).r_00));
            if  (X60QxX60Qh_1578) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1577).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1577);}
            ;}
          ;
          returnLabelX60Qh_1579: ;}}
      returnLabelX60Qh_1576: ;}}
  exc_0_sysvq0asl = X60QexitExc_142;
  return result_46;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_47, NI64 x2_47){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_47;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1582 = (&(*(&result_47)).fld_1);
        {
          (*destX60Qh_1582) = NIM_NIL;
          returnLabelX60Qh_1583: ;}}
      returnLabelX60Qh_1581: ;}}
  result_47.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_54 = beside_2_bes7hmm4v1(x1_47, x2_47, NIM_TRUE);
  if  (X60Qx_54.fld_0) {
    result_47.fld_0 = X60Qx_54.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_143 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1586 = X60Qx_54.fld_1;
          {
            if  (destX60Qh_1586) {
              NB8 X60QxX60Qh_1587 = arcDec_0_sysvq0asl((&(*destX60Qh_1586).r_00));
              if  (X60QxX60Qh_1587) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1586).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1586);}
              ;}
            ;
            returnLabelX60Qh_1588: ;}}
        returnLabelX60Qh_1585: ;}}
    exc_0_sysvq0asl = X60QexitExc_143;
    return result_47;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = notEqual_0_funtz6gny(x1_47, X60Qx_54.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_47.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_144 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1591 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1591) {
              NB8 X60QxX60Qh_1592 = arcDec_0_sysvq0asl((&(*destX60Qh_1591).r_00));
              if  (X60QxX60Qh_1592) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1591).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1591);}
              ;}
            ;
            returnLabelX60Qh_1593: ;}}
        returnLabelX60Qh_1590: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1596 = X60Qx_54.fld_1;
          {
            if  (destX60Qh_1596) {
              NB8 X60QxX60Qh_1597 = arcDec_0_sysvq0asl((&(*destX60Qh_1596).r_00));
              if  (X60QxX60Qh_1597) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1596).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1596);}
              ;}
            ;
            returnLabelX60Qh_1598: ;}}
        returnLabelX60Qh_1595: ;}}
    exc_0_sysvq0asl = X60QexitExc_144;
    return result_47;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_50 = (&result_47.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1599 = (*X60Qlhs_50);
    {
      if  (destX60Qh_1599) {
        NB8 X60QxX60Qh_1600 = arcDec_0_sysvq0asl((&(*destX60Qh_1599).r_00));
        if  (X60QxX60Qh_1600) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1599).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1599);}
        ;}
      ;
      returnLabelX60Qh_1601: ;}}
  (*X60Qlhs_50) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1602 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1602) = NIM_NIL;
      returnLabelX60Qh_1603: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_145 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1606 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1606) {
            NB8 X60QxX60Qh_1607 = arcDec_0_sysvq0asl((&(*destX60Qh_1606).r_00));
            if  (X60QxX60Qh_1607) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1606).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1606);}
            ;}
          ;
          returnLabelX60Qh_1608: ;}}
      returnLabelX60Qh_1605: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1611 = X60Qx_54.fld_1;
        {
          if  (destX60Qh_1611) {
            NB8 X60QxX60Qh_1612 = arcDec_0_sysvq0asl((&(*destX60Qh_1611).r_00));
            if  (X60QxX60Qh_1612) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1611).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1611);}
            ;}
          ;
          returnLabelX60Qh_1613: ;}}
      returnLabelX60Qh_1610: ;}}
  exc_0_sysvq0asl = X60QexitExc_145;
  return result_47;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_48, Complex_0_Ilfacl51_ask5c81m5 x2_48){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_48;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1616 = (&(*(&result_48)).fld_1);
        {
          (*destX60Qh_1616) = NIM_NIL;
          returnLabelX60Qh_1617: ;}}
      returnLabelX60Qh_1615: ;}}
  result_48.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_55 = beside_4_bes7hmm4v1(x1_48, x2_48);
  if  (X60Qx_55.fld_0) {
    result_48.fld_0 = X60Qx_55.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_146 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1620 = X60Qx_55.fld_1;
          {
            if  (destX60Qh_1620) {
              NB8 X60QxX60Qh_1621 = arcDec_0_sysvq0asl((&(*destX60Qh_1620).r_00));
              if  (X60QxX60Qh_1621) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1620).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1620);}
              ;}
            ;
            returnLabelX60Qh_1622: ;}}
        returnLabelX60Qh_1619: ;}}
    exc_0_sysvq0asl = X60QexitExc_146;
    return result_48;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = notEqual_0_funtz6gny(x1_48, X60Qx_55.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_48.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_147 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1625 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1625) {
              NB8 X60QxX60Qh_1626 = arcDec_0_sysvq0asl((&(*destX60Qh_1625).r_00));
              if  (X60QxX60Qh_1626) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1625).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1625);}
              ;}
            ;
            returnLabelX60Qh_1627: ;}}
        returnLabelX60Qh_1624: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1630 = X60Qx_55.fld_1;
          {
            if  (destX60Qh_1630) {
              NB8 X60QxX60Qh_1631 = arcDec_0_sysvq0asl((&(*destX60Qh_1630).r_00));
              if  (X60QxX60Qh_1631) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1630).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1630);}
              ;}
            ;
            returnLabelX60Qh_1632: ;}}
        returnLabelX60Qh_1629: ;}}
    exc_0_sysvq0asl = X60QexitExc_147;
    return result_48;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_51 = (&result_48.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1633 = (*X60Qlhs_51);
    {
      if  (destX60Qh_1633) {
        NB8 X60QxX60Qh_1634 = arcDec_0_sysvq0asl((&(*destX60Qh_1633).r_00));
        if  (X60QxX60Qh_1634) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1633).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1633);}
        ;}
      ;
      returnLabelX60Qh_1635: ;}}
  (*X60Qlhs_51) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1636 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1636) = NIM_NIL;
      returnLabelX60Qh_1637: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_148 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1640 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1640) {
            NB8 X60QxX60Qh_1641 = arcDec_0_sysvq0asl((&(*destX60Qh_1640).r_00));
            if  (X60QxX60Qh_1641) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1640).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1640);}
            ;}
          ;
          returnLabelX60Qh_1642: ;}}
      returnLabelX60Qh_1639: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1645 = X60Qx_55.fld_1;
        {
          if  (destX60Qh_1645) {
            NB8 X60QxX60Qh_1646 = arcDec_0_sysvq0asl((&(*destX60Qh_1645).r_00));
            if  (X60QxX60Qh_1646) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1645).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1645);}
            ;}
          ;
          returnLabelX60Qh_1647: ;}}
      returnLabelX60Qh_1644: ;}}
  exc_0_sysvq0asl = X60QexitExc_148;
  return result_48;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_3_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_49, NB8 x2_49){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_49;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1650 = (&(*(&result_49)).fld_1);
        {
          (*destX60Qh_1650) = NIM_NIL;
          returnLabelX60Qh_1651: ;}}
      returnLabelX60Qh_1649: ;}}
  result_49.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_56 = beside_3_bes7hmm4v1(x1_49, x2_49);
  if  (X60Qx_56.fld_0) {
    result_49.fld_0 = X60Qx_56.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_149 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1654 = X60Qx_56.fld_1;
          {
            if  (destX60Qh_1654) {
              NB8 X60QxX60Qh_1655 = arcDec_0_sysvq0asl((&(*destX60Qh_1654).r_00));
              if  (X60QxX60Qh_1655) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1654).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1654);}
              ;}
            ;
            returnLabelX60Qh_1656: ;}}
        returnLabelX60Qh_1653: ;}}
    exc_0_sysvq0asl = X60QexitExc_149;
    return result_49;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = notEqual_0_funtz6gny(x1_49, X60Qx_56.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_49.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_150 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1659 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1659) {
              NB8 X60QxX60Qh_1660 = arcDec_0_sysvq0asl((&(*destX60Qh_1659).r_00));
              if  (X60QxX60Qh_1660) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1659).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1659);}
              ;}
            ;
            returnLabelX60Qh_1661: ;}}
        returnLabelX60Qh_1658: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1664 = X60Qx_56.fld_1;
          {
            if  (destX60Qh_1664) {
              NB8 X60QxX60Qh_1665 = arcDec_0_sysvq0asl((&(*destX60Qh_1664).r_00));
              if  (X60QxX60Qh_1665) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1664).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1664);}
              ;}
            ;
            returnLabelX60Qh_1666: ;}}
        returnLabelX60Qh_1663: ;}}
    exc_0_sysvq0asl = X60QexitExc_150;
    return result_49;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_52 = (&result_49.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1667 = (*X60Qlhs_52);
    {
      if  (destX60Qh_1667) {
        NB8 X60QxX60Qh_1668 = arcDec_0_sysvq0asl((&(*destX60Qh_1667).r_00));
        if  (X60QxX60Qh_1668) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1667).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1667);}
        ;}
      ;
      returnLabelX60Qh_1669: ;}}
  (*X60Qlhs_52) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1670 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1670) = NIM_NIL;
      returnLabelX60Qh_1671: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_151 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1674 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1674) {
            NB8 X60QxX60Qh_1675 = arcDec_0_sysvq0asl((&(*destX60Qh_1674).r_00));
            if  (X60QxX60Qh_1675) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1674).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1674);}
            ;}
          ;
          returnLabelX60Qh_1676: ;}}
      returnLabelX60Qh_1673: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1679 = X60Qx_56.fld_1;
        {
          if  (destX60Qh_1679) {
            NB8 X60QxX60Qh_1680 = arcDec_0_sysvq0asl((&(*destX60Qh_1679).r_00));
            if  (X60QxX60Qh_1680) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1679).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1679);}
            ;}
          ;
          returnLabelX60Qh_1681: ;}}
      returnLabelX60Qh_1678: ;}}
  exc_0_sysvq0asl = X60QexitExc_151;
  return result_49;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_4_witlvx8bf(NF64 x1_50, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_50){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_50;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1684 = (&(*(&result_50)).fld_1);
        {
          (*destX60Qh_1684) = NIM_NIL;
          returnLabelX60Qh_1685: ;}}
      returnLabelX60Qh_1683: ;}}
  result_50.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_57 = beside_1_bes7hmm4v1(x2_50, x1_50);
  if  (X60Qx_57.fld_0) {
    result_50.fld_0 = X60Qx_57.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_152 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1688 = X60Qx_57.fld_1;
          {
            if  (destX60Qh_1688) {
              NB8 X60QxX60Qh_1689 = arcDec_0_sysvq0asl((&(*destX60Qh_1688).r_00));
              if  (X60QxX60Qh_1689) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1688).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1688);}
              ;}
            ;
            returnLabelX60Qh_1690: ;}}
        returnLabelX60Qh_1687: ;}}
    exc_0_sysvq0asl = X60QexitExc_152;
    return result_50;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = notEqual_0_funtz6gny(X60Qx_57.fld_1, x2_50);
  if  (X60QcanRaise_0.fld_0) {
    result_50.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_153 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1693 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1693) {
              NB8 X60QxX60Qh_1694 = arcDec_0_sysvq0asl((&(*destX60Qh_1693).r_00));
              if  (X60QxX60Qh_1694) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1693).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1693);}
              ;}
            ;
            returnLabelX60Qh_1695: ;}}
        returnLabelX60Qh_1692: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1698 = X60Qx_57.fld_1;
          {
            if  (destX60Qh_1698) {
              NB8 X60QxX60Qh_1699 = arcDec_0_sysvq0asl((&(*destX60Qh_1698).r_00));
              if  (X60QxX60Qh_1699) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1698).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1698);}
              ;}
            ;
            returnLabelX60Qh_1700: ;}}
        returnLabelX60Qh_1697: ;}}
    exc_0_sysvq0asl = X60QexitExc_153;
    return result_50;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_53 = (&result_50.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1701 = (*X60Qlhs_53);
    {
      if  (destX60Qh_1701) {
        NB8 X60QxX60Qh_1702 = arcDec_0_sysvq0asl((&(*destX60Qh_1701).r_00));
        if  (X60QxX60Qh_1702) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1701).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1701);}
        ;}
      ;
      returnLabelX60Qh_1703: ;}}
  (*X60Qlhs_53) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1704 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1704) = NIM_NIL;
      returnLabelX60Qh_1705: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_154 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1708 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1708) {
            NB8 X60QxX60Qh_1709 = arcDec_0_sysvq0asl((&(*destX60Qh_1708).r_00));
            if  (X60QxX60Qh_1709) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1708).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1708);}
            ;}
          ;
          returnLabelX60Qh_1710: ;}}
      returnLabelX60Qh_1707: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1713 = X60Qx_57.fld_1;
        {
          if  (destX60Qh_1713) {
            NB8 X60QxX60Qh_1714 = arcDec_0_sysvq0asl((&(*destX60Qh_1713).r_00));
            if  (X60QxX60Qh_1714) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1713).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1713);}
            ;}
          ;
          returnLabelX60Qh_1715: ;}}
      returnLabelX60Qh_1712: ;}}
  exc_0_sysvq0asl = X60QexitExc_154;
  return result_50;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_5_witlvx8bf(NI64 x1_51, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_51){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_51;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1718 = (&(*(&result_51)).fld_1);
        {
          (*destX60Qh_1718) = NIM_NIL;
          returnLabelX60Qh_1719: ;}}
      returnLabelX60Qh_1717: ;}}
  result_51.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_58 = beside_2_bes7hmm4v1(x2_51, x1_51, NIM_TRUE);
  if  (X60Qx_58.fld_0) {
    result_51.fld_0 = X60Qx_58.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_155 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1722 = X60Qx_58.fld_1;
          {
            if  (destX60Qh_1722) {
              NB8 X60QxX60Qh_1723 = arcDec_0_sysvq0asl((&(*destX60Qh_1722).r_00));
              if  (X60QxX60Qh_1723) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1722).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1722);}
              ;}
            ;
            returnLabelX60Qh_1724: ;}}
        returnLabelX60Qh_1721: ;}}
    exc_0_sysvq0asl = X60QexitExc_155;
    return result_51;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = notEqual_0_funtz6gny(X60Qx_58.fld_1, x2_51);
  if  (X60QcanRaise_0.fld_0) {
    result_51.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_156 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1727 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1727) {
              NB8 X60QxX60Qh_1728 = arcDec_0_sysvq0asl((&(*destX60Qh_1727).r_00));
              if  (X60QxX60Qh_1728) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1727).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1727);}
              ;}
            ;
            returnLabelX60Qh_1729: ;}}
        returnLabelX60Qh_1726: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1732 = X60Qx_58.fld_1;
          {
            if  (destX60Qh_1732) {
              NB8 X60QxX60Qh_1733 = arcDec_0_sysvq0asl((&(*destX60Qh_1732).r_00));
              if  (X60QxX60Qh_1733) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1732).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1732);}
              ;}
            ;
            returnLabelX60Qh_1734: ;}}
        returnLabelX60Qh_1731: ;}}
    exc_0_sysvq0asl = X60QexitExc_156;
    return result_51;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_54 = (&result_51.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1735 = (*X60Qlhs_54);
    {
      if  (destX60Qh_1735) {
        NB8 X60QxX60Qh_1736 = arcDec_0_sysvq0asl((&(*destX60Qh_1735).r_00));
        if  (X60QxX60Qh_1736) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1735).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1735);}
        ;}
      ;
      returnLabelX60Qh_1737: ;}}
  (*X60Qlhs_54) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1738 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1738) = NIM_NIL;
      returnLabelX60Qh_1739: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_157 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1742 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1742) {
            NB8 X60QxX60Qh_1743 = arcDec_0_sysvq0asl((&(*destX60Qh_1742).r_00));
            if  (X60QxX60Qh_1743) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1742).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1742);}
            ;}
          ;
          returnLabelX60Qh_1744: ;}}
      returnLabelX60Qh_1741: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1747 = X60Qx_58.fld_1;
        {
          if  (destX60Qh_1747) {
            NB8 X60QxX60Qh_1748 = arcDec_0_sysvq0asl((&(*destX60Qh_1747).r_00));
            if  (X60QxX60Qh_1748) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1747).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1747);}
            ;}
          ;
          returnLabelX60Qh_1749: ;}}
      returnLabelX60Qh_1746: ;}}
  exc_0_sysvq0asl = X60QexitExc_157;
  return result_51;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_6_witlvx8bf(Complex_0_Ilfacl51_ask5c81m5 x1_52, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_52){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_52;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1752 = (&(*(&result_52)).fld_1);
        {
          (*destX60Qh_1752) = NIM_NIL;
          returnLabelX60Qh_1753: ;}}
      returnLabelX60Qh_1751: ;}}
  result_52.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_59 = beside_4_bes7hmm4v1(x2_52, x1_52);
  if  (X60Qx_59.fld_0) {
    result_52.fld_0 = X60Qx_59.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_158 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1756 = X60Qx_59.fld_1;
          {
            if  (destX60Qh_1756) {
              NB8 X60QxX60Qh_1757 = arcDec_0_sysvq0asl((&(*destX60Qh_1756).r_00));
              if  (X60QxX60Qh_1757) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1756).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1756);}
              ;}
            ;
            returnLabelX60Qh_1758: ;}}
        returnLabelX60Qh_1755: ;}}
    exc_0_sysvq0asl = X60QexitExc_158;
    return result_52;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = notEqual_0_funtz6gny(X60Qx_59.fld_1, x2_52);
  if  (X60QcanRaise_0.fld_0) {
    result_52.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_159 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1761 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1761) {
              NB8 X60QxX60Qh_1762 = arcDec_0_sysvq0asl((&(*destX60Qh_1761).r_00));
              if  (X60QxX60Qh_1762) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1761).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1761);}
              ;}
            ;
            returnLabelX60Qh_1763: ;}}
        returnLabelX60Qh_1760: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1766 = X60Qx_59.fld_1;
          {
            if  (destX60Qh_1766) {
              NB8 X60QxX60Qh_1767 = arcDec_0_sysvq0asl((&(*destX60Qh_1766).r_00));
              if  (X60QxX60Qh_1767) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1766).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1766);}
              ;}
            ;
            returnLabelX60Qh_1768: ;}}
        returnLabelX60Qh_1765: ;}}
    exc_0_sysvq0asl = X60QexitExc_159;
    return result_52;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_55 = (&result_52.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1769 = (*X60Qlhs_55);
    {
      if  (destX60Qh_1769) {
        NB8 X60QxX60Qh_1770 = arcDec_0_sysvq0asl((&(*destX60Qh_1769).r_00));
        if  (X60QxX60Qh_1770) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1769).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1769);}
        ;}
      ;
      returnLabelX60Qh_1771: ;}}
  (*X60Qlhs_55) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1772 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1772) = NIM_NIL;
      returnLabelX60Qh_1773: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_160 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1776 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1776) {
            NB8 X60QxX60Qh_1777 = arcDec_0_sysvq0asl((&(*destX60Qh_1776).r_00));
            if  (X60QxX60Qh_1777) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1776).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1776);}
            ;}
          ;
          returnLabelX60Qh_1778: ;}}
      returnLabelX60Qh_1775: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1781 = X60Qx_59.fld_1;
        {
          if  (destX60Qh_1781) {
            NB8 X60QxX60Qh_1782 = arcDec_0_sysvq0asl((&(*destX60Qh_1781).r_00));
            if  (X60QxX60Qh_1782) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1781).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1781);}
            ;}
          ;
          returnLabelX60Qh_1783: ;}}
      returnLabelX60Qh_1780: ;}}
  exc_0_sysvq0asl = X60QexitExc_160;
  return result_52;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notEqual_7_witlvx8bf(NB8 x1_53, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_53){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_53;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1786 = (&(*(&result_53)).fld_1);
        {
          (*destX60Qh_1786) = NIM_NIL;
          returnLabelX60Qh_1787: ;}}
      returnLabelX60Qh_1785: ;}}
  result_53.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_60 = beside_3_bes7hmm4v1(x2_53, x1_53);
  if  (X60Qx_60.fld_0) {
    result_53.fld_0 = X60Qx_60.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_161 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1790 = X60Qx_60.fld_1;
          {
            if  (destX60Qh_1790) {
              NB8 X60QxX60Qh_1791 = arcDec_0_sysvq0asl((&(*destX60Qh_1790).r_00));
              if  (X60QxX60Qh_1791) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1790).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1790);}
              ;}
            ;
            returnLabelX60Qh_1792: ;}}
        returnLabelX60Qh_1789: ;}}
    exc_0_sysvq0asl = X60QexitExc_161;
    return result_53;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = notEqual_0_funtz6gny(X60Qx_60.fld_1, x2_53);
  if  (X60QcanRaise_0.fld_0) {
    result_53.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_162 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1795 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1795) {
              NB8 X60QxX60Qh_1796 = arcDec_0_sysvq0asl((&(*destX60Qh_1795).r_00));
              if  (X60QxX60Qh_1796) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1795).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1795);}
              ;}
            ;
            returnLabelX60Qh_1797: ;}}
        returnLabelX60Qh_1794: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1800 = X60Qx_60.fld_1;
          {
            if  (destX60Qh_1800) {
              NB8 X60QxX60Qh_1801 = arcDec_0_sysvq0asl((&(*destX60Qh_1800).r_00));
              if  (X60QxX60Qh_1801) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1800).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1800);}
              ;}
            ;
            returnLabelX60Qh_1802: ;}}
        returnLabelX60Qh_1799: ;}}
    exc_0_sysvq0asl = X60QexitExc_162;
    return result_53;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_56 = (&result_53.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1803 = (*X60Qlhs_56);
    {
      if  (destX60Qh_1803) {
        NB8 X60QxX60Qh_1804 = arcDec_0_sysvq0asl((&(*destX60Qh_1803).r_00));
        if  (X60QxX60Qh_1804) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1803).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1803);}
        ;}
      ;
      returnLabelX60Qh_1805: ;}}
  (*X60Qlhs_56) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1806 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1806) = NIM_NIL;
      returnLabelX60Qh_1807: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_163 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1810 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1810) {
            NB8 X60QxX60Qh_1811 = arcDec_0_sysvq0asl((&(*destX60Qh_1810).r_00));
            if  (X60QxX60Qh_1811) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1810).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1810);}
            ;}
          ;
          returnLabelX60Qh_1812: ;}}
      returnLabelX60Qh_1809: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1815 = X60Qx_60.fld_1;
        {
          if  (destX60Qh_1815) {
            NB8 X60QxX60Qh_1816 = arcDec_0_sysvq0asl((&(*destX60Qh_1815).r_00));
            if  (X60QxX60Qh_1816) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1815).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1815);}
            ;}
          ;
          returnLabelX60Qh_1817: ;}}
      returnLabelX60Qh_1814: ;}}
  exc_0_sysvq0asl = X60QexitExc_163;
  return result_53;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm less_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_54, NF64 x2_54){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_54;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1820 = (&(*(&result_54)).fld_1);
        {
          (*destX60Qh_1820) = NIM_NIL;
          returnLabelX60Qh_1821: ;}}
      returnLabelX60Qh_1819: ;}}
  result_54.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_61 = beside_1_bes7hmm4v1(x1_54, x2_54);
  if  (X60Qx_61.fld_0) {
    result_54.fld_0 = X60Qx_61.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_164 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1824 = X60Qx_61.fld_1;
          {
            if  (destX60Qh_1824) {
              NB8 X60QxX60Qh_1825 = arcDec_0_sysvq0asl((&(*destX60Qh_1824).r_00));
              if  (X60QxX60Qh_1825) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1824).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1824);}
              ;}
            ;
            returnLabelX60Qh_1826: ;}}
        returnLabelX60Qh_1823: ;}}
    exc_0_sysvq0asl = X60QexitExc_164;
    return result_54;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = less_0_funtz6gny(x1_54, X60Qx_61.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_54.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_165 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1829 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1829) {
              NB8 X60QxX60Qh_1830 = arcDec_0_sysvq0asl((&(*destX60Qh_1829).r_00));
              if  (X60QxX60Qh_1830) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1829).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1829);}
              ;}
            ;
            returnLabelX60Qh_1831: ;}}
        returnLabelX60Qh_1828: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1834 = X60Qx_61.fld_1;
          {
            if  (destX60Qh_1834) {
              NB8 X60QxX60Qh_1835 = arcDec_0_sysvq0asl((&(*destX60Qh_1834).r_00));
              if  (X60QxX60Qh_1835) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1834).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1834);}
              ;}
            ;
            returnLabelX60Qh_1836: ;}}
        returnLabelX60Qh_1833: ;}}
    exc_0_sysvq0asl = X60QexitExc_165;
    return result_54;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_57 = (&result_54.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1837 = (*X60Qlhs_57);
    {
      if  (destX60Qh_1837) {
        NB8 X60QxX60Qh_1838 = arcDec_0_sysvq0asl((&(*destX60Qh_1837).r_00));
        if  (X60QxX60Qh_1838) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1837).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1837);}
        ;}
      ;
      returnLabelX60Qh_1839: ;}}
  (*X60Qlhs_57) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1840 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1840) = NIM_NIL;
      returnLabelX60Qh_1841: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_166 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1844 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1844) {
            NB8 X60QxX60Qh_1845 = arcDec_0_sysvq0asl((&(*destX60Qh_1844).r_00));
            if  (X60QxX60Qh_1845) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1844).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1844);}
            ;}
          ;
          returnLabelX60Qh_1846: ;}}
      returnLabelX60Qh_1843: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1849 = X60Qx_61.fld_1;
        {
          if  (destX60Qh_1849) {
            NB8 X60QxX60Qh_1850 = arcDec_0_sysvq0asl((&(*destX60Qh_1849).r_00));
            if  (X60QxX60Qh_1850) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1849).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1849);}
            ;}
          ;
          returnLabelX60Qh_1851: ;}}
      returnLabelX60Qh_1848: ;}}
  exc_0_sysvq0asl = X60QexitExc_166;
  return result_54;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm less_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_55, NI64 x2_55){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_55;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1854 = (&(*(&result_55)).fld_1);
        {
          (*destX60Qh_1854) = NIM_NIL;
          returnLabelX60Qh_1855: ;}}
      returnLabelX60Qh_1853: ;}}
  result_55.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_62 = beside_2_bes7hmm4v1(x1_55, x2_55, NIM_TRUE);
  if  (X60Qx_62.fld_0) {
    result_55.fld_0 = X60Qx_62.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_167 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1858 = X60Qx_62.fld_1;
          {
            if  (destX60Qh_1858) {
              NB8 X60QxX60Qh_1859 = arcDec_0_sysvq0asl((&(*destX60Qh_1858).r_00));
              if  (X60QxX60Qh_1859) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1858).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1858);}
              ;}
            ;
            returnLabelX60Qh_1860: ;}}
        returnLabelX60Qh_1857: ;}}
    exc_0_sysvq0asl = X60QexitExc_167;
    return result_55;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = less_0_funtz6gny(x1_55, X60Qx_62.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_55.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_168 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1863 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1863) {
              NB8 X60QxX60Qh_1864 = arcDec_0_sysvq0asl((&(*destX60Qh_1863).r_00));
              if  (X60QxX60Qh_1864) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1863).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1863);}
              ;}
            ;
            returnLabelX60Qh_1865: ;}}
        returnLabelX60Qh_1862: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1868 = X60Qx_62.fld_1;
          {
            if  (destX60Qh_1868) {
              NB8 X60QxX60Qh_1869 = arcDec_0_sysvq0asl((&(*destX60Qh_1868).r_00));
              if  (X60QxX60Qh_1869) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1868).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1868);}
              ;}
            ;
            returnLabelX60Qh_1870: ;}}
        returnLabelX60Qh_1867: ;}}
    exc_0_sysvq0asl = X60QexitExc_168;
    return result_55;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_58 = (&result_55.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1871 = (*X60Qlhs_58);
    {
      if  (destX60Qh_1871) {
        NB8 X60QxX60Qh_1872 = arcDec_0_sysvq0asl((&(*destX60Qh_1871).r_00));
        if  (X60QxX60Qh_1872) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1871).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1871);}
        ;}
      ;
      returnLabelX60Qh_1873: ;}}
  (*X60Qlhs_58) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1874 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1874) = NIM_NIL;
      returnLabelX60Qh_1875: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_169 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1878 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1878) {
            NB8 X60QxX60Qh_1879 = arcDec_0_sysvq0asl((&(*destX60Qh_1878).r_00));
            if  (X60QxX60Qh_1879) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1878).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1878);}
            ;}
          ;
          returnLabelX60Qh_1880: ;}}
      returnLabelX60Qh_1877: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1883 = X60Qx_62.fld_1;
        {
          if  (destX60Qh_1883) {
            NB8 X60QxX60Qh_1884 = arcDec_0_sysvq0asl((&(*destX60Qh_1883).r_00));
            if  (X60QxX60Qh_1884) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1883).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1883);}
            ;}
          ;
          returnLabelX60Qh_1885: ;}}
      returnLabelX60Qh_1882: ;}}
  exc_0_sysvq0asl = X60QexitExc_169;
  return result_55;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm less_2_witlvx8bf(NF64 x1_56, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_56){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_56;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1888 = (&(*(&result_56)).fld_1);
        {
          (*destX60Qh_1888) = NIM_NIL;
          returnLabelX60Qh_1889: ;}}
      returnLabelX60Qh_1887: ;}}
  result_56.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_63 = beside_1_bes7hmm4v1(x2_56, x1_56);
  if  (X60Qx_63.fld_0) {
    result_56.fld_0 = X60Qx_63.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_170 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1892 = X60Qx_63.fld_1;
          {
            if  (destX60Qh_1892) {
              NB8 X60QxX60Qh_1893 = arcDec_0_sysvq0asl((&(*destX60Qh_1892).r_00));
              if  (X60QxX60Qh_1893) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1892).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1892);}
              ;}
            ;
            returnLabelX60Qh_1894: ;}}
        returnLabelX60Qh_1891: ;}}
    exc_0_sysvq0asl = X60QexitExc_170;
    return result_56;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = less_0_funtz6gny(X60Qx_63.fld_1, x2_56);
  if  (X60QcanRaise_0.fld_0) {
    result_56.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_171 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1897 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1897) {
              NB8 X60QxX60Qh_1898 = arcDec_0_sysvq0asl((&(*destX60Qh_1897).r_00));
              if  (X60QxX60Qh_1898) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1897).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1897);}
              ;}
            ;
            returnLabelX60Qh_1899: ;}}
        returnLabelX60Qh_1896: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1902 = X60Qx_63.fld_1;
          {
            if  (destX60Qh_1902) {
              NB8 X60QxX60Qh_1903 = arcDec_0_sysvq0asl((&(*destX60Qh_1902).r_00));
              if  (X60QxX60Qh_1903) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1902).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1902);}
              ;}
            ;
            returnLabelX60Qh_1904: ;}}
        returnLabelX60Qh_1901: ;}}
    exc_0_sysvq0asl = X60QexitExc_171;
    return result_56;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_59 = (&result_56.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1905 = (*X60Qlhs_59);
    {
      if  (destX60Qh_1905) {
        NB8 X60QxX60Qh_1906 = arcDec_0_sysvq0asl((&(*destX60Qh_1905).r_00));
        if  (X60QxX60Qh_1906) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1905).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1905);}
        ;}
      ;
      returnLabelX60Qh_1907: ;}}
  (*X60Qlhs_59) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1908 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1908) = NIM_NIL;
      returnLabelX60Qh_1909: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_172 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1912 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1912) {
            NB8 X60QxX60Qh_1913 = arcDec_0_sysvq0asl((&(*destX60Qh_1912).r_00));
            if  (X60QxX60Qh_1913) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1912).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1912);}
            ;}
          ;
          returnLabelX60Qh_1914: ;}}
      returnLabelX60Qh_1911: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1917 = X60Qx_63.fld_1;
        {
          if  (destX60Qh_1917) {
            NB8 X60QxX60Qh_1918 = arcDec_0_sysvq0asl((&(*destX60Qh_1917).r_00));
            if  (X60QxX60Qh_1918) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1917).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1917);}
            ;}
          ;
          returnLabelX60Qh_1919: ;}}
      returnLabelX60Qh_1916: ;}}
  exc_0_sysvq0asl = X60QexitExc_172;
  return result_56;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm less_3_witlvx8bf(NI64 x1_57, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_57){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_57;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1922 = (&(*(&result_57)).fld_1);
        {
          (*destX60Qh_1922) = NIM_NIL;
          returnLabelX60Qh_1923: ;}}
      returnLabelX60Qh_1921: ;}}
  result_57.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_64 = beside_2_bes7hmm4v1(x2_57, x1_57, NIM_TRUE);
  if  (X60Qx_64.fld_0) {
    result_57.fld_0 = X60Qx_64.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_173 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1926 = X60Qx_64.fld_1;
          {
            if  (destX60Qh_1926) {
              NB8 X60QxX60Qh_1927 = arcDec_0_sysvq0asl((&(*destX60Qh_1926).r_00));
              if  (X60QxX60Qh_1927) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1926).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1926);}
              ;}
            ;
            returnLabelX60Qh_1928: ;}}
        returnLabelX60Qh_1925: ;}}
    exc_0_sysvq0asl = X60QexitExc_173;
    return result_57;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = less_0_funtz6gny(X60Qx_64.fld_1, x2_57);
  if  (X60QcanRaise_0.fld_0) {
    result_57.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_174 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1931 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1931) {
              NB8 X60QxX60Qh_1932 = arcDec_0_sysvq0asl((&(*destX60Qh_1931).r_00));
              if  (X60QxX60Qh_1932) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1931).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1931);}
              ;}
            ;
            returnLabelX60Qh_1933: ;}}
        returnLabelX60Qh_1930: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1936 = X60Qx_64.fld_1;
          {
            if  (destX60Qh_1936) {
              NB8 X60QxX60Qh_1937 = arcDec_0_sysvq0asl((&(*destX60Qh_1936).r_00));
              if  (X60QxX60Qh_1937) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1936).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1936);}
              ;}
            ;
            returnLabelX60Qh_1938: ;}}
        returnLabelX60Qh_1935: ;}}
    exc_0_sysvq0asl = X60QexitExc_174;
    return result_57;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_60 = (&result_57.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1939 = (*X60Qlhs_60);
    {
      if  (destX60Qh_1939) {
        NB8 X60QxX60Qh_1940 = arcDec_0_sysvq0asl((&(*destX60Qh_1939).r_00));
        if  (X60QxX60Qh_1940) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1939).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1939);}
        ;}
      ;
      returnLabelX60Qh_1941: ;}}
  (*X60Qlhs_60) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1942 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1942) = NIM_NIL;
      returnLabelX60Qh_1943: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_175 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1946 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1946) {
            NB8 X60QxX60Qh_1947 = arcDec_0_sysvq0asl((&(*destX60Qh_1946).r_00));
            if  (X60QxX60Qh_1947) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1946).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1946);}
            ;}
          ;
          returnLabelX60Qh_1948: ;}}
      returnLabelX60Qh_1945: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1951 = X60Qx_64.fld_1;
        {
          if  (destX60Qh_1951) {
            NB8 X60QxX60Qh_1952 = arcDec_0_sysvq0asl((&(*destX60Qh_1951).r_00));
            if  (X60QxX60Qh_1952) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1951).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1951);}
            ;}
          ;
          returnLabelX60Qh_1953: ;}}
      returnLabelX60Qh_1950: ;}}
  exc_0_sysvq0asl = X60QexitExc_175;
  return result_57;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm lessEqual_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_58, NF64 x2_58){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_58;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1956 = (&(*(&result_58)).fld_1);
        {
          (*destX60Qh_1956) = NIM_NIL;
          returnLabelX60Qh_1957: ;}}
      returnLabelX60Qh_1955: ;}}
  result_58.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_65 = beside_1_bes7hmm4v1(x1_58, x2_58);
  if  (X60Qx_65.fld_0) {
    result_58.fld_0 = X60Qx_65.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_176 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1960 = X60Qx_65.fld_1;
          {
            if  (destX60Qh_1960) {
              NB8 X60QxX60Qh_1961 = arcDec_0_sysvq0asl((&(*destX60Qh_1960).r_00));
              if  (X60QxX60Qh_1961) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1960).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1960);}
              ;}
            ;
            returnLabelX60Qh_1962: ;}}
        returnLabelX60Qh_1959: ;}}
    exc_0_sysvq0asl = X60QexitExc_176;
    return result_58;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = lessEqual_0_funtz6gny(x1_58, X60Qx_65.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_58.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_177 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1965 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1965) {
              NB8 X60QxX60Qh_1966 = arcDec_0_sysvq0asl((&(*destX60Qh_1965).r_00));
              if  (X60QxX60Qh_1966) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1965).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1965);}
              ;}
            ;
            returnLabelX60Qh_1967: ;}}
        returnLabelX60Qh_1964: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1970 = X60Qx_65.fld_1;
          {
            if  (destX60Qh_1970) {
              NB8 X60QxX60Qh_1971 = arcDec_0_sysvq0asl((&(*destX60Qh_1970).r_00));
              if  (X60QxX60Qh_1971) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1970).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1970);}
              ;}
            ;
            returnLabelX60Qh_1972: ;}}
        returnLabelX60Qh_1969: ;}}
    exc_0_sysvq0asl = X60QexitExc_177;
    return result_58;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_61 = (&result_58.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1973 = (*X60Qlhs_61);
    {
      if  (destX60Qh_1973) {
        NB8 X60QxX60Qh_1974 = arcDec_0_sysvq0asl((&(*destX60Qh_1973).r_00));
        if  (X60QxX60Qh_1974) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1973).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1973);}
        ;}
      ;
      returnLabelX60Qh_1975: ;}}
  (*X60Qlhs_61) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1976 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1976) = NIM_NIL;
      returnLabelX60Qh_1977: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_178 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1980 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1980) {
            NB8 X60QxX60Qh_1981 = arcDec_0_sysvq0asl((&(*destX60Qh_1980).r_00));
            if  (X60QxX60Qh_1981) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1980).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1980);}
            ;}
          ;
          returnLabelX60Qh_1982: ;}}
      returnLabelX60Qh_1979: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1985 = X60Qx_65.fld_1;
        {
          if  (destX60Qh_1985) {
            NB8 X60QxX60Qh_1986 = arcDec_0_sysvq0asl((&(*destX60Qh_1985).r_00));
            if  (X60QxX60Qh_1986) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1985).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1985);}
            ;}
          ;
          returnLabelX60Qh_1987: ;}}
      returnLabelX60Qh_1984: ;}}
  exc_0_sysvq0asl = X60QexitExc_178;
  return result_58;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm lessEqual_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_59, NI64 x2_59){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_59;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1990 = (&(*(&result_59)).fld_1);
        {
          (*destX60Qh_1990) = NIM_NIL;
          returnLabelX60Qh_1991: ;}}
      returnLabelX60Qh_1989: ;}}
  result_59.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_66 = beside_2_bes7hmm4v1(x1_59, x2_59, NIM_TRUE);
  if  (X60Qx_66.fld_0) {
    result_59.fld_0 = X60Qx_66.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_179 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1994 = X60Qx_66.fld_1;
          {
            if  (destX60Qh_1994) {
              NB8 X60QxX60Qh_1995 = arcDec_0_sysvq0asl((&(*destX60Qh_1994).r_00));
              if  (X60QxX60Qh_1995) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1994).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1994);}
              ;}
            ;
            returnLabelX60Qh_1996: ;}}
        returnLabelX60Qh_1993: ;}}
    exc_0_sysvq0asl = X60QexitExc_179;
    return result_59;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = lessEqual_0_funtz6gny(x1_59, X60Qx_66.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_59.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_180 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1999 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1999) {
              NB8 X60QxX60Qh_2000 = arcDec_0_sysvq0asl((&(*destX60Qh_1999).r_00));
              if  (X60QxX60Qh_2000) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1999).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1999);}
              ;}
            ;
            returnLabelX60Qh_2001: ;}}
        returnLabelX60Qh_1998: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2004 = X60Qx_66.fld_1;
          {
            if  (destX60Qh_2004) {
              NB8 X60QxX60Qh_2005 = arcDec_0_sysvq0asl((&(*destX60Qh_2004).r_00));
              if  (X60QxX60Qh_2005) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2004).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2004);}
              ;}
            ;
            returnLabelX60Qh_2006: ;}}
        returnLabelX60Qh_2003: ;}}
    exc_0_sysvq0asl = X60QexitExc_180;
    return result_59;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_62 = (&result_59.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2007 = (*X60Qlhs_62);
    {
      if  (destX60Qh_2007) {
        NB8 X60QxX60Qh_2008 = arcDec_0_sysvq0asl((&(*destX60Qh_2007).r_00));
        if  (X60QxX60Qh_2008) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2007).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2007);}
        ;}
      ;
      returnLabelX60Qh_2009: ;}}
  (*X60Qlhs_62) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2010 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2010) = NIM_NIL;
      returnLabelX60Qh_2011: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_181 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2014 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2014) {
            NB8 X60QxX60Qh_2015 = arcDec_0_sysvq0asl((&(*destX60Qh_2014).r_00));
            if  (X60QxX60Qh_2015) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2014).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2014);}
            ;}
          ;
          returnLabelX60Qh_2016: ;}}
      returnLabelX60Qh_2013: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2019 = X60Qx_66.fld_1;
        {
          if  (destX60Qh_2019) {
            NB8 X60QxX60Qh_2020 = arcDec_0_sysvq0asl((&(*destX60Qh_2019).r_00));
            if  (X60QxX60Qh_2020) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2019).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2019);}
            ;}
          ;
          returnLabelX60Qh_2021: ;}}
      returnLabelX60Qh_2018: ;}}
  exc_0_sysvq0asl = X60QexitExc_181;
  return result_59;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm lessEqual_2_witlvx8bf(NF64 x1_60, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_60){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_60;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2024 = (&(*(&result_60)).fld_1);
        {
          (*destX60Qh_2024) = NIM_NIL;
          returnLabelX60Qh_2025: ;}}
      returnLabelX60Qh_2023: ;}}
  result_60.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_67 = beside_1_bes7hmm4v1(x2_60, x1_60);
  if  (X60Qx_67.fld_0) {
    result_60.fld_0 = X60Qx_67.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_182 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2028 = X60Qx_67.fld_1;
          {
            if  (destX60Qh_2028) {
              NB8 X60QxX60Qh_2029 = arcDec_0_sysvq0asl((&(*destX60Qh_2028).r_00));
              if  (X60QxX60Qh_2029) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2028).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2028);}
              ;}
            ;
            returnLabelX60Qh_2030: ;}}
        returnLabelX60Qh_2027: ;}}
    exc_0_sysvq0asl = X60QexitExc_182;
    return result_60;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = lessEqual_0_funtz6gny(X60Qx_67.fld_1, x2_60);
  if  (X60QcanRaise_0.fld_0) {
    result_60.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_183 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2033 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2033) {
              NB8 X60QxX60Qh_2034 = arcDec_0_sysvq0asl((&(*destX60Qh_2033).r_00));
              if  (X60QxX60Qh_2034) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2033).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2033);}
              ;}
            ;
            returnLabelX60Qh_2035: ;}}
        returnLabelX60Qh_2032: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2038 = X60Qx_67.fld_1;
          {
            if  (destX60Qh_2038) {
              NB8 X60QxX60Qh_2039 = arcDec_0_sysvq0asl((&(*destX60Qh_2038).r_00));
              if  (X60QxX60Qh_2039) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2038).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2038);}
              ;}
            ;
            returnLabelX60Qh_2040: ;}}
        returnLabelX60Qh_2037: ;}}
    exc_0_sysvq0asl = X60QexitExc_183;
    return result_60;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_63 = (&result_60.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2041 = (*X60Qlhs_63);
    {
      if  (destX60Qh_2041) {
        NB8 X60QxX60Qh_2042 = arcDec_0_sysvq0asl((&(*destX60Qh_2041).r_00));
        if  (X60QxX60Qh_2042) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2041).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2041);}
        ;}
      ;
      returnLabelX60Qh_2043: ;}}
  (*X60Qlhs_63) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2044 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2044) = NIM_NIL;
      returnLabelX60Qh_2045: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_184 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2048 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2048) {
            NB8 X60QxX60Qh_2049 = arcDec_0_sysvq0asl((&(*destX60Qh_2048).r_00));
            if  (X60QxX60Qh_2049) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2048).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2048);}
            ;}
          ;
          returnLabelX60Qh_2050: ;}}
      returnLabelX60Qh_2047: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2053 = X60Qx_67.fld_1;
        {
          if  (destX60Qh_2053) {
            NB8 X60QxX60Qh_2054 = arcDec_0_sysvq0asl((&(*destX60Qh_2053).r_00));
            if  (X60QxX60Qh_2054) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2053).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2053);}
            ;}
          ;
          returnLabelX60Qh_2055: ;}}
      returnLabelX60Qh_2052: ;}}
  exc_0_sysvq0asl = X60QexitExc_184;
  return result_60;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm lessEqual_3_witlvx8bf(NI64 x1_61, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_61){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_61;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2058 = (&(*(&result_61)).fld_1);
        {
          (*destX60Qh_2058) = NIM_NIL;
          returnLabelX60Qh_2059: ;}}
      returnLabelX60Qh_2057: ;}}
  result_61.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_68 = beside_2_bes7hmm4v1(x2_61, x1_61, NIM_TRUE);
  if  (X60Qx_68.fld_0) {
    result_61.fld_0 = X60Qx_68.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_185 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2062 = X60Qx_68.fld_1;
          {
            if  (destX60Qh_2062) {
              NB8 X60QxX60Qh_2063 = arcDec_0_sysvq0asl((&(*destX60Qh_2062).r_00));
              if  (X60QxX60Qh_2063) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2062).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2062);}
              ;}
            ;
            returnLabelX60Qh_2064: ;}}
        returnLabelX60Qh_2061: ;}}
    exc_0_sysvq0asl = X60QexitExc_185;
    return result_61;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = lessEqual_0_funtz6gny(X60Qx_68.fld_1, x2_61);
  if  (X60QcanRaise_0.fld_0) {
    result_61.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_186 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2067 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2067) {
              NB8 X60QxX60Qh_2068 = arcDec_0_sysvq0asl((&(*destX60Qh_2067).r_00));
              if  (X60QxX60Qh_2068) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2067).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2067);}
              ;}
            ;
            returnLabelX60Qh_2069: ;}}
        returnLabelX60Qh_2066: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2072 = X60Qx_68.fld_1;
          {
            if  (destX60Qh_2072) {
              NB8 X60QxX60Qh_2073 = arcDec_0_sysvq0asl((&(*destX60Qh_2072).r_00));
              if  (X60QxX60Qh_2073) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2072).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2072);}
              ;}
            ;
            returnLabelX60Qh_2074: ;}}
        returnLabelX60Qh_2071: ;}}
    exc_0_sysvq0asl = X60QexitExc_186;
    return result_61;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_64 = (&result_61.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2075 = (*X60Qlhs_64);
    {
      if  (destX60Qh_2075) {
        NB8 X60QxX60Qh_2076 = arcDec_0_sysvq0asl((&(*destX60Qh_2075).r_00));
        if  (X60QxX60Qh_2076) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2075).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2075);}
        ;}
      ;
      returnLabelX60Qh_2077: ;}}
  (*X60Qlhs_64) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2078 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2078) = NIM_NIL;
      returnLabelX60Qh_2079: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_187 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2082 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2082) {
            NB8 X60QxX60Qh_2083 = arcDec_0_sysvq0asl((&(*destX60Qh_2082).r_00));
            if  (X60QxX60Qh_2083) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2082).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2082);}
            ;}
          ;
          returnLabelX60Qh_2084: ;}}
      returnLabelX60Qh_2081: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2087 = X60Qx_68.fld_1;
        {
          if  (destX60Qh_2087) {
            NB8 X60QxX60Qh_2088 = arcDec_0_sysvq0asl((&(*destX60Qh_2087).r_00));
            if  (X60QxX60Qh_2088) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2087).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2087);}
            ;}
          ;
          returnLabelX60Qh_2089: ;}}
      returnLabelX60Qh_2086: ;}}
  exc_0_sysvq0asl = X60QexitExc_187;
  return result_61;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greater_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_62, NF64 x2_62){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_62;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2092 = (&(*(&result_62)).fld_1);
        {
          (*destX60Qh_2092) = NIM_NIL;
          returnLabelX60Qh_2093: ;}}
      returnLabelX60Qh_2091: ;}}
  result_62.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_69 = beside_1_bes7hmm4v1(x1_62, x2_62);
  if  (X60Qx_69.fld_0) {
    result_62.fld_0 = X60Qx_69.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_188 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2096 = X60Qx_69.fld_1;
          {
            if  (destX60Qh_2096) {
              NB8 X60QxX60Qh_2097 = arcDec_0_sysvq0asl((&(*destX60Qh_2096).r_00));
              if  (X60QxX60Qh_2097) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2096).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2096);}
              ;}
            ;
            returnLabelX60Qh_2098: ;}}
        returnLabelX60Qh_2095: ;}}
    exc_0_sysvq0asl = X60QexitExc_188;
    return result_62;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = greater_0_funtz6gny(x1_62, X60Qx_69.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_62.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_189 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2101 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2101) {
              NB8 X60QxX60Qh_2102 = arcDec_0_sysvq0asl((&(*destX60Qh_2101).r_00));
              if  (X60QxX60Qh_2102) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2101).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2101);}
              ;}
            ;
            returnLabelX60Qh_2103: ;}}
        returnLabelX60Qh_2100: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2106 = X60Qx_69.fld_1;
          {
            if  (destX60Qh_2106) {
              NB8 X60QxX60Qh_2107 = arcDec_0_sysvq0asl((&(*destX60Qh_2106).r_00));
              if  (X60QxX60Qh_2107) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2106).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2106);}
              ;}
            ;
            returnLabelX60Qh_2108: ;}}
        returnLabelX60Qh_2105: ;}}
    exc_0_sysvq0asl = X60QexitExc_189;
    return result_62;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_65 = (&result_62.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2109 = (*X60Qlhs_65);
    {
      if  (destX60Qh_2109) {
        NB8 X60QxX60Qh_2110 = arcDec_0_sysvq0asl((&(*destX60Qh_2109).r_00));
        if  (X60QxX60Qh_2110) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2109).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2109);}
        ;}
      ;
      returnLabelX60Qh_2111: ;}}
  (*X60Qlhs_65) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2112 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2112) = NIM_NIL;
      returnLabelX60Qh_2113: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_190 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2116 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2116) {
            NB8 X60QxX60Qh_2117 = arcDec_0_sysvq0asl((&(*destX60Qh_2116).r_00));
            if  (X60QxX60Qh_2117) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2116).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2116);}
            ;}
          ;
          returnLabelX60Qh_2118: ;}}
      returnLabelX60Qh_2115: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2121 = X60Qx_69.fld_1;
        {
          if  (destX60Qh_2121) {
            NB8 X60QxX60Qh_2122 = arcDec_0_sysvq0asl((&(*destX60Qh_2121).r_00));
            if  (X60QxX60Qh_2122) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2121).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2121);}
            ;}
          ;
          returnLabelX60Qh_2123: ;}}
      returnLabelX60Qh_2120: ;}}
  exc_0_sysvq0asl = X60QexitExc_190;
  return result_62;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greater_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_63, NI64 x2_63){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_63;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2126 = (&(*(&result_63)).fld_1);
        {
          (*destX60Qh_2126) = NIM_NIL;
          returnLabelX60Qh_2127: ;}}
      returnLabelX60Qh_2125: ;}}
  result_63.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_70 = beside_2_bes7hmm4v1(x1_63, x2_63, NIM_TRUE);
  if  (X60Qx_70.fld_0) {
    result_63.fld_0 = X60Qx_70.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_191 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2130 = X60Qx_70.fld_1;
          {
            if  (destX60Qh_2130) {
              NB8 X60QxX60Qh_2131 = arcDec_0_sysvq0asl((&(*destX60Qh_2130).r_00));
              if  (X60QxX60Qh_2131) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2130).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2130);}
              ;}
            ;
            returnLabelX60Qh_2132: ;}}
        returnLabelX60Qh_2129: ;}}
    exc_0_sysvq0asl = X60QexitExc_191;
    return result_63;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = greater_0_funtz6gny(x1_63, X60Qx_70.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_63.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_192 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2135 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2135) {
              NB8 X60QxX60Qh_2136 = arcDec_0_sysvq0asl((&(*destX60Qh_2135).r_00));
              if  (X60QxX60Qh_2136) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2135).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2135);}
              ;}
            ;
            returnLabelX60Qh_2137: ;}}
        returnLabelX60Qh_2134: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2140 = X60Qx_70.fld_1;
          {
            if  (destX60Qh_2140) {
              NB8 X60QxX60Qh_2141 = arcDec_0_sysvq0asl((&(*destX60Qh_2140).r_00));
              if  (X60QxX60Qh_2141) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2140).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2140);}
              ;}
            ;
            returnLabelX60Qh_2142: ;}}
        returnLabelX60Qh_2139: ;}}
    exc_0_sysvq0asl = X60QexitExc_192;
    return result_63;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_66 = (&result_63.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2143 = (*X60Qlhs_66);
    {
      if  (destX60Qh_2143) {
        NB8 X60QxX60Qh_2144 = arcDec_0_sysvq0asl((&(*destX60Qh_2143).r_00));
        if  (X60QxX60Qh_2144) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2143).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2143);}
        ;}
      ;
      returnLabelX60Qh_2145: ;}}
  (*X60Qlhs_66) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2146 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2146) = NIM_NIL;
      returnLabelX60Qh_2147: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_193 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2150 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2150) {
            NB8 X60QxX60Qh_2151 = arcDec_0_sysvq0asl((&(*destX60Qh_2150).r_00));
            if  (X60QxX60Qh_2151) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2150).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2150);}
            ;}
          ;
          returnLabelX60Qh_2152: ;}}
      returnLabelX60Qh_2149: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2155 = X60Qx_70.fld_1;
        {
          if  (destX60Qh_2155) {
            NB8 X60QxX60Qh_2156 = arcDec_0_sysvq0asl((&(*destX60Qh_2155).r_00));
            if  (X60QxX60Qh_2156) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2155).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2155);}
            ;}
          ;
          returnLabelX60Qh_2157: ;}}
      returnLabelX60Qh_2154: ;}}
  exc_0_sysvq0asl = X60QexitExc_193;
  return result_63;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greater_2_witlvx8bf(NF64 x1_64, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_64){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_64;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2160 = (&(*(&result_64)).fld_1);
        {
          (*destX60Qh_2160) = NIM_NIL;
          returnLabelX60Qh_2161: ;}}
      returnLabelX60Qh_2159: ;}}
  result_64.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_71 = beside_1_bes7hmm4v1(x2_64, x1_64);
  if  (X60Qx_71.fld_0) {
    result_64.fld_0 = X60Qx_71.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_194 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2164 = X60Qx_71.fld_1;
          {
            if  (destX60Qh_2164) {
              NB8 X60QxX60Qh_2165 = arcDec_0_sysvq0asl((&(*destX60Qh_2164).r_00));
              if  (X60QxX60Qh_2165) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2164).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2164);}
              ;}
            ;
            returnLabelX60Qh_2166: ;}}
        returnLabelX60Qh_2163: ;}}
    exc_0_sysvq0asl = X60QexitExc_194;
    return result_64;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = greater_0_funtz6gny(X60Qx_71.fld_1, x2_64);
  if  (X60QcanRaise_0.fld_0) {
    result_64.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_195 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2169 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2169) {
              NB8 X60QxX60Qh_2170 = arcDec_0_sysvq0asl((&(*destX60Qh_2169).r_00));
              if  (X60QxX60Qh_2170) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2169).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2169);}
              ;}
            ;
            returnLabelX60Qh_2171: ;}}
        returnLabelX60Qh_2168: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2174 = X60Qx_71.fld_1;
          {
            if  (destX60Qh_2174) {
              NB8 X60QxX60Qh_2175 = arcDec_0_sysvq0asl((&(*destX60Qh_2174).r_00));
              if  (X60QxX60Qh_2175) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2174).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2174);}
              ;}
            ;
            returnLabelX60Qh_2176: ;}}
        returnLabelX60Qh_2173: ;}}
    exc_0_sysvq0asl = X60QexitExc_195;
    return result_64;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_67 = (&result_64.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2177 = (*X60Qlhs_67);
    {
      if  (destX60Qh_2177) {
        NB8 X60QxX60Qh_2178 = arcDec_0_sysvq0asl((&(*destX60Qh_2177).r_00));
        if  (X60QxX60Qh_2178) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2177).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2177);}
        ;}
      ;
      returnLabelX60Qh_2179: ;}}
  (*X60Qlhs_67) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2180 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2180) = NIM_NIL;
      returnLabelX60Qh_2181: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_196 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2184 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2184) {
            NB8 X60QxX60Qh_2185 = arcDec_0_sysvq0asl((&(*destX60Qh_2184).r_00));
            if  (X60QxX60Qh_2185) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2184).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2184);}
            ;}
          ;
          returnLabelX60Qh_2186: ;}}
      returnLabelX60Qh_2183: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2189 = X60Qx_71.fld_1;
        {
          if  (destX60Qh_2189) {
            NB8 X60QxX60Qh_2190 = arcDec_0_sysvq0asl((&(*destX60Qh_2189).r_00));
            if  (X60QxX60Qh_2190) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2189).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2189);}
            ;}
          ;
          returnLabelX60Qh_2191: ;}}
      returnLabelX60Qh_2188: ;}}
  exc_0_sysvq0asl = X60QexitExc_196;
  return result_64;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greater_3_witlvx8bf(NI64 x1_65, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_65){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_65;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2194 = (&(*(&result_65)).fld_1);
        {
          (*destX60Qh_2194) = NIM_NIL;
          returnLabelX60Qh_2195: ;}}
      returnLabelX60Qh_2193: ;}}
  result_65.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_72 = beside_2_bes7hmm4v1(x2_65, x1_65, NIM_TRUE);
  if  (X60Qx_72.fld_0) {
    result_65.fld_0 = X60Qx_72.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_197 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2198 = X60Qx_72.fld_1;
          {
            if  (destX60Qh_2198) {
              NB8 X60QxX60Qh_2199 = arcDec_0_sysvq0asl((&(*destX60Qh_2198).r_00));
              if  (X60QxX60Qh_2199) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2198).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2198);}
              ;}
            ;
            returnLabelX60Qh_2200: ;}}
        returnLabelX60Qh_2197: ;}}
    exc_0_sysvq0asl = X60QexitExc_197;
    return result_65;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = greater_0_funtz6gny(X60Qx_72.fld_1, x2_65);
  if  (X60QcanRaise_0.fld_0) {
    result_65.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_198 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2203 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2203) {
              NB8 X60QxX60Qh_2204 = arcDec_0_sysvq0asl((&(*destX60Qh_2203).r_00));
              if  (X60QxX60Qh_2204) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2203).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2203);}
              ;}
            ;
            returnLabelX60Qh_2205: ;}}
        returnLabelX60Qh_2202: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2208 = X60Qx_72.fld_1;
          {
            if  (destX60Qh_2208) {
              NB8 X60QxX60Qh_2209 = arcDec_0_sysvq0asl((&(*destX60Qh_2208).r_00));
              if  (X60QxX60Qh_2209) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2208).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2208);}
              ;}
            ;
            returnLabelX60Qh_2210: ;}}
        returnLabelX60Qh_2207: ;}}
    exc_0_sysvq0asl = X60QexitExc_198;
    return result_65;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_68 = (&result_65.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2211 = (*X60Qlhs_68);
    {
      if  (destX60Qh_2211) {
        NB8 X60QxX60Qh_2212 = arcDec_0_sysvq0asl((&(*destX60Qh_2211).r_00));
        if  (X60QxX60Qh_2212) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2211).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2211);}
        ;}
      ;
      returnLabelX60Qh_2213: ;}}
  (*X60Qlhs_68) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2214 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2214) = NIM_NIL;
      returnLabelX60Qh_2215: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_199 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2218 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2218) {
            NB8 X60QxX60Qh_2219 = arcDec_0_sysvq0asl((&(*destX60Qh_2218).r_00));
            if  (X60QxX60Qh_2219) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2218).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2218);}
            ;}
          ;
          returnLabelX60Qh_2220: ;}}
      returnLabelX60Qh_2217: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2223 = X60Qx_72.fld_1;
        {
          if  (destX60Qh_2223) {
            NB8 X60QxX60Qh_2224 = arcDec_0_sysvq0asl((&(*destX60Qh_2223).r_00));
            if  (X60QxX60Qh_2224) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2223).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2223);}
            ;}
          ;
          returnLabelX60Qh_2225: ;}}
      returnLabelX60Qh_2222: ;}}
  exc_0_sysvq0asl = X60QexitExc_199;
  return result_65;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greaterEqual_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_66, NF64 x2_66){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_66;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2228 = (&(*(&result_66)).fld_1);
        {
          (*destX60Qh_2228) = NIM_NIL;
          returnLabelX60Qh_2229: ;}}
      returnLabelX60Qh_2227: ;}}
  result_66.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_73 = beside_1_bes7hmm4v1(x1_66, x2_66);
  if  (X60Qx_73.fld_0) {
    result_66.fld_0 = X60Qx_73.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_200 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2232 = X60Qx_73.fld_1;
          {
            if  (destX60Qh_2232) {
              NB8 X60QxX60Qh_2233 = arcDec_0_sysvq0asl((&(*destX60Qh_2232).r_00));
              if  (X60QxX60Qh_2233) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2232).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2232);}
              ;}
            ;
            returnLabelX60Qh_2234: ;}}
        returnLabelX60Qh_2231: ;}}
    exc_0_sysvq0asl = X60QexitExc_200;
    return result_66;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = greaterEqual_0_funtz6gny(x1_66, X60Qx_73.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_66.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_201 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2237 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2237) {
              NB8 X60QxX60Qh_2238 = arcDec_0_sysvq0asl((&(*destX60Qh_2237).r_00));
              if  (X60QxX60Qh_2238) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2237).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2237);}
              ;}
            ;
            returnLabelX60Qh_2239: ;}}
        returnLabelX60Qh_2236: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2242 = X60Qx_73.fld_1;
          {
            if  (destX60Qh_2242) {
              NB8 X60QxX60Qh_2243 = arcDec_0_sysvq0asl((&(*destX60Qh_2242).r_00));
              if  (X60QxX60Qh_2243) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2242).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2242);}
              ;}
            ;
            returnLabelX60Qh_2244: ;}}
        returnLabelX60Qh_2241: ;}}
    exc_0_sysvq0asl = X60QexitExc_201;
    return result_66;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_69 = (&result_66.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2245 = (*X60Qlhs_69);
    {
      if  (destX60Qh_2245) {
        NB8 X60QxX60Qh_2246 = arcDec_0_sysvq0asl((&(*destX60Qh_2245).r_00));
        if  (X60QxX60Qh_2246) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2245).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2245);}
        ;}
      ;
      returnLabelX60Qh_2247: ;}}
  (*X60Qlhs_69) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2248 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2248) = NIM_NIL;
      returnLabelX60Qh_2249: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_202 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2252 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2252) {
            NB8 X60QxX60Qh_2253 = arcDec_0_sysvq0asl((&(*destX60Qh_2252).r_00));
            if  (X60QxX60Qh_2253) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2252).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2252);}
            ;}
          ;
          returnLabelX60Qh_2254: ;}}
      returnLabelX60Qh_2251: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2257 = X60Qx_73.fld_1;
        {
          if  (destX60Qh_2257) {
            NB8 X60QxX60Qh_2258 = arcDec_0_sysvq0asl((&(*destX60Qh_2257).r_00));
            if  (X60QxX60Qh_2258) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2257).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2257);}
            ;}
          ;
          returnLabelX60Qh_2259: ;}}
      returnLabelX60Qh_2256: ;}}
  exc_0_sysvq0asl = X60QexitExc_202;
  return result_66;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greaterEqual_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_67, NI64 x2_67){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_67;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2262 = (&(*(&result_67)).fld_1);
        {
          (*destX60Qh_2262) = NIM_NIL;
          returnLabelX60Qh_2263: ;}}
      returnLabelX60Qh_2261: ;}}
  result_67.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_74 = beside_2_bes7hmm4v1(x1_67, x2_67, NIM_TRUE);
  if  (X60Qx_74.fld_0) {
    result_67.fld_0 = X60Qx_74.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_203 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2266 = X60Qx_74.fld_1;
          {
            if  (destX60Qh_2266) {
              NB8 X60QxX60Qh_2267 = arcDec_0_sysvq0asl((&(*destX60Qh_2266).r_00));
              if  (X60QxX60Qh_2267) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2266).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2266);}
              ;}
            ;
            returnLabelX60Qh_2268: ;}}
        returnLabelX60Qh_2265: ;}}
    exc_0_sysvq0asl = X60QexitExc_203;
    return result_67;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = greaterEqual_0_funtz6gny(x1_67, X60Qx_74.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_67.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_204 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2271 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2271) {
              NB8 X60QxX60Qh_2272 = arcDec_0_sysvq0asl((&(*destX60Qh_2271).r_00));
              if  (X60QxX60Qh_2272) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2271).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2271);}
              ;}
            ;
            returnLabelX60Qh_2273: ;}}
        returnLabelX60Qh_2270: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2276 = X60Qx_74.fld_1;
          {
            if  (destX60Qh_2276) {
              NB8 X60QxX60Qh_2277 = arcDec_0_sysvq0asl((&(*destX60Qh_2276).r_00));
              if  (X60QxX60Qh_2277) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2276).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2276);}
              ;}
            ;
            returnLabelX60Qh_2278: ;}}
        returnLabelX60Qh_2275: ;}}
    exc_0_sysvq0asl = X60QexitExc_204;
    return result_67;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_70 = (&result_67.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2279 = (*X60Qlhs_70);
    {
      if  (destX60Qh_2279) {
        NB8 X60QxX60Qh_2280 = arcDec_0_sysvq0asl((&(*destX60Qh_2279).r_00));
        if  (X60QxX60Qh_2280) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2279).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2279);}
        ;}
      ;
      returnLabelX60Qh_2281: ;}}
  (*X60Qlhs_70) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2282 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2282) = NIM_NIL;
      returnLabelX60Qh_2283: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_205 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2286 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2286) {
            NB8 X60QxX60Qh_2287 = arcDec_0_sysvq0asl((&(*destX60Qh_2286).r_00));
            if  (X60QxX60Qh_2287) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2286).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2286);}
            ;}
          ;
          returnLabelX60Qh_2288: ;}}
      returnLabelX60Qh_2285: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2291 = X60Qx_74.fld_1;
        {
          if  (destX60Qh_2291) {
            NB8 X60QxX60Qh_2292 = arcDec_0_sysvq0asl((&(*destX60Qh_2291).r_00));
            if  (X60QxX60Qh_2292) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2291).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2291);}
            ;}
          ;
          returnLabelX60Qh_2293: ;}}
      returnLabelX60Qh_2290: ;}}
  exc_0_sysvq0asl = X60QexitExc_205;
  return result_67;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greaterEqual_2_witlvx8bf(NF64 x1_68, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_68){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_68;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2296 = (&(*(&result_68)).fld_1);
        {
          (*destX60Qh_2296) = NIM_NIL;
          returnLabelX60Qh_2297: ;}}
      returnLabelX60Qh_2295: ;}}
  result_68.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_75 = beside_1_bes7hmm4v1(x2_68, x1_68);
  if  (X60Qx_75.fld_0) {
    result_68.fld_0 = X60Qx_75.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_206 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2300 = X60Qx_75.fld_1;
          {
            if  (destX60Qh_2300) {
              NB8 X60QxX60Qh_2301 = arcDec_0_sysvq0asl((&(*destX60Qh_2300).r_00));
              if  (X60QxX60Qh_2301) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2300).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2300);}
              ;}
            ;
            returnLabelX60Qh_2302: ;}}
        returnLabelX60Qh_2299: ;}}
    exc_0_sysvq0asl = X60QexitExc_206;
    return result_68;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = greaterEqual_0_funtz6gny(X60Qx_75.fld_1, x2_68);
  if  (X60QcanRaise_0.fld_0) {
    result_68.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_207 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2305 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2305) {
              NB8 X60QxX60Qh_2306 = arcDec_0_sysvq0asl((&(*destX60Qh_2305).r_00));
              if  (X60QxX60Qh_2306) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2305).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2305);}
              ;}
            ;
            returnLabelX60Qh_2307: ;}}
        returnLabelX60Qh_2304: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2310 = X60Qx_75.fld_1;
          {
            if  (destX60Qh_2310) {
              NB8 X60QxX60Qh_2311 = arcDec_0_sysvq0asl((&(*destX60Qh_2310).r_00));
              if  (X60QxX60Qh_2311) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2310).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2310);}
              ;}
            ;
            returnLabelX60Qh_2312: ;}}
        returnLabelX60Qh_2309: ;}}
    exc_0_sysvq0asl = X60QexitExc_207;
    return result_68;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_71 = (&result_68.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2313 = (*X60Qlhs_71);
    {
      if  (destX60Qh_2313) {
        NB8 X60QxX60Qh_2314 = arcDec_0_sysvq0asl((&(*destX60Qh_2313).r_00));
        if  (X60QxX60Qh_2314) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2313).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2313);}
        ;}
      ;
      returnLabelX60Qh_2315: ;}}
  (*X60Qlhs_71) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2316 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2316) = NIM_NIL;
      returnLabelX60Qh_2317: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_208 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2320 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2320) {
            NB8 X60QxX60Qh_2321 = arcDec_0_sysvq0asl((&(*destX60Qh_2320).r_00));
            if  (X60QxX60Qh_2321) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2320).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2320);}
            ;}
          ;
          returnLabelX60Qh_2322: ;}}
      returnLabelX60Qh_2319: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2325 = X60Qx_75.fld_1;
        {
          if  (destX60Qh_2325) {
            NB8 X60QxX60Qh_2326 = arcDec_0_sysvq0asl((&(*destX60Qh_2325).r_00));
            if  (X60QxX60Qh_2326) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2325).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2325);}
            ;}
          ;
          returnLabelX60Qh_2327: ;}}
      returnLabelX60Qh_2324: ;}}
  exc_0_sysvq0asl = X60QexitExc_208;
  return result_68;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greaterEqual_3_witlvx8bf(NI64 x1_69, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_69){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_69;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2330 = (&(*(&result_69)).fld_1);
        {
          (*destX60Qh_2330) = NIM_NIL;
          returnLabelX60Qh_2331: ;}}
      returnLabelX60Qh_2329: ;}}
  result_69.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_76 = beside_2_bes7hmm4v1(x2_69, x1_69, NIM_TRUE);
  if  (X60Qx_76.fld_0) {
    result_69.fld_0 = X60Qx_76.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_209 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2334 = X60Qx_76.fld_1;
          {
            if  (destX60Qh_2334) {
              NB8 X60QxX60Qh_2335 = arcDec_0_sysvq0asl((&(*destX60Qh_2334).r_00));
              if  (X60QxX60Qh_2335) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2334).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2334);}
              ;}
            ;
            returnLabelX60Qh_2336: ;}}
        returnLabelX60Qh_2333: ;}}
    exc_0_sysvq0asl = X60QexitExc_209;
    return result_69;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = greaterEqual_0_funtz6gny(X60Qx_76.fld_1, x2_69);
  if  (X60QcanRaise_0.fld_0) {
    result_69.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_210 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2339 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2339) {
              NB8 X60QxX60Qh_2340 = arcDec_0_sysvq0asl((&(*destX60Qh_2339).r_00));
              if  (X60QxX60Qh_2340) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2339).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2339);}
              ;}
            ;
            returnLabelX60Qh_2341: ;}}
        returnLabelX60Qh_2338: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2344 = X60Qx_76.fld_1;
          {
            if  (destX60Qh_2344) {
              NB8 X60QxX60Qh_2345 = arcDec_0_sysvq0asl((&(*destX60Qh_2344).r_00));
              if  (X60QxX60Qh_2345) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2344).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2344);}
              ;}
            ;
            returnLabelX60Qh_2346: ;}}
        returnLabelX60Qh_2343: ;}}
    exc_0_sysvq0asl = X60QexitExc_210;
    return result_69;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_72 = (&result_69.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2347 = (*X60Qlhs_72);
    {
      if  (destX60Qh_2347) {
        NB8 X60QxX60Qh_2348 = arcDec_0_sysvq0asl((&(*destX60Qh_2347).r_00));
        if  (X60QxX60Qh_2348) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2347).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2347);}
        ;}
      ;
      returnLabelX60Qh_2349: ;}}
  (*X60Qlhs_72) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2350 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2350) = NIM_NIL;
      returnLabelX60Qh_2351: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_211 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2354 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2354) {
            NB8 X60QxX60Qh_2355 = arcDec_0_sysvq0asl((&(*destX60Qh_2354).r_00));
            if  (X60QxX60Qh_2355) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2354).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2354);}
            ;}
          ;
          returnLabelX60Qh_2356: ;}}
      returnLabelX60Qh_2353: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2359 = X60Qx_76.fld_1;
        {
          if  (destX60Qh_2359) {
            NB8 X60QxX60Qh_2360 = arcDec_0_sysvq0asl((&(*destX60Qh_2359).r_00));
            if  (X60QxX60Qh_2360) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2359).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2359);}
            ;}
          ;
          returnLabelX60Qh_2361: ;}}
      returnLabelX60Qh_2358: ;}}
  exc_0_sysvq0asl = X60QexitExc_211;
  return result_69;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logicalAnd_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_70, NB8 x2_70){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_70;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2364 = (&(*(&result_70)).fld_1);
        {
          (*destX60Qh_2364) = NIM_NIL;
          returnLabelX60Qh_2365: ;}}
      returnLabelX60Qh_2363: ;}}
  result_70.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_77 = beside_3_bes7hmm4v1(x1_70, x2_70);
  if  (X60Qx_77.fld_0) {
    result_70.fld_0 = X60Qx_77.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_212 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2368 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_2368) {
              NB8 X60QxX60Qh_2369 = arcDec_0_sysvq0asl((&(*destX60Qh_2368).r_00));
              if  (X60QxX60Qh_2369) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2368).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2368);}
              ;}
            ;
            returnLabelX60Qh_2370: ;}}
        returnLabelX60Qh_2367: ;}}
    exc_0_sysvq0asl = X60QexitExc_212;
    return result_70;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logicalAnd_0_funtz6gny(x1_70, X60Qx_77.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_70.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_213 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2373 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2373) {
              NB8 X60QxX60Qh_2374 = arcDec_0_sysvq0asl((&(*destX60Qh_2373).r_00));
              if  (X60QxX60Qh_2374) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2373).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2373);}
              ;}
            ;
            returnLabelX60Qh_2375: ;}}
        returnLabelX60Qh_2372: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2378 = X60Qx_77.fld_1;
          {
            if  (destX60Qh_2378) {
              NB8 X60QxX60Qh_2379 = arcDec_0_sysvq0asl((&(*destX60Qh_2378).r_00));
              if  (X60QxX60Qh_2379) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2378).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2378);}
              ;}
            ;
            returnLabelX60Qh_2380: ;}}
        returnLabelX60Qh_2377: ;}}
    exc_0_sysvq0asl = X60QexitExc_213;
    return result_70;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_73 = (&result_70.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2381 = (*X60Qlhs_73);
    {
      if  (destX60Qh_2381) {
        NB8 X60QxX60Qh_2382 = arcDec_0_sysvq0asl((&(*destX60Qh_2381).r_00));
        if  (X60QxX60Qh_2382) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2381).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2381);}
        ;}
      ;
      returnLabelX60Qh_2383: ;}}
  (*X60Qlhs_73) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2384 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2384) = NIM_NIL;
      returnLabelX60Qh_2385: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_214 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2388 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2388) {
            NB8 X60QxX60Qh_2389 = arcDec_0_sysvq0asl((&(*destX60Qh_2388).r_00));
            if  (X60QxX60Qh_2389) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2388).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2388);}
            ;}
          ;
          returnLabelX60Qh_2390: ;}}
      returnLabelX60Qh_2387: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2393 = X60Qx_77.fld_1;
        {
          if  (destX60Qh_2393) {
            NB8 X60QxX60Qh_2394 = arcDec_0_sysvq0asl((&(*destX60Qh_2393).r_00));
            if  (X60QxX60Qh_2394) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2393).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2393);}
            ;}
          ;
          returnLabelX60Qh_2395: ;}}
      returnLabelX60Qh_2392: ;}}
  exc_0_sysvq0asl = X60QexitExc_214;
  return result_70;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logicalAnd_1_witlvx8bf(NB8 x1_71, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_71){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_71;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2398 = (&(*(&result_71)).fld_1);
        {
          (*destX60Qh_2398) = NIM_NIL;
          returnLabelX60Qh_2399: ;}}
      returnLabelX60Qh_2397: ;}}
  result_71.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_78 = beside_3_bes7hmm4v1(x2_71, x1_71);
  if  (X60Qx_78.fld_0) {
    result_71.fld_0 = X60Qx_78.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_215 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2402 = X60Qx_78.fld_1;
          {
            if  (destX60Qh_2402) {
              NB8 X60QxX60Qh_2403 = arcDec_0_sysvq0asl((&(*destX60Qh_2402).r_00));
              if  (X60QxX60Qh_2403) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2402).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2402);}
              ;}
            ;
            returnLabelX60Qh_2404: ;}}
        returnLabelX60Qh_2401: ;}}
    exc_0_sysvq0asl = X60QexitExc_215;
    return result_71;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logicalAnd_0_funtz6gny(X60Qx_78.fld_1, x2_71);
  if  (X60QcanRaise_0.fld_0) {
    result_71.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_216 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2407 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2407) {
              NB8 X60QxX60Qh_2408 = arcDec_0_sysvq0asl((&(*destX60Qh_2407).r_00));
              if  (X60QxX60Qh_2408) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2407).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2407);}
              ;}
            ;
            returnLabelX60Qh_2409: ;}}
        returnLabelX60Qh_2406: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2412 = X60Qx_78.fld_1;
          {
            if  (destX60Qh_2412) {
              NB8 X60QxX60Qh_2413 = arcDec_0_sysvq0asl((&(*destX60Qh_2412).r_00));
              if  (X60QxX60Qh_2413) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2412).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2412);}
              ;}
            ;
            returnLabelX60Qh_2414: ;}}
        returnLabelX60Qh_2411: ;}}
    exc_0_sysvq0asl = X60QexitExc_216;
    return result_71;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_74 = (&result_71.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2415 = (*X60Qlhs_74);
    {
      if  (destX60Qh_2415) {
        NB8 X60QxX60Qh_2416 = arcDec_0_sysvq0asl((&(*destX60Qh_2415).r_00));
        if  (X60QxX60Qh_2416) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2415).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2415);}
        ;}
      ;
      returnLabelX60Qh_2417: ;}}
  (*X60Qlhs_74) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2418 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2418) = NIM_NIL;
      returnLabelX60Qh_2419: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_217 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2422 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2422) {
            NB8 X60QxX60Qh_2423 = arcDec_0_sysvq0asl((&(*destX60Qh_2422).r_00));
            if  (X60QxX60Qh_2423) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2422).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2422);}
            ;}
          ;
          returnLabelX60Qh_2424: ;}}
      returnLabelX60Qh_2421: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2427 = X60Qx_78.fld_1;
        {
          if  (destX60Qh_2427) {
            NB8 X60QxX60Qh_2428 = arcDec_0_sysvq0asl((&(*destX60Qh_2427).r_00));
            if  (X60QxX60Qh_2428) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2427).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2427);}
            ;}
          ;
          returnLabelX60Qh_2429: ;}}
      returnLabelX60Qh_2426: ;}}
  exc_0_sysvq0asl = X60QexitExc_217;
  return result_71;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logicalOr_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_72, NB8 x2_72){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_72;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2432 = (&(*(&result_72)).fld_1);
        {
          (*destX60Qh_2432) = NIM_NIL;
          returnLabelX60Qh_2433: ;}}
      returnLabelX60Qh_2431: ;}}
  result_72.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_79 = beside_3_bes7hmm4v1(x1_72, x2_72);
  if  (X60Qx_79.fld_0) {
    result_72.fld_0 = X60Qx_79.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_218 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2436 = X60Qx_79.fld_1;
          {
            if  (destX60Qh_2436) {
              NB8 X60QxX60Qh_2437 = arcDec_0_sysvq0asl((&(*destX60Qh_2436).r_00));
              if  (X60QxX60Qh_2437) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2436).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2436);}
              ;}
            ;
            returnLabelX60Qh_2438: ;}}
        returnLabelX60Qh_2435: ;}}
    exc_0_sysvq0asl = X60QexitExc_218;
    return result_72;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logicalOr_0_funtz6gny(x1_72, X60Qx_79.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_72.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_219 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2441 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2441) {
              NB8 X60QxX60Qh_2442 = arcDec_0_sysvq0asl((&(*destX60Qh_2441).r_00));
              if  (X60QxX60Qh_2442) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2441).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2441);}
              ;}
            ;
            returnLabelX60Qh_2443: ;}}
        returnLabelX60Qh_2440: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2446 = X60Qx_79.fld_1;
          {
            if  (destX60Qh_2446) {
              NB8 X60QxX60Qh_2447 = arcDec_0_sysvq0asl((&(*destX60Qh_2446).r_00));
              if  (X60QxX60Qh_2447) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2446).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2446);}
              ;}
            ;
            returnLabelX60Qh_2448: ;}}
        returnLabelX60Qh_2445: ;}}
    exc_0_sysvq0asl = X60QexitExc_219;
    return result_72;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_75 = (&result_72.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2449 = (*X60Qlhs_75);
    {
      if  (destX60Qh_2449) {
        NB8 X60QxX60Qh_2450 = arcDec_0_sysvq0asl((&(*destX60Qh_2449).r_00));
        if  (X60QxX60Qh_2450) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2449).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2449);}
        ;}
      ;
      returnLabelX60Qh_2451: ;}}
  (*X60Qlhs_75) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2452 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2452) = NIM_NIL;
      returnLabelX60Qh_2453: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_220 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2456 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2461 = X60Qx_79.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_220;
  return result_72;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logicalOr_1_witlvx8bf(NB8 x1_73, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_73){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_73;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2466 = (&(*(&result_73)).fld_1);
        {
          (*destX60Qh_2466) = NIM_NIL;
          returnLabelX60Qh_2467: ;}}
      returnLabelX60Qh_2465: ;}}
  result_73.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_80 = beside_3_bes7hmm4v1(x2_73, x1_73);
  if  (X60Qx_80.fld_0) {
    result_73.fld_0 = X60Qx_80.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_221 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2470 = X60Qx_80.fld_1;
          {
            if  (destX60Qh_2470) {
              NB8 X60QxX60Qh_2471 = arcDec_0_sysvq0asl((&(*destX60Qh_2470).r_00));
              if  (X60QxX60Qh_2471) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2470).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2470);}
              ;}
            ;
            returnLabelX60Qh_2472: ;}}
        returnLabelX60Qh_2469: ;}}
    exc_0_sysvq0asl = X60QexitExc_221;
    return result_73;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logicalOr_0_funtz6gny(X60Qx_80.fld_1, x2_73);
  if  (X60QcanRaise_0.fld_0) {
    result_73.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_222 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2475 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2475) {
              NB8 X60QxX60Qh_2476 = arcDec_0_sysvq0asl((&(*destX60Qh_2475).r_00));
              if  (X60QxX60Qh_2476) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2475).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2475);}
              ;}
            ;
            returnLabelX60Qh_2477: ;}}
        returnLabelX60Qh_2474: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2480 = X60Qx_80.fld_1;
          {
            if  (destX60Qh_2480) {
              NB8 X60QxX60Qh_2481 = arcDec_0_sysvq0asl((&(*destX60Qh_2480).r_00));
              if  (X60QxX60Qh_2481) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2480).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2480);}
              ;}
            ;
            returnLabelX60Qh_2482: ;}}
        returnLabelX60Qh_2479: ;}}
    exc_0_sysvq0asl = X60QexitExc_222;
    return result_73;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_76 = (&result_73.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2483 = (*X60Qlhs_76);
    {
      if  (destX60Qh_2483) {
        NB8 X60QxX60Qh_2484 = arcDec_0_sysvq0asl((&(*destX60Qh_2483).r_00));
        if  (X60QxX60Qh_2484) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2483).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2483);}
        ;}
      ;
      returnLabelX60Qh_2485: ;}}
  (*X60Qlhs_76) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2486 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2486) = NIM_NIL;
      returnLabelX60Qh_2487: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_223 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2490 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2495 = X60Qx_80.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_223;
  return result_73;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logicalXor_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_74, NB8 x2_74){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_74;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2500 = (&(*(&result_74)).fld_1);
        {
          (*destX60Qh_2500) = NIM_NIL;
          returnLabelX60Qh_2501: ;}}
      returnLabelX60Qh_2499: ;}}
  result_74.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_81 = beside_3_bes7hmm4v1(x1_74, x2_74);
  if  (X60Qx_81.fld_0) {
    result_74.fld_0 = X60Qx_81.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_224 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2504 = X60Qx_81.fld_1;
          {
            if  (destX60Qh_2504) {
              NB8 X60QxX60Qh_2505 = arcDec_0_sysvq0asl((&(*destX60Qh_2504).r_00));
              if  (X60QxX60Qh_2505) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2504).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2504);}
              ;}
            ;
            returnLabelX60Qh_2506: ;}}
        returnLabelX60Qh_2503: ;}}
    exc_0_sysvq0asl = X60QexitExc_224;
    return result_74;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logicalXor_0_funtz6gny(x1_74, X60Qx_81.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_74.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_225 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2509 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2509) {
              NB8 X60QxX60Qh_2510 = arcDec_0_sysvq0asl((&(*destX60Qh_2509).r_00));
              if  (X60QxX60Qh_2510) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2509).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2509);}
              ;}
            ;
            returnLabelX60Qh_2511: ;}}
        returnLabelX60Qh_2508: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2514 = X60Qx_81.fld_1;
          {
            if  (destX60Qh_2514) {
              NB8 X60QxX60Qh_2515 = arcDec_0_sysvq0asl((&(*destX60Qh_2514).r_00));
              if  (X60QxX60Qh_2515) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2514).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2514);}
              ;}
            ;
            returnLabelX60Qh_2516: ;}}
        returnLabelX60Qh_2513: ;}}
    exc_0_sysvq0asl = X60QexitExc_225;
    return result_74;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_77 = (&result_74.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2517 = (*X60Qlhs_77);
    {
      if  (destX60Qh_2517) {
        NB8 X60QxX60Qh_2518 = arcDec_0_sysvq0asl((&(*destX60Qh_2517).r_00));
        if  (X60QxX60Qh_2518) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2517).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2517);}
        ;}
      ;
      returnLabelX60Qh_2519: ;}}
  (*X60Qlhs_77) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2520 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2520) = NIM_NIL;
      returnLabelX60Qh_2521: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_226 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2524 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2529 = X60Qx_81.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_226;
  return result_74;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logicalXor_1_witlvx8bf(NB8 x1_75, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_75){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_75;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2534 = (&(*(&result_75)).fld_1);
        {
          (*destX60Qh_2534) = NIM_NIL;
          returnLabelX60Qh_2535: ;}}
      returnLabelX60Qh_2533: ;}}
  result_75.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_82 = beside_3_bes7hmm4v1(x2_75, x1_75);
  if  (X60Qx_82.fld_0) {
    result_75.fld_0 = X60Qx_82.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_227 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2538 = X60Qx_82.fld_1;
          {
            if  (destX60Qh_2538) {
              NB8 X60QxX60Qh_2539 = arcDec_0_sysvq0asl((&(*destX60Qh_2538).r_00));
              if  (X60QxX60Qh_2539) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2538).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2538);}
              ;}
            ;
            returnLabelX60Qh_2540: ;}}
        returnLabelX60Qh_2537: ;}}
    exc_0_sysvq0asl = X60QexitExc_227;
    return result_75;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logicalXor_0_funtz6gny(X60Qx_82.fld_1, x2_75);
  if  (X60QcanRaise_0.fld_0) {
    result_75.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_228 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2543 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2543) {
              NB8 X60QxX60Qh_2544 = arcDec_0_sysvq0asl((&(*destX60Qh_2543).r_00));
              if  (X60QxX60Qh_2544) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2543).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2543);}
              ;}
            ;
            returnLabelX60Qh_2545: ;}}
        returnLabelX60Qh_2542: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2548 = X60Qx_82.fld_1;
          {
            if  (destX60Qh_2548) {
              NB8 X60QxX60Qh_2549 = arcDec_0_sysvq0asl((&(*destX60Qh_2548).r_00));
              if  (X60QxX60Qh_2549) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2548).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2548);}
              ;}
            ;
            returnLabelX60Qh_2550: ;}}
        returnLabelX60Qh_2547: ;}}
    exc_0_sysvq0asl = X60QexitExc_228;
    return result_75;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_78 = (&result_75.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2551 = (*X60Qlhs_78);
    {
      if  (destX60Qh_2551) {
        NB8 X60QxX60Qh_2552 = arcDec_0_sysvq0asl((&(*destX60Qh_2551).r_00));
        if  (X60QxX60Qh_2552) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2551).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2551);}
        ;}
      ;
      returnLabelX60Qh_2553: ;}}
  (*X60Qlhs_78) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2554 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2554) = NIM_NIL;
      returnLabelX60Qh_2555: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_229 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2558 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2563 = X60Qx_82.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_229;
  return result_75;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseAnd_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_76, NI64 x2_76){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_76;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2568 = (&(*(&result_76)).fld_1);
        {
          (*destX60Qh_2568) = NIM_NIL;
          returnLabelX60Qh_2569: ;}}
      returnLabelX60Qh_2567: ;}}
  result_76.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_83 = beside_2_bes7hmm4v1(x1_76, x2_76, NIM_FALSE);
  if  (X60Qx_83.fld_0) {
    result_76.fld_0 = X60Qx_83.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_230 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2572 = X60Qx_83.fld_1;
          {
            if  (destX60Qh_2572) {
              NB8 X60QxX60Qh_2573 = arcDec_0_sysvq0asl((&(*destX60Qh_2572).r_00));
              if  (X60QxX60Qh_2573) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2572).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2572);}
              ;}
            ;
            returnLabelX60Qh_2574: ;}}
        returnLabelX60Qh_2571: ;}}
    exc_0_sysvq0asl = X60QexitExc_230;
    return result_76;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseAnd_0_funtz6gny(x1_76, X60Qx_83.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_76.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_231 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2577 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2577) {
              NB8 X60QxX60Qh_2578 = arcDec_0_sysvq0asl((&(*destX60Qh_2577).r_00));
              if  (X60QxX60Qh_2578) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2577).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2577);}
              ;}
            ;
            returnLabelX60Qh_2579: ;}}
        returnLabelX60Qh_2576: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2582 = X60Qx_83.fld_1;
          {
            if  (destX60Qh_2582) {
              NB8 X60QxX60Qh_2583 = arcDec_0_sysvq0asl((&(*destX60Qh_2582).r_00));
              if  (X60QxX60Qh_2583) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2582).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2582);}
              ;}
            ;
            returnLabelX60Qh_2584: ;}}
        returnLabelX60Qh_2581: ;}}
    exc_0_sysvq0asl = X60QexitExc_231;
    return result_76;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_79 = (&result_76.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2585 = (*X60Qlhs_79);
    {
      if  (destX60Qh_2585) {
        NB8 X60QxX60Qh_2586 = arcDec_0_sysvq0asl((&(*destX60Qh_2585).r_00));
        if  (X60QxX60Qh_2586) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2585).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2585);}
        ;}
      ;
      returnLabelX60Qh_2587: ;}}
  (*X60Qlhs_79) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2588 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2588) = NIM_NIL;
      returnLabelX60Qh_2589: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_232 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2592 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2597 = X60Qx_83.fld_1;
        {
          if  (destX60Qh_2597) {
            NB8 X60QxX60Qh_2598 = arcDec_0_sysvq0asl((&(*destX60Qh_2597).r_00));
            if  (X60QxX60Qh_2598) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2597).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2597);}
            ;}
          ;
          returnLabelX60Qh_2599: ;}}
      returnLabelX60Qh_2596: ;}}
  exc_0_sysvq0asl = X60QexitExc_232;
  return result_76;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseAnd_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_77, NB8 x2_77){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_77;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2602 = (&(*(&result_77)).fld_1);
        {
          (*destX60Qh_2602) = NIM_NIL;
          returnLabelX60Qh_2603: ;}}
      returnLabelX60Qh_2601: ;}}
  result_77.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_84 = beside_3_bes7hmm4v1(x1_77, x2_77);
  if  (X60Qx_84.fld_0) {
    result_77.fld_0 = X60Qx_84.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_233 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2606 = X60Qx_84.fld_1;
          {
            if  (destX60Qh_2606) {
              NB8 X60QxX60Qh_2607 = arcDec_0_sysvq0asl((&(*destX60Qh_2606).r_00));
              if  (X60QxX60Qh_2607) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2606).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2606);}
              ;}
            ;
            returnLabelX60Qh_2608: ;}}
        returnLabelX60Qh_2605: ;}}
    exc_0_sysvq0asl = X60QexitExc_233;
    return result_77;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseAnd_0_funtz6gny(x1_77, X60Qx_84.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_77.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_234 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2611 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2616 = X60Qx_84.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_234;
    return result_77;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_80 = (&result_77.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2619 = (*X60Qlhs_80);
    {
      if  (destX60Qh_2619) {
        NB8 X60QxX60Qh_2620 = arcDec_0_sysvq0asl((&(*destX60Qh_2619).r_00));
        if  (X60QxX60Qh_2620) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2619).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2619);}
        ;}
      ;
      returnLabelX60Qh_2621: ;}}
  (*X60Qlhs_80) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2622 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2622) = NIM_NIL;
      returnLabelX60Qh_2623: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_235 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2626 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2626) {
            NB8 X60QxX60Qh_2627 = arcDec_0_sysvq0asl((&(*destX60Qh_2626).r_00));
            if  (X60QxX60Qh_2627) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2626).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2626);}
            ;}
          ;
          returnLabelX60Qh_2628: ;}}
      returnLabelX60Qh_2625: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2631 = X60Qx_84.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_235;
  return result_77;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseAnd_2_witlvx8bf(NI64 x1_78, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_78){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_78;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2636 = (&(*(&result_78)).fld_1);
        {
          (*destX60Qh_2636) = NIM_NIL;
          returnLabelX60Qh_2637: ;}}
      returnLabelX60Qh_2635: ;}}
  result_78.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_85 = beside_2_bes7hmm4v1(x2_78, x1_78, NIM_FALSE);
  if  (X60Qx_85.fld_0) {
    result_78.fld_0 = X60Qx_85.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_236 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2640 = X60Qx_85.fld_1;
          {
            if  (destX60Qh_2640) {
              NB8 X60QxX60Qh_2641 = arcDec_0_sysvq0asl((&(*destX60Qh_2640).r_00));
              if  (X60QxX60Qh_2641) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2640).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2640);}
              ;}
            ;
            returnLabelX60Qh_2642: ;}}
        returnLabelX60Qh_2639: ;}}
    exc_0_sysvq0asl = X60QexitExc_236;
    return result_78;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseAnd_0_funtz6gny(X60Qx_85.fld_1, x2_78);
  if  (X60QcanRaise_0.fld_0) {
    result_78.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_237 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2645 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2650 = X60Qx_85.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_237;
    return result_78;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_81 = (&result_78.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2653 = (*X60Qlhs_81);
    {
      if  (destX60Qh_2653) {
        NB8 X60QxX60Qh_2654 = arcDec_0_sysvq0asl((&(*destX60Qh_2653).r_00));
        if  (X60QxX60Qh_2654) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2653).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2653);}
        ;}
      ;
      returnLabelX60Qh_2655: ;}}
  (*X60Qlhs_81) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2656 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2656) = NIM_NIL;
      returnLabelX60Qh_2657: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_238 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2660 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2660) {
            NB8 X60QxX60Qh_2661 = arcDec_0_sysvq0asl((&(*destX60Qh_2660).r_00));
            if  (X60QxX60Qh_2661) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2660).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2660);}
            ;}
          ;
          returnLabelX60Qh_2662: ;}}
      returnLabelX60Qh_2659: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2665 = X60Qx_85.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_238;
  return result_78;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseAnd_3_witlvx8bf(NB8 x1_79, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_79){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_79;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2670 = (&(*(&result_79)).fld_1);
        {
          (*destX60Qh_2670) = NIM_NIL;
          returnLabelX60Qh_2671: ;}}
      returnLabelX60Qh_2669: ;}}
  result_79.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_86 = beside_3_bes7hmm4v1(x2_79, x1_79);
  if  (X60Qx_86.fld_0) {
    result_79.fld_0 = X60Qx_86.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_239 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2674 = X60Qx_86.fld_1;
          {
            if  (destX60Qh_2674) {
              NB8 X60QxX60Qh_2675 = arcDec_0_sysvq0asl((&(*destX60Qh_2674).r_00));
              if  (X60QxX60Qh_2675) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2674).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2674);}
              ;}
            ;
            returnLabelX60Qh_2676: ;}}
        returnLabelX60Qh_2673: ;}}
    exc_0_sysvq0asl = X60QexitExc_239;
    return result_79;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseAnd_0_funtz6gny(X60Qx_86.fld_1, x2_79);
  if  (X60QcanRaise_0.fld_0) {
    result_79.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_240 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2679 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2684 = X60Qx_86.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_240;
    return result_79;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_82 = (&result_79.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2687 = (*X60Qlhs_82);
    {
      if  (destX60Qh_2687) {
        NB8 X60QxX60Qh_2688 = arcDec_0_sysvq0asl((&(*destX60Qh_2687).r_00));
        if  (X60QxX60Qh_2688) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2687).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2687);}
        ;}
      ;
      returnLabelX60Qh_2689: ;}}
  (*X60Qlhs_82) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2690 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2690) = NIM_NIL;
      returnLabelX60Qh_2691: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_241 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2694 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2694) {
            NB8 X60QxX60Qh_2695 = arcDec_0_sysvq0asl((&(*destX60Qh_2694).r_00));
            if  (X60QxX60Qh_2695) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2694).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2694);}
            ;}
          ;
          returnLabelX60Qh_2696: ;}}
      returnLabelX60Qh_2693: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2699 = X60Qx_86.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_241;
  return result_79;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseOr_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_80, NI64 x2_80){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_80;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2704 = (&(*(&result_80)).fld_1);
        {
          (*destX60Qh_2704) = NIM_NIL;
          returnLabelX60Qh_2705: ;}}
      returnLabelX60Qh_2703: ;}}
  result_80.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_87 = beside_2_bes7hmm4v1(x1_80, x2_80, NIM_FALSE);
  if  (X60Qx_87.fld_0) {
    result_80.fld_0 = X60Qx_87.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_242 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2708 = X60Qx_87.fld_1;
          {
            if  (destX60Qh_2708) {
              NB8 X60QxX60Qh_2709 = arcDec_0_sysvq0asl((&(*destX60Qh_2708).r_00));
              if  (X60QxX60Qh_2709) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2708).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2708);}
              ;}
            ;
            returnLabelX60Qh_2710: ;}}
        returnLabelX60Qh_2707: ;}}
    exc_0_sysvq0asl = X60QexitExc_242;
    return result_80;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseOr_0_funtz6gny(x1_80, X60Qx_87.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_80.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_243 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2713 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2718 = X60Qx_87.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_243;
    return result_80;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_83 = (&result_80.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2721 = (*X60Qlhs_83);
    {
      if  (destX60Qh_2721) {
        NB8 X60QxX60Qh_2722 = arcDec_0_sysvq0asl((&(*destX60Qh_2721).r_00));
        if  (X60QxX60Qh_2722) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2721).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2721);}
        ;}
      ;
      returnLabelX60Qh_2723: ;}}
  (*X60Qlhs_83) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2724 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2724) = NIM_NIL;
      returnLabelX60Qh_2725: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_244 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2728 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2728) {
            NB8 X60QxX60Qh_2729 = arcDec_0_sysvq0asl((&(*destX60Qh_2728).r_00));
            if  (X60QxX60Qh_2729) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2728).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2728);}
            ;}
          ;
          returnLabelX60Qh_2730: ;}}
      returnLabelX60Qh_2727: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2733 = X60Qx_87.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_244;
  return result_80;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseOr_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_81, NB8 x2_81){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_81;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2738 = (&(*(&result_81)).fld_1);
        {
          (*destX60Qh_2738) = NIM_NIL;
          returnLabelX60Qh_2739: ;}}
      returnLabelX60Qh_2737: ;}}
  result_81.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_88 = beside_3_bes7hmm4v1(x1_81, x2_81);
  if  (X60Qx_88.fld_0) {
    result_81.fld_0 = X60Qx_88.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_245 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2742 = X60Qx_88.fld_1;
          {
            if  (destX60Qh_2742) {
              NB8 X60QxX60Qh_2743 = arcDec_0_sysvq0asl((&(*destX60Qh_2742).r_00));
              if  (X60QxX60Qh_2743) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2742).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2742);}
              ;}
            ;
            returnLabelX60Qh_2744: ;}}
        returnLabelX60Qh_2741: ;}}
    exc_0_sysvq0asl = X60QexitExc_245;
    return result_81;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseOr_0_funtz6gny(x1_81, X60Qx_88.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_81.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_246 = exc_0_sysvq0asl;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2752 = X60Qx_88.fld_1;
          {
            if  (destX60Qh_2752) {
              NB8 X60QxX60Qh_2753 = arcDec_0_sysvq0asl((&(*destX60Qh_2752).r_00));
              if  (X60QxX60Qh_2753) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2752).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2752);}
              ;}
            ;
            returnLabelX60Qh_2754: ;}}
        returnLabelX60Qh_2751: ;}}
    exc_0_sysvq0asl = X60QexitExc_246;
    return result_81;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_84 = (&result_81.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2755 = (*X60Qlhs_84);
    {
      if  (destX60Qh_2755) {
        NB8 X60QxX60Qh_2756 = arcDec_0_sysvq0asl((&(*destX60Qh_2755).r_00));
        if  (X60QxX60Qh_2756) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2755).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2755);}
        ;}
      ;
      returnLabelX60Qh_2757: ;}}
  (*X60Qlhs_84) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2758 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2758) = NIM_NIL;
      returnLabelX60Qh_2759: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_247 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2762 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2762) {
            NB8 X60QxX60Qh_2763 = arcDec_0_sysvq0asl((&(*destX60Qh_2762).r_00));
            if  (X60QxX60Qh_2763) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2762).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2762);}
            ;}
          ;
          returnLabelX60Qh_2764: ;}}
      returnLabelX60Qh_2761: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2767 = X60Qx_88.fld_1;
        {
          if  (destX60Qh_2767) {
            NB8 X60QxX60Qh_2768 = arcDec_0_sysvq0asl((&(*destX60Qh_2767).r_00));
            if  (X60QxX60Qh_2768) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2767).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2767);}
            ;}
          ;
          returnLabelX60Qh_2769: ;}}
      returnLabelX60Qh_2766: ;}}
  exc_0_sysvq0asl = X60QexitExc_247;
  return result_81;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseOr_2_witlvx8bf(NI64 x1_82, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_82){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_82;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2772 = (&(*(&result_82)).fld_1);
        {
          (*destX60Qh_2772) = NIM_NIL;
          returnLabelX60Qh_2773: ;}}
      returnLabelX60Qh_2771: ;}}
  result_82.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_89 = beside_2_bes7hmm4v1(x2_82, x1_82, NIM_FALSE);
  if  (X60Qx_89.fld_0) {
    result_82.fld_0 = X60Qx_89.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_248 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2776 = X60Qx_89.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_248;
    return result_82;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseOr_0_funtz6gny(X60Qx_89.fld_1, x2_82);
  if  (X60QcanRaise_0.fld_0) {
    result_82.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_249 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2781 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2781) {
              NB8 X60QxX60Qh_2782 = arcDec_0_sysvq0asl((&(*destX60Qh_2781).r_00));
              if  (X60QxX60Qh_2782) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2781).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2781);}
              ;}
            ;
            returnLabelX60Qh_2783: ;}}
        returnLabelX60Qh_2780: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2786 = X60Qx_89.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_249;
    return result_82;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_85 = (&result_82.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2789 = (*X60Qlhs_85);
    {
      if  (destX60Qh_2789) {
        NB8 X60QxX60Qh_2790 = arcDec_0_sysvq0asl((&(*destX60Qh_2789).r_00));
        if  (X60QxX60Qh_2790) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2789).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2789);}
        ;}
      ;
      returnLabelX60Qh_2791: ;}}
  (*X60Qlhs_85) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2792 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2792) = NIM_NIL;
      returnLabelX60Qh_2793: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_250 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2796 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2796) {
            NB8 X60QxX60Qh_2797 = arcDec_0_sysvq0asl((&(*destX60Qh_2796).r_00));
            if  (X60QxX60Qh_2797) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2796).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2796);}
            ;}
          ;
          returnLabelX60Qh_2798: ;}}
      returnLabelX60Qh_2795: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2801 = X60Qx_89.fld_1;
        {
          if  (destX60Qh_2801) {
            NB8 X60QxX60Qh_2802 = arcDec_0_sysvq0asl((&(*destX60Qh_2801).r_00));
            if  (X60QxX60Qh_2802) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2801).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2801);}
            ;}
          ;
          returnLabelX60Qh_2803: ;}}
      returnLabelX60Qh_2800: ;}}
  exc_0_sysvq0asl = X60QexitExc_250;
  return result_82;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseOr_3_witlvx8bf(NB8 x1_83, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_83){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_83;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2806 = (&(*(&result_83)).fld_1);
        {
          (*destX60Qh_2806) = NIM_NIL;
          returnLabelX60Qh_2807: ;}}
      returnLabelX60Qh_2805: ;}}
  result_83.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_90 = beside_3_bes7hmm4v1(x2_83, x1_83);
  if  (X60Qx_90.fld_0) {
    result_83.fld_0 = X60Qx_90.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_251 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2810 = X60Qx_90.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_251;
    return result_83;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseOr_0_funtz6gny(X60Qx_90.fld_1, x2_83);
  if  (X60QcanRaise_0.fld_0) {
    result_83.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_252 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2815 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2815) {
              NB8 X60QxX60Qh_2816 = arcDec_0_sysvq0asl((&(*destX60Qh_2815).r_00));
              if  (X60QxX60Qh_2816) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2815).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2815);}
              ;}
            ;
            returnLabelX60Qh_2817: ;}}
        returnLabelX60Qh_2814: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2820 = X60Qx_90.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_252;
    return result_83;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_86 = (&result_83.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2823 = (*X60Qlhs_86);
    {
      if  (destX60Qh_2823) {
        NB8 X60QxX60Qh_2824 = arcDec_0_sysvq0asl((&(*destX60Qh_2823).r_00));
        if  (X60QxX60Qh_2824) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2823).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2823);}
        ;}
      ;
      returnLabelX60Qh_2825: ;}}
  (*X60Qlhs_86) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2826 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2826) = NIM_NIL;
      returnLabelX60Qh_2827: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_253 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2830 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2830) {
            NB8 X60QxX60Qh_2831 = arcDec_0_sysvq0asl((&(*destX60Qh_2830).r_00));
            if  (X60QxX60Qh_2831) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2830).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2830);}
            ;}
          ;
          returnLabelX60Qh_2832: ;}}
      returnLabelX60Qh_2829: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2835 = X60Qx_90.fld_1;
        {
          if  (destX60Qh_2835) {
            NB8 X60QxX60Qh_2836 = arcDec_0_sysvq0asl((&(*destX60Qh_2835).r_00));
            if  (X60QxX60Qh_2836) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2835).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2835);}
            ;}
          ;
          returnLabelX60Qh_2837: ;}}
      returnLabelX60Qh_2834: ;}}
  exc_0_sysvq0asl = X60QexitExc_253;
  return result_83;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseXor_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_84, NI64 x2_84){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_84;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2840 = (&(*(&result_84)).fld_1);
        {
          (*destX60Qh_2840) = NIM_NIL;
          returnLabelX60Qh_2841: ;}}
      returnLabelX60Qh_2839: ;}}
  result_84.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_91 = beside_2_bes7hmm4v1(x1_84, x2_84, NIM_FALSE);
  if  (X60Qx_91.fld_0) {
    result_84.fld_0 = X60Qx_91.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_254 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2844 = X60Qx_91.fld_1;
          {
            if  (destX60Qh_2844) {
              NB8 X60QxX60Qh_2845 = arcDec_0_sysvq0asl((&(*destX60Qh_2844).r_00));
              if  (X60QxX60Qh_2845) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2844).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2844);}
              ;}
            ;
            returnLabelX60Qh_2846: ;}}
        returnLabelX60Qh_2843: ;}}
    exc_0_sysvq0asl = X60QexitExc_254;
    return result_84;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseXor_0_funtz6gny(x1_84, X60Qx_91.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_84.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_255 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2849 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2849) {
              NB8 X60QxX60Qh_2850 = arcDec_0_sysvq0asl((&(*destX60Qh_2849).r_00));
              if  (X60QxX60Qh_2850) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2849).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2849);}
              ;}
            ;
            returnLabelX60Qh_2851: ;}}
        returnLabelX60Qh_2848: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2854 = X60Qx_91.fld_1;
          {
            if  (destX60Qh_2854) {
              NB8 X60QxX60Qh_2855 = arcDec_0_sysvq0asl((&(*destX60Qh_2854).r_00));
              if  (X60QxX60Qh_2855) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2854).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2854);}
              ;}
            ;
            returnLabelX60Qh_2856: ;}}
        returnLabelX60Qh_2853: ;}}
    exc_0_sysvq0asl = X60QexitExc_255;
    return result_84;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_87 = (&result_84.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2857 = (*X60Qlhs_87);
    {
      if  (destX60Qh_2857) {
        NB8 X60QxX60Qh_2858 = arcDec_0_sysvq0asl((&(*destX60Qh_2857).r_00));
        if  (X60QxX60Qh_2858) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2857).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2857);}
        ;}
      ;
      returnLabelX60Qh_2859: ;}}
  (*X60Qlhs_87) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2860 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2860) = NIM_NIL;
      returnLabelX60Qh_2861: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_256 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2864 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2864) {
            NB8 X60QxX60Qh_2865 = arcDec_0_sysvq0asl((&(*destX60Qh_2864).r_00));
            if  (X60QxX60Qh_2865) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2864).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2864);}
            ;}
          ;
          returnLabelX60Qh_2866: ;}}
      returnLabelX60Qh_2863: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2869 = X60Qx_91.fld_1;
        {
          if  (destX60Qh_2869) {
            NB8 X60QxX60Qh_2870 = arcDec_0_sysvq0asl((&(*destX60Qh_2869).r_00));
            if  (X60QxX60Qh_2870) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2869).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2869);}
            ;}
          ;
          returnLabelX60Qh_2871: ;}}
      returnLabelX60Qh_2868: ;}}
  exc_0_sysvq0asl = X60QexitExc_256;
  return result_84;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseXor_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_85, NB8 x2_85){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_85;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2874 = (&(*(&result_85)).fld_1);
        {
          (*destX60Qh_2874) = NIM_NIL;
          returnLabelX60Qh_2875: ;}}
      returnLabelX60Qh_2873: ;}}
  result_85.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_92 = beside_3_bes7hmm4v1(x1_85, x2_85);
  if  (X60Qx_92.fld_0) {
    result_85.fld_0 = X60Qx_92.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_257 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2878 = X60Qx_92.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_257;
    return result_85;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseXor_0_funtz6gny(x1_85, X60Qx_92.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_85.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_258 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2883 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2883) {
              NB8 X60QxX60Qh_2884 = arcDec_0_sysvq0asl((&(*destX60Qh_2883).r_00));
              if  (X60QxX60Qh_2884) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2883).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2883);}
              ;}
            ;
            returnLabelX60Qh_2885: ;}}
        returnLabelX60Qh_2882: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2888 = X60Qx_92.fld_1;
          {
            if  (destX60Qh_2888) {
              NB8 X60QxX60Qh_2889 = arcDec_0_sysvq0asl((&(*destX60Qh_2888).r_00));
              if  (X60QxX60Qh_2889) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2888).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2888);}
              ;}
            ;
            returnLabelX60Qh_2890: ;}}
        returnLabelX60Qh_2887: ;}}
    exc_0_sysvq0asl = X60QexitExc_258;
    return result_85;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_88 = (&result_85.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2891 = (*X60Qlhs_88);
    {
      if  (destX60Qh_2891) {
        NB8 X60QxX60Qh_2892 = arcDec_0_sysvq0asl((&(*destX60Qh_2891).r_00));
        if  (X60QxX60Qh_2892) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2891).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2891);}
        ;}
      ;
      returnLabelX60Qh_2893: ;}}
  (*X60Qlhs_88) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2894 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2894) = NIM_NIL;
      returnLabelX60Qh_2895: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_259 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2898 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2898) {
            NB8 X60QxX60Qh_2899 = arcDec_0_sysvq0asl((&(*destX60Qh_2898).r_00));
            if  (X60QxX60Qh_2899) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2898).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2898);}
            ;}
          ;
          returnLabelX60Qh_2900: ;}}
      returnLabelX60Qh_2897: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2903 = X60Qx_92.fld_1;
        {
          if  (destX60Qh_2903) {
            NB8 X60QxX60Qh_2904 = arcDec_0_sysvq0asl((&(*destX60Qh_2903).r_00));
            if  (X60QxX60Qh_2904) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2903).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2903);}
            ;}
          ;
          returnLabelX60Qh_2905: ;}}
      returnLabelX60Qh_2902: ;}}
  exc_0_sysvq0asl = X60QexitExc_259;
  return result_85;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseXor_2_witlvx8bf(NI64 x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_86;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2908 = (&(*(&result_86)).fld_1);
        {
          (*destX60Qh_2908) = NIM_NIL;
          returnLabelX60Qh_2909: ;}}
      returnLabelX60Qh_2907: ;}}
  result_86.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_93 = beside_2_bes7hmm4v1(x2_86, x1_86, NIM_FALSE);
  if  (X60Qx_93.fld_0) {
    result_86.fld_0 = X60Qx_93.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_260 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2912 = X60Qx_93.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_260;
    return result_86;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseXor_0_funtz6gny(X60Qx_93.fld_1, x2_86);
  if  (X60QcanRaise_0.fld_0) {
    result_86.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_261 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2917 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2917) {
              NB8 X60QxX60Qh_2918 = arcDec_0_sysvq0asl((&(*destX60Qh_2917).r_00));
              if  (X60QxX60Qh_2918) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2917).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2917);}
              ;}
            ;
            returnLabelX60Qh_2919: ;}}
        returnLabelX60Qh_2916: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2922 = X60Qx_93.fld_1;
          {
            if  (destX60Qh_2922) {
              NB8 X60QxX60Qh_2923 = arcDec_0_sysvq0asl((&(*destX60Qh_2922).r_00));
              if  (X60QxX60Qh_2923) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2922).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2922);}
              ;}
            ;
            returnLabelX60Qh_2924: ;}}
        returnLabelX60Qh_2921: ;}}
    exc_0_sysvq0asl = X60QexitExc_261;
    return result_86;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_89 = (&result_86.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2925 = (*X60Qlhs_89);
    {
      if  (destX60Qh_2925) {
        NB8 X60QxX60Qh_2926 = arcDec_0_sysvq0asl((&(*destX60Qh_2925).r_00));
        if  (X60QxX60Qh_2926) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2925).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2925);}
        ;}
      ;
      returnLabelX60Qh_2927: ;}}
  (*X60Qlhs_89) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2928 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2928) = NIM_NIL;
      returnLabelX60Qh_2929: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_262 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2932 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2932) {
            NB8 X60QxX60Qh_2933 = arcDec_0_sysvq0asl((&(*destX60Qh_2932).r_00));
            if  (X60QxX60Qh_2933) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2932).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2932);}
            ;}
          ;
          returnLabelX60Qh_2934: ;}}
      returnLabelX60Qh_2931: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2937 = X60Qx_93.fld_1;
        {
          if  (destX60Qh_2937) {
            NB8 X60QxX60Qh_2938 = arcDec_0_sysvq0asl((&(*destX60Qh_2937).r_00));
            if  (X60QxX60Qh_2938) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2937).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_2937);}
            ;}
          ;
          returnLabelX60Qh_2939: ;}}
      returnLabelX60Qh_2936: ;}}
  exc_0_sysvq0asl = X60QexitExc_262;
  return result_86;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseXor_3_witlvx8bf(NB8 x1_87, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_87){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_87;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2942 = (&(*(&result_87)).fld_1);
        {
          (*destX60Qh_2942) = NIM_NIL;
          returnLabelX60Qh_2943: ;}}
      returnLabelX60Qh_2941: ;}}
  result_87.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_94 = beside_3_bes7hmm4v1(x2_87, x1_87);
  if  (X60Qx_94.fld_0) {
    result_87.fld_0 = X60Qx_94.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_263 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2946 = X60Qx_94.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_263;
    return result_87;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseXor_0_funtz6gny(X60Qx_94.fld_1, x2_87);
  if  (X60QcanRaise_0.fld_0) {
    result_87.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_264 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2951 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2956 = X60Qx_94.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_264;
    return result_87;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_90 = (&result_87.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2959 = (*X60Qlhs_90);
    {
      if  (destX60Qh_2959) {
        NB8 X60QxX60Qh_2960 = arcDec_0_sysvq0asl((&(*destX60Qh_2959).r_00));
        if  (X60QxX60Qh_2960) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2959).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2959);}
        ;}
      ;
      returnLabelX60Qh_2961: ;}}
  (*X60Qlhs_90) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2962 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2962) = NIM_NIL;
      returnLabelX60Qh_2963: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_265 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2966 = X60QcanRaise_0.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2971 = X60Qx_94.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_265;
  return result_87;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseLeftShift_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_88, NI64 x2_88){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_88;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2976 = (&(*(&result_88)).fld_1);
        {
          (*destX60Qh_2976) = NIM_NIL;
          returnLabelX60Qh_2977: ;}}
      returnLabelX60Qh_2975: ;}}
  result_88.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_95 = beside_2_bes7hmm4v1(x1_88, x2_88, NIM_FALSE);
  if  (X60Qx_95.fld_0) {
    result_88.fld_0 = X60Qx_95.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_266 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2980 = X60Qx_95.fld_1;
          {
            if  (destX60Qh_2980) {
              NB8 X60QxX60Qh_2981 = arcDec_0_sysvq0asl((&(*destX60Qh_2980).r_00));
              if  (X60QxX60Qh_2981) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2980).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2980);}
              ;}
            ;
            returnLabelX60Qh_2982: ;}}
        returnLabelX60Qh_2979: ;}}
    exc_0_sysvq0asl = X60QexitExc_266;
    return result_88;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseLeftShift_0_funtz6gny(x1_88, X60Qx_95.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_88.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_267 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2985 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2985) {
              NB8 X60QxX60Qh_2986 = arcDec_0_sysvq0asl((&(*destX60Qh_2985).r_00));
              if  (X60QxX60Qh_2986) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2985).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2985);}
              ;}
            ;
            returnLabelX60Qh_2987: ;}}
        returnLabelX60Qh_2984: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2990 = X60Qx_95.fld_1;
          {
            if  (destX60Qh_2990) {
              NB8 X60QxX60Qh_2991 = arcDec_0_sysvq0asl((&(*destX60Qh_2990).r_00));
              if  (X60QxX60Qh_2991) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2990).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_2990);}
              ;}
            ;
            returnLabelX60Qh_2992: ;}}
        returnLabelX60Qh_2989: ;}}
    exc_0_sysvq0asl = X60QexitExc_267;
    return result_88;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_91 = (&result_88.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2993 = (*X60Qlhs_91);
    {
      if  (destX60Qh_2993) {
        NB8 X60QxX60Qh_2994 = arcDec_0_sysvq0asl((&(*destX60Qh_2993).r_00));
        if  (X60QxX60Qh_2994) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2993).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2993);}
        ;}
      ;
      returnLabelX60Qh_2995: ;}}
  (*X60Qlhs_91) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2996 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2996) = NIM_NIL;
      returnLabelX60Qh_2997: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_268 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3000 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3000) {
            NB8 X60QxX60Qh_3001 = arcDec_0_sysvq0asl((&(*destX60Qh_3000).r_00));
            if  (X60QxX60Qh_3001) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3000).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3000);}
            ;}
          ;
          returnLabelX60Qh_3002: ;}}
      returnLabelX60Qh_2999: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3005 = X60Qx_95.fld_1;
        {
          if  (destX60Qh_3005) {
            NB8 X60QxX60Qh_3006 = arcDec_0_sysvq0asl((&(*destX60Qh_3005).r_00));
            if  (X60QxX60Qh_3006) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3005).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3005);}
            ;}
          ;
          returnLabelX60Qh_3007: ;}}
      returnLabelX60Qh_3004: ;}}
  exc_0_sysvq0asl = X60QexitExc_268;
  return result_88;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseLeftShift_1_witlvx8bf(NI64 x1_89, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_89){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_89;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3010 = (&(*(&result_89)).fld_1);
        {
          (*destX60Qh_3010) = NIM_NIL;
          returnLabelX60Qh_3011: ;}}
      returnLabelX60Qh_3009: ;}}
  result_89.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_96 = beside_2_bes7hmm4v1(x2_89, x1_89, NIM_FALSE);
  if  (X60Qx_96.fld_0) {
    result_89.fld_0 = X60Qx_96.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_269 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3014 = X60Qx_96.fld_1;
          {
            if  (destX60Qh_3014) {
              NB8 X60QxX60Qh_3015 = arcDec_0_sysvq0asl((&(*destX60Qh_3014).r_00));
              if  (X60QxX60Qh_3015) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3014).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3014);}
              ;}
            ;
            returnLabelX60Qh_3016: ;}}
        returnLabelX60Qh_3013: ;}}
    exc_0_sysvq0asl = X60QexitExc_269;
    return result_89;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseLeftShift_0_funtz6gny(X60Qx_96.fld_1, x2_89);
  if  (X60QcanRaise_0.fld_0) {
    result_89.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_270 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3019 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3019) {
              NB8 X60QxX60Qh_3020 = arcDec_0_sysvq0asl((&(*destX60Qh_3019).r_00));
              if  (X60QxX60Qh_3020) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3019).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3019);}
              ;}
            ;
            returnLabelX60Qh_3021: ;}}
        returnLabelX60Qh_3018: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3024 = X60Qx_96.fld_1;
          {
            if  (destX60Qh_3024) {
              NB8 X60QxX60Qh_3025 = arcDec_0_sysvq0asl((&(*destX60Qh_3024).r_00));
              if  (X60QxX60Qh_3025) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3024).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3024);}
              ;}
            ;
            returnLabelX60Qh_3026: ;}}
        returnLabelX60Qh_3023: ;}}
    exc_0_sysvq0asl = X60QexitExc_270;
    return result_89;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_92 = (&result_89.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3027 = (*X60Qlhs_92);
    {
      if  (destX60Qh_3027) {
        NB8 X60QxX60Qh_3028 = arcDec_0_sysvq0asl((&(*destX60Qh_3027).r_00));
        if  (X60QxX60Qh_3028) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3027).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3027);}
        ;}
      ;
      returnLabelX60Qh_3029: ;}}
  (*X60Qlhs_92) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3030 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3030) = NIM_NIL;
      returnLabelX60Qh_3031: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_271 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3034 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3034) {
            NB8 X60QxX60Qh_3035 = arcDec_0_sysvq0asl((&(*destX60Qh_3034).r_00));
            if  (X60QxX60Qh_3035) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3034).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3034);}
            ;}
          ;
          returnLabelX60Qh_3036: ;}}
      returnLabelX60Qh_3033: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3039 = X60Qx_96.fld_1;
        {
          if  (destX60Qh_3039) {
            NB8 X60QxX60Qh_3040 = arcDec_0_sysvq0asl((&(*destX60Qh_3039).r_00));
            if  (X60QxX60Qh_3040) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3039).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3039);}
            ;}
          ;
          returnLabelX60Qh_3041: ;}}
      returnLabelX60Qh_3038: ;}}
  exc_0_sysvq0asl = X60QexitExc_271;
  return result_89;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseRightShift_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_90, NI64 x2_90){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_90;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3044 = (&(*(&result_90)).fld_1);
        {
          (*destX60Qh_3044) = NIM_NIL;
          returnLabelX60Qh_3045: ;}}
      returnLabelX60Qh_3043: ;}}
  result_90.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_97 = beside_2_bes7hmm4v1(x1_90, x2_90, NIM_FALSE);
  if  (X60Qx_97.fld_0) {
    result_90.fld_0 = X60Qx_97.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_272 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3048 = X60Qx_97.fld_1;
          {
            if  (destX60Qh_3048) {
              NB8 X60QxX60Qh_3049 = arcDec_0_sysvq0asl((&(*destX60Qh_3048).r_00));
              if  (X60QxX60Qh_3049) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3048).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3048);}
              ;}
            ;
            returnLabelX60Qh_3050: ;}}
        returnLabelX60Qh_3047: ;}}
    exc_0_sysvq0asl = X60QexitExc_272;
    return result_90;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseRightShift_0_funtz6gny(x1_90, X60Qx_97.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_90.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_273 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3053 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3053) {
              NB8 X60QxX60Qh_3054 = arcDec_0_sysvq0asl((&(*destX60Qh_3053).r_00));
              if  (X60QxX60Qh_3054) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3053).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3053);}
              ;}
            ;
            returnLabelX60Qh_3055: ;}}
        returnLabelX60Qh_3052: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3058 = X60Qx_97.fld_1;
          {
            if  (destX60Qh_3058) {
              NB8 X60QxX60Qh_3059 = arcDec_0_sysvq0asl((&(*destX60Qh_3058).r_00));
              if  (X60QxX60Qh_3059) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3058).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3058);}
              ;}
            ;
            returnLabelX60Qh_3060: ;}}
        returnLabelX60Qh_3057: ;}}
    exc_0_sysvq0asl = X60QexitExc_273;
    return result_90;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_93 = (&result_90.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3061 = (*X60Qlhs_93);
    {
      if  (destX60Qh_3061) {
        NB8 X60QxX60Qh_3062 = arcDec_0_sysvq0asl((&(*destX60Qh_3061).r_00));
        if  (X60QxX60Qh_3062) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3061).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3061);}
        ;}
      ;
      returnLabelX60Qh_3063: ;}}
  (*X60Qlhs_93) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3064 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3064) = NIM_NIL;
      returnLabelX60Qh_3065: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_274 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3068 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3068) {
            NB8 X60QxX60Qh_3069 = arcDec_0_sysvq0asl((&(*destX60Qh_3068).r_00));
            if  (X60QxX60Qh_3069) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3068).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3068);}
            ;}
          ;
          returnLabelX60Qh_3070: ;}}
      returnLabelX60Qh_3067: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3073 = X60Qx_97.fld_1;
        {
          if  (destX60Qh_3073) {
            NB8 X60QxX60Qh_3074 = arcDec_0_sysvq0asl((&(*destX60Qh_3073).r_00));
            if  (X60QxX60Qh_3074) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3073).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3073);}
            ;}
          ;
          returnLabelX60Qh_3075: ;}}
      returnLabelX60Qh_3072: ;}}
  exc_0_sysvq0asl = X60QexitExc_274;
  return result_90;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bitwiseRightShift_1_witlvx8bf(NI64 x1_91, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_91){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_91;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3078 = (&(*(&result_91)).fld_1);
        {
          (*destX60Qh_3078) = NIM_NIL;
          returnLabelX60Qh_3079: ;}}
      returnLabelX60Qh_3077: ;}}
  result_91.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_98 = beside_2_bes7hmm4v1(x2_91, x1_91, NIM_FALSE);
  if  (X60Qx_98.fld_0) {
    result_91.fld_0 = X60Qx_98.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_275 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3082 = X60Qx_98.fld_1;
          {
            if  (destX60Qh_3082) {
              NB8 X60QxX60Qh_3083 = arcDec_0_sysvq0asl((&(*destX60Qh_3082).r_00));
              if  (X60QxX60Qh_3083) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3082).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3082);}
              ;}
            ;
            returnLabelX60Qh_3084: ;}}
        returnLabelX60Qh_3081: ;}}
    exc_0_sysvq0asl = X60QexitExc_275;
    return result_91;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = bitwiseRightShift_0_funtz6gny(X60Qx_98.fld_1, x2_91);
  if  (X60QcanRaise_0.fld_0) {
    result_91.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_276 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3087 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3087) {
              NB8 X60QxX60Qh_3088 = arcDec_0_sysvq0asl((&(*destX60Qh_3087).r_00));
              if  (X60QxX60Qh_3088) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3087).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3087);}
              ;}
            ;
            returnLabelX60Qh_3089: ;}}
        returnLabelX60Qh_3086: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3092 = X60Qx_98.fld_1;
          {
            if  (destX60Qh_3092) {
              NB8 X60QxX60Qh_3093 = arcDec_0_sysvq0asl((&(*destX60Qh_3092).r_00));
              if  (X60QxX60Qh_3093) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3092).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3092);}
              ;}
            ;
            returnLabelX60Qh_3094: ;}}
        returnLabelX60Qh_3091: ;}}
    exc_0_sysvq0asl = X60QexitExc_276;
    return result_91;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_94 = (&result_91.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3095 = (*X60Qlhs_94);
    {
      if  (destX60Qh_3095) {
        NB8 X60QxX60Qh_3096 = arcDec_0_sysvq0asl((&(*destX60Qh_3095).r_00));
        if  (X60QxX60Qh_3096) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3095).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3095);}
        ;}
      ;
      returnLabelX60Qh_3097: ;}}
  (*X60Qlhs_94) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3098 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3098) = NIM_NIL;
      returnLabelX60Qh_3099: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_277 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3102 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3102) {
            NB8 X60QxX60Qh_3103 = arcDec_0_sysvq0asl((&(*destX60Qh_3102).r_00));
            if  (X60QxX60Qh_3103) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3102).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3102);}
            ;}
          ;
          returnLabelX60Qh_3104: ;}}
      returnLabelX60Qh_3101: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3107 = X60Qx_98.fld_1;
        {
          if  (destX60Qh_3107) {
            NB8 X60QxX60Qh_3108 = arcDec_0_sysvq0asl((&(*destX60Qh_3107).r_00));
            if  (X60QxX60Qh_3108) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3107).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3107);}
            ;}
          ;
          returnLabelX60Qh_3109: ;}}
      returnLabelX60Qh_3106: ;}}
  exc_0_sysvq0asl = X60QexitExc_277;
  return result_91;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_92, NF64 x2_92){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_92;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&result_92));
  result_92.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_99 = beside_1_bes7hmm4v1(x1_92, x2_92);
  if  (X60Qx_99.fld_0) {
    result_92.fld_0 = X60Qx_99.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_278 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_99);
    exc_0_sysvq0asl = X60QexitExc_278;
    return result_92;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = maximum_0_funtz6gny(x1_92, X60Qx_99.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_92.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_279 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_99);
    exc_0_sysvq0asl = X60QexitExc_279;
    return result_92;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_95 = (&result_92.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((*X60Qlhs_95));
  (*X60Qlhs_95) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_280 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_99);
  exc_0_sysvq0asl = X60QexitExc_280;
  return result_92;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_93, NI64 x2_93){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_93;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&result_93));
  result_93.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_100 = beside_2_bes7hmm4v1(x1_93, x2_93, NIM_FALSE);
  if  (X60Qx_100.fld_0) {
    result_93.fld_0 = X60Qx_100.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_281 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_100);
    exc_0_sysvq0asl = X60QexitExc_281;
    return result_93;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = maximum_0_funtz6gny(x1_93, X60Qx_100.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_93.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_282 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_100);
    exc_0_sysvq0asl = X60QexitExc_282;
    return result_93;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_96 = (&result_93.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((*X60Qlhs_96));
  (*X60Qlhs_96) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_283 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_100);
  exc_0_sysvq0asl = X60QexitExc_283;
  return result_93;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_2_witlvx8bf(NF64 x1_94, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_94){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_94;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3112 = (&(*(&result_94)).fld_1);
        {
          (*destX60Qh_3112) = NIM_NIL;
          returnLabelX60Qh_3113: ;}}
      returnLabelX60Qh_3111: ;}}
  result_94.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_101 = beside_1_bes7hmm4v1(x2_94, x1_94);
  if  (X60Qx_101.fld_0) {
    result_94.fld_0 = X60Qx_101.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_284 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3116 = X60Qx_101.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_284;
    return result_94;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = maximum_0_funtz6gny(X60Qx_101.fld_1, x2_94);
  if  (X60QcanRaise_0.fld_0) {
    result_94.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_285 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3121 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3126 = X60Qx_101.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_285;
    return result_94;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_97 = (&result_94.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3129 = (*X60Qlhs_97);
    {
      if  (destX60Qh_3129) {
        NB8 X60QxX60Qh_3130 = arcDec_0_sysvq0asl((&(*destX60Qh_3129).r_00));
        if  (X60QxX60Qh_3130) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3129).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3129);}
        ;}
      ;
      returnLabelX60Qh_3131: ;}}
  (*X60Qlhs_97) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3132 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3132) = NIM_NIL;
      returnLabelX60Qh_3133: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_286 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3136 = X60QcanRaise_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3141 = X60Qx_101.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_286;
  return result_94;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_3_witlvx8bf(NI64 x1_95, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_95){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_95;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3146 = (&(*(&result_95)).fld_1);
        {
          (*destX60Qh_3146) = NIM_NIL;
          returnLabelX60Qh_3147: ;}}
      returnLabelX60Qh_3145: ;}}
  result_95.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_102 = beside_2_bes7hmm4v1(x2_95, x1_95, NIM_FALSE);
  if  (X60Qx_102.fld_0) {
    result_95.fld_0 = X60Qx_102.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_287 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3150 = X60Qx_102.fld_1;
          {
            if  (destX60Qh_3150) {
              NB8 X60QxX60Qh_3151 = arcDec_0_sysvq0asl((&(*destX60Qh_3150).r_00));
              if  (X60QxX60Qh_3151) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3150).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3150);}
              ;}
            ;
            returnLabelX60Qh_3152: ;}}
        returnLabelX60Qh_3149: ;}}
    exc_0_sysvq0asl = X60QexitExc_287;
    return result_95;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = maximum_0_funtz6gny(X60Qx_102.fld_1, x2_95);
  if  (X60QcanRaise_0.fld_0) {
    result_95.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_288 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3155 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3155) {
              NB8 X60QxX60Qh_3156 = arcDec_0_sysvq0asl((&(*destX60Qh_3155).r_00));
              if  (X60QxX60Qh_3156) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3155).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3155);}
              ;}
            ;
            returnLabelX60Qh_3157: ;}}
        returnLabelX60Qh_3154: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3160 = X60Qx_102.fld_1;
          {
            if  (destX60Qh_3160) {
              NB8 X60QxX60Qh_3161 = arcDec_0_sysvq0asl((&(*destX60Qh_3160).r_00));
              if  (X60QxX60Qh_3161) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3160).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3160);}
              ;}
            ;
            returnLabelX60Qh_3162: ;}}
        returnLabelX60Qh_3159: ;}}
    exc_0_sysvq0asl = X60QexitExc_288;
    return result_95;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_98 = (&result_95.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3163 = (*X60Qlhs_98);
    {
      if  (destX60Qh_3163) {
        NB8 X60QxX60Qh_3164 = arcDec_0_sysvq0asl((&(*destX60Qh_3163).r_00));
        if  (X60QxX60Qh_3164) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3163).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3163);}
        ;}
      ;
      returnLabelX60Qh_3165: ;}}
  (*X60Qlhs_98) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3166 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3166) = NIM_NIL;
      returnLabelX60Qh_3167: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_289 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3170 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3170) {
            NB8 X60QxX60Qh_3171 = arcDec_0_sysvq0asl((&(*destX60Qh_3170).r_00));
            if  (X60QxX60Qh_3171) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3170).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3170);}
            ;}
          ;
          returnLabelX60Qh_3172: ;}}
      returnLabelX60Qh_3169: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3175 = X60Qx_102.fld_1;
        {
          if  (destX60Qh_3175) {
            NB8 X60QxX60Qh_3176 = arcDec_0_sysvq0asl((&(*destX60Qh_3175).r_00));
            if  (X60QxX60Qh_3176) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3175).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3175);}
            ;}
          ;
          returnLabelX60Qh_3177: ;}}
      returnLabelX60Qh_3174: ;}}
  exc_0_sysvq0asl = X60QexitExc_289;
  return result_95;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minimum_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_96, NF64 x2_96){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_96;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&result_96));
  result_96.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_103 = beside_1_bes7hmm4v1(x1_96, x2_96);
  if  (X60Qx_103.fld_0) {
    result_96.fld_0 = X60Qx_103.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_290 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_290;
    return result_96;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minimum_0_funtz6gny(x1_96, X60Qx_103.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_96.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_291 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_291;
    return result_96;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_99 = (&result_96.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((*X60Qlhs_99));
  (*X60Qlhs_99) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_292 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_103);
  exc_0_sysvq0asl = X60QexitExc_292;
  return result_96;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minimum_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_97, NI64 x2_97){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_97;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&result_97));
  result_97.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_104 = beside_2_bes7hmm4v1(x1_97, x2_97, NIM_FALSE);
  if  (X60Qx_104.fld_0) {
    result_97.fld_0 = X60Qx_104.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_293 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_104);
    exc_0_sysvq0asl = X60QexitExc_293;
    return result_97;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minimum_0_funtz6gny(x1_97, X60Qx_104.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_97.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_294 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_104);
    exc_0_sysvq0asl = X60QexitExc_294;
    return result_97;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_100 = (&result_97.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((*X60Qlhs_100));
  (*X60Qlhs_100) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_295 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qx_104);
  exc_0_sysvq0asl = X60QexitExc_295;
  return result_97;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minimum_2_witlvx8bf(NF64 x1_98, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_98){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_98;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3180 = (&(*(&result_98)).fld_1);
        {
          (*destX60Qh_3180) = NIM_NIL;
          returnLabelX60Qh_3181: ;}}
      returnLabelX60Qh_3179: ;}}
  result_98.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_105 = beside_1_bes7hmm4v1(x2_98, x1_98);
  if  (X60Qx_105.fld_0) {
    result_98.fld_0 = X60Qx_105.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_296 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3184 = X60Qx_105.fld_1;
          {
            if  (destX60Qh_3184) {
              NB8 X60QxX60Qh_3185 = arcDec_0_sysvq0asl((&(*destX60Qh_3184).r_00));
              if  (X60QxX60Qh_3185) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3184).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3184);}
              ;}
            ;
            returnLabelX60Qh_3186: ;}}
        returnLabelX60Qh_3183: ;}}
    exc_0_sysvq0asl = X60QexitExc_296;
    return result_98;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minimum_0_funtz6gny(X60Qx_105.fld_1, x2_98);
  if  (X60QcanRaise_0.fld_0) {
    result_98.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_297 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3189 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3189) {
              NB8 X60QxX60Qh_3190 = arcDec_0_sysvq0asl((&(*destX60Qh_3189).r_00));
              if  (X60QxX60Qh_3190) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3189).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3189);}
              ;}
            ;
            returnLabelX60Qh_3191: ;}}
        returnLabelX60Qh_3188: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3194 = X60Qx_105.fld_1;
          {
            if  (destX60Qh_3194) {
              NB8 X60QxX60Qh_3195 = arcDec_0_sysvq0asl((&(*destX60Qh_3194).r_00));
              if  (X60QxX60Qh_3195) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3194).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3194);}
              ;}
            ;
            returnLabelX60Qh_3196: ;}}
        returnLabelX60Qh_3193: ;}}
    exc_0_sysvq0asl = X60QexitExc_297;
    return result_98;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_101 = (&result_98.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3197 = (*X60Qlhs_101);
    {
      if  (destX60Qh_3197) {
        NB8 X60QxX60Qh_3198 = arcDec_0_sysvq0asl((&(*destX60Qh_3197).r_00));
        if  (X60QxX60Qh_3198) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3197).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3197);}
        ;}
      ;
      returnLabelX60Qh_3199: ;}}
  (*X60Qlhs_101) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3200 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3200) = NIM_NIL;
      returnLabelX60Qh_3201: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_298 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3204 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3204) {
            NB8 X60QxX60Qh_3205 = arcDec_0_sysvq0asl((&(*destX60Qh_3204).r_00));
            if  (X60QxX60Qh_3205) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3204).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3204);}
            ;}
          ;
          returnLabelX60Qh_3206: ;}}
      returnLabelX60Qh_3203: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3209 = X60Qx_105.fld_1;
        {
          if  (destX60Qh_3209) {
            NB8 X60QxX60Qh_3210 = arcDec_0_sysvq0asl((&(*destX60Qh_3209).r_00));
            if  (X60QxX60Qh_3210) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3209).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3209);}
            ;}
          ;
          returnLabelX60Qh_3211: ;}}
      returnLabelX60Qh_3208: ;}}
  exc_0_sysvq0asl = X60QexitExc_298;
  return result_98;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minimum_3_witlvx8bf(NI64 x1_99, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_99){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_99;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3214 = (&(*(&result_99)).fld_1);
        {
          (*destX60Qh_3214) = NIM_NIL;
          returnLabelX60Qh_3215: ;}}
      returnLabelX60Qh_3213: ;}}
  result_99.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_106 = beside_2_bes7hmm4v1(x2_99, x1_99, NIM_FALSE);
  if  (X60Qx_106.fld_0) {
    result_99.fld_0 = X60Qx_106.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_299 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3218 = X60Qx_106.fld_1;
          {
            if  (destX60Qh_3218) {
              NB8 X60QxX60Qh_3219 = arcDec_0_sysvq0asl((&(*destX60Qh_3218).r_00));
              if  (X60QxX60Qh_3219) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3218).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3218);}
              ;}
            ;
            returnLabelX60Qh_3220: ;}}
        returnLabelX60Qh_3217: ;}}
    exc_0_sysvq0asl = X60QexitExc_299;
    return result_99;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minimum_0_funtz6gny(X60Qx_106.fld_1, x2_99);
  if  (X60QcanRaise_0.fld_0) {
    result_99.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_300 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3223 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3223) {
              NB8 X60QxX60Qh_3224 = arcDec_0_sysvq0asl((&(*destX60Qh_3223).r_00));
              if  (X60QxX60Qh_3224) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3223).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3223);}
              ;}
            ;
            returnLabelX60Qh_3225: ;}}
        returnLabelX60Qh_3222: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3228 = X60Qx_106.fld_1;
          {
            if  (destX60Qh_3228) {
              NB8 X60QxX60Qh_3229 = arcDec_0_sysvq0asl((&(*destX60Qh_3228).r_00));
              if  (X60QxX60Qh_3229) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3228).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3228);}
              ;}
            ;
            returnLabelX60Qh_3230: ;}}
        returnLabelX60Qh_3227: ;}}
    exc_0_sysvq0asl = X60QexitExc_300;
    return result_99;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_102 = (&result_99.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3231 = (*X60Qlhs_102);
    {
      if  (destX60Qh_3231) {
        NB8 X60QxX60Qh_3232 = arcDec_0_sysvq0asl((&(*destX60Qh_3231).r_00));
        if  (X60QxX60Qh_3232) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3231).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3231);}
        ;}
      ;
      returnLabelX60Qh_3233: ;}}
  (*X60Qlhs_102) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3234 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3234) = NIM_NIL;
      returnLabelX60Qh_3235: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_301 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3238 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3238) {
            NB8 X60QxX60Qh_3239 = arcDec_0_sysvq0asl((&(*destX60Qh_3238).r_00));
            if  (X60QxX60Qh_3239) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3238).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3238);}
            ;}
          ;
          returnLabelX60Qh_3240: ;}}
      returnLabelX60Qh_3237: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3243 = X60Qx_106.fld_1;
        {
          if  (destX60Qh_3243) {
            NB8 X60QxX60Qh_3244 = arcDec_0_sysvq0asl((&(*destX60Qh_3243).r_00));
            if  (X60QxX60Qh_3244) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3243).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3243);}
            ;}
          ;
          returnLabelX60Qh_3245: ;}}
      returnLabelX60Qh_3242: ;}}
  exc_0_sysvq0asl = X60QexitExc_301;
  return result_99;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm atan2_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_100, NF64 x2_100){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_100;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3248 = (&(*(&result_100)).fld_1);
        {
          (*destX60Qh_3248) = NIM_NIL;
          returnLabelX60Qh_3249: ;}}
      returnLabelX60Qh_3247: ;}}
  result_100.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_107 = beside_1_bes7hmm4v1(x1_100, x2_100);
  if  (X60Qx_107.fld_0) {
    result_100.fld_0 = X60Qx_107.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_302 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3252 = X60Qx_107.fld_1;
          {
            if  (destX60Qh_3252) {
              NB8 X60QxX60Qh_3253 = arcDec_0_sysvq0asl((&(*destX60Qh_3252).r_00));
              if  (X60QxX60Qh_3253) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3252).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3252);}
              ;}
            ;
            returnLabelX60Qh_3254: ;}}
        returnLabelX60Qh_3251: ;}}
    exc_0_sysvq0asl = X60QexitExc_302;
    return result_100;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = atan2_0_funtz6gny(x1_100, X60Qx_107.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_100.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_303 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3257 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3257) {
              NB8 X60QxX60Qh_3258 = arcDec_0_sysvq0asl((&(*destX60Qh_3257).r_00));
              if  (X60QxX60Qh_3258) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3257).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3257);}
              ;}
            ;
            returnLabelX60Qh_3259: ;}}
        returnLabelX60Qh_3256: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3262 = X60Qx_107.fld_1;
          {
            if  (destX60Qh_3262) {
              NB8 X60QxX60Qh_3263 = arcDec_0_sysvq0asl((&(*destX60Qh_3262).r_00));
              if  (X60QxX60Qh_3263) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3262).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3262);}
              ;}
            ;
            returnLabelX60Qh_3264: ;}}
        returnLabelX60Qh_3261: ;}}
    exc_0_sysvq0asl = X60QexitExc_303;
    return result_100;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_103 = (&result_100.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3265 = (*X60Qlhs_103);
    {
      if  (destX60Qh_3265) {
        NB8 X60QxX60Qh_3266 = arcDec_0_sysvq0asl((&(*destX60Qh_3265).r_00));
        if  (X60QxX60Qh_3266) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3265).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3265);}
        ;}
      ;
      returnLabelX60Qh_3267: ;}}
  (*X60Qlhs_103) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3268 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3268) = NIM_NIL;
      returnLabelX60Qh_3269: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_304 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3272 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3272) {
            NB8 X60QxX60Qh_3273 = arcDec_0_sysvq0asl((&(*destX60Qh_3272).r_00));
            if  (X60QxX60Qh_3273) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3272).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3272);}
            ;}
          ;
          returnLabelX60Qh_3274: ;}}
      returnLabelX60Qh_3271: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3277 = X60Qx_107.fld_1;
        {
          if  (destX60Qh_3277) {
            NB8 X60QxX60Qh_3278 = arcDec_0_sysvq0asl((&(*destX60Qh_3277).r_00));
            if  (X60QxX60Qh_3278) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3277).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3277);}
            ;}
          ;
          returnLabelX60Qh_3279: ;}}
      returnLabelX60Qh_3276: ;}}
  exc_0_sysvq0asl = X60QexitExc_304;
  return result_100;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm atan2_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_101, NI64 x2_101){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_101;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3282 = (&(*(&result_101)).fld_1);
        {
          (*destX60Qh_3282) = NIM_NIL;
          returnLabelX60Qh_3283: ;}}
      returnLabelX60Qh_3281: ;}}
  result_101.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_108 = beside_2_bes7hmm4v1(x1_101, x2_101, NIM_FALSE);
  if  (X60Qx_108.fld_0) {
    result_101.fld_0 = X60Qx_108.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_305 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3286 = X60Qx_108.fld_1;
          {
            if  (destX60Qh_3286) {
              NB8 X60QxX60Qh_3287 = arcDec_0_sysvq0asl((&(*destX60Qh_3286).r_00));
              if  (X60QxX60Qh_3287) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3286).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3286);}
              ;}
            ;
            returnLabelX60Qh_3288: ;}}
        returnLabelX60Qh_3285: ;}}
    exc_0_sysvq0asl = X60QexitExc_305;
    return result_101;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = atan2_0_funtz6gny(x1_101, X60Qx_108.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_101.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_306 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3291 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3291) {
              NB8 X60QxX60Qh_3292 = arcDec_0_sysvq0asl((&(*destX60Qh_3291).r_00));
              if  (X60QxX60Qh_3292) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3291).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3291);}
              ;}
            ;
            returnLabelX60Qh_3293: ;}}
        returnLabelX60Qh_3290: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3296 = X60Qx_108.fld_1;
          {
            if  (destX60Qh_3296) {
              NB8 X60QxX60Qh_3297 = arcDec_0_sysvq0asl((&(*destX60Qh_3296).r_00));
              if  (X60QxX60Qh_3297) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3296).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3296);}
              ;}
            ;
            returnLabelX60Qh_3298: ;}}
        returnLabelX60Qh_3295: ;}}
    exc_0_sysvq0asl = X60QexitExc_306;
    return result_101;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_104 = (&result_101.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3299 = (*X60Qlhs_104);
    {
      if  (destX60Qh_3299) {
        NB8 X60QxX60Qh_3300 = arcDec_0_sysvq0asl((&(*destX60Qh_3299).r_00));
        if  (X60QxX60Qh_3300) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3299).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3299);}
        ;}
      ;
      returnLabelX60Qh_3301: ;}}
  (*X60Qlhs_104) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3302 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3302) = NIM_NIL;
      returnLabelX60Qh_3303: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_307 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3306 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3306) {
            NB8 X60QxX60Qh_3307 = arcDec_0_sysvq0asl((&(*destX60Qh_3306).r_00));
            if  (X60QxX60Qh_3307) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3306).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3306);}
            ;}
          ;
          returnLabelX60Qh_3308: ;}}
      returnLabelX60Qh_3305: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3311 = X60Qx_108.fld_1;
        {
          if  (destX60Qh_3311) {
            NB8 X60QxX60Qh_3312 = arcDec_0_sysvq0asl((&(*destX60Qh_3311).r_00));
            if  (X60QxX60Qh_3312) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3311).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3311);}
            ;}
          ;
          returnLabelX60Qh_3313: ;}}
      returnLabelX60Qh_3310: ;}}
  exc_0_sysvq0asl = X60QexitExc_307;
  return result_101;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm atan2_2_witlvx8bf(NF64 x1_102, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_102){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_102;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3316 = (&(*(&result_102)).fld_1);
        {
          (*destX60Qh_3316) = NIM_NIL;
          returnLabelX60Qh_3317: ;}}
      returnLabelX60Qh_3315: ;}}
  result_102.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_109 = beside_1_bes7hmm4v1(x2_102, x1_102);
  if  (X60Qx_109.fld_0) {
    result_102.fld_0 = X60Qx_109.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_308 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3320 = X60Qx_109.fld_1;
          {
            if  (destX60Qh_3320) {
              NB8 X60QxX60Qh_3321 = arcDec_0_sysvq0asl((&(*destX60Qh_3320).r_00));
              if  (X60QxX60Qh_3321) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3320).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3320);}
              ;}
            ;
            returnLabelX60Qh_3322: ;}}
        returnLabelX60Qh_3319: ;}}
    exc_0_sysvq0asl = X60QexitExc_308;
    return result_102;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = atan2_0_funtz6gny(X60Qx_109.fld_1, x2_102);
  if  (X60QcanRaise_0.fld_0) {
    result_102.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_309 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3325 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3325) {
              NB8 X60QxX60Qh_3326 = arcDec_0_sysvq0asl((&(*destX60Qh_3325).r_00));
              if  (X60QxX60Qh_3326) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3325).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3325);}
              ;}
            ;
            returnLabelX60Qh_3327: ;}}
        returnLabelX60Qh_3324: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3330 = X60Qx_109.fld_1;
          {
            if  (destX60Qh_3330) {
              NB8 X60QxX60Qh_3331 = arcDec_0_sysvq0asl((&(*destX60Qh_3330).r_00));
              if  (X60QxX60Qh_3331) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3330).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3330);}
              ;}
            ;
            returnLabelX60Qh_3332: ;}}
        returnLabelX60Qh_3329: ;}}
    exc_0_sysvq0asl = X60QexitExc_309;
    return result_102;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_105 = (&result_102.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3333 = (*X60Qlhs_105);
    {
      if  (destX60Qh_3333) {
        NB8 X60QxX60Qh_3334 = arcDec_0_sysvq0asl((&(*destX60Qh_3333).r_00));
        if  (X60QxX60Qh_3334) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3333).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3333);}
        ;}
      ;
      returnLabelX60Qh_3335: ;}}
  (*X60Qlhs_105) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3336 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3336) = NIM_NIL;
      returnLabelX60Qh_3337: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_310 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3340 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3340) {
            NB8 X60QxX60Qh_3341 = arcDec_0_sysvq0asl((&(*destX60Qh_3340).r_00));
            if  (X60QxX60Qh_3341) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3340).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3340);}
            ;}
          ;
          returnLabelX60Qh_3342: ;}}
      returnLabelX60Qh_3339: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3345 = X60Qx_109.fld_1;
        {
          if  (destX60Qh_3345) {
            NB8 X60QxX60Qh_3346 = arcDec_0_sysvq0asl((&(*destX60Qh_3345).r_00));
            if  (X60QxX60Qh_3346) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3345).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3345);}
            ;}
          ;
          returnLabelX60Qh_3347: ;}}
      returnLabelX60Qh_3344: ;}}
  exc_0_sysvq0asl = X60QexitExc_310;
  return result_102;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm atan2_3_witlvx8bf(NI64 x1_103, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_103){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_103;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3350 = (&(*(&result_103)).fld_1);
        {
          (*destX60Qh_3350) = NIM_NIL;
          returnLabelX60Qh_3351: ;}}
      returnLabelX60Qh_3349: ;}}
  result_103.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_110 = beside_2_bes7hmm4v1(x2_103, x1_103, NIM_FALSE);
  if  (X60Qx_110.fld_0) {
    result_103.fld_0 = X60Qx_110.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_311 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3354 = X60Qx_110.fld_1;
          {
            if  (destX60Qh_3354) {
              NB8 X60QxX60Qh_3355 = arcDec_0_sysvq0asl((&(*destX60Qh_3354).r_00));
              if  (X60QxX60Qh_3355) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3354).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3354);}
              ;}
            ;
            returnLabelX60Qh_3356: ;}}
        returnLabelX60Qh_3353: ;}}
    exc_0_sysvq0asl = X60QexitExc_311;
    return result_103;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = atan2_0_funtz6gny(X60Qx_110.fld_1, x2_103);
  if  (X60QcanRaise_0.fld_0) {
    result_103.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_312 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3359 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3359) {
              NB8 X60QxX60Qh_3360 = arcDec_0_sysvq0asl((&(*destX60Qh_3359).r_00));
              if  (X60QxX60Qh_3360) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3359).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3359);}
              ;}
            ;
            returnLabelX60Qh_3361: ;}}
        returnLabelX60Qh_3358: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3364 = X60Qx_110.fld_1;
          {
            if  (destX60Qh_3364) {
              NB8 X60QxX60Qh_3365 = arcDec_0_sysvq0asl((&(*destX60Qh_3364).r_00));
              if  (X60QxX60Qh_3365) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3364).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3364);}
              ;}
            ;
            returnLabelX60Qh_3366: ;}}
        returnLabelX60Qh_3363: ;}}
    exc_0_sysvq0asl = X60QexitExc_312;
    return result_103;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_106 = (&result_103.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3367 = (*X60Qlhs_106);
    {
      if  (destX60Qh_3367) {
        NB8 X60QxX60Qh_3368 = arcDec_0_sysvq0asl((&(*destX60Qh_3367).r_00));
        if  (X60QxX60Qh_3368) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3367).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3367);}
        ;}
      ;
      returnLabelX60Qh_3369: ;}}
  (*X60Qlhs_106) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3370 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3370) = NIM_NIL;
      returnLabelX60Qh_3371: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_313 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3374 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3374) {
            NB8 X60QxX60Qh_3375 = arcDec_0_sysvq0asl((&(*destX60Qh_3374).r_00));
            if  (X60QxX60Qh_3375) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3374).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3374);}
            ;}
          ;
          returnLabelX60Qh_3376: ;}}
      returnLabelX60Qh_3373: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3379 = X60Qx_110.fld_1;
        {
          if  (destX60Qh_3379) {
            NB8 X60QxX60Qh_3380 = arcDec_0_sysvq0asl((&(*destX60Qh_3379).r_00));
            if  (X60QxX60Qh_3380) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3379).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3379);}
            ;}
          ;
          returnLabelX60Qh_3381: ;}}
      returnLabelX60Qh_3378: ;}}
  exc_0_sysvq0asl = X60QexitExc_313;
  return result_103;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm hypot_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_104, NF64 x2_104){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_104;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3384 = (&(*(&result_104)).fld_1);
        {
          (*destX60Qh_3384) = NIM_NIL;
          returnLabelX60Qh_3385: ;}}
      returnLabelX60Qh_3383: ;}}
  result_104.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_111 = beside_1_bes7hmm4v1(x1_104, x2_104);
  if  (X60Qx_111.fld_0) {
    result_104.fld_0 = X60Qx_111.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_314 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3388 = X60Qx_111.fld_1;
          {
            if  (destX60Qh_3388) {
              NB8 X60QxX60Qh_3389 = arcDec_0_sysvq0asl((&(*destX60Qh_3388).r_00));
              if  (X60QxX60Qh_3389) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3388).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3388);}
              ;}
            ;
            returnLabelX60Qh_3390: ;}}
        returnLabelX60Qh_3387: ;}}
    exc_0_sysvq0asl = X60QexitExc_314;
    return result_104;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = hypot_0_funtz6gny(x1_104, X60Qx_111.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_104.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_315 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3393 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3393) {
              NB8 X60QxX60Qh_3394 = arcDec_0_sysvq0asl((&(*destX60Qh_3393).r_00));
              if  (X60QxX60Qh_3394) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3393).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3393);}
              ;}
            ;
            returnLabelX60Qh_3395: ;}}
        returnLabelX60Qh_3392: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3398 = X60Qx_111.fld_1;
          {
            if  (destX60Qh_3398) {
              NB8 X60QxX60Qh_3399 = arcDec_0_sysvq0asl((&(*destX60Qh_3398).r_00));
              if  (X60QxX60Qh_3399) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3398).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3398);}
              ;}
            ;
            returnLabelX60Qh_3400: ;}}
        returnLabelX60Qh_3397: ;}}
    exc_0_sysvq0asl = X60QexitExc_315;
    return result_104;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_107 = (&result_104.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3401 = (*X60Qlhs_107);
    {
      if  (destX60Qh_3401) {
        NB8 X60QxX60Qh_3402 = arcDec_0_sysvq0asl((&(*destX60Qh_3401).r_00));
        if  (X60QxX60Qh_3402) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3401).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3401);}
        ;}
      ;
      returnLabelX60Qh_3403: ;}}
  (*X60Qlhs_107) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3404 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3404) = NIM_NIL;
      returnLabelX60Qh_3405: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_316 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3408 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3408) {
            NB8 X60QxX60Qh_3409 = arcDec_0_sysvq0asl((&(*destX60Qh_3408).r_00));
            if  (X60QxX60Qh_3409) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3408).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3408);}
            ;}
          ;
          returnLabelX60Qh_3410: ;}}
      returnLabelX60Qh_3407: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3413 = X60Qx_111.fld_1;
        {
          if  (destX60Qh_3413) {
            NB8 X60QxX60Qh_3414 = arcDec_0_sysvq0asl((&(*destX60Qh_3413).r_00));
            if  (X60QxX60Qh_3414) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3413).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3413);}
            ;}
          ;
          returnLabelX60Qh_3415: ;}}
      returnLabelX60Qh_3412: ;}}
  exc_0_sysvq0asl = X60QexitExc_316;
  return result_104;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm hypot_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_105, NI64 x2_105){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_105;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3418 = (&(*(&result_105)).fld_1);
        {
          (*destX60Qh_3418) = NIM_NIL;
          returnLabelX60Qh_3419: ;}}
      returnLabelX60Qh_3417: ;}}
  result_105.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_112 = beside_2_bes7hmm4v1(x1_105, x2_105, NIM_FALSE);
  if  (X60Qx_112.fld_0) {
    result_105.fld_0 = X60Qx_112.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_317 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3422 = X60Qx_112.fld_1;
          {
            if  (destX60Qh_3422) {
              NB8 X60QxX60Qh_3423 = arcDec_0_sysvq0asl((&(*destX60Qh_3422).r_00));
              if  (X60QxX60Qh_3423) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3422).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3422);}
              ;}
            ;
            returnLabelX60Qh_3424: ;}}
        returnLabelX60Qh_3421: ;}}
    exc_0_sysvq0asl = X60QexitExc_317;
    return result_105;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = hypot_0_funtz6gny(x1_105, X60Qx_112.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_105.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_318 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3427 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3427) {
              NB8 X60QxX60Qh_3428 = arcDec_0_sysvq0asl((&(*destX60Qh_3427).r_00));
              if  (X60QxX60Qh_3428) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3427).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3427);}
              ;}
            ;
            returnLabelX60Qh_3429: ;}}
        returnLabelX60Qh_3426: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3432 = X60Qx_112.fld_1;
          {
            if  (destX60Qh_3432) {
              NB8 X60QxX60Qh_3433 = arcDec_0_sysvq0asl((&(*destX60Qh_3432).r_00));
              if  (X60QxX60Qh_3433) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3432).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3432);}
              ;}
            ;
            returnLabelX60Qh_3434: ;}}
        returnLabelX60Qh_3431: ;}}
    exc_0_sysvq0asl = X60QexitExc_318;
    return result_105;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_108 = (&result_105.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3435 = (*X60Qlhs_108);
    {
      if  (destX60Qh_3435) {
        NB8 X60QxX60Qh_3436 = arcDec_0_sysvq0asl((&(*destX60Qh_3435).r_00));
        if  (X60QxX60Qh_3436) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3435).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3435);}
        ;}
      ;
      returnLabelX60Qh_3437: ;}}
  (*X60Qlhs_108) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3438 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3438) = NIM_NIL;
      returnLabelX60Qh_3439: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_319 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3442 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3442) {
            NB8 X60QxX60Qh_3443 = arcDec_0_sysvq0asl((&(*destX60Qh_3442).r_00));
            if  (X60QxX60Qh_3443) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3442).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3442);}
            ;}
          ;
          returnLabelX60Qh_3444: ;}}
      returnLabelX60Qh_3441: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3447 = X60Qx_112.fld_1;
        {
          if  (destX60Qh_3447) {
            NB8 X60QxX60Qh_3448 = arcDec_0_sysvq0asl((&(*destX60Qh_3447).r_00));
            if  (X60QxX60Qh_3448) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3447).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3447);}
            ;}
          ;
          returnLabelX60Qh_3449: ;}}
      returnLabelX60Qh_3446: ;}}
  exc_0_sysvq0asl = X60QexitExc_319;
  return result_105;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm hypot_2_witlvx8bf(NF64 x1_106, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_106){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_106;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3452 = (&(*(&result_106)).fld_1);
        {
          (*destX60Qh_3452) = NIM_NIL;
          returnLabelX60Qh_3453: ;}}
      returnLabelX60Qh_3451: ;}}
  result_106.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_113 = beside_1_bes7hmm4v1(x2_106, x1_106);
  if  (X60Qx_113.fld_0) {
    result_106.fld_0 = X60Qx_113.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_320 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3456 = X60Qx_113.fld_1;
          {
            if  (destX60Qh_3456) {
              NB8 X60QxX60Qh_3457 = arcDec_0_sysvq0asl((&(*destX60Qh_3456).r_00));
              if  (X60QxX60Qh_3457) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3456).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3456);}
              ;}
            ;
            returnLabelX60Qh_3458: ;}}
        returnLabelX60Qh_3455: ;}}
    exc_0_sysvq0asl = X60QexitExc_320;
    return result_106;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = hypot_0_funtz6gny(X60Qx_113.fld_1, x2_106);
  if  (X60QcanRaise_0.fld_0) {
    result_106.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_321 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3461 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3461) {
              NB8 X60QxX60Qh_3462 = arcDec_0_sysvq0asl((&(*destX60Qh_3461).r_00));
              if  (X60QxX60Qh_3462) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3461).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3461);}
              ;}
            ;
            returnLabelX60Qh_3463: ;}}
        returnLabelX60Qh_3460: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3466 = X60Qx_113.fld_1;
          {
            if  (destX60Qh_3466) {
              NB8 X60QxX60Qh_3467 = arcDec_0_sysvq0asl((&(*destX60Qh_3466).r_00));
              if  (X60QxX60Qh_3467) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3466).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3466);}
              ;}
            ;
            returnLabelX60Qh_3468: ;}}
        returnLabelX60Qh_3465: ;}}
    exc_0_sysvq0asl = X60QexitExc_321;
    return result_106;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_109 = (&result_106.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3469 = (*X60Qlhs_109);
    {
      if  (destX60Qh_3469) {
        NB8 X60QxX60Qh_3470 = arcDec_0_sysvq0asl((&(*destX60Qh_3469).r_00));
        if  (X60QxX60Qh_3470) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3469).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3469);}
        ;}
      ;
      returnLabelX60Qh_3471: ;}}
  (*X60Qlhs_109) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3472 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3472) = NIM_NIL;
      returnLabelX60Qh_3473: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_322 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3476 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3476) {
            NB8 X60QxX60Qh_3477 = arcDec_0_sysvq0asl((&(*destX60Qh_3476).r_00));
            if  (X60QxX60Qh_3477) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3476).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3476);}
            ;}
          ;
          returnLabelX60Qh_3478: ;}}
      returnLabelX60Qh_3475: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3481 = X60Qx_113.fld_1;
        {
          if  (destX60Qh_3481) {
            NB8 X60QxX60Qh_3482 = arcDec_0_sysvq0asl((&(*destX60Qh_3481).r_00));
            if  (X60QxX60Qh_3482) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3481).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3481);}
            ;}
          ;
          returnLabelX60Qh_3483: ;}}
      returnLabelX60Qh_3480: ;}}
  exc_0_sysvq0asl = X60QexitExc_322;
  return result_106;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm hypot_3_witlvx8bf(NI64 x1_107, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_107){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_107;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3486 = (&(*(&result_107)).fld_1);
        {
          (*destX60Qh_3486) = NIM_NIL;
          returnLabelX60Qh_3487: ;}}
      returnLabelX60Qh_3485: ;}}
  result_107.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_114 = beside_2_bes7hmm4v1(x2_107, x1_107, NIM_FALSE);
  if  (X60Qx_114.fld_0) {
    result_107.fld_0 = X60Qx_114.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_323 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3490 = X60Qx_114.fld_1;
          {
            if  (destX60Qh_3490) {
              NB8 X60QxX60Qh_3491 = arcDec_0_sysvq0asl((&(*destX60Qh_3490).r_00));
              if  (X60QxX60Qh_3491) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3490).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3490);}
              ;}
            ;
            returnLabelX60Qh_3492: ;}}
        returnLabelX60Qh_3489: ;}}
    exc_0_sysvq0asl = X60QexitExc_323;
    return result_107;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = hypot_0_funtz6gny(X60Qx_114.fld_1, x2_107);
  if  (X60QcanRaise_0.fld_0) {
    result_107.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_324 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3495 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3495) {
              NB8 X60QxX60Qh_3496 = arcDec_0_sysvq0asl((&(*destX60Qh_3495).r_00));
              if  (X60QxX60Qh_3496) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3495).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3495);}
              ;}
            ;
            returnLabelX60Qh_3497: ;}}
        returnLabelX60Qh_3494: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3500 = X60Qx_114.fld_1;
          {
            if  (destX60Qh_3500) {
              NB8 X60QxX60Qh_3501 = arcDec_0_sysvq0asl((&(*destX60Qh_3500).r_00));
              if  (X60QxX60Qh_3501) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3500).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3500);}
              ;}
            ;
            returnLabelX60Qh_3502: ;}}
        returnLabelX60Qh_3499: ;}}
    exc_0_sysvq0asl = X60QexitExc_324;
    return result_107;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_110 = (&result_107.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3503 = (*X60Qlhs_110);
    {
      if  (destX60Qh_3503) {
        NB8 X60QxX60Qh_3504 = arcDec_0_sysvq0asl((&(*destX60Qh_3503).r_00));
        if  (X60QxX60Qh_3504) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3503).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3503);}
        ;}
      ;
      returnLabelX60Qh_3505: ;}}
  (*X60Qlhs_110) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3506 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3506) = NIM_NIL;
      returnLabelX60Qh_3507: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_325 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3510 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3510) {
            NB8 X60QxX60Qh_3511 = arcDec_0_sysvq0asl((&(*destX60Qh_3510).r_00));
            if  (X60QxX60Qh_3511) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3510).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3510);}
            ;}
          ;
          returnLabelX60Qh_3512: ;}}
      returnLabelX60Qh_3509: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3515 = X60Qx_114.fld_1;
        {
          if  (destX60Qh_3515) {
            NB8 X60QxX60Qh_3516 = arcDec_0_sysvq0asl((&(*destX60Qh_3515).r_00));
            if  (X60QxX60Qh_3516) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3515).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3515);}
            ;}
          ;
          returnLabelX60Qh_3517: ;}}
      returnLabelX60Qh_3514: ;}}
  exc_0_sysvq0asl = X60QexitExc_325;
  return result_107;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logaddexp_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_108, NF64 x2_108){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_108;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3520 = (&(*(&result_108)).fld_1);
        {
          (*destX60Qh_3520) = NIM_NIL;
          returnLabelX60Qh_3521: ;}}
      returnLabelX60Qh_3519: ;}}
  result_108.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_115 = beside_1_bes7hmm4v1(x1_108, x2_108);
  if  (X60Qx_115.fld_0) {
    result_108.fld_0 = X60Qx_115.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_326 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3524 = X60Qx_115.fld_1;
          {
            if  (destX60Qh_3524) {
              NB8 X60QxX60Qh_3525 = arcDec_0_sysvq0asl((&(*destX60Qh_3524).r_00));
              if  (X60QxX60Qh_3525) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3524).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3524);}
              ;}
            ;
            returnLabelX60Qh_3526: ;}}
        returnLabelX60Qh_3523: ;}}
    exc_0_sysvq0asl = X60QexitExc_326;
    return result_108;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logaddexp_0_funtz6gny(x1_108, X60Qx_115.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_108.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_327 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3529 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3529) {
              NB8 X60QxX60Qh_3530 = arcDec_0_sysvq0asl((&(*destX60Qh_3529).r_00));
              if  (X60QxX60Qh_3530) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3529).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3529);}
              ;}
            ;
            returnLabelX60Qh_3531: ;}}
        returnLabelX60Qh_3528: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3534 = X60Qx_115.fld_1;
          {
            if  (destX60Qh_3534) {
              NB8 X60QxX60Qh_3535 = arcDec_0_sysvq0asl((&(*destX60Qh_3534).r_00));
              if  (X60QxX60Qh_3535) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3534).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3534);}
              ;}
            ;
            returnLabelX60Qh_3536: ;}}
        returnLabelX60Qh_3533: ;}}
    exc_0_sysvq0asl = X60QexitExc_327;
    return result_108;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_111 = (&result_108.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3537 = (*X60Qlhs_111);
    {
      if  (destX60Qh_3537) {
        NB8 X60QxX60Qh_3538 = arcDec_0_sysvq0asl((&(*destX60Qh_3537).r_00));
        if  (X60QxX60Qh_3538) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3537).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3537);}
        ;}
      ;
      returnLabelX60Qh_3539: ;}}
  (*X60Qlhs_111) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3540 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3540) = NIM_NIL;
      returnLabelX60Qh_3541: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_328 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3544 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3544) {
            NB8 X60QxX60Qh_3545 = arcDec_0_sysvq0asl((&(*destX60Qh_3544).r_00));
            if  (X60QxX60Qh_3545) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3544).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3544);}
            ;}
          ;
          returnLabelX60Qh_3546: ;}}
      returnLabelX60Qh_3543: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3549 = X60Qx_115.fld_1;
        {
          if  (destX60Qh_3549) {
            NB8 X60QxX60Qh_3550 = arcDec_0_sysvq0asl((&(*destX60Qh_3549).r_00));
            if  (X60QxX60Qh_3550) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3549).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3549);}
            ;}
          ;
          returnLabelX60Qh_3551: ;}}
      returnLabelX60Qh_3548: ;}}
  exc_0_sysvq0asl = X60QexitExc_328;
  return result_108;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logaddexp_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_109, NI64 x2_109){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_109;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3554 = (&(*(&result_109)).fld_1);
        {
          (*destX60Qh_3554) = NIM_NIL;
          returnLabelX60Qh_3555: ;}}
      returnLabelX60Qh_3553: ;}}
  result_109.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_116 = beside_2_bes7hmm4v1(x1_109, x2_109, NIM_FALSE);
  if  (X60Qx_116.fld_0) {
    result_109.fld_0 = X60Qx_116.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_329 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3558 = X60Qx_116.fld_1;
          {
            if  (destX60Qh_3558) {
              NB8 X60QxX60Qh_3559 = arcDec_0_sysvq0asl((&(*destX60Qh_3558).r_00));
              if  (X60QxX60Qh_3559) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3558).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3558);}
              ;}
            ;
            returnLabelX60Qh_3560: ;}}
        returnLabelX60Qh_3557: ;}}
    exc_0_sysvq0asl = X60QexitExc_329;
    return result_109;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logaddexp_0_funtz6gny(x1_109, X60Qx_116.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_109.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_330 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3563 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3563) {
              NB8 X60QxX60Qh_3564 = arcDec_0_sysvq0asl((&(*destX60Qh_3563).r_00));
              if  (X60QxX60Qh_3564) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3563).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3563);}
              ;}
            ;
            returnLabelX60Qh_3565: ;}}
        returnLabelX60Qh_3562: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3568 = X60Qx_116.fld_1;
          {
            if  (destX60Qh_3568) {
              NB8 X60QxX60Qh_3569 = arcDec_0_sysvq0asl((&(*destX60Qh_3568).r_00));
              if  (X60QxX60Qh_3569) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3568).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3568);}
              ;}
            ;
            returnLabelX60Qh_3570: ;}}
        returnLabelX60Qh_3567: ;}}
    exc_0_sysvq0asl = X60QexitExc_330;
    return result_109;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_112 = (&result_109.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3571 = (*X60Qlhs_112);
    {
      if  (destX60Qh_3571) {
        NB8 X60QxX60Qh_3572 = arcDec_0_sysvq0asl((&(*destX60Qh_3571).r_00));
        if  (X60QxX60Qh_3572) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3571).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3571);}
        ;}
      ;
      returnLabelX60Qh_3573: ;}}
  (*X60Qlhs_112) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3574 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3574) = NIM_NIL;
      returnLabelX60Qh_3575: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_331 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3578 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3578) {
            NB8 X60QxX60Qh_3579 = arcDec_0_sysvq0asl((&(*destX60Qh_3578).r_00));
            if  (X60QxX60Qh_3579) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3578).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3578);}
            ;}
          ;
          returnLabelX60Qh_3580: ;}}
      returnLabelX60Qh_3577: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3583 = X60Qx_116.fld_1;
        {
          if  (destX60Qh_3583) {
            NB8 X60QxX60Qh_3584 = arcDec_0_sysvq0asl((&(*destX60Qh_3583).r_00));
            if  (X60QxX60Qh_3584) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3583).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3583);}
            ;}
          ;
          returnLabelX60Qh_3585: ;}}
      returnLabelX60Qh_3582: ;}}
  exc_0_sysvq0asl = X60QexitExc_331;
  return result_109;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logaddexp_2_witlvx8bf(NF64 x1_110, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_110){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_110;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3588 = (&(*(&result_110)).fld_1);
        {
          (*destX60Qh_3588) = NIM_NIL;
          returnLabelX60Qh_3589: ;}}
      returnLabelX60Qh_3587: ;}}
  result_110.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_117 = beside_1_bes7hmm4v1(x2_110, x1_110);
  if  (X60Qx_117.fld_0) {
    result_110.fld_0 = X60Qx_117.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_332 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3592 = X60Qx_117.fld_1;
          {
            if  (destX60Qh_3592) {
              NB8 X60QxX60Qh_3593 = arcDec_0_sysvq0asl((&(*destX60Qh_3592).r_00));
              if  (X60QxX60Qh_3593) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3592).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3592);}
              ;}
            ;
            returnLabelX60Qh_3594: ;}}
        returnLabelX60Qh_3591: ;}}
    exc_0_sysvq0asl = X60QexitExc_332;
    return result_110;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logaddexp_0_funtz6gny(X60Qx_117.fld_1, x2_110);
  if  (X60QcanRaise_0.fld_0) {
    result_110.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_333 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3597 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3597) {
              NB8 X60QxX60Qh_3598 = arcDec_0_sysvq0asl((&(*destX60Qh_3597).r_00));
              if  (X60QxX60Qh_3598) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3597).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3597);}
              ;}
            ;
            returnLabelX60Qh_3599: ;}}
        returnLabelX60Qh_3596: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3602 = X60Qx_117.fld_1;
          {
            if  (destX60Qh_3602) {
              NB8 X60QxX60Qh_3603 = arcDec_0_sysvq0asl((&(*destX60Qh_3602).r_00));
              if  (X60QxX60Qh_3603) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3602).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3602);}
              ;}
            ;
            returnLabelX60Qh_3604: ;}}
        returnLabelX60Qh_3601: ;}}
    exc_0_sysvq0asl = X60QexitExc_333;
    return result_110;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_113 = (&result_110.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3605 = (*X60Qlhs_113);
    {
      if  (destX60Qh_3605) {
        NB8 X60QxX60Qh_3606 = arcDec_0_sysvq0asl((&(*destX60Qh_3605).r_00));
        if  (X60QxX60Qh_3606) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3605).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3605);}
        ;}
      ;
      returnLabelX60Qh_3607: ;}}
  (*X60Qlhs_113) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3608 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3608) = NIM_NIL;
      returnLabelX60Qh_3609: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_334 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3612 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3612) {
            NB8 X60QxX60Qh_3613 = arcDec_0_sysvq0asl((&(*destX60Qh_3612).r_00));
            if  (X60QxX60Qh_3613) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3612).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3612);}
            ;}
          ;
          returnLabelX60Qh_3614: ;}}
      returnLabelX60Qh_3611: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3617 = X60Qx_117.fld_1;
        {
          if  (destX60Qh_3617) {
            NB8 X60QxX60Qh_3618 = arcDec_0_sysvq0asl((&(*destX60Qh_3617).r_00));
            if  (X60QxX60Qh_3618) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3617).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3617);}
            ;}
          ;
          returnLabelX60Qh_3619: ;}}
      returnLabelX60Qh_3616: ;}}
  exc_0_sysvq0asl = X60QexitExc_334;
  return result_110;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logaddexp_3_witlvx8bf(NI64 x1_111, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_111){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_111;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3622 = (&(*(&result_111)).fld_1);
        {
          (*destX60Qh_3622) = NIM_NIL;
          returnLabelX60Qh_3623: ;}}
      returnLabelX60Qh_3621: ;}}
  result_111.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_118 = beside_2_bes7hmm4v1(x2_111, x1_111, NIM_FALSE);
  if  (X60Qx_118.fld_0) {
    result_111.fld_0 = X60Qx_118.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_335 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3626 = X60Qx_118.fld_1;
          {
            if  (destX60Qh_3626) {
              NB8 X60QxX60Qh_3627 = arcDec_0_sysvq0asl((&(*destX60Qh_3626).r_00));
              if  (X60QxX60Qh_3627) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3626).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3626);}
              ;}
            ;
            returnLabelX60Qh_3628: ;}}
        returnLabelX60Qh_3625: ;}}
    exc_0_sysvq0asl = X60QexitExc_335;
    return result_111;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logaddexp_0_funtz6gny(X60Qx_118.fld_1, x2_111);
  if  (X60QcanRaise_0.fld_0) {
    result_111.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_336 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3631 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3631) {
              NB8 X60QxX60Qh_3632 = arcDec_0_sysvq0asl((&(*destX60Qh_3631).r_00));
              if  (X60QxX60Qh_3632) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3631).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3631);}
              ;}
            ;
            returnLabelX60Qh_3633: ;}}
        returnLabelX60Qh_3630: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3636 = X60Qx_118.fld_1;
          {
            if  (destX60Qh_3636) {
              NB8 X60QxX60Qh_3637 = arcDec_0_sysvq0asl((&(*destX60Qh_3636).r_00));
              if  (X60QxX60Qh_3637) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3636).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3636);}
              ;}
            ;
            returnLabelX60Qh_3638: ;}}
        returnLabelX60Qh_3635: ;}}
    exc_0_sysvq0asl = X60QexitExc_336;
    return result_111;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_114 = (&result_111.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3639 = (*X60Qlhs_114);
    {
      if  (destX60Qh_3639) {
        NB8 X60QxX60Qh_3640 = arcDec_0_sysvq0asl((&(*destX60Qh_3639).r_00));
        if  (X60QxX60Qh_3640) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3639).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3639);}
        ;}
      ;
      returnLabelX60Qh_3641: ;}}
  (*X60Qlhs_114) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3642 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3642) = NIM_NIL;
      returnLabelX60Qh_3643: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_337 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3646 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3646) {
            NB8 X60QxX60Qh_3647 = arcDec_0_sysvq0asl((&(*destX60Qh_3646).r_00));
            if  (X60QxX60Qh_3647) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3646).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3646);}
            ;}
          ;
          returnLabelX60Qh_3648: ;}}
      returnLabelX60Qh_3645: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3651 = X60Qx_118.fld_1;
        {
          if  (destX60Qh_3651) {
            NB8 X60QxX60Qh_3652 = arcDec_0_sysvq0asl((&(*destX60Qh_3651).r_00));
            if  (X60QxX60Qh_3652) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3651).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3651);}
            ;}
          ;
          returnLabelX60Qh_3653: ;}}
      returnLabelX60Qh_3650: ;}}
  exc_0_sysvq0asl = X60QexitExc_337;
  return result_111;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copysign_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_112, NF64 x2_112){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_112;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3656 = (&(*(&result_112)).fld_1);
        {
          (*destX60Qh_3656) = NIM_NIL;
          returnLabelX60Qh_3657: ;}}
      returnLabelX60Qh_3655: ;}}
  result_112.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_119 = beside_1_bes7hmm4v1(x1_112, x2_112);
  if  (X60Qx_119.fld_0) {
    result_112.fld_0 = X60Qx_119.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_338 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3660 = X60Qx_119.fld_1;
          {
            if  (destX60Qh_3660) {
              NB8 X60QxX60Qh_3661 = arcDec_0_sysvq0asl((&(*destX60Qh_3660).r_00));
              if  (X60QxX60Qh_3661) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3660).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3660);}
              ;}
            ;
            returnLabelX60Qh_3662: ;}}
        returnLabelX60Qh_3659: ;}}
    exc_0_sysvq0asl = X60QexitExc_338;
    return result_112;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copysign_0_funtz6gny(x1_112, X60Qx_119.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_112.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_339 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3665 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3665) {
              NB8 X60QxX60Qh_3666 = arcDec_0_sysvq0asl((&(*destX60Qh_3665).r_00));
              if  (X60QxX60Qh_3666) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3665).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3665);}
              ;}
            ;
            returnLabelX60Qh_3667: ;}}
        returnLabelX60Qh_3664: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3670 = X60Qx_119.fld_1;
          {
            if  (destX60Qh_3670) {
              NB8 X60QxX60Qh_3671 = arcDec_0_sysvq0asl((&(*destX60Qh_3670).r_00));
              if  (X60QxX60Qh_3671) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3670).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3670);}
              ;}
            ;
            returnLabelX60Qh_3672: ;}}
        returnLabelX60Qh_3669: ;}}
    exc_0_sysvq0asl = X60QexitExc_339;
    return result_112;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_115 = (&result_112.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3673 = (*X60Qlhs_115);
    {
      if  (destX60Qh_3673) {
        NB8 X60QxX60Qh_3674 = arcDec_0_sysvq0asl((&(*destX60Qh_3673).r_00));
        if  (X60QxX60Qh_3674) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3673).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3673);}
        ;}
      ;
      returnLabelX60Qh_3675: ;}}
  (*X60Qlhs_115) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3676 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3676) = NIM_NIL;
      returnLabelX60Qh_3677: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_340 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3680 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3680) {
            NB8 X60QxX60Qh_3681 = arcDec_0_sysvq0asl((&(*destX60Qh_3680).r_00));
            if  (X60QxX60Qh_3681) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3680).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3680);}
            ;}
          ;
          returnLabelX60Qh_3682: ;}}
      returnLabelX60Qh_3679: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3685 = X60Qx_119.fld_1;
        {
          if  (destX60Qh_3685) {
            NB8 X60QxX60Qh_3686 = arcDec_0_sysvq0asl((&(*destX60Qh_3685).r_00));
            if  (X60QxX60Qh_3686) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3685).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3685);}
            ;}
          ;
          returnLabelX60Qh_3687: ;}}
      returnLabelX60Qh_3684: ;}}
  exc_0_sysvq0asl = X60QexitExc_340;
  return result_112;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copysign_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_113, NI64 x2_113){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_113;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3690 = (&(*(&result_113)).fld_1);
        {
          (*destX60Qh_3690) = NIM_NIL;
          returnLabelX60Qh_3691: ;}}
      returnLabelX60Qh_3689: ;}}
  result_113.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_120 = beside_2_bes7hmm4v1(x1_113, x2_113, NIM_FALSE);
  if  (X60Qx_120.fld_0) {
    result_113.fld_0 = X60Qx_120.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_341 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3694 = X60Qx_120.fld_1;
          {
            if  (destX60Qh_3694) {
              NB8 X60QxX60Qh_3695 = arcDec_0_sysvq0asl((&(*destX60Qh_3694).r_00));
              if  (X60QxX60Qh_3695) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3694).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3694);}
              ;}
            ;
            returnLabelX60Qh_3696: ;}}
        returnLabelX60Qh_3693: ;}}
    exc_0_sysvq0asl = X60QexitExc_341;
    return result_113;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copysign_0_funtz6gny(x1_113, X60Qx_120.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_113.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_342 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3699 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3699) {
              NB8 X60QxX60Qh_3700 = arcDec_0_sysvq0asl((&(*destX60Qh_3699).r_00));
              if  (X60QxX60Qh_3700) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3699).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3699);}
              ;}
            ;
            returnLabelX60Qh_3701: ;}}
        returnLabelX60Qh_3698: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3704 = X60Qx_120.fld_1;
          {
            if  (destX60Qh_3704) {
              NB8 X60QxX60Qh_3705 = arcDec_0_sysvq0asl((&(*destX60Qh_3704).r_00));
              if  (X60QxX60Qh_3705) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3704).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3704);}
              ;}
            ;
            returnLabelX60Qh_3706: ;}}
        returnLabelX60Qh_3703: ;}}
    exc_0_sysvq0asl = X60QexitExc_342;
    return result_113;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_116 = (&result_113.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3707 = (*X60Qlhs_116);
    {
      if  (destX60Qh_3707) {
        NB8 X60QxX60Qh_3708 = arcDec_0_sysvq0asl((&(*destX60Qh_3707).r_00));
        if  (X60QxX60Qh_3708) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3707).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3707);}
        ;}
      ;
      returnLabelX60Qh_3709: ;}}
  (*X60Qlhs_116) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3710 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3710) = NIM_NIL;
      returnLabelX60Qh_3711: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_343 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3714 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3714) {
            NB8 X60QxX60Qh_3715 = arcDec_0_sysvq0asl((&(*destX60Qh_3714).r_00));
            if  (X60QxX60Qh_3715) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3714).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3714);}
            ;}
          ;
          returnLabelX60Qh_3716: ;}}
      returnLabelX60Qh_3713: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3719 = X60Qx_120.fld_1;
        {
          if  (destX60Qh_3719) {
            NB8 X60QxX60Qh_3720 = arcDec_0_sysvq0asl((&(*destX60Qh_3719).r_00));
            if  (X60QxX60Qh_3720) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3719).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3719);}
            ;}
          ;
          returnLabelX60Qh_3721: ;}}
      returnLabelX60Qh_3718: ;}}
  exc_0_sysvq0asl = X60QexitExc_343;
  return result_113;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copysign_2_witlvx8bf(NF64 x1_114, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_114){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_114;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3724 = (&(*(&result_114)).fld_1);
        {
          (*destX60Qh_3724) = NIM_NIL;
          returnLabelX60Qh_3725: ;}}
      returnLabelX60Qh_3723: ;}}
  result_114.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_121 = beside_1_bes7hmm4v1(x2_114, x1_114);
  if  (X60Qx_121.fld_0) {
    result_114.fld_0 = X60Qx_121.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_344 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3728 = X60Qx_121.fld_1;
          {
            if  (destX60Qh_3728) {
              NB8 X60QxX60Qh_3729 = arcDec_0_sysvq0asl((&(*destX60Qh_3728).r_00));
              if  (X60QxX60Qh_3729) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3728).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3728);}
              ;}
            ;
            returnLabelX60Qh_3730: ;}}
        returnLabelX60Qh_3727: ;}}
    exc_0_sysvq0asl = X60QexitExc_344;
    return result_114;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copysign_0_funtz6gny(X60Qx_121.fld_1, x2_114);
  if  (X60QcanRaise_0.fld_0) {
    result_114.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_345 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3733 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3733) {
              NB8 X60QxX60Qh_3734 = arcDec_0_sysvq0asl((&(*destX60Qh_3733).r_00));
              if  (X60QxX60Qh_3734) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3733).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3733);}
              ;}
            ;
            returnLabelX60Qh_3735: ;}}
        returnLabelX60Qh_3732: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3738 = X60Qx_121.fld_1;
          {
            if  (destX60Qh_3738) {
              NB8 X60QxX60Qh_3739 = arcDec_0_sysvq0asl((&(*destX60Qh_3738).r_00));
              if  (X60QxX60Qh_3739) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3738).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3738);}
              ;}
            ;
            returnLabelX60Qh_3740: ;}}
        returnLabelX60Qh_3737: ;}}
    exc_0_sysvq0asl = X60QexitExc_345;
    return result_114;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_117 = (&result_114.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3741 = (*X60Qlhs_117);
    {
      if  (destX60Qh_3741) {
        NB8 X60QxX60Qh_3742 = arcDec_0_sysvq0asl((&(*destX60Qh_3741).r_00));
        if  (X60QxX60Qh_3742) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3741).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3741);}
        ;}
      ;
      returnLabelX60Qh_3743: ;}}
  (*X60Qlhs_117) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3744 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3744) = NIM_NIL;
      returnLabelX60Qh_3745: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_346 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3748 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3748) {
            NB8 X60QxX60Qh_3749 = arcDec_0_sysvq0asl((&(*destX60Qh_3748).r_00));
            if  (X60QxX60Qh_3749) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3748).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3748);}
            ;}
          ;
          returnLabelX60Qh_3750: ;}}
      returnLabelX60Qh_3747: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3753 = X60Qx_121.fld_1;
        {
          if  (destX60Qh_3753) {
            NB8 X60QxX60Qh_3754 = arcDec_0_sysvq0asl((&(*destX60Qh_3753).r_00));
            if  (X60QxX60Qh_3754) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3753).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3753);}
            ;}
          ;
          returnLabelX60Qh_3755: ;}}
      returnLabelX60Qh_3752: ;}}
  exc_0_sysvq0asl = X60QexitExc_346;
  return result_114;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copysign_3_witlvx8bf(NI64 x1_115, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_115){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_115;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3758 = (&(*(&result_115)).fld_1);
        {
          (*destX60Qh_3758) = NIM_NIL;
          returnLabelX60Qh_3759: ;}}
      returnLabelX60Qh_3757: ;}}
  result_115.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_122 = beside_2_bes7hmm4v1(x2_115, x1_115, NIM_FALSE);
  if  (X60Qx_122.fld_0) {
    result_115.fld_0 = X60Qx_122.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_347 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3762 = X60Qx_122.fld_1;
          {
            if  (destX60Qh_3762) {
              NB8 X60QxX60Qh_3763 = arcDec_0_sysvq0asl((&(*destX60Qh_3762).r_00));
              if  (X60QxX60Qh_3763) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3762).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3762);}
              ;}
            ;
            returnLabelX60Qh_3764: ;}}
        returnLabelX60Qh_3761: ;}}
    exc_0_sysvq0asl = X60QexitExc_347;
    return result_115;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copysign_0_funtz6gny(X60Qx_122.fld_1, x2_115);
  if  (X60QcanRaise_0.fld_0) {
    result_115.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_348 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3767 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3767) {
              NB8 X60QxX60Qh_3768 = arcDec_0_sysvq0asl((&(*destX60Qh_3767).r_00));
              if  (X60QxX60Qh_3768) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3767).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3767);}
              ;}
            ;
            returnLabelX60Qh_3769: ;}}
        returnLabelX60Qh_3766: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3772 = X60Qx_122.fld_1;
          {
            if  (destX60Qh_3772) {
              NB8 X60QxX60Qh_3773 = arcDec_0_sysvq0asl((&(*destX60Qh_3772).r_00));
              if  (X60QxX60Qh_3773) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3772).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3772);}
              ;}
            ;
            returnLabelX60Qh_3774: ;}}
        returnLabelX60Qh_3771: ;}}
    exc_0_sysvq0asl = X60QexitExc_348;
    return result_115;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_118 = (&result_115.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3775 = (*X60Qlhs_118);
    {
      if  (destX60Qh_3775) {
        NB8 X60QxX60Qh_3776 = arcDec_0_sysvq0asl((&(*destX60Qh_3775).r_00));
        if  (X60QxX60Qh_3776) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3775).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3775);}
        ;}
      ;
      returnLabelX60Qh_3777: ;}}
  (*X60Qlhs_118) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3778 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3778) = NIM_NIL;
      returnLabelX60Qh_3779: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_349 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3782 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3782) {
            NB8 X60QxX60Qh_3783 = arcDec_0_sysvq0asl((&(*destX60Qh_3782).r_00));
            if  (X60QxX60Qh_3783) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3782).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3782);}
            ;}
          ;
          returnLabelX60Qh_3784: ;}}
      returnLabelX60Qh_3781: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3787 = X60Qx_122.fld_1;
        {
          if  (destX60Qh_3787) {
            NB8 X60QxX60Qh_3788 = arcDec_0_sysvq0asl((&(*destX60Qh_3787).r_00));
            if  (X60QxX60Qh_3788) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3787).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3787);}
            ;}
          ;
          returnLabelX60Qh_3789: ;}}
      returnLabelX60Qh_3786: ;}}
  exc_0_sysvq0asl = X60QexitExc_349;
  return result_115;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm nextafter_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_116, NF64 x2_116){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_116;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3792 = (&(*(&result_116)).fld_1);
        {
          (*destX60Qh_3792) = NIM_NIL;
          returnLabelX60Qh_3793: ;}}
      returnLabelX60Qh_3791: ;}}
  result_116.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_123 = beside_1_bes7hmm4v1(x1_116, x2_116);
  if  (X60Qx_123.fld_0) {
    result_116.fld_0 = X60Qx_123.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_350 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3796 = X60Qx_123.fld_1;
          {
            if  (destX60Qh_3796) {
              NB8 X60QxX60Qh_3797 = arcDec_0_sysvq0asl((&(*destX60Qh_3796).r_00));
              if  (X60QxX60Qh_3797) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3796).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3796);}
              ;}
            ;
            returnLabelX60Qh_3798: ;}}
        returnLabelX60Qh_3795: ;}}
    exc_0_sysvq0asl = X60QexitExc_350;
    return result_116;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = nextafter_0_funtz6gny(x1_116, X60Qx_123.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_116.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_351 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3801 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3801) {
              NB8 X60QxX60Qh_3802 = arcDec_0_sysvq0asl((&(*destX60Qh_3801).r_00));
              if  (X60QxX60Qh_3802) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3801).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3801);}
              ;}
            ;
            returnLabelX60Qh_3803: ;}}
        returnLabelX60Qh_3800: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3806 = X60Qx_123.fld_1;
          {
            if  (destX60Qh_3806) {
              NB8 X60QxX60Qh_3807 = arcDec_0_sysvq0asl((&(*destX60Qh_3806).r_00));
              if  (X60QxX60Qh_3807) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3806).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3806);}
              ;}
            ;
            returnLabelX60Qh_3808: ;}}
        returnLabelX60Qh_3805: ;}}
    exc_0_sysvq0asl = X60QexitExc_351;
    return result_116;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_119 = (&result_116.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3809 = (*X60Qlhs_119);
    {
      if  (destX60Qh_3809) {
        NB8 X60QxX60Qh_3810 = arcDec_0_sysvq0asl((&(*destX60Qh_3809).r_00));
        if  (X60QxX60Qh_3810) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3809).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3809);}
        ;}
      ;
      returnLabelX60Qh_3811: ;}}
  (*X60Qlhs_119) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3812 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3812) = NIM_NIL;
      returnLabelX60Qh_3813: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_352 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3816 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3816) {
            NB8 X60QxX60Qh_3817 = arcDec_0_sysvq0asl((&(*destX60Qh_3816).r_00));
            if  (X60QxX60Qh_3817) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3816).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3816);}
            ;}
          ;
          returnLabelX60Qh_3818: ;}}
      returnLabelX60Qh_3815: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3821 = X60Qx_123.fld_1;
        {
          if  (destX60Qh_3821) {
            NB8 X60QxX60Qh_3822 = arcDec_0_sysvq0asl((&(*destX60Qh_3821).r_00));
            if  (X60QxX60Qh_3822) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3821).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3821);}
            ;}
          ;
          returnLabelX60Qh_3823: ;}}
      returnLabelX60Qh_3820: ;}}
  exc_0_sysvq0asl = X60QexitExc_352;
  return result_116;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm nextafter_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_117, NI64 x2_117){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_117;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3826 = (&(*(&result_117)).fld_1);
        {
          (*destX60Qh_3826) = NIM_NIL;
          returnLabelX60Qh_3827: ;}}
      returnLabelX60Qh_3825: ;}}
  result_117.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_124 = beside_2_bes7hmm4v1(x1_117, x2_117, NIM_FALSE);
  if  (X60Qx_124.fld_0) {
    result_117.fld_0 = X60Qx_124.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_353 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3830 = X60Qx_124.fld_1;
          {
            if  (destX60Qh_3830) {
              NB8 X60QxX60Qh_3831 = arcDec_0_sysvq0asl((&(*destX60Qh_3830).r_00));
              if  (X60QxX60Qh_3831) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3830).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3830);}
              ;}
            ;
            returnLabelX60Qh_3832: ;}}
        returnLabelX60Qh_3829: ;}}
    exc_0_sysvq0asl = X60QexitExc_353;
    return result_117;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = nextafter_0_funtz6gny(x1_117, X60Qx_124.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_117.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_354 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3835 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3835) {
              NB8 X60QxX60Qh_3836 = arcDec_0_sysvq0asl((&(*destX60Qh_3835).r_00));
              if  (X60QxX60Qh_3836) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3835).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3835);}
              ;}
            ;
            returnLabelX60Qh_3837: ;}}
        returnLabelX60Qh_3834: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3840 = X60Qx_124.fld_1;
          {
            if  (destX60Qh_3840) {
              NB8 X60QxX60Qh_3841 = arcDec_0_sysvq0asl((&(*destX60Qh_3840).r_00));
              if  (X60QxX60Qh_3841) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3840).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3840);}
              ;}
            ;
            returnLabelX60Qh_3842: ;}}
        returnLabelX60Qh_3839: ;}}
    exc_0_sysvq0asl = X60QexitExc_354;
    return result_117;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_120 = (&result_117.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3843 = (*X60Qlhs_120);
    {
      if  (destX60Qh_3843) {
        NB8 X60QxX60Qh_3844 = arcDec_0_sysvq0asl((&(*destX60Qh_3843).r_00));
        if  (X60QxX60Qh_3844) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3843).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3843);}
        ;}
      ;
      returnLabelX60Qh_3845: ;}}
  (*X60Qlhs_120) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3846 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3846) = NIM_NIL;
      returnLabelX60Qh_3847: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_355 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3850 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3850) {
            NB8 X60QxX60Qh_3851 = arcDec_0_sysvq0asl((&(*destX60Qh_3850).r_00));
            if  (X60QxX60Qh_3851) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3850).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3850);}
            ;}
          ;
          returnLabelX60Qh_3852: ;}}
      returnLabelX60Qh_3849: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3855 = X60Qx_124.fld_1;
        {
          if  (destX60Qh_3855) {
            NB8 X60QxX60Qh_3856 = arcDec_0_sysvq0asl((&(*destX60Qh_3855).r_00));
            if  (X60QxX60Qh_3856) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3855).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3855);}
            ;}
          ;
          returnLabelX60Qh_3857: ;}}
      returnLabelX60Qh_3854: ;}}
  exc_0_sysvq0asl = X60QexitExc_355;
  return result_117;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm nextafter_2_witlvx8bf(NF64 x1_118, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_118){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_118;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3860 = (&(*(&result_118)).fld_1);
        {
          (*destX60Qh_3860) = NIM_NIL;
          returnLabelX60Qh_3861: ;}}
      returnLabelX60Qh_3859: ;}}
  result_118.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_125 = beside_1_bes7hmm4v1(x2_118, x1_118);
  if  (X60Qx_125.fld_0) {
    result_118.fld_0 = X60Qx_125.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_356 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3864 = X60Qx_125.fld_1;
          {
            if  (destX60Qh_3864) {
              NB8 X60QxX60Qh_3865 = arcDec_0_sysvq0asl((&(*destX60Qh_3864).r_00));
              if  (X60QxX60Qh_3865) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3864).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3864);}
              ;}
            ;
            returnLabelX60Qh_3866: ;}}
        returnLabelX60Qh_3863: ;}}
    exc_0_sysvq0asl = X60QexitExc_356;
    return result_118;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = nextafter_0_funtz6gny(X60Qx_125.fld_1, x2_118);
  if  (X60QcanRaise_0.fld_0) {
    result_118.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_357 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3869 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3869) {
              NB8 X60QxX60Qh_3870 = arcDec_0_sysvq0asl((&(*destX60Qh_3869).r_00));
              if  (X60QxX60Qh_3870) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3869).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3869);}
              ;}
            ;
            returnLabelX60Qh_3871: ;}}
        returnLabelX60Qh_3868: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3874 = X60Qx_125.fld_1;
          {
            if  (destX60Qh_3874) {
              NB8 X60QxX60Qh_3875 = arcDec_0_sysvq0asl((&(*destX60Qh_3874).r_00));
              if  (X60QxX60Qh_3875) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3874).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3874);}
              ;}
            ;
            returnLabelX60Qh_3876: ;}}
        returnLabelX60Qh_3873: ;}}
    exc_0_sysvq0asl = X60QexitExc_357;
    return result_118;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_121 = (&result_118.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3877 = (*X60Qlhs_121);
    {
      if  (destX60Qh_3877) {
        NB8 X60QxX60Qh_3878 = arcDec_0_sysvq0asl((&(*destX60Qh_3877).r_00));
        if  (X60QxX60Qh_3878) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3877).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3877);}
        ;}
      ;
      returnLabelX60Qh_3879: ;}}
  (*X60Qlhs_121) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3880 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3880) = NIM_NIL;
      returnLabelX60Qh_3881: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_358 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3884 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3884) {
            NB8 X60QxX60Qh_3885 = arcDec_0_sysvq0asl((&(*destX60Qh_3884).r_00));
            if  (X60QxX60Qh_3885) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3884).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3884);}
            ;}
          ;
          returnLabelX60Qh_3886: ;}}
      returnLabelX60Qh_3883: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3889 = X60Qx_125.fld_1;
        {
          if  (destX60Qh_3889) {
            NB8 X60QxX60Qh_3890 = arcDec_0_sysvq0asl((&(*destX60Qh_3889).r_00));
            if  (X60QxX60Qh_3890) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3889).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3889);}
            ;}
          ;
          returnLabelX60Qh_3891: ;}}
      returnLabelX60Qh_3888: ;}}
  exc_0_sysvq0asl = X60QexitExc_358;
  return result_118;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm nextafter_3_witlvx8bf(NI64 x1_119, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_119){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_119;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3894 = (&(*(&result_119)).fld_1);
        {
          (*destX60Qh_3894) = NIM_NIL;
          returnLabelX60Qh_3895: ;}}
      returnLabelX60Qh_3893: ;}}
  result_119.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_126 = beside_2_bes7hmm4v1(x2_119, x1_119, NIM_FALSE);
  if  (X60Qx_126.fld_0) {
    result_119.fld_0 = X60Qx_126.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_359 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3898 = X60Qx_126.fld_1;
          {
            if  (destX60Qh_3898) {
              NB8 X60QxX60Qh_3899 = arcDec_0_sysvq0asl((&(*destX60Qh_3898).r_00));
              if  (X60QxX60Qh_3899) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3898).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3898);}
              ;}
            ;
            returnLabelX60Qh_3900: ;}}
        returnLabelX60Qh_3897: ;}}
    exc_0_sysvq0asl = X60QexitExc_359;
    return result_119;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = nextafter_0_funtz6gny(X60Qx_126.fld_1, x2_119);
  if  (X60QcanRaise_0.fld_0) {
    result_119.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_360 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3903 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3903) {
              NB8 X60QxX60Qh_3904 = arcDec_0_sysvq0asl((&(*destX60Qh_3903).r_00));
              if  (X60QxX60Qh_3904) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3903).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3903);}
              ;}
            ;
            returnLabelX60Qh_3905: ;}}
        returnLabelX60Qh_3902: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3908 = X60Qx_126.fld_1;
          {
            if  (destX60Qh_3908) {
              NB8 X60QxX60Qh_3909 = arcDec_0_sysvq0asl((&(*destX60Qh_3908).r_00));
              if  (X60QxX60Qh_3909) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3908).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3908);}
              ;}
            ;
            returnLabelX60Qh_3910: ;}}
        returnLabelX60Qh_3907: ;}}
    exc_0_sysvq0asl = X60QexitExc_360;
    return result_119;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_122 = (&result_119.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3911 = (*X60Qlhs_122);
    {
      if  (destX60Qh_3911) {
        NB8 X60QxX60Qh_3912 = arcDec_0_sysvq0asl((&(*destX60Qh_3911).r_00));
        if  (X60QxX60Qh_3912) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3911).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3911);}
        ;}
      ;
      returnLabelX60Qh_3913: ;}}
  (*X60Qlhs_122) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3914 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3914) = NIM_NIL;
      returnLabelX60Qh_3915: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_361 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3918 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3918) {
            NB8 X60QxX60Qh_3919 = arcDec_0_sysvq0asl((&(*destX60Qh_3918).r_00));
            if  (X60QxX60Qh_3919) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3918).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3918);}
            ;}
          ;
          returnLabelX60Qh_3920: ;}}
      returnLabelX60Qh_3917: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3923 = X60Qx_126.fld_1;
        {
          if  (destX60Qh_3923) {
            NB8 X60QxX60Qh_3924 = arcDec_0_sysvq0asl((&(*destX60Qh_3923).r_00));
            if  (X60QxX60Qh_3924) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3923).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3923);}
            ;}
          ;
          returnLabelX60Qh_3925: ;}}
      returnLabelX60Qh_3922: ;}}
  exc_0_sysvq0asl = X60QexitExc_361;
  return result_119;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isin_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_120, NI64 x2_120, NB8 invert_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_120;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3928 = (&(*(&result_120)).fld_1);
        {
          (*destX60Qh_3928) = NIM_NIL;
          returnLabelX60Qh_3929: ;}}
      returnLabelX60Qh_3927: ;}}
  result_120.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_127 = beside_2_bes7hmm4v1(x1_120, x2_120, NIM_TRUE);
  if  (X60Qx_127.fld_0) {
    result_120.fld_0 = X60Qx_127.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_362 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3932 = X60Qx_127.fld_1;
          {
            if  (destX60Qh_3932) {
              NB8 X60QxX60Qh_3933 = arcDec_0_sysvq0asl((&(*destX60Qh_3932).r_00));
              if  (X60QxX60Qh_3933) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3932).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3932);}
              ;}
            ;
            returnLabelX60Qh_3934: ;}}
        returnLabelX60Qh_3931: ;}}
    exc_0_sysvq0asl = X60QexitExc_362;
    return result_120;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = isin_0_funtz6gny(x1_120, X60Qx_127.fld_1, invert_0);
  if  (X60QcanRaise_0.fld_0) {
    result_120.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_363 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3937 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3937) {
              NB8 X60QxX60Qh_3938 = arcDec_0_sysvq0asl((&(*destX60Qh_3937).r_00));
              if  (X60QxX60Qh_3938) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3937).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3937);}
              ;}
            ;
            returnLabelX60Qh_3939: ;}}
        returnLabelX60Qh_3936: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3942 = X60Qx_127.fld_1;
          {
            if  (destX60Qh_3942) {
              NB8 X60QxX60Qh_3943 = arcDec_0_sysvq0asl((&(*destX60Qh_3942).r_00));
              if  (X60QxX60Qh_3943) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3942).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3942);}
              ;}
            ;
            returnLabelX60Qh_3944: ;}}
        returnLabelX60Qh_3941: ;}}
    exc_0_sysvq0asl = X60QexitExc_363;
    return result_120;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_123 = (&result_120.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3945 = (*X60Qlhs_123);
    {
      if  (destX60Qh_3945) {
        NB8 X60QxX60Qh_3946 = arcDec_0_sysvq0asl((&(*destX60Qh_3945).r_00));
        if  (X60QxX60Qh_3946) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3945).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3945);}
        ;}
      ;
      returnLabelX60Qh_3947: ;}}
  (*X60Qlhs_123) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3948 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3948) = NIM_NIL;
      returnLabelX60Qh_3949: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_364 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3952 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3952) {
            NB8 X60QxX60Qh_3953 = arcDec_0_sysvq0asl((&(*destX60Qh_3952).r_00));
            if  (X60QxX60Qh_3953) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3952).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3952);}
            ;}
          ;
          returnLabelX60Qh_3954: ;}}
      returnLabelX60Qh_3951: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3957 = X60Qx_127.fld_1;
        {
          if  (destX60Qh_3957) {
            NB8 X60QxX60Qh_3958 = arcDec_0_sysvq0asl((&(*destX60Qh_3957).r_00));
            if  (X60QxX60Qh_3958) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3957).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3957);}
            ;}
          ;
          returnLabelX60Qh_3959: ;}}
      returnLabelX60Qh_3956: ;}}
  exc_0_sysvq0asl = X60QexitExc_364;
  return result_120;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isin_1_witlvx8bf(NI64 x1_121, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_121, NB8 invert_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_121;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3962 = (&(*(&result_121)).fld_1);
        {
          (*destX60Qh_3962) = NIM_NIL;
          returnLabelX60Qh_3963: ;}}
      returnLabelX60Qh_3961: ;}}
  result_121.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_128 = beside_2_bes7hmm4v1(x2_121, x1_121, NIM_TRUE);
  if  (X60Qx_128.fld_0) {
    result_121.fld_0 = X60Qx_128.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_365 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3966 = X60Qx_128.fld_1;
          {
            if  (destX60Qh_3966) {
              NB8 X60QxX60Qh_3967 = arcDec_0_sysvq0asl((&(*destX60Qh_3966).r_00));
              if  (X60QxX60Qh_3967) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3966).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3966);}
              ;}
            ;
            returnLabelX60Qh_3968: ;}}
        returnLabelX60Qh_3965: ;}}
    exc_0_sysvq0asl = X60QexitExc_365;
    return result_121;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = isin_0_funtz6gny(X60Qx_128.fld_1, x2_121, invert_1);
  if  (X60QcanRaise_0.fld_0) {
    result_121.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_366 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3971 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_3971) {
              NB8 X60QxX60Qh_3972 = arcDec_0_sysvq0asl((&(*destX60Qh_3971).r_00));
              if  (X60QxX60Qh_3972) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3971).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3971);}
              ;}
            ;
            returnLabelX60Qh_3973: ;}}
        returnLabelX60Qh_3970: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3976 = X60Qx_128.fld_1;
          {
            if  (destX60Qh_3976) {
              NB8 X60QxX60Qh_3977 = arcDec_0_sysvq0asl((&(*destX60Qh_3976).r_00));
              if  (X60QxX60Qh_3977) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3976).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3976);}
              ;}
            ;
            returnLabelX60Qh_3978: ;}}
        returnLabelX60Qh_3975: ;}}
    exc_0_sysvq0asl = X60QexitExc_366;
    return result_121;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_124 = (&result_121.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3979 = (*X60Qlhs_124);
    {
      if  (destX60Qh_3979) {
        NB8 X60QxX60Qh_3980 = arcDec_0_sysvq0asl((&(*destX60Qh_3979).r_00));
        if  (X60QxX60Qh_3980) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3979).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_3979);}
        ;}
      ;
      returnLabelX60Qh_3981: ;}}
  (*X60Qlhs_124) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3982 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_3982) = NIM_NIL;
      returnLabelX60Qh_3983: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_367 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3986 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_3986) {
            NB8 X60QxX60Qh_3987 = arcDec_0_sysvq0asl((&(*destX60Qh_3986).r_00));
            if  (X60QxX60Qh_3987) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3986).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3986);}
            ;}
          ;
          returnLabelX60Qh_3988: ;}}
      returnLabelX60Qh_3985: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3991 = X60Qx_128.fld_1;
        {
          if  (destX60Qh_3991) {
            NB8 X60QxX60Qh_3992 = arcDec_0_sysvq0asl((&(*destX60Qh_3991).r_00));
            if  (X60QxX60Qh_3992) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3991).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_3991);}
            ;}
          ;
          returnLabelX60Qh_3993: ;}}
      returnLabelX60Qh_3990: ;}}
  exc_0_sysvq0asl = X60QexitExc_367;
  return result_121;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_122, NF64 x2_122){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_122;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3996 = (&(*(&result_122)).fld_1);
        {
          (*destX60Qh_3996) = NIM_NIL;
          returnLabelX60Qh_3997: ;}}
      returnLabelX60Qh_3995: ;}}
  result_122.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = beside_1_bes7hmm4v1(x1_122, x2_122);
  if  (X60Qx_129.fld_0) {
    result_122.fld_0 = X60Qx_129.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_368 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4000 = X60Qx_129.fld_1;
          {
            if  (destX60Qh_4000) {
              NB8 X60QxX60Qh_4001 = arcDec_0_sysvq0asl((&(*destX60Qh_4000).r_00));
              if  (X60QxX60Qh_4001) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4000).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4000);}
              ;}
            ;
            returnLabelX60Qh_4002: ;}}
        returnLabelX60Qh_3999: ;}}
    exc_0_sysvq0asl = X60QexitExc_368;
    return result_122;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(condition_0, x1_122, X60Qx_129.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_122.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_369 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4005 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4005) {
              NB8 X60QxX60Qh_4006 = arcDec_0_sysvq0asl((&(*destX60Qh_4005).r_00));
              if  (X60QxX60Qh_4006) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4005).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4005);}
              ;}
            ;
            returnLabelX60Qh_4007: ;}}
        returnLabelX60Qh_4004: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4010 = X60Qx_129.fld_1;
          {
            if  (destX60Qh_4010) {
              NB8 X60QxX60Qh_4011 = arcDec_0_sysvq0asl((&(*destX60Qh_4010).r_00));
              if  (X60QxX60Qh_4011) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4010).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4010);}
              ;}
            ;
            returnLabelX60Qh_4012: ;}}
        returnLabelX60Qh_4009: ;}}
    exc_0_sysvq0asl = X60QexitExc_369;
    return result_122;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_125 = (&result_122.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4013 = (*X60Qlhs_125);
    {
      if  (destX60Qh_4013) {
        NB8 X60QxX60Qh_4014 = arcDec_0_sysvq0asl((&(*destX60Qh_4013).r_00));
        if  (X60QxX60Qh_4014) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4013).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4013);}
        ;}
      ;
      returnLabelX60Qh_4015: ;}}
  (*X60Qlhs_125) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4016 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4016) = NIM_NIL;
      returnLabelX60Qh_4017: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_370 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4020 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4020) {
            NB8 X60QxX60Qh_4021 = arcDec_0_sysvq0asl((&(*destX60Qh_4020).r_00));
            if  (X60QxX60Qh_4021) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4020).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4020);}
            ;}
          ;
          returnLabelX60Qh_4022: ;}}
      returnLabelX60Qh_4019: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4025 = X60Qx_129.fld_1;
        {
          if  (destX60Qh_4025) {
            NB8 X60QxX60Qh_4026 = arcDec_0_sysvq0asl((&(*destX60Qh_4025).r_00));
            if  (X60QxX60Qh_4026) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4025).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4025);}
            ;}
          ;
          returnLabelX60Qh_4027: ;}}
      returnLabelX60Qh_4024: ;}}
  exc_0_sysvq0asl = X60QexitExc_370;
  return result_122;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_123, NI64 x2_123){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_123;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4030 = (&(*(&result_123)).fld_1);
        {
          (*destX60Qh_4030) = NIM_NIL;
          returnLabelX60Qh_4031: ;}}
      returnLabelX60Qh_4029: ;}}
  result_123.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_130 = beside_2_bes7hmm4v1(x1_123, x2_123, NIM_FALSE);
  if  (X60Qx_130.fld_0) {
    result_123.fld_0 = X60Qx_130.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_371 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4034 = X60Qx_130.fld_1;
          {
            if  (destX60Qh_4034) {
              NB8 X60QxX60Qh_4035 = arcDec_0_sysvq0asl((&(*destX60Qh_4034).r_00));
              if  (X60QxX60Qh_4035) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4034).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4034);}
              ;}
            ;
            returnLabelX60Qh_4036: ;}}
        returnLabelX60Qh_4033: ;}}
    exc_0_sysvq0asl = X60QexitExc_371;
    return result_123;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(condition_1, x1_123, X60Qx_130.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_123.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_372 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4039 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4039) {
              NB8 X60QxX60Qh_4040 = arcDec_0_sysvq0asl((&(*destX60Qh_4039).r_00));
              if  (X60QxX60Qh_4040) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4039).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4039);}
              ;}
            ;
            returnLabelX60Qh_4041: ;}}
        returnLabelX60Qh_4038: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4044 = X60Qx_130.fld_1;
          {
            if  (destX60Qh_4044) {
              NB8 X60QxX60Qh_4045 = arcDec_0_sysvq0asl((&(*destX60Qh_4044).r_00));
              if  (X60QxX60Qh_4045) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4044).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4044);}
              ;}
            ;
            returnLabelX60Qh_4046: ;}}
        returnLabelX60Qh_4043: ;}}
    exc_0_sysvq0asl = X60QexitExc_372;
    return result_123;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_126 = (&result_123.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4047 = (*X60Qlhs_126);
    {
      if  (destX60Qh_4047) {
        NB8 X60QxX60Qh_4048 = arcDec_0_sysvq0asl((&(*destX60Qh_4047).r_00));
        if  (X60QxX60Qh_4048) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4047).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4047);}
        ;}
      ;
      returnLabelX60Qh_4049: ;}}
  (*X60Qlhs_126) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4050 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4050) = NIM_NIL;
      returnLabelX60Qh_4051: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_373 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4054 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4054) {
            NB8 X60QxX60Qh_4055 = arcDec_0_sysvq0asl((&(*destX60Qh_4054).r_00));
            if  (X60QxX60Qh_4055) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4054).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4054);}
            ;}
          ;
          returnLabelX60Qh_4056: ;}}
      returnLabelX60Qh_4053: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4059 = X60Qx_130.fld_1;
        {
          if  (destX60Qh_4059) {
            NB8 X60QxX60Qh_4060 = arcDec_0_sysvq0asl((&(*destX60Qh_4059).r_00));
            if  (X60QxX60Qh_4060) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4059).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4059);}
            ;}
          ;
          returnLabelX60Qh_4061: ;}}
      returnLabelX60Qh_4058: ;}}
  exc_0_sysvq0asl = X60QexitExc_373;
  return result_123;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_4_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_126, NB8 x2_126){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_126;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4132 = (&(*(&result_126)).fld_1);
        {
          (*destX60Qh_4132) = NIM_NIL;
          returnLabelX60Qh_4133: ;}}
      returnLabelX60Qh_4131: ;}}
  result_126.fld_0 = IL64(0);
  Backend_0_dis5o5k5u1 X60Qx_133 = backend_1_bachjlq201(x1_126);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_134 = asarray_9_funtz6gny(x2_126, X60Qx_133);
  if  (X60Qx_134.fld_0) {
    result_126.fld_0 = X60Qx_134.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_380 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4136 = X60Qx_134.fld_1;
          {
            if  (destX60Qh_4136) {
              NB8 X60QxX60Qh_4137 = arcDec_0_sysvq0asl((&(*destX60Qh_4136).r_00));
              if  (X60QxX60Qh_4137) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4136).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4136);}
              ;}
            ;
            returnLabelX60Qh_4138: ;}}
        returnLabelX60Qh_4135: ;}}
    exc_0_sysvq0asl = X60QexitExc_380;
    return result_126;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(condition_4, x1_126, X60Qx_134.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_126.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_381 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4141 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4141) {
              NB8 X60QxX60Qh_4142 = arcDec_0_sysvq0asl((&(*destX60Qh_4141).r_00));
              if  (X60QxX60Qh_4142) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4141).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4141);}
              ;}
            ;
            returnLabelX60Qh_4143: ;}}
        returnLabelX60Qh_4140: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4146 = X60Qx_134.fld_1;
          {
            if  (destX60Qh_4146) {
              NB8 X60QxX60Qh_4147 = arcDec_0_sysvq0asl((&(*destX60Qh_4146).r_00));
              if  (X60QxX60Qh_4147) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4146).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4146);}
              ;}
            ;
            returnLabelX60Qh_4148: ;}}
        returnLabelX60Qh_4145: ;}}
    exc_0_sysvq0asl = X60QexitExc_381;
    return result_126;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_129 = (&result_126.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4149 = (*X60Qlhs_129);
    {
      if  (destX60Qh_4149) {
        NB8 X60QxX60Qh_4150 = arcDec_0_sysvq0asl((&(*destX60Qh_4149).r_00));
        if  (X60QxX60Qh_4150) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4149).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4149);}
        ;}
      ;
      returnLabelX60Qh_4151: ;}}
  (*X60Qlhs_129) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4152 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4152) = NIM_NIL;
      returnLabelX60Qh_4153: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_382 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4156 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4156) {
            NB8 X60QxX60Qh_4157 = arcDec_0_sysvq0asl((&(*destX60Qh_4156).r_00));
            if  (X60QxX60Qh_4157) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4156).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4156);}
            ;}
          ;
          returnLabelX60Qh_4158: ;}}
      returnLabelX60Qh_4155: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4161 = X60Qx_134.fld_1;
        {
          if  (destX60Qh_4161) {
            NB8 X60QxX60Qh_4162 = arcDec_0_sysvq0asl((&(*destX60Qh_4161).r_00));
            if  (X60QxX60Qh_4162) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4161).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4161);}
            ;}
          ;
          returnLabelX60Qh_4163: ;}}
      returnLabelX60Qh_4160: ;}}
  exc_0_sysvq0asl = X60QexitExc_382;
  return result_126;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_5_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_5, NF64 x1_127, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_127){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_127;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4166 = (&(*(&result_127)).fld_1);
        {
          (*destX60Qh_4166) = NIM_NIL;
          returnLabelX60Qh_4167: ;}}
      returnLabelX60Qh_4165: ;}}
  result_127.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_135 = beside_1_bes7hmm4v1(x2_127, x1_127);
  if  (X60Qx_135.fld_0) {
    result_127.fld_0 = X60Qx_135.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_383 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4170 = X60Qx_135.fld_1;
          {
            if  (destX60Qh_4170) {
              NB8 X60QxX60Qh_4171 = arcDec_0_sysvq0asl((&(*destX60Qh_4170).r_00));
              if  (X60QxX60Qh_4171) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4170).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4170);}
              ;}
            ;
            returnLabelX60Qh_4172: ;}}
        returnLabelX60Qh_4169: ;}}
    exc_0_sysvq0asl = X60QexitExc_383;
    return result_127;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(condition_5, X60Qx_135.fld_1, x2_127);
  if  (X60QcanRaise_0.fld_0) {
    result_127.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_384 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4175 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4175) {
              NB8 X60QxX60Qh_4176 = arcDec_0_sysvq0asl((&(*destX60Qh_4175).r_00));
              if  (X60QxX60Qh_4176) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4175).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4175);}
              ;}
            ;
            returnLabelX60Qh_4177: ;}}
        returnLabelX60Qh_4174: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4180 = X60Qx_135.fld_1;
          {
            if  (destX60Qh_4180) {
              NB8 X60QxX60Qh_4181 = arcDec_0_sysvq0asl((&(*destX60Qh_4180).r_00));
              if  (X60QxX60Qh_4181) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4180).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4180);}
              ;}
            ;
            returnLabelX60Qh_4182: ;}}
        returnLabelX60Qh_4179: ;}}
    exc_0_sysvq0asl = X60QexitExc_384;
    return result_127;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_130 = (&result_127.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4183 = (*X60Qlhs_130);
    {
      if  (destX60Qh_4183) {
        NB8 X60QxX60Qh_4184 = arcDec_0_sysvq0asl((&(*destX60Qh_4183).r_00));
        if  (X60QxX60Qh_4184) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4183).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4183);}
        ;}
      ;
      returnLabelX60Qh_4185: ;}}
  (*X60Qlhs_130) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4186 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4186) = NIM_NIL;
      returnLabelX60Qh_4187: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_385 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4190 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4190) {
            NB8 X60QxX60Qh_4191 = arcDec_0_sysvq0asl((&(*destX60Qh_4190).r_00));
            if  (X60QxX60Qh_4191) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4190).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4190);}
            ;}
          ;
          returnLabelX60Qh_4192: ;}}
      returnLabelX60Qh_4189: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4195 = X60Qx_135.fld_1;
        {
          if  (destX60Qh_4195) {
            NB8 X60QxX60Qh_4196 = arcDec_0_sysvq0asl((&(*destX60Qh_4195).r_00));
            if  (X60QxX60Qh_4196) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4195).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4195);}
            ;}
          ;
          returnLabelX60Qh_4197: ;}}
      returnLabelX60Qh_4194: ;}}
  exc_0_sysvq0asl = X60QexitExc_385;
  return result_127;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_6_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_6, NI64 x1_128, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_128){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_128;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4200 = (&(*(&result_128)).fld_1);
        {
          (*destX60Qh_4200) = NIM_NIL;
          returnLabelX60Qh_4201: ;}}
      returnLabelX60Qh_4199: ;}}
  result_128.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_136 = beside_2_bes7hmm4v1(x2_128, x1_128, NIM_FALSE);
  if  (X60Qx_136.fld_0) {
    result_128.fld_0 = X60Qx_136.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_386 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4204 = X60Qx_136.fld_1;
          {
            if  (destX60Qh_4204) {
              NB8 X60QxX60Qh_4205 = arcDec_0_sysvq0asl((&(*destX60Qh_4204).r_00));
              if  (X60QxX60Qh_4205) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4204).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4204);}
              ;}
            ;
            returnLabelX60Qh_4206: ;}}
        returnLabelX60Qh_4203: ;}}
    exc_0_sysvq0asl = X60QexitExc_386;
    return result_128;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(condition_6, X60Qx_136.fld_1, x2_128);
  if  (X60QcanRaise_0.fld_0) {
    result_128.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_387 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4209 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4209) {
              NB8 X60QxX60Qh_4210 = arcDec_0_sysvq0asl((&(*destX60Qh_4209).r_00));
              if  (X60QxX60Qh_4210) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4209).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4209);}
              ;}
            ;
            returnLabelX60Qh_4211: ;}}
        returnLabelX60Qh_4208: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4214 = X60Qx_136.fld_1;
          {
            if  (destX60Qh_4214) {
              NB8 X60QxX60Qh_4215 = arcDec_0_sysvq0asl((&(*destX60Qh_4214).r_00));
              if  (X60QxX60Qh_4215) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4214).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4214);}
              ;}
            ;
            returnLabelX60Qh_4216: ;}}
        returnLabelX60Qh_4213: ;}}
    exc_0_sysvq0asl = X60QexitExc_387;
    return result_128;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_131 = (&result_128.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4217 = (*X60Qlhs_131);
    {
      if  (destX60Qh_4217) {
        NB8 X60QxX60Qh_4218 = arcDec_0_sysvq0asl((&(*destX60Qh_4217).r_00));
        if  (X60QxX60Qh_4218) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4217).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4217);}
        ;}
      ;
      returnLabelX60Qh_4219: ;}}
  (*X60Qlhs_131) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4220 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4220) = NIM_NIL;
      returnLabelX60Qh_4221: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_388 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4224 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4224) {
            NB8 X60QxX60Qh_4225 = arcDec_0_sysvq0asl((&(*destX60Qh_4224).r_00));
            if  (X60QxX60Qh_4225) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4224).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4224);}
            ;}
          ;
          returnLabelX60Qh_4226: ;}}
      returnLabelX60Qh_4223: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4229 = X60Qx_136.fld_1;
        {
          if  (destX60Qh_4229) {
            NB8 X60QxX60Qh_4230 = arcDec_0_sysvq0asl((&(*destX60Qh_4229).r_00));
            if  (X60QxX60Qh_4230) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4229).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4229);}
            ;}
          ;
          returnLabelX60Qh_4231: ;}}
      returnLabelX60Qh_4228: ;}}
  exc_0_sysvq0asl = X60QexitExc_388;
  return result_128;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_7_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_7, NB8 x1_129, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_129){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_129;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4234 = (&(*(&result_129)).fld_1);
        {
          (*destX60Qh_4234) = NIM_NIL;
          returnLabelX60Qh_4235: ;}}
      returnLabelX60Qh_4233: ;}}
  result_129.fld_0 = IL64(0);
  Backend_0_dis5o5k5u1 X60Qx_137 = backend_1_bachjlq201(x2_129);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_138 = asarray_9_funtz6gny(x1_129, X60Qx_137);
  if  (X60Qx_138.fld_0) {
    result_129.fld_0 = X60Qx_138.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_389 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4238 = X60Qx_138.fld_1;
          {
            if  (destX60Qh_4238) {
              NB8 X60QxX60Qh_4239 = arcDec_0_sysvq0asl((&(*destX60Qh_4238).r_00));
              if  (X60QxX60Qh_4239) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4238).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4238);}
              ;}
            ;
            returnLabelX60Qh_4240: ;}}
        returnLabelX60Qh_4237: ;}}
    exc_0_sysvq0asl = X60QexitExc_389;
    return result_129;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(condition_7, X60Qx_138.fld_1, x2_129);
  if  (X60QcanRaise_0.fld_0) {
    result_129.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_390 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4243 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4243) {
              NB8 X60QxX60Qh_4244 = arcDec_0_sysvq0asl((&(*destX60Qh_4243).r_00));
              if  (X60QxX60Qh_4244) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4243).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4243);}
              ;}
            ;
            returnLabelX60Qh_4245: ;}}
        returnLabelX60Qh_4242: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4248 = X60Qx_138.fld_1;
          {
            if  (destX60Qh_4248) {
              NB8 X60QxX60Qh_4249 = arcDec_0_sysvq0asl((&(*destX60Qh_4248).r_00));
              if  (X60QxX60Qh_4249) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4248).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4248);}
              ;}
            ;
            returnLabelX60Qh_4250: ;}}
        returnLabelX60Qh_4247: ;}}
    exc_0_sysvq0asl = X60QexitExc_390;
    return result_129;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_132 = (&result_129.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4251 = (*X60Qlhs_132);
    {
      if  (destX60Qh_4251) {
        NB8 X60QxX60Qh_4252 = arcDec_0_sysvq0asl((&(*destX60Qh_4251).r_00));
        if  (X60QxX60Qh_4252) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4251).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4251);}
        ;}
      ;
      returnLabelX60Qh_4253: ;}}
  (*X60Qlhs_132) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4254 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4254) = NIM_NIL;
      returnLabelX60Qh_4255: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_391 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4258 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4258) {
            NB8 X60QxX60Qh_4259 = arcDec_0_sysvq0asl((&(*destX60Qh_4258).r_00));
            if  (X60QxX60Qh_4259) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4258).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4258);}
            ;}
          ;
          returnLabelX60Qh_4260: ;}}
      returnLabelX60Qh_4257: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4263 = X60Qx_138.fld_1;
        {
          if  (destX60Qh_4263) {
            NB8 X60QxX60Qh_4264 = arcDec_0_sysvq0asl((&(*destX60Qh_4263).r_00));
            if  (X60QxX60Qh_4264) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4263).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4263);}
            ;}
          ;
          returnLabelX60Qh_4265: ;}}
      returnLabelX60Qh_4262: ;}}
  exc_0_sysvq0asl = X60QexitExc_391;
  return result_129;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_8_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_8, NF64 x1_130, NF64 x2_130){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_130;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4268 = (&(*(&result_130)).fld_1);
        {
          (*destX60Qh_4268) = NIM_NIL;
          returnLabelX60Qh_4269: ;}}
      returnLabelX60Qh_4267: ;}}
  result_130.fld_0 = IL64(0);
  Backend_0_dis5o5k5u1 X60Qx_139 = backend_1_bachjlq201(condition_8);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_140 = asarray_3_funtz6gny(x1_130, X60Qx_139);
  if  (X60Qx_140.fld_0) {
    result_130.fld_0 = X60Qx_140.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_392 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4272 = X60Qx_140.fld_1;
          {
            if  (destX60Qh_4272) {
              NB8 X60QxX60Qh_4273 = arcDec_0_sysvq0asl((&(*destX60Qh_4272).r_00));
              if  (X60QxX60Qh_4273) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4272).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4272);}
              ;}
            ;
            returnLabelX60Qh_4274: ;}}
        returnLabelX60Qh_4271: ;}}
    exc_0_sysvq0asl = X60QexitExc_392;
    return result_130;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_141 = backend_1_bachjlq201(condition_8);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_142 = asarray_3_funtz6gny(x2_130, X60Qx_141);
  if  (X60Qx_142.fld_0) {
    result_130.fld_0 = X60Qx_142.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_393 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4277 = X60Qx_142.fld_1;
          {
            if  (destX60Qh_4277) {
              NB8 X60QxX60Qh_4278 = arcDec_0_sysvq0asl((&(*destX60Qh_4277).r_00));
              if  (X60QxX60Qh_4278) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4277).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4277);}
              ;}
            ;
            returnLabelX60Qh_4279: ;}}
        returnLabelX60Qh_4276: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4282 = X60Qx_140.fld_1;
          {
            if  (destX60Qh_4282) {
              NB8 X60QxX60Qh_4283 = arcDec_0_sysvq0asl((&(*destX60Qh_4282).r_00));
              if  (X60QxX60Qh_4283) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4282).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4282);}
              ;}
            ;
            returnLabelX60Qh_4284: ;}}
        returnLabelX60Qh_4281: ;}}
    exc_0_sysvq0asl = X60QexitExc_393;
    return result_130;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(condition_8, X60Qx_140.fld_1, X60Qx_142.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_130.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_394 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4287 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4287) {
              NB8 X60QxX60Qh_4288 = arcDec_0_sysvq0asl((&(*destX60Qh_4287).r_00));
              if  (X60QxX60Qh_4288) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4287).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4287);}
              ;}
            ;
            returnLabelX60Qh_4289: ;}}
        returnLabelX60Qh_4286: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4292 = X60Qx_142.fld_1;
          {
            if  (destX60Qh_4292) {
              NB8 X60QxX60Qh_4293 = arcDec_0_sysvq0asl((&(*destX60Qh_4292).r_00));
              if  (X60QxX60Qh_4293) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4292).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4292);}
              ;}
            ;
            returnLabelX60Qh_4294: ;}}
        returnLabelX60Qh_4291: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4297 = X60Qx_140.fld_1;
          {
            if  (destX60Qh_4297) {
              NB8 X60QxX60Qh_4298 = arcDec_0_sysvq0asl((&(*destX60Qh_4297).r_00));
              if  (X60QxX60Qh_4298) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4297).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4297);}
              ;}
            ;
            returnLabelX60Qh_4299: ;}}
        returnLabelX60Qh_4296: ;}}
    exc_0_sysvq0asl = X60QexitExc_394;
    return result_130;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_133 = (&result_130.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4300 = (*X60Qlhs_133);
    {
      if  (destX60Qh_4300) {
        NB8 X60QxX60Qh_4301 = arcDec_0_sysvq0asl((&(*destX60Qh_4300).r_00));
        if  (X60QxX60Qh_4301) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4300).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4300);}
        ;}
      ;
      returnLabelX60Qh_4302: ;}}
  (*X60Qlhs_133) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4303 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4303) = NIM_NIL;
      returnLabelX60Qh_4304: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_395 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4307 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4307) {
            NB8 X60QxX60Qh_4308 = arcDec_0_sysvq0asl((&(*destX60Qh_4307).r_00));
            if  (X60QxX60Qh_4308) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4307).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4307);}
            ;}
          ;
          returnLabelX60Qh_4309: ;}}
      returnLabelX60Qh_4306: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4312 = X60Qx_142.fld_1;
        {
          if  (destX60Qh_4312) {
            NB8 X60QxX60Qh_4313 = arcDec_0_sysvq0asl((&(*destX60Qh_4312).r_00));
            if  (X60QxX60Qh_4313) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4312).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4312);}
            ;}
          ;
          returnLabelX60Qh_4314: ;}}
      returnLabelX60Qh_4311: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4317 = X60Qx_140.fld_1;
        {
          if  (destX60Qh_4317) {
            NB8 X60QxX60Qh_4318 = arcDec_0_sysvq0asl((&(*destX60Qh_4317).r_00));
            if  (X60QxX60Qh_4318) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4317).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4317);}
            ;}
          ;
          returnLabelX60Qh_4319: ;}}
      returnLabelX60Qh_4316: ;}}
  exc_0_sysvq0asl = X60QexitExc_395;
  return result_130;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_9_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_9, NI64 x1_131, NI64 x2_131){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_131;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4322 = (&(*(&result_131)).fld_1);
        {
          (*destX60Qh_4322) = NIM_NIL;
          returnLabelX60Qh_4323: ;}}
      returnLabelX60Qh_4321: ;}}
  result_131.fld_0 = IL64(0);
  Backend_0_dis5o5k5u1 X60Qx_143 = backend_1_bachjlq201(condition_9);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_144 = asarray_6_funtz6gny(x1_131, X60Qx_143);
  if  (X60Qx_144.fld_0) {
    result_131.fld_0 = X60Qx_144.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_396 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4326 = X60Qx_144.fld_1;
          {
            if  (destX60Qh_4326) {
              NB8 X60QxX60Qh_4327 = arcDec_0_sysvq0asl((&(*destX60Qh_4326).r_00));
              if  (X60QxX60Qh_4327) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4326).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4326);}
              ;}
            ;
            returnLabelX60Qh_4328: ;}}
        returnLabelX60Qh_4325: ;}}
    exc_0_sysvq0asl = X60QexitExc_396;
    return result_131;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_145 = backend_1_bachjlq201(condition_9);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_146 = asarray_6_funtz6gny(x2_131, X60Qx_145);
  if  (X60Qx_146.fld_0) {
    result_131.fld_0 = X60Qx_146.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_397 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4331 = X60Qx_146.fld_1;
          {
            if  (destX60Qh_4331) {
              NB8 X60QxX60Qh_4332 = arcDec_0_sysvq0asl((&(*destX60Qh_4331).r_00));
              if  (X60QxX60Qh_4332) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4331).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4331);}
              ;}
            ;
            returnLabelX60Qh_4333: ;}}
        returnLabelX60Qh_4330: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4336 = X60Qx_144.fld_1;
          {
            if  (destX60Qh_4336) {
              NB8 X60QxX60Qh_4337 = arcDec_0_sysvq0asl((&(*destX60Qh_4336).r_00));
              if  (X60QxX60Qh_4337) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4336).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4336);}
              ;}
            ;
            returnLabelX60Qh_4338: ;}}
        returnLabelX60Qh_4335: ;}}
    exc_0_sysvq0asl = X60QexitExc_397;
    return result_131;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(condition_9, X60Qx_144.fld_1, X60Qx_146.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_131.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_398 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4341 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4341) {
              NB8 X60QxX60Qh_4342 = arcDec_0_sysvq0asl((&(*destX60Qh_4341).r_00));
              if  (X60QxX60Qh_4342) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4341).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4341);}
              ;}
            ;
            returnLabelX60Qh_4343: ;}}
        returnLabelX60Qh_4340: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4346 = X60Qx_146.fld_1;
          {
            if  (destX60Qh_4346) {
              NB8 X60QxX60Qh_4347 = arcDec_0_sysvq0asl((&(*destX60Qh_4346).r_00));
              if  (X60QxX60Qh_4347) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4346).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4346);}
              ;}
            ;
            returnLabelX60Qh_4348: ;}}
        returnLabelX60Qh_4345: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4351 = X60Qx_144.fld_1;
          {
            if  (destX60Qh_4351) {
              NB8 X60QxX60Qh_4352 = arcDec_0_sysvq0asl((&(*destX60Qh_4351).r_00));
              if  (X60QxX60Qh_4352) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4351).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4351);}
              ;}
            ;
            returnLabelX60Qh_4353: ;}}
        returnLabelX60Qh_4350: ;}}
    exc_0_sysvq0asl = X60QexitExc_398;
    return result_131;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_134 = (&result_131.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4354 = (*X60Qlhs_134);
    {
      if  (destX60Qh_4354) {
        NB8 X60QxX60Qh_4355 = arcDec_0_sysvq0asl((&(*destX60Qh_4354).r_00));
        if  (X60QxX60Qh_4355) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4354).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4354);}
        ;}
      ;
      returnLabelX60Qh_4356: ;}}
  (*X60Qlhs_134) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4357 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4357) = NIM_NIL;
      returnLabelX60Qh_4358: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_399 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4361 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4361) {
            NB8 X60QxX60Qh_4362 = arcDec_0_sysvq0asl((&(*destX60Qh_4361).r_00));
            if  (X60QxX60Qh_4362) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4361).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4361);}
            ;}
          ;
          returnLabelX60Qh_4363: ;}}
      returnLabelX60Qh_4360: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4366 = X60Qx_146.fld_1;
        {
          if  (destX60Qh_4366) {
            NB8 X60QxX60Qh_4367 = arcDec_0_sysvq0asl((&(*destX60Qh_4366).r_00));
            if  (X60QxX60Qh_4367) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4366).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4366);}
            ;}
          ;
          returnLabelX60Qh_4368: ;}}
      returnLabelX60Qh_4365: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4371 = X60Qx_144.fld_1;
        {
          if  (destX60Qh_4371) {
            NB8 X60QxX60Qh_4372 = arcDec_0_sysvq0asl((&(*destX60Qh_4371).r_00));
            if  (X60QxX60Qh_4372) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4371).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4371);}
            ;}
          ;
          returnLabelX60Qh_4373: ;}}
      returnLabelX60Qh_4370: ;}}
  exc_0_sysvq0asl = X60QexitExc_399;
  return result_131;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_10_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_10, NB8 x1_132, NB8 x2_132){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_132;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4376 = (&(*(&result_132)).fld_1);
        {
          (*destX60Qh_4376) = NIM_NIL;
          returnLabelX60Qh_4377: ;}}
      returnLabelX60Qh_4375: ;}}
  result_132.fld_0 = IL64(0);
  Backend_0_dis5o5k5u1 X60Qx_147 = backend_1_bachjlq201(condition_10);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_148 = asarray_9_funtz6gny(x1_132, X60Qx_147);
  if  (X60Qx_148.fld_0) {
    result_132.fld_0 = X60Qx_148.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_400 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4380 = X60Qx_148.fld_1;
          {
            if  (destX60Qh_4380) {
              NB8 X60QxX60Qh_4381 = arcDec_0_sysvq0asl((&(*destX60Qh_4380).r_00));
              if  (X60QxX60Qh_4381) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4380).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4380);}
              ;}
            ;
            returnLabelX60Qh_4382: ;}}
        returnLabelX60Qh_4379: ;}}
    exc_0_sysvq0asl = X60QexitExc_400;
    return result_132;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_149 = backend_1_bachjlq201(condition_10);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_150 = asarray_9_funtz6gny(x2_132, X60Qx_149);
  if  (X60Qx_150.fld_0) {
    result_132.fld_0 = X60Qx_150.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_401 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4385 = X60Qx_150.fld_1;
          {
            if  (destX60Qh_4385) {
              NB8 X60QxX60Qh_4386 = arcDec_0_sysvq0asl((&(*destX60Qh_4385).r_00));
              if  (X60QxX60Qh_4386) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4385).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4385);}
              ;}
            ;
            returnLabelX60Qh_4387: ;}}
        returnLabelX60Qh_4384: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4390 = X60Qx_148.fld_1;
          {
            if  (destX60Qh_4390) {
              NB8 X60QxX60Qh_4391 = arcDec_0_sysvq0asl((&(*destX60Qh_4390).r_00));
              if  (X60QxX60Qh_4391) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4390).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4390);}
              ;}
            ;
            returnLabelX60Qh_4392: ;}}
        returnLabelX60Qh_4389: ;}}
    exc_0_sysvq0asl = X60QexitExc_401;
    return result_132;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(condition_10, X60Qx_148.fld_1, X60Qx_150.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_132.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_402 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4395 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4395) {
              NB8 X60QxX60Qh_4396 = arcDec_0_sysvq0asl((&(*destX60Qh_4395).r_00));
              if  (X60QxX60Qh_4396) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4395).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4395);}
              ;}
            ;
            returnLabelX60Qh_4397: ;}}
        returnLabelX60Qh_4394: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4400 = X60Qx_150.fld_1;
          {
            if  (destX60Qh_4400) {
              NB8 X60QxX60Qh_4401 = arcDec_0_sysvq0asl((&(*destX60Qh_4400).r_00));
              if  (X60QxX60Qh_4401) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4400).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4400);}
              ;}
            ;
            returnLabelX60Qh_4402: ;}}
        returnLabelX60Qh_4399: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4405 = X60Qx_148.fld_1;
          {
            if  (destX60Qh_4405) {
              NB8 X60QxX60Qh_4406 = arcDec_0_sysvq0asl((&(*destX60Qh_4405).r_00));
              if  (X60QxX60Qh_4406) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4405).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4405);}
              ;}
            ;
            returnLabelX60Qh_4407: ;}}
        returnLabelX60Qh_4404: ;}}
    exc_0_sysvq0asl = X60QexitExc_402;
    return result_132;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_135 = (&result_132.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4408 = (*X60Qlhs_135);
    {
      if  (destX60Qh_4408) {
        NB8 X60QxX60Qh_4409 = arcDec_0_sysvq0asl((&(*destX60Qh_4408).r_00));
        if  (X60QxX60Qh_4409) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4408).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4408);}
        ;}
      ;
      returnLabelX60Qh_4410: ;}}
  (*X60Qlhs_135) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4411 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4411) = NIM_NIL;
      returnLabelX60Qh_4412: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_403 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4415 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4415) {
            NB8 X60QxX60Qh_4416 = arcDec_0_sysvq0asl((&(*destX60Qh_4415).r_00));
            if  (X60QxX60Qh_4416) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4415).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4415);}
            ;}
          ;
          returnLabelX60Qh_4417: ;}}
      returnLabelX60Qh_4414: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4420 = X60Qx_150.fld_1;
        {
          if  (destX60Qh_4420) {
            NB8 X60QxX60Qh_4421 = arcDec_0_sysvq0asl((&(*destX60Qh_4420).r_00));
            if  (X60QxX60Qh_4421) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4420).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4420);}
            ;}
          ;
          returnLabelX60Qh_4422: ;}}
      returnLabelX60Qh_4419: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4425 = X60Qx_148.fld_1;
        {
          if  (destX60Qh_4425) {
            NB8 X60QxX60Qh_4426 = arcDec_0_sysvq0asl((&(*destX60Qh_4425).r_00));
            if  (X60QxX60Qh_4426) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4425).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4425);}
            ;}
          ;
          returnLabelX60Qh_4427: ;}}
      returnLabelX60Qh_4424: ;}}
  exc_0_sysvq0asl = X60QexitExc_403;
  return result_132;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm clip_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, NF64 min_0, NI64 max_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_133;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4430 = (&(*(&result_133)).fld_1);
        {
          (*destX60Qh_4430) = NIM_NIL;
          returnLabelX60Qh_4431: ;}}
      returnLabelX60Qh_4429: ;}}
  result_133.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = maximum_0_witlvx8bf(x_0, min_0);
  if  (X60QcanRaise_0.fld_0) {
    result_133.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_404 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4434 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4434) {
              NB8 X60QxX60Qh_4435 = arcDec_0_sysvq0asl((&(*destX60Qh_4434).r_00));
              if  (X60QxX60Qh_4435) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4434).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4434);}
              ;}
            ;
            returnLabelX60Qh_4436: ;}}
        returnLabelX60Qh_4433: ;}}
    exc_0_sysvq0asl = X60QexitExc_404;
    return result_133;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_136 = (&result_133.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4437 = (*X60Qlhs_136);
    {
      if  (destX60Qh_4437) {
        NB8 X60QxX60Qh_4438 = arcDec_0_sysvq0asl((&(*destX60Qh_4437).r_00));
        if  (X60QxX60Qh_4438) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4437).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4437);}
        ;}
      ;
      returnLabelX60Qh_4439: ;}}
  (*X60Qlhs_136) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4440 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4440) = NIM_NIL;
      returnLabelX60Qh_4441: ;}}
  if  ((!(max_0 == ((NI64)IL64(9223372036854775807))))) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = minimum_1_witlvx8bf(result_133.fld_1, max_0);
      if  (X60QcanRaise_1.fld_0) {
        result_133.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_405 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4444 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_4444) {
                  NB8 X60QxX60Qh_4445 = arcDec_0_sysvq0asl((&(*destX60Qh_4444).r_00));
                  if  (X60QxX60Qh_4445) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4444).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_4444);}
                  ;}
                ;
                returnLabelX60Qh_4446: ;}}
            returnLabelX60Qh_4443: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4449 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_4449) {
                  NB8 X60QxX60Qh_4450 = arcDec_0_sysvq0asl((&(*destX60Qh_4449).r_00));
                  if  (X60QxX60Qh_4450) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4449).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_4449);}
                  ;}
                ;
                returnLabelX60Qh_4451: ;}}
            returnLabelX60Qh_4448: ;}}
        exc_0_sysvq0asl = X60QexitExc_405;
        return result_133;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_137 = (&result_133.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4452 = (*X60Qlhs_137);
        {
          if  (destX60Qh_4452) {
            NB8 X60QxX60Qh_4453 = arcDec_0_sysvq0asl((&(*destX60Qh_4452).r_00));
            if  (X60QxX60Qh_4453) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4452).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4452);}
            ;}
          ;
          returnLabelX60Qh_4454: ;}}
      (*X60Qlhs_137) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4455 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_4455) = NIM_NIL;
          returnLabelX60Qh_4456: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4459 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_4459) {
                NB8 X60QxX60Qh_4460 = arcDec_0_sysvq0asl((&(*destX60Qh_4459).r_00));
                if  (X60QxX60Qh_4460) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4459).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_4459);}
                ;}
              ;
              returnLabelX60Qh_4461: ;}}
          returnLabelX60Qh_4458: ;}}}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_406 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4464 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4464) {
            NB8 X60QxX60Qh_4465 = arcDec_0_sysvq0asl((&(*destX60Qh_4464).r_00));
            if  (X60QxX60Qh_4465) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4464).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4464);}
            ;}
          ;
          returnLabelX60Qh_4466: ;}}
      returnLabelX60Qh_4463: ;}}
  exc_0_sysvq0asl = X60QexitExc_406;
  return result_133;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm clip_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, NI64 min_1, NF64 max_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_134;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4469 = (&(*(&result_134)).fld_1);
        {
          (*destX60Qh_4469) = NIM_NIL;
          returnLabelX60Qh_4470: ;}}
      returnLabelX60Qh_4468: ;}}
  result_134.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_138 = (&result_134.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4471 = (*X60Qlhs_138);
    {
      if  (destX60Qh_4471) {
        NB8 X60QxX60Qh_4472 = arcDec_0_sysvq0asl((&(*destX60Qh_4471).r_00));
        if  (X60QxX60Qh_4472) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4471).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4471);}
        ;}
      ;
      returnLabelX60Qh_4473: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0;
  {
    {
      if  (x_1) {
        arcInc_0_sysvq0asl((&(*x_1).r_00));}
      ;
      X60Qxc_0 = x_1;
      returnLabelX60Qh_4476: ;}}
  (*X60Qlhs_138) = X60Qxc_0;
  if  ((!(min_1 == ((NI64)(IL64(-9223372036854775807) - IL64(1)))))) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = maximum_1_witlvx8bf(result_134.fld_1, min_1);
      if  (X60QcanRaise_0.fld_0) {
        result_134.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_407 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4479 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_4479) {
                  NB8 X60QxX60Qh_4480 = arcDec_0_sysvq0asl((&(*destX60Qh_4479).r_00));
                  if  (X60QxX60Qh_4480) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4479).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_4479);}
                  ;}
                ;
                returnLabelX60Qh_4481: ;}}
            returnLabelX60Qh_4478: ;}}
        exc_0_sysvq0asl = X60QexitExc_407;
        return result_134;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_139 = (&result_134.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4482 = (*X60Qlhs_139);
        {
          if  (destX60Qh_4482) {
            NB8 X60QxX60Qh_4483 = arcDec_0_sysvq0asl((&(*destX60Qh_4482).r_00));
            if  (X60QxX60Qh_4483) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4482).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4482);}
            ;}
          ;
          returnLabelX60Qh_4484: ;}}
      (*X60Qlhs_139) = X60QcanRaise_0.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4485 = (&X60QcanRaise_0.fld_1);
        {
          (*destX60Qh_4485) = NIM_NIL;
          returnLabelX60Qh_4486: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4489 = X60QcanRaise_0.fld_1;
            {
              if  (destX60Qh_4489) {
                NB8 X60QxX60Qh_4490 = arcDec_0_sysvq0asl((&(*destX60Qh_4489).r_00));
                if  (X60QxX60Qh_4490) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4489).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_4489);}
                ;}
              ;
              returnLabelX60Qh_4491: ;}}
          returnLabelX60Qh_4488: ;}}}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = minimum_0_witlvx8bf(result_134.fld_1, max_1);
  if  (X60QcanRaise_1.fld_0) {
    result_134.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_408 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4494 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_4494) {
              NB8 X60QxX60Qh_4495 = arcDec_0_sysvq0asl((&(*destX60Qh_4494).r_00));
              if  (X60QxX60Qh_4495) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4494).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4494);}
              ;}
            ;
            returnLabelX60Qh_4496: ;}}
        returnLabelX60Qh_4493: ;}}
    exc_0_sysvq0asl = X60QexitExc_408;
    return result_134;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_140 = (&result_134.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4497 = (*X60Qlhs_140);
    {
      if  (destX60Qh_4497) {
        NB8 X60QxX60Qh_4498 = arcDec_0_sysvq0asl((&(*destX60Qh_4497).r_00));
        if  (X60QxX60Qh_4498) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4497).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4497);}
        ;}
      ;
      returnLabelX60Qh_4499: ;}}
  (*X60Qlhs_140) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4500 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_4500) = NIM_NIL;
      returnLabelX60Qh_4501: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_409 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4504 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_4504) {
            NB8 X60QxX60Qh_4505 = arcDec_0_sysvq0asl((&(*destX60Qh_4504).r_00));
            if  (X60QxX60Qh_4505) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4504).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4504);}
            ;}
          ;
          returnLabelX60Qh_4506: ;}}
      returnLabelX60Qh_4503: ;}}
  exc_0_sysvq0asl = X60QexitExc_409;
  return result_134;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm clip_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* min_2, NF64 max_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_135;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4509 = (&(*(&result_135)).fld_1);
        {
          (*destX60Qh_4509) = NIM_NIL;
          returnLabelX60Qh_4510: ;}}
      returnLabelX60Qh_4508: ;}}
  result_135.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_151 = maximum_0_funtz6gny(x_2, min_2);
  if  (X60Qx_151.fld_0) {
    result_135.fld_0 = X60Qx_151.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_410 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4513 = X60Qx_151.fld_1;
          {
            if  (destX60Qh_4513) {
              NB8 X60QxX60Qh_4514 = arcDec_0_sysvq0asl((&(*destX60Qh_4513).r_00));
              if  (X60QxX60Qh_4514) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4513).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4513);}
              ;}
            ;
            returnLabelX60Qh_4515: ;}}
        returnLabelX60Qh_4512: ;}}
    exc_0_sysvq0asl = X60QexitExc_410;
    return result_135;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minimum_0_witlvx8bf(X60Qx_151.fld_1, max_2);
  if  (X60QcanRaise_0.fld_0) {
    result_135.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_411 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4518 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4518) {
              NB8 X60QxX60Qh_4519 = arcDec_0_sysvq0asl((&(*destX60Qh_4518).r_00));
              if  (X60QxX60Qh_4519) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4518).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4518);}
              ;}
            ;
            returnLabelX60Qh_4520: ;}}
        returnLabelX60Qh_4517: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4523 = X60Qx_151.fld_1;
          {
            if  (destX60Qh_4523) {
              NB8 X60QxX60Qh_4524 = arcDec_0_sysvq0asl((&(*destX60Qh_4523).r_00));
              if  (X60QxX60Qh_4524) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4523).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4523);}
              ;}
            ;
            returnLabelX60Qh_4525: ;}}
        returnLabelX60Qh_4522: ;}}
    exc_0_sysvq0asl = X60QexitExc_411;
    return result_135;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_141 = (&result_135.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4526 = (*X60Qlhs_141);
    {
      if  (destX60Qh_4526) {
        NB8 X60QxX60Qh_4527 = arcDec_0_sysvq0asl((&(*destX60Qh_4526).r_00));
        if  (X60QxX60Qh_4527) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4526).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4526);}
        ;}
      ;
      returnLabelX60Qh_4528: ;}}
  (*X60Qlhs_141) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4529 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4529) = NIM_NIL;
      returnLabelX60Qh_4530: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_412 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4533 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4533) {
            NB8 X60QxX60Qh_4534 = arcDec_0_sysvq0asl((&(*destX60Qh_4533).r_00));
            if  (X60QxX60Qh_4534) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4533).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4533);}
            ;}
          ;
          returnLabelX60Qh_4535: ;}}
      returnLabelX60Qh_4532: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4538 = X60Qx_151.fld_1;
        {
          if  (destX60Qh_4538) {
            NB8 X60QxX60Qh_4539 = arcDec_0_sysvq0asl((&(*destX60Qh_4538).r_00));
            if  (X60QxX60Qh_4539) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4538).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4538);}
            ;}
          ;
          returnLabelX60Qh_4540: ;}}
      returnLabelX60Qh_4537: ;}}
  exc_0_sysvq0asl = X60QexitExc_412;
  return result_135;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm clip_3_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* min_3, NI64 max_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_136;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4543 = (&(*(&result_136)).fld_1);
        {
          (*destX60Qh_4543) = NIM_NIL;
          returnLabelX60Qh_4544: ;}}
      returnLabelX60Qh_4542: ;}}
  result_136.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = maximum_0_funtz6gny(x_3, min_3);
  if  (X60QcanRaise_0.fld_0) {
    result_136.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_413 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4547 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4547) {
              NB8 X60QxX60Qh_4548 = arcDec_0_sysvq0asl((&(*destX60Qh_4547).r_00));
              if  (X60QxX60Qh_4548) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4547).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4547);}
              ;}
            ;
            returnLabelX60Qh_4549: ;}}
        returnLabelX60Qh_4546: ;}}
    exc_0_sysvq0asl = X60QexitExc_413;
    return result_136;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_142 = (&result_136.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4550 = (*X60Qlhs_142);
    {
      if  (destX60Qh_4550) {
        NB8 X60QxX60Qh_4551 = arcDec_0_sysvq0asl((&(*destX60Qh_4550).r_00));
        if  (X60QxX60Qh_4551) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4550).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4550);}
        ;}
      ;
      returnLabelX60Qh_4552: ;}}
  (*X60Qlhs_142) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4553 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4553) = NIM_NIL;
      returnLabelX60Qh_4554: ;}}
  if  ((!(max_3 == ((NI64)IL64(9223372036854775807))))) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = minimum_1_witlvx8bf(result_136.fld_1, max_3);
      if  (X60QcanRaise_1.fld_0) {
        result_136.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_414 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4557 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_4557) {
                  NB8 X60QxX60Qh_4558 = arcDec_0_sysvq0asl((&(*destX60Qh_4557).r_00));
                  if  (X60QxX60Qh_4558) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4557).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_4557);}
                  ;}
                ;
                returnLabelX60Qh_4559: ;}}
            returnLabelX60Qh_4556: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4562 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_4562) {
                  NB8 X60QxX60Qh_4563 = arcDec_0_sysvq0asl((&(*destX60Qh_4562).r_00));
                  if  (X60QxX60Qh_4563) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4562).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_4562);}
                  ;}
                ;
                returnLabelX60Qh_4564: ;}}
            returnLabelX60Qh_4561: ;}}
        exc_0_sysvq0asl = X60QexitExc_414;
        return result_136;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_143 = (&result_136.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4565 = (*X60Qlhs_143);
        {
          if  (destX60Qh_4565) {
            NB8 X60QxX60Qh_4566 = arcDec_0_sysvq0asl((&(*destX60Qh_4565).r_00));
            if  (X60QxX60Qh_4566) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4565).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4565);}
            ;}
          ;
          returnLabelX60Qh_4567: ;}}
      (*X60Qlhs_143) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4568 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_4568) = NIM_NIL;
          returnLabelX60Qh_4569: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4572 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_4572) {
                NB8 X60QxX60Qh_4573 = arcDec_0_sysvq0asl((&(*destX60Qh_4572).r_00));
                if  (X60QxX60Qh_4573) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4572).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_4572);}
                ;}
              ;
              returnLabelX60Qh_4574: ;}}
          returnLabelX60Qh_4571: ;}}}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_415 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4577 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4577) {
            NB8 X60QxX60Qh_4578 = arcDec_0_sysvq0asl((&(*destX60Qh_4577).r_00));
            if  (X60QxX60Qh_4578) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4577).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4577);}
            ;}
          ;
          returnLabelX60Qh_4579: ;}}
      returnLabelX60Qh_4576: ;}}
  exc_0_sysvq0asl = X60QexitExc_415;
  return result_136;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm clip_4_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, NF64 min_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* max_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_137;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4582 = (&(*(&result_137)).fld_1);
        {
          (*destX60Qh_4582) = NIM_NIL;
          returnLabelX60Qh_4583: ;}}
      returnLabelX60Qh_4581: ;}}
  result_137.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_152 = dtype_0_bachjlq201(x_4);
  DType_0_dtyez3dct1 X60Qx_153 = dtype_0_bachjlq201(max_4);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_154 = resultType_0_dtyez3dct1(X60Qx_152, X60Qx_153);
  if  (X60Qx_154.fld_0) {
    result_137.fld_0 = X60Qx_154.fld_0;
    return result_137;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_155 = backend_1_bachjlq201(x_4);
  DType_0_dtyez3dct1 X60Qx_156 = fitted_0_defnmf4di(X60Qx_154.fld_1, X60Qx_155);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_157 = astype_0_bachjlq201(x_4, X60Qx_156, NIM_FALSE);
  if  (X60Qx_157.fld_0) {
    result_137.fld_0 = X60Qx_157.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_416 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4586 = X60Qx_157.fld_1;
          {
            if  (destX60Qh_4586) {
              NB8 X60QxX60Qh_4587 = arcDec_0_sysvq0asl((&(*destX60Qh_4586).r_00));
              if  (X60QxX60Qh_4587) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4586).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4586);}
              ;}
            ;
            returnLabelX60Qh_4588: ;}}
        returnLabelX60Qh_4585: ;}}
    exc_0_sysvq0asl = X60QexitExc_416;
    return result_137;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_158 = maximum_0_witlvx8bf(X60Qx_157.fld_1, min_4);
  if  (X60Qx_158.fld_0) {
    result_137.fld_0 = X60Qx_158.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_417 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4591 = X60Qx_158.fld_1;
          {
            if  (destX60Qh_4591) {
              NB8 X60QxX60Qh_4592 = arcDec_0_sysvq0asl((&(*destX60Qh_4591).r_00));
              if  (X60QxX60Qh_4592) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4591).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4591);}
              ;}
            ;
            returnLabelX60Qh_4593: ;}}
        returnLabelX60Qh_4590: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4596 = X60Qx_157.fld_1;
          {
            if  (destX60Qh_4596) {
              NB8 X60QxX60Qh_4597 = arcDec_0_sysvq0asl((&(*destX60Qh_4596).r_00));
              if  (X60QxX60Qh_4597) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4596).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4596);}
              ;}
            ;
            returnLabelX60Qh_4598: ;}}
        returnLabelX60Qh_4595: ;}}
    exc_0_sysvq0asl = X60QexitExc_417;
    return result_137;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minimum_0_funtz6gny(X60Qx_158.fld_1, max_4);
  if  (X60QcanRaise_0.fld_0) {
    result_137.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_418 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4601 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4601) {
              NB8 X60QxX60Qh_4602 = arcDec_0_sysvq0asl((&(*destX60Qh_4601).r_00));
              if  (X60QxX60Qh_4602) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4601).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4601);}
              ;}
            ;
            returnLabelX60Qh_4603: ;}}
        returnLabelX60Qh_4600: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4606 = X60Qx_158.fld_1;
          {
            if  (destX60Qh_4606) {
              NB8 X60QxX60Qh_4607 = arcDec_0_sysvq0asl((&(*destX60Qh_4606).r_00));
              if  (X60QxX60Qh_4607) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4606).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4606);}
              ;}
            ;
            returnLabelX60Qh_4608: ;}}
        returnLabelX60Qh_4605: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4611 = X60Qx_157.fld_1;
          {
            if  (destX60Qh_4611) {
              NB8 X60QxX60Qh_4612 = arcDec_0_sysvq0asl((&(*destX60Qh_4611).r_00));
              if  (X60QxX60Qh_4612) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4611).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4611);}
              ;}
            ;
            returnLabelX60Qh_4613: ;}}
        returnLabelX60Qh_4610: ;}}
    exc_0_sysvq0asl = X60QexitExc_418;
    return result_137;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_144 = (&result_137.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4614 = (*X60Qlhs_144);
    {
      if  (destX60Qh_4614) {
        NB8 X60QxX60Qh_4615 = arcDec_0_sysvq0asl((&(*destX60Qh_4614).r_00));
        if  (X60QxX60Qh_4615) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4614).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4614);}
        ;}
      ;
      returnLabelX60Qh_4616: ;}}
  (*X60Qlhs_144) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4617 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4617) = NIM_NIL;
      returnLabelX60Qh_4618: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_419 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4621 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4621) {
            NB8 X60QxX60Qh_4622 = arcDec_0_sysvq0asl((&(*destX60Qh_4621).r_00));
            if  (X60QxX60Qh_4622) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4621).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4621);}
            ;}
          ;
          returnLabelX60Qh_4623: ;}}
      returnLabelX60Qh_4620: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4626 = X60Qx_158.fld_1;
        {
          if  (destX60Qh_4626) {
            NB8 X60QxX60Qh_4627 = arcDec_0_sysvq0asl((&(*destX60Qh_4626).r_00));
            if  (X60QxX60Qh_4627) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4626).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4626);}
            ;}
          ;
          returnLabelX60Qh_4628: ;}}
      returnLabelX60Qh_4625: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4631 = X60Qx_157.fld_1;
        {
          if  (destX60Qh_4631) {
            NB8 X60QxX60Qh_4632 = arcDec_0_sysvq0asl((&(*destX60Qh_4631).r_00));
            if  (X60QxX60Qh_4632) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4631).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4631);}
            ;}
          ;
          returnLabelX60Qh_4633: ;}}
      returnLabelX60Qh_4630: ;}}
  exc_0_sysvq0asl = X60QexitExc_419;
  return result_137;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm clip_5_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, NI64 min_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* max_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_138;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4636 = (&(*(&result_138)).fld_1);
        {
          (*destX60Qh_4636) = NIM_NIL;
          returnLabelX60Qh_4637: ;}}
      returnLabelX60Qh_4635: ;}}
  result_138.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_159 = dtype_0_bachjlq201(x_5);
  DType_0_dtyez3dct1 X60Qx_160 = dtype_0_bachjlq201(max_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_161 = resultType_0_dtyez3dct1(X60Qx_159, X60Qx_160);
  if  (X60Qx_161.fld_0) {
    result_138.fld_0 = X60Qx_161.fld_0;
    return result_138;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_162 = backend_1_bachjlq201(x_5);
  DType_0_dtyez3dct1 X60Qx_163 = fitted_0_defnmf4di(X60Qx_161.fld_1, X60Qx_162);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = astype_0_bachjlq201(x_5, X60Qx_163, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_138.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_420 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4640 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4640) {
              NB8 X60QxX60Qh_4641 = arcDec_0_sysvq0asl((&(*destX60Qh_4640).r_00));
              if  (X60QxX60Qh_4641) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4640).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4640);}
              ;}
            ;
            returnLabelX60Qh_4642: ;}}
        returnLabelX60Qh_4639: ;}}
    exc_0_sysvq0asl = X60QexitExc_420;
    return result_138;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_145 = (&result_138.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4643 = (*X60Qlhs_145);
    {
      if  (destX60Qh_4643) {
        NB8 X60QxX60Qh_4644 = arcDec_0_sysvq0asl((&(*destX60Qh_4643).r_00));
        if  (X60QxX60Qh_4644) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4643).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4643);}
        ;}
      ;
      returnLabelX60Qh_4645: ;}}
  (*X60Qlhs_145) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4646 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4646) = NIM_NIL;
      returnLabelX60Qh_4647: ;}}
  if  ((!(min_5 == ((NI64)(IL64(-9223372036854775807) - IL64(1)))))) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = maximum_1_witlvx8bf(result_138.fld_1, min_5);
      if  (X60QcanRaise_1.fld_0) {
        result_138.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_421 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4650 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_4650) {
                  NB8 X60QxX60Qh_4651 = arcDec_0_sysvq0asl((&(*destX60Qh_4650).r_00));
                  if  (X60QxX60Qh_4651) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4650).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_4650);}
                  ;}
                ;
                returnLabelX60Qh_4652: ;}}
            returnLabelX60Qh_4649: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4655 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_4655) {
                  NB8 X60QxX60Qh_4656 = arcDec_0_sysvq0asl((&(*destX60Qh_4655).r_00));
                  if  (X60QxX60Qh_4656) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4655).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_4655);}
                  ;}
                ;
                returnLabelX60Qh_4657: ;}}
            returnLabelX60Qh_4654: ;}}
        exc_0_sysvq0asl = X60QexitExc_421;
        return result_138;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_146 = (&result_138.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4658 = (*X60Qlhs_146);
        {
          if  (destX60Qh_4658) {
            NB8 X60QxX60Qh_4659 = arcDec_0_sysvq0asl((&(*destX60Qh_4658).r_00));
            if  (X60QxX60Qh_4659) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4658).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4658);}
            ;}
          ;
          returnLabelX60Qh_4660: ;}}
      (*X60Qlhs_146) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4661 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_4661) = NIM_NIL;
          returnLabelX60Qh_4662: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4665 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_4665) {
                NB8 X60QxX60Qh_4666 = arcDec_0_sysvq0asl((&(*destX60Qh_4665).r_00));
                if  (X60QxX60Qh_4666) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4665).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_4665);}
                ;}
              ;
              returnLabelX60Qh_4667: ;}}
          returnLabelX60Qh_4664: ;}}}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = minimum_0_funtz6gny(result_138.fld_1, max_5);
  if  (X60QcanRaise_2.fld_0) {
    result_138.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_422 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4670 = X60QcanRaise_2.fld_1;
          {
            if  (destX60Qh_4670) {
              NB8 X60QxX60Qh_4671 = arcDec_0_sysvq0asl((&(*destX60Qh_4670).r_00));
              if  (X60QxX60Qh_4671) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4670).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4670);}
              ;}
            ;
            returnLabelX60Qh_4672: ;}}
        returnLabelX60Qh_4669: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4675 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4675) {
              NB8 X60QxX60Qh_4676 = arcDec_0_sysvq0asl((&(*destX60Qh_4675).r_00));
              if  (X60QxX60Qh_4676) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4675).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4675);}
              ;}
            ;
            returnLabelX60Qh_4677: ;}}
        returnLabelX60Qh_4674: ;}}
    exc_0_sysvq0asl = X60QexitExc_422;
    return result_138;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_147 = (&result_138.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4678 = (*X60Qlhs_147);
    {
      if  (destX60Qh_4678) {
        NB8 X60QxX60Qh_4679 = arcDec_0_sysvq0asl((&(*destX60Qh_4678).r_00));
        if  (X60QxX60Qh_4679) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4678).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4678);}
        ;}
      ;
      returnLabelX60Qh_4680: ;}}
  (*X60Qlhs_147) = X60QcanRaise_2.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4681 = (&X60QcanRaise_2.fld_1);
    {
      (*destX60Qh_4681) = NIM_NIL;
      returnLabelX60Qh_4682: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_423 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4685 = X60QcanRaise_2.fld_1;
        {
          if  (destX60Qh_4685) {
            NB8 X60QxX60Qh_4686 = arcDec_0_sysvq0asl((&(*destX60Qh_4685).r_00));
            if  (X60QxX60Qh_4686) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4685).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4685);}
            ;}
          ;
          returnLabelX60Qh_4687: ;}}
      returnLabelX60Qh_4684: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4690 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4690) {
            NB8 X60QxX60Qh_4691 = arcDec_0_sysvq0asl((&(*destX60Qh_4690).r_00));
            if  (X60QxX60Qh_4691) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4690).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4690);}
            ;}
          ;
          returnLabelX60Qh_4692: ;}}
      returnLabelX60Qh_4689: ;}}
  exc_0_sysvq0asl = X60QexitExc_423;
  return result_138;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm searchsorted_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_133, NF64 x2_133, string_0_sysvq0asl side_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_139;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4695 = (&(*(&result_139)).fld_1);
        {
          (*destX60Qh_4695) = NIM_NIL;
          returnLabelX60Qh_4696: ;}}
      returnLabelX60Qh_4694: ;}}
  result_139.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_164 = beside_1_bes7hmm4v1(x1_133, x2_133);
  if  (X60Qx_164.fld_0) {
    result_139.fld_0 = X60Qx_164.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_424 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4699 = X60Qx_164.fld_1;
          {
            if  (destX60Qh_4699) {
              NB8 X60QxX60Qh_4700 = arcDec_0_sysvq0asl((&(*destX60Qh_4699).r_00));
              if  (X60QxX60Qh_4700) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4699).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4699);}
              ;}
            ;
            returnLabelX60Qh_4701: ;}}
        returnLabelX60Qh_4698: ;}}
    exc_0_sysvq0asl = X60QexitExc_424;
    return result_139;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = searchsorted_0_funtz6gny(x1_133, X60Qx_164.fld_1, side_0);
  if  (X60QcanRaise_0.fld_0) {
    result_139.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_425 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4704 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4704) {
              NB8 X60QxX60Qh_4705 = arcDec_0_sysvq0asl((&(*destX60Qh_4704).r_00));
              if  (X60QxX60Qh_4705) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4704).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4704);}
              ;}
            ;
            returnLabelX60Qh_4706: ;}}
        returnLabelX60Qh_4703: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4709 = X60Qx_164.fld_1;
          {
            if  (destX60Qh_4709) {
              NB8 X60QxX60Qh_4710 = arcDec_0_sysvq0asl((&(*destX60Qh_4709).r_00));
              if  (X60QxX60Qh_4710) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4709).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4709);}
              ;}
            ;
            returnLabelX60Qh_4711: ;}}
        returnLabelX60Qh_4708: ;}}
    exc_0_sysvq0asl = X60QexitExc_425;
    return result_139;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_148 = (&result_139.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4712 = (*X60Qlhs_148);
    {
      if  (destX60Qh_4712) {
        NB8 X60QxX60Qh_4713 = arcDec_0_sysvq0asl((&(*destX60Qh_4712).r_00));
        if  (X60QxX60Qh_4713) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4712).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4712);}
        ;}
      ;
      returnLabelX60Qh_4714: ;}}
  (*X60Qlhs_148) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4715 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4715) = NIM_NIL;
      returnLabelX60Qh_4716: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_426 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4719 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4719) {
            NB8 X60QxX60Qh_4720 = arcDec_0_sysvq0asl((&(*destX60Qh_4719).r_00));
            if  (X60QxX60Qh_4720) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4719).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4719);}
            ;}
          ;
          returnLabelX60Qh_4721: ;}}
      returnLabelX60Qh_4718: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4724 = X60Qx_164.fld_1;
        {
          if  (destX60Qh_4724) {
            NB8 X60QxX60Qh_4725 = arcDec_0_sysvq0asl((&(*destX60Qh_4724).r_00));
            if  (X60QxX60Qh_4725) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4724).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4724);}
            ;}
          ;
          returnLabelX60Qh_4726: ;}}
      returnLabelX60Qh_4723: ;}}
  exc_0_sysvq0asl = X60QexitExc_426;
  return result_139;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm searchsorted_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_134, NI64 x2_134, string_0_sysvq0asl side_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_140;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4729 = (&(*(&result_140)).fld_1);
        {
          (*destX60Qh_4729) = NIM_NIL;
          returnLabelX60Qh_4730: ;}}
      returnLabelX60Qh_4728: ;}}
  result_140.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_165 = beside_2_bes7hmm4v1(x1_134, x2_134, NIM_TRUE);
  if  (X60Qx_165.fld_0) {
    result_140.fld_0 = X60Qx_165.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_427 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4733 = X60Qx_165.fld_1;
          {
            if  (destX60Qh_4733) {
              NB8 X60QxX60Qh_4734 = arcDec_0_sysvq0asl((&(*destX60Qh_4733).r_00));
              if  (X60QxX60Qh_4734) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4733).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4733);}
              ;}
            ;
            returnLabelX60Qh_4735: ;}}
        returnLabelX60Qh_4732: ;}}
    exc_0_sysvq0asl = X60QexitExc_427;
    return result_140;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = searchsorted_0_funtz6gny(x1_134, X60Qx_165.fld_1, side_1);
  if  (X60QcanRaise_0.fld_0) {
    result_140.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_428 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4738 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4738) {
              NB8 X60QxX60Qh_4739 = arcDec_0_sysvq0asl((&(*destX60Qh_4738).r_00));
              if  (X60QxX60Qh_4739) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4738).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4738);}
              ;}
            ;
            returnLabelX60Qh_4740: ;}}
        returnLabelX60Qh_4737: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4743 = X60Qx_165.fld_1;
          {
            if  (destX60Qh_4743) {
              NB8 X60QxX60Qh_4744 = arcDec_0_sysvq0asl((&(*destX60Qh_4743).r_00));
              if  (X60QxX60Qh_4744) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4743).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4743);}
              ;}
            ;
            returnLabelX60Qh_4745: ;}}
        returnLabelX60Qh_4742: ;}}
    exc_0_sysvq0asl = X60QexitExc_428;
    return result_140;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_149 = (&result_140.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4746 = (*X60Qlhs_149);
    {
      if  (destX60Qh_4746) {
        NB8 X60QxX60Qh_4747 = arcDec_0_sysvq0asl((&(*destX60Qh_4746).r_00));
        if  (X60QxX60Qh_4747) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4746).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4746);}
        ;}
      ;
      returnLabelX60Qh_4748: ;}}
  (*X60Qlhs_149) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4749 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4749) = NIM_NIL;
      returnLabelX60Qh_4750: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_429 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4753 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4753) {
            NB8 X60QxX60Qh_4754 = arcDec_0_sysvq0asl((&(*destX60Qh_4753).r_00));
            if  (X60QxX60Qh_4754) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4753).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4753);}
            ;}
          ;
          returnLabelX60Qh_4755: ;}}
      returnLabelX60Qh_4752: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4758 = X60Qx_165.fld_1;
        {
          if  (destX60Qh_4758) {
            NB8 X60QxX60Qh_4759 = arcDec_0_sysvq0asl((&(*destX60Qh_4758).r_00));
            if  (X60QxX60Qh_4759) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4758).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4758);}
            ;}
          ;
          returnLabelX60Qh_4760: ;}}
      returnLabelX60Qh_4757: ;}}
  exc_0_sysvq0asl = X60QexitExc_429;
  return result_140;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm searchsorted_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_135, NF64 x2_135, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* sorter_0, string_0_sysvq0asl side_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_141;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4763 = (&(*(&result_141)).fld_1);
        {
          (*destX60Qh_4763) = NIM_NIL;
          returnLabelX60Qh_4764: ;}}
      returnLabelX60Qh_4762: ;}}
  result_141.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_166 = beside_1_bes7hmm4v1(x1_135, x2_135);
  if  (X60Qx_166.fld_0) {
    result_141.fld_0 = X60Qx_166.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_430 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4767 = X60Qx_166.fld_1;
          {
            if  (destX60Qh_4767) {
              NB8 X60QxX60Qh_4768 = arcDec_0_sysvq0asl((&(*destX60Qh_4767).r_00));
              if  (X60QxX60Qh_4768) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4767).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4767);}
              ;}
            ;
            returnLabelX60Qh_4769: ;}}
        returnLabelX60Qh_4766: ;}}
    exc_0_sysvq0asl = X60QexitExc_430;
    return result_141;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = searchsorted_1_funtz6gny(x1_135, X60Qx_166.fld_1, sorter_0, side_2);
  if  (X60QcanRaise_0.fld_0) {
    result_141.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_431 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4772 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4772) {
              NB8 X60QxX60Qh_4773 = arcDec_0_sysvq0asl((&(*destX60Qh_4772).r_00));
              if  (X60QxX60Qh_4773) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4772).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4772);}
              ;}
            ;
            returnLabelX60Qh_4774: ;}}
        returnLabelX60Qh_4771: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4777 = X60Qx_166.fld_1;
          {
            if  (destX60Qh_4777) {
              NB8 X60QxX60Qh_4778 = arcDec_0_sysvq0asl((&(*destX60Qh_4777).r_00));
              if  (X60QxX60Qh_4778) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4777).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4777);}
              ;}
            ;
            returnLabelX60Qh_4779: ;}}
        returnLabelX60Qh_4776: ;}}
    exc_0_sysvq0asl = X60QexitExc_431;
    return result_141;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_150 = (&result_141.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4780 = (*X60Qlhs_150);
    {
      if  (destX60Qh_4780) {
        NB8 X60QxX60Qh_4781 = arcDec_0_sysvq0asl((&(*destX60Qh_4780).r_00));
        if  (X60QxX60Qh_4781) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4780).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4780);}
        ;}
      ;
      returnLabelX60Qh_4782: ;}}
  (*X60Qlhs_150) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4783 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4783) = NIM_NIL;
      returnLabelX60Qh_4784: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_432 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4787 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4787) {
            NB8 X60QxX60Qh_4788 = arcDec_0_sysvq0asl((&(*destX60Qh_4787).r_00));
            if  (X60QxX60Qh_4788) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4787).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4787);}
            ;}
          ;
          returnLabelX60Qh_4789: ;}}
      returnLabelX60Qh_4786: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4792 = X60Qx_166.fld_1;
        {
          if  (destX60Qh_4792) {
            NB8 X60QxX60Qh_4793 = arcDec_0_sysvq0asl((&(*destX60Qh_4792).r_00));
            if  (X60QxX60Qh_4793) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4792).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4792);}
            ;}
          ;
          returnLabelX60Qh_4794: ;}}
      returnLabelX60Qh_4791: ;}}
  exc_0_sysvq0asl = X60QexitExc_432;
  return result_141;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm searchsorted_3_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_136, NI64 x2_136, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* sorter_1, string_0_sysvq0asl side_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_142;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4797 = (&(*(&result_142)).fld_1);
        {
          (*destX60Qh_4797) = NIM_NIL;
          returnLabelX60Qh_4798: ;}}
      returnLabelX60Qh_4796: ;}}
  result_142.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_167 = beside_2_bes7hmm4v1(x1_136, x2_136, NIM_TRUE);
  if  (X60Qx_167.fld_0) {
    result_142.fld_0 = X60Qx_167.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_433 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4801 = X60Qx_167.fld_1;
          {
            if  (destX60Qh_4801) {
              NB8 X60QxX60Qh_4802 = arcDec_0_sysvq0asl((&(*destX60Qh_4801).r_00));
              if  (X60QxX60Qh_4802) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4801).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4801);}
              ;}
            ;
            returnLabelX60Qh_4803: ;}}
        returnLabelX60Qh_4800: ;}}
    exc_0_sysvq0asl = X60QexitExc_433;
    return result_142;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = searchsorted_1_funtz6gny(x1_136, X60Qx_167.fld_1, sorter_1, side_3);
  if  (X60QcanRaise_0.fld_0) {
    result_142.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_434 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4806 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4806) {
              NB8 X60QxX60Qh_4807 = arcDec_0_sysvq0asl((&(*destX60Qh_4806).r_00));
              if  (X60QxX60Qh_4807) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4806).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4806);}
              ;}
            ;
            returnLabelX60Qh_4808: ;}}
        returnLabelX60Qh_4805: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4811 = X60Qx_167.fld_1;
          {
            if  (destX60Qh_4811) {
              NB8 X60QxX60Qh_4812 = arcDec_0_sysvq0asl((&(*destX60Qh_4811).r_00));
              if  (X60QxX60Qh_4812) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4811).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4811);}
              ;}
            ;
            returnLabelX60Qh_4813: ;}}
        returnLabelX60Qh_4810: ;}}
    exc_0_sysvq0asl = X60QexitExc_434;
    return result_142;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_151 = (&result_142.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4814 = (*X60Qlhs_151);
    {
      if  (destX60Qh_4814) {
        NB8 X60QxX60Qh_4815 = arcDec_0_sysvq0asl((&(*destX60Qh_4814).r_00));
        if  (X60QxX60Qh_4815) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4814).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4814);}
        ;}
      ;
      returnLabelX60Qh_4816: ;}}
  (*X60Qlhs_151) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4817 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4817) = NIM_NIL;
      returnLabelX60Qh_4818: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_435 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4821 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4821) {
            NB8 X60QxX60Qh_4822 = arcDec_0_sysvq0asl((&(*destX60Qh_4821).r_00));
            if  (X60QxX60Qh_4822) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4821).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4821);}
            ;}
          ;
          returnLabelX60Qh_4823: ;}}
      returnLabelX60Qh_4820: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4826 = X60Qx_167.fld_1;
        {
          if  (destX60Qh_4826) {
            NB8 X60QxX60Qh_4827 = arcDec_0_sysvq0asl((&(*destX60Qh_4826).r_00));
            if  (X60QxX60Qh_4827) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4826).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4826);}
            ;}
          ;
          returnLabelX60Qh_4828: ;}}
      returnLabelX60Qh_4825: ;}}
  exc_0_sysvq0asl = X60QexitExc_435;
  return result_142;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm complex_2_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* re_1, NI64 im_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_144;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4865 = (&(*(&result_144)).fld_1);
        {
          (*destX60Qh_4865) = NIM_NIL;
          returnLabelX60Qh_4866: ;}}
      returnLabelX60Qh_4864: ;}}
  result_144.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_169 = beside_2_bes7hmm4v1(re_1, im_1, NIM_FALSE);
  if  (X60Qx_169.fld_0) {
    result_144.fld_0 = X60Qx_169.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_439 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4869 = X60Qx_169.fld_1;
          {
            if  (destX60Qh_4869) {
              NB8 X60QxX60Qh_4870 = arcDec_0_sysvq0asl((&(*destX60Qh_4869).r_00));
              if  (X60QxX60Qh_4870) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4869).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4869);}
              ;}
            ;
            returnLabelX60Qh_4871: ;}}
        returnLabelX60Qh_4868: ;}}
    exc_0_sysvq0asl = X60QexitExc_439;
    return result_144;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = complex_1_funtz6gny(re_1, X60Qx_169.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_144.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_440 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4874 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4874) {
              NB8 X60QxX60Qh_4875 = arcDec_0_sysvq0asl((&(*destX60Qh_4874).r_00));
              if  (X60QxX60Qh_4875) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4874).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4874);}
              ;}
            ;
            returnLabelX60Qh_4876: ;}}
        returnLabelX60Qh_4873: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4879 = X60Qx_169.fld_1;
          {
            if  (destX60Qh_4879) {
              NB8 X60QxX60Qh_4880 = arcDec_0_sysvq0asl((&(*destX60Qh_4879).r_00));
              if  (X60QxX60Qh_4880) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4879).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4879);}
              ;}
            ;
            returnLabelX60Qh_4881: ;}}
        returnLabelX60Qh_4878: ;}}
    exc_0_sysvq0asl = X60QexitExc_440;
    return result_144;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_153 = (&result_144.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4882 = (*X60Qlhs_153);
    {
      if  (destX60Qh_4882) {
        NB8 X60QxX60Qh_4883 = arcDec_0_sysvq0asl((&(*destX60Qh_4882).r_00));
        if  (X60QxX60Qh_4883) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4882).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4882);}
        ;}
      ;
      returnLabelX60Qh_4884: ;}}
  (*X60Qlhs_153) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4885 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4885) = NIM_NIL;
      returnLabelX60Qh_4886: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_441 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4889 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4889) {
            NB8 X60QxX60Qh_4890 = arcDec_0_sysvq0asl((&(*destX60Qh_4889).r_00));
            if  (X60QxX60Qh_4890) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4889).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4889);}
            ;}
          ;
          returnLabelX60Qh_4891: ;}}
      returnLabelX60Qh_4888: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4894 = X60Qx_169.fld_1;
        {
          if  (destX60Qh_4894) {
            NB8 X60QxX60Qh_4895 = arcDec_0_sysvq0asl((&(*destX60Qh_4894).r_00));
            if  (X60QxX60Qh_4895) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4894).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4894);}
            ;}
          ;
          returnLabelX60Qh_4896: ;}}
      returnLabelX60Qh_4893: ;}}
  exc_0_sysvq0asl = X60QexitExc_441;
  return result_144;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm complex_4_witlvx8bf(NI64 re_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* im_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_146;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4933 = (&(*(&result_146)).fld_1);
        {
          (*destX60Qh_4933) = NIM_NIL;
          returnLabelX60Qh_4934: ;}}
      returnLabelX60Qh_4932: ;}}
  result_146.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_171 = beside_2_bes7hmm4v1(im_3, re_3, NIM_FALSE);
  if  (X60Qx_171.fld_0) {
    result_146.fld_0 = X60Qx_171.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_445 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4937 = X60Qx_171.fld_1;
          {
            if  (destX60Qh_4937) {
              NB8 X60QxX60Qh_4938 = arcDec_0_sysvq0asl((&(*destX60Qh_4937).r_00));
              if  (X60QxX60Qh_4938) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4937).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4937);}
              ;}
            ;
            returnLabelX60Qh_4939: ;}}
        returnLabelX60Qh_4936: ;}}
    exc_0_sysvq0asl = X60QexitExc_445;
    return result_146;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = complex_1_funtz6gny(X60Qx_171.fld_1, im_3);
  if  (X60QcanRaise_0.fld_0) {
    result_146.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_446 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4942 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_4942) {
              NB8 X60QxX60Qh_4943 = arcDec_0_sysvq0asl((&(*destX60Qh_4942).r_00));
              if  (X60QxX60Qh_4943) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4942).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4942);}
              ;}
            ;
            returnLabelX60Qh_4944: ;}}
        returnLabelX60Qh_4941: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4947 = X60Qx_171.fld_1;
          {
            if  (destX60Qh_4947) {
              NB8 X60QxX60Qh_4948 = arcDec_0_sysvq0asl((&(*destX60Qh_4947).r_00));
              if  (X60QxX60Qh_4948) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4947).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_4947);}
              ;}
            ;
            returnLabelX60Qh_4949: ;}}
        returnLabelX60Qh_4946: ;}}
    exc_0_sysvq0asl = X60QexitExc_446;
    return result_146;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_155 = (&result_146.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4950 = (*X60Qlhs_155);
    {
      if  (destX60Qh_4950) {
        NB8 X60QxX60Qh_4951 = arcDec_0_sysvq0asl((&(*destX60Qh_4950).r_00));
        if  (X60QxX60Qh_4951) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4950).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4950);}
        ;}
      ;
      returnLabelX60Qh_4952: ;}}
  (*X60Qlhs_155) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4953 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_4953) = NIM_NIL;
      returnLabelX60Qh_4954: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_447 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4957 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_4957) {
            NB8 X60QxX60Qh_4958 = arcDec_0_sysvq0asl((&(*destX60Qh_4957).r_00));
            if  (X60QxX60Qh_4958) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4957).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4957);}
            ;}
          ;
          returnLabelX60Qh_4959: ;}}
      returnLabelX60Qh_4956: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4962 = X60Qx_171.fld_1;
        {
          if  (destX60Qh_4962) {
            NB8 X60QxX60Qh_4963 = arcDec_0_sysvq0asl((&(*destX60Qh_4962).r_00));
            if  (X60QxX60Qh_4963) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4962).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_4962);}
            ;}
          ;
          returnLabelX60Qh_4964: ;}}
      returnLabelX60Qh_4961: ;}}
  exc_0_sysvq0asl = X60QexitExc_447;
  return result_146;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_4965 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_4965) = NIM_NIL;
      returnLabelX60Qh_4966: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_4967 = dest_0.fld_1;
    {
      if  (destX60Qh_4967) {
        NB8 X60QxX60Qh_4968 = arcDec_0_sysvq0asl((&(*destX60Qh_4967).r_00));
        if  (X60QxX60Qh_4968) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_4967).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_4967);}
        ;}
      ;
      returnLabelX60Qh_4969: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
