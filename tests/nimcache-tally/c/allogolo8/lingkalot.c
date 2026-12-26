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
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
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
typedef NU8 IndexKind_0_braz3ue8c;

#define ikOne_0_braz3ue8c ((NU8)IL64(0))
#define ikRange_0_braz3ue8c ((NU8)IL64(1))
#define ikWhole_0_braz3ue8c ((NU8)IL64(2))
#define ikNewAxis_0_braz3ue8c ((NU8)IL64(3))
#define ikRest_0_braz3ue8c ((NU8)IL64(4))
#define ikArray_0_braz3ue8c ((NU8)IL64(5))
typedef NU8 IndexWay_0_braz3ue8c;

#define wayAlone_0_braz3ue8c ((NU8)IL64(0))
#define wayPairs_0_braz3ue8c ((NU8)IL64(1))
#define wayBlock_0_braz3ue8c ((NU8)IL64(2))
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
typedef struct Index_0_braz3ue8c{
  IndexKind_0_braz3ue8c kind_0;
  NI64 first_0;
  NI64 last_0;
  NI64 step_0;
  NB8 firstFromEnd_0;
  NB8 lastFromEnd_0;
  NB8 firstOpen_0;
  NB8 lastOpen_0;
  IndexWay_0_braz3ue8c way_0;
  seq_0_I2o7qlg1_ans73xenm by_0;}
Index_0_braz3ue8c;
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm{
  Index_0_braz3ue8c a[IL64(2)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm;
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(2)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot;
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
typedef struct X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm{
  NI64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_2;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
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
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_lingkalot(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121* dest_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_lingkalot(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* dest_0);
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern LongString_0_sysvq0asl const strlit_0_I7949951973270866874_deceqey121;
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isfinite_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_38);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_130, NB8 keepdims_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 toBool_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_90);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expandDims_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_96, NI64 axis_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 isdtype_0_funtz6gny(DType_0_dtyez3dct1 dtype_36, string_0_sysvq0asl kind_0);
extern LongString_0_sysvq0asl const strlit_0_I13196312720609178253_con0ljxz8;
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 floatOf_0_flo3nmwhj1(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
extern Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern NI64 before_0_braz3ue8c(NI64 last_0);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
extern Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0);
extern Index_0_braz3ue8c startingAt_0_braz3ue8c(NI64 first_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I83u3f8_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm concat_0_funtz6gny(openArray_0_Ilo3aqy1_ans73xenm arrays_1, NI64 axis_36);
extern LongString_0_sysvq0asl const strlit_0_I13632313499907294373_deceqey121;
extern LongString_0_sysvq0asl const strlit_0_I4010599240445665267_deceqey121;
extern LongString_0_sysvq0asl const strlit_0_I16366299263442974790_deceqey121;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm diagonal_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, NI64 offset_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_48, NI64 x2_48);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm any_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_127, NB8 keepdims_19);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm T_5_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_95);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm conj_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_35);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm squeeze_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_97, NI64 axis_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cholesky_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_22, NB8 upper_2);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 svd_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NB8 fullMatrices_0);
extern NI64 size_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_92);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_3_opeox9hqg(NF64 x1_58, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_58);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_121, NB8 keepdims_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_3_opeox9hqg(NF64 x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_55, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_55);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm countNonzero_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_145, NB8 keepdims_36);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 toInt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_89);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_0_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_122, NF64 x2_122);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_5_funtz6gny(NI64 n_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_41, NI64 x2_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_110, NI64 axis_8, NB8 keepdims_2);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I55vxv1_elef3abwb1(X60Qt_0_IAarrayAiS64ZS1_ans73xenm* x_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm full_2_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_11, NF64 fillValue_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 finfo_0_limlgyv5e1(DType_0_dtyez3dct1 dtype_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I7000784376926083044_lingkalot = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " axes, and must have two"}
;
LongString_0_sysvq0asl const strlit_0_I4739753256746615788_lingkalot = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the table has a NaN or an infinity"}
;
LongString_0_sysvq0asl const strlit_0_I5293224446715264657_lingkalot = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the right side has "}
;
LongString_0_sysvq0asl const strlit_0_I3329311491482082729_lingkalot = {
  .fullLen_0 = IL64(31), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " axes, and must have one or two"}
;
LongString_0_sysvq0asl const strlit_0_I11788298816023929075_lingkalot = {
  .fullLen_0 = IL64(26), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " rows, and the right side "}
;
LongString_0_sysvq0asl const strlit_0_I7882311849880841287_lingkalot = {
  .fullLen_0 = IL64(41), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the right side has a NaN or an infinity"}
;
LongString_0_sysvq0asl const strlit_0_I8510715839503410454_lingkalot = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "solveTriangular: the table is "}
;
LongString_0_sysvq0asl const strlit_0_I2233002280673769587_lingkalot = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", and must be square"}
;
LongString_0_sysvq0asl const strlit_0_I9198919228997677000_lingkalot = {
  .fullLen_0 = IL64(82), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "solveTriangular: there is a zero on the diagonal: the system has no answer or many"}
;
ErrorCode_0_sysvq0asl checkTable_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, string_0_sysvq0asl name_0){
  NI64 X60Qx_0 = ndim_0_funtz6gny(a_0);
  if  ((!(X60Qx_0 == IL64(2)))) {
    {
      NI64 X60Qx_1 = ndim_0_funtz6gny(a_0);
      string_0_sysvq0asl X60Qdc_1 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_1);
      NI64 X60Qx_2 = len_4_sysvq0asl(name_0);
      NI64 X60Qx_3 = len_4_sysvq0asl(X60Qdc_1);
      string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_2 + X60Qx_3)) + IL64(40))));
      add_2_sysvq0asl((&X60Qdc_2), name_0);
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 8367799606953655038ull, .more_0 = (&strlit_0_I7949951973270866874_deceqey121)}
      );
      add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 2318354787837485310ull, .more_0 = (&strlit_0_I7000784376926083044_lingkalot)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        exc_0_sysvq0asl = X60QexitExc_0;
        return X60QcanRaise_0;}
      ;
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_4 = isfinite_0_funtz6gny(a_0);
  if  (X60Qx_4.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_1;
    return X60Qx_4.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_5 = all_0_funtz6gny(X60Qx_4.fld_1, NIM_FALSE);
  if  (X60Qx_5.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_2;
    return X60Qx_5.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_6 = toBool_0_funtz6gny(X60Qx_5.fld_1);
  if  (X60Qx_6.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_3;
    return X60Qx_6.fld_0;}
  ;
  if  ((!X60Qx_6.fld_1)) {
    {
      string_0_sysvq0asl X60Qx_7 = ampQ_3_sysvq0asl(name_0, (string_0_sysvq0asl){
        .bytes_0 = 8367799606953655038ull, .more_0 = (&strlit_0_I4739753256746615788_lingkalot)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qx_7);
      if  (X60QcanRaise_1) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_7);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_4);
        exc_0_sysvq0asl = X60QexitExc_4;
        return X60QcanRaise_1;}
      ;
      nimStrDestroy(X60Qx_7);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_4);
  exc_0_sysvq0asl = X60QexitExc_5;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rightSides_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_0, NI64 rows_0, string_0_sysvq0asl name_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_0;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&result_0));
  result_0.fld_0 = IL64(0);
  {
    NI64 X60Qx_9 = ndim_0_funtz6gny(b_0);
    if  (X60Qx_9 == IL64(1)) {
      {
        goto X60QL_8;}}
    ;
    {
      NI64 X60Qx_10 = ndim_0_funtz6gny(b_0);
      if  (X60Qx_10 == IL64(2)) {
        {
          goto X60QL_8;}}
      ;}
    NI64 X60Qx_11 = ndim_0_funtz6gny(b_0);
    string_0_sysvq0asl X60Qdc_3 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_11);
    NI64 X60Qx_12 = len_4_sysvq0asl(name_1);
    NI64 X60Qx_13 = len_4_sysvq0asl(X60Qdc_3);
    string_0_sysvq0asl X60Qdc_4 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_12 + X60Qx_13)) + IL64(52))));
    add_2_sysvq0asl((&X60Qdc_4), name_1);
    add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
      .bytes_0 = 8223684418877799166ull, .more_0 = (&strlit_0_I5293224446715264657_lingkalot)}
    );
    add_2_sysvq0asl((&X60Qdc_4), X60Qdc_3);
    add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
      .bytes_0 = 2318354787837485310ull, .more_0 = (&strlit_0_I3329311491482082729_lingkalot)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_4);
    if  (X60QcanRaise_0) {
      result_0.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_4);
      nimStrDestroy(X60Qdc_3);
      exc_0_sysvq0asl = X60QexitExc_6;
      return result_0;}
    ;
    nimStrDestroy(X60Qdc_4);
    nimStrDestroy(X60Qdc_3);}
  X60QL_8: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_14 = shape_0_bachjlq201(b_0);
  NI64* X60Qx_15 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_14), IL64(0));
  if  ((!((*X60Qx_15) == rows_0))) {
    {
      string_0_sysvq0asl X60Qdc_5 = dollarQ_6_Iubkifn_braz3ue8c(rows_0);
      seq_0_Iotb7mc_alg6wab0a X60Qx_16 = shape_0_bachjlq201(b_0);
      NI64* X60Qx_17 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_16), IL64(0));
      string_0_sysvq0asl X60Qdc_6 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_17));
      NI64 X60Qx_18 = len_4_sysvq0asl(name_1);
      NI64 X60Qx_19 = len_4_sysvq0asl(X60Qdc_5);
      NI64 X60Qx_20 = len_4_sysvq0asl(X60Qdc_6);
      string_0_sysvq0asl X60Qdc_7 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_18 + X60Qx_19)) + X60Qx_20)) + IL64(42))));
      add_2_sysvq0asl((&X60Qdc_7), name_1);
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 8367799606953655038ull, .more_0 = (&strlit_0_I7949951973270866874_deceqey121)}
      );
      add_2_sysvq0asl((&X60Qdc_7), X60Qdc_5);
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 2318354864997015806ull, .more_0 = (&strlit_0_I11788298816023929075_lingkalot)}
      );
      add_2_sysvq0asl((&X60Qdc_7), X60Qdc_6);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_7);
      if  (X60QcanRaise_1) {
        result_0.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_7);
        nimStrDestroy(X60Qdc_6);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_16);
        nimStrDestroy(X60Qdc_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_14);
        exc_0_sysvq0asl = X60QexitExc_7;
        return result_0;}
      ;
      nimStrDestroy(X60Qdc_7);
      nimStrDestroy(X60Qdc_6);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_16);
      nimStrDestroy(X60Qdc_5);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = isfinite_0_funtz6gny(b_0);
  if  (X60Qx_21.fld_0) {
    result_0.fld_0 = X60Qx_21.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_21);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_14);
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = all_0_funtz6gny(X60Qx_21.fld_1, NIM_FALSE);
  if  (X60Qx_22.fld_0) {
    result_0.fld_0 = X60Qx_22.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_22);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_21);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_14);
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_23 = toBool_0_funtz6gny(X60Qx_22.fld_1);
  if  (X60Qx_23.fld_0) {
    result_0.fld_0 = X60Qx_23.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_22);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_21);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_14);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_0;}
  ;
  if  ((!X60Qx_23.fld_1)) {
    {
      string_0_sysvq0asl X60Qx_24 = ampQ_3_sysvq0asl(name_1, (string_0_sysvq0asl){
        .bytes_0 = 8223684418877799166ull, .more_0 = (&strlit_0_I7882311849880841287_lingkalot)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qx_24);
      if  (X60QcanRaise_2) {
        result_0.fld_0 = X60QcanRaise_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_21);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_14);
        exc_0_sysvq0asl = X60QexitExc_11;
        return result_0;}
      ;
      nimStrDestroy(X60Qx_24);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_25;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_25));
  NI64 X60Qx_26 = ndim_0_funtz6gny(b_0);
  if  (X60Qx_26 == IL64(1)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_27 = expandDims_0_funtz6gny(b_0, IL64(1));
      if  (X60Qx_27.fld_0) {
        result_0.fld_0 = X60Qx_27.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_27);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_25);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_21);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_14);
        exc_0_sysvq0asl = X60QexitExc_12;
        return result_0;}
      ;
      X60Qx_25 = X60Qx_27.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_27.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_27);}}
  else {
    {
      X60Qx_25 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(b_0);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&result_0.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_0));
  (*X60Qlhs_0) = X60Qx_25;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_22);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_21);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_14);
  exc_0_sysvq0asl = X60QexitExc_13;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 common_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 result_1;
  result_1.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60QcanRaise_0 = resultType_0_limlgyv5e1(a_1, b_1);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    return result_1;}
  ;
  result_1.fld_1 = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_30 = isdtype_0_funtz6gny(result_1.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 7021788454466775550ull, .more_0 = (&strlit_0_I13196312720609178253_con0ljxz8)}
    );
    if  (X60Qx_30.fld_0) {
      result_1.fld_0 = X60Qx_30.fld_0;
      return result_1;}
    ;
    if  (X60Qx_30.fld_1) {
      {
        goto X60QL_29;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_31 = isdtype_0_funtz6gny(result_1.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 465726038532ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_31.fld_0) {
        result_1.fld_0 = X60Qx_31.fld_0;
        return result_1;}
      ;
      if  ((!X60Qx_31.fld_1)) {
        {
          goto X60QL_28;}}
      ;}
    X60QL_29: ;
    Backend_0_dis5o5k5u1 X60Qx_32 = backend_1_bachjlq201(a_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60QcanRaise_1 = floatOf_0_flo3nmwhj1(result_1.fld_1, X60Qx_32);
    if  (X60QcanRaise_1.fld_0) {
      result_1.fld_0 = X60QcanRaise_1.fld_0;
      return result_1;}
    ;
    result_1.fld_1 = X60QcanRaise_1.fld_1;}
  X60QL_28: ;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm substitute_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* t_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_2, NB8 lower_0, NB8 ones_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&result_2));
  result_2.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_33 = shape_0_bachjlq201(t_0);
  NI64* X60Qx_34 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_33), IL64(0));
  NI64 n_0 = (*X60Qx_34);
  if  (n_0 <= IL64(1)) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_35;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_35));
      if  (ones_0) {
        goto XC2QXB4Qct_1;}
      ;
      XC2QXB4Qcz_4: ;
      if  ((!(n_0 == IL64(0)))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        X60Qx_35 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(b_2);}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        Index_0_braz3ue8c X60Qx_36 = toIndex_0_braz3ue8c(IL64(0));
        Index_0_braz3ue8c X60Qx_37 = toIndex_0_braz3ue8c(IL64(0));
        X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
          .a = {
            X60Qx_36, X60Qx_37}}
        ;
        openArray_0_Iud7g38_ans73xenm X60Qx_38 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_39 = index_0_braz3ue8c(t_0, X60Qx_38);
        if  (X60Qx_39.fld_0) {
          result_2.fld_0 = X60Qx_39.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_39);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_37));
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_36));
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_35);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
          exc_0_sysvq0asl = X60QexitExc_14;
          return result_2;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qx_39.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_39.fld_1));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(b_2);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_40 = slashQ_0_opeox9hqg(X60Qxc_0, X60Qtmp_1);
        if  (X60Qx_40.fld_0) {
          result_2.fld_0 = X60Qx_40.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_40);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_39);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_37));
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_36));
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_35);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
          exc_0_sysvq0asl = X60QexitExc_15;
          return result_2;}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_35);
        X60Qx_35 = X60Qx_40.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_40.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_40);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_39);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_37));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_36));}
      XC2QXB4Qce_2: ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = X60Qx_35;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(result_2);
      result_2 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_2}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
      exc_0_sysvq0asl = X60QexitExc_16;
      return result_2;}}
  ;
  NI64 h_0 = ((NI64)(n_0 / IL64(2)));
  if  (lower_0) {
    {
      NI64 X60Qx_41 = before_0_braz3ue8c(h_0);
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_42 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_41);
      Index_0_braz3ue8c X60Qx_43 = toIndex_2_braz3ue8c(X60Qx_42);
      NI64 X60Qx_44 = before_0_braz3ue8c(h_0);
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_45 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_44);
      Index_0_braz3ue8c X60Qx_46 = toIndex_2_braz3ue8c(X60Qx_45);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_43, X60Qx_46}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_47 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_48 = index_0_braz3ue8c(t_0, X60Qx_47);
      if  (X60Qx_48.fld_0) {
        result_2.fld_0 = X60Qx_48.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_17;
        return result_2;}
      ;
      NI64 X60Qx_49 = before_0_braz3ue8c(h_0);
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_50 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_49);
      Index_0_braz3ue8c X60Qx_51 = toIndex_2_braz3ue8c(X60Qx_50);
      Index_0_braz3ue8c X60Qx_52 = specialIndex_0_braz3ue8c(IL64(2));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_51, X60Qx_52}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_53 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_2));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_54 = index_0_braz3ue8c(b_2, X60Qx_53);
      if  (X60Qx_54.fld_0) {
        result_2.fld_0 = X60Qx_54.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_18;
        return result_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm first_0 = substitute_0_lingkalot(X60Qx_48.fld_1, X60Qx_54.fld_1, lower_0, ones_0);
      if  (first_0.fld_0) {
        result_2.fld_0 = first_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(first_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_19;
        return result_2;}
      ;
      Index_0_braz3ue8c X60Qx_55 = startingAt_0_braz3ue8c(h_0);
      Index_0_braz3ue8c X60Qx_56 = startingAt_0_braz3ue8c(h_0);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_55, X60Qx_56}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_57 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_3));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_58 = index_0_braz3ue8c(t_0, X60Qx_57);
      if  (X60Qx_58.fld_0) {
        result_2.fld_0 = X60Qx_58.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_58);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(first_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_20;
        return result_2;}
      ;
      Index_0_braz3ue8c X60Qx_59 = startingAt_0_braz3ue8c(h_0);
      Index_0_braz3ue8c X60Qx_60 = specialIndex_0_braz3ue8c(IL64(2));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_59, X60Qx_60}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_61 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_4));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_62 = index_0_braz3ue8c(b_2, X60Qx_61);
      if  (X60Qx_62.fld_0) {
        result_2.fld_0 = X60Qx_62.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_62);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_60));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_58);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(first_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_21;
        return result_2;}
      ;
      Index_0_braz3ue8c X60Qx_63 = startingAt_0_braz3ue8c(h_0);
      NI64 X60Qx_64 = before_0_braz3ue8c(h_0);
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_65 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_64);
      Index_0_braz3ue8c X60Qx_66 = toIndex_2_braz3ue8c(X60Qx_65);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_63, X60Qx_66}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_67 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_5));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_68 = index_0_braz3ue8c(t_0, X60Qx_67);
      if  (X60Qx_68.fld_0) {
        result_2.fld_0 = X60Qx_68.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_68);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_66));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_62);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_60));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_58);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(first_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_22;
        return result_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_69 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_68.fld_1, first_0.fld_1);
      if  (X60Qx_69.fld_0) {
        result_2.fld_0 = X60Qx_69.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_68);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_66));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_62);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_60));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_58);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(first_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_23;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_62.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_62.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qx_69.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_69.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_70 = minusQ_0_opeox9hqg(X60Qtmp_3, X60Qtmp_4);
      if  (X60Qx_70.fld_0) {
        result_2.fld_0 = X60Qx_70.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_70);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_68);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_66));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_62);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_60));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_58);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(first_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_24;
        return result_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rest_0 = substitute_0_lingkalot(X60Qx_58.fld_1, X60Qx_70.fld_1, lower_0, ones_0);
      if  (rest_0.fld_0) {
        result_2.fld_0 = rest_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(rest_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_70);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_68);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_66));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_62);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_60));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_58);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(first_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_25;
        return result_2;}
      ;
      X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTemp_6 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
        .a = {
          first_0.fld_1, rest_0.fld_1}}
      ;
      openArray_0_Ilo3aqy1_ans73xenm X60Qx_71 = toOpenArray_0_I83u3f8_ans73xenm((&X60QconstRefTemp_6));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = concat_0_funtz6gny(X60Qx_71, IL64(0));
      if  (X60QcanRaise_0.fld_0) {
        result_2.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(rest_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_70);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_68);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_66));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_62);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_60));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_58);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(first_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_26;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_5 = (&result_2.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_5));
      (*X60Qlhs_5) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(rest_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_70);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_69);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_68);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_66));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_62);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_60));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_59));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_58);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(first_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_54);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_52));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_51));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_48);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_46));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_43));}}
  else {
    {
      Index_0_braz3ue8c X60Qx_72 = startingAt_0_braz3ue8c(h_0);
      Index_0_braz3ue8c X60Qx_73 = startingAt_0_braz3ue8c(h_0);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_7 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_72, X60Qx_73}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_74 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_7));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_75 = index_0_braz3ue8c(t_0, X60Qx_74);
      if  (X60Qx_75.fld_0) {
        result_2.fld_0 = X60Qx_75.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_27;
        return result_2;}
      ;
      Index_0_braz3ue8c X60Qx_76 = startingAt_0_braz3ue8c(h_0);
      Index_0_braz3ue8c X60Qx_77 = specialIndex_0_braz3ue8c(IL64(2));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_8 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_76, X60Qx_77}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_78 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_8));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_79 = index_0_braz3ue8c(b_2, X60Qx_78);
      if  (X60Qx_79.fld_0) {
        result_2.fld_0 = X60Qx_79.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_28;
        return result_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm last_0 = substitute_0_lingkalot(X60Qx_75.fld_1, X60Qx_79.fld_1, lower_0, ones_0);
      if  (last_0.fld_0) {
        result_2.fld_0 = last_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(last_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_29;
        return result_2;}
      ;
      NI64 X60Qx_80 = before_0_braz3ue8c(h_0);
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_81 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_80);
      Index_0_braz3ue8c X60Qx_82 = toIndex_2_braz3ue8c(X60Qx_81);
      NI64 X60Qx_83 = before_0_braz3ue8c(h_0);
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_84 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_83);
      Index_0_braz3ue8c X60Qx_85 = toIndex_2_braz3ue8c(X60Qx_84);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_9 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_82, X60Qx_85}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_86 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_9));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_87 = index_0_braz3ue8c(t_0, X60Qx_86);
      if  (X60Qx_87.fld_0) {
        result_2.fld_0 = X60Qx_87.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_87);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_85));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_82));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(last_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_30;
        return result_2;}
      ;
      NI64 X60Qx_88 = before_0_braz3ue8c(h_0);
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_89 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_88);
      Index_0_braz3ue8c X60Qx_90 = toIndex_2_braz3ue8c(X60Qx_89);
      Index_0_braz3ue8c X60Qx_91 = specialIndex_0_braz3ue8c(IL64(2));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_10 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_90, X60Qx_91}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_92 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_10));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_93 = index_0_braz3ue8c(b_2, X60Qx_92);
      if  (X60Qx_93.fld_0) {
        result_2.fld_0 = X60Qx_93.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_93);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_91));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_87);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_85));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_82));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(last_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_31;
        return result_2;}
      ;
      NI64 X60Qx_94 = before_0_braz3ue8c(h_0);
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_95 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_94);
      Index_0_braz3ue8c X60Qx_96 = toIndex_2_braz3ue8c(X60Qx_95);
      Index_0_braz3ue8c X60Qx_97 = startingAt_0_braz3ue8c(h_0);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_11 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_96, X60Qx_97}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_98 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_11));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_99 = index_0_braz3ue8c(t_0, X60Qx_98);
      if  (X60Qx_99.fld_0) {
        result_2.fld_0 = X60Qx_99.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_99);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_96));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_93);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_91));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_87);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_85));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_82));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(last_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_32;
        return result_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_100 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_99.fld_1, last_0.fld_1);
      if  (X60Qx_100.fld_0) {
        result_2.fld_0 = X60Qx_100.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_99);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_96));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_93);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_91));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_87);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_85));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_82));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(last_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_33;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qx_93.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_93.fld_1));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = X60Qx_100.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_100.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_101 = minusQ_0_opeox9hqg(X60Qtmp_6, X60Qtmp_7);
      if  (X60Qx_101.fld_0) {
        result_2.fld_0 = X60Qx_101.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_99);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_96));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_93);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_91));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_87);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_85));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_82));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(last_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_34;
        return result_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rest_1 = substitute_0_lingkalot(X60Qx_87.fld_1, X60Qx_101.fld_1, lower_0, ones_0);
      if  (rest_1.fld_0) {
        result_2.fld_0 = rest_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(rest_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_99);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_96));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_93);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_91));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_87);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_85));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_82));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(last_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_35;
        return result_2;}
      ;
      X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTemp_12 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
        .a = {
          rest_1.fld_1, last_0.fld_1}}
      ;
      openArray_0_Ilo3aqy1_ans73xenm X60Qx_102 = toOpenArray_0_I83u3f8_ans73xenm((&X60QconstRefTemp_12));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = concat_0_funtz6gny(X60Qx_102, IL64(0));
      if  (X60QcanRaise_1.fld_0) {
        result_2.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(rest_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_99);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_96));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_93);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_91));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_87);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_85));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_82));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(last_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
        exc_0_sysvq0asl = X60QexitExc_36;
        return result_2;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&result_2.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_8));
      (*X60Qlhs_8) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(rest_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_101);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_100);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_99);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_96));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_93);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_91));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_90));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_87);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_85));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_82));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(last_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_79);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_75);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_73));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_33);
  exc_0_sysvq0asl = X60QexitExc_37;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm solveTriangular_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_3, NI64 trans_0, NB8 lower_1, NB8 unitDiagonal_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&result_5));
  result_5.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkTable_0_lingkalot(a_2, (string_0_sysvq0asl){
    .bytes_0 = 8238321177667269630ull, .more_0 = (&strlit_0_I13632313499907294373_deceqey121)}
  );
  if  (X60QcanRaise_0) {
    result_5.fld_0 = X60QcanRaise_0;
    return result_5;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_103 = shape_0_bachjlq201(a_2);
  NI64* X60Qx_104 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_103), IL64(0));
  NI64 n_1 = (*X60Qx_104);
  seq_0_Iotb7mc_alg6wab0a X60Qx_105 = shape_0_bachjlq201(a_2);
  NI64* X60Qx_106 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_105), IL64(1));
  if  ((!((*X60Qx_106) == n_1))) {
    {
      string_0_sysvq0asl X60Qdc_8 = dollarQ_6_Iubkifn_braz3ue8c(n_1);
      seq_0_Iotb7mc_alg6wab0a X60Qx_107 = shape_0_bachjlq201(a_2);
      NI64* X60Qx_108 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_107), IL64(1));
      string_0_sysvq0asl X60Qdc_9 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_108));
      NI64 X60Qx_109 = len_4_sysvq0asl(X60Qdc_8);
      NI64 X60Qx_110 = len_4_sysvq0asl(X60Qdc_9);
      string_0_sysvq0asl X60Qdc_10 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_109 + X60Qx_110)) + IL64(54))));
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 8238321177667269630ull, .more_0 = (&strlit_0_I8510715839503410454_lingkalot)}
      );
      add_2_sysvq0asl((&X60Qdc_10), X60Qdc_8);
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 139475427332ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_10), X60Qdc_9);
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 7863395374627564798ull, .more_0 = (&strlit_0_I2233002280673769587_lingkalot)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_10);
      if  (X60QcanRaise_1) {
        result_5.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_10);
        nimStrDestroy(X60Qdc_9);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_107);
        nimStrDestroy(X60Qdc_8);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
        exc_0_sysvq0asl = X60QexitExc_38;
        return result_5;}
      ;
      nimStrDestroy(X60Qdc_10);
      nimStrDestroy(X60Qdc_9);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_107);
      nimStrDestroy(X60Qdc_8);}}
  ;
  if  (trans_0 < IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(2) < trans_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qdc_11 = dollarQ_6_Iubkifn_braz3ue8c(trans_0);
    NI64 X60Qx_111 = len_4_sysvq0asl(X60Qdc_11);
    string_0_sysvq0asl X60Qdc_12 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_111 + IL64(49))));
    add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
      .bytes_0 = 8238321177667269630ull, .more_0 = (&strlit_0_I4010599240445665267_deceqey121)}
    );
    add_2_sysvq0asl((&X60Qdc_12), X60Qdc_11);
    add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
      .bytes_0 = 7863395374627564798ull, .more_0 = (&strlit_0_I16366299263442974790_deceqey121)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_12);
    if  (X60QcanRaise_2) {
      result_5.fld_0 = X60QcanRaise_2;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_12);
      nimStrDestroy(X60Qdc_11);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
      exc_0_sysvq0asl = X60QexitExc_39;
      return result_5;}
    ;
    nimStrDestroy(X60Qdc_12);
    nimStrDestroy(X60Qdc_11);}
  XC2QXB4Qce_2: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sides_0 = rightSides_0_lingkalot(b_3, n_1, (string_0_sysvq0asl){
    .bytes_0 = 8238321177667269630ull, .more_0 = (&strlit_0_I13632313499907294373_deceqey121)}
  );
  if  (sides_0.fld_0) {
    result_5.fld_0 = sides_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_40;
    return result_5;}
  ;
  {
    if  (unitDiagonal_0) {
      {
        goto X60QL_112;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_113 = diagonal_0_bachjlq201(a_2, IL64(0));
      if  (X60Qx_113.fld_0) {
        result_5.fld_0 = X60Qx_113.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
        exc_0_sysvq0asl = X60QexitExc_41;
        return result_5;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_114 = eqQ_2_opeox9hqg(X60Qx_113.fld_1, IL64(0));
      if  (X60Qx_114.fld_0) {
        result_5.fld_0 = X60Qx_114.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_114);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
        exc_0_sysvq0asl = X60QexitExc_42;
        return result_5;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_115 = any_0_funtz6gny(X60Qx_114.fld_1, NIM_FALSE);
      if  (X60Qx_115.fld_0) {
        result_5.fld_0 = X60Qx_115.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_115);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_114);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
        exc_0_sysvq0asl = X60QexitExc_43;
        return result_5;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_116 = toBool_0_funtz6gny(X60Qx_115.fld_1);
      if  (X60Qx_116.fld_0) {
        result_5.fld_0 = X60Qx_116.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_115);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_114);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_113);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
        exc_0_sysvq0asl = X60QexitExc_44;
        return result_5;}
      ;
      if  ((!X60Qx_116.fld_1)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_115);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_114);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_113);
          exc_0_sysvq0asl = X60QexitExc_45;
          goto X60QL_112;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_115);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_114);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_113);}
    ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1((string_0_sysvq0asl){
      .bytes_0 = 8238321177667269630ull, .more_0 = (&strlit_0_I9198919228997677000_lingkalot)}
    );
    if  (X60QcanRaise_3) {
      result_5.fld_0 = X60QcanRaise_3;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
      exc_0_sysvq0asl = X60QexitExc_46;
      return result_5;}
    ;}
  X60QL_112: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 d_0 = common_0_lingkalot(a_2, b_3);
  if  (d_0.fld_0) {
    result_5.fld_0 = d_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_47;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm t_1 = astype_0_bachjlq201(a_2, d_0.fld_1, NIM_FALSE);
  if  (t_1.fld_0) {
    result_5.fld_0 = t_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(t_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_48;
    return result_5;}
  ;
  if  (IL64(0) < trans_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = T_5_funtz6gny(t_1.fld_1);
      if  (X60QcanRaise_4.fld_0) {
        result_5.fld_0 = X60QcanRaise_4.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(t_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
        exc_0_sysvq0asl = X60QexitExc_49;
        return result_5;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_9 = (&t_1.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_9));
      (*X60Qlhs_9) = X60QcanRaise_4.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60QcanRaise_4.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_4);}}
  ;
  if  (trans_0 == IL64(2)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_5 = conj_0_funtz6gny(t_1.fld_1);
      if  (X60QcanRaise_5.fld_0) {
        result_5.fld_0 = X60QcanRaise_5.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(t_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
        exc_0_sysvq0asl = X60QexitExc_50;
        return result_5;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&t_1.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_10));
      (*X60Qlhs_10) = X60QcanRaise_5.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60QcanRaise_5.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_5);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_117 = astype_0_bachjlq201(sides_0.fld_1, d_0.fld_1, NIM_TRUE);
  if  (X60Qx_117.fld_0) {
    result_5.fld_0 = X60Qx_117.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_117);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(t_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_51;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_6 = substitute_0_lingkalot(t_1.fld_1, X60Qx_117.fld_1, (lower_1 != (IL64(0) < trans_0)), unitDiagonal_0);
  if  (X60QcanRaise_6.fld_0) {
    result_5.fld_0 = X60QcanRaise_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_117);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(t_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_5.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_11));
  (*X60Qlhs_11) = X60QcanRaise_6.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60QcanRaise_6.fld_1));
  NI64 X60Qx_118 = ndim_0_funtz6gny(b_3);
  if  (X60Qx_118 == IL64(1)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_7 = squeeze_0_funtz6gny(result_5.fld_1, IL64(1));
      if  (X60QcanRaise_7.fld_0) {
        result_5.fld_0 = X60QcanRaise_7.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_7);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_6);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_117);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(t_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
        exc_0_sysvq0asl = X60QexitExc_53;
        return result_5;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_5.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_12));
      (*X60Qlhs_12) = X60QcanRaise_7.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60QcanRaise_7.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_7);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60QcanRaise_6);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_117);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(t_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_103);
  exc_0_sysvq0asl = X60QexitExc_54;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot choFactor_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3, NB8 lower_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot result_6;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot* destX60Qh_3 = (&(*(&result_6)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_5 = (&(*destX60Qh_3).fld_0);
            {
              (*destX60Qh_5) = NIM_NIL;
              returnLabelX60Qh_6: ;}}
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_6.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_119 = cholesky_0_deceqey121(a_3, (!lower_2));
  if  (X60Qx_119.fld_0) {
    result_6.fld_0 = X60Qx_119.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_9 = X60Qx_119.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_55;
    return result_6;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot* X60Qlhs_13 = (&result_6.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_14 = X60Qx_119.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_12 = (&X60Qx_119.fld_1);
    {
      (*destX60Qh_12) = NIM_NIL;
      returnLabelX60Qh_13: ;}}
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot destX60Qh_14 = (*X60Qlhs_13);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_16 = destX60Qh_14.fld_0;
        {
          if  (destX60Qh_16) {
            NB8 X60QxX60Qh_17 = arcDec_0_sysvq0asl((&(*destX60Qh_16).r_00));
            if  (X60QxX60Qh_17) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_16).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_16);}
            ;}
          ;
          returnLabelX60Qh_18: ;}}
      returnLabelX60Qh_15: ;}}
  (*X60Qlhs_13) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot){
    .fld_0 = X60Qtmp_14, .fld_1 = lower_2}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_21 = X60Qx_119.fld_1;
        {
          if  (destX60Qh_21) {
            NB8 X60QxX60Qh_22 = arcDec_0_sysvq0asl((&(*destX60Qh_21).r_00));
            if  (X60QxX60Qh_22) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_21).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_21);}
            ;}
          ;
          returnLabelX60Qh_23: ;}}
      returnLabelX60Qh_20: ;}}
  exc_0_sysvq0asl = X60QexitExc_56;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choSolve_0_lingkalot(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot factor_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_26 = (&(*(&result_7)).fld_1);
        {
          (*destX60Qh_26) = NIM_NIL;
          returnLabelX60Qh_27: ;}}
      returnLabelX60Qh_25: ;}}
  result_7.fld_0 = IL64(0);
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAbool_lingkalot X60Qtmptup_0;
  {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60QxX60Qh_30;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_32 = factor_0.fld_0;
        {
          if  (srcX60Qh_32) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_32).r_00));}
          ;
          X60QxX60Qh_30 = srcX60Qh_32;
          returnLabelX60Qh_34: ;}}
      X60Qtmptup_0.fld_0 = X60QxX60Qh_30;
      X60Qtmptup_0.fld_1 = factor_0.fld_1;
      returnLabelX60Qh_31: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* c_0 = X60Qtmptup_0.fld_0;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_35 = (&X60Qtmptup_0.fld_0);
    {
      (*destX60Qh_35) = NIM_NIL;
      returnLabelX60Qh_36: ;}}
  NB8 lower_3 = X60Qtmptup_0.fld_1;
  if  (lower_3) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_120 = solveTriangular_0_lingkalot(c_0, b_4, IL64(0), NIM_TRUE, NIM_FALSE);
      if  (X60Qx_120.fld_0) {
        result_7.fld_0 = X60Qx_120.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_39 = X60Qx_120.fld_1;
              {
                if  (destX60Qh_39) {
                  NB8 X60QxX60Qh_40 = arcDec_0_sysvq0asl((&(*destX60Qh_39).r_00));
                  if  (X60QxX60Qh_40) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_39).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_39);}
                  ;}
                ;
                returnLabelX60Qh_41: ;}}
            returnLabelX60Qh_38: ;}}
        {
          {
            if  (c_0) {
              NB8 X60QxX60Qh_43 = arcDec_0_sysvq0asl((&(*c_0).r_00));
              if  (X60QxX60Qh_43) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*c_0).d_00);
                deallocFixed_0_sysvq0asl(c_0);}
              ;}
            ;
            returnLabelX60Qh_44: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_47 = X60Qtmptup_0.fld_0;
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
        exc_0_sysvq0asl = X60QexitExc_57;
        return result_7;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = solveTriangular_0_lingkalot(c_0, X60Qx_120.fld_1, IL64(2), NIM_TRUE, NIM_FALSE);
      if  (X60QcanRaise_0.fld_0) {
        result_7.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_52 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_52) {
                  NB8 X60QxX60Qh_53 = arcDec_0_sysvq0asl((&(*destX60Qh_52).r_00));
                  if  (X60QxX60Qh_53) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_52).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_52);}
                  ;}
                ;
                returnLabelX60Qh_54: ;}}
            returnLabelX60Qh_51: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_57 = X60Qx_120.fld_1;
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
        {
          {
            if  (c_0) {
              NB8 X60QxX60Qh_61 = arcDec_0_sysvq0asl((&(*c_0).r_00));
              if  (X60QxX60Qh_61) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*c_0).d_00);
                deallocFixed_0_sysvq0asl(c_0);}
              ;}
            ;
            returnLabelX60Qh_62: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_65 = X60Qtmptup_0.fld_0;
              {
                if  (destX60Qh_65) {
                  NB8 X60QxX60Qh_66 = arcDec_0_sysvq0asl((&(*destX60Qh_65).r_00));
                  if  (X60QxX60Qh_66) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_65).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_65);}
                  ;}
                ;
                returnLabelX60Qh_67: ;}}
            returnLabelX60Qh_64: ;}}
        exc_0_sysvq0asl = X60QexitExc_58;
        return result_7;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&result_7.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_68 = (*X60Qlhs_15);
        {
          if  (destX60Qh_68) {
            NB8 X60QxX60Qh_69 = arcDec_0_sysvq0asl((&(*destX60Qh_68).r_00));
            if  (X60QxX60Qh_69) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_68).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_68);}
            ;}
          ;
          returnLabelX60Qh_70: ;}}
      (*X60Qlhs_15) = X60QcanRaise_0.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_71 = (&X60QcanRaise_0.fld_1);
        {
          (*destX60Qh_71) = NIM_NIL;
          returnLabelX60Qh_72: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_75 = X60QcanRaise_0.fld_1;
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
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_80 = X60Qx_120.fld_1;
            {
              if  (destX60Qh_80) {
                NB8 X60QxX60Qh_81 = arcDec_0_sysvq0asl((&(*destX60Qh_80).r_00));
                if  (X60QxX60Qh_81) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_80).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_80);}
                ;}
              ;
              returnLabelX60Qh_82: ;}}
          returnLabelX60Qh_79: ;}}}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_121 = solveTriangular_0_lingkalot(c_0, b_4, IL64(2), NIM_FALSE, NIM_FALSE);
      if  (X60Qx_121.fld_0) {
        result_7.fld_0 = X60Qx_121.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_85 = X60Qx_121.fld_1;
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
        {
          {
            if  (c_0) {
              NB8 X60QxX60Qh_89 = arcDec_0_sysvq0asl((&(*c_0).r_00));
              if  (X60QxX60Qh_89) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*c_0).d_00);
                deallocFixed_0_sysvq0asl(c_0);}
              ;}
            ;
            returnLabelX60Qh_90: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_93 = X60Qtmptup_0.fld_0;
              {
                if  (destX60Qh_93) {
                  NB8 X60QxX60Qh_94 = arcDec_0_sysvq0asl((&(*destX60Qh_93).r_00));
                  if  (X60QxX60Qh_94) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_93).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_93);}
                  ;}
                ;
                returnLabelX60Qh_95: ;}}
            returnLabelX60Qh_92: ;}}
        exc_0_sysvq0asl = X60QexitExc_59;
        return result_7;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = solveTriangular_0_lingkalot(c_0, X60Qx_121.fld_1, IL64(0), NIM_FALSE, NIM_FALSE);
      if  (X60QcanRaise_1.fld_0) {
        result_7.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_98 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_98) {
                  NB8 X60QxX60Qh_99 = arcDec_0_sysvq0asl((&(*destX60Qh_98).r_00));
                  if  (X60QxX60Qh_99) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_98).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_98);}
                  ;}
                ;
                returnLabelX60Qh_100: ;}}
            returnLabelX60Qh_97: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_103 = X60Qx_121.fld_1;
              {
                if  (destX60Qh_103) {
                  NB8 X60QxX60Qh_104 = arcDec_0_sysvq0asl((&(*destX60Qh_103).r_00));
                  if  (X60QxX60Qh_104) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_103).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_103);}
                  ;}
                ;
                returnLabelX60Qh_105: ;}}
            returnLabelX60Qh_102: ;}}
        {
          {
            if  (c_0) {
              NB8 X60QxX60Qh_107 = arcDec_0_sysvq0asl((&(*c_0).r_00));
              if  (X60QxX60Qh_107) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*c_0).d_00);
                deallocFixed_0_sysvq0asl(c_0);}
              ;}
            ;
            returnLabelX60Qh_108: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_111 = X60Qtmptup_0.fld_0;
              {
                if  (destX60Qh_111) {
                  NB8 X60QxX60Qh_112 = arcDec_0_sysvq0asl((&(*destX60Qh_111).r_00));
                  if  (X60QxX60Qh_112) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_111).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_111);}
                  ;}
                ;
                returnLabelX60Qh_113: ;}}
            returnLabelX60Qh_110: ;}}
        exc_0_sysvq0asl = X60QexitExc_60;
        return result_7;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_7.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_114 = (*X60Qlhs_16);
        {
          if  (destX60Qh_114) {
            NB8 X60QxX60Qh_115 = arcDec_0_sysvq0asl((&(*destX60Qh_114).r_00));
            if  (X60QxX60Qh_115) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_114).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_114);}
            ;}
          ;
          returnLabelX60Qh_116: ;}}
      (*X60Qlhs_16) = X60QcanRaise_1.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_117 = (&X60QcanRaise_1.fld_1);
        {
          (*destX60Qh_117) = NIM_NIL;
          returnLabelX60Qh_118: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_121 = X60QcanRaise_1.fld_1;
            {
              if  (destX60Qh_121) {
                NB8 X60QxX60Qh_122 = arcDec_0_sysvq0asl((&(*destX60Qh_121).r_00));
                if  (X60QxX60Qh_122) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_121).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_121);}
                ;}
              ;
              returnLabelX60Qh_123: ;}}
          returnLabelX60Qh_120: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_126 = X60Qx_121.fld_1;
            {
              if  (destX60Qh_126) {
                NB8 X60QxX60Qh_127 = arcDec_0_sysvq0asl((&(*destX60Qh_126).r_00));
                if  (X60QxX60Qh_127) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_126).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_126);}
                ;}
              ;
              returnLabelX60Qh_128: ;}}
          returnLabelX60Qh_125: ;}}}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      if  (c_0) {
        NB8 X60QxX60Qh_130 = arcDec_0_sysvq0asl((&(*c_0).r_00));
        if  (X60QxX60Qh_130) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*c_0).d_00);
          deallocFixed_0_sysvq0asl(c_0);}
        ;}
      ;
      returnLabelX60Qh_131: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_134 = X60Qtmptup_0.fld_0;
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
  exc_0_sysvq0asl = X60QexitExc_61;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot lstsq_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_5, NF64 cond_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot result_8;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_lingkalot((&result_8));
  result_8.fld_0 = IL64(0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkTable_0_lingkalot(a_4, (string_0_sysvq0asl){
    .bytes_0 = 124740688899077ull, .more_0 = NIM_NIL}
  );
  if  (X60QcanRaise_0) {
    result_8.fld_0 = X60QcanRaise_0;
    return result_8;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_122 = shape_0_bachjlq201(a_4);
  NI64* X60Qx_123 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_122), IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_124 = shape_0_bachjlq201(a_4);
  NI64* X60Qx_125 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_124), IL64(1));
  X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm X60Qtmptup_1 = (X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm){
    .fld_0 = (*X60Qx_123), .fld_1 = (*X60Qx_125)}
  ;
  NI64 m_0 = X60Qtmptup_1.fld_0;
  NI64 n_2 = X60Qtmptup_1.fld_1;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 d_1 = common_0_lingkalot(a_4, b_5);
  if  (d_1.fld_0) {
    result_8.fld_0 = d_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_62;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_126 = rightSides_0_lingkalot(b_5, m_0, (string_0_sysvq0asl){
    .bytes_0 = 124740688899077ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_126.fld_0) {
    result_8.fld_0 = X60Qx_126.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_63;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sides_1 = astype_0_bachjlq201(X60Qx_126.fld_1, d_1.fld_1, NIM_FALSE);
  if  (sides_1.fld_0) {
    result_8.fld_0 = sides_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_64;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm table_0 = astype_0_bachjlq201(a_4, d_1.fld_1, NIM_FALSE);
  if  (table_0.fld_0) {
    result_8.fld_0 = table_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_65;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 X60Qtmptup_2 = svd_0_deceqey121(table_0.fld_1, NIM_FALSE);
  if  (X60Qtmptup_2.fld_0) {
    result_8.fld_0 = X60Qtmptup_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_66;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* U_0 = X60Qtmptup_2.fld_1.fld_0;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qtmptup_2.fld_1.fld_0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* s_1 = X60Qtmptup_2.fld_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qtmptup_2.fld_1.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Vh_0 = X60Qtmptup_2.fld_1.fld_2;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qtmptup_2.fld_1.fld_2));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_127;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_127));
  NI64 X60Qx_128 = size_0_funtz6gny(s_1);
  if  (X60Qx_128 == IL64(0)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = ltQ_3_opeox9hqg(0.0, s_1);
      if  (X60Qx_129.fld_0) {
        result_8.fld_0 = X60Qx_129.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_129);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
        exc_0_sysvq0asl = X60QexitExc_67;
        return result_8;}
      ;
      X60Qx_127 = X60Qx_129.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_129.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_129);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_130 = max_0_funtz6gny(s_1, NIM_FALSE);
      if  (X60Qx_130.fld_0) {
        result_8.fld_0 = X60Qx_130.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_130);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
        exc_0_sysvq0asl = X60QexitExc_68;
        return result_8;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_17 = X60Qx_130.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_130.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_131 = starQ_3_opeox9hqg(cond_0, X60Qtmp_17);
      if  (X60Qx_131.fld_0) {
        result_8.fld_0 = X60Qx_131.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_131);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_130);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
        exc_0_sysvq0asl = X60QexitExc_69;
        return result_8;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_132 = ltQ_0_opeox9hqg(X60Qx_131.fld_1, s_1);
      if  (X60Qx_132.fld_0) {
        result_8.fld_0 = X60Qx_132.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_132);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_131);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_130);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
        exc_0_sysvq0asl = X60QexitExc_70;
        return result_8;}
      ;
      X60Qx_127 = X60Qx_132.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_132.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_130);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* kept_0 = X60Qx_127;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_127));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_133 = countNonzero_0_funtz6gny(kept_0, NIM_FALSE);
  if  (X60Qx_133.fld_0) {
    result_8.fld_0 = X60Qx_133.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_71;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 rank_0 = toInt_0_funtz6gny(X60Qx_133.fld_1);
  if  (rank_0.fld_0) {
    result_8.fld_0 = rank_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_72;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_134 = conj_0_funtz6gny(U_0);
  if  (X60Qx_134.fld_0) {
    result_8.fld_0 = X60Qx_134.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_73;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_135 = T_5_funtz6gny(X60Qx_134.fld_1);
  if  (X60Qx_135.fld_0) {
    result_8.fld_0 = X60Qx_135.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_74;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_136 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_135.fld_1, sides_1.fld_1);
  if  (X60Qx_136.fld_0) {
    result_8.fld_0 = X60Qx_136.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_75;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_137 = where_0_witlvx8bf(kept_0, s_1, 1.0);
  if  (X60Qx_137.fld_0) {
    result_8.fld_0 = X60Qx_137.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_76;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_138 = expandDims_0_funtz6gny(X60Qx_137.fld_1, IL64(1));
  if  (X60Qx_138.fld_0) {
    result_8.fld_0 = X60Qx_138.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_77;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_18 = X60Qx_136.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_136.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_19 = X60Qx_138.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_138.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm parts_0 = slashQ_0_opeox9hqg(X60Qtmp_18, X60Qtmp_19);
  if  (parts_0.fld_0) {
    result_8.fld_0 = parts_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_78;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_139 = conj_0_funtz6gny(Vh_0);
  if  (X60Qx_139.fld_0) {
    result_8.fld_0 = X60Qx_139.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_79;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_140 = T_5_funtz6gny(X60Qx_139.fld_1);
  if  (X60Qx_140.fld_0) {
    result_8.fld_0 = X60Qx_140.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_80;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_141 = expandDims_0_funtz6gny(kept_0, IL64(1));
  if  (X60Qx_141.fld_0) {
    result_8.fld_0 = X60Qx_141.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_81;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_142 = where_0_witlvx8bf(X60Qx_141.fld_1, parts_0.fld_1, 0.0);
  if  (X60Qx_142.fld_0) {
    result_8.fld_0 = X60Qx_142.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_82;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_3 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_140.fld_1, X60Qx_142.fld_1);
  if  (x_3.fld_0) {
    result_8.fld_0 = x_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_83;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm residues_0 = zeros_5_funtz6gny(IL64(0), s_1);
  if  (residues_0.fld_0) {
    result_8.fld_0 = residues_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
    exc_0_sysvq0asl = X60QexitExc_84;
    return result_8;}
  ;
  if  (n_2 < m_0) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_143;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_143));
      if  (rank_0.fld_1 == n_2) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_144 = XE2QX88QX99Q_0_opeox9hqg(table_0.fld_1, x_3.fld_1);
          if  (X60Qx_144.fld_0) {
            result_8.fld_0 = X60Qx_144.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_144);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
            exc_0_sysvq0asl = X60QexitExc_85;
            return result_8;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_20 = sides_1.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&sides_1.fld_1));
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_21 = X60Qx_144.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_144.fld_1));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_145 = minusQ_0_opeox9hqg(X60Qtmp_20, X60Qtmp_21);
          if  (X60Qx_145.fld_0) {
            result_8.fld_0 = X60Qx_145.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_145);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_144);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
            exc_0_sysvq0asl = X60QexitExc_86;
            return result_8;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_146 = abs_0_funtz6gny(X60Qx_145.fld_1);
          if  (X60Qx_146.fld_0) {
            result_8.fld_0 = X60Qx_146.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_146);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_145);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_144);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
            exc_0_sysvq0asl = X60QexitExc_87;
            return result_8;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_147 = roofQ_2_opeox9hqg(X60Qx_146.fld_1, IL64(2));
          if  (X60Qx_147.fld_0) {
            result_8.fld_0 = X60Qx_147.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_147);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_146);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_145);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_144);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
            exc_0_sysvq0asl = X60QexitExc_88;
            return result_8;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_148 = sum_1_funtz6gny(X60Qx_147.fld_1, IL64(0), NIM_FALSE);
          if  (X60Qx_148.fld_0) {
            result_8.fld_0 = X60Qx_148.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_148);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_147);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_146);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_145);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_144);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
            exc_0_sysvq0asl = X60QexitExc_89;
            return result_8;}
          ;
          X60Qx_143 = X60Qx_148.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_148.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_148);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_147);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_146);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_145);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_144);}}
      else {
        {
          seq_0_Iotb7mc_alg6wab0a X60Qx_149 = shape_0_bachjlq201(sides_1.fld_1);
          NI64* X60Qx_150 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_149), IL64(1));
          X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
            .a = {
              (*X60Qx_150)}}
          ;
          openArray_0_Ij9i6zj_alg6wab0a X60Qx_151 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_0));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_152 = full_2_funtz6gny(X60Qx_151, NAN, s_1);
          if  (X60Qx_152.fld_0) {
            result_8.fld_0 = X60Qx_152.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_152);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_143);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
            exc_0_sysvq0asl = X60QexitExc_90;
            return result_8;}
          ;
          X60Qx_143 = X60Qx_152.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_152.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_152);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_149);}}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&residues_0.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_22));
      (*X60Qlhs_22) = X60Qx_143;}}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* X60Qlhs_23 = (&result_8.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_24 = s_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&s_1));
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_lingkalot((&(*X60Qlhs_23)));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0.fld_1);
  (*X60Qlhs_23) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot){
    .fld_0 = X60Qxc_1, .fld_1 = X60Qxc_2, .fld_2 = rank_0.fld_1, .fld_3 = X60Qtmp_24}
  ;
  NI64 X60Qx_153 = ndim_0_funtz6gny(b_5);
  if  (X60Qx_153 == IL64(1)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_154 = squeeze_0_funtz6gny(x_3.fld_1, IL64(1));
      if  (X60Qx_154.fld_0) {
        result_8.fld_0 = X60Qx_154.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_154);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
        exc_0_sysvq0asl = X60QexitExc_91;
        return result_8;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_25 = (&result_8.fld_1.fld_0);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_25));
      (*X60Qlhs_25) = X60Qx_154.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_154.fld_1));
      if  (n_2 < m_0) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_155 = squeeze_0_funtz6gny(residues_0.fld_1, IL64(0));
          if  (X60Qx_155.fld_0) {
            result_8.fld_0 = X60Qx_155.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_155);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_154);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
            exc_0_sysvq0asl = X60QexitExc_92;
            return result_8;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_26 = (&result_8.fld_1.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((*X60Qlhs_26));
          (*X60Qlhs_26) = X60Qx_155.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot((&X60Qx_155.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_155);}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_154);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(residues_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(x_3);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_142);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_141);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_140);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_139);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(parts_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_138);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_137);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_136);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_135);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_134);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_133);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(kept_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_127);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(Vh_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(s_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(U_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot((&X60Qtmptup_2));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(table_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(sides_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qx_126);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
  exc_0_sysvq0asl = X60QexitExc_93;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot lstsq_1_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot result_10;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* destX60Qh_139 = (&(*(&result_10)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_141 = (&(*destX60Qh_139).fld_0);
            {
              (*destX60Qh_141) = NIM_NIL;
              returnLabelX60Qh_142: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_143 = (&(*destX60Qh_139).fld_1);
            {
              (*destX60Qh_143) = NIM_NIL;
              returnLabelX60Qh_144: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_145 = (&(*destX60Qh_139).fld_3);
            {
              (*destX60Qh_145) = NIM_NIL;
              returnLabelX60Qh_146: ;}}
          returnLabelX60Qh_140: ;}}
      returnLabelX60Qh_138: ;}}
  result_10.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_156 = common_0_lingkalot(a_5, b_6);
  if  (X60Qx_156.fld_0) {
    result_10.fld_0 = X60Qx_156.fld_0;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_157 = finfo_0_limlgyv5e1(X60Qx_156.fld_1);
  if  (X60Qx_157.fld_0) {
    result_10.fld_0 = X60Qx_157.fld_0;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot X60QcanRaise_0 = lstsq_0_lingkalot(a_5, b_6, X60Qx_157.fld_1.eps_0);
  if  (X60QcanRaise_0.fld_0) {
    result_10.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* destX60Qh_149 = (&(*(&X60QcanRaise_0)).fld_1);
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_151 = (*destX60Qh_149).fld_0;
              {
                if  (destX60Qh_151) {
                  NB8 X60QxX60Qh_152 = arcDec_0_sysvq0asl((&(*destX60Qh_151).r_00));
                  if  (X60QxX60Qh_152) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_151).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_151);}
                  ;}
                ;
                returnLabelX60Qh_153: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_154 = (*destX60Qh_149).fld_1;
              {
                if  (destX60Qh_154) {
                  NB8 X60QxX60Qh_155 = arcDec_0_sysvq0asl((&(*destX60Qh_154).r_00));
                  if  (X60QxX60Qh_155) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_154).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_154);}
                  ;}
                ;
                returnLabelX60Qh_156: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_157 = (*destX60Qh_149).fld_3;
              {
                if  (destX60Qh_157) {
                  NB8 X60QxX60Qh_158 = arcDec_0_sysvq0asl((&(*destX60Qh_157).r_00));
                  if  (X60QxX60Qh_158) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_157).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_157);}
                  ;}
                ;
                returnLabelX60Qh_159: ;}}
            returnLabelX60Qh_150: ;}}
        returnLabelX60Qh_148: ;}}
    exc_0_sysvq0asl = X60QexitExc_94;
    return result_10;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* X60Qlhs_27 = (&result_10.fld_1);
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* destX60Qh_160 = (&(*X60Qlhs_27));
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_162 = (*destX60Qh_160).fld_0;
        {
          if  (destX60Qh_162) {
            NB8 X60QxX60Qh_163 = arcDec_0_sysvq0asl((&(*destX60Qh_162).r_00));
            if  (X60QxX60Qh_163) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_162).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_162);}
            ;}
          ;
          returnLabelX60Qh_164: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_165 = (*destX60Qh_160).fld_1;
        {
          if  (destX60Qh_165) {
            NB8 X60QxX60Qh_166 = arcDec_0_sysvq0asl((&(*destX60Qh_165).r_00));
            if  (X60QxX60Qh_166) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_165).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_165);}
            ;}
          ;
          returnLabelX60Qh_167: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_168 = (*destX60Qh_160).fld_3;
        {
          if  (destX60Qh_168) {
            NB8 X60QxX60Qh_169 = arcDec_0_sysvq0asl((&(*destX60Qh_168).r_00));
            if  (X60QxX60Qh_169) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_168).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_168);}
            ;}
          ;
          returnLabelX60Qh_170: ;}}
      returnLabelX60Qh_161: ;}}
  (*X60Qlhs_27) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* destX60Qh_171 = (&X60QcanRaise_0.fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_173 = (&(*destX60Qh_171).fld_0);
        {
          (*destX60Qh_173) = NIM_NIL;
          returnLabelX60Qh_174: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_175 = (&(*destX60Qh_171).fld_1);
        {
          (*destX60Qh_175) = NIM_NIL;
          returnLabelX60Qh_176: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_177 = (&(*destX60Qh_171).fld_3);
        {
          (*destX60Qh_177) = NIM_NIL;
          returnLabelX60Qh_178: ;}}
      returnLabelX60Qh_172: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* destX60Qh_181 = (&(*(&X60QcanRaise_0)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_183 = (*destX60Qh_181).fld_0;
            {
              if  (destX60Qh_183) {
                NB8 X60QxX60Qh_184 = arcDec_0_sysvq0asl((&(*destX60Qh_183).r_00));
                if  (X60QxX60Qh_184) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_183).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_183);}
                ;}
              ;
              returnLabelX60Qh_185: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_186 = (*destX60Qh_181).fld_1;
            {
              if  (destX60Qh_186) {
                NB8 X60QxX60Qh_187 = arcDec_0_sysvq0asl((&(*destX60Qh_186).r_00));
                if  (X60QxX60Qh_187) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_186).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_186);}
                ;}
              ;
              returnLabelX60Qh_188: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_189 = (*destX60Qh_181).fld_3;
            {
              if  (destX60Qh_189) {
                NB8 X60QxX60Qh_190 = arcDec_0_sysvq0asl((&(*destX60Qh_189).r_00));
                if  (X60QxX60Qh_190) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_189).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_189);}
                ;}
              ;
              returnLabelX60Qh_191: ;}}
          returnLabelX60Qh_182: ;}}
      returnLabelX60Qh_180: ;}}
  exc_0_sysvq0asl = X60QexitExc_95;
  return result_10;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_236 = dest_0.fld_1;
    {
      if  (destX60Qh_236) {
        NB8 X60QxX60Qh_237 = arcDec_0_sysvq0asl((&(*destX60Qh_236).r_00));
        if  (X60QxX60Qh_237) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_236).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_236);}
        ;}
      ;
      returnLabelX60Qh_238: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_239 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_239) = NIM_NIL;
      returnLabelX60Qh_240: ;}}}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_lingkalot(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_0_lingkalot(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZAiS64ZArefSR43_lingkalot* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* destX60Qh_251 = (&(*dest_0).fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_253 = (&(*destX60Qh_251).fld_0);
        {
          (*destX60Qh_253) = NIM_NIL;
          returnLabelX60Qh_254: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_255 = (&(*destX60Qh_251).fld_1);
        {
          (*destX60Qh_255) = NIM_NIL;
          returnLabelX60Qh_256: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_257 = (&(*destX60Qh_251).fld_3);
        {
          (*destX60Qh_257) = NIM_NIL;
          returnLabelX60Qh_258: ;}}
      returnLabelX60Qh_252: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_lingkalot(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_259 = (*dest_0).fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_261 = destX60Qh_259.fld_0;
        {
          if  (destX60Qh_261) {
            NB8 X60QxX60Qh_262 = arcDec_0_sysvq0asl((&(*destX60Qh_261).r_00));
            if  (X60QxX60Qh_262) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_261).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_261);}
            ;}
          ;
          returnLabelX60Qh_263: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_264 = destX60Qh_259.fld_1;
        {
          if  (destX60Qh_264) {
            NB8 X60QxX60Qh_265 = arcDec_0_sysvq0asl((&(*destX60Qh_264).r_00));
            if  (X60QxX60Qh_265) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_264).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_264);}
            ;}
          ;
          returnLabelX60Qh_266: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_267 = destX60Qh_259.fld_2;
        {
          if  (destX60Qh_267) {
            NB8 X60QxX60Qh_268 = arcDec_0_sysvq0asl((&(*destX60Qh_267).r_00));
            if  (X60QxX60Qh_268) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_267).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_267);}
            ;}
          ;
          returnLabelX60Qh_269: ;}}
      returnLabelX60Qh_260: ;}}}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_0_lingkalot(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAiS64ZAR6SR10_lingkalot* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_270 = (*dest_0).fld_0;
    {
      if  (destX60Qh_270) {
        NB8 X60QxX60Qh_271 = arcDec_0_sysvq0asl((&(*destX60Qh_270).r_00));
        if  (X60QxX60Qh_271) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_270).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_270);}
        ;}
      ;
      returnLabelX60Qh_272: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_273 = (*dest_0).fld_1;
    {
      if  (destX60Qh_273) {
        NB8 X60QxX60Qh_274 = arcDec_0_sysvq0asl((&(*destX60Qh_273).r_00));
        if  (X60QxX60Qh_274) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_273).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_273);}
        ;}
      ;
      returnLabelX60Qh_275: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_276 = (*dest_0).fld_3;
    {
      if  (destX60Qh_276) {
        NB8 X60QxX60Qh_277 = arcDec_0_sysvq0asl((&(*destX60Qh_276).r_00));
        if  (X60QxX60Qh_277) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_276).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_276);}
        ;}
      ;
      returnLabelX60Qh_278: ;}}}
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
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6){
  openArray_0_Iud7g38_ans73xenm result_27;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_27 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_27 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = ((Index_0_braz3ue8c*)(&(*x_6))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_27;}
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3){
  HSlice_0_I6e0t4q1_ans73xenm result_25;
  result_25 = (HSlice_0_I6e0t4q1_ans73xenm){
    .a_0 = a_13, .b_0 = b_3}
  ;
  return result_25;}
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I83u3f8_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm* x_7){
  openArray_0_Ilo3aqy1_ans73xenm result_32;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_32 = (openArray_0_Ilo3aqy1_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_32 = (openArray_0_Ilo3aqy1_ans73xenm){
        .a_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)(&(*x_7))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_32;}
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
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I55vxv1_elef3abwb1(X60Qt_0_IAarrayAiS64ZS1_ans73xenm* x_27){
  openArray_0_Ij9i6zj_alg6wab0a result_58;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_58 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_58 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_27))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_58;}
