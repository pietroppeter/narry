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
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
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
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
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
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(1)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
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
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_tesrdqflx1(NI64 sizeX60Qb_2);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tesrdqflx1(NI64 sizeX60Qb_4);
static inline string_0_sysvq0asl* getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1(seq_0_Ixdx2fh1_alg6wab0a* sX60Qb_16, NI64 iX60Qb_2);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_tesrdqflx1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_20, NI64 iX60Qb_5);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_tesrdqflx1(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_3, NI64 idxX60Qb_2);
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_tesrdqflx1(openArray_0_Ig73pnk_alg6wab0a xX60Qb_4, NI64 idxX60Qb_3);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tesrdqflx1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0);
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern NC8* readRawData_0_sysvq0asl(string_0_sysvq0asl* s_44, NI64 start_1);
static inline void add_0_Ig6072n_cmdqs323n1(seq_0_Ixdx2fh1_alg6wab0a* s_1, string_0_sysvq0asl elem_1);
extern void add_1_sysvq0asl(string_0_sysvq0asl* s_60, NC8 c_15);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
static inline string_0_sysvq0asl* getQ_8_Io06vsh1_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* s_49, NI64 i_23);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_3_funtz6gny(NI64 stop_4, Backend_0_dis5o5k5u1 backend_37);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern void eQdestroy_1_Ivioh0a_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_11);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_17, NI64 x2_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm percentQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_36, NI64 x2_36);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_3_funtz6gny(NF64 x_51, Backend_0_dis5o5k5u1 backend_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_24, seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permuteDims_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_28, seq_0_Iotb7mc_alg6wab0a axes_2);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slice_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_29, NI64 axis_1, NI64 start_0, NI64 stop_0, NI64 step_0);
extern string_0_sysvq0asl const memoryOrders_0_ordmo475o;
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84);
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73);
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
extern NC8 getQ_10_sysvq0asl(string_0_sysvq0asl s_65, NI64 i_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern seq_0_I2o7qlg1_ans73xenm atQ_0_Ivxdlj81_braz3ue8c(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c a_43);
extern void eQdestroy_1_Iqer3mv1_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_34);
static inline void add_0_I4rzua9_ask8eew22(seq_0_I2o7qlg1_ans73xenm* s_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* elem_1);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_1_Ih0z3b6_ans73xenm(seq_0_I2o7qlg1_ans73xenm* s_10);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm concat_0_funtz6gny(openArray_0_Ilo3aqy1_ans73xenm arrays_1, NI64 axis_36);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roll_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_103, NI64 shift_0, NI64 axis_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_3_opeox9hqg(NF64 x1_58, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_58);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_24, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_24);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm variance_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_141, openArray_0_Ij9i6zj_alg6wab0a axis_27, NF64 correction_3, NB8 keepdims_32);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_111, openArray_0_Ij9i6zj_alg6wab0a axis_9, NB8 keepdims_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sqrt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 strides_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_18);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
extern string_0_sysvq0asl hexOfFloat_0_ref3e1grm1(NF64 x_4, NB8 single_1);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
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
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
NB8 X60QiniGuard_0_tesrdqflx1;
seq_0_Ixdx2fh1_alg6wab0a splitOn_0_tesrdqflx1(string_0_sysvq0asl s_0, NC8 sep_0){
  seq_0_Ixdx2fh1_alg6wab0a result_0;
  eQwasMoved_1_I5vdnla_alg6wab0a((&result_0));
  result_0 = newSeqUninit_0_Im3cqd9X60Qbody_0_tesrdqflx1(IL64(0));
  string_0_sysvq0asl word_0 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  {
    NI64 X60Qii_0 = len_4_sysvq0asl(s_0);
    if  (IL64(0) < X60Qii_0) {
      {
        NC8* X60Qii_1 = readRawData_0_sysvq0asl((&s_0), IL64(0));
        NI64 X60Qii_2 = IL64(0);
        if  (X60Qii_2 < X60Qii_0) {
          while  (NIM_TRUE) {
            {
              NC8 X60Qii_4 = X60Qii_1[X60Qii_2];
              {
                if  (X60Qii_4 == sep_0) {
                  {
                    string_0_sysvq0asl X60Qtmp_0 = word_0;
                    add_0_Ig6072n_cmdqs323n1((&result_0), X60Qtmp_0);
                    word_0 = (string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    ;}}
                else {
                  {
                    add_1_sysvq0asl((&word_0), X60Qii_4);}}
                ;}
              X60Qii_2 = ((NI64)(X60Qii_2 + IL64(1)));}
            if (!(X60Qii_2 < X60Qii_0)) break;}}
        ;
        X60Qii_3: ;}}
    ;}
  XC2QXB4Qlx_1: ;
  string_0_sysvq0asl X60Qtmp_1 = word_0;
  add_0_Ig6072n_cmdqs323n1((&result_0), X60Qtmp_1);
  return result_0;}
seq_0_Iotb7mc_alg6wab0a numbers_0_tesrdqflx1(string_0_sysvq0asl s_1){
  seq_0_Iotb7mc_alg6wab0a result_1;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_1));
  result_1 = newSeqUninit_0_I7whkjh1X60Qbody_0_tesrdqflx1(IL64(0));
  NI64 value_0 = IL64(0);
  NB8 negative_0 = NIM_FALSE;
  NB8 inside_0 = NIM_FALSE;
  string_0_sysvq0asl X60Qx_0 = ampQ_3_sysvq0asl(s_1, (string_0_sysvq0asl){
    .bytes_0 = 8193ull, .more_0 = NIM_NIL}
  );
  {
    NI64 X60Qii_5 = len_4_sysvq0asl(X60Qx_0);
    if  (IL64(0) < X60Qii_5) {
      {
        NC8* X60Qii_6 = readRawData_0_sysvq0asl((&X60Qx_0), IL64(0));
        NI64 X60Qii_7 = IL64(0);
        if  (X60Qii_7 < X60Qii_5) {
          while  (NIM_TRUE) {
            {
              NC8 X60Qii_9 = X60Qii_6[X60Qii_7];
              {
                if  ((!((NC8)'0' <= X60Qii_9))) {
                  goto X60Qii_12;}
                ;
                X60Qii_10: ;
                if  ((!(X60Qii_9 <= (NC8)'9'))) {
                  goto X60Qii_12;}
                ;
                X60Qii_11: ;
                {
                  value_0 = ((NI64)(((NI64)(value_0 * IL64(10))) + ((NI64)(((NI64)X60Qii_9) - ((NI64)(NC8)'0')))));
                  inside_0 = NIM_TRUE;}
                goto X60Qii_14;
                X60Qii_12: ;
                {
                  if  (inside_0) {
                    {
                      NI64 X60Qii_13;
                      if  (negative_0) {
                        {
                          X60Qii_13 = ((NI64)- value_0);}}
                      else {
                        {
                          X60Qii_13 = value_0;}}
                      ;
                      add_0_I8fahwb_ask5c81m5((&result_1), X60Qii_13);}}
                  ;
                  value_0 = IL64(0);
                  inside_0 = NIM_FALSE;
                  negative_0 = (X60Qii_9 == (NC8)'-');}
                X60Qii_14: ;}
              X60Qii_7 = ((NI64)(X60Qii_7 + IL64(1)));}
            if (!(X60Qii_7 < X60Qii_5)) break;}}
        ;
        X60Qii_8: ;}}
    ;}
  XC2QXB4Qlx_1: ;
  nimStrDestroy(X60Qx_0);
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argument_0_tesrdqflx1(string_0_sysvq0asl text_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&result_2));
  result_2.fld_0 = IL64(0);
  seq_0_Ixdx2fh1_alg6wab0a parts_0 = splitOn_0_tesrdqflx1(text_0, (NC8)'/');
  string_0_sysvq0asl* X60Qx_2 = getQ_8_Io06vsh1_dra68ls39((&parts_0), IL64(0));
  seq_0_Iotb7mc_alg6wab0a memory_0 = numbers_0_tesrdqflx1((*X60Qx_2));
  string_0_sysvq0asl* X60Qx_3 = getQ_8_Io06vsh1_dra68ls39((&parts_0), IL64(2));
  seq_0_Iotb7mc_alg6wab0a steps_0 = numbers_0_tesrdqflx1((*X60Qx_3));
  NI64 n_0 = IL64(1);
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_4 = toOpenArray_1_I0f1kd4_ans73xenm((&memory_0));
  {
    NI64 X60Qii_15 = IL64(0);
    NI64 X60Qii_16 = len_6_I1j98r6_ans73xenm(X60Qx_4);
    if  (X60Qii_15 < X60Qii_16) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_17 = getQ_11_I07krrj1X60Qbody_0_tesrdqflx1(X60Qx_4, X60Qii_15);
          {
            n_0 = ((NI64)(n_0 * (*X60Qii_17)));}
          X60Qii_15 = ((NI64)(X60Qii_15 + IL64(1)));}
        X60Qii_16 = len_6_I1j98r6_ans73xenm(X60Qx_4);
        if (!(X60Qii_15 < X60Qii_16)) break;}}
    ;
    X60Qii_18: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_5 = arange_3_funtz6gny(n_0, IL64(0));
  if  (X60Qx_5.fld_0) {
    result_2.fld_0 = X60Qx_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(steps_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(memory_0);
    eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = X60Qx_5.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60Qx_5.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_6 = starQ_2_opeox9hqg(X60Qtmp_2, IL64(7919));
  if  (X60Qx_6.fld_0) {
    result_2.fld_0 = X60Qx_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(steps_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(memory_0);
    eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_7 = percentQ_2_opeox9hqg(X60Qx_6.fld_1, IL64(1009));
  if  (X60Qx_7.fld_0) {
    result_2.fld_0 = X60Qx_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(steps_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(memory_0);
    eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_8 = asarray_3_funtz6gny(1000.0, IL64(0));
  if  (X60Qx_8.fld_0) {
    result_2.fld_0 = X60Qx_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(steps_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(memory_0);
    eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_7.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60Qx_7.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qx_8.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60Qx_8.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_9 = slashQ_0_opeox9hqg(X60Qtmp_3, X60Qtmp_4);
  if  (X60Qx_9.fld_0) {
    result_2.fld_0 = X60Qx_9.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_9);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(steps_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(memory_0);
    eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_10 = reshape_1_bachjlq201(X60Qx_9.fld_1, memory_0);
  if  (X60Qx_10.fld_0) {
    result_2.fld_0 = X60Qx_10.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_9);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(steps_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(memory_0);
    eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_2;}
  ;
  string_0_sysvq0asl* X60Qx_11 = getQ_8_Io06vsh1_dra68ls39((&parts_0), IL64(1));
  seq_0_Iotb7mc_alg6wab0a X60Qx_12 = numbers_0_tesrdqflx1((*X60Qx_11));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = permuteDims_1_bachjlq201(X60Qx_10.fld_1, X60Qx_12);
  if  (X60QcanRaise_0.fld_0) {
    result_2.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_12);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_9);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(steps_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(memory_0);
    eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_5 = (&result_2.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((*X60Qlhs_5));
  (*X60Qlhs_5) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60QcanRaise_0.fld_1));
  NI64 X60Qx_13 = len_3_I12oavy1_alg6wab0a(steps_0);
  {
    NI64 X60Qlf_9 = IL64(0);
    NI64 X60Qii_19 = X60Qlf_9;
    if  (X60Qii_19 < X60Qx_13) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_21 = getQ_8_Ii9b88kX60Qbody_0_tesrdqflx1((&steps_0), X60Qii_19);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = slice_0_bachjlq201(result_2.fld_1, X60Qii_19, ((NI64)(IL64(-9223372036854775807) - IL64(1))), ((NI64)(IL64(-9223372036854775807) - IL64(1))), (*X60Qii_21));
            if  (X60QcanRaise_1.fld_0) {
              result_2.fld_0 = X60QcanRaise_1.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_1);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_0);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_12);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_10);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_8);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_7);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_5);
              eQdestroy_1_Iez2nr5_alg6wab0a(steps_0);
              eQdestroy_1_Iez2nr5_alg6wab0a(memory_0);
              eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
              exc_0_sysvq0asl = X60QexitExc_7;
              return result_2;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_6 = (&result_2.fld_1);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((*X60Qlhs_6));
            (*X60Qlhs_6) = X60QcanRaise_1.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60QcanRaise_1.fld_1));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_1);}
          X60Qii_19 = ((NI64)(X60Qii_19 + IL64(1)));}
        if (!(X60Qii_19 < X60Qx_13)) break;}}
    ;
    X60Qii_20: ;}
  XC2QXB4Qlx_3: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_12);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_10);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_9);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_8);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_7);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_6);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qx_5);
  eQdestroy_1_Iez2nr5_alg6wab0a(steps_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(memory_0);
  eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
  exc_0_sysvq0asl = X60QexitExc_8;
  return result_2;}
ErrorCode_0_sysvq0asl main_0_tesrdqflx1(void){
  NI64 checked_0 = IL64(0);
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_15 = splitOn_0_tesrdqflx1(memoryOrders_0_ordmo475o, (NC8)'\012');
  openArray_0_Ig73pnk_alg6wab0a X60Qx_16 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qx_15));
  {
    NI64 X60Qii_22 = IL64(0);
    NI64 X60Qii_23 = len_6_Igv2wyu1_con0ljxz8(X60Qx_16);
    if  (X60Qii_22 < X60Qii_23) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_24 = getQ_11_IggvztrX60Qbody_0_tesrdqflx1(X60Qx_16, X60Qii_22);
          {
            {
              seq_0_Ixdx2fh1_alg6wab0a X60Qii_26 = splitOn_0_tesrdqflx1((*X60Qii_24), (NC8)'|');
              NI64 X60Qii_27 = len_3_Ixq6taz_alg6wab0a(X60Qii_26);
              if  (X60Qii_27 < IL64(4)) {
                {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                  exc_0_sysvq0asl = X60QexitExc_9;
                  goto X60Qii_83;}}
              ;
              string_0_sysvq0asl* X60Qii_28 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(1));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_29 = argument_0_tesrdqflx1((*X60Qii_28));
              if  (X60Qii_29.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                exc_0_sysvq0asl = X60QexitExc_10;
                return X60Qii_29.fld_0;}
              ;
              string_0_sysvq0asl* X60Qii_30 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(0));
              seq_0_Iotb7mc_alg6wab0a X60Qii_31 = numbers_0_tesrdqflx1((*X60Qii_30));
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_32 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29.fld_1);
              string_0_sysvq0asl* X60Qii_33 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(0));
              NC8 X60Qii_34 = getQ_10_sysvq0asl((*X60Qii_33), IL64(0));
              if  (X60Qii_34 == (NC8)'a') {
                {
                  string_0_sysvq0asl* X60Qii_35 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(2));
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_36 = argument_0_tesrdqflx1((*X60Qii_35));
                  if  (X60Qii_36.fld_0) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_36);
                    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                    exc_0_sysvq0asl = X60QexitExc_11;
                    return X60Qii_36.fld_0;}
                  ;
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = X60Qii_29.fld_1;
                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60Qii_29.fld_1));
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = X60Qii_36.fld_1;
                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60Qii_36.fld_1));
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_7, X60Qtmp_8);
                  if  (X60QcanRaise_0.fld_0) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_0);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_36);
                    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                    exc_0_sysvq0asl = X60QexitExc_12;
                    return X60QcanRaise_0.fld_0;}
                  ;
                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                  X60Qii_32 = X60QcanRaise_0.fld_1;
                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60QcanRaise_0.fld_1));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_0);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_36);}}
              else {
                {
                  string_0_sysvq0asl* X60Qii_37 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(0));
                  NC8 X60Qii_38 = getQ_10_sysvq0asl((*X60Qii_37), IL64(0));
                  if  (X60Qii_38 == (NC8)'c') {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qii_29.fld_1;
                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60Qii_29.fld_1));
                      seq_0_I2o7qlg1_ans73xenm X60Qii_39 = atQ_0_Ivxdlj81_braz3ue8c((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c){
                        .a = {
                          X60Qtmp_9}}
                      );
                      NI64 X60Qii_40 = len_3_Ixq6taz_alg6wab0a(X60Qii_26);
                      {
                        NI64 X60Qlf_14 = IL64(2);
                        NI64 X60Qlf_15 = ((NI64)(X60Qii_40 - IL64(2)));
                        NI64 X60Qii_84 = X60Qlf_14;
                        if  (X60Qii_84 < X60Qlf_15) {
                          while  (NIM_TRUE) {
                            {
                              {
                                string_0_sysvq0asl* X60Qii_86 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), X60Qii_84);
                                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_87 = argument_0_tesrdqflx1((*X60Qii_86));
                                if  (X60Qii_87.fld_0) {
                                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
                                  exc_0_sysvq0asl = NIM_NIL;
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_87);
                                  eQdestroy_1_Iqer3mv1_ans73xenm(X60Qii_39);
                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                                  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                                  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                                  exc_0_sysvq0asl = X60QexitExc_13;
                                  return X60Qii_87.fld_0;}
                                ;
                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qii_87.fld_1;
                                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60Qii_87.fld_1));
                                add_0_I4rzua9_ask8eew22((&X60Qii_39), X60Qtmp_10);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_87);}
                              X60Qii_84 = ((NI64)(X60Qii_84 + IL64(1)));}
                            if (!(X60Qii_84 < X60Qlf_15)) break;}}
                        ;
                        X60Qii_85: ;}
                      X60Qii_44: ;
                      openArray_0_Ilo3aqy1_ans73xenm X60Qii_45 = toOpenArray_1_Ih0z3b6_ans73xenm((&X60Qii_39));
                      NI64* X60Qii_46 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_31), IL64(0));
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = concat_0_funtz6gny(X60Qii_45, (*X60Qii_46));
                      if  (X60QcanRaise_1.fld_0) {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_1);
                        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qii_39);
                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                        eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                        eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                        exc_0_sysvq0asl = X60QexitExc_14;
                        return X60QcanRaise_1.fld_0;}
                      ;
                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                      X60Qii_32 = X60QcanRaise_1.fld_1;
                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60QcanRaise_1.fld_1));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_1);
                      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qii_39);}}
                  else {
                    {
                      string_0_sysvq0asl* X60Qii_47 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(0));
                      NC8 X60Qii_48 = getQ_10_sysvq0asl((*X60Qii_47), IL64(0));
                      if  (X60Qii_48 == (NC8)'r') {
                        {
                          NI64* X60Qii_49 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_31), IL64(0));
                          NI64* X60Qii_50 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_31), IL64(1));
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = roll_0_funtz6gny(X60Qii_29.fld_1, (*X60Qii_49), (*X60Qii_50));
                          if  (X60QcanRaise_2.fld_0) {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_2);
                            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                            eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                            eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                            exc_0_sysvq0asl = X60QexitExc_15;
                            return X60QcanRaise_2.fld_0;}
                          ;
                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                          X60Qii_32 = X60QcanRaise_2.fld_1;
                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60QcanRaise_2.fld_1));
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_2);}}
                      else {
                        {
                          string_0_sysvq0asl* X60Qii_51 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(0));
                          NC8 X60Qii_52 = getQ_10_sysvq0asl((*X60Qii_51), IL64(0));
                          if  (X60Qii_52 == (NC8)'w') {
                            {
                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_53 = ltQ_3_opeox9hqg(0.5, X60Qii_29.fld_1);
                              if  (X60Qii_53.fld_0) {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_53);
                                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                                exc_0_sysvq0asl = X60QexitExc_16;
                                return X60Qii_53.fld_0;}
                              ;
                              string_0_sysvq0asl* X60Qii_54 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(2));
                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_55 = argument_0_tesrdqflx1((*X60Qii_54));
                              if  (X60Qii_55.fld_0) {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_55);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_53);
                                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                                exc_0_sysvq0asl = X60QexitExc_17;
                                return X60Qii_55.fld_0;}
                              ;
                              string_0_sysvq0asl* X60Qii_56 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(3));
                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_57 = argument_0_tesrdqflx1((*X60Qii_56));
                              if  (X60Qii_57.fld_0) {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_57);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_55);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_53);
                                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                                exc_0_sysvq0asl = X60QexitExc_18;
                                return X60Qii_57.fld_0;}
                              ;
                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = where_0_funtz6gny(X60Qii_53.fld_1, X60Qii_55.fld_1, X60Qii_57.fld_1);
                              if  (X60QcanRaise_3.fld_0) {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_3);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_57);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_55);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_53);
                                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                                exc_0_sysvq0asl = X60QexitExc_19;
                                return X60QcanRaise_3.fld_0;}
                              ;
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                              X60Qii_32 = X60QcanRaise_3.fld_1;
                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60QcanRaise_3.fld_1));
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_3);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_57);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_55);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_53);}}
                          else {
                            {
                              string_0_sysvq0asl* X60Qii_58 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(0));
                              NC8 X60Qii_59 = getQ_10_sysvq0asl((*X60Qii_58), IL64(0));
                              if  (X60Qii_59 == (NC8)'v') {
                                {
                                  openArray_0_Ij9i6zj_alg6wab0a X60Qii_60 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_31));
                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = variance_2_funtz6gny(X60Qii_29.fld_1, X60Qii_60, 0.0, NIM_TRUE);
                                  if  (X60QcanRaise_4.fld_0) {
                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
                                    exc_0_sysvq0asl = NIM_NIL;
                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_4);
                                    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                                    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                                    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                                    exc_0_sysvq0asl = X60QexitExc_20;
                                    return X60QcanRaise_4.fld_0;}
                                  ;
                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                  X60Qii_32 = X60QcanRaise_4.fld_1;
                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60QcanRaise_4.fld_1));
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_4);}}
                              else {
                                {
                                  string_0_sysvq0asl* X60Qii_61 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), IL64(0));
                                  NC8 X60Qii_62 = getQ_10_sysvq0asl((*X60Qii_61), IL64(1));
                                  if  (X60Qii_62 == (NC8)'u') {
                                    {
                                      openArray_0_Ij9i6zj_alg6wab0a X60Qii_63 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_31));
                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_5 = sum_2_funtz6gny(X60Qii_29.fld_1, X60Qii_63, NIM_TRUE);
                                      if  (X60QcanRaise_5.fld_0) {
                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
                                        exc_0_sysvq0asl = NIM_NIL;
                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_5);
                                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                                        eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                                        eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                                        exc_0_sysvq0asl = X60QexitExc_21;
                                        return X60QcanRaise_5.fld_0;}
                                      ;
                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                      X60Qii_32 = X60QcanRaise_5.fld_1;
                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60QcanRaise_5.fld_1));
                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_5);}}
                                  else {
                                    {
                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_6 = sqrt_0_funtz6gny(X60Qii_29.fld_1);
                                      if  (X60QcanRaise_6.fld_0) {
                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
                                        exc_0_sysvq0asl = NIM_NIL;
                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_6);
                                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                                        eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                                        eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                                        exc_0_sysvq0asl = X60QexitExc_22;
                                        return X60QcanRaise_6.fld_0;}
                                      ;
                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                                      X60Qii_32 = X60QcanRaise_6.fld_1;
                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1((&X60QcanRaise_6.fld_1));
                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60QcanRaise_6);}}
                                  ;}}
                              ;}}
                          ;}}
                      ;}}
                  ;}}
              ;
              NI64 X60Qii_64 = len_3_Ixq6taz_alg6wab0a(X60Qii_26);
              string_0_sysvq0asl* X60Qii_65 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), ((NI64)(X60Qii_64 - IL64(2))));
              seq_0_Iotb7mc_alg6wab0a X60Qii_66 = numbers_0_tesrdqflx1((*X60Qii_65));
              NI64 X60Qii_67 = len_3_I12oavy1_alg6wab0a(X60Qii_66);
              {
                NI64 X60Qlf_17 = IL64(0);
                NI64 X60Qii_88 = X60Qlf_17;
                if  (X60Qii_88 < X60Qii_67) {
                  while  (NIM_TRUE) {
                    {
                      {
                        {
                          seq_0_Iotb7mc_alg6wab0a X60Qii_90 = shape_0_bachjlq201(X60Qii_32);
                          NI64* X60Qii_91 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_90), X60Qii_88);
                          if  ((*X60Qii_91) == IL64(1)) {
                            {
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_90);
                              exc_0_sysvq0asl = X60QexitExc_23;
                              goto X60Qii_95;}}
                          ;
                          {
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qii_92 = strides_0_bachjlq201(X60Qii_32);
                            if  (X60Qii_92.fld_0) {
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tesrdqflx1(X60Qii_92);
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_90);
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_66);
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                              eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                              eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                              exc_0_sysvq0asl = X60QexitExc_24;
                              return X60Qii_92.fld_0;}
                            ;
                            NI64* X60Qii_93 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_92.fld_1), X60Qii_88);
                            NI64* X60Qii_94 = getQ_8_Ii9b88kX60Qbody_0_tesrdqflx1((&X60Qii_66), X60Qii_88);
                            if  ((*X60Qii_93) == (*X60Qii_94)) {
                              {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tesrdqflx1(X60Qii_92);
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_90);
                                exc_0_sysvq0asl = X60QexitExc_25;
                                goto X60Qii_95;}}
                            ;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tesrdqflx1(X60Qii_92);}
                          failedAssertImpl_0_assy765wm((*X60Qii_24));
                          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_90);}
                        X60Qii_95: ;}
                      X60Qii_88 = ((NI64)(X60Qii_88 + IL64(1)));}
                    if (!(X60Qii_88 < X60Qii_67)) break;}}
                ;
                X60Qii_89: ;}
              X60Qii_75: ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_76 = sum_0_funtz6gny(X60Qii_32, NIM_FALSE);
              if  (X60Qii_76.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_76);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_66);
                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                exc_0_sysvq0asl = X60QexitExc_26;
                return X60Qii_76.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_77 = toFloat_0_funtz6gny(X60Qii_76.fld_1);
              if  (X60Qii_77.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_76);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_66);
                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);
                eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
                exc_0_sysvq0asl = X60QexitExc_27;
                return X60Qii_77.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_78 = hexOfFloat_0_ref3e1grm1(X60Qii_77.fld_1, NIM_FALSE);
              string_0_sysvq0asl X60Qii_79 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 8193ull, .more_0 = NIM_NIL}
              , X60Qii_78);
              NI64 X60Qii_80 = len_3_Ixq6taz_alg6wab0a(X60Qii_26);
              string_0_sysvq0asl* X60Qii_81 = getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1((&X60Qii_26), ((NI64)(X60Qii_80 - IL64(1))));
              NB8 X60Qii_82 = eqQ_21_sysvq0asl(X60Qii_79, (*X60Qii_81));
              if  ((!X60Qii_82)) {
                {
                  failedAssertImpl_0_assy765wm((*X60Qii_24));}}
              ;
              checked_0 = ((NI64)(checked_0 + IL64(1)));
              nimStrDestroy(X60Qii_79);
              nimStrDestroy(X60Qii_78);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_76);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_66);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_32);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_31);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qii_29);
              eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_26);}
            X60Qii_83: ;}
          X60Qii_22 = ((NI64)(X60Qii_22 + IL64(1)));}
        X60Qii_23 = len_6_Igv2wyu1_con0ljxz8(X60Qx_16);
        if (!(X60Qii_22 < X60Qii_23)) break;}}
    ;
    X60Qii_25: ;}
  XC2QXB4Qlx_1: ;
  if  ((!(checked_0 == IL64(700)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_15);
  exc_0_sysvq0asl = X60QexitExc_28;
  return IL64(0);}
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_tesrdqflx1(NI64 sizeX60Qb_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ixdx2fh1_alg6wab0a result_9;
  if  (sizeX60Qb_2 == IL64(0)) {
    result_9 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_3;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_2, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_3);
        memSize_0 = X60QconstRefTempX60Qh_3;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_5;}
        ;
        XC2QXB4QczX60Qh_4: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_2))) {
          goto XC2QXB4QceX60Qh_6;}
        ;
        XC2QXB4QctX60Qh_5: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_6: ;
        returnLabelX60Qh_7: ;}}
    void* X60Qx_64 = alloc_1_sysvq0asl(memSize_0);
    result_9 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = ((string_0_sysvq0asl*)X60Qx_64)}
    ;
    if  ((!(result_9.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_65 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_9.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_9;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tesrdqflx1(NI64 sizeX60Qb_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_10;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_10 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_52;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_4, sizeof(NI64), &X60QconstRefTempX60Qh_52);
        memSize_1 = X60QconstRefTempX60Qh_52;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_54;}
        ;
        XC2QXB4QczX60Qh_53: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_4))) {
          goto XC2QXB4QceX60Qh_55;}
        ;
        XC2QXB4QctX60Qh_54: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_55: ;
        returnLabelX60Qh_56: ;}}
    void* X60Qx_70 = alloc_1_sysvq0asl(memSize_1);
    result_10 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = ((NI64*)X60Qx_70)}
    ;
    if  ((!(result_10.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_71 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_10.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_10;}
static inline string_0_sysvq0asl* getQ_8_Io06vsh1X60Qbody_0_tesrdqflx1(seq_0_Ixdx2fh1_alg6wab0a* sX60Qb_16, NI64 iX60Qb_2){
  string_0_sysvq0asl* result_11;
  result_11 = (&(*sX60Qb_16).data_0[iX60Qb_2]);
  return result_11;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_tesrdqflx1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_20, NI64 iX60Qb_5){
  NI64* result_21;
  result_21 = (&(*sX60Qb_20).data_0[iX60Qb_5]);
  return result_21;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_tesrdqflx1(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_3, NI64 idxX60Qb_2){
  NI64* result_47;
  result_47 = (&xX60Qb_3.a_0[idxX60Qb_2]);
  return result_47;}
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_tesrdqflx1(openArray_0_Ig73pnk_alg6wab0a xX60Qb_4, NI64 idxX60Qb_3){
  string_0_sysvq0asl* result_52;
  result_52 = (&xX60Qb_4.a_0[idxX60Qb_3]);
  return result_52;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_298 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_298) = NIM_NIL;
      returnLabelX60Qh_299: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_300 = dest_0.fld_1;
    {
      if  (destX60Qh_300) {
        NB8 X60QxX60Qh_301 = arcDec_0_sysvq0asl((&(*destX60Qh_300).r_00));
        if  (X60QxX60Qh_301) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_300).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_300);}
        ;}
      ;
      returnLabelX60Qh_302: ;}}}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesrdqflx1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tesrdqflx1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0){
  eQdestroy_1_Iez2nr5_alg6wab0a(dest_0.fld_1);}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesrdqflx1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      Exception_0_sysvq0asl* X60QvtableTemp_0 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_0).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_0)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesrdqflx1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
N_NOINLINE void X60Qini_0_tesrdqflx1(void){
  if (X60QiniGuard_0_tesrdqflx1){
    return;}
  X60QiniGuard_0_tesrdqflx1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  ErrorCode_0_sysvq0asl X60Qcode_1;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tesrdqflx1();
      if  (X60QcanRaise_2) {
        X60Qcode_1 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_1 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesrdqflx1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesrdqflx1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_1);
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((*e_0).d_00.Q.msg_0);}}
      ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesrdqflx1(X60Qerr_1);}}
  X60Qexend_1: ;}
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12){
  (*s_12).len_0 = IL64(0);
  (*s_12).data_0 = NIM_NIL;}
static inline void add_0_Ig6072n_cmdqs323n1(seq_0_Ixdx2fh1_alg6wab0a* s_1, string_0_sysvq0asl elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_154: ;}}
  NI64 L_0 = (*s_1).len_0;
  {
    NI64 X60Qx_34;
    {
      seq_0_Ixdx2fh1_alg6wab0a sX60Qh_155 = (*s_1);
      {
        if  ((!(sX60Qh_155.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_158 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_155.data_0)));
            X60Qx_34 = X60QxX60Qh_158;}}
        else {
          {
            X60Qx_34 = IL64(0);}}
        ;
        returnLabelX60Qh_159: ;}}
    if  ((!(X60Qx_34 < ((NI64)(((NI64)(L_0 * sizeof(string_0_sysvq0asl))) + sizeof(string_0_sysvq0asl)))))) {
      goto X60QL_33;}
    ;
    {
      NB8 X60Qx_35;
      {
        {
          NI64 X60QxX60Qh_163;
          {
            seq_0_Ixdx2fh1_alg6wab0a sX60Qh_170 = (*s_1);
            {
              if  ((!(sX60Qh_170.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_173 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_170.data_0)));
                  X60QxX60Qh_163 = X60QxX60Qh_173;}}
              else {
                {
                  X60QxX60Qh_163 = IL64(0);}}
              ;
              returnLabelX60Qh_174: ;}}
          NI64 oldCapX60Qh_164 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_163, sizeof(string_0_sysvq0asl)));
          NI64 newCapX60Qh_165 = recalcCap_0_sysvq0asl(oldCapX60Qh_164, IL64(1));
          NI64 memSizeX60Qh_166;
          {
            {
              NI64 X60QconstRefTempX60Qh_177;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_165, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_177);
              memSizeX60Qh_166 = X60QconstRefTempX60Qh_177;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_179;}
              ;
              XC2QXB4QczX60Qh_178: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_165))) {
                goto XC2QXB4QceX60Qh_180;}
              ;
              XC2QXB4QctX60Qh_179: ;
              {
                memSizeX60Qh_166 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_180: ;
              returnLabelX60Qh_181: ;}}
          void* X60QxX60Qh_167 = realloc_1_sysvq0asl(((void*)((void*)(*s_1).data_0)), memSizeX60Qh_166);
          string_0_sysvq0asl* pX60Qh_168 = ((string_0_sysvq0asl*)X60QxX60Qh_167);
          if  (pX60Qh_168 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_166);
            X60Qx_35 = NIM_FALSE;}
          else {
            (*s_1).data_0 = pX60Qh_168;
            X60Qx_35 = NIM_TRUE;}
          ;
          returnLabelX60Qh_169: ;}}
      if  (X60Qx_35) {
        goto X60QL_33;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    nimStrDestroy(elem_1);}
  goto X60QL_32;
  X60QL_33: ;
  {
    (*s_1).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_6 = (&(*s_1).len_0);
    (*X60Qdesugar_6) = ((NI64)((*X60Qdesugar_6) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_32: ;}
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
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
static inline string_0_sysvq0asl* getQ_8_Io06vsh1_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* s_49, NI64 i_23){
  if  ((!(i_23 < (*s_49).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_23))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  string_0_sysvq0asl* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_49))).data_0[i_23]);
      returnLabelX60Qh_536: ;}}
  return resultX60Qwres_0;}
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13){
  openArray_0_Ij9i6zj_alg6wab0a result_42;
  NI64* X60Qx_193;
  {
    {
      X60Qx_193 = (*s_13).data_0;
      returnLabelX60Qh_1166: ;}}
  result_42 = (openArray_0_Ij9i6zj_alg6wab0a){
    .a_0 = X60Qx_193, .len_0 = (*s_13).len_0}
  ;
  return result_42;}
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25){
  NI64 result_72;
  result_72 = a_25.len_0;
  return result_72;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84){
  openArray_0_Ig73pnk_alg6wab0a result_140;
  string_0_sysvq0asl* X60Qx_2235;
  {
    {
      X60Qx_2235 = (*s_84).data_0;
      returnLabelX60Qh_814: ;}}
  result_140 = (openArray_0_Ig73pnk_alg6wab0a){
    .a_0 = X60Qx_2235, .len_0 = (*s_84).len_0}
  ;
  return result_140;}
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73){
  NI64 result_229;
  result_229 = a_73.len_0;
  return result_229;}
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
static inline void add_0_I4rzua9_ask8eew22(seq_0_I2o7qlg1_ans73xenm* s_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_10374: ;}}
  NI64 L_0 = (*s_6).len_0;
  {
    NI64 X60Qx_349;
    {
      seq_0_I2o7qlg1_ans73xenm sX60Qh_10375 = (*s_6);
      {
        if  ((!(sX60Qh_10375.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_10378 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_10375.data_0)));
            X60Qx_349 = X60QxX60Qh_10378;}}
        else {
          {
            X60Qx_349 = IL64(0);}}
        ;
        returnLabelX60Qh_10379: ;}}
    if  ((!(X60Qx_349 < ((NI64)(((NI64)(L_0 * sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*))) + sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)))))) {
      goto X60QL_348;}
    ;
    {
      NB8 X60Qx_350;
      {
        {
          NI64 X60QxX60Qh_10383;
          {
            seq_0_I2o7qlg1_ans73xenm sX60Qh_10390 = (*s_6);
            {
              if  ((!(sX60Qh_10390.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_10393 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_10390.data_0)));
                  X60QxX60Qh_10383 = X60QxX60Qh_10393;}}
              else {
                {
                  X60QxX60Qh_10383 = IL64(0);}}
              ;
              returnLabelX60Qh_10394: ;}}
          NI64 oldCapX60Qh_10384 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_10383, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)));
          NI64 newCapX60Qh_10385 = recalcCap_0_sysvq0asl(oldCapX60Qh_10384, IL64(1));
          NI64 memSizeX60Qh_10386;
          {
            {
              NI64 X60QconstRefTempX60Qh_10397;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_10385, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTempX60Qh_10397);
              memSizeX60Qh_10386 = X60QconstRefTempX60Qh_10397;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_10399;}
              ;
              XC2QXB4QczX60Qh_10398: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_10385))) {
                goto XC2QXB4QceX60Qh_10400;}
              ;
              XC2QXB4QctX60Qh_10399: ;
              {
                memSizeX60Qh_10386 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_10400: ;
              returnLabelX60Qh_10401: ;}}
          void* X60QxX60Qh_10387 = realloc_1_sysvq0asl(((void*)((void*)(*s_6).data_0)), memSizeX60Qh_10386);
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** pX60Qh_10388 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)X60QxX60Qh_10387);
          if  (pX60Qh_10388 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_10386);
            X60Qx_350 = NIM_FALSE;}
          else {
            (*s_6).data_0 = pX60Qh_10388;
            X60Qx_350 = NIM_TRUE;}
          ;
          returnLabelX60Qh_10389: ;}}
      if  (X60Qx_350) {
        goto X60QL_348;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    {
      {
        if  (elem_1) {
          NB8 X60QxX60Qh_10403 = arcDec_0_sysvq0asl((&(*elem_1).r_00));
          if  (X60QxX60Qh_10403) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*elem_1).d_00);
            deallocFixed_0_sysvq0asl(elem_1);}
          ;}
        ;
        returnLabelX60Qh_10404: ;}}}
  goto X60QL_347;
  X60QL_348: ;
  {
    (*s_6).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_0 = (&(*s_6).len_0);
    (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_347: ;}
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_1_Ih0z3b6_ans73xenm(seq_0_I2o7qlg1_ans73xenm* s_10){
  openArray_0_Ilo3aqy1_ans73xenm result_37;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_192;
  {
    {
      X60Qx_192 = (*s_10).data_0;
      returnLabelX60Qh_1163: ;}}
  result_37 = (openArray_0_Ilo3aqy1_ans73xenm){
    .a_0 = X60Qx_192, .len_0 = (*s_10).len_0}
  ;
  return result_37;}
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
