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
typedef struct X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
typedef struct openArray_0_Ilbwqwr_tese4321z{
  X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm* a_0;
  NI64 len_0;}
openArray_0_Ilbwqwr_tese4321z;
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
typedef struct openArray_0_Io5vg5v1_con0ljxz8{
  DType_0_dtyez3dct1* a_0;
  NI64 len_0;}
openArray_0_Io5vg5v1_con0ljxz8;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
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
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm{
  Index_0_braz3ue8c a[IL64(1)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(2)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm;
typedef struct X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm{
  NI64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm;
typedef struct X60Qt_0_IAarrayAtupleAiS64ZAiS64ZZS3_tese4321z{
  X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm a[IL64(3)];}
X60Qt_0_IAarrayAtupleAiS64ZAiS64ZZS3_tese4321z;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm{
  Index_0_braz3ue8c a[IL64(2)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm;
typedef struct X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1{
  DType_0_dtyez3dct1 a[IL64(2)];}
X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1;
typedef struct X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1{
  NI64 a[IL64(6)];}
X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1;
typedef struct X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8{
  NI64 a[IL64(5)];}
X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8;
typedef struct ArrayError_Obj_0_faignbvsy1{
  Exception_0_sysvq0asl Q;}
ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22{
  NI r_00;
  ArrayError_Obj_0_faignbvsy1 d_00;}
X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(Exception_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1SEAnimcallZAfalseZAR51_ask8eew22)(ArrayError_Obj_0_faignbvsy1*);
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
static inline openArray_0_Ilbwqwr_tese4321z toOpenArray_0_Igj40k61_tese4321z(X60Qt_0_IAarrayAtupleAiS64ZAiS64ZZS3_tese4321z* x_10);
static inline NI64 len_6_I5h28qm1_tese4321z(openArray_0_Ilbwqwr_tese4321z a_25);
static inline X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm* getQ_11_Iwns6nvX60Qbody_0_tese4321z(openArray_0_Ilbwqwr_tese4321z xX60Qb_18, NI64 idxX60Qb_3);
static inline DType_0_dtyez3dct1* getQ_11_I6o965cX60Qbody_0_tese4321z(openArray_0_Io5vg5v1_con0ljxz8 xX60Qb_19, NI64 idxX60Qb_4);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_tese4321z(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_20, NI64 idxX60Qb_5);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isnan_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_37);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 toInt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_89);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_3_funtz6gny(NI64 stop_4, Backend_0_dis5o5k5u1 backend_37);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm percentQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_36, NI64 x2_36);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_10, NI64 x2_10);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copy_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4);
extern Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern ErrorCode_0_sysvq0asl assign_1_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_15, openArray_0_Iud7g38_ans73xenm indices_13, NF64 value_4);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_1_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_1, DType_0_dtyez3dct1 dtype_9, Backend_0_dis5o5k5u1 backend_15);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_46, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_46);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_121, NB8 keepdims_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm min_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_124, NB8 keepdims_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_135, NB8 keepdims_26);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argmax_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_171, NB8 keepdims_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argmin_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_173, NB8 keepdims_43);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argsort_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, NI64 axis_8, NB8 descending_1, NB8 stable_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sort_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, NI64 axis_7, NB8 descending_0, NB8 stable_0);
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190);
extern NI64 before_0_braz3ue8c(NI64 last_0);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_60, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_60);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_130, NB8 keepdims_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 toBool_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_90);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_13, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minimum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_14, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm clip_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_31, NF64 min_1, NF64 max_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, NF64 x2_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sign_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cumulativeSum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_149, NB8 includeInitial_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I83u3f8_ans73xenm(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm concat_0_funtz6gny(openArray_0_Ilo3aqy1_ans73xenm arrays_1, NI64 axis_36);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm uniqueValues_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_176);
static inline NI64 nimCheckDiv(NI64 d_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6);
extern Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0);
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_0_Iqbmvbh1_dtyez3dct1(X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1* x_2);
static inline NI64 len_6_Ianlwwu_con0ljxz8(openArray_0_Io5vg5v1_con0ljxz8 a_67);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iw6753j_tesbhq5v41(X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1* x_29);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iemt8np_tes0qtkz8(X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8* x_14);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
NB8 X60QiniGuard_0_tese4321z;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 count_0_tese4321z(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_0;
  result_0.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_0 = isnan_0_funtz6gny(a_0);
  if  (X60Qx_0.fld_0) {
    result_0.fld_0 = X60Qx_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_1 = sum_0_funtz6gny(X60Qx_0.fld_1, NIM_FALSE);
  if  (X60Qx_1.fld_0) {
    result_0.fld_0 = X60Qx_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60QcanRaise_0 = toInt_0_funtz6gny(X60Qx_1.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_0;}
  ;
  result_0.fld_1 = X60QcanRaise_0.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_0);
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_0;}
ErrorCode_0_sysvq0asl checkRow_0_tese4321z(NI64 n_0, NI64 place_0, DType_0_dtyez3dct1 dtype_0, Backend_0_dis5o5k5u1 backend_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_2 = arange_3_funtz6gny(n_0, backend_0);
  if  (X60Qx_2.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_4;
    return X60Qx_2.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_3 = percentQ_2_opeox9hqg(X60Qx_2.fld_1, IL64(7));
  if  (X60Qx_3.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_5;
    return X60Qx_3.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_0 = X60Qx_3.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z((&X60Qx_3.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_4 = minusQ_2_opeox9hqg(X60Qtmp_0, IL64(3));
  if  (X60Qx_4.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_6;
    return X60Qx_4.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_5 = astype_0_bachjlq201(X60Qx_4.fld_1, dtype_0, NIM_TRUE);
  if  (X60Qx_5.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_7;
    return X60Qx_5.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm v_0 = copy_0_bachjlq201(X60Qx_5.fld_1);
  if  (v_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_8;
    return v_0.fld_0;}
  ;
  Index_0_braz3ue8c X60Qx_6 = toIndex_0_braz3ue8c(place_0);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_6}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_7 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = assign_1_braz3ue8c(v_0.fld_1, X60Qx_7, NAN);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_9;
    return X60QcanRaise_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_8 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      n_0}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_9 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_8));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm nothing_0 = zeros_1_funtz6gny(X60Qx_9, dtype_0, backend_0);
  if  (nothing_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_10;
    return nothing_0.fld_0;}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_12 = count_0_tese4321z(v_0.fld_1);
    if  (X60Qx_12.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_11;
      return X60Qx_12.fld_0;}
    ;
    if  ((!(X60Qx_12.fld_1 == IL64(1)))) {
      {
        goto X60QL_11;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_13 = eqQ_0_opeox9hqg(v_0.fld_1, v_0.fld_1);
      if  (X60Qx_13.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_13);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_12;
        return X60Qx_13.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_14 = sum_0_funtz6gny(X60Qx_13.fld_1, NIM_FALSE);
      if  (X60Qx_14.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_14);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_13);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_13;
        return X60Qx_14.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_15 = toInt_0_funtz6gny(X60Qx_14.fld_1);
      if  (X60Qx_15.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_14);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_13);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_14;
        return X60Qx_15.fld_0;}
      ;
      if  (X60Qx_15.fld_1 == ((NI64)(n_0 - IL64(1)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_14);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_13);
          exc_0_sysvq0asl = X60QexitExc_15;
          goto X60QL_10;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_14);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_13);}
    X60QL_11: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_10: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_18 = max_0_funtz6gny(v_0.fld_1, NIM_FALSE);
    if  (X60Qx_18.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_16;
      return X60Qx_18.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_19 = count_0_tese4321z(X60Qx_18.fld_1);
    if  (X60Qx_19.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_17;
      return X60Qx_19.fld_0;}
    ;
    if  ((!(X60Qx_19.fld_1 == IL64(1)))) {
      {
        goto X60QL_17;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20 = min_0_funtz6gny(v_0.fld_1, NIM_FALSE);
      if  (X60Qx_20.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_18;
        return X60Qx_20.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_21 = count_0_tese4321z(X60Qx_20.fld_1);
      if  (X60Qx_21.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_19;
        return X60Qx_21.fld_0;}
      ;
      if  ((!(X60Qx_21.fld_1 == IL64(1)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_20);
          exc_0_sysvq0asl = X60QexitExc_20;
          goto X60QL_17;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_20);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = sum_0_funtz6gny(v_0.fld_1, NIM_FALSE);
      if  (X60Qx_22.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_21;
        return X60Qx_22.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_23 = count_0_tese4321z(X60Qx_22.fld_1);
      if  (X60Qx_23.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_22;
        return X60Qx_23.fld_0;}
      ;
      if  ((!(X60Qx_23.fld_1 == IL64(1)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_22);
          exc_0_sysvq0asl = X60QexitExc_23;
          goto X60QL_17;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_22);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = mean_0_funtz6gny(v_0.fld_1, NIM_FALSE);
      if  (X60Qx_24.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_24;
        return X60Qx_24.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_25 = count_0_tese4321z(X60Qx_24.fld_1);
      if  (X60Qx_25.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_24);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_25;
        return X60Qx_25.fld_0;}
      ;
      if  (X60Qx_25.fld_1 == IL64(1)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_24);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);
          exc_0_sysvq0asl = X60QexitExc_26;
          goto X60QL_16;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_24);}
    X60QL_17: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_18);}
  X60QL_16: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = argmax_0_funtz6gny(v_0.fld_1, NIM_FALSE);
    if  (X60Qx_28.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_28);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_27;
      return X60Qx_28.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_29 = toInt_0_funtz6gny(X60Qx_28.fld_1);
    if  (X60Qx_29.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_28);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_28;
      return X60Qx_29.fld_0;}
    ;
    if  ((!(X60Qx_29.fld_1 == place_0))) {
      {
        goto X60QL_27;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = argmin_0_funtz6gny(v_0.fld_1, NIM_FALSE);
      if  (X60Qx_30.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_30);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_28);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_29;
        return X60Qx_30.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_31 = toInt_0_funtz6gny(X60Qx_30.fld_1);
      if  (X60Qx_31.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_30);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_28);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_30;
        return X60Qx_31.fld_0;}
      ;
      if  (X60Qx_31.fld_1 == place_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_30);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_28);
          exc_0_sysvq0asl = X60QexitExc_31;
          goto X60QL_26;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_30);}
    X60QL_27: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_28);}
  X60QL_26: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_32 = argsort_0_bachjlq201(v_0.fld_1, IL64(-1), NIM_FALSE, NIM_TRUE);
  if  (X60Qx_32.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_32;
    return X60Qx_32.fld_0;}
  ;
  Index_0_braz3ue8c X60Qx_33 = toIndex_0_braz3ue8c(((NI64)(n_0 - IL64(1))));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_33}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_34 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_35 = index_0_braz3ue8c(X60Qx_32.fld_1, X60Qx_34);
  if  (X60Qx_35.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_33;
    return X60Qx_35.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_36 = toInt_0_funtz6gny(X60Qx_35.fld_1);
  if  (X60Qx_36.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_34;
    return X60Qx_36.fld_0;}
  ;
  if  ((!(X60Qx_36.fld_1 == place_0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ordered_0 = sort_0_bachjlq201(v_0.fld_1, IL64(-1), NIM_FALSE, NIM_TRUE);
  if  (ordered_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_35;
    return ordered_0.fld_0;}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_39 = count_0_tese4321z(ordered_0.fld_1);
    if  (X60Qx_39.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_36;
      return X60Qx_39.fld_0;}
    ;
    if  ((!(X60Qx_39.fld_1 == IL64(1)))) {
      {
        goto X60QL_38;}}
    ;
    {
      Index_0_braz3ue8c X60Qx_40 = toIndex_0_braz3ue8c(((NI64)(n_0 - IL64(1))));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
        .a = {
          X60Qx_40}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_41 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_42 = index_0_braz3ue8c(ordered_0.fld_1, X60Qx_41);
      if  (X60Qx_42.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_42);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_40));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_37;
        return X60Qx_42.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_43 = count_0_tese4321z(X60Qx_42.fld_1);
      if  (X60Qx_43.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_42);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_40));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_38;
        return X60Qx_43.fld_0;}
      ;
      if  (X60Qx_43.fld_1 == IL64(1)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_42);
          eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_40));
          exc_0_sysvq0asl = X60QexitExc_39;
          goto X60QL_37;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_42);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_40));}
    X60QL_38: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_37: ;
  NI64 X60Qx_44 = max_3_sysvq0asl(((NI64)(n_0 - IL64(2))), IL64(0));
  NI64 X60Qx_45 = before_0_braz3ue8c(X60Qx_44);
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_46 = ___1_If4noih_ans73xenm(IL64(0), X60Qx_45);
  Index_0_braz3ue8c X60Qx_47 = toIndex_2_braz3ue8c(X60Qx_46);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_47}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_48 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_3));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_49 = index_0_braz3ue8c(ordered_0.fld_1, X60Qx_48);
  if  (X60Qx_49.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_40;
    return X60Qx_49.fld_0;}
  ;
  NI64 X60Qx_50 = max_3_sysvq0asl(((NI64)(n_0 - IL64(1))), IL64(1));
  NI64 X60Qx_51 = before_0_braz3ue8c(X60Qx_50);
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_52 = ___1_If4noih_ans73xenm(IL64(1), X60Qx_51);
  Index_0_braz3ue8c X60Qx_53 = toIndex_2_braz3ue8c(X60Qx_52);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_53}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_54 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_4));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_55 = index_0_braz3ue8c(ordered_0.fld_1, X60Qx_54);
  if  (X60Qx_55.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_41;
    return X60Qx_55.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_56 = leQ_0_opeox9hqg(X60Qx_49.fld_1, X60Qx_55.fld_1);
  if  (X60Qx_56.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_42;
    return X60Qx_56.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_57 = all_0_funtz6gny(X60Qx_56.fld_1, NIM_FALSE);
  if  (X60Qx_57.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_43;
    return X60Qx_57.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_58 = toBool_0_funtz6gny(X60Qx_57.fld_1);
  if  (X60Qx_58.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_44;
    return X60Qx_58.fld_0;}
  ;
  if  ((!X60Qx_58.fld_1)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_61 = maximum_0_funtz6gny(v_0.fld_1, nothing_0.fld_1);
    if  (X60Qx_61.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_61);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_45;
      return X60Qx_61.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_62 = count_0_tese4321z(X60Qx_61.fld_1);
    if  (X60Qx_62.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_61);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_46;
      return X60Qx_62.fld_0;}
    ;
    if  ((!(X60Qx_62.fld_1 == IL64(1)))) {
      {
        goto X60QL_60;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_63 = minimum_0_funtz6gny(nothing_0.fld_1, v_0.fld_1);
      if  (X60Qx_63.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_63);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_61);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_47;
        return X60Qx_63.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_64 = count_0_tese4321z(X60Qx_63.fld_1);
      if  (X60Qx_64.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_63);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_61);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_48;
        return X60Qx_64.fld_0;}
      ;
      if  ((!(X60Qx_64.fld_1 == IL64(1)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_63);
          exc_0_sysvq0asl = X60QexitExc_49;
          goto X60QL_60;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_63);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_65 = clip_1_funtz6gny(v_0.fld_1, -1.0, 1.0);
      if  (X60Qx_65.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_65);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_61);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_50;
        return X60Qx_65.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_66 = count_0_tese4321z(X60Qx_65.fld_1);
      if  (X60Qx_66.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_65);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_61);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_51;
        return X60Qx_66.fld_0;}
      ;
      if  (X60Qx_66.fld_1 == IL64(1)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_65);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_61);
          exc_0_sysvq0asl = X60QexitExc_52;
          goto X60QL_59;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_65);}
    X60QL_60: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_61);}
  X60QL_59: ;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0.fld_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_69 = starQ_1_opeox9hqg(X60Qxc_0, 0.0);
    if  (X60Qx_69.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_69);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_53;
      return X60Qx_69.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_70 = count_0_tese4321z(X60Qx_69.fld_1);
    if  (X60Qx_70.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_69);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
      exc_0_sysvq0asl = X60QexitExc_54;
      return X60Qx_70.fld_0;}
    ;
    if  ((!(X60Qx_70.fld_1 == IL64(1)))) {
      {
        goto X60QL_68;}}
    ;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0.fld_1);
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_71 = minusQ_0_opeox9hqg(X60Qxc_1, X60Qxc_2);
      if  (X60Qx_71.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_71);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_55;
        return X60Qx_71.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_72 = count_0_tese4321z(X60Qx_71.fld_1);
      if  (X60Qx_72.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_71);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_56;
        return X60Qx_72.fld_0;}
      ;
      if  ((!(X60Qx_72.fld_1 == IL64(1)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_71);
          exc_0_sysvq0asl = X60QexitExc_57;
          goto X60QL_68;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_71);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_73 = sign_0_funtz6gny(v_0.fld_1);
      if  (X60Qx_73.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_73);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_58;
        return X60Qx_73.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_74 = count_0_tese4321z(X60Qx_73.fld_1);
      if  (X60Qx_74.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_73);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_69);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
        exc_0_sysvq0asl = X60QexitExc_59;
        return X60Qx_74.fld_0;}
      ;
      if  (X60Qx_74.fld_1 == IL64(1)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_73);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_69);
          exc_0_sysvq0asl = X60QexitExc_60;
          goto X60QL_67;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_73);}
    X60QL_68: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_69);}
  X60QL_67: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_75 = cumulativeSum_1_funtz6gny(v_0.fld_1, NIM_FALSE);
  if  (X60Qx_75.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_61;
    return X60Qx_75.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_76 = count_0_tese4321z(X60Qx_75.fld_1);
  if  (X60Qx_76.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_62;
    return X60Qx_76.fld_0;}
  ;
  if  ((!(X60Qx_76.fld_1 == ((NI64)(n_0 - place_0))))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_77 = XE2QX88QX99Q_0_opeox9hqg(v_0.fld_1, nothing_0.fld_1);
  if  (X60Qx_77.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_77);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_63;
    return X60Qx_77.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_78 = count_0_tese4321z(X60Qx_77.fld_1);
  if  (X60Qx_78.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_77);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_64;
    return X60Qx_78.fld_0;}
  ;
  if  ((!(X60Qx_78.fld_1 == IL64(1)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
    .a = {
      v_0.fld_1, v_0.fld_1}}
  ;
  openArray_0_Ilo3aqy1_ans73xenm X60Qx_79 = toOpenArray_0_I83u3f8_ans73xenm((&X60QconstRefTemp_5));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_80 = concat_0_funtz6gny(X60Qx_79, IL64(0));
  if  (X60Qx_80.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_77);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_65;
    return X60Qx_80.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_81 = uniqueValues_0_funtz6gny(X60Qx_80.fld_1);
  if  (X60Qx_81.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_81);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_77);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_66;
    return X60Qx_81.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_82 = count_0_tese4321z(X60Qx_81.fld_1);
  if  (X60Qx_82.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_81);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_77);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_75);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
    exc_0_sysvq0asl = X60QexitExc_67;
    return X60Qx_82.fld_0;}
  ;
  if  ((!(X60Qx_82.fld_1 == IL64(2)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_81);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_80);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_77);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_75);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_57);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_56);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_55);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_53));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_49);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_47));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(ordered_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_35);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_33));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_32);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(nothing_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_8);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_6));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(v_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_4);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_3);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qx_2);
  exc_0_sysvq0asl = X60QexitExc_68;
  return IL64(0);}
ErrorCode_0_sysvq0asl checkTable_0_tese4321z(NI64 rows_0, NI64 steps_0, NI64 columns_0, DType_0_dtyez3dct1 dtype_1, Backend_0_dis5o5k5u1 backend_1){
  NI64 X60Qxc_3 = nimCheckDiv(((NI64)IL64(2)));
  NI64 X60Qxc_4 = nimCheckDiv(((NI64)IL64(2)));
  X60Qt_0_IAarrayAtupleAiS64ZAiS64ZZS3_tese4321z X60QconstRefTemp_0 = (X60Qt_0_IAarrayAtupleAiS64ZAiS64ZZS3_tese4321z){
    .a = {
      (X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = IL64(0)}
      , (X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm){
        .fld_0 = ((NI64)(rows_0 - IL64(1))), .fld_1 = ((NI64)(steps_0 - IL64(1)))}
      , (X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm){
        .fld_0 = ((NI64)_Qlengc_sdiv64(rows_0, ((NI64)X60Qxc_3))), .fld_1 = ((NI64)_Qlengc_sdiv64(steps_0, ((NI64)X60Qxc_4)))}}}
  ;
  openArray_0_Ilbwqwr_tese4321z X60Qx_83 = toOpenArray_0_Igj40k61_tese4321z((&X60QconstRefTemp_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_I5h28qm1_tese4321z(X60Qx_83);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm* X60Qii_2 = getQ_11_Iwns6nvX60Qbody_0_tese4321z(X60Qx_83, X60Qii_0);
          NI64* X60Qii_4 = (&(*X60Qii_2).fld_0);
          NI64* X60Qii_5 = (&(*X60Qii_2).fld_1);
          {
            seq_0_Iotb7mc_alg6wab0a X60Qii_6 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
              .a = {
                rows_0, steps_0}}
            );
            openArray_0_Ij9i6zj_alg6wab0a X60Qii_7 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_6));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_8 = zeros_1_funtz6gny(X60Qii_7, dtype_1, backend_1);
            if  (X60Qii_8.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              exc_0_sysvq0asl = X60QexitExc_69;
              return X60Qii_8.fld_0;}
            ;
            Index_0_braz3ue8c X60Qii_9 = toIndex_0_braz3ue8c((*X60Qii_4));
            Index_0_braz3ue8c X60Qii_10 = toIndex_0_braz3ue8c((*X60Qii_5));
            X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
              .a = {
                X60Qii_9, X60Qii_10}}
            ;
            openArray_0_Iud7g38_ans73xenm X60Qii_11 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = assign_1_braz3ue8c(X60Qii_8.fld_1, X60Qii_11, NAN);
            if  (X60QcanRaise_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              exc_0_sysvq0asl = X60QexitExc_70;
              return X60QcanRaise_0;}
            ;
            seq_0_Iotb7mc_alg6wab0a X60Qii_12 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
              .a = {
                steps_0, columns_0}}
            );
            openArray_0_Ij9i6zj_alg6wab0a X60Qii_13 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_12));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_14 = zeros_1_funtz6gny(X60Qii_13, dtype_1, backend_1);
            if  (X60Qii_14.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              exc_0_sysvq0asl = X60QexitExc_71;
              return X60Qii_14.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_15 = XE2QX88QX99Q_0_opeox9hqg(X60Qii_8.fld_1, X60Qii_14.fld_1);
            if  (X60Qii_15.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              exc_0_sysvq0asl = X60QexitExc_72;
              return X60Qii_15.fld_0;}
            ;
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_16 = count_0_tese4321z(X60Qii_15.fld_1);
              if  (X60Qii_16.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
                eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
                eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                exc_0_sysvq0asl = X60QexitExc_73;
                return X60Qii_16.fld_0;}
              ;
              if  ((!(X60Qii_16.fld_1 == columns_0))) {
                {
                  goto X60Qii_21;}}
              ;
              {
                Index_0_braz3ue8c X60Qii_17 = toIndex_0_braz3ue8c((*X60Qii_4));
                X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
                  .a = {
                    X60Qii_17}}
                ;
                openArray_0_Iud7g38_ans73xenm X60Qii_18 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_19 = index_0_braz3ue8c(X60Qii_15.fld_1, X60Qii_18);
                if  (X60Qii_19.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_19);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_17));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                  exc_0_sysvq0asl = X60QexitExc_74;
                  return X60Qii_19.fld_0;}
                ;
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_20 = count_0_tese4321z(X60Qii_19.fld_1);
                if  (X60Qii_20.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_19);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_17));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                  exc_0_sysvq0asl = X60QexitExc_75;
                  return X60Qii_20.fld_0;}
                ;
                if  (X60Qii_20.fld_1 == columns_0) {
                  {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_19);
                    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_17));
                    exc_0_sysvq0asl = X60QexitExc_76;
                    goto X60Qii_22;}}
                ;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_19);
                eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_17));}
              X60Qii_21: ;
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}
            X60Qii_22: ;
            seq_0_Iotb7mc_alg6wab0a X60Qii_23 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
              .a = {
                steps_0, columns_0}}
            );
            openArray_0_Ij9i6zj_alg6wab0a X60Qii_24 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_23));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_25 = zeros_1_funtz6gny(X60Qii_24, dtype_1, backend_1);
            if  (X60Qii_25.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_25);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_23);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              exc_0_sysvq0asl = X60QexitExc_77;
              return X60Qii_25.fld_0;}
            ;
            Index_0_braz3ue8c X60Qii_26 = toIndex_0_braz3ue8c((*X60Qii_5));
            Index_0_braz3ue8c X60Qii_27 = toIndex_0_braz3ue8c(((NI64)(columns_0 - IL64(1))));
            X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
              .a = {
                X60Qii_26, X60Qii_27}}
            ;
            openArray_0_Iud7g38_ans73xenm X60Qii_28 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_3));
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = assign_1_braz3ue8c(X60Qii_25.fld_1, X60Qii_28, INF);
            if  (X60QcanRaise_1) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_27));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_26));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_25);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_23);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              exc_0_sysvq0asl = X60QexitExc_78;
              return X60QcanRaise_1;}
            ;
            seq_0_Iotb7mc_alg6wab0a X60Qii_29 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
              .a = {
                rows_0, steps_0}}
            );
            openArray_0_Ij9i6zj_alg6wab0a X60Qii_30 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_29));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_31 = zeros_1_funtz6gny(X60Qii_30, dtype_1, backend_1);
            if  (X60Qii_31.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_31);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_27));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_26));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_25);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_23);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              exc_0_sysvq0asl = X60QexitExc_79;
              return X60Qii_31.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_32 = XE2QX88QX99Q_0_opeox9hqg(X60Qii_31.fld_1, X60Qii_25.fld_1);
            if  (X60Qii_32.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_32);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_31);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_27));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_26));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_25);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_23);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              exc_0_sysvq0asl = X60QexitExc_80;
              return X60Qii_32.fld_0;}
            ;
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_33 = count_0_tese4321z(X60Qii_32.fld_1);
              if  (X60Qii_33.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_32);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_31);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
                eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_27));
                eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_26));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_25);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_23);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
                eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
                eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                exc_0_sysvq0asl = X60QexitExc_81;
                return X60Qii_33.fld_0;}
              ;
              if  ((!(X60Qii_33.fld_1 == rows_0))) {
                {
                  goto X60Qii_39;}}
              ;
              {
                Index_0_braz3ue8c X60Qii_34 = specialIndex_0_braz3ue8c(IL64(2));
                Index_0_braz3ue8c X60Qii_35 = toIndex_0_braz3ue8c(((NI64)(columns_0 - IL64(1))));
                X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
                  .a = {
                    X60Qii_34, X60Qii_35}}
                ;
                openArray_0_Iud7g38_ans73xenm X60Qii_36 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_4));
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_37 = index_0_braz3ue8c(X60Qii_32.fld_1, X60Qii_36);
                if  (X60Qii_37.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_37);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_35));
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_34));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_32);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_31);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_27));
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_26));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_25);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_23);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                  exc_0_sysvq0asl = X60QexitExc_82;
                  return X60Qii_37.fld_0;}
                ;
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_38 = count_0_tese4321z(X60Qii_37.fld_1);
                if  (X60Qii_38.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_37);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_35));
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_34));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_32);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_31);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_27));
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_26));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_25);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_23);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
                  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                  exc_0_sysvq0asl = X60QexitExc_83;
                  return X60Qii_38.fld_0;}
                ;
                if  (X60Qii_38.fld_1 == rows_0) {
                  {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_37);
                    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_35));
                    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_34));
                    exc_0_sysvq0asl = X60QexitExc_84;
                    goto X60Qii_40;}}
                ;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_37);
                eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_35));
                eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_34));}
              X60Qii_39: ;
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}
            X60Qii_40: ;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_32);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_31);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_27));
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_26));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_25);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_23);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_15);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_14);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_12);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_10));
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_9));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_I5h28qm1_tese4321z(X60Qx_83);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl main_0_tese4321z(void){
  {
    Backend_0_dis5o5k5u1 X60Qii_41 = IL64(0);
    while  (NIM_TRUE) {
      {
        X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1 X60QconstRefTemp_0 = (X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1){
          .a = {
            IL64(10), IL64(9)}}
        ;
        openArray_0_Io5vg5v1_con0ljxz8 X60Qii_43 = toOpenArray_0_Iqbmvbh1_dtyez3dct1((&X60QconstRefTemp_0));
        {
          NI64 X60Qii_59 = IL64(0);
          NI64 X60Qii_60 = len_6_Ianlwwu_con0ljxz8(X60Qii_43);
          if  (X60Qii_59 < X60Qii_60) {
            while  (NIM_TRUE) {
              {
                DType_0_dtyez3dct1* X60Qii_61 = getQ_11_I6o965cX60Qbody_0_tese4321z(X60Qii_43, X60Qii_59);
                {
                  {
                    NB8 X60Qii_63 = held_0_defnmf4di((*X60Qii_61), X60Qii_41);
                    if  ((!X60Qii_63)) {
                      {
                        goto X60Qii_75;}}
                    ;
                    X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1 X60QconstRefTemp_1 = (X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1){
                      .a = {
                        IL64(1), IL64(2), IL64(3), IL64(8), IL64(9), IL64(17)}}
                    ;
                    openArray_0_Ij9i6zj_alg6wab0a X60Qii_64 = toOpenArray_0_Iw6753j_tesbhq5v41((&X60QconstRefTemp_1));
                    {
                      NI64 X60Qii_76 = IL64(0);
                      NI64 X60Qii_77 = len_6_I1j98r6_ans73xenm(X60Qii_64);
                      if  (X60Qii_76 < X60Qii_77) {
                        while  (NIM_TRUE) {
                          {
                            NI64* X60Qii_78 = getQ_11_I07krrj1X60Qbody_0_tese4321z(X60Qii_64, X60Qii_76);
                            {
                              {
                                NI64 X60Qlf_10 = IL64(0);
                                NI64 X60Qii_82 = X60Qlf_10;
                                if  (X60Qii_82 < (*X60Qii_78)) {
                                  while  (NIM_TRUE) {
                                    {
                                      {
                                        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkRow_0_tese4321z((*X60Qii_78), X60Qii_82, (*X60Qii_61), X60Qii_41);
                                        if  (X60QcanRaise_0) {
                                          return X60QcanRaise_0;}
                                        ;}
                                      X60Qii_82 = ((NI64)(X60Qii_82 + IL64(1)));}
                                    if (!(X60Qii_82 < (*X60Qii_78))) break;}}
                                ;
                                X60Qii_83: ;}
                              X60Qii_81: ;}
                            X60Qii_76 = ((NI64)(X60Qii_76 + IL64(1)));}
                          X60Qii_77 = len_6_I1j98r6_ans73xenm(X60Qii_64);
                          if (!(X60Qii_76 < X60Qii_77)) break;}}
                      ;
                      X60Qii_79: ;}
                    X60Qii_68: ;
                    X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8 X60QconstRefTemp_2 = (X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8){
                      .a = {
                        IL64(127), IL64(128), IL64(129), IL64(257), IL64(8193)}}
                    ;
                    openArray_0_Ij9i6zj_alg6wab0a X60Qii_69 = toOpenArray_0_Iemt8np_tes0qtkz8((&X60QconstRefTemp_2));
                    {
                      NI64 X60Qii_84 = IL64(0);
                      NI64 X60Qii_85 = len_6_I1j98r6_ans73xenm(X60Qii_69);
                      if  (X60Qii_84 < X60Qii_85) {
                        while  (NIM_TRUE) {
                          {
                            NI64* X60Qii_86 = getQ_11_I07krrj1X60Qbody_0_tese4321z(X60Qii_69, X60Qii_84);
                            {
                              X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1 X60QconstRefTemp_3 = (X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1){
                                .a = {
                                  IL64(0), IL64(1), IL64(63), IL64(126), ((NI64)((*X60Qii_86) - IL64(2))), ((NI64)((*X60Qii_86) - IL64(1)))}}
                              ;
                              openArray_0_Ij9i6zj_alg6wab0a X60Qii_88 = toOpenArray_0_Iw6753j_tesbhq5v41((&X60QconstRefTemp_3));
                              {
                                NI64 X60Qii_91 = IL64(0);
                                NI64 X60Qii_92 = len_6_I1j98r6_ans73xenm(X60Qii_88);
                                if  (X60Qii_91 < X60Qii_92) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI64* X60Qii_93 = getQ_11_I07krrj1X60Qbody_0_tese4321z(X60Qii_88, X60Qii_91);
                                      {
                                        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkRow_0_tese4321z((*X60Qii_86), (*X60Qii_93), (*X60Qii_61), X60Qii_41);
                                        if  (X60QcanRaise_1) {
                                          return X60QcanRaise_1;}
                                        ;}
                                      X60Qii_91 = ((NI64)(X60Qii_91 + IL64(1)));}
                                    X60Qii_92 = len_6_I1j98r6_ans73xenm(X60Qii_88);
                                    if (!(X60Qii_91 < X60Qii_92)) break;}}
                                ;
                                X60Qii_94: ;}
                              X60Qii_90: ;}
                            X60Qii_84 = ((NI64)(X60Qii_84 + IL64(1)));}
                          X60Qii_85 = len_6_I1j98r6_ans73xenm(X60Qii_69);
                          if (!(X60Qii_84 < X60Qii_85)) break;}}
                      ;
                      X60Qii_87: ;}
                    X60Qii_74: ;
                    ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkTable_0_tese4321z(IL64(6), IL64(8), IL64(8), (*X60Qii_61), X60Qii_41);
                    if  (X60QcanRaise_2) {
                      return X60QcanRaise_2;}
                    ;
                    ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkTable_0_tese4321z(IL64(13), IL64(257), IL64(17), (*X60Qii_61), X60Qii_41);
                    if  (X60QcanRaise_3) {
                      return X60QcanRaise_3;}
                    ;}
                  X60Qii_75: ;}
                X60Qii_59 = ((NI64)(X60Qii_59 + IL64(1)));}
              X60Qii_60 = len_6_Ianlwwu_con0ljxz8(X60Qii_43);
              if (!(X60Qii_59 < X60Qii_60)) break;}}
          ;
          X60Qii_62: ;}
        X60Qii_58: ;}
      if  (X60Qii_41 == IL64(2)) {
        {
          goto X60Qii_42;}}
      ;
      X60Qii_41 = ((Backend_0_dis5o5k5u1)(X60Qii_41 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_42: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
static inline openArray_0_Ilbwqwr_tese4321z toOpenArray_0_Igj40k61_tese4321z(X60Qt_0_IAarrayAtupleAiS64ZAiS64ZZS3_tese4321z* x_10){
  openArray_0_Ilbwqwr_tese4321z result_27;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_27 = (openArray_0_Ilbwqwr_tese4321z){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_27 = (openArray_0_Ilbwqwr_tese4321z){
        .a_0 = ((X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm*)(&(*x_10))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_27;}
static inline NI64 len_6_I5h28qm1_tese4321z(openArray_0_Ilbwqwr_tese4321z a_25){
  NI64 result_61;
  result_61 = a_25.len_0;
  return result_61;}
static inline X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm* getQ_11_Iwns6nvX60Qbody_0_tese4321z(openArray_0_Ilbwqwr_tese4321z xX60Qb_18, NI64 idxX60Qb_3){
  X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm* result_63;
  result_63 = (&xX60Qb_18.a_0[idxX60Qb_3]);
  return result_63;}
static inline DType_0_dtyez3dct1* getQ_11_I6o965cX60Qbody_0_tese4321z(openArray_0_Io5vg5v1_con0ljxz8 xX60Qb_19, NI64 idxX60Qb_4){
  DType_0_dtyez3dct1* result_67;
  result_67 = (&xX60Qb_19.a_0[idxX60Qb_4]);
  return result_67;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_tese4321z(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_20, NI64 idxX60Qb_5){
  NI64* result_68;
  result_68 = (&xX60Qb_20.a_0[idxX60Qb_5]);
  return result_68;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_69 = dest_0.fld_1;
    {
      if  (destX60Qh_69) {
        NB8 X60QxX60Qh_70 = arcDec_0_sysvq0asl((&(*destX60Qh_69).r_00));
        if  (X60QxX60Qh_70) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_69).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_69);}
        ;}
      ;
      returnLabelX60Qh_71: ;}}}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tese4321z(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tese4321z(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      Exception_0_sysvq0asl* X60QvtableTemp_0 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_0).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_0)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tese4321z(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
N_NOINLINE void X60Qini_0_tese4321z(void){
  if (X60QiniGuard_0_tese4321z){
    return;}
  X60QiniGuard_0_tese4321z = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  ErrorCode_0_sysvq0asl X60Qcode_1;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tese4321z();
      if  (X60QcanRaise_2) {
        X60Qcode_1 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_1 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tese4321z(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tese4321z(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_1);
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((*e_0).d_00.Q.msg_0);}}
      ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tese4321z(X60Qerr_1);}}
  X60Qexend_1: ;}
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8){
  openArray_0_Iud7g38_ans73xenm result_48;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_48 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_48 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = ((Index_0_braz3ue8c*)(&(*x_8))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_48;}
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
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190){
  NI64 result_32;
  NI64 X60Qx_9;
  if  (y_190 <= x_237) {
    {
      X60Qx_9 = x_237;}}
  else {
    {
      X60Qx_9 = y_190;}}
  ;
  result_32 = X60Qx_9;
  return result_32;}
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
static inline NI64 nimCheckDiv(NI64 d_0){
  NI64 result_238;
  result_238 = d_0;
  if  (result_238 == ((NI64)IL64(0))) {
    {
      panic_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 8028074707559998718ull, .more_0 = (&strlit_0_I6183454302388661071_sysvq0asl)}
      );}}
  ;
  return result_238;}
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
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_0_Iqbmvbh1_dtyez3dct1(X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1* x_2){
  openArray_0_Io5vg5v1_con0ljxz8 result_21;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_21 = (openArray_0_Io5vg5v1_con0ljxz8){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_21 = (openArray_0_Io5vg5v1_con0ljxz8){
        .a_0 = ((DType_0_dtyez3dct1*)(&(*x_2))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_21;}
static inline NI64 len_6_Ianlwwu_con0ljxz8(openArray_0_Io5vg5v1_con0ljxz8 a_67){
  NI64 result_191;
  result_191 = a_67.len_0;
  return result_191;}
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iw6753j_tesbhq5v41(X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1* x_29){
  openArray_0_Ij9i6zj_alg6wab0a result_69;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(5))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_69 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_69 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_29))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(5))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_69;}
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25){
  NI64 result_72;
  result_72 = a_25.len_0;
  return result_72;}
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iemt8np_tes0qtkz8(X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8* x_14){
  openArray_0_Ij9i6zj_alg6wab0a result_21;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(4))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_21 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_21 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_14))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(4))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_21;}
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
