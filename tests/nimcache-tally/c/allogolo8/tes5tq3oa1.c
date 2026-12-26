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
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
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
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Izimvvd1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq;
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
typedef struct Judgement_0_jud0a8e9p1{
  NF64 worst_0;
  NF64 at_0;
  NF64 atToo_0;
  NF64 everyday_0;
  NF64 total_0;
  NI64 judged_0;
  NI64 odd_0;
  NI64 oddWrong_0;
  NF64 oddAt_0;
  NF64 oddAtToo_0;
  NF64 oddGot_0;
  NI64 tiny_0;
  NI64 tinyLost_0;
  NI64 zeros_0;
  NI64 zerosWrong_0;}
Judgement_0_jud0a8e9p1;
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
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_tes5tq3oa1(NI64 sizeX60Qb_1);
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_tes5tq3oa1(seq_0_Izimvvd1_ans73xenm* sX60Qb_3, NI64 iX60Qb_4);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes5tq3oa1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_tes5tq3oa1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq dest_0);
extern string_0_sysvq0asl name_0_bachjlq201(Backend_0_dis5o5k5u1 b_0);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern NB8 computesIn32Bits_0_jud0a8e9p1(Backend_0_dis5o5k5u1 backend_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_8_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_14, NF64 x_5);
extern void write_2_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_8, NI64 x_0);
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern Judgement_0_jud0a8e9p1 newJudgement_0_jud0a8e9p1(void);
extern void judge_0_jud0a8e9p1(Judgement_0_jud0a8e9p1* j_0, NF64 got_0, NF64 want_0, NF64 x_7, NF64 y_2, NB8 loose_0);
extern NF64 unit_0_jud0a8e9p1(NF64 y_0);
extern NF64 single_1_jud0a8e9p1(NU32 bits_0);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern seq_0_Izimvvd1_ans73xenm numbers_0_jud0a8e9p1(NU32 every_0, NI64 around_0);
extern void couples_0_jud0a8e9p1(NI64 n_0, seq_0_Izimvvd1_ans73xenm* a_0, seq_0_Izimvvd1_ans73xenm* b_0);
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
extern NB8 supports_0_opsouyxpu(UnaryOp_0_opsouyxpu op_9, DType_0_dtyez3dct1 d_2);
extern Values_0_val65rcmq1 valuesOf_0_val65rcmq1(seq_0_Izimvvd1_ans73xenm x_0, DType_0_dtyez3dct1 dtype_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern DType_0_dtyez3dct1 resultDType_1_opsouyxpu(UnaryOp_0_opsouyxpu op_13, DType_0_dtyez3dct1 d_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm unary_0_bachjlq201(UnaryOp_0_opsouyxpu op_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq right_0_jud0a8e9p1(UnaryOp_0_opsouyxpu op_0, seq_0_Izimvvd1_ans73xenm x_1);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern NF64 limit_0_jud0a8e9p1(UnaryOp_0_opsouyxpu op_2);
extern string_0_sysvq0asl name_0_opsouyxpu(UnaryOp_0_opsouyxpu op_0);
extern NB8 supports_1_opsouyxpu(BinaryOp_0_opsouyxpu op_10, DType_0_dtyez3dct1 d_3);
extern DType_0_dtyez3dct1 resultDType_0_opsouyxpu(BinaryOp_0_opsouyxpu op_12, DType_0_dtyez3dct1 d_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binary_0_bachjlq201(BinaryOp_0_opsouyxpu op_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq right_1_jud0a8e9p1(BinaryOp_0_opsouyxpu op_1, seq_0_Izimvvd1_ans73xenm x_2, seq_0_Izimvvd1_ans73xenm y_1);
extern NB8 isLoose_0_jud0a8e9p1(BinaryOp_0_opsouyxpu op_4);
extern NF64 limit_1_jud0a8e9p1(BinaryOp_0_opsouyxpu op_3);
extern string_0_sysvq0asl name_1_opsouyxpu(BinaryOp_0_opsouyxpu op_1);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern N_NOINLINE void X60Qini_0_jud0a8e9p1(void);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I1790035521214406883_tes5tq3oa1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " units away at "}
;
LongString_0_sysvq0asl const strlit_0_I16924316327795874956_tes5tq3oa1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", zeros "}
;
NB8 X60QiniGuard_0_tes5tq3oa1;
NB8 passes_0_tes5tq3oa1(Judgement_0_jud0a8e9p1* j_0, NF64 limit_0, Backend_0_dis5o5k5u1 backend_0, string_0_sysvq0asl op_0){
  NB8 result_0;
  string_0_sysvq0asl X60Qx_0 = name_0_bachjlq201(backend_0);
  string_0_sysvq0asl X60Qx_1 = ampQ_3_sysvq0asl(X60Qx_0, (string_0_sysvq0asl){
    .bytes_0 = 8193ull, .more_0 = NIM_NIL}
  );
  string_0_sysvq0asl what_0 = ampQ_3_sysvq0asl(X60Qx_1, op_0);
  NB8 X60Qx_2;
  {
    if  ((!((*j_0).worst_0 <= limit_0))) {
      {
        goto X60QL_3;}}
    ;
    if  ((!((*j_0).oddWrong_0 == IL64(0)))) {
      {
        goto X60QL_3;}}
    ;
    if  ((*j_0).tinyLost_0 == IL64(0)) {
      {
        goto X60QL_5;}}
    ;
    {
      NB8 X60Qx_6 = computesIn32Bits_0_jud0a8e9p1(backend_0);
      if  ((!X60Qx_6)) {
        {
          goto X60QL_3;}}
      ;}
    X60QL_5: ;
    X60Qx_2 = ((*j_0).zerosWrong_0 == IL64(0));}
  goto X60QL_4;
  X60QL_3: ;
  X60Qx_2 = NIM_FALSE;
  X60QL_4: ;
  result_0 = X60Qx_2;
  if  ((!result_0)) {
    {
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, what_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      write_8_syn1lfpjv(stdout_0_syn1lfpjv, (*j_0).worst_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, (string_0_sysvq0asl){
        .bytes_0 = 2338340627708977406ull, .more_0 = (&strlit_0_I1790035521214406883_tes5tq3oa1)}
      );
      write_8_syn1lfpjv(stdout_0_syn1lfpjv, (*j_0).at_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      write_8_syn1lfpjv(stdout_0_syn1lfpjv, (*j_0).atToo_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, (string_0_sysvq0asl){
        .bytes_0 = 9117581778631430ull, .more_0 = NIM_NIL}
      );
      write_2_syn1lfpjv(stdout_0_syn1lfpjv, (*j_0).oddWrong_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, (string_0_sysvq0asl){
        .bytes_0 = 2340022880594570247ull, .more_0 = NIM_NIL}
      );
      write_2_syn1lfpjv(stdout_0_syn1lfpjv, (*j_0).tinyLost_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, (string_0_sysvq0asl){
        .bytes_0 = 8317992816942787838ull, .more_0 = (&strlit_0_I16924316327795874956_tes5tq3oa1)}
      );
      write_2_syn1lfpjv(stdout_0_syn1lfpjv, (*j_0).zerosWrong_0);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');}}
  ;
  nimStrDestroy(what_0);
  nimStrDestroy(X60Qx_1);
  nimStrDestroy(X60Qx_0);
  return result_0;}
Judgement_0_jud0a8e9p1 asked_0_tes5tq3oa1(NF64 got_0, NF64 want_0){
  Judgement_0_jud0a8e9p1 result_1;
  result_1 = newJudgement_0_jud0a8e9p1();
  judge_0_jud0a8e9p1((&result_1), got_0, want_0, 1.0, 1.0, NIM_FALSE);
  return result_1;}
void theJudge_0_tes5tq3oa1(void){
  NF64 one_0 = unit_0_jud0a8e9p1(1.0);
  NF64 nan_0 = single_1_jud0a8e9p1(((NU32)2143289344ull));
  NF64 inf_0 = single_1_jud0a8e9p1(((NU32)2139095040ull));
  if  ((!(one_0 == 0.00000011920928955078125))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NF64 X60Qx_7 = single_1_jud0a8e9p1(((NU32)1065353217ull));
  if  ((!(X60Qx_7 == ((NF64)(1.0 + one_0))))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  Judgement_0_jud0a8e9p1 X60Qx_8 = asked_0_tes5tq3oa1(((NF64)(1.0 + ((NF64)(3.0 * one_0)))), 1.0);
  if  ((!(X60Qx_8.worst_0 == 3.0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  Judgement_0_jud0a8e9p1 X60Qx_9 = asked_0_tes5tq3oa1(1.0, ((NF64)(1.0 + ((NF64)(one_0 / 2.0)))));
  if  ((!(X60Qx_9.worst_0 == 0.5))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  Judgement_0_jud0a8e9p1 X60Qx_10 = asked_0_tes5tq3oa1(-0.0, 0.0);
  if  ((!(X60Qx_10.zerosWrong_0 == IL64(1)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    Judgement_0_jud0a8e9p1 X60Qx_13 = asked_0_tes5tq3oa1(1.0, nan_0);
    if  ((!(X60Qx_13.oddWrong_0 == IL64(1)))) {
      {
        goto X60QL_12;}}
    ;
    {
      Judgement_0_jud0a8e9p1 X60Qx_14 = asked_0_tes5tq3oa1(nan_0, 1.0);
      if  ((!(X60Qx_14.oddWrong_0 == IL64(1)))) {
        {
          goto X60QL_12;}}
      ;}
    {
      Judgement_0_jud0a8e9p1 X60Qx_15 = asked_0_tes5tq3oa1(nan_0, nan_0);
      if  (X60Qx_15.oddWrong_0 == IL64(0)) {
        {
          goto X60QL_11;}}
      ;}
    X60QL_12: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_11: ;
  {
    Judgement_0_jud0a8e9p1 X60Qx_18 = asked_0_tes5tq3oa1(inf_0, 1e+39);
    if  ((!(X60Qx_18.oddWrong_0 == IL64(0)))) {
      {
        goto X60QL_17;}}
    ;
    {
      Judgement_0_jud0a8e9p1 X60Qx_19 = asked_0_tes5tq3oa1(inf_0, 3e+38);
      if  (X60Qx_19.oddWrong_0 == IL64(1)) {
        {
          goto X60QL_16;}}
      ;}
    X60QL_17: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_16: ;
  {
    Judgement_0_jud0a8e9p1 X60Qx_22 = asked_0_tes5tq3oa1(0.0, 1e-40);
    if  ((!(X60Qx_22.tinyLost_0 == IL64(1)))) {
      {
        goto X60QL_21;}}
    ;
    {
      Judgement_0_jud0a8e9p1 X60Qx_23 = asked_0_tes5tq3oa1(1e-40, 1e-40);
      if  (X60Qx_23.tinyLost_0 == IL64(0)) {
        {
          goto X60QL_20;}}
      ;}
    X60QL_21: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_20: ;}
ErrorCode_0_sysvq0asl main_0_tes5tq3oa1(void){
  seq_0_Izimvvd1_ans73xenm x_0 = numbers_0_jud0a8e9p1(((NU32)131101ull), IL64(60));
  seq_0_Izimvvd1_ans73xenm a_0 = newSeqUninit_0_I02czk9X60Qbody_0_tes5tq3oa1(IL64(0));
  seq_0_Izimvvd1_ans73xenm b_0 = newSeqUninit_0_I02czk9X60Qbody_0_tes5tq3oa1(IL64(0));
  couples_0_jud0a8e9p1(IL64(20000), (&a_0), (&b_0));
  NI64 X60Qx_24 = len_3_I9o6asf_ans73xenm(x_0);
  if  ((!(IL64(30000) < X60Qx_24))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NI64 failed_0 = IL64(0);
  {
    Backend_0_dis5o5k5u1 X60Qii_0 = IL64(0);
    while  (NIM_TRUE) {
      {
        {
          NB8 X60Qii_2 = supports_0_opsouyxpu(IL64(6), IL64(9));
          if  ((!X60Qii_2)) {
            {
              goto X60Qii_53;}}
          ;
          Values_0_val65rcmq1 X60Qii_3 = valuesOf_0_val65rcmq1(x_0, IL64(9));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_4 = asarray_0_bachjlq201((&X60Qii_3), X60Qii_0);
          if  (X60Qii_4.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));
            eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
            exc_0_sysvq0asl = X60QexitExc_0;
            return X60Qii_4.fld_0;}
          ;
          {
            UnaryOp_0_opsouyxpu X60Qii_54 = IL64(0);
            while  (NIM_TRUE) {
              {
                {
                  {
                    NB8 X60Qii_56 = supports_0_opsouyxpu(X60Qii_54, IL64(9));
                    if  ((!X60Qii_56)) {
                      {
                        goto X60Qii_58;}}
                    ;
                    {
                      DType_0_dtyez3dct1 X60Qii_57 = resultDType_1_opsouyxpu(X60Qii_54, IL64(9));
                      if  (X60Qii_57 == IL64(9)) {
                        {
                          goto X60Qii_59;}}
                      ;}
                    X60Qii_58: ;
                    goto X60Qii_74;}
                  X60Qii_59: ;
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_60 = unary_0_bachjlq201(X60Qii_54, X60Qii_4.fld_1);
                  if  (X60Qii_60.fld_0) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_60);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));
                    eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
                    exc_0_sysvq0asl = X60QexitExc_1;
                    return X60Qii_60.fld_0;}
                  ;
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_61 = values_1_bachjlq201(X60Qii_60.fld_1);
                  if  (X60Qii_61.fld_0) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes5tq3oa1((&X60Qii_61));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_60);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));
                    eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
                    exc_0_sysvq0asl = X60QexitExc_2;
                    return X60Qii_61.fld_0;}
                  ;
                  seq_0_Izimvvd1_ans73xenm X60Qii_62 = X60Qii_61.fld_1.f_0;
                  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qii_61.fld_1.f_0));
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq X60Qii_63 = right_0_jud0a8e9p1(X60Qii_54, x_0);
                  if  (X60Qii_63.fld_0) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_tes5tq3oa1(X60Qii_63);
                    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_62);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes5tq3oa1((&X60Qii_61));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_60);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));
                    eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
                    exc_0_sysvq0asl = X60QexitExc_3;
                    return X60Qii_63.fld_0;}
                  ;
                  Judgement_0_jud0a8e9p1 X60Qii_64 = newJudgement_0_jud0a8e9p1();
                  NI64 X60Qii_65 = len_3_I9o6asf_ans73xenm(x_0);
                  {
                    NI64 X60Qlf_2 = IL64(0);
                    NI64 X60Qii_75 = X60Qlf_2;
                    if  (X60Qii_75 < X60Qii_65) {
                      while  (NIM_TRUE) {
                        {
                          {
                            NF64* X60Qii_77 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_62), X60Qii_75);
                            NF64* X60Qii_78 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_63.fld_1), X60Qii_75);
                            NF64* X60Qii_79 = getQ_8_IcpmxdmX60Qbody_0_tes5tq3oa1((&x_0), X60Qii_75);
                            judge_0_jud0a8e9p1((&X60Qii_64), (*X60Qii_77), (*X60Qii_78), (*X60Qii_79), 1.0, NIM_FALSE);}
                          X60Qii_75 = ((NI64)(X60Qii_75 + IL64(1)));}
                        if (!(X60Qii_75 < X60Qii_65)) break;}}
                    ;
                    X60Qii_76: ;}
                  X60Qii_70: ;
                  NF64 X60Qii_71 = limit_0_jud0a8e9p1(X60Qii_54);
                  string_0_sysvq0asl X60Qii_72 = name_0_opsouyxpu(X60Qii_54);
                  NB8 X60Qii_73 = passes_0_tes5tq3oa1((&X60Qii_64), X60Qii_71, X60Qii_0, X60Qii_72);
                  if  ((!X60Qii_73)) {
                    {
                      failed_0 = ((NI64)(failed_0 + IL64(1)));}}
                  ;
                  nimStrDestroy(X60Qii_72);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_tes5tq3oa1(X60Qii_63);
                  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_62);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes5tq3oa1((&X60Qii_61));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_60);}
                X60Qii_74: ;}
              if  (X60Qii_54 == IL64(36)) {
                {
                  goto X60Qii_55;}}
              ;
              X60Qii_54 = ((UnaryOp_0_opsouyxpu)(X60Qii_54 + ((UnaryOp_0_opsouyxpu)IL64(1))));}
            X60Qii_55: ;}
          X60Qii_25: ;
          Values_0_val65rcmq1 X60Qii_26 = valuesOf_0_val65rcmq1(a_0, IL64(9));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_27 = asarray_0_bachjlq201((&X60Qii_26), X60Qii_0);
          if  (X60Qii_27.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_27);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_26));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));
            eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
            exc_0_sysvq0asl = X60QexitExc_4;
            return X60Qii_27.fld_0;}
          ;
          Values_0_val65rcmq1 X60Qii_28 = valuesOf_0_val65rcmq1(b_0, IL64(9));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_29 = asarray_0_bachjlq201((&X60Qii_28), X60Qii_0);
          if  (X60Qii_29.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_29);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_28));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_27);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_26));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));
            eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
            exc_0_sysvq0asl = X60QexitExc_5;
            return X60Qii_29.fld_0;}
          ;
          {
            BinaryOp_0_opsouyxpu X60Qii_80 = IL64(0);
            while  (NIM_TRUE) {
              {
                {
                  {
                    NB8 X60Qii_82 = supports_1_opsouyxpu(X60Qii_80, IL64(9));
                    if  ((!X60Qii_82)) {
                      {
                        goto X60Qii_84;}}
                    ;
                    {
                      DType_0_dtyez3dct1 X60Qii_83 = resultDType_0_opsouyxpu(X60Qii_80, IL64(9));
                      if  (X60Qii_83 == IL64(9)) {
                        {
                          goto X60Qii_85;}}
                      ;}
                    X60Qii_84: ;
                    goto X60Qii_102;}
                  X60Qii_85: ;
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_86 = binary_0_bachjlq201(X60Qii_80, X60Qii_27.fld_1, X60Qii_29.fld_1);
                  if  (X60Qii_86.fld_0) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_86);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_29);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_28));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_27);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_26));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));
                    eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
                    exc_0_sysvq0asl = X60QexitExc_6;
                    return X60Qii_86.fld_0;}
                  ;
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_87 = values_1_bachjlq201(X60Qii_86.fld_1);
                  if  (X60Qii_87.fld_0) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes5tq3oa1((&X60Qii_87));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_86);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_29);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_28));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_27);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_26));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));
                    eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
                    exc_0_sysvq0asl = X60QexitExc_7;
                    return X60Qii_87.fld_0;}
                  ;
                  seq_0_Izimvvd1_ans73xenm X60Qii_88 = X60Qii_87.fld_1.f_0;
                  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qii_87.fld_1.f_0));
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq X60Qii_89 = right_1_jud0a8e9p1(X60Qii_80, a_0, b_0);
                  if  (X60Qii_89.fld_0) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_tes5tq3oa1(X60Qii_89);
                    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_88);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes5tq3oa1((&X60Qii_87));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_86);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_29);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_28));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_27);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_26));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
                    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));
                    eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
                    eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
                    exc_0_sysvq0asl = X60QexitExc_8;
                    return X60Qii_89.fld_0;}
                  ;
                  Judgement_0_jud0a8e9p1 X60Qii_90 = newJudgement_0_jud0a8e9p1();
                  NI64 X60Qii_91 = len_3_I9o6asf_ans73xenm(a_0);
                  {
                    NI64 X60Qlf_5 = IL64(0);
                    NI64 X60Qii_103 = X60Qlf_5;
                    if  (X60Qii_103 < X60Qii_91) {
                      while  (NIM_TRUE) {
                        {
                          {
                            NF64* X60Qii_105 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_88), X60Qii_103);
                            NF64* X60Qii_106 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_89.fld_1), X60Qii_103);
                            NF64* X60Qii_107 = getQ_8_IcpmxdmX60Qbody_0_tes5tq3oa1((&a_0), X60Qii_103);
                            NF64* X60Qii_108 = getQ_8_Icpmxdm_ans73xenm((&b_0), X60Qii_103);
                            NB8 X60Qii_109 = isLoose_0_jud0a8e9p1(X60Qii_80);
                            judge_0_jud0a8e9p1((&X60Qii_90), (*X60Qii_105), (*X60Qii_106), (*X60Qii_107), (*X60Qii_108), X60Qii_109);}
                          X60Qii_103 = ((NI64)(X60Qii_103 + IL64(1)));}
                        if (!(X60Qii_103 < X60Qii_91)) break;}}
                    ;
                    X60Qii_104: ;}
                  X60Qii_98: ;
                  NF64 X60Qii_99 = limit_1_jud0a8e9p1(X60Qii_80);
                  string_0_sysvq0asl X60Qii_100 = name_1_opsouyxpu(X60Qii_80);
                  NB8 X60Qii_101 = passes_0_tes5tq3oa1((&X60Qii_90), X60Qii_99, X60Qii_0, X60Qii_100);
                  if  ((!X60Qii_101)) {
                    {
                      failed_0 = ((NI64)(failed_0 + IL64(1)));}}
                  ;
                  nimStrDestroy(X60Qii_100);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_tes5tq3oa1(X60Qii_89);
                  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_88);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes5tq3oa1((&X60Qii_87));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_86);}
                X60Qii_102: ;}
              if  (X60Qii_80 == IL64(25)) {
                {
                  goto X60Qii_81;}}
              ;
              X60Qii_80 = ((BinaryOp_0_opsouyxpu)(X60Qii_80 + ((BinaryOp_0_opsouyxpu)IL64(1))));}
            X60Qii_81: ;}
          X60Qii_52: ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_29);
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_28));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_27);
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_26));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qii_4);
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_3));}
        X60Qii_53: ;}
      if  (X60Qii_0 == IL64(2)) {
        {
          goto X60Qii_1;}}
      ;
      X60Qii_0 = ((Backend_0_dis5o5k5u1)(X60Qii_0 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  if  ((!(failed_0 == IL64(0)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Ittbaxj1_ans73xenm(b_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(a_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(x_0);
  exc_0_sysvq0asl = X60QexitExc_9;
  return IL64(0);}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_tes5tq3oa1(NI64 sizeX60Qb_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_4;
  if  (sizeX60Qb_1 == IL64(0)) {
    result_4 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_3;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_1, sizeof(NF64), &X60QconstRefTempX60Qh_3);
        memSize_0 = X60QconstRefTempX60Qh_3;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_5;}
        ;
        XC2QXB4QczX60Qh_4: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_1))) {
          goto XC2QXB4QceX60Qh_6;}
        ;
        XC2QXB4QctX60Qh_5: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_6: ;
        returnLabelX60Qh_7: ;}}
    void* X60Qx_57 = alloc_1_sysvq0asl(memSize_0);
    result_4 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = ((NF64*)X60Qx_57)}
    ;
    if  ((!(result_4.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_58 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_4.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_4;}
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_tes5tq3oa1(seq_0_Izimvvd1_ans73xenm* sX60Qb_3, NI64 iX60Qb_4){
  NF64* result_10;
  result_10 = (&(*sX60Qb_3).data_0[iX60Qb_4]);
  return result_10;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes5tq3oa1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_45 = dest_0.fld_1;
    {
      if  (destX60Qh_45) {
        NB8 X60QxX60Qh_46 = arcDec_0_sysvq0asl((&(*destX60Qh_45).r_00));
        if  (X60QxX60Qh_46) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_45).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_45);}
        ;}
      ;
      returnLabelX60Qh_47: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes5tq3oa1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_tes5tq3oa1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq dest_0){
  eQdestroy_1_Ittbaxj1_ans73xenm(dest_0.fld_1);}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes5tq3oa1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      Exception_0_sysvq0asl* X60QvtableTemp_0 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_0).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_0)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes5tq3oa1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
N_NOINLINE void X60Qini_0_tes5tq3oa1(void){
  if (X60QiniGuard_0_tes5tq3oa1){
    return;}
  X60QiniGuard_0_tes5tq3oa1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  X60Qini_0_jud0a8e9p1();
  theJudge_0_tes5tq3oa1();
  ErrorCode_0_sysvq0asl X60Qcode_1;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tes5tq3oa1();
      if  (X60QcanRaise_2) {
        X60Qcode_1 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_1 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes5tq3oa1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes5tq3oa1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_1);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, (*e_0).d_00.Q.msg_0);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes5tq3oa1(X60Qerr_1);}}
  X60Qexend_1: ;}
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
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
