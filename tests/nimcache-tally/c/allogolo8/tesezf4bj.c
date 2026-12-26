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
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct seq_0_Izimvvd1_ans73xenm seq_0_Izimvvd1_ans73xenm;
typedef struct seq_0_Iotb7mc_alg6wab0a seq_0_Iotb7mc_alg6wab0a;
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
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct seq_0_Iylyr1x_funtz6gny{
  NI64 len_0;
  seq_0_Izimvvd1_ans73xenm* data_0;}
seq_0_Iylyr1x_funtz6gny;
typedef struct openArray_0_I3jo71a1_priyr5l701{
  seq_0_Izimvvd1_ans73xenm* a_0;
  NI64 len_0;}
openArray_0_I3jo71a1_priyr5l701;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Iysn62v1_con0ljxz8{
  NI64 len_0;
  seq_0_Iotb7mc_alg6wab0a* data_0;}
seq_0_Iysn62v1_con0ljxz8;
typedef struct openArray_0_Iley2vg1_bufycwoyy1{
  seq_0_Iotb7mc_alg6wab0a* a_0;
  NI64 len_0;}
openArray_0_Iley2vg1_bufycwoyy1;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_tes5qf0171{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_I0tuylb_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_tes5qf0171;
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
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_2;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121;
typedef struct Finding_0_dectcgkg81{
  NB8 ok_0;
  NF64 back_0;
  NF64 square_0;
  NF64 values_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
Finding_0_dectcgkg81;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_tes5qf0171{
  ErrorCode_0_sysvq0asl fld_0;
  Finding_0_dectcgkg81 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_tes5qf0171;
typedef struct RefArray_0_ref3e1grm1{
  string_0_sysvq0asl dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
RefArray_0_ref3e1grm1;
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
typedef struct X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5{
  RefArg_0_ref3e1grm1 a[IL64(1)];}
X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5{
  NF64 a[IL64(2)];}
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
typedef struct X60Qt_0_IAarrayAfS64ZS3_ask8eew22{
  NF64 a[IL64(3)];}
X60Qt_0_IAarrayAfS64ZS3_ask8eew22;
typedef struct X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb{
  seq_0_Izimvvd1_ans73xenm a[IL64(2)];}
X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1{
  seq_0_Iotb7mc_alg6wab0a a[IL64(2)];}
X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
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
static inline seq_0_I0tuylb_ans73xenm newSeqUninit_0_Imja46cX60Qbody_0_tesezf4bj(NI64 sizeX60Qb_2);
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_tesezf4bj(NI64 sizeX60Qb_4);
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_tesezf4bj(openArray_0_Ig73pnk_alg6wab0a xX60Qb_20, NI64 idxX60Qb_4);
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesezf4bj(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_21, NI64 idxX60Qb_5);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_tes5qf0171* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_tes5qf0171* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_tes5qf0171 dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_tes5qf0171* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
extern RefArray_0_ref3e1grm1 arrayArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_4, string_0_sysvq0asl name_4);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm given_0_ans73xenm(RefCase_0_ref3e1grm1* c_0, string_0_sysvq0asl name_0, Backend_0_dis5o5k5u1 backend_1);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroy_1_Iyihpmo1_ans73xenm(seq_0_I0tuylb_ans73xenm s_44);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm eigh_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern RefArray_0_ref3e1grm1 toRef_0_ans73xenm(Values_0_val65rcmq1* v_0);
extern RefArg_0_ref3e1grm1 part_0_dectcgkg81(string_0_sysvq0asl name_0, RefArray_0_ref3e1grm1* a_0);
extern LongString_0_sysvq0asl const strlit_0_I2256239163249099293_deci2zzl5;
extern void eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
static inline void add_0_I20up3f1_ref3e1grm1(seq_0_I0tuylb_ans73xenm* s_46, RefArg_0_ref3e1grm1 elem_10);
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern LongString_0_sysvq0asl const strlit_0_I14535803620912907909_deci2zzl5;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eigvalsh_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4);
extern NF64 apart_0_ref3e1grm1(RefArray_0_ref3e1grm1* got_2, RefArray_0_ref3e1grm1* want_1);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 svd_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NB8 fullMatrices_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm svdvals_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm eig_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eigvals_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_10);
extern NB8 eqQ_25_Ijcncfz_tes4tkhti1(seq_0_Izimvvd1_ans73xenm x_23, seq_0_Izimvvd1_ans73xenm y_4);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm qr_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, string_0_sysvq0asl mode_0);
static inline void eQwasMoved_1_I3w89lf_ans73xenm(seq_0_I0tuylb_ans73xenm* s_45);
extern RefArg_0_ref3e1grm1 refused_0_dectcgkg81(void);
extern seq_0_I0tuylb_ans73xenm atQ_0_Iw2yr7t_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5 a_32);
extern void eQdestroyQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81(Finding_0_dectcgkg81* dest_0);
extern Finding_0_dectcgkg81 judge_0_dectcgkg81(RefCase_0_ref3e1grm1* c_3, seq_0_I0tuylb_ans73xenm got_3);
extern seq_0_Ixdx2fh1_alg6wab0a decompositionCases_0_dectcgkg81(void);
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84);
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
extern NB8 heldBy_0_ans73xenm(RefCase_0_ref3e1grm1* c_1, Backend_0_dis5o5k5u1 backend_2);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12);
extern void eQwasmovedQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81(Finding_0_dectcgkg81* dest_0);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
static inline string_0_sysvq0asl* getQ_8_Io06vsh1_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* s_49, NI64 i_23);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern void eQdestroy_1_Ivioh0a_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_11);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern seq_0_Ixdx2fh1_alg6wab0a singleAnswerCases_0_dectcgkg81(void);
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
extern NB8 hasArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixRank_1_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_14, NF64 rtol_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixRank_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_13);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pinv_1_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_17, NF64 rtol_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pinv_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_16);
extern RefArray_0_ref3e1grm1 eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* src_0);
extern NB8 isComplexDtype_0_ref3e1grm1(string_0_sysvq0asl dtype_1);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
extern NB8 isSingle_0_ref3e1grm1(string_0_sysvq0asl dtype_2);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iob1gro_ask8eew22(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 a_23);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I3vc22c1_ask8eew22(openArray_0_I8jqt5c1_ask5c81m5 x_8, Backend_0_dis5o5k5u1 backend_2);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iay5ndd_ask8eew22(X60Qt_0_IAarrayAfS64ZS3_ask8eew22 a_24);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
extern seq_0_Iylyr1x_funtz6gny atQ_0_Itc463g_tes0spfyb(X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb a_17);
static inline openArray_0_I3jo71a1_priyr5l701 toOpenArray_1_Imvtbm91_priyr5l701(seq_0_Iylyr1x_funtz6gny* s_31);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ivxs1if_tes7afvkn1(openArray_0_I3jo71a1_priyr5l701 x_10, Backend_0_dis5o5k5u1 backend_5);
extern void eQdestroy_1_I6atjoi1_funtz6gny(seq_0_Iylyr1x_funtz6gny s_141);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm T_5_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_95);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern seq_0_Iysn62v1_con0ljxz8 atQ_0_Ivk17uy_tes0spfyb(X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1 a_14);
static inline openArray_0_Iley2vg1_bufycwoyy1 toOpenArray_1_Ip9ec59_con0ljxz8(seq_0_Iysn62v1_con0ljxz8* s_68);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Id7u7yw_tes0spfyb(openArray_0_Iley2vg1_bufycwoyy1 x_21, Backend_0_dis5o5k5u1 backend_17);
extern void eQdestroy_1_Il9fjhi1_con0ljxz8(seq_0_Iysn62v1_con0ljxz8 s_165);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern N_NOINLINE void X60Qini_0_jud0a8e9p1(void);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I4087117170842337005_tesezf4bj = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "full_matrices"}
;
LongString_0_sysvq0asl const strlit_0_I3660147316711925299_tesezf4bj = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "matrix_rank"}
;
LongString_0_sysvq0asl const strlit_0_I3191375424906675795_tesezf4bj = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "ERROR matrix_rank "}
;
LongString_0_sysvq0asl const strlit_0_I18212015627070723100_tesezf4bj = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "ERROR pinv "}
;
NB8 X60QiniGuard_0_tesezf4bj;
NB8 allFinite_0_tesezf4bj(RefCase_0_ref3e1grm1* c_0){
  NB8 result_0;
  result_0 = NIM_TRUE;
  RefArray_0_ref3e1grm1 X60Qx_0 = arrayArg_0_ref3e1grm1((&(*c_0)), (string_0_sysvq0asl){
    .bytes_0 = 30721ull, .more_0 = NIM_NIL}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_1;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_1 = (&X60Qx_0.f_0);
    {
      NF64* X60QxX60Qh_3;
      {
        {
          X60QxX60Qh_3 = (*sX60Qh_1).data_0;
          returnLabelX60Qh_7: ;}}
      X60Qx_1 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = X60QxX60Qh_3, .len_0 = (*sX60Qh_1).len_0}
      ;
      returnLabelX60Qh_4: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = X60Qx_1.len_0;
        returnLabelX60Qh_10: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_2;
          {
            {
              X60Qii_2 = (&X60Qx_1.a_0[X60Qii_0]);
              returnLabelX60Qh_14: ;}}
          {
            if  ((!(((NF64)((*X60Qii_2) - (*X60Qii_2))) == 0.0))) {
              {
                result_0 = NIM_FALSE;}}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = X60Qx_1.len_0;
            returnLabelX60Qh_17: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_0));
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_tes5qf0171 answered_0_tesezf4bj(RefCase_0_ref3e1grm1* c_1, Backend_0_dis5o5k5u1 backend_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_tes5qf0171 result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_0_tesezf4bj((&result_2));
  result_2.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_1 = given_0_ans73xenm((&(*c_1)), (string_0_sysvq0asl){
    .bytes_0 = 30721ull, .more_0 = NIM_NIL}
  , backend_0);
  if  (x_1.fld_0) {
    result_2.fld_0 = x_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_2;}
  ;
  seq_0_I0tuylb_ans73xenm* X60Qlhs_0 = (&result_2.fld_1);
  eQdestroy_1_Iyihpmo1_ans73xenm((*X60Qlhs_0));
  seq_0_I0tuylb_ans73xenm X60Qxc_0 = newSeqUninit_0_Imja46cX60Qbody_0_tesezf4bj(IL64(0));
  (*X60Qlhs_0) = X60Qxc_0;
  NB8 X60Qx_2 = eqQ_21_sysvq0asl((*c_1).function_0, (string_0_sysvq0asl){
    .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_2) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm e_0 = eigh_0_deceqey121(x_1.fld_1);
      if  (e_0.fld_0) {
        result_2.fld_0 = e_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
        exc_0_sysvq0asl = X60QexitExc_1;
        return result_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_3 = values_1_bachjlq201(e_0.fld_1.fld_0);
      if  (X60Qx_3.fld_0) {
        result_2.fld_0 = X60Qx_3.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_3));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
        exc_0_sysvq0asl = X60QexitExc_2;
        return result_2;}
      ;
      RefArray_0_ref3e1grm1 X60Qx_4 = toRef_0_ans73xenm((&X60Qx_3.fld_1));
      RefArg_0_ref3e1grm1 X60Qx_5 = part_0_dectcgkg81((string_0_sysvq0asl){
        .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
      , (&X60Qx_4));
      RefArg_0_ref3e1grm1 X60Qtmp_1 = X60Qx_5;
      eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_5));
      add_0_I20up3f1_ref3e1grm1((&result_2.fld_1), X60Qtmp_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_6 = values_1_bachjlq201(e_0.fld_1.fld_1);
      if  (X60Qx_6.fld_0) {
        result_2.fld_0 = X60Qx_6.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_6));
        eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_5));
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_4));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_3));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
        exc_0_sysvq0asl = X60QexitExc_3;
        return result_2;}
      ;
      RefArray_0_ref3e1grm1 X60Qx_7 = toRef_0_ans73xenm((&X60Qx_6.fld_1));
      RefArg_0_ref3e1grm1 X60Qx_8 = part_0_dectcgkg81((string_0_sysvq0asl){
        .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
      , (&X60Qx_7));
      RefArg_0_ref3e1grm1 X60Qtmp_2 = X60Qx_8;
      eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_8));
      add_0_I20up3f1_ref3e1grm1((&result_2.fld_1), X60Qtmp_2);
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_10 = eigvalsh_0_deceqey121(x_1.fld_1);
        if  (X60Qx_10.fld_0) {
          result_2.fld_0 = X60Qx_10.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_10);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_8));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_7));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_6));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_5));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_4));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_3));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
          exc_0_sysvq0asl = X60QexitExc_4;
          return result_2;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_11 = values_1_bachjlq201(X60Qx_10.fld_1);
        if  (X60Qx_11.fld_0) {
          result_2.fld_0 = X60Qx_11.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_11));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_10);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_8));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_7));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_6));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_5));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_4));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_3));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
          exc_0_sysvq0asl = X60QexitExc_5;
          return result_2;}
        ;
        RefArray_0_ref3e1grm1 X60Qx_12 = toRef_0_ans73xenm((&X60Qx_11.fld_1));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_13 = values_1_bachjlq201(e_0.fld_1.fld_0);
        if  (X60Qx_13.fld_0) {
          result_2.fld_0 = X60Qx_13.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_13));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_12));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_11));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_10);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_8));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_7));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_6));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_5));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_4));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_3));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
          exc_0_sysvq0asl = X60QexitExc_6;
          return result_2;}
        ;
        RefArray_0_ref3e1grm1 X60Qx_14 = toRef_0_ans73xenm((&X60Qx_13.fld_1));
        NF64 X60Qx_15 = apart_0_ref3e1grm1((&X60Qx_12), (&X60Qx_14));
        if  (X60Qx_15 == 0.0) {
          {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_14));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_13));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_12));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_11));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_10);
            exc_0_sysvq0asl = X60QexitExc_7;
            goto X60QL_9;}}
        ;
        {
          NB8 X60Qx_16 = allFinite_0_tesezf4bj((&(*c_1)));
          if  ((!X60Qx_16)) {
            {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_13));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_12));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_11));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_10);
              exc_0_sysvq0asl = X60QexitExc_8;
              goto X60QL_9;}}
          ;}
        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        );
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_14));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_13));
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_12));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_11));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_10);}
      X60QL_9: ;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_8));
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_7));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_6));
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_5));
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_4));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_3));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_0);}}
  else {
    {
      NB8 X60Qx_17 = eqQ_21_sysvq0asl((*c_1).function_0, (string_0_sysvq0asl){
        .bytes_0 = 1685484291ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_17) {
        {
          RefArg_0_ref3e1grm1 X60Qx_18 = arg_0_ref3e1grm1((&(*c_1)), (string_0_sysvq0asl){
            .bytes_0 = 7020372313421211390ull, .more_0 = (&strlit_0_I4087117170842337005_tesezf4bj)}
          );
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 d_0 = svd_0_deceqey121(x_1.fld_1, X60Qx_18.boolValue_0);
          if  (d_0.fld_0) {
            result_2.fld_0 = d_0.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&d_0));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_18));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
            exc_0_sysvq0asl = X60QexitExc_9;
            return result_2;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_19 = values_1_bachjlq201(d_0.fld_1.fld_0);
          if  (X60Qx_19.fld_0) {
            result_2.fld_0 = X60Qx_19.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&d_0));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_18));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
            exc_0_sysvq0asl = X60QexitExc_10;
            return result_2;}
          ;
          RefArray_0_ref3e1grm1 X60Qx_20 = toRef_0_ans73xenm((&X60Qx_19.fld_1));
          RefArg_0_ref3e1grm1 X60Qx_21 = part_0_dectcgkg81((string_0_sysvq0asl){
            .bytes_0 = 21761ull, .more_0 = NIM_NIL}
          , (&X60Qx_20));
          RefArg_0_ref3e1grm1 X60Qtmp_3 = X60Qx_21;
          eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_21));
          add_0_I20up3f1_ref3e1grm1((&result_2.fld_1), X60Qtmp_3);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_22 = values_1_bachjlq201(d_0.fld_1.fld_1);
          if  (X60Qx_22.fld_0) {
            result_2.fld_0 = X60Qx_22.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_22));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_21));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_20));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&d_0));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_18));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
            exc_0_sysvq0asl = X60QexitExc_11;
            return result_2;}
          ;
          RefArray_0_ref3e1grm1 X60Qx_23 = toRef_0_ans73xenm((&X60Qx_22.fld_1));
          RefArg_0_ref3e1grm1 X60Qx_24 = part_0_dectcgkg81((string_0_sysvq0asl){
            .bytes_0 = 21249ull, .more_0 = NIM_NIL}
          , (&X60Qx_23));
          RefArg_0_ref3e1grm1 X60Qtmp_4 = X60Qx_24;
          eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_24));
          add_0_I20up3f1_ref3e1grm1((&result_2.fld_1), X60Qtmp_4);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_25 = values_1_bachjlq201(d_0.fld_1.fld_2);
          if  (X60Qx_25.fld_0) {
            result_2.fld_0 = X60Qx_25.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_25));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_24));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_23));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_22));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_21));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_20));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&d_0));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_18));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
            exc_0_sysvq0asl = X60QexitExc_12;
            return result_2;}
          ;
          RefArray_0_ref3e1grm1 X60Qx_26 = toRef_0_ans73xenm((&X60Qx_25.fld_1));
          RefArg_0_ref3e1grm1 X60Qx_27 = part_0_dectcgkg81((string_0_sysvq0asl){
            .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
          , (&X60Qx_26));
          RefArg_0_ref3e1grm1 X60Qtmp_5 = X60Qx_27;
          eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_27));
          add_0_I20up3f1_ref3e1grm1((&result_2.fld_1), X60Qtmp_5);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = svdvals_0_deceqey121(x_1.fld_1);
          if  (X60Qx_28.fld_0) {
            result_2.fld_0 = X60Qx_28.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_28);
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_27));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_26));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_25));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_24));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_23));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_22));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_21));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_20));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&d_0));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_18));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
            exc_0_sysvq0asl = X60QexitExc_13;
            return result_2;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_29 = values_1_bachjlq201(X60Qx_28.fld_1);
          if  (X60Qx_29.fld_0) {
            result_2.fld_0 = X60Qx_29.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_29));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_28);
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_27));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_26));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_25));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_24));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_23));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_22));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_21));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_20));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&d_0));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_18));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
            exc_0_sysvq0asl = X60QexitExc_14;
            return result_2;}
          ;
          RefArray_0_ref3e1grm1 X60Qx_30 = toRef_0_ans73xenm((&X60Qx_29.fld_1));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_31 = values_1_bachjlq201(d_0.fld_1.fld_1);
          if  (X60Qx_31.fld_0) {
            result_2.fld_0 = X60Qx_31.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_31));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_30));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_29));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_28);
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_27));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_26));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_25));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_24));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_23));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_22));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_21));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_20));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&d_0));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_18));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
            exc_0_sysvq0asl = X60QexitExc_15;
            return result_2;}
          ;
          RefArray_0_ref3e1grm1 X60Qx_32 = toRef_0_ans73xenm((&X60Qx_31.fld_1));
          NF64 X60Qx_33 = apart_0_ref3e1grm1((&X60Qx_30), (&X60Qx_32));
          if  ((!(X60Qx_33 == 0.0))) {
            {
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}}
          ;
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_32));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_31));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_30));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_29));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_28);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_27));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_26));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_25));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_24));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_23));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_22));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_21));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_20));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_19));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&d_0));
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_18));}}
      else {
        {
          NB8 X60Qx_34 = eqQ_21_sysvq0asl((*c_1).function_0, (string_0_sysvq0asl){
            .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
          );
          if  (X60Qx_34) {
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm e_1 = eig_0_deceqey121(x_1.fld_1);
              if  (e_1.fld_0) {
                result_2.fld_0 = e_1.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_1);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
                exc_0_sysvq0asl = X60QexitExc_16;
                return result_2;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_35 = values_1_bachjlq201(e_1.fld_1.fld_0);
              if  (X60Qx_35.fld_0) {
                result_2.fld_0 = X60Qx_35.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_35));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_1);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
                exc_0_sysvq0asl = X60QexitExc_17;
                return result_2;}
              ;
              RefArray_0_ref3e1grm1 X60Qx_36 = toRef_0_ans73xenm((&X60Qx_35.fld_1));
              RefArg_0_ref3e1grm1 X60Qx_37 = part_0_dectcgkg81((string_0_sysvq0asl){
                .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
              , (&X60Qx_36));
              RefArg_0_ref3e1grm1 X60Qtmp_6 = X60Qx_37;
              eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_37));
              add_0_I20up3f1_ref3e1grm1((&result_2.fld_1), X60Qtmp_6);
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_38 = values_1_bachjlq201(e_1.fld_1.fld_1);
              if  (X60Qx_38.fld_0) {
                result_2.fld_0 = X60Qx_38.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_38));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_37));
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_36));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_35));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_1);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
                exc_0_sysvq0asl = X60QexitExc_18;
                return result_2;}
              ;
              RefArray_0_ref3e1grm1 X60Qx_39 = toRef_0_ans73xenm((&X60Qx_38.fld_1));
              RefArg_0_ref3e1grm1 X60Qx_40 = part_0_dectcgkg81((string_0_sysvq0asl){
                .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
              , (&X60Qx_39));
              RefArg_0_ref3e1grm1 X60Qtmp_7 = X60Qx_40;
              eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_40));
              add_0_I20up3f1_ref3e1grm1((&result_2.fld_1), X60Qtmp_7);
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_41 = eigvals_0_deceqey121(x_1.fld_1);
              if  (X60Qx_41.fld_0) {
                result_2.fld_0 = X60Qx_41.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_41);
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_40));
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_39));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_38));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_37));
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_36));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_35));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_1);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
                exc_0_sysvq0asl = X60QexitExc_19;
                return result_2;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_42 = values_1_bachjlq201(X60Qx_41.fld_1);
              if  (X60Qx_42.fld_0) {
                result_2.fld_0 = X60Qx_42.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_42));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_41);
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_40));
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_39));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_38));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_37));
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_36));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_35));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_1);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
                exc_0_sysvq0asl = X60QexitExc_20;
                return result_2;}
              ;
              RefArray_0_ref3e1grm1 alone_0 = toRef_0_ans73xenm((&X60Qx_42.fld_1));
              {
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_45 = values_1_bachjlq201(e_1.fld_1.fld_0);
                if  (X60Qx_45.fld_0) {
                  result_2.fld_0 = X60Qx_45.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_45));
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&alone_0));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_42));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_41);
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_40));
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_39));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_38));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_37));
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_36));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_35));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_1);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
                  exc_0_sysvq0asl = X60QexitExc_21;
                  return result_2;}
                ;
                RefArray_0_ref3e1grm1 X60Qx_46 = toRef_0_ans73xenm((&X60Qx_45.fld_1));
                NB8 X60Qx_47 = eqQ_25_Ijcncfz_tes4tkhti1(alone_0.f_0, X60Qx_46.f_0);
                if  ((!X60Qx_47)) {
                  {
                    goto X60QL_44;}}
                ;
                {
                  DType_0_dtyez3dct1 X60Qx_48 = dtype_0_bachjlq201(e_1.fld_1.fld_0);
                  string_0_sysvq0asl X60Qx_49 = name_0_dtyez3dct1(X60Qx_48);
                  NB8 X60Qx_50 = eqQ_21_sysvq0asl(alone_0.dtype_0, X60Qx_49);
                  if  (X60Qx_50) {
                    {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      nimStrDestroy(X60Qx_49);
                      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_46));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_45));
                      exc_0_sysvq0asl = X60QexitExc_22;
                      goto X60QL_43;}}
                  ;
                  nimStrDestroy(X60Qx_49);}
                X60QL_44: ;
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_46));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_45));}
              X60QL_43: ;
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&alone_0));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_42));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_41);
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_40));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_39));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_38));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_37));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_36));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_35));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(e_1);}}
          else {
            {
              RefArg_0_ref3e1grm1 X60Qx_51 = arg_0_ref3e1grm1((&(*c_1)), (string_0_sysvq0asl){
                .bytes_0 = 435476720900ull, .more_0 = NIM_NIL}
              );
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm d_1 = qr_0_deceqey121(x_1.fld_1, X60Qx_51.str_0);
              if  (d_1.fld_0) {
                result_2.fld_0 = d_1.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(d_1);
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_51));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
                exc_0_sysvq0asl = X60QexitExc_23;
                return result_2;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_52 = values_1_bachjlq201(d_1.fld_1.fld_0);
              if  (X60Qx_52.fld_0) {
                result_2.fld_0 = X60Qx_52.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_52));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(d_1);
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_51));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
                exc_0_sysvq0asl = X60QexitExc_24;
                return result_2;}
              ;
              RefArray_0_ref3e1grm1 X60Qx_53 = toRef_0_ans73xenm((&X60Qx_52.fld_1));
              RefArg_0_ref3e1grm1 X60Qx_54 = part_0_dectcgkg81((string_0_sysvq0asl){
                .bytes_0 = 20737ull, .more_0 = NIM_NIL}
              , (&X60Qx_53));
              RefArg_0_ref3e1grm1 X60Qtmp_8 = X60Qx_54;
              eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_54));
              add_0_I20up3f1_ref3e1grm1((&result_2.fld_1), X60Qtmp_8);
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_55 = values_1_bachjlq201(d_1.fld_1.fld_1);
              if  (X60Qx_55.fld_0) {
                result_2.fld_0 = X60Qx_55.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_55));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_54));
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_53));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_52));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(d_1);
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_51));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
                exc_0_sysvq0asl = X60QexitExc_25;
                return result_2;}
              ;
              RefArray_0_ref3e1grm1 X60Qx_56 = toRef_0_ans73xenm((&X60Qx_55.fld_1));
              RefArg_0_ref3e1grm1 X60Qx_57 = part_0_dectcgkg81((string_0_sysvq0asl){
                .bytes_0 = 20993ull, .more_0 = NIM_NIL}
              , (&X60Qx_56));
              RefArg_0_ref3e1grm1 X60Qtmp_9 = X60Qx_57;
              add_0_I20up3f1_ref3e1grm1((&result_2.fld_1), X60Qtmp_9);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_56));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_55));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_54));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_53));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qx_52));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(d_1);
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_51));}}
          ;}}
      ;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(x_1);
  exc_0_sysvq0asl = X60QexitExc_26;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_tes5qf0171 judged_0_tesezf4bj(RefCase_0_ref3e1grm1* c_2, Backend_0_dis5o5k5u1 backend_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_tes5qf0171 result_3;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_0_tesezf4bj((&result_3));
  result_3.fld_0 = IL64(0);
  seq_0_I0tuylb_ans73xenm got_0 = newSeqUninit_0_Imja46cX60Qbody_0_tesezf4bj(IL64(0));
  ErrorCode_0_sysvq0asl X60Qcode_1;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_tes5qf0171 X60QcanRaise_2 = answered_0_tesezf4bj((&(*c_2)), backend_1);
      if  (X60QcanRaise_2.fld_0) {
        X60Qcode_1 = X60QcanRaise_2.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_0_tesezf4bj(X60QcanRaise_2);
        exc_0_sysvq0asl = X60QexitExc_27;
        goto X60Qexlab_0;}
      ;
      got_0 = X60QcanRaise_2.fld_1;
      eQwasMoved_1_I3w89lf_ans73xenm((&X60QcanRaise_2.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_0_tesezf4bj(X60QcanRaise_2);}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_1 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_1 != NIM_NIL))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      NB8 X60Qxc_1;
      Rtti_0_sysvq0asl* X60QvtableTemp_0;
      if  (((void*)X60Qerr_1) == NIM_NIL) {
        X60Qxc_1 = NIM_TRUE;}
      else {
        X60QvtableTemp_0 = (*X60Qerr_1).d_00.Q.vt_00;
        NB8 X60Qxc_2;
        if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
          X60Qxc_2 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_2 = NIM_FALSE;}
        ;
        X60Qxc_1 = X60Qxc_2;}
      ;
      if  ((!X60Qxc_1)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        RefArg_0_ref3e1grm1 X60Qx_58 = refused_0_dectcgkg81();
        RefArg_0_ref3e1grm1 X60Qtmp_10 = X60Qx_58;
        eQdestroy_1_Iyihpmo1_ans73xenm(got_0);
        got_0 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
          .a = {
            X60Qtmp_10}}
        );}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_1;
        result_3.fld_0 = X60Qcode_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iyihpmo1_ans73xenm(got_0);
        exc_0_sysvq0asl = X60QexitExc_28;
        return result_3;}
      XC2QXB4Qce_2: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_1);}}
  X60Qexend_1: ;
  Finding_0_dectcgkg81* X60Qlhs_11 = (&result_3.fld_1);
  eQdestroyQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81((&(*X60Qlhs_11)));
  Finding_0_dectcgkg81 X60Qxc_3 = judge_0_dectcgkg81((&(*c_2)), got_0);
  (*X60Qlhs_11) = X60Qxc_3;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iyihpmo1_ans73xenm(got_0);
  exc_0_sysvq0asl = X60QexitExc_29;
  return result_3;}
NI64 testDecompositions_0_tesezf4bj(Backend_0_dis5o5k5u1 backend_2){
  NI64 result_4;
  result_4 = IL64(0);
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_59 = decompositionCases_0_dectcgkg81();
  openArray_0_Ig73pnk_alg6wab0a X60Qx_60 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qx_59));
  {
    NI64 X60Qii_4 = IL64(0);
    NI64 X60Qii_5 = len_6_Igv2wyu1_con0ljxz8(X60Qx_60);
    if  (X60Qii_4 < X60Qii_5) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_6 = getQ_11_IggvztrX60Qbody_0_tesezf4bj(X60Qx_60, X60Qii_4);
          {
            RefFile_0_ref3e1grm1 X60Qii_8 = parseReference_0_ref3e1grm1((*X60Qii_6));
            {
              NB8 X60Qii_9 = eqQ_21_sysvq0asl(X60Qii_8.function_0, (string_0_sysvq0asl){
                .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
              );
              if  (X60Qii_9) {
                {
                  goto X60Qii_13;}}
              ;
              {
                NB8 X60Qii_10 = eqQ_21_sysvq0asl(X60Qii_8.function_0, (string_0_sysvq0asl){
                  .bytes_0 = 1685484291ull, .more_0 = NIM_NIL}
                );
                if  (X60Qii_10) {
                  {
                    goto X60Qii_13;}}
                ;}
              {
                NB8 X60Qii_11 = eqQ_21_sysvq0asl(X60Qii_8.function_0, (string_0_sysvq0asl){
                  .bytes_0 = 7500034ull, .more_0 = NIM_NIL}
                );
                if  (X60Qii_11) {
                  {
                    goto X60Qii_13;}}
                ;}
              {
                NB8 X60Qii_12 = eqQ_21_sysvq0asl(X60Qii_8.function_0, (string_0_sysvq0asl){
                  .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_12)) {
                  {
                    goto X60Qii_39;}}
                ;}
              X60Qii_13: ;
              openArray_0_Is78vjs1_con0ljxz8 X60Qii_14 = toOpenArray_1_I95j6tz_con0ljxz8((&X60Qii_8.cases_0));
              {
                NI64 X60Qii_40 = IL64(0);
                NI64 X60Qii_41 = len_6_Ijtdt35_con0ljxz8(X60Qii_14);
                if  (X60Qii_40 < X60Qii_41) {
                  while  (NIM_TRUE) {
                    {
                      RefCase_0_ref3e1grm1* X60Qii_42 = getQ_11_Iq4ir5q1X60Qbody_0_tesezf4bj(X60Qii_14, X60Qii_40);
                      {
                        {
                          {
                            NB8 X60Qii_44 = heldBy_0_ans73xenm((&(*X60Qii_42)), backend_2);
                            if  ((!X60Qii_44)) {
                              {
                                goto X60Qii_47;}}
                            ;
                            {
                              NB8 X60Qii_45 = eqQ_21_sysvq0asl((*X60Qii_42).function_0, (string_0_sysvq0asl){
                                .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
                              );
                              if  ((!X60Qii_45)) {
                                {
                                  goto X60Qii_48;}}
                              ;}
                            {
                              NB8 X60Qii_46 = held_0_defnmf4di(IL64(11), backend_2);
                              if  (X60Qii_46) {
                                {
                                  goto X60Qii_48;}}
                              ;}
                            X60Qii_47: ;
                            goto X60Qii_65;}
                          X60Qii_48: ;
                          seq_0_Ixdx2fh1_alg6wab0a X60Qii_49 = newSeqUninit_0_Im3cqd9X60Qbody_0_tesezf4bj(IL64(0));
                          seq_0_Ixdx2fh1_alg6wab0a X60Qtmp_12 = X60Qii_49;
                          eQwasMoved_1_I5vdnla_alg6wab0a((&X60Qii_49));
                          Finding_0_dectcgkg81 X60Qii_50 = (Finding_0_dectcgkg81){
                            .ok_0 = NIM_FALSE, .back_0 = 0.0, .square_0 = 0.0, .values_0 = 0.0, .problems_0 = X60Qtmp_12}
                          ;
                          ErrorCode_0_sysvq0asl X60Qii_51;
                          {
                            {
                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_tes5qf0171 X60QcanRaise_2 = judged_0_tesezf4bj((&(*X60Qii_42)), backend_2);
                              if  (X60QcanRaise_2.fld_0) {
                                X60Qii_51 = X60QcanRaise_2.fld_0;
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_0_tesezf4bj((&X60QcanRaise_2));
                                exc_0_sysvq0asl = X60QexitExc_30;
                                goto X60Qexlab_0;}
                              ;
                              X60Qii_50 = X60QcanRaise_2.fld_1;
                              eQwasmovedQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81((&X60QcanRaise_2.fld_1));
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_0_tesezf4bj((&X60QcanRaise_2));}}
                          goto X60Qexend_1;
                          X60Qexlab_0: ;
                          {
                            {
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qii_52 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
                              eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
                              exc_0_sysvq0asl = NIM_NIL;
                              if  ((!NIM_FALSE)) {
                                {
                                  failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                                    .bytes_0 = 0ull, .more_0 = NIM_NIL}
                                  );}}
                              ;
                              eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qii_52);}}
                          X60Qexend_1: ;
                          if  ((!X60Qii_50.ok_0)) {
                            {
                              string_0_sysvq0asl X60Qii_53 = nimStrDup((*X60Qii_42).function_0);
                              string_0_sysvq0asl X60Qii_54 = nimStrDup((*X60Qii_42).label_0);
                              string_0_sysvq0asl* X60Qii_55 = getQ_8_Io06vsh1_dra68ls39((&X60Qii_50.problems_0), IL64(0));
                              string_0_sysvq0asl X60Qii_56 = nimStrDup((*X60Qii_55));
                              NI64 X60Qii_57 = len_4_sysvq0asl(X60Qii_53);
                              NI64 X60Qii_58 = len_4_sysvq0asl(X60Qii_54);
                              NI64 X60Qii_59 = len_4_sysvq0asl(X60Qii_56);
                              string_0_sysvq0asl X60Qii_60 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qii_57 + X60Qii_58)) + X60Qii_59)) + IL64(9))));
                              add_2_sysvq0asl((&X60Qii_60), (string_0_sysvq0asl){
                                .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
                              );
                              add_2_sysvq0asl((&X60Qii_60), X60Qii_53);
                              add_2_sysvq0asl((&X60Qii_60), (string_0_sysvq0asl){
                                .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                              );
                              add_2_sysvq0asl((&X60Qii_60), X60Qii_54);
                              add_2_sysvq0asl((&X60Qii_60), (string_0_sysvq0asl){
                                .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
                              );
                              add_2_sysvq0asl((&X60Qii_60), X60Qii_56);
                              write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_60);
                              write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                              nimStrDestroy(X60Qii_60);
                              nimStrDestroy(X60Qii_56);
                              nimStrDestroy(X60Qii_54);
                              nimStrDestroy(X60Qii_53);}}
                          ;
                          if  ((!X60Qii_50.ok_0)) {
                            {
                              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                                .bytes_0 = 0ull, .more_0 = NIM_NIL}
                              );}}
                          ;
                          if  ((!(X60Qii_50.back_0 < ((NF64)6.0)))) {
                            goto X60Qii_63;}
                          ;
                          X60Qii_61: ;
                          if  ((!(X60Qii_50.square_0 < ((NF64)6.0)))) {
                            goto X60Qii_63;}
                          ;
                          X60Qii_62: ;
                          if  (X60Qii_50.values_0 < ((NF64)6.0)) {
                            goto X60Qii_64;}
                          ;
                          X60Qii_63: ;
                          {
                            failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                              .bytes_0 = 0ull, .more_0 = NIM_NIL}
                            );}
                          X60Qii_64: ;
                          result_4 = ((NI64)(result_4 + IL64(1)));
                          eQdestroyQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_50));
                          eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_49);}
                        X60Qii_65: ;}
                      X60Qii_40 = ((NI64)(X60Qii_40 + IL64(1)));}
                    X60Qii_41 = len_6_Ijtdt35_con0ljxz8(X60Qii_14);
                    if (!(X60Qii_40 < X60Qii_41)) break;}}
                ;
                X60Qii_43: ;}
              X60Qii_38: ;}
            X60Qii_39: ;
            eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));}
          X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
        X60Qii_5 = len_6_Igv2wyu1_con0ljxz8(X60Qx_60);
        if (!(X60Qii_4 < X60Qii_5)) break;}}
    ;
    X60Qii_7: ;}
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_59);
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 testSingleAnswers_0_tesezf4bj(Backend_0_dis5o5k5u1 backend_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_7;
  result_7.fld_0 = IL64(0);
  result_7.fld_1 = IL64(0);
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_78 = singleAnswerCases_0_dectcgkg81();
  openArray_0_Ig73pnk_alg6wab0a X60Qx_79 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qx_78));
  {
    NI64 X60Qii_66 = IL64(0);
    NI64 X60Qii_67 = len_6_Igv2wyu1_con0ljxz8(X60Qx_79);
    if  (X60Qii_66 < X60Qii_67) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_68 = getQ_11_IggvztrX60Qbody_0_tesezf4bj(X60Qx_79, X60Qii_66);
          {
            RefFile_0_ref3e1grm1 X60Qii_70 = parseReference_0_ref3e1grm1((*X60Qii_68));
            NI64 X60Qii_71 = len_3_Ixq6taz_alg6wab0a(X60Qii_70.problems_0);
            if  ((!(X60Qii_71 == IL64(0)))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            openArray_0_Is78vjs1_con0ljxz8 X60Qii_72 = toOpenArray_1_I95j6tz_con0ljxz8((&X60Qii_70.cases_0));
            {
              NI64 X60Qii_126 = IL64(0);
              NI64 X60Qii_127 = len_6_Ijtdt35_con0ljxz8(X60Qii_72);
              if  (X60Qii_126 < X60Qii_127) {
                while  (NIM_TRUE) {
                  {
                    RefCase_0_ref3e1grm1* X60Qii_128 = getQ_11_Iq4ir5q1X60Qbody_0_tesezf4bj(X60Qii_72, X60Qii_126);
                    {
                      {
                        NB8 X60Qii_130 = heldBy_0_ans73xenm((&(*X60Qii_128)), backend_3);
                        if  ((!X60Qii_130)) {
                          {
                            goto X60Qii_180;}}
                        ;
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_131 = given_0_ans73xenm((&(*X60Qii_128)), (string_0_sysvq0asl){
                          .bytes_0 = 30721ull, .more_0 = NIM_NIL}
                        , backend_3);
                        if  (X60Qii_131.fld_0) {
                          result_7.fld_0 = X60Qii_131.fld_0;
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_131);
                          eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_70));
                          eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_78);
                          exc_0_sysvq0asl = X60QexitExc_31;
                          return result_7;}
                        ;
                        RefArray_0_ref3e1grm1 X60Qii_132 = answer_0_ref3e1grm1((&(*X60Qii_128)), (string_0_sysvq0asl){
                          .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
                        );
                        NB8 X60Qii_133 = eqQ_21_sysvq0asl(X60Qii_70.function_0, (string_0_sysvq0asl){
                          .bytes_0 = 6879364371108163070ull, .more_0 = (&strlit_0_I3660147316711925299_tesezf4bj)}
                        );
                        if  (X60Qii_133) {
                          {
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_134;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj((&X60Qii_134));
                            NB8 X60Qii_135 = hasArg_0_ref3e1grm1((&(*X60Qii_128)), (string_0_sysvq0asl){
                              .bytes_0 = 465726370308ull, .more_0 = NIM_NIL}
                            );
                            if  (X60Qii_135) {
                              {
                                RefArg_0_ref3e1grm1 X60Qii_136 = arg_0_ref3e1grm1((&(*X60Qii_128)), (string_0_sysvq0asl){
                                  .bytes_0 = 465726370308ull, .more_0 = NIM_NIL}
                                );
                                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_137 = matrixRank_1_deceqey121(X60Qii_131.fld_1, X60Qii_136.floatValue_0);
                                if  (X60Qii_137.fld_0) {
                                  result_7.fld_0 = X60Qii_137.fld_0;
                                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
                                  exc_0_sysvq0asl = NIM_NIL;
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_137);
                                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_136));
                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_134);
                                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_132));
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_131);
                                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_70));
                                  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_78);
                                  exc_0_sysvq0asl = X60QexitExc_32;
                                  return result_7;}
                                ;
                                X60Qii_134 = X60Qii_137.fld_1;
                                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj((&X60Qii_137.fld_1));
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_137);
                                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_136));}}
                            else {
                              {
                                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_138 = matrixRank_0_deceqey121(X60Qii_131.fld_1);
                                if  (X60Qii_138.fld_0) {
                                  result_7.fld_0 = X60Qii_138.fld_0;
                                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
                                  exc_0_sysvq0asl = NIM_NIL;
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_138);
                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_134);
                                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_132));
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_131);
                                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_70));
                                  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_78);
                                  exc_0_sysvq0asl = X60QexitExc_33;
                                  return result_7;}
                                ;
                                X60Qii_134 = X60Qii_138.fld_1;
                                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj((&X60Qii_138.fld_1));
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_138);}}
                            ;
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_139 = X60Qii_134;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj((&X60Qii_134));
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_140 = values_1_bachjlq201(X60Qii_139);
                            if  (X60Qii_140.fld_0) {
                              result_7.fld_0 = X60Qii_140.fld_0;
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qii_140));
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_139);
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_134);
                              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_132));
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_131);
                              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_70));
                              eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_78);
                              exc_0_sysvq0asl = X60QexitExc_34;
                              return result_7;}
                            ;
                            RefArray_0_ref3e1grm1 X60Qii_141 = toRef_0_ans73xenm((&X60Qii_140.fld_1));
                            {
                              NB8 X60Qii_142 = eqQ_25_Iobtno91_con0ljxz8(X60Qii_141.i_0, X60Qii_132.i_0);
                              if  ((!X60Qii_142)) {
                                {
                                  goto X60Qii_144;}}
                              ;
                              {
                                NB8 X60Qii_143 = eqQ_25_Iobtno91_con0ljxz8(X60Qii_141.shape_0, X60Qii_132.shape_0);
                                if  (X60Qii_143) {
                                  {
                                    goto X60Qii_146;}}
                                ;}
                              X60Qii_144: ;
                              string_0_sysvq0asl X60Qii_145 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                                .bytes_0 = 7863375450025903614ull, .more_0 = (&strlit_0_I3191375424906675795_tesezf4bj)}
                              , (*X60Qii_128).label_0);
                              write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_145);
                              write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                              nimStrDestroy(X60Qii_145);}
                            X60Qii_146: ;
                            {
                              NB8 X60Qii_147 = eqQ_25_Iobtno91_con0ljxz8(X60Qii_141.i_0, X60Qii_132.i_0);
                              if  ((!X60Qii_147)) {
                                {
                                  goto X60Qii_152;}}
                              ;
                              {
                                NB8 X60Qii_148 = eqQ_25_Iobtno91_con0ljxz8(X60Qii_141.shape_0, X60Qii_132.shape_0);
                                if  ((!X60Qii_148)) {
                                  {
                                    goto X60Qii_152;}}
                                ;}
                              {
                                DType_0_dtyez3dct1 X60Qii_149 = fitted_0_defnmf4di(IL64(4), backend_3);
                                string_0_sysvq0asl X60Qii_150 = name_0_dtyez3dct1(X60Qii_149);
                                NB8 X60Qii_151 = eqQ_21_sysvq0asl(X60Qii_141.dtype_0, X60Qii_150);
                                if  (X60Qii_151) {
                                  {
                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
                                    exc_0_sysvq0asl = NIM_NIL;
                                    nimStrDestroy(X60Qii_150);
                                    exc_0_sysvq0asl = X60QexitExc_35;
                                    goto X60Qii_153;}}
                                ;
                                nimStrDestroy(X60Qii_150);}
                              X60Qii_152: ;
                              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                                .bytes_0 = 0ull, .more_0 = NIM_NIL}
                              );}
                            X60Qii_153: ;
                            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_141));
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qii_140));
                            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_139);
                            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_134);}}
                        else {
                          {
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_154;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj((&X60Qii_154));
                            NB8 X60Qii_155 = hasArg_0_ref3e1grm1((&(*X60Qii_128)), (string_0_sysvq0asl){
                              .bytes_0 = 465726370308ull, .more_0 = NIM_NIL}
                            );
                            if  (X60Qii_155) {
                              {
                                RefArg_0_ref3e1grm1 X60Qii_156 = arg_0_ref3e1grm1((&(*X60Qii_128)), (string_0_sysvq0asl){
                                  .bytes_0 = 465726370308ull, .more_0 = NIM_NIL}
                                );
                                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_157 = pinv_1_deceqey121(X60Qii_131.fld_1, X60Qii_156.floatValue_0);
                                if  (X60Qii_157.fld_0) {
                                  result_7.fld_0 = X60Qii_157.fld_0;
                                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
                                  exc_0_sysvq0asl = NIM_NIL;
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_157);
                                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_156));
                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_154);
                                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_132));
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_131);
                                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_70));
                                  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_78);
                                  exc_0_sysvq0asl = X60QexitExc_36;
                                  return result_7;}
                                ;
                                X60Qii_154 = X60Qii_157.fld_1;
                                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj((&X60Qii_157.fld_1));
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_157);
                                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_156));}}
                            else {
                              {
                                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_158 = pinv_0_deceqey121(X60Qii_131.fld_1);
                                if  (X60Qii_158.fld_0) {
                                  result_7.fld_0 = X60Qii_158.fld_0;
                                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
                                  exc_0_sysvq0asl = NIM_NIL;
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_158);
                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_154);
                                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_132));
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_131);
                                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_70));
                                  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_78);
                                  exc_0_sysvq0asl = X60QexitExc_37;
                                  return result_7;}
                                ;
                                X60Qii_154 = X60Qii_158.fld_1;
                                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj((&X60Qii_158.fld_1));
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_158);}}
                            ;
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_159 = X60Qii_154;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj((&X60Qii_154));
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_160 = values_1_bachjlq201(X60Qii_159);
                            if  (X60Qii_160.fld_0) {
                              result_7.fld_0 = X60Qii_160.fld_0;
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qii_160));
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_159);
                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_154);
                              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_132));
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_131);
                              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_70));
                              eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_78);
                              exc_0_sysvq0asl = X60QexitExc_38;
                              return result_7;}
                            ;
                            RefArray_0_ref3e1grm1 X60Qii_161 = toRef_0_ans73xenm((&X60Qii_160.fld_1));
                            RefArray_0_ref3e1grm1 X60Qii_162 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_132));
                            NB8 X60Qii_163 = isComplexDtype_0_ref3e1grm1(X60Qii_162.dtype_0);
                            if  (X60Qii_163) {
                              {
                                string_0_sysvq0asl* X60Qlhs_13 = (&X60Qii_161.dtype_0);
                                nimStrDestroy((*X60Qlhs_13));
                                (*X60Qlhs_13) = (string_0_sysvq0asl){
                                  .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
                                ;
                                string_0_sysvq0asl* X60Qlhs_14 = (&X60Qii_162.dtype_0);
                                nimStrDestroy((*X60Qlhs_14));
                                (*X60Qlhs_14) = (string_0_sysvq0asl){
                                  .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
                                ;
                                add_0_I8fahwb_ask5c81m5((&X60Qii_161.shape_0), IL64(2));
                                add_0_I8fahwb_ask5c81m5((&X60Qii_162.shape_0), IL64(2));}}
                            else {
                              {
                                NB8 X60Qii_164 = eqQ_21_sysvq0asl(X60Qii_162.dtype_0, (string_0_sysvq0asl){
                                  .bytes_0 = 3617362887538664967ull, .more_0 = NIM_NIL}
                                );
                                if  (X60Qii_164) {
                                  {
                                    string_0_sysvq0asl* X60Qlhs_15 = (&X60Qii_161.dtype_0);
                                    nimStrDestroy((*X60Qlhs_15));
                                    (*X60Qlhs_15) = (string_0_sysvq0asl){
                                      .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
                                    ;
                                    string_0_sysvq0asl* X60Qlhs_16 = (&X60Qii_162.dtype_0);
                                    nimStrDestroy((*X60Qlhs_16));
                                    (*X60Qlhs_16) = (string_0_sysvq0asl){
                                      .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
                                    ;}}
                                ;}}
                            ;
                            NF64 X60Qii_165;
                            {
                              NI64 X60Qii_166 = len_3_I9o6asf_ans73xenm(X60Qii_162.f_0);
                              if  ((!(X60Qii_166 == IL64(0)))) {
                                {
                                  goto X60Qii_168;}}
                              ;
                              {
                                NB8 X60Qii_167 = eqQ_25_Iobtno91_con0ljxz8(X60Qii_161.shape_0, X60Qii_162.shape_0);
                                if  ((!X60Qii_167)) {
                                  {
                                    goto X60Qii_168;}}
                                ;}
                              X60Qii_165 = 0.0;}
                            goto X60Qii_170;
                            X60Qii_168: ;
                            {
                              NF64 X60Qii_169 = apart_0_ref3e1grm1((&X60Qii_161), (&X60Qii_162));
                              X60Qii_165 = X60Qii_169;}
                            X60Qii_170: ;
                            NF64 X60Qii_171 = X60Qii_165;
                            NF64 X60Qii_172;
                            NB8 X60Qii_173 = isSingle_0_ref3e1grm1(X60Qii_132.dtype_0);
                            if  (X60Qii_173) {
                              {
                                X60Qii_172 = 0.0001;}}
                            else {
                              {
                                X60Qii_172 = 1e-11;}}
                            ;
                            NF64 X60Qii_174 = X60Qii_172;
                            if  ((!(X60Qii_171 <= X60Qii_174))) {
                              {
                                string_0_sysvq0asl X60Qii_175 = nimStrDup((*X60Qii_128).label_0);
                                string_0_sysvq0asl X60Qii_176 = dollarQ_8_sysvq0asl(X60Qii_171);
                                NI64 X60Qii_177 = len_4_sysvq0asl(X60Qii_175);
                                NI64 X60Qii_178 = len_4_sysvq0asl(X60Qii_176);
                                string_0_sysvq0asl X60Qii_179 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_177 + X60Qii_178)) + IL64(18))));
                                add_2_sysvq0asl((&X60Qii_179), (string_0_sysvq0asl){
                                  .bytes_0 = 8079548232139687422ull, .more_0 = (&strlit_0_I18212015627070723100_tesezf4bj)}
                                );
                                add_2_sysvq0asl((&X60Qii_179), X60Qii_175);
                                add_2_sysvq0asl((&X60Qii_179), (string_0_sysvq0asl){
                                  .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
                                );
                                add_2_sysvq0asl((&X60Qii_179), X60Qii_176);
                                add_2_sysvq0asl((&X60Qii_179), (string_0_sysvq0asl){
                                  .bytes_0 = 133459521642501ull, .more_0 = NIM_NIL}
                                );
                                write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_179);
                                write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                                nimStrDestroy(X60Qii_179);
                                nimStrDestroy(X60Qii_176);
                                nimStrDestroy(X60Qii_175);}}
                            ;
                            if  ((!(X60Qii_171 <= X60Qii_174))) {
                              {
                                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                                );}}
                            ;
                            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_162));
                            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_161));
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj((&X60Qii_160));
                            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_159);
                            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_154);}}
                        ;
                        result_7.fld_1 = ((NI64)(result_7.fld_1 + IL64(1)));
                        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_132));
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qii_131);}
                      X60Qii_180: ;}
                    X60Qii_126 = ((NI64)(X60Qii_126 + IL64(1)));}
                  X60Qii_127 = len_6_Ijtdt35_con0ljxz8(X60Qii_72);
                  if (!(X60Qii_126 < X60Qii_127)) break;}}
              ;
              X60Qii_129: ;}
            X60Qii_125: ;
            eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_70));}
          X60Qii_66 = ((NI64)(X60Qii_66 + IL64(1)));}
        X60Qii_67 = len_6_Igv2wyu1_con0ljxz8(X60Qx_79);
        if (!(X60Qii_66 < X60Qii_67)) break;}}
    ;
    X60Qii_69: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_78);
  exc_0_sysvq0asl = X60QexitExc_39;
  return result_7;}
ErrorCode_0_sysvq0asl testRefusals_0_tesezf4bj(Backend_0_dis5o5k5u1 backend_4){
  seq_0_Izimvvd1_ans73xenm X60Qx_120 = atQ_0_Iob1gro_ask8eew22((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
    .a = {
      1.0, 2.0}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_121 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_120));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm row_0 = asarray_0_I3vc22c1_ask8eew22(X60Qx_121, backend_4);
  if  (row_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
    exc_0_sysvq0asl = X60QexitExc_40;
    return row_0.fld_0;}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_122 = atQ_0_Iay5ndd_ask8eew22((X60Qt_0_IAarrayAfS64ZS3_ask8eew22){
    .a = {
      1.0, 2.0, 3.0}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_123 = atQ_0_Iay5ndd_ask8eew22((X60Qt_0_IAarrayAfS64ZS3_ask8eew22){
    .a = {
      4.0, 5.0, 6.0}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qtmp_17 = X60Qx_122;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_122));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_18 = X60Qx_123;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_123));
  seq_0_Iylyr1x_funtz6gny X60Qx_124 = atQ_0_Itc463g_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb){
    .a = {
      X60Qtmp_17, X60Qtmp_18}}
  );
  openArray_0_I3jo71a1_priyr5l701 X60Qx_125 = toOpenArray_1_Imvtbm91_priyr5l701((&X60Qx_124));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm wide_0 = asarray_0_Ivxs1if_tes7afvkn1(X60Qx_125, backend_4);
  if  (wide_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
    exc_0_sysvq0asl = X60QexitExc_41;
    return wide_0.fld_0;}
  ;
  {
    NB8 failed_0 = NIM_FALSE;
    ErrorCode_0_sysvq0asl X60Qcode_10;
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_128 = qr_0_deceqey121(row_0.fld_1, (string_0_sysvq0asl){
          .bytes_0 = 7234297732287263239ull, .more_0 = NIM_NIL}
        );
        if  (X60Qx_128.fld_0) {
          X60Qcode_10 = X60Qx_128.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_128);
          exc_0_sysvq0asl = X60QexitExc_42;
          goto X60Qexlab_0;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_128);}}
    goto X60Qexend_1;
    X60Qexlab_0: ;
    {
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_10 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
        exc_0_sysvq0asl = NIM_NIL;
        if  ((!(X60Qerr_10 != NIM_NIL))) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qcz_4: ;
        NB8 X60Qxc_4;
        Rtti_0_sysvq0asl* X60QvtableTemp_1;
        if  (((void*)X60Qerr_10) == NIM_NIL) {
          X60Qxc_4 = NIM_TRUE;}
        else {
          X60QvtableTemp_1 = (*X60Qerr_10).d_00.Q.vt_00;
          NB8 X60Qxc_5;
          if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
            X60Qxc_5 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
          else {
            X60Qxc_5 = NIM_FALSE;}
          ;
          X60Qxc_4 = X60Qxc_5;}
        ;
        if  ((!X60Qxc_4)) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qct_1: ;
        {
          failed_0 = NIM_TRUE;}
        goto XC2QXB4Qce_2;
        XC2QXB4Qcl_3: ;
        {
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = X60Qerr_10;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
          eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
          exc_0_sysvq0asl = X60QexitExc_43;
          return X60Qcode_10;}
        XC2QXB4Qce_2: ;
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_10);}}
    X60Qexend_1: ;
    if  ((!failed_0)) {
      {
        goto X60QL_127;}}
    ;
    {
      NB8 failed_1 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_11;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 X60Qx_129 = svd_0_deceqey121(row_0.fld_1, NIM_TRUE);
          if  (X60Qx_129.fld_0) {
            X60Qcode_11 = X60Qx_129.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&X60Qx_129));
            exc_0_sysvq0asl = X60QexitExc_44;
            goto X60Qexlab_2;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&X60Qx_129));}}
      goto X60Qexend_3;
      X60Qexlab_2: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_11 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_11 != NIM_NIL))) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qcz_8: ;
          NB8 X60Qxc_6;
          Rtti_0_sysvq0asl* X60QvtableTemp_2;
          if  (((void*)X60Qerr_11) == NIM_NIL) {
            X60Qxc_6 = NIM_TRUE;}
          else {
            X60QvtableTemp_2 = (*X60Qerr_11).d_00.Q.vt_00;
            NB8 X60Qxc_7;
            if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
              X60Qxc_7 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_7 = NIM_FALSE;}
            ;
            X60Qxc_6 = X60Qxc_7;}
          ;
          if  ((!X60Qxc_6)) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qct_5: ;
          {
            failed_1 = NIM_TRUE;}
          goto XC2QXB4Qce_6;
          XC2QXB4Qcl_7: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_11;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_45;
            return X60Qcode_11;}
          XC2QXB4Qce_6: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_11);}}
      X60Qexend_3: ;
      if  ((!failed_1)) {
        {
          goto X60QL_127;}}
      ;}
    {
      NB8 failed_2 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_12;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_130 = eigh_0_deceqey121(row_0.fld_1);
          if  (X60Qx_130.fld_0) {
            X60Qcode_12 = X60Qx_130.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_130);
            exc_0_sysvq0asl = X60QexitExc_46;
            goto X60Qexlab_4;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_130);}}
      goto X60Qexend_5;
      X60Qexlab_4: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_12 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_12 != NIM_NIL))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_12: ;
          NB8 X60Qxc_8;
          Rtti_0_sysvq0asl* X60QvtableTemp_3;
          if  (((void*)X60Qerr_12) == NIM_NIL) {
            X60Qxc_8 = NIM_TRUE;}
          else {
            X60QvtableTemp_3 = (*X60Qerr_12).d_00.Q.vt_00;
            NB8 X60Qxc_9;
            if  (IL64(2) < (*X60QvtableTemp_3).dl_0) {
              X60Qxc_9 = ((*X60QvtableTemp_3).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_9 = NIM_FALSE;}
            ;
            X60Qxc_8 = X60Qxc_9;}
          ;
          if  ((!X60Qxc_8)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            failed_2 = NIM_TRUE;}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_12;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_47;
            return X60Qcode_12;}
          XC2QXB4Qce_10: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_12);}}
      X60Qexend_5: ;
      if  ((!failed_2)) {
        {
          goto X60QL_127;}}
      ;}
    {
      NB8 failed_3 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_13;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_131 = pinv_0_deceqey121(row_0.fld_1);
          if  (X60Qx_131.fld_0) {
            X60Qcode_13 = X60Qx_131.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_131);
            exc_0_sysvq0asl = X60QexitExc_48;
            goto X60Qexlab_6;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_131);}}
      goto X60Qexend_7;
      X60Qexlab_6: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_13 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_13 != NIM_NIL))) {
            goto XC2QXB4Qcl_15;}
          ;
          XC2QXB4Qcz_16: ;
          NB8 X60Qxc_10;
          Rtti_0_sysvq0asl* X60QvtableTemp_4;
          if  (((void*)X60Qerr_13) == NIM_NIL) {
            X60Qxc_10 = NIM_TRUE;}
          else {
            X60QvtableTemp_4 = (*X60Qerr_13).d_00.Q.vt_00;
            NB8 X60Qxc_11;
            if  (IL64(2) < (*X60QvtableTemp_4).dl_0) {
              X60Qxc_11 = ((*X60QvtableTemp_4).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_11 = NIM_FALSE;}
            ;
            X60Qxc_10 = X60Qxc_11;}
          ;
          if  ((!X60Qxc_10)) {
            goto XC2QXB4Qcl_15;}
          ;
          XC2QXB4Qct_13: ;
          {
            failed_3 = NIM_TRUE;}
          goto XC2QXB4Qce_14;
          XC2QXB4Qcl_15: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_13;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_49;
            return X60Qcode_13;}
          XC2QXB4Qce_14: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_13);}}
      X60Qexend_7: ;
      if  ((!failed_3)) {
        {
          goto X60QL_127;}}
      ;}
    {
      NB8 failed_4 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_14;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_132 = matrixRank_0_deceqey121(row_0.fld_1);
          if  (X60Qx_132.fld_0) {
            X60Qcode_14 = X60Qx_132.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_132);
            exc_0_sysvq0asl = X60QexitExc_50;
            goto X60Qexlab_8;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_132);}}
      goto X60Qexend_9;
      X60Qexlab_8: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_14 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_14 != NIM_NIL))) {
            goto XC2QXB4Qcl_19;}
          ;
          XC2QXB4Qcz_20: ;
          NB8 X60Qxc_12;
          Rtti_0_sysvq0asl* X60QvtableTemp_5;
          if  (((void*)X60Qerr_14) == NIM_NIL) {
            X60Qxc_12 = NIM_TRUE;}
          else {
            X60QvtableTemp_5 = (*X60Qerr_14).d_00.Q.vt_00;
            NB8 X60Qxc_13;
            if  (IL64(2) < (*X60QvtableTemp_5).dl_0) {
              X60Qxc_13 = ((*X60QvtableTemp_5).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_13 = NIM_FALSE;}
            ;
            X60Qxc_12 = X60Qxc_13;}
          ;
          if  ((!X60Qxc_12)) {
            goto XC2QXB4Qcl_19;}
          ;
          XC2QXB4Qct_17: ;
          {
            failed_4 = NIM_TRUE;}
          goto XC2QXB4Qce_18;
          XC2QXB4Qcl_19: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_14;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_51;
            return X60Qcode_14;}
          XC2QXB4Qce_18: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_14);}}
      X60Qexend_9: ;
      if  (failed_4) {
        {
          goto X60QL_126;}}
      ;}
    X60QL_127: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_126: ;
  {
    NB8 failed_5 = NIM_FALSE;
    ErrorCode_0_sysvq0asl X60Qcode_15;
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_135 = eigh_0_deceqey121(wide_0.fld_1);
        if  (X60Qx_135.fld_0) {
          X60Qcode_15 = X60Qx_135.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_135);
          exc_0_sysvq0asl = X60QexitExc_52;
          goto X60Qexlab_10;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_135);}}
    goto X60Qexend_11;
    X60Qexlab_10: ;
    {
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_15 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
        exc_0_sysvq0asl = NIM_NIL;
        if  ((!(X60Qerr_15 != NIM_NIL))) {
          goto XC2QXB4Qcl_23;}
        ;
        XC2QXB4Qcz_24: ;
        NB8 X60Qxc_14;
        Rtti_0_sysvq0asl* X60QvtableTemp_6;
        if  (((void*)X60Qerr_15) == NIM_NIL) {
          X60Qxc_14 = NIM_TRUE;}
        else {
          X60QvtableTemp_6 = (*X60Qerr_15).d_00.Q.vt_00;
          NB8 X60Qxc_15;
          if  (IL64(2) < (*X60QvtableTemp_6).dl_0) {
            X60Qxc_15 = ((*X60QvtableTemp_6).dy_0[IL64(2)] == 3844623395ull);}
          else {
            X60Qxc_15 = NIM_FALSE;}
          ;
          X60Qxc_14 = X60Qxc_15;}
        ;
        if  ((!X60Qxc_14)) {
          goto XC2QXB4Qcl_23;}
        ;
        XC2QXB4Qct_21: ;
        {
          failed_5 = NIM_TRUE;}
        goto XC2QXB4Qce_22;
        XC2QXB4Qcl_23: ;
        {
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = X60Qerr_15;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
          eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
          exc_0_sysvq0asl = X60QexitExc_53;
          return X60Qcode_15;}
        XC2QXB4Qce_22: ;
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_15);}}
    X60Qexend_11: ;
    if  ((!failed_5)) {
      {
        goto X60QL_134;}}
    ;
    {
      NB8 failed_6 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_16;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_136 = eigvalsh_0_deceqey121(wide_0.fld_1);
          if  (X60Qx_136.fld_0) {
            X60Qcode_16 = X60Qx_136.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_136);
            exc_0_sysvq0asl = X60QexitExc_54;
            goto X60Qexlab_12;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_136);}}
      goto X60Qexend_13;
      X60Qexlab_12: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_16 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_16 != NIM_NIL))) {
            goto XC2QXB4Qcl_27;}
          ;
          XC2QXB4Qcz_28: ;
          NB8 X60Qxc_16;
          Rtti_0_sysvq0asl* X60QvtableTemp_7;
          if  (((void*)X60Qerr_16) == NIM_NIL) {
            X60Qxc_16 = NIM_TRUE;}
          else {
            X60QvtableTemp_7 = (*X60Qerr_16).d_00.Q.vt_00;
            NB8 X60Qxc_17;
            if  (IL64(2) < (*X60QvtableTemp_7).dl_0) {
              X60Qxc_17 = ((*X60QvtableTemp_7).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_17 = NIM_FALSE;}
            ;
            X60Qxc_16 = X60Qxc_17;}
          ;
          if  ((!X60Qxc_16)) {
            goto XC2QXB4Qcl_27;}
          ;
          XC2QXB4Qct_25: ;
          {
            failed_6 = NIM_TRUE;}
          goto XC2QXB4Qce_26;
          XC2QXB4Qcl_27: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_16;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_55;
            return X60Qcode_16;}
          XC2QXB4Qce_26: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_16);}}
      X60Qexend_13: ;
      if  ((!failed_6)) {
        {
          goto X60QL_134;}}
      ;}
    {
      NB8 failed_7 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_17;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_137 = eig_0_deceqey121(wide_0.fld_1);
          if  (X60Qx_137.fld_0) {
            X60Qcode_17 = X60Qx_137.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_137);
            exc_0_sysvq0asl = X60QexitExc_56;
            goto X60Qexlab_14;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_137);}}
      goto X60Qexend_15;
      X60Qexlab_14: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_17 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_17 != NIM_NIL))) {
            goto XC2QXB4Qcl_31;}
          ;
          XC2QXB4Qcz_32: ;
          NB8 X60Qxc_18;
          Rtti_0_sysvq0asl* X60QvtableTemp_8;
          if  (((void*)X60Qerr_17) == NIM_NIL) {
            X60Qxc_18 = NIM_TRUE;}
          else {
            X60QvtableTemp_8 = (*X60Qerr_17).d_00.Q.vt_00;
            NB8 X60Qxc_19;
            if  (IL64(2) < (*X60QvtableTemp_8).dl_0) {
              X60Qxc_19 = ((*X60QvtableTemp_8).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_19 = NIM_FALSE;}
            ;
            X60Qxc_18 = X60Qxc_19;}
          ;
          if  ((!X60Qxc_18)) {
            goto XC2QXB4Qcl_31;}
          ;
          XC2QXB4Qct_29: ;
          {
            failed_7 = NIM_TRUE;}
          goto XC2QXB4Qce_30;
          XC2QXB4Qcl_31: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_17;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_57;
            return X60Qcode_17;}
          XC2QXB4Qce_30: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_17);}}
      X60Qexend_15: ;
      if  ((!failed_7)) {
        {
          goto X60QL_134;}}
      ;}
    {
      NB8 failed_8 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_18;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_138 = eigvals_0_deceqey121(wide_0.fld_1);
          if  (X60Qx_138.fld_0) {
            X60Qcode_18 = X60Qx_138.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_138);
            exc_0_sysvq0asl = X60QexitExc_58;
            goto X60Qexlab_16;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_138);}}
      goto X60Qexend_17;
      X60Qexlab_16: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_18 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_18 != NIM_NIL))) {
            goto XC2QXB4Qcl_35;}
          ;
          XC2QXB4Qcz_36: ;
          NB8 X60Qxc_20;
          Rtti_0_sysvq0asl* X60QvtableTemp_9;
          if  (((void*)X60Qerr_18) == NIM_NIL) {
            X60Qxc_20 = NIM_TRUE;}
          else {
            X60QvtableTemp_9 = (*X60Qerr_18).d_00.Q.vt_00;
            NB8 X60Qxc_21;
            if  (IL64(2) < (*X60QvtableTemp_9).dl_0) {
              X60Qxc_21 = ((*X60QvtableTemp_9).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_21 = NIM_FALSE;}
            ;
            X60Qxc_20 = X60Qxc_21;}
          ;
          if  ((!X60Qxc_20)) {
            goto XC2QXB4Qcl_35;}
          ;
          XC2QXB4Qct_33: ;
          {
            failed_8 = NIM_TRUE;}
          goto XC2QXB4Qce_34;
          XC2QXB4Qcl_35: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_18;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_59;
            return X60Qcode_18;}
          XC2QXB4Qce_34: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_18);}}
      X60Qexend_17: ;
      if  ((!failed_8)) {
        {
          goto X60QL_134;}}
      ;}
    {
      NB8 failed_9 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_19;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_139 = eig_0_deceqey121(row_0.fld_1);
          if  (X60Qx_139.fld_0) {
            X60Qcode_19 = X60Qx_139.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_139);
            exc_0_sysvq0asl = X60QexitExc_60;
            goto X60Qexlab_18;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_139);}}
      goto X60Qexend_19;
      X60Qexlab_18: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_19 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_19 != NIM_NIL))) {
            goto XC2QXB4Qcl_39;}
          ;
          XC2QXB4Qcz_40: ;
          NB8 X60Qxc_22;
          Rtti_0_sysvq0asl* X60QvtableTemp_10;
          if  (((void*)X60Qerr_19) == NIM_NIL) {
            X60Qxc_22 = NIM_TRUE;}
          else {
            X60QvtableTemp_10 = (*X60Qerr_19).d_00.Q.vt_00;
            NB8 X60Qxc_23;
            if  (IL64(2) < (*X60QvtableTemp_10).dl_0) {
              X60Qxc_23 = ((*X60QvtableTemp_10).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_23 = NIM_FALSE;}
            ;
            X60Qxc_22 = X60Qxc_23;}
          ;
          if  ((!X60Qxc_22)) {
            goto XC2QXB4Qcl_39;}
          ;
          XC2QXB4Qct_37: ;
          {
            failed_9 = NIM_TRUE;}
          goto XC2QXB4Qce_38;
          XC2QXB4Qcl_39: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_19;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_61;
            return X60Qcode_19;}
          XC2QXB4Qce_38: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_19);}}
      X60Qexend_19: ;
      if  (failed_9) {
        {
          goto X60QL_133;}}
      ;}
    X60QL_134: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_133: ;
  NB8 X60Qx_140 = held_0_defnmf4di(IL64(12), backend_4);
  if  (X60Qx_140) {
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_143 = T_5_funtz6gny(wide_0.fld_1);
        if  (X60Qx_143.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_143);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
          eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
          exc_0_sysvq0asl = X60QexitExc_62;
          return X60Qx_143.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_144 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_143.fld_1, wide_0.fld_1);
        if  (X60Qx_144.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_144);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_143);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
          eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
          exc_0_sysvq0asl = X60QexitExc_63;
          return X60Qx_144.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_145 = eigvals_0_deceqey121(X60Qx_144.fld_1);
        if  (X60Qx_145.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_145);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_144);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_143);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
          eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
          exc_0_sysvq0asl = X60QexitExc_64;
          return X60Qx_145.fld_0;}
        ;
        DType_0_dtyez3dct1 X60Qx_146 = dtype_0_bachjlq201(X60Qx_145.fld_1);
        if  ((!(X60Qx_146 == IL64(12)))) {
          {
            goto X60QL_142;}}
        ;
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_147 = T_5_funtz6gny(wide_0.fld_1);
          if  (X60Qx_147.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_147);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_145);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_144);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_65;
            return X60Qx_147.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_148 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_147.fld_1, wide_0.fld_1);
          if  (X60Qx_148.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_148);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_147);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_145);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_144);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_66;
            return X60Qx_148.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_149 = astype_0_bachjlq201(X60Qx_148.fld_1, IL64(9), NIM_TRUE);
          if  (X60Qx_149.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_149);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_148);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_147);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_145);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_144);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_67;
            return X60Qx_149.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_150 = eig_0_deceqey121(X60Qx_149.fld_1);
          if  (X60Qx_150.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_150);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_149);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_148);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_147);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_145);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_144);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
            eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
            exc_0_sysvq0asl = X60QexitExc_68;
            return X60Qx_150.fld_0;}
          ;
          DType_0_dtyez3dct1 X60Qx_151 = dtype_0_bachjlq201(X60Qx_150.fld_1.fld_1);
          if  (X60Qx_151 == IL64(11)) {
            {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_150);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_149);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_148);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_147);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_144);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_143);
              exc_0_sysvq0asl = X60QexitExc_69;
              goto X60QL_141;}}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_150);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_148);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_147);}
        X60QL_142: ;
        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        );
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_145);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_144);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_143);}
      X60QL_141: ;}}
  ;
  NB8 failed_10 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_20;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_152 = qr_0_deceqey121(wide_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 465676101124ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_152.fld_0) {
        X60Qcode_20 = X60Qx_152.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_152);
        exc_0_sysvq0asl = X60QexitExc_70;
        goto X60Qexlab_20;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_152);}}
  goto X60Qexend_21;
  X60Qexlab_20: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_20 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_20 != NIM_NIL))) {
        goto XC2QXB4Qcl_43;}
      ;
      XC2QXB4Qcz_44: ;
      NB8 X60Qxc_24;
      Rtti_0_sysvq0asl* X60QvtableTemp_11;
      if  (((void*)X60Qerr_20) == NIM_NIL) {
        X60Qxc_24 = NIM_TRUE;}
      else {
        X60QvtableTemp_11 = (*X60Qerr_20).d_00.Q.vt_00;
        NB8 X60Qxc_25;
        if  (IL64(2) < (*X60QvtableTemp_11).dl_0) {
          X60Qxc_25 = ((*X60QvtableTemp_11).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_25 = NIM_FALSE;}
        ;
        X60Qxc_24 = X60Qxc_25;}
      ;
      if  ((!X60Qxc_24)) {
        goto XC2QXB4Qcl_43;}
      ;
      XC2QXB4Qct_41: ;
      {
        failed_10 = NIM_TRUE;}
      goto XC2QXB4Qce_42;
      XC2QXB4Qcl_43: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_20;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
        exc_0_sysvq0asl = X60QexitExc_71;
        return X60Qcode_20;}
      XC2QXB4Qce_42: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qerr_20);}}
  X60Qexend_21: ;
  if  ((!failed_10)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  DType_0_dtyez3dct1 float_0 = fitted_0_defnmf4di(IL64(10), backend_4);
  seq_0_Iotb7mc_alg6wab0a X60Qx_153 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(1)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_154 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(1), IL64(2)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_19 = X60Qx_153;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_153));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_20 = X60Qx_154;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_154));
  seq_0_Iysn62v1_con0ljxz8 X60Qx_155 = atQ_0_Ivk17uy_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1){
    .a = {
      X60Qtmp_19, X60Qtmp_20}}
  );
  openArray_0_Iley2vg1_bufycwoyy1 X60Qx_156 = toOpenArray_1_Ip9ec59_con0ljxz8((&X60Qx_155));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm whole_0 = asarray_0_Id7u7yw_tes0spfyb(X60Qx_156, backend_4);
  if  (whole_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(whole_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_155);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
    exc_0_sysvq0asl = X60QexitExc_72;
    return whole_0.fld_0;}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_159 = eigvalsh_0_deceqey121(whole_0.fld_1);
    if  (X60Qx_159.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_159);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(whole_0);
      eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_155);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
      exc_0_sysvq0asl = X60QexitExc_73;
      return X60Qx_159.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_160 = dtype_0_bachjlq201(X60Qx_159.fld_1);
    if  ((!(X60Qx_160 == float_0))) {
      {
        goto X60QL_158;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_161 = qr_0_deceqey121(whole_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 7234297732287263239ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_161.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_161);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_159);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(whole_0);
        eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_155);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
        exc_0_sysvq0asl = X60QexitExc_74;
        return X60Qx_161.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_162 = dtype_0_bachjlq201(X60Qx_161.fld_1.fld_0);
      if  ((!(X60Qx_162 == float_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_161);
          exc_0_sysvq0asl = X60QexitExc_75;
          goto X60QL_158;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_161);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_163 = svdvals_0_deceqey121(whole_0.fld_1);
      if  (X60Qx_163.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_163);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_159);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(whole_0);
        eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_155);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
        exc_0_sysvq0asl = X60QexitExc_76;
        return X60Qx_163.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_164 = dtype_0_bachjlq201(X60Qx_163.fld_1);
      if  (X60Qx_164 == float_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_163);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_159);
          exc_0_sysvq0asl = X60QexitExc_77;
          goto X60QL_157;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_163);}
    X60QL_158: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qx_159);}
  X60QL_157: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 X60Qx_167 = svd_0_deceqey121(wide_0.fld_1, NIM_TRUE);
    if  (X60Qx_167.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&X60Qx_167));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(whole_0);
      eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_155);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
      eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
      exc_0_sysvq0asl = X60QexitExc_78;
      return X60Qx_167.fld_0;}
    ;
    Backend_0_dis5o5k5u1 X60Qx_168 = backend_1_bachjlq201(X60Qx_167.fld_1.fld_0);
    if  ((!(X60Qx_168 == backend_4))) {
      {
        goto X60QL_166;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_169 = eigh_0_deceqey121(whole_0.fld_1);
      if  (X60Qx_169.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_169);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&X60Qx_167));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(whole_0);
        eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_155);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
        exc_0_sysvq0asl = X60QexitExc_79;
        return X60Qx_169.fld_0;}
      ;
      Backend_0_dis5o5k5u1 X60Qx_170 = backend_1_bachjlq201(X60Qx_169.fld_1.fld_1);
      if  (X60Qx_170 == backend_4) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_169);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&X60Qx_167));
          exc_0_sysvq0asl = X60QexitExc_80;
          goto X60QL_165;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qx_169);}
    X60QL_166: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj((&X60Qx_167));}
  X60QL_165: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(whole_0);
  eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_155);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(wide_0);
  eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_124);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_123);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_122);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(row_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_120);
  exc_0_sysvq0asl = X60QexitExc_81;
  return IL64(0);}
static inline seq_0_I0tuylb_ans73xenm newSeqUninit_0_Imja46cX60Qbody_0_tesezf4bj(NI64 sizeX60Qb_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I0tuylb_ans73xenm result_16;
  if  (sizeX60Qb_2 == IL64(0)) {
    result_16 = (seq_0_I0tuylb_ans73xenm){
      .len_0 = sizeX60Qb_2, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_23;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_2, sizeof(RefArg_0_ref3e1grm1), &X60QconstRefTempX60Qh_23);
        memSize_0 = X60QconstRefTempX60Qh_23;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_25;}
        ;
        XC2QXB4QczX60Qh_24: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_2))) {
          goto XC2QXB4QceX60Qh_26;}
        ;
        XC2QXB4QctX60Qh_25: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_26: ;
        returnLabelX60Qh_27: ;}}
    void* X60Qx_180 = alloc_1_sysvq0asl(memSize_0);
    result_16 = (seq_0_I0tuylb_ans73xenm){
      .len_0 = sizeX60Qb_2, .data_0 = ((RefArg_0_ref3e1grm1*)X60Qx_180)}
    ;
    if  ((!(result_16.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_181 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_16.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_16;}
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_tesezf4bj(NI64 sizeX60Qb_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ixdx2fh1_alg6wab0a result_29;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_29 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_109;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_4, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_109);
        memSize_1 = X60QconstRefTempX60Qh_109;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_111;}
        ;
        XC2QXB4QczX60Qh_110: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_4))) {
          goto XC2QXB4QceX60Qh_112;}
        ;
        XC2QXB4QctX60Qh_111: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_112: ;
        returnLabelX60Qh_113: ;}}
    void* X60Qx_196 = alloc_1_sysvq0asl(memSize_1);
    result_29 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = ((string_0_sysvq0asl*)X60Qx_196)}
    ;
    if  ((!(result_29.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_197 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_29.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_29;}
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_tesezf4bj(openArray_0_Ig73pnk_alg6wab0a xX60Qb_20, NI64 idxX60Qb_4){
  string_0_sysvq0asl* result_72;
  result_72 = (&xX60Qb_20.a_0[idxX60Qb_4]);
  return result_72;}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesezf4bj(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_21, NI64 idxX60Qb_5){
  RefCase_0_ref3e1grm1* result_80;
  result_80 = (&xX60Qb_21.a_0[idxX60Qb_5]);
  return result_80;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_tes5qf0171* dest_0){
  {
    seq_0_I0tuylb_ans73xenm* sX60Qh_973 = (&(*dest_0).fld_1);
    {
      (*sX60Qh_973).len_0 = IL64(0);
      (*sX60Qh_973).data_0 = NIM_NIL;
      returnLabelX60Qh_974: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_975 = dest_0.fld_1;
    {
      if  (destX60Qh_975) {
        NB8 X60QxX60Qh_976 = arcDec_0_sysvq0asl((&(*destX60Qh_975).r_00));
        if  (X60QxX60Qh_976) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_975).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_975);}
        ;}
      ;
      returnLabelX60Qh_977: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_978 = dest_0.fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_980 = destX60Qh_978.fld_0;
        {
          if  (destX60Qh_980) {
            NB8 X60QxX60Qh_981 = arcDec_0_sysvq0asl((&(*destX60Qh_980).r_00));
            if  (X60QxX60Qh_981) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_980).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_980);}
            ;}
          ;
          returnLabelX60Qh_982: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_983 = destX60Qh_978.fld_1;
        {
          if  (destX60Qh_983) {
            NB8 X60QxX60Qh_984 = arcDec_0_sysvq0asl((&(*destX60Qh_983).r_00));
            if  (X60QxX60Qh_984) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_983).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_983);}
            ;}
          ;
          returnLabelX60Qh_985: ;}}
      returnLabelX60Qh_979: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_986 = (*dest_0).fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_988 = destX60Qh_986.fld_0;
        {
          if  (destX60Qh_988) {
            NB8 X60QxX60Qh_989 = arcDec_0_sysvq0asl((&(*destX60Qh_988).r_00));
            if  (X60QxX60Qh_989) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_988).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_988);}
            ;}
          ;
          returnLabelX60Qh_990: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_991 = destX60Qh_986.fld_1;
        {
          if  (destX60Qh_991) {
            NB8 X60QxX60Qh_992 = arcDec_0_sysvq0asl((&(*destX60Qh_991).r_00));
            if  (X60QxX60Qh_992) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_991).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_991);}
            ;}
          ;
          returnLabelX60Qh_993: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_994 = destX60Qh_986.fld_2;
        {
          if  (destX60Qh_994) {
            NB8 X60QxX60Qh_995 = arcDec_0_sysvq0asl((&(*destX60Qh_994).r_00));
            if  (X60QxX60Qh_995) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_994).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_994);}
            ;}
          ;
          returnLabelX60Qh_996: ;}}
      returnLabelX60Qh_987: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_tes5qf0171* dest_0){
  eQwasmovedQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490tuylb_tes5qf0171 dest_0){
  {
    seq_0_I0tuylb_ans73xenm sX60Qh_997 = dest_0.fld_1;
    {
      if  ((!(sX60Qh_997.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_998 = IL64(0);
          if  (iX60Qh_998 < sX60Qh_997.len_0) {
            while  (NIM_TRUE) {
              {
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&sX60Qh_997.data_0[iX60Qh_998]));
                iX60Qh_998 = ((NI64)(iX60Qh_998 + IL64(1)));}
              if (!(iX60Qh_998 < sX60Qh_997.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_999: ;
          NB8 fencedX60Qh_1000;
          {
            {
              fencedX60Qh_1000 = NIM_FALSE;
              returnLabelX60Qh_1003: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_997.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1000);}}
      ;
      returnLabelX60Qh_1001: ;}}}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      Exception_0_sysvq0asl* X60QvtableTemp_12 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_12).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_12)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_0_tesezf4bj(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46indingX2e0X2edectcgkg81_tes5qf0171* dest_0){
  eQdestroyQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81((&(*dest_0).fld_1));}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesezf4bj(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
N_NOINLINE void X60Qini_0_tesezf4bj(void){
  if (X60QiniGuard_0_tesezf4bj){
    return;}
  X60QiniGuard_0_tesezf4bj = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  X60Qini_0_jud0a8e9p1();
  {
    Backend_0_dis5o5k5u1 X60Qii_181 = IL64(0);
    while  (NIM_TRUE) {
      {
        NI64 X60Qii_183 = testDecompositions_0_tesezf4bj(X60Qii_181);
        {
          if  (X60Qii_183 == IL64(152)) {
            {
              goto X60Qii_186;}}
          ;
          if  ((!(IL64(5) < X60Qii_183))) {
            {
              goto X60Qii_185;}}
          ;
          {
            NB8 X60Qii_184 = held_0_defnmf4di(IL64(10), X60Qii_181);
            if  ((!X60Qii_184)) {
              {
                goto X60Qii_186;}}
            ;}
          X60Qii_185: ;
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}
        X60Qii_186: ;
        ErrorCode_0_sysvq0asl X60Qii_190;
        {
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_187 = testSingleAnswers_0_tesezf4bj(X60Qii_181);
            if  (X60Qii_187.fld_0) {
              X60Qii_190 = X60Qii_187.fld_0;
              goto X60Qexlab_0;}
            ;
            {
              if  (X60Qii_187.fld_1 == IL64(44)) {
                {
                  goto X60Qii_189;}}
              ;
              {
                NB8 X60Qii_188 = held_0_defnmf4di(IL64(10), X60Qii_181);
                if  ((!X60Qii_188)) {
                  {
                    goto X60Qii_189;}}
                ;}
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}
            X60Qii_189: ;
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = testRefusals_0_tesezf4bj(X60Qii_181);
            if  (X60QcanRaise_2) {
              X60Qii_190 = X60QcanRaise_2;
              goto X60Qexlab_0;}
            ;}}
        goto X60Qexend_1;
        X60Qexlab_0: ;
        {
          {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qii_191 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(exc_0_sysvq0asl);
            exc_0_sysvq0asl = NIM_NIL;
            X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* X60Qii_192 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qii_191);
            string_0_sysvq0asl X60Qii_193 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
            , (*X60Qii_192).d_00.Q.msg_0);
            write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_193);
            write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
            if  ((!NIM_FALSE)) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            nimStrDestroy(X60Qii_193);
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesezf4bj(X60Qii_191);}}
        X60Qexend_1: ;}
      if  (X60Qii_181 == IL64(2)) {
        {
          goto X60Qii_182;}}
      ;
      X60Qii_181 = ((Backend_0_dis5o5k5u1)(X60Qii_181 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_182: ;}
  XC2QXB4Qlx_0: ;}
static inline void add_0_I20up3f1_ref3e1grm1(seq_0_I0tuylb_ans73xenm* s_46, RefArg_0_ref3e1grm1 elem_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_4;
  {
    {
      fenced_4 = NIM_FALSE;
      returnLabelX60Qh_1420: ;}}
  NI64 L_4 = (*s_46).len_0;
  {
    NI64 X60Qx_435;
    {
      seq_0_I0tuylb_ans73xenm sX60Qh_1421 = (*s_46);
      {
        if  ((!(sX60Qh_1421.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_1424 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1421.data_0)));
            X60Qx_435 = X60QxX60Qh_1424;}}
        else {
          {
            X60Qx_435 = IL64(0);}}
        ;
        returnLabelX60Qh_1425: ;}}
    if  ((!(X60Qx_435 < ((NI64)(((NI64)(L_4 * sizeof(RefArg_0_ref3e1grm1))) + sizeof(RefArg_0_ref3e1grm1)))))) {
      goto X60QL_434;}
    ;
    {
      NB8 X60Qx_436;
      {
        {
          NI64 X60QxX60Qh_1429;
          {
            seq_0_I0tuylb_ans73xenm sX60Qh_1436 = (*s_46);
            {
              if  ((!(sX60Qh_1436.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_1439 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1436.data_0)));
                  X60QxX60Qh_1429 = X60QxX60Qh_1439;}}
              else {
                {
                  X60QxX60Qh_1429 = IL64(0);}}
              ;
              returnLabelX60Qh_1440: ;}}
          NI64 oldCapX60Qh_1430 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1429, sizeof(RefArg_0_ref3e1grm1)));
          NI64 newCapX60Qh_1431 = recalcCap_0_sysvq0asl(oldCapX60Qh_1430, IL64(1));
          NI64 memSizeX60Qh_1432;
          {
            {
              NI64 X60QconstRefTempX60Qh_1443;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1431, sizeof(RefArg_0_ref3e1grm1), &X60QconstRefTempX60Qh_1443);
              memSizeX60Qh_1432 = X60QconstRefTempX60Qh_1443;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_1445;}
              ;
              XC2QXB4QczX60Qh_1444: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1431))) {
                goto XC2QXB4QceX60Qh_1446;}
              ;
              XC2QXB4QctX60Qh_1445: ;
              {
                memSizeX60Qh_1432 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1446: ;
              returnLabelX60Qh_1447: ;}}
          void* X60QxX60Qh_1433 = realloc_1_sysvq0asl(((void*)((void*)(*s_46).data_0)), memSizeX60Qh_1432);
          RefArg_0_ref3e1grm1* pX60Qh_1434 = ((RefArg_0_ref3e1grm1*)X60QxX60Qh_1433);
          if  (pX60Qh_1434 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_1432);
            X60Qx_436 = NIM_FALSE;}
          else {
            (*s_46).data_0 = pX60Qh_1434;
            X60Qx_436 = NIM_TRUE;}
          ;
          returnLabelX60Qh_1435: ;}}
      if  (X60Qx_436) {
        goto X60QL_434;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_4);
    {
      {
        nimStrDestroy((*(&elem_10)).str_0);
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1450 = (*(&elem_10)).ints_0;
          {
            if  ((!(sX60Qh_1450.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1451 = IL64(0);
                XC2QXB4QlxX60Qh_1452: ;
                NB8 fencedX60Qh_1453;
                {
                  {
                    fencedX60Qh_1453 = NIM_FALSE;
                    returnLabelX60Qh_1456: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1450.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1453);}}
            ;
            returnLabelX60Qh_1454: ;}}
        {
          RefArray_0_ref3e1grm1* destX60Qh_1457 = (&(*(&elem_10)).arr_0);
          {
            {
              seq_0_Ijmiee61_con0ljxz8 sX60Qh_1459 = (*destX60Qh_1457).u_0;
              {
                if  ((!(sX60Qh_1459.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1460 = IL64(0);
                    XC2QXB4QlxX60Qh_1461: ;
                    NB8 fencedX60Qh_1462;
                    {
                      {
                        fencedX60Qh_1462 = NIM_FALSE;
                        returnLabelX60Qh_1465: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1459.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1462);}}
                ;
                returnLabelX60Qh_1463: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1466 = (*destX60Qh_1457).i_0;
              {
                if  ((!(sX60Qh_1466.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1467 = IL64(0);
                    XC2QXB4QlxX60Qh_1468: ;
                    NB8 fencedX60Qh_1469;
                    {
                      {
                        fencedX60Qh_1469 = NIM_FALSE;
                        returnLabelX60Qh_1472: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1466.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1469);}}
                ;
                returnLabelX60Qh_1470: ;}}
            {
              seq_0_Izimvvd1_ans73xenm sX60Qh_1473 = (*destX60Qh_1457).f_0;
              {
                if  ((!(sX60Qh_1473.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1474 = IL64(0);
                    XC2QXB4QlxX60Qh_1475: ;
                    NB8 fencedX60Qh_1476;
                    {
                      {
                        fencedX60Qh_1476 = NIM_FALSE;
                        returnLabelX60Qh_1479: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1473.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1476);}}
                ;
                returnLabelX60Qh_1477: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1480 = (*destX60Qh_1457).shape_0;
              {
                if  ((!(sX60Qh_1480.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1481 = IL64(0);
                    XC2QXB4QlxX60Qh_1482: ;
                    NB8 fencedX60Qh_1483;
                    {
                      {
                        fencedX60Qh_1483 = NIM_FALSE;
                        returnLabelX60Qh_1486: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1480.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1483);}}
                ;
                returnLabelX60Qh_1484: ;}}
            nimStrDestroy((*destX60Qh_1457).dtype_0);
            returnLabelX60Qh_1458: ;}}
        nimStrDestroy((*(&elem_10)).kind_0);
        nimStrDestroy((*(&elem_10)).name_0);
        returnLabelX60Qh_1449: ;}}}
  goto X60QL_433;
  X60QL_434: ;
  {
    (*s_46).data_0[L_4] = elem_10;
    NI64* X60Qdesugar_4 = (&(*s_46).len_0);
    (*X60Qdesugar_4) = ((NI64)((*X60Qdesugar_4) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_4);}
  X60QL_433: ;}
static inline void eQwasMoved_1_I3w89lf_ans73xenm(seq_0_I0tuylb_ans73xenm* s_45){
  (*s_45).len_0 = IL64(0);
  (*s_45).data_0 = NIM_NIL;}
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
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12){
  (*s_12).len_0 = IL64(0);
  (*s_12).data_0 = NIM_NIL;}
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51){
  string_0_sysvq0asl result_165;
  NI64 X60Qx_138;
  {
    {
      X60Qx_138 = ((NI64)((NU64)(s_51.bytes_0 & 255ull)));
      returnLabelX60Qh_1079: ;}}
  if  (X60Qx_138 == ((NI64)IL64(255))) {
    {
      NI64* memLocX60Qh_1080 = (&(*s_51.more_0).rc_0);
      {
        NI64 X60QxX60Qh_1081 = __atomic_add_fetch((&(*memLocX60Qh_1080)), IL64(1), __ATOMIC_SEQ_CST);
        returnLabelX60Qh_1082: ;}}}
  ;
  result_165 = (string_0_sysvq0asl){
    .bytes_0 = s_51.bytes_0, .more_0 = s_51.more_0}
  ;
  return result_165;}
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
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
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
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3){
  openArray_0_I8jqt5c1_ask5c81m5 result_11;
  NF64* X60Qx_344;
  {
    {
      X60Qx_344 = (*s_3).data_0;
      returnLabelX60Qh_10372: ;}}
  result_11 = (openArray_0_I8jqt5c1_ask5c81m5){
    .a_0 = X60Qx_344, .len_0 = (*s_3).len_0}
  ;
  return result_11;}
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
static inline openArray_0_I3jo71a1_priyr5l701 toOpenArray_1_Imvtbm91_priyr5l701(seq_0_Iylyr1x_funtz6gny* s_31){
  openArray_0_I3jo71a1_priyr5l701 result_37;
  seq_0_Izimvvd1_ans73xenm* X60Qx_21;
  {
    {
      X60Qx_21 = (*s_31).data_0;
      returnLabelX60Qh_152: ;}}
  result_37 = (openArray_0_I3jo71a1_priyr5l701){
    .a_0 = X60Qx_21, .len_0 = (*s_31).len_0}
  ;
  return result_37;}
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline openArray_0_Iley2vg1_bufycwoyy1 toOpenArray_1_Ip9ec59_con0ljxz8(seq_0_Iysn62v1_con0ljxz8* s_68){
  openArray_0_Iley2vg1_bufycwoyy1 result_108;
  seq_0_Iotb7mc_alg6wab0a* X60Qx_2216;
  {
    {
      X60Qx_2216 = (*s_68).data_0;
      returnLabelX60Qh_648: ;}}
  result_108 = (openArray_0_Iley2vg1_bufycwoyy1){
    .a_0 = X60Qx_2216, .len_0 = (*s_68).len_0}
  ;
  return result_108;}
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
