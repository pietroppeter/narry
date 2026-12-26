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
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct Complex_0_Ilfacl51_ask5c81m5 Complex_0_Ilfacl51_ask5c81m5;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct seq_0_I2o7qlg1_ans73xenm seq_0_I2o7qlg1_ans73xenm;
typedef struct X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Pair_0_opt6oz4ft1 Pair_0_opt6oz4ft1;
typedef struct X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Ijejnmx1_funtz6gny{
  NB8* a_0;
  NI64 len_0;}
openArray_0_Ijejnmx1_funtz6gny;
typedef struct openArray_0_Iztnliv_tes5qf0171{
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm* a_0;
  NI64 len_0;}
openArray_0_Iztnliv_tes5qf0171;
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
typedef struct seq_0_I0u83w21_con0ljxz8{
  NI64 len_0;
  DType_0_dtyez3dct1* data_0;}
seq_0_I0u83w21_con0ljxz8;
typedef struct openArray_0_Is9op9a_funtz6gny{
  Complex_0_Ilfacl51_ask5c81m5* a_0;
  NI64 len_0;}
openArray_0_Is9op9a_funtz6gny;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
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
typedef struct X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1{
  NI r_00;
  RootObj_0_sysvq0asl d_00;}
X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
typedef struct LogisticRegression_0_logcha8zn1{
  NF64 alpha_0;
  NB8 fitIntercept_0;
  NF64 tol_0;
  NI64 maxIter_0;}
LogisticRegression_0_logcha8zn1;
typedef NU8 Why_0_opt6oz4ft1;

#define walking_0_opt6oz4ft1 ((NU8)IL64(0))
#define slope_0_opt6oz4ft1 ((NU8)IL64(1))
#define loss_0_opt6oz4ft1 ((NU8)IL64(2))
#define steps_0_opt6oz4ft1 ((NU8)IL64(3))
#define looks_0_opt6oz4ft1 ((NU8)IL64(4))
#define stuck_0_opt6oz4ft1 ((NU8)IL64(5))
#define lost_0_opt6oz4ft1 ((NU8)IL64(6))
typedef struct FittedLogisticRegression_0_logcha8zn1{
  LogisticRegression_0_logcha8zn1 settings_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* classes_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* coef_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* intercept_0;
  NI64 nIter_0;
  Why_0_opt6oz4ft1 why_0;}
FittedLogisticRegression_0_logcha8zn1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1{
  ErrorCode_0_sysvq0asl fld_0;
  FittedLogisticRegression_0_logcha8zn1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1;
typedef struct LinearRegression_0_linvt8yul{
  NB8 fitIntercept_0;
  NF64 tol_0;}
LinearRegression_0_linvt8yul;
typedef struct FittedLinearRegression_0_linvt8yul{
  LinearRegression_0_linvt8yul settings_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* coef_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* intercept_0;
  NI64 rank_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* singular_0;}
FittedLinearRegression_0_linvt8yul;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul{
  ErrorCode_0_sysvq0asl fld_0;
  FittedLinearRegression_0_linvt8yul fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul;
typedef NU8 SvdSolver_0_pcahx4ucm;

#define autoSolver_0_pcahx4ucm ((NU8)IL64(0))
#define fullSvd_0_pcahx4ucm ((NU8)IL64(1))
#define covarianceEigh_0_pcahx4ucm ((NU8)IL64(2))
typedef struct PCA_0_pcahx4ucm{
  NI64 nComponents_0;
  NF64 share_0;
  NB8 whiten_0;
  SvdSolver_0_pcahx4ucm svdSolver_0;}
PCA_0_pcahx4ucm;
typedef struct FittedPCA_0_pcahx4ucm{
  PCA_0_pcahx4ucm settings_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* components_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* explainedVariance_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* explainedVarianceRatio_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* singularValues_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* mean_0;
  NF64 noiseVariance_0;
  NI64 nComponents_0;
  SvdSolver_0_pcahx4ucm svdSolver_0;}
FittedPCA_0_pcahx4ucm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm{
  ErrorCode_0_sysvq0asl fld_0;
  FittedPCA_0_pcahx4ucm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm;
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
typedef struct X60Qt_0_IAarrayAfS64ZS3_ask8eew22{
  NF64 a[IL64(3)];}
X60Qt_0_IAarrayAfS64ZS3_ask8eew22;
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(1)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm;
typedef struct Found_0_Ifz0qwr_elef3abwb1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* success_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* status_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fX_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nfev_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nit_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm bracket_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm fBracket_0;}
Found_0_Ifz0qwr_elef3abwb1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1{
  ErrorCode_0_sysvq0asl fld_0;
  Found_0_Ifz0qwr_elef3abwb1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1;
typedef X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm (* X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrue_elef3abwb1)(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*, seq_0_I2o7qlg1_ans73xenm, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*);
typedef struct X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrue_elef3abwb1 fld_0;
  X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* fld_1;}
X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
typedef struct X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_2;}
X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121;
typedef struct Found_0_I3p263t_elef3abwb1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* success_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* status_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fX_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nfev_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nit_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 bracket_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 fBracket_0;}
Found_0_I3p263t_elef3abwb1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1{
  ErrorCode_0_sysvq0asl fld_0;
  Found_0_I3p263t_elef3abwb1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1;
typedef struct seq_0_Itlwv63_opt6oz4ft1{
  NI64 len_0;
  Pair_0_opt6oz4ft1* data_0;}
seq_0_Itlwv63_opt6oz4ft1;
typedef struct Search_0_seacgtqit{
  NF64 t_0;
  NB8 done_0;
  NB8 bracketed_0;
  NB8 second_0;
  NF64 v0_0;
  NF64 slope0_0;
  NF64 near_0;
  NF64 nearV_0;
  NF64 nearSlope_0;
  NF64 far_0;
  NF64 farV_0;
  NF64 farSlope_0;
  NF64 low_0;
  NF64 high_0;
  NF64 width_0;
  NF64 oldWidth_0;
  NF64 wall_0;}
Search_0_seacgtqit;
typedef struct Descent_0_opt6oz4ft1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0;
  NF64 fun_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* jac_0;
  NI64 nit_0;
  NI64 nfev_0;
  Why_0_opt6oz4ft1 why_0;
  NF64 gtol_0;
  NF64 ftol_0;
  NI64 maxiter_0;
  NI64 maxcor_0;
  NI64 maxls_0;
  NI64 maxfun_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x0_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* jac0_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* d_0;
  NF64 fun0_0;
  NF64 slope0_0;
  seq_0_Itlwv63_opt6oz4ft1 memory_0;
  Search_0_seacgtqit search_0;
  NI64 tries_0;}
Descent_0_opt6oz4ft1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  Descent_0_opt6oz4ft1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS3_ask8eew22{
  NI64 a[IL64(3)];}
X60Qt_0_IAarrayAiS64ZS3_ask8eew22;
typedef struct X60Qt_0_IAarrayAboolZS2_tes0qtkz8{
  NB8 a[IL64(2)];}
X60Qt_0_IAarrayAboolZS2_tes0qtkz8;
typedef struct X60Qt_0_IAarrayAfS64ZS1_ask8eew22{
  NF64 a[IL64(1)];}
X60Qt_0_IAarrayAfS64ZS1_ask8eew22;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_I2o7qlg1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm;
typedef struct X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171{
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm a[IL64(2)];}
X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171;
typedef struct seq_0_Igsxz3n_proukbwr2{
  NI64 len_0;
  NU32* data_0;}
seq_0_Igsxz3n_proukbwr2;
typedef struct RandomState_Obj_0_ranycqv8i{
  seq_0_Igsxz3n_proukbwr2 key_0;
  NI64 pos_0;
  NB8 hasGauss_0;
  NF64 gauss_0;}
RandomState_Obj_0_ranycqv8i;
typedef struct X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8{
  NI r_00;
  RandomState_Obj_0_ranycqv8i d_00;}
X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1{
  ErrorCode_0_sysvq0asl fld_0;
  DType_0_dtyez3dct1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1;
typedef struct X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S4_tesj9bdp71{
  DType_0_dtyez3dct1 a[IL64(4)];}
X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S4_tesj9bdp71;
typedef struct X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1{
  Complex_0_Ilfacl51_ask5c81m5 a[IL64(1)];}
X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1;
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
typedef struct Values_0_val65rcmq1{
  DType_0_dtyez3dct1 dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
Values_0_val65rcmq1;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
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
typedef struct Tolerances_0_elef3abwb1{
  NF64 xatol_0;
  NF64 xrtol_0;
  NF64 fatol_0;
  NF64 frtol_0;}
Tolerances_0_elef3abwb1;
typedef struct NamespaceInfo_0_limlgyv5e1{
  }
NamespaceInfo_0_limlgyv5e1;
typedef struct DefaultDTypes_0_limlgyv5e1{
  DType_0_dtyez3dct1 realFloating_0;
  DType_0_dtyez3dct1 complexFloating_0;
  DType_0_dtyez3dct1 integral_0;
  DType_0_dtyez3dct1 indexing_0;}
DefaultDTypes_0_limlgyv5e1;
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
typedef NU8 Capability_0_connwz6a8;

#define capElementwise_0_connwz6a8 ((NU8)IL64(0))
#define capIndexed_0_connwz6a8 ((NU8)IL64(1))
#define capViews_0_connwz6a8 ((NU8)IL64(2))
#define capShaped_0_connwz6a8 ((NU8)IL64(3))
#define capReduced_0_connwz6a8 ((NU8)IL64(4))
#define capArranged_0_connwz6a8 ((NU8)IL64(5))
#define capMultiplied_0_connwz6a8 ((NU8)IL64(6))
#define capMasked_0_connwz6a8 ((NU8)IL64(7))
#define capReused_0_connwz6a8 ((NU8)IL64(8))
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
typedef struct Pair_0_opt6oz4ft1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* s_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0;
  NF64 sy_0;
  NF64 yy_0;}
Pair_0_opt6oz4ft1;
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
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cubic_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, seq_0_I2o7qlg1_ans73xenm args_0);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm valley_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, seq_0_I2o7qlg1_ans73xenm args_1);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I2clu8h1_tesj9bdp71(X60Qt_0_IAarrayAfS64ZS1_ask8eew22* x_30);
seq_0_I0u83w21_con0ljxz8 atQ_0_Izzeeq51_tesj9bdp71(X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S4_tesj9bdp71 a_17);
NB8 eqQ_25_Ivgxxeo_tesj9bdp71(seq_0_I0u83w21_con0ljxz8 x_36, seq_0_I0u83w21_con0ljxz8 y_2);
static inline openArray_0_Is9op9a_funtz6gny toOpenArray_0_Ie3bg181_tesj9bdp71(X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1* x_37);
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesj9bdp71(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_40, NI64 idxX60Qb_1);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern Values_0_val65rcmq1 toValues_0_con0ljxz8(RefArray_0_ref3e1grm1* a_0, NB8* ok_0);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern ErrorCode_0_sysvq0asl settled_0_defnmf4di(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 b_3);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_121, NB8 keepdims_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm number_0_ans73xenm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern string_0_sysvq0asl name_0_bachjlq201(Backend_0_dis5o5k5u1 b_0);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern LongString_0_sysvq0asl const strlit_0_I12984697532755658105_tes6ki73k1;
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
extern string_0_sysvq0asl const logisticRegressionCases_0_log39fpzo1;
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
extern RefArray_0_ref3e1grm1 arrayArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_4, string_0_sysvq0asl name_4);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3);
extern LongString_0_sysvq0asl const strlit_0_I8109438712584922037_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I2803769751245238544_tes6ki73k1;
extern LogisticRegression_0_logcha8zn1 logisticRegression_0_logcha8zn1(NF64 alpha_0, NB8 fitIntercept_0, NF64 tol_0, NI64 maxIter_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 fit_0_logcha8zn1(LogisticRegression_0_logcha8zn1* s_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0);
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern LongString_0_sysvq0asl const strlit_0_I357461859542865720_tes6ki73k1;
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
extern LongString_0_sysvq0asl const strlit_0_I2426676091060453746_tes6ki73k1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predictProba_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_6);
extern LongString_0_sysvq0asl const strlit_0_I6742021470827554472_tes6ki73k1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predict_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* m_4, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_5);
extern string_0_sysvq0asl const linearRegressionCases_0_linoermpj;
extern LinearRegression_0_linvt8yul linearRegression_0_linvt8yul(NB8 fitIntercept_0, NF64 tol_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul fit_0_linvt8yul(LinearRegression_0_linvt8yul s_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predict_0_linvt8yul(FittedLinearRegression_0_linvt8yul* m_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_1);
extern LongString_0_sysvq0asl const strlit_0_I3321167643848816501_tes6ki73k1;
extern string_0_sysvq0asl const pcaCases_0_pcaup8pj61;
extern PCA_0_pcahx4ucm pca_1_pcahx4ucm(NI64 nComponents_0, NB8 whiten_0, SvdSolver_0_pcahx4ucm svdSolver_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm fit_0_pcahx4ucm(PCA_0_pcahx4ucm s_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern NI64 before_0_braz3ue8c(NI64 last_0);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm to_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38, Backend_0_dis5o5k5u1 backend_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_4_opeox9hqg(NI64 x1_19, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_19);
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1_ask5c81m5(seq_0_I2o7qlg1_ans73xenm* s_12, NI64 i_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, NI64 x2_3);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_Ibuvr5p_tes5qf0171(X60Qt_0_IAarrayAfS64ZS3_ask8eew22* x_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Iun5roa1_tes0spfyb(openArray_0_I8jqt5c1_ask5c81m5 x_18, DType_0_dtyez3dct1 dtype_11, Backend_0_dis5o5k5u1 backend_16);
extern NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_5_funtz6gny(NI64 n_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_2, NF64 x2_2);
extern seq_0_I2o7qlg1_ans73xenm atQ_0_Ivxdlj81_braz3ue8c(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c a_43);
extern Tolerances_0_elef3abwb1 tolerances_0_elef3abwb1(NF64 xatol_0, NF64 xrtol_0, NF64 fatol_0, NF64 frtol_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1 findRoot_0_elef3abwb1(X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 f_3, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm init_1, seq_0_I2o7qlg1_ans73xenm args_4, Tolerances_0_elef3abwb1* tolerances_1, NI64 maxiter_2);
extern void eQdestroy_1_Iqer3mv1_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_34);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_9, NF64 x2_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1 findMinimum_0_elef3abwb1(X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 f_6, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 init_4, seq_0_I2o7qlg1_ans73xenm args_7, Tolerances_0_elef3abwb1* tolerances_4, NI64 maxiter_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expit_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logExpit_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logsumexp_1_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm softmax_0_spe7ko8lg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, NI64 axis_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm lbfgs_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x0_0, NF64 gtol_0, NF64 ftol_0, NI64 maxiter_0, NI64 maxcor_0, NI64 maxls_0, NI64 maxfun_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_41, NI64 x2_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_3_opeox9hqg(NF64 x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
extern ErrorCode_0_sysvq0asl tell_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_5, NF64 fun_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* jac_0);
extern NB8 success_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_6);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iatvttu1_logcha8zn1(X60Qt_0_IAarrayAiS64ZS2_ans73xenm* x_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ib5h0g11_ask8eew22(openArray_0_Ij9i6zj_alg6wab0a x_11, Backend_0_dis5o5k5u1 backend_4);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern NamespaceInfo_0_limlgyv5e1 arrayNamespaceInfo_0_limlgyv5e1(void);
extern DefaultDTypes_0_limlgyv5e1 defaultDtypes_0_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_5, Backend_0_dis5o5k5u1 device_0);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iio9mtp_dir38pj6l(X60Qt_0_IAarrayAiS64ZS3_ask8eew22* x_10);
static inline openArray_0_Ijejnmx1_funtz6gny toOpenArray_0_Ivuqig1_tes0qtkz8(X60Qt_0_IAarrayAboolZS2_tes0qtkz8* x_19);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I7qwem5_tesbhq5v41(openArray_0_Ijejnmx1_funtz6gny x_21, Backend_0_dis5o5k5u1 backend_10);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I3vc22c1_ask8eew22(openArray_0_I8jqt5c1_ask5c81m5 x_8, Backend_0_dis5o5k5u1 backend_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_3_funtz6gny(NI64 n_0, Backend_0_dis5o5k5u1 backend_16);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I55vxv1_elef3abwb1(X60Qt_0_IAarrayAiS64ZS1_ans73xenm* x_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm full_3_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_12, NI64 fillValue_3, Backend_0_dis5o5k5u1 backend_28);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eye_0_funtz6gny(NI64 nRows_1, NI64 nCols_1, NI64 k_1, Backend_0_dis5o5k5u1 backend_48);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_3_funtz6gny(NI64 stop_4, Backend_0_dis5o5k5u1 backend_37);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_6_funtz6gny(NF64 start_7, NF64 stop_8, NF64 step_7, Backend_0_dis5o5k5u1 backend_40);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm linspace_0_funtz6gny(NF64 start_11, NF64 stop_15, NI64 num_1, NB8 endpoint_1, Backend_0_dis5o5k5u1 backend_45);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_24, NI64 x2_24);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_135, NB8 keepdims_26);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cumulativeSum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_149, NB8 includeInitial_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argsort_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, NI64 axis_8, NB8 descending_1, NB8 stable_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argmax_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_171, NB8 keepdims_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22 nonzero_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_175);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm countNonzero_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_145, NB8 keepdims_36);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sort_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, NI64 axis_7, NB8 descending_0, NB8 stable_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm searchsorted_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_30, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_30, string_0_sysvq0asl side_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm uniqueCounts_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_178);
static inline openArray_0_Iztnliv_tes5qf0171 toOpenArray_0_I20q3ms_tes5qf0171(X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171* x_31);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ik29vhn1_tes5qf0171(openArray_0_Iztnliv_tes5qf0171 x_32, Backend_0_dis5o5k5u1 backend_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm inv_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 randomState_0_ranycqv8i(NI64 seed_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randomSample_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_15, NI64 size_1, Backend_0_dis5o5k5u1 backend_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randint_6_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_43, NI64 high_11, openArray_0_Ij9i6zj_alg6wab0a size_15, Backend_0_dis5o5k5u1 backend_20);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_4_funtz6gny(NI64 n_1, DType_0_dtyez3dct1 dtype_10, Backend_0_dis5o5k5u1 backend_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
extern seq_0_I0u83w21_con0ljxz8 dtypes_1_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_6, Backend_0_dis5o5k5u1 device_1);
extern void eQdestroy_1_Iiy3zyh_con0ljxz8(seq_0_I0u83w21_con0ljxz8 s_162);
extern Complex_0_Ilfacl51_ask5c81m5 X27Qj_0_comvc20t91(string_0_sysvq0asl digits_0);
extern Complex_0_Ilfacl51_ask5c81m5 plusQ_4_comvc20t91(NI64 a_4, Complex_0_Ilfacl51_ask5c81m5 b_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ivlqqub1_tes4tkhti1(openArray_0_Is9op9a_funtz6gny x_12, Backend_0_dis5o5k5u1 backend_7);
extern string_0_sysvq0asl dollarQ_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_39);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
extern LongString_0_sysvq0asl const strlit_0_I11613069508154359972_braz3ue8c;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern void eQdestroyQ_SX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_logcha8zn1(FittedLogisticRegression_0_logcha8zn1* dest_0);
extern void eQdestroyQ_SX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_linvt8yul(FittedLinearRegression_0_linvt8yul* dest_0);
extern void eQdestroyQ_SX46ittedX50X43X41X2e0X2epcahx4ucm_0_pcahx4ucm(FittedPCA_0_pcahx4ucm* dest_0);
extern void eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1(Found_0_Ifz0qwr_elef3abwb1* dest_0);
extern void eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1(Found_0_I3p263t_elef3abwb1* dest_0);
extern void eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Descent_0_opt6oz4ft1* dest_0);
extern void eQdestroyQ_SX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_ranycqv8i(RandomState_Obj_0_ranycqv8i* dest_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern N_NOINLINE void X60Qini_0_jud0a8e9p1(void);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I8254632576010382042_tesj9bdp71 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " probabilities"}
;
LongString_0_sysvq0asl const strlit_0_I16844499617123814129_tesj9bdp71 = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a-loose-tolerance"}
;
LongString_0_sysvq0asl const strlit_0_I7318293480349977323_tesj9bdp71 = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "whole-numbers"}
;
LongString_0_sysvq0asl const strlit_0_I14737178648630953418_tesj9bdp71 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "fitIntercept"}
;
LongString_0_sysvq0asl const strlit_0_I11293385593826294199_tesj9bdp71 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " predictions"}
;
LongString_0_sysvq0asl const strlit_0_I13525506450448731334_tesj9bdp71 = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "explainedVariance"}
;
LongString_0_sysvq0asl const strlit_0_I6485022530627114321_tesj9bdp71 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " directions"}
;
LongString_0_sysvq0asl const strlit_0_I6692862006994137564_tesj9bdp71 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[1073741824]"}
;
LongString_0_sysvq0asl const strlit_0_I10821970878138219887_tesj9bdp71 = {
  .fullLen_0 = IL64(54), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " has no float64. It holds bool, int32, uint32, float32"}
;
NB8 X60QiniGuard_0_tesj9bdp71;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qcthunk_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, seq_0_I2o7qlg1_ans73xenm args_0, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QctRes_0;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3 = (&(*(&X60QctRes_0)).fld_1);
        {
          (*destX60Qh_3) = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  X60QctRes_0.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = cubic_0_tesj9bdp71(x_0, args_0);
  if  (X60QcanRaise_0.fld_0) {
    X60QctRes_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_7 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_7) {
              NB8 X60QxX60Qh_8 = arcDec_0_sysvq0asl((&(*destX60Qh_7).r_00));
              if  (X60QxX60Qh_8) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_7).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_7);}
              ;}
            ;
            returnLabelX60Qh_9: ;}}
        returnLabelX60Qh_6: ;}}
    exc_0_sysvq0asl = X60QexitExc_0;
    return X60QctRes_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&X60QctRes_0.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_10 = (*X60Qlhs_0);
    {
      if  (destX60Qh_10) {
        NB8 X60QxX60Qh_11 = arcDec_0_sysvq0asl((&(*destX60Qh_10).r_00));
        if  (X60QxX60Qh_11) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_10).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_10);}
        ;}
      ;
      returnLabelX60Qh_12: ;}}
  (*X60Qlhs_0) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_13 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_13) = NIM_NIL;
      returnLabelX60Qh_14: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_17 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_17) {
            NB8 X60QxX60Qh_18 = arcDec_0_sysvq0asl((&(*destX60Qh_17).r_00));
            if  (X60QxX60Qh_18) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_17).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_17);}
            ;}
          ;
          returnLabelX60Qh_19: ;}}
      returnLabelX60Qh_16: ;}}
  exc_0_sysvq0asl = X60QexitExc_1;
  return X60QctRes_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qcthunk_1_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, seq_0_I2o7qlg1_ans73xenm args_1, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QctRes_0;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_22 = (&(*(&X60QctRes_0)).fld_1);
        {
          (*destX60Qh_22) = NIM_NIL;
          returnLabelX60Qh_23: ;}}
      returnLabelX60Qh_21: ;}}
  X60QctRes_0.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = valley_0_tesj9bdp71(x_1, args_1);
  if  (X60QcanRaise_0.fld_0) {
    X60QctRes_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_26 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_26) {
              NB8 X60QxX60Qh_27 = arcDec_0_sysvq0asl((&(*destX60Qh_26).r_00));
              if  (X60QxX60Qh_27) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_26).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_26);}
              ;}
            ;
            returnLabelX60Qh_28: ;}}
        returnLabelX60Qh_25: ;}}
    exc_0_sysvq0asl = X60QexitExc_2;
    return X60QctRes_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_1 = (&X60QctRes_0.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_29 = (*X60Qlhs_1);
    {
      if  (destX60Qh_29) {
        NB8 X60QxX60Qh_30 = arcDec_0_sysvq0asl((&(*destX60Qh_29).r_00));
        if  (X60QxX60Qh_30) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_29).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_29);}
        ;}
      ;
      returnLabelX60Qh_31: ;}}
  (*X60Qlhs_1) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_32 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_32) = NIM_NIL;
      returnLabelX60Qh_33: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_36 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_36) {
            NB8 X60QxX60Qh_37 = arcDec_0_sysvq0asl((&(*destX60Qh_36).r_00));
            if  (X60QxX60Qh_37) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_36).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_36);}
            ;}
          ;
          returnLabelX60Qh_38: ;}}
      returnLabelX60Qh_35: ;}}
  exc_0_sysvq0asl = X60QexitExc_3;
  return X60QctRes_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm single_1_tesj9bdp71(RefArray_0_ref3e1grm1* a_0, Backend_0_dis5o5k5u1 backend_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_0;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&result_0));
  result_0.fld_0 = IL64(0);
  NB8 ok_0 = NIM_TRUE;
  Values_0_val65rcmq1 v_0 = toValues_0_con0ljxz8((&(*a_0)), (&ok_0));
  if  ((!ok_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  if  (v_0.dtype_0 == IL64(10)) {
    {
      v_0.dtype_0 = IL64(9);}}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = settled_0_defnmf4di((&v_0), backend_0);
  if  (X60QcanRaise_0) {
    result_0.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_0));
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_0), backend_0);
  if  (X60QcanRaise_1.fld_0) {
    result_0.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60QcanRaise_1);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_0));
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&result_0.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((*X60Qlhs_2));
  (*X60Qlhs_2) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60QcanRaise_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_0));
  exc_0_sysvq0asl = X60QexitExc_6;
  return result_0;}
ErrorCode_0_sysvq0asl near_0_tesj9bdp71(string_0_sysvq0asl label_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* got_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* want_0, NF64 within_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(got_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(want_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_0 = minusQ_0_opeox9hqg(X60Qxc_0, X60Qxc_1);
  if  (X60Qx_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_7;
    return X60Qx_0.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_1 = abs_0_funtz6gny(X60Qx_0.fld_1);
  if  (X60Qx_1.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_8;
    return X60Qx_1.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_2 = max_0_funtz6gny(X60Qx_1.fld_1, NIM_FALSE);
  if  (X60Qx_2.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_9;
    return X60Qx_2.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_3 = number_0_ans73xenm(X60Qx_2.fld_1);
  if  (X60Qx_3.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_10;
    return X60Qx_3.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_4 = abs_0_funtz6gny(want_0);
  if  (X60Qx_4.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_11;
    return X60Qx_4.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_5 = max_0_funtz6gny(X60Qx_4.fld_1, NIM_FALSE);
  if  (X60Qx_5.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_12;
    return X60Qx_5.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_6 = number_0_ans73xenm(X60Qx_5.fld_1);
  if  (X60Qx_6.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_13;
    return X60Qx_6.fld_0;}
  ;
  NF64 off_0 = ((NF64)(X60Qx_3.fld_1 / X60Qx_6.fld_1));
  {
    DType_0_dtyez3dct1 X60Qx_9 = dtype_0_bachjlq201(got_0);
    if  ((!(X60Qx_9 == IL64(9)))) {
      {
        goto X60QL_8;}}
    ;
    if  (off_0 <= within_0) {
      {
        goto X60QL_7;}}
    ;
    X60QL_8: ;
    Backend_0_dis5o5k5u1 X60Qx_10 = backend_1_bachjlq201(got_0);
    string_0_sysvq0asl X60Qdc_1 = name_0_bachjlq201(X60Qx_10);
    DType_0_dtyez3dct1 X60Qx_11 = dtype_0_bachjlq201(got_0);
    string_0_sysvq0asl X60Qdc_2 = name_0_dtyez3dct1(X60Qx_11);
    string_0_sysvq0asl X60Qdc_3 = dollarQ_8_sysvq0asl(off_0);
    string_0_sysvq0asl X60Qdc_4 = dollarQ_8_sysvq0asl(within_0);
    NI64 X60Qx_12 = len_4_sysvq0asl(X60Qdc_1);
    NI64 X60Qx_13 = len_4_sysvq0asl(label_0);
    NI64 X60Qx_14 = len_4_sysvq0asl(X60Qdc_2);
    NI64 X60Qx_15 = len_4_sysvq0asl(X60Qdc_3);
    NI64 X60Qx_16 = len_4_sysvq0asl(X60Qdc_4);
    string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_12 + X60Qx_13)) + X60Qx_14)) + X60Qx_15)) + X60Qx_16)) + IL64(26))));
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_1);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), label_0);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_2);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 2108418ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_3);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 2318361367710605319ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 7311435031524745470ull, .more_0 = (&strlit_0_I12984697532755658105_tes6ki73k1)}
    );
    write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_5);
    write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
    if  ((!NIM_FALSE)) {
      {
        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        );}}
    ;
    nimStrDestroy(X60Qdc_5);
    nimStrDestroy(X60Qdc_4);
    nimStrDestroy(X60Qdc_3);
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);}
  X60QL_7: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_4);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_0);
  exc_0_sysvq0asl = X60QexitExc_14;
  return IL64(0);}
ErrorCode_0_sysvq0asl testFits_0_tesj9bdp71(Backend_0_dis5o5k5u1 backend_1){
  RefFile_0_ref3e1grm1 X60Qx_17 = parseReference_0_ref3e1grm1(logisticRegressionCases_0_log39fpzo1);
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_18 = toOpenArray_1_I95j6tz_con0ljxz8((&X60Qx_17.cases_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_18);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_2 = getQ_11_Iq4ir5q1X60Qbody_0_tesj9bdp71(X60Qx_18, X60Qii_0);
          {
            RefArray_0_ref3e1grm1 X60Qii_4 = arrayArg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 22529ull, .more_0 = NIM_NIL}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_5 = single_1_tesj9bdp71((&X60Qii_4), backend_1);
            if  (X60Qii_5.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
              exc_0_sysvq0asl = X60QexitExc_15;
              return X60Qii_5.fld_0;}
            ;
            RefArray_0_ref3e1grm1 X60Qii_6 = arrayArg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 30977ull, .more_0 = NIM_NIL}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_7 = single_1_tesj9bdp71((&X60Qii_6), backend_1);
            if  (X60Qii_7.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
              exc_0_sysvq0asl = X60QexitExc_16;
              return X60Qii_7.fld_0;}
            ;
            RefArg_0_ref3e1grm1 X60Qii_8 = arg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 107101190643973ull, .more_0 = NIM_NIL}
            );
            RefArg_0_ref3e1grm1 X60Qii_9 = arg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 7305808800595732990ull, .more_0 = (&strlit_0_I8109438712584922037_ans73xenm)}
            );
            RefArg_0_ref3e1grm1 X60Qii_10 = arg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 1819243523ull, .more_0 = NIM_NIL}
            );
            RefArg_0_ref3e1grm1 X60Qii_11 = arg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 8099007406746463742ull, .more_0 = (&strlit_0_I2803769751245238544_tes6ki73k1)}
            );
            LogisticRegression_0_logcha8zn1 X60Qii_12 = logisticRegression_0_logcha8zn1(X60Qii_8.floatValue_0, X60Qii_9.boolValue_0, X60Qii_10.floatValue_0, X60Qii_11.intValue_0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1 X60Qii_13 = fit_0_logcha8zn1((&X60Qii_12), X60Qii_5.fld_1, X60Qii_7.fld_1);
            if  (X60Qii_13.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
              exc_0_sysvq0asl = X60QexitExc_17;
              return X60Qii_13.fld_0;}
            ;
            RefArray_0_ref3e1grm1 X60Qii_14 = arrayArg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 2003136003ull, .more_0 = NIM_NIL}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_15 = single_1_tesj9bdp71((&X60Qii_14), backend_1);
            if  (X60Qii_15.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
              exc_0_sysvq0asl = X60QexitExc_18;
              return X60Qii_15.fld_0;}
            ;
            NB8 X60Qii_16 = eqQ_21_sysvq0asl((*X60Qii_2).label_0, (string_0_sysvq0asl){
              .bytes_0 = 3273665538327213566ull, .more_0 = (&strlit_0_I357461859542865720_tes6ki73k1)}
            );
            string_0_sysvq0asl X60Qii_17 = ampQ_3_sysvq0asl((*X60Qii_2).label_0, (string_0_sysvq0asl){
              .bytes_0 = 112585846497285ull, .more_0 = NIM_NIL}
            );
            RefArray_0_ref3e1grm1 X60Qii_18 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 439788462852ull, .more_0 = NIM_NIL}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_19 = single_1_tesj9bdp71((&X60Qii_18), backend_1);
            if  (X60Qii_19.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_19);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_18));
              nimStrDestroy(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
              exc_0_sysvq0asl = X60QexitExc_19;
              return X60Qii_19.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = near_0_tesj9bdp71(X60Qii_17, X60Qii_13.fld_1.coef_0, X60Qii_19.fld_1, 0.001);
            if  (X60QcanRaise_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_19);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_18));
              nimStrDestroy(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
              exc_0_sysvq0asl = X60QexitExc_20;
              return X60QcanRaise_0;}
            ;
            if  (X60Qii_16) {
              {
                string_0_sysvq0asl X60Qii_20 = ampQ_3_sysvq0asl((*X60Qii_2).label_0, (string_0_sysvq0asl){
                  .bytes_0 = 8391162094366236679ull, .more_0 = NIM_NIL}
                );
                RefArray_0_ref3e1grm1 X60Qii_21 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                  .bytes_0 = 4860636777472290046ull, .more_0 = (&strlit_0_I2426676091060453746_tes6ki73k1)}
                );
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_22 = single_1_tesj9bdp71((&X60Qii_21), backend_1);
                if  (X60Qii_22.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_22);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_21));
                  nimStrDestroy(X60Qii_20);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_19);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_18));
                  nimStrDestroy(X60Qii_17);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
                  exc_0_sysvq0asl = X60QexitExc_21;
                  return X60Qii_22.fld_0;}
                ;
                ErrorCode_0_sysvq0asl X60QcanRaise_1 = near_0_tesj9bdp71(X60Qii_20, X60Qii_13.fld_1.coef_0, X60Qii_22.fld_1, 0.0002);
                if  (X60QcanRaise_1) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_22);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_21));
                  nimStrDestroy(X60Qii_20);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_19);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_18));
                  nimStrDestroy(X60Qii_17);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
                  exc_0_sysvq0asl = X60QexitExc_22;
                  return X60QcanRaise_1;}
                ;
                if  ((!(X60Qii_13.fld_1.why_0 == IL64(1)))) {
                  {
                    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    );}}
                ;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_22);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_21));
                nimStrDestroy(X60Qii_20);}}
            ;
            string_0_sysvq0asl X60Qii_23 = ampQ_3_sysvq0asl((*X60Qii_2).label_0, (string_0_sysvq0asl){
              .bytes_0 = 7089055519258714366ull, .more_0 = (&strlit_0_I8254632576010382042_tesj9bdp71)}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_24 = predictProba_0_logcha8zn1((&X60Qii_13.fld_1), X60Qii_15.fld_1);
            if  (X60Qii_24.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_19);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_18));
              nimStrDestroy(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
              exc_0_sysvq0asl = X60QexitExc_23;
              return X60Qii_24.fld_0;}
            ;
            RefArray_0_ref3e1grm1 X60Qii_25 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 7593738997104537854ull, .more_0 = (&strlit_0_I6742021470827554472_tes6ki73k1)}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_26 = single_1_tesj9bdp71((&X60Qii_25), backend_1);
            if  (X60Qii_26.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_26);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_25));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_19);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_18));
              nimStrDestroy(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
              exc_0_sysvq0asl = X60QexitExc_24;
              return X60Qii_26.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = near_0_tesj9bdp71(X60Qii_23, X60Qii_24.fld_1, X60Qii_26.fld_1, 0.001);
            if  (X60QcanRaise_2) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_26);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_25));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_24);
              nimStrDestroy(X60Qii_23);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_19);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_18));
              nimStrDestroy(X60Qii_17);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
              exc_0_sysvq0asl = X60QexitExc_25;
              return X60QcanRaise_2;}
            ;
            {
              DType_0_dtyez3dct1 X60Qii_27 = dtype_0_bachjlq201(X60Qii_13.fld_1.intercept_0);
              if  ((!(X60Qii_27 == IL64(9)))) {
                {
                  goto X60Qii_31;}}
              ;
              {
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_28 = predict_0_logcha8zn1((&X60Qii_13.fld_1), X60Qii_15.fld_1);
                if  (X60Qii_28.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_28);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_26);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_25));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_24);
                  nimStrDestroy(X60Qii_23);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_19);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_18));
                  nimStrDestroy(X60Qii_17);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));
                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
                  exc_0_sysvq0asl = X60QexitExc_26;
                  return X60Qii_28.fld_0;}
                ;
                DType_0_dtyez3dct1 X60Qii_29 = dtype_0_bachjlq201(X60Qii_28.fld_1);
                DType_0_dtyez3dct1 X60Qii_30 = dtype_0_bachjlq201(X60Qii_7.fld_1);
                if  (X60Qii_29 == X60Qii_30) {
                  {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_28);
                    exc_0_sysvq0asl = X60QexitExc_27;
                    goto X60Qii_32;}}
                ;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_28);}
              X60Qii_31: ;
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}
            X60Qii_32: ;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_26);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_25));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_24);
            nimStrDestroy(X60Qii_23);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_19);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_18));
            nimStrDestroy(X60Qii_17);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_15);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71((&X60Qii_13));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_11));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_9));
            eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_8));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_7);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_6));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_5);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_18);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
  exc_0_sysvq0asl = X60QexitExc_28;
  return IL64(0);}
ErrorCode_0_sysvq0asl testLines_0_tesj9bdp71(Backend_0_dis5o5k5u1 backend_2){
  RefFile_0_ref3e1grm1 X60Qx_43 = parseReference_0_ref3e1grm1(linearRegressionCases_0_linoermpj);
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_44 = toOpenArray_1_I95j6tz_con0ljxz8((&X60Qx_43.cases_0));
  {
    NI64 X60Qii_33 = IL64(0);
    NI64 X60Qii_34 = len_6_Ijtdt35_con0ljxz8(X60Qx_44);
    if  (X60Qii_33 < X60Qii_34) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_35 = getQ_11_Iq4ir5q1X60Qbody_0_tesj9bdp71(X60Qx_44, X60Qii_33);
          {
            {
              {
                NB8 X60Qii_37 = eqQ_21_sysvq0asl((*X60Qii_35).label_0, (string_0_sysvq0asl){
                  .bytes_0 = 7310309144499413502ull, .more_0 = (&strlit_0_I16844499617123814129_tesj9bdp71)}
                );
                if  (X60Qii_37) {
                  {
                    goto X60Qii_39;}}
                ;
                {
                  NB8 X60Qii_38 = eqQ_21_sysvq0asl((*X60Qii_35).label_0, (string_0_sysvq0asl){
                    .bytes_0 = 7939113234524043262ull, .more_0 = (&strlit_0_I7318293480349977323_tesj9bdp71)}
                  );
                  if  ((!X60Qii_38)) {
                    {
                      goto X60Qii_40;}}
                  ;}
                X60Qii_39: ;
                goto X60Qii_55;}
              X60Qii_40: ;
              RefArg_0_ref3e1grm1 X60Qii_41 = arg_0_ref3e1grm1((&(*X60Qii_35)), (string_0_sysvq0asl){
                .bytes_0 = 7310589356893890302ull, .more_0 = (&strlit_0_I14737178648630953418_tesj9bdp71)}
              );
              LinearRegression_0_linvt8yul X60Qii_42 = linearRegression_0_linvt8yul(X60Qii_41.boolValue_0, 0.000001);
              RefArray_0_ref3e1grm1 X60Qii_43 = arrayArg_0_ref3e1grm1((&(*X60Qii_35)), (string_0_sysvq0asl){
                .bytes_0 = 22529ull, .more_0 = NIM_NIL}
              );
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_44 = single_1_tesj9bdp71((&X60Qii_43), backend_2);
              if  (X60Qii_44.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_44);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_43));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_41));
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
                exc_0_sysvq0asl = X60QexitExc_29;
                return X60Qii_44.fld_0;}
              ;
              RefArray_0_ref3e1grm1 X60Qii_45 = arrayArg_0_ref3e1grm1((&(*X60Qii_35)), (string_0_sysvq0asl){
                .bytes_0 = 30977ull, .more_0 = NIM_NIL}
              );
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_46 = single_1_tesj9bdp71((&X60Qii_45), backend_2);
              if  (X60Qii_46.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_46);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_44);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_43));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_41));
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
                exc_0_sysvq0asl = X60QexitExc_30;
                return X60Qii_46.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul X60Qii_47 = fit_0_linvt8yul(X60Qii_42, X60Qii_44.fld_1, X60Qii_46.fld_1);
              if  (X60Qii_47.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesj9bdp71((&X60Qii_47));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_46);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_44);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_43));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_41));
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
                exc_0_sysvq0asl = X60QexitExc_31;
                return X60Qii_47.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_48 = ampQ_3_sysvq0asl((*X60Qii_35).label_0, (string_0_sysvq0asl){
                .bytes_0 = 7163367069183910142ull, .more_0 = (&strlit_0_I11293385593826294199_tesj9bdp71)}
              );
              RefArray_0_ref3e1grm1 X60Qii_49 = arrayArg_0_ref3e1grm1((&(*X60Qii_35)), (string_0_sysvq0asl){
                .bytes_0 = 2003136003ull, .more_0 = NIM_NIL}
              );
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_50 = single_1_tesj9bdp71((&X60Qii_49), backend_2);
              if  (X60Qii_50.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_50);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_49));
                nimStrDestroy(X60Qii_48);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesj9bdp71((&X60Qii_47));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_46);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_44);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_43));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_41));
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
                exc_0_sysvq0asl = X60QexitExc_32;
                return X60Qii_50.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_51 = predict_0_linvt8yul((&X60Qii_47.fld_1), X60Qii_50.fld_1);
              if  (X60Qii_51.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_51);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_50);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_49));
                nimStrDestroy(X60Qii_48);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesj9bdp71((&X60Qii_47));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_46);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_44);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_43));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_41));
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
                exc_0_sysvq0asl = X60QexitExc_33;
                return X60Qii_51.fld_0;}
              ;
              RefArray_0_ref3e1grm1 X60Qii_52 = answer_0_ref3e1grm1((&(*X60Qii_35)), (string_0_sysvq0asl){
                .bytes_0 = 8386662811013640446ull, .more_0 = (&strlit_0_I3321167643848816501_tes6ki73k1)}
              );
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_53 = single_1_tesj9bdp71((&X60Qii_52), backend_2);
              if  (X60Qii_53.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_53);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_52));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_51);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_50);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_49));
                nimStrDestroy(X60Qii_48);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesj9bdp71((&X60Qii_47));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_46);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_44);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_43));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_41));
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
                exc_0_sysvq0asl = X60QexitExc_34;
                return X60Qii_53.fld_0;}
              ;
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = near_0_tesj9bdp71(X60Qii_48, X60Qii_51.fld_1, X60Qii_53.fld_1, 0.001);
              if  (X60QcanRaise_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_53);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_52));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_51);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_50);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_49));
                nimStrDestroy(X60Qii_48);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesj9bdp71((&X60Qii_47));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_46);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_45));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_44);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_43));
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_41));
                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
                exc_0_sysvq0asl = X60QexitExc_35;
                return X60QcanRaise_0;}
              ;
              DType_0_dtyez3dct1 X60Qii_54 = dtype_0_bachjlq201(X60Qii_47.fld_1.coef_0);
              if  ((!(X60Qii_54 == IL64(9)))) {
                {
                  failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                    .bytes_0 = 0ull, .more_0 = NIM_NIL}
                  );}}
              ;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_53);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_52));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_51);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_50);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_49));
              nimStrDestroy(X60Qii_48);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesj9bdp71((&X60Qii_47));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_46);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_45));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_44);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_43));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_41));}
            X60Qii_55: ;}
          X60Qii_33 = ((NI64)(X60Qii_33 + IL64(1)));}
        X60Qii_34 = len_6_Ijtdt35_con0ljxz8(X60Qx_44);
        if (!(X60Qii_33 < X60Qii_34)) break;}}
    ;
    X60Qii_36: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
  exc_0_sysvq0asl = X60QexitExc_36;
  return IL64(0);}
ErrorCode_0_sysvq0asl testDirections_0_tesj9bdp71(Backend_0_dis5o5k5u1 backend_3){
  RefFile_0_ref3e1grm1 X60Qx_62 = parseReference_0_ref3e1grm1(pcaCases_0_pcaup8pj61);
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_63 = toOpenArray_1_I95j6tz_con0ljxz8((&X60Qx_62.cases_0));
  {
    NI64 X60Qii_56 = IL64(0);
    NI64 X60Qii_57 = len_6_Ijtdt35_con0ljxz8(X60Qx_63);
    if  (X60Qii_56 < X60Qii_57) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_58 = getQ_11_Iq4ir5q1X60Qbody_0_tesj9bdp71(X60Qx_63, X60Qii_56);
          {
            PCA_0_pcahx4ucm X60Qii_60 = pca_1_pcahx4ucm(IL64(0), NIM_FALSE, IL64(0));
            RefArray_0_ref3e1grm1 X60Qii_61 = arrayArg_0_ref3e1grm1((&(*X60Qii_58)), (string_0_sysvq0asl){
              .bytes_0 = 22529ull, .more_0 = NIM_NIL}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_62 = single_1_tesj9bdp71((&X60Qii_61), backend_3);
            if  (X60Qii_62.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_37;
              return X60Qii_62.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm X60Qii_63 = fit_0_pcahx4ucm(X60Qii_60, X60Qii_62.fld_1);
            if  (X60Qii_63.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_38;
              return X60Qii_63.fld_0;}
            ;
            {
              DType_0_dtyez3dct1 X60Qii_64 = dtype_0_bachjlq201(X60Qii_63.fld_1.components_0);
              if  ((!(X60Qii_64 == IL64(9)))) {
                {
                  goto X60Qii_66;}}
              ;
              {
                DType_0_dtyez3dct1 X60Qii_65 = dtype_0_bachjlq201(X60Qii_63.fld_1.mean_0);
                if  (X60Qii_65 == IL64(9)) {
                  {
                    goto X60Qii_67;}}
                ;}
              X60Qii_66: ;
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}
            X60Qii_67: ;
            string_0_sysvq0asl X60Qii_68 = ampQ_3_sysvq0asl((*X60Qii_58).label_0, (string_0_sysvq0asl){
              .bytes_0 = 121364592533509ull, .more_0 = NIM_NIL}
            );
            RefArray_0_ref3e1grm1 X60Qii_69 = answer_0_ref3e1grm1((&(*X60Qii_58)), (string_0_sysvq0asl){
              .bytes_0 = 474080439556ull, .more_0 = NIM_NIL}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_70 = single_1_tesj9bdp71((&X60Qii_69), backend_3);
            if  (X60Qii_70.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_39;
              return X60Qii_70.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = near_0_tesj9bdp71(X60Qii_68, X60Qii_63.fld_1.mean_0, X60Qii_70.fld_1, 0.00001);
            if  (X60QcanRaise_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_40;
              return X60QcanRaise_0;}
            ;
            RefArray_0_ref3e1grm1 X60Qii_71 = answer_0_ref3e1grm1((&(*X60Qii_58)), (string_0_sysvq0asl){
              .bytes_0 = 7955997335097992702ull, .more_0 = (&strlit_0_I13525506450448731334_tesj9bdp71)}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_72 = single_1_tesj9bdp71((&X60Qii_71), backend_3);
            if  (X60Qii_72.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_72);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_41;
              return X60Qii_72.fld_0;}
            ;
            string_0_sysvq0asl X60Qii_73 = ampQ_3_sysvq0asl((*X60Qii_58).label_0, (string_0_sysvq0asl){
              .bytes_0 = 7233174018720997383ull, .more_0 = NIM_NIL}
            );
            seq_0_Iotb7mc_alg6wab0a X60Qii_74 = shape_0_bachjlq201(X60Qii_72.fld_1);
            NI64* X60Qii_75 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_74), IL64(0));
            NI64 X60Qii_76 = before_0_braz3ue8c((*X60Qii_75));
            HSlice_0_I6e0t4q1_ans73xenm X60Qii_77 = ___1_If4noih_ans73xenm(IL64(0), X60Qii_76);
            Index_0_braz3ue8c X60Qii_78 = toIndex_2_braz3ue8c(X60Qii_77);
            X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
              .a = {
                X60Qii_78}}
            ;
            openArray_0_Iud7g38_ans73xenm X60Qii_79 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_80 = index_0_braz3ue8c(X60Qii_63.fld_1.explainedVariance_0, X60Qii_79);
            if  (X60Qii_80.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_80);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_78));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_74);
              nimStrDestroy(X60Qii_73);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_72);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_42;
              return X60Qii_80.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = near_0_tesj9bdp71(X60Qii_73, X60Qii_80.fld_1, X60Qii_72.fld_1, 0.0001);
            if  (X60QcanRaise_1) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_80);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_78));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_74);
              nimStrDestroy(X60Qii_73);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_72);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_43;
              return X60QcanRaise_1;}
            ;
            PCA_0_pcahx4ucm X60Qii_81 = pca_1_pcahx4ucm(IL64(0), NIM_FALSE, IL64(0));
            RefArray_0_ref3e1grm1 X60Qii_82 = arrayArg_0_ref3e1grm1((&(*X60Qii_58)), (string_0_sysvq0asl){
              .bytes_0 = 22529ull, .more_0 = NIM_NIL}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_83 = single_1_tesj9bdp71((&X60Qii_82), IL64(0));
            if  (X60Qii_83.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_83);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_82));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_80);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_78));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_74);
              nimStrDestroy(X60Qii_73);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_72);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_44;
              return X60Qii_83.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm X60Qii_84 = fit_0_pcahx4ucm(X60Qii_81, X60Qii_83.fld_1);
            if  (X60Qii_84.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_83);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_82));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_80);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_78));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_74);
              nimStrDestroy(X60Qii_73);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_72);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_45;
              return X60Qii_84.fld_0;}
            ;
            string_0_sysvq0asl X60Qii_85 = ampQ_3_sysvq0asl((*X60Qii_58).label_0, (string_0_sysvq0asl){
              .bytes_0 = 8386658473162842366ull, .more_0 = (&strlit_0_I6485022530627114321_tesj9bdp71)}
            );
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_86 = to_0_bachjlq201(X60Qii_84.fld_1.components_0, backend_3);
            if  (X60Qii_86.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_86);
              nimStrDestroy(X60Qii_85);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_83);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_82));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_80);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_78));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_74);
              nimStrDestroy(X60Qii_73);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_72);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_46;
              return X60Qii_86.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = near_0_tesj9bdp71(X60Qii_85, X60Qii_63.fld_1.components_0, X60Qii_86.fld_1, 0.001);
            if  (X60QcanRaise_2) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_86);
              nimStrDestroy(X60Qii_85);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_83);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_82));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_80);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_78));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_74);
              nimStrDestroy(X60Qii_73);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_72);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
              exc_0_sysvq0asl = X60QexitExc_47;
              return X60QcanRaise_2;}
            ;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_86);
            nimStrDestroy(X60Qii_85);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_84));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_83);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_82));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_80);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_78));
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_74);
            nimStrDestroy(X60Qii_73);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_72);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_70);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_69));
            nimStrDestroy(X60Qii_68);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71((&X60Qii_63));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qii_62);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_61));}
          X60Qii_56 = ((NI64)(X60Qii_56 + IL64(1)));}
        X60Qii_57 = len_6_Ijtdt35_con0ljxz8(X60Qx_63);
        if (!(X60Qii_56 < X60Qii_57)) break;}}
    ;
    X60Qii_59: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
  exc_0_sysvq0asl = X60QexitExc_48;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cubic_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, seq_0_I2o7qlg1_ans73xenm args_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&result_3));
  result_3.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(x_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_88 = starQ_0_opeox9hqg(X60Qxc_2, X60Qxc_3);
  if  (X60Qx_88.fld_0) {
    result_3.fld_0 = X60Qx_88.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_88);
    exc_0_sysvq0asl = X60QexitExc_49;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_88.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_88.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_89 = starQ_0_opeox9hqg(X60Qtmp_3, X60Qxc_4);
  if  (X60Qx_89.fld_0) {
    result_3.fld_0 = X60Qx_89.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_88);
    exc_0_sysvq0asl = X60QexitExc_50;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_90 = starQ_4_opeox9hqg(IL64(2), X60Qxc_5);
  if  (X60Qx_90.fld_0) {
    result_3.fld_0 = X60Qx_90.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_90);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_88);
    exc_0_sysvq0asl = X60QexitExc_51;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qx_89.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_89.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qx_90.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_90.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_91 = minusQ_0_opeox9hqg(X60Qtmp_4, X60Qtmp_5);
  if  (X60Qx_91.fld_0) {
    result_3.fld_0 = X60Qx_91.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_90);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_88);
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_92 = getQ_8_I9q6vih1_ask5c81m5((&args_0), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qx_91.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_91.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_6 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((*X60Qx_92));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qtmp_6, X60Qxc_6);
  if  (X60QcanRaise_0.fld_0) {
    result_3.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_90);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_88);
    exc_0_sysvq0asl = X60QexitExc_53;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&result_3.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((*X60Qlhs_7));
  (*X60Qlhs_7) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_91);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_90);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_89);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_88);
  exc_0_sysvq0asl = X60QexitExc_54;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm valley_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, seq_0_I2o7qlg1_ans73xenm args_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_4;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&result_4));
  result_4.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_93 = getQ_8_I9q6vih1_ask5c81m5((&args_1), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_7 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(x_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_8 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((*X60Qx_93));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_94 = minusQ_0_opeox9hqg(X60Qxc_7, X60Qxc_8);
  if  (X60Qx_94.fld_0) {
    result_4.fld_0 = X60Qx_94.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_94);
    exc_0_sysvq0asl = X60QexitExc_55;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_95 = getQ_8_I9q6vih1_ask5c81m5((&args_1), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_9 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(x_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_10 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((*X60Qx_95));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_96 = minusQ_0_opeox9hqg(X60Qxc_9, X60Qxc_10);
  if  (X60Qx_96.fld_0) {
    result_4.fld_0 = X60Qx_96.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_94);
    exc_0_sysvq0asl = X60QexitExc_56;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = X60Qx_94.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_94.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_96.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_96.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_97 = starQ_0_opeox9hqg(X60Qtmp_8, X60Qtmp_9);
  if  (X60Qx_97.fld_0) {
    result_4.fld_0 = X60Qx_97.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_94);
    exc_0_sysvq0asl = X60QexitExc_57;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = X60Qx_97.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_97.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_2_opeox9hqg(X60Qtmp_10, IL64(2));
  if  (X60QcanRaise_0.fld_0) {
    result_4.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_94);
    exc_0_sysvq0asl = X60QexitExc_58;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_4.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((*X60Qlhs_11));
  (*X60Qlhs_11) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_97);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_96);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_94);
  exc_0_sysvq0asl = X60QexitExc_59;
  return result_4;}
ErrorCode_0_sysvq0asl testScipy_0_tesj9bdp71(Backend_0_dis5o5k5u1 backend_4){
  X60Qt_0_IAarrayAfS64ZS3_ask8eew22 X60QconstRefTemp_0 = (X60Qt_0_IAarrayAfS64ZS3_ask8eew22){
    .a = {
      1.0, 2.0, 5.0}}
  ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_98 = toOpenArray_0_Ibuvr5p_tes5qf0171((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm k_0 = asarray_1_Iun5roa1_tes0spfyb(X60Qx_98, IL64(9), backend_4);
  if  (k_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
    exc_0_sysvq0asl = X60QexitExc_60;
    return k_0.fld_0;}
  ;
  NB8 X60Qx_99 = has_0_bachjlq201(backend_4, IL64(1));
  if  (X60Qx_99) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_100 = zeros_5_funtz6gny(IL64(3), k_0.fld_1);
      if  (X60Qx_100.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_61;
        return X60Qx_100.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_12 = X60Qx_100.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_100.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_101 = plusQ_1_opeox9hqg(X60Qtmp_12, 1.5);
      if  (X60Qx_101.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_62;
        return X60Qx_101.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_102 = zeros_5_funtz6gny(IL64(3), k_0.fld_1);
      if  (X60Qx_102.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_63;
        return X60Qx_102.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = X60Qx_102.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_102.fld_1));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_103 = plusQ_1_opeox9hqg(X60Qtmp_13, 3.0);
      if  (X60Qx_103.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_64;
        return X60Qx_103.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_11 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0.fld_1);
      seq_0_I2o7qlg1_ans73xenm X60Qx_104 = atQ_0_Ivxdlj81_braz3ue8c((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c){
        .a = {
          X60Qxc_11}}
      );
      Tolerances_0_elef3abwb1 X60Qx_105 = tolerances_0_elef3abwb1(NAN, NAN, NAN, NAN);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1 X60Qx_106 = findRoot_0_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
        .fld_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrue_elef3abwb1)X60Qcthunk_0_tesj9bdp71), .fld_1 = NIM_NIL}
      , (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
        .fld_0 = X60Qx_101.fld_1, .fld_1 = X60Qx_103.fld_1}
      , X60Qx_104, (&X60Qx_105), IL64(-1));
      if  (X60Qx_106.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_65;
        return X60Qx_106.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* zero_0 = X60Qx_106.fld_1.x_0;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_106.fld_1.x_0));
      {
        DType_0_dtyez3dct1 X60Qx_109 = dtype_0_bachjlq201(zero_0);
        if  ((!(X60Qx_109 == IL64(9)))) {
          {
            goto X60QL_108;}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_12 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0.fld_1);
          seq_0_I2o7qlg1_ans73xenm X60Qx_110 = atQ_0_Ivxdlj81_braz3ue8c((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c){
            .a = {
              X60Qxc_12}}
          );
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_111 = cubic_0_tesj9bdp71(zero_0, X60Qx_110);
          if  (X60Qx_111.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_111);
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_110);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
            exc_0_sysvq0asl = X60QexitExc_66;
            return X60Qx_111.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_112 = abs_0_funtz6gny(X60Qx_111.fld_1);
          if  (X60Qx_112.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_112);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_111);
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_110);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
            exc_0_sysvq0asl = X60QexitExc_67;
            return X60Qx_112.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_113 = max_0_funtz6gny(X60Qx_112.fld_1, NIM_FALSE);
          if  (X60Qx_113.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_113);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_112);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_111);
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_110);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
            exc_0_sysvq0asl = X60QexitExc_68;
            return X60Qx_113.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_114 = number_0_ans73xenm(X60Qx_113.fld_1);
          if  (X60Qx_114.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_113);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_112);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_111);
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_110);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
            exc_0_sysvq0asl = X60QexitExc_69;
            return X60Qx_114.fld_0;}
          ;
          if  (X60Qx_114.fld_1 < 0.00001) {
            {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_113);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_112);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_111);
              eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_110);
              exc_0_sysvq0asl = X60QexitExc_70;
              goto X60QL_107;}}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_113);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_112);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_111);
          eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_110);}
        X60QL_108: ;
        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        );}
      X60QL_107: ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_13 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_115 = minusQ_1_opeox9hqg(X60Qxc_13, 3.0);
      if  (X60Qx_115.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_115);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_71;
        return X60Qx_115.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_14 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_116 = plusQ_1_opeox9hqg(X60Qxc_14, 0.5);
      if  (X60Qx_116.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_116);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_115);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_72;
        return X60Qx_116.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_15 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_117 = plusQ_1_opeox9hqg(X60Qxc_15, 2.0);
      if  (X60Qx_117.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_117);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_116);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_115);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_73;
        return X60Qx_117.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_16 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0.fld_1);
      seq_0_I2o7qlg1_ans73xenm X60Qx_118 = atQ_0_Ivxdlj81_braz3ue8c((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c){
        .a = {
          X60Qxc_16}}
      );
      Tolerances_0_elef3abwb1 X60Qx_119 = tolerances_0_elef3abwb1(NAN, NAN, NAN, NAN);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1 X60Qx_120 = findMinimum_0_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
        .fld_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrue_elef3abwb1)X60Qcthunk_1_tesj9bdp71), .fld_1 = NIM_NIL}
      , (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121){
        .fld_0 = X60Qx_115.fld_1, .fld_1 = X60Qx_116.fld_1, .fld_2 = X60Qx_117.fld_1}
      , X60Qx_118, (&X60Qx_119), IL64(100));
      if  (X60Qx_120.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tesj9bdp71((&X60Qx_120));
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_118);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_117);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_116);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_115);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_74;
        return X60Qx_120.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* low_0 = X60Qx_120.fld_1.x_0;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_120.fld_1.x_0));
      {
        DType_0_dtyez3dct1 X60Qx_123 = dtype_0_bachjlq201(low_0);
        if  ((!(X60Qx_123 == IL64(9)))) {
          {
            goto X60QL_122;}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_14 = low_0;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&low_0));
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_17 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0.fld_1);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_124 = minusQ_0_opeox9hqg(X60Qtmp_14, X60Qxc_17);
          if  (X60Qx_124.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_124);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(low_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tesj9bdp71((&X60Qx_120));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_118);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_117);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_116);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_115);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
            exc_0_sysvq0asl = X60QexitExc_75;
            return X60Qx_124.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_125 = abs_0_funtz6gny(X60Qx_124.fld_1);
          if  (X60Qx_125.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_125);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_124);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(low_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tesj9bdp71((&X60Qx_120));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_118);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_117);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_116);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_115);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
            exc_0_sysvq0asl = X60QexitExc_76;
            return X60Qx_125.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_126 = max_0_funtz6gny(X60Qx_125.fld_1, NIM_FALSE);
          if  (X60Qx_126.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_126);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_125);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_124);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(low_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tesj9bdp71((&X60Qx_120));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_118);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_117);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_116);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_115);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
            exc_0_sysvq0asl = X60QexitExc_77;
            return X60Qx_126.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_127 = number_0_ans73xenm(X60Qx_126.fld_1);
          if  (X60Qx_127.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_126);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_125);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_124);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(low_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tesj9bdp71((&X60Qx_120));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_118);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_117);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_116);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_115);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
            eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
            exc_0_sysvq0asl = X60QexitExc_78;
            return X60Qx_127.fld_0;}
          ;
          if  (X60Qx_127.fld_1 < 0.01) {
            {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_126);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_125);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_124);
              exc_0_sysvq0asl = X60QexitExc_79;
              goto X60QL_121;}}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_126);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_125);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_124);}
        X60QL_122: ;
        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        );}
      X60QL_121: ;
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(low_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tesj9bdp71((&X60Qx_120));
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_118);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_117);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_116);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_115);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(zero_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71((&X60Qx_106));
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_104);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_103);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_102);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_101);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_100);}}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_130 = expit_0_spe7ko8lg(k_0.fld_1);
    if  (X60Qx_130.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
      exc_0_sysvq0asl = X60QexitExc_80;
      return X60Qx_130.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_131 = dtype_0_bachjlq201(X60Qx_130.fld_1);
    if  ((!(X60Qx_131 == IL64(9)))) {
      {
        goto X60QL_129;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_132 = logExpit_0_spe7ko8lg(k_0.fld_1);
      if  (X60Qx_132.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_132);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_130);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_81;
        return X60Qx_132.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_133 = dtype_0_bachjlq201(X60Qx_132.fld_1);
      if  ((!(X60Qx_133 == IL64(9)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_132);
          exc_0_sysvq0asl = X60QexitExc_82;
          goto X60QL_129;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_132);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_134 = logsumexp_1_spe7ko8lg(k_0.fld_1);
      if  (X60Qx_134.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_134);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_130);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_83;
        return X60Qx_134.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_135 = dtype_0_bachjlq201(X60Qx_134.fld_1);
      if  (X60Qx_135 == IL64(9)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_134);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_130);
          exc_0_sysvq0asl = X60QexitExc_84;
          goto X60QL_128;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_134);}
    X60QL_129: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_130);}
  X60QL_128: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_136 = softmax_0_spe7ko8lg(k_0.fld_1, IL64(0));
  if  (X60Qx_136.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
    exc_0_sysvq0asl = X60QexitExc_85;
    return X60Qx_136.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_137 = dtype_0_bachjlq201(X60Qx_136.fld_1);
  if  ((!(X60Qx_137 == IL64(9)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm w_0 = lbfgs_0_opt6oz4ft1(k_0.fld_1, 0.00001, ((NF64)2.220446049250313e-9), IL64(15000), IL64(10), IL64(20), IL64(15000));
  if  (w_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
    exc_0_sysvq0asl = X60QexitExc_86;
    return w_0.fld_0;}
  ;
  if  (w_0.fld_1.why_0 == IL64(0)) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_18 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(w_0.fld_1.x_0);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_138 = minusQ_1_opeox9hqg(X60Qxc_18, 3.0);
        if  (X60Qx_138.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_138);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
          exc_0_sysvq0asl = X60QexitExc_87;
          return X60Qx_138.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_139 = roofQ_2_opeox9hqg(X60Qx_138.fld_1, IL64(2));
        if  (X60Qx_139.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_139);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_138);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
          exc_0_sysvq0asl = X60QexitExc_88;
          return X60Qx_139.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_140 = sum_0_funtz6gny(X60Qx_139.fld_1, NIM_FALSE);
        if  (X60Qx_140.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_140);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_139);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_138);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
          exc_0_sysvq0asl = X60QexitExc_89;
          return X60Qx_140.fld_0;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_141 = number_0_ans73xenm(X60Qx_140.fld_1);
        if  (X60Qx_141.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_140);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_139);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_138);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
          exc_0_sysvq0asl = X60QexitExc_90;
          return X60Qx_141.fld_0;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_19 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(w_0.fld_1.x_0);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_142 = minusQ_1_opeox9hqg(X60Qxc_19, 3.0);
        if  (X60Qx_142.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_142);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_140);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_139);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_138);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
          exc_0_sysvq0asl = X60QexitExc_91;
          return X60Qx_142.fld_0;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_15 = X60Qx_142.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&X60Qx_142.fld_1));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_143 = starQ_3_opeox9hqg(2.0, X60Qtmp_15);
        if  (X60Qx_143.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_143);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_142);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_140);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_139);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_138);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
          exc_0_sysvq0asl = X60QexitExc_92;
          return X60Qx_143.fld_0;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = tell_0_opt6oz4ft1((&w_0.fld_1), X60Qx_141.fld_1, X60Qx_143.fld_1);
        if  (X60QcanRaise_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_143);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_142);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_140);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_139);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_138);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
          exc_0_sysvq0asl = X60QexitExc_93;
          return X60QcanRaise_0;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_143);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_142);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_140);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_139);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_138);}
      if (!(w_0.fld_1.why_0 == IL64(0))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  {
    NB8 X60Qx_146 = success_0_opt6oz4ft1((&w_0.fld_1));
    if  ((!X60Qx_146)) {
      {
        goto X60QL_145;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_147 = dtype_0_bachjlq201(w_0.fld_1.x_0);
      if  ((!(X60Qx_147 == IL64(9)))) {
        {
          goto X60QL_145;}}
      ;}
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_16 = w_0.fld_1.x_0;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71((&w_0.fld_1.x_0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_148 = minusQ_1_opeox9hqg(X60Qtmp_16, 3.0);
      if  (X60Qx_148.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_148);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_94;
        return X60Qx_148.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_149 = abs_0_funtz6gny(X60Qx_148.fld_1);
      if  (X60Qx_149.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_148);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_95;
        return X60Qx_149.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_150 = max_0_funtz6gny(X60Qx_149.fld_1, NIM_FALSE);
      if  (X60Qx_150.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_150);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_148);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_96;
        return X60Qx_150.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_151 = number_0_ans73xenm(X60Qx_150.fld_1);
      if  (X60Qx_151.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_150);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_149);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_148);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
        exc_0_sysvq0asl = X60QexitExc_97;
        return X60Qx_151.fld_0;}
      ;
      if  (X60Qx_151.fld_1 < 0.00001) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_150);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_149);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_148);
          exc_0_sysvq0asl = X60QexitExc_98;
          goto X60QL_144;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_150);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_149);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_148);}
    X60QL_145: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_144: ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(1), IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_152 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_153 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_152, backend_4);
  if  (X60Qx_153.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
    exc_0_sysvq0asl = X60QexitExc_99;
    return X60Qx_153.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm X60Qx_154 = lbfgs_0_opt6oz4ft1(X60Qx_153.fld_1, 0.00001, ((NF64)2.220446049250313e-9), IL64(15000), IL64(10), IL64(20), IL64(15000));
  if  (X60Qx_154.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&X60Qx_154));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
    exc_0_sysvq0asl = X60QexitExc_100;
    return X60Qx_154.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_155 = dtype_0_bachjlq201(X60Qx_154.fld_1.x_0);
  DType_0_dtyez3dct1 X60Qx_156 = fitted_0_defnmf4di(IL64(10), backend_4);
  if  ((!(X60Qx_155 == X60Qx_156))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&X60Qx_154));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_153);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71((&w_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_136);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(k_0);
  exc_0_sysvq0asl = X60QexitExc_101;
  return IL64(0);}
ErrorCode_0_sysvq0asl testDefaults_0_tesj9bdp71(Backend_0_dis5o5k5u1 backend_5){
  NamespaceInfo_0_limlgyv5e1 X60Qx_157 = arrayNamespaceInfo_0_limlgyv5e1();
  DefaultDTypes_0_limlgyv5e1 all_0 = defaultDtypes_0_limlgyv5e1(X60Qx_157, backend_5);
  DType_0_dtyez3dct1 floats_0 = all_0.realFloating_0;
  DType_0_dtyez3dct1 ints_0 = all_0.integral_0;
  {
    DType_0_dtyez3dct1 X60Qx_160 = fitted_0_defnmf4di(IL64(10), backend_5);
    if  ((!(floats_0 == X60Qx_160))) {
      {
        goto X60QL_159;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_161 = fitted_0_defnmf4di(IL64(4), backend_5);
      if  ((!(ints_0 == X60Qx_161))) {
        {
          goto X60QL_159;}}
      ;}
    if  (all_0.indexing_0 == ints_0) {
      {
        goto X60QL_158;}}
    ;
    X60QL_159: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_158: ;
  X60Qt_0_IAarrayAiS64ZS3_ask8eew22 X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(3), IL64(1), IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_162 = toOpenArray_0_Iio9mtp_dir38pj6l((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm whole_0 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_162, backend_5);
  if  (whole_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_102;
    return whole_0.fld_0;}
  ;
  X60Qt_0_IAarrayAboolZS2_tes0qtkz8 X60QconstRefTemp_1 = (X60Qt_0_IAarrayAboolZS2_tes0qtkz8){
    .a = {
      NIM_TRUE, NIM_FALSE}}
  ;
  openArray_0_Ijejnmx1_funtz6gny X60Qx_163 = toOpenArray_0_Ivuqig1_tes0qtkz8((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bits_0 = asarray_0_I7qwem5_tesbhq5v41(X60Qx_163, backend_5);
  if  (bits_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_103;
    return bits_0.fld_0;}
  ;
  {
    DType_0_dtyez3dct1 X60Qx_166 = dtype_0_bachjlq201(whole_0.fld_1);
    if  ((!(X60Qx_166 == ints_0))) {
      {
        goto X60QL_165;}}
    ;
    {
      X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_2 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
        .a = {
          1.5}}
      ;
      openArray_0_I8jqt5c1_ask5c81m5 X60Qx_167 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_2));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_168 = asarray_0_I3vc22c1_ask8eew22(X60Qx_167, backend_5);
      if  (X60Qx_168.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_168);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_104;
        return X60Qx_168.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_169 = dtype_0_bachjlq201(X60Qx_168.fld_1);
      if  (X60Qx_169 == floats_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_168);
          exc_0_sysvq0asl = X60QexitExc_105;
          goto X60QL_164;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_168);}
    X60QL_165: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_164: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_172 = zeros_3_funtz6gny(IL64(3), backend_5);
    if  (X60Qx_172.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_172);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_106;
      return X60Qx_172.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_173 = dtype_0_bachjlq201(X60Qx_172.fld_1);
    if  ((!(X60Qx_173 == floats_0))) {
      {
        goto X60QL_171;}}
    ;
    {
      X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(2)}}
      ;
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_174 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_3));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_175 = full_3_funtz6gny(X60Qx_174, IL64(7), backend_5);
      if  (X60Qx_175.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_175);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_172);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_107;
        return X60Qx_175.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_176 = dtype_0_bachjlq201(X60Qx_175.fld_1);
      if  ((!(X60Qx_176 == ints_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_175);
          exc_0_sysvq0asl = X60QexitExc_108;
          goto X60QL_171;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_175);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_177 = eye_0_funtz6gny(IL64(2), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(0), backend_5);
      if  (X60Qx_177.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_177);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_172);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_109;
        return X60Qx_177.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_178 = dtype_0_bachjlq201(X60Qx_177.fld_1);
      if  (X60Qx_178 == floats_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_177);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_172);
          exc_0_sysvq0asl = X60QexitExc_110;
          goto X60QL_170;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_177);}
    X60QL_171: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_172);}
  X60QL_170: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_181 = arange_3_funtz6gny(IL64(4), backend_5);
    if  (X60Qx_181.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_181);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_111;
      return X60Qx_181.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_182 = dtype_0_bachjlq201(X60Qx_181.fld_1);
    if  ((!(X60Qx_182 == ints_0))) {
      {
        goto X60QL_180;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_183 = arange_6_funtz6gny(0.0, 1.0, 0.25, backend_5);
      if  (X60Qx_183.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_183);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_181);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_112;
        return X60Qx_183.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_184 = dtype_0_bachjlq201(X60Qx_183.fld_1);
      if  (X60Qx_184 == floats_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_183);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_181);
          exc_0_sysvq0asl = X60QexitExc_113;
          goto X60QL_179;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_183);}
    X60QL_180: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_181);}
  X60QL_179: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_185 = linspace_0_funtz6gny(0.0, 1.0, IL64(5), NIM_TRUE, backend_5);
  if  (X60Qx_185.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_114;
    return X60Qx_185.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_186 = dtype_0_bachjlq201(X60Qx_185.fld_1);
  if  ((!(X60Qx_186 == floats_0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_20 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0.fld_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_189 = slashQ_2_opeox9hqg(X60Qxc_20, IL64(2));
    if  (X60Qx_189.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_189);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_115;
      return X60Qx_189.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_190 = dtype_0_bachjlq201(X60Qx_189.fld_1);
    if  ((!(X60Qx_190 == floats_0))) {
      {
        goto X60QL_188;}}
    ;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_21 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0.fld_1);
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_22 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_191 = slashQ_0_opeox9hqg(X60Qxc_21, X60Qxc_22);
      if  (X60Qx_191.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_191);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_189);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_116;
        return X60Qx_191.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_192 = dtype_0_bachjlq201(X60Qx_191.fld_1);
      if  ((!(X60Qx_192 == floats_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_191);
          exc_0_sysvq0asl = X60QexitExc_117;
          goto X60QL_188;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_191);}
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_23 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_193 = plusQ_1_opeox9hqg(X60Qxc_23, 0.5);
      if  (X60Qx_193.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_193);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_189);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_118;
        return X60Qx_193.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_194 = dtype_0_bachjlq201(X60Qx_193.fld_1);
      if  ((!(X60Qx_194 == floats_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_193);
          exc_0_sysvq0asl = X60QexitExc_119;
          goto X60QL_188;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_193);}
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_24 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_195 = plusQ_2_opeox9hqg(X60Qxc_24, IL64(1));
      if  (X60Qx_195.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_195);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_189);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_120;
        return X60Qx_195.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_196 = dtype_0_bachjlq201(X60Qx_195.fld_1);
      if  (X60Qx_196 == ints_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_195);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_189);
          exc_0_sysvq0asl = X60QexitExc_121;
          goto X60QL_187;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_195);}
    X60QL_188: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_189);}
  X60QL_187: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_199 = mean_0_funtz6gny(whole_0.fld_1, NIM_FALSE);
    if  (X60Qx_199.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_199);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_122;
      return X60Qx_199.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_200 = dtype_0_bachjlq201(X60Qx_199.fld_1);
    if  ((!(X60Qx_200 == floats_0))) {
      {
        goto X60QL_198;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_201 = sum_0_funtz6gny(bits_0.fld_1, NIM_FALSE);
      if  (X60Qx_201.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_201);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_199);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_123;
        return X60Qx_201.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_202 = dtype_0_bachjlq201(X60Qx_201.fld_1);
      if  ((!(X60Qx_202 == ints_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_201);
          exc_0_sysvq0asl = X60QexitExc_124;
          goto X60QL_198;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_201);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_203 = sum_0_funtz6gny(whole_0.fld_1, NIM_FALSE);
      if  (X60Qx_203.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_203);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_199);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_125;
        return X60Qx_203.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_204 = dtype_0_bachjlq201(X60Qx_203.fld_1);
      if  ((!(X60Qx_204 == ints_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_203);
          exc_0_sysvq0asl = X60QexitExc_126;
          goto X60QL_198;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_203);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_205 = cumulativeSum_1_funtz6gny(whole_0.fld_1, NIM_FALSE);
      if  (X60Qx_205.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_205);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_199);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_127;
        return X60Qx_205.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_206 = dtype_0_bachjlq201(X60Qx_205.fld_1);
      if  (X60Qx_206 == ints_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_205);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_199);
          exc_0_sysvq0asl = X60QexitExc_128;
          goto X60QL_197;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_205);}
    X60QL_198: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_199);}
  X60QL_197: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_209 = argsort_0_bachjlq201(whole_0.fld_1, IL64(-1), NIM_FALSE, NIM_TRUE);
    if  (X60Qx_209.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_209);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_129;
      return X60Qx_209.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_210 = dtype_0_bachjlq201(X60Qx_209.fld_1);
    if  ((!(X60Qx_210 == ints_0))) {
      {
        goto X60QL_208;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_211 = argmax_0_funtz6gny(whole_0.fld_1, NIM_FALSE);
      if  (X60Qx_211.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_211);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_209);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_130;
        return X60Qx_211.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_212 = dtype_0_bachjlq201(X60Qx_211.fld_1);
      if  ((!(X60Qx_212 == ints_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_211);
          exc_0_sysvq0asl = X60QexitExc_131;
          goto X60QL_208;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_211);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22 X60Qx_213 = nonzero_0_funtz6gny(whole_0.fld_1);
      if  (X60Qx_213.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_0_tesj9bdp71(X60Qx_213);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_209);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_132;
        return X60Qx_213.fld_0;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_214 = getQ_8_I9q6vih1_ask5c81m5((&X60Qx_213.fld_1), IL64(0));
      DType_0_dtyez3dct1 X60Qx_215 = dtype_0_bachjlq201((*X60Qx_214));
      if  ((!(X60Qx_215 == ints_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_0_tesj9bdp71(X60Qx_213);
          exc_0_sysvq0asl = X60QexitExc_133;
          goto X60QL_208;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_0_tesj9bdp71(X60Qx_213);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_216 = countNonzero_0_funtz6gny(whole_0.fld_1, NIM_FALSE);
      if  (X60Qx_216.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_134 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_216);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_209);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_134;
        return X60Qx_216.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_217 = dtype_0_bachjlq201(X60Qx_216.fld_1);
      if  (X60Qx_217 == ints_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_135 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_216);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_209);
          exc_0_sysvq0asl = X60QexitExc_135;
          goto X60QL_207;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_216);}
    X60QL_208: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_209);}
  X60QL_207: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_220 = sort_0_bachjlq201(whole_0.fld_1, IL64(-1), NIM_FALSE, NIM_TRUE);
    if  (X60Qx_220.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_136 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_220);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_136;
      return X60Qx_220.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_221 = searchsorted_0_funtz6gny(X60Qx_220.fld_1, whole_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 499934129156ull, .more_0 = NIM_NIL}
    );
    if  (X60Qx_221.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_137 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_221);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_220);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_137;
      return X60Qx_221.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_222 = dtype_0_bachjlq201(X60Qx_221.fld_1);
    if  ((!(X60Qx_222 == ints_0))) {
      {
        goto X60QL_219;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm X60Qx_223 = uniqueCounts_0_funtz6gny(whole_0.fld_1);
      if  (X60Qx_223.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_138 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesj9bdp71(X60Qx_223);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_221);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_220);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_138;
        return X60Qx_223.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_224 = dtype_0_bachjlq201(X60Qx_223.fld_1.fld_1);
      if  (X60Qx_224 == ints_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_139 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesj9bdp71(X60Qx_223);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_221);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_220);
          exc_0_sysvq0asl = X60QexitExc_139;
          goto X60QL_218;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesj9bdp71(X60Qx_223);}
    X60QL_219: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_221);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_220);}
  X60QL_218: ;
  X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171 X60QconstRefTemp_4 = (X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171){
    .a = {
      (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(2), IL64(1)}}
      , (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(1), IL64(1)}}}}
  ;
  openArray_0_Iztnliv_tes5qf0171 X60Qx_225 = toOpenArray_0_I20q3ms_tes5qf0171((&X60QconstRefTemp_4));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_226 = asarray_0_Ik29vhn1_tes5qf0171(X60Qx_225, backend_5);
  if  (X60Qx_226.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_140 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_140;
    return X60Qx_226.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_227 = inv_0_deceqey121(X60Qx_226.fld_1);
  if  (X60Qx_227.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_141 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_141;
    return X60Qx_227.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_228 = dtype_0_bachjlq201(X60Qx_227.fld_1);
  if  ((!(X60Qx_228 == floats_0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_231 = randomState_0_ranycqv8i(IL64(0));
    if  (X60Qx_231.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_142 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_231);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_142;
      return X60Qx_231.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_232 = randomSample_2_ranycqv8i(X60Qx_231.fld_1, IL64(3), backend_5);
    if  (X60Qx_232.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_143 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_232);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_231);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_143;
      return X60Qx_232.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_233 = dtype_0_bachjlq201(X60Qx_232.fld_1);
    if  ((!(X60Qx_233 == floats_0))) {
      {
        goto X60QL_230;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_234 = randomState_0_ranycqv8i(IL64(0));
      if  (X60Qx_234.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_144 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_234);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_232);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_231);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_144;
        return X60Qx_234.fld_0;}
      ;
      X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(3)}}
      ;
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_235 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_5));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_236 = randint_6_ranycqv8i(X60Qx_234.fld_1, IL64(9), X60Qx_235, backend_5);
      if  (X60Qx_236.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_145 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_236);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_234);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_232);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_231);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_145;
        return X60Qx_236.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_237 = dtype_0_bachjlq201(X60Qx_236.fld_1);
      if  (X60Qx_237 == ints_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_146 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_236);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_234);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_232);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_231);
          exc_0_sysvq0asl = X60QexitExc_146;
          goto X60QL_229;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_236);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_234);}
    X60QL_230: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_232);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qx_231);}
  X60QL_229: ;
  X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_6 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      1.0}}
  ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_238 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_6));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_239 = asarray_1_Iun5roa1_tes0spfyb(X60Qx_238, IL64(9), backend_5);
  if  (X60Qx_239.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_147 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_147;
    return X60Qx_239.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_240 = resultType_0_limlgyv5e1(whole_0.fld_1, X60Qx_239.fld_1);
  if  (X60Qx_240.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_148 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_148;
    return X60Qx_240.fld_0;}
  ;
  if  ((!(X60Qx_240.fld_1 == floats_0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_243 = zeros_4_funtz6gny(IL64(3), IL64(9), backend_5);
    if  (X60Qx_243.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_149 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_243);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_149;
      return X60Qx_243.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_244 = dtype_0_bachjlq201(X60Qx_243.fld_1);
    if  ((!(X60Qx_244 == IL64(9)))) {
      {
        goto X60QL_242;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_245 = astype_0_bachjlq201(whole_0.fld_1, IL64(9), NIM_TRUE);
      if  (X60Qx_245.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_150 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_245);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_243);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_150;
        return X60Qx_245.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_246 = dtype_0_bachjlq201(X60Qx_245.fld_1);
      if  (X60Qx_246 == IL64(9)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_151 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_245);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_243);
          exc_0_sysvq0asl = X60QexitExc_151;
          goto X60QL_241;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_245);}
    X60QL_242: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_243);}
  X60QL_241: ;
  NB8 X60Qx_247 = held_0_defnmf4di(IL64(10), backend_5);
  if  (X60Qx_247) {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_152 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
      exc_0_sysvq0asl = X60QexitExc_152;
      return IL64(0);}}
  ;
  {
    NamespaceInfo_0_limlgyv5e1 X60Qx_250 = arrayNamespaceInfo_0_limlgyv5e1();
    seq_0_I0u83w21_con0ljxz8 X60Qx_251 = dtypes_1_limlgyv5e1(X60Qx_250, backend_5);
    seq_0_I0u83w21_con0ljxz8 X60Qx_252 = atQ_0_Izzeeq51_tesj9bdp71((X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S4_tesj9bdp71){
      .a = {
        IL64(0), IL64(3), IL64(7), IL64(9)}}
    );
    NB8 X60Qx_253 = eqQ_25_Ivgxxeo_tesj9bdp71(X60Qx_251, X60Qx_252);
    if  ((!X60Qx_253)) {
      {
        goto X60QL_249;}}
    ;
    if  ((!(floats_0 == IL64(9)))) {
      {
        goto X60QL_249;}}
    ;
    if  (ints_0 == IL64(3)) {
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_153 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_252);
        eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_251);
        exc_0_sysvq0asl = X60QexitExc_153;
        goto X60QL_248;}}
    ;
    X60QL_249: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_252);
    eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_251);}
  X60QL_248: ;
  {
    NB8 failed_0 = NIM_FALSE;
    ErrorCode_0_sysvq0asl X60Qcode_6;
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_256 = zeros_4_funtz6gny(IL64(3), IL64(10), backend_5);
        if  (X60Qx_256.fld_0) {
          X60Qcode_6 = X60Qx_256.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_154 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_256);
          exc_0_sysvq0asl = X60QexitExc_154;
          goto X60Qexlab_0;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_256);}}
    goto X60Qexend_1;
    X60Qexlab_0: ;
    {
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_6 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
        exc_0_sysvq0asl = NIM_NIL;
        if  ((!(X60Qerr_6 != NIM_NIL))) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qcz_4: ;
        NB8 X60Qxc_25;
        Rtti_0_sysvq0asl* X60QvtableTemp_0;
        if  (((void*)X60Qerr_6) == NIM_NIL) {
          X60Qxc_25 = NIM_TRUE;}
        else {
          X60QvtableTemp_0 = (*X60Qerr_6).d_00.Q.vt_00;
          NB8 X60Qxc_26;
          if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
            X60Qxc_26 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
          else {
            X60Qxc_26 = NIM_FALSE;}
          ;
          X60Qxc_25 = X60Qxc_26;}
        ;
        if  ((!X60Qxc_25)) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qct_1: ;
        {
          failed_0 = NIM_TRUE;}
        goto XC2QXB4Qce_2;
        XC2QXB4Qcl_3: ;
        {
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          exc_0_sysvq0asl = X60Qerr_6;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_155 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
          exc_0_sysvq0asl = X60QexitExc_155;
          return X60Qcode_6;}
        XC2QXB4Qce_2: ;
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qerr_6);}}
    X60Qexend_1: ;
    if  ((!failed_0)) {
      {
        goto X60QL_255;}}
    ;
    {
      NB8 failed_1 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_7;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_257 = astype_0_bachjlq201(whole_0.fld_1, IL64(4), NIM_TRUE);
          if  (X60Qx_257.fld_0) {
            X60Qcode_7 = X60Qx_257.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_156 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_257);
            exc_0_sysvq0asl = X60QexitExc_156;
            goto X60Qexlab_2;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_257);}}
      goto X60Qexend_3;
      X60Qexlab_2: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_7 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_7 != NIM_NIL))) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qcz_8: ;
          NB8 X60Qxc_27;
          Rtti_0_sysvq0asl* X60QvtableTemp_1;
          if  (((void*)X60Qerr_7) == NIM_NIL) {
            X60Qxc_27 = NIM_TRUE;}
          else {
            X60QvtableTemp_1 = (*X60Qerr_7).d_00.Q.vt_00;
            NB8 X60Qxc_28;
            if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
              X60Qxc_28 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_28 = NIM_FALSE;}
            ;
            X60Qxc_27 = X60Qxc_28;}
          ;
          if  ((!X60Qxc_27)) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qct_5: ;
          {
            failed_1 = NIM_TRUE;}
          goto XC2QXB4Qce_6;
          XC2QXB4Qcl_7: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_7;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_157 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
            exc_0_sysvq0asl = X60QexitExc_157;
            return X60Qcode_7;}
          XC2QXB4Qce_6: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qerr_7);}}
      X60Qexend_3: ;
      if  ((!failed_1)) {
        {
          goto X60QL_255;}}
      ;}
    {
      NB8 failed_2 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_8;
      {
        {
          X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_7 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
            .a = {
              1.0}}
          ;
          openArray_0_I8jqt5c1_ask5c81m5 X60Qx_258 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_7));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_259 = asarray_1_Iun5roa1_tes0spfyb(X60Qx_258, IL64(10), backend_5);
          if  (X60Qx_259.fld_0) {
            X60Qcode_8 = X60Qx_259.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_158 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_259);
            exc_0_sysvq0asl = X60QexitExc_158;
            goto X60Qexlab_4;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_259);}}
      goto X60Qexend_5;
      X60Qexlab_4: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_8 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_8 != NIM_NIL))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_12: ;
          NB8 X60Qxc_29;
          Rtti_0_sysvq0asl* X60QvtableTemp_2;
          if  (((void*)X60Qerr_8) == NIM_NIL) {
            X60Qxc_29 = NIM_TRUE;}
          else {
            X60QvtableTemp_2 = (*X60Qerr_8).d_00.Q.vt_00;
            NB8 X60Qxc_30;
            if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
              X60Qxc_30 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_30 = NIM_FALSE;}
            ;
            X60Qxc_29 = X60Qxc_30;}
          ;
          if  ((!X60Qxc_29)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            failed_2 = NIM_TRUE;}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_8;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_159 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
            exc_0_sysvq0asl = X60QexitExc_159;
            return X60Qcode_8;}
          XC2QXB4Qce_10: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qerr_8);}}
      X60Qexend_5: ;
      if  (failed_2) {
        {
          goto X60QL_254;}}
      ;}
    X60QL_255: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_254: ;
  {
    NB8 failed_3 = NIM_FALSE;
    ErrorCode_0_sysvq0asl X60Qcode_9;
    {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_262 = X27Qj_0_comvc20t91((string_0_sysvq0asl){
          .bytes_0 = 12801ull, .more_0 = NIM_NIL}
        );
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_263 = plusQ_4_comvc20t91(IL64(1), X60Qx_262);
        X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1 X60QconstRefTemp_8 = (X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1){
          .a = {
            X60Qx_263}}
        ;
        openArray_0_Is9op9a_funtz6gny X60Qx_264 = toOpenArray_0_Ie3bg181_tesj9bdp71((&X60QconstRefTemp_8));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_265 = asarray_0_Ivlqqub1_tes4tkhti1(X60Qx_264, backend_5);
        if  (X60Qx_265.fld_0) {
          X60Qcode_9 = X60Qx_265.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_160 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_265);
          exc_0_sysvq0asl = X60QexitExc_160;
          goto X60Qexlab_6;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_265);}}
    goto X60Qexend_7;
    X60Qexlab_6: ;
    {
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_9 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
        exc_0_sysvq0asl = NIM_NIL;
        if  ((!(X60Qerr_9 != NIM_NIL))) {
          goto XC2QXB4Qcl_15;}
        ;
        XC2QXB4Qcz_16: ;
        NB8 X60Qxc_31;
        Rtti_0_sysvq0asl* X60QvtableTemp_3;
        if  (((void*)X60Qerr_9) == NIM_NIL) {
          X60Qxc_31 = NIM_TRUE;}
        else {
          X60QvtableTemp_3 = (*X60Qerr_9).d_00.Q.vt_00;
          NB8 X60Qxc_32;
          if  (IL64(2) < (*X60QvtableTemp_3).dl_0) {
            X60Qxc_32 = ((*X60QvtableTemp_3).dy_0[IL64(2)] == 3844623395ull);}
          else {
            X60Qxc_32 = NIM_FALSE;}
          ;
          X60Qxc_31 = X60Qxc_32;}
        ;
        if  ((!X60Qxc_31)) {
          goto XC2QXB4Qcl_15;}
        ;
        XC2QXB4Qct_13: ;
        {
          failed_3 = NIM_TRUE;}
        goto XC2QXB4Qce_14;
        XC2QXB4Qcl_15: ;
        {
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          exc_0_sysvq0asl = X60Qerr_9;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_161 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
          exc_0_sysvq0asl = X60QexitExc_161;
          return X60Qcode_9;}
        XC2QXB4Qce_14: ;
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qerr_9);}}
    X60Qexend_7: ;
    if  ((!failed_3)) {
      {
        goto X60QL_261;}}
    ;
    {
      NB8 failed_4 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_10;
      {
        {
          X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_9 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
            .a = {
              1.0}}
          ;
          openArray_0_I8jqt5c1_ask5c81m5 X60Qx_266 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_9));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_267 = asarray_0_I3vc22c1_ask8eew22(X60Qx_266, IL64(0));
          if  (X60Qx_267.fld_0) {
            X60Qcode_10 = X60Qx_267.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_162 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_267);
            exc_0_sysvq0asl = X60QexitExc_162;
            goto X60Qexlab_8;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_268 = to_0_bachjlq201(X60Qx_267.fld_1, backend_5);
          if  (X60Qx_268.fld_0) {
            X60Qcode_10 = X60Qx_268.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_163 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_268);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_267);
            exc_0_sysvq0asl = X60QexitExc_163;
            goto X60Qexlab_8;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_268);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_267);}}
      goto X60Qexend_9;
      X60Qexlab_8: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_10 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_10 != NIM_NIL))) {
            goto XC2QXB4Qcl_19;}
          ;
          XC2QXB4Qcz_20: ;
          NB8 X60Qxc_33;
          Rtti_0_sysvq0asl* X60QvtableTemp_4;
          if  (((void*)X60Qerr_10) == NIM_NIL) {
            X60Qxc_33 = NIM_TRUE;}
          else {
            X60QvtableTemp_4 = (*X60Qerr_10).d_00.Q.vt_00;
            NB8 X60Qxc_34;
            if  (IL64(2) < (*X60QvtableTemp_4).dl_0) {
              X60Qxc_34 = ((*X60QvtableTemp_4).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_34 = NIM_FALSE;}
            ;
            X60Qxc_33 = X60Qxc_34;}
          ;
          if  ((!X60Qxc_33)) {
            goto XC2QXB4Qcl_19;}
          ;
          XC2QXB4Qct_17: ;
          {
            failed_4 = NIM_TRUE;}
          goto XC2QXB4Qce_18;
          XC2QXB4Qcl_19: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_10;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_164 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
            exc_0_sysvq0asl = X60QexitExc_164;
            return X60Qcode_10;}
          XC2QXB4Qce_18: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qerr_10);}}
      X60Qexend_9: ;
      if  (failed_4) {
        {
          goto X60QL_260;}}
      ;}
    X60QL_261: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_260: ;
  X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_10 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      1.5}}
  ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_269 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_10));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_270 = asarray_0_I3vc22c1_ask8eew22(X60Qx_269, IL64(0));
  if  (X60Qx_270.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_165 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_270);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_165;
    return X60Qx_270.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_271 = astype_0_bachjlq201(X60Qx_270.fld_1, IL64(9), NIM_TRUE);
  if  (X60Qx_271.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_166 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_271);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_270);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_166;
    return X60Qx_271.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_272 = to_0_bachjlq201(X60Qx_271.fld_1, backend_5);
  if  (X60Qx_272.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_167 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_272);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_271);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_270);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_167;
    return X60Qx_272.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_273 = dollarQ_0_bachjlq201(X60Qx_272.fld_1);
  NB8 X60Qx_274 = eqQ_21_sysvq0asl(X60Qx_273, (string_0_sysvq0asl){
    .bytes_0 = 102482989636357ull, .more_0 = NIM_NIL}
  );
  if  ((!X60Qx_274)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NI64 big_0 = ((NI64)(IL64(1) << IL64(30)));
  seq_0_Iotb7mc_alg6wab0a X60Qx_275 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      big_0}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_276 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_275));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_277 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_276, backend_5);
  if  (X60Qx_277.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_168 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_277);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_275);
    nimStrDestroy(X60Qx_273);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_272);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_271);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_270);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
    exc_0_sysvq0asl = X60QexitExc_168;
    return X60Qx_277.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_278 = dollarQ_0_bachjlq201(X60Qx_277.fld_1);
  NB8 X60Qx_279 = eqQ_21_sysvq0asl(X60Qx_278, (string_0_sysvq0asl){
    .bytes_0 = 3762532325816097790ull, .more_0 = (&strlit_0_I6692862006994137564_tesj9bdp71)}
  );
  if  ((!X60Qx_279)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  if  (((NI64)IL64(4294967296)) < ((NI64)((NI64)IL64(9223372036854775807)))) {
    {
      big_0 = ((NI64)(big_0 * IL64(8)));
      NB8 failed_5 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_11;
      {
        {
          seq_0_Iotb7mc_alg6wab0a X60Qx_280 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
            .a = {
              big_0}}
          );
          openArray_0_Ij9i6zj_alg6wab0a X60Qx_281 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_280));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_282 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_281, backend_5);
          if  (X60Qx_282.fld_0) {
            X60Qcode_11 = X60Qx_282.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_169 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_282);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_280);
            exc_0_sysvq0asl = X60QexitExc_169;
            goto X60Qexlab_10;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_282);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_280);}}
      goto X60Qexend_11;
      X60Qexlab_10: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_11 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_11 != NIM_NIL))) {
            goto XC2QXB4Qcl_23;}
          ;
          XC2QXB4Qcz_24: ;
          NB8 X60Qxc_35;
          Rtti_0_sysvq0asl* X60QvtableTemp_5;
          if  (((void*)X60Qerr_11) == NIM_NIL) {
            X60Qxc_35 = NIM_TRUE;}
          else {
            X60QvtableTemp_5 = (*X60Qerr_11).d_00.Q.vt_00;
            NB8 X60Qxc_36;
            if  (IL64(2) < (*X60QvtableTemp_5).dl_0) {
              X60Qxc_36 = ((*X60QvtableTemp_5).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_36 = NIM_FALSE;}
            ;
            X60Qxc_35 = X60Qxc_36;}
          ;
          if  ((!X60Qxc_35)) {
            goto XC2QXB4Qcl_23;}
          ;
          XC2QXB4Qct_21: ;
          {
            failed_5 = NIM_TRUE;}
          goto XC2QXB4Qce_22;
          XC2QXB4Qcl_23: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_11;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_170 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qx_278);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_277);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_275);
            nimStrDestroy(X60Qx_273);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_272);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_271);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_270);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
            exc_0_sysvq0asl = X60QexitExc_170;
            return X60Qcode_11;}
          XC2QXB4Qce_22: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qerr_11);}}
      X60Qexend_11: ;
      if  ((!failed_5)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;}}
  ;
  string_0_sysvq0asl said_0 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  ErrorCode_0_sysvq0asl X60Qcode_12;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_283 = zeros_4_funtz6gny(IL64(3), IL64(10), backend_5);
      if  (X60Qx_283.fld_0) {
        X60Qcode_12 = X60Qx_283.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_171 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_283);
        exc_0_sysvq0asl = X60QexitExc_171;
        goto X60Qexlab_12;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_283);}}
  goto X60Qexend_13;
  X60Qexlab_12: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_12 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_12 != NIM_NIL))) {
        goto XC2QXB4Qcl_27;}
      ;
      XC2QXB4Qcz_28: ;
      NB8 X60Qxc_37;
      Rtti_0_sysvq0asl* X60QvtableTemp_6;
      if  (((void*)X60Qerr_12) == NIM_NIL) {
        X60Qxc_37 = NIM_TRUE;}
      else {
        X60QvtableTemp_6 = (*X60Qerr_12).d_00.Q.vt_00;
        NB8 X60Qxc_38;
        if  (IL64(2) < (*X60QvtableTemp_6).dl_0) {
          X60Qxc_38 = ((*X60QvtableTemp_6).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_38 = NIM_FALSE;}
        ;
        X60Qxc_37 = X60Qxc_38;}
      ;
      if  ((!X60Qxc_37)) {
        goto XC2QXB4Qcl_27;}
      ;
      XC2QXB4Qct_25: ;
      {
        X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_12);
        said_0 = nimStrDup((*e_0).d_00.Q.msg_0);}
      goto XC2QXB4Qce_26;
      XC2QXB4Qcl_27: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_12;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_172 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(said_0);
        nimStrDestroy(X60Qx_278);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_277);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_275);
        nimStrDestroy(X60Qx_273);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_272);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_271);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_270);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
        exc_0_sysvq0asl = X60QexitExc_172;
        return X60Qcode_12;}
      XC2QXB4Qce_26: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qerr_12);}}
  X60Qexend_13: ;
  string_0_sysvq0asl X60Qdc_13 = name_0_bachjlq201(backend_5);
  NI64 X60Qx_284 = len_4_sysvq0asl(X60Qdc_13);
  string_0_sysvq0asl X60Qdc_14 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_284 + IL64(66))));
  add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
    .bytes_0 = 7161112773775619326ull, .more_0 = (&strlit_0_I11613069508154359972_braz3ue8c)}
  );
  add_2_sysvq0asl((&X60Qdc_14), X60Qdc_13);
  add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
    .bytes_0 = 8029390865575715070ull, .more_0 = (&strlit_0_I10821970878138219887_tesj9bdp71)}
  );
  NB8 X60Qx_285 = eqQ_21_sysvq0asl(said_0, X60Qdc_14);
  if  ((!X60Qx_285)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_173 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  nimStrDestroy(X60Qdc_14);
  nimStrDestroy(X60Qdc_13);
  nimStrDestroy(said_0);
  nimStrDestroy(X60Qx_278);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_277);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_275);
  nimStrDestroy(X60Qx_273);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_272);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_271);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_270);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_239);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_227);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_226);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qx_185);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(bits_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(whole_0);
  exc_0_sysvq0asl = X60QexitExc_173;
  return IL64(0);}
ErrorCode_0_sysvq0asl main_0_tesj9bdp71(void){
  {
    Backend_0_dis5o5k5u1 X60Qii_87 = IL64(0);
    while  (NIM_TRUE) {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = testDefaults_0_tesj9bdp71(X60Qii_87);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = testFits_0_tesj9bdp71(X60Qii_87);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = testLines_0_tesj9bdp71(X60Qii_87);
        if  (X60QcanRaise_2) {
          return X60QcanRaise_2;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_3 = testDirections_0_tesj9bdp71(X60Qii_87);
        if  (X60QcanRaise_3) {
          return X60QcanRaise_3;}
        ;
        ErrorCode_0_sysvq0asl X60QcanRaise_4 = testScipy_0_tesj9bdp71(X60Qii_87);
        if  (X60QcanRaise_4) {
          return X60QcanRaise_4;}
        ;}
      if  (X60Qii_87 == IL64(2)) {
        {
          goto X60Qii_88;}}
      ;
      X60Qii_87 = ((Backend_0_dis5o5k5u1)(X60Qii_87 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_88: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I2clu8h1_tesj9bdp71(X60Qt_0_IAarrayAfS64ZS1_ask8eew22* x_30){
  openArray_0_I8jqt5c1_ask5c81m5 result_47;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_47 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_47 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = ((NF64*)(&(*x_30))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_47;}
seq_0_I0u83w21_con0ljxz8 atQ_0_Izzeeq51_tesj9bdp71(X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S4_tesj9bdp71 a_17){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I0u83w21_con0ljxz8 result_58;
  {
    NI64 sizeX60QbX60Qh_192 = ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_192 == IL64(0)) {
        result_58 = (seq_0_I0u83w21_con0ljxz8){
          .len_0 = sizeX60QbX60Qh_192, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_194;
        {
          {
            NI64 X60QconstRefTempX60Qh_200;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_192, sizeof(DType_0_dtyez3dct1), &X60QconstRefTempX60Qh_200);
            memSizeX60Qh_194 = X60QconstRefTempX60Qh_200;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_202;}
            ;
            XC2QXB4QczX60Qh_201: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_192))) {
              goto XC2QXB4QceX60Qh_203;}
            ;
            XC2QXB4QctX60Qh_202: ;
            {
              memSizeX60Qh_194 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_203: ;
            returnLabelX60Qh_204: ;}}
        void* X60QxX60Qh_195 = alloc_1_sysvq0asl(memSizeX60Qh_194);
        result_58 = (seq_0_I0u83w21_con0ljxz8){
          .len_0 = sizeX60QbX60Qh_192, .data_0 = ((DType_0_dtyez3dct1*)X60QxX60Qh_195)}
        ;
        if  ((!(result_58.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_196 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_58.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_194);}
        ;}
      ;
      returnLabelX60Qh_197: ;}}
  if  ((!(result_58.data_0 == NIM_NIL))) {
    NI64 i_6 = IL64(0);
    if  (i_6 < ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_58.data_0[i_6] = a_17.a[((NI)((NI64)(i_6 + ((NI64)((NI64)IL64(0))))))];
        i_6 = ((NI64)(i_6 + IL64(1)));
        if (!(i_6 < ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_58;}
NB8 eqQ_25_Ivgxxeo_tesj9bdp71(seq_0_I0u83w21_con0ljxz8 x_36, seq_0_I0u83w21_con0ljxz8 y_2){
  NB8 result_59;
  if  ((!(x_36.len_0 == y_2.len_0))) {
    {
      return NIM_FALSE;}}
  ;
  DType_0_dtyez3dct1* X60Qx_298;
  {
    {
      X60Qx_298 = y_2.data_0;
      returnLabelX60Qh_207: ;}}
  DType_0_dtyez3dct1* X60Qx_299;
  {
    {
      X60Qx_299 = x_36.data_0;
      returnLabelX60Qh_210: ;}}
  if  (X60Qx_298 == X60Qx_299) {
    {
      return NIM_TRUE;}}
  ;
  {
    NI64 X60Qlf_10 = IL64(0);
    NI64 X60Qii_89 = X60Qlf_10;
    if  (X60Qii_89 < x_36.len_0) {
      while  (NIM_TRUE) {
        {
          {
            DType_0_dtyez3dct1* X60Qii_91;
            {
              {
                X60Qii_91 = (&(*(&x_36)).data_0[X60Qii_89]);
                returnLabelX60Qh_214: ;}}
            DType_0_dtyez3dct1* X60Qii_92;
            {
              {
                X60Qii_92 = (&(*(&y_2)).data_0[X60Qii_89]);
                returnLabelX60Qh_218: ;}}
            if  ((!((*X60Qii_91) == (*X60Qii_92)))) {
              {
                return NIM_FALSE;}}
            ;}
          X60Qii_89 = ((NI64)(X60Qii_89 + IL64(1)));}
        if (!(X60Qii_89 < x_36.len_0)) break;}}
    ;
    X60Qii_90: ;}
  XC2QXB4Qlx_1: ;
  return NIM_TRUE;}
static inline openArray_0_Is9op9a_funtz6gny toOpenArray_0_Ie3bg181_tesj9bdp71(X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1* x_37){
  openArray_0_Is9op9a_funtz6gny result_62;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_62 = (openArray_0_Is9op9a_funtz6gny){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_62 = (openArray_0_Is9op9a_funtz6gny){
        .a_0 = ((Complex_0_Ilfacl51_ask5c81m5*)(&(*x_37))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_62;}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesj9bdp71(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_40, NI64 idxX60Qb_1){
  RefCase_0_ref3e1grm1* result_78;
  result_78 = (&xX60Qb_40.a_0[idxX60Qb_1]);
  return result_78;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_960 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_960) = NIM_NIL;
      returnLabelX60Qh_961: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_962 = dest_0.fld_1;
    {
      if  (destX60Qh_962) {
        NB8 X60QxX60Qh_963 = arcDec_0_sysvq0asl((&(*destX60Qh_962).r_00));
        if  (X60QxX60Qh_963) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_962).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_962);}
        ;}
      ;
      returnLabelX60Qh_964: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesj9bdp71(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_logcha8zn1* dest_0){
  eQdestroyQ_SX46ittedX4cogisticX52egressionX2e0X2elogcha8zn1_0_logcha8zn1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul* dest_0){
  eQdestroyQ_SX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_linvt8yul((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm* dest_0){
  eQdestroyQ_SX46ittedX50X43X41X2e0X2epcahx4ucm_0_pcahx4ucm((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1* dest_0){
  eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1* dest_0){
  eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm* dest_0){
  eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22 dest_0){
  eQdestroy_1_Iqer3mv1_ans73xenm(dest_0.fld_1);}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAR0ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZArefSR43_ans73xenm dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_965 = dest_0.fld_1;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_967 = destX60Qh_965.fld_0;
        {
          if  (destX60Qh_967) {
            NB8 X60QxX60Qh_968 = arcDec_0_sysvq0asl((&(*destX60Qh_967).r_00));
            if  (X60QxX60Qh_968) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_967).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_967);}
            ;}
          ;
          returnLabelX60Qh_969: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_970 = destX60Qh_965.fld_1;
        {
          if  (destX60Qh_970) {
            NB8 X60QxX60Qh_971 = arcDec_0_sysvq0asl((&(*destX60Qh_970).r_00));
            if  (X60QxX60Qh_971) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_970).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_970);}
            ;}
          ;
          returnLabelX60Qh_972: ;}}
      returnLabelX60Qh_966: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesj9bdp71(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 dest_0){
  {
    X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* destX60Qh_973 = dest_0.fld_1;
    {
      if  (destX60Qh_973) {
        NB8 X60QxX60Qh_974 = arcDec_0_sysvq0asl((&(*destX60Qh_973).r_00));
        if  (X60QxX60Qh_974) {
          eQdestroyQ_SX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_ranycqv8i((&(*destX60Qh_973).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_973);}
        ;}
      ;
      returnLabelX60Qh_975: ;}}}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      Exception_0_sysvq0asl* X60QvtableTemp_7 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_7).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_7)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
N_NOINLINE void X60Qini_0_tesj9bdp71(void){
  if (X60QiniGuard_0_tesj9bdp71){
    return;}
  X60QiniGuard_0_tesj9bdp71 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  X60Qini_0_jud0a8e9p1();
  ErrorCode_0_sysvq0asl X60Qcode_15;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tesj9bdp71();
      if  (X60QcanRaise_2) {
        X60Qcode_15 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_15 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_1 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_15);
      string_0_sysvq0asl X60Qx_286 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      , (*e_1).d_00.Q.msg_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qx_286);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      nimStrDestroy(X60Qx_286);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesj9bdp71(X60Qerr_15);}}
  X60Qexend_1: ;}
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
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3){
  HSlice_0_I6e0t4q1_ans73xenm result_25;
  result_25 = (HSlice_0_I6e0t4q1_ans73xenm){
    .a_0 = a_13, .b_0 = b_3}
  ;
  return result_25;}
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
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1_ask5c81m5(seq_0_I2o7qlg1_ans73xenm* s_12, NI64 i_4){
  if  ((!(i_4 < (*s_12).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_4))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_12))).data_0[i_4]);
      returnLabelX60Qh_1042: ;}}
  return resultX60Qwres_0;}
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_Ibuvr5p_tes5qf0171(X60Qt_0_IAarrayAfS64ZS3_ask8eew22* x_30){
  openArray_0_I8jqt5c1_ask5c81m5 result_55;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_55 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_55 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = ((NF64*)(&(*x_30))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_55;}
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
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iio9mtp_dir38pj6l(X60Qt_0_IAarrayAiS64ZS3_ask8eew22* x_10){
  openArray_0_Ij9i6zj_alg6wab0a result_27;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_27 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_27 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_10))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_27;}
static inline openArray_0_Ijejnmx1_funtz6gny toOpenArray_0_Ivuqig1_tes0qtkz8(X60Qt_0_IAarrayAboolZS2_tes0qtkz8* x_19){
  openArray_0_Ijejnmx1_funtz6gny result_34;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_34 = (openArray_0_Ijejnmx1_funtz6gny){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_34 = (openArray_0_Ijejnmx1_funtz6gny){
        .a_0 = ((NB8*)(&(*x_19))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_34;}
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
static inline openArray_0_Iztnliv_tes5qf0171 toOpenArray_0_I20q3ms_tes5qf0171(X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171* x_31){
  openArray_0_Iztnliv_tes5qf0171 result_58;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_58 = (openArray_0_Iztnliv_tes5qf0171){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_58 = (openArray_0_Iztnliv_tes5qf0171){
        .a_0 = ((X60Qt_0_IAarrayAiS64ZS2_ans73xenm*)(&(*x_31))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_58;}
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
