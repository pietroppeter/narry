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
static inline NI8 plusQpercentQ_0_sysvq0asl(NI8 x_134, NI8 y_91);
static inline NI8 minusQpercentQ_0_sysvq0asl(NI8 x_138, NI8 y_95);
static inline NI8 starQpercentQ_0_sysvq0asl(NI8 x_142, NI8 y_99);
static inline NI16 plusQpercentQ_1_sysvq0asl(NI16 x_135, NI16 y_92);
static inline NI16 minusQpercentQ_1_sysvq0asl(NI16 x_139, NI16 y_96);
static inline NI16 starQpercentQ_1_sysvq0asl(NI16 x_143, NI16 y_100);
static inline NI32 plusQpercentQ_2_sysvq0asl(NI32 x_136, NI32 y_93);
static inline NI32 minusQpercentQ_2_sysvq0asl(NI32 x_140, NI32 y_97);
static inline NI32 starQpercentQ_2_sysvq0asl(NI32 x_144, NI32 y_101);
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94);
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98);
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102);
static inline NI8 plus_0_wraio4z7v1(NI8 a_0, NI8 b_0){
  NI8 result_0;
  result_0 = plusQpercentQ_0_sysvq0asl(a_0, b_0);
  return result_0;}
static inline NI8 minus_0_wraio4z7v1(NI8 a_1, NI8 b_1){
  NI8 result_1;
  result_1 = minusQpercentQ_0_sysvq0asl(a_1, b_1);
  return result_1;}
static inline NI8 times_0_wraio4z7v1(NI8 a_2, NI8 b_2){
  NI8 result_2;
  result_2 = starQpercentQ_0_sysvq0asl(a_2, b_2);
  return result_2;}
static inline NI16 plus_1_wraio4z7v1(NI16 a_3, NI16 b_3){
  NI16 result_3;
  result_3 = plusQpercentQ_1_sysvq0asl(a_3, b_3);
  return result_3;}
static inline NI16 minus_1_wraio4z7v1(NI16 a_4, NI16 b_4){
  NI16 result_4;
  result_4 = minusQpercentQ_1_sysvq0asl(a_4, b_4);
  return result_4;}
static inline NI16 times_1_wraio4z7v1(NI16 a_5, NI16 b_5){
  NI16 result_5;
  result_5 = starQpercentQ_1_sysvq0asl(a_5, b_5);
  return result_5;}
static inline NI32 plus_2_wraio4z7v1(NI32 a_6, NI32 b_6){
  NI32 result_6;
  result_6 = plusQpercentQ_2_sysvq0asl(a_6, b_6);
  return result_6;}
static inline NI32 minus_2_wraio4z7v1(NI32 a_7, NI32 b_7){
  NI32 result_7;
  result_7 = minusQpercentQ_2_sysvq0asl(a_7, b_7);
  return result_7;}
static inline NI32 times_2_wraio4z7v1(NI32 a_8, NI32 b_8){
  NI32 result_8;
  result_8 = starQpercentQ_2_sysvq0asl(a_8, b_8);
  return result_8;}
static inline NI64 plus_3_wraio4z7v1(NI64 a_9, NI64 b_9){
  NI64 result_9;
  result_9 = plusQpercentQ_3_sysvq0asl(a_9, b_9);
  return result_9;}
static inline NI64 minus_3_wraio4z7v1(NI64 a_10, NI64 b_10){
  NI64 result_10;
  result_10 = minusQpercentQ_3_sysvq0asl(a_10, b_10);
  return result_10;}
static inline NI64 times_3_wraio4z7v1(NI64 a_11, NI64 b_11){
  NI64 result_11;
  result_11 = starQpercentQ_3_sysvq0asl(a_11, b_11);
  return result_11;}
static inline NU8 plus_4_wraio4z7v1(NU8 a_12, NU8 b_12){
  NU8 result_12;
  result_12 = ((NU8)(a_12 + b_12));
  return result_12;}
static inline NU8 minus_4_wraio4z7v1(NU8 a_13, NU8 b_13){
  NU8 result_13;
  result_13 = ((NU8)(a_13 - b_13));
  return result_13;}
static inline NU8 times_4_wraio4z7v1(NU8 a_14, NU8 b_14){
  NU8 result_14;
  result_14 = ((NU8)(a_14 * b_14));
  return result_14;}
static inline NU16 plus_5_wraio4z7v1(NU16 a_15, NU16 b_15){
  NU16 result_15;
  result_15 = ((NU16)(a_15 + b_15));
  return result_15;}
static inline NU16 minus_5_wraio4z7v1(NU16 a_16, NU16 b_16){
  NU16 result_16;
  result_16 = ((NU16)(a_16 - b_16));
  return result_16;}
static inline NU16 times_5_wraio4z7v1(NU16 a_17, NU16 b_17){
  NU16 result_17;
  result_17 = ((NU16)(a_17 * b_17));
  return result_17;}
static inline NU32 plus_6_wraio4z7v1(NU32 a_18, NU32 b_18){
  NU32 result_18;
  result_18 = ((NU32)(a_18 + b_18));
  return result_18;}
static inline NU32 minus_6_wraio4z7v1(NU32 a_19, NU32 b_19){
  NU32 result_19;
  result_19 = ((NU32)(a_19 - b_19));
  return result_19;}
static inline NU32 times_6_wraio4z7v1(NU32 a_20, NU32 b_20){
  NU32 result_20;
  result_20 = ((NU32)(a_20 * b_20));
  return result_20;}
static inline NU64 plus_7_wraio4z7v1(NU64 a_21, NU64 b_21){
  NU64 result_21;
  result_21 = ((NU64)(a_21 + b_21));
  return result_21;}
static inline NU64 minus_7_wraio4z7v1(NU64 a_22, NU64 b_22){
  NU64 result_22;
  result_22 = ((NU64)(a_22 - b_22));
  return result_22;}
static inline NU64 times_7_wraio4z7v1(NU64 a_23, NU64 b_23){
  NU64 result_23;
  result_23 = ((NU64)(a_23 * b_23));
  return result_23;}
static inline NI8 wholeInt8_0_wraio4z7v1(NF64 x_0){
  NI8 result_24;
  result_24 = ((NI8)x_0);
  return result_24;}
static inline NI16 wholeInt16_0_wraio4z7v1(NF64 x_2){
  NI16 result_26;
  result_26 = ((NI16)x_2);
  return result_26;}
static inline NI32 wholeInt32_0_wraio4z7v1(NF64 x_4){
  NI32 result_28;
  result_28 = ((NI32)x_4);
  return result_28;}
static inline NU8 wholeUint8_0_wraio4z7v1(NF64 x_6){
  NU8 result_30;
  result_30 = ((NU8)x_6);
  return result_30;}
static inline NU16 wholeUint16_0_wraio4z7v1(NF64 x_8){
  NU16 result_32;
  result_32 = ((NU16)x_8);
  return result_32;}
static inline NU32 wholeUint32_0_wraio4z7v1(NF64 x_10){
  NU32 result_34;
  result_34 = ((NU32)x_10);
  return result_34;}
static inline NI8 plusQpercentQ_0_sysvq0asl(NI8 x_134, NI8 y_91){
  NI8 result_2;
  result_2 = ((NI8)((NU8)(((NU8)x_134) + ((NU8)y_91))));
  return result_2;}
static inline NI8 minusQpercentQ_0_sysvq0asl(NI8 x_138, NI8 y_95){
  NI8 result_6;
  result_6 = ((NI8)((NU8)(((NU8)x_138) - ((NU8)y_95))));
  return result_6;}
static inline NI8 starQpercentQ_0_sysvq0asl(NI8 x_142, NI8 y_99){
  NI8 result_10;
  result_10 = ((NI8)((NU8)(((NU8)x_142) * ((NU8)y_99))));
  return result_10;}
static inline NI16 plusQpercentQ_1_sysvq0asl(NI16 x_135, NI16 y_92){
  NI16 result_3;
  result_3 = ((NI16)((NU16)(((NU16)x_135) + ((NU16)y_92))));
  return result_3;}
static inline NI16 minusQpercentQ_1_sysvq0asl(NI16 x_139, NI16 y_96){
  NI16 result_7;
  result_7 = ((NI16)((NU16)(((NU16)x_139) - ((NU16)y_96))));
  return result_7;}
static inline NI16 starQpercentQ_1_sysvq0asl(NI16 x_143, NI16 y_100){
  NI16 result_11;
  result_11 = ((NI16)((NU16)(((NU16)x_143) * ((NU16)y_100))));
  return result_11;}
static inline NI32 plusQpercentQ_2_sysvq0asl(NI32 x_136, NI32 y_93){
  NI32 result_4;
  result_4 = ((NI32)((NU32)(((NU32)x_136) + ((NU32)y_93))));
  return result_4;}
static inline NI32 minusQpercentQ_2_sysvq0asl(NI32 x_140, NI32 y_97){
  NI32 result_8;
  result_8 = ((NI32)((NU32)(((NU32)x_140) - ((NU32)y_97))));
  return result_8;}
static inline NI32 starQpercentQ_2_sysvq0asl(NI32 x_144, NI32 y_101){
  NI32 result_12;
  result_12 = ((NI32)((NU32)(((NU32)x_144) * ((NU32)y_101))));
  return result_12;}
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94){
  NI64 result_5;
  result_5 = ((NI64)((NU64)(((NU64)x_137) + ((NU64)y_94))));
  return result_5;}
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98){
  NI64 result_9;
  result_9 = ((NI64)((NU64)(((NU64)x_141) - ((NU64)y_98))));
  return result_9;}
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102){
  NI64 result_13;
  result_13 = ((NI64)((NU64)(((NU64)x_145) * ((NU64)y_102))));
  return result_13;}
