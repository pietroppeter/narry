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
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct Match_0_onei0oniw{
  NB8 found_0;
  NB8 ok_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* first_0;}
Match_0_onei0oniw;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct Lane_0_onei0oniw{
  NF64* row_0;
  NB8 still_0;
  seq_0_Izimvvd1_ans73xenm copies_0;}
Lane_0_onei0oniw;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4caneX2e0X2eonei0oniw_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  Lane_0_onei0oniw fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4caneX2e0X2eonei0oniw_ask5c81m5;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(CpuArray_Obj_0_bufycwoyy1* dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 own_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
static inline NB8 holdsFloat64_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_47);
static inline NB8 isOneNumber_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_48);
extern NB8 liesInOneBlock_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_51);
extern NB8 haveOneShape_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_49, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_14);
extern NI64 itemsOf_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_50);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 newLike_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_53);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* asarray_1_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* own_0);
extern NF64* numbersOf_1_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_52);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I10512468462690947708_bufycwoyy1;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* emptyCpuArray_0_cpuy20tdr1(void);
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* nothing_0_onei0oniw;
NB8 X60QiniGuard_0_onei0oniw;
static inline Match_0_onei0oniw noMatch_0_onei0oniw(void){
  Match_0_onei0oniw result_0;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_3 = (&(*(&result_0)).first_0);
        {
          (*destX60Qh_3) = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_0;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* srcX60Qh_5 = nothing_0_onei0oniw;
    {
      if  (srcX60Qh_5) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_5).r_00));}
      ;
      X60Qxc_0 = srcX60Qh_5;
      returnLabelX60Qh_7: ;}}
  result_0 = (Match_0_onei0oniw){
    .found_0 = NIM_FALSE, .ok_0 = NIM_TRUE, .first_0 = X60Qxc_0}
  ;
  return result_0;}
static inline void forget_0_onei0oniw(Match_0_onei0oniw* m_0){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_0 = (&(*m_0).first_0);
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_8 = (*X60Qlhs_0);
    {
      if  (destX60Qh_8) {
        NB8 X60QxX60Qh_9 = arcDec_0_sysvq0asl((&(*destX60Qh_8).r_00));
        if  (X60QxX60Qh_9) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_8).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_8);}
        ;}
      ;
      returnLabelX60Qh_10: ;}}
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_1;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* srcX60Qh_11 = nothing_0_onei0oniw;
    {
      if  (srcX60Qh_11) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_11).r_00));}
      ;
      X60Qxc_1 = srcX60Qh_11;
      returnLabelX60Qh_13: ;}}
  (*X60Qlhs_0) = X60Qxc_1;}
ErrorCode_0_sysvq0asl match_0_onei0oniw(Match_0_onei0oniw* m_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0){
  if  ((!(*m_1).ok_0)) {
    {
      return IL64(0);}}
  ;
  Backend_0_dis5o5k5u1 X60Qx_0 = backend_1_bachjlq201(x_0);
  if  ((!(X60Qx_0 == IL64(0)))) {
    {
      (*m_1).ok_0 = NIM_FALSE;
      return IL64(0);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 own_0 = own_0_dis5o5k5u1(x_0);
  if  (own_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_16 = own_0.fld_1;
          {
            if  (destX60Qh_16) {
              NB8 X60QxX60Qh_17 = arcDec_0_sysvq0asl((&(*destX60Qh_16).r_00));
              if  (X60QxX60Qh_17) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_16).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_16);}
              ;}
            ;
            returnLabelX60Qh_18: ;}}
        returnLabelX60Qh_15: ;}}
    exc_0_sysvq0asl = X60QexitExc_0;
    return own_0.fld_0;}
  ;
  NB8 X60Qx_1 = holdsFloat64_0_cpuy20tdr1(own_0.fld_1);
  if  ((!X60Qx_1)) {
    {
      (*m_1).ok_0 = NIM_FALSE;}}
  else {
    {
      NB8 X60Qx_2 = isOneNumber_0_cpuy20tdr1(own_0.fld_1);
      if  (X60Qx_2) {
        {
          }}
      else {
        {
          NB8 X60Qx_3 = liesInOneBlock_0_cpuy20tdr1(own_0.fld_1);
          if  ((!X60Qx_3)) {
            {
              (*m_1).ok_0 = NIM_FALSE;}}
          else {
            {
              if  ((!(*m_1).found_0)) {
                {
                  (*m_1).found_0 = NIM_TRUE;
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_1 = (&(*m_1).first_0);
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_19 = (*X60Qlhs_1);
                    {
                      if  (destX60Qh_19) {
                        NB8 X60QxX60Qh_20 = arcDec_0_sysvq0asl((&(*destX60Qh_19).r_00));
                        if  (X60QxX60Qh_20) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_19).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_19);}
                        ;}
                      ;
                      returnLabelX60Qh_21: ;}}
                  (*X60Qlhs_1) = own_0.fld_1;
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_22 = (&own_0.fld_1);
                    {
                      (*destX60Qh_22) = NIM_NIL;
                      returnLabelX60Qh_23: ;}}}}
              else {
                {
                  NB8 X60Qx_4 = haveOneShape_0_cpuy20tdr1((*m_1).first_0, own_0.fld_1);
                  if  ((!X60Qx_4)) {
                    {
                      (*m_1).ok_0 = NIM_FALSE;}}
                  ;}}
              ;}}
          ;}}
      ;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_26 = own_0.fld_1;
        {
          if  (destX60Qh_26) {
            NB8 X60QxX60Qh_27 = arcDec_0_sysvq0asl((&(*destX60Qh_26).r_00));
            if  (X60QxX60Qh_27) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_26).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_26);}
            ;}
          ;
          returnLabelX60Qh_28: ;}}
      returnLabelX60Qh_25: ;}}
  exc_0_sysvq0asl = X60QexitExc_1;
  return IL64(0);}
static inline void match_1_onei0oniw(Match_0_onei0oniw* m_2, NF64 x_1){
  }
static inline void match_2_onei0oniw(Match_0_onei0oniw* m_3, NI64 x_2){
  }
void match_3_onei0oniw(Match_0_onei0oniw* m_4, Complex_0_Ilfacl51_ask5c81m5 x_3){
  (*m_4).ok_0 = NIM_FALSE;}
NB8 fits_0_onei0oniw(Match_0_onei0oniw m_5, NI64 operations_0){
  NB8 result_1;
  NB8 X60Qx_5;
  if  (m_5.ok_0) {
    {
      X60Qx_5 = m_5.found_0;}}
  else {
    {
      X60Qx_5 = NIM_FALSE;}}
  ;
  result_1 = X60Qx_5;
  return result_1;}
NI64 countOf_0_onei0oniw(Match_0_onei0oniw m_6){
  NI64 result_2;
  result_2 = itemsOf_0_cpuy20tdr1(m_6.first_0);
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm answerOf_0_onei0oniw(Match_0_onei0oniw m_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_31 = (&(*(&result_3)).fld_1);
        {
          (*destX60Qh_31) = NIM_NIL;
          returnLabelX60Qh_32: ;}}
      returnLabelX60Qh_30: ;}}
  result_3.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_6 = newLike_0_cpuy20tdr1(m_7.first_0);
  if  (X60Qx_6.fld_0) {
    result_3.fld_0 = X60Qx_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_35 = X60Qx_6.fld_1;
          {
            if  (destX60Qh_35) {
              NB8 X60QxX60Qh_36 = arcDec_0_sysvq0asl((&(*destX60Qh_35).r_00));
              if  (X60QxX60Qh_36) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_35).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_35);}
              ;}
            ;
            returnLabelX60Qh_37: ;}}
        returnLabelX60Qh_34: ;}}
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&result_3.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_38 = (*X60Qlhs_2);
    {
      if  (destX60Qh_38) {
        NB8 X60QxX60Qh_39 = arcDec_0_sysvq0asl((&(*destX60Qh_38).r_00));
        if  (X60QxX60Qh_39) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_38).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_38);}
        ;}
      ;
      returnLabelX60Qh_40: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = asarray_1_dis5o5k5u1(X60Qx_6.fld_1);
  (*X60Qlhs_2) = X60Qxc_2;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_43 = X60Qx_6.fld_1;
        {
          if  (destX60Qh_43) {
            NB8 X60QxX60Qh_44 = arcDec_0_sysvq0asl((&(*destX60Qh_43).r_00));
            if  (X60QxX60Qh_44) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_43).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_43);}
            ;}
          ;
          returnLabelX60Qh_45: ;}}
      returnLabelX60Qh_42: ;}}
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4caneX2e0X2eonei0oniw_ask5c81m5 laneOf_0_onei0oniw(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, NI64 n_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4caneX2e0X2eonei0oniw_ask5c81m5 result_4;
  {
    {
      {
        Lane_0_onei0oniw* destX60Qh_48 = (&(*(&result_4)).fld_1);
        {
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_50 = (&(*destX60Qh_48).copies_0);
            {
              (*sX60Qh_50).len_0 = IL64(0);
              (*sX60Qh_50).data_0 = NIM_NIL;
              returnLabelX60Qh_51: ;}}
          returnLabelX60Qh_49: ;}}
      returnLabelX60Qh_47: ;}}
  result_4.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 own_1 = own_0_dis5o5k5u1(x_4);
  if  (own_1.fld_0) {
    result_4.fld_0 = own_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_54 = own_1.fld_1;
          {
            if  (destX60Qh_54) {
              NB8 X60QxX60Qh_55 = arcDec_0_sysvq0asl((&(*destX60Qh_54).r_00));
              if  (X60QxX60Qh_55) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_54).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_54);}
              ;}
            ;
            returnLabelX60Qh_56: ;}}
        returnLabelX60Qh_53: ;}}
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_4;}
  ;
  NF64* row_0 = numbersOf_1_cpuy20tdr1(own_1.fld_1);
  seq_0_Izimvvd1_ans73xenm X60Qx_7;
  {
    {
      X60Qx_7 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_62: ;}}
  Lane_0_onei0oniw* X60Qlhs_3 = (&result_4.fld_1);
  seq_0_Izimvvd1_ans73xenm X60Qtmp_4 = X60Qx_7;
  {
    Lane_0_onei0oniw* destX60Qh_70 = (&(*X60Qlhs_3));
    {
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_72 = (*destX60Qh_70).copies_0;
        {
          if  ((!(sX60Qh_72.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_73 = IL64(0);
              XC2QXB4QlxX60Qh_74: ;
              NB8 fencedX60Qh_75;
              {
                {
                  fencedX60Qh_75 = NIM_FALSE;
                  returnLabelX60Qh_78: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_72.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_75);}}
          ;
          returnLabelX60Qh_76: ;}}
      returnLabelX60Qh_71: ;}}
  (*X60Qlhs_3) = (Lane_0_onei0oniw){
    .row_0 = row_0, .still_0 = NIM_FALSE, .copies_0 = X60Qtmp_4}
  ;
  NB8 X60Qx_8 = isOneNumber_0_cpuy20tdr1(own_1.fld_1);
  if  (X60Qx_8) {
    {
      result_4.fld_1.still_0 = NIM_TRUE;
      NI64 X60Qx_9;
      if  (n_0 < ((NI64)IL64(256))) {
        {
          X60Qx_9 = n_0;}}
      else {
        {
          X60Qx_9 = ((NI64)IL64(256));}}
      ;
      NI64 size_1 = X60Qx_9;
      seq_0_Izimvvd1_ans73xenm X60Qx_10;
      {
        {
          if  ((!(IL64(0) <= size_1))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I10512468462690947708_bufycwoyy1)}
            );}
          ;
          {
            {
              if  (size_1 == IL64(0)) {
                X60Qx_10 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = size_1, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_84;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_91;
                    LENGC_OVF_ = __builtin_mul_overflow(size_1, sizeof(NF64), &X60QconstRefTempX60Qh_91);
                    memSizeX60Qh_84 = X60QconstRefTempX60Qh_91;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_93;}
                    ;
                    XC2QXB4QczX60Qh_92: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < size_1))) {
                      goto XC2QXB4QceX60Qh_94;}
                    ;
                    XC2QXB4QctX60Qh_93: ;
                    {
                      memSizeX60Qh_84 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_94: ;
                    returnLabelX60Qh_95: ;}}
                void* X60QxX60Qh_85 = alloc_1_sysvq0asl(memSizeX60Qh_84);
                X60Qx_10 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = size_1, .data_0 = ((NF64*)X60QxX60Qh_85)}
                ;
                if  ((!(X60Qx_10.data_0 == NIM_NIL))) {
                  NI64 iX60Qh_86 = IL64(0);
                  if  (iX60Qh_86 < size_1) {
                    while  (NIM_TRUE) {
                      X60Qx_10.data_0[iX60Qh_86] = ((NF64)0.0);
                      iX60Qh_86 = ((NI64)(iX60Qh_86 + IL64(1)));
                      if (!(iX60Qh_86 < size_1)) break;}}
                  ;
                  XC2QXB4QlxX60Qh_87: ;}
                else {
                  X60Qx_10.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_84);}
                ;}
              ;
              returnLabelX60Qh_88: ;}}
          returnLabelX60Qh_81: ;}}
      seq_0_Izimvvd1_ans73xenm* X60Qlhs_5 = (&result_4.fld_1.copies_0);
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_96 = (*X60Qlhs_5);
        {
          if  ((!(sX60Qh_96.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_97 = IL64(0);
              XC2QXB4QlxX60Qh_98: ;
              NB8 fencedX60Qh_99;
              {
                {
                  fencedX60Qh_99 = NIM_FALSE;
                  returnLabelX60Qh_102: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_96.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_99);}}
          ;
          returnLabelX60Qh_100: ;}}
      (*X60Qlhs_5) = X60Qx_10;
      {
        NI64 X60Qlf_0 = IL64(0);
        NI64 X60Qii_0 = X60Qlf_0;
        if  (X60Qii_0 < size_1) {
          while  (NIM_TRUE) {
            {
              {
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_103 = (&result_4.fld_1.copies_0);
                  NF64 elemX60Qh_105 = row_0[IL64(0)];
                  {
                    if  ((!(X60Qii_0 < (*sX60Qh_103).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60Qii_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                      );}
                    ;
                    {
                      {
                        (*sX60Qh_103).data_0[X60Qii_0] = elemX60Qh_105;
                        returnLabelX60Qh_110: ;}}
                    returnLabelX60Qh_106: ;}}}
              X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
            if (!(X60Qii_0 < size_1)) break;}}
        ;
        X60Qii_1: ;}
      XC2QXB4Qlx_1: ;
      NF64* X60Qx_11;
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_111 = result_4.fld_1.copies_0;
        {
          NI64 X60QxX60Qh_114;
          {
            {
              X60QxX60Qh_114 = sX60Qh_111.len_0;
              returnLabelX60Qh_119: ;}}
          if  (X60QxX60Qh_114 == IL64(0)) {
            {
              X60Qx_11 = ((NF64*)((NI64)IL64(8)));}}
          else {
            {
              NF64* X60QxX60Qh_115;
              {
                {
                  X60QxX60Qh_115 = (&(*(&sX60Qh_111)).data_0[IL64(0)]);
                  returnLabelX60Qh_123: ;}}
              X60Qx_11 = ((NF64*)(&(*X60QxX60Qh_115)));}}
          ;
          returnLabelX60Qh_116: ;}}
      result_4.fld_1.row_0 = X60Qx_11;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_126 = own_1.fld_1;
        {
          if  (destX60Qh_126) {
            NB8 X60QxX60Qh_127 = arcDec_0_sysvq0asl((&(*destX60Qh_126).r_00));
            if  (X60QxX60Qh_127) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_126).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_126);}
            ;}
          ;
          returnLabelX60Qh_128: ;}}
      returnLabelX60Qh_125: ;}}
  exc_0_sysvq0asl = X60QexitExc_5;
  return result_4;}
static inline NF64 laneOf_1_onei0oniw(NF64 x_5, NI64 n_1){
  NF64 result_6;
  result_6 = x_5;
  return result_6;}
static inline NF64 laneOf_2_onei0oniw(NI64 x_6, NI64 n_2){
  NF64 result_7;
  result_7 = ((NF64)x_6);
  return result_7;}
static inline NF64 laneOf_3_onei0oniw(Complex_0_Ilfacl51_ask5c81m5 x_7, NI64 n_3){
  NF64 result_8;
  result_8 = x_7.re_0;
  return result_8;}
static inline NI64 blockAt_0_onei0oniw(NI64 start_0, NI64 count_0){
  NI64 result_9;
  result_9 = ((NI64)(count_0 - start_0));
  if  (((NI64)IL64(256)) < result_9) {
    {
      result_9 = ((NI64)IL64(256));}}
  ;
  return result_9;}
static inline NF64* rowAt_0_onei0oniw(Lane_0_onei0oniw* x_8, NI64 start_1){
  NF64* result_10;
  NF64* X60Qx_12;
  if  ((*x_8).still_0) {
    {
      X60Qx_12 = (*x_8).row_0;}}
  else {
    {
      X60Qx_12 = ((NF64*)(&(*x_8).row_0[start_1]));}}
  ;
  result_10 = X60Qx_12;
  return result_10;}
static inline NF64 rowAt_1_onei0oniw(NF64 x_9, NI64 start_2){
  NF64 result_11;
  result_11 = x_9;
  return result_11;}
static inline NF64 itemOf_0_onei0oniw(NF64* x_10, NI64 i_0){
  NF64 result_12;
  result_12 = x_10[i_0];
  return result_12;}
static inline NF64 itemOf_1_onei0oniw(NF64 x_11, NI64 i_1){
  NF64 result_13;
  result_13 = x_11;
  return result_13;}
static inline NF64 squareOf_0_onei0oniw(NF64 x_12){
  NF64 result_14;
  result_14 = ((NF64)(x_12 * x_12));
  return result_14;}
void eQdestroyQ_SX4datchX2e0X2eonei0oniw_0_onei0oniw(Match_0_onei0oniw dest_0){
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_205 = dest_0.first_0;
    {
      if  (destX60Qh_205) {
        NB8 X60QxX60Qh_206 = arcDec_0_sysvq0asl((&(*destX60Qh_205).r_00));
        if  (X60QxX60Qh_206) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_205).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_205);}
        ;}
      ;
      returnLabelX60Qh_207: ;}}}
void eQdestroyQ_SX4caneX2e0X2eonei0oniw_0_onei0oniw(Lane_0_onei0oniw* dest_0){
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_225 = (*dest_0).copies_0;
    {
      if  ((!(sX60Qh_225.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_226 = IL64(0);
          XC2QXB4QlxX60Qh_227: ;
          NB8 fencedX60Qh_228;
          {
            {
              fencedX60Qh_228 = NIM_FALSE;
              returnLabelX60Qh_231: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_225.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_228);}}
      ;
      returnLabelX60Qh_229: ;}}}
N_NOINLINE void X60Qini_0_onei0oniw(void){
  if (X60QiniGuard_0_onei0oniw){
    return;}
  X60QiniGuard_0_onei0oniw = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  nothing_0_onei0oniw = emptyCpuArray_0_cpuy20tdr1();}
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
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
static inline NB8 holdsFloat64_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_47){
  NB8 result_61;
  result_61 = ((*a_47).d_00.dt_0 == IL64(10));
  return result_61;}
static inline NB8 isOneNumber_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_48){
  NB8 result_62;
  NI64 X60Qx_741;
  {
    {
      X60Qx_741 = (*a_48).d_00.shape_0.len_0;
      returnLabelX60Qh_1211: ;}}
  result_62 = (X60Qx_741 == IL64(0));
  return result_62;}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
