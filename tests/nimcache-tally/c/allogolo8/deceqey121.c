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
#include <string.h>
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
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
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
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
typedef NU8 Backend_0_dis5o5k5u1;

#define bkCpu_0_dis5o5k5u1 ((NU8)IL64(0))
#define bkTape_0_dis5o5k5u1 ((NU8)IL64(1))
#define bkTally_0_dis5o5k5u1 ((NU8)IL64(2))
typedef struct Stack_0_deceqey121{
  Values_0_val65rcmq1 v_0;
  DType_0_dtyez3dct1 dtype_0;
  Backend_0_dis5o5k5u1 backend_0;
  seq_0_Iotb7mc_alg6wab0a lead_0;
  NI64 rows_0;
  NI64 cols_0;
  NI64 w_0;
  NI64 count_0;
  NB8 finite_0;}
Stack_0_deceqey121;
typedef struct Sides_0_deceqey121{
  Stack_0_deceqey121 s_0;
  Values_0_val65rcmq1 b_0;
  DType_0_dtyez3dct1 dtype_0;
  NI64 n_0;
  NI64 m_0;
  NI64 w_0;
  NI64 count_0;
  seq_0_Iotb7mc_alg6wab0a lead_0;
  seq_0_Iotb7mc_alg6wab0a tables_0;
  seq_0_Iotb7mc_alg6wab0a sides_0;
  seq_0_Iotb7mc_alg6wab0a last_0;}
Sides_0_deceqey121;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  Stack_0_deceqey121 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  Values_0_val65rcmq1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_2;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  Sides_0_deceqey121 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1{
  ErrorCode_0_sysvq0asl fld_0;
  DType_0_dtyez3dct1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct Grid_0_fac3w2uql{
  NI64 rows_0;
  NI64 cols_0;
  NI64 w_0;
  seq_0_Izimvvd1_ans73xenm at_0;}
Grid_0_fac3w2uql;
typedef struct Triangles_0_sys7isl8i1{
  Grid_0_fac3w2uql t_0;
  seq_0_Iotb7mc_alg6wab0a order_0;
  NB8 odd_0;
  NB8 broken_0;}
Triangles_0_sys7isl8i1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  Triangles_0_sys7isl8i1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121{
  ErrorCode_0_sysvq0asl fld_0;
  Grid_0_fac3w2uql fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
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
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_deceqey121(NI64 sizeX60Qb_4);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_deceqey121(seq_0_Iotb7mc_alg6wab0a* sX60Qb_29, NI64 iX60Qb_6);
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_deceqey121(NI64 sizeX60Qb_6);
seq_0_Iotb7mc_alg6wab0a getQ_17_Ikyizcz_deceqey121(seq_0_Iotb7mc_alg6wab0a s_41, HSlice_0_I6e0t4q1_ans73xenm x_36);
static inline NF64* rowOf_0_Iorj5i8_deceqey121(seq_0_Izimvvd1_ans73xenm s_43);
static inline NF64* getQ_11_In0lw1jX60Qbody_0_deceqey121(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_37, NI64 idxX60Qb_2);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_deceqey121(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_38, NI64 idxX60Qb_3);
void eQdestroyQ_SX53tackX2e0X2edeceqey121_0_deceqey121(Stack_0_deceqey121* dest_0);
void eQwasmovedQ_SX53tackX2e0X2edeceqey121_0_deceqey121(Stack_0_deceqey121* dest_0);
void eQdestroyQ_SX53idesX2e0X2edeceqey121_0_deceqey121(Sides_0_deceqey121* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121* dest_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_deceqey121(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121* dest_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_deceqey121(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121* dest_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern NB8 isRealFloat_0_dtyez3dct1(DType_0_dtyez3dct1 d_5);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16);
extern void eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0);
extern Grid_0_fac3w2uql newGrid_0_fac3w2uql(NI64 rows_0, NI64 cols_0, NI64 w_0);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
extern Values_0_val65rcmq1 emptyValues_0_val65rcmq1(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_1);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern NI64 size_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_0);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern void dealloc_1_sysvq0asl(void* p_28);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern void qrOf_0_fac3w2uql(Grid_0_fac3w2uql* a_8, NB8 complete_0, Grid_0_fac3w2uql* q_0, Grid_0_fac3w2uql* r_1);
static inline NI64 capInBytes_0_Ip5tpl61_ans73xenm(seq_0_Izimvvd1_ans73xenm s_54);
extern NB8 resize_0_I6dj6q7_con0ljxz8(seq_0_Izimvvd1_ans73xenm* dest_10, NI64 addedElements_10);
extern void eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql(Grid_0_fac3w2uql* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
extern DType_0_dtyez3dct1 realDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_7);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern ErrorCode_0_sysvq0asl eighOf_0_fac3w2uql(Grid_0_fac3w2uql* a_11, NB8 vectors_1, seq_0_Izimvvd1_ans73xenm* values_0, Grid_0_fac3w2uql* v_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern ErrorCode_0_sysvq0asl svdOf_0_fac3w2uql(Grid_0_fac3w2uql* a_14, NB8 vectors_4, NB8 full_1, seq_0_Izimvvd1_ans73xenm* values_2, Grid_0_fac3w2uql* u_0, Grid_0_fac3w2uql* vh_2);
extern ErrorCode_0_sysvq0asl eigOf_0_sch8azn6y(Grid_0_fac3w2uql* a_6, NB8 vectors_2, seq_0_Izimvvd1_ans73xenm* values_0, seq_0_Izimvvd1_ans73xenm* sizes_1, Grid_0_fac3w2uql* v_0);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190);
static inline HSlice_0_I6e0t4q1_ans73xenm __ltQ_1_I4td1a9_ans73xenm(NI64 a_15, NI64 b_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_1_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_1, DType_0_dtyez3dct1 dtype_9, Backend_0_dis5o5k5u1 backend_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_122, NI64 axis_16, NB8 keepdims_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_4_funtz6gny(NF64 x_52, DType_0_dtyez3dct1 dtype_3, Backend_0_dis5o5k5u1 backend_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm greater_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm countNonzero_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_146, NI64 axis_30, NB8 keepdims_37);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_24, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_24);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm divide_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zerosLike_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_71);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm conj_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_35);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixTranspose_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_93);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expandDims_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_96, NI64 axis_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matmul_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_33, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_33);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_dtyez3dct1(DType_0_dtyez3dct1 a_1, DType_0_dtyez3dct1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 broadcastShapes_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a a_1, seq_0_Iotb7mc_alg6wab0a b_1);
extern seq_0_Iotb7mc_alg6wab0a rowStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_0);
extern seq_0_Iotb7mc_alg6wab0a broadcastStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_2, seq_0_Iotb7mc_alg6wab0a strides_1, seq_0_Iotb7mc_alg6wab0a to_0, NB8* ok_1);
static inline NI64 nimCheckDiv(NI64 d_0);
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121 triangles_0_sys7isl8i1(Grid_0_fac3w2uql* a_2);
extern void eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1(Triangles_0_sys7isl8i1* dest_0);
extern void eQwasmovedQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1(Triangles_0_sys7isl8i1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 solved_0_sys7isl8i1(Triangles_0_sys7isl8i1* f_0, Grid_0_fac3w2uql* b_5);
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern Grid_0_fac3w2uql turnedOver_0_fac3w2uql(Grid_0_fac3w2uql* a_1, NB8 conjugate_0);
extern ErrorCode_0_sysvq0asl substituted_0_sys7isl8i1(Grid_0_fac3w2uql* t_0, Grid_0_fac3w2uql* b_4, NB8 lower_0, NB8 ones_3);
extern Grid_0_fac3w2uql onesDown_0_fac3w2uql(NI64 rows_1, NI64 cols_1, NI64 w_1);
extern void determinant_0_sys7isl8i1(Triangles_0_sys7isl8i1* f_1, NF64* re_1, NF64* im_1, NI64* power_0);
static inline NI64 memSizeInBytes_0_I9xmoo4_ans73xenm(NI64 size_14);
extern NF64 ln_1_exphgqim9(NF64 x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 halved_0_sys7isl8i1(Grid_0_fac3w2uql* a_4);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern LongString_0_sysvq0asl const strlit_0_I1217903439175288556_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I15481615969907068260_ans73xenm;
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I4107033707788600586_deceqey121 = {
  .fullLen_0 = IL64(53), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " wants a table, or a stack of tables: this array has "}
;
LongString_0_sysvq0asl const strlit_0_I5468451564900448350_deceqey121 = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " wants a square table: this one has "}
;
LongString_0_sysvq0asl const strlit_0_I3059724457175966613_deceqey121 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " rows and "}
;
LongString_0_sysvq0asl const strlit_0_I12970691669974877882_deceqey121 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " columns"}
;
LongString_0_sysvq0asl const strlit_0_I3536148806336427586_deceqey121 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "complete"}
;
LongString_0_sysvq0asl const strlit_0_I1231123846667625584_deceqey121 = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "qr: mode is \"reduced\" or \"complete\", not \""}
;
LongString_0_sysvq0asl const strlit_0_I7770985242945516496_deceqey121 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "eigvalsh"}
;
LongString_0_sysvq0asl const strlit_0_I17848942481783326966_deceqey121 = {
  .fullLen_0 = IL64(38), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the table holds a NaN or an infinity"}
;
LongString_0_sysvq0asl const strlit_0_I5066020555306124029_deceqey121 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " (table "}
;
LongString_0_sysvq0asl const strlit_0_I17734109627500050848_deceqey121 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " of the stack)"}
;
LongString_0_sysvq0asl const strlit_0_I5194529192712430237_deceqey121 = {
  .fullLen_0 = IL64(26), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the table has no inverse"}
;
LongString_0_sysvq0asl const strlit_0_I10065361926209076775_deceqey121 = {
  .fullLen_0 = IL64(90), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": one of its rows is a sum of multiples of the others, so a system has no answer or many. "}
;
LongString_0_sysvq0asl const strlit_0_I5774725567074006007_deceqey121 = {
  .fullLen_0 = IL64(44), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "`pinv` gives the nearest thing to an inverse"}
;
LongString_0_sysvq0asl const strlit_0_I18090069779173487649_deceqey121 = {
  .fullLen_0 = IL64(66), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the right side is one number: it takes a row of them, or a table"}
;
LongString_0_sysvq0asl const strlit_0_I7949951973270866874_deceqey121 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the table has "}
;
LongString_0_sysvq0asl const strlit_0_I10911526413203070267_deceqey121 = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " rows and the right side "}
;
LongString_0_sysvq0asl const strlit_0_I2157689231841245807_deceqey121 = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": each equation wants one"}
;
LongString_0_sysvq0asl const strlit_0_I1465942317459477841_deceqey121 = {
  .fullLen_0 = IL64(33), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": there is a zero on the diagonal"}
;
LongString_0_sysvq0asl const strlit_0_I4467285568667858550_deceqey121 = {
  .fullLen_0 = IL64(37), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", so the system has no answer or many"}
;
LongString_0_sysvq0asl const strlit_0_I4010599240445665267_deceqey121 = {
  .fullLen_0 = IL64(26), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "solveTriangular: trans is "}
;
LongString_0_sysvq0asl const strlit_0_I16366299263442974790_deceqey121 = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", and must be 0, 1 or 2"}
;
LongString_0_sysvq0asl const strlit_0_I13632313499907294373_deceqey121 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "solveTriangular"}
;
LongString_0_sysvq0asl const strlit_0_I14870224253068993086_deceqey121 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choSolve"}
;
LongString_0_sysvq0asl const strlit_0_I7174888996564582005_deceqey121 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "cholesky"}
;
LongString_0_sysvq0asl const strlit_0_I10672613939922940638_deceqey121 = {
  .fullLen_0 = IL64(35), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "cholesky: the table is not positive"}
;
LongString_0_sysvq0asl const strlit_0_I15387255294570872455_deceqey121 = {
  .fullLen_0 = IL64(43), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": it has an eigenvalue that is zero or less"}
;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 stackOf_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, string_0_sysvq0asl name_0, NB8 square_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 result_0;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&result_0));
  result_0.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a s_4 = shape_0_bachjlq201(x_0);
  NI64 X60Qx_0 = len_3_I12oavy1_alg6wab0a(s_4);
  if  (X60Qx_0 < IL64(2)) {
    {
      NI64 X60Qx_1 = len_3_I12oavy1_alg6wab0a(s_4);
      string_0_sysvq0asl X60Qdc_1 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_1);
      NI64 X60Qx_2 = len_4_sysvq0asl(name_0);
      NI64 X60Qx_3 = len_4_sysvq0asl(X60Qdc_1);
      string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_2 + X60Qx_3)) + IL64(58))));
      add_2_sysvq0asl((&X60Qdc_2), name_0);
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 2338340648965841150ull, .more_0 = (&strlit_0_I4107033707788600586_deceqey121)}
      );
      add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 126879648522245ull, .more_0 = NIM_NIL}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
      if  (X60QcanRaise_0) {
        result_0.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
        exc_0_sysvq0asl = X60QexitExc_0;
        return result_0;}
      ;
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}}
  ;
  DType_0_dtyez3dct1 kept_0 = dtype_0_bachjlq201(x_0);
  DType_0_dtyez3dct1 X60Qx_4;
  {
    NB8 X60Qx_8 = isRealFloat_0_dtyez3dct1(kept_0);
    if  (X60Qx_8) {
      {
        goto X60QL_7;}}
    ;
    {
      NB8 X60Qx_9 = isComplex_0_dtyez3dct1(kept_0);
      if  ((!X60Qx_9)) {
        {
          goto X60QL_6;}}
      ;}
    X60QL_7: ;
    X60Qx_4 = kept_0;}
  goto X60QL_5;
  X60QL_6: ;
  {
    Backend_0_dis5o5k5u1 X60Qx_10 = backend_1_bachjlq201(x_0);
    DType_0_dtyez3dct1 X60Qx_11 = fitted_0_defnmf4di(IL64(10), X60Qx_10);
    X60Qx_4 = X60Qx_11;}
  X60QL_5: ;
  DType_0_dtyez3dct1 working_0 = X60Qx_4;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_12 = astype_0_bachjlq201(x_0, working_0, NIM_FALSE);
  if  (X60Qx_12.fld_0) {
    result_0.fld_0 = X60Qx_12.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_12);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_13 = values_1_bachjlq201(X60Qx_12.fld_1);
  if  (X60Qx_13.fld_0) {
    result_0.fld_0 = X60Qx_13.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_deceqey121((&X60Qx_13));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_12);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_0;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_14 = backend_1_bachjlq201(x_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_15 = newSeqUninit_0_I7whkjh1X60Qbody_0_deceqey121(IL64(0));
  NI64 X60Qx_16 = len_3_I12oavy1_alg6wab0a(s_4);
  NI64* X60Qx_17 = getQ_8_Ii9b88kX60Qbody_0_deceqey121((&s_4), ((NI64)(X60Qx_16 - IL64(2))));
  NI64 X60Qx_18 = len_3_I12oavy1_alg6wab0a(s_4);
  NI64* X60Qx_19 = getQ_8_Ii9b88kX60Qbody_0_deceqey121((&s_4), ((NI64)(X60Qx_18 - IL64(1))));
  NI64 X60Qx_20;
  NB8 X60Qx_21 = isComplex_0_dtyez3dct1(working_0);
  if  (X60Qx_21) {
    {
      X60Qx_20 = IL64(2);}}
  else {
    {
      X60Qx_20 = IL64(1);}}
  ;
  Stack_0_deceqey121* X60Qlhs_0 = (&result_0.fld_1);
  Values_0_val65rcmq1 X60Qtmp_1 = X60Qx_13.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_13.fld_1));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_2 = X60Qx_15;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_15));
  eQdestroyQ_SX53tackX2e0X2edeceqey121_0_deceqey121((&(*X60Qlhs_0)));
  (*X60Qlhs_0) = (Stack_0_deceqey121){
    .v_0 = X60Qtmp_1, .dtype_0 = working_0, .backend_0 = X60Qx_14, .lead_0 = X60Qtmp_2, .rows_0 = (*X60Qx_17), .cols_0 = (*X60Qx_19), .w_0 = X60Qx_20, .count_0 = IL64(1), .finite_0 = NIM_TRUE}
  ;
  if  ((!square_0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  (result_0.fld_1.rows_0 == result_0.fld_1.cols_0) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qdc_3 = dollarQ_6_Iubkifn_braz3ue8c(result_0.fld_1.rows_0);
    string_0_sysvq0asl X60Qdc_4 = dollarQ_6_Iubkifn_braz3ue8c(result_0.fld_1.cols_0);
    NI64 X60Qx_22 = len_4_sysvq0asl(name_0);
    NI64 X60Qx_23 = len_4_sysvq0asl(X60Qdc_3);
    NI64 X60Qx_24 = len_4_sysvq0asl(X60Qdc_4);
    string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_22 + X60Qx_23)) + X60Qx_24)) + IL64(54))));
    add_2_sysvq0asl((&X60Qdc_5), name_0);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 2338340648965841150ull, .more_0 = (&strlit_0_I5468451564900448350_deceqey121)}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_3);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 6998720777741803774ull, .more_0 = (&strlit_0_I3059724457175966613_deceqey121)}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 7957145225219219710ull, .more_0 = (&strlit_0_I12970691669974877882_deceqey121)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_5);
    if  (X60QcanRaise_1) {
      result_0.fld_0 = X60QcanRaise_1;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_5);
      nimStrDestroy(X60Qdc_4);
      nimStrDestroy(X60Qdc_3);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_deceqey121((&X60Qx_13));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_12);
      eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
      exc_0_sysvq0asl = X60QexitExc_3;
      return result_0;}
    ;
    nimStrDestroy(X60Qdc_5);
    nimStrDestroy(X60Qdc_4);
    nimStrDestroy(X60Qdc_3);}
  XC2QXB4Qce_2: ;
  NI64 k_4 = IL64(0);
  NI64 X60Qx_25 = len_3_I12oavy1_alg6wab0a(s_4);
  if  (k_4 < ((NI64)(X60Qx_25 - IL64(2)))) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_26 = getQ_8_Ii9b88kX60Qbody_0_deceqey121((&s_4), k_4);
        add_0_I8fahwb_ask5c81m5((&result_0.fld_1.lead_0), (*X60Qx_26));
        NI64* X60Qx_27 = getQ_8_Ii9b88kX60Qbody_0_deceqey121((&s_4), k_4);
        result_0.fld_1.count_0 = ((NI64)(result_0.fld_1.count_0 * (*X60Qx_27)));
        k_4 = ((NI64)(k_4 + IL64(1)));}
      X60Qx_25 = len_3_I12oavy1_alg6wab0a(s_4);
      if (!(k_4 < ((NI64)(X60Qx_25 - IL64(2))))) break;}}
  ;
  XC2QXB4Qlx_4: ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_28 = toOpenArray_1_I4quhor1_ask8eew22((&result_0.fld_1.v_0.f_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ikw51oq1_ask5c81m5(X60Qx_28);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_2 = getQ_11_In0lw1jX60Qbody_0_deceqey121(X60Qx_28, X60Qii_0);
          {
            if  ((!(((NF64)((*X60Qii_2) - (*X60Qii_2))) == 0.0))) {
              {
                result_0.fld_1.finite_0 = NIM_FALSE;}}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ikw51oq1_ask5c81m5(X60Qx_28);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_6: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_deceqey121((&X60Qx_13));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_12);
  eQdestroy_1_Iez2nr5_alg6wab0a(s_4);
  exc_0_sysvq0asl = X60QexitExc_4;
  return result_0;}
Grid_0_fac3w2uql tableAt_0_deceqey121(Stack_0_deceqey121* s_0, NI64 k_0, NF64* by_0){
  Grid_0_fac3w2uql result_3;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_3));
  result_3 = newGrid_0_fac3w2uql((*s_0).rows_0, (*s_0).cols_0, (*s_0).w_0);
  NI64 n_0 = ((NI64)(((NI64)((*s_0).rows_0 * (*s_0).cols_0)) * (*s_0).w_0));
  NF64 top_0 = 0.0;
  NI64 j_0 = IL64(0);
  if  (j_0 < n_0) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_29 = getQ_8_Icpmxdm_ans73xenm((&(*s_0).v_0.f_0), ((NI64)(((NI64)(k_0 * n_0)) + j_0)));
        NF64 x_25 = (*X60Qx_29);
        putQ_8_I2kr6wk1_con0ljxz8((&result_3.at_0), j_0, x_25);
        if  (top_0 < x_25) {
          {
            top_0 = x_25;}}
        ;
        if  (top_0 < ((NF64)- x_25)) {
          {
            top_0 = ((NF64)- x_25);}}
        ;
        j_0 = ((NI64)(j_0 + IL64(1)));}
      if (!(j_0 < n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  (*by_0) = 1.0;
  if  ((!(0.0 < top_0))) {
    goto XC2QXB4Qce_4;}
  ;
  XC2QXB4Qcz_5: ;
  if  ((!(*s_0).finite_0)) {
    goto XC2QXB4Qce_4;}
  ;
  XC2QXB4Qct_3: ;
  {
    if  (2.0 <= top_0) {
      while  (NIM_TRUE) {
        {
          top_0 = ((NF64)(top_0 * 0.5));
          (*by_0) = ((NF64)((*by_0) * 2.0));}
        if (!(2.0 <= top_0)) break;}}
    ;
    XC2QXB4Qlx_6: ;
    if  (top_0 < 1.0) {
      while  (NIM_TRUE) {
        {
          top_0 = ((NF64)(top_0 * 2.0));
          (*by_0) = ((NF64)((*by_0) * 0.5));}
        if (!(top_0 < 1.0)) break;}}
    ;
    XC2QXB4Qlx_8: ;
    j_0 = IL64(0);
    if  (j_0 < n_0) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qx_30 = getQ_8_Icpmxdm_ans73xenm((&result_3.at_0), j_0);
          putQ_8_I2kr6wk1_con0ljxz8((&result_3.at_0), j_0, ((NF64)((*X60Qx_30) / (*by_0))));
          j_0 = ((NI64)(j_0 + IL64(1)));}
        if (!(j_0 < n_0)) break;}}
    ;
    XC2QXB4Qlx_10: ;}
  XC2QXB4Qce_4: ;
  return result_3;}
Grid_0_fac3w2uql widened_0_deceqey121(Grid_0_fac3w2uql* a_0){
  Grid_0_fac3w2uql result_4;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_4));
  result_4 = newGrid_0_fac3w2uql((*a_0).rows_0, (*a_0).cols_0, IL64(2));
  NI64 k_5 = IL64(0);
  NI64 X60Qx_31;
  {
    {
      X60Qx_31 = (*a_0).at_0.len_0;
      returnLabelX60Qh_3: ;}}
  if  (k_5 < X60Qx_31) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_32;
        {
          {
            X60Qx_32 = (&(*(&(*a_0).at_0)).data_0[k_5]);
            returnLabelX60Qh_7: ;}}
        {
          seq_0_Izimvvd1_ans73xenm* sX60Qh_8 = (&result_4.at_0);
          NI64 iX60Qh_9 = ((NI64)(IL64(2) * k_5));
          NF64 elemX60Qh_10 = (*X60Qx_32);
          {
            if  ((!(iX60Qh_9 < (*sX60Qh_8).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= iX60Qh_9))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*sX60Qh_8).data_0[iX60Qh_9] = elemX60Qh_10;
                returnLabelX60Qh_15: ;}}
            returnLabelX60Qh_11: ;}}
        k_5 = ((NI64)(k_5 + IL64(1)));}
      {
        {
          X60Qx_31 = (*a_0).at_0.len_0;
          returnLabelX60Qh_18: ;}}
      if (!(k_5 < X60Qx_31)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_4;}
Values_0_val65rcmq1 part_0_deceqey121(Stack_0_deceqey121* s_1, DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a last_0){
  Values_0_val65rcmq1 result_6;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&result_6));
  seq_0_Iotb7mc_alg6wab0a shape_0 = eQdup_1_Is27omc_alg6wab0a((*s_1).lead_0);
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_33 = toOpenArray_1_I0f1kd4_ans73xenm((&last_0));
  {
    NI64 X60Qii_4 = IL64(0);
    NI64 X60Qii_5 = len_6_I1j98r6_ans73xenm(X60Qx_33);
    if  (X60Qii_4 < X60Qii_5) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_6 = getQ_11_I07krrj1X60Qbody_0_deceqey121(X60Qx_33, X60Qii_4);
          {
            add_0_I8fahwb_ask5c81m5((&shape_0), (*X60Qii_6));}
          X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
        X60Qii_5 = len_6_I1j98r6_ans73xenm(X60Qx_33);
        if (!(X60Qii_4 < X60Qii_5)) break;}}
    ;
    X60Qii_7: ;}
  XC2QXB4Qlx_1: ;
  result_6 = emptyValues_0_val65rcmq1(dtype_0, shape_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(shape_0);
  return result_6;}
void put_0_deceqey121(Values_0_val65rcmq1* v_0, Grid_0_fac3w2uql* g_0, NF64 by_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_34;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_19 = (&(*g_0).at_0);
    {
      NF64* X60QxX60Qh_21;
      {
        {
          X60QxX60Qh_21 = (*sX60Qh_19).data_0;
          returnLabelX60Qh_25: ;}}
      X60Qx_34 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = X60QxX60Qh_21, .len_0 = (*sX60Qh_19).len_0}
      ;
      returnLabelX60Qh_22: ;}}
  {
    NI64 X60Qii_8 = IL64(0);
    NI64 X60Qii_9;
    {
      {
        X60Qii_9 = X60Qx_34.len_0;
        returnLabelX60Qh_28: ;}}
    if  (X60Qii_8 < X60Qii_9) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_10;
          {
            {
              X60Qii_10 = (&X60Qx_34.a_0[X60Qii_8]);
              returnLabelX60Qh_32: ;}}
          {
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_33 = (&(*v_0).f_0);
              NF64 elemX60Qh_34 = ((NF64)((*X60Qii_10) * by_1));
              {
                NB8 fencedX60Qh_35;
                {
                  {
                    fencedX60Qh_35 = NIM_FALSE;
                    returnLabelX60Qh_44: ;}}
                NI64 LX60Qh_36 = (*sX60Qh_33).len_0;
                {
                  NI64 X60QxX60Qh_37;
                  {
                    seq_0_Izimvvd1_ans73xenm sX60Qh_45 = (*sX60Qh_33);
                    {
                      if  ((!(sX60Qh_45.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_48 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_45.data_0)));
                          X60QxX60Qh_37 = X60QxX60Qh_48;}}
                      else {
                        {
                          X60QxX60Qh_37 = IL64(0);}}
                      ;
                      returnLabelX60Qh_49: ;}}
                  if  ((!(X60QxX60Qh_37 < ((NI64)(((NI64)(LX60Qh_36 * sizeof(NF64))) + sizeof(NF64)))))) {
                    goto X60QLX60Qh_39;}
                  ;
                  {
                    NB8 X60QxX60Qh_38;
                    {
                      {
                        NI64 X60QxX60Qh_53;
                        {
                          seq_0_Izimvvd1_ans73xenm sX60Qh_60 = (*sX60Qh_33);
                          {
                            if  ((!(sX60Qh_60.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_63 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_60.data_0)));
                                X60QxX60Qh_53 = X60QxX60Qh_63;}}
                            else {
                              {
                                X60QxX60Qh_53 = IL64(0);}}
                            ;
                            returnLabelX60Qh_64: ;}}
                        NI64 oldCapX60Qh_54 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_53, sizeof(NF64)));
                        NI64 newCapX60Qh_55 = recalcCap_0_sysvq0asl(oldCapX60Qh_54, IL64(1));
                        NI64 memSizeX60Qh_56;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_67;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_55, sizeof(NF64), &X60QconstRefTempX60Qh_67);
                            memSizeX60Qh_56 = X60QconstRefTempX60Qh_67;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_69;}
                            ;
                            XC2QXB4QczX60Qh_68: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_55))) {
                              goto XC2QXB4QceX60Qh_70;}
                            ;
                            XC2QXB4QctX60Qh_69: ;
                            {
                              memSizeX60Qh_56 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_70: ;
                            returnLabelX60Qh_71: ;}}
                        void* X60QxX60Qh_57 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_33).data_0)), memSizeX60Qh_56);
                        NF64* pX60Qh_58 = ((NF64*)X60QxX60Qh_57);
                        if  (pX60Qh_58 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_56);
                          X60QxX60Qh_38 = NIM_FALSE;}
                        else {
                          (*sX60Qh_33).data_0 = pX60Qh_58;
                          X60QxX60Qh_38 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_59: ;}}
                    if  (X60QxX60Qh_38) {
                      goto X60QLX60Qh_39;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_35);}
                goto X60QLX60Qh_41;
                X60QLX60Qh_39: ;
                {
                  (*sX60Qh_33).data_0[LX60Qh_36] = elemX60Qh_34;
                  NI64* X60QdesugarX60Qh_40 = (&(*sX60Qh_33).len_0);
                  (*X60QdesugarX60Qh_40) = ((NI64)((*X60QdesugarX60Qh_40) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_35);}
                X60QLX60Qh_41: ;
                returnLabelX60Qh_42: ;}}}
          X60Qii_8 = ((NI64)(X60Qii_8 + IL64(1)));}
        {
          {
            X60Qii_9 = X60Qx_34.len_0;
            returnLabelX60Qh_74: ;}}
        if (!(X60Qii_8 < X60Qii_9)) break;}}
    ;
    X60Qii_11: ;}
  XC2QXB4Qlx_1: ;}
void put_1_deceqey121(Values_0_val65rcmq1* v_1, seq_0_Izimvvd1_ans73xenm numbers_0, NF64 by_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_35;
  {
    {
      NF64* X60QxX60Qh_77;
      {
        {
          X60QxX60Qh_77 = (*(&numbers_0)).data_0;
          returnLabelX60Qh_81: ;}}
      X60Qx_35 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = X60QxX60Qh_77, .len_0 = (*(&numbers_0)).len_0}
      ;
      returnLabelX60Qh_78: ;}}
  {
    NI64 X60Qii_12 = IL64(0);
    NI64 X60Qii_13;
    {
      {
        X60Qii_13 = X60Qx_35.len_0;
        returnLabelX60Qh_84: ;}}
    if  (X60Qii_12 < X60Qii_13) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_14;
          {
            {
              X60Qii_14 = (&X60Qx_35.a_0[X60Qii_12]);
              returnLabelX60Qh_88: ;}}
          {
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_89 = (&(*v_1).f_0);
              NF64 elemX60Qh_90 = ((NF64)((*X60Qii_14) * by_2));
              {
                NB8 fencedX60Qh_91;
                {
                  {
                    fencedX60Qh_91 = NIM_FALSE;
                    returnLabelX60Qh_100: ;}}
                NI64 LX60Qh_92 = (*sX60Qh_89).len_0;
                {
                  NI64 X60QxX60Qh_93;
                  {
                    seq_0_Izimvvd1_ans73xenm sX60Qh_101 = (*sX60Qh_89);
                    {
                      if  ((!(sX60Qh_101.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_104 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_101.data_0)));
                          X60QxX60Qh_93 = X60QxX60Qh_104;}}
                      else {
                        {
                          X60QxX60Qh_93 = IL64(0);}}
                      ;
                      returnLabelX60Qh_105: ;}}
                  if  ((!(X60QxX60Qh_93 < ((NI64)(((NI64)(LX60Qh_92 * sizeof(NF64))) + sizeof(NF64)))))) {
                    goto X60QLX60Qh_95;}
                  ;
                  {
                    NB8 X60QxX60Qh_94;
                    {
                      {
                        NI64 X60QxX60Qh_109;
                        {
                          seq_0_Izimvvd1_ans73xenm sX60Qh_116 = (*sX60Qh_89);
                          {
                            if  ((!(sX60Qh_116.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_119 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_116.data_0)));
                                X60QxX60Qh_109 = X60QxX60Qh_119;}}
                            else {
                              {
                                X60QxX60Qh_109 = IL64(0);}}
                            ;
                            returnLabelX60Qh_120: ;}}
                        NI64 oldCapX60Qh_110 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_109, sizeof(NF64)));
                        NI64 newCapX60Qh_111 = recalcCap_0_sysvq0asl(oldCapX60Qh_110, IL64(1));
                        NI64 memSizeX60Qh_112;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_123;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_111, sizeof(NF64), &X60QconstRefTempX60Qh_123);
                            memSizeX60Qh_112 = X60QconstRefTempX60Qh_123;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_125;}
                            ;
                            XC2QXB4QczX60Qh_124: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_111))) {
                              goto XC2QXB4QceX60Qh_126;}
                            ;
                            XC2QXB4QctX60Qh_125: ;
                            {
                              memSizeX60Qh_112 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_126: ;
                            returnLabelX60Qh_127: ;}}
                        void* X60QxX60Qh_113 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_89).data_0)), memSizeX60Qh_112);
                        NF64* pX60Qh_114 = ((NF64*)X60QxX60Qh_113);
                        if  (pX60Qh_114 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_112);
                          X60QxX60Qh_94 = NIM_FALSE;}
                        else {
                          (*sX60Qh_89).data_0 = pX60Qh_114;
                          X60QxX60Qh_94 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_115: ;}}
                    if  (X60QxX60Qh_94) {
                      goto X60QLX60Qh_95;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_91);}
                goto X60QLX60Qh_97;
                X60QLX60Qh_95: ;
                {
                  (*sX60Qh_89).data_0[LX60Qh_92] = elemX60Qh_90;
                  NI64* X60QdesugarX60Qh_96 = (&(*sX60Qh_89).len_0);
                  (*X60QdesugarX60Qh_96) = ((NI64)((*X60QdesugarX60Qh_96) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_91);}
                X60QLX60Qh_97: ;
                returnLabelX60Qh_98: ;}}}
          X60Qii_12 = ((NI64)(X60Qii_12 + IL64(1)));}
        {
          {
            X60Qii_13 = X60Qx_35.len_0;
            returnLabelX60Qh_130: ;}}
        if (!(X60Qii_12 < X60Qii_13)) break;}}
    ;
    X60Qii_15: ;}
  XC2QXB4Qlx_1: ;}
void notNumbers_0_deceqey121(Values_0_val65rcmq1* v_2){
  NI64 X60Qx_36 = size_0_val65rcmq1((*v_2).shape_0);
  NI64 X60Qx_37;
  NB8 X60Qx_38 = isComplex_0_dtyez3dct1((*v_2).dtype_0);
  if  (X60Qx_38) {
    {
      X60Qx_37 = IL64(2);}}
  else {
    {
      X60Qx_37 = IL64(1);}}
  ;
  NI64 n_2 = ((NI64)(X60Qx_36 * X60Qx_37));
  seq_0_Izimvvd1_ans73xenm X60Qx_39 = newSeqUninit_0_I02czk9X60Qbody_0_deceqey121(IL64(0));
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_3 = (&(*v_2).f_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_3));
  (*X60Qlhs_3) = X60Qx_39;
  NI64 k_6 = IL64(0);
  if  (k_6 < n_2) {
    while  (NIM_TRUE) {
      {
        add_0_Irfqsxp_con0ljxz8((&(*v_2).f_0), NAN);
        k_6 = ((NI64)(k_6 + IL64(1)));}
      if (!(k_6 < n_2)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm qr_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, string_0_sysvq0asl mode_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm result_8;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_133 = (&(*(&result_8)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_135 = (&(*destX60Qh_133).fld_0);
            {
              (*destX60Qh_135) = NIM_NIL;
              returnLabelX60Qh_136: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_137 = (&(*destX60Qh_133).fld_1);
            {
              (*destX60Qh_137) = NIM_NIL;
              returnLabelX60Qh_138: ;}}
          returnLabelX60Qh_134: ;}}
      returnLabelX60Qh_132: ;}}
  result_8.fld_0 = IL64(0);
  {
    NB8 X60Qx_41 = eqQ_21_sysvq0asl(mode_0, (string_0_sysvq0asl){
      .bytes_0 = 7234297732287263239ull, .more_0 = NIM_NIL}
    );
    if  (X60Qx_41) {
      {
        goto X60QL_40;}}
    ;
    {
      NB8 X60Qx_42 = eqQ_21_sysvq0asl(mode_0, (string_0_sysvq0asl){
        .bytes_0 = 8387229111175570430ull, .more_0 = (&strlit_0_I3536148806336427586_deceqey121)}
      );
      if  (X60Qx_42) {
        {
          goto X60QL_40;}}
      ;}
    NI64 X60Qx_43 = len_4_sysvq0asl(mode_0);
    string_0_sysvq0asl X60Qdc_6 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_43 + IL64(43))));
    add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
      .bytes_0 = 7237123111394636286ull, .more_0 = (&strlit_0_I1231123846667625584_deceqey121)}
    );
    add_2_sysvq0asl((&X60Qdc_6), mode_0);
    add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
      .bytes_0 = 8705ull, .more_0 = NIM_NIL}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_6);
    if  (X60QcanRaise_0) {
      result_8.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_6);
      exc_0_sysvq0asl = X60QexitExc_5;
      return result_8;}
    ;
    nimStrDestroy(X60Qdc_6);}
  X60QL_40: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 s_14 = stackOf_0_deceqey121(x_1, (string_0_sysvq0asl){
    .bytes_0 = 7500034ull, .more_0 = NIM_NIL}
  , NIM_FALSE);
  if  (s_14.fld_0) {
    result_8.fld_0 = s_14.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Stack_0_deceqey121* destX60Qh_141 = (&(*(&s_14)).fld_1);
          {
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_143 = (*destX60Qh_141).lead_0;
              {
                if  ((!(sX60Qh_143.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_144 = IL64(0);
                    XC2QXB4QlxX60Qh_145: ;
                    NB8 fencedX60Qh_146;
                    {
                      {
                        fencedX60Qh_146 = NIM_FALSE;
                        returnLabelX60Qh_149: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_143.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_146);}}
                ;
                returnLabelX60Qh_147: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_141).v_0));
            returnLabelX60Qh_142: ;}}
        returnLabelX60Qh_140: ;}}
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_8;}
  ;
  NI64 X60Qx_44;
  NB8 X60Qx_45 = eqQ_21_sysvq0asl(mode_0, (string_0_sysvq0asl){
    .bytes_0 = 8387229111175570430ull, .more_0 = (&strlit_0_I3536148806336427586_deceqey121)}
  );
  if  (X60Qx_45) {
    {
      X60Qx_44 = s_14.fld_1.rows_0;}}
  else {
    {
      NI64 X60Qx_46 = min_3_sysvq0asl(s_14.fld_1.rows_0, s_14.fld_1.cols_0);
      X60Qx_44 = X60Qx_46;}}
  ;
  NI64 inner_0 = X60Qx_44;
  seq_0_Iotb7mc_alg6wab0a X60Qx_47 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      s_14.fld_1.rows_0, inner_0}}
  );
  Values_0_val65rcmq1 qs_0 = part_0_deceqey121((&s_14.fld_1), s_14.fld_1.dtype_0, X60Qx_47);
  seq_0_Iotb7mc_alg6wab0a X60Qx_48 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      inner_0, s_14.fld_1.cols_0}}
  );
  Values_0_val65rcmq1 rs_0 = part_0_deceqey121((&s_14.fld_1), s_14.fld_1.dtype_0, X60Qx_48);
  if  ((!s_14.fld_1.finite_0)) {
    {
      notNumbers_0_deceqey121((&qs_0));
      notNumbers_0_deceqey121((&rs_0));}}
  else {
    {
      NI64 k_7 = IL64(0);
      if  (k_7 < s_14.fld_1.count_0) {
        while  (NIM_TRUE) {
          {
            NF64 by_3 = 1.0;
            Grid_0_fac3w2uql a_5 = tableAt_0_deceqey121((&s_14.fld_1), k_7, (&by_3));
            Grid_0_fac3w2uql q_3 = newGrid_0_fac3w2uql(IL64(0), IL64(0), s_14.fld_1.w_0);
            Grid_0_fac3w2uql r_0 = newGrid_0_fac3w2uql(IL64(0), IL64(0), s_14.fld_1.w_0);
            NB8 X60Qx_49 = eqQ_21_sysvq0asl(mode_0, (string_0_sysvq0asl){
              .bytes_0 = 8387229111175570430ull, .more_0 = (&strlit_0_I3536148806336427586_deceqey121)}
            );
            qrOf_0_fac3w2uql((&a_5), X60Qx_49, (&q_3), (&r_0));
            {
              {
                openArray_0_I8jqt5c1_ask5c81m5 X60QxX60Qh_153;
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_160 = (&(*(&q_3)).at_0);
                  {
                    NF64* X60QxX60Qh_162;
                    {
                      {
                        X60QxX60Qh_162 = (*sX60Qh_160).data_0;
                        returnLabelX60Qh_166: ;}}
                    X60QxX60Qh_153 = (openArray_0_I8jqt5c1_ask5c81m5){
                      .a_0 = X60QxX60Qh_162, .len_0 = (*sX60Qh_160).len_0}
                    ;
                    returnLabelX60Qh_163: ;}}
                {
                  NI64 X60QiiX60Qh_154 = IL64(0);
                  NI64 X60QiiX60Qh_155;
                  {
                    {
                      X60QiiX60Qh_155 = X60QxX60Qh_153.len_0;
                      returnLabelX60Qh_169: ;}}
                  if  (X60QiiX60Qh_154 < X60QiiX60Qh_155) {
                    while  (NIM_TRUE) {
                      {
                        NF64* X60QiiX60Qh_156;
                        {
                          {
                            X60QiiX60Qh_156 = (&X60QxX60Qh_153.a_0[X60QiiX60Qh_154]);
                            returnLabelX60Qh_173: ;}}
                        {
                          {
                            seq_0_Izimvvd1_ans73xenm* sX60Qh_174 = (&(*(&qs_0)).f_0);
                            NF64 elemX60Qh_175 = ((NF64)((*X60QiiX60Qh_156) * 1.0));
                            {
                              NB8 fencedX60Qh_176;
                              {
                                {
                                  fencedX60Qh_176 = NIM_FALSE;
                                  returnLabelX60Qh_185: ;}}
                              NI64 LX60Qh_177 = (*sX60Qh_174).len_0;
                              {
                                NI64 X60QxX60Qh_178;
                                {
                                  seq_0_Izimvvd1_ans73xenm sX60Qh_186 = (*sX60Qh_174);
                                  {
                                    if  ((!(sX60Qh_186.data_0 == NIM_NIL))) {
                                      {
                                        NI64 X60QxX60Qh_189 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_186.data_0)));
                                        X60QxX60Qh_178 = X60QxX60Qh_189;}}
                                    else {
                                      {
                                        X60QxX60Qh_178 = IL64(0);}}
                                    ;
                                    returnLabelX60Qh_190: ;}}
                                if  ((!(X60QxX60Qh_178 < ((NI64)(((NI64)(LX60Qh_177 * sizeof(NF64))) + sizeof(NF64)))))) {
                                  goto X60QLX60Qh_180;}
                                ;
                                {
                                  NB8 X60QxX60Qh_179;
                                  {
                                    {
                                      NI64 X60QxX60Qh_194;
                                      {
                                        seq_0_Izimvvd1_ans73xenm sX60Qh_201 = (*sX60Qh_174);
                                        {
                                          if  ((!(sX60Qh_201.data_0 == NIM_NIL))) {
                                            {
                                              NI64 X60QxX60Qh_204 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_201.data_0)));
                                              X60QxX60Qh_194 = X60QxX60Qh_204;}}
                                          else {
                                            {
                                              X60QxX60Qh_194 = IL64(0);}}
                                          ;
                                          returnLabelX60Qh_205: ;}}
                                      NI64 oldCapX60Qh_195 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_194, sizeof(NF64)));
                                      NI64 newCapX60Qh_196 = recalcCap_0_sysvq0asl(oldCapX60Qh_195, IL64(1));
                                      NI64 memSizeX60Qh_197;
                                      {
                                        {
                                          NI64 X60QconstRefTempX60Qh_208;
                                          LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_196, sizeof(NF64), &X60QconstRefTempX60Qh_208);
                                          memSizeX60Qh_197 = X60QconstRefTempX60Qh_208;
                                          if  (LENGC_OVF_) {
                                            goto XC2QXB4QctX60Qh_210;}
                                          ;
                                          XC2QXB4QczX60Qh_209: ;
                                          if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_196))) {
                                            goto XC2QXB4QceX60Qh_211;}
                                          ;
                                          XC2QXB4QctX60Qh_210: ;
                                          {
                                            memSizeX60Qh_197 = ((NI64)IL64(9223372036854775807));}
                                          XC2QXB4QceX60Qh_211: ;
                                          returnLabelX60Qh_212: ;}}
                                      void* X60QxX60Qh_198 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_174).data_0)), memSizeX60Qh_197);
                                      NF64* pX60Qh_199 = ((NF64*)X60QxX60Qh_198);
                                      if  (pX60Qh_199 == NIM_NIL) {
                                        oomHandler_0_sysvq0asl(memSizeX60Qh_197);
                                        X60QxX60Qh_179 = NIM_FALSE;}
                                      else {
                                        (*sX60Qh_174).data_0 = pX60Qh_199;
                                        X60QxX60Qh_179 = NIM_TRUE;}
                                      ;
                                      returnLabelX60Qh_200: ;}}
                                  if  (X60QxX60Qh_179) {
                                    goto X60QLX60Qh_180;}
                                  ;}
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_176);}
                              goto X60QLX60Qh_182;
                              X60QLX60Qh_180: ;
                              {
                                (*sX60Qh_174).data_0[LX60Qh_177] = elemX60Qh_175;
                                NI64* X60QdesugarX60Qh_181 = (&(*sX60Qh_174).len_0);
                                (*X60QdesugarX60Qh_181) = ((NI64)((*X60QdesugarX60Qh_181) + IL64(1)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_176);}
                              X60QLX60Qh_182: ;
                              returnLabelX60Qh_183: ;}}}
                        X60QiiX60Qh_154 = ((NI64)(X60QiiX60Qh_154 + IL64(1)));}
                      {
                        {
                          X60QiiX60Qh_155 = X60QxX60Qh_153.len_0;
                          returnLabelX60Qh_215: ;}}
                      if (!(X60QiiX60Qh_154 < X60QiiX60Qh_155)) break;}}
                  ;
                  X60QiiX60Qh_157: ;}
                XC2QXB4QlxX60Qh_158: ;
                returnLabelX60Qh_159: ;}}
            {
              {
                openArray_0_I8jqt5c1_ask5c81m5 X60QxX60Qh_219;
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_226 = (&(*(&r_0)).at_0);
                  {
                    NF64* X60QxX60Qh_228;
                    {
                      {
                        X60QxX60Qh_228 = (*sX60Qh_226).data_0;
                        returnLabelX60Qh_232: ;}}
                    X60QxX60Qh_219 = (openArray_0_I8jqt5c1_ask5c81m5){
                      .a_0 = X60QxX60Qh_228, .len_0 = (*sX60Qh_226).len_0}
                    ;
                    returnLabelX60Qh_229: ;}}
                {
                  NI64 X60QiiX60Qh_220 = IL64(0);
                  NI64 X60QiiX60Qh_221;
                  {
                    {
                      X60QiiX60Qh_221 = X60QxX60Qh_219.len_0;
                      returnLabelX60Qh_235: ;}}
                  if  (X60QiiX60Qh_220 < X60QiiX60Qh_221) {
                    while  (NIM_TRUE) {
                      {
                        NF64* X60QiiX60Qh_222;
                        {
                          {
                            X60QiiX60Qh_222 = (&X60QxX60Qh_219.a_0[X60QiiX60Qh_220]);
                            returnLabelX60Qh_239: ;}}
                        {
                          {
                            seq_0_Izimvvd1_ans73xenm* sX60Qh_240 = (&(*(&rs_0)).f_0);
                            NF64 elemX60Qh_241 = ((NF64)((*X60QiiX60Qh_222) * by_3));
                            {
                              NB8 fencedX60Qh_242;
                              {
                                {
                                  fencedX60Qh_242 = NIM_FALSE;
                                  returnLabelX60Qh_251: ;}}
                              NI64 LX60Qh_243 = (*sX60Qh_240).len_0;
                              {
                                NI64 X60QxX60Qh_244 = capInBytes_0_Ip5tpl61_ans73xenm((*sX60Qh_240));
                                if  ((!(X60QxX60Qh_244 < ((NI64)(((NI64)(LX60Qh_243 * sizeof(NF64))) + sizeof(NF64)))))) {
                                  goto X60QLX60Qh_246;}
                                ;
                                {
                                  NB8 X60QxX60Qh_245 = resize_0_I6dj6q7_con0ljxz8(sX60Qh_240, IL64(1));
                                  if  (X60QxX60Qh_245) {
                                    goto X60QLX60Qh_246;}
                                  ;}
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_242);}
                              goto X60QLX60Qh_248;
                              X60QLX60Qh_246: ;
                              {
                                (*sX60Qh_240).data_0[LX60Qh_243] = elemX60Qh_241;
                                NI64* X60QdesugarX60Qh_247 = (&(*sX60Qh_240).len_0);
                                (*X60QdesugarX60Qh_247) = ((NI64)((*X60QdesugarX60Qh_247) + IL64(1)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_242);}
                              X60QLX60Qh_248: ;
                              returnLabelX60Qh_249: ;}}}
                        X60QiiX60Qh_220 = ((NI64)(X60QiiX60Qh_220 + IL64(1)));}
                      X60QiiX60Qh_221 = len_6_Ikw51oq1_ask5c81m5(X60QxX60Qh_219);
                      if (!(X60QiiX60Qh_220 < X60QiiX60Qh_221)) break;}}
                  ;
                  X60QiiX60Qh_223: ;}
                XC2QXB4QlxX60Qh_224: ;
                returnLabelX60Qh_225: ;}}
            k_7 = ((NI64)(k_7 + IL64(1)));
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&r_0));
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&q_3));
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_5));}
          if (!(k_7 < s_14.fld_1.count_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_50 = asarray_0_bachjlq201((&qs_0), s_14.fld_1.backend_0);
  if  (X60Qx_50.fld_0) {
    result_8.fld_0 = X60Qx_50.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_50);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&rs_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_48);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&qs_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_14));
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_51 = asarray_0_bachjlq201((&rs_0), s_14.fld_1.backend_0);
  if  (X60Qx_51.fld_0) {
    result_8.fld_0 = X60Qx_51.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_51);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_50);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&rs_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_48);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&qs_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_14));
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_8;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* X60Qlhs_4 = (&result_8.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qx_50.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_252 = (&X60Qx_50.fld_1);
    {
      (*destX60Qh_252) = NIM_NIL;
      returnLabelX60Qh_253: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qx_51.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_51.fld_1));
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_deceqey121((*X60Qlhs_4));
  (*X60Qlhs_4) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
    .fld_0 = X60Qtmp_5, .fld_1 = X60Qtmp_6}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_51);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_50);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&rs_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_48);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&qs_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_47);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_14));
  exc_0_sysvq0asl = X60QexitExc_9;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm symmetric_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, string_0_sysvq0asl name_1, NB8 vectors_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm result_9;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_deceqey121((&result_9));
  result_9.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 s_15 = stackOf_0_deceqey121(x_2, name_1, NIM_TRUE);
  if  (s_15.fld_0) {
    result_9.fld_0 = s_15.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_15));
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_9;}
  ;
  DType_0_dtyez3dct1 X60Qx_52 = realDType_0_dtyez3dct1(s_15.fld_1.dtype_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_53 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      s_15.fld_1.rows_0}}
  );
  Values_0_val65rcmq1 ws_0 = part_0_deceqey121((&s_15.fld_1), X60Qx_52, X60Qx_53);
  seq_0_Iotb7mc_alg6wab0a X60Qx_54 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      s_15.fld_1.rows_0, s_15.fld_1.rows_0}}
  );
  Values_0_val65rcmq1 vs_0 = part_0_deceqey121((&s_15.fld_1), s_15.fld_1.dtype_0, X60Qx_54);
  if  ((!s_15.fld_1.finite_0)) {
    {
      notNumbers_0_deceqey121((&ws_0));
      notNumbers_0_deceqey121((&vs_0));}}
  else {
    {
      NI64 k_8 = IL64(0);
      if  (k_8 < s_15.fld_1.count_0) {
        while  (NIM_TRUE) {
          {
            NF64 by_4 = 1.0;
            Grid_0_fac3w2uql a_7 = tableAt_0_deceqey121((&s_15.fld_1), k_8, (&by_4));
            seq_0_Izimvvd1_ans73xenm w_0 = newSeqUninit_0_I02czk9X60Qbody_0_deceqey121(IL64(0));
            Grid_0_fac3w2uql v_3 = newGrid_0_fac3w2uql(IL64(0), IL64(0), s_15.fld_1.w_0);
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = eighOf_0_fac3w2uql((&a_7), vectors_0, (&w_0), (&v_3));
            if  (X60QcanRaise_0) {
              result_9.fld_0 = X60QcanRaise_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&v_3));
              eQdestroy_1_Ittbaxj1_ans73xenm(w_0);
              eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_7));
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_0));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_54);
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ws_0));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_15));
              exc_0_sysvq0asl = X60QexitExc_11;
              return result_9;}
            ;
            put_1_deceqey121((&ws_0), w_0, by_4);
            if  (vectors_0) {
              {
                put_0_deceqey121((&vs_0), (&v_3), 1.0);}}
            ;
            k_8 = ((NI64)(k_8 + IL64(1)));
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&v_3));
            eQdestroy_1_Ittbaxj1_ans73xenm(w_0);
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_7));}
          if (!(k_8 < s_15.fld_1.count_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm values_0 = asarray_0_bachjlq201((&ws_0), s_15.fld_1.backend_0);
  if  (values_0.fld_0) {
    result_9.fld_0 = values_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(values_0);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_54);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ws_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_15));
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_55;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_55));
  if  (vectors_0) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_56 = asarray_0_bachjlq201((&vs_0), s_15.fld_1.backend_0);
      if  (X60Qx_56.fld_0) {
        result_9.fld_0 = X60Qx_56.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_56);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_55);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(values_0);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_0));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_54);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ws_0));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_15));
        exc_0_sysvq0asl = X60QexitExc_13;
        return result_9;}
      ;
      X60Qx_55 = X60Qx_56.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_56.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_56);}}
  else {
    {
      X60Qx_55 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(values_0.fld_1);}}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* X60Qlhs_7 = (&result_9.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = values_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&values_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_55;
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_deceqey121((*X60Qlhs_7));
  (*X60Qlhs_7) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
    .fld_0 = X60Qtmp_8, .fld_1 = X60Qtmp_9}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(values_0);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_54);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ws_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_53);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_15));
  exc_0_sysvq0asl = X60QexitExc_14;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm eigh_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm result_10;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_256 = (&(*(&result_10)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_258 = (&(*destX60Qh_256).fld_0);
            {
              (*destX60Qh_258) = NIM_NIL;
              returnLabelX60Qh_259: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_260 = (&(*destX60Qh_256).fld_1);
            {
              (*destX60Qh_260) = NIM_NIL;
              returnLabelX60Qh_261: ;}}
          returnLabelX60Qh_257: ;}}
      returnLabelX60Qh_255: ;}}
  result_10.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60QcanRaise_0 = symmetric_0_deceqey121(x_3, (string_0_sysvq0asl){
    .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_10.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_264 = X60QcanRaise_0.fld_1;
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_266 = destX60Qh_264.fld_0;
              {
                if  (destX60Qh_266) {
                  NB8 X60QxX60Qh_267 = arcDec_0_sysvq0asl((&(*destX60Qh_266).r_00));
                  if  (X60QxX60Qh_267) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_266).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_266);}
                  ;}
                ;
                returnLabelX60Qh_268: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_269 = destX60Qh_264.fld_1;
              {
                if  (destX60Qh_269) {
                  NB8 X60QxX60Qh_270 = arcDec_0_sysvq0asl((&(*destX60Qh_269).r_00));
                  if  (X60QxX60Qh_270) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_269).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_269);}
                  ;}
                ;
                returnLabelX60Qh_271: ;}}
            returnLabelX60Qh_265: ;}}
        returnLabelX60Qh_263: ;}}
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_10;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* X60Qlhs_10 = (&result_10.fld_1);
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_272 = (*X60Qlhs_10);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_274 = destX60Qh_272.fld_0;
        {
          if  (destX60Qh_274) {
            NB8 X60QxX60Qh_275 = arcDec_0_sysvq0asl((&(*destX60Qh_274).r_00));
            if  (X60QxX60Qh_275) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_274).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_274);}
            ;}
          ;
          returnLabelX60Qh_276: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_277 = destX60Qh_272.fld_1;
        {
          if  (destX60Qh_277) {
            NB8 X60QxX60Qh_278 = arcDec_0_sysvq0asl((&(*destX60Qh_277).r_00));
            if  (X60QxX60Qh_278) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_277).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_277);}
            ;}
          ;
          returnLabelX60Qh_279: ;}}
      returnLabelX60Qh_273: ;}}
  (*X60Qlhs_10) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_280 = (&X60QcanRaise_0.fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_282 = (&(*destX60Qh_280).fld_0);
        {
          (*destX60Qh_282) = NIM_NIL;
          returnLabelX60Qh_283: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_284 = (&(*destX60Qh_280).fld_1);
        {
          (*destX60Qh_284) = NIM_NIL;
          returnLabelX60Qh_285: ;}}
      returnLabelX60Qh_281: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_288 = X60QcanRaise_0.fld_1;
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_290 = destX60Qh_288.fld_0;
            {
              if  (destX60Qh_290) {
                NB8 X60QxX60Qh_291 = arcDec_0_sysvq0asl((&(*destX60Qh_290).r_00));
                if  (X60QxX60Qh_291) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_290).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_290);}
                ;}
              ;
              returnLabelX60Qh_292: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_293 = destX60Qh_288.fld_1;
            {
              if  (destX60Qh_293) {
                NB8 X60QxX60Qh_294 = arcDec_0_sysvq0asl((&(*destX60Qh_293).r_00));
                if  (X60QxX60Qh_294) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_293).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_293);}
                ;}
              ;
              returnLabelX60Qh_295: ;}}
          returnLabelX60Qh_289: ;}}
      returnLabelX60Qh_287: ;}}
  exc_0_sysvq0asl = X60QexitExc_16;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eigvalsh_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_11;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_298 = (&(*(&result_11)).fld_1);
        {
          (*destX60Qh_298) = NIM_NIL;
          returnLabelX60Qh_299: ;}}
      returnLabelX60Qh_297: ;}}
  result_11.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_57 = symmetric_0_deceqey121(x_4, (string_0_sysvq0asl){
    .bytes_0 = 8317129773015459326ull, .more_0 = (&strlit_0_I7770985242945516496_deceqey121)}
  , NIM_FALSE);
  if  (X60Qx_57.fld_0) {
    result_11.fld_0 = X60Qx_57.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_302 = X60Qx_57.fld_1;
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_304 = destX60Qh_302.fld_0;
              {
                if  (destX60Qh_304) {
                  NB8 X60QxX60Qh_305 = arcDec_0_sysvq0asl((&(*destX60Qh_304).r_00));
                  if  (X60QxX60Qh_305) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_304).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_304);}
                  ;}
                ;
                returnLabelX60Qh_306: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_307 = destX60Qh_302.fld_1;
              {
                if  (destX60Qh_307) {
                  NB8 X60QxX60Qh_308 = arcDec_0_sysvq0asl((&(*destX60Qh_307).r_00));
                  if  (X60QxX60Qh_308) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_307).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_307);}
                  ;}
                ;
                returnLabelX60Qh_309: ;}}
            returnLabelX60Qh_303: ;}}
        returnLabelX60Qh_301: ;}}
    exc_0_sysvq0asl = X60QexitExc_17;
    return result_11;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_11.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_310 = (*X60Qlhs_11);
    {
      if  (destX60Qh_310) {
        NB8 X60QxX60Qh_311 = arcDec_0_sysvq0asl((&(*destX60Qh_310).r_00));
        if  (X60QxX60Qh_311) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_310).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_310);}
        ;}
      ;
      returnLabelX60Qh_312: ;}}
  (*X60Qlhs_11) = X60Qx_57.fld_1.fld_0;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_313 = (&X60Qx_57.fld_1.fld_0);
    {
      (*destX60Qh_313) = NIM_NIL;
      returnLabelX60Qh_314: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_317 = X60Qx_57.fld_1;
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_319 = destX60Qh_317.fld_0;
            {
              if  (destX60Qh_319) {
                NB8 X60QxX60Qh_320 = arcDec_0_sysvq0asl((&(*destX60Qh_319).r_00));
                if  (X60QxX60Qh_320) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_319).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_319);}
                ;}
              ;
              returnLabelX60Qh_321: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_322 = destX60Qh_317.fld_1;
            {
              if  (destX60Qh_322) {
                NB8 X60QxX60Qh_323 = arcDec_0_sysvq0asl((&(*destX60Qh_322).r_00));
                if  (X60QxX60Qh_323) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_322).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_322);}
                ;}
              ;
              returnLabelX60Qh_324: ;}}
          returnLabelX60Qh_318: ;}}
      returnLabelX60Qh_316: ;}}
  exc_0_sysvq0asl = X60QexitExc_18;
  return result_11;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 singular_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, string_0_sysvq0asl name_2, NB8 vectors_1, NB8 full_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 result_12;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&result_12));
  result_12.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 s_16 = stackOf_0_deceqey121(x_5, name_2, NIM_FALSE);
  if  (s_16.fld_0) {
    result_12.fld_0 = s_16.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_16));
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_12;}
  ;
  if  ((!s_16.fld_1.finite_0)) {
    {
      string_0_sysvq0asl X60Qx_58 = ampQ_3_sysvq0asl(name_2, (string_0_sysvq0asl){
        .bytes_0 = 8367799606953655038ull, .more_0 = (&strlit_0_I17848942481783326966_deceqey121)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_58);
      if  (X60QcanRaise_0) {
        result_12.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_58);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_16));
        exc_0_sysvq0asl = X60QexitExc_20;
        return result_12;}
      ;
      nimStrDestroy(X60Qx_58);}}
  ;
  NI64 small_0 = min_3_sysvq0asl(s_16.fld_1.rows_0, s_16.fld_1.cols_0);
  NI64 X60Qx_59;
  if  (full_0) {
    {
      X60Qx_59 = s_16.fld_1.rows_0;}}
  else {
    {
      X60Qx_59 = small_0;}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_60 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      s_16.fld_1.rows_0, X60Qx_59}}
  );
  Values_0_val65rcmq1 us_0 = part_0_deceqey121((&s_16.fld_1), s_16.fld_1.dtype_0, X60Qx_60);
  DType_0_dtyez3dct1 X60Qx_61 = realDType_0_dtyez3dct1(s_16.fld_1.dtype_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_62 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      small_0}}
  );
  Values_0_val65rcmq1 ss_0 = part_0_deceqey121((&s_16.fld_1), X60Qx_61, X60Qx_62);
  NI64 X60Qx_63;
  if  (full_0) {
    {
      X60Qx_63 = s_16.fld_1.cols_0;}}
  else {
    {
      X60Qx_63 = small_0;}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_64 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      X60Qx_63, s_16.fld_1.cols_0}}
  );
  Values_0_val65rcmq1 vs_1 = part_0_deceqey121((&s_16.fld_1), s_16.fld_1.dtype_0, X60Qx_64);
  NI64 k_9 = IL64(0);
  if  (k_9 < s_16.fld_1.count_0) {
    while  (NIM_TRUE) {
      {
        NF64 by_5 = 1.0;
        Grid_0_fac3w2uql a_8 = tableAt_0_deceqey121((&s_16.fld_1), k_9, (&by_5));
        seq_0_Izimvvd1_ans73xenm values_1 = newSeqUninit_0_I02czk9X60Qbody_0_deceqey121(IL64(0));
        Grid_0_fac3w2uql u_0 = newGrid_0_fac3w2uql(IL64(0), IL64(0), s_16.fld_1.w_0);
        Grid_0_fac3w2uql vh_0 = newGrid_0_fac3w2uql(IL64(0), IL64(0), s_16.fld_1.w_0);
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = svdOf_0_fac3w2uql((&a_8), vectors_1, full_0, (&values_1), (&u_0), (&vh_0));
        if  (X60QcanRaise_1) {
          result_12.fld_0 = X60QcanRaise_1;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&vh_0));
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&u_0));
          eQdestroy_1_Ittbaxj1_ans73xenm(values_1);
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_8));
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_1));
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_64);
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ss_0));
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_62);
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&us_0));
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_60);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_16));
          exc_0_sysvq0asl = X60QexitExc_21;
          return result_12;}
        ;
        put_1_deceqey121((&ss_0), values_1, by_5);
        if  (vectors_1) {
          {
            put_0_deceqey121((&us_0), (&u_0), 1.0);
            put_0_deceqey121((&vs_1), (&vh_0), 1.0);}}
        ;
        k_9 = ((NI64)(k_9 + IL64(1)));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&vh_0));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&u_0));
        eQdestroy_1_Ittbaxj1_ans73xenm(values_1);
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_8));}
      if (!(k_9 < s_16.fld_1.count_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm stretch_0 = asarray_0_bachjlq201((&ss_0), s_16.fld_1.backend_0);
  if  (stretch_0.fld_0) {
    result_12.fld_0 = stretch_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(stretch_0);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_1));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_64);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ss_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_62);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&us_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_16));
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_12;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_65;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_65));
  if  (vectors_1) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_66 = asarray_0_bachjlq201((&us_0), s_16.fld_1.backend_0);
      if  (X60Qx_66.fld_0) {
        result_12.fld_0 = X60Qx_66.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_66);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_65);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(stretch_0);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_1));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_64);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ss_0));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_62);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&us_0));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_60);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_16));
        exc_0_sysvq0asl = X60QexitExc_23;
        return result_12;}
      ;
      X60Qx_65 = X60Qx_66.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_66.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_66);}}
  else {
    {
      X60Qx_65 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(stretch_0.fld_1);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_67;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_67));
  if  (vectors_1) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_68 = asarray_0_bachjlq201((&vs_1), s_16.fld_1.backend_0);
      if  (X60Qx_68.fld_0) {
        result_12.fld_0 = X60Qx_68.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_68);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_67);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_65);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(stretch_0);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_1));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_64);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ss_0));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_62);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&us_0));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_60);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_16));
        exc_0_sysvq0asl = X60QexitExc_24;
        return result_12;}
      ;
      X60Qx_67 = X60Qx_68.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_68.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_68);}}
  else {
    {
      X60Qx_67 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(stretch_0.fld_1);}}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121* X60Qlhs_12 = (&result_12.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = X60Qx_65;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_14 = stretch_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&stretch_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_15 = X60Qx_67;
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_deceqey121((*X60Qlhs_12));
  (*X60Qlhs_12) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121){
    .fld_0 = X60Qtmp_13, .fld_1 = X60Qtmp_14, .fld_2 = X60Qtmp_15}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(stretch_0);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_1));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_64);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ss_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_62);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&us_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_60);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_16));
  exc_0_sysvq0asl = X60QexitExc_25;
  return result_12;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 svd_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, NB8 fullMatrices_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 result_13;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121* destX60Qh_327 = (&(*(&result_13)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_329 = (&(*destX60Qh_327).fld_0);
            {
              (*destX60Qh_329) = NIM_NIL;
              returnLabelX60Qh_330: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_331 = (&(*destX60Qh_327).fld_1);
            {
              (*destX60Qh_331) = NIM_NIL;
              returnLabelX60Qh_332: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_333 = (&(*destX60Qh_327).fld_2);
            {
              (*destX60Qh_333) = NIM_NIL;
              returnLabelX60Qh_334: ;}}
          returnLabelX60Qh_328: ;}}
      returnLabelX60Qh_326: ;}}
  result_13.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 X60QcanRaise_0 = singular_0_deceqey121(x_6, (string_0_sysvq0asl){
    .bytes_0 = 1685484291ull, .more_0 = NIM_NIL}
  , NIM_TRUE, fullMatrices_0);
  if  (X60QcanRaise_0.fld_0) {
    result_13.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_337 = (*(&X60QcanRaise_0)).fld_1;
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_339 = destX60Qh_337.fld_0;
              {
                if  (destX60Qh_339) {
                  NB8 X60QxX60Qh_340 = arcDec_0_sysvq0asl((&(*destX60Qh_339).r_00));
                  if  (X60QxX60Qh_340) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_339).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_339);}
                  ;}
                ;
                returnLabelX60Qh_341: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_342 = destX60Qh_337.fld_1;
              {
                if  (destX60Qh_342) {
                  NB8 X60QxX60Qh_343 = arcDec_0_sysvq0asl((&(*destX60Qh_342).r_00));
                  if  (X60QxX60Qh_343) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_342).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_342);}
                  ;}
                ;
                returnLabelX60Qh_344: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_345 = destX60Qh_337.fld_2;
              {
                if  (destX60Qh_345) {
                  NB8 X60QxX60Qh_346 = arcDec_0_sysvq0asl((&(*destX60Qh_345).r_00));
                  if  (X60QxX60Qh_346) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_345).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_345);}
                  ;}
                ;
                returnLabelX60Qh_347: ;}}
            returnLabelX60Qh_338: ;}}
        returnLabelX60Qh_336: ;}}
    exc_0_sysvq0asl = X60QexitExc_26;
    return result_13;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121* X60Qlhs_16 = (&result_13.fld_1);
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_348 = (*X60Qlhs_16);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_350 = destX60Qh_348.fld_0;
        {
          if  (destX60Qh_350) {
            NB8 X60QxX60Qh_351 = arcDec_0_sysvq0asl((&(*destX60Qh_350).r_00));
            if  (X60QxX60Qh_351) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_350).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_350);}
            ;}
          ;
          returnLabelX60Qh_352: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_353 = destX60Qh_348.fld_1;
        {
          if  (destX60Qh_353) {
            NB8 X60QxX60Qh_354 = arcDec_0_sysvq0asl((&(*destX60Qh_353).r_00));
            if  (X60QxX60Qh_354) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_353).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_353);}
            ;}
          ;
          returnLabelX60Qh_355: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_356 = destX60Qh_348.fld_2;
        {
          if  (destX60Qh_356) {
            NB8 X60QxX60Qh_357 = arcDec_0_sysvq0asl((&(*destX60Qh_356).r_00));
            if  (X60QxX60Qh_357) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_356).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_356);}
            ;}
          ;
          returnLabelX60Qh_358: ;}}
      returnLabelX60Qh_349: ;}}
  (*X60Qlhs_16) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121* destX60Qh_359 = (&X60QcanRaise_0.fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_361 = (&(*destX60Qh_359).fld_0);
        {
          (*destX60Qh_361) = NIM_NIL;
          returnLabelX60Qh_362: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_363 = (&(*destX60Qh_359).fld_1);
        {
          (*destX60Qh_363) = NIM_NIL;
          returnLabelX60Qh_364: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_365 = (&(*destX60Qh_359).fld_2);
        {
          (*destX60Qh_365) = NIM_NIL;
          returnLabelX60Qh_366: ;}}
      returnLabelX60Qh_360: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_369 = (*(&X60QcanRaise_0)).fld_1;
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_371 = destX60Qh_369.fld_0;
            {
              if  (destX60Qh_371) {
                NB8 X60QxX60Qh_372 = arcDec_0_sysvq0asl((&(*destX60Qh_371).r_00));
                if  (X60QxX60Qh_372) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_371).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_371);}
                ;}
              ;
              returnLabelX60Qh_373: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_374 = destX60Qh_369.fld_1;
            {
              if  (destX60Qh_374) {
                NB8 X60QxX60Qh_375 = arcDec_0_sysvq0asl((&(*destX60Qh_374).r_00));
                if  (X60QxX60Qh_375) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_374).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_374);}
                ;}
              ;
              returnLabelX60Qh_376: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_377 = destX60Qh_369.fld_2;
            {
              if  (destX60Qh_377) {
                NB8 X60QxX60Qh_378 = arcDec_0_sysvq0asl((&(*destX60Qh_377).r_00));
                if  (X60QxX60Qh_378) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_377).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_377);}
                ;}
              ;
              returnLabelX60Qh_379: ;}}
          returnLabelX60Qh_370: ;}}
      returnLabelX60Qh_368: ;}}
  exc_0_sysvq0asl = X60QexitExc_27;
  return result_13;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm svdvals_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_14;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_382 = (&(*(&result_14)).fld_1);
        {
          (*destX60Qh_382) = NIM_NIL;
          returnLabelX60Qh_383: ;}}
      returnLabelX60Qh_381: ;}}
  result_14.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 X60Qx_69 = singular_0_deceqey121(x_7, (string_0_sysvq0asl){
    .bytes_0 = 8317129772965982983ull, .more_0 = NIM_NIL}
  , NIM_FALSE, NIM_FALSE);
  if  (X60Qx_69.fld_0) {
    result_14.fld_0 = X60Qx_69.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_386 = (*(&X60Qx_69)).fld_1;
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_388 = destX60Qh_386.fld_0;
              {
                if  (destX60Qh_388) {
                  NB8 X60QxX60Qh_389 = arcDec_0_sysvq0asl((&(*destX60Qh_388).r_00));
                  if  (X60QxX60Qh_389) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_388).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_388);}
                  ;}
                ;
                returnLabelX60Qh_390: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_391 = destX60Qh_386.fld_1;
              {
                if  (destX60Qh_391) {
                  NB8 X60QxX60Qh_392 = arcDec_0_sysvq0asl((&(*destX60Qh_391).r_00));
                  if  (X60QxX60Qh_392) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_391).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_391);}
                  ;}
                ;
                returnLabelX60Qh_393: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_394 = destX60Qh_386.fld_2;
              {
                if  (destX60Qh_394) {
                  NB8 X60QxX60Qh_395 = arcDec_0_sysvq0asl((&(*destX60Qh_394).r_00));
                  if  (X60QxX60Qh_395) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_394).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_394);}
                  ;}
                ;
                returnLabelX60Qh_396: ;}}
            returnLabelX60Qh_387: ;}}
        returnLabelX60Qh_385: ;}}
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_14;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&result_14.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_397 = (*X60Qlhs_17);
    {
      if  (destX60Qh_397) {
        NB8 X60QxX60Qh_398 = arcDec_0_sysvq0asl((&(*destX60Qh_397).r_00));
        if  (X60QxX60Qh_398) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_397).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_397);}
        ;}
      ;
      returnLabelX60Qh_399: ;}}
  (*X60Qlhs_17) = X60Qx_69.fld_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_400 = (&X60Qx_69.fld_1.fld_1);
    {
      (*destX60Qh_400) = NIM_NIL;
      returnLabelX60Qh_401: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_404 = (*(&X60Qx_69)).fld_1;
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_406 = destX60Qh_404.fld_0;
            {
              if  (destX60Qh_406) {
                NB8 X60QxX60Qh_407 = arcDec_0_sysvq0asl((&(*destX60Qh_406).r_00));
                if  (X60QxX60Qh_407) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_406).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_406);}
                ;}
              ;
              returnLabelX60Qh_408: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_409 = destX60Qh_404.fld_1;
            {
              if  (destX60Qh_409) {
                NB8 X60QxX60Qh_410 = arcDec_0_sysvq0asl((&(*destX60Qh_409).r_00));
                if  (X60QxX60Qh_410) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_409).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_409);}
                ;}
              ;
              returnLabelX60Qh_411: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_412 = destX60Qh_404.fld_2;
            {
              if  (destX60Qh_412) {
                NB8 X60QxX60Qh_413 = arcDec_0_sysvq0asl((&(*destX60Qh_412).r_00));
                if  (X60QxX60Qh_413) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_412).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_412);}
                ;}
              ;
              returnLabelX60Qh_414: ;}}
          returnLabelX60Qh_405: ;}}
      returnLabelX60Qh_403: ;}}
  exc_0_sysvq0asl = X60QexitExc_29;
  return result_14;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm general_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_8, string_0_sysvq0asl name_3, NB8 vectors_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm result_15;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_deceqey121((&result_15));
  result_15.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 s_17 = stackOf_0_deceqey121(x_8, name_3, NIM_TRUE);
  if  (s_17.fld_0) {
    result_15.fld_0 = s_17.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_17));
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_15;}
  ;
  if  ((!s_17.fld_1.finite_0)) {
    {
      string_0_sysvq0asl X60Qx_70 = ampQ_3_sysvq0asl(name_3, (string_0_sysvq0asl){
        .bytes_0 = 8367799606953655038ull, .more_0 = (&strlit_0_I17848942481783326966_deceqey121)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_70);
      if  (X60QcanRaise_0) {
        result_15.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_70);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_17));
        exc_0_sysvq0asl = X60QexitExc_31;
        return result_15;}
      ;
      nimStrDestroy(X60Qx_70);}}
  ;
  NI64 n_3 = s_17.fld_1.rows_0;
  DType_0_dtyez3dct1 X60Qx_71;
  if  (s_17.fld_1.dtype_0 == IL64(9)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(s_17.fld_1.dtype_0 == IL64(11)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_71 = IL64(11);}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_71 = IL64(12);}
  XC2QXB4Qce_2: ;
  DType_0_dtyez3dct1 complexDType_0 = X60Qx_71;
  seq_0_Iotb7mc_alg6wab0a X60Qx_72 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      n_3}}
  );
  Values_0_val65rcmq1 ws_1 = part_0_deceqey121((&s_17.fld_1), complexDType_0, X60Qx_72);
  seq_0_Iotb7mc_alg6wab0a X60Qx_73 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      n_3, n_3}}
  );
  Values_0_val65rcmq1 vs_2 = part_0_deceqey121((&s_17.fld_1), complexDType_0, X60Qx_73);
  NI64 k_10 = IL64(0);
  if  (k_10 < s_17.fld_1.count_0) {
    while  (NIM_TRUE) {
      {
        NF64 by_6 = 1.0;
        Grid_0_fac3w2uql a_9 = tableAt_0_deceqey121((&s_17.fld_1), k_10, (&by_6));
        seq_0_Izimvvd1_ans73xenm w_1 = newSeqUninit_0_I02czk9X60Qbody_0_deceqey121(IL64(0));
        seq_0_Izimvvd1_ans73xenm sizes_0 = newSeqUninit_0_I02czk9X60Qbody_0_deceqey121(IL64(0));
        Grid_0_fac3w2uql v_4 = newGrid_0_fac3w2uql(IL64(0), IL64(0), IL64(2));
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = eigOf_0_sch8azn6y((&a_9), vectors_2, (&w_1), (&sizes_0), (&v_4));
        if  (X60QcanRaise_1) {
          result_15.fld_0 = X60QcanRaise_1;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&v_4));
          eQdestroy_1_Ittbaxj1_ans73xenm(sizes_0);
          eQdestroy_1_Ittbaxj1_ans73xenm(w_1);
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_9));
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_2));
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_73);
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ws_1));
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_72);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_17));
          exc_0_sysvq0asl = X60QexitExc_32;
          return result_15;}
        ;
        if  (s_17.fld_1.w_0 == IL64(1)) {
          {
            NI64 j_1 = IL64(0);
            if  (j_1 < n_3) {
              while  (NIM_TRUE) {
                {
                  NF64* X60Qx_74 = getQ_8_Icpmxdm_ans73xenm((&w_1), ((NI64)(((NI64)(IL64(2) * j_1)) + IL64(1))));
                  NF64 X60Qx_75 = abs_1_sysvq0asl((*X60Qx_74));
                  NF64* X60Qx_76 = getQ_8_Icpmxdm_ans73xenm((&sizes_0), j_1);
                  if  (X60Qx_75 <= ((NF64)(((NF64)(((NF64)8.881784197001252e-16) * ((NF64)n_3))) * (*X60Qx_76)))) {
                    {
                      putQ_8_I2kr6wk1_con0ljxz8((&w_1), ((NI64)(((NI64)(IL64(2) * j_1)) + IL64(1))), 0.0);
                      if  (vectors_2) {
                        {
                          NF64 length_0 = 0.0;
                          NI64 i_3 = IL64(0);
                          if  (i_3 < n_3) {
                            while  (NIM_TRUE) {
                              {
                                putQ_8_I2kr6wk1_con0ljxz8((&v_4.at_0), ((NI64)(((NI64)(IL64(2) * ((NI64)(((NI64)(i_3 * n_3)) + j_1)))) + IL64(1))), 0.0);
                                NF64* X60Qx_77 = getQ_8_Icpmxdm_ans73xenm((&v_4.at_0), ((NI64)(IL64(2) * ((NI64)(((NI64)(i_3 * n_3)) + j_1)))));
                                NF64* X60Qx_78 = getQ_8_Icpmxdm_ans73xenm((&v_4.at_0), ((NI64)(IL64(2) * ((NI64)(((NI64)(i_3 * n_3)) + j_1)))));
                                length_0 = ((NF64)(length_0 + ((NF64)((*X60Qx_77) * (*X60Qx_78)))));
                                i_3 = ((NI64)(i_3 + IL64(1)));}
                              if (!(i_3 < n_3)) break;}}
                          ;
                          XC2QXB4Qlx_9: ;
                          length_0 = __builtin_sqrt(length_0);
                          i_3 = IL64(0);
                          if  (i_3 < n_3) {
                            while  (NIM_TRUE) {
                              {
                                if  (0.0 < length_0) {
                                  {
                                    NF64* X60Qx_79 = getQ_8_Icpmxdm_ans73xenm((&v_4.at_0), ((NI64)(IL64(2) * ((NI64)(((NI64)(i_3 * n_3)) + j_1)))));
                                    putQ_8_I2kr6wk1_con0ljxz8((&v_4.at_0), ((NI64)(IL64(2) * ((NI64)(((NI64)(i_3 * n_3)) + j_1)))), ((NF64)((*X60Qx_79) / length_0)));}}
                                ;
                                i_3 = ((NI64)(i_3 + IL64(1)));}
                              if (!(i_3 < n_3)) break;}}
                          ;
                          XC2QXB4Qlx_11: ;}}
                      ;}}
                  ;
                  j_1 = ((NI64)(j_1 + IL64(1)));}
                if (!(j_1 < n_3)) break;}}
            ;
            XC2QXB4Qlx_7: ;}}
        ;
        put_1_deceqey121((&ws_1), w_1, by_6);
        if  (vectors_2) {
          {
            put_0_deceqey121((&vs_2), (&v_4), 1.0);}}
        ;
        k_10 = ((NI64)(k_10 + IL64(1)));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&v_4));
        eQdestroy_1_Ittbaxj1_ans73xenm(sizes_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(w_1);
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_9));}
      if (!(k_10 < s_17.fld_1.count_0)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm values_2 = asarray_0_bachjlq201((&ws_1), s_17.fld_1.backend_0);
  if  (values_2.fld_0) {
    result_15.fld_0 = values_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(values_2);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_2));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_73);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ws_1));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_72);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_17));
    exc_0_sysvq0asl = X60QexitExc_33;
    return result_15;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_80;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_80));
  if  (vectors_2) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_81 = asarray_0_bachjlq201((&vs_2), s_17.fld_1.backend_0);
      if  (X60Qx_81.fld_0) {
        result_15.fld_0 = X60Qx_81.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_81);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_80);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(values_2);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_2));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_73);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ws_1));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_72);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_17));
        exc_0_sysvq0asl = X60QexitExc_34;
        return result_15;}
      ;
      X60Qx_80 = X60Qx_81.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_81.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_81);}}
  else {
    {
      X60Qx_80 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(values_2.fld_1);}}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* X60Qlhs_18 = (&result_15.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_19 = values_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&values_2.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_20 = X60Qx_80;
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_deceqey121((*X60Qlhs_18));
  (*X60Qlhs_18) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
    .fld_0 = X60Qtmp_19, .fld_1 = X60Qtmp_20}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(values_2);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&vs_2));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_73);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ws_1));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_72);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_17));
  exc_0_sysvq0asl = X60QexitExc_35;
  return result_15;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm eig_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_9){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm result_16;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_417 = (&(*(&result_16)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_419 = (&(*destX60Qh_417).fld_0);
            {
              (*destX60Qh_419) = NIM_NIL;
              returnLabelX60Qh_420: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_421 = (&(*destX60Qh_417).fld_1);
            {
              (*destX60Qh_421) = NIM_NIL;
              returnLabelX60Qh_422: ;}}
          returnLabelX60Qh_418: ;}}
      returnLabelX60Qh_416: ;}}
  result_16.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60QcanRaise_0 = general_0_deceqey121(x_9, (string_0_sysvq0asl){
    .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_16.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_425 = X60QcanRaise_0.fld_1;
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_427 = destX60Qh_425.fld_0;
              {
                if  (destX60Qh_427) {
                  NB8 X60QxX60Qh_428 = arcDec_0_sysvq0asl((&(*destX60Qh_427).r_00));
                  if  (X60QxX60Qh_428) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_427).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_427);}
                  ;}
                ;
                returnLabelX60Qh_429: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_430 = destX60Qh_425.fld_1;
              {
                if  (destX60Qh_430) {
                  NB8 X60QxX60Qh_431 = arcDec_0_sysvq0asl((&(*destX60Qh_430).r_00));
                  if  (X60QxX60Qh_431) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_430).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_430);}
                  ;}
                ;
                returnLabelX60Qh_432: ;}}
            returnLabelX60Qh_426: ;}}
        returnLabelX60Qh_424: ;}}
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_16;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* X60Qlhs_21 = (&result_16.fld_1);
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_433 = (*X60Qlhs_21);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_435 = destX60Qh_433.fld_0;
        {
          if  (destX60Qh_435) {
            NB8 X60QxX60Qh_436 = arcDec_0_sysvq0asl((&(*destX60Qh_435).r_00));
            if  (X60QxX60Qh_436) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_435).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_435);}
            ;}
          ;
          returnLabelX60Qh_437: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_438 = destX60Qh_433.fld_1;
        {
          if  (destX60Qh_438) {
            NB8 X60QxX60Qh_439 = arcDec_0_sysvq0asl((&(*destX60Qh_438).r_00));
            if  (X60QxX60Qh_439) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_438).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_438);}
            ;}
          ;
          returnLabelX60Qh_440: ;}}
      returnLabelX60Qh_434: ;}}
  (*X60Qlhs_21) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_441 = (&X60QcanRaise_0.fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_443 = (&(*destX60Qh_441).fld_0);
        {
          (*destX60Qh_443) = NIM_NIL;
          returnLabelX60Qh_444: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_445 = (&(*destX60Qh_441).fld_1);
        {
          (*destX60Qh_445) = NIM_NIL;
          returnLabelX60Qh_446: ;}}
      returnLabelX60Qh_442: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_449 = X60QcanRaise_0.fld_1;
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_451 = destX60Qh_449.fld_0;
            {
              if  (destX60Qh_451) {
                NB8 X60QxX60Qh_452 = arcDec_0_sysvq0asl((&(*destX60Qh_451).r_00));
                if  (X60QxX60Qh_452) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_451).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_451);}
                ;}
              ;
              returnLabelX60Qh_453: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_454 = destX60Qh_449.fld_1;
            {
              if  (destX60Qh_454) {
                NB8 X60QxX60Qh_455 = arcDec_0_sysvq0asl((&(*destX60Qh_454).r_00));
                if  (X60QxX60Qh_455) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_454).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_454);}
                ;}
              ;
              returnLabelX60Qh_456: ;}}
          returnLabelX60Qh_450: ;}}
      returnLabelX60Qh_448: ;}}
  exc_0_sysvq0asl = X60QexitExc_37;
  return result_16;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eigvals_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_10){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_17;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_459 = (&(*(&result_17)).fld_1);
        {
          (*destX60Qh_459) = NIM_NIL;
          returnLabelX60Qh_460: ;}}
      returnLabelX60Qh_458: ;}}
  result_17.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_82 = general_0_deceqey121(x_10, (string_0_sysvq0asl){
    .bytes_0 = 8317129773015459079ull, .more_0 = NIM_NIL}
  , NIM_FALSE);
  if  (X60Qx_82.fld_0) {
    result_17.fld_0 = X60Qx_82.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_463 = X60Qx_82.fld_1;
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_465 = destX60Qh_463.fld_0;
              {
                if  (destX60Qh_465) {
                  NB8 X60QxX60Qh_466 = arcDec_0_sysvq0asl((&(*destX60Qh_465).r_00));
                  if  (X60QxX60Qh_466) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_465).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_465);}
                  ;}
                ;
                returnLabelX60Qh_467: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_468 = destX60Qh_463.fld_1;
              {
                if  (destX60Qh_468) {
                  NB8 X60QxX60Qh_469 = arcDec_0_sysvq0asl((&(*destX60Qh_468).r_00));
                  if  (X60QxX60Qh_469) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_468).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_468);}
                  ;}
                ;
                returnLabelX60Qh_470: ;}}
            returnLabelX60Qh_464: ;}}
        returnLabelX60Qh_462: ;}}
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_17;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&result_17.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_471 = (*X60Qlhs_22);
    {
      if  (destX60Qh_471) {
        NB8 X60QxX60Qh_472 = arcDec_0_sysvq0asl((&(*destX60Qh_471).r_00));
        if  (X60QxX60Qh_472) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_471).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_471);}
        ;}
      ;
      returnLabelX60Qh_473: ;}}
  (*X60Qlhs_22) = X60Qx_82.fld_1.fld_0;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_474 = (&X60Qx_82.fld_1.fld_0);
    {
      (*destX60Qh_474) = NIM_NIL;
      returnLabelX60Qh_475: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_478 = X60Qx_82.fld_1;
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_480 = destX60Qh_478.fld_0;
            {
              if  (destX60Qh_480) {
                NB8 X60QxX60Qh_481 = arcDec_0_sysvq0asl((&(*destX60Qh_480).r_00));
                if  (X60QxX60Qh_481) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_480).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_480);}
                ;}
              ;
              returnLabelX60Qh_482: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_483 = destX60Qh_478.fld_1;
            {
              if  (destX60Qh_483) {
                NB8 X60QxX60Qh_484 = arcDec_0_sysvq0asl((&(*destX60Qh_483).r_00));
                if  (X60QxX60Qh_484) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_483).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_483);}
                ;}
              ;
              returnLabelX60Qh_485: ;}}
          returnLabelX60Qh_479: ;}}
      returnLabelX60Qh_477: ;}}
  exc_0_sysvq0asl = X60QexitExc_39;
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm floor_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_11, NF64 rtol_0, NB8 given_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_18;
  result_18.fld_0 = IL64(0);
  if  (given_0) {
    {
      result_18 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = rtol_0}
      ;
      return result_18;}}
  ;
  seq_0_Iotb7mc_alg6wab0a s_18 = shape_0_bachjlq201(x_11);
  DType_0_dtyez3dct1 d_0 = dtype_0_bachjlq201(x_11);
  NF64 X60Qx_83;
  if  (d_0 == IL64(9)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(d_0 == IL64(11)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_83 = 0.00000011920928955078125;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_83 = 2.220446049250313e-16;}
  XC2QXB4Qce_2: ;
  NF64 eps_0 = X60Qx_83;
  NI64 X60Qx_84 = len_3_I12oavy1_alg6wab0a(s_18);
  NI64* X60Qx_85 = getQ_8_Ii9b88k_ans73xenm((&s_18), ((NI64)(X60Qx_84 - IL64(2))));
  NI64 X60Qx_86 = len_3_I12oavy1_alg6wab0a(s_18);
  NI64* X60Qx_87 = getQ_8_Ii9b88k_ans73xenm((&s_18), ((NI64)(X60Qx_86 - IL64(1))));
  NI64 X60Qx_88 = max_3_sysvq0asl((*X60Qx_85), (*X60Qx_87));
  result_18.fld_1 = ((NF64)(eps_0 * ((NF64)X60Qx_88)));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(s_18);
  exc_0_sysvq0asl = X60QexitExc_40;
  return result_18;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm counted_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_12, NF64 rtol_1, NB8 given_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_19;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&result_19));
  result_19.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm s_19 = svdvals_0_deceqey121(x_12);
  if  (s_19.fld_0) {
    result_19.fld_0 = s_19.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
    exc_0_sysvq0asl = X60QexitExc_41;
    return result_19;}
  ;
  seq_0_Iotb7mc_alg6wab0a n_4 = shape_0_bachjlq201(s_19.fld_1);
  NI64 X60Qx_89 = len_3_I12oavy1_alg6wab0a(n_4);
  NI64* X60Qx_90 = getQ_8_Ii9b88k_ans73xenm((&n_4), ((NI64)(X60Qx_89 - IL64(1))));
  if  ((*X60Qx_90) == IL64(0)) {
    {
      NI64 X60Qx_91 = len_3_I12oavy1_alg6wab0a(n_4);
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_92 = __ltQ_1_I4td1a9_ans73xenm(IL64(0), ((NI64)(X60Qx_91 - IL64(1))));
      seq_0_Iotb7mc_alg6wab0a X60Qx_93 = getQ_17_Ikyizcz_deceqey121(n_4, X60Qx_92);
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_94 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_93));
      Backend_0_dis5o5k5u1 X60Qx_95 = backend_1_bachjlq201(x_12);
      DType_0_dtyez3dct1 X60Qx_96 = fitted_0_defnmf4di(IL64(4), X60Qx_95);
      Backend_0_dis5o5k5u1 X60Qx_97 = backend_1_bachjlq201(x_12);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_98 = zeros_1_funtz6gny(X60Qx_94, X60Qx_96, X60Qx_97);
      if  (X60Qx_98.fld_0) {
        result_19.fld_0 = X60Qx_98.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_98);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
        eQdestroy_1_Iez2nr5_alg6wab0a(n_4);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
        exc_0_sysvq0asl = X60QexitExc_42;
        return result_19;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_23 = X60Qx_98.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_98.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(result_19);
      result_19 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_23}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_98);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
      eQdestroy_1_Iez2nr5_alg6wab0a(n_4);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
      exc_0_sysvq0asl = X60QexitExc_43;
      return result_19;}}
  ;
  NI64 X60Qx_99 = len_3_I12oavy1_alg6wab0a(n_4);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_100 = max_1_funtz6gny(s_19.fld_1, ((NI64)(X60Qx_99 - IL64(1))), NIM_TRUE);
  if  (X60Qx_100.fld_0) {
    result_19.fld_0 = X60Qx_100.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_100);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
    exc_0_sysvq0asl = X60QexitExc_44;
    return result_19;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_101 = floor_0_deceqey121(x_12, rtol_1, given_1);
  if  (X60Qx_101.fld_0) {
    result_19.fld_0 = X60Qx_101.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_100);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
    exc_0_sysvq0asl = X60QexitExc_45;
    return result_19;}
  ;
  DType_0_dtyez3dct1 X60Qx_102 = dtype_0_bachjlq201(s_19.fld_1);
  Backend_0_dis5o5k5u1 X60Qx_103 = backend_1_bachjlq201(x_12);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_104 = asarray_4_funtz6gny(X60Qx_101.fld_1, X60Qx_102, X60Qx_103);
  if  (X60Qx_104.fld_0) {
    result_19.fld_0 = X60Qx_104.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_104);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_100);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
    exc_0_sysvq0asl = X60QexitExc_46;
    return result_19;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm least_0 = multiply_0_funtz6gny(X60Qx_100.fld_1, X60Qx_104.fld_1);
  if  (least_0.fld_0) {
    result_19.fld_0 = least_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_104);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_100);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
    exc_0_sysvq0asl = X60QexitExc_47;
    return result_19;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_105 = greater_0_funtz6gny(s_19.fld_1, least_0.fld_1);
  if  (X60Qx_105.fld_0) {
    result_19.fld_0 = X60Qx_105.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_104);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_100);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
    exc_0_sysvq0asl = X60QexitExc_48;
    return result_19;}
  ;
  NI64 X60Qx_106 = len_3_I12oavy1_alg6wab0a(n_4);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = countNonzero_1_funtz6gny(X60Qx_105.fld_1, ((NI64)(X60Qx_106 - IL64(1))), NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_19.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_104);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_100);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
    exc_0_sysvq0asl = X60QexitExc_49;
    return result_19;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_19.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((*X60Qlhs_24));
  (*X60Qlhs_24) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_105);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_104);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_100);
  eQdestroy_1_Iez2nr5_alg6wab0a(n_4);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(s_19);
  exc_0_sysvq0asl = X60QexitExc_50;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixRank_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_13){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_20;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_488 = (&(*(&result_20)).fld_1);
        {
          (*destX60Qh_488) = NIM_NIL;
          returnLabelX60Qh_489: ;}}
      returnLabelX60Qh_487: ;}}
  result_20.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = counted_0_deceqey121(x_13, 0.0, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_20.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_492 = X60QcanRaise_0.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_51;
    return result_20;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_25 = (&result_20.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_495 = (*X60Qlhs_25);
    {
      if  (destX60Qh_495) {
        NB8 X60QxX60Qh_496 = arcDec_0_sysvq0asl((&(*destX60Qh_495).r_00));
        if  (X60QxX60Qh_496) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_495).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_495);}
        ;}
      ;
      returnLabelX60Qh_497: ;}}
  (*X60Qlhs_25) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_498 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_498) = NIM_NIL;
      returnLabelX60Qh_499: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_502 = X60QcanRaise_0.fld_1;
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
  exc_0_sysvq0asl = X60QexitExc_52;
  return result_20;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixRank_1_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_14, NF64 rtol_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_21;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_507 = (&(*(&result_21)).fld_1);
        {
          (*destX60Qh_507) = NIM_NIL;
          returnLabelX60Qh_508: ;}}
      returnLabelX60Qh_506: ;}}
  result_21.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = counted_0_deceqey121(x_14, rtol_2, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_21.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_511 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_511) {
              NB8 X60QxX60Qh_512 = arcDec_0_sysvq0asl((&(*destX60Qh_511).r_00));
              if  (X60QxX60Qh_512) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_511).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_511);}
              ;}
            ;
            returnLabelX60Qh_513: ;}}
        returnLabelX60Qh_510: ;}}
    exc_0_sysvq0asl = X60QexitExc_53;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_26 = (&result_21.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_514 = (*X60Qlhs_26);
    {
      if  (destX60Qh_514) {
        NB8 X60QxX60Qh_515 = arcDec_0_sysvq0asl((&(*destX60Qh_514).r_00));
        if  (X60QxX60Qh_515) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_514).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_514);}
        ;}
      ;
      returnLabelX60Qh_516: ;}}
  (*X60Qlhs_26) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_517 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_517) = NIM_NIL;
      returnLabelX60Qh_518: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_521 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_521) {
            NB8 X60QxX60Qh_522 = arcDec_0_sysvq0asl((&(*destX60Qh_521).r_00));
            if  (X60QxX60Qh_522) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_521).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_521);}
            ;}
          ;
          returnLabelX60Qh_523: ;}}
      returnLabelX60Qh_520: ;}}
  exc_0_sysvq0asl = X60QexitExc_54;
  return result_21;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm inverted_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_15, NF64 rtol_3, NB8 given_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_22;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&result_22));
  result_22.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121 d_1 = svd_0_deceqey121(x_15, NIM_FALSE);
  if  (d_1.fld_0) {
    result_22.fld_0 = d_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_55;
    return result_22;}
  ;
  seq_0_Iotb7mc_alg6wab0a n_5 = shape_0_bachjlq201(d_1.fld_1.fld_1);
  NI64 X60Qx_107 = len_3_I12oavy1_alg6wab0a(n_5);
  NI64 last_1 = ((NI64)(X60Qx_107 - IL64(1)));
  seq_0_Iotb7mc_alg6wab0a turned_0 = shape_0_bachjlq201(x_15);
  NI64 X60Qx_108 = len_3_I12oavy1_alg6wab0a(turned_0);
  NI64* X60Qx_109 = getQ_8_Ii9b88k_ans73xenm((&turned_0), ((NI64)(X60Qx_108 - IL64(2))));
  NI64 rows_0 = (*X60Qx_109);
  NI64 X60Qx_110 = len_3_I12oavy1_alg6wab0a(turned_0);
  NI64 X60Qx_111 = len_3_I12oavy1_alg6wab0a(turned_0);
  NI64* X60Qx_112 = getQ_8_Ii9b88k_ans73xenm((&turned_0), ((NI64)(X60Qx_111 - IL64(1))));
  putQ_8_Ijgx1q61_bufycwoyy1((&turned_0), ((NI64)(X60Qx_110 - IL64(2))), (*X60Qx_112));
  NI64 X60Qx_113 = len_3_I12oavy1_alg6wab0a(turned_0);
  putQ_8_Ijgx1q61_bufycwoyy1((&turned_0), ((NI64)(X60Qx_113 - IL64(1))), rows_0);
  NI64* X60Qx_114 = getQ_8_Ii9b88k_ans73xenm((&n_5), last_1);
  if  ((*X60Qx_114) == IL64(0)) {
    {
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_115 = toOpenArray_1_I0f1kd4_ans73xenm((&turned_0));
      DType_0_dtyez3dct1 X60Qx_116 = dtype_0_bachjlq201(d_1.fld_1.fld_0);
      Backend_0_dis5o5k5u1 X60Qx_117 = backend_1_bachjlq201(x_15);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_118 = zeros_1_funtz6gny(X60Qx_115, X60Qx_116, X60Qx_117);
      if  (X60Qx_118.fld_0) {
        result_22.fld_0 = X60Qx_118.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_118);
        eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
        exc_0_sysvq0asl = X60QexitExc_56;
        return result_22;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_27 = X60Qx_118.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_118.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(result_22);
      result_22 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_27}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_118);
      eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
      exc_0_sysvq0asl = X60QexitExc_57;
      return result_22;}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_119 = max_1_funtz6gny(d_1.fld_1.fld_1, last_1, NIM_TRUE);
  if  (X60Qx_119.fld_0) {
    result_22.fld_0 = X60Qx_119.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_58;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_120 = floor_0_deceqey121(x_15, rtol_3, given_2);
  if  (X60Qx_120.fld_0) {
    result_22.fld_0 = X60Qx_120.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_59;
    return result_22;}
  ;
  DType_0_dtyez3dct1 X60Qx_121 = dtype_0_bachjlq201(d_1.fld_1.fld_1);
  Backend_0_dis5o5k5u1 X60Qx_122 = backend_1_bachjlq201(x_15);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_123 = asarray_4_funtz6gny(X60Qx_120.fld_1, X60Qx_121, X60Qx_122);
  if  (X60Qx_123.fld_0) {
    result_22.fld_0 = X60Qx_123.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_60;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm least_1 = multiply_0_funtz6gny(X60Qx_119.fld_1, X60Qx_123.fld_1);
  if  (least_1.fld_0) {
    result_22.fld_0 = least_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_61;
    return result_22;}
  ;
  DType_0_dtyez3dct1 X60Qx_124 = dtype_0_bachjlq201(d_1.fld_1.fld_1);
  Backend_0_dis5o5k5u1 X60Qx_125 = backend_1_bachjlq201(x_15);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm one_0 = asarray_4_funtz6gny(1.0, X60Qx_124, X60Qx_125);
  if  (one_0.fld_0) {
    result_22.fld_0 = one_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_62;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm kept_1 = greater_0_funtz6gny(d_1.fld_1.fld_1, least_1.fld_1);
  if  (kept_1.fld_0) {
    result_22.fld_0 = kept_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_63;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_126 = where_0_funtz6gny(kept_1.fld_1, d_1.fld_1.fld_1, one_0.fld_1);
  if  (X60Qx_126.fld_0) {
    result_22.fld_0 = X60Qx_126.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_64;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_127 = divide_0_funtz6gny(one_0.fld_1, X60Qx_126.fld_1);
  if  (X60Qx_127.fld_0) {
    result_22.fld_0 = X60Qx_127.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_65;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_128 = zerosLike_0_funtz6gny(d_1.fld_1.fld_1);
  if  (X60Qx_128.fld_0) {
    result_22.fld_0 = X60Qx_128.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_66;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm back_0 = where_0_funtz6gny(kept_1.fld_1, X60Qx_127.fld_1, X60Qx_128.fld_1);
  if  (back_0.fld_0) {
    result_22.fld_0 = back_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(back_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_67;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = conj_0_funtz6gny(d_1.fld_1.fld_2);
  if  (X60Qx_129.fld_0) {
    result_22.fld_0 = X60Qx_129.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_129);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(back_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_68;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm v_5 = matrixTranspose_0_funtz6gny(X60Qx_129.fld_1);
  if  (v_5.fld_0) {
    result_22.fld_0 = v_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(v_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_129);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(back_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_69;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_130 = expandDims_0_funtz6gny(back_0.fld_1, last_1);
  if  (X60Qx_130.fld_0) {
    result_22.fld_0 = X60Qx_130.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(v_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_129);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(back_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_70;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_131 = multiply_0_funtz6gny(v_5.fld_1, X60Qx_130.fld_1);
  if  (X60Qx_131.fld_0) {
    result_22.fld_0 = X60Qx_131.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(v_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_129);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(back_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_71;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_132 = conj_0_funtz6gny(d_1.fld_1.fld_0);
  if  (X60Qx_132.fld_0) {
    result_22.fld_0 = X60Qx_132.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_132);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(v_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_129);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(back_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_72;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_133 = matrixTranspose_0_funtz6gny(X60Qx_132.fld_1);
  if  (X60Qx_133.fld_0) {
    result_22.fld_0 = X60Qx_133.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_133);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_132);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(v_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_129);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(back_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_73;
    return result_22;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = matmul_0_funtz6gny(X60Qx_131.fld_1, X60Qx_133.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_22.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_133);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_132);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(v_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_129);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(back_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
    exc_0_sysvq0asl = X60QexitExc_74;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&result_22.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((*X60Qlhs_28));
  (*X60Qlhs_28) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_133);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_132);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_131);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_130);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(v_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_129);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(back_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_128);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_127);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_126);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(kept_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(one_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(least_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_123);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_119);
  eQdestroy_1_Iez2nr5_alg6wab0a(turned_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(n_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121((&d_1));
  exc_0_sysvq0asl = X60QexitExc_75;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pinv_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_16){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_23;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_526 = (&(*(&result_23)).fld_1);
        {
          (*destX60Qh_526) = NIM_NIL;
          returnLabelX60Qh_527: ;}}
      returnLabelX60Qh_525: ;}}
  result_23.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = inverted_0_deceqey121(x_16, 0.0, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_23.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_530 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_530) {
              NB8 X60QxX60Qh_531 = arcDec_0_sysvq0asl((&(*destX60Qh_530).r_00));
              if  (X60QxX60Qh_531) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_530).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_530);}
              ;}
            ;
            returnLabelX60Qh_532: ;}}
        returnLabelX60Qh_529: ;}}
    exc_0_sysvq0asl = X60QexitExc_76;
    return result_23;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_29 = (&result_23.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_533 = (*X60Qlhs_29);
    {
      if  (destX60Qh_533) {
        NB8 X60QxX60Qh_534 = arcDec_0_sysvq0asl((&(*destX60Qh_533).r_00));
        if  (X60QxX60Qh_534) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_533).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_533);}
        ;}
      ;
      returnLabelX60Qh_535: ;}}
  (*X60Qlhs_29) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_536 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_536) = NIM_NIL;
      returnLabelX60Qh_537: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_540 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_540) {
            NB8 X60QxX60Qh_541 = arcDec_0_sysvq0asl((&(*destX60Qh_540).r_00));
            if  (X60QxX60Qh_541) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_540).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_540);}
            ;}
          ;
          returnLabelX60Qh_542: ;}}
      returnLabelX60Qh_539: ;}}
  exc_0_sysvq0asl = X60QexitExc_77;
  return result_23;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pinv_1_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_17, NF64 rtol_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_24;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_545 = (&(*(&result_24)).fld_1);
        {
          (*destX60Qh_545) = NIM_NIL;
          returnLabelX60Qh_546: ;}}
      returnLabelX60Qh_544: ;}}
  result_24.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = inverted_0_deceqey121(x_17, rtol_4, NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_24.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_549 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_549) {
              NB8 X60QxX60Qh_550 = arcDec_0_sysvq0asl((&(*destX60Qh_549).r_00));
              if  (X60QxX60Qh_550) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_549).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_549);}
              ;}
            ;
            returnLabelX60Qh_551: ;}}
        returnLabelX60Qh_548: ;}}
    exc_0_sysvq0asl = X60QexitExc_78;
    return result_24;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_24.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_552 = (*X60Qlhs_30);
    {
      if  (destX60Qh_552) {
        NB8 X60QxX60Qh_553 = arcDec_0_sysvq0asl((&(*destX60Qh_552).r_00));
        if  (X60QxX60Qh_553) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_552).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_552);}
        ;}
      ;
      returnLabelX60Qh_554: ;}}
  (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_555 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_555) = NIM_NIL;
      returnLabelX60Qh_556: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_559 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_559) {
            NB8 X60QxX60Qh_560 = arcDec_0_sysvq0asl((&(*destX60Qh_559).r_00));
            if  (X60QxX60Qh_560) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_559).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_559);}
            ;}
          ;
          returnLabelX60Qh_561: ;}}
      returnLabelX60Qh_558: ;}}
  exc_0_sysvq0asl = X60QexitExc_79;
  return result_24;}
ErrorCode_0_sysvq0asl needsAnInverse_0_deceqey121(string_0_sysvq0asl name_4, Stack_0_deceqey121* s_2, NI64 k_1){
  string_0_sysvq0asl which_0 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  if  (IL64(1) < (*s_2).count_0) {
    {
      string_0_sysvq0asl X60Qx_134 = dollarQ_6_Iubkifn_braz3ue8c(k_1);
      string_0_sysvq0asl X60Qx_135 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 7308324466015609086ull, .more_0 = (&strlit_0_I5066020555306124029_deceqey121)}
      , X60Qx_134);
      which_0 = ampQ_3_sysvq0asl(X60Qx_135, (string_0_sysvq0asl){
        .bytes_0 = 7307218077914964222ull, .more_0 = (&strlit_0_I17734109627500050848_deceqey121)}
      );
      nimStrDestroy(X60Qx_135);
      nimStrDestroy(X60Qx_134);}}
  ;
  NI64 X60Qx_136 = len_4_sysvq0asl(name_4);
  NI64 X60Qx_137 = len_4_sysvq0asl(which_0);
  string_0_sysvq0asl X60Qdc_7 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_136 + X60Qx_137)) + IL64(160))));
  add_2_sysvq0asl((&X60Qdc_7), name_4);
  add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
    .bytes_0 = 8367799606953655038ull, .more_0 = (&strlit_0_I5194529192712430237_deceqey121)}
  );
  add_2_sysvq0asl((&X60Qdc_7), which_0);
  add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
    .bytes_0 = 8007511662449933054ull, .more_0 = (&strlit_0_I10065361926209076775_deceqey121)}
  );
  add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
    .bytes_0 = 2332994823565369598ull, .more_0 = (&strlit_0_I5774725567074006007_deceqey121)}
  );
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_7);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qdc_7);
    nimStrDestroy(which_0);
    exc_0_sysvq0asl = X60QexitExc_80;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  nimStrDestroy(X60Qdc_7);
  nimStrDestroy(which_0);
  exc_0_sysvq0asl = X60QexitExc_81;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121 sidesOf_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_0, string_0_sysvq0asl name_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121 result_25;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&result_25));
  result_25.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a bs_0 = shape_0_bachjlq201(x2_0);
  NI64 X60Qx_138 = len_3_I12oavy1_alg6wab0a(bs_0);
  if  (X60Qx_138 == IL64(0)) {
    {
      string_0_sysvq0asl X60Qx_139 = ampQ_3_sysvq0asl(name_5, (string_0_sysvq0asl){
        .bytes_0 = 8223684418877799166ull, .more_0 = (&strlit_0_I18090069779173487649_deceqey121)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_139);
      if  (X60QcanRaise_0) {
        result_25.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_139);
        eQdestroy_1_Iez2nr5_alg6wab0a(bs_0);
        exc_0_sysvq0asl = X60QexitExc_82;
        return result_25;}
      ;
      nimStrDestroy(X60Qx_139);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 X60Qx_140 = stackOf_0_deceqey121(x1_0, name_5, NIM_TRUE);
  if  (X60Qx_140.fld_0) {
    result_25.fld_0 = X60Qx_140.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&X60Qx_140));
    eQdestroy_1_Iez2nr5_alg6wab0a(bs_0);
    exc_0_sysvq0asl = X60QexitExc_83;
    return result_25;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_141 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(0)}}
  );
  Values_0_val65rcmq1 X60Qx_142 = emptyValues_0_val65rcmq1(IL64(10), X60Qx_141);
  seq_0_Iotb7mc_alg6wab0a X60Qx_143 = newSeqUninit_0_I7whkjh1X60Qbody_0_deceqey121(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_144 = newSeqUninit_0_I7whkjh1X60Qbody_0_deceqey121(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_145 = newSeqUninit_0_I7whkjh1X60Qbody_0_deceqey121(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_146 = newSeqUninit_0_I7whkjh1X60Qbody_0_deceqey121(IL64(0));
  Sides_0_deceqey121* X60Qlhs_31 = (&result_25.fld_1);
  Stack_0_deceqey121 X60Qtmp_32 = X60Qx_140.fld_1;
  eQwasmovedQ_SX53tackX2e0X2edeceqey121_0_deceqey121((&X60Qx_140.fld_1));
  Values_0_val65rcmq1 X60Qtmp_33 = X60Qx_142;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_142));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_34 = X60Qx_143;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_143));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_35 = X60Qx_144;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_144));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_36 = X60Qx_145;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_145));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_37 = X60Qx_146;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_146));
  eQdestroyQ_SX53idesX2e0X2edeceqey121_0_deceqey121((&(*X60Qlhs_31)));
  (*X60Qlhs_31) = (Sides_0_deceqey121){
    .s_0 = X60Qtmp_32, .b_0 = X60Qtmp_33, .dtype_0 = IL64(10), .n_0 = IL64(0), .m_0 = IL64(1), .w_0 = IL64(1), .count_0 = IL64(1), .lead_0 = X60Qtmp_34, .tables_0 = X60Qtmp_35, .sides_0 = X60Qtmp_36, .last_0 = X60Qtmp_37}
  ;
  NI64 n_6 = result_25.fld_1.s_0.rows_0;
  NI64 X60Qx_147 = len_3_I12oavy1_alg6wab0a(bs_0);
  NB8 one_1 = (X60Qx_147 == IL64(1));
  NI64 X60Qx_148;
  if  (one_1) {
    {
      NI64* X60Qx_149 = getQ_8_Ii9b88kX60Qbody_0_deceqey121((&bs_0), IL64(0));
      X60Qx_148 = (*X60Qx_149);}}
  else {
    {
      NI64 X60Qx_150 = len_3_I12oavy1_alg6wab0a(bs_0);
      NI64* X60Qx_151 = getQ_8_Ii9b88k_ans73xenm((&bs_0), ((NI64)(X60Qx_150 - IL64(2))));
      X60Qx_148 = (*X60Qx_151);}}
  ;
  NI64 given_3 = X60Qx_148;
  if  ((!(given_3 == n_6))) {
    {
      string_0_sysvq0asl X60Qdc_8 = dollarQ_6_Iubkifn_braz3ue8c(n_6);
      string_0_sysvq0asl X60Qdc_9 = dollarQ_6_Iubkifn_braz3ue8c(given_3);
      NI64 X60Qx_152 = len_4_sysvq0asl(name_5);
      NI64 X60Qx_153 = len_4_sysvq0asl(X60Qdc_8);
      NI64 X60Qx_154 = len_4_sysvq0asl(X60Qdc_9);
      string_0_sysvq0asl X60Qdc_10 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_152 + X60Qx_153)) + X60Qx_154)) + IL64(66))));
      add_2_sysvq0asl((&X60Qdc_10), name_5);
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 8367799606953655038ull, .more_0 = (&strlit_0_I7949951973270866874_deceqey121)}
      );
      add_2_sysvq0asl((&X60Qdc_10), X60Qdc_8);
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 6998720777741803774ull, .more_0 = (&strlit_0_I10911526413203070267_deceqey121)}
      );
      add_2_sysvq0asl((&X60Qdc_10), X60Qdc_9);
      add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
        .bytes_0 = 2335225676751190782ull, .more_0 = (&strlit_0_I2157689231841245807_deceqey121)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_10);
      if  (X60QcanRaise_1) {
        result_25.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_10);
        nimStrDestroy(X60Qdc_9);
        nimStrDestroy(X60Qdc_8);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_144);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_142));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_141);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&X60Qx_140));
        eQdestroy_1_Iez2nr5_alg6wab0a(bs_0);
        exc_0_sysvq0asl = X60QexitExc_84;
        return result_25;}
      ;
      nimStrDestroy(X60Qdc_10);
      nimStrDestroy(X60Qdc_9);
      nimStrDestroy(X60Qdc_8);}}
  ;
  result_25.fld_1.n_0 = n_6;
  if  ((!one_1)) {
    {
      NI64 X60Qx_155 = len_3_I12oavy1_alg6wab0a(bs_0);
      NI64* X60Qx_156 = getQ_8_Ii9b88kX60Qbody_0_deceqey121((&bs_0), ((NI64)(X60Qx_155 - IL64(1))));
      result_25.fld_1.m_0 = (*X60Qx_156);}}
  ;
  DType_0_dtyez3dct1 kept_2 = dtype_0_bachjlq201(x2_0);
  DType_0_dtyez3dct1 X60Qx_157;
  {
    NB8 X60Qx_161 = isRealFloat_0_dtyez3dct1(kept_2);
    if  (X60Qx_161) {
      {
        goto X60QL_160;}}
    ;
    {
      NB8 X60Qx_162 = isComplex_0_dtyez3dct1(kept_2);
      if  ((!X60Qx_162)) {
        {
          goto X60QL_159;}}
      ;}
    X60QL_160: ;
    X60Qx_157 = kept_2;}
  goto X60QL_158;
  X60QL_159: ;
  {
    Backend_0_dis5o5k5u1 X60Qx_163 = backend_1_bachjlq201(x1_0);
    DType_0_dtyez3dct1 X60Qx_164 = fitted_0_defnmf4di(IL64(10), X60Qx_163);
    X60Qx_157 = X60Qx_164;}
  X60QL_158: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_165 = resultType_0_dtyez3dct1(result_25.fld_1.s_0.dtype_0, X60Qx_157);
  if  (X60Qx_165.fld_0) {
    result_25.fld_0 = X60Qx_165.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&X60Qx_140));
    eQdestroy_1_Iez2nr5_alg6wab0a(bs_0);
    exc_0_sysvq0asl = X60QexitExc_85;
    return result_25;}
  ;
  result_25.fld_1.dtype_0 = X60Qx_165.fld_1;
  NB8 X60Qx_166 = isComplex_0_dtyez3dct1(result_25.fld_1.dtype_0);
  if  (X60Qx_166) {
    {
      result_25.fld_1.w_0 = IL64(2);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_167 = astype_0_bachjlq201(x2_0, result_25.fld_1.dtype_0, NIM_FALSE);
  if  (X60Qx_167.fld_0) {
    result_25.fld_0 = X60Qx_167.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_167);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&X60Qx_140));
    eQdestroy_1_Iez2nr5_alg6wab0a(bs_0);
    exc_0_sysvq0asl = X60QexitExc_86;
    return result_25;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_168 = values_1_bachjlq201(X60Qx_167.fld_1);
  if  (X60Qx_168.fld_0) {
    result_25.fld_0 = X60Qx_168.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_deceqey121((&X60Qx_168));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_167);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&X60Qx_140));
    eQdestroy_1_Iez2nr5_alg6wab0a(bs_0);
    exc_0_sysvq0asl = X60QexitExc_87;
    return result_25;}
  ;
  Values_0_val65rcmq1* X60Qlhs_38 = (&result_25.fld_1.b_0);
  Values_0_val65rcmq1 X60Qlhs_39 = X60Qx_168.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_168.fld_1));
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_38)));
  (*X60Qlhs_38) = X60Qlhs_39;
  seq_0_Iotb7mc_alg6wab0a sideLead_0 = newSeqUninit_0_I7whkjh1X60Qbody_0_deceqey121(IL64(0));
  NI64 k_11 = IL64(0);
  NI64 X60Qx_169 = len_3_I12oavy1_alg6wab0a(bs_0);
  if  (k_11 < ((NI64)(X60Qx_169 - IL64(2)))) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_170 = getQ_8_Ii9b88kX60Qbody_0_deceqey121((&bs_0), k_11);
        add_0_I8fahwb_ask5c81m5((&sideLead_0), (*X60Qx_170));
        k_11 = ((NI64)(k_11 + IL64(1)));}
      X60Qx_169 = len_3_I12oavy1_alg6wab0a(bs_0);
      if (!(k_11 < ((NI64)(X60Qx_169 - IL64(2))))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 lead_0 = broadcastShapes_0_shahzjeb5(result_25.fld_1.s_0.lead_0, sideLead_0);
  if  (lead_0.fld_0) {
    result_25.fld_0 = lead_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_deceqey121(lead_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(sideLead_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_deceqey121((&X60Qx_168));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_167);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&X60Qx_140));
    eQdestroy_1_Iez2nr5_alg6wab0a(bs_0);
    exc_0_sysvq0asl = X60QexitExc_88;
    return result_25;}
  ;
  NB8 fits_0 = NIM_TRUE;
  seq_0_Iotb7mc_alg6wab0a X60Qx_171 = rowStrides_0_shahzjeb5(result_25.fld_1.s_0.lead_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_172 = broadcastStrides_0_shahzjeb5(result_25.fld_1.s_0.lead_0, X60Qx_171, lead_0.fld_1, (&fits_0));
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_40 = (&result_25.fld_1.tables_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_41 = X60Qx_172;
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_40));
  (*X60Qlhs_40) = X60Qlhs_41;
  seq_0_Iotb7mc_alg6wab0a X60Qx_173 = rowStrides_0_shahzjeb5(sideLead_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_174 = broadcastStrides_0_shahzjeb5(sideLead_0, X60Qx_173, lead_0.fld_1, (&fits_0));
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_42 = (&result_25.fld_1.sides_0);
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_42));
  (*X60Qlhs_42) = X60Qx_174;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_43 = (&result_25.fld_1.last_0);
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_43));
  seq_0_Iotb7mc_alg6wab0a X60Qxc_0 = eQdup_1_Is27omc_alg6wab0a(lead_0.fld_1);
  (*X60Qlhs_43) = X60Qxc_0;
  add_0_I8fahwb_ask5c81m5((&result_25.fld_1.last_0), n_6);
  if  ((!one_1)) {
    {
      add_0_I8fahwb_ask5c81m5((&result_25.fld_1.last_0), result_25.fld_1.m_0);}}
  ;
  NI64 X60Qx_175 = size_0_val65rcmq1(lead_0.fld_1);
  result_25.fld_1.count_0 = X60Qx_175;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_44 = (&result_25.fld_1.lead_0);
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_44));
  (*X60Qlhs_44) = lead_0.fld_1;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&lead_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_171);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_deceqey121(lead_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(sideLead_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_deceqey121((&X60Qx_168));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_167);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_144);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_142));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_141);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&X60Qx_140));
  eQdestroy_1_Iez2nr5_alg6wab0a(bs_0);
  exc_0_sysvq0asl = X60QexitExc_89;
  return result_25;}
void placed_0_deceqey121(Sides_0_deceqey121* q_0, NI64 k_2, NI64* table_0, NI64* side_0){
  (*table_0) = IL64(0);
  (*side_0) = IL64(0);
  NI64 left_0 = k_2;
  NI64 X60Qx_176 = len_3_I12oavy1_alg6wab0a((*q_0).lead_0);
  NI64 axis_0 = ((NI64)(X60Qx_176 - IL64(1)));
  if  (IL64(0) <= axis_0) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_177 = getQ_8_Ii9b88kX60Qbody_0_deceqey121((&(*q_0).lead_0), axis_0);
        NI64 X60Qxc_1 = nimCheckDiv(((NI64)(*X60Qx_177)));
        NI64 i_5 = ((NI64)_Qlengc_smod64(left_0, ((NI64)X60Qxc_1)));
        NI64* X60Qx_178 = getQ_8_Ii9b88kX60Qbody_0_deceqey121((&(*q_0).lead_0), axis_0);
        NI64 X60Qxc_2 = nimCheckDiv(((NI64)(*X60Qx_178)));
        left_0 = ((NI64)_Qlengc_sdiv64(left_0, ((NI64)X60Qxc_2)));
        NI64* X60Qx_179 = getQ_8_Ii9b88k_ans73xenm((&(*q_0).tables_0), axis_0);
        (*table_0) = ((NI64)((*table_0) + ((NI64)(i_5 * (*X60Qx_179)))));
        NI64* X60Qx_180 = getQ_8_Ii9b88k_ans73xenm((&(*q_0).sides_0), axis_0);
        (*side_0) = ((NI64)((*side_0) + ((NI64)(i_5 * (*X60Qx_180)))));
        axis_0 = ((NI64)(axis_0 - IL64(1)));}
      if (!(IL64(0) <= axis_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
Grid_0_fac3w2uql sideAt_0_deceqey121(Sides_0_deceqey121* q_1, NI64 side_1){
  Grid_0_fac3w2uql result_26;
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&result_26));
  result_26 = newGrid_0_fac3w2uql((*q_1).n_0, (*q_1).m_0, (*q_1).w_0);
  NI64 many_0 = ((NI64)(((NI64)((*q_1).n_0 * (*q_1).m_0)) * (*q_1).w_0));
  NI64 j_2 = IL64(0);
  if  (j_2 < many_0) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_181 = getQ_8_Icpmxdm_ans73xenm((&(*q_1).b_0.f_0), ((NI64)(((NI64)(side_1 * many_0)) + j_2)));
        putQ_8_I2kr6wk1_con0ljxz8((&result_26.at_0), j_2, (*X60Qx_181));
        j_2 = ((NI64)(j_2 + IL64(1)));}
      if (!(j_2 < many_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm solve_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_27;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_564 = (&(*(&result_27)).fld_1);
        {
          (*destX60Qh_564) = NIM_NIL;
          returnLabelX60Qh_565: ;}}
      returnLabelX60Qh_563: ;}}
  result_27.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121 q_4 = sidesOf_0_deceqey121(x1_1, x2_1, (string_0_sysvq0asl){
    .bytes_0 = 111559299789573ull, .more_0 = NIM_NIL}
  );
  if  (q_4.fld_0) {
    result_27.fld_0 = q_4.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Sides_0_deceqey121* destX60Qh_568 = (&(*(&q_4)).fld_1);
          {
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_570 = (*destX60Qh_568).last_0;
              {
                if  ((!(sX60Qh_570.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_571 = IL64(0);
                    XC2QXB4QlxX60Qh_572: ;
                    NB8 fencedX60Qh_573;
                    {
                      {
                        fencedX60Qh_573 = NIM_FALSE;
                        returnLabelX60Qh_576: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_570.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_573);}}
                ;
                returnLabelX60Qh_574: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_577 = (*destX60Qh_568).sides_0;
              {
                if  ((!(sX60Qh_577.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_578 = IL64(0);
                    XC2QXB4QlxX60Qh_579: ;
                    NB8 fencedX60Qh_580;
                    {
                      {
                        fencedX60Qh_580 = NIM_FALSE;
                        returnLabelX60Qh_583: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_577.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_580);}}
                ;
                returnLabelX60Qh_581: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_584 = (*destX60Qh_568).tables_0;
              {
                if  ((!(sX60Qh_584.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_585 = IL64(0);
                    XC2QXB4QlxX60Qh_586: ;
                    NB8 fencedX60Qh_587;
                    {
                      {
                        fencedX60Qh_587 = NIM_FALSE;
                        returnLabelX60Qh_590: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_584.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_587);}}
                ;
                returnLabelX60Qh_588: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_591 = (*destX60Qh_568).lead_0;
              {
                if  ((!(sX60Qh_591.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_592 = IL64(0);
                    XC2QXB4QlxX60Qh_593: ;
                    NB8 fencedX60Qh_594;
                    {
                      {
                        fencedX60Qh_594 = NIM_FALSE;
                        returnLabelX60Qh_597: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_591.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_594);}}
                ;
                returnLabelX60Qh_595: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_568).b_0));
            {
              Stack_0_deceqey121* destX60Qh_598 = (&(*destX60Qh_568).s_0);
              {
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_600 = (*destX60Qh_598).lead_0;
                  {
                    if  ((!(sX60Qh_600.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_601 = IL64(0);
                        XC2QXB4QlxX60Qh_602: ;
                        NB8 fencedX60Qh_603 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_600.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_603);}}
                    ;
                    returnLabelX60Qh_604: ;}}
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_598).v_0));
                returnLabelX60Qh_599: ;}}
            returnLabelX60Qh_569: ;}}
        returnLabelX60Qh_567: ;}}
    exc_0_sysvq0asl = X60QexitExc_90;
    return result_27;}
  ;
  Values_0_val65rcmq1 xs_0 = emptyValues_0_val65rcmq1(q_4.fld_1.dtype_0, q_4.fld_1.last_0);
  NI64 known_0 = IL64(-1);
  NF64 by_7 = 1.0;
  Grid_0_fac3w2uql X60Qx_182 = newGrid_0_fac3w2uql(IL64(0), IL64(0), q_4.fld_1.w_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121 f_0 = triangles_0_sys7isl8i1((&X60Qx_182));
  if  (f_0.fld_0) {
    result_27.fld_0 = f_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*(&f_0)).fld_1));
        returnLabelX60Qh_606: ;}}
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_182));
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_0));
    {
      {
        {
          Sides_0_deceqey121* destX60Qh_609 = (&(*(&q_4)).fld_1);
          {
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_611 = (*destX60Qh_609).last_0;
              {
                if  ((!(sX60Qh_611.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_612 = IL64(0);
                    XC2QXB4QlxX60Qh_613: ;
                    NB8 fencedX60Qh_614;
                    {
                      {
                        fencedX60Qh_614 = NIM_FALSE;
                        returnLabelX60Qh_617: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_611.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_614);}}
                ;
                returnLabelX60Qh_615: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_618 = (*destX60Qh_609).sides_0;
              {
                if  ((!(sX60Qh_618.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_619 = IL64(0);
                    XC2QXB4QlxX60Qh_620: ;
                    NB8 fencedX60Qh_621;
                    {
                      {
                        fencedX60Qh_621 = NIM_FALSE;
                        returnLabelX60Qh_624: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_618.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_621);}}
                ;
                returnLabelX60Qh_622: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_625 = (*destX60Qh_609).tables_0;
              {
                if  ((!(sX60Qh_625.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_626 = IL64(0);
                    XC2QXB4QlxX60Qh_627: ;
                    NB8 fencedX60Qh_628;
                    {
                      {
                        fencedX60Qh_628 = NIM_FALSE;
                        returnLabelX60Qh_631: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_625.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_628);}}
                ;
                returnLabelX60Qh_629: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_632 = (*destX60Qh_609).lead_0;
              {
                if  ((!(sX60Qh_632.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_633 = IL64(0);
                    XC2QXB4QlxX60Qh_634: ;
                    NB8 fencedX60Qh_635;
                    {
                      {
                        fencedX60Qh_635 = NIM_FALSE;
                        returnLabelX60Qh_638: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_632.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_635);}}
                ;
                returnLabelX60Qh_636: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_609).b_0));
            {
              Stack_0_deceqey121* destX60Qh_639 = (&(*destX60Qh_609).s_0);
              {
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_641 = (*destX60Qh_639).lead_0;
                  {
                    if  ((!(sX60Qh_641.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_642 = IL64(0);
                        XC2QXB4QlxX60Qh_643: ;
                        NB8 fencedX60Qh_644 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_641.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_644);}}
                    ;
                    returnLabelX60Qh_645: ;}}
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_639).v_0));
                returnLabelX60Qh_640: ;}}
            returnLabelX60Qh_610: ;}}
        returnLabelX60Qh_608: ;}}
    exc_0_sysvq0asl = X60QexitExc_91;
    return result_27;}
  ;
  NI64 k_12 = IL64(0);
  if  (k_12 < q_4.fld_1.count_0) {
    while  (NIM_TRUE) {
      {
        NI64 t_1 = IL64(0);
        NI64 side_2 = IL64(0);
        placed_0_deceqey121((&q_4.fld_1), k_12, (&t_1), (&side_2));
        if  ((!(t_1 == known_0))) {
          {
            known_0 = t_1;
            Grid_0_fac3w2uql a_11 = tableAt_0_deceqey121((&q_4.fld_1.s_0), t_1, (&by_7));
            if  (q_4.fld_1.w_0 == q_4.fld_1.s_0.w_0) {
              {
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121 X60QcanRaise_0 = triangles_0_sys7isl8i1((&a_11));
                if  (X60QcanRaise_0.fld_0) {
                  result_27.fld_0 = X60QcanRaise_0.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  {
                    {
                      eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*(&X60QcanRaise_0)).fld_1));
                      returnLabelX60Qh_647: ;}}
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_11));
                  {
                    {
                      eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*(&f_0)).fld_1));
                      returnLabelX60Qh_649: ;}}
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_182));
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_0));
                  {
                    {
                      {
                        Sides_0_deceqey121* destX60Qh_652 = (&(*(&q_4)).fld_1);
                        {
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_654 = (*destX60Qh_652).last_0;
                            {
                              if  ((!(sX60Qh_654.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_655 = IL64(0);
                                  XC2QXB4QlxX60Qh_656: ;
                                  NB8 fencedX60Qh_657;
                                  {
                                    {
                                      fencedX60Qh_657 = NIM_FALSE;
                                      returnLabelX60Qh_660: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_654.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_657);}}
                              ;
                              returnLabelX60Qh_658: ;}}
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_661 = (*destX60Qh_652).sides_0;
                            {
                              if  ((!(sX60Qh_661.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_662 = IL64(0);
                                  XC2QXB4QlxX60Qh_663: ;
                                  NB8 fencedX60Qh_664;
                                  {
                                    {
                                      fencedX60Qh_664 = NIM_FALSE;
                                      returnLabelX60Qh_667: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_661.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_664);}}
                              ;
                              returnLabelX60Qh_665: ;}}
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_668 = (*destX60Qh_652).tables_0;
                            {
                              if  ((!(sX60Qh_668.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_669 = IL64(0);
                                  XC2QXB4QlxX60Qh_670: ;
                                  NB8 fencedX60Qh_671;
                                  {
                                    {
                                      fencedX60Qh_671 = NIM_FALSE;
                                      returnLabelX60Qh_674: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_668.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_671);}}
                              ;
                              returnLabelX60Qh_672: ;}}
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_675 = (*destX60Qh_652).lead_0;
                            {
                              if  ((!(sX60Qh_675.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_676 = IL64(0);
                                  XC2QXB4QlxX60Qh_677: ;
                                  NB8 fencedX60Qh_678 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_675.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_678);}}
                              ;
                              returnLabelX60Qh_679: ;}}
                          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_652).b_0));
                          eQdestroyQ_SX53tackX2e0X2edeceqey121_0_deceqey121((&(*destX60Qh_652).s_0));
                          returnLabelX60Qh_653: ;}}
                      returnLabelX60Qh_651: ;}}
                  exc_0_sysvq0asl = X60QexitExc_92;
                  return result_27;}
                ;
                Triangles_0_sys7isl8i1* X60Qlhs_45 = (&f_0.fld_1);
                eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*X60Qlhs_45)));
                (*X60Qlhs_45) = X60QcanRaise_0.fld_1;
                eQwasmovedQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&X60QcanRaise_0.fld_1));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&X60QcanRaise_0));}}
            else {
              {
                Grid_0_fac3w2uql X60Qx_183 = widened_0_deceqey121((&a_11));
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121 X60QcanRaise_1 = triangles_0_sys7isl8i1((&X60Qx_183));
                if  (X60QcanRaise_1.fld_0) {
                  result_27.fld_0 = X60QcanRaise_1.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&X60QcanRaise_1));
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_183));
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_11));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&f_0));
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_182));
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_0));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_4));
                  exc_0_sysvq0asl = X60QexitExc_93;
                  return result_27;}
                ;
                Triangles_0_sys7isl8i1* X60Qlhs_46 = (&f_0.fld_1);
                eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*X60Qlhs_46)));
                (*X60Qlhs_46) = X60QcanRaise_1.fld_1;
                eQwasmovedQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&X60QcanRaise_1.fld_1));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&X60QcanRaise_1));
                eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_183));}}
            ;
            if  (f_0.fld_1.broken_0) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_2 = needsAnInverse_0_deceqey121((string_0_sysvq0asl){
                  .bytes_0 = 111559299789573ull, .more_0 = NIM_NIL}
                , (&q_4.fld_1.s_0), t_1);
                if  (X60QcanRaise_2) {
                  result_27.fld_0 = X60QcanRaise_2;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_11));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&f_0));
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_182));
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_0));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_4));
                  exc_0_sysvq0asl = X60QexitExc_94;
                  return result_27;}
                ;}}
            ;
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_11));}}
        ;
        Grid_0_fac3w2uql X60Qx_184 = sideAt_0_deceqey121((&q_4.fld_1), side_2);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 x_29 = solved_0_sys7isl8i1((&f_0.fld_1), (&X60Qx_184));
        if  (x_29.fld_0) {
          result_27.fld_0 = x_29.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_0_deceqey121((&x_29));
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_184));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&f_0));
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_182));
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_4));
          exc_0_sysvq0asl = X60QexitExc_95;
          return result_27;}
        ;
        openArray_0_I8jqt5c1_ask5c81m5 X60Qx_185 = toOpenArray_1_I4quhor1_ask8eew22((&x_29.fld_1.at_0));
        {
          NI64 X60Qii_16 = IL64(0);
          NI64 X60Qii_17 = len_6_Ikw51oq1_ask5c81m5(X60Qx_185);
          if  (X60Qii_16 < X60Qii_17) {
            while  (NIM_TRUE) {
              {
                NF64* X60Qii_18 = getQ_11_In0lw1jX60Qbody_0_deceqey121(X60Qx_185, X60Qii_16);
                {
                  add_0_Irfqsxp_con0ljxz8((&xs_0.f_0), ((NF64)((*X60Qii_18) / by_7)));}
                X60Qii_16 = ((NI64)(X60Qii_16 + IL64(1)));}
              X60Qii_17 = len_6_Ikw51oq1_ask5c81m5(X60Qx_185);
              if (!(X60Qii_16 < X60Qii_17)) break;}}
          ;
          X60Qii_19: ;}
        XC2QXB4Qlx_3: ;
        k_12 = ((NI64)(k_12 + IL64(1)));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_0_deceqey121((&x_29));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_184));}
      if (!(k_12 < q_4.fld_1.count_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = asarray_0_bachjlq201((&xs_0), q_4.fld_1.s_0.backend_0);
  if  (X60QcanRaise_3.fld_0) {
    result_27.fld_0 = X60QcanRaise_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&f_0));
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_182));
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_4));
    exc_0_sysvq0asl = X60QexitExc_96;
    return result_27;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_47 = (&result_27.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((*X60Qlhs_47));
  (*X60Qlhs_47) = X60QcanRaise_3.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60QcanRaise_3.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_3);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&f_0));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_182));
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_4));
  exc_0_sysvq0asl = X60QexitExc_97;
  return result_27;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 triangleAt_0_deceqey121(Sides_0_deceqey121* q_2, NI64 t_0, NB8 lower_0, NB8 ones_0, string_0_sysvq0asl name_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 result_28;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_0_deceqey121((&result_28));
  result_28.fld_0 = IL64(0);
  Grid_0_fac3w2uql* X60Qlhs_48 = (&result_28.fld_1);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*X60Qlhs_48)));
  Grid_0_fac3w2uql X60Qxc_3 = newGrid_0_fac3w2uql((*q_2).n_0, (*q_2).n_0, (*q_2).w_0);
  (*X60Qlhs_48) = X60Qxc_3;
  NI64 w_2 = (*q_2).s_0.w_0;
  NF64* x_30 = rowOf_0_Iorj5i8_deceqey121((*q_2).s_0.v_0.f_0);
  NF64* y_0 = rowToWrite_0_I89wz3t_cpuy20tdr1((&result_28.fld_1.at_0));
  NI64 r_1 = IL64(0);
  if  (r_1 < (*q_2).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 first_0 = ((NI64)(((NI64)(((NI64)(t_0 * (*q_2).n_0)) * (*q_2).n_0)) + ((NI64)(r_1 * (*q_2).n_0))));
        NI64 X60Qx_186;
        if  (lower_0) {
          {
            X60Qx_186 = IL64(0);}}
        else {
          {
            X60Qx_186 = r_1;}}
        ;
        NI64 c_0 = X60Qx_186;
        NI64 X60Qx_187;
        if  (lower_0) {
          {
            X60Qx_187 = ((NI64)(r_1 + IL64(1)));}}
        else {
          {
            X60Qx_187 = (*q_2).n_0;}}
        ;
        NI64 stop_0 = X60Qx_187;
        if  (w_2 == (*q_2).w_0) {
          {
            c_0 = ((NI64)(c_0 * w_2));
            if  (c_0 < ((NI64)(stop_0 * w_2))) {
              while  (NIM_TRUE) {
                {
                  y_0[((NI64)(((NI64)(((NI64)(r_1 * (*q_2).n_0)) * w_2)) + c_0))] = x_30[((NI64)(((NI64)(first_0 * w_2)) + c_0))];
                  c_0 = ((NI64)(c_0 + IL64(1)));}
                if (!(c_0 < ((NI64)(stop_0 * w_2)))) break;}}
            ;
            XC2QXB4Qlx_3: ;}}
        else {
          {
            if  (c_0 < stop_0) {
              while  (NIM_TRUE) {
                {
                  y_0[((NI64)(IL64(2) * ((NI64)(((NI64)(r_1 * (*q_2).n_0)) + c_0))))] = x_30[((NI64)(first_0 + c_0))];
                  c_0 = ((NI64)(c_0 + IL64(1)));}
                if (!(c_0 < stop_0)) break;}}
            ;
            XC2QXB4Qlx_5: ;}}
        ;
        NI64 d_2 = ((NI64)(((NI64)(((NI64)(r_1 * (*q_2).n_0)) + r_1)) * (*q_2).w_0));
        {
          if  (ones_0) {
            {
              goto X60QL_188;}}
          ;
          {
            NF64* X60Qx_189 = getQ_8_Icpmxdm_ans73xenm((&result_28.fld_1.at_0), d_2);
            if  ((!((*X60Qx_189) == 0.0))) {
              {
                goto X60QL_188;}}
            ;}
          if  ((*q_2).w_0 == IL64(1)) {
            {
              goto X60QL_190;}}
          ;
          {
            NF64* X60Qx_191 = getQ_8_Icpmxdm_ans73xenm((&result_28.fld_1.at_0), ((NI64)(d_2 + IL64(1))));
            if  ((!((*X60Qx_191) == 0.0))) {
              {
                goto X60QL_188;}}
            ;}
          X60QL_190: ;
          string_0_sysvq0asl which_1 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          if  (IL64(1) < (*q_2).s_0.count_0) {
            {
              string_0_sysvq0asl X60Qx_192 = dollarQ_6_Iubkifn_braz3ue8c(t_0);
              string_0_sysvq0asl X60Qx_193 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 7308324466015609086ull, .more_0 = (&strlit_0_I5066020555306124029_deceqey121)}
              , X60Qx_192);
              which_1 = ampQ_3_sysvq0asl(X60Qx_193, (string_0_sysvq0asl){
                .bytes_0 = 7307218077914964222ull, .more_0 = (&strlit_0_I17734109627500050848_deceqey121)}
              );
              nimStrDestroy(X60Qx_193);
              nimStrDestroy(X60Qx_192);}}
          ;
          NI64 X60Qx_194 = len_4_sysvq0asl(name_6);
          NI64 X60Qx_195 = len_4_sysvq0asl(which_1);
          string_0_sysvq0asl X60Qdc_11 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_194 + X60Qx_195)) + IL64(70))));
          add_2_sysvq0asl((&X60Qdc_11), name_6);
          add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
            .bytes_0 = 7310016644475009790ull, .more_0 = (&strlit_0_I1465942317459477841_deceqey121)}
          );
          add_2_sysvq0asl((&X60Qdc_11), which_1);
          add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
            .bytes_0 = 7526676540287888638ull, .more_0 = (&strlit_0_I4467285568667858550_deceqey121)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_11);
          if  (X60QcanRaise_0) {
            result_28.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_11);
            nimStrDestroy(which_1);
            exc_0_sysvq0asl = X60QexitExc_98;
            return result_28;}
          ;
          nimStrDestroy(X60Qdc_11);
          nimStrDestroy(which_1);}
        X60QL_188: ;
        r_1 = ((NI64)(r_1 + IL64(1)));}
      if (!(r_1 < (*q_2).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_28;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm solveTriangular_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_0, NB8 upper_0, NI64 trans_0, NB8 unitDiagonal_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_29;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_682 = (&(*(&result_29)).fld_1);
        {
          (*destX60Qh_682) = NIM_NIL;
          returnLabelX60Qh_683: ;}}
      returnLabelX60Qh_681: ;}}
  result_29.fld_0 = IL64(0);
  if  (trans_0 < IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(2) < trans_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qdc_12;
    {
      {
        nimStrWasMoved((&X60Qdc_12));
        X60Qdc_12 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qdc_12), trans_0);
        returnLabelX60Qh_686: ;}}
    NI64 X60Qx_196 = len_4_sysvq0asl(X60Qdc_12);
    string_0_sysvq0asl X60Qdc_13 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_196 + IL64(49))));
    add_2_sysvq0asl((&X60Qdc_13), (string_0_sysvq0asl){
      .bytes_0 = 8238321177667269630ull, .more_0 = (&strlit_0_I4010599240445665267_deceqey121)}
    );
    add_2_sysvq0asl((&X60Qdc_13), X60Qdc_12);
    add_2_sysvq0asl((&X60Qdc_13), (string_0_sysvq0asl){
      .bytes_0 = 7863395374627564798ull, .more_0 = (&strlit_0_I16366299263442974790_deceqey121)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_13);
    if  (X60QcanRaise_0) {
      result_29.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_13);
      nimStrDestroy(X60Qdc_12);
      exc_0_sysvq0asl = X60QexitExc_99;
      return result_29;}
    ;
    nimStrDestroy(X60Qdc_13);
    nimStrDestroy(X60Qdc_12);}
  XC2QXB4Qce_2: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121 q_5 = sidesOf_0_deceqey121(a_1, b_0, (string_0_sysvq0asl){
    .bytes_0 = 8238321177667269630ull, .more_0 = (&strlit_0_I13632313499907294373_deceqey121)}
  );
  if  (q_5.fld_0) {
    result_29.fld_0 = q_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Sides_0_deceqey121* destX60Qh_689 = (&(*(&q_5)).fld_1);
          {
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_691 = (*destX60Qh_689).last_0;
              {
                if  ((!(sX60Qh_691.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_692 = IL64(0);
                    XC2QXB4QlxX60Qh_693: ;
                    NB8 fencedX60Qh_694;
                    {
                      {
                        fencedX60Qh_694 = NIM_FALSE;
                        returnLabelX60Qh_697: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_691.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_694);}}
                ;
                returnLabelX60Qh_695: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_698 = (*destX60Qh_689).sides_0;
              {
                if  ((!(sX60Qh_698.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_699 = IL64(0);
                    XC2QXB4QlxX60Qh_700: ;
                    NB8 fencedX60Qh_701;
                    {
                      {
                        fencedX60Qh_701 = NIM_FALSE;
                        returnLabelX60Qh_704: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_698.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_701);}}
                ;
                returnLabelX60Qh_702: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_705 = (*destX60Qh_689).tables_0;
              {
                if  ((!(sX60Qh_705.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_706 = IL64(0);
                    XC2QXB4QlxX60Qh_707: ;
                    NB8 fencedX60Qh_708;
                    {
                      {
                        fencedX60Qh_708 = NIM_FALSE;
                        returnLabelX60Qh_711: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_705.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_708);}}
                ;
                returnLabelX60Qh_709: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_712 = (*destX60Qh_689).lead_0;
              {
                if  ((!(sX60Qh_712.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_713 = IL64(0);
                    XC2QXB4QlxX60Qh_714: ;
                    NB8 fencedX60Qh_715;
                    {
                      {
                        fencedX60Qh_715 = NIM_FALSE;
                        returnLabelX60Qh_718: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_712.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_715);}}
                ;
                returnLabelX60Qh_716: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_689).b_0));
            {
              Stack_0_deceqey121* destX60Qh_719 = (&(*destX60Qh_689).s_0);
              {
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_721 = (*destX60Qh_719).lead_0;
                  {
                    if  ((!(sX60Qh_721.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_722 = IL64(0);
                        XC2QXB4QlxX60Qh_723: ;
                        NB8 fencedX60Qh_724 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_721.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_724);}}
                    ;
                    returnLabelX60Qh_725: ;}}
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_719).v_0));
                returnLabelX60Qh_720: ;}}
            returnLabelX60Qh_690: ;}}
        returnLabelX60Qh_688: ;}}
    exc_0_sysvq0asl = X60QexitExc_100;
    return result_29;}
  ;
  Values_0_val65rcmq1 xs_1 = emptyValues_0_val65rcmq1(q_5.fld_1.dtype_0, q_5.fld_1.last_0);
  NI64 known_1 = IL64(-1);
  Grid_0_fac3w2uql t_2 = newGrid_0_fac3w2uql(IL64(0), IL64(0), q_5.fld_1.w_0);
  NI64 k_13 = IL64(0);
  if  (k_13 < q_5.fld_1.count_0) {
    while  (NIM_TRUE) {
      {
        NI64 table_1 = IL64(0);
        NI64 side_3 = IL64(0);
        placed_0_deceqey121((&q_5.fld_1), k_13, (&table_1), (&side_3));
        if  ((!(table_1 == known_1))) {
          {
            known_1 = table_1;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 X60QcanRaise_1 = triangleAt_0_deceqey121((&q_5.fld_1), table_1, (!upper_0), unitDiagonal_0, (string_0_sysvq0asl){
              .bytes_0 = 8238321177667269630ull, .more_0 = (&strlit_0_I13632313499907294373_deceqey121)}
            );
            if  (X60QcanRaise_1.fld_0) {
              result_29.fld_0 = X60QcanRaise_1.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*(&X60QcanRaise_1)).fld_1));
                  returnLabelX60Qh_727: ;}}
              eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_2));
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_1));
              {
                {
                  {
                    Sides_0_deceqey121* destX60Qh_730 = (&(*(&q_5)).fld_1);
                    {
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_732 = (*destX60Qh_730).last_0;
                        {
                          if  ((!(sX60Qh_732.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_733 = IL64(0);
                              XC2QXB4QlxX60Qh_734: ;
                              NB8 fencedX60Qh_735;
                              {
                                {
                                  fencedX60Qh_735 = NIM_FALSE;
                                  returnLabelX60Qh_738: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_732.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_735);}}
                          ;
                          returnLabelX60Qh_736: ;}}
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_739 = (*destX60Qh_730).sides_0;
                        {
                          if  ((!(sX60Qh_739.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_740 = IL64(0);
                              XC2QXB4QlxX60Qh_741: ;
                              NB8 fencedX60Qh_742;
                              {
                                {
                                  fencedX60Qh_742 = NIM_FALSE;
                                  returnLabelX60Qh_745: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_739.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_742);}}
                          ;
                          returnLabelX60Qh_743: ;}}
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_746 = (*destX60Qh_730).tables_0;
                        {
                          if  ((!(sX60Qh_746.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_747 = IL64(0);
                              XC2QXB4QlxX60Qh_748: ;
                              NB8 fencedX60Qh_749;
                              {
                                {
                                  fencedX60Qh_749 = NIM_FALSE;
                                  returnLabelX60Qh_752: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_746.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_749);}}
                          ;
                          returnLabelX60Qh_750: ;}}
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_753 = (*destX60Qh_730).lead_0;
                        {
                          if  ((!(sX60Qh_753.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_754 = IL64(0);
                              XC2QXB4QlxX60Qh_755: ;
                              NB8 fencedX60Qh_756;
                              {
                                {
                                  fencedX60Qh_756 = NIM_FALSE;
                                  returnLabelX60Qh_759: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_753.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_756);}}
                          ;
                          returnLabelX60Qh_757: ;}}
                      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_730).b_0));
                      {
                        Stack_0_deceqey121* destX60Qh_760 = (&(*destX60Qh_730).s_0);
                        {
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_762 = (*destX60Qh_760).lead_0;
                            {
                              if  ((!(sX60Qh_762.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_763 = IL64(0);
                                  XC2QXB4QlxX60Qh_764: ;
                                  NB8 fencedX60Qh_765 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_762.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_765);}}
                              ;
                              returnLabelX60Qh_766: ;}}
                          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_760).v_0));
                          returnLabelX60Qh_761: ;}}
                      returnLabelX60Qh_731: ;}}
                  returnLabelX60Qh_729: ;}}
              exc_0_sysvq0asl = X60QexitExc_101;
              return result_29;}
            ;
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_2));
            t_2 = X60QcanRaise_1.fld_1;
            eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60QcanRaise_1.fld_1));
            if  (IL64(0) < trans_0) {
              {
                Grid_0_fac3w2uql X60Qlhs_49 = turnedOver_0_fac3w2uql((&t_2), (trans_0 == IL64(2)));
                eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_2));
                t_2 = X60Qlhs_49;}}
            ;
            {
              {
                eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*(&X60QcanRaise_1)).fld_1));
                returnLabelX60Qh_768: ;}}}}
        ;
        Grid_0_fac3w2uql x_31 = sideAt_0_deceqey121((&q_5.fld_1), side_3);
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = substituted_0_sys7isl8i1((&t_2), (&x_31), (upper_0 == (IL64(0) < trans_0)), unitDiagonal_0);
        if  (X60QcanRaise_2) {
          result_29.fld_0 = X60QcanRaise_2;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&x_31));
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_2));
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_1));
          {
            {
              {
                Sides_0_deceqey121* destX60Qh_771 = (&(*(&q_5)).fld_1);
                {
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_773 = (*destX60Qh_771).last_0;
                    {
                      if  ((!(sX60Qh_773.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_774 = IL64(0);
                          XC2QXB4QlxX60Qh_775: ;
                          NB8 fencedX60Qh_776;
                          {
                            {
                              fencedX60Qh_776 = NIM_FALSE;
                              returnLabelX60Qh_779: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_773.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_776);}}
                      ;
                      returnLabelX60Qh_777: ;}}
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_780 = (*destX60Qh_771).sides_0;
                    {
                      if  ((!(sX60Qh_780.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_781 = IL64(0);
                          XC2QXB4QlxX60Qh_782: ;
                          NB8 fencedX60Qh_783;
                          {
                            {
                              fencedX60Qh_783 = NIM_FALSE;
                              returnLabelX60Qh_786: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_780.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_783);}}
                      ;
                      returnLabelX60Qh_784: ;}}
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_787 = (*destX60Qh_771).tables_0;
                    {
                      if  ((!(sX60Qh_787.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_788 = IL64(0);
                          XC2QXB4QlxX60Qh_789: ;
                          NB8 fencedX60Qh_790;
                          {
                            {
                              fencedX60Qh_790 = NIM_FALSE;
                              returnLabelX60Qh_793: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_787.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_790);}}
                      ;
                      returnLabelX60Qh_791: ;}}
                  eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_771).lead_0);
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_771).b_0));
                  {
                    Stack_0_deceqey121* destX60Qh_794 = (&(*destX60Qh_771).s_0);
                    {
                      eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_794).lead_0);
                      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_794).v_0));
                      returnLabelX60Qh_795: ;}}
                  returnLabelX60Qh_772: ;}}
              returnLabelX60Qh_770: ;}}
          exc_0_sysvq0asl = X60QexitExc_102;
          return result_29;}
        ;
        put_0_deceqey121((&xs_1), (&x_31), 1.0);
        k_13 = ((NI64)(k_13 + IL64(1)));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&x_31));}
      if (!(k_13 < q_5.fld_1.count_0)) break;}}
  ;
  XC2QXB4Qlx_4: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = asarray_0_bachjlq201((&xs_1), q_5.fld_1.s_0.backend_0);
  if  (X60QcanRaise_3.fld_0) {
    result_29.fld_0 = X60QcanRaise_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_3.fld_1);
        returnLabelX60Qh_797: ;}}
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_2));
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_5));
    exc_0_sysvq0asl = X60QexitExc_103;
    return result_29;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_50 = (&result_29.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((*X60Qlhs_50));
  (*X60Qlhs_50) = X60QcanRaise_3.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_798 = (&X60QcanRaise_3.fld_1);
    {
      (*destX60Qh_798) = NIM_NIL;
      returnLabelX60Qh_799: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_3);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&t_2));
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_1));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_5));
  exc_0_sysvq0asl = X60QexitExc_104;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choSolve_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* L_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_1, NB8 upper_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_30;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_802 = (&(*(&result_30)).fld_1);
        {
          (*destX60Qh_802) = NIM_NIL;
          returnLabelX60Qh_803: ;}}
      returnLabelX60Qh_801: ;}}
  result_30.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121 q_6 = sidesOf_0_deceqey121(L_0, b_1, (string_0_sysvq0asl){
    .bytes_0 = 8533317798102328318ull, .more_0 = (&strlit_0_I14870224253068993086_deceqey121)}
  );
  if  (q_6.fld_0) {
    result_30.fld_0 = q_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Sides_0_deceqey121* destX60Qh_806 = (&(*(&q_6)).fld_1);
          {
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_808 = (*destX60Qh_806).last_0;
              {
                if  ((!(sX60Qh_808.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_809 = IL64(0);
                    XC2QXB4QlxX60Qh_810: ;
                    NB8 fencedX60Qh_811;
                    {
                      {
                        fencedX60Qh_811 = NIM_FALSE;
                        returnLabelX60Qh_814: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_808.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_811);}}
                ;
                returnLabelX60Qh_812: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_815 = (*destX60Qh_806).sides_0;
              {
                if  ((!(sX60Qh_815.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_816 = IL64(0);
                    XC2QXB4QlxX60Qh_817: ;
                    NB8 fencedX60Qh_818;
                    {
                      {
                        fencedX60Qh_818 = NIM_FALSE;
                        returnLabelX60Qh_821: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_815.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_818);}}
                ;
                returnLabelX60Qh_819: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_822 = (*destX60Qh_806).tables_0;
              {
                if  ((!(sX60Qh_822.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_823 = IL64(0);
                    XC2QXB4QlxX60Qh_824: ;
                    NB8 fencedX60Qh_825;
                    {
                      {
                        fencedX60Qh_825 = NIM_FALSE;
                        returnLabelX60Qh_828: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_822.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_825);}}
                ;
                returnLabelX60Qh_826: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_829 = (*destX60Qh_806).lead_0;
              {
                if  ((!(sX60Qh_829.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_830 = IL64(0);
                    XC2QXB4QlxX60Qh_831: ;
                    NB8 fencedX60Qh_832;
                    {
                      {
                        fencedX60Qh_832 = NIM_FALSE;
                        returnLabelX60Qh_835: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_829.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_832);}}
                ;
                returnLabelX60Qh_833: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_806).b_0));
            {
              Stack_0_deceqey121* destX60Qh_836 = (&(*destX60Qh_806).s_0);
              {
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_838 = (*destX60Qh_836).lead_0;
                  {
                    if  ((!(sX60Qh_838.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_839 = IL64(0);
                        XC2QXB4QlxX60Qh_840: ;
                        NB8 fencedX60Qh_841 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_838.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_841);}}
                    ;
                    returnLabelX60Qh_842: ;}}
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_836).v_0));
                returnLabelX60Qh_837: ;}}
            returnLabelX60Qh_807: ;}}
        returnLabelX60Qh_805: ;}}
    exc_0_sysvq0asl = X60QexitExc_105;
    return result_30;}
  ;
  Values_0_val65rcmq1 xs_2 = emptyValues_0_val65rcmq1(q_6.fld_1.dtype_0, q_6.fld_1.last_0);
  NI64 known_2 = IL64(-1);
  Grid_0_fac3w2uql low_0 = newGrid_0_fac3w2uql(IL64(0), IL64(0), q_6.fld_1.w_0);
  Grid_0_fac3w2uql high_0 = newGrid_0_fac3w2uql(IL64(0), IL64(0), q_6.fld_1.w_0);
  NI64 k_14 = IL64(0);
  if  (k_14 < q_6.fld_1.count_0) {
    while  (NIM_TRUE) {
      {
        NI64 table_2 = IL64(0);
        NI64 side_4 = IL64(0);
        placed_0_deceqey121((&q_6.fld_1), k_14, (&table_2), (&side_4));
        if  ((!(table_2 == known_2))) {
          {
            known_2 = table_2;
            if  (upper_1) {
              {
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 X60QcanRaise_0 = triangleAt_0_deceqey121((&q_6.fld_1), table_2, NIM_FALSE, NIM_FALSE, (string_0_sysvq0asl){
                  .bytes_0 = 8533317798102328318ull, .more_0 = (&strlit_0_I14870224253068993086_deceqey121)}
                );
                if  (X60QcanRaise_0.fld_0) {
                  result_30.fld_0 = X60QcanRaise_0.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  {
                    {
                      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*(&X60QcanRaise_0)).fld_1));
                      returnLabelX60Qh_844: ;}}
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&high_0));
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&low_0));
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_2));
                  {
                    {
                      {
                        Sides_0_deceqey121* destX60Qh_847 = (&(*(&q_6)).fld_1);
                        {
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_849 = (*destX60Qh_847).last_0;
                            {
                              if  ((!(sX60Qh_849.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_850 = IL64(0);
                                  XC2QXB4QlxX60Qh_851: ;
                                  NB8 fencedX60Qh_852;
                                  {
                                    {
                                      fencedX60Qh_852 = NIM_FALSE;
                                      returnLabelX60Qh_855: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_849.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_852);}}
                              ;
                              returnLabelX60Qh_853: ;}}
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_856 = (*destX60Qh_847).sides_0;
                            {
                              if  ((!(sX60Qh_856.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_857 = IL64(0);
                                  XC2QXB4QlxX60Qh_858: ;
                                  NB8 fencedX60Qh_859;
                                  {
                                    {
                                      fencedX60Qh_859 = NIM_FALSE;
                                      returnLabelX60Qh_862: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_856.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_859);}}
                              ;
                              returnLabelX60Qh_860: ;}}
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_863 = (*destX60Qh_847).tables_0;
                            {
                              if  ((!(sX60Qh_863.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_864 = IL64(0);
                                  XC2QXB4QlxX60Qh_865: ;
                                  NB8 fencedX60Qh_866;
                                  {
                                    {
                                      fencedX60Qh_866 = NIM_FALSE;
                                      returnLabelX60Qh_869: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_863.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_866);}}
                              ;
                              returnLabelX60Qh_867: ;}}
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_870 = (*destX60Qh_847).lead_0;
                            {
                              if  ((!(sX60Qh_870.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_871 = IL64(0);
                                  XC2QXB4QlxX60Qh_872: ;
                                  NB8 fencedX60Qh_873;
                                  {
                                    {
                                      fencedX60Qh_873 = NIM_FALSE;
                                      returnLabelX60Qh_876: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_870.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_873);}}
                              ;
                              returnLabelX60Qh_874: ;}}
                          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_847).b_0));
                          {
                            Stack_0_deceqey121* destX60Qh_877 = (&(*destX60Qh_847).s_0);
                            {
                              {
                                seq_0_Iotb7mc_alg6wab0a sX60Qh_879 = (*destX60Qh_877).lead_0;
                                {
                                  if  ((!(sX60Qh_879.data_0 == NIM_NIL))) {
                                    {
                                      NI64 iX60Qh_880 = IL64(0);
                                      XC2QXB4QlxX60Qh_881: ;
                                      NB8 fencedX60Qh_882 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_879.data_0)));
                                      seqFenceExit_0_sysvq0asl(fencedX60Qh_882);}}
                                  ;
                                  returnLabelX60Qh_883: ;}}
                              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_877).v_0));
                              returnLabelX60Qh_878: ;}}
                          returnLabelX60Qh_848: ;}}
                      returnLabelX60Qh_846: ;}}
                  exc_0_sysvq0asl = X60QexitExc_106;
                  return result_30;}
                ;
                eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&high_0));
                high_0 = X60QcanRaise_0.fld_1;
                eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60QcanRaise_0.fld_1));
                eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&low_0));
                low_0 = turnedOver_0_fac3w2uql((&high_0), NIM_TRUE);
                {
                  {
                    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*(&X60QcanRaise_0)).fld_1));
                    returnLabelX60Qh_885: ;}}}}
            else {
              {
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 X60QcanRaise_1 = triangleAt_0_deceqey121((&q_6.fld_1), table_2, NIM_TRUE, NIM_FALSE, (string_0_sysvq0asl){
                  .bytes_0 = 8533317798102328318ull, .more_0 = (&strlit_0_I14870224253068993086_deceqey121)}
                );
                if  (X60QcanRaise_1.fld_0) {
                  result_30.fld_0 = X60QcanRaise_1.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  {
                    {
                      eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*(&X60QcanRaise_1)).fld_1));
                      returnLabelX60Qh_887: ;}}
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&high_0));
                  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&low_0));
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_2));
                  {
                    {
                      {
                        Sides_0_deceqey121* destX60Qh_890 = (&(*(&q_6)).fld_1);
                        {
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_892 = (*destX60Qh_890).last_0;
                            {
                              if  ((!(sX60Qh_892.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_893 = IL64(0);
                                  XC2QXB4QlxX60Qh_894: ;
                                  NB8 fencedX60Qh_895;
                                  {
                                    {
                                      fencedX60Qh_895 = NIM_FALSE;
                                      returnLabelX60Qh_898: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_892.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_895);}}
                              ;
                              returnLabelX60Qh_896: ;}}
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_899 = (*destX60Qh_890).sides_0;
                            {
                              if  ((!(sX60Qh_899.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_900 = IL64(0);
                                  XC2QXB4QlxX60Qh_901: ;
                                  NB8 fencedX60Qh_902;
                                  {
                                    {
                                      fencedX60Qh_902 = NIM_FALSE;
                                      returnLabelX60Qh_905: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_899.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_902);}}
                              ;
                              returnLabelX60Qh_903: ;}}
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_906 = (*destX60Qh_890).tables_0;
                            {
                              if  ((!(sX60Qh_906.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_907 = IL64(0);
                                  XC2QXB4QlxX60Qh_908: ;
                                  NB8 fencedX60Qh_909;
                                  {
                                    {
                                      fencedX60Qh_909 = NIM_FALSE;
                                      returnLabelX60Qh_912: ;}}
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_906.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_909);}}
                              ;
                              returnLabelX60Qh_910: ;}}
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_913 = (*destX60Qh_890).lead_0;
                            {
                              if  ((!(sX60Qh_913.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_914 = IL64(0);
                                  XC2QXB4QlxX60Qh_915: ;
                                  NB8 fencedX60Qh_916 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_913.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_916);}}
                              ;
                              returnLabelX60Qh_917: ;}}
                          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_890).b_0));
                          eQdestroyQ_SX53tackX2e0X2edeceqey121_0_deceqey121((&(*destX60Qh_890).s_0));
                          returnLabelX60Qh_891: ;}}
                      returnLabelX60Qh_889: ;}}
                  exc_0_sysvq0asl = X60QexitExc_107;
                  return result_30;}
                ;
                eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&low_0));
                low_0 = X60QcanRaise_1.fld_1;
                eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60QcanRaise_1.fld_1));
                eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&high_0));
                high_0 = turnedOver_0_fac3w2uql((&low_0), NIM_TRUE);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_0_deceqey121((&X60QcanRaise_1));}}
            ;}}
        ;
        Grid_0_fac3w2uql x_32 = sideAt_0_deceqey121((&q_6.fld_1), side_4);
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = substituted_0_sys7isl8i1((&low_0), (&x_32), NIM_TRUE, NIM_FALSE);
        if  (X60QcanRaise_2) {
          result_30.fld_0 = X60QcanRaise_2;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&x_32));
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&high_0));
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&low_0));
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_6));
          exc_0_sysvq0asl = X60QexitExc_108;
          return result_30;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_3 = substituted_0_sys7isl8i1((&high_0), (&x_32), NIM_FALSE, NIM_FALSE);
        if  (X60QcanRaise_3) {
          result_30.fld_0 = X60QcanRaise_3;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&x_32));
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&high_0));
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&low_0));
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_2));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_6));
          exc_0_sysvq0asl = X60QexitExc_109;
          return result_30;}
        ;
        put_0_deceqey121((&xs_2), (&x_32), 1.0);
        k_14 = ((NI64)(k_14 + IL64(1)));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&x_32));}
      if (!(k_14 < q_6.fld_1.count_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = asarray_0_bachjlq201((&xs_2), q_6.fld_1.s_0.backend_0);
  if  (X60QcanRaise_4.fld_0) {
    result_30.fld_0 = X60QcanRaise_4.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_4);
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&high_0));
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&low_0));
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_2));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_6));
    exc_0_sysvq0asl = X60QexitExc_110;
    return result_30;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_51 = (&result_30.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((*X60Qlhs_51));
  (*X60Qlhs_51) = X60QcanRaise_4.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60QcanRaise_4.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_4);
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&high_0));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&low_0));
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_2));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121((&q_6));
  exc_0_sysvq0asl = X60QexitExc_111;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm inv_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_18){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_31;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_920 = (&(*(&result_31)).fld_1);
        {
          (*destX60Qh_920) = NIM_NIL;
          returnLabelX60Qh_921: ;}}
      returnLabelX60Qh_919: ;}}
  result_31.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 s_24 = stackOf_0_deceqey121(x_18, (string_0_sysvq0asl){
    .bytes_0 = 1986947331ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (s_24.fld_0) {
    result_31.fld_0 = s_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Stack_0_deceqey121* destX60Qh_924 = (&(*(&s_24)).fld_1);
          {
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_926 = (*destX60Qh_924).lead_0;
              {
                if  ((!(sX60Qh_926.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_927 = IL64(0);
                    XC2QXB4QlxX60Qh_928: ;
                    NB8 fencedX60Qh_929;
                    {
                      {
                        fencedX60Qh_929 = NIM_FALSE;
                        returnLabelX60Qh_932: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_926.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_929);}}
                ;
                returnLabelX60Qh_930: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_924).v_0));
            returnLabelX60Qh_925: ;}}
        returnLabelX60Qh_923: ;}}
    exc_0_sysvq0asl = X60QexitExc_112;
    return result_31;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_197 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      s_24.fld_1.rows_0, s_24.fld_1.rows_0}}
  );
  Values_0_val65rcmq1 xs_3 = part_0_deceqey121((&s_24.fld_1), s_24.fld_1.dtype_0, X60Qx_197);
  NI64 k_15 = IL64(0);
  if  (k_15 < s_24.fld_1.count_0) {
    while  (NIM_TRUE) {
      {
        NF64 by_8 = 1.0;
        Grid_0_fac3w2uql a_12 = tableAt_0_deceqey121((&s_24.fld_1), k_15, (&by_8));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121 f_1 = triangles_0_sys7isl8i1((&a_12));
        if  (f_1.fld_0) {
          result_31.fld_0 = f_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*(&f_1)).fld_1));
              returnLabelX60Qh_934: ;}}
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_12));
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_3));
          {
            {
              if  ((!(X60Qx_197.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_936 = IL64(0);
                  XC2QXB4QlxX60Qh_937: ;
                  NB8 fencedX60Qh_938;
                  {
                    {
                      fencedX60Qh_938 = NIM_FALSE;
                      returnLabelX60Qh_941: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_197.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_938);}}
              ;
              returnLabelX60Qh_939: ;}}
          {
            {
              {
                Stack_0_deceqey121* destX60Qh_944 = (&(*(&s_24)).fld_1);
                {
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_946 = (*destX60Qh_944).lead_0;
                    {
                      if  ((!(sX60Qh_946.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_947 = IL64(0);
                          XC2QXB4QlxX60Qh_948: ;
                          NB8 fencedX60Qh_949;
                          {
                            {
                              fencedX60Qh_949 = NIM_FALSE;
                              returnLabelX60Qh_952: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_946.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_949);}}
                      ;
                      returnLabelX60Qh_950: ;}}
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_944).v_0));
                  returnLabelX60Qh_945: ;}}
              returnLabelX60Qh_943: ;}}
          exc_0_sysvq0asl = X60QexitExc_113;
          return result_31;}
        ;
        if  (f_1.fld_1.broken_0) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = needsAnInverse_0_deceqey121((string_0_sysvq0asl){
              .bytes_0 = 1986947331ull, .more_0 = NIM_NIL}
            , (&s_24.fld_1), k_15);
            if  (X60QcanRaise_0) {
              result_31.fld_0 = X60QcanRaise_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*(&f_1)).fld_1));
                  returnLabelX60Qh_954: ;}}
              eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_12));
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_3));
              {
                {
                  if  ((!(X60Qx_197.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_956 = IL64(0);
                      XC2QXB4QlxX60Qh_957: ;
                      NB8 fencedX60Qh_958;
                      {
                        {
                          fencedX60Qh_958 = NIM_FALSE;
                          returnLabelX60Qh_961: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)X60Qx_197.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_958);}}
                  ;
                  returnLabelX60Qh_959: ;}}
              {
                {
                  {
                    Stack_0_deceqey121* destX60Qh_964 = (&(*(&s_24)).fld_1);
                    {
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_966 = (*destX60Qh_964).lead_0;
                        {
                          if  ((!(sX60Qh_966.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_967 = IL64(0);
                              XC2QXB4QlxX60Qh_968: ;
                              NB8 fencedX60Qh_969;
                              {
                                {
                                  fencedX60Qh_969 = NIM_FALSE;
                                  returnLabelX60Qh_972: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_966.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_969);}}
                          ;
                          returnLabelX60Qh_970: ;}}
                      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_964).v_0));
                      returnLabelX60Qh_965: ;}}
                  returnLabelX60Qh_963: ;}}
              exc_0_sysvq0asl = X60QexitExc_114;
              return result_31;}
            ;}}
        ;
        Grid_0_fac3w2uql X60Qx_198 = onesDown_0_fac3w2uql(s_24.fld_1.rows_0, s_24.fld_1.rows_0, s_24.fld_1.w_0);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121 X60Qx_199 = solved_0_sys7isl8i1((&f_1.fld_1), (&X60Qx_198));
        if  (X60Qx_199.fld_0) {
          result_31.fld_0 = X60Qx_199.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*(&X60Qx_199)).fld_1));
              returnLabelX60Qh_974: ;}}
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_198));
          {
            {
              eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*(&f_1)).fld_1));
              returnLabelX60Qh_976: ;}}
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_12));
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_3));
          {
            {
              if  ((!(X60Qx_197.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_978 = IL64(0);
                  XC2QXB4QlxX60Qh_979: ;
                  NB8 fencedX60Qh_980;
                  {
                    {
                      fencedX60Qh_980 = NIM_FALSE;
                      returnLabelX60Qh_983: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_197.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_980);}}
              ;
              returnLabelX60Qh_981: ;}}
          {
            {
              {
                Stack_0_deceqey121* destX60Qh_986 = (&(*(&s_24)).fld_1);
                {
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_988 = (*destX60Qh_986).lead_0;
                    {
                      if  ((!(sX60Qh_988.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_989 = IL64(0);
                          XC2QXB4QlxX60Qh_990: ;
                          NB8 fencedX60Qh_991;
                          {
                            {
                              fencedX60Qh_991 = NIM_FALSE;
                              returnLabelX60Qh_994: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_988.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_991);}}
                      ;
                      returnLabelX60Qh_992: ;}}
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_986).v_0));
                  returnLabelX60Qh_987: ;}}
              returnLabelX60Qh_985: ;}}
          exc_0_sysvq0asl = X60QexitExc_115;
          return result_31;}
        ;
        {
          Grid_0_fac3w2uql* gX60Qh_996 = (&X60Qx_199.fld_1);
          NF64 byX60Qh_997 = ((NF64)(1.0 / by_8));
          {
            openArray_0_I8jqt5c1_ask5c81m5 X60QxX60Qh_998;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_1005 = (&(*gX60Qh_996).at_0);
              {
                NF64* X60QxX60Qh_1007;
                {
                  {
                    X60QxX60Qh_1007 = (*sX60Qh_1005).data_0;
                    returnLabelX60Qh_1011: ;}}
                X60QxX60Qh_998 = (openArray_0_I8jqt5c1_ask5c81m5){
                  .a_0 = X60QxX60Qh_1007, .len_0 = (*sX60Qh_1005).len_0}
                ;
                returnLabelX60Qh_1008: ;}}
            {
              NI64 X60QiiX60Qh_999 = IL64(0);
              NI64 X60QiiX60Qh_1000;
              {
                {
                  X60QiiX60Qh_1000 = X60QxX60Qh_998.len_0;
                  returnLabelX60Qh_1014: ;}}
              if  (X60QiiX60Qh_999 < X60QiiX60Qh_1000) {
                while  (NIM_TRUE) {
                  {
                    NF64* X60QiiX60Qh_1001;
                    {
                      {
                        X60QiiX60Qh_1001 = (&X60QxX60Qh_998.a_0[X60QiiX60Qh_999]);
                        returnLabelX60Qh_1018: ;}}
                    {
                      {
                        seq_0_Izimvvd1_ans73xenm* sX60Qh_1019 = (&(*(&xs_3)).f_0);
                        NF64 elemX60Qh_1020 = ((NF64)((*X60QiiX60Qh_1001) * byX60Qh_997));
                        {
                          NB8 fencedX60Qh_1021;
                          {
                            {
                              fencedX60Qh_1021 = NIM_FALSE;
                              returnLabelX60Qh_1030: ;}}
                          NI64 LX60Qh_1022 = (*sX60Qh_1019).len_0;
                          {
                            NI64 X60QxX60Qh_1023;
                            {
                              seq_0_Izimvvd1_ans73xenm sX60Qh_1031 = (*sX60Qh_1019);
                              {
                                if  ((!(sX60Qh_1031.data_0 == NIM_NIL))) {
                                  {
                                    NI64 X60QxX60Qh_1034 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1031.data_0)));
                                    X60QxX60Qh_1023 = X60QxX60Qh_1034;}}
                                else {
                                  {
                                    X60QxX60Qh_1023 = IL64(0);}}
                                ;
                                returnLabelX60Qh_1035: ;}}
                            if  ((!(X60QxX60Qh_1023 < ((NI64)(((NI64)(LX60Qh_1022 * sizeof(NF64))) + sizeof(NF64)))))) {
                              goto X60QLX60Qh_1025;}
                            ;
                            {
                              NB8 X60QxX60Qh_1024 = resize_0_I6dj6q7_con0ljxz8(sX60Qh_1019, IL64(1));
                              if  (X60QxX60Qh_1024) {
                                goto X60QLX60Qh_1025;}
                              ;}
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_1021);}
                          goto X60QLX60Qh_1027;
                          X60QLX60Qh_1025: ;
                          {
                            (*sX60Qh_1019).data_0[LX60Qh_1022] = elemX60Qh_1020;
                            NI64* X60QdesugarX60Qh_1026 = (&(*sX60Qh_1019).len_0);
                            (*X60QdesugarX60Qh_1026) = ((NI64)((*X60QdesugarX60Qh_1026) + IL64(1)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_1021);}
                          X60QLX60Qh_1027: ;
                          returnLabelX60Qh_1028: ;}}}
                    X60QiiX60Qh_999 = ((NI64)(X60QiiX60Qh_999 + IL64(1)));}
                  {
                    {
                      X60QiiX60Qh_1000 = X60QxX60Qh_998.len_0;
                      returnLabelX60Qh_1038: ;}}
                  if (!(X60QiiX60Qh_999 < X60QiiX60Qh_1000)) break;}}
              ;
              X60QiiX60Qh_1002: ;}
            XC2QXB4QlxX60Qh_1003: ;
            returnLabelX60Qh_1004: ;}}
        k_15 = ((NI64)(k_15 + IL64(1)));
        {
          {
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*(&X60Qx_199)).fld_1));
            returnLabelX60Qh_1040: ;}}
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&X60Qx_198));
        {
          {
            eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*(&f_1)).fld_1));
            returnLabelX60Qh_1042: ;}}
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_12));}
      if (!(k_15 < s_24.fld_1.count_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&xs_3), s_24.fld_1.backend_0);
  if  (X60QcanRaise_1.fld_0) {
    result_31.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1045 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_1045) {
              NB8 X60QxX60Qh_1046 = arcDec_0_sysvq0asl((&(*destX60Qh_1045).r_00));
              if  (X60QxX60Qh_1046) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1045).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1045);}
              ;}
            ;
            returnLabelX60Qh_1047: ;}}
        returnLabelX60Qh_1044: ;}}
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_3));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
    {
      {
        {
          Stack_0_deceqey121* destX60Qh_1050 = (&(*(&s_24)).fld_1);
          {
            eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_1050).lead_0);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1050).v_0));
            returnLabelX60Qh_1051: ;}}
        returnLabelX60Qh_1049: ;}}
    exc_0_sysvq0asl = X60QexitExc_116;
    return result_31;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_52 = (&result_31.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((*X60Qlhs_52));
  (*X60Qlhs_52) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1052 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_1052) = NIM_NIL;
      returnLabelX60Qh_1053: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&xs_3));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_24));
  exc_0_sysvq0asl = X60QexitExc_117;
  return result_31;}
NF64 timesTwo_0_deceqey121(NF64 x_19, NI64 power_0){
  NF64 result_32;
  result_32 = x_19;
  NI64 left_1 = power_0;
  while  (NIM_TRUE) {
    if  ((!(IL64(0) < left_1))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_7: ;
    if  ((!(((NF64)(result_32 - result_32)) == 0.0))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_6: ;
    if  (result_32 == 0.0) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qct_3: ;
    {
      NI64 now_0 = min_3_sysvq0asl(left_1, IL64(1000));
      NF64 by_9 = 1.0;
      NI64 k_16 = IL64(0);
      if  (k_16 < now_0) {
        while  (NIM_TRUE) {
          {
            by_9 = ((NF64)(by_9 * 2.0));
            k_16 = ((NI64)(k_16 + IL64(1)));}
          if (!(k_16 < now_0)) break;}}
      ;
      XC2QXB4Qlx_8: ;
      result_32 = ((NF64)(result_32 * by_9));
      left_1 = ((NI64)(left_1 - now_0));}
    goto XC2QXB4Qce_4;
    XC2QXB4Qcl_5: ;
    {
      goto XC2QXB4Qlx_1;}
    XC2QXB4Qce_4: ;}
  XC2QXB4Qlx_1: ;
  while  (NIM_TRUE) {
    if  ((!(left_1 < IL64(0)))) {
      goto XC2QXB4Qcl_14;}
    ;
    XC2QXB4Qcz_16: ;
    if  ((!(((NF64)(result_32 - result_32)) == 0.0))) {
      goto XC2QXB4Qcl_14;}
    ;
    XC2QXB4Qcz_15: ;
    if  (result_32 == 0.0) {
      goto XC2QXB4Qcl_14;}
    ;
    XC2QXB4Qct_12: ;
    {
      NI64 now_1 = min_3_sysvq0asl(((NI64)- left_1), IL64(1000));
      NF64 by_10 = 1.0;
      NI64 k_17 = IL64(0);
      if  (k_17 < now_1) {
        while  (NIM_TRUE) {
          {
            by_10 = ((NF64)(by_10 * 0.5));
            k_17 = ((NI64)(k_17 + IL64(1)));}
          if (!(k_17 < now_1)) break;}}
      ;
      XC2QXB4Qlx_17: ;
      result_32 = ((NF64)(result_32 * by_10));
      left_1 = ((NI64)(left_1 + now_1));}
    goto XC2QXB4Qce_13;
    XC2QXB4Qcl_14: ;
    {
      goto XC2QXB4Qlx_10;}
    XC2QXB4Qce_13: ;}
  XC2QXB4Qlx_10: ;
  return result_32;}
ErrorCode_0_sysvq0asl determinantAt_0_deceqey121(Stack_0_deceqey121* s_3, NI64 k_3, NF64* re_0, NF64* im_0, NI64* power_1){
  NF64 by_11 = 1.0;
  Grid_0_fac3w2uql a_13 = tableAt_0_deceqey121((&(*s_3)), k_3, (&by_11));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121 f_2 = triangles_0_sys7isl8i1((&a_13));
  if  (f_2.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&f_2));
    eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_13));
    exc_0_sysvq0asl = X60QexitExc_118;
    return f_2.fld_0;}
  ;
  determinant_0_sys7isl8i1((&f_2.fld_1), re_0, im_0, power_1);
  NI64 size_2 = IL64(0);
  if  (2.0 <= by_11) {
    while  (NIM_TRUE) {
      {
        by_11 = ((NF64)(by_11 * 0.5));
        size_2 = ((NI64)(size_2 + IL64(1)));}
      if (!(2.0 <= by_11)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (by_11 < 1.0) {
    while  (NIM_TRUE) {
      {
        by_11 = ((NF64)(by_11 * 2.0));
        size_2 = ((NI64)(size_2 - IL64(1)));}
      if (!(by_11 < 1.0)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  (*power_1) = ((NI64)((*power_1) + ((NI64)(size_2 * (*s_3).rows_0))));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121((&f_2));
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_13));
  exc_0_sysvq0asl = X60QexitExc_119;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm det_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_20){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_33;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1056 = (&(*(&result_33)).fld_1);
        {
          (*destX60Qh_1056) = NIM_NIL;
          returnLabelX60Qh_1057: ;}}
      returnLabelX60Qh_1055: ;}}
  result_33.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 s_25 = stackOf_0_deceqey121(x_20, (string_0_sysvq0asl){
    .bytes_0 = 1952801795ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (s_25.fld_0) {
    result_33.fld_0 = s_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Stack_0_deceqey121* destX60Qh_1060 = (&(*(&s_25)).fld_1);
          {
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1062 = (*destX60Qh_1060).lead_0;
              {
                if  ((!(sX60Qh_1062.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1063 = IL64(0);
                    XC2QXB4QlxX60Qh_1064: ;
                    NB8 fencedX60Qh_1065;
                    {
                      {
                        fencedX60Qh_1065 = NIM_FALSE;
                        returnLabelX60Qh_1068: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1062.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1065);}}
                ;
                returnLabelX60Qh_1066: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1060).v_0));
            returnLabelX60Qh_1061: ;}}
        returnLabelX60Qh_1059: ;}}
    exc_0_sysvq0asl = X60QexitExc_120;
    return result_33;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_200;
  {
    {
      X60Qx_200 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1074: ;}}
  Values_0_val65rcmq1 ds_0 = part_0_deceqey121((&s_25.fld_1), s_25.fld_1.dtype_0, X60Qx_200);
  NI64 k_18 = IL64(0);
  if  (k_18 < s_25.fld_1.count_0) {
    while  (NIM_TRUE) {
      {
        NF64 re_1 = 0.0;
        NF64 im_1 = 0.0;
        NI64 power_2 = IL64(0);
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = determinantAt_0_deceqey121((&s_25.fld_1), k_18, (&re_1), (&im_1), (&power_2));
        if  (X60QcanRaise_0) {
          result_33.fld_0 = X60QcanRaise_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ds_0));
          {
            {
              if  ((!(X60Qx_200.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1083 = IL64(0);
                  XC2QXB4QlxX60Qh_1084: ;
                  NB8 fencedX60Qh_1085;
                  {
                    {
                      fencedX60Qh_1085 = NIM_FALSE;
                      returnLabelX60Qh_1088: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_200.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1085);}}
              ;
              returnLabelX60Qh_1086: ;}}
          {
            {
              {
                Stack_0_deceqey121* destX60Qh_1091 = (&(*(&s_25)).fld_1);
                {
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_1093 = (*destX60Qh_1091).lead_0;
                    {
                      if  ((!(sX60Qh_1093.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_1094 = IL64(0);
                          XC2QXB4QlxX60Qh_1095: ;
                          NB8 fencedX60Qh_1096;
                          {
                            {
                              fencedX60Qh_1096 = NIM_FALSE;
                              returnLabelX60Qh_1099: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1093.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_1096);}}
                      ;
                      returnLabelX60Qh_1097: ;}}
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1091).v_0));
                  returnLabelX60Qh_1092: ;}}
              returnLabelX60Qh_1090: ;}}
          exc_0_sysvq0asl = X60QexitExc_121;
          return result_33;}
        ;
        NF64 X60Qx_201 = timesTwo_0_deceqey121(re_1, power_2);
        {
          seq_0_Izimvvd1_ans73xenm* sX60Qh_1100 = (&ds_0.f_0);
          {
            NB8 fencedX60Qh_1102;
            {
              {
                fencedX60Qh_1102 = NIM_FALSE;
                returnLabelX60Qh_1111: ;}}
            NI64 LX60Qh_1103 = (*sX60Qh_1100).len_0;
            {
              NI64 X60QxX60Qh_1104;
              {
                seq_0_Izimvvd1_ans73xenm sX60Qh_1112 = (*sX60Qh_1100);
                {
                  if  ((!(sX60Qh_1112.data_0 == NIM_NIL))) {
                    {
                      NI64 X60QxX60Qh_1115 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1112.data_0)));
                      X60QxX60Qh_1104 = X60QxX60Qh_1115;}}
                  else {
                    {
                      X60QxX60Qh_1104 = IL64(0);}}
                  ;
                  returnLabelX60Qh_1116: ;}}
              if  ((!(X60QxX60Qh_1104 < ((NI64)(((NI64)(LX60Qh_1103 * sizeof(NF64))) + sizeof(NF64)))))) {
                goto X60QLX60Qh_1106;}
              ;
              {
                NB8 X60QxX60Qh_1105;
                {
                  {
                    NI64 X60QxX60Qh_1120;
                    {
                      seq_0_Izimvvd1_ans73xenm sX60Qh_1127 = (*sX60Qh_1100);
                      {
                        if  ((!(sX60Qh_1127.data_0 == NIM_NIL))) {
                          {
                            NI64 X60QxX60Qh_1130 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1127.data_0)));
                            X60QxX60Qh_1120 = X60QxX60Qh_1130;}}
                        else {
                          {
                            X60QxX60Qh_1120 = IL64(0);}}
                        ;
                        returnLabelX60Qh_1131: ;}}
                    NI64 oldCapX60Qh_1121 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1120, sizeof(NF64)));
                    NI64 newCapX60Qh_1122 = recalcCap_0_sysvq0asl(oldCapX60Qh_1121, IL64(1));
                    NI64 memSizeX60Qh_1123;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_1134;
                        LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1122, sizeof(NF64), &X60QconstRefTempX60Qh_1134);
                        memSizeX60Qh_1123 = X60QconstRefTempX60Qh_1134;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_1136;}
                        ;
                        XC2QXB4QczX60Qh_1135: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1122))) {
                          goto XC2QXB4QceX60Qh_1137;}
                        ;
                        XC2QXB4QctX60Qh_1136: ;
                        {
                          memSizeX60Qh_1123 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_1137: ;
                        returnLabelX60Qh_1138: ;}}
                    void* X60QxX60Qh_1124 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_1100).data_0)), memSizeX60Qh_1123);
                    NF64* pX60Qh_1125 = ((NF64*)X60QxX60Qh_1124);
                    if  (pX60Qh_1125 == NIM_NIL) {
                      oomHandler_0_sysvq0asl(memSizeX60Qh_1123);
                      X60QxX60Qh_1105 = NIM_FALSE;}
                    else {
                      (*sX60Qh_1100).data_0 = pX60Qh_1125;
                      X60QxX60Qh_1105 = NIM_TRUE;}
                    ;
                    returnLabelX60Qh_1126: ;}}
                if  (X60QxX60Qh_1105) {
                  goto X60QLX60Qh_1106;}
                ;}
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1102);}
            goto X60QLX60Qh_1108;
            X60QLX60Qh_1106: ;
            {
              (*sX60Qh_1100).data_0[LX60Qh_1103] = X60Qx_201;
              NI64* X60QdesugarX60Qh_1107 = (&(*sX60Qh_1100).len_0);
              (*X60QdesugarX60Qh_1107) = ((NI64)((*X60QdesugarX60Qh_1107) + IL64(1)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1102);}
            X60QLX60Qh_1108: ;
            returnLabelX60Qh_1109: ;}}
        if  (s_25.fld_1.w_0 == IL64(2)) {
          {
            NF64 X60Qx_202 = timesTwo_0_deceqey121(im_1, power_2);
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_1139 = (&ds_0.f_0);
              {
                NB8 fencedX60Qh_1141;
                {
                  {
                    fencedX60Qh_1141 = NIM_FALSE;
                    returnLabelX60Qh_1150: ;}}
                NI64 LX60Qh_1142 = (*sX60Qh_1139).len_0;
                {
                  NI64 X60QxX60Qh_1143;
                  {
                    seq_0_Izimvvd1_ans73xenm sX60Qh_1151 = (*sX60Qh_1139);
                    {
                      if  ((!(sX60Qh_1151.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_1154 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1151.data_0)));
                          X60QxX60Qh_1143 = X60QxX60Qh_1154;}}
                      else {
                        {
                          X60QxX60Qh_1143 = IL64(0);}}
                      ;
                      returnLabelX60Qh_1155: ;}}
                  if  ((!(X60QxX60Qh_1143 < ((NI64)(((NI64)(LX60Qh_1142 * sizeof(NF64))) + sizeof(NF64)))))) {
                    goto X60QLX60Qh_1145;}
                  ;
                  {
                    NB8 X60QxX60Qh_1144 = resize_0_I6dj6q7_con0ljxz8(sX60Qh_1139, IL64(1));
                    if  (X60QxX60Qh_1144) {
                      goto X60QLX60Qh_1145;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1141);}
                goto X60QLX60Qh_1147;
                X60QLX60Qh_1145: ;
                {
                  (*sX60Qh_1139).data_0[LX60Qh_1142] = X60Qx_202;
                  NI64* X60QdesugarX60Qh_1146 = (&(*sX60Qh_1139).len_0);
                  (*X60QdesugarX60Qh_1146) = ((NI64)((*X60QdesugarX60Qh_1146) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1141);}
                X60QLX60Qh_1147: ;
                returnLabelX60Qh_1148: ;}}}}
        ;
        k_18 = ((NI64)(k_18 + IL64(1)));}
      if (!(k_18 < s_25.fld_1.count_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&ds_0), s_25.fld_1.backend_0);
  if  (X60QcanRaise_1.fld_0) {
    result_33.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_1.fld_1);
        returnLabelX60Qh_1157: ;}}
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ds_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_200);
    {
      {
        eQdestroyQ_SX53tackX2e0X2edeceqey121_0_deceqey121((&(*(&s_25)).fld_1));
        returnLabelX60Qh_1159: ;}}
    exc_0_sysvq0asl = X60QexitExc_122;
    return result_33;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_53 = (&result_33.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((*X60Qlhs_53));
  (*X60Qlhs_53) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ds_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_200);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_25));
  exc_0_sysvq0asl = X60QexitExc_123;
  return result_33;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm slogdet_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_21){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm result_34;
  {
    {
      {
        X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_1162 = (&(*(&result_34)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1164 = (&(*destX60Qh_1162).fld_0);
            {
              (*destX60Qh_1164) = NIM_NIL;
              returnLabelX60Qh_1165: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1166 = (&(*destX60Qh_1162).fld_1);
            {
              (*destX60Qh_1166) = NIM_NIL;
              returnLabelX60Qh_1167: ;}}
          returnLabelX60Qh_1163: ;}}
      returnLabelX60Qh_1161: ;}}
  result_34.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 s_26 = stackOf_0_deceqey121(x_21, (string_0_sysvq0asl){
    .bytes_0 = 8387220276461204231ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (s_26.fld_0) {
    result_34.fld_0 = s_26.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Stack_0_deceqey121* destX60Qh_1170 = (&(*(&s_26)).fld_1);
          {
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1172 = (*destX60Qh_1170).lead_0;
              {
                if  ((!(sX60Qh_1172.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1173 = IL64(0);
                    XC2QXB4QlxX60Qh_1174: ;
                    NB8 fencedX60Qh_1175;
                    {
                      {
                        fencedX60Qh_1175 = NIM_FALSE;
                        returnLabelX60Qh_1178: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1172.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1175);}}
                ;
                returnLabelX60Qh_1176: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1170).v_0));
            returnLabelX60Qh_1171: ;}}
        returnLabelX60Qh_1169: ;}}
    exc_0_sysvq0asl = X60QexitExc_124;
    return result_34;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_203;
  {
    {
      X60Qx_203 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1184: ;}}
  Values_0_val65rcmq1 signs_0 = part_0_deceqey121((&s_26.fld_1), s_26.fld_1.dtype_0, X60Qx_203);
  DType_0_dtyez3dct1 X60Qx_204 = realDType_0_dtyez3dct1(s_26.fld_1.dtype_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_205;
  {
    {
      X60Qx_205 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1197: ;}}
  Values_0_val65rcmq1 logs_0 = part_0_deceqey121((&s_26.fld_1), X60Qx_204, X60Qx_205);
  NI64 k_19 = IL64(0);
  if  (k_19 < s_26.fld_1.count_0) {
    while  (NIM_TRUE) {
      {
        NF64 re_2 = 0.0;
        NF64 im_2 = 0.0;
        NI64 power_3 = IL64(0);
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = determinantAt_0_deceqey121((&s_26.fld_1), k_19, (&re_2), (&im_2), (&power_3));
        if  (X60QcanRaise_0) {
          result_34.fld_0 = X60QcanRaise_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&logs_0));
          {
            {
              if  ((!(X60Qx_205.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1206 = IL64(0);
                  XC2QXB4QlxX60Qh_1207: ;
                  NB8 fencedX60Qh_1208;
                  {
                    {
                      fencedX60Qh_1208 = NIM_FALSE;
                      returnLabelX60Qh_1211: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_205.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1208);}}
              ;
              returnLabelX60Qh_1209: ;}}
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&signs_0));
          {
            {
              if  ((!(X60Qx_203.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1213 = IL64(0);
                  XC2QXB4QlxX60Qh_1214: ;
                  NB8 fencedX60Qh_1215;
                  {
                    {
                      fencedX60Qh_1215 = NIM_FALSE;
                      returnLabelX60Qh_1218: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_203.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1215);}}
              ;
              returnLabelX60Qh_1216: ;}}
          {
            {
              {
                Stack_0_deceqey121* destX60Qh_1221 = (&(*(&s_26)).fld_1);
                {
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_1223 = (*destX60Qh_1221).lead_0;
                    {
                      if  ((!(sX60Qh_1223.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_1224 = IL64(0);
                          XC2QXB4QlxX60Qh_1225: ;
                          NB8 fencedX60Qh_1226;
                          {
                            {
                              fencedX60Qh_1226 = NIM_FALSE;
                              returnLabelX60Qh_1229: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1223.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_1226);}}
                      ;
                      returnLabelX60Qh_1227: ;}}
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1221).v_0));
                  returnLabelX60Qh_1222: ;}}
              returnLabelX60Qh_1220: ;}}
          exc_0_sysvq0asl = X60QexitExc_125;
          return result_34;}
        ;
        NF64 X60Qx_206;
        if  (s_26.fld_1.w_0 == IL64(1)) {
          {
            NF64 X60Qx_207 = abs_1_sysvq0asl(re_2);
            X60Qx_206 = X60Qx_207;}}
        else {
          {
            NF64 X60Qx_208 = __builtin_sqrt(((NF64)(((NF64)(re_2 * re_2)) + ((NF64)(im_2 * im_2)))));
            X60Qx_206 = X60Qx_208;}}
        ;
        NF64 size_3 = X60Qx_206;
        if  (size_3 == 0.0) {
          {
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_1230 = (&signs_0.f_0);
              {
                NB8 fencedX60Qh_1232;
                {
                  {
                    fencedX60Qh_1232 = NIM_FALSE;
                    returnLabelX60Qh_1241: ;}}
                NI64 LX60Qh_1233 = (*sX60Qh_1230).len_0;
                {
                  NI64 X60QxX60Qh_1234;
                  {
                    seq_0_Izimvvd1_ans73xenm sX60Qh_1242 = (*sX60Qh_1230);
                    {
                      if  ((!(sX60Qh_1242.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_1245 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1242.data_0)));
                          X60QxX60Qh_1234 = X60QxX60Qh_1245;}}
                      else {
                        {
                          X60QxX60Qh_1234 = IL64(0);}}
                      ;
                      returnLabelX60Qh_1246: ;}}
                  if  ((!(X60QxX60Qh_1234 < ((NI64)(((NI64)(LX60Qh_1233 * sizeof(NF64))) + sizeof(NF64)))))) {
                    goto X60QLX60Qh_1236;}
                  ;
                  {
                    NB8 X60QxX60Qh_1235;
                    {
                      {
                        NI64 X60QxX60Qh_1250;
                        {
                          seq_0_Izimvvd1_ans73xenm sX60Qh_1257 = (*sX60Qh_1230);
                          {
                            if  ((!(sX60Qh_1257.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_1260 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1257.data_0)));
                                X60QxX60Qh_1250 = X60QxX60Qh_1260;}}
                            else {
                              {
                                X60QxX60Qh_1250 = IL64(0);}}
                            ;
                            returnLabelX60Qh_1261: ;}}
                        NI64 oldCapX60Qh_1251 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1250, sizeof(NF64)));
                        NI64 newCapX60Qh_1252 = recalcCap_0_sysvq0asl(oldCapX60Qh_1251, IL64(1));
                        NI64 memSizeX60Qh_1253 = memSizeInBytes_0_I9xmoo4_ans73xenm(newCapX60Qh_1252);
                        void* X60QxX60Qh_1254 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_1230).data_0)), memSizeX60Qh_1253);
                        NF64* pX60Qh_1255 = ((NF64*)X60QxX60Qh_1254);
                        if  (pX60Qh_1255 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_1253);
                          X60QxX60Qh_1235 = NIM_FALSE;}
                        else {
                          (*sX60Qh_1230).data_0 = pX60Qh_1255;
                          X60QxX60Qh_1235 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_1256: ;}}
                    if  (X60QxX60Qh_1235) {
                      goto X60QLX60Qh_1236;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1232);}
                goto X60QLX60Qh_1238;
                X60QLX60Qh_1236: ;
                {
                  (*sX60Qh_1230).data_0[LX60Qh_1233] = 0.0;
                  NI64* X60QdesugarX60Qh_1237 = (&(*sX60Qh_1230).len_0);
                  (*X60QdesugarX60Qh_1237) = ((NI64)((*X60QdesugarX60Qh_1237) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1232);}
                X60QLX60Qh_1238: ;
                returnLabelX60Qh_1239: ;}}
            if  (s_26.fld_1.w_0 == IL64(2)) {
              {
                add_0_Irfqsxp_con0ljxz8((&signs_0.f_0), 0.0);}}
            ;
            add_0_Irfqsxp_con0ljxz8((&logs_0.f_0), ((NF64)- INF));}}
        else {
          {
            add_0_Irfqsxp_con0ljxz8((&signs_0.f_0), ((NF64)(re_2 / size_3)));
            if  (s_26.fld_1.w_0 == IL64(2)) {
              {
                add_0_Irfqsxp_con0ljxz8((&signs_0.f_0), ((NF64)(im_2 / size_3)));}}
            ;
            NF64 X60Qx_209 = ln_1_exphgqim9(size_3);
            add_0_Irfqsxp_con0ljxz8((&logs_0.f_0), ((NF64)(X60Qx_209 + ((NF64)(((NF64)power_3) * 0.6931471805599453)))));}}
        ;
        k_19 = ((NI64)(k_19 + IL64(1)));}
      if (!(k_19 < s_26.fld_1.count_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_210 = asarray_0_bachjlq201((&signs_0), s_26.fld_1.backend_0);
  if  (X60Qx_210.fld_0) {
    result_34.fld_0 = X60Qx_210.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_210.fld_1);
        returnLabelX60Qh_1263: ;}}
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&logs_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_205);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&signs_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_203);
    {
      {
        eQdestroyQ_SX53tackX2e0X2edeceqey121_0_deceqey121((&(*(&s_26)).fld_1));
        returnLabelX60Qh_1265: ;}}
    exc_0_sysvq0asl = X60QexitExc_126;
    return result_34;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_211 = asarray_0_bachjlq201((&logs_0), s_26.fld_1.backend_0);
  if  (X60Qx_211.fld_0) {
    result_34.fld_0 = X60Qx_211.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_211.fld_1);
        returnLabelX60Qh_1267: ;}}
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_210);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&logs_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_205);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&signs_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_203);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_26));
    exc_0_sysvq0asl = X60QexitExc_127;
    return result_34;}
  ;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* X60Qlhs_54 = (&result_34.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_55 = X60Qx_210.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_210.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_56 = X60Qx_211.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60Qx_211.fld_1));
  eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_deceqey121((*X60Qlhs_54));
  (*X60Qlhs_54) = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
    .fld_0 = X60Qtmp_55, .fld_1 = X60Qtmp_56}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_211);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qx_210);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&logs_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_205);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&signs_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_203);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_26));
  exc_0_sysvq0asl = X60QexitExc_128;
  return result_34;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cholesky_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_22, NB8 upper_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_35;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1270 = (&(*(&result_35)).fld_1);
        {
          (*destX60Qh_1270) = NIM_NIL;
          returnLabelX60Qh_1271: ;}}
      returnLabelX60Qh_1269: ;}}
  result_35.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121 s_27 = stackOf_0_deceqey121(x_22, (string_0_sysvq0asl){
    .bytes_0 = 7742643700780000254ull, .more_0 = (&strlit_0_I7174888996564582005_deceqey121)}
  , NIM_TRUE);
  if  (s_27.fld_0) {
    result_35.fld_0 = s_27.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Stack_0_deceqey121* destX60Qh_1274 = (&(*(&s_27)).fld_1);
          {
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1276 = (*destX60Qh_1274).lead_0;
              {
                if  ((!(sX60Qh_1276.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1277 = IL64(0);
                    XC2QXB4QlxX60Qh_1278: ;
                    NB8 fencedX60Qh_1279;
                    {
                      {
                        fencedX60Qh_1279 = NIM_FALSE;
                        returnLabelX60Qh_1282: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1276.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1279);}}
                ;
                returnLabelX60Qh_1280: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1274).v_0));
            returnLabelX60Qh_1275: ;}}
        returnLabelX60Qh_1273: ;}}
    exc_0_sysvq0asl = X60QexitExc_129;
    return result_35;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_212 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      s_27.fld_1.rows_0, s_27.fld_1.rows_0}}
  );
  Values_0_val65rcmq1 ls_0 = part_0_deceqey121((&s_27.fld_1), s_27.fld_1.dtype_0, X60Qx_212);
  NI64 k_20 = IL64(0);
  if  (k_20 < s_27.fld_1.count_0) {
    while  (NIM_TRUE) {
      {
        NF64 by_12 = 1.0;
        Grid_0_fac3w2uql a_14 = tableAt_0_deceqey121((&s_27.fld_1), k_20, (&by_12));
        if  (upper_2) {
          {
            Grid_0_fac3w2uql X60Qlhs_57 = turnedOver_0_fac3w2uql((&a_14), NIM_TRUE);
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_14));
            a_14 = X60Qlhs_57;}}
        ;
        NF64 X60Qx_213 = __builtin_sqrt(by_12);
        NF64 X60Qx_214 = __builtin_sqrt(by_12);
        if  ((!(((NF64)(X60Qx_213 * X60Qx_214)) == by_12))) {
          {
            by_12 = ((NF64)(by_12 * 2.0));
            openArray_0_I8jqt5c1_ask5c81m5 X60Qx_215;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_1283 = (&a_14.at_0);
              {
                NF64* X60QxX60Qh_1285;
                {
                  {
                    X60QxX60Qh_1285 = (*sX60Qh_1283).data_0;
                    returnLabelX60Qh_1289: ;}}
                X60Qx_215 = (openArray_0_I8jqt5c1_ask5c81m5){
                  .a_0 = X60QxX60Qh_1285, .len_0 = (*sX60Qh_1283).len_0}
                ;
                returnLabelX60Qh_1286: ;}}
            {
              openArray_0_I8jqt5c1_ask5c81m5 X60Qlf_15 = X60Qx_215;
              NI64 X60Qii_20 = IL64(0);
              NI64 X60Qii_21;
              {
                {
                  X60Qii_21 = X60Qlf_15.len_0;
                  returnLabelX60Qh_1292: ;}}
              if  (X60Qii_20 < X60Qii_21) {
                while  (NIM_TRUE) {
                  {
                    NF64* X60Qii_22;
                    {
                      {
                        X60Qii_22 = (&X60Qlf_15.a_0[X60Qii_20]);
                        returnLabelX60Qh_1296: ;}}
                    {
                      (*X60Qii_22) = ((NF64)((*X60Qii_22) * 0.5));}
                    X60Qii_20 = ((NI64)(X60Qii_20 + IL64(1)));}
                  {
                    {
                      X60Qii_21 = X60Qlf_15.len_0;
                      returnLabelX60Qh_1299: ;}}
                  if (!(X60Qii_20 < X60Qii_21)) break;}}
              ;
              X60Qii_23: ;}
            XC2QXB4Qlx_3: ;}}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_216 = halved_0_sys7isl8i1((&a_14));
        if  (X60Qx_216.fld_0) {
          result_35.fld_0 = X60Qx_216.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_14));
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ls_0));
          {
            {
              if  ((!(X60Qx_212.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1301 = IL64(0);
                  XC2QXB4QlxX60Qh_1302: ;
                  NB8 fencedX60Qh_1303;
                  {
                    {
                      fencedX60Qh_1303 = NIM_FALSE;
                      returnLabelX60Qh_1306: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_212.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1303);}}
              ;
              returnLabelX60Qh_1304: ;}}
          {
            {
              {
                Stack_0_deceqey121* destX60Qh_1309 = (&(*(&s_27)).fld_1);
                {
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_1311 = (*destX60Qh_1309).lead_0;
                    {
                      if  ((!(sX60Qh_1311.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_1312 = IL64(0);
                          XC2QXB4QlxX60Qh_1313: ;
                          NB8 fencedX60Qh_1314;
                          {
                            {
                              fencedX60Qh_1314 = NIM_FALSE;
                              returnLabelX60Qh_1317: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1311.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_1314);}}
                      ;
                      returnLabelX60Qh_1315: ;}}
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1309).v_0));
                  returnLabelX60Qh_1310: ;}}
              returnLabelX60Qh_1308: ;}}
          exc_0_sysvq0asl = X60QexitExc_130;
          return result_35;}
        ;
        if  ((!X60Qx_216.fld_1)) {
          {
            string_0_sysvq0asl which_2 = (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            ;
            if  (IL64(1) < s_27.fld_1.count_0) {
              {
                string_0_sysvq0asl X60Qx_217;
                {
                  {
                    nimStrWasMoved((&X60Qx_217));
                    X60Qx_217 = (string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    ;
                    addInt_0_sysvq0asl((&X60Qx_217), k_20);
                    returnLabelX60Qh_1320: ;}}
                string_0_sysvq0asl X60Qx_218 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 7308324466015609086ull, .more_0 = (&strlit_0_I5066020555306124029_deceqey121)}
                , X60Qx_217);
                which_2 = ampQ_3_sysvq0asl(X60Qx_218, (string_0_sysvq0asl){
                  .bytes_0 = 7307218077914964222ull, .more_0 = (&strlit_0_I17734109627500050848_deceqey121)}
                );
                nimStrDestroy(X60Qx_218);
                nimStrDestroy(X60Qx_217);}}
            ;
            NI64 X60Qx_219 = len_4_sysvq0asl(which_2);
            string_0_sysvq0asl X60Qdc_14 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_219 + IL64(78))));
            add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
              .bytes_0 = 7742643700780000254ull, .more_0 = (&strlit_0_I10672613939922940638_deceqey121)}
            );
            add_2_sysvq0asl((&X60Qdc_14), which_2);
            add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
              .bytes_0 = 7018895703608933118ull, .more_0 = (&strlit_0_I15387255294570872455_deceqey121)}
            );
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_14);
            if  (X60QcanRaise_0) {
              result_35.fld_0 = X60QcanRaise_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              nimStrDestroy(X60Qdc_14);
              nimStrDestroy(which_2);
              eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_14));
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ls_0));
              {
                {
                  if  ((!(X60Qx_212.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_1322 = IL64(0);
                      XC2QXB4QlxX60Qh_1323: ;
                      NB8 fencedX60Qh_1324;
                      {
                        {
                          fencedX60Qh_1324 = NIM_FALSE;
                          returnLabelX60Qh_1327: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)X60Qx_212.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_1324);}}
                  ;
                  returnLabelX60Qh_1325: ;}}
              {
                {
                  {
                    Stack_0_deceqey121* destX60Qh_1330 = (&(*(&s_27)).fld_1);
                    {
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_1332 = (*destX60Qh_1330).lead_0;
                        {
                          if  ((!(sX60Qh_1332.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_1333 = IL64(0);
                              XC2QXB4QlxX60Qh_1334: ;
                              NB8 fencedX60Qh_1335;
                              {
                                {
                                  fencedX60Qh_1335 = NIM_FALSE;
                                  returnLabelX60Qh_1338: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1332.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_1335);}}
                          ;
                          returnLabelX60Qh_1336: ;}}
                      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1330).v_0));
                      returnLabelX60Qh_1331: ;}}
                  returnLabelX60Qh_1329: ;}}
              exc_0_sysvq0asl = X60QexitExc_131;
              return result_35;}
            ;
            nimStrDestroy(X60Qdc_14);
            nimStrDestroy(which_2);}}
        ;
        if  (upper_2) {
          {
            Grid_0_fac3w2uql X60Qlhs_58 = turnedOver_0_fac3w2uql((&a_14), NIM_TRUE);
            eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_14));
            a_14 = X60Qlhs_58;}}
        ;
        NF64 X60Qx_220 = __builtin_sqrt(by_12);
        {
          {
            openArray_0_I8jqt5c1_ask5c81m5 X60QxX60Qh_1342;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_1349 = (&(*(&a_14)).at_0);
              {
                NF64* X60QxX60Qh_1351;
                {
                  {
                    X60QxX60Qh_1351 = (*sX60Qh_1349).data_0;
                    returnLabelX60Qh_1355: ;}}
                X60QxX60Qh_1342 = (openArray_0_I8jqt5c1_ask5c81m5){
                  .a_0 = X60QxX60Qh_1351, .len_0 = (*sX60Qh_1349).len_0}
                ;
                returnLabelX60Qh_1352: ;}}
            {
              NI64 X60QiiX60Qh_1343 = IL64(0);
              NI64 X60QiiX60Qh_1344;
              {
                {
                  X60QiiX60Qh_1344 = X60QxX60Qh_1342.len_0;
                  returnLabelX60Qh_1358: ;}}
              if  (X60QiiX60Qh_1343 < X60QiiX60Qh_1344) {
                while  (NIM_TRUE) {
                  {
                    NF64* X60QiiX60Qh_1345;
                    {
                      {
                        X60QiiX60Qh_1345 = (&X60QxX60Qh_1342.a_0[X60QiiX60Qh_1343]);
                        returnLabelX60Qh_1362: ;}}
                    {
                      {
                        seq_0_Izimvvd1_ans73xenm* sX60Qh_1363 = (&(*(&ls_0)).f_0);
                        NF64 elemX60Qh_1364 = ((NF64)((*X60QiiX60Qh_1345) * X60Qx_220));
                        {
                          NB8 fencedX60Qh_1365;
                          {
                            {
                              fencedX60Qh_1365 = NIM_FALSE;
                              returnLabelX60Qh_1374: ;}}
                          NI64 LX60Qh_1366 = (*sX60Qh_1363).len_0;
                          {
                            NI64 X60QxX60Qh_1367;
                            {
                              seq_0_Izimvvd1_ans73xenm sX60Qh_1375 = (*sX60Qh_1363);
                              {
                                if  ((!(sX60Qh_1375.data_0 == NIM_NIL))) {
                                  {
                                    NI64 X60QxX60Qh_1378 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1375.data_0)));
                                    X60QxX60Qh_1367 = X60QxX60Qh_1378;}}
                                else {
                                  {
                                    X60QxX60Qh_1367 = IL64(0);}}
                                ;
                                returnLabelX60Qh_1379: ;}}
                            if  ((!(X60QxX60Qh_1367 < ((NI64)(((NI64)(LX60Qh_1366 * sizeof(NF64))) + sizeof(NF64)))))) {
                              goto X60QLX60Qh_1369;}
                            ;
                            {
                              NB8 X60QxX60Qh_1368;
                              {
                                {
                                  NI64 X60QxX60Qh_1383 = capInBytes_0_Ip5tpl61_ans73xenm((*sX60Qh_1363));
                                  NI64 oldCapX60Qh_1384 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1383, sizeof(NF64)));
                                  NI64 newCapX60Qh_1385 = recalcCap_0_sysvq0asl(oldCapX60Qh_1384, IL64(1));
                                  NI64 memSizeX60Qh_1386 = memSizeInBytes_0_I9xmoo4_ans73xenm(newCapX60Qh_1385);
                                  void* X60QxX60Qh_1387 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_1363).data_0)), memSizeX60Qh_1386);
                                  NF64* pX60Qh_1388 = ((NF64*)X60QxX60Qh_1387);
                                  if  (pX60Qh_1388 == NIM_NIL) {
                                    oomHandler_0_sysvq0asl(memSizeX60Qh_1386);
                                    X60QxX60Qh_1368 = NIM_FALSE;}
                                  else {
                                    (*sX60Qh_1363).data_0 = pX60Qh_1388;
                                    X60QxX60Qh_1368 = NIM_TRUE;}
                                  ;
                                  returnLabelX60Qh_1389: ;}}
                              if  (X60QxX60Qh_1368) {
                                goto X60QLX60Qh_1369;}
                              ;}
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_1365);}
                          goto X60QLX60Qh_1371;
                          X60QLX60Qh_1369: ;
                          {
                            (*sX60Qh_1363).data_0[LX60Qh_1366] = elemX60Qh_1364;
                            NI64* X60QdesugarX60Qh_1370 = (&(*sX60Qh_1363).len_0);
                            (*X60QdesugarX60Qh_1370) = ((NI64)((*X60QdesugarX60Qh_1370) + IL64(1)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_1365);}
                          X60QLX60Qh_1371: ;
                          returnLabelX60Qh_1372: ;}}}
                    X60QiiX60Qh_1343 = ((NI64)(X60QiiX60Qh_1343 + IL64(1)));}
                  {
                    {
                      X60QiiX60Qh_1344 = X60QxX60Qh_1342.len_0;
                      returnLabelX60Qh_1392: ;}}
                  if (!(X60QiiX60Qh_1343 < X60QiiX60Qh_1344)) break;}}
              ;
              X60QiiX60Qh_1346: ;}
            XC2QXB4QlxX60Qh_1347: ;
            returnLabelX60Qh_1348: ;}}
        k_20 = ((NI64)(k_20 + IL64(1)));
        eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&a_14));}
      if (!(k_20 < s_27.fld_1.count_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&ls_0), s_27.fld_1.backend_0);
  if  (X60QcanRaise_1.fld_0) {
    result_35.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_1.fld_1);
        returnLabelX60Qh_1394: ;}}
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ls_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_212);
    {
      {
        {
          Stack_0_deceqey121* destX60Qh_1397 = (&(*(&s_27)).fld_1);
          {
            eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_1397).lead_0);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1397).v_0));
            returnLabelX60Qh_1398: ;}}
        returnLabelX60Qh_1396: ;}}
    exc_0_sysvq0asl = X60QexitExc_132;
    return result_35;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_59 = (&result_35.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((*X60Qlhs_59));
  (*X60Qlhs_59) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60QcanRaise_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&ls_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_212);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121((&s_27));
  exc_0_sysvq0asl = X60QexitExc_133;
  return result_35;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_deceqey121(NI64 sizeX60Qb_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_40;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_40 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_1401;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_4, sizeof(NI64), &X60QconstRefTempX60Qh_1401);
        memSize_0 = X60QconstRefTempX60Qh_1401;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1403;}
        ;
        XC2QXB4QczX60Qh_1402: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_4))) {
          goto XC2QXB4QceX60Qh_1404;}
        ;
        XC2QXB4QctX60Qh_1403: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1404: ;
        returnLabelX60Qh_1405: ;}}
    void* X60Qx_221 = alloc_1_sysvq0asl(memSize_0);
    result_40 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = ((NI64*)X60Qx_221)}
    ;
    if  ((!(result_40.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_222 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_40.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_40;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_deceqey121(seq_0_Iotb7mc_alg6wab0a* sX60Qb_29, NI64 iX60Qb_6){
  NI64* result_41;
  result_41 = (&(*sX60Qb_29).data_0[iX60Qb_6]);
  return result_41;}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_deceqey121(NI64 sizeX60Qb_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_54;
  if  (sizeX60Qb_6 == IL64(0)) {
    result_54 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_6, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_1497;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_6, sizeof(NF64), &X60QconstRefTempX60Qh_1497);
        memSize_1 = X60QconstRefTempX60Qh_1497;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1499;}
        ;
        XC2QXB4QczX60Qh_1498: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_6))) {
          goto XC2QXB4QceX60Qh_1500;}
        ;
        XC2QXB4QctX60Qh_1499: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1500: ;
        returnLabelX60Qh_1501: ;}}
    void* X60Qx_237 = alloc_1_sysvq0asl(memSize_1);
    result_54 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_6, .data_0 = ((NF64*)X60Qx_237)}
    ;
    if  ((!(result_54.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_238 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_54.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_54;}
seq_0_Iotb7mc_alg6wab0a getQ_17_Ikyizcz_deceqey121(seq_0_Iotb7mc_alg6wab0a s_41, HSlice_0_I6e0t4q1_ans73xenm x_36){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_58;
  NI64 a_23 = max_3_sysvq0asl(x_36.a_0, IL64(0));
  NI64 b_4 = min_3_sysvq0asl(x_36.b_0, ((NI64)(s_41.len_0 - IL64(1))));
  NI64 X60Qx_239;
  if  (a_23 <= b_4) {
    X60Qx_239 = ((NI64)(((NI64)(b_4 - a_23)) + IL64(1)));}
  else {
    X60Qx_239 = IL64(0);}
  ;
  NI64 n_7 = X60Qx_239;
  {
    {
      if  (n_7 == IL64(0)) {
        result_58 = (seq_0_Iotb7mc_alg6wab0a){
          .len_0 = n_7, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_1517;
        {
          {
            NI64 X60QconstRefTempX60Qh_1523;
            LENGC_OVF_ = __builtin_mul_overflow(n_7, sizeof(NI64), &X60QconstRefTempX60Qh_1523);
            memSizeX60Qh_1517 = X60QconstRefTempX60Qh_1523;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_1525;}
            ;
            XC2QXB4QczX60Qh_1524: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < n_7))) {
              goto XC2QXB4QceX60Qh_1526;}
            ;
            XC2QXB4QctX60Qh_1525: ;
            {
              memSizeX60Qh_1517 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_1526: ;
            returnLabelX60Qh_1527: ;}}
        void* X60QxX60Qh_1518 = alloc_1_sysvq0asl(memSizeX60Qh_1517);
        result_58 = (seq_0_Iotb7mc_alg6wab0a){
          .len_0 = n_7, .data_0 = ((NI64*)X60QxX60Qh_1518)}
        ;
        if  ((!(result_58.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_1519 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_58.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_1517);}
        ;}
      ;
      returnLabelX60Qh_1520: ;}}
  NI64 i_13 = IL64(0);
  if  (i_13 < result_58.len_0) {
    while  (NIM_TRUE) {
      NI64* X60Qx_240;
      {
        {
          X60Qx_240 = result_58.data_0;
          returnLabelX60Qh_1530: ;}}
      NI64* X60Qx_241;
      {
        {
          X60Qx_241 = s_41.data_0;
          returnLabelX60Qh_1533: ;}}
      X60Qx_240[i_13] = X60Qx_241[((NI64)(a_23 + i_13))];
      i_13 = ((NI64)(i_13 + IL64(1)));
      if (!(i_13 < result_58.len_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_58;}
static inline NF64* rowOf_0_Iorj5i8_deceqey121(seq_0_Izimvvd1_ans73xenm s_43){
  NF64* result_59;
  NF64* X60Qx_242;
  NI64 X60Qx_243;
  {
    {
      X60Qx_243 = s_43.len_0;
      returnLabelX60Qh_1540: ;}}
  if  (X60Qx_243 == IL64(0)) {
    {
      X60Qx_242 = ((NF64*)((NI64)IL64(8)));}}
  else {
    {
      NF64* X60Qx_244;
      {
        {
          X60Qx_244 = (&(*(&s_43)).data_0[IL64(0)]);
          returnLabelX60Qh_1544: ;}}
      X60Qx_242 = ((NF64*)(&(*X60Qx_244)));}}
  ;
  result_59 = X60Qx_242;
  return result_59;}
static inline NF64* getQ_11_In0lw1jX60Qbody_0_deceqey121(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_37, NI64 idxX60Qb_2){
  NF64* result_69;
  result_69 = (&xX60Qb_37.a_0[idxX60Qb_2]);
  return result_69;}
static inline NF64* getQ_11_In0lw1j_deceqey121(openArray_0_I8jqt5c1_ask5c81m5 x_37, NI64 idx_2){
  if  ((!(IL64(0) <= idx_2))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I1217903439175288556_ans73xenm)}
    );}
  ;
  if  ((!(idx_2 < x_37.len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I15481615969907068260_ans73xenm)}
    );}
  ;
  NF64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&x_37.a_0[idx_2]);
      returnLabelX60Qh_1567: ;}}
  return resultX60Qwres_0;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_deceqey121(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_38, NI64 idxX60Qb_3){
  NI64* result_74;
  result_74 = (&xX60Qb_38.a_0[idxX60Qb_3]);
  return result_74;}
void eQdestroyQ_SX53tackX2e0X2edeceqey121_0_deceqey121(Stack_0_deceqey121* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1624 = (*dest_0).lead_0;
    {
      if  ((!(sX60Qh_1624.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1625 = IL64(0);
          XC2QXB4QlxX60Qh_1626: ;
          NB8 fencedX60Qh_1627;
          {
            {
              fencedX60Qh_1627 = NIM_FALSE;
              returnLabelX60Qh_1630: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1624.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1627);}}
      ;
      returnLabelX60Qh_1628: ;}}
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).v_0));}
void eQwasmovedQ_SX53tackX2e0X2edeceqey121_0_deceqey121(Stack_0_deceqey121* dest_0){
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).v_0));
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1631 = (&(*dest_0).lead_0);
    {
      (*sX60Qh_1631).len_0 = IL64(0);
      (*sX60Qh_1631).data_0 = NIM_NIL;
      returnLabelX60Qh_1632: ;}}}
void eQdestroyQ_SX53idesX2e0X2edeceqey121_0_deceqey121(Sides_0_deceqey121* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1672 = (*dest_0).last_0;
    {
      if  ((!(sX60Qh_1672.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1673 = IL64(0);
          XC2QXB4QlxX60Qh_1674: ;
          NB8 fencedX60Qh_1675;
          {
            {
              fencedX60Qh_1675 = NIM_FALSE;
              returnLabelX60Qh_1678: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1672.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1675);}}
      ;
      returnLabelX60Qh_1676: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1679 = (*dest_0).sides_0;
    {
      if  ((!(sX60Qh_1679.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1680 = IL64(0);
          XC2QXB4QlxX60Qh_1681: ;
          NB8 fencedX60Qh_1682;
          {
            {
              fencedX60Qh_1682 = NIM_FALSE;
              returnLabelX60Qh_1685: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1679.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1682);}}
      ;
      returnLabelX60Qh_1683: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1686 = (*dest_0).tables_0;
    {
      if  ((!(sX60Qh_1686.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1687 = IL64(0);
          XC2QXB4QlxX60Qh_1688: ;
          NB8 fencedX60Qh_1689;
          {
            {
              fencedX60Qh_1689 = NIM_FALSE;
              returnLabelX60Qh_1692: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1686.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1689);}}
      ;
      returnLabelX60Qh_1690: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1693 = (*dest_0).lead_0;
    {
      if  ((!(sX60Qh_1693.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1694 = IL64(0);
          XC2QXB4QlxX60Qh_1695: ;
          NB8 fencedX60Qh_1696;
          {
            {
              fencedX60Qh_1696 = NIM_FALSE;
              returnLabelX60Qh_1699: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1693.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1696);}}
      ;
      returnLabelX60Qh_1697: ;}}
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).b_0));
  {
    Stack_0_deceqey121* destX60Qh_1700 = (&(*dest_0).s_0);
    {
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_1702 = (*destX60Qh_1700).lead_0;
        {
          if  ((!(sX60Qh_1702.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1703 = IL64(0);
              XC2QXB4QlxX60Qh_1704: ;
              NB8 fencedX60Qh_1705;
              {
                {
                  fencedX60Qh_1705 = NIM_FALSE;
                  returnLabelX60Qh_1708: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1702.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1705);}}
          ;
          returnLabelX60Qh_1706: ;}}
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1700).v_0));
      returnLabelX60Qh_1701: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121* dest_0){
  {
    Stack_0_deceqey121* destX60Qh_1905 = (&(*dest_0).fld_1);
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1905).v_0));
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_1907 = (&(*destX60Qh_1905).lead_0);
        {
          (*sX60Qh_1907).len_0 = IL64(0);
          (*sX60Qh_1907).data_0 = NIM_NIL;
          returnLabelX60Qh_1908: ;}}
      returnLabelX60Qh_1906: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1909 = dest_0.fld_1;
    {
      if  (destX60Qh_1909) {
        NB8 X60QxX60Qh_1910 = arcDec_0_sysvq0asl((&(*destX60Qh_1909).r_00));
        if  (X60QxX60Qh_1910) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1909).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1909);}
        ;}
      ;
      returnLabelX60Qh_1911: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_1912 = (&(*dest_0).fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1914 = (&(*destX60Qh_1912).fld_0);
        {
          (*destX60Qh_1914) = NIM_NIL;
          returnLabelX60Qh_1915: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1916 = (&(*destX60Qh_1912).fld_1);
        {
          (*destX60Qh_1916) = NIM_NIL;
          returnLabelX60Qh_1917: ;}}
      returnLabelX60Qh_1913: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tackX2e0X2edeceqey121_deceqey121* dest_0){
  {
    Stack_0_deceqey121* destX60Qh_1918 = (&(*dest_0).fld_1);
    {
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_1920 = (*destX60Qh_1918).lead_0;
        {
          if  ((!(sX60Qh_1920.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1921 = IL64(0);
              XC2QXB4QlxX60Qh_1922: ;
              NB8 fencedX60Qh_1923;
              {
                {
                  fencedX60Qh_1923 = NIM_FALSE;
                  returnLabelX60Qh_1926: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1920.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1923);}}
          ;
          returnLabelX60Qh_1924: ;}}
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1918).v_0));
      returnLabelX60Qh_1919: ;}}}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_deceqey121(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1927 = dest_0.fld_0;
    {
      if  (destX60Qh_1927) {
        NB8 X60QxX60Qh_1928 = arcDec_0_sysvq0asl((&(*destX60Qh_1927).r_00));
        if  (X60QxX60Qh_1928) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1927).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1927);}
        ;}
      ;
      returnLabelX60Qh_1929: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1930 = dest_0.fld_1;
    {
      if  (destX60Qh_1930) {
        NB8 X60QxX60Qh_1931 = arcDec_0_sysvq0asl((&(*destX60Qh_1930).r_00));
        if  (X60QxX60Qh_1931) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1930).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1930);}
        ;}
      ;
      returnLabelX60Qh_1932: ;}}}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1945 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_1945) = NIM_NIL;
      returnLabelX60Qh_1946: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121* destX60Qh_1947 = (&(*dest_0).fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1949 = (&(*destX60Qh_1947).fld_0);
        {
          (*destX60Qh_1949) = NIM_NIL;
          returnLabelX60Qh_1950: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1951 = (&(*destX60Qh_1947).fld_1);
        {
          (*destX60Qh_1951) = NIM_NIL;
          returnLabelX60Qh_1952: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1953 = (&(*destX60Qh_1947).fld_2);
        {
          (*destX60Qh_1953) = NIM_NIL;
          returnLabelX60Qh_1954: ;}}
      returnLabelX60Qh_1948: ;}}}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_deceqey121(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1955 = dest_0.fld_0;
    {
      if  (destX60Qh_1955) {
        NB8 X60QxX60Qh_1956 = arcDec_0_sysvq0asl((&(*destX60Qh_1955).r_00));
        if  (X60QxX60Qh_1956) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1955).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1955);}
        ;}
      ;
      returnLabelX60Qh_1957: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1958 = dest_0.fld_1;
    {
      if  (destX60Qh_1958) {
        NB8 X60QxX60Qh_1959 = arcDec_0_sysvq0asl((&(*destX60Qh_1958).r_00));
        if  (X60QxX60Qh_1959) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1958).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1958);}
        ;}
      ;
      returnLabelX60Qh_1960: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1961 = dest_0.fld_2;
    {
      if  (destX60Qh_1961) {
        NB8 X60QxX60Qh_1962 = arcDec_0_sysvq0asl((&(*destX60Qh_1961).r_00));
        if  (X60QxX60Qh_1962) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1961).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1961);}
        ;}
      ;
      returnLabelX60Qh_1963: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43ZArefSR43_deceqey121* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_1964 = (*dest_0).fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1966 = destX60Qh_1964.fld_0;
        {
          if  (destX60Qh_1966) {
            NB8 X60QxX60Qh_1967 = arcDec_0_sysvq0asl((&(*destX60Qh_1966).r_00));
            if  (X60QxX60Qh_1967) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1966).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1966);}
            ;}
          ;
          returnLabelX60Qh_1968: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1969 = destX60Qh_1964.fld_1;
        {
          if  (destX60Qh_1969) {
            NB8 X60QxX60Qh_1970 = arcDec_0_sysvq0asl((&(*destX60Qh_1969).r_00));
            if  (X60QxX60Qh_1970) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1969).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1969);}
            ;}
          ;
          returnLabelX60Qh_1971: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1972 = destX60Qh_1964.fld_2;
        {
          if  (destX60Qh_1972) {
            NB8 X60QxX60Qh_1973 = arcDec_0_sysvq0asl((&(*destX60Qh_1972).r_00));
            if  (X60QxX60Qh_1973) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1972).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1972);}
            ;}
          ;
          returnLabelX60Qh_1974: ;}}
      returnLabelX60Qh_1965: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121* dest_0){
  {
    Sides_0_deceqey121* destX60Qh_1981 = (&(*dest_0).fld_1);
    {
      {
        Stack_0_deceqey121* destX60Qh_1983 = (&(*destX60Qh_1981).s_0);
        {
          eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1983).v_0));
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_1985 = (&(*destX60Qh_1983).lead_0);
            {
              (*sX60Qh_1985).len_0 = IL64(0);
              (*sX60Qh_1985).data_0 = NIM_NIL;
              returnLabelX60Qh_1986: ;}}
          returnLabelX60Qh_1984: ;}}
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1981).b_0));
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_1987 = (&(*destX60Qh_1981).lead_0);
        {
          (*sX60Qh_1987).len_0 = IL64(0);
          (*sX60Qh_1987).data_0 = NIM_NIL;
          returnLabelX60Qh_1988: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_1989 = (&(*destX60Qh_1981).tables_0);
        {
          (*sX60Qh_1989).len_0 = IL64(0);
          (*sX60Qh_1989).data_0 = NIM_NIL;
          returnLabelX60Qh_1990: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_1991 = (&(*destX60Qh_1981).sides_0);
        {
          (*sX60Qh_1991).len_0 = IL64(0);
          (*sX60Qh_1991).data_0 = NIM_NIL;
          returnLabelX60Qh_1992: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_1993 = (&(*destX60Qh_1981).last_0);
        {
          (*sX60Qh_1993).len_0 = IL64(0);
          (*sX60Qh_1993).data_0 = NIM_NIL;
          returnLabelX60Qh_1994: ;}}
      returnLabelX60Qh_1982: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1995 = dest_0.fld_1;
    {
      if  ((!(sX60Qh_1995.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1996 = IL64(0);
          XC2QXB4QlxX60Qh_1997: ;
          NB8 fencedX60Qh_1998;
          {
            {
              fencedX60Qh_1998 = NIM_FALSE;
              returnLabelX60Qh_2001: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1995.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1998);}}
      ;
      returnLabelX60Qh_1999: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53idesX2e0X2edeceqey121_deceqey121* dest_0){
  {
    Sides_0_deceqey121* destX60Qh_2002 = (&(*dest_0).fld_1);
    {
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_2004 = (*destX60Qh_2002).last_0;
        {
          if  ((!(sX60Qh_2004.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2005 = IL64(0);
              XC2QXB4QlxX60Qh_2006: ;
              NB8 fencedX60Qh_2007;
              {
                {
                  fencedX60Qh_2007 = NIM_FALSE;
                  returnLabelX60Qh_2010: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2004.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2007);}}
          ;
          returnLabelX60Qh_2008: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_2011 = (*destX60Qh_2002).sides_0;
        {
          if  ((!(sX60Qh_2011.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2012 = IL64(0);
              XC2QXB4QlxX60Qh_2013: ;
              NB8 fencedX60Qh_2014;
              {
                {
                  fencedX60Qh_2014 = NIM_FALSE;
                  returnLabelX60Qh_2017: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2011.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2014);}}
          ;
          returnLabelX60Qh_2015: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_2018 = (*destX60Qh_2002).tables_0;
        {
          if  ((!(sX60Qh_2018.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2019 = IL64(0);
              XC2QXB4QlxX60Qh_2020: ;
              NB8 fencedX60Qh_2021;
              {
                {
                  fencedX60Qh_2021 = NIM_FALSE;
                  returnLabelX60Qh_2024: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2018.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2021);}}
          ;
          returnLabelX60Qh_2022: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_2025 = (*destX60Qh_2002).lead_0;
        {
          if  ((!(sX60Qh_2025.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2026 = IL64(0);
              XC2QXB4QlxX60Qh_2027: ;
              NB8 fencedX60Qh_2028;
              {
                {
                  fencedX60Qh_2028 = NIM_FALSE;
                  returnLabelX60Qh_2031: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2025.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2028);}}
          ;
          returnLabelX60Qh_2029: ;}}
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_2002).b_0));
      {
        Stack_0_deceqey121* destX60Qh_2032 = (&(*destX60Qh_2002).s_0);
        {
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_2034 = (*destX60Qh_2032).lead_0;
            {
              if  ((!(sX60Qh_2034.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_2035 = IL64(0);
                  XC2QXB4QlxX60Qh_2036: ;
                  NB8 fencedX60Qh_2037;
                  {
                    {
                      fencedX60Qh_2037 = NIM_FALSE;
                      returnLabelX60Qh_2040: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2034.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_2037);}}
              ;
              returnLabelX60Qh_2038: ;}}
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_2032).v_0));
          returnLabelX60Qh_2033: ;}}
      returnLabelX60Qh_2003: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54rianglesX2e0X2esys7isl8i1_deceqey121* dest_0){
  eQdestroyQ_SX54rianglesX2e0X2esys7isl8i1_0_sys7isl8i1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121* dest_0){
  eQdestroyQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*dest_0).fld_1));}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_0_deceqey121(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX47ridX2e0X2efac3w2uql_deceqey121* dest_0){
  eQwasmovedQ_SX47ridX2e0X2efac3w2uql_0_fac3w2uql((&(*dest_0).fld_1));}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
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
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16){
  NI64 result_110;
  result_110 = a_16.len_0;
  return result_110;}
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
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20){
  if  ((!(i_22 < (*s_78).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_22))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_78).data_0[i_22] = elem_20;
      returnLabelX60Qh_805: ;}}}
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
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183){
  NI64 result_21;
  NI64 X60Qx_3;
  if  (x_230 <= y_183) {
    {
      X60Qx_3 = x_230;}}
  else {
    {
      X60Qx_3 = y_183;}}
  ;
  result_21 = X60Qx_3;
  return result_21;}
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
static inline NF64 abs_1_sysvq0asl(NF64 x_378){
  NF64 result_246;
  NU64 X60Qxc_2;
  {
    {
      memcpy((&X60Qxc_2), (&x_378), ((size_t)sizeof(NU64)));
      returnLabelX60Qh_1948: ;}}
  NU64 X60Qxc_3 = ((NU64)(X60Qxc_2 & ((NU64)9223372036854775807ull)));
  NF64 X60Qxc_4;
  {
    {
      memcpy((&X60Qxc_4), (&X60Qxc_3), ((size_t)sizeof(NF64)));
      returnLabelX60Qh_1952: ;}}
  result_246 = X60Qxc_4;
  return result_246;}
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
static inline HSlice_0_I6e0t4q1_ans73xenm __ltQ_1_I4td1a9_ans73xenm(NI64 a_15, NI64 b_4){
  HSlice_0_I6e0t4q1_ans73xenm result_30;
  result_30 = (HSlice_0_I6e0t4q1_ans73xenm){
    .a_0 = a_15, .b_0 = ((NI64)(b_4 - IL64(1)))}
  ;
  return result_30;}
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2){
  if  ((!(i_6 < (*s_11).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_6))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_11).data_0[i_6] = elem_2;
      returnLabelX60Qh_1131: ;}}}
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
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void){
  NB8 result_11;
  result_11 = NIM_FALSE;
  return result_11;}
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30){
  NF64* result_104;
  NF64* X60Qx_753;
  NI64 X60Qx_754;
  {
    {
      X60Qx_754 = (*s_30).len_0;
      returnLabelX60Qh_1296: ;}}
  if  (X60Qx_754 == IL64(0)) {
    {
      X60Qx_753 = ((NF64*)((NI64)IL64(8)));}}
  else {
    {
      NF64* X60Qx_755;
      {
        {
          X60Qx_755 = (&(*(&(*s_30))).data_0[IL64(0)]);
          returnLabelX60Qh_1300: ;}}
      X60Qx_753 = ((NF64*)(&(*X60Qx_755)));}}
  ;
  result_104 = X60Qx_753;
  return result_104;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
