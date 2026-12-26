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
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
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
typedef struct FloatInfo_0_limlgyv5e1{
  DType_0_dtyez3dct1 dtype_0;
  NI64 bits_0;
  NF64 eps_0;
  NF64 max_0;
  NF64 min_0;
  NF64 smallestNormal_0;}
FloatInfo_0_limlgyv5e1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  FloatInfo_0_limlgyv5e1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;
  NI64 fld_2;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_3;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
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
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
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
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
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
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tes7o1tj31(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_11, NI64 idxX60Qb_1);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot* dest_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm wanted_0_ans73xenm(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_1, Backend_0_dis5o5k5u1 backend_3);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern string_0_sysvq0asl dollarQ_10_Ivupm3n_elef3abwb1(seq_0_Iotb7mc_alg6wab0a x_30);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern NI64 size_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_92);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 finfo_0_limlgyv5e1(DType_0_dtyez3dct1 dtype_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, NF64 x2_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_47, NF64 x2_47);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_5_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_5, NF64 x1_127, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_127);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_121, NB8 keepdims_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern NB8 hasArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_2);
extern RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3);
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern LongString_0_sysvq0asl const strlit_0_I10783852863923544144_tes0qtkz8;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm solveTriangular_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_3, NI64 trans_0, NB8 lower_1, NB8 unitDiagonal_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm given_0_ans73xenm(RefCase_0_ref3e1grm1* c_0, string_0_sysvq0asl name_0, Backend_0_dis5o5k5u1 backend_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot lstsq_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_5, NF64 cond_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot lstsq_1_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_6);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 isdtype_0_funtz6gny(DType_0_dtyez3dct1 dtype_36, string_0_sysvq0asl kind_0);
extern LongString_0_sysvq0asl const strlit_0_I14554550160193792651_con0ljxz8;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm real_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_33);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isnan_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_37);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_130, NB8 keepdims_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 toBool_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_90);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_41, NI64 x2_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
extern string_0_sysvq0asl const linalgCases_0_linsnzni4;
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
static inline NI64 len_3_Iiitoqm1_con0ljxz8(seq_0_Ikibori_con0ljxz8 s_89);
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern LongString_0_sysvq0asl const strlit_0_I13632313499907294373_deceqey121;
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern string_0_sysvq0asl answerText_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_6, string_0_sysvq0asl name_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_46, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_46);
extern LongString_0_sysvq0asl const strlit_0_I14870224253068993086_deceqey121;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choSolve_0_lingkalot(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot factor_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot choFactor_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3, NB8 lower_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ones_3_funtz6gny(NI64 n_3, Backend_0_dis5o5k5u1 backend_20);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iatvttu1_logcha8zn1(X60Qt_0_IAarrayAiS64ZS2_ans73xenm* x_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ones_0_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_3, Backend_0_dis5o5k5u1 backend_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eye_0_funtz6gny(NI64 nRows_1, NI64 nCols_1, NI64 k_1, Backend_0_dis5o5k5u1 backend_48);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_23, NF64 x2_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_7_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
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
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I2730106049139553020_tes7o1tj31 = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " roundings away, SciPy "}
;
LongString_0_sysvq0asl const strlit_0_I4039918591762473734_tes7o1tj31 = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exactResidues"}
;
LongString_0_sysvq0asl const strlit_0_I9732212476110653930_tes7o1tj31 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "ERROR lstsq "}
;
LongString_0_sysvq0asl const strlit_0_I16225518747453503370_tes7o1tj31 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the residues are "}
;
NB8 X60QiniGuard_0_tes7o1tj31;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm apartFrom_0_tes7o1tj31(RefCase_0_ref3e1grm1* c_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* got_0, Backend_0_dis5o5k5u1 backend_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_0;
  result_0.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm exact_0 = wanted_0_ans73xenm((&(*c_0)), (string_0_sysvq0asl){
    .bytes_0 = 127970185864453ull, .more_0 = NIM_NIL}
  , backend_0);
  if  (exact_0.fld_0) {
    result_0.fld_0 = exact_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_0;}
  ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_2 = shape_0_bachjlq201(got_0);
    seq_0_Iotb7mc_alg6wab0a X60Qx_3 = shape_0_bachjlq201(exact_0.fld_1);
    NB8 X60Qx_4 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_2, X60Qx_3);
    if  ((!X60Qx_4)) {
      {
        goto X60QL_1;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_5 = dtype_0_bachjlq201(got_0);
      DType_0_dtyez3dct1 X60Qx_6 = dtype_0_bachjlq201(exact_0.fld_1);
      if  (X60Qx_5 == X60Qx_6) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_2);
          exc_0_sysvq0asl = X60QexitExc_1;
          goto X60QL_0;}}
      ;}
    X60QL_1: ;
    seq_0_Iotb7mc_alg6wab0a X60Qx_7 = shape_0_bachjlq201(got_0);
    string_0_sysvq0asl X60Qdc_1 = dollarQ_10_Ivupm3n_elef3abwb1(X60Qx_7);
    DType_0_dtyez3dct1 X60Qx_8 = dtype_0_bachjlq201(got_0);
    string_0_sysvq0asl X60Qdc_2 = name_0_dtyez3dct1(X60Qx_8);
    NI64 X60Qx_9 = len_4_sysvq0asl((*c_0).function_0);
    NI64 X60Qx_10 = len_4_sysvq0asl((*c_0).label_0);
    NI64 X60Qx_11 = len_4_sysvq0asl(X60Qdc_1);
    NI64 X60Qx_12 = len_4_sysvq0asl(X60Qdc_2);
    string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_9 + X60Qx_10)) + X60Qx_11)) + X60Qx_12)) + IL64(10))));
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), (*c_0).function_0);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), (*c_0).label_0);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
    write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_3);
    write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
    if  ((!NIM_FALSE)) {
      {
        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        );}}
    ;
    nimStrDestroy(X60Qdc_3);
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_2);}
  X60QL_0: ;
  NI64 X60Qx_13 = size_0_funtz6gny(got_0);
  if  (X60Qx_13 == IL64(0)) {
    {
      result_0 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = 0.0}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
      exc_0_sysvq0asl = X60QexitExc_2;
      return result_0;}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_0 = exact_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&exact_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(got_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_14 = minusQ_0_opeox9hqg(X60Qxc_0, X60Qtmp_0);
  if  (X60Qx_14.fld_0) {
    result_0.fld_0 = X60Qx_14.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm off_0 = abs_0_funtz6gny(X60Qx_14.fld_1);
  if  (off_0.fld_0) {
    result_0.fld_0 = off_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_15 = wanted_0_ans73xenm((&(*c_0)), (string_0_sysvq0asl){
    .bytes_0 = 114776045089285ull, .more_0 = NIM_NIL}
  , backend_0);
  if  (X60Qx_15.fld_0) {
    result_0.fld_0 = X60Qx_15.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_16 = dtype_0_bachjlq201(got_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_17 = finfo_0_limlgyv5e1(X60Qx_16);
  if  (X60Qx_17.fld_0) {
    result_0.fld_0 = X60Qx_17.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qx_15.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&X60Qx_15.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reach_0 = starQ_1_opeox9hqg(X60Qtmp_1, X60Qx_17.fld_1.eps_0);
  if  (reach_0.fld_0) {
    result_0.fld_0 = reach_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(reach_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_18 = eqQ_1_opeox9hqg(off_0.fld_1, 0.0);
  if  (X60Qx_18.fld_0) {
    result_0.fld_0 = X60Qx_18.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(reach_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_19 = eqQ_1_opeox9hqg(reach_0.fld_1, 0.0);
  if  (X60Qx_19.fld_0) {
    result_0.fld_0 = X60Qx_19.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(reach_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20 = where_5_witlvx8bf(X60Qx_19.fld_1, 1e-300, reach_0.fld_1);
  if  (X60Qx_20.fld_0) {
    result_0.fld_0 = X60Qx_20.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(reach_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = off_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&off_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_20.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&X60Qx_20.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = slashQ_0_opeox9hqg(X60Qtmp_2, X60Qtmp_3);
  if  (X60Qx_21.fld_0) {
    result_0.fld_0 = X60Qx_21.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(reach_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_11;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = where_5_witlvx8bf(X60Qx_18.fld_1, 0.0, X60Qx_21.fld_1);
  if  (X60Qx_22.fld_0) {
    result_0.fld_0 = X60Qx_22.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_22);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(reach_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_23 = max_0_funtz6gny(X60Qx_22.fld_1, NIM_FALSE);
  if  (X60Qx_23.fld_0) {
    result_0.fld_0 = X60Qx_23.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_22);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(reach_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60QcanRaise_0 = toFloat_0_funtz6gny(X60Qx_23.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_22);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(reach_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_0;}
  ;
  result_0.fld_1 = X60QcanRaise_0.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_23);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_22);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_21);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_20);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_19);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_18);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(reach_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_15);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(off_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_14);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(exact_0);
  exc_0_sysvq0asl = X60QexitExc_15;
  return result_0;}
ErrorCode_0_sysvq0asl near_0_tes7o1tj31(RefCase_0_ref3e1grm1* c_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* got_1, Backend_0_dis5o5k5u1 backend_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm ours_0 = apartFrom_0_tes7o1tj31((&(*c_1)), got_1, backend_1);
  if  (ours_0.fld_0) {
    return ours_0.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = wanted_0_ans73xenm((&(*c_1)), (string_0_sysvq0asl){
    .bytes_0 = 30721ull, .more_0 = NIM_NIL}
  , backend_1);
  if  (X60Qx_24.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_24);
    exc_0_sysvq0asl = X60QexitExc_16;
    return X60Qx_24.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm his_0 = apartFrom_0_tes7o1tj31((&(*c_1)), X60Qx_24.fld_1, backend_1);
  if  (his_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_24);
    exc_0_sysvq0asl = X60QexitExc_17;
    return his_0.fld_0;}
  ;
  if  ((!(ours_0.fld_1 <= 4.0))) {
    {
      string_0_sysvq0asl X60Qdc_4 = dollarQ_8_sysvq0asl(ours_0.fld_1);
      string_0_sysvq0asl X60Qdc_5 = dollarQ_8_sysvq0asl(his_0.fld_1);
      NI64 X60Qx_25 = len_4_sysvq0asl((*c_1).function_0);
      NI64 X60Qx_26 = len_4_sysvq0asl((*c_1).label_0);
      NI64 X60Qx_27 = len_4_sysvq0asl(X60Qdc_4);
      NI64 X60Qx_28 = len_4_sysvq0asl(X60Qdc_5);
      string_0_sysvq0asl X60Qdc_6 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_25 + X60Qx_26)) + X60Qx_27)) + X60Qx_28)) + IL64(32))));
      add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_6), (*c_1).function_0);
      add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_6), (*c_1).label_0);
      add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_6), X60Qdc_4);
      add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
        .bytes_0 = 7594316322313478398ull, .more_0 = (&strlit_0_I2730106049139553020_tes7o1tj31)}
      );
      add_2_sysvq0asl((&X60Qdc_6), X60Qdc_5);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_6);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      nimStrDestroy(X60Qdc_6);
      nimStrDestroy(X60Qdc_5);
      nimStrDestroy(X60Qdc_4);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_24);
  exc_0_sysvq0asl = X60QexitExc_18;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm triangleOf_0_tes7o1tj31(RefCase_0_ref3e1grm1* c_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_1;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&result_1));
  result_1.fld_0 = IL64(0);
  NI64 X60Qx_29;
  NB8 X60Qx_30 = hasArg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 126917918487557ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_30) {
    {
      RefArg_0_ref3e1grm1 X60Qx_31 = arg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
        .bytes_0 = 126917918487557ull, .more_0 = NIM_NIL}
      );
      X60Qx_29 = X60Qx_31.intValue_0;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_31));}}
  else {
    {
      X60Qx_29 = IL64(0);}}
  ;
  NI64 trans_0 = X60Qx_29;
  NB8 X60Qx_32;
  NB8 X60Qx_33 = hasArg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 125780121054213ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_33) {
    {
      RefArg_0_ref3e1grm1 X60Qx_34 = arg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
        .bytes_0 = 125780121054213ull, .more_0 = NIM_NIL}
      );
      X60Qx_32 = X60Qx_34.boolValue_0;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_34));}}
  else {
    {
      X60Qx_32 = NIM_FALSE;}}
  ;
  NB8 lower_0 = X60Qx_32;
  NB8 X60Qx_35;
  NB8 X60Qx_36 = hasArg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 7019216761009370622ull, .more_0 = (&strlit_0_I10783852863923544144_tes0qtkz8)}
  );
  if  (X60Qx_36) {
    {
      RefArg_0_ref3e1grm1 X60Qx_37 = arg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
        .bytes_0 = 7019216761009370622ull, .more_0 = (&strlit_0_I10783852863923544144_tes0qtkz8)}
      );
      X60Qx_35 = X60Qx_37.boolValue_0;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_37));}}
  else {
    {
      X60Qx_35 = NIM_FALSE;}}
  ;
  NB8 ones_0 = X60Qx_35;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = solveTriangular_0_lingkalot(a_0, b_0, trans_0, lower_0, ones_0);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_1.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((*X60Qlhs_4));
  (*X60Qlhs_4) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_20;
  return result_1;}
ErrorCode_0_sysvq0asl testLeastSquares_0_tes7o1tj31(RefCase_0_ref3e1grm1* c_3, Backend_0_dis5o5k5u1 backend_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm a_1 = given_0_ans73xenm((&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 24833ull, .more_0 = NIM_NIL}
  , backend_2);
  if  (a_1.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
    exc_0_sysvq0asl = X60QexitExc_21;
    return a_1.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm b_1 = given_0_ans73xenm((&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 25089ull, .more_0 = NIM_NIL}
  , backend_2);
  if  (b_1.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
    exc_0_sysvq0asl = X60QexitExc_22;
    return b_1.fld_0;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot X60Qx_38;
  eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
  NB8 X60Qx_39 = hasArg_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 431349523204ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_39) {
    {
      RefArg_0_ref3e1grm1 X60Qx_40 = arg_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
        .bytes_0 = 431349523204ull, .more_0 = NIM_NIL}
      );
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot X60Qx_41 = lstsq_0_lingkalot(a_1.fld_1, b_1.fld_1, X60Qx_40.floatValue_0);
      if  (X60Qx_41.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31((&X60Qx_41));
        eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_40));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
        exc_0_sysvq0asl = X60QexitExc_23;
        return X60Qx_41.fld_0;}
      ;
      X60Qx_38 = X60Qx_41.fld_1;
      eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_41.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31((&X60Qx_41));
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_40));}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot X60Qx_42 = lstsq_1_lingkalot(a_1.fld_1, b_1.fld_1);
      if  (X60Qx_42.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31((&X60Qx_42));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
        exc_0_sysvq0asl = X60QexitExc_24;
        return X60Qx_42.fld_0;}
      ;
      X60Qx_38 = X60Qx_42.fld_1;
      eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_42.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31((&X60Qx_42));}}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot got_2 = X60Qx_38;
  eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = near_0_tes7o1tj31((&(*c_3)), got_2.fld_0, backend_2);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
    exc_0_sysvq0asl = X60QexitExc_25;
    return X60QcanRaise_0;}
  ;
  RefArray_0_ref3e1grm1 X60Qx_43 = answer_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 461413380612ull, .more_0 = NIM_NIL}
  );
  NI64* X60Qx_44 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_43.i_0), IL64(0));
  if  ((!(got_2.fld_2 == (*X60Qx_44)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  DType_0_dtyez3dct1 X60Qx_45 = dtype_0_bachjlq201(got_2.fld_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_46 = finfo_0_limlgyv5e1(X60Qx_45);
  if  (X60Qx_46.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
    exc_0_sysvq0asl = X60QexitExc_26;
    return X60Qx_46.fld_0;}
  ;
  NF64 eps_0 = X60Qx_46.fld_1.eps_0;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm s_1 = wanted_0_ans73xenm((&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 29441ull, .more_0 = NIM_NIL}
  , backend_2);
  if  (s_1.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
    exc_0_sysvq0asl = X60QexitExc_27;
    return s_1.fld_0;}
  ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_49 = shape_0_bachjlq201(got_2.fld_3);
    seq_0_Iotb7mc_alg6wab0a X60Qx_50 = shape_0_bachjlq201(s_1.fld_1);
    NB8 X60Qx_51 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_49, X60Qx_50);
    if  ((!X60Qx_51)) {
      {
        goto X60QL_48;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_52 = dtype_0_bachjlq201(got_2.fld_3);
      DType_0_dtyez3dct1 X60Qx_53 = dtype_0_bachjlq201(s_1.fld_1);
      if  (X60Qx_52 == X60Qx_53) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_50);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_49);
          exc_0_sysvq0asl = X60QexitExc_28;
          goto X60QL_47;}}
      ;}
    X60QL_48: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_50);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_49);}
  X60QL_47: ;
  NI64 X60Qx_54 = size_0_funtz6gny(s_1.fld_1);
  if  (IL64(0) < X60Qx_54) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = got_2.fld_3;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&got_2.fld_3));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_55 = minusQ_0_opeox9hqg(X60Qtmp_5, X60Qxc_1);
      if  (X60Qx_55.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
        exc_0_sysvq0asl = X60QexitExc_29;
        return X60Qx_55.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_56 = abs_0_funtz6gny(X60Qx_55.fld_1);
      if  (X60Qx_56.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
        exc_0_sysvq0asl = X60QexitExc_30;
        return X60Qx_56.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_57 = max_0_funtz6gny(X60Qx_56.fld_1, NIM_FALSE);
      if  (X60Qx_57.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
        exc_0_sysvq0asl = X60QexitExc_31;
        return X60Qx_57.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_58 = toFloat_0_funtz6gny(X60Qx_57.fld_1);
      if  (X60Qx_58.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
        exc_0_sysvq0asl = X60QexitExc_32;
        return X60Qx_58.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_59 = max_0_funtz6gny(s_1.fld_1, NIM_FALSE);
      if  (X60Qx_59.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_59);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
        exc_0_sysvq0asl = X60QexitExc_33;
        return X60Qx_59.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_60 = toFloat_0_funtz6gny(X60Qx_59.fld_1);
      if  (X60Qx_60.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_59);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
        exc_0_sysvq0asl = X60QexitExc_34;
        return X60Qx_60.fld_0;}
      ;
      if  ((!(X60Qx_58.fld_1 <= ((NF64)(((NF64)(16.0 * eps_0)) * X60Qx_60.fld_1))))) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_59);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_57);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_56);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_55);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm told_0 = wanted_0_ans73xenm((&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 7301025916106860030ull, .more_0 = (&strlit_0_I4039918591762473734_tes7o1tj31)}
  , backend_2);
  if  (told_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
    exc_0_sysvq0asl = X60QexitExc_35;
    return told_0.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_61;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&X60Qx_61));
  DType_0_dtyez3dct1 X60Qx_62 = dtype_0_bachjlq201(told_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_63 = isdtype_0_funtz6gny(X60Qx_62, (string_0_sysvq0asl){
    .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I14554550160193792651_con0ljxz8)}
  );
  if  (X60Qx_63.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
    exc_0_sysvq0asl = X60QexitExc_36;
    return X60Qx_63.fld_0;}
  ;
  if  (X60Qx_63.fld_1) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_64 = real_0_funtz6gny(told_0.fld_1);
      if  (X60Qx_64.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_64);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
        eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
        exc_0_sysvq0asl = X60QexitExc_37;
        return X60Qx_64.fld_0;}
      ;
      X60Qx_61 = X60Qx_64.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&X60Qx_64.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_64);}}
  else {
    {
      X60Qx_61 = told_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&told_0.fld_1));}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* residues_0 = X60Qx_61;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&X60Qx_61));
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_67 = shape_0_bachjlq201(got_2.fld_1);
    seq_0_Iotb7mc_alg6wab0a X60Qx_68 = shape_0_bachjlq201(residues_0);
    NB8 X60Qx_69 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_67, X60Qx_68);
    if  ((!X60Qx_69)) {
      {
        goto X60QL_66;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_70 = dtype_0_bachjlq201(got_2.fld_1);
      DType_0_dtyez3dct1 X60Qx_71 = dtype_0_bachjlq201(residues_0);
      if  (X60Qx_70 == X60Qx_71) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
          exc_0_sysvq0asl = X60QexitExc_38;
          goto X60QL_65;}}
      ;}
    X60QL_66: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);}
  X60QL_65: ;
  {
    NI64 X60Qx_73 = size_0_funtz6gny(residues_0);
    if  ((!(IL64(0) < X60Qx_73))) {
      {
        goto X60QL_72;}}
    ;
    {
      NI64 X60Qx_74 = size_0_funtz6gny(a_1.fld_1);
      if  ((!(IL64(0) < X60Qx_74))) {
        {
          goto X60QL_72;}}
      ;}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_75 = isnan_0_funtz6gny(residues_0);
    if  (X60Qx_75.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
      exc_0_sysvq0asl = X60QexitExc_39;
      return X60Qx_75.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_76 = all_0_funtz6gny(X60Qx_75.fld_1, NIM_FALSE);
    if  (X60Qx_76.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
      exc_0_sysvq0asl = X60QexitExc_40;
      return X60Qx_76.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_77 = toBool_0_funtz6gny(X60Qx_76.fld_1);
    if  (X60Qx_77.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
      exc_0_sysvq0asl = X60QexitExc_41;
      return X60Qx_77.fld_0;}
    ;
    if  (X60Qx_77.fld_1) {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_78 = isnan_0_funtz6gny(got_2.fld_1);
        if  (X60Qx_78.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_78);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_42;
          return X60Qx_78.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_79 = all_0_funtz6gny(X60Qx_78.fld_1, NIM_FALSE);
        if  (X60Qx_79.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_79);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_78);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_43;
          return X60Qx_79.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_80 = toBool_0_funtz6gny(X60Qx_79.fld_1);
        if  (X60Qx_80.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_79);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_78);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_44;
          return X60Qx_80.fld_0;}
        ;
        if  ((!X60Qx_80.fld_1)) {
          {
            failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            );}}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_79);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_78);}}
    else {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_81 = abs_0_funtz6gny(b_1.fld_1);
        if  (X60Qx_81.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_45;
          return X60Qx_81.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_82 = roofQ_2_opeox9hqg(X60Qx_81.fld_1, IL64(2));
        if  (X60Qx_82.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_46;
          return X60Qx_82.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_83 = sum_0_funtz6gny(X60Qx_82.fld_1, NIM_FALSE);
        if  (X60Qx_83.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_47;
          return X60Qx_83.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_84 = toFloat_0_funtz6gny(X60Qx_83.fld_1);
        if  (X60Qx_84.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_48;
          return X60Qx_84.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_85 = abs_0_funtz6gny(a_1.fld_1);
        if  (X60Qx_85.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_49;
          return X60Qx_85.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_86 = roofQ_2_opeox9hqg(X60Qx_85.fld_1, IL64(2));
        if  (X60Qx_86.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_50;
          return X60Qx_86.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_87 = sum_0_funtz6gny(X60Qx_86.fld_1, NIM_FALSE);
        if  (X60Qx_87.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_51;
          return X60Qx_87.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_88 = toFloat_0_funtz6gny(X60Qx_87.fld_1);
        if  (X60Qx_88.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_52;
          return X60Qx_88.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_89 = abs_0_funtz6gny(got_2.fld_0);
        if  (X60Qx_89.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_53;
          return X60Qx_89.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_90 = roofQ_2_opeox9hqg(X60Qx_89.fld_1, IL64(2));
        if  (X60Qx_90.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_90);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_54;
          return X60Qx_90.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_91 = sum_0_funtz6gny(X60Qx_90.fld_1, NIM_FALSE);
        if  (X60Qx_91.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_91);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_90);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_55;
          return X60Qx_91.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_92 = toFloat_0_funtz6gny(X60Qx_91.fld_1);
        if  (X60Qx_92.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_91);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_90);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_56;
          return X60Qx_92.fld_0;}
        ;
        NF64 whole_0 = ((NF64)(X60Qx_84.fld_1 + ((NF64)(X60Qx_88.fld_1 * X60Qx_92.fld_1))));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = got_2.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&got_2.fld_1));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = residues_0;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&residues_0));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_93 = minusQ_0_opeox9hqg(X60Qtmp_6, X60Qtmp_7);
        if  (X60Qx_93.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_93);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_91);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_90);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_57;
          return X60Qx_93.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_94 = abs_0_funtz6gny(X60Qx_93.fld_1);
        if  (X60Qx_94.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_94);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_93);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_91);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_90);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_58;
          return X60Qx_94.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_95 = max_0_funtz6gny(X60Qx_94.fld_1, NIM_FALSE);
        if  (X60Qx_95.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_95);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_94);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_93);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_91);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_90);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_59;
          return X60Qx_95.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm off_1 = toFloat_0_funtz6gny(X60Qx_95.fld_1);
        if  (off_1.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_95);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_94);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_93);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_91);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_90);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_89);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
          exc_0_sysvq0asl = X60QexitExc_60;
          return off_1.fld_0;}
        ;
        if  ((!(off_1.fld_1 <= ((NF64)(((NF64)(16.0 * eps_0)) * whole_0))))) {
          {
            string_0_sysvq0asl X60Qdc_7 = dollarQ_8_sysvq0asl(off_1.fld_1);
            NI64 X60Qx_96 = len_4_sysvq0asl((*c_3).label_0);
            NI64 X60Qx_97 = len_4_sysvq0asl(X60Qdc_7);
            string_0_sysvq0asl X60Qdc_8 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_96 + X60Qx_97)) + IL64(36))));
            add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
              .bytes_0 = 7791317855987975678ull, .more_0 = (&strlit_0_I9732212476110653930_tes7o1tj31)}
            );
            add_2_sysvq0asl((&X60Qdc_8), (*c_3).label_0);
            add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
              .bytes_0 = 8223684418877799166ull, .more_0 = (&strlit_0_I16225518747453503370_tes7o1tj31)}
            );
            add_2_sysvq0asl((&X60Qdc_8), X60Qdc_7);
            add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
              .bytes_0 = 133459521642501ull, .more_0 = NIM_NIL}
            );
            write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_8);
            write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
            nimStrDestroy(X60Qdc_8);
            nimStrDestroy(X60Qdc_7);}}
        ;
        if  ((!(off_1.fld_1 <= ((NF64)(((NF64)(16.0 * eps_0)) * whole_0))))) {
          {
            failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            );}}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_94);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_93);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_90);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_89);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_87);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_86);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_85);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_83);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_82);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_81);}}
    ;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_75);}
  X60QL_72: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(residues_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_61);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(told_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(s_1);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&got_2));
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31((&X60Qx_38));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(b_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(a_1);
  exc_0_sysvq0asl = X60QexitExc_61;
  return IL64(0);}
ErrorCode_0_sysvq0asl testCases_0_tes7o1tj31(Backend_0_dis5o5k5u1 backend_3){
  RefFile_0_ref3e1grm1 file_0 = parseReference_0_ref3e1grm1(linalgCases_0_linsnzni4);
  {
    NI64 X60Qx_100 = len_3_Ixq6taz_alg6wab0a(file_0.problems_0);
    if  ((!(X60Qx_100 == IL64(0)))) {
      {
        goto X60QL_99;}}
    ;
    {
      NI64 X60Qx_101 = len_3_Iiitoqm1_con0ljxz8(file_0.cases_0);
      if  (X60Qx_101 == IL64(53)) {
        {
          goto X60QL_98;}}
      ;}
    X60QL_99: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_98: ;
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_102 = toOpenArray_1_I95j6tz_con0ljxz8((&file_0.cases_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_102);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_2 = getQ_11_Iq4ir5q1X60Qbody_0_tes7o1tj31(X60Qx_102, X60Qii_0);
          {
            NB8 X60Qii_4 = eqQ_21_sysvq0asl((*X60Qii_2).function_0, (string_0_sysvq0asl){
              .bytes_0 = 8238321177667269630ull, .more_0 = (&strlit_0_I13632313499907294373_deceqey121)}
            );
            if  (X60Qii_4) {
              {
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_5 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                  .bytes_0 = 24833ull, .more_0 = NIM_NIL}
                , backend_3);
                if  (X60Qii_5.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                  exc_0_sysvq0asl = X60QexitExc_62;
                  return X60Qii_5.fld_0;}
                ;
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_6 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                  .bytes_0 = 25089ull, .more_0 = NIM_NIL}
                , backend_3);
                if  (X60Qii_6.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                  exc_0_sysvq0asl = X60QexitExc_63;
                  return X60Qii_6.fld_0;}
                ;
                string_0_sysvq0asl X60Qii_7 = answerText_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                  .bytes_0 = 7234315324506862087ull, .more_0 = NIM_NIL}
                );
                NB8 X60Qii_8 = eqQ_21_sysvq0asl(X60Qii_7, (string_0_sysvq0asl){
                  .bytes_0 = 1936029955ull, .more_0 = NIM_NIL}
                );
                if  (X60Qii_8) {
                  {
                    NB8 X60Qii_9 = NIM_FALSE;
                    ErrorCode_0_sysvq0asl X60Qii_11;
                    {
                      {
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_10 = triangleOf_0_tes7o1tj31((&(*X60Qii_2)), X60Qii_5.fld_1, X60Qii_6.fld_1);
                        if  (X60Qii_10.fld_0) {
                          X60Qii_11 = X60Qii_10.fld_0;
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_10);
                          exc_0_sysvq0asl = X60QexitExc_64;
                          goto X60Qexlab_0;}
                        ;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_10);}}
                    goto X60Qexend_1;
                    X60Qexlab_0: ;
                    {
                      {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qii_12 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
                        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
                        exc_0_sysvq0asl = NIM_NIL;
                        if  ((!(X60Qii_12 != NIM_NIL))) {
                          goto X60Qii_15;}
                        ;
                        X60Qii_13: ;
                        NB8 X60Qxc_2;
                        Rtti_0_sysvq0asl* X60QvtableTemp_0;
                        if  (((void*)X60Qii_12) == NIM_NIL) {
                          X60Qxc_2 = NIM_TRUE;}
                        else {
                          X60QvtableTemp_0 = (*X60Qii_12).d_00.Q.vt_00;
                          NB8 X60Qxc_3;
                          if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
                            X60Qxc_3 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
                          else {
                            X60Qxc_3 = NIM_FALSE;}
                          ;
                          X60Qxc_2 = X60Qxc_3;}
                        ;
                        if  ((!X60Qxc_2)) {
                          goto X60Qii_15;}
                        ;
                        X60Qii_14: ;
                        {
                          X60Qii_9 = NIM_TRUE;}
                        goto X60Qii_16;
                        X60Qii_15: ;
                        {
                          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
                          exc_0_sysvq0asl = X60Qii_12;
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          nimStrDestroy(X60Qii_7);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                          exc_0_sysvq0asl = X60QexitExc_65;
                          return X60Qii_11;}
                        X60Qii_16: ;
                        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qii_12);}}
                    X60Qexend_1: ;
                    if  ((!X60Qii_9)) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;}}
                else {
                  {
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_17 = triangleOf_0_tes7o1tj31((&(*X60Qii_2)), X60Qii_5.fld_1, X60Qii_6.fld_1);
                    if  (X60Qii_17.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                      nimStrDestroy(X60Qii_7);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_66;
                      return X60Qii_17.fld_0;}
                    ;
                    ErrorCode_0_sysvq0asl X60QcanRaise_2 = near_0_tes7o1tj31((&(*X60Qii_2)), X60Qii_17.fld_1, backend_3);
                    if  (X60QcanRaise_2) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                      nimStrDestroy(X60Qii_7);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_67;
                      return X60QcanRaise_2;}
                    ;
                    {
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_18 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                        .bytes_0 = 24833ull, .more_0 = NIM_NIL}
                      , backend_3);
                      if  (X60Qii_18.fld_0) {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                        nimStrDestroy(X60Qii_7);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                        exc_0_sysvq0asl = X60QexitExc_68;
                        return X60Qii_18.fld_0;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_19 = eqQ_0_opeox9hqg(X60Qii_5.fld_1, X60Qii_18.fld_1);
                      if  (X60Qii_19.fld_0) {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_19);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                        nimStrDestroy(X60Qii_7);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                        exc_0_sysvq0asl = X60QexitExc_69;
                        return X60Qii_19.fld_0;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_20 = all_0_funtz6gny(X60Qii_19.fld_1, NIM_FALSE);
                      if  (X60Qii_20.fld_0) {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_20);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_19);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                        nimStrDestroy(X60Qii_7);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                        exc_0_sysvq0asl = X60QexitExc_70;
                        return X60Qii_20.fld_0;}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qii_21 = toBool_0_funtz6gny(X60Qii_20.fld_1);
                      if  (X60Qii_21.fld_0) {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_20);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_19);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                        nimStrDestroy(X60Qii_7);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                        exc_0_sysvq0asl = X60QexitExc_71;
                        return X60Qii_21.fld_0;}
                      ;
                      if  ((!X60Qii_21.fld_1)) {
                        {
                          goto X60Qii_26;}}
                      ;
                      {
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_22 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                          .bytes_0 = 25089ull, .more_0 = NIM_NIL}
                        , backend_3);
                        if  (X60Qii_22.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_22);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_20);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_19);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                          nimStrDestroy(X60Qii_7);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                          exc_0_sysvq0asl = X60QexitExc_72;
                          return X60Qii_22.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_23 = eqQ_0_opeox9hqg(X60Qii_6.fld_1, X60Qii_22.fld_1);
                        if  (X60Qii_23.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_23);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_22);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_20);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_19);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                          nimStrDestroy(X60Qii_7);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                          exc_0_sysvq0asl = X60QexitExc_73;
                          return X60Qii_23.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_24 = all_0_funtz6gny(X60Qii_23.fld_1, NIM_FALSE);
                        if  (X60Qii_24.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_24);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_23);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_22);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_20);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_19);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                          nimStrDestroy(X60Qii_7);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                          exc_0_sysvq0asl = X60QexitExc_74;
                          return X60Qii_24.fld_0;}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qii_25 = toBool_0_funtz6gny(X60Qii_24.fld_1);
                        if  (X60Qii_25.fld_0) {
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_24);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_23);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_22);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_20);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_19);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);
                          nimStrDestroy(X60Qii_7);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                          exc_0_sysvq0asl = X60QexitExc_75;
                          return X60Qii_25.fld_0;}
                        ;
                        if  (X60Qii_25.fld_1) {
                          {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_24);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_23);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_22);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_20);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_19);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);
                            exc_0_sysvq0asl = X60QexitExc_76;
                            goto X60Qii_27;}}
                        ;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_24);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_23);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_22);}
                      X60Qii_26: ;
                      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                        .bytes_0 = 0ull, .more_0 = NIM_NIL}
                      );
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_20);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_19);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_18);}
                    X60Qii_27: ;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_17);}}
                ;
                nimStrDestroy(X60Qii_7);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_5);}}
            else {
              {
                NB8 X60Qii_28 = eqQ_21_sysvq0asl((*X60Qii_2).function_0, (string_0_sysvq0asl){
                  .bytes_0 = 8533317798102328318ull, .more_0 = (&strlit_0_I14870224253068993086_deceqey121)}
                );
                if  (X60Qii_28) {
                  {
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_29 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                      .bytes_0 = 25089ull, .more_0 = NIM_NIL}
                    , backend_3);
                    if  (X60Qii_29.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_77;
                      return X60Qii_29.fld_0;}
                    ;
                    RefArg_0_ref3e1grm1 X60Qii_30 = arg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                      .bytes_0 = 125780121054213ull, .more_0 = NIM_NIL}
                    );
                    NB8 X60Qii_31 = X60Qii_30.boolValue_0;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_32 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                      .bytes_0 = 25345ull, .more_0 = NIM_NIL}
                    , backend_3);
                    if  (X60Qii_32.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_78;
                      return X60Qii_32.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_33 = choSolve_0_lingkalot((X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot){
                      .fld_0 = X60Qii_32.fld_1, .fld_1 = X60Qii_31}
                    , X60Qii_29.fld_1);
                    if  (X60Qii_33.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_79;
                      return X60Qii_33.fld_0;}
                    ;
                    ErrorCode_0_sysvq0asl X60QcanRaise_3 = near_0_tes7o1tj31((&(*X60Qii_2)), X60Qii_33.fld_1, backend_3);
                    if  (X60QcanRaise_3) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_80;
                      return X60QcanRaise_3;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_34 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
                      .bytes_0 = 111516181427205ull, .more_0 = NIM_NIL}
                    , backend_3);
                    if  (X60Qii_34.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_81;
                      return X60Qii_34.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot X60Qii_35 = choFactor_0_lingkalot(X60Qii_34.fld_1, X60Qii_31);
                    if  (X60Qii_35.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_82;
                      return X60Qii_35.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_36 = choSolve_0_lingkalot(X60Qii_35.fld_1, X60Qii_29.fld_1);
                    if  (X60Qii_36.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_83;
                      return X60Qii_36.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_37 = XE2QX88QX99Q_0_opeox9hqg(X60Qii_34.fld_1, X60Qii_36.fld_1);
                    if  (X60Qii_37.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_84;
                      return X60Qii_37.fld_0;}
                    ;
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = X60Qii_37.fld_1;
                    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&X60Qii_37.fld_1));
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29.fld_1);
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_38 = minusQ_0_opeox9hqg(X60Qtmp_8, X60Qxc_4);
                    if  (X60Qii_38.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_85;
                      return X60Qii_38.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_39 = abs_0_funtz6gny(X60Qii_38.fld_1);
                    if  (X60Qii_39.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_86;
                      return X60Qii_39.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_40 = max_0_funtz6gny(X60Qii_39.fld_1, NIM_FALSE);
                    if  (X60Qii_40.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_87;
                      return X60Qii_40.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_41 = toFloat_0_funtz6gny(X60Qii_40.fld_1);
                    if  (X60Qii_41.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_88;
                      return X60Qii_41.fld_0;}
                    ;
                    DType_0_dtyez3dct1 X60Qii_42 = dtype_0_bachjlq201(X60Qii_36.fld_1);
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qii_43 = finfo_0_limlgyv5e1(X60Qii_42);
                    if  (X60Qii_43.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_89;
                      return X60Qii_43.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_44 = abs_0_funtz6gny(X60Qii_34.fld_1);
                    if  (X60Qii_44.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_90;
                      return X60Qii_44.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_45 = sum_0_funtz6gny(X60Qii_44.fld_1, NIM_FALSE);
                    if  (X60Qii_45.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_45);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_91;
                      return X60Qii_45.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_46 = toFloat_0_funtz6gny(X60Qii_45.fld_1);
                    if  (X60Qii_46.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_45);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_92;
                      return X60Qii_46.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_47 = abs_0_funtz6gny(X60Qii_36.fld_1);
                    if  (X60Qii_47.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_47);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_45);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_93;
                      return X60Qii_47.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_48 = max_0_funtz6gny(X60Qii_47.fld_1, NIM_FALSE);
                    if  (X60Qii_48.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_48);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_47);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_45);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_94;
                      return X60Qii_48.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_49 = toFloat_0_funtz6gny(X60Qii_48.fld_1);
                    if  (X60Qii_49.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_48);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_47);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_45);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_95;
                      return X60Qii_49.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_50 = abs_0_funtz6gny(X60Qii_29.fld_1);
                    if  (X60Qii_50.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_50);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_48);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_47);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_45);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_96;
                      return X60Qii_50.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_51 = max_0_funtz6gny(X60Qii_50.fld_1, NIM_FALSE);
                    if  (X60Qii_51.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_51);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_50);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_48);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_47);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_45);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_97;
                      return X60Qii_51.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_52 = toFloat_0_funtz6gny(X60Qii_51.fld_1);
                    if  (X60Qii_52.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_51);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_50);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_48);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_47);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_45);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_98;
                      return X60Qii_52.fld_0;}
                    ;
                    if  ((!(X60Qii_41.fld_1 <= ((NF64)(((NF64)(64.0 * X60Qii_43.fld_1.eps_0)) * ((NF64)(((NF64)(X60Qii_46.fld_1 * X60Qii_49.fld_1)) + X60Qii_52.fld_1))))))) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_51);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_50);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_48);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_47);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_45);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_44);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_40);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_39);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_38);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_37);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_36);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qii_35);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_34);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_33);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_32);
                    eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_30));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qii_29);}}
                else {
                  {
                    ErrorCode_0_sysvq0asl X60QcanRaise_4 = testLeastSquares_0_tes7o1tj31((&(*X60Qii_2)), backend_3);
                    if  (X60QcanRaise_4) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_99;
                      return X60QcanRaise_4;}
                    ;}}
                ;}}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_102);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
  exc_0_sysvq0asl = X60QexitExc_100;
  return IL64(0);}
ErrorCode_0_sysvq0asl testManners_0_tes7o1tj31(Backend_0_dis5o5k5u1 backend_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm two_0 = ones_3_funtz6gny(IL64(2), backend_4);
  if  (two_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(two_0);
    exc_0_sysvq0asl = X60QexitExc_101;
    return two_0.fld_0;}
  ;
  NB8 failed_1 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_10;
  {
    {
      X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(2), IL64(3)}}
      ;
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_138 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_139 = ones_0_funtz6gny(X60Qx_138, backend_4);
      if  (X60Qx_139.fld_0) {
        X60Qcode_10 = X60Qx_139.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_139);
        exc_0_sysvq0asl = X60QexitExc_102;
        goto X60Qexlab_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_140 = solveTriangular_0_lingkalot(X60Qx_139.fld_1, two_0.fld_1, IL64(0), NIM_FALSE, NIM_FALSE);
      if  (X60Qx_140.fld_0) {
        X60Qcode_10 = X60Qx_140.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_140);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_139);
        exc_0_sysvq0asl = X60QexitExc_103;
        goto X60Qexlab_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_139);}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_10 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_10 != NIM_NIL))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      NB8 X60Qxc_5;
      Rtti_0_sysvq0asl* X60QvtableTemp_1;
      if  (((void*)X60Qerr_10) == NIM_NIL) {
        X60Qxc_5 = NIM_TRUE;}
      else {
        X60QvtableTemp_1 = (*X60Qerr_10).d_00.Q.vt_00;
        NB8 X60Qxc_6;
        if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
          X60Qxc_6 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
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
        failed_1 = NIM_TRUE;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_10;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(two_0);
        exc_0_sysvq0asl = X60QexitExc_104;
        return X60Qcode_10;}
      XC2QXB4Qce_2: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qerr_10);}}
  X60Qexend_1: ;
  if  ((!failed_1)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_2 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_11;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_141 = eye_0_funtz6gny(IL64(3), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(0), backend_4);
      if  (X60Qx_141.fld_0) {
        X60Qcode_11 = X60Qx_141.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_141);
        exc_0_sysvq0asl = X60QexitExc_105;
        goto X60Qexlab_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_142 = solveTriangular_0_lingkalot(X60Qx_141.fld_1, two_0.fld_1, IL64(0), NIM_FALSE, NIM_FALSE);
      if  (X60Qx_142.fld_0) {
        X60Qcode_11 = X60Qx_142.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_142);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_141);
        exc_0_sysvq0asl = X60QexitExc_106;
        goto X60Qexlab_2;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_142);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_141);}}
  goto X60Qexend_3;
  X60Qexlab_2: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_11 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_11 != NIM_NIL))) {
        goto XC2QXB4Qcl_7;}
      ;
      XC2QXB4Qcz_8: ;
      NB8 X60Qxc_7;
      Rtti_0_sysvq0asl* X60QvtableTemp_2;
      if  (((void*)X60Qerr_11) == NIM_NIL) {
        X60Qxc_7 = NIM_TRUE;}
      else {
        X60QvtableTemp_2 = (*X60Qerr_11).d_00.Q.vt_00;
        NB8 X60Qxc_8;
        if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
          X60Qxc_8 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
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
        failed_2 = NIM_TRUE;}
      goto XC2QXB4Qce_6;
      XC2QXB4Qcl_7: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_11;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(two_0);
        exc_0_sysvq0asl = X60QexitExc_107;
        return X60Qcode_11;}
      XC2QXB4Qce_6: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qerr_11);}}
  X60Qexend_3: ;
  if  ((!failed_2)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_3 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_12;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_143 = eye_0_funtz6gny(IL64(2), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(0), backend_4);
      if  (X60Qx_143.fld_0) {
        X60Qcode_12 = X60Qx_143.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_143);
        exc_0_sysvq0asl = X60QexitExc_108;
        goto X60Qexlab_4;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_143.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&X60Qx_143.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_144 = slashQ_1_opeox9hqg(X60Qtmp_9, 0.0);
      if  (X60Qx_144.fld_0) {
        X60Qcode_12 = X60Qx_144.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_144);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_143);
        exc_0_sysvq0asl = X60QexitExc_109;
        goto X60Qexlab_4;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_145 = solveTriangular_0_lingkalot(X60Qx_144.fld_1, two_0.fld_1, IL64(0), NIM_FALSE, NIM_FALSE);
      if  (X60Qx_145.fld_0) {
        X60Qcode_12 = X60Qx_145.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_145);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_144);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_143);
        exc_0_sysvq0asl = X60QexitExc_110;
        goto X60Qexlab_4;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_145);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_144);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_143);}}
  goto X60Qexend_5;
  X60Qexlab_4: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_12 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_12 != NIM_NIL))) {
        goto XC2QXB4Qcl_11;}
      ;
      XC2QXB4Qcz_12: ;
      NB8 X60Qxc_9;
      Rtti_0_sysvq0asl* X60QvtableTemp_3;
      if  (((void*)X60Qerr_12) == NIM_NIL) {
        X60Qxc_9 = NIM_TRUE;}
      else {
        X60QvtableTemp_3 = (*X60Qerr_12).d_00.Q.vt_00;
        NB8 X60Qxc_10;
        if  (IL64(2) < (*X60QvtableTemp_3).dl_0) {
          X60Qxc_10 = ((*X60QvtableTemp_3).dy_0[IL64(2)] == 3844623395ull);}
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
        failed_3 = NIM_TRUE;}
      goto XC2QXB4Qce_10;
      XC2QXB4Qcl_11: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_12;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(two_0);
        exc_0_sysvq0asl = X60QexitExc_111;
        return X60Qcode_12;}
      XC2QXB4Qce_10: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qerr_12);}}
  X60Qexend_5: ;
  if  ((!failed_3)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_4 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_13;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_146 = eye_0_funtz6gny(IL64(2), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(0), backend_4);
      if  (X60Qx_146.fld_0) {
        X60Qcode_13 = X60Qx_146.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_146);
        exc_0_sysvq0asl = X60QexitExc_112;
        goto X60Qexlab_6;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_147 = solveTriangular_0_lingkalot(X60Qx_146.fld_1, two_0.fld_1, IL64(3), NIM_FALSE, NIM_FALSE);
      if  (X60Qx_147.fld_0) {
        X60Qcode_13 = X60Qx_147.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_147);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_146);
        exc_0_sysvq0asl = X60QexitExc_113;
        goto X60Qexlab_6;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_147);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_146);}}
  goto X60Qexend_7;
  X60Qexlab_6: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_13 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_13 != NIM_NIL))) {
        goto XC2QXB4Qcl_15;}
      ;
      XC2QXB4Qcz_16: ;
      NB8 X60Qxc_11;
      Rtti_0_sysvq0asl* X60QvtableTemp_4;
      if  (((void*)X60Qerr_13) == NIM_NIL) {
        X60Qxc_11 = NIM_TRUE;}
      else {
        X60QvtableTemp_4 = (*X60Qerr_13).d_00.Q.vt_00;
        NB8 X60Qxc_12;
        if  (IL64(2) < (*X60QvtableTemp_4).dl_0) {
          X60Qxc_12 = ((*X60QvtableTemp_4).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_12 = NIM_FALSE;}
        ;
        X60Qxc_11 = X60Qxc_12;}
      ;
      if  ((!X60Qxc_11)) {
        goto XC2QXB4Qcl_15;}
      ;
      XC2QXB4Qct_13: ;
      {
        failed_4 = NIM_TRUE;}
      goto XC2QXB4Qce_14;
      XC2QXB4Qcl_15: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_13;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(two_0);
        exc_0_sysvq0asl = X60QexitExc_114;
        return X60Qcode_13;}
      XC2QXB4Qce_14: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qerr_13);}}
  X60Qexend_7: ;
  if  ((!failed_4)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_5 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_14;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot X60Qx_148 = lstsq_1_lingkalot(two_0.fld_1, two_0.fld_1);
      if  (X60Qx_148.fld_0) {
        X60Qcode_14 = X60Qx_148.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31((&X60Qx_148));
        exc_0_sysvq0asl = X60QexitExc_115;
        goto X60Qexlab_8;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31((&X60Qx_148));}}
  goto X60Qexend_9;
  X60Qexlab_8: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_14 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_14 != NIM_NIL))) {
        goto XC2QXB4Qcl_19;}
      ;
      XC2QXB4Qcz_20: ;
      NB8 X60Qxc_13;
      Rtti_0_sysvq0asl* X60QvtableTemp_5;
      if  (((void*)X60Qerr_14) == NIM_NIL) {
        X60Qxc_13 = NIM_TRUE;}
      else {
        X60QvtableTemp_5 = (*X60Qerr_14).d_00.Q.vt_00;
        NB8 X60Qxc_14;
        if  (IL64(2) < (*X60QvtableTemp_5).dl_0) {
          X60Qxc_14 = ((*X60QvtableTemp_5).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_14 = NIM_FALSE;}
        ;
        X60Qxc_13 = X60Qxc_14;}
      ;
      if  ((!X60Qxc_13)) {
        goto XC2QXB4Qcl_19;}
      ;
      XC2QXB4Qct_17: ;
      {
        failed_5 = NIM_TRUE;}
      goto XC2QXB4Qce_18;
      XC2QXB4Qcl_19: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_14;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(two_0);
        exc_0_sysvq0asl = X60QexitExc_116;
        return X60Qcode_14;}
      XC2QXB4Qce_18: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qerr_14);}}
  X60Qexend_9: ;
  if  ((!failed_5)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_6 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_15;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_149 = eye_0_funtz6gny(IL64(2), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(0), backend_4);
      if  (X60Qx_149.fld_0) {
        X60Qcode_15 = X60Qx_149.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_149);
        exc_0_sysvq0asl = X60QexitExc_117;
        goto X60Qexlab_10;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = two_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31((&two_0.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_150 = slashQ_1_opeox9hqg(X60Qtmp_10, 0.0);
      if  (X60Qx_150.fld_0) {
        X60Qcode_15 = X60Qx_150.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_150);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_149);
        exc_0_sysvq0asl = X60QexitExc_118;
        goto X60Qexlab_10;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot X60Qx_151 = lstsq_1_lingkalot(X60Qx_149.fld_1, X60Qx_150.fld_1);
      if  (X60Qx_151.fld_0) {
        X60Qcode_15 = X60Qx_151.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31((&X60Qx_151));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_150);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_149);
        exc_0_sysvq0asl = X60QexitExc_119;
        goto X60Qexlab_10;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31((&X60Qx_151));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_150);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_149);}}
  goto X60Qexend_11;
  X60Qexlab_10: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_15 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_15 != NIM_NIL))) {
        goto XC2QXB4Qcl_23;}
      ;
      XC2QXB4Qcz_24: ;
      NB8 X60Qxc_15;
      Rtti_0_sysvq0asl* X60QvtableTemp_6;
      if  (((void*)X60Qerr_15) == NIM_NIL) {
        X60Qxc_15 = NIM_TRUE;}
      else {
        X60QvtableTemp_6 = (*X60Qerr_15).d_00.Q.vt_00;
        NB8 X60Qxc_16;
        if  (IL64(2) < (*X60QvtableTemp_6).dl_0) {
          X60Qxc_16 = ((*X60QvtableTemp_6).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_16 = NIM_FALSE;}
        ;
        X60Qxc_15 = X60Qxc_16;}
      ;
      if  ((!X60Qxc_15)) {
        goto XC2QXB4Qcl_23;}
      ;
      XC2QXB4Qct_21: ;
      {
        failed_6 = NIM_TRUE;}
      goto XC2QXB4Qce_22;
      XC2QXB4Qcl_23: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_15;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(two_0);
        exc_0_sysvq0asl = X60QexitExc_120;
        return X60Qcode_15;}
      XC2QXB4Qce_22: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qerr_15);}}
  X60Qexend_11: ;
  if  ((!failed_6)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_7 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_16;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_152 = eye_0_funtz6gny(IL64(2), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(0), backend_4);
      if  (X60Qx_152.fld_0) {
        X60Qcode_16 = X60Qx_152.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_152);
        exc_0_sysvq0asl = X60QexitExc_121;
        goto X60Qexlab_12;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_153 = minusQ_7_opeox9hqg(X60Qx_152.fld_1);
      if  (X60Qx_153.fld_0) {
        X60Qcode_16 = X60Qx_153.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_153);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_152);
        exc_0_sysvq0asl = X60QexitExc_122;
        goto X60Qexlab_12;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot X60Qx_154 = choFactor_0_lingkalot(X60Qx_153.fld_1, NIM_FALSE);
      if  (X60Qx_154.fld_0) {
        X60Qcode_16 = X60Qx_154.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qx_154);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_153);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_152);
        exc_0_sysvq0asl = X60QexitExc_123;
        goto X60Qexlab_12;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qx_154);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_153);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qx_152);}}
  goto X60Qexend_13;
  X60Qexlab_12: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_16 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_16 != NIM_NIL))) {
        goto XC2QXB4Qcl_27;}
      ;
      XC2QXB4Qcz_28: ;
      NB8 X60Qxc_17;
      Rtti_0_sysvq0asl* X60QvtableTemp_7;
      if  (((void*)X60Qerr_16) == NIM_NIL) {
        X60Qxc_17 = NIM_TRUE;}
      else {
        X60QvtableTemp_7 = (*X60Qerr_16).d_00.Q.vt_00;
        NB8 X60Qxc_18;
        if  (IL64(2) < (*X60QvtableTemp_7).dl_0) {
          X60Qxc_18 = ((*X60QvtableTemp_7).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_18 = NIM_FALSE;}
        ;
        X60Qxc_17 = X60Qxc_18;}
      ;
      if  ((!X60Qxc_17)) {
        goto XC2QXB4Qcl_27;}
      ;
      XC2QXB4Qct_25: ;
      {
        failed_7 = NIM_TRUE;}
      goto XC2QXB4Qce_26;
      XC2QXB4Qcl_27: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_16;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(two_0);
        exc_0_sysvq0asl = X60QexitExc_124;
        return X60Qcode_16;}
      XC2QXB4Qce_26: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qerr_16);}}
  X60Qexend_13: ;
  if  ((!failed_7)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(two_0);
  exc_0_sysvq0asl = X60QexitExc_125;
  return IL64(0);}
ErrorCode_0_sysvq0asl main_0_tes7o1tj31(void){
  {
    Backend_0_dis5o5k5u1 X60Qii_53 = IL64(0);
    {
      {
        NB8 X60Qii_55 = held_0_defnmf4di(IL64(10), X60Qii_53);
        if  ((!X60Qii_55)) {
          {
            goto X60Qii_56;}}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = testCases_0_tes7o1tj31(X60Qii_53);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = testManners_0_tes7o1tj31(X60Qii_53);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;}
      X60Qii_56: ;}
    if  (X60Qii_53 == IL64(2)) {
      {
        goto X60Qii_54;}}
    ;
    while  (NIM_TRUE) {
      X60Qii_53 = ((Backend_0_dis5o5k5u1)(X60Qii_53 + ((Backend_0_dis5o5k5u1)IL64(1))));
      {
        {
          NB8 X60Qrot_65 = held_0_defnmf4di(IL64(10), X60Qii_53);
          if  ((!X60Qrot_65)) {
            {
              goto X60Qrot_68;}}
          ;
          ErrorCode_0_sysvq0asl X60Qrot_66 = testCases_0_tes7o1tj31(X60Qii_53);
          if  (X60Qrot_66) {
            return X60Qrot_66;}
          ;
          ErrorCode_0_sysvq0asl X60Qrot_67 = testManners_0_tes7o1tj31(X60Qii_53);
          if  (X60Qrot_67) {
            return X60Qrot_67;}
          ;}
        X60Qrot_68: ;}
      if (!((!(X60Qii_53 == IL64(2))))) break;}
    X60Qii_54: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tes7o1tj31(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_11, NI64 idxX60Qb_1){
  RefCase_0_ref3e1grm1* result_37;
  result_37 = (&xX60Qb_11.a_0[idxX60Qb_1]);
  return result_37;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_159 = dest_0.fld_1;
    {
      if  (destX60Qh_159) {
        NB8 X60QxX60Qh_160 = arcDec_0_sysvq0asl((&(*destX60Qh_159).r_00));
        if  (X60QxX60Qh_160) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_159).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_159);}
        ;}
      ;
      returnLabelX60Qh_161: ;}}}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_162 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_162) = NIM_NIL;
      returnLabelX60Qh_163: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7o1tj31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_164 = (&(*dest_0).fld_0);
    {
      (*destX60Qh_164) = NIM_NIL;
      returnLabelX60Qh_165: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_166 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_166) = NIM_NIL;
      returnLabelX60Qh_167: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_168 = (&(*dest_0).fld_3);
    {
      (*destX60Qh_168) = NIM_NIL;
      returnLabelX60Qh_169: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_tes7o1tj31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* destX60Qh_170 = (&(*dest_0).fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_172 = (*destX60Qh_170).fld_0;
        {
          if  (destX60Qh_172) {
            NB8 X60QxX60Qh_173 = arcDec_0_sysvq0asl((&(*destX60Qh_172).r_00));
            if  (X60QxX60Qh_173) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_172).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_172);}
            ;}
          ;
          returnLabelX60Qh_174: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_175 = (*destX60Qh_170).fld_1;
        {
          if  (destX60Qh_175) {
            NB8 X60QxX60Qh_176 = arcDec_0_sysvq0asl((&(*destX60Qh_175).r_00));
            if  (X60QxX60Qh_176) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_175).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_175);}
            ;}
          ;
          returnLabelX60Qh_177: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_178 = (*destX60Qh_170).fld_3;
        {
          if  (destX60Qh_178) {
            NB8 X60QxX60Qh_179 = arcDec_0_sysvq0asl((&(*destX60Qh_178).r_00));
            if  (X60QxX60Qh_179) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_178).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_178);}
            ;}
          ;
          returnLabelX60Qh_180: ;}}
      returnLabelX60Qh_171: ;}}}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_tes7o1tj31(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_181 = (*dest_0).fld_0;
    {
      if  (destX60Qh_181) {
        NB8 X60QxX60Qh_182 = arcDec_0_sysvq0asl((&(*destX60Qh_181).r_00));
        if  (X60QxX60Qh_182) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_181).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_181);}
        ;}
      ;
      returnLabelX60Qh_183: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_184 = (*dest_0).fld_1;
    {
      if  (destX60Qh_184) {
        NB8 X60QxX60Qh_185 = arcDec_0_sysvq0asl((&(*destX60Qh_184).r_00));
        if  (X60QxX60Qh_185) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_184).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_184);}
        ;}
      ;
      returnLabelX60Qh_186: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_187 = (*dest_0).fld_3;
    {
      if  (destX60Qh_187) {
        NB8 X60QxX60Qh_188 = arcDec_0_sysvq0asl((&(*destX60Qh_187).r_00));
        if  (X60QxX60Qh_188) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_187).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_187);}
        ;}
      ;
      returnLabelX60Qh_189: ;}}}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      Exception_0_sysvq0asl* X60QvtableTemp_8 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_8).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_8)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_0_tes7o1tj31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot destX60Qh_190 = dest_0.fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_192 = destX60Qh_190.fld_0;
        {
          if  (destX60Qh_192) {
            NB8 X60QxX60Qh_193 = arcDec_0_sysvq0asl((&(*destX60Qh_192).r_00));
            if  (X60QxX60Qh_193) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_192).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_192);}
            ;}
          ;
          returnLabelX60Qh_194: ;}}
      returnLabelX60Qh_191: ;}}}
N_NOINLINE void X60Qini_0_tes7o1tj31(void){
  if (X60QiniGuard_0_tes7o1tj31){
    return;}
  X60QiniGuard_0_tes7o1tj31 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  X60Qini_0_jud0a8e9p1();
  ErrorCode_0_sysvq0asl X60Qcode_17;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tes7o1tj31();
      if  (X60QcanRaise_2) {
        X60Qcode_17 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_17 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_17);
      string_0_sysvq0asl X60Qx_156 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      , (*e_0).d_00.Q.msg_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qx_156);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      nimStrDestroy(X60Qx_156);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7o1tj31(X60Qerr_17);}}
  X60Qexend_1: ;}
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
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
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
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iatvttu1_logcha8zn1(X60Qt_0_IAarrayAiS64ZS2_ans73xenm* x_13){
  openArray_0_Ij9i6zj_alg6wab0a result_36;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_36 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_36 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_13))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_36;}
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
