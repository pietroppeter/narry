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
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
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
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm;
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
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_spe7ko8lg(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_7_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm exp_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_3_opeox9hqg(NF64 x1_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_3_opeox9hqg(NF64 x1_25, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_25);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logaddexp_2_witlvx8bf(NF64 x1_110, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_110);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_122, NI64 axis_16, NB8 keepdims_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isfinite_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_38);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_122, NF64 x2_122);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_110, NI64 axis_8, NB8 keepdims_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm log_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm squeeze_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_97, NI64 axis_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_23, openArray_0_Ij9i6zj_alg6wab0a shape_1);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_92, NF64 x2_92);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm log1p_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_3_opeox9hqg(NF64 x1_58, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_58);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_5_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_5, NF64 x1_127, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_127);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expit_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0){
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
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_0 = minusQ_7_opeox9hqg(x_0);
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
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_1 = exp_0_funtz6gny(X60Qx_0.fld_1);
  if  (X60Qx_1.fld_0) {
    result_0.fld_0 = X60Qx_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_12 = X60Qx_1.fld_1;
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
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_0 = X60Qx_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_20 = (&X60Qx_1.fld_1);
    {
      (*destX60Qh_20) = NIM_NIL;
      returnLabelX60Qh_21: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_2 = plusQ_3_opeox9hqg(1.0, X60Qtmp_0);
  if  (X60Qx_2.fld_0) {
    result_0.fld_0 = X60Qx_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_24 = X60Qx_2.fld_1;
          {
            if  (destX60Qh_24) {
              NB8 X60QxX60Qh_25 = arcDec_0_sysvq0asl((&(*destX60Qh_24).r_00));
              if  (X60QxX60Qh_25) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_24).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_24);}
              ;}
            ;
            returnLabelX60Qh_26: ;}}
        returnLabelX60Qh_23: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_29 = X60Qx_1.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_34 = X60Qx_0.fld_1;
          {
            if  (destX60Qh_34) {
              NB8 X60QxX60Qh_35 = arcDec_0_sysvq0asl((&(*destX60Qh_34).r_00));
              if  (X60QxX60Qh_35) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_34).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_34);}
              ;}
            ;
            returnLabelX60Qh_36: ;}}
        returnLabelX60Qh_33: ;}}
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qx_2.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_37 = (&X60Qx_2.fld_1);
    {
      (*destX60Qh_37) = NIM_NIL;
      returnLabelX60Qh_38: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_3_opeox9hqg(1.0, X60Qtmp_1);
  if  (X60QcanRaise_0.fld_0) {
    result_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_41 = X60QcanRaise_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_46 = X60Qx_2.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_56 = X60Qx_0.fld_1;
          {
            if  (destX60Qh_56) {
              NB8 X60QxX60Qh_57 = arcDec_0_sysvq0asl((&(*destX60Qh_56).r_00));
              if  (X60QxX60Qh_57) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_56).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_56);}
              ;}
            ;
            returnLabelX60Qh_58: ;}}
        returnLabelX60Qh_55: ;}}
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&result_0.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_59 = (*X60Qlhs_2);
    {
      if  (destX60Qh_59) {
        NB8 X60QxX60Qh_60 = arcDec_0_sysvq0asl((&(*destX60Qh_59).r_00));
        if  (X60QxX60Qh_60) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_59).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_59);}
        ;}
      ;
      returnLabelX60Qh_61: ;}}
  (*X60Qlhs_2) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_62 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_62) = NIM_NIL;
      returnLabelX60Qh_63: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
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
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_71 = X60Qx_2.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_76 = X60Qx_1.fld_1;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_81 = X60Qx_0.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_4;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logExpit_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_1;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_86 = (&(*(&result_1)).fld_1);
        {
          (*destX60Qh_86) = NIM_NIL;
          returnLabelX60Qh_87: ;}}
      returnLabelX60Qh_85: ;}}
  result_1.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_3 = minusQ_7_opeox9hqg(x_1);
  if  (X60Qx_3.fld_0) {
    result_1.fld_0 = X60Qx_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_90 = X60Qx_3.fld_1;
          {
            if  (destX60Qh_90) {
              NB8 X60QxX60Qh_91 = arcDec_0_sysvq0asl((&(*destX60Qh_90).r_00));
              if  (X60QxX60Qh_91) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_90).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_90);}
              ;}
            ;
            returnLabelX60Qh_92: ;}}
        returnLabelX60Qh_89: ;}}
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_4 = logaddexp_2_witlvx8bf(0.0, X60Qx_3.fld_1);
  if  (X60Qx_4.fld_0) {
    result_1.fld_0 = X60Qx_4.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_95 = X60Qx_4.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_100 = X60Qx_3.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_7_opeox9hqg(X60Qx_4.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_105 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_105) {
              NB8 X60QxX60Qh_106 = arcDec_0_sysvq0asl((&(*destX60Qh_105).r_00));
              if  (X60QxX60Qh_106) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_105).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_105);}
              ;}
            ;
            returnLabelX60Qh_107: ;}}
        returnLabelX60Qh_104: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_110 = X60Qx_4.fld_1;
          {
            if  (destX60Qh_110) {
              NB8 X60QxX60Qh_111 = arcDec_0_sysvq0asl((&(*destX60Qh_110).r_00));
              if  (X60QxX60Qh_111) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_110).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_110);}
              ;}
            ;
            returnLabelX60Qh_112: ;}}
        returnLabelX60Qh_109: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_115 = X60Qx_3.fld_1;
          {
            if  (destX60Qh_115) {
              NB8 X60QxX60Qh_116 = arcDec_0_sysvq0asl((&(*destX60Qh_115).r_00));
              if  (X60QxX60Qh_116) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_115).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_115);}
              ;}
            ;
            returnLabelX60Qh_117: ;}}
        returnLabelX60Qh_114: ;}}
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_3 = (&result_1.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_118 = (*X60Qlhs_3);
    {
      if  (destX60Qh_118) {
        NB8 X60QxX60Qh_119 = arcDec_0_sysvq0asl((&(*destX60Qh_118).r_00));
        if  (X60QxX60Qh_119) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_118).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_118);}
        ;}
      ;
      returnLabelX60Qh_120: ;}}
  (*X60Qlhs_3) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_121 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_121) = NIM_NIL;
      returnLabelX60Qh_122: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_125 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_125) {
            NB8 X60QxX60Qh_126 = arcDec_0_sysvq0asl((&(*destX60Qh_125).r_00));
            if  (X60QxX60Qh_126) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_125).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_125);}
            ;}
          ;
          returnLabelX60Qh_127: ;}}
      returnLabelX60Qh_124: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_130 = X60Qx_4.fld_1;
        {
          if  (destX60Qh_130) {
            NB8 X60QxX60Qh_131 = arcDec_0_sysvq0asl((&(*destX60Qh_130).r_00));
            if  (X60QxX60Qh_131) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_130).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_130);}
            ;}
          ;
          returnLabelX60Qh_132: ;}}
      returnLabelX60Qh_129: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_135 = X60Qx_3.fld_1;
        {
          if  (destX60Qh_135) {
            NB8 X60QxX60Qh_136 = arcDec_0_sysvq0asl((&(*destX60Qh_135).r_00));
            if  (X60QxX60Qh_136) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_135).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_135);}
            ;}
          ;
          returnLabelX60Qh_137: ;}}
      returnLabelX60Qh_134: ;}}
  exc_0_sysvq0asl = X60QexitExc_8;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm largest_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, NI64 axis_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&result_2));
  result_2.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm top_0 = max_1_funtz6gny(x_2, axis_0, NIM_TRUE);
  if  (top_0.fld_0) {
    result_2.fld_0 = top_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_0);
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_5 = isfinite_0_funtz6gny(top_0.fld_1);
  if  (X60Qx_5.fld_0) {
    result_2.fld_0 = X60Qx_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_0);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_witlvx8bf(X60Qx_5.fld_1, top_0.fld_1, 0.0);
  if  (X60QcanRaise_0.fld_0) {
    result_2.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_0);
    exc_0_sysvq0asl = X60QexitExc_11;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_2.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((*X60Qlhs_4));
  (*X60Qlhs_4) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_0);
  exc_0_sysvq0asl = X60QexitExc_12;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logsumexp_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, NI64 axis_1, NB8 keepdims_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&result_3));
  result_3.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm top_1 = largest_0_spe7ko8lg(x_3, axis_1);
  if  (top_1.fld_0) {
    result_3.fld_0 = top_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_1);
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(x_3);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_1.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_6 = minusQ_0_opeox9hqg(X60Qxc_0, X60Qxc_1);
  if  (X60Qx_6.fld_0) {
    result_3.fld_0 = X60Qx_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_1);
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_7 = exp_0_funtz6gny(X60Qx_6.fld_1);
  if  (X60Qx_7.fld_0) {
    result_3.fld_0 = X60Qx_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_1);
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_8 = sum_1_funtz6gny(X60Qx_7.fld_1, axis_1, NIM_TRUE);
  if  (X60Qx_8.fld_0) {
    result_3.fld_0 = X60Qx_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_1);
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_9 = log_0_funtz6gny(X60Qx_8.fld_1);
  if  (X60Qx_9.fld_0) {
    result_3.fld_0 = X60Qx_9.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_9);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_1);
    exc_0_sysvq0asl = X60QexitExc_17;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qx_9.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&X60Qx_9.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = top_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&top_1.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_5, X60Qtmp_6);
  if  (X60QcanRaise_0.fld_0) {
    result_3.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_9);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_1);
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&result_3.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((*X60Qlhs_7));
  (*X60Qlhs_7) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&X60QcanRaise_0.fld_1));
  if  ((!keepdims_0)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = squeeze_0_funtz6gny(result_3.fld_1, axis_1);
      if  (X60QcanRaise_1.fld_0) {
        result_3.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_9);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_8);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_7);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_6);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_1);
        exc_0_sysvq0asl = X60QexitExc_19;
        return result_3;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&result_3.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((*X60Qlhs_8));
      (*X60Qlhs_8) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60QcanRaise_1);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_9);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_8);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_7);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_6);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_1);
  exc_0_sysvq0asl = X60QexitExc_20;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logsumexp_1_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_4;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_140 = (&(*(&result_4)).fld_1);
        {
          (*destX60Qh_140) = NIM_NIL;
          returnLabelX60Qh_141: ;}}
      returnLabelX60Qh_139: ;}}
  result_4.fld_0 = IL64(0);
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(-1)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_10;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_10 = (openArray_0_Ij9i6zj_alg6wab0a){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_10 = (openArray_0_Ij9i6zj_alg6wab0a){
            .a_0 = ((NI64*)(&(*(&X60QconstRefTemp_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_144: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_11 = reshape_0_bachjlq201(x_4, X60Qx_10);
  if  (X60Qx_11.fld_0) {
    result_4.fld_0 = X60Qx_11.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_147 = X60Qx_11.fld_1;
          {
            if  (destX60Qh_147) {
              NB8 X60QxX60Qh_148 = arcDec_0_sysvq0asl((&(*destX60Qh_147).r_00));
              if  (X60QxX60Qh_148) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_147).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_147);}
              ;}
            ;
            returnLabelX60Qh_149: ;}}
        returnLabelX60Qh_146: ;}}
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_4;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = logsumexp_0_spe7ko8lg(X60Qx_11.fld_1, IL64(0), NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_4.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_152 = X60QcanRaise_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_157 = X60Qx_11.fld_1;
          {
            if  (destX60Qh_157) {
              NB8 X60QxX60Qh_158 = arcDec_0_sysvq0asl((&(*destX60Qh_157).r_00));
              if  (X60QxX60Qh_158) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_157).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_157);}
              ;}
            ;
            returnLabelX60Qh_159: ;}}
        returnLabelX60Qh_156: ;}}
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_9 = (&result_4.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_160 = (*X60Qlhs_9);
    {
      if  (destX60Qh_160) {
        NB8 X60QxX60Qh_161 = arcDec_0_sysvq0asl((&(*destX60Qh_160).r_00));
        if  (X60QxX60Qh_161) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_160).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_160);}
        ;}
      ;
      returnLabelX60Qh_162: ;}}
  (*X60Qlhs_9) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_163 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_163) = NIM_NIL;
      returnLabelX60Qh_164: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_167 = X60QcanRaise_0.fld_1;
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
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_172 = X60Qx_11.fld_1;
        {
          if  (destX60Qh_172) {
            NB8 X60QxX60Qh_173 = arcDec_0_sysvq0asl((&(*destX60Qh_172).r_00));
            if  (X60QxX60Qh_173) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_172).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_172);}
            ;}
          ;
          returnLabelX60Qh_174: ;}}
      returnLabelX60Qh_171: ;}}
  exc_0_sysvq0asl = X60QexitExc_23;
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm softmax_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, NI64 axis_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_6;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_177 = (&(*(&result_6)).fld_1);
        {
          (*destX60Qh_177) = NIM_NIL;
          returnLabelX60Qh_178: ;}}
      returnLabelX60Qh_176: ;}}
  result_6.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_12 = largest_0_spe7ko8lg(x_5, axis_2);
  if  (X60Qx_12.fld_0) {
    result_6.fld_0 = X60Qx_12.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_181 = X60Qx_12.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_24;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qx_12.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_184 = (&X60Qx_12.fld_1);
    {
      (*destX60Qh_184) = NIM_NIL;
      returnLabelX60Qh_185: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2;
  {
    {
      if  (x_5) {
        arcInc_0_sysvq0asl((&(*x_5).r_00));}
      ;
      X60Qxc_2 = x_5;
      returnLabelX60Qh_188: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_13 = minusQ_0_opeox9hqg(X60Qxc_2, X60Qtmp_10);
  if  (X60Qx_13.fld_0) {
    result_6.fld_0 = X60Qx_13.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_191 = X60Qx_13.fld_1;
          {
            if  (destX60Qh_191) {
              NB8 X60QxX60Qh_192 = arcDec_0_sysvq0asl((&(*destX60Qh_191).r_00));
              if  (X60QxX60Qh_192) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_191).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_191);}
              ;}
            ;
            returnLabelX60Qh_193: ;}}
        returnLabelX60Qh_190: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_196 = X60Qx_12.fld_1;
          {
            if  (destX60Qh_196) {
              NB8 X60QxX60Qh_197 = arcDec_0_sysvq0asl((&(*destX60Qh_196).r_00));
              if  (X60QxX60Qh_197) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_196).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_196);}
              ;}
            ;
            returnLabelX60Qh_198: ;}}
        returnLabelX60Qh_195: ;}}
    exc_0_sysvq0asl = X60QexitExc_25;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm e_0 = exp_0_funtz6gny(X60Qx_13.fld_1);
  if  (e_0.fld_0) {
    result_6.fld_0 = e_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_201 = e_0.fld_1;
          {
            if  (destX60Qh_201) {
              NB8 X60QxX60Qh_202 = arcDec_0_sysvq0asl((&(*destX60Qh_201).r_00));
              if  (X60QxX60Qh_202) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_201).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_201);}
              ;}
            ;
            returnLabelX60Qh_203: ;}}
        returnLabelX60Qh_200: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_206 = X60Qx_13.fld_1;
          {
            if  (destX60Qh_206) {
              NB8 X60QxX60Qh_207 = arcDec_0_sysvq0asl((&(*destX60Qh_206).r_00));
              if  (X60QxX60Qh_207) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_206).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_206);}
              ;}
            ;
            returnLabelX60Qh_208: ;}}
        returnLabelX60Qh_205: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_211 = X60Qx_12.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_26;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_14 = sum_1_funtz6gny(e_0.fld_1, axis_2, NIM_TRUE);
  if  (X60Qx_14.fld_0) {
    result_6.fld_0 = X60Qx_14.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_216 = X60Qx_14.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_221 = e_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_226 = X60Qx_13.fld_1;
          {
            if  (destX60Qh_226) {
              NB8 X60QxX60Qh_227 = arcDec_0_sysvq0asl((&(*destX60Qh_226).r_00));
              if  (X60QxX60Qh_227) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_226).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_226);}
              ;}
            ;
            returnLabelX60Qh_228: ;}}
        returnLabelX60Qh_225: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_231 = X60Qx_12.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_27;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_11 = e_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_234 = (&e_0.fld_1);
    {
      (*destX60Qh_234) = NIM_NIL;
      returnLabelX60Qh_235: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_12 = X60Qx_14.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_236 = (&X60Qx_14.fld_1);
    {
      (*destX60Qh_236) = NIM_NIL;
      returnLabelX60Qh_237: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qtmp_11, X60Qtmp_12);
  if  (X60QcanRaise_0.fld_0) {
    result_6.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_240 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_240) {
              NB8 X60QxX60Qh_241 = arcDec_0_sysvq0asl((&(*destX60Qh_240).r_00));
              if  (X60QxX60Qh_241) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_240).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_240);}
              ;}
            ;
            returnLabelX60Qh_242: ;}}
        returnLabelX60Qh_239: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_245 = X60Qx_14.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_250 = e_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_255 = X60Qx_13.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_260 = X60Qx_12.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_13 = (&result_6.fld_1);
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
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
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
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_275 = X60Qx_14.fld_1;
        {
          if  (destX60Qh_275) {
            NB8 X60QxX60Qh_276 = arcDec_0_sysvq0asl((&(*destX60Qh_275).r_00));
            if  (X60QxX60Qh_276) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_275).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_275);}
            ;}
          ;
          returnLabelX60Qh_277: ;}}
      returnLabelX60Qh_274: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_280 = e_0.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_285 = X60Qx_13.fld_1;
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
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_290 = X60Qx_12.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_29;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm logsumexpAndSoftmax_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NI64 axis_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm result_7;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_295 = (&(*(&result_7)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_297 = (&(*destX60Qh_295).fld_0);
            {
              (*destX60Qh_297) = NIM_NIL;
              returnLabelX60Qh_298: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_299 = (&(*destX60Qh_295).fld_1);
            {
              (*destX60Qh_299) = NIM_NIL;
              returnLabelX60Qh_300: ;}}
          returnLabelX60Qh_296: ;}}
      returnLabelX60Qh_294: ;}}
  result_7.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm top_2 = largest_0_spe7ko8lg(x_6, axis_3);
  if  (top_2.fld_0) {
    result_7.fld_0 = top_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_303 = top_2.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3;
  {
    {
      if  (x_6) {
        arcInc_0_sysvq0asl((&(*x_6).r_00));}
      ;
      X60Qxc_3 = x_6;
      returnLabelX60Qh_308: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_309 = top_2.fld_1;
    {
      if  (srcX60Qh_309) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_309).r_00));}
      ;
      X60Qxc_4 = srcX60Qh_309;
      returnLabelX60Qh_311: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_15 = minusQ_0_opeox9hqg(X60Qxc_3, X60Qxc_4);
  if  (X60Qx_15.fld_0) {
    result_7.fld_0 = X60Qx_15.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_314 = X60Qx_15.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_319 = top_2.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_31;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm e_1 = exp_0_funtz6gny(X60Qx_15.fld_1);
  if  (e_1.fld_0) {
    result_7.fld_0 = e_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_324 = e_1.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_329 = X60Qx_15.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_334 = top_2.fld_1;
          {
            if  (destX60Qh_334) {
              NB8 X60QxX60Qh_335 = arcDec_0_sysvq0asl((&(*destX60Qh_334).r_00));
              if  (X60QxX60Qh_335) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_334).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_334);}
              ;}
            ;
            returnLabelX60Qh_336: ;}}
        returnLabelX60Qh_333: ;}}
    exc_0_sysvq0asl = X60QexitExc_32;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_0 = sum_1_funtz6gny(e_1.fld_1, axis_3, NIM_TRUE);
  if  (all_0.fld_0) {
    result_7.fld_0 = all_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_339 = all_0.fld_1;
          {
            if  (destX60Qh_339) {
              NB8 X60QxX60Qh_340 = arcDec_0_sysvq0asl((&(*destX60Qh_339).r_00));
              if  (X60QxX60Qh_340) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_339).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_339);}
              ;}
            ;
            returnLabelX60Qh_341: ;}}
        returnLabelX60Qh_338: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_344 = e_1.fld_1;
          {
            if  (destX60Qh_344) {
              NB8 X60QxX60Qh_345 = arcDec_0_sysvq0asl((&(*destX60Qh_344).r_00));
              if  (X60QxX60Qh_345) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_344).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_344);}
              ;}
            ;
            returnLabelX60Qh_346: ;}}
        returnLabelX60Qh_343: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_349 = X60Qx_15.fld_1;
          {
            if  (destX60Qh_349) {
              NB8 X60QxX60Qh_350 = arcDec_0_sysvq0asl((&(*destX60Qh_349).r_00));
              if  (X60QxX60Qh_350) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_349).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_349);}
              ;}
            ;
            returnLabelX60Qh_351: ;}}
        returnLabelX60Qh_348: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_354 = top_2.fld_1;
          {
            if  (destX60Qh_354) {
              NB8 X60QxX60Qh_355 = arcDec_0_sysvq0asl((&(*destX60Qh_354).r_00));
              if  (X60QxX60Qh_355) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_354).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_354);}
              ;}
            ;
            returnLabelX60Qh_356: ;}}
        returnLabelX60Qh_353: ;}}
    exc_0_sysvq0asl = X60QexitExc_33;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_16 = log_0_funtz6gny(all_0.fld_1);
  if  (X60Qx_16.fld_0) {
    result_7.fld_0 = X60Qx_16.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_359 = X60Qx_16.fld_1;
          {
            if  (destX60Qh_359) {
              NB8 X60QxX60Qh_360 = arcDec_0_sysvq0asl((&(*destX60Qh_359).r_00));
              if  (X60QxX60Qh_360) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_359).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_359);}
              ;}
            ;
            returnLabelX60Qh_361: ;}}
        returnLabelX60Qh_358: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_364 = all_0.fld_1;
          {
            if  (destX60Qh_364) {
              NB8 X60QxX60Qh_365 = arcDec_0_sysvq0asl((&(*destX60Qh_364).r_00));
              if  (X60QxX60Qh_365) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_364).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_364);}
              ;}
            ;
            returnLabelX60Qh_366: ;}}
        returnLabelX60Qh_363: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_369 = e_1.fld_1;
          {
            if  (destX60Qh_369) {
              NB8 X60QxX60Qh_370 = arcDec_0_sysvq0asl((&(*destX60Qh_369).r_00));
              if  (X60QxX60Qh_370) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_369).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_369);}
              ;}
            ;
            returnLabelX60Qh_371: ;}}
        returnLabelX60Qh_368: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_374 = X60Qx_15.fld_1;
          {
            if  (destX60Qh_374) {
              NB8 X60QxX60Qh_375 = arcDec_0_sysvq0asl((&(*destX60Qh_374).r_00));
              if  (X60QxX60Qh_375) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_374).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_374);}
              ;}
            ;
            returnLabelX60Qh_376: ;}}
        returnLabelX60Qh_373: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_379 = top_2.fld_1;
          {
            if  (destX60Qh_379) {
              NB8 X60QxX60Qh_380 = arcDec_0_sysvq0asl((&(*destX60Qh_379).r_00));
              if  (X60QxX60Qh_380) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_379).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_379);}
              ;}
            ;
            returnLabelX60Qh_381: ;}}
        returnLabelX60Qh_378: ;}}
    exc_0_sysvq0asl = X60QexitExc_34;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_14 = X60Qx_16.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_382 = (&X60Qx_16.fld_1);
    {
      (*destX60Qh_382) = NIM_NIL;
      returnLabelX60Qh_383: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_15 = top_2.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_384 = (&top_2.fld_1);
    {
      (*destX60Qh_384) = NIM_NIL;
      returnLabelX60Qh_385: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_17 = plusQ_0_opeox9hqg(X60Qtmp_14, X60Qtmp_15);
  if  (X60Qx_17.fld_0) {
    result_7.fld_0 = X60Qx_17.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_388 = X60Qx_17.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_393 = X60Qx_16.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_398 = all_0.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_403 = e_1.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_408 = X60Qx_15.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_413 = top_2.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_35;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_16 = e_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_416 = (&e_1.fld_1);
    {
      (*destX60Qh_416) = NIM_NIL;
      returnLabelX60Qh_417: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_17 = all_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_418 = (&all_0.fld_1);
    {
      (*destX60Qh_418) = NIM_NIL;
      returnLabelX60Qh_419: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_18 = slashQ_0_opeox9hqg(X60Qtmp_16, X60Qtmp_17);
  if  (X60Qx_18.fld_0) {
    result_7.fld_0 = X60Qx_18.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_422 = X60Qx_18.fld_1;
          {
            if  (destX60Qh_422) {
              NB8 X60QxX60Qh_423 = arcDec_0_sysvq0asl((&(*destX60Qh_422).r_00));
              if  (X60QxX60Qh_423) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_422).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_422);}
              ;}
            ;
            returnLabelX60Qh_424: ;}}
        returnLabelX60Qh_421: ;}}
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_17.fld_1);
        returnLabelX60Qh_426: ;}}
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_16.fld_1);
        returnLabelX60Qh_428: ;}}
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(all_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(e_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_2);
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_7;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* X60Qlhs_18 = (&result_7.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_19 = X60Qx_17.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&X60Qx_17.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_20 = X60Qx_18.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&X60Qx_18.fld_1));
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_spe7ko8lg((*X60Qlhs_18));
  (*X60Qlhs_18) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
    .fld_0 = X60Qtmp_19, .fld_1 = X60Qtmp_20}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_18);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_17);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_16);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(all_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(e_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_15);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(top_2);
  exc_0_sysvq0asl = X60QexitExc_37;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm logaddexpAndExpit_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm result_8;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_431 = (&(*(&result_8)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_433 = (&(*destX60Qh_431).fld_0);
            {
              (*destX60Qh_433) = NIM_NIL;
              returnLabelX60Qh_434: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_435 = (&(*destX60Qh_431).fld_1);
            {
              (*destX60Qh_435) = NIM_NIL;
              returnLabelX60Qh_436: ;}}
          returnLabelX60Qh_432: ;}}
      returnLabelX60Qh_430: ;}}
  result_8.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_19 = abs_0_funtz6gny(x_7);
  if  (X60Qx_19.fld_0) {
    result_8.fld_0 = X60Qx_19.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_439 = X60Qx_19.fld_1;
          {
            if  (destX60Qh_439) {
              NB8 X60QxX60Qh_440 = arcDec_0_sysvq0asl((&(*destX60Qh_439).r_00));
              if  (X60QxX60Qh_440) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_439).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_439);}
              ;}
            ;
            returnLabelX60Qh_441: ;}}
        returnLabelX60Qh_438: ;}}
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20 = minusQ_7_opeox9hqg(X60Qx_19.fld_1);
  if  (X60Qx_20.fld_0) {
    result_8.fld_0 = X60Qx_20.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_444 = X60Qx_20.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_449 = X60Qx_19.fld_1;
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
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm e_2 = exp_0_funtz6gny(X60Qx_20.fld_1);
  if  (e_2.fld_0) {
    result_8.fld_0 = e_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_454 = e_2.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_459 = X60Qx_20.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_464 = X60Qx_19.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_40;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_467 = e_2.fld_1;
    {
      if  (srcX60Qh_467) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_467).r_00));}
      ;
      X60Qxc_5 = srcX60Qh_467;
      returnLabelX60Qh_469: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm whole_0 = plusQ_3_opeox9hqg(1.0, X60Qxc_5);
  if  (whole_0.fld_0) {
    result_8.fld_0 = whole_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_472 = whole_0.fld_1;
          {
            if  (destX60Qh_472) {
              NB8 X60QxX60Qh_473 = arcDec_0_sysvq0asl((&(*destX60Qh_472).r_00));
              if  (X60QxX60Qh_473) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_472).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_472);}
              ;}
            ;
            returnLabelX60Qh_474: ;}}
        returnLabelX60Qh_471: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_477 = e_2.fld_1;
          {
            if  (destX60Qh_477) {
              NB8 X60QxX60Qh_478 = arcDec_0_sysvq0asl((&(*destX60Qh_477).r_00));
              if  (X60QxX60Qh_478) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_477).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_477);}
              ;}
            ;
            returnLabelX60Qh_479: ;}}
        returnLabelX60Qh_476: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_482 = X60Qx_20.fld_1;
          {
            if  (destX60Qh_482) {
              NB8 X60QxX60Qh_483 = arcDec_0_sysvq0asl((&(*destX60Qh_482).r_00));
              if  (X60QxX60Qh_483) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_482).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_482);}
              ;}
            ;
            returnLabelX60Qh_484: ;}}
        returnLabelX60Qh_481: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_487 = X60Qx_19.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_41;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = maximum_0_witlvx8bf(x_7, 0.0);
  if  (X60Qx_21.fld_0) {
    result_8.fld_0 = X60Qx_21.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_492 = X60Qx_21.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_497 = whole_0.fld_1;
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
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_502 = e_2.fld_1;
          {
            if  (destX60Qh_502) {
              NB8 X60QxX60Qh_503 = arcDec_0_sysvq0asl((&(*destX60Qh_502).r_00));
              if  (X60QxX60Qh_503) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_502).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_502);}
              ;}
            ;
            returnLabelX60Qh_504: ;}}
        returnLabelX60Qh_501: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_507 = X60Qx_20.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_512 = X60Qx_19.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_42;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = log1p_0_funtz6gny(e_2.fld_1);
  if  (X60Qx_22.fld_0) {
    result_8.fld_0 = X60Qx_22.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_517 = X60Qx_22.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_522 = X60Qx_21.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_527 = whole_0.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_532 = e_2.fld_1;
          {
            if  (destX60Qh_532) {
              NB8 X60QxX60Qh_533 = arcDec_0_sysvq0asl((&(*destX60Qh_532).r_00));
              if  (X60QxX60Qh_533) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_532).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_532);}
              ;}
            ;
            returnLabelX60Qh_534: ;}}
        returnLabelX60Qh_531: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_537 = X60Qx_20.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_542 = X60Qx_19.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_43;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_21 = X60Qx_21.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_545 = (&X60Qx_21.fld_1);
    {
      (*destX60Qh_545) = NIM_NIL;
      returnLabelX60Qh_546: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_22 = X60Qx_22.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_547 = (&X60Qx_22.fld_1);
    {
      (*destX60Qh_547) = NIM_NIL;
      returnLabelX60Qh_548: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_23 = plusQ_0_opeox9hqg(X60Qtmp_21, X60Qtmp_22);
  if  (X60Qx_23.fld_0) {
    result_8.fld_0 = X60Qx_23.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_551 = X60Qx_23.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_556 = X60Qx_22.fld_1;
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
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_21.fld_1);
        returnLabelX60Qh_560: ;}}
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(e_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_19);
    exc_0_sysvq0asl = X60QexitExc_44;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = ltQ_3_opeox9hqg(0.0, x_7);
  if  (X60Qx_24.fld_0) {
    result_8.fld_0 = X60Qx_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_22);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(e_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_19);
    exc_0_sysvq0asl = X60QexitExc_45;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = where_5_witlvx8bf(X60Qx_24.fld_1, 1.0, e_2.fld_1);
  if  (X60Qx_25.fld_0) {
    result_8.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_22);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(e_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_19);
    exc_0_sysvq0asl = X60QexitExc_46;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_23 = X60Qx_25.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&X60Qx_25.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_24 = whole_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&whole_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_26 = slashQ_0_opeox9hqg(X60Qtmp_23, X60Qtmp_24);
  if  (X60Qx_26.fld_0) {
    result_8.fld_0 = X60Qx_26.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_24);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_22);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(whole_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(e_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_19);
    exc_0_sysvq0asl = X60QexitExc_47;
    return result_8;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* X60Qlhs_25 = (&result_8.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_26 = X60Qx_23.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&X60Qx_23.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_27 = X60Qx_26.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg((&X60Qx_26.fld_1));
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_spe7ko8lg((*X60Qlhs_25));
  (*X60Qlhs_25) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
    .fld_0 = X60Qtmp_26, .fld_1 = X60Qtmp_27}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_26);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_25);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_24);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_23);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_22);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_21);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(whole_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(e_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_20);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qx_19);
  exc_0_sysvq0asl = X60QexitExc_48;
  return result_8;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_561 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_561) = NIM_NIL;
      returnLabelX60Qh_562: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_563 = dest_0.fld_1;
    {
      if  (destX60Qh_563) {
        NB8 X60QxX60Qh_564 = arcDec_0_sysvq0asl((&(*destX60Qh_563).r_00));
        if  (X60QxX60Qh_564) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_563).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_563);}
        ;}
      ;
      returnLabelX60Qh_565: ;}}}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_spe7ko8lg(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_572 = dest_0.fld_0;
    {
      if  (destX60Qh_572) {
        NB8 X60QxX60Qh_573 = arcDec_0_sysvq0asl((&(*destX60Qh_572).r_00));
        if  (X60QxX60Qh_573) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_572).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_572);}
        ;}
      ;
      returnLabelX60Qh_574: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_575 = dest_0.fld_1;
    {
      if  (destX60Qh_575) {
        NB8 X60QxX60Qh_576 = arcDec_0_sysvq0asl((&(*destX60Qh_575).r_00));
        if  (X60QxX60Qh_576) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_575).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_575);}
        ;}
      ;
      returnLabelX60Qh_577: ;}}}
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
