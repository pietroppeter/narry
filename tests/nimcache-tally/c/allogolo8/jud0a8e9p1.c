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
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct openArray_0_Iptmq8f_jud0a8e9p1{
  NU32* a_0;
  NI64 len_0;}
openArray_0_Iptmq8f_jud0a8e9p1;
typedef struct X60Qt_0_IAarrayAuS32ZS23_jud0a8e9p1{
  NU32 a[IL64(23)];}
X60Qt_0_IAarrayAuS32ZS23_jud0a8e9p1;
typedef struct X60Qt_0_IAarrayAuS32ZS21_jud0a8e9p1{
  NU32 a[IL64(21)];}
X60Qt_0_IAarrayAuS32ZS21_jud0a8e9p1;
typedef struct X60Qt_0_IAarrayAuS32ZS2_jud0a8e9p1{
  NU32 a[IL64(2)];}
X60Qt_0_IAarrayAuS32ZS2_jud0a8e9p1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Izimvvd1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq;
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
static inline NI64 len_6_Iql6z121_jud0a8e9p1(openArray_0_Iptmq8f_jud0a8e9p1 a_7);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_jud0a8e9p1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
static inline NI64 capInBytes_0_Ip5tpl61_ans73xenm(seq_0_Izimvvd1_ans73xenm s_54);
static inline NI64 memSizeInBytes_0_I9xmoo4_ans73xenm(NI64 size_14);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
extern void dealloc_1_sysvq0asl(void* p_28);
extern Values_0_val65rcmq1 valuesOf_0_val65rcmq1(seq_0_Izimvvd1_ans73xenm x_0, DType_0_dtyez3dct1 dtype_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm unary_0_bachjlq201(UnaryOp_0_opsouyxpu op_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binary_0_bachjlq201(BinaryOp_0_opsouyxpu op_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_3);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern string_0_sysvq0asl name_0_bachjlq201(Backend_0_dis5o5k5u1 b_0);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
seq_0_Izimvvd1_ans73xenm powers_0_jud0a8e9p1;
X60Qt_0_IAarrayAuS32ZS23_jud0a8e9p1 const places_0_jud0a8e9p1 = {
  .a = {
    ((NU32)0ull), ((NU32)8388608ull), ((NU32)872415232ull), ((NU32)1048576000ull), ((NU32)1054086093ull), ((NU32)1051816472ull), ((NU32)1056964608ull), ((NU32)1060439283ull), ((NU32)1061752795ull), ((NU32)1065353216ull), ((NU32)1068827891ull), ((NU32)1070141403ull), ((NU32)1073741824ull), ((NU32)1075479162ull), ((NU32)1078530011ull), ((NU32)1086918619ull), ((NU32)1092616192ull), ((NU32)1118925336ull), ((NU32)1118743632ull), ((NU32)1120924085ull), ((NU32)1258291200ull), ((NU32)1266679808ull), ((NU32)2139095039ull)}}
;
X60Qt_0_IAarrayAuS32ZS21_jud0a8e9p1 const odd_0_jud0a8e9p1 = {
  .a = {
    ((NU32)0ull), ((NU32)2147483648ull), ((NU32)1065353216ull), ((NU32)3212836864ull), ((NU32)1073741824ull), ((NU32)3221225472ull), ((NU32)1056964608ull), ((NU32)3204448256ull), ((NU32)1077936128ull), ((NU32)3225419776ull), ((NU32)2139095040ull), ((NU32)4286578688ull), ((NU32)2143289344ull), ((NU32)2139095039ull), ((NU32)4286578687ull), ((NU32)8388608ull), ((NU32)2155872256ull), ((NU32)1065353215ull), ((NU32)1065353217ull), ((NU32)1266679808ull), ((NU32)3414163455ull)}}
;
NB8 X60QiniGuard_0_jud0a8e9p1;
seq_0_Izimvvd1_ans73xenm powersOfTwo_0_jud0a8e9p1(void){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_0;
  {
    {
      (*(&result_0)).len_0 = IL64(0);
      (*(&result_0)).data_0 = NIM_NIL;
      returnLabelX60Qh_2: ;}}
  {
    {
      result_0 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_8: ;}}
  NF64 p_0 = 1.0;
  NI64 k_0 = IL64(0);
  if  (k_0 < IL64(149)) {
    while  (NIM_TRUE) {
      {
        p_0 = ((NF64)(p_0 / 2.0));
        k_0 = ((NI64)(k_0 + IL64(1)));}
      if (!(k_0 < IL64(149))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  k_0 = IL64(-149);
  if  (k_0 <= IL64(128)) {
    while  (NIM_TRUE) {
      {
        {
          {
            NB8 fencedX60Qh_18;
            {
              {
                fencedX60Qh_18 = NIM_FALSE;
                returnLabelX60Qh_27: ;}}
            NI64 LX60Qh_19 = (*(&result_0)).len_0;
            {
              NI64 X60QxX60Qh_20;
              {
                seq_0_Izimvvd1_ans73xenm sX60Qh_28 = (*(&result_0));
                {
                  if  ((!(sX60Qh_28.data_0 == NIM_NIL))) {
                    {
                      NI64 X60QxX60Qh_31 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_28.data_0)));
                      X60QxX60Qh_20 = X60QxX60Qh_31;}}
                  else {
                    {
                      X60QxX60Qh_20 = IL64(0);}}
                  ;
                  returnLabelX60Qh_32: ;}}
              if  ((!(X60QxX60Qh_20 < ((NI64)(((NI64)(LX60Qh_19 * sizeof(NF64))) + sizeof(NF64)))))) {
                goto X60QLX60Qh_22;}
              ;
              {
                NB8 X60QxX60Qh_21;
                {
                  {
                    NI64 X60QxX60Qh_36;
                    {
                      seq_0_Izimvvd1_ans73xenm sX60Qh_43 = (*(&result_0));
                      {
                        if  ((!(sX60Qh_43.data_0 == NIM_NIL))) {
                          {
                            NI64 X60QxX60Qh_46 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_43.data_0)));
                            X60QxX60Qh_36 = X60QxX60Qh_46;}}
                        else {
                          {
                            X60QxX60Qh_36 = IL64(0);}}
                        ;
                        returnLabelX60Qh_47: ;}}
                    NI64 oldCapX60Qh_37 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_36, sizeof(NF64)));
                    NI64 newCapX60Qh_38 = recalcCap_0_sysvq0asl(oldCapX60Qh_37, IL64(1));
                    NI64 memSizeX60Qh_39;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_50;
                        LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_38, sizeof(NF64), &X60QconstRefTempX60Qh_50);
                        memSizeX60Qh_39 = X60QconstRefTempX60Qh_50;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_52;}
                        ;
                        XC2QXB4QczX60Qh_51: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_38))) {
                          goto XC2QXB4QceX60Qh_53;}
                        ;
                        XC2QXB4QctX60Qh_52: ;
                        {
                          memSizeX60Qh_39 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_53: ;
                        returnLabelX60Qh_54: ;}}
                    void* X60QxX60Qh_40 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_0)).data_0)), memSizeX60Qh_39);
                    NF64* pX60Qh_41 = ((NF64*)X60QxX60Qh_40);
                    if  (pX60Qh_41 == NIM_NIL) {
                      oomHandler_0_sysvq0asl(memSizeX60Qh_39);
                      X60QxX60Qh_21 = NIM_FALSE;}
                    else {
                      (*(&result_0)).data_0 = pX60Qh_41;
                      X60QxX60Qh_21 = NIM_TRUE;}
                    ;
                    returnLabelX60Qh_42: ;}}
                if  (X60QxX60Qh_21) {
                  goto X60QLX60Qh_22;}
                ;}
              seqFenceExit_0_sysvq0asl(fencedX60Qh_18);}
            goto X60QLX60Qh_24;
            X60QLX60Qh_22: ;
            {
              (*(&result_0)).data_0[LX60Qh_19] = p_0;
              NI64* X60QdesugarX60Qh_23 = (&(*(&result_0)).len_0);
              (*X60QdesugarX60Qh_23) = ((NI64)((*X60QdesugarX60Qh_23) + IL64(1)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_18);}
            X60QLX60Qh_24: ;
            returnLabelX60Qh_25: ;}}
        p_0 = ((NF64)(p_0 * 2.0));
        k_0 = ((NI64)(k_0 + IL64(1)));}
      if (!(k_0 <= IL64(128))) break;}}
  ;
  XC2QXB4Qlx_3: ;
  return result_0;}
NF64 single_1_jud0a8e9p1(NU32 bits_0){
  NF64 result_2;
  NI64 e_0 = ((NI64)((NU32)(((NU32)(bits_0 >> ((NU32)23ull))) & ((NU32)255ull))));
  NF64 m_0 = ((NF64)((NI64)((NU32)(bits_0 & ((NU32)8388607ull)))));
  if  (e_0 == IL64(255)) {
    {
      result_2 = ((NF64)(1e+300 * 1e+300));
      if  ((!(m_0 == 0.0))) {
        {
          result_2 = ((NF64)(result_2 - result_2));}}
      ;}}
  else {
    {
      if  (e_0 == IL64(0)) {
        {
          NF64* X60Qx_1 = getQ_8_Icpmxdm_ans73xenm((&powers_0_jud0a8e9p1), IL64(0));
          result_2 = ((NF64)(m_0 * (*X60Qx_1)));}}
      else {
        {
          NF64* X60Qx_2 = getQ_8_Icpmxdm_ans73xenm((&powers_0_jud0a8e9p1), ((NI64)(e_0 - IL64(1))));
          result_2 = ((NF64)(((NF64)(m_0 + 8388608.0)) * (*X60Qx_2)));}}
      ;}}
  ;
  if  (((NU32)(bits_0 >> ((NU32)31ull))) == ((NU32)1ull)) {
    {
      result_2 = ((NF64)- result_2);}}
  ;
  return result_2;}
NF64 unit_0_jud0a8e9p1(NF64 y_0){
  NF64 result_3;
  NF64 X60Qx_3;
  if  (y_0 < 0.0) {
    {
      X60Qx_3 = ((NF64)- y_0);}}
  else {
    {
      X60Qx_3 = y_0;}}
  ;
  NF64 a_1 = X60Qx_3;
  NI64 lo_0 = IL64(23);
  NI64 X60Qx_4 = len_3_I9o6asf_ans73xenm(powers_0_jud0a8e9p1);
  NI64 hi_0 = ((NI64)(X60Qx_4 - IL64(1)));
  NF64* X60Qx_5 = getQ_8_Icpmxdm_ans73xenm((&powers_0_jud0a8e9p1), lo_0);
  if  (a_1 < (*X60Qx_5)) {
    {
      NF64* X60Qx_6 = getQ_8_Icpmxdm_ans73xenm((&powers_0_jud0a8e9p1), IL64(0));
      result_3 = (*X60Qx_6);
      return result_3;}}
  ;
  if  (IL64(1) < ((NI64)(hi_0 - lo_0))) {
    while  (NIM_TRUE) {
      {
        NI64 mid_0 = ((NI64)(((NI64)(lo_0 + hi_0)) / IL64(2)));
        NF64* X60Qx_7 = getQ_8_Icpmxdm_ans73xenm((&powers_0_jud0a8e9p1), mid_0);
        if  ((*X60Qx_7) <= a_1) {
          {
            lo_0 = mid_0;}}
        else {
          {
            hi_0 = mid_0;}}
        ;}
      if (!(IL64(1) < ((NI64)(hi_0 - lo_0)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NF64* X60Qx_8 = getQ_8_Icpmxdm_ans73xenm((&powers_0_jud0a8e9p1), ((NI64)(lo_0 - IL64(23))));
  result_3 = (*X60Qx_8);
  return result_3;}
seq_0_Izimvvd1_ans73xenm numbers_0_jud0a8e9p1(NU32 every_0, NI64 around_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_5;
  {
    {
      (*(&result_5)).len_0 = IL64(0);
      (*(&result_5)).data_0 = NIM_NIL;
      returnLabelX60Qh_64: ;}}
  {
    {
      result_5 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_70: ;}}
  NU32 b_1 = ((NU32)0ull);
  if  (b_1 <= ((NU32)(((NU32)4294967295ull) - every_0))) {
    while  (NIM_TRUE) {
      {
        NF64 X60Qx_9 = single_1_jud0a8e9p1(b_1);
        {
          {
            NB8 fencedX60Qh_80;
            {
              {
                fencedX60Qh_80 = NIM_FALSE;
                returnLabelX60Qh_89: ;}}
            NI64 LX60Qh_81 = (*(&result_5)).len_0;
            {
              NI64 X60QxX60Qh_82;
              {
                seq_0_Izimvvd1_ans73xenm sX60Qh_90 = (*(&result_5));
                {
                  if  ((!(sX60Qh_90.data_0 == NIM_NIL))) {
                    {
                      NI64 X60QxX60Qh_93 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_90.data_0)));
                      X60QxX60Qh_82 = X60QxX60Qh_93;}}
                  else {
                    {
                      X60QxX60Qh_82 = IL64(0);}}
                  ;
                  returnLabelX60Qh_94: ;}}
              if  ((!(X60QxX60Qh_82 < ((NI64)(((NI64)(LX60Qh_81 * sizeof(NF64))) + sizeof(NF64)))))) {
                goto X60QLX60Qh_84;}
              ;
              {
                NB8 X60QxX60Qh_83;
                {
                  {
                    NI64 X60QxX60Qh_98;
                    {
                      seq_0_Izimvvd1_ans73xenm sX60Qh_105 = (*(&result_5));
                      {
                        if  ((!(sX60Qh_105.data_0 == NIM_NIL))) {
                          {
                            NI64 X60QxX60Qh_108 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_105.data_0)));
                            X60QxX60Qh_98 = X60QxX60Qh_108;}}
                        else {
                          {
                            X60QxX60Qh_98 = IL64(0);}}
                        ;
                        returnLabelX60Qh_109: ;}}
                    NI64 oldCapX60Qh_99 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_98, sizeof(NF64)));
                    NI64 newCapX60Qh_100 = recalcCap_0_sysvq0asl(oldCapX60Qh_99, IL64(1));
                    NI64 memSizeX60Qh_101;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_112;
                        LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_100, sizeof(NF64), &X60QconstRefTempX60Qh_112);
                        memSizeX60Qh_101 = X60QconstRefTempX60Qh_112;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_114;}
                        ;
                        XC2QXB4QczX60Qh_113: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_100))) {
                          goto XC2QXB4QceX60Qh_115;}
                        ;
                        XC2QXB4QctX60Qh_114: ;
                        {
                          memSizeX60Qh_101 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_115: ;
                        returnLabelX60Qh_116: ;}}
                    void* X60QxX60Qh_102 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_5)).data_0)), memSizeX60Qh_101);
                    NF64* pX60Qh_103 = ((NF64*)X60QxX60Qh_102);
                    if  (pX60Qh_103 == NIM_NIL) {
                      oomHandler_0_sysvq0asl(memSizeX60Qh_101);
                      X60QxX60Qh_83 = NIM_FALSE;}
                    else {
                      (*(&result_5)).data_0 = pX60Qh_103;
                      X60QxX60Qh_83 = NIM_TRUE;}
                    ;
                    returnLabelX60Qh_104: ;}}
                if  (X60QxX60Qh_83) {
                  goto X60QLX60Qh_84;}
                ;}
              seqFenceExit_0_sysvq0asl(fencedX60Qh_80);}
            goto X60QLX60Qh_86;
            X60QLX60Qh_84: ;
            {
              (*(&result_5)).data_0[LX60Qh_81] = X60Qx_9;
              NI64* X60QdesugarX60Qh_85 = (&(*(&result_5)).len_0);
              (*X60QdesugarX60Qh_85) = ((NI64)((*X60QdesugarX60Qh_85) + IL64(1)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_80);}
            X60QLX60Qh_86: ;
            returnLabelX60Qh_87: ;}}
        b_1 = ((NU32)(b_1 + every_0));}
      if (!(b_1 <= ((NU32)(((NU32)4294967295ull) - every_0)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  openArray_0_Iptmq8f_jud0a8e9p1 X60Qx_10;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(22))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_10 = (openArray_0_Iptmq8f_jud0a8e9p1){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_10 = (openArray_0_Iptmq8f_jud0a8e9p1){
            .a_0 = ((NU32*)(&(*(&places_0_jud0a8e9p1)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(22))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_119: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = X60Qx_10.len_0;
        returnLabelX60Qh_122: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NU32* X60Qii_2;
          {
            {
              X60Qii_2 = (&X60Qx_10.a_0[X60Qii_0]);
              returnLabelX60Qh_126: ;}}
          {
            NI64 X60Qii_4 = ((NI64)- around_0);
            if  (X60Qii_4 <= around_0) {
              while  (NIM_TRUE) {
                {
                  NI64 X60Qii_5 = ((NI64)(((NI64)(*X60Qii_2)) + X60Qii_4));
                  if  (IL64(0) <= X60Qii_5) {
                    {
                      NF64 X60Qii_6 = single_1_jud0a8e9p1(((NU32)X60Qii_5));
                      {
                        {
                          NB8 fencedX60Qh_129;
                          {
                            {
                              fencedX60Qh_129 = NIM_FALSE;
                              returnLabelX60Qh_138: ;}}
                          NI64 LX60Qh_130 = (*(&result_5)).len_0;
                          {
                            NI64 X60QxX60Qh_131;
                            {
                              seq_0_Izimvvd1_ans73xenm sX60Qh_139 = (*(&result_5));
                              {
                                if  ((!(sX60Qh_139.data_0 == NIM_NIL))) {
                                  {
                                    NI64 X60QxX60Qh_142 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_139.data_0)));
                                    X60QxX60Qh_131 = X60QxX60Qh_142;}}
                                else {
                                  {
                                    X60QxX60Qh_131 = IL64(0);}}
                                ;
                                returnLabelX60Qh_143: ;}}
                            if  ((!(X60QxX60Qh_131 < ((NI64)(((NI64)(LX60Qh_130 * sizeof(NF64))) + sizeof(NF64)))))) {
                              goto X60QLX60Qh_133;}
                            ;
                            {
                              NB8 X60QxX60Qh_132;
                              {
                                {
                                  NI64 X60QxX60Qh_147 = capInBytes_0_Ip5tpl61_ans73xenm((*(&result_5)));
                                  NI64 oldCapX60Qh_148 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_147, sizeof(NF64)));
                                  NI64 newCapX60Qh_149 = recalcCap_0_sysvq0asl(oldCapX60Qh_148, IL64(1));
                                  NI64 memSizeX60Qh_150 = memSizeInBytes_0_I9xmoo4_ans73xenm(newCapX60Qh_149);
                                  void* X60QxX60Qh_151 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_5)).data_0)), memSizeX60Qh_150);
                                  NF64* pX60Qh_152 = ((NF64*)X60QxX60Qh_151);
                                  if  (pX60Qh_152 == NIM_NIL) {
                                    oomHandler_0_sysvq0asl(memSizeX60Qh_150);
                                    X60QxX60Qh_132 = NIM_FALSE;}
                                  else {
                                    (*(&result_5)).data_0 = pX60Qh_152;
                                    X60QxX60Qh_132 = NIM_TRUE;}
                                  ;
                                  returnLabelX60Qh_153: ;}}
                              if  (X60QxX60Qh_132) {
                                goto X60QLX60Qh_133;}
                              ;}
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_129);}
                          goto X60QLX60Qh_135;
                          X60QLX60Qh_133: ;
                          {
                            (*(&result_5)).data_0[LX60Qh_130] = X60Qii_6;
                            NI64* X60QdesugarX60Qh_134 = (&(*(&result_5)).len_0);
                            (*X60QdesugarX60Qh_134) = ((NI64)((*X60QdesugarX60Qh_134) + IL64(1)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_129);}
                          X60QLX60Qh_135: ;
                          returnLabelX60Qh_136: ;}}
                      NF64 X60Qii_7 = single_1_jud0a8e9p1(((NU32)X60Qii_5));
                      add_0_Irfqsxp_con0ljxz8((&result_5), ((NF64)- X60Qii_7));}}
                  ;
                  X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
                if (!(X60Qii_4 <= around_0)) break;}}
            ;
            X60Qii_8: ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Iql6z121_jud0a8e9p1(X60Qx_10);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_3: ;
  return result_5;}
void couples_0_jud0a8e9p1(NI64 n_0, seq_0_Izimvvd1_ans73xenm* a_0, seq_0_Izimvvd1_ans73xenm* b_0){
  seq_0_Izimvvd1_ans73xenm X60Qx_13;
  {
    {
      X60Qx_13 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_159: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_167 = (*a_0);
    {
      if  ((!(sX60Qh_167.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_168 = IL64(0);
          XC2QXB4QlxX60Qh_169: ;
          NB8 fencedX60Qh_170;
          {
            {
              fencedX60Qh_170 = NIM_FALSE;
              returnLabelX60Qh_173: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_167.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_170);}}
      ;
      returnLabelX60Qh_171: ;}}
  (*a_0) = X60Qx_13;
  seq_0_Izimvvd1_ans73xenm X60Qx_14;
  {
    {
      X60Qx_14 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_179: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_187 = (*b_0);
    {
      if  ((!(sX60Qh_187.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_188 = IL64(0);
          XC2QXB4QlxX60Qh_189: ;
          NB8 fencedX60Qh_190;
          {
            {
              fencedX60Qh_190 = NIM_FALSE;
              returnLabelX60Qh_193: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_187.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_190);}}
      ;
      returnLabelX60Qh_191: ;}}
  (*b_0) = X60Qx_14;
  openArray_0_Iptmq8f_jud0a8e9p1 X60Qx_15;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(20))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_15 = (openArray_0_Iptmq8f_jud0a8e9p1){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_15 = (openArray_0_Iptmq8f_jud0a8e9p1){
            .a_0 = ((NU32*)(&(*(&odd_0_jud0a8e9p1)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(20))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_196: ;}}
  {
    NI64 X60Qii_9 = IL64(0);
    NI64 X60Qii_10;
    {
      {
        X60Qii_10 = X60Qx_15.len_0;
        returnLabelX60Qh_199: ;}}
    if  (X60Qii_9 < X60Qii_10) {
      while  (NIM_TRUE) {
        {
          NU32* X60Qii_11;
          {
            {
              X60Qii_11 = (&X60Qx_15.a_0[X60Qii_9]);
              returnLabelX60Qh_203: ;}}
          {
            openArray_0_Iptmq8f_jud0a8e9p1 X60Qii_13;
            {
              {
                if  (((NI64)(((NI64)(((NI64)((NI64)IL64(20))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
                  {
                    X60Qii_13 = (openArray_0_Iptmq8f_jud0a8e9p1){
                      .a_0 = NIM_NIL, .len_0 = IL64(0)}
                    ;}}
                else {
                  {
                    X60Qii_13 = (openArray_0_Iptmq8f_jud0a8e9p1){
                      .a_0 = ((NU32*)(&(*(&odd_0_jud0a8e9p1)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(20))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
                    ;}}
                ;
                returnLabelX60Qh_206: ;}}
            {
              NI64 X60Qii_18 = IL64(0);
              NI64 X60Qii_19;
              {
                {
                  X60Qii_19 = X60Qii_13.len_0;
                  returnLabelX60Qh_209: ;}}
              if  (X60Qii_18 < X60Qii_19) {
                while  (NIM_TRUE) {
                  {
                    NU32* X60Qii_20;
                    {
                      {
                        X60Qii_20 = (&X60Qii_13.a_0[X60Qii_18]);
                        returnLabelX60Qh_213: ;}}
                    {
                      NF64 X60Qii_22 = single_1_jud0a8e9p1((*X60Qii_11));
                      {
                        {
                          NB8 fencedX60Qh_216;
                          {
                            {
                              fencedX60Qh_216 = NIM_FALSE;
                              returnLabelX60Qh_225: ;}}
                          NI64 LX60Qh_217 = (*a_0).len_0;
                          {
                            NI64 X60QxX60Qh_218;
                            {
                              seq_0_Izimvvd1_ans73xenm sX60Qh_226 = (*a_0);
                              {
                                if  ((!(sX60Qh_226.data_0 == NIM_NIL))) {
                                  {
                                    NI64 X60QxX60Qh_229 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_226.data_0)));
                                    X60QxX60Qh_218 = X60QxX60Qh_229;}}
                                else {
                                  {
                                    X60QxX60Qh_218 = IL64(0);}}
                                ;
                                returnLabelX60Qh_230: ;}}
                            if  ((!(X60QxX60Qh_218 < ((NI64)(((NI64)(LX60Qh_217 * sizeof(NF64))) + sizeof(NF64)))))) {
                              goto X60QLX60Qh_220;}
                            ;
                            {
                              NB8 X60QxX60Qh_219;
                              {
                                {
                                  NI64 X60QxX60Qh_234 = capInBytes_0_Ip5tpl61_ans73xenm((*a_0));
                                  NI64 oldCapX60Qh_235 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_234, sizeof(NF64)));
                                  NI64 newCapX60Qh_236 = recalcCap_0_sysvq0asl(oldCapX60Qh_235, IL64(1));
                                  NI64 memSizeX60Qh_237 = memSizeInBytes_0_I9xmoo4_ans73xenm(newCapX60Qh_236);
                                  void* X60QxX60Qh_238 = realloc_1_sysvq0asl(((void*)((void*)(*a_0).data_0)), memSizeX60Qh_237);
                                  NF64* pX60Qh_239 = ((NF64*)X60QxX60Qh_238);
                                  if  (pX60Qh_239 == NIM_NIL) {
                                    oomHandler_0_sysvq0asl(memSizeX60Qh_237);
                                    X60QxX60Qh_219 = NIM_FALSE;}
                                  else {
                                    (*a_0).data_0 = pX60Qh_239;
                                    X60QxX60Qh_219 = NIM_TRUE;}
                                  ;
                                  returnLabelX60Qh_240: ;}}
                              if  (X60QxX60Qh_219) {
                                goto X60QLX60Qh_220;}
                              ;}
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_216);}
                          goto X60QLX60Qh_222;
                          X60QLX60Qh_220: ;
                          {
                            (*a_0).data_0[LX60Qh_217] = X60Qii_22;
                            NI64* X60QdesugarX60Qh_221 = (&(*a_0).len_0);
                            (*X60QdesugarX60Qh_221) = ((NI64)((*X60QdesugarX60Qh_221) + IL64(1)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_216);}
                          X60QLX60Qh_222: ;
                          returnLabelX60Qh_223: ;}}
                      NF64 X60Qii_23 = single_1_jud0a8e9p1((*X60Qii_20));
                      add_0_Irfqsxp_con0ljxz8(b_0, X60Qii_23);}
                    X60Qii_18 = ((NI64)(X60Qii_18 + IL64(1)));}
                  {
                    {
                      X60Qii_19 = X60Qii_13.len_0;
                      returnLabelX60Qh_243: ;}}
                  if (!(X60Qii_18 < X60Qii_19)) break;}}
              ;
              X60Qii_21: ;}
            X60Qii_17: ;}
          X60Qii_9 = ((NI64)(X60Qii_9 + IL64(1)));}
        {
          {
            X60Qii_10 = X60Qx_15.len_0;
            returnLabelX60Qh_246: ;}}
        if (!(X60Qii_9 < X60Qii_10)) break;}}
    ;
    X60Qii_12: ;}
  XC2QXB4Qlx_1: ;
  NU32 s_3 = ((NU32)2463534242ull);
  NI64 k_2 = IL64(0);
  NI64 X60Qx_19 = len_3_I9o6asf_ans73xenm((*a_0));
  if  (X60Qx_19 < n_0) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IAarrayAuS32ZS2_jud0a8e9p1 w_0 = (X60Qt_0_IAarrayAuS32ZS2_jud0a8e9p1){
          .a = {
            ((NU32)0ull), ((NU32)0ull)}}
        ;
        {
          NI64 X60Qlf_9 = IL64(0);
          NI64 X60Qlf_10 = IL64(1);
          NI64 X60Qii_24 = X60Qlf_9;
          if  (X60Qii_24 <= X60Qlf_10) {
            while  (NIM_TRUE) {
              {
                {
                  s_3 = ((NU32)(s_3 ^ ((NU32)(s_3 << ((NU32)13ull)))));
                  s_3 = ((NU32)(s_3 ^ ((NU32)(s_3 >> ((NU32)17ull)))));
                  s_3 = ((NU32)(s_3 ^ ((NU32)(s_3 << ((NU32)5ull)))));
                  w_0.a[((NI)X60Qii_24)] = s_3;}
                X60Qii_24 = ((NI64)(X60Qii_24 + IL64(1)));}
              if (!(X60Qii_24 <= X60Qlf_10)) break;}}
          ;
          X60Qii_25: ;}
        XC2QXB4Qlx_7: ;
        switch (((NI64)(k_2 % IL64(4)))){
          case IL64(0):
          {
            {
              }}
          break;
          case IL64(1):
          case IL64(2):
          {
            {
              {
                NI64 X60Qlf_12 = IL64(0);
                NI64 X60Qlf_13 = IL64(1);
                NI64 X60Qii_26 = X60Qlf_12;
                if  (X60Qii_26 <= X60Qlf_13) {
                  while  (NIM_TRUE) {
                    {
                      {
                        w_0.a[((NI)X60Qii_26)] = ((NU32)(((NU32)(w_0.a[((NI)X60Qii_26)] & ((NU32)2155872255ull))) | ((NU32)(((NU32)(((NU32)123ull) + ((NU32)(((NU32)(w_0.a[((NI)X60Qii_26)] >> ((NU32)23ull))) & ((NU32)7ull))))) << ((NU32)23ull)))));}
                      X60Qii_26 = ((NI64)(X60Qii_26 + IL64(1)));}
                    if (!(X60Qii_26 <= X60Qlf_13)) break;}}
                ;
                X60Qii_27: ;}
              XC2QXB4Qlx_9: ;}}
          break;
          default:
          {
            {
              }}
          break;}
        if  (((NI64)(k_2 % IL64(4))) == IL64(3)) {
          {
            add_0_Irfqsxp_con0ljxz8(a_0, ((NF64)(((NF64)((NI64)(((NI64)((NU32)(w_0.a[IL64(0)] % ((NU32)2001ull)))) - IL64(1000)))) / 2.0)));
            add_0_Irfqsxp_con0ljxz8(b_0, ((NF64)(((NF64)((NI64)(((NI64)((NU32)(w_0.a[IL64(1)] % ((NU32)41ull)))) - IL64(20)))) / 2.0)));}}
        else {
          {
            NF64 X60Qx_20 = single_1_jud0a8e9p1(w_0.a[IL64(0)]);
            add_0_Irfqsxp_con0ljxz8(a_0, X60Qx_20);
            NF64 X60Qx_21 = single_1_jud0a8e9p1(w_0.a[IL64(1)]);
            add_0_Irfqsxp_con0ljxz8(b_0, X60Qx_21);}}
        ;
        k_2 = ((NI64)(k_2 + IL64(1)));}
      X60Qx_19 = len_3_I9o6asf_ans73xenm((*a_0));
      if (!(X60Qx_19 < n_0)) break;}}
  ;
  XC2QXB4Qlx_5: ;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm column_0_jud0a8e9p1(seq_0_Izimvvd1_ans73xenm x_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_9;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1((&result_9));
  result_9.fld_0 = IL64(0);
  Values_0_val65rcmq1 X60Qx_22 = valuesOf_0_val65rcmq1(x_0, IL64(10));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = asarray_0_bachjlq201((&X60Qx_22), IL64(0));
  if  (X60QcanRaise_0.fld_0) {
    result_9.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60QcanRaise_0);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_22));
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&result_9.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1((*X60Qlhs_0));
  (*X60Qlhs_0) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60QcanRaise_0);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_22));
  exc_0_sysvq0asl = X60QexitExc_1;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq right_0_jud0a8e9p1(UnaryOp_0_opsouyxpu op_0, seq_0_Izimvvd1_ans73xenm x_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq result_10;
  {
    {
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_249 = (&(*(&result_10)).fld_1);
        {
          (*sX60Qh_249).len_0 = IL64(0);
          (*sX60Qh_249).data_0 = NIM_NIL;
          returnLabelX60Qh_250: ;}}
      returnLabelX60Qh_248: ;}}
  result_10.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_23 = column_0_jud0a8e9p1(x_1);
  if  (X60Qx_23.fld_0) {
    result_10.fld_0 = X60Qx_23.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_253 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_253) {
              NB8 X60QxX60Qh_254 = arcDec_0_sysvq0asl((&(*destX60Qh_253).r_00));
              if  (X60QxX60Qh_254) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_253).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_253);}
              ;}
            ;
            returnLabelX60Qh_255: ;}}
        returnLabelX60Qh_252: ;}}
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = unary_0_bachjlq201(op_0, X60Qx_23.fld_1);
  if  (X60Qx_24.fld_0) {
    result_10.fld_0 = X60Qx_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_258 = X60Qx_24.fld_1;
          {
            if  (destX60Qh_258) {
              NB8 X60QxX60Qh_259 = arcDec_0_sysvq0asl((&(*destX60Qh_258).r_00));
              if  (X60QxX60Qh_259) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_258).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_258);}
              ;}
            ;
            returnLabelX60Qh_260: ;}}
        returnLabelX60Qh_257: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_263 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_263) {
              NB8 X60QxX60Qh_264 = arcDec_0_sysvq0asl((&(*destX60Qh_263).r_00));
              if  (X60QxX60Qh_264) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_263).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_263);}
              ;}
            ;
            returnLabelX60Qh_265: ;}}
        returnLabelX60Qh_262: ;}}
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = astype_0_bachjlq201(X60Qx_24.fld_1, IL64(10), NIM_TRUE);
  if  (X60Qx_25.fld_0) {
    result_10.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_268 = X60Qx_25.fld_1;
          {
            if  (destX60Qh_268) {
              NB8 X60QxX60Qh_269 = arcDec_0_sysvq0asl((&(*destX60Qh_268).r_00));
              if  (X60QxX60Qh_269) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_268).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_268);}
              ;}
            ;
            returnLabelX60Qh_270: ;}}
        returnLabelX60Qh_267: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_273 = X60Qx_24.fld_1;
          {
            if  (destX60Qh_273) {
              NB8 X60QxX60Qh_274 = arcDec_0_sysvq0asl((&(*destX60Qh_273).r_00));
              if  (X60QxX60Qh_274) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_273).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_273);}
              ;}
            ;
            returnLabelX60Qh_275: ;}}
        returnLabelX60Qh_272: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_278 = X60Qx_23.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_26 = values_1_bachjlq201(X60Qx_25.fld_1);
  if  (X60Qx_26.fld_0) {
    result_10.fld_0 = X60Qx_26.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_26)).fld_1));
        returnLabelX60Qh_282: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_285 = X60Qx_25.fld_1;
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
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_290 = X60Qx_24.fld_1;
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
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_295 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_295) {
              NB8 X60QxX60Qh_296 = arcDec_0_sysvq0asl((&(*destX60Qh_295).r_00));
              if  (X60QxX60Qh_296) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_295).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_295);}
              ;}
            ;
            returnLabelX60Qh_297: ;}}
        returnLabelX60Qh_294: ;}}
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_10;}
  ;
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_1 = (&result_10.fld_1);
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_298 = (*X60Qlhs_1);
    {
      if  ((!(sX60Qh_298.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_299 = IL64(0);
          XC2QXB4QlxX60Qh_300: ;
          NB8 fencedX60Qh_301;
          {
            {
              fencedX60Qh_301 = NIM_FALSE;
              returnLabelX60Qh_304: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_298.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_301);}}
      ;
      returnLabelX60Qh_302: ;}}
  (*X60Qlhs_1) = X60Qx_26.fld_1.f_0;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_305 = (&X60Qx_26.fld_1.f_0);
    {
      (*sX60Qh_305).len_0 = IL64(0);
      (*sX60Qh_305).data_0 = NIM_NIL;
      returnLabelX60Qh_306: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_26)).fld_1));
      returnLabelX60Qh_308: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_311 = X60Qx_25.fld_1;
        {
          if  (destX60Qh_311) {
            NB8 X60QxX60Qh_312 = arcDec_0_sysvq0asl((&(*destX60Qh_311).r_00));
            if  (X60QxX60Qh_312) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_311).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_311);}
            ;}
          ;
          returnLabelX60Qh_313: ;}}
      returnLabelX60Qh_310: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_316 = X60Qx_24.fld_1;
        {
          if  (destX60Qh_316) {
            NB8 X60QxX60Qh_317 = arcDec_0_sysvq0asl((&(*destX60Qh_316).r_00));
            if  (X60QxX60Qh_317) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_316).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_316);}
            ;}
          ;
          returnLabelX60Qh_318: ;}}
      returnLabelX60Qh_315: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_321 = X60Qx_23.fld_1;
        {
          if  (destX60Qh_321) {
            NB8 X60QxX60Qh_322 = arcDec_0_sysvq0asl((&(*destX60Qh_321).r_00));
            if  (X60QxX60Qh_322) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_321).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_321);}
            ;}
          ;
          returnLabelX60Qh_323: ;}}
      returnLabelX60Qh_320: ;}}
  exc_0_sysvq0asl = X60QexitExc_6;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq right_1_jud0a8e9p1(BinaryOp_0_opsouyxpu op_1, seq_0_Izimvvd1_ans73xenm x_2, seq_0_Izimvvd1_ans73xenm y_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq result_11;
  {
    {
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_326 = (&(*(&result_11)).fld_1);
        {
          (*sX60Qh_326).len_0 = IL64(0);
          (*sX60Qh_326).data_0 = NIM_NIL;
          returnLabelX60Qh_327: ;}}
      returnLabelX60Qh_325: ;}}
  result_11.fld_0 = IL64(0);
  if  (op_1 == IL64(19)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_27 = column_0_jud0a8e9p1(x_2);
      if  (X60Qx_27.fld_0) {
        result_11.fld_0 = X60Qx_27.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_330 = X60Qx_27.fld_1;
              {
                if  (destX60Qh_330) {
                  NB8 X60QxX60Qh_331 = arcDec_0_sysvq0asl((&(*destX60Qh_330).r_00));
                  if  (X60QxX60Qh_331) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_330).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_330);}
                  ;}
                ;
                returnLabelX60Qh_332: ;}}
            returnLabelX60Qh_329: ;}}
        exc_0_sysvq0asl = X60QexitExc_7;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = astype_0_bachjlq201(X60Qx_27.fld_1, IL64(9), NIM_TRUE);
      if  (X60Qx_28.fld_0) {
        result_11.fld_0 = X60Qx_28.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_335 = X60Qx_28.fld_1;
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
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_340 = X60Qx_27.fld_1;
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
        exc_0_sysvq0asl = X60QexitExc_8;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_29 = column_0_jud0a8e9p1(y_1);
      if  (X60Qx_29.fld_0) {
        result_11.fld_0 = X60Qx_29.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_345 = X60Qx_29.fld_1;
              {
                if  (destX60Qh_345) {
                  NB8 X60QxX60Qh_346 = arcDec_0_sysvq0asl((&(*destX60Qh_345).r_00));
                  if  (X60QxX60Qh_346) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_345).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_345);}
                  ;}
                ;
                returnLabelX60Qh_347: ;}}
            returnLabelX60Qh_344: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_350 = X60Qx_28.fld_1;
              {
                if  (destX60Qh_350) {
                  NB8 X60QxX60Qh_351 = arcDec_0_sysvq0asl((&(*destX60Qh_350).r_00));
                  if  (X60QxX60Qh_351) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_350).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_350);}
                  ;}
                ;
                returnLabelX60Qh_352: ;}}
            returnLabelX60Qh_349: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_355 = X60Qx_27.fld_1;
              {
                if  (destX60Qh_355) {
                  NB8 X60QxX60Qh_356 = arcDec_0_sysvq0asl((&(*destX60Qh_355).r_00));
                  if  (X60QxX60Qh_356) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_355).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_355);}
                  ;}
                ;
                returnLabelX60Qh_357: ;}}
            returnLabelX60Qh_354: ;}}
        exc_0_sysvq0asl = X60QexitExc_9;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = astype_0_bachjlq201(X60Qx_29.fld_1, IL64(9), NIM_TRUE);
      if  (X60Qx_30.fld_0) {
        result_11.fld_0 = X60Qx_30.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_360 = X60Qx_30.fld_1;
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
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_365 = X60Qx_29.fld_1;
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
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_370 = X60Qx_28.fld_1;
              {
                if  (destX60Qh_370) {
                  NB8 X60QxX60Qh_371 = arcDec_0_sysvq0asl((&(*destX60Qh_370).r_00));
                  if  (X60QxX60Qh_371) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_370).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_370);}
                  ;}
                ;
                returnLabelX60Qh_372: ;}}
            returnLabelX60Qh_369: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_375 = X60Qx_27.fld_1;
              {
                if  (destX60Qh_375) {
                  NB8 X60QxX60Qh_376 = arcDec_0_sysvq0asl((&(*destX60Qh_375).r_00));
                  if  (X60QxX60Qh_376) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_375).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_375);}
                  ;}
                ;
                returnLabelX60Qh_377: ;}}
            returnLabelX60Qh_374: ;}}
        exc_0_sysvq0asl = X60QexitExc_10;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = binary_0_bachjlq201(op_1, X60Qx_28.fld_1, X60Qx_30.fld_1);
      if  (X60Qx_31.fld_0) {
        result_11.fld_0 = X60Qx_31.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_380 = X60Qx_31.fld_1;
              {
                if  (destX60Qh_380) {
                  NB8 X60QxX60Qh_381 = arcDec_0_sysvq0asl((&(*destX60Qh_380).r_00));
                  if  (X60QxX60Qh_381) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_380).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_380);}
                  ;}
                ;
                returnLabelX60Qh_382: ;}}
            returnLabelX60Qh_379: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_385 = X60Qx_30.fld_1;
              {
                if  (destX60Qh_385) {
                  NB8 X60QxX60Qh_386 = arcDec_0_sysvq0asl((&(*destX60Qh_385).r_00));
                  if  (X60QxX60Qh_386) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_385).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_385);}
                  ;}
                ;
                returnLabelX60Qh_387: ;}}
            returnLabelX60Qh_384: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_390 = X60Qx_29.fld_1;
              {
                if  (destX60Qh_390) {
                  NB8 X60QxX60Qh_391 = arcDec_0_sysvq0asl((&(*destX60Qh_390).r_00));
                  if  (X60QxX60Qh_391) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_390).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_390);}
                  ;}
                ;
                returnLabelX60Qh_392: ;}}
            returnLabelX60Qh_389: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_395 = X60Qx_28.fld_1;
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
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_400 = X60Qx_27.fld_1;
              {
                if  (destX60Qh_400) {
                  NB8 X60QxX60Qh_401 = arcDec_0_sysvq0asl((&(*destX60Qh_400).r_00));
                  if  (X60QxX60Qh_401) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_400).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_400);}
                  ;}
                ;
                returnLabelX60Qh_402: ;}}
            returnLabelX60Qh_399: ;}}
        exc_0_sysvq0asl = X60QexitExc_11;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_32 = astype_0_bachjlq201(X60Qx_31.fld_1, IL64(10), NIM_TRUE);
      if  (X60Qx_32.fld_0) {
        result_11.fld_0 = X60Qx_32.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_405 = X60Qx_32.fld_1;
              {
                if  (destX60Qh_405) {
                  NB8 X60QxX60Qh_406 = arcDec_0_sysvq0asl((&(*destX60Qh_405).r_00));
                  if  (X60QxX60Qh_406) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_405).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_405);}
                  ;}
                ;
                returnLabelX60Qh_407: ;}}
            returnLabelX60Qh_404: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_410 = X60Qx_31.fld_1;
              {
                if  (destX60Qh_410) {
                  NB8 X60QxX60Qh_411 = arcDec_0_sysvq0asl((&(*destX60Qh_410).r_00));
                  if  (X60QxX60Qh_411) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_410).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_410);}
                  ;}
                ;
                returnLabelX60Qh_412: ;}}
            returnLabelX60Qh_409: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_415 = X60Qx_30.fld_1;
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
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_420 = X60Qx_29.fld_1;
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
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_425 = X60Qx_28.fld_1;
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
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_430 = X60Qx_27.fld_1;
              {
                if  (destX60Qh_430) {
                  NB8 X60QxX60Qh_431 = arcDec_0_sysvq0asl((&(*destX60Qh_430).r_00));
                  if  (X60QxX60Qh_431) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_430).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_430);}
                  ;}
                ;
                returnLabelX60Qh_432: ;}}
            returnLabelX60Qh_429: ;}}
        exc_0_sysvq0asl = X60QexitExc_12;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_33 = values_1_bachjlq201(X60Qx_32.fld_1);
      if  (X60Qx_33.fld_0) {
        result_11.fld_0 = X60Qx_33.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_33)).fld_1));
            returnLabelX60Qh_434: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_437 = X60Qx_32.fld_1;
              {
                if  (destX60Qh_437) {
                  NB8 X60QxX60Qh_438 = arcDec_0_sysvq0asl((&(*destX60Qh_437).r_00));
                  if  (X60QxX60Qh_438) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_437).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_437);}
                  ;}
                ;
                returnLabelX60Qh_439: ;}}
            returnLabelX60Qh_436: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_442 = X60Qx_31.fld_1;
              {
                if  (destX60Qh_442) {
                  NB8 X60QxX60Qh_443 = arcDec_0_sysvq0asl((&(*destX60Qh_442).r_00));
                  if  (X60QxX60Qh_443) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_442).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_442);}
                  ;}
                ;
                returnLabelX60Qh_444: ;}}
            returnLabelX60Qh_441: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_447 = X60Qx_30.fld_1;
              {
                if  (destX60Qh_447) {
                  NB8 X60QxX60Qh_448 = arcDec_0_sysvq0asl((&(*destX60Qh_447).r_00));
                  if  (X60QxX60Qh_448) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_447).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_447);}
                  ;}
                ;
                returnLabelX60Qh_449: ;}}
            returnLabelX60Qh_446: ;}}
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_29);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_28);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_27);
        exc_0_sysvq0asl = X60QexitExc_13;
        return result_11;}
      ;
      seq_0_Izimvvd1_ans73xenm* X60Qlhs_2 = (&result_11.fld_1);
      eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_2));
      (*X60Qlhs_2) = X60Qx_33.fld_1.f_0;
      eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_33.fld_1.f_0));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_jud0a8e9p1((&X60Qx_33));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_32);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_31);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_30);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_29);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_28);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_27);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_34 = column_0_jud0a8e9p1(x_2);
      if  (X60Qx_34.fld_0) {
        result_11.fld_0 = X60Qx_34.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_34);
        exc_0_sysvq0asl = X60QexitExc_14;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_35 = column_0_jud0a8e9p1(y_1);
      if  (X60Qx_35.fld_0) {
        result_11.fld_0 = X60Qx_35.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_35);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_34);
        exc_0_sysvq0asl = X60QexitExc_15;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_36 = binary_0_bachjlq201(op_1, X60Qx_34.fld_1, X60Qx_35.fld_1);
      if  (X60Qx_36.fld_0) {
        result_11.fld_0 = X60Qx_36.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_35);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_34);
        exc_0_sysvq0asl = X60QexitExc_16;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_37 = astype_0_bachjlq201(X60Qx_36.fld_1, IL64(10), NIM_TRUE);
      if  (X60Qx_37.fld_0) {
        result_11.fld_0 = X60Qx_37.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_35);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_34);
        exc_0_sysvq0asl = X60QexitExc_17;
        return result_11;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_38 = values_1_bachjlq201(X60Qx_37.fld_1);
      if  (X60Qx_38.fld_0) {
        result_11.fld_0 = X60Qx_38.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_jud0a8e9p1((&X60Qx_38));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_35);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_34);
        exc_0_sysvq0asl = X60QexitExc_18;
        return result_11;}
      ;
      seq_0_Izimvvd1_ans73xenm* X60Qlhs_3 = (&result_11.fld_1);
      eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_3));
      (*X60Qlhs_3) = X60Qx_38.fld_1.f_0;
      eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_38.fld_1.f_0));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_jud0a8e9p1((&X60Qx_38));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_37);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_36);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_35);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qx_34);}}
  ;
  return result_11;}
Judgement_0_jud0a8e9p1 newJudgement_0_jud0a8e9p1(void){
  Judgement_0_jud0a8e9p1 result_12;
  result_12 = (Judgement_0_jud0a8e9p1){
    .worst_0 = 0.0, .at_0 = 0.0, .atToo_0 = 0.0, .everyday_0 = 0.0, .total_0 = 0.0, .judged_0 = IL64(0), .odd_0 = IL64(0), .oddWrong_0 = IL64(0), .oddAt_0 = 0.0, .oddAtToo_0 = 0.0, .oddGot_0 = 0.0, .tiny_0 = IL64(0), .tinyLost_0 = IL64(0), .zeros_0 = IL64(0), .zerosWrong_0 = IL64(0)}
  ;
  return result_12;}
NB8 isNan_0_jud0a8e9p1(NF64 x_3){
  NB8 result_13;
  result_13 = (!(x_3 == x_3));
  return result_13;}
NB8 isMinus_0_jud0a8e9p1(NF64 x_4){
  NB8 result_14;
  NB8 X60Qx_39;
  if  (x_4 == 0.0) {
    {
      X60Qx_39 = (((NF64)(1.0 / x_4)) < 0.0);}}
  else {
    {
      X60Qx_39 = (x_4 < 0.0);}}
  ;
  result_14 = X60Qx_39;
  return result_14;}
NB8 isEveryday_0_jud0a8e9p1(NF64 x_6){
  NB8 result_16;
  NB8 X60Qx_45;
  if  ((!(0.001 <= x_6))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(x_6 <= 100.0))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_45 = NIM_TRUE;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    NB8 X60Qx_46;
    if  (x_6 <= -0.001) {
      {
        X60Qx_46 = (-100.0 <= x_6);}}
    else {
      {
        X60Qx_46 = NIM_FALSE;}}
    ;
    X60Qx_45 = X60Qx_46;}
  XC2QXB4Qce_2: ;
  result_16 = X60Qx_45;
  return result_16;}
void judge_0_jud0a8e9p1(Judgement_0_jud0a8e9p1* j_0, NF64 got_0, NF64 want_0, NF64 x_7, NF64 y_2, NB8 loose_0){
  NI64 X60Qx_47;
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_466 = powers_0_jud0a8e9p1;
    {
      X60Qx_47 = sX60Qh_466.len_0;
      returnLabelX60Qh_468: ;}}
  NF64* X60Qx_48;
  {
    NI64 iX60Qh_470 = ((NI64)(X60Qx_47 - IL64(1)));
    {
      if  ((!(iX60Qh_470 < (*(&powers_0_jud0a8e9p1)).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= iX60Qh_470))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_48 = (&(*(&(*(&powers_0_jud0a8e9p1)))).data_0[iX60Qh_470]);
          returnLabelX60Qh_476: ;}}
      returnLabelX60Qh_472: ;}}
  NI64 X60Qx_49;
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_477 = powers_0_jud0a8e9p1;
    {
      X60Qx_49 = sX60Qh_477.len_0;
      returnLabelX60Qh_479: ;}}
  NF64* X60Qx_50;
  {
    NI64 iX60Qh_481 = ((NI64)(((NI64)(X60Qx_49 - IL64(1))) - IL64(25)));
    {
      if  ((!(iX60Qh_481 < (*(&powers_0_jud0a8e9p1)).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= iX60Qh_481))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_50 = (&(*(&(*(&powers_0_jud0a8e9p1)))).data_0[iX60Qh_481]);
          returnLabelX60Qh_487: ;}}
      returnLabelX60Qh_483: ;}}
  NF64 big_0 = ((NF64)((*X60Qx_48) - (*X60Qx_50)));
  NF64 w_1 = want_0;
  if  (big_0 <= w_1) {
    {
      w_1 = ((NF64)(1e+300 * 1e+300));}}
  else {
    {
      if  (w_1 <= ((NF64)- big_0)) {
        {
          w_1 = ((NF64)(-1e+300 * 1e+300));}}
      ;}}
  ;
  NF64 infinite_0 = ((NF64)(1e+300 * 1e+300));
  {
    NB8 X60Qx_53;
    {
      {
        {
          if  (x_7 == 0.0) {
            {
              goto X60QLX60Qh_493;}}
          ;
          {
            NF64* X60QxX60Qh_491;
            {
              {
                if  ((!(IL64(23) < (*(&powers_0_jud0a8e9p1)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= IL64(23)))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60QxX60Qh_491 = (&(*(&(*(&powers_0_jud0a8e9p1)))).data_0[IL64(23)]);
                    returnLabelX60Qh_503: ;}}
                returnLabelX60Qh_499: ;}}
            if  ((!(x_7 < (*X60QxX60Qh_491)))) {
              {
                goto X60QLX60Qh_493;}}
            ;}
          NF64* X60QxX60Qh_492;
          {
            {
              if  ((!(IL64(23) < (*(&powers_0_jud0a8e9p1)).len_0))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                );}
              ;
              if  ((!(IL64(0) <= IL64(23)))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                );}
              ;
              {
                {
                  X60QxX60Qh_492 = (&(*(&(*(&powers_0_jud0a8e9p1)))).data_0[IL64(23)]);
                  returnLabelX60Qh_511: ;}}
              returnLabelX60Qh_507: ;}}
          X60Qx_53 = (((NF64)- (*X60QxX60Qh_492)) < x_7);}
        goto X60QLX60Qh_494;
        X60QLX60Qh_493: ;
        X60Qx_53 = NIM_FALSE;
        X60QLX60Qh_494: ;
        returnLabelX60Qh_495: ;}}
    if  (X60Qx_53) {
      {
        goto X60QL_52;}}
    ;
    {
      NB8 X60Qx_54;
      {
        {
          {
            if  (y_2 == 0.0) {
              {
                goto X60QLX60Qh_517;}}
            ;
            {
              NF64* X60QxX60Qh_515;
              {
                {
                  if  ((!(IL64(23) < (*(&powers_0_jud0a8e9p1)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= IL64(23)))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60QxX60Qh_515 = (&(*(&(*(&powers_0_jud0a8e9p1)))).data_0[IL64(23)]);
                      returnLabelX60Qh_527: ;}}
                  returnLabelX60Qh_523: ;}}
              if  ((!(y_2 < (*X60QxX60Qh_515)))) {
                {
                  goto X60QLX60Qh_517;}}
              ;}
            NF64* X60QxX60Qh_516;
            {
              {
                if  ((!(IL64(23) < (*(&powers_0_jud0a8e9p1)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= IL64(23)))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60QxX60Qh_516 = (&(*(&(*(&powers_0_jud0a8e9p1)))).data_0[IL64(23)]);
                    returnLabelX60Qh_535: ;}}
                returnLabelX60Qh_531: ;}}
            X60Qx_54 = (((NF64)- (*X60QxX60Qh_516)) < y_2);}
          goto X60QLX60Qh_518;
          X60QLX60Qh_517: ;
          X60Qx_54 = NIM_FALSE;
          X60QLX60Qh_518: ;
          returnLabelX60Qh_519: ;}}
      if  (X60Qx_54) {
        {
          goto X60QL_52;}}
      ;}
    {
      NB8 X60Qx_55;
      {
        {
          {
            if  (w_1 == 0.0) {
              {
                goto X60QLX60Qh_541;}}
            ;
            {
              NF64* X60QxX60Qh_539;
              {
                {
                  if  ((!(IL64(23) < (*(&powers_0_jud0a8e9p1)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= IL64(23)))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60QxX60Qh_539 = (&(*(&(*(&powers_0_jud0a8e9p1)))).data_0[IL64(23)]);
                      returnLabelX60Qh_551: ;}}
                  returnLabelX60Qh_547: ;}}
              if  ((!(w_1 < (*X60QxX60Qh_539)))) {
                {
                  goto X60QLX60Qh_541;}}
              ;}
            NF64* X60QxX60Qh_540;
            {
              {
                if  ((!(IL64(23) < (*(&powers_0_jud0a8e9p1)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= IL64(23)))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60QxX60Qh_540 = (&(*(&(*(&powers_0_jud0a8e9p1)))).data_0[IL64(23)]);
                    returnLabelX60Qh_559: ;}}
                returnLabelX60Qh_555: ;}}
            X60Qx_55 = (((NF64)- (*X60QxX60Qh_540)) < w_1);}
          goto X60QLX60Qh_542;
          X60QLX60Qh_541: ;
          X60Qx_55 = NIM_FALSE;
          X60QLX60Qh_542: ;
          returnLabelX60Qh_543: ;}}
      if  ((!X60Qx_55)) {
        {
          goto X60QL_51;}}
      ;}
    X60QL_52: ;
    (*j_0).tiny_0 = ((NI64)((*j_0).tiny_0 + IL64(1)));
    {
      if  ((!(got_0 == 0.0))) {
        {
          goto X60QL_56;}}
      ;
      {
        NF64* X60Qx_58;
        {
          {
            if  ((!(IL64(0) < (*(&powers_0_jud0a8e9p1)).len_0))) {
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
                X60Qx_58 = (&(*(&(*(&powers_0_jud0a8e9p1)))).data_0[IL64(0)]);
                returnLabelX60Qh_567: ;}}
            returnLabelX60Qh_563: ;}}
        if  ((*X60Qx_58) <= w_1) {
          {
            goto X60QL_57;}}
        ;}
      {
        NF64* X60Qx_59 = getQ_8_Icpmxdm_ans73xenm((&powers_0_jud0a8e9p1), IL64(0));
        if  ((!(w_1 <= ((NF64)- (*X60Qx_59))))) {
          {
            goto X60QL_56;}}
        ;}
      X60QL_57: ;
      (*j_0).tinyLost_0 = ((NI64)((*j_0).tinyLost_0 + IL64(1)));}
    X60QL_56: ;
    return;}
  X60QL_51: ;
  {
    NB8 X60Qx_62 = isNan_0_jud0a8e9p1(w_1);
    if  (X60Qx_62) {
      {
        goto X60QL_61;}}
    ;
    {
      NB8 X60Qx_63 = isNan_0_jud0a8e9p1(got_0);
      if  (X60Qx_63) {
        {
          goto X60QL_61;}}
      ;}
    if  (w_1 == infinite_0) {
      {
        goto X60QL_61;}}
    ;
    if  (w_1 == ((NF64)- infinite_0)) {
      {
        goto X60QL_61;}}
    ;
    if  (got_0 == infinite_0) {
      {
        goto X60QL_61;}}
    ;
    if  ((!(got_0 == ((NF64)- infinite_0)))) {
      {
        goto X60QL_60;}}
    ;
    X60QL_61: ;
    (*j_0).odd_0 = ((NI64)((*j_0).odd_0 + IL64(1)));
    {
      if  (got_0 == w_1) {
        {
          goto X60QL_64;}}
      ;
      {
        NB8 X60Qx_66 = isNan_0_jud0a8e9p1(got_0);
        if  ((!X60Qx_66)) {
          {
            goto X60QL_65;}}
        ;}
      {
        NB8 X60Qx_67 = isNan_0_jud0a8e9p1(w_1);
        if  (X60Qx_67) {
          {
            goto X60QL_64;}}
        ;}
      X60QL_65: ;
      if  ((*j_0).oddWrong_0 == IL64(0)) {
        {
          (*j_0).oddAt_0 = x_7;
          (*j_0).oddAtToo_0 = y_2;
          (*j_0).oddGot_0 = got_0;}}
      ;
      (*j_0).oddWrong_0 = ((NI64)((*j_0).oddWrong_0 + IL64(1)));}
    X60QL_64: ;
    return;}
  X60QL_60: ;
  if  (w_1 == 0.0) {
    {
      (*j_0).zeros_0 = ((NI64)((*j_0).zeros_0 + IL64(1)));
      {
        if  ((!(got_0 == 0.0))) {
          {
            goto X60QL_68;}}
        ;
        {
          NB8 X60Qx_69 = isMinus_0_jud0a8e9p1(got_0);
          NB8 X60Qx_70 = isMinus_0_jud0a8e9p1(w_1);
          if  (X60Qx_69 == X60Qx_70) {
            {
              goto X60QL_68;}}
          ;}
        (*j_0).zerosWrong_0 = ((NI64)((*j_0).zerosWrong_0 + IL64(1)));}
      X60QL_68: ;}}
  ;
  (*j_0).judged_0 = ((NI64)((*j_0).judged_0 + IL64(1)));
  NF64 one_0 = unit_0_jud0a8e9p1(w_1);
  if  (loose_0) {
    {
      NF64 X60Qx_71 = unit_0_jud0a8e9p1(x_7);
      if  (one_0 < X60Qx_71) {
        {
          one_0 = unit_0_jud0a8e9p1(x_7);}}
      ;
      NF64 X60Qx_72 = unit_0_jud0a8e9p1(y_2);
      if  (one_0 < X60Qx_72) {
        {
          one_0 = unit_0_jud0a8e9p1(y_2);}}
      ;}}
  ;
  NF64 away_0 = ((NF64)(((NF64)(got_0 - w_1)) / one_0));
  if  (away_0 < 0.0) {
    {
      away_0 = ((NF64)- away_0);}}
  ;
  (*j_0).total_0 = ((NF64)((*j_0).total_0 + away_0));
  {
    if  ((!((*j_0).everyday_0 < away_0))) {
      {
        goto X60QL_73;}}
    ;
    {
      NB8 X60Qx_74 = isEveryday_0_jud0a8e9p1(x_7);
      if  ((!X60Qx_74)) {
        {
          goto X60QL_73;}}
      ;}
    {
      NB8 X60Qx_75 = isEveryday_0_jud0a8e9p1(y_2);
      if  ((!X60Qx_75)) {
        {
          goto X60QL_73;}}
      ;}
    (*j_0).everyday_0 = away_0;}
  X60QL_73: ;
  if  ((*j_0).worst_0 < away_0) {
    {
      (*j_0).worst_0 = away_0;
      (*j_0).at_0 = x_7;
      (*j_0).atToo_0 = y_2;}}
  ;}
NB8 computesIn32Bits_0_jud0a8e9p1(Backend_0_dis5o5k5u1 backend_0){
  NB8 result_17;
  string_0_sysvq0asl X60Qx_76 = name_0_bachjlq201(backend_0);
  result_17 = eqQ_21_sysvq0asl(X60Qx_76, (string_0_sysvq0asl){
    .bytes_0 = 1970300675ull, .more_0 = NIM_NIL}
  );
  nimStrDestroy(X60Qx_76);
  return result_17;}
NF64 limit_0_jud0a8e9p1(UnaryOp_0_opsouyxpu op_2){
  NF64 result_18;
  switch (op_2){
    case IL64(6):
    case IL64(7):
    case IL64(8):
    case IL64(9):
    case IL64(17):
    case IL64(18):
    case IL64(19):
    case IL64(20):
    case IL64(21):
    case IL64(22):
    case IL64(23):
    case IL64(24):
    case IL64(25):
    case IL64(26):
    case IL64(27):
    case IL64(28):
    case IL64(29):
    case IL64(30):
    {
      {
        result_18 = 4.0;}}
    break;
    default:
    {
      {
        result_18 = 0.5;}}
    break;}
  return result_18;}
NF64 limit_1_jud0a8e9p1(BinaryOp_0_opsouyxpu op_3){
  NF64 result_19;
  switch (op_3){
    case IL64(14):
    case IL64(15):
    case IL64(16):
    case IL64(17):
    {
      {
        result_19 = 4.0;}}
    break;
    case IL64(4):
    {
      {
        result_19 = 2.0;}}
    break;
    default:
    {
      {
        result_19 = 0.5;}}
    break;}
  return result_19;}
NB8 isLoose_0_jud0a8e9p1(BinaryOp_0_opsouyxpu op_4){
  NB8 result_20;
  result_20 = (op_4 == IL64(17));
  return result_20;}
static inline NI64 len_6_Iql6z121_jud0a8e9p1(openArray_0_Iptmq8f_jud0a8e9p1 a_7){
  NI64 result_40;
  result_40 = a_7.len_0;
  return result_40;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_657 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_657) = NIM_NIL;
      returnLabelX60Qh_658: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_659 = dest_0.fld_1;
    {
      if  (destX60Qh_659) {
        NB8 X60QxX60Qh_660 = arcDec_0_sysvq0asl((&(*destX60Qh_659).r_00));
        if  (X60QxX60Qh_660) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_659).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_659);}
        ;}
      ;
      returnLabelX60Qh_661: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_jud0a8e9p1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_jud0a8e9p1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
N_NOINLINE void X60Qini_0_jud0a8e9p1(void){
  if (X60QiniGuard_0_jud0a8e9p1){
    return;}
  X60QiniGuard_0_jud0a8e9p1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  powers_0_jud0a8e9p1 = powersOfTwo_0_jud0a8e9p1();}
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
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
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
static inline NI64 capInBytes_0_Ip5tpl61_ans73xenm(seq_0_Izimvvd1_ans73xenm s_54){
  NI64 result_97;
  NI64 X60Qx_226;
  if  ((!(s_54.data_0 == NIM_NIL))) {
    {
      NI64 X60Qx_227 = allocatedSize_0_sysvq0asl(((void*)((void*)s_54.data_0)));
      X60Qx_226 = X60Qx_227;}}
  else {
    {
      X60Qx_226 = IL64(0);}}
  ;
  result_97 = X60Qx_226;
  return result_97;}
static inline NI64 memSizeInBytes_0_I9xmoo4_ans73xenm(NI64 size_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_96;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_14, sizeof(NF64), &X60QconstRefTemp_0);
  result_96 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_14))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_96 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_96;}
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_3;
  {
    {
      fenced_3 = NIM_FALSE;
      returnLabelX60Qh_481: ;}}
  NI64 L_3 = (*s_55).len_0;
  {
    NI64 X60Qx_2195;
    {
      seq_0_Izimvvd1_ans73xenm sX60Qh_482 = (*s_55);
      {
        if  ((!(sX60Qh_482.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_485 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_482.data_0)));
            X60Qx_2195 = X60QxX60Qh_485;}}
        else {
          {
            X60Qx_2195 = IL64(0);}}
        ;
        returnLabelX60Qh_486: ;}}
    if  ((!(X60Qx_2195 < ((NI64)(((NI64)(L_3 * sizeof(NF64))) + sizeof(NF64)))))) {
      goto X60QL_2194;}
    ;
    {
      NB8 X60Qx_2196;
      {
        {
          NI64 X60QxX60Qh_490;
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_497 = (*s_55);
            {
              if  ((!(sX60Qh_497.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_500 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_497.data_0)));
                  X60QxX60Qh_490 = X60QxX60Qh_500;}}
              else {
                {
                  X60QxX60Qh_490 = IL64(0);}}
              ;
              returnLabelX60Qh_501: ;}}
          NI64 oldCapX60Qh_491 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_490, sizeof(NF64)));
          NI64 newCapX60Qh_492 = recalcCap_0_sysvq0asl(oldCapX60Qh_491, IL64(1));
          NI64 memSizeX60Qh_493;
          {
            {
              NI64 X60QconstRefTempX60Qh_504;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_492, sizeof(NF64), &X60QconstRefTempX60Qh_504);
              memSizeX60Qh_493 = X60QconstRefTempX60Qh_504;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_506;}
              ;
              XC2QXB4QczX60Qh_505: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_492))) {
                goto XC2QXB4QceX60Qh_507;}
              ;
              XC2QXB4QctX60Qh_506: ;
              {
                memSizeX60Qh_493 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_507: ;
              returnLabelX60Qh_508: ;}}
          void* X60QxX60Qh_494 = realloc_1_sysvq0asl(((void*)((void*)(*s_55).data_0)), memSizeX60Qh_493);
          NF64* pX60Qh_495 = ((NF64*)X60QxX60Qh_494);
          if  (pX60Qh_495 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_493);
            X60Qx_2196 = NIM_FALSE;}
          else {
            (*s_55).data_0 = pX60Qh_495;
            X60Qx_2196 = NIM_TRUE;}
          ;
          returnLabelX60Qh_496: ;}}
      if  (X60Qx_2196) {
        goto X60QL_2194;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_3);}
  goto X60QL_2193;
  X60QL_2194: ;
  {
    (*s_55).data_0[L_3] = elem_14;
    NI64* X60Qdesugar_3 = (&(*s_55).len_0);
    (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_3);}
  X60QL_2193: ;}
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
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
